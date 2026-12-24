#ifndef atc_awe_vm_h
#define atc_awe_vm_h

#include <map>
#include <string>
#include <stack>
#include <vector>

#include "function.hpp"
#include "value.hpp"
#include "atc/graphics/procedural/perlin_noise.hpp"

#define AWE_MEM_SIZE 4096
#define AWE_CODE_SIZE 4096

#define VM_END -1

namespace ATC
{
	namespace AWE
	{
		class Function;

		class VirtualMachine
		{
			public:
				VirtualMachine();
				
				void setCode(std::vector<std::string> ops);
				void run();
				
				OpCode getOpCode(std::string symbol);
				Address getAddress(std::string symbol);
				
				std::shared_ptr<Function> get(Address address);
				std::shared_ptr<Function> get(std::string symbol);
				
				void set(Address address, Value val);
				void set(std::string symbol, Value val);
				void set(Address address, std::shared_ptr<Function> func);
				void set(std::string symbol, std::shared_ptr<Function> func);
				
				Value pop();
				void push(Value val);
				
			private:
				std::map<std::string, Address> m_symbolMap;
				std::stack<Value> m_stack;
				std::shared_ptr<Function> m_heap[AWE_MEM_SIZE];
				OpCode m_code[AWE_CODE_SIZE];
				
				int m_insPtr;
				int m_heapPtr;
		};
	}
}

#endif