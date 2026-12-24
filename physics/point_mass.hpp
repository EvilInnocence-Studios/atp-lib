#ifndef PHYSICS_POINTMASS_H
#define PHYSICS_POINTMASS_H

#include "atc/math/vector.hpp"

namespace ATC
{
	namespace Physics
	{
		class PointMass
		{
			public:
				PointMass(Math::Vector l = Math::Vector::Null, Math::Vector v = Math::Vector::Null, double m = 1.0);
				
				static std::auto_ptr<PointMass> create(Math::Vector l = Math::Vector::Null, Math::Vector v = Math::Vector::Null, double m = 1.0);
			
				PointMass* addForce(Math::Vector f);
				
				PointMass* update(double timeStep = 1.0);
			
				double mass,energy,dEnergy;
				Math::Vector location,velocity,acceleration;

			private:
				Math::Vector contactForce;
		};
		
		class CenterOfMass : public PointMass
		{
			public:
				CenterOfMass* addMass(PointMass m);
		};
	}
}

#endif
