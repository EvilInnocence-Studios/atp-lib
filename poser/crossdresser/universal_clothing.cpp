#include "universal_clothing.hpp"

#include "atc/string.hpp"
#include "atc/atc.hpp"
#include "atc/poser/crossdresser/morpher.hpp"
#include "atc/poser.hpp"
#include "atc/poser/crossdresser/figure_list.hpp"
#include "atc/poser/crossdresser/figure_info.hpp"
#include "atc/poser/crossdresser/utility.hpp"
#include "atc/file.hpp"

#include <iostream>
#include <fstream>
#include <errno.h>

#include "boost\filesystem.hpp"
#include "boost\assign.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			namespace UniversalClothing
			{
				Options::Options()
				{
					fromFigure = "V3";
					isPureUniversal = true;
					includeHHF = true;
					useSkirt = false;
					regroup = true;
					forceRebuild = false;
					useLegacyAlgorithm = false;
					addSkirtHandles = false;
					inputGeomFile = "object.dat";
					inputCr2File = "base.cr2";
				}

				void Options::loadOptions(std::string dirName)
				{
					this->dirName = dirName;
					loadOptionsFromFile(dirName + "\\options.txt");
				}

				void Options::loadOptionsFromFile(std::string fileName)
				{
					//Load basic options
					std::ifstream inFile;
					inFile.open(fileName.c_str());
					LOG_INFO(fileName);
					LOG_INFO(::strerror(errno));
					while(inFile)
					{
						std::string line;
						std::getline(inFile,line);
						if(ATC::String::trim(line).length() == 0 || line[0] == '#') continue;
						std::vector<std::string> parts = ATC::String::explode("=",line);
						std::string parmName = ATC::String::trim(parts[0]);
						std::string parmValue = ATC::String::trim(parts[1]);
						if(parmName == "adjustmentExclusions") adjustmentExclusions = _loadStringList(parmValue);
						if(parmName == "displayName") displayName = parmValue;
						if(parmName == "fixMorphs") fixMorphs = _loadStringList(parmValue);
						if(parmName == "forceRebuild") forceRebuild = parmValue == "true";
						if(parmName == "from") fromFigure = parmValue;
						if(parmName == "includeHHF") includeHHF = parmValue == "true";
						if(parmName == "inputCr2File") inputCr2File = parmValue;
						if(parmName == "inputGeomFile") inputGeomFile = parmValue;
						if(parmName == "isPureUniversal") isPureUniversal = parmValue == "true";
						if(parmName == "morphsToTransfer")  morphsToTransfer = _loadStringList(parmValue);
						if(parmName == "regroup") regroup = parmValue == "true";
						if(parmName == "regroupingExclusions") regroupingExclusions = _loadStringList(parmValue);
						if(parmName == "removeGroups") groupsToRemove = _loadStringList(parmValue);
						if(parmName == "rigidMaterials") rigidMaterials = _loadStringList(parmValue);
						if(parmName == "useLegacyAlgorithm") useLegacyAlgorithm = parmValue == "true";
						if(parmName == "useSkirt") useSkirt = parmValue == "true";
						if(parmName == "addSkirtHandles") addSkirtHandles = parmValue == "true";
						if(parmName == "figureMorphs") figureMorphs = _loadStringList(parmValue);
					}
					inFile.close();
					inFile.clear();
				}

				void Options::loadFigureAdjustments(std::string toFigure)
				{
					std::string fileName = dirName + "\\" + toFigure + ".txt";
					if(!boost::filesystem::exists(fileName.c_str()))
					{
						fileName = ATC::Poser::CrossDresser::getFigures().byName(toFigure)->getUCAdjustmentsFile();
					}

					//Load option overrides
					loadOptionsFromFile(fileName);

					//Get possible options
					std::set<std::string> options;
					boost::assign::insert(options)
						("adjustmentExclusions")
						("displayName")
						("fixMorphs")
						("forceRebuild")
						("from")
						("includeHHF")
						("inputCr2File")
						("inputGeomFile")
						("isPureUniversal")
						("morphsToTransfer")
						("regroup")
						("regroupingExclusions")
						("removeGroups")
						("rigidMaterials")
						("useLegacyAlgorithm")
						("useSkirt")
						("addSkirtHandles")
						("figureMorphs");

					//Load adjustment morph values
					std::ifstream inFile;
					inFile.open(fileName.c_str());
					while(inFile)
					{
						std::string line;
						std::getline(inFile,line);
						if(line.length() == 0) continue;

						if(line.find("=>") != std::string::npos)
						{
							std::vector<std::string> parts = ATC::String::explode("=>",line);
							nodeAdjustments[ATC::String::trim(parts[0])] = ATC::String::trim(parts[1]);
						}
						else
						{
							std::vector<std::string> parts = ATC::String::explode("=",line);

							std::string morphName = ATC::String::trim(parts[0]);
							if(options.find(morphName) != options.end()) continue;

							float value = ATC::String::fromString<float>(parts[1]);
							if(value > 0.0001f && adjustmentExclusions.find(morphName) == adjustmentExclusions.end())
							{
								adjustmentValues[morphName] = value;
							}
						}
					}
					inFile.close();
					inFile.clear();

					//Load figure morphs
				}

				std::set<std::string> Options::_loadStringList(std::string list)
				{
					std::set<std::string> items;
					std::vector<std::string> parts = ATC::String::explode(",", list);
					FOREACH(parts, item)
					{
						items.insert(ATC::String::trim(*item));
					}

					return items;
				}

				Transformer::Result extract(
					std::string scriptDir,
					std::string ucDirName,
					std::string targetFigure,
					std::shared_ptr<Morpher> morpher,
					bool addFixMorphs,
					bool transferMorphs,
					bool useConversionAdjustments)
				{
					//Load options
					LOG_DEBUG("Loading options");
					Options uOptions;
					uOptions.loadOptions(ucDirName);
					uOptions.loadFigureAdjustments(targetFigure);
				
					//Allocate original clothing
					std::auto_ptr<ATC::Geometry::Mesh> baseObject;
					std::auto_ptr<ATC::Poser::Nodes::RootNode> baseCr2File;

					//Set fileNames
					std::string objFileName, cr2FileName;
					switch(uOptions.isPureUniversal)
					{
						case true:
							//Load base cr2
							LOG_INFO("Loading cr2 file");
							cr2FileName = ucDirName + "\\" + uOptions.inputCr2File;
							if(!boost::filesystem::exists(cr2FileName.c_str())) throw NoSourceCr2Exception();
							baseCr2File.reset(new ATC::Poser::Nodes::RootNode());
							LOG_DEBUG(cr2FileName);
							baseCr2File->loadFromFile(cr2FileName);

							//Load base object
							LOG_INFO("Loading object");
							objFileName = ucDirName + "\\" + uOptions.inputGeomFile;
							baseObject.reset(new ATC::Geometry::Mesh());
							LOG_DEBUG(objFileName);
							baseObject->unserialize(objFileName);
							break;

						case false:
							//Load base cr2
							LOG_INFO("Loading cr2 file");
							cr2FileName = scriptDir + "\\" + uOptions.inputCr2File;
							if(!boost::filesystem::exists(cr2FileName.c_str())) throw NoSourceCr2Exception();
							baseCr2File.reset(new ATC::Poser::Nodes::RootNode());
							LOG_DEBUG(cr2FileName);
							baseCr2File->loadFromFile(cr2FileName);

							//Load base object
							LOG_INFO("Loading object");
							objFileName = ATC::Poser::getFullPath(baseCr2File->geomPath(), ATC::Poser::getRuntimeRoot(scriptDir));
							LOG_DEBUG(objFileName);
							baseObject = ATC::Geometry::File::Wavefront::load(objFileName);
							break;
					}

					//Remove selected groups
					LOG_DEBUG("Removing selected groups");
					FOREACH(uOptions.groupsToRemove, group)
					{
						ATC::Geometry::Group* bone = baseObject->group(*group);
						if(bone == NULL) continue;
						//bone->
					}

					//Create transformer
					LOG_INFO("Creating transformer");
					Transformer transformer;
					Transformer::Options tOptions;
					tOptions.addAdjustments = useConversionAdjustments;
					tOptions.adjustmentValues = uOptions.adjustmentValues;
					tOptions.allMaterials = baseCr2File->figureNode()->materialNames();
					tOptions.clothingFileName = cr2FileName;
					tOptions.conformToRigidGroups = true;
					tOptions.cr2FileName = cr2FileName;
					tOptions.from = uOptions.fromFigure;
					tOptions.includeHHF = uOptions.includeHHF;
					tOptions.objFileName = objFileName;
					tOptions.rigidMaterials = uOptions.rigidMaterials;
					tOptions.saveCr2File = false;
					tOptions.saveObject = false;
					tOptions.to = targetFigure;
					tOptions.useRigidGroups = true;
					tOptions.useSkirt = uOptions.useSkirt;
					tOptions.addSkirtHandles = uOptions.addSkirtHandles;
					tOptions.skirtHandlesPath = ATC::File::fullPath("figures\\skirt_bones.obj");
					tOptions.regroup = uOptions.regroup;
					tOptions.regroupingExclusions = uOptions.regroupingExclusions;
					tOptions.transferMorphs = transferMorphs;
					tOptions.morphs = uOptions.morphsToTransfer;
					tOptions.addFixMorphs = addFixMorphs;
					tOptions.fixMorphs = uOptions.fixMorphs;
					tOptions.useNewAlgorithm = !uOptions.useLegacyAlgorithm;
					tOptions.weld = transferMorphs;
					transformer.options(tOptions);

					//Create morpher
					if(morpher.get() == NULL) morpher.reset(new Morpher());
					transformer.setMorpher(morpher.get());

					//Get cr2 file (use customized if exists, otherwise standard)
					ATC::Poser::Nodes::RootNode* targetCr2File = NULL;
					std::string targetCr2FileName = ucDirName + "\\" + targetFigure + ".cr2";
					LOG_DEBUG("Loading target cr2 file");
					if(boost::filesystem::exists(targetCr2FileName))
					{
						targetCr2File = new ATC::Poser::Nodes::RootNode();
						targetCr2File->loadFromFile(targetCr2FileName);
					}

					//Convert object to target figure
					LOG_INFO("Transforming clothing");
					Transformer::Result result = transformer.convert(baseObject.get(), baseCr2File.get(), targetCr2File);

					//Add cr2 node adjustments
					LOG_DEBUG("Adding cr2 node adjustments");
					FOREACH(uOptions.nodeAdjustments, adjustment)
					{
						std::string path = adjustment->first;
						std::string newValue = adjustment->second;

						result.cr2Node->findPath(path).name(newValue);
					}

					//Add figure morphs
					ATC::Poser::CrossDresser::Morph::Options morphOptions;
					morphOptions.conformToRigid = true;
					morphOptions.rigidMats = uOptions.rigidMaterials;
					morphOptions.target = targetFigure;
					morphOptions.value = 1.0f;
					LOG_DEBUG("Adding figure morphs");
					FOREACH(uOptions.figureMorphs, morphName)
					{
						std::vector<std::string> morphParts = ATC::String::explode("#", *morphName);

						ATC::Poser::CrossDresser::Morpher::Id morphId;
						morphId.figure = targetFigure;
						morphId.package = morphParts[0];
						morphId.morph = morphParts[1];
						LOG_DEBUG("Adding morph " + morphId.morph);
						morpher->apply(result.cr2Node.get(), result.object.get(), morphId, morphOptions);
					}

					return result;
				}
			}
		}
	}
}