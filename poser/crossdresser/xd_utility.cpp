#include "utility.hpp"
#include "atc/atc.hpp"
#include "atc/file.hpp"
#include "atc/logging.hpp"

#include "atc/poser/crossdresser/xd4_regrouper.hpp"

#include <string>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			std::auto_ptr<ATC::Geometry::Mesh> regroup(ATC::Geometry::Mesh* object, std::string groupingFileName, bool useSkirt)
			{
				ATC::Poser::CrossDresser::XD4_Regrouper regrouper(groupingFileName);
				regrouper.allowSideSwaps(false);
				regrouper.useSkirt(useSkirt);
				regrouper.regroupFingers(false);
				return regrouper.regroup(object);
			}

			std::auto_ptr<ATC::Poser::Nodes::RootNode> createCr2File(
				ATC::Poser::Nodes::RootNode* templateCr2File,
				ATC::Poser::Nodes::RootNode* sourceCr2File,
				std::string target,
				std::string objFileName,
				bool removeHHF,
				bool removeFalloffs,
				std::set<std::string> falloffBones,
				bool removeBones,
				std::set<std::string> bonesToRemove,
				bool useSkirt,
				bool relativePaths
			)
			{
				//Load cr2 file
				LOG_DEBUG("Loading CR2 file template");
				std::auto_ptr<ATC::Poser::Nodes::RootNode> targetCr2;				
				if(templateCr2File == NULL)
				{
					LOG_DEBUG("  No template cr2 file given, loading default");
					targetCr2 = targetCr2File(target);
				}
				else
				{
					LOG_DEBUG("  Using custom template");
					targetCr2.reset(templateCr2File);
				}

				//Copy name from source cr2 file
				LOG_DEBUG("Copying name from source cr2 file");
				if(sourceCr2File->figureNode() != NULL && sourceCr2File->figureNode()->find("name") != NULL)
				{
					targetCr2->figureNode()->find("name")->name(sourceCr2File->figureNode()->find("name")->name());
				}

				//Set new geometry path
				LOG_DEBUG("Setting geometry path");
				if(relativePaths) objFileName = ATC::Poser::relativePath(objFileName);
				targetCr2->geomPath(objFileName);

				//Remove head, hands, and feet
				if(removeHHF)
				{
					LOG_DEBUG("Removing hhf");
					targetCr2->deleteBone("head");
					targetCr2->deleteBone("rHand");
					targetCr2->deleteBone("lHand");
				}

				//Remove falloff zones
				if(removeFalloffs)
				{
					LOG_DEBUG("Removing falloff zones");
					FOREACH(falloffBones,bone)
					{
						Poser::removeFalloffs(targetCr2.get(),*bone);
					}
				}

				//Remove bones
				if(removeBones)
				{
					LOG_DEBUG("Removing bones");
					FOREACH(bonesToRemove,bone)
					{
						targetCr2->deleteBone(*bone);
					}
				}

				//Remove skirt or leg bones
				if(useSkirt)
				{
					LOG_DEBUG("Removing leg bones");
					targetCr2->deleteBones("thigh");
					targetCr2->deleteBones("buttock");
					targetCr2->deleteBones("leg");
				}
				else
				{
					LOG_DEBUG("Removing skirt bones");
					targetCr2->deleteBones("skirt");
				}

				return targetCr2;
			}

			std::string figureDirectory()
			{
				return ATC::File::fullPath("figures");
			}

			std::string morphDirectory()
			{
				return ATC::File::fullPath("morphs");
			}

			FigureList& getFigures()
			{
				static FigureList figures;

				if(figures.size() == 0) figures.load(figureDirectory());

				return figures;
			}

			std::auto_ptr<ATC::Poser::Nodes::RootNode> targetCr2File(std::string target)
			{
				std::string fileName = figureDirectory() + "\\" + getFigures().byName(target)->dir + "\\template.cr2";
				
				std::auto_ptr<ATC::Poser::Nodes::RootNode> cr2File(new ATC::Poser::Nodes::RootNode());
				cr2File->loadFromFile(fileName);

				return cr2File;
			}
		}
	}
}
