#ifndef GEOMETRY_RELAXER_H
#define GEOMETRY_RELAXER_H

#include "atc/geometry/mesh/mesh.hpp"

#include <map>
#include <set>

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			class Relaxer
			{
				public:
					enum Mode {CENTERS,FACES};

					Relaxer();
					~Relaxer();

					void addVertex(ATC::Math::Vector* v);
					void link(ATC::Math::Vector* v1, ATC::Math::Vector* v2, float stiffness = 1.0);

					void iterations(unsigned int i);
					unsigned int iterations();

					void delta(float d);
					float delta();

					void force(float f);
					float force();

					void mode(Relaxer::Mode m);
					Relaxer::Mode mode();

					void relax();
					void relaxByCenters();
					void relaxByFaces();

				private:
					typedef std::map<ATC::Math::Vector*, ATC::Math::Vector> VertexDeltas;

					VertexDeltas _relaxByCenters();
					VertexDeltas _relaxByFaces();

					struct LinkParams
					{
						float distance;
						float stiffness;
					};
					typedef std::map<ATC::Math::Vector*, LinkParams> LinkList;
					typedef std::map<ATC::Math::Vector*, LinkList> MeshLinkList;

					std::set<ATC::Math::Vector*> m_vertices;
					MeshLinkList m_links;

					float m_delta;
					float m_force;
					unsigned int m_iterations;
					Relaxer::Mode m_mode;
			};
		}
	}
}

#endif
