#ifndef POSER_NODE_LIST_H
#define POSER_NODE_LIST_H

#include <set>
#include <string>

namespace ATC
{
	namespace Poser
	{
		class Node;

		namespace Nodes
		{
			class RootNode;
		}

		class NodeList : public std::set<Node*>
		{
			public:
				NodeList();

				NodeList clearSubNodes();
				void remove();
				NodeList deleteSubNode(unsigned int index);
				NodeList deleteSubNode(std::string name);

				NodeList createNode(std::string name);
				NodeList createDefaultNode(std::string name);

				NodeList subNode(unsigned int i);
				NodeList subNode(std::string name);
				NodeList subNodes();

				NodeList find(std::string name, bool recursive = false);
				NodeList findAll(std::string name, bool recursive = false);
				NodeList findPath(std::string path);

				NodeList addSubNode(std::string name);

				NodeList name(std::string name);

				NodeList clear();

				NodeList parent();
				NodeList root();
				NodeList root(Nodes::RootNode* r);
		};
	}
}

#endif
