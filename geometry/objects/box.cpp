#include "atc/geometry.hpp"
#include "box.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			Box::Box()
			{
			}

			Box::~Box()
			{
			}

			void Box::appendMesh(ATC::Geometry::Mesh* mesh)
			{
				//TODO:  Implement
			}

			ATC::Math::Vector& Box::size()
			{
				return m_size;
			}
		}
	}
}