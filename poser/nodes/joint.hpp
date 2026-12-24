#ifndef POSER_JOINT_NODE_H
#define POSER_JOINT_NODE_H

#include "../node.hpp"
#include "vector.hpp"
#include "atc/math.hpp"

#include <map>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			class JointNode : public Node
			{
				public:
					JointNode() : Node(){};
					JointNode(Node* parent, std::string name = "") : Node(parent,name){};

					ATC::Math::Vector center();
					void center(ATC::Math::Vector loc);

					JointNode* createDefaultParams();

					JointNode* hidden(bool h);
					bool hidden();

					JointNode* jointName(std::string newName);
					std::string jointName();

					JointNode* initValue(float value);
					float initValue();

					JointNode* staticValue(float value);
					float staticValue();

					JointNode* key(int frame, float value);
					float key(int frame);

					JointNode* min(float value);
					float min();

					JointNode* max(float value);
					float max();

					JointNode* trackingScale(float value);
					float trackingScale();

					JointNode* addJointNodeParams(std::string axis, std::string originStr, std::string otherActor, bool flipped = false);

					void addOtherActor(std::string boneName);

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

					void removeFalloffs(std::string otherActor);

					void addERC(std::string actor, std::string param, float amount, std::string figure = std::string("Figure"));
					void addDependency(std::string actor, std::string param, std::map<float, float> values, std::string figure = std::string("Figure"));
					std::string createWeightMap(std::string id = "", bool atCalcWeights = false);

				private:
					VectorNode* m_centerNode;
			};
		}
	}
}

#endif
