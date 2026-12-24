#include "l_system.hpp"
#include "l_systems/parser.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				std::string getParseNodeText(ParseNode treeNode)
				{
					boost::spirit::classic::node_val_data<>::container_t::iterator iter = treeNode.value.begin();
					std::string text;

					while(iter!=treeNode.value.end())
					{
						text += *iter;
						iter++;
					}

					return text;
				}
			}
		}
	}
}
