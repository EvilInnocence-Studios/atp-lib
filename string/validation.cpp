#define ATC_STRING_SRC
#include "validation.hpp"

namespace ATC
{
	namespace String
	{
		namespace Validation
		{
			bool isWhiteSpace(char c)
			{
				return
					c == ' ' ||
					c == '\t' ||
					c == '\n' ||
					c == '\r';
			}
		}
	}
}
