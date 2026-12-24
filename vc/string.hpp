#ifndef VC_STRING_H
#define VC_STRING_H

#include <vcclr.h>
#include <string>

namespace ATC
{
	namespace VisualStudio
	{
		namespace String
		{
			std::string toStdString(System::String^ source);
		}
	}
}

#endif