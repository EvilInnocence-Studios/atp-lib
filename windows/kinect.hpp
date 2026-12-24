#ifndef atc_kinect_h
#define atc_kinect_h

#include "kinect\sensor.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace Kinect
		{
			void initialize();
			unsigned int numSensors();
			Sensor* getSensor(unsigned int i);
		}
	}
}

#endif
