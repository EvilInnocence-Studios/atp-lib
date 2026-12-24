#ifndef ATC_CONTAINER_FILE_LIST_H
#define ATC_CONTAINER_FILE_LIST_H

#include <map>
#include <string>
#include <vector>

namespace ATC
{
	namespace Containers
	{
		class FileList
		{
			public:
				typedef std::map<std::string, std::vector<std::string> >::iterator Iterator;

				void addFile(std::string fileName);

				std::vector<std::string> getExtensions();

				void clear();

				std::vector<std::string> getFiles(std::string extension = "");
				unsigned int size(std::string extension = "");

			private:
				std::map<std::string, std::vector<std::string> > m_files;
		};
	}
}

#endif
