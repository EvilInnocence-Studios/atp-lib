#include "adaptive_landscape.hpp"

namespace ATC
{
	namespace Alchemy
	{
		bool AdaptiveLandscape::NodeSplitComparator::operator()(Node* a, Node* b)
		{
			return a->variance() < b->variance();
		}

		bool AdaptiveLandscape::NodeCollapseComparator::operator()(Node* a, Node* b)
		{
			return a->variance() > b->variance();
		}
	}
}