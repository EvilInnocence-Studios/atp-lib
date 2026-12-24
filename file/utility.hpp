#ifndef file_utility_h
#define file_utility_h

#include <string>
#include <vector>
#include <set>

#include <boost/iostreams/filtering_stream.hpp>

namespace ATC
{
	namespace File
	{
		std::string currentDirectory();
		void setWorkingDirectory(std::string dir);
		std::string fullPath(std::string fileNameRelative);
		std::string relativePath(std::string fileNameFull);

		std::string fileName(std::string fileNameFull);
		std::string dirName(std::string fileNameFull);
		std::string extension(std::string fileName);

		void createDirectory(std::string fileNameFull);

		std::string getContents(std::string fileNameFull);
		void writeContents(std::string fileNameFull, std::string contents);

		std::string pathDelimiter(std::string path);

		void download(std::string host, std::string url, std::string fileName);

		void copy(std::string src, std::string dest);

		namespace Gzip
		{
			void decompress(std::string fileName, std::string newFile);
			void compress(std::string fileName, std::string content);
		}
		
		namespace Zip
		{
			void decompress(std::string fileName, std::string newFile);
			void compress(std::string fileName, std::string content);
		}

		enum ListOptions
		{
			ShowFiles			= 0x01,
			ShowDirectories		= 0x02,
			Recursive			= 0x04,
			FullPaths			= 0x08,
			LowerCase			= 0x10
		};



		std::set<std::string> fileList(std::string path, int flags = (ShowFiles | FullPaths));
	}
}

#endif