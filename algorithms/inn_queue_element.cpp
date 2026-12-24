#include "inn.hpp"
#include <algorithm>

namespace ATC
{
	namespace Algorithms
	{
		IncrementalNearestNeighbor::QueueElement::QueueElement(float dist, DataStructures::KdTree* node)
		{
			m_dist = dist;
			m_node = node;
		}

		bool IncrementalNearestNeighbor::QueueElement::operator <(const QueueElement& node) const
		{
			return distance() < node.distance();
		}

		bool IncrementalNearestNeighbor::QueueElement::operator >(const QueueElement& node) const
		{
			return distance() > node.distance();
		}

		bool IncrementalNearestNeighbor::QueueElement::operator ==(const QueueElement& node) const
		{
			return distance() == node.distance();
		}

		float IncrementalNearestNeighbor::QueueElement::distance() const
		{
			return m_dist;
		}

		void IncrementalNearestNeighbor::QueueElement::distance(float dist)
		{
			m_dist = dist;
		}

		DataStructures::KdTree* IncrementalNearestNeighbor::QueueElement::node() const
		{
			return m_node;
		}

		void IncrementalNearestNeighbor::QueueElement::node(DataStructures::KdTree* newNode)
		{
			m_node = newNode;
		}
	}
}
