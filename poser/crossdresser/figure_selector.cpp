#include "figure_selector.hpp"

#include "atc/logging.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"
#include "atc/poser/crossdresser/utility.hpp"

#include <map>
#include <iostream>
#include <fstream>

#include <boost/filesystem.hpp>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			void FigureSelector::processFigures(std::string rootDir)
			{
				std::set<std::string> dirList = ATC::File::fileList(rootDir,ATC::File::ShowDirectories);

				FigureList& figures = getFigures();

				FOREACH(dirList,dir)
				{
					std::string figure = *dir;
					LOG_INFO("Processing figure list: " + figure);
					if(!figures[figure]->autoSelect) continue;

					std::string cr2FileName = rootDir + "\\" + figure + "\\template.cr2";

					LOG_DEBUG("  Checking for template");
					if(!boost::filesystem::exists(cr2FileName.c_str())) continue;

					LOG_DEBUG("  Creating new cr2 file");
					std::auto_ptr<ATC::Poser::Nodes::RootNode> cr2File;
					cr2File.reset(new ATC::Poser::Nodes::RootNode());

					LOG_DEBUG("  Loading cr2 file");
					cr2File->loadFromFile(cr2FileName);

					LOG_DEBUG("  Adding figure to list");
					addFigure(figure, cr2File.get());
				}
			}

			void FigureSelector::addFigure(std::string figure, ATC::Poser::Nodes::RootNode* cr2File)
			{
				ATC::Poser::ActorList actors = cr2File->actors();

				FOREACH(actors,actorIter)
				{
					ATC::Poser::Nodes::ActorNode* actor = actorIter->second;
					ATC::Math::Vector origin = actor->origin();
					ATC::Math::Vector endPoint = actor->endPoint();

					m_figures[origin.toString()].insert(figure);
					m_figures[endPoint.toString()].insert(figure);
				}
			}

			std::string FigureSelector::selectFigure(ATC::Poser::Nodes::RootNode* clothing)
			{
				std::map<std::string, unsigned int> figureCounts;

				ATC::Poser::ActorList actors = clothing->actors();

				FOREACH(actors,actorIter)
				{
					ATC::Poser::Nodes::ActorNode* actor = actorIter->second;
					std::string origin = actor->origin().toString();
					std::string endPoint = actor->endPoint().toString();

					std::set<std::string> figures = m_figures[origin];
					FOREACH(figures,figure)
					{
						if(figureCounts.find(*figure) == figureCounts.end()) figureCounts[*figure] = 0;
						figureCounts[*figure]++;
					}

					figures = m_figures[endPoint];
					FOREACH(figures,figure)
					{
						if(figureCounts.find(*figure) == figureCounts.end()) figureCounts[*figure] = 0;
						figureCounts[*figure]++;
					}
				}

				unsigned int max = 0;
				std::string bestFigure;
				FOREACH(figureCounts,iter)
				{
					std::string curFigure = iter->first;
					unsigned int count = iter->second;
					if(count >= max)
					{
						max = count;
						bestFigure = curFigure;
					}
				}

				return bestFigure;
			}

			void FigureSelector::serialize(std::string fileName)
			{
				std::ofstream outFile;
				outFile.open(fileName.c_str(),std::ios::binary);
				boost::archive::binary_oarchive archive(outFile);
				archive << *this;
				outFile.close();
			}

			void FigureSelector::unserialize(std::string fileName)
			{
				std::ifstream inFile;
				inFile.open(fileName.c_str(),std::ios::binary);
				boost::archive::binary_iarchive archive(inFile);
				archive >> *this;
				inFile.close();
			}
		}
	}
}