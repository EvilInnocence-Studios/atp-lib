#include "../l_system.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				void Expression::parseExpression(ParseNode& treeNode)
				{
					propertyRef = std::auto_ptr<Property>(new Property(treeNode.children[0]));
					equation = Equation::create(treeNode.children[1]);
				}

				void Expression::evaluate(Node* thisNode)
				{
					propertyRef->get(thisNode) = equation->value(thisNode);
				}
			}
		}
	}
}
