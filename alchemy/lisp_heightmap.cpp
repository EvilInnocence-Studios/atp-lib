#include "lisp_heightmap.hpp"
#include "atc/lisp/lisp.hpp"
#include "atc/math/vector.hpp"

namespace ATC
{
	namespace Alchemy
	{
		float LispHeightmap::getHeight(float x, float y)
		{
			m_vm.set("x", x);
			m_vm.set("y", y);
			m_vm.set("z", 0.0f);

			m_vm.run();

			return m_vm.pop().floatVal();
		}

		float LispHeightmap::getHeight(unsigned int x, unsigned int y)
		{
			return getHeight((float)x, (float)y);
		}

		float LispHeightmap::getHeight(HeightMap::Point point)
		{
			return getHeight(point.point->x, point.point->y);
		}

		void LispHeightmap::setCode(std::string code)
		{
			//Parse the text
			std::shared_ptr<ATC::Lisp::Node> node = ATC::Lisp::Parser::parse(code);

			//Evaluate and print each expression
			while(node)
			{
				ATC::Lisp::List* listNode = dynamic_cast<ATC::Lisp::List*>(node.get());
				if(listNode->car())
				{
					std::vector<std::string> ops = listNode->car()->assembly();

					m_vm.setCode(ops);
				}

				node = listNode->cdr();
			}
		}
	}
}