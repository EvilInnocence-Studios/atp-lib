#include "weightmap.hpp"
#include "actor.hpp"
#include "root.hpp"

#include "atc/string.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			WeightMapNode::WeightMapNode() : Node()
			{
				m_numVerts = 0;
			}

			WeightMapNode::WeightMapNode(Node* parent, std::string name) : Node(parent, name)
			{
				mapId(ATC::String::trim(ATC::String::str_replace(ATC::String::toLower(name), "weightmap", "")));
			}

			void WeightMapNode::postAddNode(Node* newNode)
			{
				std::vector<std::string> parts = ATC::String::explode(" ", newNode->name(), true);

				unsigned int index;
				float weight;
				switch(parts.size())
				{
					case 2:
						m_numVerts = ATC::String::fromString<unsigned int>(parts[1]);
						break;
					case 3:
						index = ATC::String::fromString<unsigned int>(parts[1]);
						weight = ATC::String::fromString<float>(parts[2]);
						m_weights[index] = weight;
				}
			}

			void WeightMapNode::mapId(std::string id)
			{
				//Detect and auto-rename bulge weightmaps since Poser doesn't name them consistently
				// - Local weightmaps need to have the the actor name inserted
				// - Human-readable actor names need to be camelized
				if(id.substr(0,5) == "bulge")
				{
					std::string bulgeName, actorName, jointName;

					//Extract parts of the weightmap name
					std::vector<std::string> parts = ATC::String::explode("_", id);
					switch(parts.size())
					{
						case 2:
							bulgeName = parts[0];
							jointName = parts[1];
							break;
						case 3:
							bulgeName = parts[0];
							actorName = parts[1];
							jointName = parts[2];
							break;
					}

					//A missing actorname means the weightmap is local, so add the parent's actor name
					if(actorName.size() == 0) actorName = dynamic_cast<ActorNode*>(parent())->actorName();

					//Rename "Right Bone" to "rBone" and "Left Bone" to "lBone", space optional
					actorName = ATC::String::str_replace(actorName, "right ", "r");
					actorName = ATC::String::str_replace(actorName, "right", "r");
					actorName = ATC::String::str_replace(actorName, "left ", "l");
					actorName = ATC::String::str_replace(actorName, "left", "l");

					//Rebuild the weightmap name
					id = bulgeName + "_" + actorName + "_" + jointName;
				}

				//Set the weightmap name
				m_mapId = ATC::String::toLower(id);
			}

			std::string WeightMapNode::mapId()
			{
				return m_mapId;
			}

			unsigned int WeightMapNode::count()
			{
				return m_numVerts;
			}

			std::map<unsigned int, float> WeightMapNode::weights()
			{
				return m_weights;
			}

			float WeightMapNode::weight(unsigned int i)
			{
				return (m_weights.find(i) != m_weights.end()) ? m_weights[i] : 0.0f;
			}

			void WeightMapNode::setFrom(WeightMap* map, ATC::Geometry::Mesh* mesh, unsigned int influencePoints)
			{
				//Clear old weights
				clearSubNodes();
				m_weights.clear();

				//Get current mesh group
				ActorNode* actor = dynamic_cast<ActorNode*>(parent());
				std::string actorName = actor->actorName();
				ATC::Geometry::Group* group = mesh->group(actorName);

				//Add count node
				this->addSubNode("numbVerts " + ATC::String::toString<>(group->vertices().size()));

				//Don't need to do anything else if the weightmap is empty
				if(map->size() == 0) return;

				//Set the number of influence points
				map->numPoints(influencePoints);

				//Calculate the weights for all vertices in this group
				for(unsigned int i=0; i<group->vertices().size(); i++)
				{
					//Get the current vertex
					ATC::Geometry::Vertex* curVertex = group->vertex(i);

					//Determine the local index of the vertex in this group
					unsigned int indexLocal = group->groupVertexIndex(curVertex);

					//Get the vertex's weight
					float curWeight = map->getWeight(curVertex->location());

					//Add a node if the weight is greater than zero
					if(curWeight > 0.0f)
					{
						addSubNode("v " + ATC::String::toString<>(indexLocal) + " " + ATC::String::toString<>(curWeight));
					}
				}
			}

			void WeightMapNode::convert(ATC::Geometry::Mesh* original, ATC::Geometry::Mesh* final, unsigned int influencePoints)
			{
				setFrom(root()->compiledWeightMap(mapId()), final, influencePoints);
			}
		}
	}
}
