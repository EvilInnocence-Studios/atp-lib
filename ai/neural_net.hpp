#ifndef ai_neuron_accumulator_h
#define ai_neuron_accumulator_h

#include "neuron.hpp"

#include <set>

namespace ATC
{
	namespace AI
	{
		class NeuralNet
		{
			public:
				typedef std::set<unsigned int> NeuronMapping;

				NeuralNet();
				~NeuralNet();

				void setInputMapping(NeuronMapping mapping);
				void setOutputMapping(NeuronMapping mapping);

				void setInput(std::vector<float> inputs);
				std::vector<float> getOutput();

				void addNeuron(Neuron::Base* n = NULL);
				void connect(unsigned int src, unsigned int dest, float weight = 1.0);

				void update(unsigned int steps);

			protected:
				virtual Neuron::Base* _createDefaultNeuron() = 0;

			private:
				NeuronMapping m_inputMapping;
				NeuronMapping m_outputMapping;
				Neuron::List m_neurons;
		};
	}
}

#endif
