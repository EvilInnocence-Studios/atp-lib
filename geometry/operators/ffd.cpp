#include "ffd.hpp"

#include "atc/logging.hpp"
#include "atc/string.hpp"

#include <iostream>
#include <fstream>

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			FFD::FFD()
			{
				m_allowOutOfRange = false;
			}

			FFD::~FFD()
			{
			}

			ATC::Math::Vector FFD::min()
			{
				return m_base.min();
			}

			ATC::Math::Vector FFD::max()
			{
				return m_base.max();
			}

			void FFD::setExtents(ATC::Math::Vector min, ATC::Math::Vector max)
			{
				m_positions.setExtents(min,max);
				m_base.setExtents(min,max);
				m_xVelocities.setExtents(min,max);
				m_yVelocities.setExtents(min,max);
				m_zVelocities.setExtents(min,max);
				_invalidate();
			}

			void FFD::setBlockCount(unsigned int x, unsigned int y, unsigned int z)
			{
				m_positions.setCellCount(x,y,z);
				m_base.setCellCount(x,y,z);
				m_xVelocities.setCellCount(x,y,z);
				m_yVelocities.setCellCount(x,y,z);
				m_zVelocities.setCellCount(x,y,z);
				_invalidate();
			}

			ATC::Math::Vector FFD::cellSize()
			{
				return m_base.cellSize();
			}

			unsigned int FFD::xCells()
			{
				return m_base.xCells();
			}

			unsigned int FFD::yCells()
			{
				return m_base.yCells();
			}

			unsigned int FFD::zCells()
			{
				return m_base.zCells();
			}

			bool FFD::allowOutOfRange()
			{
				return m_allowOutOfRange;
			}

			void FFD::allowOutOfRange(bool a)
			{
				m_allowOutOfRange = a;
			}

			void FFD::transform(Mesh* mesh)
			{
				try {
					if(m_blocks.size() == 0) _rebuildBlocks();
				}
				catch(...) {
					LOG_ERROR("Unknown error rebuilding ffd blocks");
				}

				int numVertices;
				try {
					numVertices = mesh->vertices().size();
				}
				catch(...) {
					LOG_ERROR("Unknown error getting mesh vertex count");
				}

				#pragma omp parallel for
				for(int i=0;i<numVertices; i++)
				{
					int curIndex = i;
					try
					{
						mesh->vertex(curIndex)->location(transform(mesh->vertex(curIndex)->location()));
					}
					catch(FFD::OutOfRange e)
					{
						std::string message = "Mesh vertex " + ATC::String::toString<>(curIndex) + " is out of range of the FFD transform.\n";
						message += "Location: " + ATC::String::toString<>(mesh->vertex(curIndex)->location()) + "\n";
						message += "Min: " + ATC::String::toString<>(min()) + "\n";
						message += "Max: " + ATC::String::toString<>(max());

						LOG_ERROR(message);
					}
					catch(...) {
						LOG_ERROR("Unknown error transforming mesh vertex " + ATC::String::toString<>(curIndex) + " via FFD transform");
					}
				}

				try {
					_invalidate();
				}
				catch(...) {
					LOG_ERROR("Unknown error invalidating ffd");
				}
			}

			ATC::Math::Vector FFD::transform(ATC::Math::Vector point)
			{
				FFD::Block* block;

				try {
					block = _getBlock(point);
				}
				catch(FFD::OutOfRange e)
				{
					if(m_allowOutOfRange)
					{
						return point;
					}
					else
					{
						throw e;
					}
				}

				return block->interpolate(point);
			}

			void FFD::transform(FFD* ffd)
			{
				for(unsigned int x=0; x<=ffd->xCells(); x++)
				{
					for(unsigned int y=0; y<=ffd->yCells(); y++)
					{
						for(unsigned int z=0; z<=ffd->zCells(); z++)
						{
							ffd->vertex(x,y,z) = transform(ffd->vertex(x,y,z));
						}
					}
				}
			}

			ATC::Math::Vector& FFD::vertex(unsigned int x, unsigned int y, unsigned int z)
			{
				return m_positions.vertex(x,y,z);
			}

			void FFD::_invalidate()
			{
				m_blocks.clear();
			}

			void FFD::_rebuildBlocks()
			{
				m_blocks.clear();

				unsigned int xCells = m_base.xCells();
				unsigned int yCells = m_base.yCells();
				unsigned int zCells = m_base.zCells();

				for(unsigned int x=0; x<=xCells; x++)
				{
					for(unsigned int y=0; y<=yCells; y++)
					{
						for(unsigned int z=0; z<=zCells; z++)
						{
							if(x<xCells && y<yCells && z<zCells)
							{
								m_blocks.push_back(FFD::Block(&m_base,&m_positions,&m_xVelocities,&m_yVelocities,&m_zVelocities,x,y,z));
							}

							//Calculate velocities
							m_xVelocities(x,y,z) = (x==0 || x==xCells)
								? ATC::Math::Vector::Null
								: 0.5f * (m_positions(x+1,y,z) - m_positions(x-1,y,z));

							m_yVelocities(x,y,z) = (y==0 || y==yCells)
								? ATC::Math::Vector::Null
								: 0.5f * (m_positions(x,y+1,z) - m_positions(x,y-1,z));

							m_zVelocities(x,y,z) = (z==0 || z==zCells)
								? ATC::Math::Vector::Null
								: 0.5f * (m_positions(x,y,z+1) - m_positions(x,y,z-1));
						}
					}
				}
			}

			FFD::Block* FFD::_getBlock(ATC::Math::Vector point)
			{
				if(
					point.x < min().x || point.x > max().x ||
					point.y < min().y || point.y > max().y ||
					point.z < min().z || point.z > max().z
				)
				{
					throw OutOfRange();
				}

				//TODO:  determine block index from point coordinates
				ATC::Math::Vector offset = point - min();
				ATC::Math::Vector cell = cellSize();

				unsigned int x = (unsigned int)(offset.x / cell.x);
				if(x==xCells()) x--;

				unsigned int y = (unsigned int)(offset.y / cell.y);
				if(y==yCells()) y--;

				unsigned int z = (unsigned int)(offset.z / cell.z);
				if(z==zCells()) z--;

				return _getBlock(x,y,z);
			}

			FFD::Block* FFD::_getBlock(unsigned int x, unsigned int y, unsigned int z)
			{
				return &(m_blocks[(x * yCells() + y) * zCells() + z]);
			}

			void FFD::serialize(std::string fileName)
			{
				std::ofstream outFile;
				outFile.open(fileName.c_str(),std::ios::binary);
				boost::archive::binary_oarchive archive(outFile);
				archive << *this;
				outFile.close();
			}

			void FFD::unserialize(std::string fileName)
			{
				std::ifstream inFile;
				inFile.open(fileName.c_str(),std::ios::binary);
				boost::archive::binary_iarchive archive(inFile);
				archive >> *this;
				inFile.close();
			}
		}
	}
}
