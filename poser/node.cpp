#define ATC_GRAPHICS_POSER_SRC
#include "node.hpp"
#include "atc/string/utility.hpp"

namespace ATC
{
	namespace Poser
	{
		Node::Node()
		{
			m_tabCount = 0;
			m_hasNodes = false;
		}

		Node::Node(Node* parent)
		{
			m_parent = parent;
			m_tabCount = parent->m_tabCount+1;
			m_hasNodes = false;
		}

		Node::~Node()
		{
			clearSubNodes();
		}

		void Node::clearSubNodes()
		{
			unsigned int i;
			for(i=0;i<m_subNodes.size();i++)
			{
				delete m_subNodes[i];
			}
			m_subNodes.clear();

			hasSubNodes(false);
		}

		void Node::save(std::ostream& outFile)
		{
			unsigned int i;
			std::string tabs;

			for(i=0;i<m_tabCount;i++) tabs += "\t";

			if(name().length() > 0)
			{
				outFile<<tabs<<name()<<std::endl;
			}

			if(hasSubNodes())
			{
				outFile<<tabs<<"{"<<std::endl;

				for(i=0;i<subNodeCount();i++)
				{
					subNode(i)->save(outFile);
				}

				outFile<<tabs<<"}"<<std::endl;
			}
		}

		void Node::load(std::istream& inFile)
		{
			char line[255];
			std::string lineTrimmed;
			inFile.getline(line,255);
			lineTrimmed = String::trim(std::string(line));

			hasSubNodes(true);

			//The root node needs a special case
			if(m_tabCount == 0 && lineTrimmed=="{")
			{
				load(inFile);
				return;
			}

			while(inFile && lineTrimmed!="}")
			{
				if(lineTrimmed.length() > 0)
				{
					if(lineTrimmed!="{")
					{
						Node* newNode = new Node(this);
						newNode->name(lineTrimmed);
						addSubNode(newNode);
					}
					else
					{
						subNode(m_subNodes.size()-1)->load(inFile);
					}
				}

				inFile.getline(line,255);
				lineTrimmed = String::trim(std::string(line));
			}
		}

		Node* Node::subNode(unsigned int i)
		{
			return m_subNodes[i];
		}

		unsigned int Node::subNodeCount()
		{
			return m_subNodes.size();
		}
		
		void Node::addSubNode(Node* newNode)
		{
			if(newNode == NULL)
			{
				newNode = new Node();
			}

			m_subNodes.push_back(newNode);
		}

		void Node::name(std::string name)
		{
			m_name = name;
		}

		std::string Node::name()
		{
			return m_name;
		}

		void Node::hasSubNodes(bool b)
		{
			m_hasNodes = b;
		}

		bool Node::hasSubNodes()
		{
			return m_hasNodes;
		}

		Node* Node::parent()
		{
			return m_parent;
		}

		void Node::clear()
		{
			name("");
			clearSubNodes();
		}
	}
}
