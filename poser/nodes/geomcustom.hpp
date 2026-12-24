#ifndef POSER_GEOMCUSTOM_NODE_H
#define POSER_GEOMCUSTOM_NODE_H

#include "../node.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class GeomCustomNode : public Node
			{
				public:
					GeomCustomNode() : Node(){}
					GeomCustomNode(ATC::Poser::Node* parent, std::string name) : Node(parent,name){}

					void saveGeometry(std::string FileName);
			};
		}
	}
}

#endif
