#include "node.hpp"
#include "atom.hpp"
#include "property.hpp"
#include "initializer.hpp"
#include "processor.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Node::Node(Environment* env) : AbstractNode(env)
			{
			}

			Node::~Node()
			{
			}

			bool Node::isAtom()
			{
				return false;
			}

			Node* Node::clone()
			{
				Node* newNode = new Node(*this);
				newNode->setup(env());
				return newNode;
			}

			NodeList Node::process()
			{
				NodeList nodes;

				init();
				FOREACH(m_processors, proc)
				{
					(*proc)->baseNode(shared_from_this());
					NodeList newNodes = (*proc)->process();
					nodes.insert(newNodes.begin(), newNodes.end());
				}

				return nodes;
			}

			ProcPtr Node::addProcessor(std::shared_ptr<Processor> processor)
			{
				m_processors.push_back(processor);
				return processor;
			}
		}
	}
}
