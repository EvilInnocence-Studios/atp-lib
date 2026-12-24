#include "lsystem.hpp"
#include "environment.hpp"
#include "node.hpp"
#include "atom.hpp"
#include "initializer.hpp"
#include "generator.hpp"
#include "processor.hpp"
#include "finalizer.hpp"

#include "generator/geometry.hpp"
#include "generator/poser_prop.hpp"

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/atc.hpp"
#include "atc/poser/nodes/root.hpp"

#include <memory>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			const std::string Environment::defaultMeshName = "mesh";
			const std::string Environment::defaultPropName = "prop";

			Environment::Environment() : PropertyContainer()
			{
				m_currentNode = NULL;

				//Create a standard mesh and prop
				(*this)[defaultMeshName] = new ATC::Geometry::Mesh();
				(*this)[defaultPropName] = dynamic_cast<ATC::Poser::Node*>(new ATC::Poser::Nodes::RootNode());

				//Create a blank atom
				this->atomTemplate("blank");

				//Add some standard initializers

				//Add some standard processors

				//Add some standard generators
			}

			Environment::~Environment()
			{
				delete (ATC::Geometry::Mesh*)(*this)[defaultMeshName];
				delete (ATC::Poser::Node*)(*this)[defaultPropName];
			}

			NodePtr Environment::currentNode()
			{
				return m_currentNode;
			}

			void Environment::build()
			{
				while(!m_nodes.empty())
				{
					m_currentNode = m_nodes.front();
					NodeList newNodes = m_currentNode->process();
					m_nodes.pop();

					FOREACH(newNodes, node)
					{
						if((*node)->isAtom())
						{
							m_atoms.push_back(std::dynamic_pointer_cast<Atom, AbstractNode>(*node));
						}
						else
						{
							m_nodes.push(std::dynamic_pointer_cast<Node, AbstractNode>(*node));
						}
					}
				}

				m_currentNode = NULL;
			}

			void Environment::generate()
			{
				FOREACH(m_atoms, atom)
				{
					(*atom)->generate();
				}
			}

			void Environment::finalize()
			{
				FOREACH(m_finalizers, finalizer)
				{
					finalizer->second->finalize();
				}
			}

			AbstractNodePtr Environment::create(std::string templateName)
			{
				AbstractNodePtr newNode(m_nodeTemplates[templateName]->clone());
				newNode->name(templateName);
				(*newNode)["parent"] = (AbstractNodePtr)currentNode();
				return newNode;
			}

			NodePtr Environment::nodeTemplate(std::string name)
			{
				return m_nodeTemplates.find(name) == m_nodeTemplates.end()
					? nodeTemplate(name, NodePtr(dynamic_cast<Node*>((new Node(this))->name(name))))
					: std::dynamic_pointer_cast<Node, AbstractNode>(m_nodeTemplates[name]);
			}

			NodePtr Environment::nodeTemplate(std::string name, NodePtr node)
			{
				addTemplate(name, node);
				return node;
			}

			AtomPtr Environment::atomTemplate(std::string name)
			{
				return m_nodeTemplates.find(name) == m_nodeTemplates.end()
					? atomTemplate(name, AtomPtr(dynamic_cast<Atom*>((new Atom(this))->name(name))))
					: std::dynamic_pointer_cast<Atom, AbstractNode>(m_nodeTemplates[name]);
			}

			AtomPtr Environment::atomTemplate(std::string name, AtomPtr atom)
			{
				addTemplate(name, atom);
				return atom;
			}

			AtomPtr Environment::geomTemplate(std::string name, std::string file, Generators::Regrouper* regrouper)
			{
				AtomPtr atom = atomTemplate(name, Generators::BasicGeometry::atom(this, file, defaultMeshName, regrouper));
				atom->name(name);
				return atom;
			}

			AtomPtr Environment::propTemplate(std::string name, std::string file)
			{
				AtomPtr atom = atomTemplate(name, Generators::PoserProp::atom(this, file, defaultPropName));
				atom->name(name);
				return atom;
			}

			void Environment::addTemplate(std::string name, AbstractNodePtr node)
			{
				m_nodeTemplates[name] = node;
			}

			NodePtr Environment::node()
			{
				return node(NodePtr(new Node(this)));
			}

			NodePtr Environment::node(NodePtr n)
			{
				m_nodes.push(n);
				return n;
			}

			NodePtr Environment::node(std::string name)
			{
				return m_namedNodes.find(name) == m_namedNodes.end()
					? node(name, node())
					: m_namedNodes[name];
			}

			NodePtr Environment::node(std::string name, NodePtr n)
			{
				m_namedNodes[name] = node(n);
				return m_namedNodes[name];
			}

			AtomPtr Environment::atom()
			{
				AtomPtr a(new Atom(this));
				m_atoms.push_back(a);
				return a;
			}

			AtomPtr Environment::atom(AtomPtr a)
			{
				m_atoms.push_back(a);
				return a;
			}

			AtomPtr Environment::atom(std::string name)
			{
				return m_namedAtoms.find(name) == m_namedAtoms.end()
					? atom(name, atom())
					: m_namedAtoms[name];
			}

			AtomPtr Environment::atom(std::string name, AtomPtr n)
			{
				m_namedAtoms[name] = atom(n);
				return m_namedAtoms[name];
			}

			void Environment::addInitializer(std::string name,InitPtr init)
			{
				m_initializers[name] = init;
			}

			void Environment::addProcessor(std::string name, ProcPtr proc)
			{
				m_processors[name] = proc;
			}

			void Environment::addGenerator(std::string name, GenPtr gen)
			{
				m_generators[name] = gen;
			}

			void Environment::addFinalizer(std::string name, FinPtr fin)
			{
				m_finalizers[name] = fin;
			}

			InitPtr Environment::initializer(std::string key)
			{
				return m_initializers[key];
			}

			GenPtr Environment::generator(std::string key)
			{
				return m_generators[key];
			}

			ProcPtr Environment::processor(std::string key)
			{
				return m_processors[key];
			}
		
			FinPtr Environment::finalizer(std::string key)
			{
				return m_finalizers[key];
			}
		
			PropertyContainer* Environment::item(std::string key)
			{
				if(m_initializers.find(key) != m_initializers.end()) return dynamic_cast<PropertyContainer*>(m_initializers[key].get());
				if(m_generators.find(key) != m_generators.end()) return dynamic_cast<PropertyContainer*>(m_generators[key].get());
				if(m_processors.find(key) != m_processors.end()) return dynamic_cast<PropertyContainer*>(m_processors[key].get());
				if(m_finalizers.find(key) != m_finalizers.end()) return dynamic_cast<PropertyContainer*>(m_finalizers[key].get());
				if(m_namedNodes.find(key) != m_namedNodes.end()) return dynamic_cast<PropertyContainer*>(m_namedNodes[key].get());
				if(m_namedAtoms.find(key) != m_namedAtoms.end()) return dynamic_cast<PropertyContainer*>(m_namedAtoms[key].get());
				if(m_nodeTemplates.find(key) != m_nodeTemplates.end()) return dynamic_cast<PropertyContainer*>(m_nodeTemplates[key].get());
				return NULL;
			}
		}
	}
}
