#ifndef ATC_GRAPHICS_PROCEDURAL_LSYSTEM_H
#define ATC_GRAPHICS_PROCEDURAL_LSYSTEM_H

#include <map>
#include <vector>

#include <boost/spirit/include/classic_core.hpp>
#include <boost/spirit/include/classic_ast.hpp>
#include <boost/spirit/include/classic_parse_tree.hpp>
#include <boost/spirit/include/classic_tree_to_xml.hpp>

#include "l_systems/parser.hpp"
#include "atc/math/vector.hpp"
#include "atc/geometry/mesh/mesh.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				typedef boost::spirit::classic::node_val_data<const char *,boost::spirit::classic::nil_t> ParseNodeData;
				typedef boost::spirit::classic::tree_node<ParseNodeData> ParseNode;

				std::string getParseNodeText(ParseNode treeNode);

				class Node;
				class Function;
				class Property;
				class Equation;
				class RuleList;

				struct Environment
				{
					Node* thisNode;
				};

				class Object
				{
					public:
						Object(std::string f);

						void deleteNodes();

						void process();

						std::vector<Node*> getNodes();

						std::auto_ptr<ATC::Geometry::Mesh> getGeometry();

						void xml();

						bool full();

					private:
						std::string formula;
						std::vector<Node*> nodes;
						std::auto_ptr<Environment> environment;
						std::auto_ptr<RuleList> rules;
						std::auto_ptr<Parser> parser;
						tree_parse_info<> info;
				};

				//--Condition classes:  Condition, CompountCondition, SimpleCondition--//

				class Condition
				{
					public:
						Condition(){}

						static std::auto_ptr<Condition> create(ParseNode& treeNode);

						virtual bool check(Node* thisNode) = 0;
				};

				//TODO:  Need to determine best way to do proper operator precedence
				class CompoundCondition : public Condition
				{
					public:
						CompoundCondition(ParseNode& treeNode)
						{
							parseCondition(treeNode);
						}

						bool check(Node* thisNode);

					private:
						void parseCondition(ParseNode& treeNode);

						std::string conjunction;
						std::auto_ptr<Condition> left, right;
				};

				class SimpleCondition : public Condition
				{
					public:
						SimpleCondition(ParseNode& treeNode)
						{
							parseCondition(treeNode);
						}

						bool check(Node* thisNode);

					private:
						void parseCondition(ParseNode& treeNode);

						std::string comparator;
						std::auto_ptr<Equation> left, right;
				};

				//--Equation classes:  Equation, Value, CompoundEquation, Function, Property--//

				class Equation
				{
					public:
						Equation(){}

						static std::auto_ptr<Equation> create(ParseNode& treeNode);

						virtual float value(Node* thisNode) = 0;
				};

				class Value : public Equation
				{
					public:
						Value(ParseNode& treeNode)
						{
							parseValue(treeNode);
						}

						float value(Node* thisNode);

					private:
						void parseValue(ParseNode& treeNode);

						float val;
				};

				//TODO:  Need to determine best way to do proper operator precedence
				class CompoundEquation : public Equation
				{
					public:
						CompoundEquation(ParseNode& treeNode)
						{
							parseEquation(treeNode);
						}

						float value(Node* thisNode);

					private:
						void parseEquation(ParseNode& treeNode);

						std::string eqnOperator;
						std::auto_ptr<Equation> left, right;
				};

				class Function : public Equation
				{
					public:
						Function(ParseNode& treeNode)
						{
							parseFunction(treeNode);
						}
						~Function();

						float value(Node* thisNode);
						static float dispatch(std::string name, std::vector<float> params, Node* thisNode);

					private:
						void parseFunction(ParseNode& treeNode);

						std::string name;
						std::vector<Equation*> parameters;
				};

				class Property : public Equation
				{
					public:
						Property(){}
						Property(ParseNode& treeNode)
						{
							parseProperty(treeNode);
						}

						float value(Node* thisNode);
						float& get(Node* thisNode);
						float& operator()(Node* thisNode);

						std::string objRef;
						std::string varName;

					private:
						void parseProperty(ParseNode& treeNode);
				};

				//--Expression class--//

				class Expression
				{
					public:
						Expression();
						Expression(ParseNode& treeNode)
						{
							parseExpression(treeNode);
						}

						void evaluate(Node* thisNode);

					private:
						void parseExpression(ParseNode& treeNode);

						std::auto_ptr<Property> propertyRef;
						std::auto_ptr<Equation> equation;
				};

				//--NodeCreator classes:  NodeCreator, SingleNodeCreator, ConditionalNodeCreator--//

				class NodeCreator
				{
					public:
						NodeCreator(){};

						static std::auto_ptr<NodeCreator> create(ParseNode& treeNode);

						virtual std::vector<Node*> newNodes(Node* parent, RuleList* rules) = 0;
				};

				class SingleNodeCreator : public NodeCreator
				{
					public:
						SingleNodeCreator(){}
						SingleNodeCreator(ParseNode& treeNode)
						{
							parseCreator(treeNode);
						}
						~SingleNodeCreator();

						std::vector<Node*> newNodes(Node* parent, RuleList* rules);

						std::string nodeName,geometry,material;
						std::vector<Expression*> initializers;

					private:
						void parseCreator(ParseNode& treeNode);
						void parseExpressionList(ParseNode& treeNode);
						void parseGeometry(ParseNode& treeNode);
						void parseMaterial(ParseNode& treeNode);
				};

				class ConditionalNodeCreator : public NodeCreator
				{
					public:
						ConditionalNodeCreator(){}
						ConditionalNodeCreator(ParseNode& treeNode)
						{
							parseCreator(treeNode);
						}
						~ConditionalNodeCreator();

						std::vector<Node*> newNodes(Node* parent, RuleList* rules);

					private:
						void parseCreator(ParseNode& treeNode);
						std::vector<NodeCreator*> parseCreatorList(ParseNode& treeNode);

						std::auto_ptr<Condition> condition;
						std::vector<NodeCreator*> matchedCreators;
						std::vector<NodeCreator*> nonMatchedCreators;
				};

				//--TransformRule class--//

				class TransformRule
				{
					public:
						TransformRule(ParseNode& treeNode)
						{
							parseRule(treeNode);
						}
						~TransformRule();

						bool checkCondition(Node* thisNode);
						std::vector<Node*> newNodes(Node* parent,RuleList* rules);

						std::string nodeName;
						std::auto_ptr<Condition> condition;
						std::vector<NodeCreator*> generators;

					private:
						void parseRule(ParseNode& treeNode);
				};

				//--NodeDefinition class--//

				class NodeDefinition
				{
					public:
						NodeDefinition(){}
						~NodeDefinition();

						std::auto_ptr<SingleNodeCreator> builder;
						std::vector<TransformRule*> rules;
				};

				//--RuleList class--//

				class RuleList
				{
					public:
						RuleList(boost::spirit::classic::tree_match<char const*>::container_t& treeNode);
						~RuleList();

						std::vector<TransformRule*> getRules(std::string nodeName);
						std::auto_ptr<Node> getTemplateNode(std::string name, Node* parent);

						std::map<std::string, NodeDefinition*> nodeDefinitions;
						std::map<std::string, std::string> customGeometries;

					private:
						void parseRule(ParseNode& treeNode);
						void addTransformRule(ParseNode& treeNode);
						void addNodeCreator(ParseNode& treeNode);
						void addCustomGeometry(ParseNode& treeNode);
				};

				//--Node class--//

				class Node
				{
					public:
						Node();
						Node(Node& src);

						float& operator[](std::string varName);
						float& attribute(std::string varName);
						bool isSet(std::string name);

						std::string type;
						Node* parent;

						std::string toString();

						void inheritAttributes();

						Math::Vector position(Math::Vector p = Math::Vector::Null, bool useInitialRotation = true);
						Math::Vector globalUp();
						Math::Vector up();
						Math::Vector rotate(Math::Vector point);
						Math::Vector unRotate(Math::Vector point);
						Math::Vector offset(Math::Vector point);

						std::auto_ptr<ATC::Geometry::Mesh> getGeometry(RuleList* rules);

						std::string geometry,material;

					private:
						std::map<std::string,float> properties;
				};

				//Geometry functions
				namespace Geometry
				{
					std::auto_ptr<ATC::Geometry::Mesh> create(Node* node,RuleList* rules);

					std::auto_ptr<ATC::Geometry::Mesh> custom(Node* node, std::string fileName);
					std::auto_ptr<ATC::Geometry::Mesh> sphere(Node* node);
					std::auto_ptr<ATC::Geometry::Mesh> block(Node* node);
					std::auto_ptr<ATC::Geometry::Mesh> cylinder(Node* node);
					std::auto_ptr<ATC::Geometry::Mesh> cone(Node* node);
					std::auto_ptr<ATC::Geometry::Mesh> spline(Node* node);
				}
			}
		}
	}
}

#endif
