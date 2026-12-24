#include "fluid.hpp"
#include "atc/algorithms/nn.hpp"
#include "atc/physics/sph.hpp"
#include "atc/math/gradient.hpp"

//Fix for linker error LNK2022
namespace boost {
	struct thread::dummy {};
}

namespace ATC
{
	namespace Physics
	{
		Fluid::Fluid()
		{
			params.smoothingDistance = 0.2;
			params.specificHeat = 2.0;
			params.particleMass = 1.0;
		}

		Fluid::Fluid(Parameters p)
		{
			params = p;
		}

		std::auto_ptr<Fluid> Fluid::create()
		{
			return std::auto_ptr<Fluid>(new Fluid());
		}

		std::auto_ptr<Fluid> Fluid::create(Parameters params)
		{
			return std::auto_ptr<Fluid>(new Fluid(params));
		}

		//Source:  http://www.plunk.org/~trina/thesis/html/thesis_ch2.html
		Fluid* Fluid::update(double timeStep, int iterations)
		{
			using namespace ATC;
			using namespace ATC::Algorithms;
			using namespace ATC::DataStructures;
			
			int curIter;
			for(curIter = 0; curIter < iterations; curIter++)
			{
				int i,j;

				status.setStatus("Compiling points...");
				status.setIterations(particles.size());
				Math::PointList points;
				points.clear();
				for(i=0;i<(int)particles.size();i++)
				{
					status.setCurrentIteration(i);
					Math::Vector p = particles[i].location;
					points.push_back(p);
				}

				status.setStatus("Initializing nearest neighbor algorithm...");
				NearestNeighbor nn(points);
				
				//Create smoothing function
				Physics::SPH::SmoothingFunction smoother;
				smoother.h = params.smoothingDistance;
				
				//Find neighbors for all points
				std::vector<KdTree::PointList> neighbors;
				for(i=0;i<(int)particles.size();i++)
				{
					neighbors.push_back(nn.findWithin(particles[i].location, 2.0 * params.smoothingDistance));
				}

				//Calculate smoothing function gradients and values
				std::vector<std::vector<Math::Vector> > gradients;
				std::vector<std::vector<double> > smoothingValues;
				for(i=0;i<(int)particles.size();i++)
				{
					std::vector<Math::Vector> curGradients;
					std::vector<double> curSmoothingValues;
					curGradients.clear();
					for(j=0;j<(int)neighbors[i].size();j++)
					{
						smoother.otherPoint = particles[neighbors[i][j].index].location;
						curSmoothingValues.push_back(smoother(particles[i].location));

						Math::Gradient<Physics::SPH::SmoothingFunction> gradient(smoother);
						std::vector<double> params;
						params.push_back(particles[i].location.x);
						params.push_back(particles[i].location.y);
						params.push_back(particles[i].location.z);
						
						//Get gradient and convert to Math::Vector
						std::vector<double> gTemp = gradient(params);
						Math::Vector gVector(gTemp[0],gTemp[1],gTemp[2]);

						curGradients.push_back(gVector);
					}
					gradients.push_back(curGradients);
					smoothingValues.push_back(curSmoothingValues);
				}

				//Calculate pressures and densities
				std::vector<double> density,pressure;
				status.setStatus("Calculating densities and pressures");
				status.setIterations(particles.size());
				for(i=0;i<(int)particles.size();i++)
				{
					status.setCurrentIteration(i);
					double d = 0.0;
					int j;
					for(j=0;j<(int)neighbors[i].size();j++)
					{
						d += particles[neighbors[i][j].index].mass * smoothingValues[i][j];
					}
					density.push_back(d);
					pressure.push_back(d * particles[i].energy * (params.specificHeat - 1.0));
				}

				//Calculation acceleration and thermal energy change
				status.setStatus("Calculating particle accelerations...");
				status.setIterations(particles.size());
				for(i=0;i<(int)particles.size();i++)
				{
					double a = pressure[i]/(density[i]*density[i]);

					status.setCurrentIteration(i);
					int j;
					for(j=0;j<(int)neighbors[i].size();j++)
					{
						double b = pressure[j]/(density[j]*density[j]);

						//Calculate viscosity term
						Math::Vector dV = particles[i].velocity - particles[neighbors[i][j].index].velocity;
						Math::Vector dP = particles[i].location - particles[neighbors[i][j].index].location;
						double n = 0.02;
						double alpha = 1;
						double beta = 2;
						double u = params.smoothingDistance * (dV*dP) / (dP*dP + n*n);
						double pi;
						double meanDensity = (density[i] + density[j])/2.0;
						double meanSpeed = (sqrt(params.specificHeat*pressure[i]/density[i]) + sqrt(params.specificHeat*pressure[j]/density[j])) / 2.0;
						if(dV*dP >=0)
						{
							pi = 0;
						}
						else
						{
							pi = (beta * u*u - alpha*u*meanSpeed) / meanDensity;
						}
						pi = 0.0;

						Math::Vector c = particles[neighbors[i][j].index].mass * (a+b+pi) * gradients[i][j];

						//TODO: add external forces term
						particles[i].acceleration -= c;
						particles[i].dEnergy += 0.5 * c * particles[i].velocity;
					}
				}

				//Update position, velocity, and thermal energy
				status.setStatus("Updating particle positions...");
				status.setIterations(particles.size());
				for(i=0;i<(int)particles.size();i++)
				{
					status.setCurrentIteration(i);
					particles[i].update(timeStep);
				}
			}

			return this;
		}

		Fluid* Fluid::addParticle(PointMass p)
		{
			p.mass = params.particleMass;
			particles.push_back(p);
			return this;
		}

		std::vector<PointMass> Fluid::getParticles()
		{
			return particles;
		}

		boost::shared_ptr<ATC::Concurrency::Monitor> Fluid::getStatusMonitor()
		{
			return status.getMonitor();
		}
	}
}
