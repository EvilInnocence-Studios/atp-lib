#include "node.hpp"

#include "atc/atc.hpp"
#include "node.hpp"
#include "nodes/root.hpp"

namespace ATC
{
	namespace Poser
	{
		NodeList::NodeList()
		{
		}

		NodeList NodeList::clearSubNodes()
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->clearSubNodes();
			}

			return *this;
		}

		void NodeList::remove()
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->remove();
			}
		}

		NodeList NodeList::deleteSubNode(unsigned int index)
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->deleteSubNode(index);
			}

			return *this;
		}

		NodeList NodeList::deleteSubNode(std::string name)
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->deleteSubNode(name);
			}

			return *this;
		}

		NodeList NodeList::createNode(std::string name)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->createNode(name));
			}

			return newNodes;
		}

		NodeList NodeList::createDefaultNode(std::string name)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->createDefaultNode(name));
			}

			return newNodes;
		}

		NodeList NodeList::subNode(unsigned int i)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->subNode(i));
			}

			return newNodes;
		}

		NodeList NodeList::subNode(std::string name)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->subNode(name));
			}

			return newNodes;
		}

		NodeList NodeList::subNodes()
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				std::vector<Node*> subNodes = (*node)->subNodes();
				newNodes.insert(subNodes.begin(), subNodes.end());
			}

			return newNodes;
		}

		NodeList NodeList::find(std::string name, bool recursive)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->find(name, recursive));
			}

			return newNodes;
		}

		NodeList NodeList::findAll(std::string name, bool recursive)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				NodeList foundNodes = (*node)->findAll(name, recursive);
				newNodes.insert(foundNodes.begin(), foundNodes.end());
			}

			return newNodes;
		}

		NodeList NodeList::findPath(std::string name)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				NodeList foundNodes = (*node)->findPath(name);
				newNodes.insert(foundNodes.begin(), foundNodes.end());
			}

			return newNodes;
		}

		NodeList NodeList::addSubNode(std::string name)
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->addSubNode(name));
			}

			return newNodes;
		}

		NodeList NodeList::name(std::string name)
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->name(name);
			}

			return *this;
		}

		NodeList NodeList::clear()
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->clear();
			}

			return *this;
		}

		NodeList NodeList::parent()
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->parent());
			}

			return newNodes;
		}

		NodeList NodeList::root()
		{
			NodeList& nodes = *this;
			NodeList newNodes;
			FOREACH(nodes, node)
			{
				newNodes.insert((*node)->root());
			}

			return newNodes;
		}

		NodeList NodeList::root(Nodes::RootNode* r)
		{
			NodeList& nodes = *this;
			FOREACH(nodes, node)
			{
				(*node)->root(r);
			}

			return *this;
		}
	}
}
