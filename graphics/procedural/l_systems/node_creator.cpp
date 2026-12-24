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
				//--NodeCreator functions--//

				std::auto_ptr<NodeCreator> NodeCreator::create(ParseNode& treeNode)
				{
					boost::spirit::classic::parser_id id = treeNode.value.id();
					if(id == Parser::nodeCreatorID)
					{
						std::auto_ptr<NodeCreator> p(new SingleNodeCreator(treeNode));
						return p;
					}
					else //if(id == Parser::nodeCreatorListId)
					{
						std::auto_ptr<NodeCreator> p(new ConditionalNodeCreator(treeNode));
						return p;
					}
				}

				//--SingleNodeCreator functions--//

				SingleNodeCreator::~SingleNodeCreator()
				{
					unsigned int i;
					for(i=0;i<initializers.size();i++)
					{
						delete initializers[i];
					}
				}

				void SingleNodeCreator::parseCreator(ParseNode& treeNode)
				{
					//	get node name
					nodeName = getParseNodeText(treeNode.children[0]);

					switch(treeNode.children.size())
					{
						case 1:
							return;
							break;
						case 2:
							if(treeNode.children[1].value.id() == Parser::expressionListID)
							{
								parseExpressionList(treeNode.children[1]);
							}
							else
							{
								parseGeometry(treeNode.children[1]);
							}
							break;
						case 3:
							parseExpressionList(treeNode.children[1]);
							parseGeometry(treeNode.children[2]);
							break;
						case 4:
							parseExpressionList(treeNode.children[1]);
							parseGeometry(treeNode.children[2]);
							parseMaterial(treeNode.children[3]);
							break;
					}
				}

				void SingleNodeCreator::parseExpressionList(ParseNode& treeNode)
				{
					unsigned int i;
					for(i=0;i<treeNode.children.size();i++)
					{
						initializers.push_back(new Expression(treeNode.children[i]));
					}
				}

				void SingleNodeCreator::parseGeometry(ParseNode& treeNode)
				{
					geometry = getParseNodeText(treeNode);
				}

				void SingleNodeCreator::parseMaterial(ParseNode& treeNode)
				{
					material = getParseNodeText(treeNode);
				}

				std::vector<Node*> SingleNodeCreator::newNodes(Node* parent, RuleList* rules)
				{
					Node* node = rules == NULL ? new Node() : rules->getTemplateNode(nodeName,parent).release();

					node->parent = parent;
					node->inheritAttributes();

					node->type = nodeName;
					if(geometry.length() > 0) node->geometry = geometry;
					if(material.length() > 0) node->material = material;

					//Initialize the node
					unsigned int i;
					for(i=0;i<initializers.size();i++)
					{
						initializers[i]->evaluate(node);
					}

					std::vector<Node*> newNodes;
					newNodes.push_back(node);

					return newNodes;
				}

				//--ConditionalNodeCreator functions--//

				ConditionalNodeCreator::~ConditionalNodeCreator()
				{
					unsigned int i;
					for(i=0;i<matchedCreators.size();i++)
					{
						delete matchedCreators[i];
					}
					for(i=0;i<nonMatchedCreators.size();i++)
					{
						delete nonMatchedCreators[i];
					}
				}

				std::vector<NodeCreator*> ConditionalNodeCreator::parseCreatorList(ParseNode& treeNode)
				{
					std::vector<NodeCreator*> creators;

					boost::spirit::classic::parser_id id = treeNode.value.id();

					if(id == Parser::generatorListID)
					{
						unsigned int i;
						for(i=0;i<treeNode.children.size();i++)
						{
							creators.push_back(NodeCreator::create(treeNode.children[i]).release());
						}
					}
					else //if(id == Parser::nodeCreatorListID || id == Parser::nodeCreatorID)
					{
						creators.push_back(NodeCreator::create(treeNode).release());
					}

					return creators;
				}

				void ConditionalNodeCreator::parseCreator(ParseNode& treeNode)
				{
					condition = Condition::create(treeNode.children[0].children[0]);
					matchedCreators = parseCreatorList(treeNode.children[1]);
					if(treeNode.children.size() > 2)
					{
						nonMatchedCreators = parseCreatorList(treeNode.children[2]);
					}
				}

				std::vector<Node*> ConditionalNodeCreator::newNodes(Node* parent, RuleList* rules)
				{
					std::vector<NodeCreator*>& generators = condition->check(parent) ? matchedCreators : nonMatchedCreators;
					
					std::vector<Node*> newNodes;
					unsigned int i;
					for(i=0;i<generators.size();i++)
					{
						std::vector<Node*> curNodes = generators[i]->newNodes(parent,rules);
						newNodes.insert(newNodes.end(),curNodes.begin(),curNodes.end());
					}

					return newNodes;
				}
			}
		}
	}
}
