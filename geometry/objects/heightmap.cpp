#include "heightmap.hpp"
#include "plane.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			HeightMap::HeightMap(unsigned int width, unsigned int height)
			{
				m_width = width;
				m_height = height;
			}

			void HeightMap::appendMesh(ATC::Geometry::Mesh* mesh)
			{
				Plane plane(1.0f, 1.0f, width(), height());
				std::auto_ptr<Mesh> planeMesh = plane.getMesh();
				for(unsigned int x=0; x<=width(); x++)
				{
					for(unsigned int y=0; y<=height(); y++)
					{
						unsigned int vertex = plane.vertexOffset(x,y);
						planeMesh->vertex(vertex)->location().z = m_altitudes[x][y];
					}
				}
				mesh->append(planeMesh.get());
			}

			void HeightMap::altitude(unsigned int x, unsigned int y, float val)
			{
				m_altitudes[x][y] = val;
			}

			float HeightMap::altitude(unsigned int x, unsigned int y)
			{
				return m_altitudes[x][y];
			}

			unsigned int HeightMap::width()
			{
				return m_width;
			}

			unsigned int HeightMap::height()
			{
				return m_height;
			}

			ATC::Math::Vector HeightMap::location(unsigned int x, unsigned int y)
			{
				return ATC::Math::Vector((float)x/(float)m_width, (float)y/(float)m_height, m_altitudes[x][y]);
			}
		}
	}
}