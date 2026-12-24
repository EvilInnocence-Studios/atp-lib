#include "atc/lisp/lisp.hpp"
#include "heightmap.hpp"

namespace ATC
{
	namespace AWE
	{
		HeightMap::Options::Options()
		{
			xMin = 0.0f;
			yMin = 0.0f;
			xMax = 0.0f;
			yMax = 0.0f;
			xRes = 0;
			yRes = 0;
			normalizeHeights = false;
		}

		void HeightMap::setCode(std::string code)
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

		float HeightMap::getHeight(float x, float z)
		{
			m_vm.set("x", x);
			m_vm.set("y", 0.0f);
			m_vm.set("z", z);

			m_vm.run();

			return m_vm.pop().floatVal();
		}

		float HeightMap::getHeight(unsigned int x, unsigned int z)
		{
			return getHeight((float)x, (float)z);
		}

		float HeightMap::getHeight(HeightMap::Point point)
		{
			return getHeight(point.point->x, point.point->z);
		}

		std::auto_ptr<ATC::Geometry::Mesh> HeightMap::getMesh(HeightMap::Options options)
		{
			ATC::Geometry::Objects::HeightMap map(options.xRes, options.yRes);

			ATC::Math::Vector min(options.xMin, options.yMin, 0.0f);
			ATC::Math::Vector max(options.xMax, options.yMax, 0.0f);

			for(unsigned int x=0; x<=options.xRes; x++)
			{
				float xLoc = (float)x / (float)options.xRes * (options.xMax - options.xMin) + options.xMin;

				for(unsigned int y=0; y<=options.yRes; y++)
				{
					float yLoc = (float)y / (float)options.yRes * (options.yMax - options.yMin) + options.yMin;

					m_vm.set("x", xLoc);
					m_vm.set("y", yLoc);
					m_vm.set("z", 0.0f);
					m_vm.run();
					float ans = m_vm.pop().floatVal();
					map.altitude(x,y,ans);
				}
			}

			if(options.normalizeHeights)
			{
				float min = 999999.9f;
				float max = -999999.9f;

				//Get min and max heights
				for(unsigned int x=0; x<=options.xRes; x++)
				{
					for(unsigned int y=0; y<=options.yRes; y++)
					{
						float alt = map.altitude(x, y);
						if(alt < min) min = alt;
						if(alt > max) max = alt;
					}
				}

				//Normalize heights
				float factor = max - min;
				for(unsigned int x=0; x<=options.xRes; x++)
				{
					for(unsigned int y=0; y<=options.yRes; y++)
					{
						map.altitude(x, y, (map.altitude(x, y) - min) / factor);
					}
				}
			}

			return map.getMesh();
		}
	}
}
