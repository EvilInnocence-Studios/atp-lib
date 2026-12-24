#ifndef MATH_PROB_DIST
#define MATH_PROB_DIST

namespace ATC
{
	namespace Math
	{
		namespace Statistics
		{
			template <class T>
			class Distribution
			{
				public:
					virtual T operator()() = 0;
			};

			namespace Distributions
			{
				typedef Distribution<float> RealBase;
			}
		}
	}
}

#endif