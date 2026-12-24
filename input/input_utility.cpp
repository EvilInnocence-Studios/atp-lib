#include "utility.hpp"

#include <iostream>

namespace ATC
{
	namespace Input
	{
		std::string getText()
		{
			std::string line;
			std::getline(std::cin, line);
			return line;
		}
	}
}
