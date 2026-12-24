#include "abstract_node.hpp"
#include "atom.hpp"
#include "node.hpp"
#include "environment.hpp"
#include "property.hpp"
#include "initializer.hpp"

#include "atc/atc.hpp"
#include "atc/math/coordinate_system.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			AbstractNode::AbstractNode(Environment* environ)
			{
				setup(environ);
			}

			void AbstractNode::setup(Environment* environ)
			{
				m_env = environ;

				//Add the parent initializer first
				AbstractNodePtr parent = (AbstractNodePtr)env()->currentNode();
				(*this)["parent"] = parent;

				//Record which properties to inherit
				(*this)["propagate"].recordHistory();

				//Copy propagated properties from parent
				if(parent.get() != NULL)
				{
					std::vector<Property> props = (*parent)["propagate"].history();
					FOREACH(props, prop)
					{
						std::string propName = *prop;
						(*this)["propagate"] = propName;
						(*this)[propName] = (*parent)[propName];
					}
				}

				//Create default values for local transform
				(*this)["offset"] = ATC::Math::Vector::Null;
				(*this)["rotation"] = ATC::Math::Vector::Null;
				(*this)["scale"] = ATC::Math::Vector(1.0f, 1.0f, 1.0f);

				//Create default coordinate system
				(*this)["origin"] = ATC::Math::Vector::Null;
				(*this)["xAxis"] = ATC::Math::Vector::X_AXIS;
				(*this)["yAxis"] = ATC::Math::Vector::Y_AXIS;
				(*this)["zAxis"] = ATC::Math::Vector::Z_AXIS;

				//Set default inheritance rules
				(*this)["inheritOffset"] = true;
				(*this)["inheritRotation"] = true;
				(*this)["inheritScale"] = true;
			}

			AbstractNode::~AbstractNode()
			{
			}

			Environment* AbstractNode::env()
			{
				return m_env;
			}

			AbstractNode* AbstractNode::name(std::string name)
			{
				m_name = name;
				return this;
			}

			std::string AbstractNode::name()
			{
				return m_name;
			}

			std::string AbstractNode::fullName()
			{
				return (parent() != NULL)
					? parent()->fullName() + ":" + name()
					: name();
			}
			
			void AbstractNode::addInitializer(std::shared_ptr<Initializer> init)
			{
				m_initializers.push_back(init);
			}

			void AbstractNode::offset(ATC::Math::Vector loc, bool reCalc)
			{
				(*this)["offset"] = loc;
				(*this)["useTransform"] = false;
				if(reCalc) recalcCoordinateSystem();
			}

			ATC::Math::Vector AbstractNode::offset()
			{
				return (*this)["offset"];
			}

			void AbstractNode::rotation(ATC::Math::Vector rot, bool reCalc)
			{
				(*this)["rotation"] = rot;
				(*this)["useAxisRotation"] = false;
				(*this)["useTransform"] = false;
				if(reCalc) recalcCoordinateSystem();
			}

			ATC::Math::Vector AbstractNode::rotation()
			{
				return (*this)["rotation"];
			}

			void AbstractNode::axisRotation(ATC::Math::Vector axis, float angle, bool reCalc)
			{
				(*this)["rotationAxis"] = axis;
				(*this)["rotationAngle"] = angle;
				(*this)["useAxisRotation"] = true;
				(*this)["useTransform"] = false;
				if(reCalc) recalcCoordinateSystem();
			}

			ATC::Math::Vector AbstractNode::rotationAxis()
			{
				return (*this)["rotationAxis"];
			}

			float AbstractNode::axisRotationAngle()
			{
				return (*this)["rotationAngle"];
			}

			void AbstractNode::scale(ATC::Math::Vector scale, bool reCalc)
			{
				(*this)["scale"] = scale;
				(*this)["useTransform"] = false;
				if(reCalc) recalcCoordinateSystem();
			}

			ATC::Math::Vector AbstractNode::scale()
			{
				return (*this)["scale"];
			}

			void AbstractNode::transform(ATC::Math::AffineTransform& t, bool reCalc)
			{
				(*this)["transform"] = t;
				(*this)["useTransform"] = true;
				if(reCalc) recalcCoordinateSystem();
			}

			ATC::Math::AffineTransform AbstractNode::transform()
			{
				bool useTransform = (*this)["useTransform"];

				ATC::Math::AffineTransform trans;
				if(useTransform)
				{
					trans = (*this)["transform"];
				}
				else
				{
					//Get the local transform
					ATC::Math::Vector offset = (*this)["offset"];
					ATC::Math::Vector rotation = (*this)["rotation"];
					ATC::Math::Vector axis = rotationAxis();
					float angle = axisRotationAngle();
					bool useAxisRotation = (*this)["useAxisRotation"];
					ATC::Math::Vector scale = (*this)["scale"];

					//Build the local transform
					trans.scale(scale);
					if(useAxisRotation)
					{
						trans.axisRotate(axis, angle);
					}
					else
					{
						trans.rotate(rotation);
					}
					trans.translate(offset);
				}

				return trans;
			}

			ATC::Math::Vector AbstractNode::localUp()
			{
				//Get coordinate system
				ATC::Math::CoordinateSystem sys;

				sys.origin(ATC::Math::Vector::Null);
				sys.xAxis((*this)["xAxis"]);
				sys.yAxis((*this)["yAxis"]);
				sys.zAxis((*this)["zAxis"]);

				//Transform up into local coordinates
				return sys.convertToRelative(ATC::Math::Vector::Y_AXIS).normalize();
			}

			void AbstractNode::init()
			{
				recalcCoordinateSystem();

				FOREACH(m_initializers, init)
				{
					(*init)->baseNode(shared_from_this());
					(*init)->init();
				}

				customInit();

				recalcCoordinateSystem();
			}

			void AbstractNode::customInit()
			{
			}

			void AbstractNode::recalcCoordinateSystem()
			{
				ATC::Math::AffineTransform trans = transform();

				//Translate the local coordinate system
				ATC::Math::Vector o = trans.transform(ATC::Math::Vector::Null);
				ATC::Math::Vector x = trans.transform(ATC::Math::Vector::X_AXIS) - o;
				ATC::Math::Vector y = trans.transform(ATC::Math::Vector::Y_AXIS) - o;
				ATC::Math::Vector z = trans.transform(ATC::Math::Vector::Z_AXIS) - o;

				//Inherit from parent
				AbstractNodePtr p = parent();
				if(p.get() != NULL)
				{
					ATC::Math::Vector po = (*p)["origin"];
					ATC::Math::Vector px = (*p)["xAxis"];
					ATC::Math::Vector py = (*p)["yAxis"];
					ATC::Math::Vector pz = (*p)["zAxis"];
					ATC::Math::CoordinateSystem system(po, px, py, pz);

					//Scale the local coordinate system
					if(!(*this)["inheritScale"])
					{
						system.xAxis(system.xAxis().normalize());
						system.yAxis(system.yAxis().normalize());
						system.zAxis(system.zAxis().normalize());
					}

					//Rotate the local coordinate system
					if((*this)["inheritRotation"])
					{
						x = system.convertToAbsolute(x) - system.origin();
						y = system.convertToAbsolute(y) - system.origin();
						z = system.convertToAbsolute(z) - system.origin();
					}

					//Offset the local coordinate system
					if((*this)["inheritOffset"])
					{
						o = system.convertToAbsolute(o);
					}
				}

				(*this)["origin"] = o;
				(*this)["xAxis"] = x;
				(*this)["yAxis"] = y;
				(*this)["zAxis"] = z;
			}

			AbstractNodePtr AbstractNode::parent()
			{
				return (*this)["parent"];
			}
		}
	}
}
