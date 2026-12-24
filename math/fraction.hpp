#ifndef atc_math_fraction_h
#define atc_math_fraction_h

namespace ATC
{
	namespace Math
	{
		class Fraction
		{
			public:
				Fraction(int top = 0, int bottom = 1);

				void set(int top, int bottom);

				void top(int t);
				int top() const;

				void bottom(int b);
				int bottom() const;

				float value() const;

				Fraction& operator =(const Fraction& a);

				bool operator ==(const Fraction& a);
				bool operator !=(const Fraction& a);
				bool operator >(const Fraction& a);
				bool operator <(const Fraction& a);
				bool operator >=(const Fraction& a);
				bool operator <=(const Fraction& a);

				Fraction& operator *=(const Fraction& a);
				Fraction& operator *=(int a);
				friend Fraction operator *(const Fraction& a, const Fraction& b);
				friend Fraction operator *(int& a, Fraction& b);
				friend Fraction operator *(Fraction& a, int& b);

				Fraction& operator +=(const Fraction& a);
				Fraction& operator +=(int a);
				friend Fraction operator +(const Fraction& a, const Fraction& b);
				friend Fraction operator +(int& a, const Fraction& b);
				friend Fraction operator +(const Fraction& a, int& b);

				Fraction& operator -=(const Fraction& a);
				Fraction& operator -=(int a);
				friend Fraction operator -(const Fraction& a, const Fraction& b);
				friend Fraction operator -(int& a, const Fraction& b);
				friend Fraction operator -(const Fraction& a, int& b);

				Fraction& operator /=(const Fraction& a);
				Fraction& operator /=(int a);
				friend Fraction operator /(const Fraction& a, const Fraction& b);
				friend Fraction operator /(int& a, const Fraction& b);
				friend Fraction operator /(const Fraction& a, int& b);

			private:
				void _reduce();

				int m_top;
				int m_bottom;
		};
	};
}

#endif
