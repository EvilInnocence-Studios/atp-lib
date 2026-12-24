#ifndef lisp_list_h
#define lisp_list_h

#include "boost/shared_ptr.hpp"
#include "node.hpp"

namespace ATC
{
	namespace Lisp
	{
		class List : public Node
		{
			public:
				List();
				~List();

				//Add an empty List as this list's cdr and return the new list node
				std::shared_ptr<Node> extend();

				void car(std::shared_ptr<Node> node);
				std::shared_ptr<Node> car();
				void cdr(std::shared_ptr<Node> node);
				std::shared_ptr<Node> cdr();

				std::string print();
				std::vector<std::string> assembly();

			private:
				std::shared_ptr<Node> m_car;
				std::shared_ptr<Node> m_cdr;
		};
	}
}

#endif
