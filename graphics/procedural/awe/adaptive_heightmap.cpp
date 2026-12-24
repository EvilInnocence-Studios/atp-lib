#include "adaptive_heightmap.hpp"
#include "atc/lisp/lisp.hpp"

#include "atc/atc.hpp"

#include <map>
#include <string>

namespace ATC
{
	namespace AWE
	{
		AdaptiveHeightmap::Node::Node(
			AdaptiveHeightmap* map,
			AdaptiveHeightmap::Node* parent,
			ATC::Math::Vector* apex,
			ATC::Math::Vector* left,
			ATC::Math::Vector* right
		)
		{
			m_heightmap = map;
			m_parent = parent;

			m_vertexApex = apex;
			m_vertexLeft = left;
			m_vertexRight = right;

			m_childLeft = NULL;
			m_childRight = NULL;

			m_neighborLeft = NULL;
			m_neighborRight = NULL;
			m_neighborBase = NULL;

			m_variance = -1.0f;
			m_depth = m_parent == NULL ? 0 : m_parent->m_depth + 1;
		}

		void AdaptiveHeightmap::Node::setNeighbors(Node* left, Node* right, Node* base)
		{
			m_neighborLeft = left;
			m_neighborRight = right;
			m_neighborBase = base;
		}

		bool AdaptiveHeightmap::Node::shouldSplit()
		{
			if(m_heightmap->hasBeenSplit(this)) return false;

			return m_depth <= m_heightmap->maxDepth();
		}

		float AdaptiveHeightmap::Node::variance()
		{
			if(m_variance < 0.0f)
			{
				ATC::Math::Vector curLoc;
				curLoc.x = (m_vertexLeft->x + m_vertexRight->x) / 2.0f;
				curLoc.y = (m_vertexLeft->y + m_vertexRight->y) / 2.0f;
				curLoc.z = (m_vertexLeft->z + m_vertexRight->z) / 2.0f;

				float heightTarget = m_heightmap->getHeight(curLoc.x, curLoc.y);

				float heightDiff = fabs(heightTarget - curLoc.z);

				float distance = (curLoc - m_heightmap->targetLocation()).length();
				float distFact = pow(distance, m_heightmap->distanceFactor());

				m_variance = heightDiff / distFact;
			}

			return m_variance;
		}

		bool AdaptiveHeightmap::Node::canSplit()
		{
			if(m_neighborBase == NULL) return true;
			return m_neighborBase->m_neighborBase == this;
		}

		void AdaptiveHeightmap::Node::split()
		{
			//Recursively split 
			if(!canSplit()) m_neighborBase->split();

			//Create new center vertex
			ATC::Math::Vector* newVertex = m_heightmap->createVertex();
			newVertex->x = (m_vertexLeft->x + m_vertexRight->x) / 2.0f;
			newVertex->y = (m_vertexLeft->y + m_vertexRight->y) / 2.0f;

			//TODO:  Assign proper Z height
			newVertex->z = m_heightmap->getHeight(newVertex->x, newVertex->y);

			//Create new child nodes
			_split(newVertex);
			if(m_neighborBase != NULL) m_neighborBase->_split(newVertex);

			//Assign neighbors to new children and update references to the original nodes
			_updateReferences();
			if(m_neighborBase != NULL) m_neighborBase->_updateReferences();
		}

		void AdaptiveHeightmap::Node::_split(ATC::Math::Vector* newVertex)
		{
			m_heightmap->markAsSplit(this);

			m_childLeft = m_heightmap->createTriangle(this,newVertex, m_vertexApex, m_vertexLeft);
			m_childRight = m_heightmap->createTriangle(this, newVertex, m_vertexRight, m_vertexApex);
		}

		void AdaptiveHeightmap::Node::_updateReferences()
		{
			//Assign child neighbor nodes
			if(m_neighborBase != NULL)
			{
				m_childLeft->setNeighbors(this->m_childRight, m_neighborBase->m_childRight, this->m_neighborLeft);
				m_childRight->setNeighbors(m_neighborBase->m_childLeft, this->m_childLeft, this->m_neighborRight);
			}
			else
			{
				m_childLeft->setNeighbors(this->m_childRight, NULL, this->m_neighborLeft);
				m_childRight->setNeighbors(NULL, this->m_childLeft, this->m_neighborRight);
			}

			//Update other references to this node
			if(m_neighborLeft != NULL) m_neighborLeft->updateReference(this, m_childLeft);
			if(m_neighborRight != NULL) m_neighborRight->updateReference(this, m_childRight);
		}

		void AdaptiveHeightmap::Node::updateReference(Node* original, Node* updated)
		{
			if(m_neighborLeft == original) m_neighborLeft = updated;
			else if(m_neighborRight == original) m_neighborRight = updated;
			else if(m_neighborBase == original) m_neighborBase = updated;
		}

		ATC::Math::Vector* AdaptiveHeightmap::Node::vertexApex()
		{
			return m_vertexApex;
		}

		ATC::Math::Vector* AdaptiveHeightmap::Node::vertexLeft()
		{
			return m_vertexLeft;
		}

		ATC::Math::Vector* AdaptiveHeightmap::Node::vertexRight()
		{
			return m_vertexRight;
		}

		bool AdaptiveHeightmap::Node::isLeaf()
		{
			return m_childLeft == NULL;
		}

		//=====================//

		bool AdaptiveHeightmap::QueueElementComparator::operator()(QueueElement a, QueueElement b)
		{
			return a.variance < b.variance;
		}

		//=====================//

		AdaptiveHeightmap::~AdaptiveHeightmap()
		{
			clearTriangles();
		}

		void AdaptiveHeightmap::clearTriangles()
		{
			for(unsigned i=0; i<m_vertices.size(); i++)
			{
				delete m_vertices[i];
			}
			m_vertices.clear();

			for(unsigned i=0; i<m_triangles.size(); i++)
			{
				delete m_triangles[i];
			}
			m_triangles.clear();

			while(!m_trianglesToSplit.empty()) m_trianglesToSplit.pop();
			m_splitTriangles.clear();
		}

		void AdaptiveHeightmap::reset(float width, float height)
		{
			clearTriangles();

			m_width = width; 
			m_height = height;

			//Create corner vertices
			ATC::Math::Vector* topLeft = createVertex();
			ATC::Math::Vector* topRight = createVertex();
			ATC::Math::Vector* bottomLeft = createVertex();
			ATC::Math::Vector* bottomRight = createVertex();

			topLeft->x = bottomLeft->x = -width / 2.0f;
			topRight->x = bottomRight->x = width / 2.0f;

			topLeft->y = topRight->y = height / 2.0f;
			bottomLeft->y = bottomRight->y = -height / 2.0f;

			//Assign Z heights
			topLeft->z = getHeight(topLeft->x, topLeft->y);
			topRight->z = getHeight(topRight->x, topRight->y);
			bottomLeft->z = getHeight(bottomLeft->x, bottomLeft->y);
			bottomRight->z = getHeight(bottomRight->x, bottomRight->y);

			//Create base triangles
			m_topLeftNode = createTriangle(NULL, topLeft, bottomLeft, topRight);
			m_bottomRightNode = createTriangle(NULL, bottomRight, topRight, bottomLeft);
			m_topLeftNode->setNeighbors(NULL, NULL, m_bottomRightNode);
			m_bottomRightNode->setNeighbors(NULL, NULL, m_topLeftNode);
		}

		ATC::Math::Vector* AdaptiveHeightmap::createVertex()
		{
			ATC::Math::Vector* newVector = new ATC::Math::Vector();
			m_vertices.push_back(newVector);
			return m_vertices[m_vertices.size() - 1];
		}

		void AdaptiveHeightmap::setCode(std::string code)
		{
			//Parse the text
			std::shared_ptr<ATC::Lisp::Node> node = ATC::Lisp::Parser::parse(code);

			//Evaluate and print each expression
			while(node)
			{
				ATC::Lisp::List* listNode = dynamic_cast<ATC::Lisp::List*>(node.get());
				if(listNode->car())
				{
					std::vector<std::string> ops = listNode->car()->assembly();

					m_vm.setCode(ops);
				}

				node = listNode->cdr();
			}
		}

		float AdaptiveHeightmap::getHeight(float x, float y)
		{
			m_vm.set("x", x);
			m_vm.set("y", y);
			m_vm.set("z", 0.0f);

			m_vm.run();

			return m_vm.pop().floatVal();
		}

		void AdaptiveHeightmap::targetLocation(ATC::Math::Vector loc)
		{
			m_targetLocation = loc;
		}

		ATC::Math::Vector AdaptiveHeightmap::targetLocation()
		{
			return m_targetLocation;
		}

		void AdaptiveHeightmap::distanceFactor(float f)
		{
			m_distanceFactor = f;
		}

		float AdaptiveHeightmap::distanceFactor()
		{
			return m_distanceFactor;
		}

		unsigned int AdaptiveHeightmap::maxDepth()
		{
			return m_maxDepth;
		}

		void AdaptiveHeightmap::maxDepth(unsigned int d)
		{
			m_maxDepth = d;
		}

		bool AdaptiveHeightmap::hasBeenSplit(AdaptiveHeightmap::Node* tri)
		{
			return m_splitTriangles.find(tri) != m_splitTriangles.end();
		}

		void AdaptiveHeightmap::markAsSplit(AdaptiveHeightmap::Node* tri)
		{
			m_splitTriangles.insert(tri);
		}

		void AdaptiveHeightmap::tesselate(unsigned int numTriangles)
		{
			numTriangles *= 2;
			while(m_triangles.size() < numTriangles && !m_trianglesToSplit.empty())
			{
				AdaptiveHeightmap::Node* curNode = m_trianglesToSplit.top().node;
				m_trianglesToSplit.pop();

				if(curNode->shouldSplit()) curNode->split();
			}
		}

		AdaptiveHeightmap::Node* AdaptiveHeightmap::createTriangle(Node* parent, ATC::Math::Vector* apex, ATC::Math::Vector* left, ATC::Math::Vector* right)
		{
			AdaptiveHeightmap::Node* newNode = new AdaptiveHeightmap::Node(this, parent, apex, left, right);
			m_triangles.push_back(newNode);

			AdaptiveHeightmap::QueueElement e;
			e.node = newNode;
			e.variance = newNode->variance();
			m_trianglesToSplit.push(e);

			return newNode;
		}

		std::auto_ptr<ATC::Geometry::Mesh> AdaptiveHeightmap::getObject()
		{
			std::auto_ptr<ATC::Geometry::Mesh> obj(new ATC::Geometry::Mesh());
			
			std::map<ATC::Math::Vector*, ATC::Geometry::Vertex*> vertexIndexMap;
			for(unsigned i=0;  i<m_vertices.size(); i++)
			{
				ATC::Math::Vector* loc = m_vertices[i];
				ATC::Geometry::Vertex* newVertex = new ATC::Geometry::Vertex(*loc);

				//TODO:  Generate uv coordinate

				obj->addVertex(newVertex);
				vertexIndexMap[loc] = newVertex;
			}

			for(unsigned int i=0; i<m_triangles.size(); i++)
			{
				ATC::Geometry::Face::Point facePoint;
				AdaptiveHeightmap::Node* curNode = m_triangles[i];

				//Don't render triangles that have children
				if(!curNode->isLeaf()) continue;

				ATC::Geometry::Face* newFace = new ATC::Geometry::Face();

				facePoint.vertex = vertexIndexMap[curNode->vertexApex()];
				newFace->addVertex(facePoint);

				facePoint.vertex = vertexIndexMap[curNode->vertexRight()];
				newFace->addVertex(facePoint);

				facePoint.vertex = vertexIndexMap[curNode->vertexLeft()];
				newFace->addVertex(facePoint);

				obj->addFace(newFace, "landscape", "landscape");
			}

			obj->generateNormals();

			return obj;
		}
	}
}
