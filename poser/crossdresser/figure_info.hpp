#ifndef figure_info_h
#define figure_info_h

#include <string>
#include <vector>
#include <map>

#include "atc/math.hpp"

#include "atc/algorithms/transformer.hpp"
#include "atc/geometry/operators/ffd.hpp"
#include "atc/poser/crossdresser/regrouper.hpp"

#include <boost/serialization/string.hpp>
#include <boost/serialization/map.hpp>
#include <boost/archive/xml_oarchive.hpp>
#include <boost/archive/xml_iarchive.hpp>

#define FIGURE_TYPE_FEMALE 0
#define FIGURE_TYPE_MALE   1
#define FIGURE_TYPE_FROM   2

#define MODE_HHF	0
#define MODE_NO_HHF 1

#define ALGORITHM_FFD 0
#define ALGORITHM_NN  1

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class FigureInfo
			{
				public:
					FigureInfo(std::string figureDirectory = "");
					~FigureInfo();

					ATC::Algorithms::Transformer* getFromTransformer(bool hhf = true);
					ATC::Algorithms::Transformer* getToTransformer(unsigned int sourceFigureType, bool hhf = true);

					ATC::Geometry::Operators::FFD* getFromFFD(bool hhf = true);
					ATC::Geometry::Operators::FFD* getToFFD(unsigned int sourceFigureType, bool hhf = true);
					ATC::Geometry::Mesh* getWeightMapMesh();

					std::string getUCAdjustmentsFile();

					ATC::Poser::CrossDresser::Regrouper* getRegrouper();

					std::map<std::string, float> defaultAdjustmentValues(unsigned int sourceFigureType);

					void setDirectory(std::string dir);

					bool isLicensed();

					std::string name;
					std::string dir;

					unsigned int figureType;

					ATC::Math::Vector translation;
					ATC::Math::Vector scale;
					ATC::Math::Vector rotation;

					ATC::Math::Vector handLocation;
					float handRadius;

					std::string geomPath;

					std::string wmAltFigure;
					std::string wmFigureName;

					std::string skirtGroup;

					bool useWeightmapFigure(std::string figureName);

					bool autoSelect;

					template<class Archive>
					void serialize(Archive & ar, const unsigned int version)
					{
						ar & boost::serialization::make_nvp("name",name);
						ar & boost::serialization::make_nvp("dir",dir);
						ar & boost::serialization::make_nvp("figureType",figureType);
						ar & boost::serialization::make_nvp("translation",translation);
						ar & boost::serialization::make_nvp("scale",scale);
						ar & boost::serialization::make_nvp("rotation",rotation);
						ar & boost::serialization::make_nvp("handLocation",handLocation);
						ar & boost::serialization::make_nvp("handRadius",handRadius);
						ar & boost::serialization::make_nvp("autoSelect",autoSelect);

						if(version >= 1)
						{
							ar & boost::serialization::make_nvp("geomPath",geomPath);
						}

						if(version >= 2)
						{
							ar & boost::serialization::make_nvp("wmAltFigure",wmAltFigure);
							ar & boost::serialization::make_nvp("wmFigureName",wmFigureName);
						}

						if(version >= 3)
						{
							ar & boost::serialization::make_nvp("skirtGroup",skirtGroup);
						}
					}

				private:
					unsigned int mode(bool hhf);
					std::string ext(bool hhf, bool ffd);

					std::string m_directory;
					std::string fromTransformerFileName(bool hhf);
					std::string toTransformerFileName(unsigned int sourceFigureType, bool hhf);

					std::string fromFFDFileName(bool hhf);
					std::string toFFDFileName(unsigned int sourceFigureType, bool hhf);

					std::string weightMapMeshFileName();

					ATC::Algorithms::Transformer* m_transformers[3][2];
					ATC::Geometry::Operators::FFD* m_ffd[3][2];
					ATC::Poser::CrossDresser::Regrouper* m_regrouper;
					ATC::Geometry::Mesh* m_weightMapMesh;
			};
		}
	}
}
#endif
