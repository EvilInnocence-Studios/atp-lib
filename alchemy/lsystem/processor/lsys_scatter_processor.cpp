#include "scatter.hpp"
#include "../node.hpp"
#include "../environment.hpp"

#include "atc/string.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Processors
			{
				Scatter::Scatter(Environment* env) : Processor(env)
				{
				}

				Scatter* Scatter::setElement(std::string templateName)
				{
					(*this)["element"] = templateName;
					return this;
				}

				NodeList Scatter::process()
				{
					ATC::Math::Vector size = require("size");
					int minCount = require("minCount", 10);
					int maxCount = require("maxCount", 20);

					NodeList nodes;

					int count = ATC::Math::rand(minCount, maxCount);

					size /= 2.0f;

					for(int i=0; i<count; i++)
					{
						ATC::Math::Vector loc;
						loc.x = ATC::Math::rand(-size.x, size.x);
						loc.y = ATC::Math::rand(-size.y, size.y);
						loc.z = ATC::Math::rand(-size.z, size.z);

						AbstractNodePtr element = env()->create(require("element", "blank"));
						element->offset(loc);

						element->name(std::string("scatterElement")
							+ "_" + ATC::String::toString<>(i)
							+ "(" + element->name() + ")"
						);

						nodes.insert(element);
					}

					return nodes;
				}
			}
		}
	}
}
