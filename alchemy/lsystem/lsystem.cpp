#include "lsystem.hpp"

#include "environment.hpp"
#include "registry.hpp"
#include "node.hpp"
#include "atom.hpp"

#include "atc/logging.hpp"
#include "atc/string.hpp"
#include "atc/geometry.hpp"
#include "atc/poser.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Exception
			{
				const char* MissingRequiredProperty::what()
				{
					return "The current L-system node is missing a required property.";
				}

				const char* InvalidPropertyType::what()
				{
					return "The property has a different type than requested.";
				}

				const char* RegistryMissingEnvironment::what()
				{
					return "The lsystem Registry needs to be initialized with a non-null environment pointer.";
				}
			}

			EnvPtr create(std::string definition)
			{
				//Create the environment
				EnvPtr env(new Environment());
				Registry::getRegistry(env.get());

				//Split the definition into lines
				std::vector<std::string> lines = ATC::String::explode("\n",definition);

				//Parse each line
				FOREACH(lines, line)
				{
					//Skip empty lines and comments
					if(ATC::String::trim(*line).length() == 0 || (*line)[0] == '#') continue;

					//Parse the line into name and expression
					std::vector<std::string> parts = ATC::String::explode("=",*line);
					std::string name = ATC::String::trim(parts[0]);
					std::string expr = ATC::String::trim(parts[1]);

					if(name.find('.') == std::string::npos)
					{
						//Node, processor, initializer, generator definitions
						if(expr == "NodeTemplate")
						{
							//Node template definition
							env->nodeTemplate(name);
						}
						else if(expr == "AtomTemplate")
						{
							//Atom template definition
							env->atomTemplate(name);
						}
						else
						{
							//Processor, initializer, generator definitions
							std::vector<std::string> exprParts = ATC::String::explode("(", expr);
							std::string type = ATC::String::trim(exprParts[0]);
							std::string className = ATC::String::trim(ATC::String::str_replace(exprParts[1], ")", ""));

							if(type == "Processor")
							{
								//Processor definition
								env->addProcessor(name, Registry::getRegistry().processor(className));
							}
							else if(type == "Initializer")
							{
								//Initializer definition
								env->addInitializer(name, Registry::getRegistry().initializer(className));
							}
							else if(type == "Generator")
							{
								//Generator definition
								env->addGenerator(name, Registry::getRegistry().generator(className));
							}
							else if(type == "Finalizer")
							{
								//Generator definition
								env->addFinalizer(name, Registry::getRegistry().finalizer(className));
							}
							else if(type == "Node")
							{
								//Starter node
								env->node(name, std::dynamic_pointer_cast<Node, AbstractNode>(env->create(className)));
							}
							else if(type == "Atom")
							{
								env->atom(name, std::dynamic_pointer_cast<Atom, AbstractNode>(env->create(className)));
							}
							else
							{
								//Shouldn't happen
							}
						}
					}
					else
					{
						//Property definition
						std::vector<std::string> nameParts = ATC::String::explode(".", name);
						std::string element = ATC::String::trim(nameParts[0]);
						std::string propName = ATC::String::trim(nameParts[1]);

						//Get the item
						PropertyContainer* props = env->item(element);

						//Detect special properties
						if(propName == "addProcessor")
						{
							//Add processor
							dynamic_cast<Node*>(props)->addProcessor(env->processor(expr));
						}
						else if(propName == "addInitializer")
						{
							//Add initializer
							dynamic_cast<AbstractNode*>(props)->addInitializer(env->initializer(expr));
						}
						else if(propName == "addGenerator")
						{
							//Add generator
							dynamic_cast<Atom*>(props)->addGenerator(env->generator(expr));
						}
						else
						{
							//Regular property
							(*props)[propName].parse(expr);
						}
					}
				}

				return env;
			}

			void savePoserProp(std::string objName, std::string propName, ATC::Geometry::Mesh* mesh)
			{
				LOG_INFO("Saving object");
				std::string objBase = "\\runtime\\geometries\\Evilinnocence\\lsys\\";
				std::string randKey = ATC::String::toString<>(time(NULL));
				std::string runtime = ATC::Poser::getRuntimeRoot(ATC::File::fullPath(""));
				std::string objFile = objBase + objName + "_" + randKey + ".obj";
				ATC::Geometry::File::Wavefront::save(runtime + objFile, mesh);

				LOG_INFO("Saving prop");
				std::string propFile = runtime + "\\runtime\\libraries\\props\\EvilInnocence\\Digital Alchemy\\Last Generated Object.pp2";
				ATC::Poser::Nodes::RootNode prop;
				prop.loadFromFile(ATC::File::fullPath("template.pp2"));
				prop.stubProp(propName)->clearSubNodes();
				prop.stubProp(propName)->addSubNode("storageOffset 0 0.3487 0");
				prop.stubProp(propName)->addSubNode(std::string("objFileGeom 0 0 ") + ATC::String::str_replace(objFile,"\\",":"));
				prop.saveToFile(propFile);
			}
		}
	}
}
