#include "flatter.hpp"

#include <queue>
#include <vector>

namespace ATC
{
	namespace Graphics
	{
		Color::Color()
		{
		}

		Color::Color(unsigned char red, unsigned char green, unsigned char blue)
		{
			this->red = red;
			this->green = green;
			this->blue = blue;
		}

		Flatter::Segment::Segment()
		{
		}

		Flatter::Segment::Segment(unsigned int x, unsigned int index)
		{
			this->x = x;
			this->index =  index;
		}

		Flatter::Flatter()
		{
		}

		Flatter::Flatter(ImagePtr image)
		{
			createFrom(image);
		}

		Flatter::Flatter(std::string fileName)
		{
			createFrom(fileName);
		}

		Flatter::~Flatter()
		{
			clear();
		}

		void Flatter::createFrom(ImagePtr image)
		{
			//Set image dimensions
			m_width = image->width();
			m_height = image->height();

			//Allocate memory for the segments
			createSegments((unsigned short)image->width());

			//Compile the segment list
			compileSegmentList(image);
		}

		void Flatter::createFrom(std::string fileName)
		{
			//TODO:  Load raw flatter file
		}

		void Flatter::save(std::string fileName)
		{
			//TODO:  Save flatter to file
		}

		ImagePtr Flatter::export()
		{
			//TODO:  Export flat to image
			return ImagePtr();
		}

		inline unsigned short Flatter::segmentCount(unsigned int x)
		{
			return m_segments[SEGMENT_OFFSET(x)];
		}

		inline void Flatter::segmentCount(unsigned int x, unsigned short count)
		{
			m_segments[SEGMENT_OFFSET(x)] = count;
		}

		inline unsigned short Flatter::segmentStart(unsigned int x, unsigned short index)
		{
			return m_segments[START_OFFSET(x,index)];
		}

		inline void Flatter::segmentStart(unsigned int x, unsigned short index, unsigned short start)
		{
			m_segments[START_OFFSET(x,index)] = start;
		}

		inline unsigned short Flatter::segmentEnd(unsigned int x, unsigned short index)
		{
			return m_segments[END_OFFSET(x,index)];
		}

		inline void Flatter::segmentEnd(unsigned int x, unsigned short index, unsigned short end)
		{
			m_segments[END_OFFSET(x,index)] = end;
		}

		inline Color Flatter::segmentColor(unsigned int x, unsigned short index)
		{
			return Color(
				(unsigned char) m_segments[  RED_OFFSET(x,index)],
				(unsigned char) m_segments[GREEN_OFFSET(x,index)],
				(unsigned char) m_segments[ BLUE_OFFSET(x,index)]
			);
		}

		inline void Flatter::segmentColor(unsigned int x, unsigned short index, Color color)
		{
			m_segments[  RED_OFFSET(x,index)] = color.red;
			m_segments[GREEN_OFFSET(x,index)] = color.green;
			m_segments[ BLUE_OFFSET(x,index)] = color.blue;
		}

		inline bool Flatter::segmentColorEquals(unsigned int x, unsigned short index, Color color)
		{
			return !(
				m_segments[  RED_OFFSET(x, index)] != color.red ||
				m_segments[GREEN_OFFSET(x, index)] != color.green ||
				m_segments[ BLUE_OFFSET(x, index)] != color.blue
			);
		}

		void Flatter::createSegments(unsigned short width)
		{
			if(m_segments) delete[] m_segments;

			m_segments = new unsigned short[(MAX_SEGMENTS * 2 + 1) * width];
		}

		void Flatter::compileSegmentList(ImagePtr image)
		{
			compilePartialSegmentList(image, 0, image->width());
		}

		void Flatter::compilePartialSegmentList(ImagePtr image, unsigned int startX, unsigned int endX)
		{
			unsigned int width = image->width();
			unsigned int height = image->height();

			//Create line segments
			#pragma omp parallel for
			for(unsigned int x=startX; x<endX; x++)
			{
				compileSingleLineSegmentList(image, x, height);
			}
		}

		inline void Flatter::compileSingleLineSegmentList(ImagePtr image, unsigned int x, unsigned int height)
		{
			unsigned short count = 0;
			for(unsigned int y=0; y<height; y++)
			{
				bool isPrevPixelWhite = y>0 && (*image)(x, y-1, 0) == 255;
				bool isThisPixelWhite = (*image)(x, y, 0) == 255;
				bool isNextPixelWhite = y<height-1 && (*image)(x, y+1, 0) == 255;

				if(isThisPixelWhite)
				{
					if(!isPrevPixelWhite)
					{
						segmentStart(x, count, y);
						segmentColor(x, count, Color(255, 255, 255));
						count++;
					}
					if(!isNextPixelWhite)
					{
						segmentEnd(x, count, y);
					}
				}
			}
			segmentCount(x, count);
		}

		void Flatter::unfill()
		{
			#pragma omp parallel for
			for(unsigned int x=0; x<m_width; x++)
			{
				for(unsigned int segment; segment<m_segments[SEGMENT_OFFSET(x)]; segment++)
				{
					m_segments[  RED_OFFSET(x,segment)] = 255;
					m_segments[GREEN_OFFSET(x,segment)] = 255;
					m_segments[ BLUE_OFFSET(x,segment)] = 255;
				}
			}
		}

		void Flatter::multiFill(unsigned int minFillSize)
		{
			unfill();

			//Iterate over all of the lines
			for(unsigned int x=0; x<m_width; x++)
			{
				for(unsigned int segment = 0; segment<m_segments[SEGMENT_OFFSET(x)]; segment++)
				{
					if(!segmentColorEquals(x, segment, Color(255, 255, 255))) continue;

					//Initialize the random color
					unsigned char red, green, blue;
					red = 0;
					green = 0;
					blue = 0;

					//Pick a random color that's not black or white
					while(red == 0 && green == 0 && blue == 0 || red == 255 && green == 255 && blue == 255)
					{
						red   = ::rand() % 256;
						green = ::rand() % 256;
						blue  = ::rand() % 256;
					}

					fill(x, segment, Color(red, green, blue), minFillSize);
				}
			}
		}

		void Flatter::fill(unsigned int x, unsigned int segment, Color color, unsigned int minFillSize)
		{
			//Start a queue of segments to fill
			std::queue<Segment> segmentsToFill;
			segmentsToFill.push(Segment(x, segment));

			//Get the color of the first segment
			Color baseColor(
				(unsigned char) m_segments[  RED_OFFSET(x,segment)],
				(unsigned char) m_segments[GREEN_OFFSET(x,segment)],
				(unsigned char) m_segments[ BLUE_OFFSET(x,segment)]
			);

			//Fill the first segment
			m_segments[  RED_OFFSET(x,segment)] = color.red;
			m_segments[GREEN_OFFSET(x,segment)] = color.green;
			m_segments[ BLUE_OFFSET(x,segment)] = color.blue;

			//Count the number of filled pixels
			unsigned int filledPixels = m_segments[END_OFFSET(x,segment)] - m_segments[START_OFFSET(x,segment)] + 1;

			while(segmentsToFill.size() > 0)
			{
				//Pop off the first segment
				Segment curSegment = segmentsToFill.front();
				segmentsToFill.pop();

				//Fill the segment
				m_segments[  RED_OFFSET(curSegment.x,curSegment.index)] = color.red;
				m_segments[GREEN_OFFSET(curSegment.x,curSegment.index)] = color.green;
				m_segments[ BLUE_OFFSET(curSegment.x,curSegment.index)] = color.blue;

				//Update the filled pixel count
				filledPixels += m_segments[END_OFFSET(curSegment.x,curSegment.index)] - m_segments[START_OFFSET(curSegment.x,curSegment.index)] + 1;

				//Queue adjacent segments if they're the base color
				if(curSegment.x > 0)
				{
					unsigned int prevX = curSegment.x-1;
					#pragma omp parallel for
					for(unsigned int index=0; index<m_segments[SEGMENT_OFFSET(prevX)]; index++)
					{
						if(segmentColorEquals(prevX, index, baseColor))
						{
							#pragma omp critical(queueSegment)
							{
								segmentsToFill.push(Segment(prevX, index));
							}
						}
					}
				}
				if(curSegment.x < m_width-1)
				{
					unsigned int nextX = curSegment.x+1;
					#pragma omp parallel for
					for(unsigned int index=0; index<m_segments[SEGMENT_OFFSET(nextX)]; index++)
					{
						if(segmentColorEquals(nextX, index, baseColor))
						{
							#pragma omp critical(queueSegment)
							{
								segmentsToFill.push(Segment(nextX, index));
							}
						}
					}
				}
			}

			//If the fill isn't big enough, just refill it black with no minimum fill size
			if(filledPixels < minFillSize)
			{
				fill(x, segment, Color(0, 0, 0), 0);
			}
		}

		void Flatter::clear()
		{
			if(m_segments) delete[] m_segments;
			m_width = 0;
		}
	}
}