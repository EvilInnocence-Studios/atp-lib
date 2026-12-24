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
				TransformRule::~TransformRule()
				{
					unsigned int i;
					for(i=0;i<generators.size();i++)
					{
						delete generators[i];
					}
				}

				bool TransformRule::checkCondition(Node* thisNode)
				{
					return !condition.get() || condition->check(thisNode);
				}

				std::vector<Node*> TransformRule::newNodes(Node* parent, RuleList* rules)
				{
					std::vector<Node*> newNodes;
					unsigned int i;
					for(i=0;i<generators.size();i++)
					{
						//TODO:  need to get template node here
						std::vector<Node*> curNodes = generators[i]->newNodes(parent,rules);
						newNodes.insert(newNodes.end(),curNodes.begin(),curNodes.end());
					}

					return newNodes;
				}

				void TransformRule::parseRule(ParseNode& treeNode)
				{
					nodeName = getParseNodeText(treeNode.children[0]);

					boost::spirit::classic::parser_id id = treeNode.children[1].value.id();

					//Parse generator list
					ParseNode& creatorList = (id==Parser::conditionID) ? treeNode.children[2] : treeNode.children[1];
					unsigned int i;
					for(i=0;i<creatorList.children.size();i++)
					{
						generators.push_back(NodeCreator::create(creatorList.children[i]).release());
					}

					//Parse condition if there is one
					if(id == Parser::conditionID)
					{
						condition = Condition::create(treeNode.children[1].children[0]);
					}
				}
			}
		}
	}
}
