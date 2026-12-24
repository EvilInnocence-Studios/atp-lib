#include "savable.hpp"

namespace ATC
{
	namespace Abstract
	{
		void Savable::saveToFile(std::string fileName)
		{
			std::ofstream outFile;
			outFile.open(fileName.c_str());
			save(outFile);
			outFile.close();
		}
		
		void Savable::loadFromFile(std::string fileName)
		{
			std::ifstream inFile;
			inFile.open(fileName.c_str());
			load(inFile);
			inFile.close();
		}
	}
}
