#ifndef ai_neuron_weighted_h
#define ai_neuron_weighted_h

#include "../neuron.hpp"

namespace ATC
{
	namespace AI
	{
		namespace Neuron
		{
			class Weighted : public Base
			{
				public:
					Weighted(float w);
					~Weighted();

				protected:
					float _calcOutput(float inputTotal);

				private:
					float m_weight;
			};

			class Synapse : public Weighted
			{
				public:
					Synapse() : Weighted(1){};
			};
		}
	}
}

#endif
