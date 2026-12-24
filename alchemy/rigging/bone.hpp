#ifndef atc_alchemy_rigging_bone
#define atc_alchemy_rigging_bone

#include "atc/math/coordinate_system.hpp"

#include <set>
#include <string>

namespace ATC
{
	namespace Alchemy
	{
		namespace Rigging
		{
			class Bone
			{
				public:
					Bone(std::string name, ATC::Math::CoordinateSystem& system, Bone* parent = NULL);
					~Bone();

					Bone* name(std::string n);
					std::string name();

					Bone* rotation(ATC::Math::Vector& r, bool rebuild = true);
					ATC::Math::Vector rotation();

					Bone* translation(ATC::Math::Vector& r, bool rebuild = true);
					ATC::Math::Vector translation();

					Bone* scale(ATC::Math::Vector& r, bool rebuild = true);
					ATC::Math::Vector scale();

					Bone* pointAt(ATC::Math::Vector& p, bool rebuild = true);

					ATC::Math::Vector pose(ATC::Math::Vector& vAbsolute);
					ATC::Math::Vector unpose(ATC::Math::Vector& vAbsolute);

					Bone* jointParams(ATC::Math::CoordinateSystem& params, bool rebuild = true);
					ATC::Math::CoordinateSystem jointParams();

					Bone* parent();
					Bone* root();

					Bone* addChild(Bone* child);
					Bone* addChild(std::string name, ATC::Math::CoordinateSystem& childCoordSystem);
					Bone* addChild(std::string name, ATC::Math::Vector& origin, ATC::Math::Vector& xAxis, ATC::Math::Vector& yAxis, ATC::Math::Vector& zAxis);
					std::set<Bone*> children();

					void rebuild();

				private:
					void _rebuildTransform(bool rebuildCoordinateSystems = true);
					void _rebuildCoordinateSystem();
					ATC::Math::CoordinateSystem _transformCoordinateSystem(ATC::Math::CoordinateSystem sys);

					std::string m_name;

					ATC::Math::CoordinateSystem m_jointBase;
					ATC::Math::Vector m_translation;
					ATC::Math::Vector m_rotation;
					ATC::Math::Vector m_scaling;
					
					ATC::Math::AffineTransform m_transform;
					ATC::Math::CoordinateSystem m_jointPosed;

					Bone* m_parent;
					std::set<Bone*> m_children;
			};
		}
	}
}

#endif
