#ifndef ATC_CONTAINER_XML_NODE_H
#define ATC_CONTAINER_XML_NODE_H

#ifndef ATC_CONTAINERS_LIB_INC
	#define ATC_CONTAINERS_LIB_INC
	#ifndef ATC_CONTAINERS_SRC
		#pragma comment(lib,"Containers.lib")
	#endif
#endif

#include <map>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>

namespace ATC
{
	namespace Containers
	{
		class XMLNode
		{
			public:
				XMLNode();
				~XMLNode();

				void read(std::istream& inFile);
				void write(std::ostream& outFile, unsigned int tabs = 0);

			private:
				void readStartTag(std::istream& inFile);
				void readAttributes(std::istream& inFile);
				void readSubNodes(std::istream& inFile);
				void readEndTag(std::istream& inFile);

				void writeStartTag(std::ostream& outFile, unsigned int tabs = 0);
				void writeAttributes(std::ostream& outFile, unsigned int tabs = 0);
				void writeSubNodes(std::ostream& outFile, unsigned int tabs = 0);
				void writeEndTag(std::ostream& outFile, unsigned int tabs = 0);

				std::string m_name;
				std::map<std::string, std::string> m_attributes;
				std::vector<XMLNode*> m_subNodes;
		};
	}
}

#endif
