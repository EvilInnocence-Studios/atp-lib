#include "material.hpp"

#include <set>

#include "atc/string.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			//---MaterialNode---//
			MaterialNode::MaterialNode() : Node()
			{
			}

			MaterialNode::MaterialNode(Node* parent, std::string name) : Node(parent,name)
			{
			}

			MaterialNode::MapList MaterialNode::maps()
			{
				return m_maps;
			}

			Node* MaterialNode::map(std::string mapName)
			{
				return (m_maps.find(mapName) != m_maps.end()) ? m_maps[mapName] : NULL;
			}

			Node* MaterialNode::shaderTree()
			{
				return m_shaderTreeNode;
			}

			void MaterialNode::postAddNode(Node* newNode)
			{
				//Define basic texture maps
				static std::set<std::string> mapNames;
				if(mapNames.size() == 0)
				{
					mapNames.insert("textureMap");
					mapNames.insert("bumpMap");
					mapNames.insert("reflectionMap");
					mapNames.insert("transparencyMap");
				}

				std::string name = newNode->name();
				std::string mapName = ATC::String::explode(" ",name)[0];

				//basic map slots
				if(mapNames.find(mapName) != mapNames.end())
				{
					m_maps[mapName] = newNode;
				}
				//shader tree node
				else if(name == "shaderTree")
				{
					m_shaderTreeNode = newNode;
				}
			}

			//---MaterialContainer---//
			MaterialContainer::MaterialContainer(Node* thisNode)
			{
				m_thisNode = thisNode;
			}

			MaterialNode* MaterialContainer::addMaterial(std::string name)
			{
				using namespace ATC::String;
				std::string matName = str_replace(trim(name),"material ","");
				m_materials[matName] = new MaterialNode(m_thisNode,name);
				return m_materials[matName];
			}

			MaterialNode* MaterialContainer::material(std::string name)
			{
				return m_materials[name];
			}

			MaterialList& MaterialContainer::materials()
			{
				return m_materials;
			}

			std::set<std::string> MaterialContainer::materialNames()
			{
				std::set<std::string> names;

				FOREACH(m_materials,iter)
				{
					names.insert(iter->first);
				}

				return names;
			}

			void MaterialContainer::clearMaterials()
			{
				MaterialList mats = materials();
				FOREACH(mats,material)
				{
					m_thisNode->deleteSubNode(material->second);
				}
				m_materials.clear();
			}

			void MaterialContainer::deleteMaterial(std::string name)
			{
				if(m_materials.find(name) != m_materials.end())
				{
					m_thisNode->deleteSubNode(material(name));
					m_materials.erase(name);
				}
			}

		}
	}
}
