#include "neural_net.hpp"
#include "neurons/weighted.hpp"
#include "atc/atc.hpp"

#include <assert.h>

namespace ATC
{
	namespace AI
	{
		NeuralNet::NeuralNet()
		{
		}

		NeuralNet::~NeuralNet()
		{
			FOREACH(m_neurons,neuron)
			{
				delete (*neuron);
			}
		}

		void NeuralNet::setInputMapping(NeuronMapping mapping)
		{
			m_inputMapping = mapping;
		}

		void NeuralNet::setOutputMapping(NeuronMapping mapping)
		{
			m_outputMapping = mapping;
		}

		void NeuralNet::setInput(std::vector<float> inputs)
		{
			assert(inputs.size() == m_inputMapping.size());

			unsigned int curInput = 0;
			FOREACH(m_inputMapping,index)
			{
				m_neurons[*index]->addInput("static input",inputs[curInput]);
				curInput++;
			}
		}

		std::vector<float> NeuralNet::getOutput()
		{
			std::vector<float> output;

			FOREACH(m_outputMapping,index)
			{
				output.push_back(m_neurons[*index]->output());
			}

			return output;
		}

		void NeuralNet::addNeuron(Neuron::Base* n)
		{
			if(n == NULL) n = _createDefaultNeuron();

			m_neurons.push_back(n);
		}

		void NeuralNet::connect(unsigned int src, unsigned int dest, float weight)
		{
			Neuron::Weighted* newNeuron = new Neuron::Weighted(weight);

			newNeuron->addInput(m_neurons[src]);
			m_neurons[dest]->addInput(newNeuron);

			m_neurons.push_back(newNeuron);
		}

		void NeuralNet::update(unsigned int steps)
		{
			for(unsigned int i=0;i<steps;i++)
			{
				FOREACH(m_neurons,neuron)
				{
					(*neuron)->update();
				}
			}
		}
	}
}