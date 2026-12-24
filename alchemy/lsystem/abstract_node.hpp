#ifndef atc_alchemy_lsystem_abstract_node_h
#define atc_alchemy_lsystem_abstract_node_h

#include "lsystem.hpp"
#include "property.hpp"
#include "atc/math/vector.hpp"
#include "atc/math/affine_transform.hpp"

#include <vector>
#include <string>
#include <memory>
#include <set>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Initializer;
			class Processor;
			class Environment;

			class AbstractNode : public PropertyContainer, public std::enable_shared_from_this<AbstractNode>
			{
				public:
					AbstractNode(Environment* environ = NULL);
					virtual ~AbstractNode();

					virtual AbstractNode* clone() = 0;

					AbstractNode* name(std::string name);
					std::string name();
					std::string fullName();

					void init();
					void addInitializer(std::shared_ptr<Initializer> init);

					void offset(ATC::Math::Vector loc, bool reCalc = true);
					ATC::Math::Vector offset();

					void rotation(ATC::Math::Vector rot, bool reCalc = true);
					ATC::Math::Vector rotation();
					void axisRotation(ATC::Math::Vector axis, float angle, bool reCalc = true);
					ATC::Math::Vector rotationAxis();
					float axisRotationAngle();

					void scale(ATC::Math::Vector scale, bool reCalc = true);
					ATC::Math::Vector scale();

					void transform(ATC::Math::AffineTransform& t, bool reCalc = true);
					ATC::Math::AffineTransform transform();

					ATC::Math::Vector localUp();

					void recalcCoordinateSystem();

					AbstractNodePtr parent();
					virtual bool isAtom() = 0;

				protected:
					void setup(Environment* environ);
					Environment* env();
					virtual void customInit();

				private:
					Environment* m_env;
					std::string m_name;

					std::vector<InitPtr> m_initializers;
			};
		}
	}
}

#endif
