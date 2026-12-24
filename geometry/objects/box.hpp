#ifndef ATC_GEOMETRY_BOX_LIB_INC
#define ATC_GEOMETRY_BOX_LIB_INC

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/geometry/objects/object.hpp"
#include "atc/math.hpp"

#include <vector>

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class Box : public ATC::Geometry::Object
			{
				public:
					Box();
					~Box();

					void appendMesh(ATC::Geometry::Mesh* mesh);

					ATC::Math::Vector& size();

				private:
					ATC::Math::Vector m_size;
			};
		}
	}
}

#endif
