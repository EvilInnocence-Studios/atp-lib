#ifndef POSER_VECTOR_NODE_H
#define POSER_VECTOR_NODE_H

#include "../node.hpp"
#include "atc/math.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class VectorNode : public Node
			{
				public:
					VectorNode();
					VectorNode(Node* parent, std::string name = "");

					float x();
					void x(float val);

					float y();
					void y(float val);

					float z();
					void z(float val);

					ATC::Math::Vector value();
					void value(ATC::Math::Vector v);

				private:
					void updateName();

					ATC::Math::Vector m_value;
			};
		}
	}
}

#endif
