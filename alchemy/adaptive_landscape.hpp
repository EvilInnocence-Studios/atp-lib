#include "atc/math.hpp"
#include "atc/geometry.hpp"
#include "heightmap.hpp"
#include "infinite_landscape.hpp"
#include "atc/containers/cancellable_priority_queue.hpp"

#include <boost/smart_ptr.hpp>

#include <vector>
#include <string>
#include <queue>
#include <set>

namespace ATC
{
	namespace Alchemy
	{
		class AdaptiveLandscape
		{
			public:
				class Node
				{
					public:

						Node(AdaptiveLandscape* map, Node* parent, HeightMap::Point apex, HeightMap::Point left, HeightMap::Point right);

						void setNeighbors(Node* left, Node* right, Node* base);

						float variance();

						Node* parent();

						bool isDiamond();

						Node* leftChild();
						Node* rightChild();

						bool shouldSplit();
						bool canSplit();
						void split();

						bool shouldCollapse();
						bool canCollapse();
						void collapse();
						void clearChildren();

						HeightMap::Point vertexApex();
						HeightMap::Point vertexLeft();
						HeightMap::Point vertexRight();

						Node* neighborBase();
						Node* neighborLeft();
						Node* neighborRight();

						bool isLeaf();

					private:
						void _split(ATC::Math::Vector* newVertex);
						void _splitReferences();
						void _updateReference(Node* original, Node* updated);
						void _collapseReferences();

						AdaptiveLandscape* m_heightmap;
						Node* m_parent;

						HeightMap::Point m_vertexApex;
						HeightMap::Point m_vertexLeft;
						HeightMap::Point m_vertexRight;

						Node* m_childLeft;
						Node* m_childRight;

						Node* m_neighborLeft;
						Node* m_neighborRight;
						Node* m_neighborBase;

						unsigned int m_depth;

						PointIndex m_index;
				};

				AdaptiveLandscape(HeightMap* map);
				~AdaptiveLandscape();

				void reset(float width = -1.0f, float height = -1.0f);
				void clearTriangles();

				ATC::Math::Vector* createVertex();

				void heightmap(HeightMap* map);
				HeightMap* heightmap();

				float getHeight(float x, float z);
				float getHeight(HeightMap::Point point);

				void targetLocation(ATC::Math::Vector loc, bool retesselate = true);
				ATC::Math::Vector targetLocation();

				void distanceFactor(float f);
				float distanceFactor();

				void varianceThreshold(float t);
				float varianceThreshold();

				void maxDepth(unsigned int d);
				unsigned int maxDepth();

				void maxTriangles(unsigned int n);
				unsigned int maxTriangles();

				void minTriangles(unsigned int n);
				unsigned int minTriangles();

				void removeFromLeaves(Node* node);

				void tesselate();
				void collapse();

				void recalculate();

				Node* createTriangle(Node* parent, HeightMap::Point apex, HeightMap::Point left, HeightMap::Point right);
				void collapseTriangle(Node* triangle);

				std::auto_ptr<ATC::Geometry::Mesh> getObject();

			private:
				class NodeSplitComparator
				{
					public:
						bool operator()(Node* a, Node* b);
				};

				class NodeCollapseComparator
				{
					public:
						bool operator()(Node* a, Node* b);
				};

				void _repopulateQueues();
				void _collapseTriangle(Node* triangle);
				void _logStats();

				Node* m_topLeftNode;
				Node* m_bottomRightNode;

				float m_width, m_height;

				std::set<ATC::Math::Vector*> m_vertices;
				std::set<Node*> m_triangles;

				ATC::Math::Vector m_targetLocation;

				float m_distanceFactor;
				float m_threshold;
				unsigned int m_maxDepth;
				unsigned int m_maxTriangles, m_minTriangles;

				std::auto_ptr<ATC::Containers::CancellablePriorityQueue<Node*, NodeSplitComparator> > m_leavesToSplit;
				std::auto_ptr<ATC::Containers::CancellablePriorityQueue<Node*, NodeCollapseComparator> > m_nodesToCollapse;
				std::set<Node*> m_leaves;
				HeightMap* m_heightmap;
		};
	}
}
