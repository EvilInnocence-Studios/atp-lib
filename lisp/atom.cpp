#include "atom.hpp"

#include "atc/string.hpp"

namespace ATC
{
	namespace Lisp
	{
		Atom::Atom()
		{
			int i = 0;
			unsigned int ui = 0;

			set(i);
			set(ui);
			set(0.0f);
		}

		void Atom::set(int val)
		{
			m_type = Atom::INT;
			m_intVal = val;
		}

		void Atom::set(unsigned int val)
		{
			m_type = Atom::SYMBOL;
			m_symbolVal = val;
		}

		void Atom::set(float val)
		{
			m_type = Atom::FLOAT;
			m_floatVal = val;
		}

		void Atom::set(std::string val)
		{
			m_type = Atom::STRING;
			m_stringVal = val;
		}

		void Atom::set(ATC::Math::Vector val)
		{
			m_type = Atom::VECTOR;
			m_vectorVal = val;
		}

		int Atom::intVal()
		{
			return m_intVal;
		}

		unsigned int Atom::symbolVal()
		{
			return m_symbolVal;
		}

		float Atom::floatVal()
		{
			return m_floatVal;
		}

		std::string Atom::stringVal()
		{
			return m_stringVal;
		}

		ATC::Math::Vector Atom::vectorVal()
		{
			return m_vectorVal;
		}

		std::string Atom::print()
		{
			switch(m_type)
			{
				case Atom::INT:		return ATC::String::toString<>(intVal());		break;
				case Atom::FLOAT:	return ATC::String::toString<>(floatVal());		break;
				case Atom::STRING:	return stringVal();								break;
				case Atom::SYMBOL:	return ATC::String::toString<>(symbolVal());	break;
				case Atom::VECTOR:	return vectorVal().toString();					break;
				default:			return "";										break;
			}
		}

		std::vector<std::string> Atom::assembly()
		{
			std::vector<std::string> ops;
			ops.push_back(stringVal());
			return ops;
		}
	}
}
