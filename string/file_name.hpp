#ifndef STRING_FILENAME_H
#define STRING_FILENAME_H

#include <string>
#include <vector>

namespace ATC
{
	namespace String
	{
		class FileName
		{
			public:
				FileName(std::string fullPath, std::string pathDelimiter = "");

				std::string getPath();
				std::string toString();

				std::string fileName;

			private:
				std::vector<std::string> path;
				std::string delimiter;
		};
	}
}

#endif
