#include "figure_info.hpp"

#include <iostream>
#include <fstream>

#include "atc/file.hpp"
#include "atc/poser/crossdresser/xd3_regrouper.hpp"
#include "atc/poser/crossdresser/xd4_regrouper.hpp"
#include "atc/string.hpp"
#include "atc/logging.hpp"

#include "boost/filesystem.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			FigureInfo::FigureInfo(std::string figureDirectory)
			{
				m_directory = figureDirectory;

				for(unsigned int i=0; i<3; i++)
				{
					for(unsigned int j=0; j<2; j++)
					{
						m_transformers[i][j] = NULL;
						m_ffd[i][j] = NULL;
					}
				}

				m_regrouper = NULL;
				m_weightMapMesh = NULL;

				skirtGroup = "hip";
			}

			FigureInfo::~FigureInfo()
			{
				for(unsigned int i=0; i<3; i++)
				{
					for(unsigned int j=0; j<2; j++)
					{
						if(m_transformers[i][j] != NULL) delete m_transformers[i][j];
						if(m_ffd[i][j] != NULL) delete m_ffd[i][j];
					}
				}

				if(m_regrouper != NULL) delete m_regrouper;
				if(m_weightMapMesh != NULL) delete m_weightMapMesh;
			}

			ATC::Algorithms::Transformer* FigureInfo::getFromTransformer(bool hhf)
			{
				unsigned int m = mode(hhf);
				if(m_transformers[FIGURE_TYPE_FROM][m] == NULL)
				{
					m_transformers[FIGURE_TYPE_FROM][m] = new ATC::Algorithms::Transformer();
					m_transformers[FIGURE_TYPE_FROM][m]->unserialize(fromTransformerFileName(hhf));
				}

				return m_transformers[FIGURE_TYPE_FROM][m];
			}

			ATC::Algorithms::Transformer* FigureInfo::getToTransformer(unsigned int sourceFigureType, bool hhf)
			{
				unsigned int m = mode(hhf);
				if(m_transformers[sourceFigureType][m] == NULL)
				{
					m_transformers[sourceFigureType][m] = new ATC::Algorithms::Transformer();
					m_transformers[sourceFigureType][m]->unserialize(toTransformerFileName(sourceFigureType,hhf));
				}

				return m_transformers[sourceFigureType][m];
			}

			ATC::Geometry::Mesh* FigureInfo::getWeightMapMesh()
			{
				if(m_weightMapMesh == NULL)
				{
					m_weightMapMesh = new ATC::Geometry::Mesh();
					m_weightMapMesh->unserialize(weightMapMeshFileName());
				}

				return m_weightMapMesh;
			}

			std::string FigureInfo::getUCAdjustmentsFile()
			{
				return m_directory + "\\" + dir + "\\uc_defaults.txt";
			}

			ATC::Geometry::Operators::FFD* FigureInfo::getFromFFD(bool hhf)
			{
				unsigned int m = mode(hhf);
				if(m_ffd[FIGURE_TYPE_FROM][m] == NULL)
				{
					m_ffd[FIGURE_TYPE_FROM][m] = new ATC::Geometry::Operators::FFD();
					m_ffd[FIGURE_TYPE_FROM][m]->unserialize(fromFFDFileName(hhf));
				}

				return m_ffd[FIGURE_TYPE_FROM][m];
			}

			ATC::Geometry::Operators::FFD* FigureInfo::getToFFD(unsigned int sourceFigureType, bool hhf)
			{
				unsigned int m = mode(hhf);
				if(m_ffd[sourceFigureType][m] == NULL)
				{
					m_ffd[sourceFigureType][m] = new ATC::Geometry::Operators::FFD();
					m_ffd[sourceFigureType][m]->unserialize(toFFDFileName(sourceFigureType,hhf));
				}

				return m_ffd[sourceFigureType][m];
			}

			ATC::Poser::CrossDresser::Regrouper* FigureInfo::getRegrouper()
			{
				if(m_regrouper == NULL)
				{
					std::string figureDir = m_directory + "\\" + dir;
					std::string xd4GroupFileName = figureDir + "\\groups.dat";
					std::string xd4InnFileName = figureDir + "\\inn.dat";
					std::string xd3FileName = figureDir + "\\groups.txt";

					if(boost::filesystem::exists(xd4GroupFileName.c_str()))
					{
						LOG_DEBUG("XD4 regrouper");
						m_regrouper = dynamic_cast<Regrouper*>(new XD4_Regrouper(xd4GroupFileName,xd4InnFileName));
					}
					else
					{
						LOG_DEBUG("XD3 regrouper");
						XD3_Regrouper* regrouper = new XD3_Regrouper();
						regrouper->setFileName(xd3FileName);
						m_regrouper = dynamic_cast<Regrouper*>(regrouper);
					}
				}

				return m_regrouper;
			}

			std::map<std::string, float> FigureInfo::defaultAdjustmentValues(unsigned int sourceFigureType)
			{
				std::string type = sourceFigureType == FIGURE_TYPE_FEMALE ? "female" : "male";
				std::string fileName = m_directory + "\\" + dir + "\\" + type + "_adjustments.txt";

				std::ifstream inFile;
				inFile.open(fileName.c_str());

				std::map<std::string, float> values;
				while(inFile)
				{
					std::string valueLine, nameLine;
					std::getline(inFile,valueLine);
					std::getline(inFile,nameLine);
					if(valueLine.length() == 0) continue;
					values[nameLine] = ATC::String::fromString<float>(valueLine);
				}

				return values;
			}

			void FigureInfo::setDirectory(std::string dir)
			{
				m_directory = dir;
			}

			bool FigureInfo::isLicensed()
			{
				return boost::filesystem::exists(toFFDFileName(FIGURE_TYPE_FEMALE,true).c_str());
			}

			std::string FigureInfo::fromTransformerFileName(bool hhf)
			{
				return m_directory + "\\" + dir + "\\from" + ext(hhf,false);
			}

			std::string FigureInfo::toTransformerFileName(unsigned int sourceFigureType, bool hhf)
			{
				return sourceFigureType == FIGURE_TYPE_FEMALE
					? m_directory + "\\" + dir + "\\to_female" + ext(hhf,false)
					: m_directory + "\\" + dir + "\\to_male" + ext(hhf,false);
			}

			std::string FigureInfo::fromFFDFileName(bool hhf)
			{
				return m_directory + "\\" + dir + "\\from" + ext(hhf,true);
			}

			std::string FigureInfo::toFFDFileName(unsigned int sourceFigureType, bool hhf)
			{
				return sourceFigureType == FIGURE_TYPE_FEMALE
					? m_directory + "\\" + dir + "\\to_female" + ext(hhf,true)
					: m_directory + "\\" + dir + "\\to_male" + ext(hhf,true);
			}

			std::string FigureInfo::weightMapMeshFileName()
			{
				return m_directory + "\\" + dir + "\\weightmap.dat";
			}

			unsigned int FigureInfo::mode(bool hhf)
			{
				return hhf ? MODE_HHF : MODE_NO_HHF;
			}

			std::string FigureInfo::ext(bool hhf, bool ffd)
			{
				std::string ext = ffd ? "_ffd.dat" : ".dat";
				return hhf ? std::string("_full") + ext : std::string("_noHHF") + ext;
			}
		
			bool FigureInfo::useWeightmapFigure(std::string figureName)
			{
				return wmFigureName != "" && wmFigureName == figureName;
			}
		}
	}
}
