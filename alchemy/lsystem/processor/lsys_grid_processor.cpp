#include "grid.hpp"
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
				Grid::Grid(Environment* env) : Processor(env)
				{
				}

				Grid* Grid::setElement(std::string templateName)
				{
					(*this)["element"] = templateName;
					return this;
				}

				NodeList Grid::process()
				{
					ATC::Math::Vector size = require("size");
					ATC::Math::Vector spacing = require("spacing", ATC::Math::Vector(1.0f, 1.0f, 1.0f));

					NodeList nodes;

					int width = (int)size.x;
					int height = (int)size.y;
					int length = (int)size.z;

					for(int x=0; x<width; x++)
					{
						for(int y=0; y<height; y++)
						{
							for(int z=0; z<length; z++)
							{
								ATC::Math::Vector offset = spacing;
								offset.x *= (float)x;
								offset.y *= (float)y;
								offset.z *= (float)z;

								AbstractNodePtr element = env()->create(require("element", "blank"));
								element->offset(offset);

								(*element)["gridPos"] = ATC::Math::Vector((float)x, (float)y, (float)z);

								element->name(std::string("gridElement")
									+ "_" + ATC::String::toString<>(x)
									+ "_" + ATC::String::toString<>(y)
									+ "_" + ATC::String::toString<>(z)
									+ "(" + element->name() + ")"
								);

								nodes.insert(element);
							}
						}
					}

					return nodes;
				}
			}
		}
	}
}
