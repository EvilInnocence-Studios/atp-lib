#define ATC_ALGORITHMS_SRC

#include <iostream>
#include <fstream>

#include "transformer.hpp"
#include "inn.hpp"
#include "atc/geometry/mesh.hpp"
#include "atc/geometry/diff.hpp"
#include "atc/geometry/vertex.hpp"
#include "atc/geometry/face.hpp"
#include "atc/geometry/group.hpp"

namespace ATC
{
	namespace Algorithms
	{
		Transformer::Transformer(Geometry::Mesh* src, Geometry::Mesh* target)
		{
			initialize(src,target);
		}

		Transformer::Transformer(Geometry::Mesh* src, Geometry::Diff* d)
		{
			initialize(src);
			m_diff = std::auto_ptr<Geometry::Diff>(d);
		}

		void Transformer::initialize(Geometry::Mesh* src, Geometry::Mesh* target)
		{
			m_numInfluencePoints = 10;
			m_falloff = 0.5;
			m_convertRigidly = true;
			m_useRigidInTransform = true;

			m_source = std::auto_ptr<Math::PointList>(new Math::PointList());;
			if(src != NULL)
			{
				unsigned int i;
				for(i=0;i<src->vertices().size();i++)
				{
					m_source->push_back(src->vertex(i)->location());
				}
			}

			m_nnAlgorithm = std::auto_ptr<IncrementalNearestNeighbor>(new IncrementalNearestNeighbor(m_source.get()));
			
			if(src != NULL && target != NULL)
			{
				m_diff = std::auto_ptr<Geometry::Diff>(new Geometry::Diff(src,target));
			}
			else
			{
				m_diff = std::auto_ptr<Geometry::Diff>(new Geometry::Diff());
			}
		}

		void Transformer::addVertices(std::vector<Math::Vector>& source)
		{
			unsigned int i;
			for(i=0;i<source.size();i++)
			{
				m_source->push_back(source[i]);
			}
		}

		void Transformer::addDiff(std::vector<Math::Vector>& source, std::vector<Math::Vector>& target)
		{
			std::auto_ptr<Geometry::Diff> diff(new Geometry::Diff());

			unsigned int curVertexCount = m_source->size();

			unsigned int i;
			for(i=0;i<source.size();i++)
			{
				diff->vertex(curVertexCount+i,target[i]-source[i]);
			}

			addDiff(diff.get());
			addVertices(source);
		}

		void Transformer::addDiff(Geometry::Diff* diff)
		{
			m_diff->add(diff);
		}

		void Transformer::serialize(std::ostream& outFile)
		{
			m_nnAlgorithm->serialize(outFile);
			m_source->serialize(outFile);
			m_diff->serialize(outFile);
			
			outFile.write((char*)&m_numInfluencePoints,sizeof(m_numInfluencePoints));
			outFile.write((char*)&m_falloff,sizeof(m_falloff));
			outFile.write((char*)&m_convertRigidly,sizeof(m_convertRigidly));
			outFile.write((char*)&m_useRigidInTransform,sizeof(m_useRigidInTransform));
		}

		void Transformer::unSerialize(std::istream& inFile)
		{
			m_nnAlgorithm->unSerialize(inFile);
			m_source->unSerialize(inFile);
			m_diff->unSerialize(inFile);
			
			inFile.read((char*)&m_numInfluencePoints,sizeof(m_numInfluencePoints));
			inFile.read((char*)&m_falloff,sizeof(m_falloff));
			inFile.read((char*)&m_convertRigidly,sizeof(m_convertRigidly));
			inFile.read((char*)&m_useRigidInTransform,sizeof(m_useRigidInTransform));
		}

		void Transformer::numPoints(unsigned int n)
		{
			m_numInfluencePoints = n;
		}

		unsigned int Transformer::numPoints()
		{
			return m_numInfluencePoints;
		}

		void Transformer::falloff(double f)
		{
			m_falloff = -f;
		}

		double Transformer::falloff()
		{
			return -m_falloff;
		}
		
		void Transformer::convertRigidly(bool c)
		{
			m_convertRigidly = c;
		}

		bool Transformer::convertRigidly()
		{
			return m_convertRigidly;
		}

		void Transformer::useRigidInTransform(bool u)
		{
			m_useRigidInTransform = u;
		}

		bool Transformer::useRigidInTransform()
		{
			return m_useRigidInTransform;
		}

		void Transformer::rebuildTree()
		{
			m_nnAlgorithm = IncrementalNearestNeighbor::create(*m_source);
			m_nnAlgorithm->clearQueue();
		}

		std::auto_ptr<Geometry::Mesh> Transformer::convert(Geometry::Mesh* subject,std::map<std::string,bool> rigidMaterials)
		{
			unsigned int i;

			unsigned int numElements = subject->elements().size();
			unsigned int numFaces = subject->faces().size();
			std::map<Geometry::Group*,bool> rigidElementMap;

			for(i=0;i<numElements;i++)
			{
				rigidElementMap[subject->element(i)] = false;
			}

			for(i=0;i<numFaces;i++)
			{
				Geometry::Face* curFace = subject->face(i);
				if(rigidMaterials.find(curFace->materialName()) != rigidMaterials.end() && rigidMaterials[curFace->materialName()])
				{
					rigidElementMap[curFace->element()] = true;
				}
			}

			std::vector<bool> rigidElements;
			for(i=0;i<numElements;i++)
			{
				rigidElements.push_back(rigidElementMap[subject->element(i)]);
			}

			return convert(subject,rigidElements);
		}

		std::auto_ptr<Geometry::Mesh> Transformer::convert(Geometry::Mesh* subject,std::vector<bool> rigidElements)
		{
			std::auto_ptr<Geometry::Mesh> subjectConverted(new Geometry::Mesh(subject));
			unsigned int numElements = subjectConverted->elements().size();
			while(rigidElements.size() < numElements) rigidElements.push_back(false);

			bool hasRigidElements = false;
			unsigned int elementIndex, vertexIndex;

			//Convert rigid elements first
			if(m_convertRigidly)
			{
				for(elementIndex=0;elementIndex<subjectConverted->elements().size();elementIndex++)
				{
					if(rigidElements[elementIndex])
					{
						Geometry::Group* curElement = subjectConverted->element(elementIndex);

						hasRigidElements = true;
						std::vector<Math::Vector> pointsConverted = convertRigidly(curElement->vertices());;
						for(vertexIndex=0;vertexIndex<pointsConverted.size();vertexIndex++)
						{
							curElement->vertex(vertexIndex)->location(pointsConverted[vertexIndex]);
						}
					}
				}
			}

			//Add rigid elements to transform mesh
			//TODO: this doesn't seem to be working. non-rigid elements aren't following rigid elements
			if(hasRigidElements && m_useRigidInTransform)
			{
				for(elementIndex=0;elementIndex<subjectConverted->elements().size();elementIndex++)
				{
					if(rigidElements[elementIndex])
					{
						Geometry::Group* elementOriginal = subject->element(elementIndex);
						Geometry::Group* elementConverted = subjectConverted->element(elementIndex);
						unsigned int numPoints = elementOriginal->vertices().size();

						std::vector<Math::Vector> pointsOriginal;
						std::vector<Math::Vector> pointsConverted;
						for(vertexIndex=0;vertexIndex<numPoints;vertexIndex++)
						{
							pointsOriginal.push_back(elementOriginal->vertex(vertexIndex)->location());
							pointsConverted.push_back(elementConverted->vertex(vertexIndex)->location());
						}

						addDiff(pointsOriginal,pointsConverted);
					}
				}
				rebuildTree();
			}

			//Convert non-rigid groups
			for(elementIndex=0;elementIndex<subjectConverted->elements().size();elementIndex++)
			{
				Geometry::Group* curElement = subjectConverted->element(elementIndex);

				if(!rigidElements[elementIndex])
				{
					std::vector<Math::Vector> pointsConverted = convert(curElement->vertices());;
					for(vertexIndex=0;vertexIndex<pointsConverted.size();vertexIndex++)
					{
						curElement->vertex(vertexIndex)->location(pointsConverted[vertexIndex]);
					}
				}
			}

			return subjectConverted;
		}
		
		std::vector<Math::Vector> Transformer::convert(std::vector<Geometry::Vertex*>& points)
		{
			std::vector<Math::Vector> converted;

			unsigned int i;
			for(i=0;i<points.size();i++)
			{
				converted.push_back(convert(points[i]->location()));
			}

			return converted;
		}

		//TODO:  Add optimizations - same side only, etc.
		Math::Vector Transformer::convert(Math::Vector point)
		{
			unsigned int i;

			m_nnAlgorithm->clearQueue();

			//Get influence points
			std::vector<ATC::DataStructures::KdTree::Point> influencePoints;
			while(influencePoints.size() < m_numInfluencePoints && !m_nnAlgorithm->empty())
			{
				influencePoints.push_back(m_nnAlgorithm->next(point));
			}

			unsigned int numPoints = (m_numInfluencePoints == influencePoints.size())
				? m_numInfluencePoints
				: influencePoints.size();

			//Calculate influence amounts
			double distMax = (influencePoints[numPoints-1].object()-point).length();
			double totalInfluenceValue = 0.0;
			std::vector<double> influenceValues;
			for(i=0;i<numPoints;i++)
			{
				double dist = (influencePoints[i].object()-point).length();
				double influenceAmount = influenceValue(dist,distMax);
				influenceValues.push_back(influenceAmount);
				totalInfluenceValue += influenceAmount;
			}

			//Normalize influences
			for(i=0;i<numPoints;i++)
			{
				influenceValues[i] /= totalInfluenceValue;
			}

			//Convert point
			Math::Vector pointConverted = point;
			for(i=0;i<numPoints;i++)
			{
				pointConverted += influenceValues[i] * m_diff->vertex(influencePoints[i].index());
			}

			return pointConverted;
		}

		double Transformer::influenceValue(double dist, double distMax)
		{
			return pow(dist,m_falloff) - pow(distMax,m_falloff);
		}
		
		std::vector<Math::Vector> Transformer::convertRigidly(std::vector<Geometry::Vertex*>& pointsOriginal)
		{
			unsigned int i;
			unsigned int numPoints = pointsOriginal.size();
			double numPointsD = (double)numPoints;

			//
			//Convert rigid group normally
			//
			std::vector<Math::Vector> pointsConvertedRaw = convert(pointsOriginal);

			//
			// Calculate rigid factors:  average delta, average rotation, and average scaling
			//

			//Calculate average movement
			Math::Vector positionAvgInitial, positionAvgFinal;
			for(i=0;i<numPoints;i++)
			{
				positionAvgInitial += pointsOriginal[i]->location();
				positionAvgFinal += pointsConvertedRaw[i];
			}
			positionAvgInitial /= numPointsD;
			positionAvgFinal /= numPointsD;
			Math::Vector avgPositionDelta = positionAvgFinal - positionAvgInitial;

			//Calculate average scale factor
			double scaling = 0.0;
			for(i=0;i<numPoints;i++)
			{
				double lengthInitial = (pointsOriginal[i]->location() - positionAvgInitial).length();
				double lengthFinal = (pointsConvertedRaw[i] - positionAvgFinal).length();
				if(lengthInitial > 0)
				{
					scaling += lengthFinal / lengthInitial;
				}
			}
			scaling /= numPointsD;

			//Calculate average rotation
			Math::Vector axis(0.0,0.0,0.0);
			double angle = 0.0;
			for(i=0;i<numPoints;i++)
			{
				Math::Vector initialDiff = pointsOriginal[i]->location() - positionAvgInitial;
				Math::Vector finalDiff = pointsConvertedRaw[i] - positionAvgFinal;

				Math::Vector curAxis = ((finalDiff)^(initialDiff)).normalize();
				double weight = 1.0 - (finalDiff*initialDiff);
				axis += curAxis * weight;
			}
			axis = axis.normalize();

			// Calculate rotation angles for points around the calculated rotation axis
			for(i=0;i<numPoints;i++)
			{
				Math::Vector initialDiff = pointsOriginal[i]->location() - positionAvgInitial;
				Math::Vector finalDiff = pointsConvertedRaw[i] - positionAvgFinal;

				//Get projections of diff vectors on plane perpendicular to axis
				Math::Vector projInitial	= (initialDiff	- (initialDiff*axis) * axis.normalize()).normalize();
				Math::Vector projFinal		= (finalDiff	- (finalDiff*axis)   * axis.normalize()).normalize();

				//Calculate the rotation angle
				double weight = acos(projInitial*projFinal);
				angle +=((projFinal^projInitial)*axis > 0) ? -weight : weight;
			}
			angle /= numPoints;

			//
			//Convert the original points rigidly
			//
			std::vector<Math::Vector> pointsConvertedFinal;
			for(i=0;i<numPoints;i++)
			{
				Math::Vector curPoint = pointsOriginal[i]->location();

				//Subtract average initial position
				curPoint -= positionAvgInitial;

				//Rotate the vertex about the calculated axis by the calculated angle
				curPoint = curPoint.rotate(axis,angle);

				//Scale the vertex by the calculated average scaling factor
				curPoint *= scaling;

				//Move the vertex to its final location
				curPoint += positionAvgFinal;

				pointsConvertedFinal.push_back(curPoint);
			}

			return pointsConvertedFinal;
		}
	}
}
