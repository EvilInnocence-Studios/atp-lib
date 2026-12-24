#include "figure.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace CrossDresser
	{
		Figure::Figure()
		{
			m_isLicensed = false;
			m_transformer = std::auto_ptr<Algorithms::Transformer>(new Algorithms::Transformer());
		}
		
		bool Figure::licensed()
		{
			return m_isLicensed;
		}
		
		void Figure::licensed(bool b)
		{
			m_licenseHash = generateLicenseHash();
			m_isLicensed = true;
		}
		
		std::string Figure::name()
		{
			return m_name;
		}
		
		void Figure::name(std::string n)
		{
			m_name = n;
		}
		
		Algorithms::Transformer* transformer()
		{
			return m_transformer.get();
		}
		
		void Figure::generateTransformer(Geometry::Mesh* src, Geometry::Mesh* target, std::string fileName)
		{
			m_transformer = std::auto_ptr<Algorithms::Transformer>(new Algorithms::Transformer(src,target));
			saveTransformer(fileName);
			m_transformerHash = String::md5(m_name+String::md5(fileName,String::MD5::FILE_MODE));
		}
		
		void Figure::saveTransformer()
		{
			m_transformer->serialize(transformerFileName());
		}
		
		void Figure::loadTransformer()
		{
			m_transformer->unSerialize(transformerFileName());
		}
		
		bool Figure::validateTransformer()
		{
			std::string hash = String::md5(transformerFileName(),String::MD5::FILE_MODE);
			return hash == m_transformerHash;
		}
		
		bool Figure::validateLicense()
		{
			return generateLicenseHash() == m_licenseHash;
		}
		
		std::string Figure::generateLicenseHash()
		{
			std::string textToHash("XD_1024");
			textToHash += m_name;
			return String::md5(textToHash);
		}
		
		std::string Figure::transformerFileName()
		{
			std::string fileName;
			
			//TODO: generate file name for transformer
			
			return fileName;
		}
	}
}
