#ifndef GEOMETRY_FFD_H
#define GEOMETRY_FFD_H

#include "atc/geometry.hpp"
#include "atc/math.hpp"

#include <boost/serialization/string.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

#include <string>

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			class FFD
			{
				public:
					class OutOfRange : public std::exception{};

					FFD();
					~FFD();

					ATC::Math::Vector min();
					ATC::Math::Vector max();
					void setExtents(ATC::Math::Vector min, ATC::Math::Vector max);
					void setBlockCount(unsigned int x, unsigned int y, unsigned int z);

					ATC::Math::Vector cellSize();
					unsigned int xCells();
					unsigned int yCells();
					unsigned int zCells();

					bool allowOutOfRange();
					void allowOutOfRange(bool a);

					ATC::Math::Vector& vertex(unsigned int x, unsigned int y, unsigned int z);

					void transform(Mesh* mesh);
					ATC::Math::Vector transform(ATC::Math::Vector point);
					void transform(FFD* ffd);

					void serialize(std::string fileName);
					void unserialize(std::string fileName);

					template<class Archive>
					void serialize(Archive & ar, const unsigned int version)
					{
						ar & boost::serialization::make_nvp("base",m_base);
						ar & boost::serialization::make_nvp("positions",m_positions);
						ar & boost::serialization::make_nvp("xVel",m_xVelocities);
						ar & boost::serialization::make_nvp("yVel",m_yVelocities);
						ar & boost::serialization::make_nvp("zVel",m_zVelocities);
						ar & boost::serialization::make_nvp("blocks",m_blocks);
					}

				private:
					class Block
					{
						public:
							Block();
							Block(
								ATC::Geometry::Objects::Grid* basePositions,
								ATC::Geometry::Objects::Grid* curPositions,
								ATC::Geometry::Objects::Grid* xVelocities,
								ATC::Geometry::Objects::Grid* yVelocities,
								ATC::Geometry::Objects::Grid* zVelocities,
								unsigned int xBase, unsigned int yBase, unsigned int zBase
							);
							~Block();
							ATC::Math::Vector interpolate(ATC::Math::Vector point);

							template<class Archive>
							void serialize(Archive & ar, const unsigned int version)
							{
								ar & boost::serialization::make_nvp("blockBase",m_blockBase);
								ar & boost::serialization::make_nvp("cellSize",m_cellSize);
								ar & boost::serialization::make_nvp("vertices",m_vertices);
							}

						private:
							class Vertex
							{
								public:
									ATC::Math::Vector* loc;
									ATC::Math::Vector* xVel;
									ATC::Math::Vector* yVel;
									ATC::Math::Vector* zVel;

									template<class Archive>
									void serialize(Archive & ar, const unsigned int version)
									{
										ar & boost::serialization::make_nvp("loc",loc);
										ar & boost::serialization::make_nvp("xVel",xVel);
										ar & boost::serialization::make_nvp("yVel",yVel);
										ar & boost::serialization::make_nvp("zVel",zVel);
									}
							};

							ATC::Math::Vector _interpolateSpline(
								ATC::Math::Vector p1, ATC::Math::Vector v1,
								ATC::Math::Vector p2, ATC::Math::Vector v2,
								float t
							);

							ATC::Math::Vector m_blockBase;
							ATC::Math::Vector m_cellSize;
							Vertex m_vertices[2][2][2];
					};

					void _invalidate();
					void _rebuildBlocks();
					Block* _getBlock(ATC::Math::Vector point);
					Block* _getBlock(unsigned int x, unsigned int y, unsigned int z);

					ATC::Geometry::Objects::Grid m_base;
					ATC::Geometry::Objects::Grid m_positions;
					ATC::Geometry::Objects::Grid m_xVelocities;
					ATC::Geometry::Objects::Grid m_yVelocities;
					ATC::Geometry::Objects::Grid m_zVelocities;
					std::vector<Block> m_blocks;
					bool m_allowOutOfRange;
			};
		}
	}
}

#endif
