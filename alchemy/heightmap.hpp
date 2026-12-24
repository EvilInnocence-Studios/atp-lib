#ifndef atc_alchemy_heightmap_h
#define atc_alchemy_heightmap_h

#include "point_index.hpp"
#include "atc/math/vector.hpp"

namespace ATC
{
	namespace Alchemy
	{
		class HeightMap
		{
			public:
				struct Point
				{
					ATC::Math::Vector* point;
					PointIndex index;
				};

				virtual ~HeightMap(){}
				virtual float getHeight(float x, float z) = 0;
				virtual float getHeight(unsigned int x, unsigned int z) = 0;
				virtual float getHeight(Point index) = 0;
		};
	}
}

#endif
