#ifndef atc_alchemy_raw_heightmap_h
#define atc_alchemy_raw_heightmap_h

#include "heightmap.hpp"

#include <vector>

namespace ATC
{
	namespace Alchemy
	{
		class RawHeightmap : public HeightMap
		{
			public:
				RawHeightmap();

				void reset(unsigned int splits = 0);

				float width();
				void width(float w);

				float height();
				void height(float h);

				float getHeight(float x, float y);
				float getHeight(unsigned int x, unsigned int y);
				float getHeight(HeightMap::Point point);

			private:
				unsigned int _getIndex(float val, float size);

				float m_width, m_height;
				unsigned int m_resolution;
				std::vector<float> m_map;
		};
	};
}

#endif