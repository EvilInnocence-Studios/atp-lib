#ifndef GRAPHICS_PERLIN_H
#define GRAPHICS_PERLIN_H

#include "atc/math/vector.hpp"
#include "atc/graphics/procedural/func3d.hpp"
#include "atc/math/polynomial.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			//Algorithm from: http://mrl.nyu.edu/~perlin/noise/
			class PerlinNoise : public Function3d
			{
				public:
					PerlinNoise(Math::Vector s = Math::Vector(1,1,1), float amp = 1.0) : scaling(s), amplitude(amp)
					{
						fade[0] =   6.0;
						fade[1] = -15.0;
						fade[2] =  10.0;
					}
					
					static std::auto_ptr<PerlinNoise> create(Math::Vector s = Math::Vector(1,1,1), float amp = 1.0);
					
					float operator()(Math::Vector v);
					float operator()(float x = 0.0, float y = 0.0, float z = 0.0);
					
				protected:
					//Override this to transform the noise
					virtual float transform(float noise);
				
					float getNoise(float x = 0.0, float y = 0.0, float z = 0.0);
					
				private:
					//Linear interpolation between a and b with 0 <= t <= 1
					float lerp(float t, float a, float b);
					float grad(int hash, float x, float y, float z);
					
					Math::Polynomial<5> fade;
					Math::Vector scaling;
					float amplitude;
					
					static const int p[];
			};
			
			class RidgedNoise : public PerlinNoise
			{
				public:
					RidgedNoise(Math::Vector s = Math::Vector(1,1,1), float amp = 1.0) : PerlinNoise(s,amp) {}

					static std::auto_ptr<RidgedNoise> create(Math::Vector s = Math::Vector(1,1,1), float amp = 1.0);
				
				protected:
					virtual float transform(float noise);
			};
		}
	}
}

#endif
