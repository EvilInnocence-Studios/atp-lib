#include "options.hpp"

namespace ATC
{
	namespace Input
	{
		Options::Options(int argc, char* argv[]) : m_options("Allowed Options"), m_parsed(false)
		{
			m_argc = argc;
			m_argv = argv;
			m_options.add_options()("help,h", "Display help text");
		}

		Options& Options::addFlag(std::string name, std::string desc)
		{
			m_options.add_options()(name.c_str(), desc.c_str());

			return *this;
		}

		unsigned int Options::count(std::string name)
		{
			if(!m_parsed) parse();
			return m_varMap.count(name.c_str());
		}

		void Options::parse()
		{
			m_parsed = true;
			boost::program_options::store(
				boost::program_options::command_line_parser(m_argc, m_argv)
					.options(m_options)
					.positional(m_positionalOptions)
					.run()
				,m_varMap
			);
		}

		boost::program_options::options_description Options::options()
		{
			return m_options;
		}
	}
}