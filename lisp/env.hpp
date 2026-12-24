#ifndef lisp_env_h
#define lisp_env_h

#include <map>
#include <string>

#include "node.hpp"

#include "boost/shared_ptr.hpp"
#include "boost/weak_ptr.hpp"

namespace ATC
{
	namespace Lisp
	{
		class Environment
		{
			public:
				Environment(std::shared_ptr<Environment> = std::shared_ptr<Environment>());

				std::shared_ptr<Node> get(unsigned int symbol);
				void set(unsigned int symbol, std::shared_ptr<Node> value);

			private:
				static unsigned int symbolIndex(std::string symbol);

				std::shared_ptr<Environment> m_parent;
				std::map<unsigned int, std::shared_ptr<Node> > m_values;
		};
	}
}

#endif