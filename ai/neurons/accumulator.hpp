#ifndef ai_neuron_accumulator_h
#define ai_neuron_accumulator_h

#include "../neuron.hpp"

namespace ATC
{
	namespace AI
	{
		namespace Neuron
		{
			class Accumulator : public Base
			{
				public:
					Accumulator(float t);
					~Accumulator();

				protected:
					float _calcOutput(float inputTotal);

				private:
					float m_threshold;
					float m_state;
			};
		}
	}
}

#endif
