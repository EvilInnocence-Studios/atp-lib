#ifndef POSER_ACTOR_NODE_H
#define POSER_ACTOR_NODE_H

#include "../node.hpp"
#include "channels.hpp"
#include "vector.hpp"
#include "weightmap.hpp"
#include "../weightmap.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class RootNode;

			class ActorNode : public Node
			{
				public:
					ActorNode();
					ActorNode(Node* parent, std::string name = "");

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

					std::string actorName();

					ChannelsNode* channels(bool createNode = false);

					VectorNode* originNode();
					VectorNode* endPointNode();
					VectorNode* orientationNode();

					ATC::Math::Vector origin();
					ATC::Math::Vector endPoint();
					ATC::Math::Vector orientation();

					void origin(ATC::Math::Vector v);
					void endPoint(ATC::Math::Vector v);
					void orientation(ATC::Math::Vector v);

					ActorNode* hidden(bool h);
					bool hidden();

					ActorNode* addToMenu(bool a);
					bool addToMenu();

					ActorNode* bend(bool b);
					bool bend();

					std::vector<WeightMapNode*> weightMaps();
					WeightMapNode* weightMap(unsigned int i);
					bool hasWeightMaps();
					void addWeightmap(std::string id, unsigned int numbVerts, ATC::Poser::WeightMap* weightmap = NULL, ATC::Geometry::Mesh* mesh = NULL);

				private:
					RootNode* m_root;
					ChannelsNode* m_channelsNode;
					VectorNode* m_originNode;
					VectorNode* m_endPointNode;
					VectorNode* m_orientationNode;
					std::vector<WeightMapNode*> m_weightMaps;
			};
		}
	}
}

#endif
