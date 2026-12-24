#include "inn.hpp"

#include "atc/logging.hpp"

#include <algorithm>

namespace ATC
{
	namespace Algorithms
	{
		IncrementalNearestNeighbor::IncrementalNearestNeighbor(Math::PointList* points)
		{
			if(points != NULL) m_tree = new DataStructures::KdTree(*points);
			else m_tree = NULL;
			clearQueue();
		}
		
		IncrementalNearestNeighbor::IncrementalNearestNeighbor(Math::PointList points)
		{
			m_tree = new DataStructures::KdTree(points);
			clearQueue();
		}

		IncrementalNearestNeighbor::~IncrementalNearestNeighbor()
		{
			if(m_tree != NULL) delete m_tree;
		}
		
		void IncrementalNearestNeighbor::clearQueue()
		{
			ATC::Concurrency::ThreadId id;

			m_queue[id].reset(new INNQueue());
			m_queue[id]->push(QueueElement(0.0,m_tree));
		}
		
		DataStructures::KdTree::Point IncrementalNearestNeighbor::next(Math::Vector point)
		{
			try {
				std::shared_ptr<INNQueue> queue = m_queue[ATC::Concurrency::ThreadId()];
				while(!queue->empty())
				{
					DataStructures::KdTree* node = queue->top().node();
					queue->pop();

					if(node->isLeaf())
					{
						return node->leaf();
					}
					else
					{
						unsigned int i;
						for(i=0;i<node->size();i++)
						{
							DataStructures::KdTree* child = node->child(i);
							queue->push(QueueElement(child->distanceTo(point), child));
						}
					}
				}
			}
			catch(...) {
				LOG_ERROR("Exception while getting next INN point");
			}

			return DataStructures::KdTree::Point(-1,Math::Vector());
		}
		bool IncrementalNearestNeighbor::empty()
		{
			return m_queue.find(ATC::Concurrency::ThreadId()) == m_queue.end() || m_queue[ATC::Concurrency::ThreadId()]->empty();
		}

		void IncrementalNearestNeighbor::serialize(std::string fileName)
		{
			std::ofstream outFile;
			outFile.open(fileName.c_str(),std::ios::binary);
			boost::archive::binary_oarchive archive(outFile);
			archive << *this;
			outFile.close();
		}

		void IncrementalNearestNeighbor::unserialize(std::string fileName)
		{
			std::ifstream inFile;
			inFile.open(fileName.c_str(),std::ios::binary);
			boost::archive::binary_iarchive archive(inFile);
			archive >> *this;
			inFile.close();
		}
	}
}
