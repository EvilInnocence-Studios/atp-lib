#include "../l_system.hpp"
#include "parser.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				std::auto_ptr<Condition> Condition::create(ParseNode& treeNode)
				{
					boost::spirit::classic::parser_id id = treeNode.value.id();

					if(id == Parser::comparatorID)
					{
						std::auto_ptr<Condition> c(new SimpleCondition(treeNode));
						return c;
					}
					else //if(id == Parser::conjunctionID)
					{
						std::auto_ptr<Condition> c(new CompoundCondition(treeNode));
						return c;
					}
				}

				void CompoundCondition::parseCondition(ParseNode& treeNode)
				{
					conjunction = getParseNodeText(treeNode);
					left  = Condition::create(treeNode.children[0]);
					right = Condition::create(treeNode.children[1]);
				}

				bool CompoundCondition::check(Node* thisNode)
				{
					return
						(conjunction == "&&") ? left->check(thisNode) && right->check(thisNode) :
						(conjunction == "||") ? left->check(thisNode) || right->check(thisNode) :
						true;
				}

				void SimpleCondition::parseCondition(ParseNode& treeNode)
				{
					comparator = getParseNodeText(treeNode);
					left  = Equation::create(treeNode.children[0]);
					right = Equation::create(treeNode.children[1]);
				}

				bool SimpleCondition::check(Node* thisNode)
				{
					return
						(comparator == "==") ? left->value(thisNode) == right->value(thisNode) :
						(comparator == "!=") ? left->value(thisNode) != right->value(thisNode) :
						(comparator == "<>") ? left->value(thisNode) != right->value(thisNode) :
						(comparator == "<=") ? left->value(thisNode) <= right->value(thisNode) :
						(comparator == ">=") ? left->value(thisNode) >= right->value(thisNode) :
						(comparator == "<")  ? left->value(thisNode) <  right->value(thisNode) :
						(comparator == ">")  ? left->value(thisNode) >  right->value(thisNode) :
						true;
				}
			}
		}
	}
}
