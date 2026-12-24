#include "figure.hpp"
#include "root.hpp"
#include "atc/string.hpp"
#include "atc/atc.hpp"
#include "atc/alchemy/rigging/skinweights.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			FigureNode::FigureNode() : Node(), m_materials(this)
			{
			}

			FigureNode::FigureNode(Node* parent, std::string name) : Node(parent,name), m_materials(this)
			{
			}

			FigureNode::BoneList FigureNode::getChildBones(std::string boneName)
			{
				return m_bones[boneName].children;
			}

			std::string FigureNode::getParentBone(std::string boneName)
			{
				return m_bones[boneName].parent;
			}

			void FigureNode::deleteBone(std::string boneName)
			{
				BoneInfo info = m_bones[boneName];

				deleteSubNode(info.addChildNodes[0]);
				deleteSubNode(info.addChildNodes[1]);
				deleteSubNode(info.weldNodes[0]);
				deleteSubNode(info.weldNodes[1]);

				m_bones[getParentBone(boneName)].children.erase(boneName);

				m_bones.erase(boneName);
			}

			MaterialNode* FigureNode::material(std::string name)
			{
				return m_materials.material(name);
			}

			MaterialList& FigureNode::materials()
			{
				return m_materials.materials();
			}

			std::set<std::string> FigureNode::materialNames()
			{
				return m_materials.materialNames();
			}

			void FigureNode::clearMaterials()
			{
				m_materials.clearMaterials();
			}

			void FigureNode::deleteMaterial(std::string name)
			{
				m_materials.deleteMaterial(name);
			}

			MaterialNode* FigureNode::addMaterial(std::string name)
			{
				return m_materials.addMaterial(name);
			}

			FigureNode* FigureNode::addNewBone(std::string child, std::string parent)
			{
				//Make sure file number is attached
				std::string fileNum = ":" + ATC::String::toString<>(root()->fileNumber());
				if(child.find(":") == std::string::npos) child += fileNum;
				if(parent.find(":") == std::string::npos) parent += fileNum;

				//Add weld lines
				ATC::Poser::Node* weldInsertionNode = find("allowsBending");
				addSubNode("weld " + child,weldInsertionNode);
				addSubNode("\t" + parent,weldInsertionNode);

				//Add child lines
				ATC::Poser::Node* hierarchyInsertionNode = find("displayOn");
				addSubNode("addChild " + child,hierarchyInsertionNode);
				addSubNode("\t" + parent,hierarchyInsertionNode);

				return this;
			}

			FigureNode* FigureNode::setSkinWeights(ATC::Alchemy::Rigging::SkinWeights* skinWeights)
			{
				//Update the skin type
				addSubNode("skinType", NULL, true);
				find("skinType")->name("skinType 1");

				//Create the skinWeight node and subnodes
				ATC::Poser::Node* skinWeightNode = addSubNode("skinWeights", NULL, true);
				skinWeightNode->clear();
				skinWeightNode->addSubNode("numbVerts " + ATC::String::toString<>(skinWeights->getVertexCount()));
				ATC::Poser::Node* weightListNode = skinWeightNode->addSubNode("vertexWeights");

				//TODO:  Get the bone index mapping: skinWeightIndex -> poserIndex
				std::map<unsigned int, unsigned int> boneIndexMapping;
				std::vector<ActorNode*> actors = this->root()->actorsInOrder();
				for(unsigned poserIndex=0; poserIndex<actors.size(); poserIndex++)
				{
					ActorNode* actor = actors[poserIndex];
					std::string actorName = actor->actorName();
					unsigned int skinWeightIndex = skinWeights->getBoneIndex(actorName);
					boneIndexMapping[skinWeightIndex] = poserIndex;
				}

				for(unsigned int i=0; i<skinWeights->getVertexCount(); i++)
				{
					ATC::Alchemy::Rigging::VertexWeights weights = skinWeights->getVertexWeights(i);

					std::string text = ATC::String::toString<>(weights.size());
					FOREACH(weights, weight)
					{
						unsigned int boneIndex = boneIndexMapping[weight->first];
						float weightAmt = weight->second;
						text += " " + ATC::String::toString<>(boneIndex) + " " + ATC::String::toString<>(weightAmt);
						weightListNode->addSubNode(text);
					}
				}

				return this;
			}

			Node* FigureNode::createNode(std::string name)
			{
				return name.find("material ") != std::string::npos
					? dynamic_cast<Node*>(addMaterial(name))
					: createDefaultNode(name);
			}

			void FigureNode::postAddNode(Node* newNode)
			{
				std::string name = newNode->name();

				static Node* addChildNodePending = NULL;
				static Node* weldNodePending = NULL;

				if(name.find("addChild ") != std::string::npos)
				{
					addChildNodePending = newNode;
				}
				else if(addChildNodePending != NULL)
				{
					using namespace ATC::String;

					std::string parentBoneName = trim(str_replace(explode(":",name)[0],"addChild ",""));
					std::string childBoneName = trim(str_replace(explode(":",addChildNodePending->name())[0],"addChild ",""));

					m_bones[parentBoneName].children.insert(childBoneName);
					m_bones[childBoneName].parent = parentBoneName;
					m_bones[childBoneName].addChildNodes[0] = addChildNodePending;
					m_bones[childBoneName].addChildNodes[1] = newNode;

					addChildNodePending = NULL;
				}
				else if(name.find("weld ") != std::string::npos)
				{
					weldNodePending = newNode;
				}
				else if(weldNodePending != NULL)
				{
					using namespace ATC::String;

					std::string parentBoneName = trim(str_replace(explode(":",name)[0],"weld ",""));
					std::string childBoneName = trim(str_replace(explode(":",weldNodePending->name())[0],"weld ",""));

					m_bones[childBoneName].weldNodes[0] = weldNodePending;
					m_bones[childBoneName].weldNodes[1] = newNode;

					weldNodePending = NULL;
				}
			}
		}
	}
}
