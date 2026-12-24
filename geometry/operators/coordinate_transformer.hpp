#ifndef geom_coord_trans_h
#define geom_coord_trans_h

#include "atc/math/coordinate_system.hpp"

namespace ATC
{
	namespace Geometry
	{
		class Mesh;

		namespace Operators
		{
			class CoordinateTransformer
			{
				public:
					void toAbsolute(Mesh* meshRelative);
					void toRelative(Mesh* meshAbsolute);

					ATC::Math::CoordinateSystem& system();

				private:
					ATC::Math::CoordinateSystem m_system;
			};
		}
	}
}

#endif
