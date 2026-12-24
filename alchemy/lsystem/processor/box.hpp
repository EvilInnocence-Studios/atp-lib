#ifndef lsys_box_proc_h
#define lsys_box_proc_h

#include "../processor.hpp"

#include "atc/math/vector.hpp"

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
				class Box : public Processor
				{
					public:
						Box(Environment* env);

						LSYS_CLONE(Box);

						Box* floor(std::string templateName, ATC::Math::Vector offset);
						Box* ceiling(std::string templateName, ATC::Math::Vector offset);
						Box* wall(std::string templateName, ATC::Math::Vector offset);

						NodeList process();

					private:
						void addSubNode(
							NodeList& nodes,
							std::string elementTemplate,
							ATC::Math::Vector elementOffset,
							float length,
							float width,
							float height,
							float rotation,
							ATC::Math::Vector offset,
							std::string name
						);
				};
			}
		}
	}
}

#endif
