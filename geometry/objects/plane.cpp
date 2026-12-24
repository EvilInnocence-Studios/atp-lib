#include "plane.hpp"

#include "atc/math.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			Plane::Plane(float w, float h, unsigned int r, unsigned int c)
			{
				width(w);
				height(h);
				rows(r);
				columns(c);
			}

			unsigned int Plane::vertexOffset(unsigned int x, unsigned int y)
			{
				return x * (m_rows + 1) + y;
			}

			void Plane::appendMesh(ATC::Geometry::Mesh* mesh)
			{

				//Define limits
				float minX = -m_width / 2.0f;
				float maxX =  m_width / 2.0f;
				float incX =  m_width / (float)m_cols;
				
				float minY = -m_height / 2.0f;
				float maxY =  m_height / 2.0f;
				float incY =  m_height / (float)m_rows;
				
				//Create vertices and textures
				for(unsigned int i=0;i<=m_cols;i++)
				{
					for(unsigned int j=0;j<=m_rows;j++)
					{
						mesh->addVertex(new ATC::Geometry::Vertex(ATC::Math::Vector(minX + incX*i, minY + incY*j,0)));
						mesh->addTexture(new ATC::Geometry::Vertex(ATC::Math::Vector((float)i/(float)m_cols,(float)j/(float)m_rows,0)));
						mesh->addNormal(new ATC::Geometry::Vertex(ATC::Math::Vector(0.0f, 0.0f, 1.0f)));
					}
				}

				//Create faces
				for(unsigned int i=0;i<m_cols;i++)
				{
					for(unsigned int j=0;j<m_rows;j++)
					{
						//TODO:  something wrong here
						ATC::Geometry::Face::Point p;
						ATC::Geometry::Face* f = new ATC::Geometry::Face();

						p.vertex = mesh->vertex(j*(m_cols+1)+i);
						p.texture = mesh->texture(j*(m_cols+1)+i);
						p.normal = mesh->normal(j*(m_cols+1)+i);
						f->addVertex(p);

						p.vertex = mesh->vertex((j+1)*(m_cols+1)+i);
						p.texture = mesh->texture((j+1)*(m_cols+1)+i);
						p.normal = mesh->normal((j+1)*(m_cols+1)+i);
						f->addVertex(p);

						p.vertex = mesh->vertex((j+1)*(m_cols+1)+(i+1));
						p.texture = mesh->texture((j+1)*(m_cols+1)+(i+1));
						p.normal = mesh->normal((j+1)*(m_cols+1)+(i+1));
						f->addVertex(p);

						p.vertex = mesh->vertex(j*(m_cols+1)+(i+1));
						p.texture = mesh->texture(j*(m_cols+1)+(i+1));
						p.normal = mesh->normal(j*(m_cols+1)+(i+1));
						f->addVertex(p);

						mesh->addFace(f,"plane","default");
					}
				}
			}

			float Plane::width()
			{
				return m_width;
			}

			void Plane::width(float w)
			{
				m_width = w;
			}

			float Plane::height()
			{
				return m_height;
			}

			void Plane::height(float h)
			{
				m_height = h;
			}

			unsigned int Plane::rows()
			{
				return m_rows;
			}

			void Plane::rows(unsigned int r)
			{
				m_rows = r;
			}

			unsigned int Plane::columns()
			{
				return m_cols;
			}

			void Plane::columns(unsigned int c)
			{
				m_cols = c;
			}
		}
	}
}
