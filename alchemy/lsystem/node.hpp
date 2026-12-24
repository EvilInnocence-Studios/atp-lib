#ifndef atc_alchemy_lsystem_node_h
#define atc_alchemy_lsystem_node_h

#include "lsystem.hpp"
#include "abstract_node.hpp"
#include "atc/math/vector.hpp"

#include <vector>
#include <map>
#include <string>
#include <memory>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Property;
			class Initializer;
			class Processor;
			class Environment;

			class Node : public AbstractNode
			{
				public:

					Node(Environment* env = NULL);
					~Node();

					virtual Node* clone();

					bool isAtom();

					NodeList process();
					ProcPtr addProcessor(ProcPtr processor);

				private:
					std::vector<ProcPtr> m_processors;
			};
		}
	}
}

#endif
