#include "value.hpp"

namespace ATC
{
	namespace AWE
	{
		Value::Value(const Value& val)
		{
			m_intVal = val.m_intVal;
			m_floatVal = val.m_floatVal;
			m_symbolVal = val.m_symbolVal;
			m_vectorVal = val.m_vectorVal;
			m_type = val.m_type;
		}

		Value::Value()
		{
			intVal(0);
		}

		Value::Value(int val)
		{
			intVal(val);
		}
		
		Value::Value(float val)
		{
			floatVal(val);
		}
		
		Value::Value(ATC::Math::Vector val)
		{
			vectorVal(val);
		}

		void Value::intVal(int val)
		{
			m_intVal = val;
			m_type = INT;
		}
		
		void Value::floatVal(float val)
		{
			m_floatVal = val;
			m_type = FLOAT;
		}
		
		void Value::symbolVal(Address val)
		{
			m_symbolVal = val;
			m_type = SYMBOL;
		}
		
		void Value::vectorVal(ATC::Math::Vector val)
		{
			m_vectorVal = val;
			m_type = VECTOR;
		}
		
		int Value::intVal()
		{
			if(isInt()) return m_intVal;
			if(isFloat()) return (int)m_floatVal;
			if(isSymbol()) return m_symbolVal;
			
			//TODO:  Throw exception
			return 0;
		}
		
		float Value::floatVal()
		{
			if(isFloat()) return m_floatVal;
			if(isInt()) return (float)m_intVal;
			if(isSymbol()) return (float)m_symbolVal;
			
			//TODO:  Throw exception
			return 0.0f;
		}
		
		Address Value::symbolVal()
		{
			if(isSymbol()) return m_symbolVal;
			if(isInt()) return m_intVal;
			if(isFloat()) return (int)m_floatVal;
			
			//TODO:  Throw exception
			return 0;
		}
		
		ATC::Math::Vector Value::vectorVal()
		{
			if(isVector()) return m_vectorVal;
			
			//TODO:  Throw exception
			return ATC::Math::Vector::Null;
		}
		
		bool Value::isInt()
		{
			return m_type == INT;
		}
		
		bool Value::isFloat()
		{
			return m_type == FLOAT;
		}
		
		bool Value::isNumber()
		{
			return isInt() || isFloat() || isSymbol();
		}
		
		bool Value::isSymbol()
		{
			return m_type == SYMBOL;
		}
		
		bool Value::isVector()
		{
			return m_type == VECTOR;
		}
	}
}
