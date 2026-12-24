#ifndef ai_neuron_h
#define ai_neuron_h

#include <vector>
#include <string>
#include <map>

namespace ATC
{
	namespace AI
	{
		namespace Neuron
		{
			class Base;

			typedef std::vector<Base*> List;
			typedef std::map<std::string, float> InputList;

			class Base
			{
				public:
					Base();
					virtual ~Base();

					float output();

					void update();
					void addInput(Base* n);
					void addInput(std::string name, float value);

				protected:
					virtual float _calcOutput(float inputTotal) = 0;

				private:
					List m_inputNeurons;
					InputList m_otherInputs;
					float m_output;
			};
		}
	}
}

#endif
