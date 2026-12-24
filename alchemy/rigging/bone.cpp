#include "bone.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Rigging
		{
			Bone::Bone(std::string name, ATC::Math::CoordinateSystem& system, Bone* parent)
			{
				m_name = name;
				m_jointBase = system;
				m_rotation = ATC::Math::Vector::Null;
				m_parent = parent;
			}

			Bone::~Bone()
			{
				FOREACH(m_children, child)
				{
					delete *child;
				}
			}

			Bone* Bone::name(std::string n)
			{
				m_name = n;
				return this;
			}

			std::string Bone::name()
			{
				return m_name;
			}

			Bone* Bone::rotation(ATC::Math::Vector& r, bool rebuild)
			{
				m_rotation = r;
				_rebuildTransform(rebuild);
				return this;
			}

			ATC::Math::Vector Bone::rotation()
			{
				return m_rotation;
			}

			Bone* Bone::translation(ATC::Math::Vector& r, bool rebuild)
			{
				m_translation = r;
				_rebuildTransform(rebuild);
				return this;
			}

			ATC::Math::Vector Bone::translation()
			{
				return m_translation;
			}

			Bone* Bone::scale(ATC::Math::Vector& r, bool rebuild)
			{
				m_scaling = r;
				_rebuildTransform(rebuild);
				return this;
			}

			ATC::Math::Vector Bone::scale()
			{
				return m_scaling;
			}

			Bone* Bone::pointAt(ATC::Math::Vector& p, bool rebuild)
			{
				ATC::Math::Vector r;

				//TODO - calculate rotation

				rotation(r, rebuild);

				return this;
			}

			ATC::Math::Vector Bone::pose(ATC::Math::Vector& vAbsolute)
			{
				return m_jointPosed.convertToAbsolute(m_jointBase.convertToRelative(vAbsolute));
			}

			ATC::Math::Vector Bone::unpose(ATC::Math::Vector& vAbsolute)
			{
				return m_jointBase.convertToAbsolute(m_jointPosed.convertToRelative(vAbsolute));
			}

			Bone* Bone::jointParams(ATC::Math::CoordinateSystem& params, bool rebuild)
			{
				m_jointBase = params;
				_rebuildTransform(rebuild);
				return this;
			}

			ATC::Math::CoordinateSystem Bone::jointParams()
			{
				return m_jointBase;
			}

			Bone* Bone::parent()
			{
				return m_parent;
			}

			Bone* Bone::root()
			{
				return (m_parent == NULL) ? this : m_parent->root();
			}

			Bone* Bone::addChild(Bone* child)
			{
				m_children.insert(child);
				return child;
			}

			Bone* Bone::addChild(std::string name, ATC::Math::CoordinateSystem& childCoordSystem)
			{
				Bone* newBone = new Bone(name, childCoordSystem, this);
				m_children.insert(newBone);
				return newBone;
			}

			Bone* Bone::addChild(std::string name, ATC::Math::Vector& origin, ATC::Math::Vector& xAxis, ATC::Math::Vector& yAxis, ATC::Math::Vector& zAxis)
			{
				return addChild(name, ATC::Math::CoordinateSystem(origin, xAxis, yAxis, zAxis));
			}

			std::set<Bone*> Bone::children()
			{
				return m_children;
			}

			void Bone::rebuild()
			{
				_rebuildCoordinateSystem();
			}

			void Bone::_rebuildTransform(bool rebuildCoordinateSystems)
			{
				m_transform.clear()
					->scale(m_scaling)
					->rotate(m_rotation)
					->translate(m_translation);

				if(rebuildCoordinateSystems) _rebuildCoordinateSystem();
			}

			void Bone::_rebuildCoordinateSystem()
			{
				m_jointPosed = _transformCoordinateSystem(m_jointBase);

				FOREACH(m_children, child)
				{
					(*child)->_rebuildCoordinateSystem();
				}
			}

			ATC::Math::CoordinateSystem Bone::_transformCoordinateSystem(ATC::Math::CoordinateSystem sys)
			{
				sys.origin(m_transform.transform(sys.origin()));
				sys.xAxis(m_transform.transform(sys.xAxis()) - m_translation);
				sys.yAxis(m_transform.transform(sys.yAxis()) - m_translation);
				sys.zAxis(m_transform.transform(sys.zAxis()) - m_translation);

				return (m_parent == NULL) ? sys : parent()->_transformCoordinateSystem(sys);
			}
		}
	}
}
