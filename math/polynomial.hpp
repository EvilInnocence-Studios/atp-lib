#ifndef MATH_POLYNOMIAL_H
#define MATH_POLYNOMIAL_H

namespace ATC
{
	namespace Math
	{
		template<int power>
		class Polynomial;

		template<int power>
		class Polynomial
		{
			public:
				Polynomial()
				{
					coefficients[0] = 1.0;
					int i;
					for(i = 0; i<power; i++) coefficients[i+1] = 0.0;
				}
				
				float& operator[](int index)
				{
					return coefficients[index];
				}
				
				float operator()(float x)
				{
					int i;
					float total = coefficients[0];
					for(i=0;i<power;i++)
					{
						total *= x;
						total += coefficients[i+1];
					}
					
					return total;
				}
				
				Polynomial<power-1> derivative()
				{
					Polynomial<power-1> dFunc;
					
					int i;
					for(i=0;i<power;i++)
					{
						dfunc[i] = coefficients[i] * (float)(power - i);
					}
					
					return dFunc;
				}
				
				Polynomial<power+1> integral()
				{
					Polynomial<power+1> iFunc;
					
					int i;
					for(i=0;i<=power;i++)
					{
						iFunc[i] = coefficients[i] / (float)(power + 1 - i);
					}
					
					return iFunc;
				}
				
			protected:
				float coefficients[power+1];
		};

		namespace Equation
		{
			class Linear : public Math::Polynomial<1>
			{
				public:
					Linear() : a(coefficients[0]),b(coefficients[1]) {}
				
					float& a;
					float& b;
			};
			
			class Quadratic : public Math::Polynomial<2>
			{
				public:
					Quadratic() : a(coefficients[0]),b(coefficients[1]),c(coefficients[2]) {}
				
					float& a;
					float& b;
					float& c;
			};
			
			class Cubic : public Math::Polynomial<3>
			{
				public:
					Cubic() : a(coefficients[0]),b(coefficients[1]),c(coefficients[2]),d(coefficients[3]) {}
				
					float& a;
					float& b;
					float& c;
					float& d;
			};
			
			class Quartic : public Math::Polynomial<4>
			{
				public:
					Quartic() : a(coefficients[0]),b(coefficients[1]),c(coefficients[2]),d(coefficients[3]),e(coefficients[4]) {}
				
					float& a;
					float& b;
					float& c;
					float& d;
					float& e;
			};
		}		
	}
}

#endif
