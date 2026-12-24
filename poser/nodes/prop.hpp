#ifndef POSER_PROP_NODE_H
#define POSER_PROP_NODE_H

#include "../node.hpp"
#include "geomcustom.hpp"
#include "material.hpp"
#include "actor.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class PropStubNode : public Node
			{
				public:
					PropStubNode();
					PropStubNode(Node* parent, std::string name = "");

					void extractObject(std::string fileName);

					bool hasCustomGeometry();

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

				private:
					GeomCustomNode* m_geomCustomNode;
			};

			class PropNode : public ActorNode
			{
				public:
					PropNode();
					PropNode(Node* parent, std::string name = "");

					MaterialNode* material(std::string name);
					MaterialList& materials();
					std::set<std::string> materialNames();
					void clearMaterials();
					void deleteMaterial(std::string name);
					MaterialNode* addMaterial(std::string name);

					Node* createNode(std::string name);

				private:
					MaterialContainer m_materials;
			};
		}
	}
}

#endif
