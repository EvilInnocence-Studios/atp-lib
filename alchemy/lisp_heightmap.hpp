#ifndef atc_lisp_heightmap_h
#define atc_lisp_heightmap_h

#include "heightmap.hpp"
#include "atc/graphics/procedural/awe/vm.hpp"

#include <string>

namespace ATC
{
	namespace Alchemy
	{
		class LispHeightmap : public HeightMap
		{
			public:
				float getHeight(float x, float y);
				float getHeight(unsigned int x, unsigned int y);
				float getHeight(HeightMap::Point point);

				void setCode(std::string code);

			private:
				ATC::AWE::VirtualMachine m_vm;
		};
	}
}

#endif
