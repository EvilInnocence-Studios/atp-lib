#ifndef lsys_reg_h
#define lsys_reg_h

#include "lsystem.hpp"

#define LSYS_REG(name, className, type, ptrType) ATC::Alchemy::Lsystem::Registry::getRegistry().register##type(name, ptrType(new className(ATC::Alchemy::Lsystem::Registry::getRegistry().env())))
#define LSYS_REG_GEN(name, className)  LSYS_REG(name, className, Generator, GenPtr)
#define LSYS_REG_INIT(name, className) LSYS_REG(name, className, Initializer, InitPtr)
#define LSYS_REG_PROC(name, className) LSYS_REG(name, className, Processor, ProcPtr)
#define LSYS_REG_FIN(name, className) LSYS_REG(name, className, Finalizer, FinPtr)

#include <string>
#include <map>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;

			class Registry
			{
				public:
					Registry(Environment* e = NULL);

					static Registry& getRegistry(Environment* e = NULL);

					void env(Environment* e);
					Environment* env();

					bool registerGenerator(std::string name, GenPtr obj);
					bool registerInitializer(std::string name, InitPtr obj);
					bool registerProcessor(std::string name, ProcPtr obj);
					bool registerFinalizer(std::string name, FinPtr obj);

					GenPtr generator(std::string name);
					InitPtr initializer(std::string name);
					ProcPtr processor(std::string name);
					FinPtr finalizer(std::string name);

				private:
					Environment* m_env;
					std::map<std::string, GenPtr> m_generators;
					std::map<std::string, InitPtr> m_initializers;
					std::map<std::string, ProcPtr> m_processors;
					std::map<std::string, FinPtr> m_finalizers;
			};
		}
	}
}

#endif
