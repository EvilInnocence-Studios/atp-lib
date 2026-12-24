#include "weighted.hpp"

namespace ATC
{
	namespace AI
	{
		namespace Neuron
		{
			Weighted::Weighted(float w) : m_weight(w), Base()
			{
			}

			Weighted::~Weighted()
			{
			}

			float Weighted::_calcOutput(float inputTotal)
			{
				return m_weight * inputTotal;
			}
		}
	}
}