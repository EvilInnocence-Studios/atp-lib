#include <string>
#include <queue>

#include "parser.hpp"
#include "atom.hpp"

namespace ATC
{
	namespace Lisp
	{
		std::shared_ptr<Node> Parser::parse(std::string& text)
		{
			text = ATC::String::trim(text," \t\r\n");

			//Split text into tokens
			std::queue<std::string> tokens;
			std::string curToken = "";
			char c[2];
			c[1] = '\0';
			for(unsigned int i=0; i<text.size(); i++)
			{
				c[0] = text[i];
				switch(c[0])
				{
					case '(':
					case ')':
						if(curToken.length() > 0) tokens.push(curToken);
						curToken.clear();
						tokens.push(std::string(c));
						break;
					case ' ':
					case '\t':
					case '\n':
					case '\r':
						if(curToken.length() > 0) tokens.push(curToken);
						curToken.clear();
						break;
					default:
						curToken += c;
				}
			}

			//TODO:  turn tokens into AST
			std::shared_ptr<Node> node(dynamic_cast<Node*>(new List()));
			parse(tokens, node);
			return node;
		}

		void Parser::parse(std::queue<std::string>& tokens, std::shared_ptr<Node> node)
		{
			List* listNode = dynamic_cast<List*>(node.get());

			while(tokens.size() > 0)
			{
				std::string curToken = tokens.front();
				tokens.pop();
				char c = curToken[0];
				std::shared_ptr<Node> newListNode;
				List* list;
				Atom* atom;
				switch(c)
				{
					case '(':
						list = new List();
						newListNode.reset(dynamic_cast<Node*>(list));
						listNode->car(newListNode);
						parse(tokens, newListNode);
						node = listNode->extend();
						listNode = dynamic_cast<List*>(node.get());
						break;
					case ')':
						return;
						break;
					default:
						atom = new Atom();
						std::shared_ptr<Node> atomNode(dynamic_cast<Node*>(atom));
						atom->set(curToken);
						listNode->car(atomNode);
						node = listNode->extend();
						listNode = dynamic_cast<List*>(node.get());
						break;
				}
			}
		}
	}
}
