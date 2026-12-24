#ifndef atc_poser_weightmap_h
#define atc_poser_weightmap_h

#include "atc/math/vector.hpp"
#include "atc/algorithms/inn.hpp"
#include "atc/geometry.hpp"

#include <vector>

namespace ATC
{
	namespace Poser
	{
		class WeightMap
		{
			public:
				struct Weight
				{
					ATC::Math::Vector point;
					float weight;
				};

				WeightMap();

				void loadFromMorph(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph);

				void reset(std::vector<Weight> weights);
				float getWeight(ATC::Math::Vector point);

				void numPoints(unsigned int p);
				unsigned int numPoints();

				void maxDistance(float d);
				float maxDistance();

				void minDistance(float d);
				float minDistance();

				unsigned int size();

			private:
				std::vector<Weight> m_weights;
				std::auto_ptr<ATC::Algorithms::IncrementalNearestNeighbor> m_inn;
				unsigned int m_numPoints;
				float m_maxDist;
				float m_minDist;
		};
	}
}

#endif
