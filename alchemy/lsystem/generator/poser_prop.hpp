#ifndef alchemy_lsys_gen_prop_h
#define alchemy_lsys_gen_prop_h

#include "../lsystem.hpp"
#include "../generator.hpp"

#include "atc/poser/nodes/root.hpp"

#include <memory>
#include <string>
#include <map>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;
			class Atom;

			namespace Generators
			{
				class PoserProp : public Generator
				{
					public:
						PoserProp(Environment* env);

						LSYS_CLONE(PoserProp);

						PoserProp* prop(std::string propName);
						PoserProp* load(std::string fileName);

						void generate();

						static AtomPtr atom(Environment* env, std::string propFile, std::string propName = "");

					private:
						ATC::Poser::Nodes::RootNode* m_propGlobal;
						std::shared_ptr<ATC::Poser::Nodes::RootNode> m_propLocal;

						std::map<std::string, unsigned int> m_propIndices;
				};
			}
		}
	}
}

#endif
