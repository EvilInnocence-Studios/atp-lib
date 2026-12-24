#ifndef FLATTER_H
#define FLATTER_H

#include "cimg\CImg.h"

#include <string>
#include <memory>

typedef cimg_library::CImg<unsigned char> Image;
typedef std::shared_ptr<Image> ImagePtr;

#define MAX_SEGMENTS          500
#define SEGMENT_OFFSET(x)     ((MAX_SEGMENTS *2 + 1) * x)
#define SEGMENT_SIZE          5
#define START_OFFSET(x,index) (SEGMENT_OFFSET(x) + index * SEGMENT_SIZE + 1)
#define END_OFFSET(x,index)   (SEGMENT_OFFSET(x) + index * SEGMENT_SIZE + 2)
#define RED_OFFSET(x,index)   (SEGMENT_OFFSET(x) + index * SEGMENT_SIZE + 3)
#define GREEN_OFFSET(x,index) (SEGMENT_OFFSET(x) + index * SEGMENT_SIZE + 4)
#define BLUE_OFFSET(x,index)  (SEGMENT_OFFSET(x) + index * SEGMENT_SIZE + 5)

namespace ATC
{
	namespace Graphics
	{
		class Color
		{
			public:
				Color();
				Color(unsigned char red, unsigned char green, unsigned char blue);
				unsigned char red, green, blue;
		};

		class Flatter
		{
			public:
				class Segment
				{
					public:
						Segment();
						Segment(unsigned int x, unsigned int index);

						unsigned int x, index;
				};

				Flatter();
				Flatter(ImagePtr image);
				Flatter(std::string fileName);
				~Flatter();

				void createFrom(ImagePtr image);
				void createFrom(std::string fileName);

				void save(std::string fileName);

				ImagePtr export();

			private:
				inline unsigned short segmentCount(unsigned int x);
				inline void segmentCount(unsigned int x, unsigned short count);

				inline unsigned short segmentStart(unsigned int x, unsigned short index);
				inline void segmentStart(unsigned int x, unsigned short index, unsigned short start);

				inline unsigned short segmentEnd(unsigned int x, unsigned short index);
				inline void segmentEnd(unsigned int x, unsigned short index, unsigned short end);

				inline Color segmentColor(unsigned int x, unsigned short index);
				inline void segmentColor(unsigned int x, unsigned short index, Color color);
				inline bool segmentColorEquals(unsigned int x, unsigned short index, Color color);

				void createSegments(unsigned short width);
				void compileSegmentList(ImagePtr image);
				void compilePartialSegmentList(ImagePtr image, unsigned int startX, unsigned int endX);
				inline void compileSingleLineSegmentList(ImagePtr image, unsigned int x, unsigned int height);

				void unfill();
				void multiFill(unsigned int minFillSize = 25);
				void fill(unsigned int x, unsigned int segment, Color color, unsigned int minFillSize = 25);

				void clear();

				unsigned short* m_segments;
				unsigned int m_width, m_height;

		};
	}
}

#endif
