#ifndef atc_kinect_skeleton_h
#define atc_kinect_skeleton_h

#include "windows.h"
#include "NuiApi.h"

#include "atc/alchemy/rigging/skeleton.hpp"
#include "atc/math/vector.hpp"

#include <vector>
#include <map>
#include <string>

namespace ATC
{
	namespace Windows
	{
		namespace Kinect
		{
			class Skeleton
			{
				public:
					typedef enum PositionIndex
					{
						HIP_CENTER		= NUI_SKELETON_POSITION_HIP_CENTER,
						SPINE			= NUI_SKELETON_POSITION_SPINE,
						SHOULDER_CENTER	= NUI_SKELETON_POSITION_SHOULDER_CENTER,
 						HEAD			= NUI_SKELETON_POSITION_HEAD,
						SHOULDER_LEFT	= NUI_SKELETON_POSITION_SHOULDER_LEFT,
						ELBOW_LEFT		= NUI_SKELETON_POSITION_ELBOW_LEFT,
						WRIST_LEFT		= NUI_SKELETON_POSITION_WRIST_LEFT,
						HAND_LEFT		= NUI_SKELETON_POSITION_HAND_LEFT,
						SHOULDER_RIGHT	= NUI_SKELETON_POSITION_SHOULDER_RIGHT,
						ELBOW_RIGHT		= NUI_SKELETON_POSITION_ELBOW_RIGHT,
						WRIST_RIGHT		= NUI_SKELETON_POSITION_WRIST_RIGHT,
						HAND_RIGHT		= NUI_SKELETON_POSITION_HAND_RIGHT,
						HIP_LEFT		= NUI_SKELETON_POSITION_HIP_LEFT,
						KNEE_LEFT		= NUI_SKELETON_POSITION_KNEE_LEFT,
						ANKLE_LEFT		= NUI_SKELETON_POSITION_ANKLE_LEFT,
						FOOT_LEFT		= NUI_SKELETON_POSITION_FOOT_LEFT,
						HIP_RIGHT		= NUI_SKELETON_POSITION_HIP_RIGHT,
						KNEE_RIGHT		= NUI_SKELETON_POSITION_KNEE_RIGHT,
						ANKLE_RIGHT		= NUI_SKELETON_POSITION_ANKLE_RIGHT,
						FOOT_RIGHT		= NUI_SKELETON_POSITION_FOOT_RIGHT,
						POSITION_COUNT	= NUI_SKELETON_POSITION_COUNT
					};

					Skeleton();
					~Skeleton();

					void processFrame(NUI_SKELETON_DATA skeletonData);
					Vector4 position(PositionIndex index);

					std::map<std::string, Vector4> getPositions();
					std::map<std::string, ATC::Math::Vector> getVectorPositions();

					bool isTracked();

					ATC::Alchemy::Rigging::Skeleton getAlchemyRig();

				private:
					std::vector<Vector4> m_positions;
					bool m_tracked;
			};
		}
	}
}

#endif
