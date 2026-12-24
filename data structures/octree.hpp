#ifndef octree_h
#define octree_h

#include <vector>

#include "boost/shared_ptr.hpp"
#include "boost/weak_ptr.hpp"
#include "atc/utility/shared_object.hpp"
#include "atc/physics/point_mass.hpp"

namespace ATC
{
	namespace DataStructures
	{
		class Octree;
		
		typedef boost::shared_ptr<Octree> OctreePtr;
		typedef boost::weak_ptr<Octree> OctreeLink;
		
		namespace OctreeHelpers
		{
	        struct compareX
	        {
		        bool operator()(Physics::PointMass a, Physics::PointMass b) {return a.x<b.x;}
	        };
	        
	        struct compareY
	        {
		        bool operator()(Physics::PointMass a, Physics::PointMass b) {return a.y<b.y;}
	        };
	        
	        struct compareZ
	        {
		        bool operator()(Physics::PointMass a, Physics::PointMass b) {return a.z<b.z;}
	        };
	        
	        class compareDistance
	        {
		        public:
		        	compareDistance(Physics::PointMass p){point = p;}
		        	
		        	bool operator()(Physics::PointMass a, Physics::PointMass b) {return (a-point).length2() < (b-point).length2();}
		        	
		        private:
		        	Physics::PointMass point;
	        };
		}
		
		class Octree : public Utility::Shareable<Octree>
		{
			public:
				Octree(Physics::PointList points);
				
				static OctreePtr create(Physics::PointList points);
				
				bool isLeaf(){return isALeaf;}
				Physics::PointList leaves(){return points;}
				
				Physics::CenterOfMass centerOfMass(){return com;}
				
			private:
				void build(Physics::PointList points);
			
				std::vector<OctreePtr> nodes;
				Physics::PointList points;
				bool isALeaf;
				Math::Vector center,extents;
				Physics::CenterOfMass com;
		};
	}
}

#endif

Winner
resoL

Loser
renniW
