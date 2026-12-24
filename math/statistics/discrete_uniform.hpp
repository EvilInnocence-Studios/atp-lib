#ifndef MATH_PROB_DIST_DISCRETE_UNIFORM
#define MATH_PROB_DIST_DISCRETE_UNIFORM

#include "distribution.hpp"

#include <vector>
#include <stdlib.h>

namespace ATC
{
	namespace Math
	{
		namespace Statistics
		{
			namespace Distributions
			{
				namespace Discrete
				{
					template<class T>
					class Uniform : public Distribution<T>
					{
						public:
							Uniform()
							{
							}

							Uniform(T min, T max)
							{
								add(min,max);
							}

							T operator()() const
							{
								return m_elements[rand() % m_elements.size()];
							}

							void add(T element)
							{
								m_elements.push_back(element);
							}

							void add(T min, T max)
							{
								for(T element = min; element <= max; element++)
								{
									add(element);
								}
							}

							void clear()
							{
								m_elements.clear();
							}

						private:
							std::vector<T> m_elements;
					};
				}
			}
		}
	}
}

#endif