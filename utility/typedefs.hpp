#ifndef UTILITY_TYPEDEFS
#define UTILITY_TYPEDEFS

#include <utility>

namespace ATC
{
	namespace Containers
	{
		template<class T>
		class Indexed : private std::pair<unsigned int,T>
		{
			public:
				Indexed(){}
				Indexed(unsigned int index, T obj)
				{
					first = index;
					second = obj;
				}

				unsigned int& index()
				{
					return first;
				}

				void index(unsigned int index)
				{
					first = index;
				}

				T& object()
				{
					return second;
				}

				void object(T obj)
				{
					second = obj;
				}
		};
	}
}

#endif
