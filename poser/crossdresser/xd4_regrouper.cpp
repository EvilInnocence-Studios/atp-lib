#include "xd4_regrouper.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"
#include "atc/geometry/file formats/wavefront.hpp"
#include "atc/file.hpp"
#include "atc/logging.hpp"

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			XD4_Regrouper::XD4_Regrouper(std::string meshFileName)
			{
				_initialize();

				_generate(meshFileName);
			}

			XD4_Regrouper::XD4_Regrouper(std::string groupingFileName, std::string innFileName)
			{
				_initialize();

				_load(groupingFileName, innFileName);
			}

			XD4_Regrouper::XD4_Regrouper(XD4_Regrouper::SerializedGroupingInfo info, ATC::Math::PointList points)
			{
				ms_groupingInfo = info;
				_buildFaceGroupIndex();
				m_inn = new ATC::Algorithms::IncrementalNearestNeighbor(points);
			}

			void XD4_Regrouper::_initialize()
			{
				regroupFingers(false);
				useSkirt(false);
				allowSideSwaps(false);
			}

			XD4_Regrouper::~XD4_Regrouper()
			{
				delete m_inn;
			}

			std::auto_ptr<ATC::Geometry::Mesh> XD4_Regrouper::regroup(ATC::Geometry::Mesh* mesh)
			{
				std::auto_ptr<ATC::Geometry::Mesh> regroupedMesh(new ATC::Geometry::Mesh(mesh));
				LOG_DEBUG("Use skirt(regrouper): " + ATC::String::toString<>(useSkirt()));

				//Get allowed groups
				std::set<std::string> aGroups = allowedGroups();

				//For each face
				ATC::Geometry::Mesh::FaceList faces = regroupedMesh->faces();
				int numFaces = faces.size();
				#pragma omp parallel for
				for(int i=0; i<numFaces; i++)
				{
					try {
						ATC::Geometry::Face* face = faces[i];

						//Get the original group name
						std::string oldGroup = face->groupName();

						if(aGroups.size() > 0 && aGroups.find(oldGroup) == aGroups.end()) continue;

						//  Get center of face
						ATC::Math::Vector center = face->center();

						//  Find closest polygon in base mesh using INN
						m_inn->clearQueue();
						std::string newGroup = m_groupingInfo[m_inn->next(center).index()];

						//  Handle special cases (fingers, legs, skirt)
						if(!regroupFingers() && _isFingerBone(oldGroup)) continue;
						if(useSkirt() && _isLegBone(newGroup)) newGroup = skirtGroup();
						if(!allowSideSwaps() && !_sameSide(newGroup,oldGroup)) newGroup = _swapSide(newGroup);

						//Set new group
						face->group(regroupedMesh->group(newGroup));
					}
					catch(...) {
						LOG_ERROR("Unknown error regrouping mesh face " + ATC::String::toString<>(i) + " via XD4 regrouper");
					}
				}

				//Rebuild the group/face index
				regroupedMesh->finalize();

				return regroupedMesh;
			}
				
			void XD4_Regrouper::_generate(std::string meshFileName)
			{
				LOG_INFO("Generating regrouping information");

				//Load figure.obj
				LOG_INFO("  Loading base mesh");
				std::auto_ptr<ATC::Geometry::Mesh> baseMesh = ATC::Geometry::File::Wavefront::load(meshFileName);

				//Get centers of base mesh polygons
				LOG_INFO("  Processing faces");
				ATC::Math::PointList points;
				std::vector<ATC::Geometry::Face*> faces = baseMesh->faces();
				for(unsigned int i=0; i<faces.size(); i++)
				{
					ATC::Geometry::Face* face = faces[i];
					points.push_back(face->center());
					ms_groupingInfo[face->group()->name()].push_back(i);
				}

				//Building face -> group index
				_buildFaceGroupIndex();

				//Create nearest neighbor structure from centroids of polygons
				LOG_INFO("  Creating INN object");
				m_inn = new ATC::Algorithms::IncrementalNearestNeighbor(points);

				LOG_INFO("Done.");
			}

			void XD4_Regrouper::_generate()
			{
				}

			void XD4_Regrouper::_load(std::string groupingFileName, std::string innFileName)
			{
				LOG_INFO("Unserializing grouping info");
				std::ifstream inFile;
				inFile.open(groupingFileName.c_str(),std::ios::binary);
				boost::archive::binary_iarchive archive(inFile);
				archive >> ms_groupingInfo;
				inFile.close();
				_buildFaceGroupIndex();
				LOG_INFO("Done.");

				LOG_INFO("Unserializing nearest neighbor information");
				m_inn = new ATC::Algorithms::IncrementalNearestNeighbor();
				m_inn->unserialize(innFileName);
				LOG_INFO("Done.");
			}

			void XD4_Regrouper::save(std::string groupingFileName, std::string innFileName)
			{
				ATC::File::createDirectory(groupingFileName);
				ATC::File::createDirectory(innFileName);

				LOG_INFO("Serializing grouping info");
				std::ofstream outFile;
				outFile.open(groupingFileName.c_str(),std::ios::binary);
				boost::archive::binary_oarchive archive(outFile);
				archive << ms_groupingInfo;
				outFile.close();
				LOG_INFO("Done.");

				LOG_INFO("Serializing nearest neighbor information");
				m_inn->serialize(innFileName);
				LOG_INFO("Done.");
			}

			void XD4_Regrouper::_buildFaceGroupIndex()
			{
				m_groupingInfo.clear();

				FOREACH(ms_groupingInfo,faceIndexList)
				{
					FOREACH(faceIndexList->second,index)
					{
						m_groupingInfo[*index] = faceIndexList->first;
					}
				}
			}

			bool XD4_Regrouper::_isFingerBone(std::string group)
			{
				std::set<std::string> boneNames;
				boneNames.insert("thumb");
				boneNames.insert("mid");
				boneNames.insert("ring");
				boneNames.insert("index");
				boneNames.insert("pinky");

				group = ATC::String::toLower(group);
				FOREACH(boneNames,bone)
				{
					if(group.find(*bone) != std::string::npos) return true;
				}

				return false;
			}

			bool XD4_Regrouper::_isLegBone(std::string group)
			{
				std::set<std::string> boneNames;
				boneNames.insert("leg");
				boneNames.insert("buttock");
				boneNames.insert("thigh");
				boneNames.insert("knee");
				boneNames.insert("shin");
				boneNames.insert("calf");
				boneNames.insert("ankle");
				boneNames.insert("foot");
				boneNames.insert("toe");
				boneNames.insert("instep");

				group = ATC::String::toLower(group);
				FOREACH(boneNames,bone)
				{
					if(group.find(*bone) != std::string::npos) return true;
				}

				return false;
			}

			bool XD4_Regrouper::_sameSide(std::string group1, std::string group2)
			{
				return
					(group1[0] != 'l' || group2[0] != 'r') &&
					(group1[0] != 'r' || group2[0] != 'l');
			}

			std::string XD4_Regrouper::_swapSide(std::string group)
			{
				if(group[0] == 'l') group[0] = 'r';
				else if(group[0] == 'r') group[0] = 'l';

				return group;
			}
		}
	}
}
