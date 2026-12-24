#include "template.hpp"
#include "atc/string/utility.hpp"

namespace ATC
{
	namespace String
	{
		Template::Template(std::string fileName)
		{
			rawText = File::TextFile::create(fileName)->toString();
		}
		
		Template::Template(File::TextFile* inFile)
		{
			rawText = inFile->toString();
		}
		
		std::auto_ptr<Template> Template::create(std::string fileName)
		{
			std::auto_ptr<Template> t(new Template(fileName));
			return t;
		}
		
		std::auto_ptr<Template> Template::create(File::TextFile* inFile)
		{
			std::auto_ptr<Template> t(new Template(inFile));
			return t;
		}
		
		std::string Template::toString()
		{
			std::string compiledText = rawText;
			
			std::map<std::string, std::string>::iterator current;
			
			for(current = replacements.begin(); current != replacements.end(); current++)
			{
				compiledText = str_replace(current->first,current->second,compiledText);
			}
			
			return compiledText;
		}
	}
}
