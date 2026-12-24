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
				NodeDefinition::~NodeDefinition()
				{
					unsigned int i;
					for(i=0;i<rules.size();i++)
					{
						delete rules[i];
					}
				}

				RuleList::RuleList(boost::spirit::classic::tree_match<char const*>::container_t& treeNode)
				{
					parseRule(treeNode[0]);
				}

				RuleList::~RuleList()
				{
					std::map<std::string, NodeDefinition*>::iterator iter;
					for(iter = nodeDefinitions.begin(); iter != nodeDefinitions.end(); iter++)
					{
						delete iter->second;
					}
				}

				std::auto_ptr<Node> RuleList::getTemplateNode(std::string nodeName, Node* parent)
				{
					if(nodeDefinitions.find(nodeName) != nodeDefinitions.end() && nodeDefinitions[nodeName]->builder.get())
					{
						std::auto_ptr<Node> n(nodeDefinitions[nodeName]->builder->newNodes(parent,NULL)[0]);
						return n;
					}
					else
					{
						std::auto_ptr<Node> n(new Node());
						n->type = nodeName;
						n->parent = parent;
						return n;
					}
				}

				std::vector<TransformRule*> RuleList::getRules(std::string nodeName)
				{
					return (nodeDefinitions.find(nodeName) != nodeDefinitions.end()) ? nodeDefinitions[nodeName]->rules : std::vector<TransformRule*>();
				}

				void RuleList::parseRule(ParseNode& treeNode)
				{
					boost::spirit::classic::parser_id id = treeNode.value.id();
					if(id == Parser::lSystemRuleListID)
					{
						unsigned int i;
						for(i=0;i<treeNode.children.size();i++)
						{
							parseRule(treeNode.children[i]);
						}
					}
					else if(id == Parser::transformRuleID)
					{
						addTransformRule(treeNode);
					}
					else if(id == Parser::nodeCreatorID)
					{
						addNodeCreator(treeNode);
					}
					else //if(id == Parser::geometryRuleID)
					{
						addCustomGeometry(treeNode);
					}
				}

				void RuleList::addNodeCreator(ParseNode& treeNode)
				{
					std::auto_ptr<SingleNodeCreator> c(new SingleNodeCreator(treeNode));

					if(nodeDefinitions.find(c->nodeName) == nodeDefinitions.end())
					{
						nodeDefinitions[c->nodeName] = new NodeDefinition();
					}

					nodeDefinitions[c->nodeName]->builder = c;
				}

				void RuleList::addTransformRule(ParseNode& treeNode)
				{
					TransformRule* r = new TransformRule(treeNode);

					if(nodeDefinitions.find(r->nodeName) == nodeDefinitions.end())
					{
						nodeDefinitions[r->nodeName] = new NodeDefinition();
					}

					nodeDefinitions[r->nodeName]->rules.push_back(r);
				}

				void RuleList::addCustomGeometry(ParseNode& treeNode)
				{
					std::string name		= getParseNodeText(treeNode.children[0]);
					std::string fileName	= getParseNodeText(treeNode.children[1]);

					customGeometries[name] = fileName;
				}
			}
		}
	}
}
