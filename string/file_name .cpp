#include "file_name.hpp"
#include "utility.hpp"

namespace ATC
{
	namespace String
	{
		FileName::FileName(std::string fullPath, std::string pathDelimiter)
		{
			if(pathDelimiter.length()==0)
			{
				delimiter = (fullPath.find("/")!=std::string::npos) ? "/" : "\\";
			}
			else
			{
				delimiter = pathDelimiter;
			}

			path = explode(delimiter,fullPath);
			fileName = path[path.size()-1];

			path.pop_back();
		}

		std::string FileName::getPath()
		{
			return implode(delimiter,path);
		}

		std::string FileName::toString()
		{
			return getPath()+delimiter+fileName;
		}
	}
}