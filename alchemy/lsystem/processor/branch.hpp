#ifndef lsys_branch_proc_h
#define lsys_branch_proc_h

#include "../processor.hpp"

#include <string>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;

			namespace Processors
			{
				class Branch : public Processor
				{
					public:
						Branch(Environment* env);

						LSYS_CLONE(Branch);

						NodeList process();

					private:
						AbstractNodePtr sprout(NodeList& nodes, std::string templateName, float length, int curPos, AbstractNodePtr rootNode);
				};
			}
		}
	}
}

#endif
