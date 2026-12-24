#ifndef POSER_BASE_NODE_H
#define POSER_BASE_NODE_H

#include "atc/poser/node_list.hpp"

#include <vector>
#include <string>
#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class RootNode;
		}

		class Node
		{
			public:
				Node();
				Node(Node* parent, std::string name = "");
				virtual ~Node();

				void clearSubNodes();
				void remove();
				Node* deleteSubNode(unsigned int index, bool returnNode = false);
				Node* deleteSubNode(Node* node, bool returnNode = false);
				Node* deleteSubNode(std::string name, bool returnNode = false);
				virtual void postDeleteNode(Node* deletedNode);

				void saveToFile(std::string fileName);
				bool loadFromFile(std::string fileName);
				void save(std::ostream* outFile);
				void load(std::istream* inFile);

				virtual Node* createNode(std::string name);
				Node* createDefaultNode(std::string name);

				Node* subNode(unsigned int i);
				Node* subNode(std::string name, bool exactMatch = false);
				std::vector<Node*> subNodes();

				Node* find(std::string name, bool recursive = false);
				NodeList findAll(std::string name, bool recursive = false);
				NodeList findPath(std::string path);

				unsigned int subNodeCount();
				
				Node* addSubNode(Node* newNode, Node* beforeNode = NULL, bool createCopy = false);
				Node* addSubNode(std::string name, Node* beforeNode = NULL, bool ifNotExists = false);
				Node* copyNode(Node* srcNode);
				virtual void postAddNode(Node* newNode);

				Node* name(std::string name);
				std::string name();

				void hasSubNodes(bool b);
				bool hasSubNodes();

				void clear();

				Node* parent();
				Nodes::RootNode* root();
				void root(Nodes::RootNode* r);

			private:
				std::vector<Node*> m_subNodes;
				bool m_hasNodes;
				std::string m_name;
				Node* m_parent;
				Nodes::RootNode* m_root;

				unsigned int m_tabCount;
		};
	}
}

#endif
