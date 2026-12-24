#include "kd_tree.hpp"

namespace ATC
{
	namespace DataStructures
	{
		Octree::Octree(Physics::PointList points)
		{
			build(points);
		}
		
		OctreePtr Octree::create(Physics::PointList points)
		{
			KdTreePtr t(new KdTree(points));
			return t;
		}
		
		void Octree::build(Physics::PointList points)
		{
			//Find X extents
			sort(points.begin(),points.end(),OctreeHelpers::compareX());
			extents.x = points[points.size()-1].x - points[0].x;
			center.x = (points[points.size()-1].x + points[0].x)/2.0;
			
			//Find Y extents
			sort(points.begin(),points.end(),OctreeHelpers::compareY());
			extents.y = points[points.size()-1].y - points[0].y;
			center.y = (points[points.size()-1].y + points[0].y)/2.0;

			//Find Z extents
			sort(points.begin(),points.end(),OctreeHelpers::compareZ());
			extents.z = points[points.size()-1].z - points[0].z;
			center.z = (points[points.size()-1].z + points[0].z)/2.0;			
			
			Physics::PointList octantLists[8];
			
			int i;
			bool degenerate = true;
			for(i=0;i<(int)points.size();i++)
			{
				//Place the point in the correct octant
				int octant = 0;
				if(points[i].x > center.x) octant += 1;
				if(points[i].y > center.x) octant += 2;
				if(points[i].z > center.x) octant += 4;				
				octants[octant].push_back(points[i]);
				
				//If a point list is degenerate, then they will all be put into octant 0
				if(octant > 0) degenerate = false;
			}
			
			if(degenerate)
			{
				points = octants[0];
				isALeaf = true;
				
				for(i=0;i<(int)points.size();i++)
				{
					com.addMass(points[i]);
				}
			}
			else
			{			
				for(i=0;i<8;i++)
				{
					if(octantLists[i].size() > 0)
					{
						OctreePtr node = Octree::create(octantLists[i]);
						nodes.push_back(node);
						com.addMass(node->centerOfMass());
					}
				}
			}
		}
	}
}
