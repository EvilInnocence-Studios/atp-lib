#include "../l_system.hpp"

namespace ATC
{
	namespace Graphics
	{
		namespace Procedural
		{
			namespace LSystem
			{
				namespace Functions
				{
					float average(std::vector<float> params)
					{
						float total = 0.0f;
						unsigned int i;
						for(i=0;i<params.size();i++) total += params[i];
						return total / (float)params.size();
					}

					float maximum(std::vector<float> params)
					{
						std::sort(params.begin(),params.end());
						return params[params.size()-1];
					}

					float minimum(std::vector<float> params)
					{
						std::sort(params.begin(),params.end());
						return params[0];
					}

					float random(std::vector<float> params)
					{
						float r = (float)rand()/(float)RAND_MAX;

						return
							 (params.size() == 1)	? r * params[0]							:
							((params.size() == 2)	? r * (params[1]-params[0]) + params[0]	:
							r
							);
					}

					Math::Vector rotateUp(std::vector<float> params, Node* node)
					{
						if(params.size() == 0) params.push_back(1.0);

						return node->up().rotateTo(node->globalUp(),params[0]);
					}

					Math::Vector rotateDown(std::vector<float> params, Node* node)
					{
						if(params.size() == 0) params.push_back(1.0);

						Math::Vector up = node->up();
						Math::Vector down = -1.0 * node->globalUp();

						return up.rotateTo(down,params[0]);
					}
				}

				float Function::dispatch(std::string name, std::vector<float> params, Node* thisNode)
				{
					return
						 name == "average" || name == "avg"		? Functions::average(params)						:
						(name == "maximum" || name == "max"		? Functions::maximum(params)						:
						(name == "minimum" || name == "min"		? Functions::minimum(params)						:
						(name == "random"  || name == "rand"	? Functions::random(params)							:
						(name == "bendUp"						? Functions::rotateUp(params,thisNode).theta()		:
						(name == "rotateUp"						? Functions::rotateUp(params,thisNode).psi()		:
						(name == "bendDown"						? Functions::rotateDown(params,thisNode).theta()	:
						(name == "rotateDown"					? Functions::rotateDown(params,thisNode).psi()		:
						0.0f
						)))))));
				}
			}
		}
	}
}
