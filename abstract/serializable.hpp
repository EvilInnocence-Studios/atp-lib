#ifndef ATC_ABSTRACT_SERIALIZABLE
#define ATC_ABSTRACT_SERIALIZABLE

#include <iostream>
#include <fstream>
#include <string>

namespace ATC
{
	namespace Abstract
	{
		class Serializable
		{
			public:
				virtual void serializeToFile(std::string fileName);
				virtual void unSerializeFromFile(std::string fileName);
				
				virtual void serialize(std::ostream& outFile) = 0;
				virtual void unSerialize(std::istream& inFile) = 0;
		};
	}
}

#endif
