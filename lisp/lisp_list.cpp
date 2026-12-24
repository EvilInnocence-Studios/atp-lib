#include "list.hpp"

#include "atc/string.hpp"

#include <vector>

namespace ATC
{
	namespace Lisp
	{
		List::List()
		{
		}

		List::~List()
		{
		}

		std::shared_ptr<Node> List::extend()
		{
			m_cdr = std::shared_ptr<Node>(dynamic_cast<Node*>(new List()));
			return m_cdr;
		}

		void List::car(std::shared_ptr<Node> node)
		{
			m_car = node;
		}

		void List::cdr(std::shared_ptr<Node> node)
		{
			m_cdr = node;
		}

		std::shared_ptr<Node> List::car()
		{
			return m_car;
		}

		std::shared_ptr<Node> List::cdr()
		{
			return m_cdr;
		}

		std::string List::print()
		{
			Node* curNode = dynamic_cast<Node*>(this);

			std::vector<std::string> nodes;
			while(curNode)
			{
				List* listNode = dynamic_cast<List*>(curNode);
				if(listNode->car()) nodes.push_back(listNode->car()->print());
				curNode = listNode->cdr().get();
			}

			std::string text;

			text += "(";
			text += ATC::String::implode(" ", nodes);
			text += ")";

			return text;
		}

		std::vector<std::string> List::assembly()
		{
			std::vector<std::string> cdrOps = cdr()
				? cdr()->assembly()
				: std::vector<std::string>();

			std::vector<std::string> carOps = car()
				? car()->assembly()
				: std::vector<std::string>();

			cdrOps.insert(cdrOps.end(),carOps.begin(), carOps.end());

			return cdrOps;
		}
	}
}
