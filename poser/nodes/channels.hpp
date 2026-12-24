#ifndef POSER_CHANNELS_NODE_H
#define POSER_CHANNELS_NODE_H

#include "../node.hpp"
#include "targetgeom.hpp"
#include "groups.hpp"
#include "joint.hpp"

#include <map>
#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class ChannelsNode : public Node
			{
				public:
					typedef std::map<std::string,TargetGeomNode*> MorphList;
					typedef std::map<std::string,JointNode*> JointList;

					ChannelsNode() : Node(), m_groupsNode(NULL){};
					ChannelsNode(Node* parent, std::string name = "") : Node(parent,name), m_groupsNode(NULL), m_targetGeomInsertIndex(0){};

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

					GroupsNode* groups();
					JointNode* joint(std::string fullName);
					Node* targetGeomInsertNode();

					MorphList morphs();
					TargetGeomNode* morph(std::string name);
					std::set<std::string> morphNames();

					void removeFalloffs(std::string otherActor);

					void addDial(std::string dialName, std::string group = "");
					void addFBMInjection(std::string morphName);

					void createDefaultChannels();
					JointNode* addOriginNode(std::string axis, float origin);
					JointNode* addDefaultJoint(std::string fullName, std::string internalName, float initValue = 0.0f, float min = -10000.0f, float max = 10000.0f, float trackingScale = 0.04f, Node* beforeNode = NULL);
					JointNode* addJointNode(std::string axis, std::string originStr, std::string otherActor, Node* beforeNode = NULL);
					void createChannelsFor(std::string otherBoneName);

					void deleteMorph(std::string morphName);
					void deleteMorphs();	
					void postDeleteNode(Node* deletedNode);

				private:
					MorphList m_morphs;
					JointList m_joints;
					GroupsNode* m_groupsNode;
					unsigned int m_targetGeomInsertIndex;
			};
		}
	}
}

#endif
