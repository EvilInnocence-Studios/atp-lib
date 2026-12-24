#ifndef PHYSICS_FLUID_H
#define PHYSICS_FLUID_H

#define BOOST_THREAD_USE_DLL
#include "boost/thread.hpp"

#include <vector>
#include "atc/physics/point_mass.hpp"
#include "atc/concurrency/status_monitor.hpp"
#include "boost/shared_ptr.hpp"

namespace ATC
{
	namespace Physics
	{
		class Fluid
		{
			public:
				struct Parameters
				{
					double smoothingDistance,particleMass,specificHeat;
				};

				Fluid();
				Fluid(Parameters p);

				static std::auto_ptr<Fluid> create();
				static std::auto_ptr<Fluid> create(Parameters params);

				Fluid* addParticle(PointMass p);

				Fluid* update(double timeStep = 1.0, int iterations = 1);

				std::vector<PointMass> getParticles();
				
				boost::shared_ptr<ATC::Concurrency::Monitor> getStatusMonitor();

			private:
				double getForce(double dist);

				std::vector<PointMass> particles;
				Parameters params;
				ATC::Concurrency::Status status;
		};
	}
}

#endif
