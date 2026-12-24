#include "vm.hpp"
#include "atc/atc.hpp"
#include "boost/lexical_cast.hpp"

namespace ATC
{
	namespace AWE
	{
		VirtualMachine::VirtualMachine()
		{
			m_symbolMap["end"] = VM_END;
			m_heapPtr = 0;

			set("+",		std::shared_ptr<Function>(new Functions::Add()));
			set("-",		std::shared_ptr<Function>(new Functions::Sub()));
			set("*",		std::shared_ptr<Function>(new Functions::Mul()));
			set("/",		std::shared_ptr<Function>(new Functions::Div()));
			set("^",		std::shared_ptr<Function>(new Functions::Pow()));
			set("abs",		std::shared_ptr<Function>(new Functions::Abs()));
			set("perlin",	std::shared_ptr<Function>(new Functions::Perlin()));
			set("rPerlin",	std::shared_ptr<Function>(new Functions::RandPerlin()));
			set("noise",	std::shared_ptr<Function>(new Functions::Noise()));
			set("rNoise",	std::shared_ptr<Function>(new Functions::RandNoise()));
			set("fade",		std::shared_ptr<Function>(new Functions::Fade()));

			set("sin",	std::shared_ptr<Function>(new Functions::Sin()));
			set("cos",	std::shared_ptr<Function>(new Functions::Cos()));
			set("tan",	std::shared_ptr<Function>(new Functions::Tan()));
			set("asin",	std::shared_ptr<Function>(new Functions::Asin()));
			set("acos",	std::shared_ptr<Function>(new Functions::Acos()));
			set("atan",	std::shared_ptr<Function>(new Functions::Atan()));

			set("sqrt",		std::shared_ptr<Function>(new Functions::Sqrt()));
			set("exp",		std::shared_ptr<Function>(new Functions::Exp()));
			set("log",		std::shared_ptr<Function>(new Functions::Log()));
			set("min",		std::shared_ptr<Function>(new Functions::Min()));
			set("max",		std::shared_ptr<Function>(new Functions::Max()));
			set("sign",		std::shared_ptr<Function>(new Functions::Sign()));
			set("floor",	std::shared_ptr<Function>(new Functions::Floor()));

			set("<",	std::shared_ptr<Function>(new Functions::LessThan()));
			set(">",	std::shared_ptr<Function>(new Functions::GreaterThan()));
			set("<=",	std::shared_ptr<Function>(new Functions::LessThanOrEqual()));
			set(">=",	std::shared_ptr<Function>(new Functions::GreaterThanOrEqual()));
			set("==",	std::shared_ptr<Function>(new Functions::Equal()));
			set("!=",	std::shared_ptr<Function>(new Functions::NotEqual()));
			set("and",	std::shared_ptr<Function>(new Functions::And()));
			set("or",	std::shared_ptr<Function>(new Functions::Or()));
			set("not",	std::shared_ptr<Function>(new Functions::Not()));

			set("vector",	std::shared_ptr<Function>(new Functions::Vector()));
			set("vAdd",		std::shared_ptr<Function>(new Functions::VectorAdd()));
			set("vSub",		std::shared_ptr<Function>(new Functions::VectorSub()));
			set("vDot",		std::shared_ptr<Function>(new Functions::VectorDot()));
			set("vCross",	std::shared_ptr<Function>(new Functions::VectorCross()));
			set("length",	std::shared_ptr<Function>(new Functions::VectorMag()));
			set("length2",	std::shared_ptr<Function>(new Functions::VectorMagSquared()));
			set("vPerlin",	std::shared_ptr<Function>(new Functions::VectorPerlin()));
			set("vNoise",	std::shared_ptr<Function>(new Functions::VectorNoise()));
			set("vFade",	std::shared_ptr<Function>(new Functions::VectorFade()));

			set("vfMul",	std::shared_ptr<Function>(new Functions::VectorFloatMul()));
			set("vfDiv",	std::shared_ptr<Function>(new Functions::VectorFloatDiv()));
			set("fvMul",	std::shared_ptr<Function>(new Functions::FloatVectorMul()));

			set("set",	std::shared_ptr<Function>(new Functions::Set()));

		}
		
		OpCode VirtualMachine::getOpCode(std::string symbol)
		{
			return getAddress(symbol);
		}
		
		Address VirtualMachine::getAddress(std::string symbol)
		{
			if(m_symbolMap.find(symbol) == m_symbolMap.end())
			{
				m_symbolMap[symbol] = m_heapPtr++;
			}
			
			return m_symbolMap[symbol];
		}
		
		std::shared_ptr<Function> VirtualMachine::get(Address address)
		{
			if(address >= m_heapPtr)
			{
				//TODO:  Throw exception
			}
		
			return m_heap[address];
		}
		
		std::shared_ptr<Function> VirtualMachine::get(std::string symbol)
		{
			return get(getAddress(symbol));
		}
		
		void VirtualMachine::set(Address address, Value val)
		{
			if(address >= m_heapPtr)
			{
				//TODO:  Throw exception
			}
			
			set(address, std::shared_ptr<Function>(new Functions::ValueFunc(val)));
		}
		
		void VirtualMachine::set(std::string symbol, Value val)
		{
			set(getAddress(symbol), val);
		}

		void VirtualMachine::set(Address address, std::shared_ptr<Function> func)
		{
			m_heap[address] = func;
		}

		void VirtualMachine::set(std::string symbol, std::shared_ptr<Function> func)
		{
			set(getAddress(symbol), func);
		}
		
		Value VirtualMachine::pop()
		{
			Value val = m_stack.top();
			m_stack.pop();
			return val;
		}

		void VirtualMachine::push(Value val)
		{
			m_stack.push(val);
		}

		void VirtualMachine::run()
		{
			OpCode op;

			m_insPtr = 0;
			while((op = m_code[m_insPtr++]) != VM_END)
			{
				push(get(op)->call(this));
			}
		}

		void VirtualMachine::setCode(std::vector<std::string> ops)
		{
			ops.push_back("end");

			for(unsigned int i=0; i<ops.size(); i++)
			{
				std::string op = ops[i];
				try{
					//Try as integer first...
					int iVal = boost::lexical_cast<int, std::string>(op);
					set(op, iVal);
				}
				catch(...)
				{
					try{
						//...then as float...
						float fVal = boost::lexical_cast<float, std::string>(op);
						set(op, fVal);
					}
					catch(...)
					{
						//...else symbol is assumed
					}
				}
				m_code[i] = getAddress(op);
			}
		}
	}
}
