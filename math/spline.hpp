#ifndef ATC_MATH_SPLINE_LIB_INC
#define ATC_MATH_SPLINE_LIB_INC

#include "atc/math.hpp"
#include "atc/atc.hpp"

#include <vector>
#include <string>

namespace ATC
{
	namespace Math
	{
		template<class T>
		class Spline
		{
			private:
				class Vertex
				{
					public:
						enum VertexType {CORNER, BEZIER_CORNER, CORNER_BEZIER, BEZIER_BEZIER, BEZIER};
						float t;
						T location, dirIn, dirOut;
						VertexType type;

						bool operator<(const Vertex& other) const
						{
							return t<other.t;
						}
				};

				class Segment
				{
					public:
						Vertex start, end;

						void rebuild(T defaultValue)
						{
							T x1 = start.location;
							T x2 = end.location;
							float scale = end.t - start.t;
							T v1 = start.dirOut * scale;
							T v2 = end.dirIn * scale;

							if(start.type == Vertex::CORNER && end.type == Vertex::CORNER)
							{
								//Straight linear interpolation:  Solve at^3 + bt^2 + ct + d with a=0, b=0 using x1 and x2
								a = defaultValue;
								b = defaultValue;
								c = x2 - x1;
								d = x1;
							}
							else if(start.type == Vertex::CORNER)
							{
								//Start vertex is corner:  Solve at^3 + bt^2 + ct + d with a=0 using x1,x2, and v2
								a = defaultValue;
								b = v2 - x2 + x1;
								c = 2.0f*(x2 - x1) - v2;
								d = x1;
							}
							else if(end.type == Vertex::CORNER)
							{
								//End vertex is corner:  Solve at^3 + bt^2 + ct + d with a=0 using x1,x2, and v1
								a = defaultValue;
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

						T interpolate(float t)
						{
							t = (t - start.t) / (end.t - start.t);

							return t*(t*(t*a + b) + c) + d;
						}

					private:
						T a, b, c, d;

				};

				std::set<Vertex> m_vertices;
				std::vector<Segment> m_segments;
				T m_defaultValue;

			public:
				Spline(T defaultValue)
				{
					m_defaultValue = defaultValue;
				}

				~Spline()
				{
				}

				void addCorner(float t, T location)
				{
					Vertex v;
					v.t = t;
					v.location = location;
					v.type = Vertex::CORNER;
					m_vertices.insert(v);
				}

				void addBezierCorner(float t, T location, T dirIn)
				{
					Vertex v;
					v.t = t;
					v.location = location;
					v.dirIn = dirIn;
					v.type = Vertex::BEZIER_CORNER;
					m_vertices.insert(v);
				}

				void addCornerBezier(float t, T location, T dirOut)
				{
					Vertex v;
					v.t = t;
					v.location = location;
					v.dirOut = dirOut;
					v.type = Vertex::CORNER_BEZIER;
					m_vertices.insert(v);
				}

				void addBezierBezier(float t, T location, T dirIn, T dirOut)
				{
					Vertex v;
					v.t = t;
					v.location = location;
					v.dirIn = dirIn;
					v.dirOut = dirOut;
					v.type = Vertex::BEZIER_BEZIER;
					m_vertices.insert(v);
				}

				void addBezier(float t, T location, T dir)
				{
					Vertex v;
					v.t = t;
					v.location = location;
					v.dirIn = dir;
					v.dirOut = dir;
					v.type = Vertex::BEZIER;
					m_vertices.insert(v);
				}

				T operator()(float t)
				{
					return interpolate(t);
				}

				T interpolate(float t)
				{
					FOREACH(m_segments, segment)
					{
						if(t >= (*segment).start.t && t <= (*segment).end.t) return (*segment).interpolate(t);
					}

					return T();
				}

				void rebuild()
				{
					m_segments.clear();

					Vertex prev = *(m_vertices.begin());
					std::set<Vertex>::iterator cur = m_vertices.begin();
					cur++;
					while(cur != m_vertices.end())
					{
						Segment s;
						s.start = prev;
						s.end = *cur;
						s.rebuild(m_defaultValue);
						m_segments.push_back(s);
						prev = *cur;
						cur++;
					}
				}
		};

		class VectorSpline : public Spline<ATC::Math::Vector>
		{
			public:
				VectorSpline();
		};

		class FloatSpline : public Spline<float>
		{
			public:
				FloatSpline();
				static FloatSpline createFromString(std::string values);
		};
	}
}

#endif
