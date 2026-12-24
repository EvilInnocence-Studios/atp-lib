#ifndef atc_awe_value_h
#define atc_awe_value_h

#include "awe.hpp"

#include "atc/math.hpp"

namespace ATC
{
	namespace AWE
	{
		class Value
		{
			public:
				Value();
				Value(const Value& val);
				Value(int val);
				Value(float val);
				Value(ATC::Math::Vector val);
			
				void intVal(int val);
				void floatVal(float val);
				void symbolVal(Address val);
				void vectorVal(ATC::Math::Vector val);
				
				int intVal();
				float floatVal();
				Address symbolVal();
				ATC::Math::Vector vectorVal();
				
				bool isInt();
				bool isFloat();
				bool isNumber();
				bool isSymbol();
				bool isVector();
				
			private:
				enum Type {INT, FLOAT, SYMBOL, VECTOR};
				Type m_type;
			
				int m_intVal;
				float m_floatVal;
				Address m_symbolVal;
				ATC::Math::Vector m_vectorVal;
		};
	}
}

#endif