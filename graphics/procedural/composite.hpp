#ifndef GRAPHICS_COMPOSITE_H
#define GRAPHICS_COMPOSITE_H

#include <vector>
#include "atc/graphics/procedural/func3d.hpp"
#include "boost/ptr_container/ptr_vector.hpp"
namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			class Composite
			{
				public:
					Composite(){}
					
					Function3d& operator[](int index);
					void add(Function3d* func);
					float operator()(float x = 0.0, float y = 0.0,  float z = 0.0);
					
				protected:
					virtual float transform(float value);
					virtual float initialValue();
					virtual float combine(float first, float second);
					
				private:
					boost::ptr_vector<Function3d> functions;
			};
		}
	}
}

#endif
