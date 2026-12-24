#include "joint.hpp"
#include "root.hpp"
#include "atc/string.hpp"
#include "atc/atc.hpp"
#include "../poser_utility.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			void JointNode::addERC(std::string actor, std::string param, float amount, std::string figure)
			{
				Node* insertionPoint = find("interpStyleLocked");

				addSubNode("valueOpDeltaAdd",insertionPoint);
				addSubNode("\t" + figure,insertionPoint);
				addSubNode("\t" + actor,insertionPoint);
				addSubNode("\t" + param,insertionPoint);
				addSubNode("deltaAddDelta " + ATC::String::toString<>(amount),insertionPoint);
			}

			void JointNode::addDependency(std::string actor, std::string param, std::map<float, float> values, std::string figure)
			{
				addSubNode("valueOpKey");
				addSubNode("\t" + figure);
				addSubNode("\t" + actor + ":" + ATC::String::toString<>(root()->fileNumber()));
				addSubNode("\t" + param);
				addSubNode("\tbeginValueKeys");

				FOREACH(values, valueIter)
				{
					std::string key = ATC::String::toString<>(valueIter->first);
					std::string value = ATC::String::toString<>(valueIter->second);
					addSubNode("\t\tvalueKey " + key + " " + value);
				}

				addSubNode("\tendValueKeys");
			}

			std::string JointNode::createWeightMap(std::string id, bool atCalcWeights)
			{
				if(id.length() == 0) id = nextWeightMapId();

				std::string location = (atCalcWeights || find("doBulge") == NULL) ? "calcWeights" : "doBulge";

				addSubNode("zones", find(location), true)
					->addSubNode("weightmapzone", NULL, true)
						->addSubNode("active 1", NULL, true)->parent()
						->addSubNode("math 2", NULL, true)->parent()
						->addSubNode("mapname " + id, NULL, true);

				return id;
			}

			ATC::Math::Vector JointNode::center()
			{
				return m_centerNode->value();
			}

			void JointNode::center(ATC::Math::Vector loc)
			{
				m_centerNode->value(loc);
			}

			JointNode* JointNode::createDefaultParams()
			{
				this->addSubNode("name defaultName")->parent()
				->addSubNode("initValue 0")->parent()
				->addSubNode("hidden 0")->parent()
				->addSubNode("enabled 1")->parent()
				->addSubNode("forceLimits 0")->parent()
				->addSubNode("min -10000")->parent()
				->addSubNode("max 10000")->parent()
				->addSubNode("trackingScale 0.004")->parent()
				->addSubNode("keys")
					->addSubNode("static 1")->parent()
					->addSubNode("k  0 0")->parent()
					->parent()
				->addSubNode("interpStyleLocked 0");

				return this;
			}

			JointNode* JointNode::hidden(bool h)
			{
				find("hidden")->name(std::string("hidden ") + (h ? "1" : "0"));
				return this;
			}

			bool JointNode::hidden()
			{
				return find("hidden")->name()[7] == '1';
			}

			JointNode* JointNode::jointName(std::string newName)
			{
				find("name")->name(std::string("name ") + newName);
				return this;
			}

			std::string JointNode::jointName()
			{
				return ATC::String::str_replace(find("name")->name(), "name ", "");
			}

			JointNode* JointNode::initValue(float value)
			{
				find("initValue")->name(std::string("initValue ") + ATC::String::toString<>(value));
				return this;
			}

			float JointNode::initValue()
			{
				return ATC::String::fromString<float>(ATC::String::str_replace(find("initValue")->name(), "initValue ", ""));
			}

			JointNode* JointNode::staticValue(float value)
			{
				find("staticValue")->name(std::string("staticValue ") + ATC::String::toString<>(value));
				return this;
			}

			float JointNode::staticValue()
			{
				return ATC::String::fromString<float>(ATC::String::str_replace(find("staticValue")->name(), "staticValue ", ""));
			}

			JointNode* JointNode::key(int frame, float value)
			{
				find("keys")->find("k  " + ATC::String::toString<>(frame))->name("k  " + ATC::String::toString<>(frame) + "  " + ATC::String::toString<>(value));
				return this;
			}

			float JointNode::key(int frame)
			{
				std::string text = find("keys")->find("k  " + ATC::String::toString<>(frame))->name();
				return ATC::String::fromString<float>(ATC::String::str_replace(text, "k  " + ATC::String::toString<>(frame), ""));
			}

			JointNode* JointNode::min(float value)
			{
				find("min")->name(std::string("min ") + ATC::String::toString<>(value));
				return this;
			}

			float JointNode::min()
			{
				return ATC::String::fromString<float>(ATC::String::str_replace(find("min")->name(), "min ", ""));
			}

			JointNode* JointNode::max(float value)
			{
				find("max")->name(std::string("max ") + ATC::String::toString<>(value));
				return this;
			}

			float JointNode::max()
			{
				return ATC::String::fromString<float>(ATC::String::str_replace(find("max")->name(), "max ", ""));
			}

			JointNode* JointNode::trackingScale(float value)
			{
				find("trackingScale")->name(std::string("trackingScale ") + ATC::String::toString<>(value));
				return this;
			}

			float JointNode::trackingScale()
			{
				return ATC::String::fromString<float>(ATC::String::str_replace(find("trackingScale")->name(), "trackingScale ", ""));
			}

			JointNode* JointNode::addJointNodeParams(std::string axis, std::string originStr, std::string otherActor, bool flipped)
			{
				std::string axisLower = ATC::String::toLower(axis);
				std::string axisUpper = ATC::String::toUpper(axis);

				this->createDefaultParams()
					->jointName("joint" + axisLower)
					->addSubNode("algorithm 0")->parent()
					->addSubNode("angles -45 -135 -225 45")->parent()
					->addSubNode("otherActor " + otherActor + ":" + ATC::String::toString<>(root()->fileNumber()))->parent()
					->addSubNode("matrixActor NULL")->parent()
					->addSubNode("center " + originStr)->parent()
					->addSubNode("algorithm 0");

				if(flipped) this
					->addSubNode("flipped")->parent()
					->addSubNode("primaryParm joint" + axis);

				this->addSubNode("doBulge 0")->parent()
					->addSubNode("posBulgeLeft 0")->parent()
					->addSubNode("posBulgeRight 0")->parent()
					->addSubNode("negBulgeLeft 0")->parent()
					->addSubNode("negBulgeRight 0")->parent()
					->addSubNode("jointMult 1")->parent()
					->addSubNode("useBulgeMapLeft 0")->parent()
					->addSubNode("useBulgeMapRight 0")->parent()
					->addSubNode("calcWeights")->parent();

				return this;
			}

			void JointNode::addOtherActor(std::string boneName)
			{
				RootNode* root = dynamic_cast<ATC::Poser::Nodes::RootNode*>(parent()->parent()->parent());
				std::string fileNum = ATC::String::toString<>(root->fileNumber());
				std::string text = "otherActor " + boneName + ":" + fileNum;
				if(find(text) == NULL) addSubNode(text, find("otherActor"));
			}

			Node* JointNode::createNode(std::string name)
			{
				Node* newNode = NULL;

				if(name.substr(0,6) == "center")
				{
					newNode = dynamic_cast<Node*>(new VectorNode(this,name));
				}
				else
				{
					newNode = createDefaultNode(name);
				}
				
				return newNode;
			}

			void JointNode::postAddNode(Node* newNode)
			{
				std::string name = newNode->name();

				if(name.substr(0,6) == "center")
				{
					m_centerNode = dynamic_cast<VectorNode*>(newNode);
				}	
			}

			void JointNode::removeFalloffs(std::string otherActor)
			{
				ATC::Poser::Node* firstNode = find("sphereMatsRaw");

				//Make sure this is about the correct other actor
				if(
					!find(std::string("name ") + otherActor)
					&& !find(std::string("otherActor ") + otherActor)
				)
				{
					return;
				}

				if(firstNode != NULL)
				{
					unsigned int start = 0;
					while(subNode(start)->name() != "sphereMatsRaw") start++;
					for(unsigned int i=0; i<9; i++) deleteSubNode(start);
				}
			}
		}
	}
}
