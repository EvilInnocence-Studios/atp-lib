#include "raw_heightmap.hpp"

#include "atc/math/vector.hpp"

#include <math.h>

namespace ATC
{
	namespace Alchemy
	{
		RawHeightmap::RawHeightmap()
		{
			width(1.0f);
			height(1.0f);
			reset(10);
		}

		void RawHeightmap::reset(unsigned int splits)
		{
			if(splits != 0)
			{
				m_resolution = (unsigned int)(pow(2.0f,(float)splits));
			}

			unsigned int size = (m_resolution+1)*(m_resolution+1);

			m_map.clear();
			m_map.resize(size, 0.0f);
		}

		float RawHeightmap::width()
		{
			return m_width;
		}

		void RawHeightmap::width(float w)
		{
			m_width = w;
		}

		float RawHeightmap::height()
		{
			return m_height;
		}

		void RawHeightmap::height(float h)
		{
			m_height = h;
		}

		float RawHeightmap::getHeight(float x, float y)
		{
			if(fabs(x) > m_width / 2.0f) return 0.0f;
			if(fabs(y) > m_height / 2.0f) return 0.0f;

			unsigned int indexX = _getIndex(x, m_width);
			unsigned int indexY = _getIndex(y, m_height);

			return getHeight(indexX, indexY);
		}

		float RawHeightmap::getHeight(unsigned int x, unsigned int y)
		{
			unsigned int index = y * (m_resolution + 1) + x;
			return m_map[index];
		}

		float RawHeightmap::getHeight(HeightMap::Point point)
		{
			return getHeight(point.point->x, point.point->x);
		}

		unsigned int RawHeightmap::_getIndex(float val, float size)
		{
			return (unsigned int)((val / size + 0.5) * (float)m_resolution);
		}
	}
}
