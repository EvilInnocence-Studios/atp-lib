#ifndef POSER_MATERIAL_NODE_H
#define POSER_MATERIAL_NODE_H

#include "../node.hpp"

#include <map>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes{class MaterialNode;}
		typedef std::map<std::string, ATC::Poser::Nodes::MaterialNode*> MaterialList;

		namespace Nodes
		{
			class MaterialNode : public Node
			{
				public:
					typedef std::map<std::string,Node*> MapList;

					MaterialNode();
					MaterialNode(Node* parent, std::string name = "");

					MapList maps();
					Node* map(std::string mapName);

					Node* shaderTree();

					void postAddNode(Node* newNode);

				private:
					MapList m_maps;
					Node* m_shaderTreeNode;
			};

			//  NOTE:  This class is to be used _ONLY_ as a member of a Poser Node class
			class MaterialContainer
			{
				public:
					MaterialContainer(Node* thisNode);

					MaterialNode* material(std::string name);
					MaterialList& materials();
					std::set<std::string> materialNames();
					void clearMaterials();
					void deleteMaterial(std::string name);
					MaterialNode* addMaterial(std::string name);

				private:
					Node* m_thisNode;
					MaterialList m_materials;
			};
		}
	}
}

#endif
