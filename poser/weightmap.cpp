#include "weightmap.hpp"

#include "atc/math.hpp"

namespace ATC
{
	namespace Poser
	{
		WeightMap::WeightMap()
		{
			numPoints(20);
			maxDistance(1.0f);
			minDistance(0.0000000001f);
		}

		void WeightMap::loadFromMorph(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph)
		{
			std::vector<Weight> weights;

			float maxWeight = 0.0f;
			for(unsigned int i=0; i<base->vertices().size(); i++)
			{
				Weight w;
				w.point = base->vertex(i)->location();
				w.weight = (morph->vertex(i)->location() - w.point).length();
				if(w.weight > maxWeight) maxWeight = w.weight;
				weights.push_back(w);
			}

			if(maxWeight > 0.0f)
			{
				for(unsigned int i=0; i<weights.size(); i++)
				{
					weights[i].weight /= maxWeight;
				}
			}

			reset(weights);
		}

		void WeightMap::reset(std::vector<Weight> weights)
		{
			m_weights = weights;

			std::vector<ATC::Math::Vector> points;
			for(unsigned int i=0; i<weights.size(); i++)
			{
				points.push_back(weights[i].point);
			}

			m_inn.reset(new ATC::Algorithms::IncrementalNearestNeighbor(points));
		}

		float WeightMap::getWeight(ATC::Math::Vector point)
		{
			//Return a weighted average of nearby weight values weighted by 1/d

			m_inn->clearQueue();

			std::vector<float> weights;
			std::vector<float> values;

			for(unsigned i=0; i<numPoints(); i++)
			{
				ATC::DataStructures::KdTree::Point weight = m_inn->next(point);
				float dist = (point - weight.object()).length();
				if(dist < minDistance()) dist = minDistance();
				weights.push_back(1.0f / dist);
				values.push_back(m_weights[weight.index()].weight);
			}

			return Math::weightedAverage(weights, values);
		}

		unsigned int WeightMap::size()
		{
			return m_weights.size();
		}

		void WeightMap::numPoints(unsigned int p)
		{
			m_numPoints = p;
		}

		unsigned int WeightMap::numPoints()
		{
			return m_numPoints;
		}

		void WeightMap::maxDistance(float d)
		{
			m_maxDist = d;
		}

		float WeightMap::maxDistance()
		{
			return m_maxDist;
		}

		void WeightMap::minDistance(float d)
		{
			m_minDist = d;
		}

		float WeightMap::minDistance()
		{
			return m_minDist;
		}
	}
}