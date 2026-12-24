#define ATC_CONTAINERS_SRC
#include "xml_node.hpp"

namespace ATC
{
	namespace Containers
	{
		XMLNode::XMLNode()
		{
		}

		XMLNode::~XMLNode()
		{
			unsigned int i;
			for(i=0;i<m_subNodes.size();i++)
			{
				delete m_subNodes[i];
			}
		}

		void XMLNode::read(std::istream& inFile)
		{
			while(inFile && inFile.get() != '<');

			if(inFile) readStartTag(inFile);
		}

		//Assumption:  the opening '<' has already been read
		void XMLNode::readStartTag(std::istream& inFile)
		{
			char c;
			std::string name;

			c = inFile.get();
			while(inFile && 
		}

		void XMLNode::readAttributes(std::istream& inFile)
		{
		}

		void XMLNode::readSubNodes(std::istream& inFile)
		{
		}

		void XMLNode::readEndTag(std::istream& inFile)
		{
		}

		void XMLNode::write(std::ostream& outFile, unsigned int tabs)
		{
		}

		void XMLNode::writeStartTag(std::ostream& outFile, unsigned int tabs = 0)
		{
		}

		void XMLNode::writeAttributes(std::ostream& outFile, unsigned int tabs = 0)
		{
		}

		void XMLNode::writeSubNodes(std::ostream& outFile, unsigned int tabs = 0)
		{
		}

		void XMLNode::writeEndTag(std::ostream& outFile, unsigned int tabs = 0)
		{
		}
	}
}

