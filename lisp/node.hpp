#ifndef lisp_node_h
#define lisp_node_h

#include <string>
#include <vector>

namespace ATC
{
	namespace Lisp
	{
		class Node
		{
			public:
				Node();
				virtual ~Node();

				virtual std::string print() = 0;
				virtual std::vector<std::string> assembly() = 0;
		};
	}
}

#endif
