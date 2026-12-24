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
				std::auto_ptr<Equation> Equation::create(ParseNode& treeNode)
				{
					boost::spirit::classic::parser_id id = treeNode.value.id();
					if(id == Parser::equationID)
					{
						return Equation::create(treeNode.children[0]);
					}
					else if(id == Parser::functionID)
					{
						std::auto_ptr<Equation> e(new Function(treeNode));
						return e;
					}
					else if(id == Parser::propertyNameID)
					{
						std::auto_ptr<Equation> e(new Property(treeNode));
						return e;
					}
					else if(id == Parser::variableID)
					{
						std::auto_ptr<Equation> e(new Value(treeNode));
						return e;
					}
					else //if(id == Parser::eqnOperatorID)
					{
						std::auto_ptr<Equation> e(new CompoundEquation(treeNode));
						return e;
					}
				}

				void Value::parseValue(ParseNode& treeNode)
				{
					val = (float)strtod(getParseNodeText(treeNode).c_str(),NULL);
				}

				float Value::value(Node* thisNode)
				{
					return val;
				}

				void CompoundEquation::parseEquation(ParseNode& treeNode)
				{
					eqnOperator = getParseNodeText(treeNode)[0];
					left  = Equation::create(treeNode.children[0]);
					right = Equation::create(treeNode.children[1]);
				}

				float CompoundEquation::value(Node* thisNode)
				{
					switch(eqnOperator[0])
					{
						case '+':	return left->value(thisNode) + right->value(thisNode);		break;
						case '-':	return left->value(thisNode) - right->value(thisNode);		break;
						case '*':	return left->value(thisNode) * right->value(thisNode);		break;
						case '/':	return left->value(thisNode) / right->value(thisNode);		break;
						case '^':	return pow(left->value(thisNode),right->value(thisNode));	break;
						default:	return 0.0f;												break;
					}
				}

				Function::~Function()
				{
					unsigned int i;
					for(i=0;i<parameters.size();i++)
					{
						delete parameters[i];
					}
				}

				void Function::parseFunction(ParseNode& treeNode)
				{
					name = getParseNodeText(treeNode.children[0]);

					unsigned int i;
					for(i=0;i<treeNode.children[1].children.size();i++)
					{
						parameters.push_back(Equation::create(treeNode.children[1].children[i]).release());
					}
				}

				float Function::value(Node* thisNode)
				{
					std::vector<float> params;

					unsigned int i;
					for(i=0;i<parameters.size();i++)
					{
						params.push_back(parameters[i]->value(thisNode));
					}

					return Function::dispatch(name,params,thisNode);
				}

				void Property::parseProperty(ParseNode& treeNode)
				{
					objRef  = getParseNodeText(treeNode.children[0]);
					varName = getParseNodeText(treeNode.children[1]);
				}

				float Property::value(Node* thisNode)
				{
					Node* node = (objRef == "this") ? thisNode : thisNode->parent;
					return node->attribute(varName);
				}
			}
		}
	}
}
