#ifndef ATC_CROSSDRESSER_FIGURE
#define ATC_CROSSDRESSER_FIGURE

#include <string>

#include "atc/algorithms.hpp"
#include "atc/geometry.hpp"

namespace ATC
{
	namespace CrossDresser
	{
		class Figure
		{
			public:
				Figure();
			
				bool licensed();
				void licensed(bool b);
				
				std::string name();
				void name(std::string n);
				
				Algorithms::Transformer* transformer();
				void generateTransformer(Geometry::Mesh* src, Geometry::Mesh* target);				
				void saveTransformer();
				void loadTransformer();
				
				bool validateTransformer();
				bool validateLicense();
				
				void generateTransformerHash(std::string fileName);
				void generateLicenseHash(std::string fileName);
				
			private:
				std::string transformerFileName();
			
				std::string m_name;
				bool m_isLicensed;
				std::auto_ptr<Algorithms::Transformer> m_transformer;
				std::string m_transformerHash;
				std::string m_licenseHash;
				
		};
	}
}

#endif