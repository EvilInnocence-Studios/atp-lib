#ifndef nearest_neighbor_h
#define nearest_neighbor_h

#include <vector>

#include "atc/math/vector.hpp"
#include "atc/data structures/kd_tree.hpp"

namespace ATC
{
	namespace Algorithms
	{
		class NearestNeighbor
		{
			public:
				NearestNeighbor(Math::PointList points, int axisCount = 3);
				
				static std::auto_ptr<NearestNeighbor> create(Math::PointList points, int axisCount = 3);
				
				DataStructures::KdTree::Point find(Math::Vector point);
				
				DataStructures::KdTree::PointList findRelativeToClosest(Math::Vector point, float tolerance);

				DataStructures::KdTree::PointList findWithin(Math::Vector point, float dist);
				
				DataStructures::KdTree::PointList findN(Math::Vector point, int n);
				
			private:
				DataStructures::KdTree::Point find(Math::Vector point, DataStructures::KdTree* curNode);
				DataStructures::KdTree::PointList findRelativeToClosest(Math::Vector point, float tolerance2, DataStructures::KdTree* curNode);
				DataStructures::KdTree::PointList findWithin(Math::Vector point, float dist, DataStructures::KdTree* curNode);
				DataStructures::KdTree::PointList findN(Math::Vector point, int n, DataStructures::KdTree* curNode);
				
				std::auto_ptr<DataStructures::KdTree> tree;				
		};
	}
}

#endif
