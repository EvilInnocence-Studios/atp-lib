#ifndef ATC_ABSTRACT_SAVABLE
#define ATC_ABSTRACT_SAVABLE

#include <iostream>
#include <fstream>
#include <string>

namespace ATC
{
	namespace Abstract
	{
		class Savable
		{
			public:
				virtual void saveToFile(std::string fileName);
				virtual void loadFromFile(std::string fileName);
				
				virtual void save(std::ostream& outFile) = 0;
				virtual void load(std::istream& inFile) = 0;
		};
	}
}

#endif
