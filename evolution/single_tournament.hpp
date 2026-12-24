#ifndef ATC_EVOLUTION_SINGLE_TOURNAMENT_H
#define ATC_EVOLUTION_SINGLE_TOURNAMENT_H

#include "algorithm_base.hpp"

#include <algorithm>

namespace ATC
{
	namespace Evolution
	{
		namespace Algorithms
		{
			template<class Genome, class Comparator, class Breeder>
			class SingleTournament : public AlgorithmBase<Genome,Comparator,Breeder>
			{
				public:
					virtual void evolve()
					{
						std::random_shuffle(genomes.begin(),genomes.end());
						
						int i;
						for(i=0;i<=(int)genomes.size()-4;i+=4)
						{
							std::sort(genomes.begin()+i,genomes.begin()+i+4,Comparator);
							genomes[i+2] = Breeder(genomes[i],genomes[i+1]);
							genomes[i+3] = Breeder(genomes[i],genomes[i+1]);
						}
					}
			};
		}
	}
}

#endif
