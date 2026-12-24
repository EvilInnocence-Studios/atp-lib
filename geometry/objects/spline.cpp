#include "spline.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			//--Spline Class--//

			Spline::Spline()
			{
				m_needsRebuild = true;
			}

			Spline::~Spline()
			{
			}

			std::auto_ptr<ATC::Geometry::Mesh> Spline::getMesh()
			{
				std::auto_ptr<ATC::Geometry::Mesh> mesh(new ATC::Geometry::Mesh());

				//TODO:  generate mesh from spline

				return mesh;
			}

			void Spline::addVertex(ATC::Math::Vector location, ATC::Math::Vector dirIn, ATC::Math::Vector dirOut, VertexType type)
			{
				m_needsRebuild = true;
				m_vertices.push_back(Spline::Vertex(location, dirIn, dirOut, type));
				if(m_vertices.size() > 1)
				{
					m_segments.push_back(Spline::Segment(&(m_vertices[m_vertices.size()-2]),&(m_vertices[m_vertices.size()-1])));
				}
			}

			void Spline::setType(unsigned int i, VertexType t)
			{
				m_needsRebuild = true;
				m_vertices[i].setType(t);
			}

			Spline::VertexType Spline::type(unsigned int i)
			{
				return m_vertices[i].type();
			}

			ATC::Math::Vector Spline::location(unsigned int i)
			{
				return m_vertices[i].location();
			}

			void Spline::setLocation(unsigned int i, ATC::Math::Vector loc)
			{
				m_vertices[i].setLocation(loc);
				m_needsRebuild = true;
			}

			ATC::Math::Vector Spline::dirIn(unsigned int i)
			{
				return m_vertices[i].dirIn();
			}

			void Spline::setDirIn(unsigned int i, ATC::Math::Vector dir)
			{
				m_vertices[i].setDirIn(dir);
				m_needsRebuild = true;
			}

			ATC::Math::Vector Spline::dirOut(unsigned int i)
			{
				return m_vertices[i].dirOut();
			}

			void Spline::setDirOut(unsigned int i, ATC::Math::Vector dir)
			{
				m_vertices[i].setDirOut(dir);
				m_needsRebuild = true;
			}

			ATC::Math::Vector Spline::interpolate(float t)
			{
				if(m_needsRebuild)
				{
					for(unsigned int i=0;i<m_segments.size();i++)
					{
						m_segments[i].solve();
					}
					m_needsRebuild = false;
				}

				//Keep the offset inside the spline
				if(t < 0.0f) t = 0.0f;
				if(t > 1.0f) t = 1.0f;

				//Get the raw position along the spline
				float rawIndex = t*(float)m_segments.size();
				
				//Determine which segment we're on
				unsigned int index = (unsigned int)rawIndex;
				if(index == m_segments.size()) index--;

				//Determine how far along the segment we are
				float offset = rawIndex - (float)index;

				//Interpolate along the spline
				return m_segments[index].interpolate(offset);
			}

			//--Spline Vertex Class--//

			Spline::Vertex::Vertex(ATC::Math::Vector location, ATC::Math::Vector dirIn, ATC::Math::Vector dirOut, VertexType type)
			{
				m_location = location;
				m_dirIn = dirIn;
				m_dirOut = dirOut;
				m_type = type;
			}

			void Spline::Vertex::setType(Spline::VertexType t)
			{
				m_type = t;
				if(m_type == Spline::BEZIER) m_dirIn = m_dirOut;  //For bezier curves, dirIn and dirOut are equal
			}

			Spline::VertexType Spline::Vertex::type()
			{
				return m_type;
			}

			ATC::Math::Vector Spline::Vertex::location()
			{
				return m_location;
			}

			void Spline::Vertex::setLocation(ATC::Math::Vector loc)
			{
				m_location = loc;
			}

			ATC::Math::Vector Spline::Vertex::dirIn()
			{
				return m_dirIn;
			}

			void Spline::Vertex::setDirIn(ATC::Math::Vector dir)
			{
				m_dirIn = dir;
				if(m_type == Spline::BEZIER) m_dirOut = m_dirIn;  //For bezier curves, dirIn and dirOut are equal
			}

			ATC::Math::Vector Spline::Vertex::dirOut()
			{
				return m_dirOut;
			}

			void Spline::Vertex::setDirOut(ATC::Math::Vector dir)
			{
				m_dirOut = dir;
				if(m_type == Spline::BEZIER) m_dirIn = m_dirOut;  //For bezier curves, dirIn and dirOut are equal
			}

			//--Spline Segment Class--//

			Spline::Segment::Segment(Vertex* start, Vertex* end)
			{
				m_start = start;
				m_end = end;
			}

			Spline::Segment::~Segment()
			{
			}

			void Spline::Segment::solve()
			{
				ATC::Math::Vector x1 = m_start->location();
				ATC::Math::Vector x2 = m_end->location();
				ATC::Math::Vector v1 = m_start->dirOut();
				ATC::Math::Vector v2 = m_end->dirIn();

				if(m_start->type() == Spline::CORNER && m_end->type() == Spline::CORNER)
				{
					//Straight linear interpolation:  Solve at^3 + bt^2 + ct + d with a=0, b=0 using x1 and x2
					a = ATC::Math::Vector::Null;
					b = ATC::Math::Vector::Null;
					c = x2 - x1;
					d = x1;
				}
				else if(m_start->type() == Spline::CORNER)
				{
					//Start vertex is corner:  Solve at^3 + bt^2 + ct + d with a=0 using x1,x2, and v2
					a = ATC::Math::Vector::Null;
					b = v2 - x2 + x1;
					c = 2.0f*(x2 - x1) - v2;
					d = x1;
				}
				else if(m_end->type() == Spline::CORNER)
				{
					//End vertex is corner:  Solve at^3 + bt^2 + ct + d with a=0 using x1,x2, and v1
					a = ATC::Math::Vector::Null;
					b = x2 - x1 - v1;
					c = v1;
					d = x1;
				}
				else
				{
					//Neither vertex is a corner:  Solve at^3 + bt^2 + ct + d using x1,x2,v1, and v2
					a = v2 + v1 -2.0f*(x2 - x1);
					b = 3.0f*(x2 - x1) - 2.0f*v1 - v2;
					c = v1;
					d = x1;
				}
			}

			ATC::Math::Vector Spline::Segment::interpolate(float t)
			{
				return t*(t*(t*a + b) + c) + d;
			}
		}
	}
}
