#ifndef STRING_UTILITY
#define STRING_UTILITY

#ifndef ATC_STRING_LIB_INC
	#define ATC_STRING_LIB_INC
	#ifndef ATC_STRING_SRC
		#pragma comment(lib,"String.lib")
	#endif
#endif

#include <vector>
#include <string>

namespace ATC
{
	namespace String
	{
		bool isWhiteSpace(char c);
		bool isAlphaNumeric(std::string c);
		bool isAlpha(std::string str);
	}
}

#endif
