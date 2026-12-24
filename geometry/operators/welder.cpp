#include "welder.hpp"

#include "atc/math.hpp"
#include "atc/atc.hpp"
#include "atc/algorithms.hpp"
#include "atc/logging.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			Welder::Welder(ATC::Geometry::Mesh* mesh, float tolerance)
			{
				//Get the mesh vertices
				ATC::Math::PointList vertices = mesh->vertexLocations();

				//Setup the inn algorithm
				ATC::Algorithms::IncrementalNearestNeighbor inn(vertices);

				//Create a graph containing all of the vertices
				ATC::DataStructures::Graph graph;
				for(unsigned int i=0; i<vertices.size(); i++)
				{
					graph.addVertex(0.0f);
				}

				float tolerance2 = tolerance * tolerance;
				int numVertices = vertices.size();
				#pragma omp parallel for
				for(int i=0; i<numVertices; i++)
				{
					try {
						//Link all vertices closer than 'tolerance' to the current vertex in the graph
						inn.clearQueue();
						bool inTolerance = true;
						while(!inn.empty() && inTolerance)
						{
							ATC::DataStructures::KdTree::Point point = inn.next(vertices[i]);
							if((vertices[i] - point.object()).length2() <= tolerance2)
							{
								if(point.index() != i)
								{
									graph.addEdge(i,point.index());
								}
							}
							else
							{
								inTolerance = false;
							}
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error welding mesh vertex " + ATC::String::toString<>(i));
					}
				}

				//Mark all vertices as unvisited
				std::set<unsigned int> unvisitedVertices;
				for(unsigned int i=0; i<vertices.size(); i++) unvisitedVertices.insert(i);

				//Define and create the weld set generator which groups all of the points into welded elements
				class WeldSetGenerator : public ATC::DataStructures::Graph::Visitor
				{
					public:
						WeldSetGenerator(std::set<unsigned int>* unvisitedVertices, std::vector<std::set<unsigned int> >* mapping)
						{
							m_unvisitedVertices = unvisitedVertices;
							m_mapping = mapping;
							_addElement();
						}

						bool process(ATC::DataStructures::Graph* graph, unsigned int curVertex)
						{
							m_unvisitedVertices->erase(curVertex);
							m_curMapping->insert(curVertex);
							return true;
						}

						void addElement()
						{
							if(m_curMapping->size() <= 1)
							{
								//Don't need a new element if the last one didn't get welded to anything
								m_curMapping->clear();
							}
							else
							{
								_addElement();
							}
						}

						void _addElement()
						{
							m_mapping->push_back(std::set<unsigned int>());
							m_mappingSize = m_mapping->size();
							m_curMapping = &(*m_mapping)[m_mappingSize-1];
						}

					private:
						std::set<unsigned int>* m_unvisitedVertices;
						std::vector<std::set<unsigned int> >* m_mapping;
						std::set<unsigned int>* m_curMapping;
						unsigned int m_mappingSize;

				} generator(&unvisitedVertices, &m_vertexMapping);

				//Run the weld set generator until we are out of visited points
				while(!unvisitedVertices.empty())
				{
					generator.addElement();
					graph.breadthFirst(*unvisitedVertices.begin(),&generator);
				}
			}

			std::auto_ptr<ATC::Geometry::Mesh> Welder::weld(ATC::Geometry::Mesh* mesh)
			{
				std::auto_ptr<ATC::Geometry::Mesh> weldedMesh(new ATC::Geometry::Mesh(mesh));

				weldedMesh->weldVertices(m_vertexMapping);

				return weldedMesh;
			}
		}
	}
}
