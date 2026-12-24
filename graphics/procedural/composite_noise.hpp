#ifndef GRAPHICS_COMPOSITE_NOISE_H
#define GRAPHICS_COMPOSITE_NOISE_H

#include <vector>
#include "atc/graphics/procedural/composite.hpp"
#include "atc/graphics/procedural/perlin_noise.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			template<class NoiseT>
			class CompositeNoise : public Composite
			{
				public:
					CompositeNoise(float freqInitial = 1.0, float ampInitial = 1.0, int octaves = 8, float freqFalloff = 2.0, float ampFalloff = 2.0)
					{
						int i;
						for(i=0;i<octaves;i++)
						{
							float scaling = freqInitial / pow(freqFalloff,i);
							float amp = ampInitial / pow(ampFalloff,i);
							add(NoiseT::create(Math::Vector(scaling,scaling,scaling),amp).release());
						}
					}

				protected:
					virtual float transform(float value)
					{
						return value / 2.0;
					}
			};
			
			typedef CompositeNoise<PerlinNoise> Turbulence;
			typedef CompositeNoise<RidgedNoise> RidgedMultiFractal;
		}
	}
}

#endif
