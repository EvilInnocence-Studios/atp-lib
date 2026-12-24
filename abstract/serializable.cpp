#include "serializable.hpp"

namespace ATC
{
	namespace Abstract
	{
		void Serializable::serializeToFile(std::string fileName)
		{
			std::ofstream outFile;
			outFile.open(fileName.c_str(),std::ios::binary);
			serialize(outFile);
			outFile.close();
		}
		
		void Serializable::unSerializeFromFile(std::string fileName)
		{
			std::ifstream inFile;
			inFile.open(fileName.c_str(),std::ios::binary);
			unSerialize(inFile);
			inFile.close();
		}
	}
}
