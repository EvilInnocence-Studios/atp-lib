#ifndef lsys_array_proc_h
#define lsys_array_proc_h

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
				class Array : public Processor
				{
					public:
						Array(Environment* env);

						LSYS_CLONE(Array);

						Array* addElement(std::string templateName, int minSize, int maxSize, float prob);
						Array* firstElement(std::string templateName, int size);
						Array* lastElement(std::string templateName, int size);

						void insert(NodeList& nodes, int& index, int& size, std::string elementTemplate, int minSize, int maxSize,
							ATC::Math::Vector& offset, ATC::Math::Vector baseOffset,
							ATC::Math::Vector& rotate, ATC::Math::Vector baseRotate,
							ATC::Math::Vector& scale, ATC::Math::Vector baseScale);

						NodeList process();
				};
			}
		}
	}
}

#endif
