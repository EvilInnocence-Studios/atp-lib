#ifndef lisp_atom_h
#define lisp_atom_h

#include "atc/math.hpp"
#include "node.hpp"

#include <vector>
#include <string>

namespace ATC
{
	namespace Lisp
	{
		class Atom : public Node
		{
			public:
				Atom();

				enum Type {INT, FLOAT, SYMBOL, STRING, VECTOR};

				void set(int val);
				void set(unsigned int val);
				void set(float val);
				void set(std::string val);
				void set(ATC::Math::Vector val);

				int intVal();
				unsigned int symbolVal();
				float floatVal();
				std::string stringVal();
				ATC::Math::Vector vectorVal();

				std::string print();
				std::vector<std::string> assembly();

			private:
				Type m_type;

				int m_intVal;
				float m_floatVal;
				unsigned int m_symbolVal;
				std::string m_stringVal;
				ATC::Math::Vector m_vectorVal;
		};
	}
}

#endif
