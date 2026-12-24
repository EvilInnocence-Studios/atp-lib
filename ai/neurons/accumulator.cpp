#include "accumulator.hpp"

namespace ATC
{
	namespace AI
	{
		namespace Neuron
		{
			Accumulator::Accumulator(float t) : m_threshold(t), Base()
			{
				m_state = 0;
			}

			Accumulator::~Accumulator()
			{
			}

			float Accumulator::_calcOutput(float inputTotal)
			{
				m_state += inputTotal;

				if(m_state >= m_threshold)
				{
					m_state = 0.0;
					return 1.0;
				}

				return 0.0;
			}
		}
	}
}
