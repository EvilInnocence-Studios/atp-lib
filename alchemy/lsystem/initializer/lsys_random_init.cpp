#include "randomize.hpp"

#include "../environment.hpp"
#include "../abstract_node.hpp"

#include "atc/math.hpp"
#include "atc/math/coordinate_system.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Initializers
			{
				Randomize::Randomize(Environment* env) : Initializer(env)
				{
					(*this)["randomize"].recordHistory();
				}

				void Randomize::init()
				{
					std::vector<Property> elements = require("randomize").history();

					FOREACH(elements, propStr)
					{
						std::string propName = (*propStr);
						std::string varName = propName + "Variance";

						//
						Property& prop = require(propName);
						Property variance = require(varName);
						int iVar;
						float fVar;
						ATC::Math::Vector vVar, val;
						std::vector<std::string> sVals;
						switch(prop.type())
						{
							case Property::TYPE_BOOL:
								prop = ATC::Math::rand(0, 1) == 0 ? true : false;
								break;
							case Property::TYPE_INT:
								iVar = ATC::Math::rand(-(int)variance, (int)variance);
								prop = (int)prop + iVar;
								break;
							case Property::TYPE_FLOAT:
								fVar = ATC::Math::rand(-(float)variance, (float)variance);
								prop = (float)prop + fVar;
								break;
							case Property::TYPE_VECTOR:
								val = prop;
								vVar = variance;
								val.x += ATC::Math::rand(-vVar.x, vVar.x);
								val.y += ATC::Math::rand(-vVar.y, vVar.y);
								val.z += ATC::Math::rand(-vVar.z, vVar.z);
								prop = val;
								break;
							case Property::TYPE_STRING:
								sVals = ATC::String::explode(":", variance);
								prop = sVals[ATC::Math::rand(0, sVals.size() - 1)];
								break;
							default:
								//Do nothing
								break;
						}
					}
				}
			}
		}
	}
}
