#include "../l_system.hpp"

#include "atc/string.hpp"

#ifndef PI
	#define PI 3.1415926535897
#endif

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				Node::Node()
				{
					parent = NULL;
				}

				Node::Node(Node& src)
				{
					properties = src.properties;
					type = src.type;
				}

				std::string Node::toString()
				{
					std::string text = type + "(";

					std::map<std::string,float>::iterator iter;
					for(iter=properties.begin();iter!=properties.end();iter++)
					{
						text += iter->first + ":" + ATC::String::toString<float>(iter->second) + ";";
					}

					text += ")";

					return text;
				}

				Math::Vector Node::position(Math::Vector p, bool useInitialRotation)
				{
					if(useInitialRotation)
					{
						p = rotate(p);
					}

					p = offset(p);

					if(parent != NULL)
					{
						p = parent->position(p);
					}

					return p;
				}

				Math::Vector Node::globalUp()
				{
					if(parent==NULL) return Math::Vector::Z_AXIS;

					return parent->unRotate(parent->globalUp());
				}

				Math::Vector Node::up()
				{
					return rotate(Math::Vector::Z_AXIS);
				}

				Math::Vector Node::rotate(Math::Vector point)
				{
					point = point.rotate(Math::Vector::Z_AXIS,attribute("twist"));
					point = point.rotate(Math::Vector::Y_AXIS.rotate(Math::Vector::Z_AXIS,attribute("rotate")),attribute("bend"));

					return point;
				}

				Math::Vector Node::unRotate(Math::Vector point)
				{
					point = point.rotate(Math::Vector::Y_AXIS.rotate(Math::Vector::Z_AXIS,attribute("rotate")),-attribute("bend"));
					point = point.rotate(Math::Vector::Z_AXIS,-attribute("twist"));

					return point;
				}

				Math::Vector Node::offset(Math::Vector point)
				{
					point.x += attribute("x");
					point.y += attribute("y");
					point.z += attribute("z");

					return point;
				}

				/*std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> Node::getGeometry(RuleList* rules)
				{
					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj = Geometry::create(this,rules);
					return obj;
				}*/

				float& Node::operator[](std::string varName)
				{
					return attribute(varName);
				}

				float& Node::attribute(std::string varName)
				{
					if(properties.find(varName) == properties.end())
					{
						properties[varName] = 0.0;
					}
					
					return properties[varName];
				}

				bool Node::isSet(std::string name)
				{
					return properties.find(name) != properties.end();
				}

				void Node::inheritAttributes()
				{
					if(parent == NULL) return;

					std::map<std::string, float>::iterator iter = parent->properties.begin();
					while(iter != parent->properties.end())
					{
						//Only inherit attributes that aren't already set
						if(properties.find(iter->first) == properties.end())
						{
							properties[iter->first] = iter->second;
						}

						iter++;
					}
				}
			}
		}
	}
}
