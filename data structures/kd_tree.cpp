#include "kd_tree.hpp"
#include <algorithm>
#include <iostream>
#include <fstream>

namespace ATC
{
	namespace DataStructures
	{
		KdTree::KdTree()
		{
		}

		KdTree::KdTree(Math::PointList points, int axisCount, int axis)
		{
			int i;
			KdTree::PointList pointList;
			
			m_axis = axis;
			m_isALeaf = false;
			
			for(i=0;i<(int)points.size();i++)
			{
				KdTree::Point p;
				p.object(points[i]);
				p.index(i);
				pointList.push_back(p);
			}
			
			build(pointList, axisCount);
		}
		
		KdTree::KdTree(KdTree::PointList points, int axisCount, int axis)
		{
			m_axis = axis;
			m_isALeaf = false;
			build(points, axisCount);
		}
		
		KdTree::~KdTree()
		{
			clearSubNodes();
		}

		void KdTree::clearSubNodes()
		{
			unsigned int i;
			for(i=0;i<m_nodes.size();i++)
			{
				delete m_nodes[i];
			}
		}
		
		std::vector<KdTree*> KdTree::children()
		{
			return m_nodes;
		}

		KdTree* KdTree::child(unsigned int i)
		{
			return m_nodes[i];
		}

		unsigned int KdTree::size()
		{
			return m_nodes.size();
		}
		
		KdTree::PointAnalysis KdTree::analyze(Math::Vector point)
		{
			float d;
			switch(m_axis)
			{
				case 0: d = point.x - m_medianValue; break;
				case 1: d = point.y - m_medianValue; break;
				case 2: d = point.z - m_medianValue; break;
			}
			int firstNode = d < 0 ? 0 : 1;
			int secondNode = 1 - firstNode;
			
			KdTree::PointAnalysis results;
			results.matchedNode = m_nodes[firstNode];
			results.otherNode = m_nodes[secondNode];
			results.offset = d;
			
			return results;
		}
		
		void KdTree::build(KdTree::PointList points, int axisCount)
		{
			if(points.size()==0)
			{
				m_point = KdTree::Point();
				m_isALeaf = true;
				return;
			}

			//Handle degenerate case of one point
			if(points.size()==1)
			{
				m_point = points[0];
				m_isALeaf = true;
				return;
			}
			
			//Sort the points based on the current axis
			switch(m_axis)
			{
				case 0: std::sort(points.begin(),points.end(),KdTree::compareX()); break;
				case 1: std::sort(points.begin(),points.end(),KdTree::compareY()); break;
				case 2: std::sort(points.begin(),points.end(),KdTree::compareZ()); break;
			}
			
			//Divide the points about the median
			KdTree::PointList firstHalf,secondHalf;
			firstHalf.assign(points.begin(),points.begin()+points.size()/2);
			secondHalf.assign(points.begin()+points.size()/2,points.end());

			//Get the median value
			switch(m_axis)
			{
				case 0: m_medianValue = points[points.size()/2].object().x; break;
				case 1: m_medianValue = points[points.size()/2].object().y; break;
				case 2: m_medianValue = points[points.size()/2].object().z; break;
			}
			
			//Recursively create the subnodes
			//#pragma omp parallel sections
			//{
				//#pragma omp section
				m_nodes.push_back(new KdTree(firstHalf, axisCount, (m_axis+1) % axisCount));

				//#pragma omp section
				m_nodes.push_back(new KdTree(secondHalf, axisCount, (m_axis+1) % axisCount));
			//}

			//Calculate the bounding box
			unsigned int i;
			m_min = points[0].object();
			m_max = points[0].object();
			for(i=1;i<points.size();i++)
			{
				Math::Vector point = points[i].object();
				if(point.x < m_min.x) m_min.x = point.x;
				if(point.y < m_min.y) m_min.y = point.y;
				if(point.z < m_min.z) m_min.z = point.z;
				if(point.x > m_max.x) m_max.x = point.x;
				if(point.y > m_max.y) m_max.y = point.y;
				if(point.z > m_max.z) m_max.z = point.z;
			}
		}

		float KdTree::distanceTo(Math::Vector point)
		{
			if(m_isALeaf)
			{
				return (point - m_point.object()).length2();
			}

			Math::Vector closestPoint = point;
			     if(point.x < m_min.x) closestPoint.x = m_min.x;
			else if(point.x > m_max.x) closestPoint.x = m_max.x;
			     if(point.y < m_min.y) closestPoint.y = m_min.y;
			else if(point.y > m_max.y) closestPoint.y = m_max.y;
			     if(point.z < m_min.z) closestPoint.z = m_min.z;
			else if(point.z > m_max.z) closestPoint.z = m_max.z;

			return (point-closestPoint).length2();
		}
	}
}