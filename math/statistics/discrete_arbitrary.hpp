#ifndef MATH_PROB_DIST_DISCRETE_ARBITRARY
#define MATH_PROB_DIST_DISCRETE_ARBITRARY

#include "distribution.hpp"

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
					class Arbitrary
					{
						public:
							Arbitrary() :  m_weightTotal(0.0f),	m_elements(0)
							{
							}

							Arbitrary(Arbitrary<T>& src)
							{
								m_weightTotal = src.m_weightTotal;
								m_elements = src.m_elements;
								m_element = src.m_element;
								m_left.reset(new Arbitrary<T>(*(src.m_left.get())));
								m_right.reset(new Arbitrary<T>(*(src.m_right.get())));
							}

							void add(float weight, T element)
							{
								switch(m_elements)
								{
									//New tree
									case 0:
										m_element = element;
										break;
									//Leaf node
									case 1:
										m_left.reset(new Arbitrary<T>);
										m_right.reset(new Arbitrary<T>);
										m_left->add(m_weightTotal,m_element);
										m_right->add(weight,element);
										break;
									//Subnodes already exist
									default:
										if(m_left->m_elements < m_right->m_elements)
										{
											m_left->add(weight,element);
										}
										else
										{
											m_right->add(weight,element);
										}
										break;
								}

								m_elements++;
								m_weightTotal += weight;
							}

							T get()
							{
								return get(ATC::Math::rand(0.0f,m_weightTotal));
							}

							T get(float weight)
							{
								if(m_elements == 1) return m_element;

								return weight <= m_left->m_weightTotal
									? m_left->get(weight)
									: m_right->get(weight - m_left->m_weightTotal);
							}

							void normalizeWeights()
							{
								_normalizeWeights(m_weightTotal);
							}

						private:
							void _normalizeWeights(float totalWeight)
							{
								m_weightTotal /= totalWeight;
								if(m_left.get()) m_left->_normalizeWeights(totalWeight);
								if(m_right.get()) m_right->_normalizeWeights(totalWeight);
							}

							std::auto_ptr<Arbitrary<T> > m_left;
							std::auto_ptr<Arbitrary<T> > m_right;

							float m_weightTotal;
							T m_element;
							unsigned int m_elements;
					};
				}
			}
		}
	}
}


#endif