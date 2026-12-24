#ifndef PHYSICS_SPH_H
#define PHYSICS_SPH_H

#include <vector>
#include "atc/math/vector.hpp"

namespace ATC
{
	namespace Physics
	{
		namespace SPH
		{
			class SmoothingFunction
			{
				public:
					SmoothingFunction(double h = 1.0, Math::Vector p = Math::Vector::Null);
					
					double operator()(Math::Vector point);
					double operator()(std::vector<double> point);
					
					double h;
					Math::Vector otherPoint;
			};
		}
	}
}

#endif

