#include "morpher.hpp"

#include "atc/logging.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"
#include "atc/poser/poser_utility.hpp"
#include "atc/poser/crossdresser/utility.hpp"
#include "atc/string.hpp"
#include "atc/concurrency/status.hpp"

#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			std::string Morpher::Id::description()
			{
				return figure + " : " + package + " : " + morph;
			}

			Morpher::Morpher()
			{
				//Get figure and package info
				LOG_INFO("Getting figure that have morphs");
				std::set<std::string> figures = ATC::File::fileList(morphDirectory(),ATC::File::ShowDirectories);
				FOREACH(figures,figure)
				{
					std::string figureName = *figure;
					LOG_INFO("Getting packages for " + figureName);
					std::string figureDir = morphDirectory() + "\\" + figureName;
					std::set<std::string> packages = ATC::File::fileList(figureDir,ATC::File::ShowDirectories);
					FOREACH(packages,package)
					{
						std::string packageName = *package;
						LOG_INFO("    Processing morph names for package " + packageName);
						std::string packageDir = figureDir + "\\" + packageName;
						std::string manifestFileName = packageDir + "\\morphs.txt";

						//Parse data file
						std::ifstream inFile;
						inFile.open(manifestFileName.c_str());

						while(inFile)
						{
							std::string line;
							std::getline(inFile,line);
							LOG_INFO("        " + line);
							if(line.length() == 0) continue;

							std::vector<std::string> parts = ATC::String::explode(":",line);

							if(parts[0].length() == 0) continue;

							Morpher::MorphData data;
							data.name = parts[0];
							data.type = parts[1];
							data.algorithm = parts[2];

							m_info[figureName][packageName][data.name] = data;
						}
						LOG_INFO("    done");
					}
					LOG_INFO("done");
				}
				LOG_INFO("Done creating morpher");
			}

			Morpher::~Morpher()
			{
				FOREACH(m_morphs,figureIter)
				{
					Morpher::MorphPackageList packages = figureIter->second;
					FOREACH(packages,packageIter)
					{
						Morpher::MorphList morphs = packageIter->second;
						FOREACH(morphs,morph)
						{
							delete morph->second;
						}
					}
				}
			}

			void Morpher::addMorph(
				Id id,
				ATC::Geometry::Mesh* baseObj,
				ATC::Geometry::Mesh* morphObj,
				std::string baseFigure,
				std::string algorithm,
				unsigned int xRes,
				unsigned int yRes,
				unsigned int zRes,
				ATC::Math::Vector min,
				ATC::Math::Vector max
			)
			{
				//Create morph
				LOG_INFO("Creating morph");
				std::auto_ptr<Morph> morph(_createMorph(id.figure, algorithm));

				LOG_INFO("Setting morph options");
				ATC::Poser::MorphOptions options = morph->options();
				options.fbm = true;
				morph->options(options);

				LOG_INFO("Setting FFD resolution");
				morph->setResolution(xRes, yRes, zRes, min, max);
				LOG_INFO("Setting base figure: " + baseFigure);
				morph->setBaseFigure(baseFigure);
				LOG_INFO("Setting objects");
				morph->setObjects(baseObj, morphObj);
				LOG_INFO("Saving new morph");
				morph->save(_morphFileName(id));
			}

			bool Morpher::loadPackage(std::string figure, std::string package)
			{
				return _loadMorphs(figure,package);
			}

			std::string Morpher::packageDir(std::string figure, std::string package)
			{
				return morphDirectory() + "\\" + figure + "\\" + package;
			}

			std::string Morpher::_morphFileName(Id id)
			{
				return id.altFileName.length() > 0
					? id.altFileName
					: packageDir(id.figure,id.package) + "\\" + id.morph + ".dat";
			}

			void Morpher::apply(ATC::Geometry::Mesh* mesh, Morpher::Id id, Morph::Options options)
			{
				if(options.value == 0.0f) return;

				Morph* morph = getMorph(id);
				morph->id(id.morph);
				std::auto_ptr<ATC::Geometry::Mesh> morphedMesh = morph->morph(mesh,options);
				
				for(unsigned int i=0; i<mesh->vertices().size(); i++)
				{
					ATC::Math::Vector newLoc = morphedMesh->vertex(i)->location();
					ATC::Math::Vector oldLoc = mesh->vertex(i)->location();

					newLoc = oldLoc + options.value * (newLoc - oldLoc);

					mesh->vertex(i)->location(newLoc);
				}
			}

			void Morpher::apply(ATC::Poser::Nodes::RootNode* cr2File, ATC::Geometry::Mesh* baseMesh, Morpher::Id id, Morph::Options options)
			{
				LOG_INFO("Adding morph: " + id.morph);
				PUSH_STATUS();
				SET_STATUS("Adding morph: " + id.morph);
				Morph* morph = getMorph(id);
				morph->id(id.morph);
				std::auto_ptr<ATC::Geometry::Mesh> morphedMesh = morph->morph(baseMesh,options);

				ATC::Poser::addMorph(id.morph,cr2File,baseMesh,morphedMesh.get(),morph->options());
				POP_STATUS();
			}

			Morph* Morpher::getMorph(Morpher::Id id)
			{
				if(!_morphLoaded(id))
				{
					_loadMorph(id);
				}

				return m_morphs[id.figure][id.package][id.morph];
			}

			bool Morpher::_morphLoaded(Morpher::Id id)
			{
				if(m_morphs.find(id.figure) == m_morphs.end()) return false;
				if(m_morphs[id.figure].find(id.package) == m_morphs[id.figure].end()) return false;
				return m_morphs[id.figure][id.package].find(id.morph) != m_morphs[id.figure][id.package].end();
			}

			std::set<std::string> Morpher::getPackageNames(std::string figure)
			{
				std::set<std::string> names;

				if(figure.length() == 0)
				{
					std::set<std::string> figures = getFigureNames();
					FOREACH(figures,figureName)
					{
						if((*figureName).length() == 0) continue;
						std::set<std::string> newNames = getPackageNames(*figureName);
						names.insert(newNames.begin(),newNames.end());
					}
				}
				else
				{
					Morpher::FigureInfo info = m_info[figure];
					FOREACH(info,iter)
					{
						if(iter->first == "_Int Female_" || iter->first == "_Int Male_") continue;
						names.insert(iter->first);
					}
				}

				return names;
			}

			std::set<std::string> Morpher::getFigureNames()
			{
				std::set<std::string> names;

				FOREACH(m_info,iter)
				{
					names.insert(iter->first);
				}

				return names;
			}

			std::set<std::string> Morpher::getMorphNames(std::string figure, std::string package)
			{
				Morpher::IdList ids = getMorphIds(figure, package);

				std::set<std::string> names;
				FOREACH(ids,id)
				{
					names.insert((*id).morph);
				}

				return names;
			}

			Morpher::IdList Morpher::getMorphIds(std::string figure, std::string package)
			{
				if(package.length() > 0)
				{
					Morpher::IdList ids;

					Morpher::PackageInfo info = m_info[figure][package];
					FOREACH(info,iter)
					{
						Morpher::MorphData data = iter->second;
						Morpher::Id id;
						id.figure = figure;
						id.package = package;
						id.morph = data.name;
						ids.push_back(id);
					}

					return ids;
				}
				else if(figure.length() > 0)
				{
					Morpher::IdList ids;

					Morpher::FigureInfo info = m_info[figure];
					FOREACH(info,iter)
					{
						Morpher::IdList newIds = getMorphIds(figure,iter->first);
						ids.insert(ids.end(),newIds.begin(),newIds.end());
					}

					return ids;
				}
				else
				{
					Morpher::IdList ids;

					FOREACH(m_info,iter)
					{
						Morpher::IdList newIds = getMorphIds(iter->first);
						ids.insert(ids.end(),newIds.begin(),newIds.end());
					}

					return ids;
				}
			}

			bool Morpher::_loadMorphs(std::string figure, std::string package)
			{
				Morpher::PackageInfo info = m_info[figure][package];

				FOREACH(info,iter)
				{
					Morpher::MorphData data = iter->second;

					LOG_INFO("Loading morphs: " + data.name);

					Morpher::Id id;
					id.figure = figure;
					id.package = package;
					id.morph = data.name;
					if(!_loadMorph(id)) return false;
				}

				return true;
			}

			bool Morpher::_loadMorph(Morpher::Id id)
			{
				Morpher::MorphData data = m_info[id.figure][id.package][id.morph];

				CrossDresser::Morph* morph = _createMorph(data.type, data.algorithm);

				if(!morph->load(_morphFileName(id)))
				{
					delete morph;
					return false;
				}

				m_morphs[id.figure][id.package][id.morph] = morph;

				return true;
			}

			Morph* Morpher::_createMorph(std::string figure, std::string algorithm)
			{
				if(figure == "Universal") figure = "U";

				if(figure == "U" && algorithm == "N") return dynamic_cast<CrossDresser::Morph*>(new UniversalNNMorph());
				else if(figure == "U" && algorithm == "F") return dynamic_cast<CrossDresser::Morph*>(new UniversalFFDMorph());
				else return dynamic_cast<CrossDresser::Morph*>(new FigureMorph(algorithm));
			}
		}
	}
}