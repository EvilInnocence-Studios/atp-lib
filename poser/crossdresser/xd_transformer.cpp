#include "transformer.hpp"
#include "atc/poser/crossdresser/utility.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"
#include "atc/file.hpp"
#include "atc/geometry/operators/transformer.hpp"
#include "atc/geometry/operators/rigid_morpher.hpp"
#include "atc/logging.hpp"
#include "atc/concurrency/status.hpp"

#include "boost/thread.hpp"

#include <stdio.h>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			Transformer::Options::Options()
			{
				//Figure options
				from = "";
				to = "";

				//Basic options
				useNewAlgorithm = true;
				regroup = true;
				useSkirt = false;
				copyMaterials = true;
				includeHHF = true;
				weld = false;
				perturb = false;
				perturbValue = 0.00001f;
				relativePaths = false;

				//Skirts
				addSkirtHandles = false;
				skirtHandlesPath = "";

				//Falloff zone removal
				removeFalloffs = false;

				//Morphs transferral
				transferMorphs = false;

				//Rigid groups
				useRigidGroups = false;
				conformToRigidGroups = false;

				//Fix morphs
				addFixMorphs = false;
				addAdjustments = false;

				//Bone Removal
				removeBones = false;

				//Saving options
				saveObject = true;
				objFileName = "";
				saveCr2File = true;
				cr2FileName = "";
			}

			Transformer::Options::~Options()
			{
			}

			std::string Transformer::Options::toString()
			{
				std::string text;

				text = text + "Transformer Options\n";
				text = text + "{\n";
				text = text + "\n\t                 from: " + from;
				text = text + "\n\t                   to: " + to;
				text = text + "\n\t      useNewAlgorithm: " + (useNewAlgorithm ? "true" : "false");
				text = text + "\n\t              regroup: " + (regroup ? "true" : "false");
				text = text + "\n\t             useSkirt: " + (useSkirt ? "true" : "false");
				text = text + "\n\t        copyMaterials: " + (copyMaterials ? "true" : "false");
				text = text + "\n\t           includeHHF: " + (includeHHF ? "true" : "false");
				text = text + "\n\t                 weld: " + (weld ? "true" : "false");
				text = text + "\n\t              perturb: " + (perturb ? "true" : "false");
				text = text + "\n\t        relativePaths: " + (relativePaths ? "true" : "false");
				text = text + "\n\t         perturbValue: " + ATC::String::toString<>(perturbValue);
				text = text + "\n\t      addSkirtHandles: " + (addSkirtHandles ? "true" : "false");
				text = text + "\n\t       removeFalloffs: " + (removeFalloffs ? "true" : "false");
				text = text + "\n\t       transferMorphs: " + (transferMorphs ? "true" : "false");
				text = text + "\n\t       useRigidGroups: " + (useRigidGroups ? "true" : "false");
				text = text + "\n\t conformToRigidGroups: " + (conformToRigidGroups ? "true" : "false");
				text = text + "\n\t         addFixMorphs: " + (addFixMorphs ? "true" : "false");
				text = text + "\n\t          removeBones: " + (removeBones ? "true" : "false");
				text = text + "\n\t       addAdjustments: " + (addAdjustments ? "true" : "false");
				text = text + "\n\t           saveObject: " + (saveObject ? "true" : "false");
				text = text + "\n\t     object file name: " + objFileName;
				text = text + "\n\t              saveCr2: " + (saveCr2File ? "true" : "false");
				text = text + "\n\t        cr2 file name: " + cr2FileName;
				text = text + "\n\tregrouping exclusions: " + ATC::String::implode(", ", regroupingExclusions);
				text = text + "\n\t           fix morphs: " + ATC::String::implode(", ", fixMorphs);
				text = text + "\n\t      rigid materials: " + ATC::String::implode(", ", rigidMaterials);
				text = text + "\n\t   morphs to transfer: " + ATC::String::implode(", ", morphs);
				text = text + "\n}";

				return text;
			}

			Transformer::Transformer()
			{
			}

			Transformer::~Transformer()
			{
			}

			void Transformer::setMorpher(ATC::Poser::CrossDresser::Morpher* morpher)
			{
				m_morpher = morpher;
			}

			void Transformer::from(std::string figure)
			{
				try {
					m_from = figure;

					if(figure == "Intermediate Female" || figure == "Intermediate Male") return;

					FigureInfo* info = getFigures().byName(figure);

					m_fromFFDFull = info->getFromFFD(true);
					m_fromFFDNoHHF = info->getFromFFD(false);

					m_fromNNFull = info->getFromTransformer(true);
					m_fromNNNoHHF = info->getFromTransformer(false);
				}
				catch(...) {
					LOG_ERROR("Exception thrown when getting from transform for figure " + figure);
				}
			}

			std::string Transformer::from()
			{
				return m_from;
			}

			void Transformer::to(std::string figure)
			{
				try {
					m_to = figure;

					FigureInfo* info = getFigures().byName(figure);
					unsigned int figureType = getFigures().byName(m_from)->figureType;

					m_toFFDFull = info->getToFFD(figureType,true);
					m_toFFDNoHHF = info->getToFFD(figureType,false);

					m_toNNFull = info->getToTransformer(figureType,true);
					m_toNNNoHHF = info->getToTransformer(figureType,false);
				}
				catch(...) {
					LOG_ERROR("Exception thrown when getting to transform for figure " + figure);
				}
			}

			std::string Transformer::to()
			{
				return m_to;
			}

			void Transformer::options(Options o)
			{
				m_options = o;
			}

			Transformer::Options Transformer::options()
			{
				return m_options;
			}

			ATC::Poser::CrossDresser::Regrouper* Transformer::regrouper()
			{
				return getFigures().byName(m_to)->getRegrouper();
			}

			void Transformer::convertAsync()
			{
				convert();
			}

			Transformer::Result Transformer::convert()
			{
				PUSH_STATUS();
				SET_STATUS("Converting clothing");

				LOG_INFO("Searching for object");
				std::string clothingObjFileName = ATC::Poser::getFullPath(m_options.cr2File->geomPath(),m_options.runtimeRoot);
				LOG_DEBUG("  Original file name: " + clothingObjFileName);
				clothingObjFileName = ATC::Poser::findFile(clothingObjFileName,m_options.runtimeDirectories);
				LOG_DEBUG("  Final file name: " + clothingObjFileName);

				LOG_INFO("Loading object");
				std::auto_ptr<ATC::Geometry::Mesh> clothingObject;
				try{
					clothingObject = ATC::Geometry::File::Wavefront::load(clothingObjFileName);
					if(clothingObject.get() == NULL)
					{
						POP_STATUS();
						return Transformer::Result();
					}
				}
				catch(...)
				{
					LOG_ERROR("  Unknown error loading clothing");
					POP_STATUS();
					return Transformer::Result();
				}

				Transformer::Result r;
				
				try {
					r = convert(clothingObject.get(),m_options.cr2File.get());
				}
				catch(...) {
					LOG_ERROR("  Unknown error while converting clothing.");
				}

				POP_STATUS();
				return r;
			}

			Transformer::Result Transformer::convert(ATC::Geometry::Mesh* object, ATC::Poser::Nodes::RootNode* cr2Node, ATC::Poser::Nodes::RootNode* targetCr2File)
			{
				//Set figure options
				LOG_INFO("Loading figure transforms");
				PUSH_STATUS();
				SET_STATUS("Loading figure transforms");
				if(m_options.from.length() > 0) from(m_options.from);
				if(m_options.to.length() > 0) to(m_options.to);

				//Clear old regrouping information
				m_groups.clear();

				//Initialize transformer
				LOG_INFO("Transforming clothing");
				SET_STATUS("Transforming clothing");
				std::auto_ptr<ATC::Geometry::Mesh> newMesh = transformObject(object);

				//Save object
				if(m_options.saveObject)
				{
					LOG_INFO(std::string("Saving object") + m_options.objFileName);
					SET_STATUS("Saving object");
					try{
						ATC::File::createDirectory(m_options.objFileName);
					}
					catch(...)
					{
						LOG_ERROR("  Unknown error creating directory");
					}

					try{
						ATC::Geometry::File::Wavefront::save(m_options.objFileName,newMesh.get());
					}
					catch(...)
					{
						LOG_ERROR("  Unknown error saving object");
					}
				}

				//Process cr2 file
				std::auto_ptr<ATC::Poser::Nodes::RootNode> newCr2File;
				if(cr2Node != NULL)
				{
					//Generate new cr2 file
					LOG_INFO("Creating new cr2 file");
					SET_STATUS("Creating new cr2 file");
					try {
						newCr2File = ATC::Poser::CrossDresser::createCr2File(
							targetCr2File,
							cr2Node,
							m_to,
							m_options.objFileName,
							!m_options.includeHHF,
							m_options.removeFalloffs,
							m_options.falloffBones,
							m_options.removeBones,
							m_options.bonesToRemove,
							m_options.useSkirt,
							m_options.relativePaths
						);
					}
					catch(...) {
						LOG_ERROR("Unknown error creating cr2 file.");
						POP_STATUS();
						return Transformer::Result();
					}

					//Copy materials
					try {
						if(m_options.copyMaterials)
						{
							LOG_INFO("Copying materials");
							SET_STATUS("Copying materials");
							newCr2File->figureNode()->clearMaterials();

							ATC::Poser::MaterialList materials = cr2Node->materials();
							FOREACH(materials,material)
							{
								newCr2File->figureNode()->addSubNode(material->second,NULL,true);
							}
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error copying materials");
					}

					//Transfer morphs
					try {
						if(m_options.transferMorphs)
						{
							LOG_INFO("Transforming base transfer mesh");
							std::auto_ptr<ATC::Geometry::Mesh> baseTransferMesh = transformObject(object, true, true, false);
							FOREACH(m_options.morphs,morph)
							{
								LOG_INFO("Transferring morph: " + *morph);
								SET_STATUS("Transferring morph: " + *morph);
								std::auto_ptr<ATC::Geometry::Mesh> morphedObject = extractMorph(*morph,cr2Node,object);
								morphedObject = transformObject(morphedObject.get(), true, true, false);
							
								MorphOptions options;
								options.conforming = true;
								addMorph(*morph,newCr2File.get(),baseTransferMesh.get(),morphedObject.get(),options);
							}
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error transferring morphs");
					}

					//Fix morphs
					try {
						if(m_options.addFixMorphs)
						{
							LOG_INFO("Applying fix morphs");
							std::set<std::string> morphs = m_options.fixMorphs;
							FOREACH(morphs,morph)
							{
								Morpher::Id id;
								LOG_INFO("Initializing next fix morph");
								try {
									id.figure = "Universal";
									id.package = "Fix Morphs";
									id.morph = *morph;
								}
								catch(...) {
									LOG_ERROR("Error initializing morph id");
									continue;
								}

								Morph::Options options;
								options.target = m_to;

								LOG_INFO("Applying fix morph " + id.morph);
								m_morpher->apply(newCr2File.get(),newMesh.get(),id,options);
								LOG_INFO("Done applying fix morph " + id.morph);
							}
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error applying fix morphs");
					}

					//Weightmaps
					try {
						if(newCr2File->hasWeightMaps())
						{
							LOG_INFO("Loading weightmap data");
							SET_STATUS("Loading weightmap data");
							ATC::Geometry::Mesh* mesh = getFigures().byName(m_to)->getWeightMapMesh();

							LOG_INFO("Converting weight maps");
							newCr2File->convertWeightMaps(mesh, newMesh.get());
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error converting weight maps");
					}

					if(m_options.saveCr2File)
					{
						LOG_INFO(std::string("Saving cr2 file: ") + m_options.cr2FileName);
						SET_STATUS("Saving cr2 file");
						try{
							ATC::File::createDirectory(m_options.cr2FileName);
						}
						catch(...)
						{
							LOG_ERROR("  There was an error creating the save directory");
						}

						try{
							newCr2File->saveToFile(m_options.cr2FileName);
						}
						catch(...)
						{
							LOG_ERROR("  There was an error saving the cr2 file.");
						}
					}

				}

				//Initialize results
				Transformer::Result result;
				result.object = newMesh;
				result.cr2Node = newCr2File;

				LOG_INFO("Done");

				POP_STATUS();
				return result;
			}

			void Transformer::addConversionAdjustments(ATC::Geometry::Mesh* mesh)
			{
				//Add adjustments
				if(m_options.addAdjustments)
				{
					LOG_INFO("Adding conversion adjustments");
					FOREACH(m_options.adjustmentValues,iter)
					{
						std::string morph = iter->first;
						float value = iter->second;
						if(value == 0.0f) continue;

						unsigned int figureType = getFigures().byName(m_from)->figureType;
						std::string intFigure = figureType == FIGURE_TYPE_FEMALE ? "Intermediate Female" : "Intermediate Male";

						LOG_INFO("Applying conversion adjustments: " + morph);
						Morpher::Id id;
						id.figure = "Universal";
						id.package = figureType == FIGURE_TYPE_FEMALE ? "_Int Female_" : "_Int Male_";
						id.morph = morph;

						Morph::Options options;
						options.target = intFigure;
						options.value = value;
						
						try {
							m_morpher->apply(mesh, id, options);
						}
						catch(...) {
							LOG_ERROR("Unknown error adding conversion adjustment " + morph);
						}
					}
				}
			}

			void Transformer::_convertMeshHybrid(ATC::Geometry::Mesh* mesh, ATC::Geometry::Operators::FFD* ffd, ATC::Algorithms::Transformer* nn, ATC::Math::Vector handLocation, float handRadius)
			{
				LOG_DEBUG("Converting by hybrid method");
				std::auto_ptr<ATC::Geometry::Mesh> meshOrig(new ATC::Geometry::Mesh(mesh));

				LOG_DEBUG("  Converting via ffd");
				try {
					ffd->transform(mesh);
				}
				catch(...) {
					LOG_ERROR("Unknown error transforming via ffd");
				}

				LOG_DEBUG("  Re-converting hand vertices using NN");
				unsigned int numVertices = mesh->vertices().size();
				#pragma omp parallel for
				for(int i=0; i<numVertices; i++)
				{
					try {
						Geometry::Vertex* curVertex = mesh->vertex(i);
						ATC::Math::Vector oldLoc = meshOrig->vertex(i)->location();
						ATC::Math::Vector newLoc = curVertex->location();

						if(_needHandNN(handLocation, handRadius, oldLoc))
						{
							ATC::Math::Vector nnPoint;
							float nnFactor;
							try {
								nnPoint = nn->convert(oldLoc);
								nnFactor = _nnFactor(handLocation, handRadius, oldLoc);
							}
							catch(...) {
								LOG_ERROR("Unknown error re-converting hand point via nn");
							}
							curVertex->location(newLoc + nnFactor * (nnPoint - newLoc));
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error re-converring hand vertex " + ATC::String::toString<>(i));
					}
				}
			}

			bool Transformer::_needHandNN(ATC::Math::Vector handLocation, float handRadius, ATC::Math::Vector point)
			{
				ATC::Math::Vector leftHand = handLocation;
				ATC::Math::Vector rightHand = handLocation;
				rightHand.x *= -1.0f;

				if ((point - leftHand).length() <= 3.0f * handRadius) return true;
				if ((point - rightHand).length() <= 3.0f * handRadius) return true;
				return false;
			}

			float Transformer::_nnFactor(ATC::Math::Vector handLocation, float handRadius, ATC::Math::Vector point)
			{
				ATC::Math::Vector leftHand = handLocation;
				ATC::Math::Vector rightHand = handLocation;
				rightHand.x *= -1.0f;

				float lenLeft = (point - leftHand).length();
				float lenRight = (point - rightHand).length();
				float outerRad = 3.0f * handRadius;
				float innerRad = handRadius;

				//Outside both hands
				if(lenLeft >= outerRad && lenRight >= outerRad) return 0.0f;

				//Inside left hand
				if(lenLeft < outerRad)
				{
					if(lenLeft <= innerRad) return 1.0f;
					return (outerRad - lenLeft) / (outerRad - innerRad);
				}

				//Inside right hand
				if(lenRight <= innerRad) return 1.0f;
				return (outerRad - lenRight) / (outerRad - innerRad);
			}

			void Transformer::_convertMesh(ATC::Geometry::Mesh* mesh, bool useAdjustments)
			{
				LOG_DEBUG("Converting mesh");
				unsigned int mode = m_options.includeHHF ? MODE_HHF : MODE_NO_HHF;
				unsigned int algorithm = m_options.useNewAlgorithm ? ALGORITHM_FFD : ALGORITHM_NN;

				ATC::Math::Vector srcHandLocation, intHandLocation;
				float srcHandRadius, intHandRadius;
				FigureInfo* info;
				std::set<std::string> legGroups;

				bool doFromConversion = m_from != "Intermediate Female" && m_from != "Intermediate Male";

				switch(algorithm)
				{
					case ALGORITHM_FFD:
						LOG_DEBUG("  Converting mesh via ffd");

						LOG_DEBUG("  Getting source hand information");
						srcHandLocation = getFigures().byName(m_from)->handLocation;
						srcHandRadius = getFigures().byName(m_from)->handRadius;

						LOG_DEBUG("  Getting target figure info");
						info = getFigures().byName(m_from)->figureType == FIGURE_TYPE_FEMALE
							? getFigures().byName("Intermediate Female")
							: getFigures().byName("Intermediate Male");

						LOG_DEBUG("  Getting target hand information");
						intHandLocation = info->handLocation;
						intHandRadius = info->handRadius;

						switch(mode)
						{
							case MODE_HHF:
								LOG_DEBUG("  Converting with hhf");
								if(doFromConversion) _convertMeshHybrid(mesh,m_fromFFDFull, m_fromNNFull, srcHandLocation, srcHandRadius);
								if(useAdjustments) addConversionAdjustments(mesh);
								_convertMeshHybrid(mesh,m_toFFDFull, m_toNNFull, intHandLocation, intHandRadius);
								break;
							case MODE_NO_HHF:
							default:
								LOG_DEBUG("  Converting with no hhf");
								if(doFromConversion) _convertMeshHybrid(mesh, m_fromFFDNoHHF, m_fromNNNoHHF, srcHandLocation, srcHandRadius);
								if(useAdjustments) addConversionAdjustments(mesh);
								_convertMeshHybrid(mesh, m_toFFDNoHHF, m_toNNNoHHF, intHandLocation, intHandRadius);
								break;
						}
						break;
					case ALGORITHM_NN:
						LOG_DEBUG("  Converting mesh via nn");

						LOG_DEBUG("  Initializing leg group names");
						legGroups.insert("buttock");
						legGroups.insert("thigh");
						legGroups.insert("knee");
						legGroups.insert("shin");
						legGroups.insert("calf");
						legGroups.insert("ankle");
						legGroups.insert("foot");
						legGroups.insert("toe");

						switch(mode)
						{
							case MODE_HHF:
								LOG_DEBUG("  Converting with hhf");
								if(doFromConversion) m_fromNNFull->convertInPlace(mesh, legGroups);
								if(useAdjustments) addConversionAdjustments(mesh);
								m_toNNFull->convertInPlace(mesh, legGroups);
								break;
							case MODE_NO_HHF:
							default:
								LOG_DEBUG("  Converting with no hhf");
								if(doFromConversion) m_fromNNNoHHF->convertInPlace(mesh, legGroups);
								if(useAdjustments) addConversionAdjustments(mesh);
								m_toNNNoHHF->convertInPlace(mesh, legGroups);
								break;
						}
						break;
						break;
				}
			}

			std::auto_ptr<ATC::Geometry::Mesh> Transformer::transformObject(ATC::Geometry::Mesh* object, bool reuseGroups, bool reuseWelding, bool useAdjustments)
			{
				//Initialize transformer
				LOG_INFO("Transforming clothing");
				std::auto_ptr<ATC::Geometry::Mesh> newMesh(new ATC::Geometry::Mesh(object));

				//Weld clothing
				try {
					if(m_options.weld)
					{
						LOG_INFO("Welding object");
					
						if(!reuseWelding)
						{
							m_welder.reset(new ATC::Geometry::Operators::Welder(newMesh.get(), 0.00001f));
						}
						newMesh = m_welder->weld(newMesh.get());
					}
				}
				catch(...) {
					LOG_ERROR("Unknown error welding mesh");
				}

				std::auto_ptr<ATC::Geometry::Mesh> objectOriginal(new ATC::Geometry::Mesh(newMesh.get()));

				//Perturb object
				if(m_options.perturb)
				{
					LOG_INFO("Perturbing object");

					ATC::Geometry::Mesh::VertexList vertices = newMesh->vertices();
					FOREACH(vertices,vertex)
					{
						ATC::Math::Vector loc = (*vertex)->location();
						ATC::Math::Vector offset = ATC::Math::VRandom(m_options.perturbValue);
						(*vertex)->location(loc + offset);
					}
				}

				//Scale mesh to V3
				LOG_INFO("Scaling object");
				ATC::Math::Vector fromScaling = getFigures().byName(m_from)->scale;
				fromScaling.x = 1.0f / fromScaling.x;
				fromScaling.y = 1.0f / fromScaling.y;
				fromScaling.z = 1.0f / fromScaling.z;
				ATC::Math::Vector fromTrans = -0.01f * getFigures().byName(m_from)->translation;
				ATC::Geometry::Operators::Transformer fromTransformer;
				fromTransformer.translate(fromTrans);
				fromTransformer.scale(fromScaling);
				fromTransformer.transformMesh(newMesh.get());

				//Convert mesh
				LOG_INFO("Transforming object");
				_convertMesh(newMesh.get(), useAdjustments);

				//Scale mesh from V3
				LOG_INFO("Scaling object");
				ATC::Math::Vector toScaling = getFigures().byName(m_to)->scale;
				ATC::Math::Vector toTrans = 0.01f * getFigures().byName(m_to)->translation;
				ATC::Geometry::Operators::Transformer toTransformer;
				toTransformer.scale(toScaling);
				toTransformer.translate(toTrans);
				toTransformer.transformMesh(newMesh.get());

				//Handle rigid groups
				if(m_options.useRigidGroups && m_options.rigidMaterials.size() > 0)
				{
					LOG_INFO("Re-transforming rigid groups");
					ATC::Geometry::Operators::RigidMorpher morpher;
					morpher.makeRigid(objectOriginal.get(),newMesh.get(), m_options.rigidMaterials);
				}

				//Regroup clothing
				if(m_options.regroup)
				{
					LOG_DEBUG("Reuse grouping: " + ATC::String::toString<>(reuseGroups));
					LOG_DEBUG("Groups size: " + ATC::String::toString<>(m_groups.size()));
					LOG_DEBUG("Use skirt(transformer): " + ATC::String::toString<>(m_options.useSkirt));

					LOG_INFO("Regrouping clothing");

					if(reuseGroups && m_groups.size() > 0)
					{
						LOG_INFO("Re-using grouping information");
						for(unsigned i=0; i<m_groups.size(); i++)
						{
							newMesh->face(i)->group(newMesh->group(m_groups[i]));
						}
						LOG_INFO("Finalizing regrouped mesh");
						newMesh->finalize();
					}
					else
					{
						LOG_INFO("Not re-using grouping information");

						LOG_INFO("Getting regrouper");
						Regrouper* r = regrouper();
						r->useSkirt(m_options.useSkirt);
						r->skirtGroup(getFigures().byName(m_to)->skirtGroup);

						LOG_INFO("Determining groups to regroup");
						std::set<std::string> allGroups = newMesh->groupNames();
						LOG_INFO("All groups: " + ATC::String::implode(", ", allGroups));
						LOG_INFO("Exclusions: " + ATC::String::implode(", ", m_options.regroupingExclusions));
						std::set<std::string> groupsToRegroup;
						std::set_difference(
							allGroups.begin(), allGroups.end(),
							m_options.regroupingExclusions.begin(), m_options.regroupingExclusions.end(),
							std::inserter(groupsToRegroup, groupsToRegroup.end())
						);
						LOG_INFO("Groups to regroup: " + ATC::String::implode(", ", groupsToRegroup));
						r->regroupOnly(groupsToRegroup);

						LOG_INFO("Regrouping object");
						newMesh = r->regroup(newMesh.get());

						LOG_INFO("Saving grouping information");
						ATC::Geometry::Mesh::FaceList faces = newMesh->faces();
						m_groups.clear();
						FOREACH(faces,face)
						{
							m_groups.push_back((*face)->groupName());
						}
					}
					LOG_INFO("Done regrouping");
				}

				//Append skirt handles
				if(m_options.useSkirt && m_options.addSkirtHandles)
				{
					LOG_INFO("Appending skirt handles");
					newMesh->append(ATC::Geometry::File::Wavefront::load(m_options.skirtHandlesPath).get());
				}

				return newMesh;
			}
		}
	}
}
