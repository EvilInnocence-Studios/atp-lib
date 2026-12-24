#include "cylinder.hpp"

#include "atc/math/coordinate_system.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			Cylinder::Cylinder()
			{
				m_capTransform.translate(ATC::Math::Vector::Y_AXIS);
				useCaps(true);
				sides(8);
				heightSegments(1);
				capSegments(1);
				smoothSides(true);
				baseStartAngle(0.0f);
				baseEndAngle(2.0f * PI);
				capStartAngle(0.0f);
				capEndAngle(2.0f * PI);
				m_joinLastVertices = true;
			}

			void Cylinder::appendMesh(ATC::Geometry::Mesh* mesh)
			{
				unsigned int firstVertex = mesh->vertices().size();
				unsigned int firstNormal = mesh->normals().size();
				unsigned int firstTexture = mesh->textures().size();

				//Calculate angle offsets
				float startAngleOffset = (capStartAngle() - baseStartAngle()) / (float)heightSegments();
				float endAngleOffset = (capEndAngle() - baseEndAngle()) / (float)heightSegments();

				//Create side vertices, normals, and textures
				for(unsigned int a=0; a<=sides(); a++)
				{
					for(unsigned int h=0; h<=heightSegments(); h++)
					{
						//Determine start and end angles
						float startAngle = baseStartAngle() + (float)h * startAngleOffset;
						float endAngle = baseEndAngle() + (float)h * endAngleOffset;

						//Determine angle between adjacent sides
						float angleOffset = (endAngle - startAngle) / (float)sides();

						float angle = (float)(a) * angleOffset + startAngle;

						ATC::Math::Vector vBase, vStart, vEnd, vOffset;
						vBase.Set(cos(angle), 0.0f, -sin(angle));
						vStart = m_baseTransform.transform(vBase);
						vEnd = m_capTransform.transform(vBase);
						vOffset = (vEnd - vStart) / (float)heightSegments();

						//Calculate location of the cylinder center
						ATC::Math::Vector cBase, cStart, cEnd, cOffset;
						cBase.Set(0.0f, 0.0f, 0.0f);
						cStart = m_baseTransform.transform(cBase);
						cEnd = m_capTransform.transform(cBase);
						cOffset = (cEnd - cStart) / (float)heightSegments();

						//Only need to create texture coordinates for last group
						if(a<sides() || !m_joinLastVertices)
						{
							//Create vertex
							ATC::Math::Vector vLoc = vStart + (vOffset*(float)h);
							mesh->addVertex(new ATC::Geometry::Vertex(vLoc));

							//Create normal
							ATC::Math::Vector cLoc = cStart + (cOffset*(float)h);
							mesh->addNormal(new ATC::Geometry::Vertex((vLoc - cLoc).normalize()));
						}

						//Create texture
						mesh->addTexture(new ATC::Geometry::Vertex(ATC::Math::Vector((float)a / (float)sides(), (float)h / (float)heightSegments(), 0.0f)));
					}
				}

				//Create side faces
				for(unsigned int side=0; side<sides(); side++)
				{
					if(side == 1 && sides() == 2) continue;

					for(unsigned int height=0; height<heightSegments(); height++)
					{
						unsigned int v[4];
						v[0] = side * (heightSegments()+1) + height;
						v[1] = (side+1) * (heightSegments()+1) + height;
						v[2] = (side+1) * (heightSegments()+1) + (height+1);
						v[3] = side * (heightSegments()+1) + (height+1);

						ATC::Geometry::Face* face = new ATC::Geometry::Face();
						ATC::Geometry::Face::Point point;
						for(unsigned int i=0; i<4; i++)
						{
							unsigned int vnFix = (side == sides()-1 && (i==1 || i==2) && m_joinLastVertices) ? sides() * (heightSegments()+1) : 0;
							point.normal = mesh->normal(v[i] + firstNormal - vnFix);
							point.vertex = mesh->vertex(v[i] + firstVertex - vnFix);
							point.texture = mesh->texture(v[i] + firstTexture);
							face->addVertex(point);
						}
						mesh->addFace(face, "cylinder", "default");
					}
				}

				//Create caps
				if(useCaps())
				{
					//Reset start of vertices, normals, and textures for caps
					firstVertex = mesh->vertices().size();
					firstNormal = mesh->normals().size();
					firstTexture = mesh->textures().size();

					//TODO
				}
			}

			ATC::Math::AffineTransform& Cylinder::baseTransform()
			{
				return m_baseTransform;
			}

			ATC::Math::AffineTransform& Cylinder::capTransform()
			{
				return m_capTransform;
			}

			Cylinder* Cylinder::useCaps(bool u)
			{
				m_useCaps = u;
				return this;
			}

			bool Cylinder::useCaps()
			{
				return m_useCaps;
			}

			Cylinder* Cylinder::sides(unsigned int s)
			{
				if(s < 2) s = 2;
				m_sides = s;
				return this;
			}

			unsigned int Cylinder::sides()
			{
				return m_sides;
			}

			Cylinder* Cylinder::heightSegments(unsigned int h)
			{
				if(h == 0) h = 1;
				m_heightSegments = h;
				return this;
			}

			unsigned int Cylinder::heightSegments()
			{
				return m_heightSegments;
			}

			Cylinder* Cylinder::capSegments(unsigned int s)
			{
				if(s == 0) s = 1;
				m_capSegments = s;
				return this;
			}

			unsigned int Cylinder::capSegments()
			{
				return m_capSegments;
			}

			Cylinder* Cylinder::smoothSides(bool s)
			{
				m_smoothSides = s;
				return this;
			}

			bool Cylinder::smoothSides()
			{
				return m_smoothSides;
			}

			Cylinder* Cylinder::baseStartAngle(float a)
			{
				m_baseStartAngle = a;
				m_joinLastVertices = false;
				return this;
			}

			float Cylinder::baseStartAngle()
			{
				return m_baseStartAngle;
			}

			Cylinder* Cylinder::baseEndAngle(float a)
			{
				m_baseEndAngle = a;
				m_joinLastVertices = false;
				return this;
			}

			float Cylinder::baseEndAngle()
			{
				return m_baseEndAngle;
			}

			Cylinder* Cylinder::capStartAngle(float a)
			{
				m_capStartAngle = a;
				m_joinLastVertices = false;
				return this;
			}

			float Cylinder::capStartAngle()
			{
				return m_capStartAngle;
			}
			
			Cylinder* Cylinder::capEndAngle(float a)
			{
				m_capEndAngle = a;
				m_joinLastVertices = false;
				return this;
			}

			float Cylinder::capEndAngle()
			{
				return m_capEndAngle;
			}
		}
	}
}
