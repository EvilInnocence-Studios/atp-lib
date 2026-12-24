#include "channels.hpp"
#include "actor.hpp"
#include "root.hpp"
#include "atc/string.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			GroupsNode* ChannelsNode::groups()
			{
				if(m_groupsNode == NULL) addSubNode("groups");

				return m_groupsNode;
			}

			JointNode* ChannelsNode::joint(std::string fullName)
			{
				if(m_joints.find(fullName) == m_joints.end()) return NULL;

				return m_joints.find(fullName)->second;
			}

			Node* ChannelsNode::targetGeomInsertNode()
			{
				return subNode(m_targetGeomInsertIndex);
			}

			ChannelsNode::MorphList ChannelsNode::morphs()
			{
				return m_morphs;
			}

			TargetGeomNode* ChannelsNode::morph(std::string name)
			{
				return m_morphs[name];
			}

			std::set<std::string> ChannelsNode::morphNames()
			{
				std::set<std::string> names;

				std::map<std::string, TargetGeomNode*>::iterator iter;
				for(iter = m_morphs.begin(); iter != m_morphs.end();iter++)
				{
					names.insert(iter->first);
				}

				return names;
			}

			void ChannelsNode::removeFalloffs(std::string otherActor)
			{
				FOREACH(m_joints,joint)
				{
					joint->second->removeFalloffs(otherActor);
				}
			}

			void ChannelsNode::addDial(std::string dialName, std::string groupName)
			{
				//Add dial
				groups()->group(groupName,true)->addSubNode("parmNode " + dialName);

				//Add valueParm node
				this->addSubNode("valueParm " + dialName)
						->addSubNode("name " + dialName)->parent()
						->addSubNode("initValue 0")->parent()
						->addSubNode("hidden 0")->parent()
						->addSubNode("forceLimits 0")->parent()
						->addSubNode("min -10000")->parent()
						->addSubNode("max 10000")->parent()
						->addSubNode("trackingScale 0.004")->parent()
						->addSubNode("keys")
							->addSubNode("static  0")->parent()
							->addSubNode("k  0  0")->parent()
							->parent()
						->addSubNode("interpStyleLocked 0");
			}

			//TODO: this should be removed if the injection utility doesn't work outs
			void ChannelsNode::addFBMInjection(std::string morphName)
			{
				JointNode* newNode = dynamic_cast<JointNode*>(this->addSubNode("targetGeom " + morphName));
				newNode->addERC("BODY",morphName,1.0);
			}

			//TODO:  Combine with duplicate code in createChannelsFor()
			void ChannelsNode::createDefaultChannels()
			{
				//Get actor origin and endPoint
				ActorNode* actor = dynamic_cast<ActorNode*>(parent());
				ATC::Math::Vector origin = actor->origin();
				ATC::Math::Vector endPoint = actor->endPoint();
				ATC::Math::Vector dir = endPoint - origin;

				//Determine which axis the bone lies closest to
				std::string axis1Lower, axis2Lower, axis3Lower;
				std::string axis1Upper, axis2Upper, axis3Upper;
				bool dirPos;
				if(fabs(dir.x) >= fabs(dir.y) && fabs(dir.x) >= fabs(dir.z)){axis1Lower = "x"; axis2Lower = "y"; axis3Lower = "z"; dirPos = dir.x >= 0.0f;}
				if(fabs(dir.y) >= fabs(dir.x) && fabs(dir.y) >= fabs(dir.z)){axis1Lower = "y"; axis2Lower = "z"; axis3Lower = "x"; dirPos = dir.y >= 0.0f;}
				if(fabs(dir.z) >= fabs(dir.x) && fabs(dir.z) >= fabs(dir.y)){axis1Lower = "z"; axis2Lower = "y"; axis3Lower = "x"; dirPos = dir.z >= 0.0f;}
				axis1Upper = ATC::String::toUpper(axis1Lower);
				axis2Upper = ATC::String::toUpper(axis2Lower);
				axis3Upper = ATC::String::toUpper(axis3Lower);

				//Create groups node
				addSubNode("groups")
					->addSubNode("groupNode Transform")
						->addSubNode("parmNode " + axis1Lower + "Rotate")->parent()
						->addSubNode("parmNode " + axis2Lower + "Rotate")->parent()
						->addSubNode("parmNode " + axis3Lower + "Rotate")->parent()
						->addSubNode("parmNode Scale")->parent()
						->addSubNode("parmNode xScale")->parent()
						->addSubNode("parmNode yScale")->parent()
						->addSubNode("parmNode zScale")->parent()
						->addSubNode("parmNode xTran")->parent()
						->addSubNode("parmNode yTran")->parent()
						->addSubNode("parmNode zTran")->parent()
						->parent()
					->addSubNode("groupNode Other")
						->addSubNode("parmNode Origin" + axis1Upper)->parent()
						->addSubNode("parmNode Origin" + axis2Upper)->parent()
						->addSubNode("parmNode Origin" + axis3Upper);

				//Add origin nodes
				addOriginNode("x", origin.x);
				addOriginNode("y", origin.y);
				addOriginNode("z", origin.z);

				//Add rotate nodes
				addDefaultJoint("rotate" + axis1Upper + " " + axis1Lower + "Rotate", axis1Lower + "rot");
				addDefaultJoint("rotate" + axis2Upper + " " + axis2Lower + "Rotate", axis2Lower + "rot");
				addDefaultJoint("rotate" + axis3Upper + " " + axis3Lower + "Rotate", axis3Lower + "rot");

				//Add scale nodes
				addDefaultJoint("scale Scale", "scale", 1, 0.001f, 100000.0f);
				addDefaultJoint("scaleX xScale", "xscale", 1, 0.001f, 100000.0f);
				addDefaultJoint("scaleY yScale", "yscale", 1, 0.001f, 100000.0f);
				addDefaultJoint("scaleZ zScale", "zscale", 1, 0.001f, 100000.0f);

				//Add translate nodes
				addDefaultJoint("translateX xTran", "xtran", 0.0f, -10000.0f, 10000.0f, 0.001f)
					->addSubNode("trackingScaleMult 1.000000");
				addDefaultJoint("translateY yTran", "ytran", 0.0f, -10000.0f, 10000.0f, 0.001f)
					->addSubNode("trackingScaleMult 1.000000");
				addDefaultJoint("translateZ zTran", "ztran", 0.0f, -10000.0f, 10000.0f, 0.001f)
					->addSubNode("trackingScaleMult 1.000000");

				//Add offset nodes
				addOriginNode("x", origin.x)
					->name("xOffsetB xOffB")
					->find("name")->name("name xOffB");
				addOriginNode("y", origin.y)
					->name("yOffsetB yOffB")
					->find("name")->name("name yOffB");
				addOriginNode("z", origin.z)
					->name("zOffsetB zOffB")
					->find("name")->name("name zOffB");

				//Add smoothscale node
				std::string parentName = root()->figureNode()->getParentBone(actor->actorName());
				std::string parentNameFull = parentName + ":" + ATC::String::toString<>(root()->fileNumber());
				addDefaultJoint("smoothScale" + axis1Upper + " " + parentName + "_smoo" + axis1Upper, parentName + "_smoo" + axis1Upper)
					->addSubNode(dirPos ? "smoothZones 0 0.1 99 100" : "smoothZones -100 -99 -0.1 0")->parent()
					->addSubNode("otherActor " + parentNameFull)->parent()
					->addSubNode("calcWeights");

				//Add joint nodes
				std::string originStr = ATC::String::toString<>(origin.x)
					+ " " + ATC::String::toString<>(origin.y)
					+ " " + ATC::String::toString<>(origin.z);

				addJointNode(axis3Lower, originStr, parentName);
				addJointNode(axis2Lower, originStr, parentName);

				//Add twist node
				float start, end;
				switch(axis1Lower[0])
				{
					case 'x': start = origin.x; end = endPoint.x; break;
					case 'y': start = origin.y; end = endPoint.y; break;
					case 'z': start = origin.z; end = endPoint.z; break;
				}
				addDefaultJoint("twist" + axis1Upper + " twist" + axis1Lower, "twist" + axis1Lower)
					->addSubNode("algorithm 0")->parent()
					->addSubNode("otherActor " + parentNameFull)->parent()
					->addSubNode("matrixActor NULL")->parent()
					->addSubNode("center " + originStr)->parent()
					->addSubNode("algorithm 0")->parent()
					->addSubNode("startPt " + ATC::String::toString<>(start))->parent()
					->addSubNode("endPt " + ATC::String::toString<>(end))->parent()
					->addSubNode("calcWeights");
			}

			JointNode* ChannelsNode::addOriginNode(std::string axis, float origin)
			{
				std::string axisSmall = ATC::String::toLower(axis);
				std::string axisLarge = ATC::String::toUpper(axis);
				std::string value = ATC::String::toString<>(origin);

				JointNode* newNode = dynamic_cast<JointNode*>(addSubNode(axisSmall + "OffsetA Origin" + axisLarge));
				newNode->createDefaultParams()
					->jointName("Origin" + axisLarge)
					->initValue(origin)
					->hidden(true)
					->addSubNode("staticValue " + value)->parent();

				return newNode;
			}

			JointNode* ChannelsNode::addDefaultJoint(std::string fullName, std::string internalName, float initValue, float min, float max, float trackingScale, Node* beforeNode)
			{
				std::string value = ATC::String::toString<>(initValue);

				JointNode* newNode = dynamic_cast<JointNode*>(addSubNode(fullName, beforeNode));
				newNode->createDefaultParams()
					->jointName(internalName)
					->initValue(initValue)
					->min(min)
					->max(max)
					->trackingScale(trackingScale)
					->find("keys")->find("k")->name("k  0 " + value);

				return newNode;
			}

			JointNode* ChannelsNode::addJointNode(std::string axis, std::string originStr, std::string otherActor, Node* beforeNode)
			{
				std::string axisLower = ATC::String::toLower(axis);
				std::string axisUpper = ATC::String::toUpper(axis);

				JointNode* newNode = dynamic_cast<JointNode*>(addSubNode("joint" + axisUpper + " joint" + axisLower, beforeNode));
				newNode->addJointNodeParams(axis, originStr, otherActor);
				return newNode;
			}

			//TODO:  Combine with duplicate code in createDefaultChannels()
			void ChannelsNode::createChannelsFor(std::string otherBoneName)
			{
				std::string otherBoneNameFull = otherBoneName + ":" + ATC::String::toString<>(root()->fileNumber());
				ActorNode* otherActor = root()->actor(otherBoneName);
				ATC::Math::Vector originOther = otherActor->origin();
				std::string originOtherStr = ATC::String::toString<>(originOther.x)
					+ " " + ATC::String::toString<>(originOther.y)
					+ " " + ATC::String::toString<>(originOther.z);
				ATC::Math::Vector endPointOther = otherActor->endPoint();
				ATC::Math::Vector dirOther = endPointOther - originOther;

				//Determine which axis the bone lies closest to
				std::string axis1Lower, axis2Lower, axis3Lower;
				std::string axis1Upper, axis2Upper, axis3Upper;
				bool dirOtherPos;
				if(fabs(dirOther.x) >= fabs(dirOther.y) && fabs(dirOther.x) >= fabs(dirOther.z)){axis1Lower = "x"; axis2Lower = "y"; axis3Lower = "z"; dirOtherPos = dirOther.x >= 0.0f;}
				if(fabs(dirOther.y) >= fabs(dirOther.x) && fabs(dirOther.y) >= fabs(dirOther.z)){axis1Lower = "y"; axis2Lower = "z"; axis3Lower = "x"; dirOtherPos = dirOther.y >= 0.0f;}
				if(fabs(dirOther.z) >= fabs(dirOther.x) && fabs(dirOther.z) >= fabs(dirOther.y)){axis1Lower = "z"; axis2Lower = "y"; axis3Lower = "x"; dirOtherPos = dirOther.z >= 0.0f;}
				axis1Upper = ATC::String::toUpper(axis1Lower);
				axis2Upper = ATC::String::toUpper(axis2Lower);
				axis3Upper = ATC::String::toUpper(axis3Lower);

				//Get the joint insertion nodes
				ATC::Poser::Node* jointInsertionNode = find("xOffsetA");
				ATC::Poser::Node* smScaleInsertionNode = find("joint" + axis3Upper + " joint" + axis3Lower);

				//Add smoothscale node
				std::string smScaleName = "smoothScale" + axis1Upper + " " + otherBoneName + "_smoo" + axis1Upper;
				addDefaultJoint(smScaleName, otherBoneName + "_smoo" + axis1Upper, 0.0f, -10000.0f, 10000.0f, 0.004f, smScaleInsertionNode)
					->addSubNode(dirOtherPos ? "smoothZones 0 0.1 99 100" : "smoothZones -100 -99 -0.1 0.0")->parent()
					->addSubNode("otherActor " + otherBoneNameFull)->parent()
					->addSubNode("flipped")->parent()
					->addSubNode("calcWeights");

				//Add twist node
				float start, end;
				switch(axis1Lower[0])
				{
					case 'x': start = originOther.x; end = endPointOther.x; break;
					case 'y': start = originOther.y; end = endPointOther.y; break;
					case 'z': start = originOther.z; end = endPointOther.z; break;
				}
				addDefaultJoint("twist" + axis1Upper + " " + otherBoneName + "_twist" + axis1Lower, otherBoneName + "_twist" + axis1Lower, 0.0f, -10000.0f,10000.0f,0.004f, jointInsertionNode)
					->addSubNode("algorithm 0")->parent()
					->addSubNode("otherActor " + otherBoneNameFull)->parent()
					->addSubNode("matrixActor NULL")->parent()
					->addSubNode("center " + originOtherStr)->parent()
					->addSubNode("algorithm 0")->parent()
					->addSubNode("startPt " + ATC::String::toString<>(start))->parent()
					->addSubNode("endPt " + ATC::String::toString<>(end))->parent()
					->addSubNode("flipped")->parent()
					->addSubNode("primaryParm twist" + axis1Lower)->parent()
					->addSubNode("calcWeights");

				//Add joint nodes
				JointNode* newJoint;
				newJoint = dynamic_cast<JointNode*>(addSubNode("joint" + axis3Upper + " " + otherBoneName + "_joint" + axis3Lower, jointInsertionNode));
				newJoint->addJointNodeParams(axis3Lower,originOtherStr, otherBoneName, true)
					->find("name")->name("name " + otherBoneName + "_joint" + axis3Lower);

				newJoint = dynamic_cast<JointNode*>(addSubNode("joint" + axis2Upper + " " + otherBoneName + "_joint" + axis2Lower, jointInsertionNode));
				newJoint->addJointNodeParams(axis2Lower, originOtherStr, otherBoneName, true)
					->name("joint" + axis2Upper + " " + otherBoneName + "_joint" + axis2Lower)
					->find("name")->name("name " + otherBoneName + "_joint" + axis2Lower);

			}

			void ChannelsNode::deleteMorph(std::string morphName)
			{
				if(m_morphs.find(morphName) != m_morphs.end())
				{
					deleteSubNode(dynamic_cast<Node*>(m_morphs[morphName]));
				}

				ATC::Poser::Node* dialNode = find("parmNode " + morphName,true);
				if(dialNode != NULL) dialNode->parent()->deleteSubNode(dialNode);

				ATC::Poser::Node* valueNode = find("valueParm " + morphName);
				if(valueNode != NULL) deleteSubNode(valueNode);
			}

			void ChannelsNode::deleteMorphs()
			{
				std::set<std::string> morphNames = this->morphNames();

				FOREACH(morphNames,name)
				{
					deleteMorph(*name);
				}
			}

			Node* ChannelsNode::createNode(std::string name)
			{
				Node* newNode;

				//channels
				if(name.find("targetGeom ") != std::string::npos)
				{
					newNode = dynamic_cast<Node*>(new TargetGeomNode(this,name));
				}
				else if(name == "groups")
				{
					newNode = dynamic_cast<Node*>(new GroupsNode(this,name));
					newNode->hasSubNodes(true);
				}
				else
				{
					newNode = dynamic_cast<Node*>(new JointNode(this,name));
				}

				return newNode;
			}

			void ChannelsNode::postAddNode(Node* newNode)
			{
				std::string name = newNode->name();

				//channels
				if(name.find("targetGeom ") != std::string::npos)
				{
					using namespace ATC::String;
					std::string morphName = str_replace(trim(name),"targetGeom ","");
					m_morphs[morphName] = dynamic_cast<TargetGeomNode*>(newNode);
				}
				else if(name == "groups")
				{
					m_groupsNode = dynamic_cast<GroupsNode*>(newNode);
					m_targetGeomInsertIndex = subNodeCount();
				}
				else
				{
					m_joints[newNode->name()] = dynamic_cast<JointNode*>(newNode);
				}
			}

			void ChannelsNode::postDeleteNode(Node* deletedNode)
			{
				//Remove reference to node from morph list
				FOREACH(m_morphs,morph)
				{
					if(morph->second == deletedNode)
					{
						m_morphs.erase(morph);
						return;
					}
				}

				//Remove reference to node from morph list
				FOREACH(m_joints,joint)
				{
					if(joint->second == deletedNode)
					{
						m_joints.erase(joint);
						return;
					}
				}
			}
		}
	}
}
