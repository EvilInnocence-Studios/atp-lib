#include "infinite_landscape.hpp"

namespace ATC
{
	namespace Alchemy
	{
		//----------------------------------//

		InfiniteLandscape::Cache::Block::Block(Block* parent, Cache* cache, ATC::Algorithms::OpenCL* openCl, ATC::Math::Vector origin, float pointSpacing)
		{
			m_parent = parent;
			m_cache = cache;
			m_origin = origin;
			m_pointSpacing = pointSpacing;
			m_openCl = openCl;

			m_initialized = false;
		}

		InfiniteLandscape::Cache::Block::~Block()
		{
			m_cache->remove(this);
		}

		float InfiniteLandscape::Cache::Block::getHeight(PointIndex fullPointIndex)
		{
			unsigned int size = 0;
			PointIndex temp = fullPointIndex;
			while(temp.x > 0 || temp.z > 0)
			{
				size++;
				temp.xPop();
				temp.zPop();
			}

			unsigned int blockLevel;

			//Get the "ideal" block level
			if(size < CACHE_BLOCK_LEVELS) size = CACHE_BLOCK_LEVELS;
			blockLevel = size - CACHE_BLOCK_LEVELS + MIN_BLOCK_LEVEL;

			//Increment level until we get to an actual level
			while(blockLevel % CACHE_BLOCK_LOD_SEP !=0) blockLevel++;

			//Assign block index
			PointIndex blockIndex = fullPointIndex;

			//Pop off block index
			fullPointIndex.pop(blockLevel);

			//Assign point index
			PointIndex pointIndex = fullPointIndex;
			pointIndex.push(PointIndex::maxSize() - CACHE_BLOCK_LEVELS);

			return _getBlock(blockIndex, blockLevel)->_getHeight(pointIndex);
		}

		void InfiniteLandscape::Cache::Block::clear()
		{
			m_initialized = false;
			m_subBlocks[0][0].reset(NULL);
			m_subBlocks[0][1].reset(NULL);
			m_subBlocks[1][0].reset(NULL);
			m_subBlocks[1][1].reset(NULL);
		}

		void InfiniteLandscape::Cache::Block::persist()
		{
			//TODO:  Dind a better way to persist
		}

		InfiniteLandscape::Cache::Block* InfiniteLandscape::Cache::Block::_getBlock(PointIndex blockIndex, unsigned int offset)
		{
			//Bottomed out, return this
			if(offset == 0)
			{
				//Mark this block and all parent blocks as accessed to persist it in the cache
				persist();

				return this;
			}

			//Get the local index of the needed sub-block
			unsigned int x = blockIndex.xIndex();
			unsigned int z = blockIndex.zIndex();

			//Create the sub-block if needed
			if(m_subBlocks[x][z].get() == NULL)
			{
				float newSpacing = m_pointSpacing / 2.0f;
				ATC::Math::Vector newOrigin = m_origin;
				newOrigin.x += (float)x * newSpacing * CACHE_BLOCK_SIZE;
				newOrigin.z += (float)z * newSpacing * CACHE_BLOCK_SIZE;

				m_subBlocks[x][z].reset(new Block(this, m_cache, m_openCl, newOrigin, newSpacing));

				//TODO:  Add to container that keeps track of accesses
			}

			//Shift index
			blockIndex.pop();

			return m_subBlocks[x][z]->_getBlock(blockIndex, offset - 1);
		}

		float InfiniteLandscape::Cache::Block::_getHeight(PointIndex pointIndex)
		{
			_calculateHeights();

			unsigned int x = 0;
			unsigned int z = 0;
			for(unsigned int i=0; i<CACHE_BLOCK_LEVELS; i++)
			{
				x = x * 2 + pointIndex.xIndex();
				z = z * 2 + pointIndex.zIndex();
				pointIndex.xPop();
				pointIndex.zPop();
			}

			return m_heights[z*CACHE_BLOCK_SIZE+x];
		}

		void InfiniteLandscape::Cache::Block::_calculateHeights()
		{
			if(m_initialized) return;

			//Get the size of the output array
			unsigned int itemCount = CACHE_BLOCK_SIZE*CACHE_BLOCK_SIZE;
			unsigned int byteSize = itemCount * sizeof(float);

			//Setup the opencl parameters
			float params[3];
			params[0] = m_origin.x;
			params[1] = m_origin.z;
			params[2] = m_pointSpacing;

			//Setup the dimensions of the data
			m_openCl->dimensions(2);
			m_openCl->dimensionSize(0, CACHE_BLOCK_SIZE);
			m_openCl->dimensionSize(1, CACHE_BLOCK_SIZE);

			//Add the buffers to opencl
			m_openCl->addBuffer(0, 3 * sizeof(float), params);
			m_openCl->addBuffer(1, byteSize, m_heights);

			//Calculate the results
			m_openCl->run();
			m_openCl->fetchResults(0, byteSize, m_heights);

			m_initialized = true;
		}

		//----------------------------------//

		InfiniteLandscape::Cache::Cache(ATC::Algorithms::OpenCL* openCl, ATC::Math::Vector origin, float pointSpacing)
		{
			m_rootBlock = new Block(NULL, this, openCl, origin, pointSpacing);
			add(m_rootBlock);
		}

		InfiniteLandscape::Cache::~Cache()
		{
		}

		void InfiniteLandscape::Cache::add(Block* block)
		{
			//TODO:  Find better way to persist
		}

		void InfiniteLandscape::Cache::remove(Block* block)
		{
			//TODO:  Find better way to persist
		}

		float InfiniteLandscape::Cache::getHeight(PointIndex index)
		{
			return m_rootBlock->getHeight(index);
		}

		//----------------------------------//

		InfiniteLandscape::InfiniteLandscape(ATC::Algorithms::OpenCL* openCl, ATC::Math::Vector origin, float size)
		{
			m_size = size;
			m_origin = origin;
			m_openCl = openCl;
			reset();
		}

		void InfiniteLandscape::reset()
		{
			float pointSpacing = m_size / (float)CACHE_BLOCK_SIZE;
			m_cache.reset(new Cache(m_openCl, m_origin, pointSpacing));
		}

		float InfiniteLandscape::getHeight(float x, float y)
		{
			return 0.0f;
		}

		float InfiniteLandscape::getHeight(unsigned int x, unsigned int y)
		{
			return 0.0f;
		}

		float InfiniteLandscape::getHeight(HeightMap::Point point)
		{
			return m_cache->getHeight(point.index);
		}
	}
}
