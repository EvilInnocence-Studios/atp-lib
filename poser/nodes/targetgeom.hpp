#ifndef POSER_TARGET_GEOM_NODE_H
#define POSER_TARGET_GEOM_NODE_H

#include "../node.hpp"
#include "joint.hpp"

#include <map>

namespace ATC
{
	namespace Poser
	{
		typedef std::map<unsigned int, ATC::Math::Vector> DeltaList;

		struct MorphData
		{
			std::string bone;
			DeltaList deltas;
		};

		namespace Nodes
		{
			class TargetGeomNode : public JointNode
			{
				public:
					TargetGeomNode() : JointNode(){m_deltas = NULL;};
					TargetGeomNode(Node* parent, std::string name = "") : JointNode(parent,name){m_deltas = NULL;};

					void postAddNode(Node* newNode);

					Node* deltas();
					bool hasDeltas();

					MorphData morphData();

				private:
					Node* m_deltas;
			};
		}
	}
}

#endif
