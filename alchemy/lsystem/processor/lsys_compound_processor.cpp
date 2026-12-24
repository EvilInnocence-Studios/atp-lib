#include "compound.hpp"
#include "../node.hpp"
#include "../environment.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Processors
			{
				Compound::Compound(Environment* env) : Processor(env)
				{
					(*this)["element"].recordHistory();
				}

				Compound* Compound::addElement(std::string templateName)
				{
					(*this)["element"] = templateName;
					return this;
				}

				NodeList Compound::process()
				{
					NodeList nodes;

					std::vector<Property> elements = require("element").history();

					FOREACH(elements, templateName)
					{
						nodes.insert(env()->create(*templateName));
					}

					return nodes;
				}
			}
		}
	}
}