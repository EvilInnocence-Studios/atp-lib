#include "adaptive_landscape.hpp"

namespace ATC
{
	namespace Alchemy
	{
		AdaptiveLandscape::Node::Node(AdaptiveLandscape* map, Node* parent, HeightMap::Point apex, HeightMap::Point left, HeightMap::Point right)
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

			m_depth = m_parent == NULL ? 0 : m_parent->m_depth + 1;
		}

		void AdaptiveLandscape::Node::setNeighbors(Node* left, Node* right, Node* base)
		{
			m_neighborLeft = left;
			m_neighborRight = right;
			m_neighborBase = base;
		}

		float AdaptiveLandscape::Node::variance()
		{
			//Average vertices to get actual location
			ATC::Math::Vector curLoc = (*m_vertexLeft.point + *m_vertexRight.point) / 2.0f;
			PointIndex index = PointIndex::average(m_vertexLeft.index, m_vertexRight.index);

			//Get the target height
			HeightMap::Point p;
			p.point = &curLoc;
			p.index = index;
			float heightTarget = m_heightmap->getHeight(p);

			//Get the height difference
			float heightDiff = fabs(heightTarget - curLoc.y);

			//Calculate the distance factor
			float distance = (curLoc - m_heightmap->targetLocation()).length();
			float distFact = pow(distance, m_heightmap->distanceFactor());

			//Return the variance
			return heightDiff / distFact;
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::Node::parent()
		{
			return m_parent;
		}

		bool AdaptiveLandscape::Node::isDiamond()
		{
			if(m_neighborBase == NULL) return true;
			return m_neighborBase->m_neighborBase == this;
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::Node::leftChild()
		{
			return m_childLeft;
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::Node::rightChild()
		{
			return m_childRight;
		}

		bool AdaptiveLandscape::Node::shouldSplit()
		{
			return isLeaf()
				&& m_depth <= m_heightmap->maxDepth();
		}

		bool AdaptiveLandscape::Node::canSplit()
		{
			return isDiamond() && isLeaf();
		}

		void AdaptiveLandscape::Node::split()
		{
			if(!isLeaf()) return;

			//Recursively split 
			if(!canSplit()) m_neighborBase->split();

			//Create new center vertex
			ATC::Math::Vector* newVertex = m_heightmap->createVertex();
			*newVertex = (*m_vertexLeft.point + *m_vertexRight.point) / 2.0f;

			//Create new child nodes
			_split(newVertex);
			if(m_neighborBase != NULL) m_neighborBase->_split(newVertex);

			//Assign neighbors to new children and update references to the original nodes
			_splitReferences();
			if(m_neighborBase != NULL) m_neighborBase->_splitReferences();
		}

		bool AdaptiveLandscape::Node::shouldCollapse()
		{
			return variance() < m_heightmap->varianceThreshold();
		}

		bool AdaptiveLandscape::Node::canCollapse()
		{
			//Must be a diamond to collapse
			if(!isDiamond()) return false;

			//Can't collapse if this is a leaf
			if(isLeaf()) return false;

			//All children of this and base neighbor must be leaves
			return m_childLeft->isLeaf() && m_childRight->isLeaf()
				&& (m_neighborBase == NULL || m_neighborBase->m_childLeft->isLeaf() && m_neighborBase->m_childRight->isLeaf());
		}

		void AdaptiveLandscape::Node::collapse()
		{
			//Collapse the node
			m_heightmap->collapseTriangle(this);
		}

		void AdaptiveLandscape::Node::clearChildren()
		{
			//Re-assign neighbor references
			_collapseReferences();

			//Delete children
			delete m_childLeft;
			delete m_childRight;

			//Clear children nodes
			m_childLeft = NULL;
			m_childRight = NULL;
		}

		void AdaptiveLandscape::Node::_split(ATC::Math::Vector* newVertex)
		{
			//Create the new point
			HeightMap::Point apex;
			apex.point = newVertex;
			apex.index = PointIndex::average(m_vertexRight.index, m_vertexLeft.index);

			//Assign the new height
			newVertex->y = m_heightmap->getHeight(apex);

			//Create the child triangles
			m_childLeft = m_heightmap->createTriangle(this, apex, m_vertexApex, m_vertexLeft);
			m_childRight = m_heightmap->createTriangle(this, apex, m_vertexRight, m_vertexApex);
		}

		void AdaptiveLandscape::Node::_splitReferences()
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
			if(m_neighborLeft != NULL) m_neighborLeft->_updateReference(this, m_childLeft);
			if(m_neighborRight != NULL) m_neighborRight->_updateReference(this, m_childRight);
		}

		void AdaptiveLandscape::Node::_updateReference(Node* original, Node* updated)
		{
			if(m_neighborLeft == original) m_neighborLeft = updated;
			else if(m_neighborRight == original) m_neighborRight = updated;
			else if(m_neighborBase == original) m_neighborBase = updated;
		}

		void AdaptiveLandscape::Node::_collapseReferences()
		{
			//Update this node's references
			setNeighbors(m_childLeft->neighborBase(), m_childRight->neighborBase(), neighborBase());

			//Update references to left child
			if(m_childLeft != NULL && m_childLeft->m_neighborBase != NULL)
			{
				m_childLeft->m_neighborBase->_updateReference(m_childLeft, this);
			}

			//Update references to right child
			if(m_childRight != NULL && m_childRight->m_neighborBase != NULL)
			{
				m_childRight->m_neighborBase->_updateReference(m_childRight, this);
			}
		}

		HeightMap::Point AdaptiveLandscape::Node::vertexApex()
		{
			return m_vertexApex;
		}

		HeightMap::Point AdaptiveLandscape::Node::vertexLeft()
		{
			return m_vertexLeft;
		}

		HeightMap::Point AdaptiveLandscape::Node::vertexRight()
		{
			return m_vertexRight;
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::Node::neighborBase()
		{
			return m_neighborBase;
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::Node::neighborLeft()
		{
			return m_neighborLeft;
		}

		AdaptiveLandscape::Node* AdaptiveLandscape::Node::neighborRight()
		{
			return m_neighborRight;
		}

		bool AdaptiveLandscape::Node::isLeaf()
		{
			return m_childLeft == NULL;
		}
	}
}
