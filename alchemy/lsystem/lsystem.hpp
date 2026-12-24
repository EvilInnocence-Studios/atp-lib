#ifndef atc_alchemy_lsystem_h
#define atc_alchemy_lsystem_h

#include <vector>
#include <queue>
#include <set>
#include <memory>
#include <exception>

#include "atc/geometry.hpp"

#define LSYS_EXCEPTION(name) class name : public std::exception{public: const char* what();}
#define LSYS_CLONE(className) className* clone(Environment* env) {return new className(*this);}

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class AbstractNode;
			class Node;
			class Atom;
			class Initializer;
			class Processor;
			class Generator;
			class Finalizer;
			class Environment;

			typedef std::shared_ptr<AbstractNode> AbstractNodePtr;
			typedef std::shared_ptr<Atom> AtomPtr;
			typedef std::shared_ptr<Node> NodePtr;
			typedef std::shared_ptr<Initializer> InitPtr;
			typedef std::shared_ptr<Processor> ProcPtr;
			typedef std::shared_ptr<Generator> GenPtr;
			typedef std::shared_ptr<Finalizer> FinPtr;
			typedef std::shared_ptr<Environment> EnvPtr;

			typedef std::set<std::shared_ptr<AbstractNode> > NodeList;
			typedef std::queue<std::shared_ptr<Node> > NodeQueue;
			typedef std::vector<std::shared_ptr<Atom> > AtomList;

			namespace Exception
			{
				LSYS_EXCEPTION(RegistryMissingEnvironment);
				LSYS_EXCEPTION(MissingRequiredProperty);
				LSYS_EXCEPTION(InvalidPropertyType);
			}

			EnvPtr create(std::string definition);

			void savePoserProp(std::string objName, std::string propName, ATC::Geometry::Mesh* mesh);
		}
	}
}

#endif
