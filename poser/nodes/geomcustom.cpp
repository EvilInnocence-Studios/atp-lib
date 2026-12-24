#include "geomcustom.hpp"

#include <iostream>
#include <fstream>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			void GeomCustomNode::saveGeometry(std::string fileName)
			{
				std::ofstream outFile(fileName.c_str());

				unsigned int i = 0;
				while(i<subNodeCount() && subNode(i)->name().find("numb") != std::string::npos) i++;
				for(; i<subNodeCount(); i++)
				{
					outFile << subNode(i)->name() <<std::endl;
				}
				outFile.close();
			}
		}
	}
}
