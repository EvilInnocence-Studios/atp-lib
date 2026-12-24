#include "neuron.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace AI
	{
		namespace Neuron
		{
			Base::Base()
			{
				m_output = 0.0;
			}

			Base::~Base()
			{
			}

			float Base::output()
			{
				return m_output;
			}

			void Base::update()
			{
				float inputTotal = 0.0;
				FOREACH(m_inputNeurons,iter)
				{
					inputTotal += (*iter)->output();
				}

				FOREACH(m_otherInputs,iter)
				{
					inputTotal += iter->second;
				}

				m_output = _calcOutput(inputTotal);
			}

			void Base::addInput(Base* n)
			{
				m_inputNeurons.push_back(n);
			}

			void Base::addInput(std::string name, float value)
			{
				m_otherInputs[name] = value;
			}
		}
	}
}
