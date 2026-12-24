#ifndef POSER_GROUPS_NODE_H
#define POSER_GROUPS_NODE_H

#include "../node.hpp"

#include <map>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class GroupsNode : public Node
			{
				public:
					GroupsNode() : Node(){};
					GroupsNode(Node* parent, std::string name = "") : Node(parent,name){};

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

					GroupsNode* group(std::string name, bool createNode = false);
					Node* parameter(std::string name, bool createNode = false);

					bool hasGroup(std::string name);
					bool hasParameter(std::string name);

				private:
					std::map<std::string, GroupsNode*> m_groups;
					std::map<std::string, Node*> m_parameters;
			};
		}
	}
}

#endif
