#include "skeleton.hpp"
#include "atc/alchemy/rigging/bone.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace Kinect
		{
			Skeleton::Skeleton()
			{
				m_positions.resize(POSITION_COUNT);
				m_tracked = false;
			}

			Skeleton::~Skeleton()
			{
			}

			void Skeleton::processFrame(NUI_SKELETON_DATA skeletonData)
			{
				m_tracked = skeletonData.eTrackingState == NUI_SKELETON_TRACKED;
				
				if(!m_tracked) return;

				for(unsigned i=0; i<POSITION_COUNT; i++)
				{
					m_positions[i] = skeletonData.SkeletonPositions[i];
				}
			}

			Vector4 Skeleton::position(Skeleton::PositionIndex index)
			{
				return m_positions[index];
			}

			std::map<std::string, Vector4> Skeleton::getPositions()
			{
				std::map<std::string, Vector4> positions;

				positions["hipCenter"] = position(HIP_CENTER);
				positions["spine"] = position(SPINE);
				positions["shoulderCenter"] = position(SHOULDER_CENTER);
				positions["head"] = position(HEAD);
				positions["lShoulder"] = position(SHOULDER_LEFT);
				positions["lElbow"] = position(ELBOW_LEFT);
				positions["lWrist"] = position(WRIST_LEFT);
				positions["lHand"] = position(HAND_LEFT);
				positions["rShoulder"] = position(SHOULDER_RIGHT);
				positions["rElbow"] = position(ELBOW_RIGHT);
				positions["rWrist"] = position(WRIST_RIGHT);
				positions["rHand"] = position(HAND_RIGHT);
				positions["lHip"] = position(HIP_LEFT);
				positions["lKnee"] = position(KNEE_LEFT);
				positions["lAnkle"] = position(ANKLE_LEFT);
				positions["lFoot"] = position(FOOT_LEFT);
				positions["rHip"] = position(HIP_RIGHT);
				positions["rKnee"] = position(KNEE_RIGHT);
				positions["rAnkle"] = position(ANKLE_RIGHT);
				positions["rFoot"] = position(FOOT_RIGHT);

				return positions;
			}

			std::map<std::string, ATC::Math::Vector> Skeleton::getVectorPositions()
			{
				std::map<std::string, Vector4> positions = getPositions();

				std::map<std::string, ATC::Math::Vector> vPositions;
				FOREACH(positions, positionIter)
				{
					std::string name = positionIter->first;
					Vector4 position = positionIter->second;
					vPositions[name] = ATC::Math::Vector(position.x, position.y, position.z);
				}

				return vPositions;
			}

			bool Skeleton::isTracked()
			{
				return m_tracked;
			}

			ATC::Alchemy::Rigging::Skeleton Skeleton::getAlchemyRig()
			{
				std::map<std::string, ATC::Math::Vector> positions = getVectorPositions();

				//Calculate bone lengths
				float hipCenterZ = positions["hipCenter"].z;
				float spineZ = (positions["spine"] - positions["hipCenter"]).length() + hipCenterZ;
				float shoulderZ = (positions["shoulderCenter"] - positions["spine"]).length() + spineZ;
				float headZ = (positions["head"] - positions["shoulderCenter"]).length() + shoulderZ;
				float legX = (positions["lHip"] - positions["hipCenter"]).length();
				float kneeZ = hipCenterZ - (positions["lKnee"] - positions["lHip"]).length();
				float ankleZ =kneeZ - (positions["lAnkle"] - positions["lKnee"]).length();
				float footY = (positions["lFoot"] - positions["lAnkle"]).length();
				float shoulderX = (positions["lShoulder"] - positions["shoulderCenter"]).length();
				float elbowX = (positions["lElbow"] - positions["lShoulder"]).length() + shoulderX;
				float wristX = (positions["lWrist"] - positions["lElbow"]).length() + elbowX;
				float handX = (positions["lHand"] - positions["lWrist"]).length() + wristX;

				//Setup skeleton
				using namespace ATC::Math;
				ATC::Alchemy::Rigging::Bone* hip = new ATC::Alchemy::Rigging::Bone("hip", CoordinateSystem(Vector(0.0f, 0.0f, hipCenterZ), Vector::Z_AXIS, Vector::Y_AXIS, -1.0f * Vector::X_AXIS));
				hip->addChild("lButtock", Vector(0.0f, 0.0f, hipCenterZ), -1.0*Vector::X_AXIS, -1.0*Vector::Y_AXIS, Vector::Z_AXIS)
						->addChild("lThigh", Vector(-legX, 0.0f, hipCenterZ), -1.0*Vector::Z_AXIS, Vector::Y_AXIS, Vector::X_AXIS)
							->addChild("lShin", Vector(-legX, 0.0f, kneeZ), -1.0*Vector::Z_AXIS, Vector::Y_AXIS, Vector::X_AXIS)
								->addChild("lFoot", Vector(-legX, 0.0f, ankleZ), Vector::Y_AXIS, -1.0*Vector::X_AXIS, Vector::Z_AXIS)
									->parent()
								->parent()
							->parent()
						->parent()
					->addChild("rButtock", Vector(0.0f, 0.0f, hipCenterZ), -1.0*Vector::X_AXIS, -1.0*Vector::Y_AXIS, Vector::Z_AXIS)
						->addChild("rThigh", Vector(legX, 0.0f, hipCenterZ), -1.0*Vector::Z_AXIS, Vector::Y_AXIS, Vector::X_AXIS)
							->addChild("rShin", Vector(legX, 0.0f, kneeZ), -1.0*Vector::Z_AXIS, Vector::Y_AXIS, Vector::X_AXIS)
								->addChild("rFoot", Vector(legX, 0.0f, ankleZ), Vector::Y_AXIS, -1.0*Vector::X_AXIS, Vector::Z_AXIS)
									->parent()
								->parent()
							->parent()
						->parent()
					->addChild("torso", Vector(0.0f, 0.0f, spineZ), Vector::Z_AXIS, Vector::Y_AXIS, -1.0f * Vector::X_AXIS)
						->addChild("head", Vector(0.0f, 0.0f, shoulderZ), Vector::Z_AXIS, Vector::Y_AXIS, -1.0f * Vector::X_AXIS)
							->parent()
						->addChild("lCollar", Vector(0.0f, 0.0f, shoulderZ), -1.0*Vector::X_AXIS, -1.0*Vector::Y_AXIS, Vector::Z_AXIS)
							->addChild("lShldr", Vector(-shoulderX, 0.0f, shoulderZ), -1.0*Vector::X_AXIS, -1.0*Vector::Y_AXIS, Vector::Z_AXIS)
								->addChild("lForeArm", Vector(-elbowX, 0.0f, shoulderZ), -1.0*Vector::X_AXIS, -1.0*Vector::Y_AXIS, Vector::Z_AXIS)
									->addChild("lHand", Vector(-wristX, 0.0f, shoulderZ), -1.0*Vector::X_AXIS, -1.0*Vector::Y_AXIS, Vector::Z_AXIS)
										->parent()
									->parent()
								->parent()
							->parent()
						->addChild("rCollar", Vector(0.0f, 0.0f, shoulderZ), Vector::X_AXIS, Vector::Y_AXIS, Vector::Z_AXIS)
							->addChild("rShldr", Vector(shoulderX, 0.0f, shoulderZ), Vector::X_AXIS, Vector::Y_AXIS, Vector::Z_AXIS)
								->addChild("rForeArm", Vector(elbowX, 0.0f, shoulderZ), Vector::X_AXIS, Vector::Y_AXIS, Vector::Z_AXIS)
									->addChild("rHand", Vector(wristX, 0.0f, shoulderZ), Vector::X_AXIS, Vector::Y_AXIS, Vector::Z_AXIS);
				ATC::Alchemy::Rigging::Skeleton rig;
				rig.setBaseBone(hip);

				return rig;
			}
		}
	}
}
