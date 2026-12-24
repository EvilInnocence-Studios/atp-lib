#include "string.hpp"

namespace ATC
{
	namespace VisualStudio
	{
		namespace String
		{
			std::string toStdString(System::String^ source)
			{
			    pin_ptr<const wchar_t> wch = PtrToStringChars( source );
			    
			    int len = (( source->Length+1) * 2);
			    
			    char *ch = new char[ len ];
			    
			    wcstombs( ch, wch, len );
			    
				std::string target(ch);
			
			    delete[] ch;
			
			    return target;
			}
		}
	}
}
