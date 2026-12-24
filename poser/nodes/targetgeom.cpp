#include "actor.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"
#include "atc/poser/nodes/actor.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			Node* TargetGeomNode::deltas()
			{
				return m_deltas;
			}

			bool TargetGeomNode::hasDeltas()
			{
				return m_deltas != NULL;
			}

			MorphData TargetGeomNode::morphData()
			{
				MorphData data;
				data.bone = dynamic_cast<ATC::Poser::Nodes::ActorNode*>(parent()->parent())->actorName();

				if(!hasDeltas()) return data;

				std::vector<Node*> nodes = deltas()->subNodes();
				FOREACH(nodes,node)
				{
					std::vector<std::string> parts = ATC::String::explode(" ",(*node)->name());

					unsigned int index = ATC::String::fromString<unsigned int>(parts[1]);

					ATC::Math::Vector loc;
					loc.x = ATC::String::fromString<float>(parts[2]);
					loc.y = ATC::String::fromString<float>(parts[3]);
					loc.z = ATC::String::fromString<float>(parts[4]);

					data.deltas[index] = loc;
				}

				return data;
			}

			void TargetGeomNode::postAddNode(Node* newNode)
			{
				if(newNode->name() == "deltas")
				{
					m_deltas = newNode;
				}

				JointNode::postAddNode(newNode);
			}
		}
	}
}
