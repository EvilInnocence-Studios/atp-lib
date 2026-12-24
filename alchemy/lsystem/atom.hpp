#ifndef atc_alchemy_lsystem_atom_h
#define atc_alchemy_lsystem_atom_h

#include "abstract_node.hpp"

#include <vector>
#include <memory>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;
			class Generator;

			class Atom : public AbstractNode
			{
				public:
					Atom(Environment* env = NULL);

					bool isAtom();

					virtual Atom* clone();

					void generate();
					void addGenerator(GenPtr generator);

				private:
					std::vector<GenPtr> m_generators;
			};
		}
	}
}

#endif
