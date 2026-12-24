#include "grid.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			Grid::Grid()
			{
			}

			Grid::~Grid()
			{
			}

			void Grid::appendMesh(ATC::Geometry::Mesh* mesh)
			{

				//add all grid vertices to mesh
				for(unsigned int x=0; x<=m_xCells; x++)
				{
					for(unsigned int y=0; y<=m_yCells; y++)
					{
						for(unsigned int z=0; z<=m_zCells; z++)
						{
							mesh->addVertex(new ATC::Geometry::Vertex(vertex(x,y,z)));

							//Add a face so we can see the mesh for testing
							if(x>0 && y>0)
							{
								ATC::Geometry::Face* newFace = new ATC::Geometry::Face();
								ATC::Geometry::Face::Point newFacePoint;

								newFacePoint.vertex = mesh->vertex(vertexOffset(x-1,y-1,z));
								newFace->addVertex(newFacePoint);
								newFacePoint.vertex = mesh->vertex(vertexOffset(x,y-1,z));
								newFace->addVertex(newFacePoint);
								newFacePoint.vertex = mesh->vertex(vertexOffset(x,y,z));
								newFace->addVertex(newFacePoint);
								newFacePoint.vertex = mesh->vertex(vertexOffset(x-1,y,z));
								newFace->addVertex(newFacePoint);

								mesh->addFace(newFace,"grid","grid");
							}
						}
					}
				}
			}

			ATC::Math::Vector Grid::min()
			{
				return m_extentsMin;
			}

			ATC::Math::Vector Grid::max()
			{
				return m_extentsMax;
			}

			unsigned int Grid::xCells()
			{
				return m_xCells;
			}

			unsigned int Grid::yCells()
			{
				return m_yCells;
			}

			unsigned int Grid::zCells()
			{
				return m_zCells;
			}

			ATC::Math::Vector Grid::cellSize()
			{
				return ATC::Math::Vector(
					(m_extentsMax.x - m_extentsMin.x)/(float)m_xCells,
					(m_extentsMax.y - m_extentsMin.y)/(float)m_yCells,
					(m_extentsMax.z - m_extentsMin.z)/(float)m_zCells
				);
			}

			void Grid::setExtents(ATC::Math::Vector min, ATC::Math::Vector max)
			{
				m_extentsMin = min;
				m_extentsMax = max;

				m_vertices.clear();
			}

			void Grid::setCellCount(unsigned int x, unsigned int y, unsigned int z)
			{
				m_vertices.clear();

				m_xCells = x;
				m_yCells = y;
				m_zCells = z;
			}

			ATC::Math::Vector& Grid::operator()(unsigned int x, unsigned int y, unsigned int z)
			{
				return vertex(x,y,z);
			}

			ATC::Math::Vector& Grid::vertex(unsigned int x, unsigned int y, unsigned int z)
			{
				if(m_vertices.size() == 0) _rebuild();

				return m_vertices[vertexOffset(x,y,z)];
			}

			unsigned int Grid::vertexOffset(unsigned int x, unsigned int y, unsigned int z)
			{
				return (x * (m_yCells+1) + y) * (m_zCells+1) + z;
			}

			void Grid::_rebuild()
			{
				m_vertices.resize((m_xCells+1) * (m_yCells+1) * (m_zCells+1));

				ATC::Math::Vector diff(
					(m_extentsMax.x - m_extentsMin.x) / (float)m_xCells,
					(m_extentsMax.y - m_extentsMin.y) / (float)m_yCells,
					(m_extentsMax.z - m_extentsMin.z) / (float)m_zCells
				);

				for(unsigned int x = 0; x<=m_xCells; x++)
				{
					for(unsigned int y=0; y<=m_yCells; y++)
					{
						for(unsigned int z=0; z<=m_zCells; z++)
						{
							vertex(x,y,z).Set(
								m_extentsMin.x + (float)(x)*diff.x,
								m_extentsMin.y + (float)(y)*diff.y,
								m_extentsMin.z + (float)(z)*diff.z
							);
						}
					}
				}
			}
		}
	}
}
