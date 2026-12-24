#ifndef ATC_GEOMETRY_SPLINE_LIB_INC
#define ATC_GEOMETRY_SPLINE_LIB_INC

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/geometry/objects/object.hpp"
#include "atc/math.hpp"

#include <vector>

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class Spline
			{
				public:
					enum VertexType {CORNER, BEZIER, BEZIER_CORNER};

					Spline();
					~Spline();

					std::auto_ptr<ATC::Geometry::Mesh> getMesh();

					void addVertex(ATC::Math::Vector location, ATC::Math::Vector dirIn, ATC::Math::Vector dirOut, VertexType type);

					void setType(unsigned int i, VertexType t);
					VertexType type(unsigned int i);

					ATC::Math::Vector location(unsigned int i);
					void setLocation(unsigned int i, ATC::Math::Vector loc);
					ATC::Math::Vector dirIn(unsigned int i);
					void setDirIn(unsigned int i, ATC::Math::Vector dir);
					ATC::Math::Vector dirOut(unsigned int i);
					void setDirOut(unsigned int i, ATC::Math::Vector dir);

					ATC::Math::Vector interpolate(float t);

				private:
					class Vertex
					{
						public:
							Vertex(ATC::Math::Vector location, ATC::Math::Vector dirIn, ATC::Math::Vector dirOut, VertexType type);

							void setType(VertexType t);
							VertexType type();

							ATC::Math::Vector location();
							void setLocation(ATC::Math::Vector loc);

							ATC::Math::Vector dirIn();
							void setDirIn(ATC::Math::Vector dir);

							ATC::Math::Vector dirOut();
							void setDirOut(ATC::Math::Vector dir);

						private:
							ATC::Math::Vector m_location;
							ATC::Math::Vector m_dirIn;
							ATC::Math::Vector m_dirOut;
							VertexType m_type;
					};

					class Segment
					{
						public:
							Segment(Vertex* start, Vertex* end);
							~Segment();

							void solve();

							ATC::Math::Vector interpolate(float t);

						private:
							Vertex* m_start;
							Vertex* m_end;
							ATC::Math::Vector a,b,c,d;
					};

					std::vector<Vertex> m_vertices;
					std::vector<Segment> m_segments;
					bool m_needsRebuild;
			};
		}
	}
}

#endif
