#ifndef atc_kinect_sensor_h
#define atc_kinect_sensor_h

#include "windows.h"
#include "NuiApi.h"

#include "skeleton.hpp"

#include <vector>

namespace ATC
{
	namespace Windows
	{
		namespace Kinect
		{
			class Sensor
			{
				public:
					Sensor(unsigned int index);
					~Sensor();

					Skeleton* skeleton(unsigned int index);
					Skeleton* trackedSkeleton(unsigned int index);

				private:
					static DWORD WINAPI _process(LPVOID param);
	
					DWORD WINAPI _process();
					void _processSkeleton();
					void _processDepth();
					void _processColor();

					INuiSensor* m_sensor;

					HANDLE m_depthFrameEvent;
					HANDLE m_videoFrameEvent;
					HANDLE m_skeletonEvent;
					HANDLE m_processStopEvent;

					HANDLE m_processingThread;

					HANDLE m_videoStream;
					HANDLE m_depthStream;

					bool m_skeletonAvailable;

					std::vector<Skeleton*> m_skeletons;
			};
		}
	}
}

#endif
