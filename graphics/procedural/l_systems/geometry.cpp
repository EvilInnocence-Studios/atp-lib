#define ATC_GRAPHICS_LSYSTEM_SRC
#include "../l_system.hpp"
#include "atc/graphics/3d/wavefront/object.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				namespace Geometry
				{
					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> create(Node* node, RuleList* rules)
					{
						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj(new ATC::Graphics::ThreeD::Wavefront::Object());

						if(rules->customGeometries.find(node->geometry) != rules->customGeometries.end())
						{
							obj = custom(node,rules->customGeometries[node->geometry]);
						}
						else if(node->geometry == "sphere")		obj = sphere(node);
						else if(node->geometry == "block")		obj = block(node);
						else if(node->geometry == "cylinder")	obj = cylinder(node);
						else if(node->geometry == "cone")		obj = cone(node);
						else if(node->geometry == "spline")		obj = spline(node);

						//Set the material
						unsigned int i;
						for(i=0;i<obj->faces.size();i++)
						{
							obj->faces[i].material = node->material;
						}
						
						return obj;
					}

					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> custom(Node* node,std::string fileName)
					{
						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj(new ATC::Graphics::ThreeD::Wavefront::Object(fileName));

						unsigned int i;
						for(i=0;i<obj->vertices.size();i++)
						{
							obj->vertices[i] = node->position(obj->vertices[i]);
						}

						return obj;
					}

					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> sphere(Node* node)
					{
						//TODO: implement
						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj = cylinder(node);
						return obj;
					}

					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> block(Node* node)
					{
						//TODO: implement
						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj = cylinder(node);
						return obj;
					}

					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> cylinder(Node* node)
					{
						unsigned int i;

						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj(new ATC::Graphics::ThreeD::Wavefront::Object());

						unsigned int sides = (unsigned int)node->attribute("s");
						if(sides == 0) sides = 8;

						//Setup vertices
						for(i=0;i<sides;i++)
						{
							double x = sin(3.14159/(sides/2.0)*i)*node->attribute("r");
							double y = cos(3.14159/(sides/2.0)*i)*node->attribute("r");
							double z = node->attribute("h");

							obj->vertices.push_back(node->position(ATC::Math::Vector(x,y,0.0)));
							obj->vertices.push_back(node->position(ATC::Math::Vector(x,y,z)));
						}

						//Take care of degenerate 2-sided case
						if(sides==2) sides = 1;

						//Setup textures
						for(i=0;i<=sides;i++)
						{
							obj->textures.push_back(ATC::Math::Vector(1.0/sides*i,0.0,0.0));
							obj->textures.push_back(ATC::Math::Vector(1.0/sides*i,1.0,0.0));
						}

						//Setup faces
						for(i=0;i<sides;i++)
						{
							ATC::Graphics::ThreeD::Wavefront::Object::Face f;
							ATC::Graphics::ThreeD::Wavefront::Object::Face::Point fp;

							fp.texture = fp.vertex = 2*i;
							f.vertices.push_back(fp);

							fp.texture = fp.vertex = 2*i + 1;
							f.vertices.push_back(fp);

							fp.texture = fp.vertex = 2*i + 3;
							if(i==sides-1) fp.vertex = 1;
							f.vertices.push_back(fp);

							fp.texture = fp.vertex = 2*i + 2;
							if(i==sides-1) fp.vertex = 0;
							f.vertices.push_back(fp);

							obj->faces.push_back(f);
						}

						return obj;
					}

					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> cone(Node* node)
					{
						//TODO: implement
						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj = cylinder(node);
						return obj;
					}

					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> spline(Node* node)
					{
						unsigned int i;

						std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj = cylinder(node);

						if(node->parent == NULL || !node->parent->isSet("r") || node->parent->attribute("r") == 0.0)
						{
							return obj;
						}

						unsigned int sides = (unsigned int)node->attribute("s");
						if(sides == 0) sides = 8;

						//Setup vertices
						for(i=0;i<sides;i++)
						{
							double r = node->parent->attribute("r");
							double x = sin(3.14159/(sides/2.0)*i)*r;
							double y = cos(3.14159/(sides/2.0)*i)*r;
							double z = node->attribute("h");

							obj->vertices[i*2] = node->position(ATC::Math::Vector(x,y,0.0),false);

						}

						return obj;
					}
				}
			}
		}
	}
}
