#ifndef input_options_h
#define input_options_h

#include "atc/string.hpp"

#include <string>

#include <boost/program_options.hpp>

#define OPTION(options, type, name, default) options.count(name) ? options.get<type>(name) : default

namespace ATC
{
	namespace Input
	{
		class Options
		{
			public:
				Options(int argc, char* argv[]);

				Options& addFlag(std::string name, std::string desc);

				template<class T>
				Options& addOption(std::string name, std::string desc, bool positional = false)
				{
					m_options.add_options()(name.c_str(), boost::program_options::value<T>(), desc.c_str());

					if(positional)
					{
						m_positionalOptions.add(name.c_str(), 1);
					}

					return *this;
				}

				template<class T>
				Options& addOption(std::string name, std::string desc, T defaultValue, bool positional = false)
				{
					m_options.add_options()(name.c_str(), boost::program_options::value<T>()->default_value(defaultValue, ATC::String::toString<>(T).c_str()), desc.c_str());

					if(positional)
					{
						m_positionalOptions.add(name.c_str(), 1);
					}

					return *this;
				}

				template<class T>
				T get(std::string name)
				{
					if(!m_parsed) parse();

					return m_varMap[name.c_str()].as<T>();
				}

				unsigned int count(std::string name);

				boost::program_options::options_description options();

			private:
				void parse();

				int m_argc;
				char** m_argv;
				bool m_parsed;
				boost::program_options::options_description m_options;
				boost::program_options::positional_options_description m_positionalOptions;
				boost::program_options::variables_map m_varMap;
		};
	}
}

#endif
