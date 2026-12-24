#include "actor.hpp"
#include "root.hpp"
#include "atc/string.hpp"
#include "atc/logging.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			ActorNode::ActorNode() : Node()
			{
				m_channelsNode = NULL;
				m_originNode =  NULL;
				m_endPointNode = NULL;
				m_orientationNode = NULL;
			}

			ActorNode::ActorNode(Node* parent, std::string name) : Node(parent,name)
			{
				m_root = dynamic_cast<RootNode*>(parent);
				m_channelsNode = NULL;
				m_originNode =  NULL;
				m_endPointNode = NULL;
				m_orientationNode = NULL;
			}

			std::string ActorNode::actorName()
			{
				return ATC::String::str_replace(ATC::String::explode(":",name())[0],"actor ","");
			}

			ChannelsNode* ActorNode::channels(bool createNode)
			{
				if(createNode && m_channelsNode == NULL)
				{
					addSubNode("channels");
				}
				return m_channelsNode;
			}

			VectorNode* ActorNode::originNode()
			{
				return m_originNode;
			}

			VectorNode* ActorNode::endPointNode()
			{
				return m_endPointNode;
			}

			VectorNode* ActorNode::orientationNode()
			{
				return m_orientationNode;
			}

			ATC::Math::Vector ActorNode::origin()
			{
				return m_originNode->value();
			}

			ATC::Math::Vector ActorNode::endPoint()
			{
				return m_endPointNode->value();
			}

			ATC::Math::Vector ActorNode::orientation()
			{
				return m_orientationNode->value();
			}

			void ActorNode::origin(ATC::Math::Vector v)
			{
				m_originNode->value(v);
			}

			void ActorNode::endPoint(ATC::Math::Vector v)
			{
				m_endPointNode->value(v);
			}

			void ActorNode::orientation(ATC::Math::Vector v)
			{
				m_orientationNode->value(v);
			}

			ActorNode* ActorNode::hidden(bool h)
			{
				find("hidden")->name(std::string("hidden ") + (h ? "1" : "0"));
				return this;
			}

			bool ActorNode::hidden()
			{
				return find("hidden")->name()[7] == '1';
			}

			ActorNode* ActorNode::addToMenu(bool a)
			{
				find("addToMenu")->name(std::string("addToMenu ") + (a ? "1" : "0"));
				return this;
			}

			bool ActorNode::addToMenu()
			{
				return find("addToMenu")->name()[10] == '1';
			}

			ActorNode* ActorNode::bend(bool b)
			{
				find("bend")->name(std::string("bend ") + (b ? "1" : "0"));
				return this;
			}

			bool ActorNode::bend()
			{
				return find("bend")->name()[5] == '1';
			}

			std::vector<WeightMapNode*> ActorNode::weightMaps()
			{
				return m_weightMaps;
			}

			WeightMapNode* ActorNode::weightMap(unsigned int i)
			{
				return m_weightMaps[i];
			}

			bool ActorNode::hasWeightMaps()
			{
				return m_weightMaps.size() > 0;
			}

			void ActorNode::addWeightmap(std::string id, unsigned int numbVerts, ATC::Poser::WeightMap* weightmap, ATC::Geometry::Mesh* mesh)
			{
				LOG_INFO("Creating weightmap " + id + " in " + actorName());

				WeightMapNode* newWeightmap = dynamic_cast<WeightMapNode*>(addSubNode("weightMap " + id, channels()));
				
				newWeightmap->addSubNode("numbVerts " + ATC::String::toString<>(numbVerts));

				if(weightmap == NULL) return;

				LOG_INFO("Generating weights for weightmap " + id + " in " + actorName());
				std::vector<ATC::Geometry::Vertex*> vertices = mesh->group(actorName())->vertices();
				LOG_INFO("Group has " + ATC::String::toString<>(vertices.size()) + " vertices");
				unsigned int numWeights = 0;
				for(unsigned i=0; i<vertices.size(); i++)
				{
					float weight = weightmap->getWeight(vertices[i]->location());
					if(weight > 0.0000001f)
					{
						newWeightmap->addSubNode("v " + ATC::String::toString<>(i) + " " + ATC::String::toString<>(weight));
						numWeights++;
					}
				}
				LOG_INFO("Added " + ATC::String::toString<>(numWeights) + " weights to weightmap");
			}

			Node* ActorNode::createNode(std::string name)
			{
				Node* newNode = NULL;

				//channels
				if(name == "channels")
				{
					newNode = dynamic_cast<Node*>(new ChannelsNode(this,name));
				}
				else if(
					name.substr(0,6) == "origin" ||
					name.substr(0,8) == "endPoint" ||
					name.substr(0,11) == "orientation")
				{
					newNode = dynamic_cast<Node*>(new VectorNode(this,name));
				}
				else if(ATC::String::toLower(name.substr(0,9)) == "weightmap")
				{
					newNode = dynamic_cast<Node*>(new WeightMapNode(this,name));
				}
				else
				{
					newNode = createDefaultNode(name);
				}

				return newNode;
			}

			void ActorNode::postAddNode(Node* newNode)
			{
				std::string name = newNode->name();

				if(name == "channels")
				{
					m_channelsNode = dynamic_cast<ChannelsNode*>(newNode);
				}
				else if(name.substr(0,6) == "origin")
				{
					m_originNode = dynamic_cast<VectorNode*>(newNode);
				}
				else if(name.substr(0,8) == "endPoint")
				{
					m_endPointNode = dynamic_cast<VectorNode*>(newNode);
				}
				else if(name.substr(0,11) == "orientation")
				{
					m_orientationNode = dynamic_cast<VectorNode*>(newNode);
				}
				else if(ATC::String::toLower(name.substr(0,9)) == "weightmap")
				{
					m_weightMaps.push_back(dynamic_cast<WeightMapNode*>(newNode));
					m_root->hasWeightMaps(true);
				}
			}
		}
	}
}
