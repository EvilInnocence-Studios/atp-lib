#ifndef POSER_FIGURE_NODE_H
#define POSER_FIGURE_NODE_H

#include "../node.hpp"
#include "material.hpp"

#include "atc/alchemy/rigging/skinweights.hpp"

#include <map>
#include <vector>
#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class FigureNode : public Node
			{
				public:
					typedef std::set<std::string> BoneList;

					struct BoneInfo
					{
						BoneList children;
						std::string parent;
						Node* addChildNodes[2];
						Node* weldNodes[2];

						template<class Archive>
						void serialize(Archive & ar, const unsigned int version)
						{
							ar & children;
							ar & parent;
							ar & addChildNodes;
							ar & weldNodes;
						}
					};

					FigureNode();
					FigureNode(Node* parent, std::string name = "");

					MaterialNode* material(std::string name);
					MaterialList& materials();
					std::set<std::string> materialNames();
					void clearMaterials();
					void deleteMaterial(std::string name);
					MaterialNode* addMaterial(std::string name);

					FigureNode* addNewBone(std::string child, std::string parent);

					FigureNode* setSkinWeights(ATC::Alchemy::Rigging::SkinWeights* skinWeights);

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

					BoneList getChildBones(std::string boneName);
					std::string getParentBone(std::string boneName);
					void deleteBone(std::string boneName);

				private:
					MaterialContainer m_materials;
					std::map<std::string, BoneInfo> m_bones;
			};
		}
	}
}

#endif
