#define ATC_GRAPHICS_LSYSTEM_SRC
#include "../l_system.hpp"
#include "parser.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				Object::Object(std::string f)
				{
					formula = f;
					environment = std::auto_ptr<Environment>(new Environment());
					parser = std::auto_ptr<Parser>(new Parser());
					info = parser->parseRules(f);
					rules = std::auto_ptr<RuleList>(new RuleList(info.trees));
				}

				void Object::deleteNodes()
				{
					unsigned int i;
					for(i=0;i<nodes.size();i++)
					{
						delete nodes[i];
					}
				}

				void Object::xml()
				{
					tree_to_xml(std::cout, info.trees, formula.c_str(), parser->rule_names);
				}

				bool Object::full()
				{
					return info.full;
				}

				void Object::process()
				{
					deleteNodes();

					Node* firstNode = rules->getTemplateNode("lsystem",NULL).release();

					nodes.push_back(firstNode);

					unsigned int i;
					for(i=0;i<nodes.size();i++)
					{
						std::vector<TransformRule*> transforms = rules->getRules(nodes[i]->type);
						std::vector<Node*> newNodes;

						bool done = false;
						unsigned int j;
						for(j=0;j<transforms.size() && !done;j++)
						{
							if(transforms[j]->checkCondition(nodes[i]))
							{
								newNodes = transforms[j]->newNodes(nodes[i],rules.get());
								done = true;
							}
						}

						nodes.insert(nodes.end(),newNodes.begin(),newNodes.end());
					}
				}

				std::vector<Node*> Object::getNodes()
				{
					return nodes;
				}

				std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> Object::getGeometry()
				{
					std::auto_ptr<ATC::Graphics::ThreeD::Wavefront::Object> obj(new ATC::Graphics::ThreeD::Wavefront::Object());

					unsigned int i;
					for(i=0;i<nodes.size();i++)
					{
						obj->append(nodes[i]->getGeometry(rules.get()).get());
					}

					return obj;
				}
			}
		}
	}
}
