#ifndef MATH_WD_H
#define MATH_WD_H

#include <vector>

namespace ATC
{
	namespace Math
	{
		template<class T>
		class WeightedDistribution
		{
			struct Value
			{
				T value;
				int weight;
			};

			public:
				WeightedDistribution();

				WeightedDistribution* addValue(Value value)
				{
					values.push_back(value);
					return this;
				}
				
				T& operator[](int index)
				{
					return value(index);
				}
				
				T& value(int index)
				{
					return values[index].value;
				}
				
				int& weight(int index)
				{
					return values[index].weight;
				}

				T& fetch()
				{
					int totalWeight;

					int i;
					for(i=0;i<(int)values.size();i++)
					{
						totalWeight += weight(i);
					}

					int result = rand() % totalWeight;
					
					i = -1;
					do
					{
						i++;
						result -= weight(i);
					}while(result > 0);
					
					return values[i].value;
				}

			private:
				std::vector<Value> values;
		};
	}
}

#endif
