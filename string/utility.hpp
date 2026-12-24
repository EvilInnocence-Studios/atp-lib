#ifndef STRING_UTILITY
#define STRING_UTILITY

#include <vector>
#include <set>
#include <string>
#include <sstream>

namespace ATC
{
	namespace String
	{
		std::string str_replace(std::string str, std::string searchString, std::string replaceString);
		
		std::string implode(std::string sep, std::vector<std::string> srcStrings);
		std::string implode(std::string sep, std::set<std::string> srcStrings);
		std::vector<std::string> explode(std::string sep, std::string src, bool combineDelimiters = false);
		
		std::string trim(std::string s, std::string toRemove = " \t\n");
		std::string trimLeft(std::string s, std::string toRemove = " \t\n");
		std::string trimRight(std::string s, std::string toRemove = " \t\n");

		std::string toUpper(std::string str);
		std::string toLower(std::string str);

		std::string fileExtension(std::string fileName);

		std::string shrinkWhiteSpace(std::string s);
		
		std::string compress(std::string text, int length);
		
		template<class T>
		std::string toString(const T& value)
		{
		    std::stringstream ss;
		    ss << value;
		    std::string os = ss.str();
		    return os;
		}

		template<class T>
		T fromString(std::string str)
		{
			T val;
			std::istringstream iss(str);
			iss >> std::dec >> val;
			return val;
		}
	}
}

#endif
