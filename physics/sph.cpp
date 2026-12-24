#include "sph.hpp"

namespace ATC
{
	namespace Physics
	{
		namespace SPH
		{
			SmoothingFunction::SmoothingFunction(double h, Math::Vector p)
			{
				this->h = h;
				this->otherPoint = p;
			}

			double SmoothingFunction::operator ()(Math::Vector point)
			{
				std::vector<double> params;
				params.push_back(point.x);
				params.push_back(point.y);
				params.push_back(point.z);
				return (*this)(params);
			}
					
			double SmoothingFunction::operator()(std::vector<double> point)
			{
				Math::Vector curPoint(point[0],point[1],point[2]);
				
				double q = (curPoint - otherPoint).length()/h;
				
				if(q > 2.0) return 0;
				
				double factor = 1.0 / (3.1415926535897 * h * h * h);
				
				if(1 < q && q <= 2)
				{
					return factor/4.0 * pow(2.0-q,3.0);
				}
				
				return factor * (1.0 + (3.0/2.0)*q*q + (3.0/4.0)*q*q*q);
			}
		}
	}
}

