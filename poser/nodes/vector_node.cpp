#include "vector.hpp"

#include "atc/string.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			VectorNode::VectorNode() : Node()
			{
			}

			VectorNode::VectorNode(Node* parent, std::string name) : Node(parent,name)
			{
				std::vector<std::string> parts = ATC::String::explode(" ",name);
				m_value.x = ATC::String::fromString<float>(parts[1]);
				m_value.y = ATC::String::fromString<float>(parts[2]);
				m_value.z = ATC::String::fromString<float>(parts[3]);
			}

			float VectorNode::x()
			{
				return m_value.x;
			}

			void VectorNode::x(float val)
			{
				m_value.x = val;
				updateName();
			}

			float VectorNode::y()
			{
				return m_value.y;
			}

			void VectorNode::y(float val)
			{
				m_value.y = val;
				updateName();
			}

			float VectorNode::z()
			{
				return m_value.z;
			}

			void VectorNode::z(float val)
			{
				m_value.z = val;
				updateName();
			}

			ATC::Math::Vector VectorNode::value()
			{
				return m_value;
			}

			void VectorNode::value(ATC::Math::Vector v)
			{
				m_value = v;
				updateName();
			}

			void VectorNode::updateName()
			{
				name(
					ATC::String::explode(" ",name())[0]
					+ " " + ATC::String::toString<float>(m_value.x)
					+ " " + ATC::String::toString<float>(m_value.y)
					+ " " + ATC::String::toString<float>(m_value.z)
				);
			}
		}
	}
}
