#ifndef kd_tree_h
#define kd_tree_h

#include <vector>

#include "atc/math/vector.hpp"
#include "atc/utility/typedefs.hpp"

#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace DataStructures
	{
		class KdTree
		{
			public:
				struct PointAnalysis
				{
					KdTree* matchedNode;
					KdTree* otherNode;
					float offset;
				};
				
				
				typedef ATC::Containers::Indexed<Math::Vector> Point;
				typedef std::vector<Point> PointList;
				
		        struct compareX
		        {
					bool operator()(Point a, Point b) {return a.object().x<b.object().x;}
		        };
		        
		        struct compareY
		        {
					bool operator()(Point a, Point b) {return a.object().y<b.object().y;}
		        };
		        
		        struct compareZ
		        {
					bool operator()(Point a, Point b) {return a.object().z<b.object().z;}
		        };
		        
		        class compareDistance
		        {
			        public:
			        	compareDistance(Point p){point = p;}
			        	
						bool operator()(Point a, Point b) {return (a.object()-point.object()).length2() < (b.object()-point.object()).length2();}
			        	
			        private:
			        	Point point;
		        };

				KdTree();
	        	KdTree(KdTree::PointList points, int axisCount = 3, int axis = 0);
				KdTree(Math::PointList points, int axisCount = 3, int axis = 0);
				~KdTree();

				void clearSubNodes();
				
				bool isLeaf(){return m_isALeaf;}
				KdTree::Point leaf(){return m_point;}
				std::vector<KdTree*> children();
				unsigned int size();
				KdTree* child(unsigned int i);
				float distanceTo(Math::Vector point);
				
				KdTree::PointAnalysis analyze(Math::Vector point);
				
				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_nodes;
					ar & m_point;
					ar & m_isALeaf;
					ar & m_min;
					ar & m_max;
					ar & m_medianValue;
					ar & m_axis;
				}

			private:
				friend class boost::serialization::access;

				void build(KdTree::PointList points, int axisCount);
			
				std::vector<KdTree*> m_nodes;
				KdTree::Point m_point;
				bool m_isALeaf;
				Math::Vector m_min,m_max;
				
				float m_medianValue;
				int m_axis, m_axisCount;
		};
	}
}

namespace boost
{
	namespace serialization
	{
		template<class Archive>
		void serialize(Archive & ar, ATC::DataStructures::KdTree::Point& point, const unsigned int version)
		{
			ar & point.index();
			ar & point.object();
		}
	}
}
#endif
