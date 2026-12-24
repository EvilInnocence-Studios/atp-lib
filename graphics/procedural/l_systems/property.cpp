#include "../l_system.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				float& Property::operator()(Node* thisNode)
				{
					return get(thisNode);
				}

				float& Property::get(Node* thisNode)
				{
					Node* obj = objRef=="this" ? thisNode : thisNode->parent;
					return obj->attribute(varName);
				}
			}
		}
	}
}
