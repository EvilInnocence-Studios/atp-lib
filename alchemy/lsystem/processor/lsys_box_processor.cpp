#include "box.hpp"
#include "../node.hpp"
#include "../environment.hpp"

#include "atc/math.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Processors
			{
				Box::Box(Environment* env) : Processor(env)
				{
					(*this)["wall"].recordHistory();
					(*this)["wallOffset"].recordHistory();
				}

				Box* Box::floor(std::string templateName, ATC::Math::Vector offset)
				{
					(*this)["floor"] = templateName;
					(*this)["floorOffset"] = offset;
					return this;
				}

				Box* Box::ceiling(std::string templateName, ATC::Math::Vector offset)
				{
					(*this)["ceiling"] = templateName;
					(*this)["ceilingOffset"] = offset;
					return this;
				}

				Box* Box::wall(std::string templateName, ATC::Math::Vector offset)
				{
					(*this)["wall"] = templateName;
					(*this)["wallOffset"] = offset;
					return this;
				}

				NodeList Box::process()
				{
					//Extract wall parameters
					ATC::Math::Vector size = require("size", ATC::Math::Vector(1.0f, 1.0f, 1.0f));
					ATC::Math::Vector units = require("units", ATC::Math::Vector(1.0f, 1.0f, 1.0f));

					NodeList nodes;

					float xOff = size.x / 2.0f;
					float yOff = size.y / 2.0f;
					float zOff = size.z / 2.0f;

					//Get walls
					std::vector<Property> wallTemplates = (*this)["wall"].history();
					std::vector<Property> wallOffsets = (*this)["wallOffset"].history();

					//Add walls
					addSubNode(nodes, wallTemplates[0], wallOffsets[0], units.x, 1.0f, units.y, 0.0f,     ATC::Math::Vector( 0.0f, 0.0f, -zOff), "wall0");
					addSubNode(nodes, wallTemplates[1], wallOffsets[1], units.x, 1.0f, units.y, PI,       ATC::Math::Vector( 0.0f, 0.0f,  zOff), "wall1");
					addSubNode(nodes, wallTemplates[2], wallOffsets[2], units.z, 1.0f, units.y, PI/2.0f,  ATC::Math::Vector(-xOff, 0.0f,  0.0f), "wall2");
					addSubNode(nodes, wallTemplates[3], wallOffsets[3], units.z, 1.0f, units.y, -PI/2.0f, ATC::Math::Vector( xOff, 0.0f,  0.0f), "wall3");

					//Get floor and ceiling
					std::string ceiling = require("ceiling", "blank");
					ATC::Math::Vector ceilingOffset = require("ceilingOffset", ATC::Math::Vector::Null);
					std::string floor = require("floor", "blank");
					ATC::Math::Vector floorOffset = require("floorOffset", ATC::Math::Vector::Null);

					//Add floor and ceiling
					addSubNode(nodes, ceiling, ceilingOffset, units.x, units.z, 1.0f, 0.0f, ATC::Math::Vector(0.0f,  yOff, 0.0f), "ceiling");
					addSubNode(nodes, floor, floorOffset, units.x, units.z, 1.0f, 0.0f, ATC::Math::Vector(0.0f, -yOff, 0.0f), "floor");

					return nodes;
				}

				void Box::addSubNode(
					NodeList& nodes,
					std::string elementTemplate,
					ATC::Math::Vector elementOffset,
					float length,
					float width,
					float height,
					float rotation,
					ATC::Math::Vector offset,
					std::string name
				)
				{
					AbstractNodePtr node = env()->create(elementTemplate);
					node->offset(offset + elementOffset);
					node->rotation(ATC::Math::Vector(0.0f, rotation, 0.0f));
					(*node)["size"] = ATC::Math::Vector(length, height, width);

					node->name(name + "(" + node->name() + ")");

					nodes.insert(node);
				}
			}
		}
	}
}