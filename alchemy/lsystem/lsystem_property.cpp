#include "property.hpp"
#include "abstract_node.hpp"

#include "atc/poser/node.hpp"
#include "atc/string.hpp"

#define RECORD_HISTORY(value) if(m_recordHistory) {Property v; v.set(value); m_valueHistory.push_back(v);}

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Property::Property()
			{
				m_recordHistory = false;
				clear();
			}

			void Property::clear()
			{
				m_boolVal = false;
				m_intVal = 0;
				m_floatVal = 0.0f;
				m_vectorVal = ATC::Math::Vector::Null;
				m_meshVal = NULL;
				m_pNodeVal = NULL;
				m_strVal = "";
				m_nodeVal = AbstractNodePtr();
			}

			Property::Type Property::type()
			{
				return m_type;
			}

			void Property::set(bool boolVal)
			{
				clear();
				m_boolVal = boolVal;
				m_intVal = boolVal ? 1 : 0;
				m_floatVal = boolVal ? 1.0f : 0.0f;
				m_strVal = boolVal ? "true" : "false";
				RECORD_HISTORY(boolVal);
				m_type = TYPE_BOOL;
			}

			void Property::set(int intVal)
			{
				clear();
				m_intVal = intVal;
				m_boolVal = intVal != 0;
				m_floatVal = (float)intVal;
				m_strVal = ATC::String::toString<>(intVal);
				RECORD_HISTORY(intVal);
				m_type = TYPE_INT;
			}

			void Property::set(float floatVal)
			{
				clear();
				m_floatVal = floatVal;
				m_boolVal = floatVal != 0.0f;
				m_intVal = (int)floatVal;
				m_strVal = ATC::String::toString<>(floatVal);
				RECORD_HISTORY(floatVal);
				m_type = TYPE_FLOAT;
			}

			void Property::set(ATC::Math::Vector vectorVal)
			{
				clear();
				m_vectorVal = vectorVal;
				RECORD_HISTORY(vectorVal);
				m_type = TYPE_VECTOR;
			}

			void Property::set(ATC::Math::AffineTransform transformVal)
			{
				clear();
				m_transformVal = transformVal;
				RECORD_HISTORY(transformVal);
				m_type = TYPE_TRANSFORM;
			}

			void Property::set(ATC::Geometry::Mesh* meshVal)
			{
				clear();
				m_meshVal = meshVal;
				RECORD_HISTORY(meshVal);
				m_type = TYPE_MESH;
			}

			void Property::set(ATC::Poser::Node* pNodeVal)
			{
				clear();
				m_pNodeVal = pNodeVal;
				RECORD_HISTORY(pNodeVal);
				m_type = TYPE_POSER_NODE;
			}

			void Property::set(std::string strVal)
			{
				clear();
				m_strVal = strVal;
				RECORD_HISTORY(strVal);
				m_type = TYPE_STRING;
			}

			void Property::set(const char* strVal)
			{
				clear();
				m_strVal = std::string(strVal);
				RECORD_HISTORY(strVal);
				m_type = TYPE_STRING;
			}

			void Property::set(char* strVal)
			{
				clear();
				m_strVal = std::string(strVal);
				RECORD_HISTORY(strVal);
				m_type = TYPE_STRING;
			}

			void Property::set(AbstractNodePtr nodeVal)
			{
				clear();
				m_nodeVal = nodeVal;
				RECORD_HISTORY(nodeVal);
				m_type = TYPE_NODE;
			}

			void Property::set(ATC::Math::FloatSpline splineVal)
			{
				clear();
				m_splineVal = splineVal;
				RECORD_HISTORY(splineVal);
				m_type = TYPE_SPLINE;
			}

			bool Property::operator=(bool boolVal)
			{
				set(boolVal);
				return boolVal;
			}

			int Property::operator=(int intVal)
			{
				set(intVal);
				return intVal;
			}

			float Property::operator=(float floatVal)
			{
				set(floatVal);
				return floatVal;
			}

			ATC::Math::Vector Property::operator=(ATC::Math::Vector vectorVal)
			{
				set(vectorVal);
				return vectorVal;
			}

			ATC::Math::AffineTransform Property::operator=(ATC::Math::AffineTransform transformVal)
			{
				set(transformVal);
				return transformVal;
			}

			ATC::Geometry::Mesh* Property::operator=(ATC::Geometry::Mesh* meshVal)
			{
				set(meshVal);
				return meshVal;
			}

			ATC::Poser::Node* Property::operator=(ATC::Poser::Node* pNodeVal)
			{
				set(pNodeVal);
				return pNodeVal;
			}

			std::string Property::operator=(std::string strVal)
			{
				set(strVal);
				return strVal;
			}

			std::string Property::operator=(const char* strVal)
			{
				set(strVal);
				return m_strVal;
			}

			std::string Property::operator=(char* strVal)
			{
				set(strVal);
				return m_strVal;
			}

			AbstractNodePtr Property::operator=(AbstractNodePtr nodeVal)
			{
				set(nodeVal);
				return nodeVal;
			}

			ATC::Math::FloatSpline Property::operator=(ATC::Math::FloatSpline splineVal)
			{
				set(splineVal);
				return splineVal;
			}

			void Property::parse(std::string value)
			{
				//Detect float splines
				if(value.find(":") != std::string::npos && value.find(",") != std::string::npos)
				{
					set(ATC::Math::FloatSpline::createFromString(value));
					return;
				}

				//Detect vectors
				if(value.find("<") != std::string::npos)
				{
					set(ATC::Math::Vector(value));
					return;
				}

				//Otherwise, assume float value
				try{
					float fVal = std::stof(value);
					set(fVal);
				}
				catch(...) {
					//Catch boolean values
					if(value == "true")
					{
						set(true);
						return;
					}
					if(value == "false")
					{
						set(false);
						return;
					}

					//Nothing else worked, just set a plain string
					set(value);
				}
			}

			Property::operator bool()
			{
				return m_boolVal;
			}

			Property::operator int()
			{
				return m_intVal;
			}

			Property::operator float()
			{
				return m_floatVal;
			}

			Property::operator ATC::Math::Vector()
			{
				return m_vectorVal;
			}

			Property::operator ATC::Math::AffineTransform()
			{
				return m_transformVal;
			}

			Property::operator ATC::Geometry::Mesh*()
			{
				return m_meshVal;
			}

			Property::operator ATC::Poser::Node*()
			{
				return m_pNodeVal;
			}

			Property::operator std::string()
			{
				return m_strVal;
			}

			Property::operator const char*()
			{
				return m_strVal.c_str();
			}

			Property::operator AbstractNodePtr()
			{
				return m_nodeVal;
			}

			Property::operator ATC::Math::FloatSpline()
			{
				return m_splineVal;
			}
		
			void Property::recordHistory()
			{
				m_recordHistory = true;
			}

			std::vector<Property> Property::history()
			{
				return m_valueHistory;
			}

			//-------------------------------------------------------//
			PropertyContainer::PropertyContainer() : m_baseNode(NULL)
			{
			}
			
			Property& PropertyContainer::operator[](std::string name)
			{
				return getProperty(name);
			}

			Property& PropertyContainer::getProperty(std::string name)
			{
				bool hasBaseNode = m_baseNode != NULL;
				bool isSubProperty = hasBaseNode && m_baseNode->hasProperty(name);

				return isSubProperty
					? m_baseNode->getProperty(name)
					: m_properties[name];
			}
		
			void PropertyContainer::baseNode(AbstractNodePtr node)
			{
				m_baseNode = node;
			}

			AbstractNodePtr PropertyContainer::baseNode()
			{
				return m_baseNode;
			}

			bool PropertyContainer::hasProperty(std::string name, bool recursive)
			{
				return m_properties.find(name) != m_properties.end()
					|| recursive && m_baseNode != NULL && m_baseNode->hasProperty(name);
			}

			Property& PropertyContainer::require(std::string propertyName)
			{
				if(!hasProperty(propertyName))
				{
					#ifdef _DEBUG
						//LOG_ERROR("Node missing property: " + propertyName);
						throw Exception::MissingRequiredProperty();
					#endif
				}
				
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, bool defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, int defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, float defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, ATC::Math::Vector defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, ATC::Math::AffineTransform defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, ATC::Geometry::Mesh* defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, ATC::Poser::Node* defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, std::string defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName].parse(defaultValue);
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, char* defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName].parse(defaultValue);
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, const char* defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName].parse(defaultValue);
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, AbstractNodePtr defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			Property& PropertyContainer::require(std::string propertyName, ATC::Math::FloatSpline defaultValue)
			{
				if(!hasProperty(propertyName)) (*this)[propertyName] = defaultValue;
				return getProperty(propertyName);
			}

			std::string PropertyContainer::stringValue(std::string stringList, float value)
			{
				std::vector<std::string> strList = ATC::String::explode(":", stringList);
				unsigned int count = strList.size();

				if(value >= 1.0f) return strList[count-1];
				if(value <= 0.0f) return strList[0];
				return strList[(unsigned int)((float)(count) * value)];
			}
		}
	}
}
