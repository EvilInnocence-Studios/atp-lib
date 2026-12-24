#ifndef ATC_EVO_ALGORITHM_BASE_H
#define ATC_EVO_ALGORITHM_BASE_H

#include <vector>

//Note: Comparator must return true if genome1 > genome2, false otherwise
//      Breeder must take two genome references and return a new genome

namespace ATC
{
	namespace Evolution
	{
		template<class Genome, class Comparator, class Breeder>
		class AlgorithmBase
		{
			public:
				AlgorithmBase(){}
				
				void addGenome(Genome& genome)
				{
					genomes.push_back(genome);
				}
				
				Genome& operator[](int index)
				{
					return genomes[index];
				}
				
				Genome& best()
				{
					std::sort(genomes.begin(),genomes.end(),Comparator);
					return genomes[0];
				}
				
				virtual void evolve() = 0;
				
			protected:
				std::vector<Genome> genomes;
		};
	}
}

#endif
