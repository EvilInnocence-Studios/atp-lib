#include "point_mass.hpp"

namespace ATC
{
	namespace Physics
	{
		PointMass::PointMass(Math::Vector l, Math::Vector v, double m)
		{
			location = l;
			velocity = v;
			mass = m;
			energy = 1.0;
			dEnergy = 0.0;
		}
		
		std::auto_ptr<PointMass> PointMass::create(Math::Vector l, Math::Vector v, double m)
		{
			return std::auto_ptr<PointMass>(new PointMass(l,v,m));
		}
	
		PointMass* PointMass::addForce(Math::Vector f)
		{
			acceleration += f/mass;
			return this;
		}

		PointMass* PointMass::update(double timeStep)
		{
			Math::Vector aTemp = acceleration * timeStep;
			
			location += (velocity + aTemp / 2.0) * timeStep;
			velocity += aTemp;
			energy += dEnergy * timeStep;

			acceleration = ATC::Math::Vector::Null;
			dEnergy = 0.0;
			
			return this;
		}
		
		CenterOfMass* CenterOfMass::addMass(PointMass m)
		{
			location *= mass;
			location += m.location * m.mass;
			
			mass += m.mass;
			
			location /= mass;
			
			return this;
		}
	}
}
