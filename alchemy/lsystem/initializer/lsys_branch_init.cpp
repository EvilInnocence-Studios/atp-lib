#include "branch.hpp"

#include "../environment.hpp"
#include "../abstract_node.hpp"

#include "atc/math.hpp"
#include "atc/math/coordinate_system.hpp"
#include "atc/graphics/procedural/perlin_noise.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Initializers
			{
				Branch::Branch(Environment* env) : Initializer(env)
				{
				}

				void Branch::init()
				{
					//Get the node position
					int curPos = baseNode()->require("curPos", 0);

					//Get the base node
					AbstractNodePtr rootNode = require("rootNode", baseNode());

					//Get the base size parameters
					int minLength = rootNode->require("minLength", 0);
					int maxLength = rootNode->require("maxLength", 0);
					if(!rootNode->hasProperty("length") || (int)(*rootNode)["length"] == 0)
					{
						(*rootNode)["length"] = ATC::Math::rand(minLength, maxLength);
					}
					int length = rootNode->require("length");

					//Calculate node derived parameters
					float t = (float)curPos / (float)length;

					ATC::Math::FloatSpline crookednessScale = require("crookednessScale", "0:1,1:1");
					ATC::Math::FloatSpline crookednessAmp = require("crookednessAmplitude", "0:1,1:1");
					ATC::Math::FloatSpline kinkiness = require("kinkiness", "0:0,1:0");
					ATC::Math::FloatSpline phototropism = require("phototropism", "0:0,1:0");
					float groundAvoidanceAmt = require("groundAvoidanceAmt", 0.0f);
					float groundAvoidanceExp = require("groundAvoidanceExp", 2.0f);
					ATC::Math::FloatSpline spread = require("spread", "0:0,1:0");

					//Get current node params
					ATC::Math::AffineTransform baseTrans = baseNode()->transform();
					ATC::Math::Vector offset = baseTrans.transform(ATC::Math::Vector::Null);

					//Get phototropism rotation axis
					ATC::Math::Vector up = baseNode()->parent() == NULL ? ATC::Math::Vector::Y_AXIS : baseNode()->parent()->localUp();
					ATC::Math::Vector yAxis = baseTrans.transform(ATC::Math::Vector::Y_AXIS) - offset;
					ATC::Math::Vector photoAxis = (yAxis.normalize()^up);

					//Get magnitude of phototropism and spread
					float photoMag = photoAxis.length();
					float spreadMag = sqrt(1.0f - photoMag*photoMag);
					ATC::Math::Vector origin = require("origin");
					float groundAvoidMag = groundAvoidanceAmt * pow(groundAvoidanceExp, -origin.y);

					//Get phototropism and spread angles
					float photoAngle = phototropism(t) * photoMag;
					float spreadAngle = spread(t) * spreadMag;
					float upDownAngle = photoAngle - spreadAngle + groundAvoidMag;

					//Randomize rotation based on crookedness factor
					ATC::Graphics::Procedural::PerlinNoise crookAxisAngle1, crookAxisAngle2;
					ATC::Math::Vector noiseAngle1Offset = rootNode->require("noiseAngle1Offset", ATC::Math::VRandom(1000.0f));
					ATC::Math::Vector noiseAngle2Offset = rootNode->require("noiseAngle2Offset", ATC::Math::VRandom(1000.0f));
					ATC::Math::Vector angle1Offset = ATC::Math::Vector::Y_AXIS * (float)curPos * crookednessScale(t) / 1000.0f + noiseAngle1Offset;
					ATC::Math::Vector crookAxis = ATC::Math::Vector::X_AXIS.rotate(ATC::Math::Vector::Y_AXIS, crookAxisAngle1(angle1Offset) * 6000.0f * PI);
					ATC::Math::Vector angle2Offset = ATC::Math::Vector::Y_AXIS * (float)curPos * crookednessScale(t) + noiseAngle2Offset;
					float crookAngle = pow(crookAxisAngle2(angle2Offset), kinkiness(t) + 1.0f) * crookednessAmp(t);

					//Create custom transform
					ATC::Math::AffineTransform trans;
					trans.axisRotate(crookAxis, crookAngle);
					trans.append(baseTrans);
					trans.translate(-1.0f * offset);
					trans.axisRotate(photoAxis.normalize(), upDownAngle);
					trans.translate(offset);
					baseNode()->transform(trans);
				}
			}
		}
	}
}
