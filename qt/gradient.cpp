#include "gradient.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Qt
	{
		void Gradient::addcolor(float location, QColor color)
		{
			m_colors[location] = color;
		}

		QColor Gradient::get(float value)
		{
			float min, max;
			QColor minColor, maxColor;

			std::map<float, QColor>::iterator iter = m_colors.begin();
			while(iter->first < value && iter != m_colors.end())
			{
				std::map<float, QColor>::iterator cur = iter;
				iter++;
				std::map<float, QColor>::iterator next = iter;
				min = cur->first;
				minColor = cur->second;
				max = (next == m_colors.end()) ? cur->first : next->first;
				maxColor = (next == m_colors.end()) ? cur->second : iter->second;
			}

			return interpolate(min, minColor, max, maxColor, value);
		}

		QColor Gradient::interpolate(float min, QColor c1, float max, QColor c2, float value)
		{
			if(max - min == 0.0f) return c1;

			float first = (max - value) / (max - min);
			float second = 1.0f - first;

			return QColor(c1.red()*first + c2.red()*second, c1.green()*first + c2.green()*second, c1.blue()*first + c2.blue()*second);
		}
	}
}