#include "rosette.hpp"
#include "../node.hpp"
#include "../environment.hpp"

#include "atc/string.hpp"
#include "atc/math/statistics/discrete_arbitrary.hpp"
namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Processors
			{
				Rosette::Rosette(Environment* env) : Processor(env)
				{
					(*this)["affects"].recordHistory();
				}

				Rosette* Rosette::setElement(std::string templateName)
				{
					(*this)["element"] = templateName;
					return this;
				}

				NodeList Rosette::process()
				{
					int minCount = require("minCount", 10);
					int maxCount = require("maxCount", 20);
					float rotOffset = require("angle", 0.6180339887f * 2.0f * PI);
					float startAngle = require("start", 0.0f);
					float endAngle = require("end", 3.14f);
					float falloff = require("falloff", 2.0f);
					float radius = require("radius", 1.0f);
					float height = require("height", 1.0f);
					float elementRotate = require("elementRotation", 0.0f);
					std::string elementList = require("element", "blank");

					int count = ATC::Math::rand(minCount, maxCount);
					float iStart = startAngle / endAngle;
					float iOffset = (1.0f - iStart) / (float)count;

					//Get elements
					std::vector<std::string> elements = ATC::String::explode(":",elementList);
					unsigned int elementCount = elements.size();
					ATC::Math::Statistics::Distributions::Discrete::Arbitrary<std::string> elementDist;
					float totalWeight = 0.0f;
					for(unsigned int i=0; i<elementCount; i++)
					{
						float weight = pow((float)i, 1.0f/falloff);
						totalWeight += weight;
						elementDist.add(weight, elements[i]);
					}

					NodeList nodes;
					for(int curNode=0; curNode<count; curNode++)
					{
						float rotation = (float)curNode * rotOffset;
						float angle = pow(iOffset * (float)curNode + iStart, 1.0f/falloff) * endAngle;

						ATC::Math::Vector loc = ATC::Math::Vector::Y_AXIS * radius;
						loc = loc.rotate(ATC::Math::Vector::X_AXIS, angle);
						loc = loc.rotate(ATC::Math::Vector::Y_AXIS, rotation);
						loc.y *= height;

						std::string element = elementDist.get(totalWeight * (float)curNode / (float) count);
						AbstractNodePtr node = env()->create(element);
						
						std::vector<Property> affectedProps = (*this)["affects"].history();
						FOREACH(affectedProps, prop)
						{
							std::string name = *prop;
							std::string baseName = name + "Base";
							std::vector<std::string> strVals;
							ATC::Math::Statistics::Distributions::Discrete::Arbitrary<std::string> strDist;
							unsigned int strCount;
							float totalStrWeight;
							switch((*this)[baseName].type())
							{
								case Property::TYPE_FLOAT:
									(*node)[name] = (float)((*this)[baseName]) * angle / endAngle;
									break;
								case Property::TYPE_VECTOR:
									(*node)[name] = (ATC::Math::Vector)((*this)[baseName]) * angle / endAngle;
									break;
								case Property::TYPE_STRING:
									strVals = ATC::String::explode(":",(*this)[baseName]);
									strCount = strVals.size();
									totalStrWeight = 0.0f;
									for(unsigned int j=0; j<strCount; j++)
									{
										float strWeight = 1.0f;
										totalStrWeight += strWeight;
										strDist.add(strWeight, strVals[j]);
									}
									(*node)[name] = strDist.get(totalStrWeight * (float)curNode / (float) count);
									break;
								default:
									//Do nothing for everything else
									break;
							}
						}

						angle = angle < PI / 2.0f
							? atan(height * tan(angle))
							: PI - atan(height * tan(PI - angle));

						ATC::Math::AffineTransform trans;
						trans.rotate(ATC::Math::Vector::Y_AXIS * elementRotate);
						trans.rotate(ATC::Math::Vector(angle, rotation, 0.0f));
						trans.translate(loc);
						node->transform(trans);
						nodes.insert(node);
					}

					return nodes;
				}
			}
		}
	}
}
