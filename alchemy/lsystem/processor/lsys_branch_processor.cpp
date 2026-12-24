#include "branch.hpp"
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
				Branch::Branch(Environment* env) : Processor(env)
				{
				}

				NodeList Branch::process()
				{
					//Get the node position
					int curPos = baseNode()->require("curPos", 0);

					//Get the root node
					AbstractNodePtr rootNode = baseNode()->require("rootNode", baseNode());

					//Get the base size parameters
					float baseRadius = rootNode->require("baseRadius", 1.0f);
					int minLength = rootNode->require("minLength", 0);
					int maxLength = rootNode->require("maxLength", 0);
					bool normalizeTextures = rootNode->require("normalizeTextures", false);
					bool scaleTextureHeight = rootNode->require("scaleTextureHeight", true);
					if(!rootNode->hasProperty("length") || (int)(*rootNode)["length"] == 0)
					{
						(*rootNode)["length"] = ATC::Math::rand(minLength, maxLength);
					}
					int length = rootNode->require("length");

					//Get shaping parameters
					ATC::Math::FloatSpline radius = require("radius", "0:1,1:0");
					ATC::Math::FloatSpline internodeLength = require("internodeLength", "0:1,1:1");
					ATC::Math::FloatSpline branchAngle = require("branchAngle", "0:0.707,1:0.707");
					ATC::Math::FloatSpline branchRotation = require("branchRotation", "0:0,1:0");
					ATC::Math::FloatSpline branchRotationVariance = require("branchRotationVariance", "0:0,1:0");
					ATC::Math::FloatSpline branchLength = require("branchLength", "0:1,1:1");
					ATC::Math::FloatSpline branchLengthVariance = require("branchLengthVariance", "0:1,1:1");
					ATC::Math::FloatSpline branchOffset = require("branchOffset", "0:1,1:1");
					ATC::Math::FloatSpline branchRadius = require("branchRadius", "0:1,1:1");
					ATC::Math::FloatSpline nodeCount = require("nodeCount", "0:1,1:1");
					ATC::Math::FloatSpline leafProb = require("leafProb", "0:0,1:0");
					ATC::Math::FloatSpline branchProb = require("branchProb", "0:1,1:1");
					ATC::Math::FloatSpline splitProb = require("splitProb", "0:0,1:0");
					ATC::Math::FloatSpline splitAngle = require("splitAngle", "0:0.707,1:0.707");
					float nodeRotation = require("nodeRotation", 1.57f);
					float minRadius = require("minRadius", 0.0f);
					float splitStemRadius = require("splitStemRadius", 1.0f);
					int sides = require("sides", 6);

					//Get template parameters
					std::string geomTemplate = require("geomTemplate", "blank");
					std::string capTemplate = require("capTemplate", "blank");
					std::string stemTemplate = require("stemTemplate", "blank");
					std::string branchTemplate = require("branchTemplate", "blank");
					std::string leafTemplate = require("leafTemplate", "blank");
					std::string budTemplate = require("budTemplate", "blank");

					//Get texture parameters
					ATC::Math::Vector textureScale = require("textureScale", ATC::Math::Vector(1.0f, 1.0f, 1.0f));
					ATC::Math::Vector textureOffset = require("textureOffset", ATC::Math::Vector::Null);

					//Calculate node derived parameters
					float t = (float)curPos / (float)length;
					float curRotation = (float)curPos * nodeRotation;
					float curRadius = radius(t) * baseRadius;
					(*baseNode())["curRadius"] = curRadius;
					if(curRadius < minRadius) curRadius = minRadius;
					float baseTextureScale = normalizeTextures
						? 1.0f / (float)length
						: internodeLength(t) / (2.0f * PI * baseRadius);
					textureScale.y /= baseTextureScale;
					if(!scaleTextureHeight) textureScale.y = 1.0f;
					(*baseNode())["textureOffset"] = baseNode()->parent() && rootNode != baseNode()
						? (ATC::Math::Vector)(baseNode()->parent()->require("textureOffset", ATC::Math::Vector::Null)) + ATC::Math::Vector(0.0f, baseNode()->parent()->require("textureHeight", 0.0f), 0.0f)
						: ATC::Math::Vector::Null;
					(*baseNode())["textureHeight"] = 1.0f / textureScale.y;

					//Update templates based on position
					geomTemplate = stringValue(geomTemplate, t);
					capTemplate = stringValue(capTemplate, t);
					stemTemplate = stringValue(stemTemplate, t);
					branchTemplate = stringValue(branchTemplate, t);
					leafTemplate = stringValue(leafTemplate, t);
					budTemplate = stringValue(budTemplate, t);

					//Start a list for created nodes
					NodeList nodes;

					//Determine angle between branches and leaves
					float angleOffset = 2.0f * PI / nodeCount(t);

					//Create geometry node
					if(internodeLength(t) > 0.0f && radius(t) > 0.0f)
					{
						AbstractNodePtr geom = env()->create(geomTemplate);
						(*geom)["textureScale"] = textureScale;
						(*geom)["textureOffset"] = (*baseNode())["textureOffset"];
						(*geom)["sides"] = sides;
						nodes.insert(geom);
					}

					//Create a bud if the branch has hit its end
					bool splitStem = false;
					bool createBud = false;
					if(t >= 1.0f)
					{
						AbstractNodePtr bud = sprout(nodes, budTemplate, 0.0f, curPos, rootNode);
						createBud = true;
					}
					else
					{
						if(ATC::Math::rand() < splitProb(t))
						{
							splitStem = true;

							//Create a split stem
							for(int i=0; i<nodeCount(t); i++)
							{
								AbstractNodePtr branch = sprout(nodes, stemTemplate, internodeLength(t), curPos, rootNode);
								branch->rotation(ATC::Math::Vector(splitAngle(t), angleOffset * (float)i + curRotation, 0.0f));								
								(*branch)["isRoot"] = true;
								(*branch)["rootNode"] = branch;
								(*branch)["baseRadius"] = baseRadius * splitStemRadius;
								(*branch)["length"] = length;
							}

							//Cap the old stem
							AbstractNodePtr cap = sprout(nodes, capTemplate, internodeLength(t), curPos, rootNode);
							(*cap)["radius"] = curRadius;
							(*cap)["curRadius"] = curRadius; //For blending with spline
							(*cap)["segments"] = sides;
							(*cap)["textureScale"] = require("textureScale");
							(*cap)["textureOffset"] = (ATC::Math::Vector)(*baseNode())["textureOffset"] + ATC::Math::Vector(0.0f, 1.0f / textureScale.y, 0.0f);
							(*baseNode())["nextNode"] = cap;
						}
						else
						{
							//Create a stem
							AbstractNodePtr stem = sprout(nodes, stemTemplate, internodeLength(t), curPos, rootNode);
							(*stem)["isRoot"] = false;

							//Link this node to the new stem
							(*baseNode())["nextNode"] = stem;
						}
					}

					//Calculate branch rotation
					float vary = branchRotationVariance(t);
					float branchRotate = branchRotation(t) + ATC::Math::rand(-vary, vary);

					//Create branches
					bool createBranches = ATC::Math::rand() < branchProb(t) && !splitStem && !createBud && branchLength(t) >= 1.0f;
					if(createBranches)
					{
						//Create branches
						float minBranchLength = branchLength(t) / branchLengthVariance(t);
						float maxBranchLength = branchLength(t) * branchLengthVariance(t);
						for(int i=0; i<nodeCount(t); i++)
						{
							AbstractNodePtr branch = sprout(nodes, branchTemplate, internodeLength(t), -1, rootNode);
							(*branch)["isRoot"] = true;
							(*branch)["rootNode"] = branch;
							(*branch)["baseRadius"] = branchRadius(t) * curRadius;
							(*branch)["length"] = ATC::Math::rand(minBranchLength, maxBranchLength);
							
							float rotAngle = angleOffset * (float)i + curRotation;
							ATC::Math::AffineTransform trans;
							trans.rotate(ATC::Math::Vector::Y_AXIS * branchRotate);
							trans.rotate(ATC::Math::Vector(branchAngle(t), rotAngle, 0.0f));
							trans.translate(ATC::Math::Vector(0.0f, internodeLength(t), 0.5f * baseRadius * radius(t) * branchOffset(t)).rotate(ATC::Math::Vector::Y_AXIS, rotAngle));
							branch->transform(trans);
						}
					}

					//Create leaves
					bool createLeaves = ATC::Math::rand() < leafProb(t);
					if(createLeaves)
					{
						float angleFix = createBranches ? PI / 8.0f : 0.0f;

						//Create leaves
						for(int i=0; i<nodeCount(t); i++)
						{
							float rotAngle = angleOffset * (float)i + curRotation;
							AbstractNodePtr leaf = sprout(nodes, leafTemplate, internodeLength(t), -1, rootNode);
							(*leaf)["rootNode"] = leaf;
							ATC::Math::AffineTransform trans;
							trans.rotate(ATC::Math::Vector::Y_AXIS * branchRotate);
							trans.rotate(ATC::Math::Vector(branchAngle(t) + angleFix, rotAngle, 0.0f));
							trans.translate(ATC::Math::Vector(0.0f, internodeLength(t), baseRadius * radius(t) * branchOffset(t)).rotate(ATC::Math::Vector::Y_AXIS, rotAngle));
							leaf->transform(trans);
						}
					}

					return nodes;
				}

				AbstractNodePtr Branch::sprout(NodeList& nodes, std::string templateName, float length, int curPos, AbstractNodePtr rootNode)
				{
					AbstractNodePtr obj = env()->create(templateName);
					obj->offset(ATC::Math::Vector::Y_AXIS * length);
					(*obj)["curPos"] = curPos + 1;
					(*obj)["rootNode"] = rootNode;
					nodes.insert(obj);
					return obj;
				}
			}
		}
	}
}