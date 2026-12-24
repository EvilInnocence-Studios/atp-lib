#include "sphere.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			Sphere::Sphere()
			{
				radius(1.0f);
				startAngle(-PI / 2.0f);
				endAngle(PI / 2.0f);
				segments(8);
			}

			Sphere* Sphere::radius(float r)
			{
				m_radius = r;
				return this;
			}

			float Sphere::radius()
			{
				return m_radius;
			}

			Sphere* Sphere::startAngle(float a)
			{
				m_startAngle = a;
				return this;
			}

			float Sphere::startAngle()
			{
				return m_startAngle;
			}

			Sphere* Sphere::segments(unsigned int s)
			{
				m_segments = s;
				return this;
			}

			unsigned int Sphere::segments()
			{
				return m_segments;
			}

			Sphere* Sphere::endAngle(float a)
			{
				m_endAngle = a;
				return this;
			}

			float Sphere::endAngle()
			{
				return m_endAngle;
			}

			void Sphere::appendMesh(ATC::Geometry::Mesh* mesh)
			{
				unsigned int firstVertex = mesh->vertices().size();
				unsigned int firstNormal = mesh->normals().size();
				unsigned int firstTexture = mesh->textures().size();

				int sides = segments();
				int heightSegments = segments() / 2;

				//Determine side angle
				float angleOffset = (endAngle() - startAngle()) / heightSegments;

				//Create side vertices, normals, and textures
				for(int side=0; side<=sides; side++)
				{
					float hAngle = 2.0f * PI * (float)side / (float)sides;

					for(int height=0; height<=heightSegments; height++)
					{
						float vAngle = startAngle() + (float)(height) * angleOffset;

						//Only need to create texture coordinates for last group
						if(side<segments())
						{
							//Create vertex
							ATC::Math::Vector vLoc = (ATC::Math::Vector::X_AXIS * radius())
								.rotate(ATC::Math::Vector::Z_AXIS, vAngle)
								.rotate(ATC::Math::Vector::Y_AXIS, hAngle);
							mesh->addVertex(new ATC::Geometry::Vertex(vLoc));

							//Create normal
							mesh->addNormal(new ATC::Geometry::Vertex(vLoc.normalize()));
						}

						//Create texture
						mesh->addTexture(new ATC::Geometry::Vertex(
							ATC::Math::Vector(
								(float)side / (float)segments(),
								vAngle / (2.0f * PI),
								0.0f
							)
						));
					}
				}

				//Create side faces
				for(int side=0; side<sides; side++)
				{
					for(int height=0; height<heightSegments; height++)
					{
						unsigned int v[4];
						v[0] = side * (heightSegments+1) + height;
						v[1] = (side+1) * (heightSegments+1) + height;
						v[2] = (side+1) * (heightSegments+1) + (height+1);
						v[3] = side * (heightSegments+1) + (height+1);

						ATC::Geometry::Face* face = new ATC::Geometry::Face();
						ATC::Geometry::Face::Point point;
						for(unsigned int i=0; i<4; i++)
						{
							unsigned int vnFix = (side == sides-1 && (i==1 || i==2)) ? sides * (heightSegments+1) : 0;
							point.normal = mesh->normal(v[i] + firstNormal - vnFix);
							point.vertex = mesh->vertex(v[i] + firstVertex - vnFix);
							point.texture = mesh->texture(v[i] + firstTexture);
							face->addVertex(point);
						}
						mesh->addFace(face, "sphere", "default");
					}
				}
			}
		}
	}
}
