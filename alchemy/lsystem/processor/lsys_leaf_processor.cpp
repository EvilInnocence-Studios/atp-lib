#include "leaf.hpp"
#include "../node.hpp"
#include "../environment.hpp"

#include "atc/math.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Processors
			{
				Leaf::Leaf(Environment* env) : Processor(env)
				{
				}

				NodeList Leaf::process()
				{
					//Start a list for created nodes
					NodeList nodes;

					//Get the root node
					AbstractNodePtr rootNode = baseNode()->require("rootNode", baseNode());

					//Get the base parameters
					std::string nodeTemplate = require("nodeTemplate", "leaf");
					std::string geomTemplate = require("geomTemplate", "leafAtom");
					float baseRadius = rootNode->require("baseRadius", 1.0f);
					int minLength = rootNode->require("minLength", 0);
					int maxLength = rootNode->require("maxLength", 0);
					bool normalizeTextures = rootNode->require("normalizeTextures", false);
					if(!rootNode->hasProperty("length") || (int)(*rootNode)["length"] == 0)
					{
						(*rootNode)["length"] = ATC::Math::rand(minLength, maxLength);
					}
					int length = rootNode->require("length");

					//Get shaping parameters
					ATC::Math::FloatSpline curvature = require("curvature", "0;1,1:1");
					ATC::Math::FloatSpline segmentLength = require("segmentLength", "0:1,1:1");
					ATC::Math::FloatSpline bend = require("bend", "0:0,1:0");
					ATC::Math::FloatSpline width = require("width", "0:1,1:0");

					baseRadius = curvature(0.0f) == 0.0f
						? 9999.0f
						: baseRadius / curvature(0.0f);

					//Get the node position
					int curPos = baseNode()->require("curPos", 0);
					//Determine position along the spline
					float t = (float)curPos / (float)length;

					//Calculate radius and cylinder center
					float radius = curvature(t) == 0.0f
						? 9999.0f
						: (float)require("baseRadius") / curvature(t);
					ATC::Math::Vector cylCenter = ATC::Math::Vector(radius, 0.0f, 0.0f);
					(*baseNode())["curRadius"] = radius;
					(*baseNode())["cylCenter"] = cylCenter;

					//Calculate texture parameters
					ATC::Math::Vector textureScale = require("textureScale", ATC::Math::Vector(1.0f, 1.0f, 1.0f));
					ATC::Math::Vector textureOffset = require("textureOffset", ATC::Math::Vector::Null);
					float baseTextureScale = normalizeTextures
						? 1.0f / (float)length
						: segmentLength(t) / (2.0f * PI * baseRadius);
					textureScale.y /= baseTextureScale;
					(*baseNode())["textureOffset"] = baseNode()->parent() && rootNode != baseNode()
						? (ATC::Math::Vector)(baseNode()->parent()->require("textureOffset", ATC::Math::Vector::Null)) + ATC::Math::Vector(0.0f, baseNode()->parent()->require("textureHeight", 0.0f), 0.0f)
						: ATC::Math::Vector::Null;
					(*baseNode())["textureHeight"] = 1.0f / textureScale.y;

					//Calculate angular extent of leaf
					float angle = width(t) * (baseRadius) / radius;
					(*baseNode())["startAngle"] = PI - angle;
					(*baseNode())["endAngle"] = PI + angle;

					if(curPos >= length) return nodes;

					//Create the next node in the leaf
					AbstractNodePtr node = env()->create(nodeTemplate);
					node->offset(ATC::Math::Vector::Y_AXIS.rotate(ATC::Math::Vector::Z_AXIS, bend(t)) * segmentLength(t));
					node->rotation(ATC::Math::Vector(0.0f, 0.0f, bend(t)));
					(*node)["curPos"] = curPos + 1;
					(*node)["rootNode"] = rootNode;
					(*baseNode())["nextNode"] = node;
					nodes.insert(node);

					//Create geometry atom
					AbstractNodePtr geomNode = env()->create(geomTemplate);
					(*geomNode)["textureScale"] = textureScale;
					(*geomNode)["textureOffset"] = (*baseNode())["textureOffset"];
					nodes.insert(geomNode);

					return nodes;
				}
			}
		}
	}
}