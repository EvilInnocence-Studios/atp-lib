#ifndef GRAPHICS_FUNC3D_H
#define GRAPHICS_FUNC3D_H

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			class Function3d
			{
				public:
					virtual float operator()(float x = 0.0, float y = 0.0, float z = 0.0) = 0;
			};
		}
	}
}

#endif
