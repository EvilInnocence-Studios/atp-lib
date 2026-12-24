#ifndef atc_awe_heightmap_h
#define atc_awe_heightmap_h

#include "atc/geometry.hpp"
#include "atc/alchemy/heightmap.hpp"
#include "vm.hpp"

#include <string>

namespace ATC
{
	namespace AWE
	{
		class HeightMap : public ATC::Alchemy::HeightMap
		{
			public:
				class Options
				{
					public:
						Options();

						float xMin;
						float yMin;
						float xMax;
						float yMax;
						unsigned int xRes;
						unsigned int yRes;
						bool normalizeHeights;
				};

				void setCode(std::string code);

				float getHeight(float x, float z);
				float getHeight(unsigned int x, unsigned int z);
				float getHeight(HeightMap::Point point);

				std::auto_ptr<ATC::Geometry::Mesh> getMesh(Options options);

			private:
				VirtualMachine m_vm;
		};
	}
}

#endif
