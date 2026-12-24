#ifndef atc_alchemy_point_index_h
#define atc_alchemy_point_index_h

#include <limits>

#define INDEX_TYPE     unsigned __int64
#define MAX_INDEX_SIZE (sizeof(INDEX_TYPE))
#define INDEX_MAX      ((INDEX_TYPE)(1) << (MAX_INDEX_SIZE - 1))

namespace ATC
{
	namespace Alchemy
	{
		class PointIndex
		{
			public:
				static PointIndex average(PointIndex a, PointIndex b);
				static unsigned int maxSize();

				PointIndex();

				unsigned int xIndex();
				unsigned int zIndex();

				void pop(unsigned int levels = 1);
				void xPop(unsigned int levels = 1);
				void zPop(unsigned int levels = 1);

				void push(unsigned int levels = 1);
				void xPush(unsigned int levels = 1);
				void zPush(unsigned int levels = 1);

				INDEX_TYPE x;
				INDEX_TYPE z;
		};
	}
}

#endif