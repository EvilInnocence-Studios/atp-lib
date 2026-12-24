#ifndef QT_SIGNAL_LOGGER_H
#define QT_SIGNAL_LOGGER_H

#include <QtGui/QColor>
#include <map>
namespace ATC
{
	namespace Qt
	{
		class Gradient
		{
			public:
				void addcolor(float location, QColor color);

				QColor get(float value);

			private:
				QColor interpolate(float min, QColor minColor, float max, QColor maxcolor, float value);

				std::map<float, QColor> m_colors;
		};
	}
}

#endif
