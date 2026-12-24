#include "point_index.hpp"

#include <limits>

namespace ATC
{
	namespace Alchemy
	{
		PointIndex PointIndex::average(PointIndex a, PointIndex b)
		{
			PointIndex result;
			result.x = a.x / 2 + b.x / 2;
			result.z = a.z / 2 + b.z / 2;

			return result;
		}

		unsigned int PointIndex::maxSize()
		{
			return MAX_INDEX_SIZE;
		}

		PointIndex::PointIndex()
		{
			x = 0;
			z = 0;
		}

		unsigned int PointIndex::xIndex()
		{
			return (x >= INDEX_MAX) ? 1 : 0;
		}

		unsigned int PointIndex::zIndex()
		{
			return (z >= INDEX_MAX) ? 1 : 0;
		}

		void PointIndex::pop(unsigned int levels)
		{
			xPop(levels);
			zPop(levels);
		}

		void PointIndex::xPop(unsigned int levels)
		{
			x = x << levels;
		}

		void PointIndex::zPop(unsigned int levels)
		{
			z = z << levels;
		}

		void PointIndex::push(unsigned int levels)
		{
			xPush(levels);
			zPush(levels);
		}

		void PointIndex::xPush(unsigned int levels)
		{
			x = x >> levels;
		}

		void PointIndex::zPush(unsigned int levels)
		{
			z = z >> levels;
		}
	}
}
