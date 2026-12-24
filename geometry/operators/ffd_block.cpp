#include "ffd.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			//Empty constructor needed only for serialization
			FFD::Block::Block(){}

			FFD::Block::Block(
				ATC::Geometry::Objects::Grid* basePositions,
				ATC::Geometry::Objects::Grid* curPositions,
				ATC::Geometry::Objects::Grid* xVelocities,
				ATC::Geometry::Objects::Grid* yVelocities,
				ATC::Geometry::Objects::Grid* zVelocities,
				unsigned int xBase, unsigned int yBase, unsigned int zBase
			)
			{
				m_blockBase = basePositions->vertex(xBase,yBase,zBase);
				m_cellSize = basePositions->cellSize();

				for(unsigned int x=0; x<2; x++)
				{
					for(unsigned int y=0; y<2; y++)
					{
						for(unsigned int z=0; z<2; z++)
						{
							m_vertices[x][y][z].loc = &(curPositions->vertex(xBase + x, yBase + y, zBase + z));
							m_vertices[x][y][z].xVel = &(xVelocities->vertex(xBase + x, yBase + y, zBase + z));
							m_vertices[x][y][z].yVel = &(yVelocities->vertex(xBase + x, yBase + y, zBase + z));
							m_vertices[x][y][z].zVel = &(zVelocities->vertex(xBase + x, yBase + y, zBase + z));
						}
					}
				}
			}

			FFD::Block::~Block()
			{
			}

			ATC::Math::Vector FFD::Block::interpolate(ATC::Math::Vector point)
			{
				ATC::Math::Vector offset = point - m_blockBase;
				ATC::Math::Vector cellSize = m_cellSize;

				offset.Set(offset.x/cellSize.x, offset.y/cellSize.y, offset.z/cellSize.z);

				//Keep the offset inside the box
				if(offset.x < 0.0f) offset.x = 0.0f;
				if(offset.x > 1.0f) offset.x = 1.0f;
				if(offset.y < 0.0f) offset.y = 0.0f;
				if(offset.y > 1.0f) offset.y = 1.0f;
				if(offset.z < 0.0f) offset.z = 0.0f;
				if(offset.z > 1.0f) offset.z = 1.0f;

				//Set initial positions and velocities
				ATC::Math::Vector pos1[2][2][2];
				ATC::Math::Vector xVel1[2][2][2];
				ATC::Math::Vector yVel1[2][2][2];
				ATC::Math::Vector zVel1[2][2][2];
				for(unsigned int x=0; x<2; x++)
				{
					for(unsigned int y=0; y<2; y++)
					{
						for(unsigned int z=0; z<2; z++)
						{
							pos1[x][y][z] = *(m_vertices[x][y][z].loc);
							xVel1[x][y][z] = *(m_vertices[x][y][z].xVel);
							yVel1[x][y][z] = *(m_vertices[x][y][z].yVel);
							zVel1[x][y][z] = *(m_vertices[x][y][z].zVel);
						}
					}
				}

				//Set first round of interpolation (finding pos, y-vel, and z-vel along spline in the x-direction)
				ATC::Math::Vector pos2[2][2];
				ATC::Math::Vector yVel2[2][2];
				ATC::Math::Vector zVel2[2][2];

				for(unsigned int y=0; y<2; y++)
				{
					for(unsigned int z=0; z<2; z++)
					{
						pos2[y][z] = _interpolateSpline(pos1[0][y][z],xVel1[0][y][z],pos1[1][y][z],xVel1[1][y][z],offset.x);
						yVel2[y][z] = yVel1[0][y][z] + offset.x*(yVel1[1][y][z] - yVel1[0][y][z]);
						zVel2[y][z] = zVel1[0][y][z] + offset.x*(zVel1[1][y][z] - zVel1[0][y][z]);
					}
				}

				//Set second round of interpolation (finding pos and z-vel along derived splines in the y-direction)
				ATC::Math::Vector pos3[2];
				ATC::Math::Vector zVel3[2];

				pos3[0] = _interpolateSpline(pos2[0][0],yVel2[0][0],pos2[1][0],yVel2[1][0],offset.y);
				pos3[1] = _interpolateSpline(pos2[0][1],yVel2[0][1],pos2[1][1],yVel2[1][1],offset.y);

				zVel3[0] = zVel2[0][0] + offset.y*(zVel2[1][0] - zVel2[0][0]);
				zVel3[1] = zVel2[0][1] + offset.y*(zVel2[1][1] - zVel2[0][1]);

				//Set third round of interpolation
				return _interpolateSpline(pos3[0],zVel3[0],pos3[1],zVel3[1],offset.z);
			}

			ATC::Math::Vector FFD::Block::_interpolateSpline(
				ATC::Math::Vector p1, ATC::Math::Vector v1,
				ATC::Math::Vector p2, ATC::Math::Vector v2,
				float t
			)
			{
				using namespace ATC::Geometry::Objects;

				Spline spline;
				spline.addVertex(p1,v1,v1,(v1 == ATC::Math::Vector::Null ? Spline::CORNER : Spline::BEZIER_CORNER));
				spline.addVertex(p2,v2,v2,(v2 == ATC::Math::Vector::Null ? Spline::CORNER : Spline::BEZIER_CORNER));
				return spline.interpolate(t);
			}
		}
	}
}
