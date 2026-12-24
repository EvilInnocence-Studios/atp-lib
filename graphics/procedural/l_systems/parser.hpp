#ifndef ATC_GRAPHICS_PROCEDURAL_LSYSTEM_PARSER_H
#define ATC_GRAPHICS_PROCEDURAL_LSYSTEM_PARSER_H

#include <boost/spirit/include/classic_core.hpp>
#include <boost/spirit/include/classic_ast.hpp>
#include <boost/spirit/include/classic_parse_tree.hpp>
#include <boost/spirit/include/classic_tree_to_xml.hpp>

#include <iostream>
#include <stack>
#include <functional>
#include <string>
#include <cassert>

#include <map>

#include "atc/string.hpp"

using namespace BOOST_SPIRIT_CLASSIC_NS;

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				struct Parser : public grammar<Parser>
				{
				    static const int varNameID					=  1;
					static const int eqnOperatorID				=  2;
					static const int propertyNameID				=  3;
					static const int fileNameID					=  4;
					static const int variableID					=  5;
					static const int equationID					=  6;
					static const int functionID					=  7;
					static const int parameterListID			=  8;
					static const int expressionID				=  9;
					static const int expressionListID			= 10;
					static const int conjunctionID				= 11;
					static const int comparatorID				= 12;
					static const int nodeCreatorID				= 13;
					static const int nodeCreatorListID			= 14;
					static const int generatorListID			= 15;
					static const int conditionID				= 16;
					static const int transformRuleID			= 17;
					static const int geometryRuleID				= 18;
					static const int lSystemRuleID				= 19;
					static const int lSystemRuleListID			= 20;
					static const int objectRefID				= 21;
				
				    template <typename ScannerT>
				    struct definition
				    {
				        definition(Parser const& /*self*/)
				        {
							character					= alphaCharacter | range_p('0','9');
							alphaCharacter				= alpha_p | ch_p("_");
							varName						= leaf_node_d[alphaCharacter >> *(character)];
							objectRef					= leaf_node_d[str_p("this") | str_p("parent")];
							propertyName				= objectRef >> no_node_d[ch_p(".")] >> varName;
							fileName					= leaf_node_d[*(~ch_p(":") & ~ch_p("*") & ~ch_p("?") & ~ch_p('"') & ~ch_p("<") & ~ch_p(">") & ~ch_p("|"))];

							variable					= propertyName | real_p;

							eqnOperator					= ch_p("+") | ch_p("-") | ch_p("/") | ch_p("*") | ch_p("^");
							equation					= (function | inner_node_d[ch_p("(") >> equation >> ch_p(")")] | variable) >> *(root_node_d[eqnOperator] >> equation);

							parameterList				= no_node_d[ch_p("[")] >> !(gen_pt_node_d[equation] >> *(no_node_d[ch_p(",")] >> gen_pt_node_d[equation])) >> no_node_d[ch_p("]")];
							function					= varName >> gen_pt_node_d[parameterList];

							expression					= propertyName >> no_node_d[ch_p("=")] >> equation;
							expressionList				= !(expression >> *(no_node_d[ch_p(",")] >> expression));

							conjunction					= str_p("&&") | str_p("||");
							comparator					= str_p("==") | str_p("!=") | str_p("<>") | str_p("<=") | str_p(">=") | str_p("<") | str_p(">");
							condition					= ((gen_pt_node_d[equation] >> root_node_d[comparator] >> gen_pt_node_d[equation]) | (no_node_d[ch_p("(")] >> condition >> no_node_d[ch_p(")")])) >> *(root_node_d[conjunction] >> condition);

							nodeCreatorList				= gen_pt_node_d[nodeCreator] | (no_node_d[ch_p("{")] >> gen_pt_node_d[condition] >> no_node_d[ch_p("?")] >> generatorList >> !(no_node_d[ch_p(":")] >> generatorList) >> no_node_d[ch_p("}")]);
							generatorList				= (nodeCreatorList) >> *(no_node_d[ch_p(",")] >> nodeCreatorList);

							nodeCreator					= varName >> !(no_node_d[ch_p("(")] >> gen_pt_node_d[expressionList] >> no_node_d[ch_p(")")]) >> !(no_node_d[ch_p("=")] >> varName >> !(no_node_d[ch_p("|")] >> varName));
							transformRule				= varName >> !(no_node_d[ch_p(":")] >> gen_pt_node_d[condition]) >> no_node_d[str_p("=>")] >> gen_pt_node_d[generatorList];
							geometryRule				= no_node_d[ch_p("#")] >> varName >> no_node_d[ch_p("(")] >> fileName >> no_node_d[ch_p(")")];
							lSystemRule					= (transformRule | nodeCreator | geometryRule) >> no_node_d[ch_p(";")];
							lSystemRuleList				= *(lSystemRule);
				        }
				
				        rule<ScannerT, parser_context<>, parser_tag<varNameID> >					varName;
				        rule<ScannerT, parser_context<>, parser_tag<eqnOperatorID> >				eqnOperator;
				        rule<ScannerT, parser_context<>, parser_tag<propertyNameID> >				propertyName;
				        rule<ScannerT, parser_context<>, parser_tag<fileNameID> >					fileName;
				        rule<ScannerT, parser_context<>, parser_tag<variableID> >					variable;
				        rule<ScannerT, parser_context<>, parser_tag<equationID> >					equation;
				        rule<ScannerT, parser_context<>, parser_tag<functionID> >					function;
				        rule<ScannerT, parser_context<>, parser_tag<parameterListID> >				parameterList;
				        rule<ScannerT, parser_context<>, parser_tag<expressionID> >					expression;
				        rule<ScannerT, parser_context<>, parser_tag<expressionListID> >				expressionList;
				        rule<ScannerT, parser_context<>, parser_tag<conjunctionID> >				conjunction;
				        rule<ScannerT, parser_context<>, parser_tag<comparatorID> >					comparator;
				        rule<ScannerT, parser_context<>, parser_tag<nodeCreatorID> >				nodeCreator;
				        rule<ScannerT, parser_context<>, parser_tag<nodeCreatorListID> >			nodeCreatorList;
						rule<ScannerT, parser_context<>, parser_tag<generatorListID> >				generatorList;
				        rule<ScannerT, parser_context<>, parser_tag<conditionID> >					condition;
				        rule<ScannerT, parser_context<>, parser_tag<transformRuleID> >				transformRule;
				        rule<ScannerT, parser_context<>, parser_tag<geometryRuleID> >				geometryRule;
				        rule<ScannerT, parser_context<>, parser_tag<lSystemRuleID> >				lSystemRule;
				        rule<ScannerT, parser_context<>, parser_tag<objectRefID> >					objectRef;
				        rule<ScannerT, parser_context<>, parser_tag<lSystemRuleListID> >			lSystemRuleList;
				        
				        rule<ScannerT>  alphaCharacter, character;

				
				        rule<ScannerT, parser_context<>, parser_tag<lSystemRuleListID> > const&
				        start() const { return lSystemRuleList; }
				    };

					Parser()
					{
						rule_names[Parser::varNameID]					= "varName";
						rule_names[Parser::eqnOperatorID]				= "eqnOperator";
						rule_names[Parser::propertyNameID]				= "propertyName";
						rule_names[Parser::fileNameID]					= "fileName";
						rule_names[Parser::variableID]					= "variable";
						rule_names[Parser::equationID]					= "equation";
						rule_names[Parser::functionID]					= "function";
						rule_names[Parser::parameterListID]				= "parameterList";
						rule_names[Parser::expressionID]				= "expression";
						rule_names[Parser::expressionListID]			= "expressionList";
						rule_names[Parser::varNameID]					= "varName";
						rule_names[Parser::conjunctionID]				= "conjunction";
						rule_names[Parser::comparatorID]				= "comparator";
						rule_names[Parser::nodeCreatorID]				= "nodeCreator";
						rule_names[Parser::nodeCreatorListID]			= "nodeCreatorList";
						rule_names[Parser::generatorListID]				= "generatorList";
						rule_names[Parser::conditionID]					= "condition";
						rule_names[Parser::transformRuleID]				= "transformRule";
						rule_names[Parser::geometryRuleID]				= "geometryRule";
						rule_names[Parser::lSystemRuleID]				= "lSystemRule";
						rule_names[Parser::objectRefID]					= "objectRef";
						rule_names[Parser::lSystemRuleListID]			= "lSystemRuleList";
					}

	                std::map<parser_id, std::string> rule_names;

					tree_parse_info<> parseRules(std::string input)
					{
						input = ATC::String::str_replace(input," ","");
						input = ATC::String::str_replace(input,"\t","");
						input = ATC::String::str_replace(input,"\n","");
						return ast_parse(input.c_str(), *this, space_p);
					}
				};
			}
		}
	}
}

#endif
