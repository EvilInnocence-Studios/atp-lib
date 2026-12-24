#ifndef STRING_TEMPLATE_H
#define STRING_TEMPLATE_H

#include <string>
#include <map>

#include "atc/file/text_file.hpp"

namespace ATC
{
	namespace String
	{
		class Template
		{
			public:
				Template(std::string fileName);
				Template(File::TextFile* inFile);
				
				static std::auto_ptr<Template> create(std::string fileName);
				static std::auto_ptr<Template> create(File::TextFile* inFile);
				
				std::string toString();
				
				std::string& operator[](std::string key){return replacements[key];}
				
			private:
				std::string rawText;
			
				std::map<std::string, std::string> replacements;
		};
	}
}

#endif