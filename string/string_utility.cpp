#include "utility.hpp"
#include "boost/algorithm/string.hpp"
#include "atc/atc.hpp"

#include <algorithm>
#include <iterator>

namespace ATC
{
	namespace String
	{
		std::string str_replace(std::string str, std::string searchString, std::string replaceString)
		{
			if(searchString.length()==0) return str;

			std::string::size_type pos = 0;
			while( (pos = str.find(searchString, pos)) != std::string::npos )
			{
				str.replace( pos, searchString.size(), replaceString );
				pos += replaceString.length();
			}

			return str;
		}
		
		std::vector<std::string> explode(std::string sep, std::string src, bool combineDelimiters)
		{
			std::vector<std::string> splitString;
			boost::algorithm::split(
				splitString,
				src,
				boost::algorithm::is_any_of(sep),
				combineDelimiters ? boost::algorithm::token_compress_on : boost::algorithm::token_compress_off
			);

			return splitString;
		}
		
		std::string implode(std::string sep, std::vector<std::string> srcStrings)
		{
		        int i;
		        std::string curString;
		
		        if(srcStrings.size()==0) return "";
		
		        curString = srcStrings[0];
		        for(i=1;i<(int)srcStrings.size();i++)
		        {
		                curString += sep + srcStrings[i];
		        }
		
		        return curString;
		}

		std::string implode(std::string sep, std::set<std::string> srcStrings)
		{
		        std::string curString;
		
		        if(srcStrings.size()==0) return "";
		
		        FOREACH(srcStrings, string)
		        {
					curString += curString.size() == 0
						? *string
						: sep + *string;
		        }
		
		        return curString;
		}

		std::string trim(std::string s, std::string toRemove)
		{
			return trimLeft(trimRight(s,toRemove),toRemove);
		}
		
		std::string trimLeft(std::string s, std::string toRemove)
		{
			while(s.length() > 0 && toRemove.find(s[0]) != std::string::npos)
			{
				s.erase(0,1);
			}
			
			return s;
		}
		
		std::string trimRight(std::string s, std::string toRemove)
		{
			while(s.length() > 0 && toRemove.find(s[s.length()-1]) != std::string::npos)
			{
				s.erase(s.length()-1);
			}
			
			return s;
		}

		std::string toUpper(std::string str)
		{
			std::string upper;
			std::transform(str.begin(), str.end(), std::back_inserter(upper), ::toupper);
			return upper;
		}

		std::string toLower(std::string str)
		{
			std::string lower;
			std::transform(str.begin(), str.end(), std::back_inserter(lower), ::tolower);
			return lower;
		}

		std::string fileExtension(std::string fileName)
		{
			std::vector<std::string> parts = explode(".",fileName);
			return parts[parts.size()-1];
		}

		std::string shrinkWhiteSpace(std::string text)
		{
			text = str_replace(text,"\t"," ");
			while(text.find("  ") != std::string::npos) text = str_replace(text,"  "," ");
			return text;
		}
		
        std::string compress(std::string text, int length)
        {
                int middle = text.length()/2;

                std::string beginning = text.substr(0,middle);
                std::string end = text.substr(middle);

                while((int)beginning.length()>length/2) beginning.erase(beginning.length()-1);
                while((int)end.length()>length/2) end.erase(0,1);

                return beginning+"..."+end;
        }
	}
}
