#ifndef MATH_GRADIENT_H
#define MATH_GRADIENT_H

#include <vector>

namespace ATC
{
	namespace Math
	{
		template<class T>
		class Gradient
		{
			public:
				Gradient(T f, double tol = 0.0001)
				{
					function = f;
					tolerance = tol;
				}
				
				std::vector<double> operator()(std::vector<double> args)
				{
					//Calculate and return gradient
					double curVal = function(args);
					
					std::vector<double> gradient;
					
					int i;
					for(i=0;i<(int)args.size();i++)
					{
						args[i] += tolerance;
						double newVal = function(args);
						double df = (newVal - curVal) / tolerance;
						gradient.push_back(df);
						args[i] -= tolerance;
					}
					
					return gradient;
				}
				
			private:
				T function;
				double tolerance;
		};
			
	}
}

#endif
