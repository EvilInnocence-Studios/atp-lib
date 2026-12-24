#include "node.hpp"
#include "atc/string/utility.hpp"
#include "atc/atc.hpp"
#include "atc/file.hpp"
#include "atc/logging.hpp"

#include <algorithm>
#include <iterator>
#include <iostream>
#include <fstream>

#include "boost/interprocess/sync/named_mutex.hpp"

namespace ATC
{
	namespace Poser
	{
		Node::Node()
		{
			m_tabCount = 0;
			m_hasNodes = false;
		}

		Node::Node(Node* parent, std::string name)
		{
			m_parent = parent;
			m_root = parent->root();
			m_name = name;
			m_tabCount = parent->m_tabCount+1;
			m_hasNodes = false;
		}

		Node::~Node()
		{
			clearSubNodes();
		}

		void Node::clearSubNodes()
		{
			int numNodes = m_subNodes.size();
			#pragma omp parallel for
			for(int i=0;i<numNodes;i++)
			{
				try {
					delete m_subNodes[i];
				}
				catch(...) {
					LOG_ERROR("Unknown error deleting poser node");
				}
			}
			m_subNodes.clear();

			hasSubNodes(false);
		}

		void Node::remove()
		{
			if(parent() == NULL) return;
			parent()->deleteSubNode(this);
		}

		Node* Node::deleteSubNode(unsigned int index, bool returnNode)
		{
			Node* deletedNode = m_subNodes[index];
			m_subNodes.erase(m_subNodes.begin() + index);
			if(!returnNode) delete deletedNode;
			postDeleteNode(deletedNode);

			return returnNode ? deletedNode : NULL;
		}

		Node* Node::deleteSubNode(Node* node, bool returnNode)
		{
			if(node == NULL) return NULL;

			unsigned int i;
			for(i=0;i<m_subNodes.size();i++)
			{
				if(m_subNodes[i] == node)
				{
					return deleteSubNode(i, returnNode);
				}
			}

			return NULL;
		}

		Node* Node::deleteSubNode(std::string name, bool returnNode)
		{
			return deleteSubNode(find(name), returnNode);
		}

		void Node::postDeleteNode(Node* deletedNode)
		{
			//Override in subclasses to handle cleanup
			//Node: deletedNode has already been deallocated.
		}

		void Node::saveToFile(std::string fileName)
		{
			std::string ext = ATC::File::extension(fileName);

			ATC::File::createDirectory(fileName);

			std::stringstream str;
			save(&str);

			if(ext[2] == 'z')
			{
				ATC::File::Gzip::compress(fileName,str.str());
			}
			else
			{
				boost::interprocess::named_mutex mutex(boost::interprocess::open_or_create,"ATC_Filesystem");
				mutex.lock();
					std::auto_ptr<std::ofstream> outFile(new std::ofstream());
					outFile->open(fileName.c_str());
					(*outFile) << str.str();
					outFile->close();
				mutex.unlock();
			}
		}
		
		bool Node::loadFromFile(std::string fileName)
		{
			std::string ext = ATC::File::extension(fileName);

			if(ext[2] == 'z')
			{
				std::string tempFile = ATC::File::fullPath("temp.cr2");
				ATC::File::Gzip::decompress(fileName, tempFile);
				fileName = tempFile;
			}

			std::ifstream inFile;
			inFile.clear();
			inFile.open(fileName.c_str());
			if(!inFile.good()) return false;
			load(&inFile);
			inFile.close();
			return true;
		}

		void Node::save(std::ostream* outFile)
		{
			unsigned int i;
			std::string tabs;

			for(i=0;i<m_tabCount;i++) tabs += "\t";

			if(name().length() > 0)
			{
				(*outFile)<<tabs<<name()<<"\n";
			}

			if(hasSubNodes())
			{
				(*outFile)<<tabs<<"{"<<"\n";

				for(i=0;i<subNodeCount();i++)
				{
					subNode(i)->save(outFile);
				}

				(*outFile)<<tabs<<"}"<<"\n";
			}
		}

		void Node::load(std::istream* inFile)
		{
			char line[255];
			std::string lineTrimmed;
			inFile->getline(line,255);
			lineTrimmed = String::trim(std::string(line));

			hasSubNodes(true);

			//The root node needs a special case
			if(m_tabCount == 0 && lineTrimmed=="{")
			{
				load(inFile);
				return;
			}

			unsigned int size = lineTrimmed.length();
			while(inFile && (size==0 || lineTrimmed[0] != '}'))
			{
				if(size > 0)
				{
					if(lineTrimmed[0]!='{')
					{
						addSubNode(lineTrimmed);
					}
					else
					{
						subNode(m_subNodes.size()-1)->load(inFile);
					}
				}

				inFile->getline(line,255);
				lineTrimmed = String::trim(std::string(line));
				size = lineTrimmed.length();
			}
		}

		Node* Node::addSubNode(std::string name, Node* beforeNode, bool ifNotExists)
		{
			if(ifNotExists)
			{
				Node* n = find(name);
				if(n != NULL) return n;
			}

			//Abort if no name was passed in
			if(name.length() == 0) return NULL;

			return addSubNode(createNode(name),beforeNode);
		}

		Node* Node::createNode(std::string name)
		{
			//Override this function in derived classes to implement custom node creation logic
			return createDefaultNode(name);
		}

		Node* Node::createDefaultNode(std::string name)
		{
			return new Node(this,name);
		}

		Node* Node::subNode(unsigned int i)
		{
			return m_subNodes[i];
		}

		Node* Node::subNode(std::string name, bool exactMatch)
		{
			for(unsigned int i=0;i<subNodeCount();i++)
			{
				std::string nodeNameUpper, nameUpper;
				switch(exactMatch)
				{
					case false:
						nodeNameUpper = ATC::String::toUpper(subNode(i)->name());
						nameUpper = ATC::String::toUpper(name);
						if(nodeNameUpper.find(nameUpper) != std::string::npos) return subNode(i);
						break;
					case true:
						if(subNode(i)->name() == name) return subNode(i);
						break;
				}
			}

			return NULL;
		}

		std::vector<Node*> Node::subNodes()
		{
			return m_subNodes;
		}

		Node* Node::find(std::string name, bool recursive)
		{
			Node* n;

			n = subNode(name);
			if(n != NULL || !recursive) return n;

			for(unsigned int i=0;i<subNodeCount();i++)
			{
				n = subNode(i)->find(name,recursive);
				if(n != NULL) return n;
			}

			return NULL;
		}

		NodeList Node::findAll(std::string name, bool recursive)
		{
			NodeList foundNodes;

			std::string nameUpper = ATC::String::toUpper(name);
			FOREACH(m_subNodes,curNode)
			{
				std::string nodeNameUpper = ATC::String::toUpper((*curNode)->name());
				if(nodeNameUpper.find(nameUpper) != std::string::npos)
				{
					foundNodes.insert((*curNode));
				}

				if(recursive)
				{
					NodeList foundSubNodes = (*curNode)->findAll(name,recursive);
					foundNodes.insert(foundSubNodes.begin(),foundSubNodes.end());
				}
			}

			return foundNodes;
		}

		NodeList Node::findPath(std::string path)
		{
			NodeList foundNodes;
			std::vector<std::string> pathParts = ATC::String::explode(">", path);

			foundNodes.insert(this);
			FOREACH(pathParts, name)
			{
				foundNodes = foundNodes.findAll(ATC::String::trim(*name), false);
			}

			return foundNodes;
		}

		unsigned int Node::subNodeCount()
		{
			return m_subNodes.size();
		}

		Node* Node::copyNode(Node* srcNode)
		{
			//Create a copy of the node
			ATC::Poser::Node* newNode = createNode(srcNode->name());

			//Recursively copy the subnodes and add them to the copy of the original new node
			for(unsigned int i=0; i<srcNode->subNodeCount(); i++)
			{
				newNode->addSubNode(srcNode->subNode(i),NULL,true);
			}

			return newNode;
		}
		
		Node* Node::addSubNode(Node* newNode, Node* beforeNode, bool createCopy)
		{
			//Abort if no node was passed in
			if(newNode == NULL) return NULL;

			if(createCopy) newNode = copyNode(newNode);

			if(beforeNode == NULL)
			{
				//Just add the new node to the end
				m_subNodes.push_back(newNode);
			}
			else
			{
				//Find the insertion point
				std::vector<Node*>::iterator iter = m_subNodes.begin();
				while(iter != m_subNodes.end() && (*iter) != beforeNode) iter++;

				//Insert the new node
				if(iter == m_subNodes.end())
				{
					m_subNodes.push_back(newNode);
				}
				else
				{
					m_subNodes.insert(iter,newNode);
				}
			}
			hasSubNodes(true);

			postAddNode(newNode);

			return newNode;
		}

		void Node::postAddNode(Node* newNode)
		{
			//Override in sub-classes to add indices, etc.
		}

		Node* Node::name(std::string name)
		{
			m_name = name;
			return this;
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

		Nodes::RootNode* Node::root()
		{
			return m_root;
		}

		void Node::root(Nodes::RootNode* r)
		{
			m_root = r;
		}

		void Node::clear()
		{
			name("");
			clearSubNodes();
		}
	}
}
