#include "fraction.hpp"
#include "utility.hpp"

namespace ATC
{
	namespace Math
	{
		Fraction::Fraction(int t, int b)
		{
			set(t, b);
		}

		void Fraction::set(int t, int b)
		{
			top(t);
			bottom(b);
		}

		void Fraction::top(int t)
		{
			m_top = t;
			_reduce();
		}

		int Fraction::top() const
		{
			return m_top;
		}

		void Fraction::bottom(int b)
		{
			m_bottom = b;
			_reduce();
		}

		int Fraction::bottom() const
		{
			return m_bottom;
		}

		float Fraction::value() const
		{
			return (float)top() / (float)bottom();
		}

		Fraction& Fraction::operator =(const Fraction& a)
		{
			set(a.top(), a.bottom());
			return *this;
		}

		bool Fraction::operator ==(const Fraction& a)
		{
			return a.top() == top() && a.bottom() == bottom();
		}

		bool Fraction::operator !=(const Fraction& a)
		{
			return !((*this)==a);
		}

		bool Fraction::operator >(const Fraction& a)
		{
			return value() > a.value();
		}

		bool Fraction::operator <(const Fraction& a)
		{
			return value() < a.value();
		}

		bool Fraction::operator >=(const Fraction& a)
		{
			return value() >= a.value();
		}

		bool Fraction::operator <=(const Fraction& a)
		{
			return value() <= a.value();
		}

		Fraction& Fraction::operator *=(const Fraction& a)
		{
			(*this) = (*this) * a;
			return *this;
		}

		Fraction& Fraction::operator *=(int a)
		{
			(*this) = (*this) * a;
			return *this;
		}

		Fraction operator *(const Fraction& a, const Fraction& b)
		{
			return Fraction(a.top() * b.top(), a.bottom() * b.bottom());
		}

		Fraction operator *(int& a, Fraction& b)
		{
			return Fraction(a * b.top(), b.bottom());
		}

		Fraction operator *(Fraction& a, int& b)
		{
			return Fraction(a.top() * b, a.bottom());
		}

		Fraction& Fraction::operator +=(const Fraction& a)
		{
			(*this) = (*this) + a;
			return *this;
		}

		Fraction& Fraction::operator +=(int a)
		{
			(*this) = (*this) + a;
			return *this;
		}

		Fraction operator +(Fraction& a, Fraction& b)
		{
			int top = a.top()*b.bottom() + b.top()*a.bottom();
			int bottom = a.bottom()*b.bottom();
			return Fraction(top, bottom);
		}

		Fraction operator +(int& a, Fraction& b)
		{
			return Fraction(a, 1) + b;
		}

		Fraction operator +(Fraction& a, int& b)
		{
			return a + Fraction(b, 1);
		}

		Fraction& Fraction::operator -=(const Fraction& a)
		{
			(*this) = (*this) - a;
			return *this;
		}

		Fraction& Fraction::operator -=(int a)
		{
			(*this) = (*this) - a;
			return *this;
		}

		Fraction operator -(Fraction& a, Fraction& b)
		{
			return a + Fraction(-b.top(), -b.bottom());
		}

		Fraction operator -(int& a, Fraction& b)
		{
			return Fraction(a, 1) - b;
		}

		Fraction operator -(Fraction& a, int& b)
		{
			return a - Fraction(b, 1);
		}

		Fraction& Fraction::operator /=(const Fraction& a)
		{
			(*this) = (*this) / a;
			return *this;
		}

		Fraction& Fraction::operator /=(int a)
		{
			(*this) = (*this) / a;
			return *this;
		}

		Fraction operator /(Fraction& a, Fraction& b)
		{
			return a * Fraction(b.bottom(), b.top());
		}

		Fraction operator /(int& a, Fraction& b)
		{
			return Fraction(a, 1) / b;
		}

		Fraction operator /(Fraction& a, int& b)
		{
			return a / Fraction(b, 1);
		}
		
		void Fraction::_reduce()
		{
			//Find greatest common divisor
			int divisor = gcd(m_top, m_bottom);

			m_top /= divisor;
			m_bottom /= divisor;

			//Normalize signs
			if(m_bottom < 0)
			{
				m_top = -m_top;
				m_bottom = -m_bottom;
			}
		}
	}
}