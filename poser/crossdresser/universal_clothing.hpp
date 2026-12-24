#ifndef ATC_POSER_UNIV_CLOTHING_H
#define ATC_POSER_UNIV_CLOTHING_H

#include "atc/geometry.hpp"
#include "atc/poser.hpp"
#include "atc/logging.hpp"
#include "atc/poser/crossdresser/transformer.hpp"
#include "atc/poser/crossdresser/morpher.hpp"

#include "boost/ptr_container/ptr_map.hpp"

#include <string>
#include <map>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			namespace UniversalClothing
			{
				class Options
				{
					public:
						Options();

						void loadOptions(std::string dirName);
						void loadOptionsFromFile(std::string fileName);
						void loadFigureAdjustments(std::string toFigure);

						std::map<std::string, float> adjustmentValues;
						std::map<std::string, std::string> nodeAdjustments;
						
						std::set<std::string> rigidMaterials;
						std::set<std::string> morphsToTransfer;
						std::set<std::string> fixMorphs;
						std::set<std::string> figureMorphs;
						std::set<std::string> adjustmentExclusions;
						std::set<std::string> groupsToRemove;
						std::set<std::string> regroupingExclusions;
						
						std::string fromFigure;
						std::string inputGeomFile;
						std::string inputCr2File;
						std::string vendor;
						std::string displayName;
						std::string dirName;

						bool isPureUniversal;
						bool includeHHF;
						bool regroup;
						bool useSkirt;
						bool addSkirtHandles;
						bool useLegacyAlgorithm;
						bool forceRebuild;

					private:
						std::set<std::string> _loadStringList(std::string list);
				};

				struct NoSourceCr2Exception{};
				Transformer::Result extract(
					std::string scriptDir,
					std::string ucDirName,
					std::string targetFigure,
					std::shared_ptr<Morpher> morpher = std::shared_ptr<Morpher>(),
					bool addFixMorphs = false,
					bool transferMorphs = false,
					bool useConversionAdjustments = false
				);
			}
		}
	}
}

#endif
