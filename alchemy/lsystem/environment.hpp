#ifndef alchemy_lsystem_env_h
#define alchemy_lsystem_env_h

#include "lsystem.hpp"
#include "property.hpp"

#include <vector>
#include <memory>
#include <set>
#include <map>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Node;
			class Atom;
			class Initializer;
			class Processor;
			class Generator;
			class Finalizer;
			
			namespace Generators
			{
				class Regrouper;
			}

			class Environment : public PropertyContainer
			{
				public:
					static const std::string defaultMeshName;
					static const std::string defaultPropName;

					Environment();
					~Environment();

					NodePtr currentNode();

					void build();
					void generate();
					void finalize();

					AbstractNodePtr create(std::string templateName);

					NodePtr nodeTemplate(std::string name);
					NodePtr nodeTemplate(std::string name, NodePtr node);

					AtomPtr atomTemplate(std::string name);
					AtomPtr atomTemplate(std::string name, AtomPtr atom);

					AtomPtr geomTemplate(std::string name, std::string file, Generators::Regrouper* regrouper = NULL);
					AtomPtr propTemplate(std::string name, std::string file);

					void addTemplate(std::string name, AbstractNodePtr node);

					NodePtr node();
					NodePtr node(NodePtr n);

					NodePtr node(std::string name);
					NodePtr node(std::string name, NodePtr n);

					AtomPtr atom();
					AtomPtr atom(AtomPtr a);

					AtomPtr atom(std::string name);
					AtomPtr atom(std::string name, AtomPtr n);

					void addInitializer(std::string name, InitPtr init);
					void addProcessor(std::string name, ProcPtr proc);
					void addGenerator(std::string name, GenPtr gen);
					void addFinalizer(std::string name, FinPtr fin);

					InitPtr initializer(std::string key);
					GenPtr generator(std::string key);
					ProcPtr processor(std::string key);
					FinPtr finalizer(std::string key);

					PropertyContainer* item(std::string key);

				private:
					NodePtr m_currentNode;

					std::map<std::string, AbstractNodePtr> m_nodeTemplates;

					NodeQueue m_nodes;
					AtomList m_atoms;

					std::map<std::string, InitPtr> m_initializers;
					std::map<std::string, ProcPtr> m_processors;
					std::map<std::string, GenPtr> m_generators;
					std::map<std::string, FinPtr> m_finalizers;
					std::map<std::string, NodePtr> m_namedNodes;
					std::map<std::string, AtomPtr> m_namedAtoms;
			};
		}
	}
}

#endif
