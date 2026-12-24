#include "utility.hpp"

#include <stdlib.h>
#include <time.h>

namespace ATC
{
	namespace Math
	{
		void randomize()
		{
			::srand((unsigned int)time(NULL));
		}

		float rand(float min, float max)
		{
			return ((float)::rand() / (float)RAND_MAX) * (max - min) + min;
		}

		int rand(int min, int max)
		{
			return ::rand() % (max-min+1) + min;
		}

		int gcd(int a, int b)
		{
			if(b == 0) return a;

			return gcd(b, a % b);
		}

		float weightedAverage(std::vector<float> weights, std::vector<float> values)
		{
			float totalWeights = 0.0f;
			float totalValues = 0.0f;
			for(unsigned int i=0; i<weights.size(); i++)
			{
				totalValues += values[i] * weights[i];
				totalWeights += weights[i];
			}

			return totalValues / totalWeights;
		}
	}
}
