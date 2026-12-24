#ifndef MATH_UTILITY
#define MATH_UTILITY

#include <vector>

namespace ATC
{
	namespace Math
	{
		void randomize();
		float rand(float min = 0.0f, float max = 1.0f);
		int rand(int min, int max);
		int gcd(int a, int b);
		float weightedAverage(std::vector<float> weights, std::vector<float> values);
	}
}

#endif