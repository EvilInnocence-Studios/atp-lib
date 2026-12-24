#ifndef nearest_neighbor_h
#define nearest_neighbor_h

#include <vector>
#include <queue>

#include "atc/math/vector.hpp"
#include "atc/data structures/kd_tree.hpp"
#include "atc/concurrency/thread.hpp"

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Algorithms
	{
		class IncrementalNearestNeighbor
		{
			public:
				class QueueElement
				{
					public:
						QueueElement(float dist, DataStructures::KdTree* node);

						DataStructures::KdTree* node() const;
						void node(DataStructures::KdTree* newNode);
						float distance() const;
						void distance(float dist);

						bool operator <(const QueueElement& node) const;
						bool operator >(const QueueElement& node) const;
						bool operator ==(const QueueElement& node) const;

					private:
						float m_dist;
						DataStructures::KdTree* m_node;

				};

				IncrementalNearestNeighbor(Math::PointList points);
				IncrementalNearestNeighbor(Math::PointList* points = NULL);
				~IncrementalNearestNeighbor();
				
				void clearQueue();

				DataStructures::KdTree::Point next(Math::Vector point);
				bool empty();

				void serialize(std::string fileName);
				void unserialize(std::string fileName);
				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_tree;
					clearQueue();
				}
			private:
				friend class boost::serialization::access;

				typedef std::priority_queue<QueueElement,std::vector<QueueElement>,std::greater<QueueElement> > INNQueue;
				std::map<ATC::Concurrency::ThreadId, std::shared_ptr<INNQueue> > m_queue;

				DataStructures::KdTree* m_tree;
		};
	}
}

#endif
