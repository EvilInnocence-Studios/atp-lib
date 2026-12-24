#include "nn.hpp"
#include <algorithm>

namespace ATC
{
	namespace Algorithms
	{
		NearestNeighbor::NearestNeighbor(Math::PointList points, int axisCount)
		{
			tree = std::auto_ptr<DataStructures::KdTree>(new DataStructures::KdTree(points, axisCount));
		}
		
		std::auto_ptr<NearestNeighbor> NearestNeighbor::create(Math::PointList points, int axisCount)
		{
			return std::auto_ptr<NearestNeighbor>(new NearestNeighbor(points, axisCount));
		}
		
		DataStructures::KdTree::Point NearestNeighbor::find(Math::Vector point)
		{
			return find(point,tree.get());
		}

		DataStructures::KdTree::Point NearestNeighbor::find(Math::Vector point, DataStructures::KdTree* curNode)
		{
			if(curNode->isLeaf())
			{
				return curNode->leaf();
			}

			DataStructures::KdTree::PointAnalysis pointData = curNode->analyze(point);
			DataStructures::KdTree::Point firstClosestPoint = find(point,pointData.matchedNode);
			float firstLength2 = (point - firstClosestPoint.object()).length2();

			//If the border to the second node is further from the test point than the current closest point,
			//  then there cannot be a closer point in the second node, so return the current closest point
			if(pointData.offset*pointData.offset > firstLength2)
			{
				return firstClosestPoint;
			}

			//Find the closest point in the second node recursively
			DataStructures::KdTree::Point secondClosestPoint = find(point,pointData.otherNode);
			float secondLength2 = (point - secondClosestPoint.object()).length2();

			//Return the closer of the two points
			return (firstLength2 < secondLength2) ? firstClosestPoint : secondClosestPoint;
		}

		DataStructures::KdTree::PointList NearestNeighbor::findRelativeToClosest(Math::Vector point, float tolerance)
		{
			float tol2 = (1.0f+fabs(tolerance))*(1.0f+fabs(tolerance));
			return findRelativeToClosest(point,tol2,tree.get());
		}

		DataStructures::KdTree::PointList NearestNeighbor::findRelativeToClosest(Math::Vector point, float tolerance2, DataStructures::KdTree* curNode)
		{
			if(curNode->isLeaf())
			{
				DataStructures::KdTree::PointList points;
				points.push_back(curNode->leaf());
				return points;
			}
			
			DataStructures::KdTree::PointAnalysis pointData = curNode->analyze(point);
			DataStructures::KdTree::PointList firstClosestPoints = findRelativeToClosest(point,tolerance2,pointData.matchedNode);
			
			//If the border to the second node is further from the test point than the tolerance from the current closest point,
			//  then there cannot be any points within the tolerance in the second node, so return the current closest point list
			if(pointData.offset*pointData.offset > (point - firstClosestPoints[0].object()).length2()*tolerance2)
			{
				return firstClosestPoints;
			}
			
			//Get the second point list
			DataStructures::KdTree::PointList secondClosestPoints = findRelativeToClosest(point,tolerance2,pointData.otherNode);
			
			//Append it to the first
			int i;
			for(i=0;i<(int)secondClosestPoints.size();i++)
			{
				firstClosestPoints.push_back(secondClosestPoints[i]);
			}
			
			//Sort by distance from the test point
			DataStructures::KdTree::Point p;
			p.object(point);
			std::sort(firstClosestPoints.begin(),firstClosestPoints.end(),DataStructures::KdTree::compareDistance(p));
			
			//Delete all items which are further away from the test point than the tolerance
			while(
				(point-firstClosestPoints[firstClosestPoints.size()-1].object()).length2() >
				(point-firstClosestPoints[0].object()).length2()*tolerance2
			)
			{
				firstClosestPoints.pop_back();
			}
			
			return firstClosestPoints;
		}
		
		DataStructures::KdTree::PointList NearestNeighbor::findWithin(Math::Vector point, float dist)
		{
			return findWithin(point,dist,tree.get());
		}

		DataStructures::KdTree::PointList NearestNeighbor::findWithin(Math::Vector point, float dist, DataStructures::KdTree* curNode)
		{
			if(curNode->isLeaf())
			{
				DataStructures::KdTree::PointList points;

				if((point - curNode->leaf().object()).length2() <= dist*dist)
				{
					points.push_back(curNode->leaf());
				}
				return points;
			}
			
			DataStructures::KdTree::PointAnalysis pointData = curNode->analyze(point);
			DataStructures::KdTree::PointList firstClosestPoints = findWithin(point,dist,pointData.matchedNode);
			
			//If the border to the second node is further from the test point than specified distance,
			//  then there cannot be any points within the distance in the second node, so return the current closest point list
			if(pointData.offset > dist)
			{
				return firstClosestPoints;
			}
			
			//Get the second point list
			DataStructures::KdTree::PointList secondClosestPoints = findWithin(point,dist,pointData.otherNode);
			
			//Append it to the first
			int i;
			for(i=0;i<(int)secondClosestPoints.size();i++)
			{
				firstClosestPoints.push_back(secondClosestPoints[i]);
			}
			
			return firstClosestPoints;
		}

		DataStructures::KdTree::PointList NearestNeighbor::findN(Math::Vector point, int n)
		{
			return findN(point,n,tree.get());
		}
		
		DataStructures::KdTree::PointList NearestNeighbor::findN(Math::Vector point, int n, DataStructures::KdTree* curNode)
		{
			if(curNode->isLeaf())
			{
				DataStructures::KdTree::PointList points;
				points.push_back(curNode->leaf());
				return points;
			}
			
			DataStructures::KdTree::PointAnalysis pointData = curNode->analyze(point);
			DataStructures::KdTree::PointList firstClosestPoints = findN(point,n,pointData.matchedNode);
			
			//If the border to the second node is further from the test point than the tolerance from the current closest point,
			//  then there cannot be any points within the tolerance in the second node, so return the current closest point list
			if(
				pointData.offset*pointData.offset > (point - firstClosestPoints[firstClosestPoints.size()-1].object()).length2()
				&& (int)firstClosestPoints.size() >= n
			)
			{
				return firstClosestPoints;
			}
			
			//Get the second point list
			DataStructures::KdTree::PointList secondClosestPoints = findN(point,n,pointData.otherNode);
			
			//Append it to the first
			int i;
			for(i=0;i<(int)secondClosestPoints.size();i++)
			{
				firstClosestPoints.push_back(secondClosestPoints[i]);
			}
			
			//Sort by distance from the test point
			DataStructures::KdTree::Point p;
			p.object(point);
			std::sort(firstClosestPoints.begin(),firstClosestPoints.end(),DataStructures::KdTree::compareDistance(p));
			
			//Delete excess items
			while((int)firstClosestPoints.size()>n)
			{
				firstClosestPoints.pop_back();
			}
			
			return firstClosestPoints;
		}
	}
}
