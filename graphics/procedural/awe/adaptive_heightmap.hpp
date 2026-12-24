#include "vm.hpp"
#include "atc/math.hpp"
#include "atc/geometry.hpp"

#include <boost/smart_ptr.hpp>

#include <vector>
#include <string>
#include <queue>
#include <set>

namespace ATC
{
	namespace AWE
	{
		class AdaptiveHeightmap
		{
			public:
				class Node
				{
					public:
						Node(AdaptiveHeightmap* map, Node* parent, ATC::Math::Vector* apex, ATC::Math::Vector* left, ATC::Math::Vector* right);

						void setNeighbors(Node* left, Node* right, Node* base);
						void updateReference(Node* original, Node* updated);

						bool shouldSplit();
						float variance();
						bool canSplit();
						void split();

						ATC::Math::Vector* vertexApex();
						ATC::Math::Vector* vertexLeft();
						ATC::Math::Vector* vertexRight();

						bool isLeaf();

					private:
						void _split(ATC::Math::Vector* newVertex);
						void _updateReferences();

						AdaptiveHeightmap* m_heightmap;
						Node* m_parent;

						ATC::Math::Vector* m_vertexApex;
						ATC::Math::Vector* m_vertexLeft;
						ATC::Math::Vector* m_vertexRight;

						Node* m_childLeft;
						Node* m_childRight;

						Node* m_neighborLeft;
						Node* m_neighborRight;
						Node* m_neighborBase;

						float m_variance;
						unsigned int m_depth;
				};

				~AdaptiveHeightmap();

				void reset(float width, float height);
				void clearTriangles();

				ATC::Math::Vector* createVertex();

				void setCode(std::string code);

				float getHeight(float x, float y);

				void targetLocation(ATC::Math::Vector loc);
				ATC::Math::Vector targetLocation();

				void distanceFactor(float f);
				float distanceFactor();

				void maxDepth(unsigned int d);
				unsigned int maxDepth();

				void tesselate(unsigned int numTriangles);

				Node* createTriangle(Node* parent, ATC::Math::Vector* apex, ATC::Math::Vector* left, ATC::Math::Vector* right);

				std::auto_ptr<ATC::Geometry::Mesh> getObject();

				bool hasBeenSplit(Node* tri);
				void markAsSplit(Node* tri);

			private:

				struct QueueElement
				{
					float variance;
					Node* node;
				};

				class QueueElementComparator
				{
					public:
						bool operator()(QueueElement a, QueueElement b);
				};

				Node* m_topLeftNode;
				Node* m_bottomRightNode;

				float m_width, m_height;

				std::vector<ATC::Math::Vector*> m_vertices;
				std::vector<Node*> m_triangles;

				ATC::Math::Vector m_targetLocation;

				float m_distanceFactor;
				unsigned int m_maxDepth;

				std::priority_queue<QueueElement, std::vector<QueueElement>, QueueElementComparator> m_trianglesToSplit;
				std::set<Node*> m_splitTriangles;
				VirtualMachine m_vm;
		};
	}
}