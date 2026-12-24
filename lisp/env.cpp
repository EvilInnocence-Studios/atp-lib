#include "env.hpp"

namespace ATC
{
	namespace Lisp
	{
		Environment::Environment(std::shared_ptr<Environment> parent)
		{
			m_parent = parent;
		}

		std::shared_ptr<Node> Environment::get(unsigned int symbol)
		{
			std::shared_ptr<Node> value;

			if(m_values.find(symbol) != m_values.end())
			{
				value = m_values[symbol];
			}
			else if(m_parent)
			{
				value = m_parent->get(symbol);
			}

			return value;
		}

		void Environment::set(unsigned int symbol, std::shared_ptr<Node> value)
		{
			Environment* curEnv = this;
			while(curEnv && curEnv->m_values.find(symbol) != curEnv->m_values.end()) curEnv = curEnv->m_parent.get();
			if(!curEnv) curEnv = this;
			curEnv->m_values[symbol] = value;
		}

		unsigned int Environment::symbolIndex(std::string symbol)
		{
			static unsigned int curIndex = 0;
			static std::map<std::string, unsigned int> symbolMap;

			if(symbolMap.find(symbol) == symbolMap.end())
			{
				symbolMap[symbol] = curIndex++;
			}

			return symbolMap[symbol];
		}
	}
}
