#include "kinect.hpp"

#include <vector>

namespace ATC
{
	namespace Windows
	{
		namespace Kinect
		{
			std::vector<Sensor*> s_sensors;

			void initialize()
			{
				unsigned int count = numSensors();
				s_sensors.resize(count, NULL);
				for(unsigned int i=0; i<count; i++)
				{
					s_sensors[i] = new Sensor(i);
				}
			}

			unsigned int numSensors()
			{
				int count;
				NuiGetSensorCount(&count);
				return count;
			}

			Sensor* getSensor(unsigned int i)
			{
				return i < s_sensors.size()
					? s_sensors[i]
					: NULL;
			}
		}
	}
}
