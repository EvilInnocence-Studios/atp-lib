#include "prop.hpp"
#include "geomcustom.hpp"
#include "atc/string.hpp"
#include "atc/poser.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			//---PropStubNode---//
			PropStubNode::PropStubNode()
			{
				m_geomCustomNode = NULL;
			}

			PropStubNode::PropStubNode(ATC::Poser::Node* parent,std::string name) : Node(parent,name)
			{
				m_geomCustomNode = NULL;
			}

			void PropStubNode::extractObject(std::string fileName)
			{
				if(!hasCustomGeometry()) return;

				m_geomCustomNode->saveGeometry(fileName);

				clearSubNodes();
				addSubNode("storageOffset 0 0.3487 0");
				addSubNode("objFileGeom 0 0 \"" + ATC::Poser::relativePath(fileName) + "\"");

				m_geomCustomNode = NULL;
			}

			bool PropStubNode::hasCustomGeometry()
			{
				return m_geomCustomNode != NULL;
			}

			Node* PropStubNode::createNode(std::string name)
			{
				return name.find("geomCustom") != std::string::npos
					? dynamic_cast<Node*>(new GeomCustomNode(this,name))
					: createDefaultNode(name);
			}

			void PropStubNode::postAddNode(Node* newNode)
			{
				if(newNode->name().find("geomCustom") != std::string::npos)
				{
					m_geomCustomNode = dynamic_cast<GeomCustomNode*>(newNode);
				}
			}

			//---PropNode---//
			PropNode::PropNode() : ActorNode(), m_materials(this)
			{
			}

			PropNode::PropNode(ATC::Poser::Node* parent,std::string name) : ActorNode(parent,name), m_materials(this)
			{
			}

			Node* PropNode::createNode(std::string name)
			{
				return name.find("material ") != std::string::npos
					? dynamic_cast<Node*>(addMaterial(name))
					: ActorNode::createNode(name);
			}

			MaterialNode* PropNode::material(std::string name)
			{
				return m_materials.material(name);
			}

			MaterialList& PropNode::materials()
			{
				return m_materials.materials();
			}

			std::set<std::string> PropNode::materialNames()
			{
				return m_materials.materialNames();
			}

			void PropNode::clearMaterials()
			{
				m_materials.clearMaterials();
			}

			void PropNode::deleteMaterial(std::string name)
			{
				m_materials.deleteMaterial(name);
			}

			MaterialNode* PropNode::addMaterial(std::string name)
			{
				return m_materials.addMaterial(name);
			}
		}
	}
}
