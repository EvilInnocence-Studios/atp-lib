#include "list.hpp"

#include "atc/string.hpp"

#include <string>
#include <queue>

namespace ATC
{
	namespace Lisp
	{
		class Parser
		{
			public:
				static std::shared_ptr<Node> parse(std::string& text);

			private:
				static void parse(std::queue<std::string>& tokens, std::shared_ptr<Node> node);
		};
	}
}