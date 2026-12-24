#include "atom.hpp"
#include "generator.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Atom::Atom(Environment* env) : AbstractNode(env)
			{
			}

			bool Atom::isAtom()
			{
				return true;
			}

			Atom* Atom::clone()
			{
				Atom* newAtom = new Atom(*this);
				newAtom->setup(env());
				return newAtom;
			}

			void Atom::generate()
			{
				init();
				FOREACH(m_generators, gen)
				{
					(*gen)->baseNode(shared_from_this());
					(*gen)->generate();
				}
			}

			void Atom::addGenerator(std::shared_ptr<Generator> generator)
			{
				m_generators.push_back(generator);
			}
		}
	}
}