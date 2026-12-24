#include "array.hpp"
#include "../node.hpp"
#include "../environment.hpp"

#include "atc/math/statistics/discrete_arbitrary.hpp"
#include "atc/math/utility.hpp"
#include "atc/atc.hpp"

#include "atc/string.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Processors
			{
				Array::Array(Environment* env) : Processor(env)
				{
					(*this)["element"].recordHistory();
					(*this)["elementMinSize"].recordHistory();
					(*this)["elementMaxSize"].recordHistory();
					(*this)["elementProb"].recordHistory();
				}

				Array* Array::addElement(std::string templateName, int minSize, int maxSize, float prob)
				{
					(*this)["element"] = templateName;
					(*this)["elementMinSize"] = minSize;
					(*this)["elementMaxSize"] = maxSize;
					(*this)["elementProb"] = prob;
					return this;
				}

				Array* Array::firstElement(std::string templateName, int size)
				{
					(*this)["firstElement"] = templateName;
					(*this)["firstElementSize"] = size;
					return this;
				}

				Array* Array::lastElement(std::string templateName, int size)
				{
					(*this)["lastElement"] = templateName;
					(*this)["lastElementSize"] = size;
					return this;
				}

				void Array::insert(NodeList& nodes, int& index, int& size, std::string elementTemplate, int elementMinSize, int elementMaxSize,
					ATC::Math::Vector& offset, ATC::Math::Vector baseOffset,
					ATC::Math::Vector& rotate, ATC::Math::Vector baseRotate,
					ATC::Math::Vector& scale, ATC::Math::Vector baseScale
				)
				{
					//Get the new element's size
					int minSize = elementMinSize;
					int maxSize = (elementMaxSize > size || elementMaxSize == -1) ? size : elementMaxSize;
					int elementSize = ATC::Math::rand(minSize, maxSize);

					//Insert the new element
					AbstractNodePtr element = env()->create(elementTemplate);
					element->offset(offset);
					element->rotation(rotate);
					element->scale(scale);
					(*element)["size"] = ATC::Math::Vector((float)elementSize, 1.0f, 1.0f);

					element->name("arrayElement" + ATC::String::toString<>(index++) + "(" + element->name() + ")");

					nodes.insert(element);

					//Update offsets
					offset += baseOffset * (float)elementSize;
					rotate += baseRotate * (float)elementSize;
					scale.x *= pow(baseScale.x, elementSize);
					scale.y *= pow(baseScale.y, elementSize);
					scale.z *= pow(baseScale.z, elementSize);

					//Next element
					size -= elementSize;
				}

				NodeList Array::process()
				{
					int length = require("size");
					ATC::Math::Vector baseOffset = require("elementOffset", ATC::Math::Vector::X_AXIS);
					ATC::Math::Vector baseRotate = require("elementRotation", ATC::Math::Vector::Null);
					ATC::Math::Vector baseScale = require("elementScale", ATC::Math::Vector(1.0f, 1.0f, 1.0f));

					NodeList nodes;

					ATC::Math::Vector offset = ATC::Math::Vector::Null;
					ATC::Math::Vector rotate = ATC::Math::Vector::Null;
					ATC::Math::Vector scale = ATC::Math::Vector(1.0f, 1.0f, 1.0f);

					int index = 0;

					if(hasProperty("firstElement"))
					{
						std::string elementTemplate = require("firstElement");
						int size = require("firstElementSize");
						insert(nodes, index, length, elementTemplate, size, size, offset, baseOffset, rotate, baseRotate, scale, baseScale);
					}

					if(hasProperty("lastElement"))
					{
						length -= (int)require("lastElementSize");
					}

					//Get all the elements
					std::vector<Property> elements = require("element").history();
					std::vector<Property> elementMinSizes = require("elementMinSize").history();
					std::vector<Property> elementMaxSizes = require("elementMaxSize").history();
					std::vector<Property> elementProbs = require("elementProb").history();

					while(length > 0)
					{
						//Get all elements that still fit in the remaining array
						ATC::Math::Statistics::Distributions::Discrete::Arbitrary<int> possibleTemplates;
						for(unsigned int i=0; i<elements.size(); i++)
						{
							if((int)elementMinSizes[i] <= length) possibleTemplates.add(elementProbs[i], i);
						}

						//Pick a random element
						int selected = possibleTemplates.get();
						insert(nodes, index, length, elements[selected], elementMinSizes[selected], elementMaxSizes[selected], offset, baseOffset, rotate, baseRotate, scale, baseScale);

					}

					if(hasProperty("lastElement"))
					{
						std::string elementTemplate = require("lastElement");
						int size = require("lastElementSize");
						insert(nodes, index, size, elementTemplate, size, size, offset, baseOffset, rotate, baseRotate, scale, baseScale);
					}

					return nodes;
				}
			}
		}
	}
}