#ifndef atc_alchemy_infinite_landscape_h
#define atc_alchemy_infinite_landscape_h

#include "atc/math/vector.hpp"
#include "atc/algorithms/opencl.hpp"
#include "point_index.hpp"
#include "heightmap.hpp"

#include <vector>
#include <map>

#include <boost/smart_ptr.hpp>

#define CACHE_BLOCK_SIZE    64 //must be a power of 2
#define CACHE_BLOCK_LEVELS   6 //2^LEVELS must equal SIZE
#define MIN_BLOCK_LEVEL      1 //Minimum number of block levels
#define CACHE_BLOCK_LOD_SEP  2 //must be less than LEVELS
#define MAX_CACHE_SIZE    4096 //maximum number of cache blocks to store

namespace ATC
{
	namespace Alchemy
	{
		class InfiniteLandscape : public HeightMap
		{
			public:
				InfiniteLandscape(ATC::Algorithms::OpenCL* openCl, ATC::Math::Vector origin, float size);

				float getHeight(float x, float z);
				float getHeight(unsigned int x, unsigned int z);
				float getHeight(HeightMap::Point point);
				void reset();

			private:
				class Cache
				{
					private:
						class Block
						{
							public:
								Block(Block* parent, Cache* cache, ATC::Algorithms::OpenCL* openCl, ATC::Math::Vector origin, float pointSpacing);
								~Block();

								float getHeight(PointIndex fullPointIndex);

								bool equals(PointIndex index);

								void clear();
								void persist();

							private:
								Block* _getBlock(PointIndex blockIndex, unsigned int offset);
								float _getHeight(PointIndex pointIndex);

								void _calculateHeights();

								std::auto_ptr<Block> m_subBlocks[2][2];

								ATC::Algorithms::OpenCL* m_openCl;
								Cache* m_cache;

								Block* m_parent;

								ATC::Math::Vector m_origin;
								float m_pointSpacing;
								bool m_initialized;
								float m_heights[CACHE_BLOCK_SIZE*CACHE_BLOCK_SIZE];
						};

					public:
						Cache(ATC::Algorithms::OpenCL* openCl, ATC::Math::Vector origin, float pointSpacing);
						~Cache();

						float getHeight(PointIndex index);

						void add(Block* block);
						void remove(Block* block);

					private:
						Block* m_rootBlock;
				};

				ATC::Algorithms::OpenCL* m_openCl;
				float m_size;
				ATC::Math::Vector m_origin;
				std::auto_ptr<Cache> m_cache;
		};
	}
}

#endif
