#include "adaptive_landscape.hpp"
#include "atc/lisp/lisp.hpp"

#include "atc/atc.hpp"
#include "atc/logging.hpp"

#include <map>
#include <string>

namespace ATC
{
	namespace Alchemy
	{
		AdaptiveLandscape::AdaptiveLandscape(HeightMap* map)
		{
			LOG_INFO("Initializing adaptive landscape");
			m_heightmap = map;

			m_leavesToSplit.reset(new ATC::Containers::CancellablePriorityQueue<Node*, NodeSplitComparator>());
			m_nodesToCollapse.reset(new ATC::Containers::CancellablePriorityQueue<Node*, NodeCollapseComparator>());

			m_width = 10.0f;
			m_height = 10.0f;
			m_targetLocation = ATC::Math::Vector::Null;
			m_distanceFactor = 0.0f;
			m_threshold = 0.0000001f;
			m_maxDepth = 35;
			m_maxTriangles = 5000;
			m_minTriangles = 1000;
			reset(1.0f, 1.0f);
		}

		AdaptiveLandscape::~AdaptiveLandscape()
		{
			m_maxTriangles = 100000;
			m_maxDepth = 35;
			m_threshold = 0.001f;
			clearTriangles();
		}

		void AdaptiveLandscape::clearTriangles()
		{
			LOG_INFO("Clearing triangles");
			FOREACH(m_vertices, vertex)
			{
				delete *vertex;
			}
			m_vertices.clear();

			//Leaf queues uses Node::variance() function for comparison, so
			//  we need to clear them before deleting the triangles
			m_leaves.clear();
			m_nodesToCollapse->clear();
			m_leavesToSplit->clear();

			FOREACH(m_triangles, triangle)
			{
				delete *triangle;
			}
			m_triangles.clear();
		}

		void AdaptiveLandscape::reset(float width, float height)
		{
			LOG_INFO("Resetting adaptive landscape");
			clearTriangles();

			if(width > 0.0f) m_width = width; 
			if(height > 0.0f) m_height = height;

			//Create points
			HeightMap::Point topLeft, topRight, bottomLeft, bottomRight;

			//Create corner vertices
			LOG_INFO("Creating corner vertices");
			topLeft.point = createVertex();
			topRight.point = createVertex();
			bottomLeft.point = createVertex();
			bottomRight.point = createVertex();

			//Assign X
			topLeft.point->x = bottomLeft.point->x = -width / 2.0f;
			topRight.point->x = bottomRight.point->x = width / 2.0f;

			//Assign Z
			topLeft.point->z = topRight.point->z = -height / 2.0f;
			bottomLeft.point->z = bottomRight.point->z = height / 2.0f;

			//Assign indices
			topLeft.index.x = 0;
			topLeft.index.z = INDEX_MAX;
			topRight.index.x = INDEX_MAX;
			topRight.index.z = INDEX_MAX;
			bottomLeft.index.x = 0;
			bottomLeft.index.z = 0;
			bottomRight.index.x = INDEX_MAX;
			bottomRight.index.z = 0;

			//Assign Y
			topLeft.point->y = getHeight(topLeft);
			topRight.point->y = getHeight(topRight);
			bottomLeft.point->y = getHeight(bottomLeft);
			bottomRight.point->y = getHeight(bottomRight);

			//Create base triangles
			LOG_INFO("Creating base triangles");
			m_topLeftNode = createTriangle(NULL, topLeft, bottomLeft, topRight);
			m_bottomRightNode = createTriangle(NULL, bottomRight, topRight, bottomLeft);
			m_topLeftNode->setNeighbors(NULL, NULL, m_bottomRightNode);
			m_bottomRightNode->setNeighbors(NULL, NULL, m_topLeftNode);
		}

		ATC::Math::Vector* AdaptiveLandscape::createVertex()
		{
			ATC::Math::Vector* newVector = new ATC::Math::Vector();
			m_vertices.insert(newVector);
			return newVector;
		}

		void AdaptiveLandscape::heightmap(HeightMap* map)
		{
			m_heightmap =  map;
		}

		HeightMap* AdaptiveLandscape::heightmap()
		{
			return m_heightmap;
		}

		float AdaptiveLandscape::getHeight(float x, float z)
		{
			return m_heightmap->getHeight(x, z);
		}

		float AdaptiveLandscape::getHeight(HeightMap::Point point)
		{
			return m_heightmap->getHeight(point);
		}

		void AdaptiveLandscape::targetLocation(ATC::Math::Vector loc, bool retesselate)
		{
			LOG_INFO("Setting target location");
			m_targetLocation = loc;

			if(!retesselate) return;

			_repopulateQueues();

			//Re-tesselate
			collapse();
			tesselate();
		}

		ATC::Math::Vector AdaptiveLandscape::targetLocation()
		{
			return m_targetLocation;
		}

		void AdaptiveLandscape::distanceFactor(float f)
		{
			m_distanceFactor = f;
		}

		float AdaptiveLandscape::distanceFactor()
		{
			return m_distanceFactor;
		}

		void AdaptiveLandscape::varianceThreshold(float t)
		{
			m_threshold = t;
		}

		float AdaptiveLandscape::varianceThreshold()
		{
			return m_threshold;
		}

		unsigned int AdaptiveLandscape::maxDepth()
		{
			return m_maxDepth;
		}

		void AdaptiveLandscape::maxDepth(unsigned int d)
		{
			m_maxDepth = d;
		}

		void AdaptiveLandscape::maxTriangles(unsigned int n)
		{
			m_maxTriangles = n;
		}

		unsigned int AdaptiveLandscape::maxTriangles()
		{
			return m_maxTriangles;
		}

		void AdaptiveLandscape::minTriangles(unsigned int n)
		{
			m_minTriangles = n;
		}

		unsigned int AdaptiveLandscape::minTriangles()
		{
			return m_minTriangles;
		}

		void AdaptiveLandscape::tesselate()
		{
			LOG_INFO("Tesselating adaptive landscape");
			while(m_leaves.size() < m_maxTriangles && !m_leavesToSplit->empty())
			{
				LOG_DEBUG("Leaves: " + ATC::String::toString<>(m_leaves.size()));
				LOG_DEBUG("Max leaves: " + ATC::String::toString<>(m_maxTriangles));
				AdaptiveLandscape::Node* curNode = m_leavesToSplit->top();
				m_leavesToSplit->pop();

				LOG_DEBUG("  Variance: " + ATC::String::toString<>(curNode->variance()));
				if(curNode->shouldSplit() || m_leaves.size() < m_minTriangles) curNode->split();
				else LOG_DEBUG("    Not splitting");
			}
			LOG_DEBUG("After tesselate:");
			_logStats();
		}

		void AdaptiveLandscape::collapse()
		{
			LOG_INFO("Collapsing adaptive landscape");
			LOG_DEBUG("Before:");
			_logStats();
			//Collapse leaves until the smallest variance is larger than the variance threshold
			while(m_leaves.size() > m_minTriangles && !m_nodesToCollapse->empty() && m_nodesToCollapse->top()->shouldCollapse())
			{
				LOG_DEBUG("Variance: " + ATC::String::toString<>(m_nodesToCollapse->top()->variance()));
				m_nodesToCollapse->top()->collapse();
				m_nodesToCollapse->pop();
			}
			if(m_leaves.size() == 0) LOG_DEBUG("No leaves");
			else if(m_nodesToCollapse->empty()) LOG_DEBUG("No more nodes to collapse");
			else
			{
				LOG_DEBUG("Last triangle variance: " + ATC::String::toString<>(m_nodesToCollapse->top()->variance()));
				LOG_DEBUG("Variance threshold: " + ATC::String::toString<>(varianceThreshold()));
			}

			LOG_DEBUG("After:");
			_logStats();
		}

		void AdaptiveLandscape::_logStats()
		{
			LOG_DEBUG("  Triangles: " + ATC::String::toString<>(m_triangles.size()));
			LOG_DEBUG("  Leaves: " + ATC::String::toString<>(m_leaves.size()));
			LOG_DEBUG("  Leaves to Split: " + ATC::String::toString<>(m_leavesToSplit->size()));
			LOG_DEBUG("  Nodes to Collapse: " + ATC::String::toString<>(m_nodesToCollapse->size()));
		}

		void AdaptiveLandscape::recalculate()
		{
			reset();
			tesselate();
		}

		void AdaptiveLandscape::_repopulateQueues()
		{
			//Repopulate the leaves to split
			m_leavesToSplit->clear();
			FOREACH(m_leaves, leaf)
			{
				m_leavesToSplit->push(*leaf);
			}

			//Repopulate the nodes to collapse
			m_nodesToCollapse->rebuild();
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::createTriangle(Node* parent, HeightMap::Point apex, HeightMap::Point left, HeightMap::Point right)
		{
			AdaptiveLandscape::Node* newNode = new AdaptiveLandscape::Node(this, parent, apex, left, right);
			//Add new triangle to tri list
			m_triangles.insert(newNode);

			//Add the triangle to the list of leaves and the list of nodes to split
			m_leaves.insert(newNode);
			m_leavesToSplit->push(newNode);

			//Remove the parent node from the list of leaves
			m_leaves.erase(parent);

			//Remove the grandparent from the list of collapsible nodes
			if(parent != NULL && parent->parent() != NULL) m_nodesToCollapse->cancel(parent->parent());

			//Add the parent to the list of collapsible nodes
			if(parent != NULL) m_nodesToCollapse->push(parent);

			return newNode;
		}

		void AdaptiveLandscape::collapseTriangle(Node* triangle)
		{
			if(!triangle->canCollapse())
			{
				return;
			}

			//Get the apex point that will need to be deleted
			ATC::Math::Vector* oldApex = triangle->leftChild()->vertexApex().point;

			//Delete the triangles
			_collapseTriangle(triangle);
			_collapseTriangle(triangle->neighborBase());

			//Delete the vertex
			m_vertices.erase(oldApex);
			delete oldApex;
		}

		void AdaptiveLandscape::_collapseTriangle(Node* triangle)
		{
			if(triangle == NULL) return;

			//Add this to the list of leaves
			m_leaves.insert(triangle);

			//Add the parent to the list of collapsible nodes
			if(triangle->parent() != NULL) m_nodesToCollapse->push(triangle->parent());

			//Get the children
			Node* left = triangle->leftChild();
			Node* right = triangle->rightChild();

			//Remove the children from the list of leaves
			m_leaves.erase(left);
			m_leaves.erase(right);

			//Remove the children from the list of triangles
			m_triangles.erase(left);
			m_triangles.erase(right);

			//Remove the children from the list of leaves to split
			m_leavesToSplit->cancel(left);
			m_leavesToSplit->cancel(right);

			//Delete the children
			triangle->clearChildren();
		}

		std::auto_ptr<ATC::Geometry::Mesh> AdaptiveLandscape::getObject()
		{
			LOG_INFO("Creating mesh object");

			std::auto_ptr<ATC::Geometry::Mesh> obj(new ATC::Geometry::Mesh());
			
			std::map<ATC::Math::Vector*, ATC::Geometry::Vertex*> vertexIndexMap;
			std::map<ATC::Math::Vector*, ATC::Geometry::Vertex*> textureIndexMap;
			FOREACH(m_vertices, v)
			{
				ATC::Math::Vector* loc = *v;
				ATC::Geometry::Vertex* newVertex = new ATC::Geometry::Vertex(*loc);

				//TODO:  Generate uv coordinate
				ATC::Geometry::Vertex* newTexture = new ATC::Geometry::Vertex(*loc);
				newTexture->location().x = 0.5f - newTexture->location().x / m_width;
				newTexture->location().y = 0.5f + newTexture->location().z / m_height;
				obj->addTexture(newTexture);
				textureIndexMap[loc] = newTexture;

				obj->addVertex(newVertex);
				vertexIndexMap[loc] = newVertex;
			}

			FOREACH(m_triangles, tri)
			{
				ATC::Geometry::Face::Point facePoint;
				AdaptiveLandscape::Node* curNode = *tri;

				//Don't render triangles that have children
				if(!curNode->isLeaf()) continue;

				ATC::Geometry::Face* newFace = new ATC::Geometry::Face();

				facePoint.vertex = vertexIndexMap[curNode->vertexApex().point];
				facePoint.texture = textureIndexMap[curNode->vertexApex().point];
				newFace->addVertex(facePoint);

				facePoint.vertex = vertexIndexMap[curNode->vertexLeft().point];
				facePoint.texture = textureIndexMap[curNode->vertexLeft().point];
				newFace->addVertex(facePoint);

				facePoint.vertex = vertexIndexMap[curNode->vertexRight().point];
				facePoint.texture = textureIndexMap[curNode->vertexRight().point];
				newFace->addVertex(facePoint);

				obj->addFace(newFace, "landscape", "landscape");
			}

			obj->generateNormals();

			return obj;
		}
	}
}
