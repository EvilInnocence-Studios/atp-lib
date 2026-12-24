#include "sensor.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace Kinect
		{
			Sensor::Sensor(unsigned int i)
			{
				HRESULT hr;

				//Create sensor
				NuiCreateSensorByIndex(i, &m_sensor);

				//Initialize sensor
				hr = m_sensor->NuiInitialize(NUI_INITIALIZE_FLAG_USES_DEPTH_AND_PLAYER_INDEX | NUI_INITIALIZE_FLAG_USES_SKELETON |  NUI_INITIALIZE_FLAG_USES_COLOR);
				m_skeletonAvailable = true;
				if (E_NUI_SKELETAL_ENGINE_BUSY == hr)
				{
					hr = m_sensor->NuiInitialize(NUI_INITIALIZE_FLAG_USES_DEPTH |  NUI_INITIALIZE_FLAG_USES_COLOR);
					m_skeletonAvailable = false;
				}

				//Create events
				m_depthFrameEvent = CreateEvent(NULL, true, false, NULL);
				m_videoFrameEvent = CreateEvent(NULL, true, false, NULL);
				m_skeletonEvent = CreateEvent(NULL, true, false, NULL);

				//Enable skeleton tracking
				 if (HasSkeletalEngine(m_sensor))
				{
					hr = m_sensor->NuiSkeletonTrackingEnable(m_skeletonEvent, 0);
					if(FAILED(hr))
					{
						return;
					}
				}

				//Create image streams
				hr = m_sensor->NuiImageStreamOpen(NUI_IMAGE_TYPE_COLOR, NUI_IMAGE_RESOLUTION_640x480,	0, 2, m_videoFrameEvent, &m_videoStream);
				NUI_IMAGE_TYPE type = HasSkeletalEngine(m_sensor) ? NUI_IMAGE_TYPE_DEPTH_AND_PLAYER_INDEX : NUI_IMAGE_TYPE_DEPTH;
				hr = m_sensor->NuiImageStreamOpen(type, NUI_IMAGE_RESOLUTION_320x240, 0, 2, m_depthFrameEvent, &m_depthStream);

				//Setup processing
				m_processStopEvent = CreateEvent(NULL, false, false, NULL);
				m_processingThread = CreateThread(NULL, 0, _process, this, 0, NULL);

				//Create skeletons
				m_skeletons.resize(NUI_SKELETON_COUNT);
				for(unsigned int i=0; i<NUI_SKELETON_COUNT; i++)
				{
					m_skeletons[i] = new Skeleton();
				}
			}

			Sensor::~Sensor()
			{
			}

			Skeleton* Sensor::skeleton(unsigned int index)
			{
				return (index < NUI_SKELETON_COUNT) ? m_skeletons[index] : NULL;
			}

			Skeleton* Sensor::trackedSkeleton(unsigned int index)
			{
				int tracked = -1;

				for(unsigned int curIndex = 0; curIndex < NUI_SKELETON_COUNT; curIndex++)
				{
					if(skeleton(curIndex)->isTracked()) tracked++;

					if(tracked >= (int)index) return skeleton(curIndex);
				}

				return NULL;
			}

			DWORD WINAPI Sensor::_process(LPVOID param)
			{
				Sensor* curObj = (Sensor*)param;
				return curObj->_process();
			}

			DWORD WINAPI Sensor::_process()
			{
				const int numEvents = 4;
				HANDLE events[numEvents] = {m_processStopEvent, m_depthFrameEvent, m_videoFrameEvent, m_skeletonEvent};

				bool done = false;
				while(!done)
				{
					int eventId = WaitForMultipleObjects(numEvents, events, false, 100);

					switch(eventId)
					{
						case WAIT_TIMEOUT:
							break;
						case WAIT_OBJECT_0:
							done = true;
							break;
						case WAIT_OBJECT_0 + 1:
							_processDepth();
							break;
						case WAIT_OBJECT_0 + 2:
							_processColor();
							break;
						case WAIT_OBJECT_0 + 3:
							_processSkeleton();
							break;
					}
				}

				return 0;
			}

			void Sensor::_processSkeleton()
			{
				NUI_SKELETON_FRAME frame = {0};
				if(!SUCCEEDED(m_sensor->NuiSkeletonGetNextFrame(0, &frame))) return;

				for(unsigned int i=0; i<NUI_SKELETON_COUNT; i++)
				{
					m_skeletons[i]->processFrame(frame.SkeletonData[i - 1]);
				}
			}

			void Sensor::_processDepth()
			{
				NUI_IMAGE_FRAME imageFrame;
				
				HRESULT hr = m_sensor->NuiImageStreamGetNextFrame(m_depthStream, 0, &imageFrame);

				//To do:  process depth information

				m_sensor->NuiImageStreamReleaseFrame(m_depthStream, &imageFrame);
			}

			void Sensor::_processColor()
			{
				NUI_IMAGE_FRAME imageFrame;
				HRESULT hr = m_sensor->NuiImageStreamGetNextFrame( m_videoStream, 0, &imageFrame );

				//Todo:  process video frame

				m_sensor->NuiImageStreamReleaseFrame(m_videoStream, &imageFrame);
			}
		}
	}
}
