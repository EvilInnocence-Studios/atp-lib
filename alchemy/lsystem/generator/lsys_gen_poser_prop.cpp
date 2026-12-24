#include "poser_prop.hpp"
#include "../environment.hpp"
#include "../atom.hpp"

#include "atc/string.hpp"
#include "atc/atc.hpp"
#include "atc/math/coordinate_system.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Generators
			{
				PoserProp::PoserProp(Environment* env) : Generator(env)
				{
					m_propLocal.reset(new ATC::Poser::Nodes::RootNode());
				}

				PoserProp* PoserProp::prop(std::string propName)
				{
					ATC::Poser::Node* prop = (*env())[propName];
					m_propGlobal = dynamic_cast<ATC::Poser::Nodes::RootNode*>(prop);
					return this;
				}

				PoserProp* PoserProp::load(std::string fileName)
				{
					m_propLocal->loadFromFile(fileName);
					return this;
				}

				void PoserProp::generate()
				{
					//Set the version
					m_propGlobal->version("7");

					//Find the doc node, creating if necessary
					if(!m_propGlobal->find("doc"))
					{
						m_propGlobal->addSubNode("doc");
					}
					ATC::Poser::Node* docNode = m_propGlobal->find("doc");

					//Add index to name
					std::string fullName = ATC::String::trim(m_propLocal->find("prop")->name());
					if(m_propIndices.find(fullName) == m_propIndices.end()) m_propIndices[fullName] = 0;
					std::string newName = fullName + "_" + ATC::String::toString<>(++m_propIndices[fullName]);

					//Insert the prop nodes
					ATC::Poser::Nodes::PropNode* propNode;
					ATC::Poser::NodeList nodes = m_propLocal->findAll("prop");
					FOREACH(nodes, node)
					{
						m_propGlobal->addSubNode(*node, docNode, true)->name(newName);

						//Determine if this is the actual prop node
						if((*node)->find("channels") != NULL) propNode = dynamic_cast<ATC::Poser::Nodes::PropNode*>(*node);
					}

					//Add prop to doc node
					docNode->addSubNode("addActor " + ATC::String::str_replace(newName, "prop ", ""));

					//Zero all offsets
					propNode->origin(ATC::Math::Vector::Null);
					propNode->endPoint(ATC::Math::Vector::Null);
					propNode->channels()->joint("xOffsetA OriginX")->initValue(0.0f)->staticValue(0.0f)->key(0, 0.0f);
					propNode->channels()->joint("yOffsetA OriginY")->initValue(0.0f)->staticValue(0.0f)->key(0, 0.0f);
					propNode->channels()->joint("zOffsetA OriginZ")->initValue(0.0f)->staticValue(0.0f)->key(0, 0.0f);
					propNode->channels()->joint("xOffsetB xOffB")->initValue(0.0f)->staticValue(0.0f)->key(0, 0.0f);
					propNode->channels()->joint("yOffsetB yOffB")->initValue(0.0f)->staticValue(0.0f)->key(0, 0.0f);
					propNode->channels()->joint("zOffsetB zOffB")->initValue(0.0f)->staticValue(0.0f)->key(0, 0.0f);

					//Get node's coordinate system
					ATC::Math::CoordinateSystem sys;
					sys.origin(require("origin"));
					sys.xAxis(require("xAxis"));
					sys.yAxis(require("yAxis"));
					sys.zAxis(require("zAxis"));

					//Extract translation
					ATC::Math::Vector trans = sys.convertToAbsolute(ATC::Math::Vector::Null);
					propNode->channels()->joint("translateX xTran")->key(0, trans.x);
					propNode->channels()->joint("translateY yTran")->key(0, trans.y);
					propNode->channels()->joint("translateZ zTran")->key(0, trans.z);

					//Extract scale
					propNode->channels()->joint("propagatingScaleX xScale")->key(0, sys.xAxis().length());
					propNode->channels()->joint("propagatingScaleY yScale")->key(0, sys.yAxis().length());
					propNode->channels()->joint("propagatingScaleZ zScale")->key(0, sys.zAxis().length());

					//Normalize axes
					sys.xAxis(sys.xAxis().normalize());
					sys.yAxis(sys.yAxis().normalize());
					sys.zAxis(sys.zAxis().normalize());

					//Create rotation vector
					ATC::Math::Vector rotate;

					//Extract zRot
					rotate.z = atan2(sys.xAxis().y, sys.xAxis().x);

					//Reverse zRot
					sys.xAxis(sys.xAxis().rotate(ATC::Math::Vector::Z_AXIS, -rotate.z));
					sys.yAxis(sys.yAxis().rotate(ATC::Math::Vector::Z_AXIS, -rotate.z));
					sys.zAxis(sys.zAxis().rotate(ATC::Math::Vector::Z_AXIS, -rotate.z));

					//Extract yRot
					rotate.y = atan2(sys.xAxis().z, sys.xAxis().x);

					//Reverse yRot
					sys.xAxis(sys.xAxis().rotate(ATC::Math::Vector::Y_AXIS, -rotate.y));
					sys.yAxis(sys.yAxis().rotate(ATC::Math::Vector::Y_AXIS, -rotate.y));
					sys.zAxis(sys.zAxis().rotate(ATC::Math::Vector::Y_AXIS, -rotate.y));

					//Extract xRot
					rotate.x = atan2(sys.yAxis().z, sys.yAxis().y);

					//Save rotation
					rotate *= 180.0f / PI;
					propNode->channels()->joint("rotateX xRotate")->key(0, rotate.x);
					propNode->channels()->joint("rotateY yRotate")->key(0, rotate.y);
					propNode->channels()->joint("rotateZ zRotate")->key(0, rotate.z);
				}

				AtomPtr PoserProp::atom(Environment* env, std::string propFile, std::string propName)
				{
					AtomPtr a(new Atom(env));
					GenPtr g(new Generators::PoserProp(env));
					dynamic_cast<Generators::PoserProp*>(g.get())
						->load(propFile)
						->prop(propName == "" ? Environment::defaultPropName : propName);
					a->addGenerator(g);

					return a;
				}
			}
		}
	}
}