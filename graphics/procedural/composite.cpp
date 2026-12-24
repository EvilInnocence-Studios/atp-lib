#include "composite.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			Function3d& Composite::operator[](int index)
			{
				return functions[index];
			}
			
			void Composite::add(Function3d* func)
			{
				functions.push_back(func);
			}
			
			float Composite::operator()(float x, float y,  float z)
			{
				float total = initialValue();
				
				int i;
				for(i=0;i<(int)functions.size();i++)
				{
					total = combine(total,functions[i](x,y,z));
				}
				return transform(total);
			}
			
			float Composite::transform(float value)
			{
				return value;
			}

			float Composite::initialValue()
			{
				return 0.0;
			}
			
			float Composite::combine(float first, float second)
			{
				return first + second;
			}
		}
	}
}
