#ifndef POSER_WEIGHTMAP_NODE_H
#define POSER_WEIGHTMAP_NODE_H

#include "../node.hpp"
#include "../weightmap.hpp"
#include "atc/geometry.hpp"

#include <map>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class WeightMapNode : public Node
			{
				public:
					WeightMapNode();
					WeightMapNode(Node* parent, std::string name = "");

					void postAddNode(Node* newNode);

					void mapId(std::string id);
					std::string mapId();

					unsigned int count();
					std::map<unsigned int, float> weights();
					float weight(unsigned int i);

					void setFrom(WeightMap* map, ATC::Geometry::Mesh* mesh, unsigned int influencePoints = 20);
					void convert(ATC::Geometry::Mesh* original, ATC::Geometry::Mesh* final, unsigned int influencePoints = 20);

				private:
					std::string m_mapId;
					unsigned int m_numVerts;
					std::map<unsigned int, float> m_weights;
			};
		}
	}
}

#endif
