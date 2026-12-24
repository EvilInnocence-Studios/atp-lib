#ifndef atc_alchemy_lsystem_property_h
#define atc_alchemy_lsystem_property_h

#include "lsystem.hpp"

#include "atc/math/vector.hpp"
#include "atc/math/affine_transform.hpp"
#include "atc/math/spline.hpp"

#include <string>
#include <map>
#include <vector>

namespace ATC
{
	namespace Geometry
	{
		class Mesh;
	}

	namespace Poser
	{
		class Node;
	}

	namespace Alchemy
	{
		namespace Lsystem
		{
			class AbstractNode;

			class Property
			{
				public:
					Property();

					typedef enum {TYPE_BOOL, TYPE_INT, TYPE_FLOAT, TYPE_VECTOR, TYPE_TRANSFORM, TYPE_MESH, TYPE_POSER_NODE, TYPE_STRING, TYPE_NODE, TYPE_SPLINE} Type;

					void clear();

					Type type();

					void set(bool boolVal);
					void set(int intVal);
					void set(float floatVal);
					void set(ATC::Math::Vector vectorVal);
					void set(ATC::Math::AffineTransform transformVal);
					void set(ATC::Geometry::Mesh* meshVal);
					void set(ATC::Poser::Node* pNodeVal);
					void set(std::string strVal);
					void set(char* strVal);
					void set(const char* strVal);
					void set(AbstractNodePtr nodeVal);
					void set(ATC::Math::FloatSpline splineVal);

					bool operator=(bool boolVal);
					int operator=(int intVal);
					float operator=(float floatVal);
					ATC::Math::Vector operator=(ATC::Math::Vector vectorVal);
					ATC::Math::AffineTransform operator=(ATC::Math::AffineTransform transformVal);
					ATC::Geometry::Mesh* operator=(ATC::Geometry::Mesh* meshVal);
					ATC::Poser::Node* operator=(ATC::Poser::Node* pNodeVal);
					std::string operator=(std::string strVal);
					std::string operator=(char* strVal);
					std::string operator=(const char* strVal);
					AbstractNodePtr operator=(AbstractNodePtr nodeVal);
					ATC::Math::FloatSpline operator=(ATC::Math::FloatSpline splineVal);

					void parse(std::string value);

					operator bool();
					operator int();
					operator float();
					operator ATC::Math::Vector();
					operator ATC::Math::AffineTransform();
					operator ATC::Geometry::Mesh*();
					operator ATC::Poser::Node*();
					operator std::string();
					operator const char*();
					operator AbstractNodePtr();
					operator ATC::Math::FloatSpline();

					void recordHistory();
					std::vector<Property> history();

				private:
					bool m_boolVal;
					int m_intVal;
					float m_floatVal;
					ATC::Math::Vector m_vectorVal;
					ATC::Math::AffineTransform m_transformVal;
					ATC::Geometry::Mesh* m_meshVal;
					ATC::Poser::Node* m_pNodeVal;
					std::string m_strVal;
					AbstractNodePtr m_nodeVal;
					ATC::Math::FloatSpline m_splineVal;

					Type m_type;

					bool m_recordHistory;
					std::vector<Property> m_valueHistory;
			};

			typedef std::map<std::string, Property> PropertyList;

			class PropertyContainer
			{
				public:
					PropertyContainer();
					virtual ~PropertyContainer(){};

					Property& operator[](std::string name);
					Property& getProperty(std::string name);

					void baseNode(AbstractNodePtr node);
					AbstractNodePtr baseNode();
					bool hasProperty(std::string name, bool recursive = true);

					Property& require(std::string propertyName);
					Property& require(std::string propertyName, bool defaultValue);
					Property& require(std::string propertyName, int defaultValue);
					Property& require(std::string propertyName, float defaultValue);
					Property& require(std::string propertyName, ATC::Math::Vector defaultValue);
					Property& require(std::string propertyName, ATC::Math::AffineTransform defaultValue);
					Property& require(std::string propertyName, ATC::Geometry::Mesh* defaultValue);
					Property& require(std::string propertyName, ATC::Poser::Node* defaultValue);
					Property& require(std::string propertyName, std::string defaultValue);
					Property& require(std::string propertyName, char* defaultValue);
					Property& require(std::string propertyName, const char* defaultValue);
					Property& require(std::string propertyName, AbstractNodePtr defaultValue);
					Property& require(std::string propertyName, ATC::Math::FloatSpline defaultValue);

				protected:
					std::string stringValue(std::string stringList, float value);

				private:
					AbstractNodePtr m_baseNode;
					PropertyList m_properties;
			};
		}
	}
}

#endif
