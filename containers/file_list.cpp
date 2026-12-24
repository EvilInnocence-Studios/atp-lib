#include "file_list.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Containers
	{
		void FileList::addFile(std::string fileName)
		{
			m_files[ATC::String::fileExtension(fileName)].push_back(fileName);
		}

		std::vector<std::string> FileList::getExtensions()
		{
			std::vector<std::string> extensions;

			Iterator iter;
			for(iter = m_files.begin(); iter != m_files.end();iter++)
			{
				extensions.push_back(iter->first);
			}

			return extensions;
		}

		void FileList::clear()
		{
			m_files.clear();
		}

		std::vector<std::string> FileList::getFiles(std::string extension)
		{
			if(extension != "") return m_files[extension];

			std::vector<std::string> allFiles;
			Iterator iter;
			for(iter = m_files.begin(); iter != m_files.end();iter++)
			{
				unsigned int i;
				for(i=0;i<iter->second.size();i++)
				{
					allFiles.push_back(iter->second[i]);
				}
			}

			return allFiles;
		}

		unsigned int FileList::size(std::string extension)
		{
			if(extension != "") return (unsigned int)m_files[extension].size();

			unsigned int count = 0;
			Iterator iter;
			for(iter = m_files.begin();iter != m_files.end();iter++)
			{
				count += (unsigned int)iter->second.size();
			}
			return count;
		}
	}
}