#ifndef GEOMETRY_TRANSFORMER_H
#define GEOMETRY_TRANSFORMER_H

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/math/affine_transform.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			class Transformer : public ATC::Math::AffineTransform
			{
				public:
					Transformer();
					~Transformer();

					void transformMesh(Mesh* mesh);
			};
		}
	}
}

#endif
