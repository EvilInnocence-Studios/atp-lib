#include "xd3_regrouper.hpp"

#include "atc/string.hpp"
#include "atc/atc.hpp"
#include "atc/logging.hpp"

#include <iostream>
#include <fstream>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			void XD3_Regrouper::setFileName(std::string fileName)
			{
				m_fileName = fileName;
			}

			void XD3_Regrouper::_load()
			{
				LOG_DEBUG("Loading XD3 regrouping info");
				std::ifstream inFile;
				char temp[255];
				std::string line,skirtStr;
				GroupSphere newSphere;
				JointPlane newPlane1,newPlane2;
				GroupBone newBone;
				int i,j;
				bool processPlanes,found;

				LOG_DEBUG("Regrouping file: " + m_fileName);
				inFile.open(m_fileName.c_str());

				LOG_DEBUG("Clearing grouping data");
				m_groupList.clear();
				m_spheres.clear();
				m_originSpheres.clear();
				m_finalGroups.clear();

				skirtStr="#SKIRT#";
				if(useSkirt())
				{
					LOG_DEBUG("Adding skirt groups");
    				processPlanes=false;
					m_groupList.insert("skirt");
					m_groupList.insert("skirtFront");
					m_groupList.insert("skirtBack");
					m_groupList.insert("skirtLeft");
					m_groupList.insert("skirtRight");
				}
				else processPlanes=true;

				LOG_DEBUG("Loading grouping data");
				while(inFile)
				{
    				inFile.getline(temp,255);
					line=temp;
					if(line=="MAPPING")
					{
						LOG_DEBUG("Loading MAPPING section");
        				inFile.getline(temp,255);
						while(strlen(temp)>0)
						{
							std::vector<std::string> parts = ATC::String::explode(" ",temp);
							m_originSpheres.push_back(parts[0]);
							m_finalGroups.push_back(parts[1]);
							inFile.getline(temp,255);
						}
					}
					else if(line=="SPHERE")
					{
						LOG_DEBUG("Loading SPHERE section");
						inFile.getline(temp,255);
						newSphere.name=temp;
						inFile>>newSphere.center.x>>newSphere.center.y>>newSphere.center.z;
						inFile>>newSphere.radius;

						newSphere.center/=100.0;
						newSphere.radius/=100.0;

						m_spheres.push_back(newSphere);
					}
					else if(line=="PLANE")
					{
						LOG_DEBUG("Loading PLANE section");
        				//Read and calculate plane information
						inFile.getline(temp,255);
						newPlane1.group=temp;
						inFile>>newPlane1.up.x>>newPlane1.up.y>>newPlane1.up.z;
						inFile>>newPlane1.center.x>>newPlane1.center.y>>newPlane1.center.z;
						newPlane2.center=newPlane1.center;
						inFile>>newPlane2.up.x>>newPlane2.up.y>>newPlane2.up.z;
						inFile.getline(temp,255);
						inFile.getline(temp,255);
						newPlane2.group=temp;

						newPlane1.center/=100.0;
						newPlane1.up/=100.0;
						newPlane2.center/=100.0;
						newPlane2.up/=100.0;

						newPlane1.dir=newPlane1.up-newPlane1.center;
						newPlane2.dir=newPlane2.up-newPlane2.center;

						//Insert new planes
						if(processPlanes)
						{
							m_groupList.insert(newPlane1.group);
							m_groupList.insert(newPlane2.group);

							inFile.getline(temp,255);
							line=temp;
							while(line!="")
							{
								//Find sphere these planes go in
								for(i=0;i<(int)m_spheres.size();i++)
    							{
	                				if(m_spheres[i].name==line)
									{
										//Find group plane 1 goes in
										found=false;
										for(j=0;j<(int)m_spheres[i].groups.size();j++)
										{
                            				if(m_spheres[i].groups[j].name==newPlane1.group)
											{
                                				found=true;
												m_spheres[i].groups[j].planes.push_back(newPlane1);
											}
										}
										if(!found)
										{
											newBone.planes.erase(newBone.planes.begin(),newBone.planes.begin()+newBone.planes.size());
											newBone.name=newPlane1.group;
											newBone.planes.push_back(newPlane1);
											m_spheres[i].groups.push_back(newBone);
										}

										//Find group plane 2 goes in
										found=false;
										for(j=0;j<(int)m_spheres[i].groups.size();j++)
										{
                            				if(m_spheres[i].groups[j].name==newPlane2.group)
											{
                                				found=true;
												m_spheres[i].groups[j].planes.push_back(newPlane2);
											}
										}
										if(!found)
										{
											newBone.planes.erase(newBone.planes.begin(),newBone.planes.begin()+newBone.planes.size());
											newBone.name=newPlane2.group;
											newBone.planes.push_back(newPlane2);
											m_spheres[i].groups.push_back(newBone);
										}
									}
								}
	            				inFile.getline(temp,255);
								line=temp;
							}
						}
					}
					else if(line==skirtStr) processPlanes=true;
				}
				inFile.close();
				LOG_DEBUG("Done loading regrouping info");
			}

			int XD3_Regrouper::InSphere(ATC::Math::Vector point)
			{
				int i,minIndex;
				ATC::Math::Vector d;
				float dist,minDist;

				minDist=99999999.0f;
				minIndex=-1;
				for(i=0;i<(int)m_spheres.size();i++)
				{
					dist=(point-m_spheres[i].center).length()/m_spheres[i].radius;
					if(dist<minDist)
					{
						minDist=dist;
	    				minIndex=i;
					}
				}

				return minIndex;
			}

			std::auto_ptr<ATC::Geometry::Mesh> XD3_Regrouper::regroup(ATC::Geometry::Mesh* mesh)
			{
				_load();

				std::auto_ptr<ATC::Geometry::Mesh> regroupedMesh(new ATC::Geometry::Mesh(mesh));

				//For each face
				ATC::Geometry::Mesh::FaceList faces = regroupedMesh->faces();
				int numFaces = faces.size();
				std::set<std::string> curAllowedGroups = allowedGroups();
				LOG_DEBUG("Allowed groups: " + ATC::String::implode(", ", curAllowedGroups));
				#pragma omp parallel for
				for(int i=0; i<numFaces; i++)
				{
					try {
						ATC::Geometry::Face* face = faces[i];

						//Get the original group name
						std::string oldGroup = face->groupName();

						bool hasAllowedGroups = curAllowedGroups.size() == 0;
						bool foundGroup = curAllowedGroups.find(oldGroup) != curAllowedGroups.end();
						if(hasAllowedGroups || foundGroup)
						{
							//  Get center of face
							ATC::Math::Vector center = face->center();

							//New face
							std::string newGroup = NewGroup(center,oldGroup);

							//Set new group
							if(newGroup.length() > 0) face->group(regroupedMesh->group(newGroup));
						}
					}
					catch(...) {
						LOG_ERROR("Unknown error regrouping mesh face " + ATC::String::toString<>(i) + " via XD3 regrouper");
					}
				}
				return regroupedMesh;
			}

			std::string XD3_Regrouper::NewGroup(ATC::Math::Vector point, std::string oldGroup, int sphere)
			{
				int i,j;
				GroupSphere curSphere;
				GroupBone curBone;
				JointPlane curPlane;
				bool inGroup;
				std::string newGroup,oldMid,newMid,oldFirst,oldLast,newFirst,newLast;

				if(sphere==-1) sphere=InSphere(point);
				curSphere=m_spheres[sphere];

				for(i=0;i<(int)curSphere.groups.size();i++)
				{
    				curBone=curSphere.groups[i];
					inGroup=true;
					for(j=0;j<(int)curBone.planes.size();j++)
					{
        				curPlane=curBone.planes[j];
						if((point-curPlane.center)*curPlane.dir<0) inGroup=false;
					}
					if(inGroup) newGroup=curBone.name;
				}

				if(newGroup=="NOBONE")
				{
    				return oldGroup;
				}

				//Set new group
				if(oldGroup.length()>0 && newGroup.length()>0)
				{
    				//Stop side swapping
					if(!allowSideSwaps())
					{
						if(oldGroup[0]=='r' && newGroup[0]=='l') newGroup[0]='r';
						if(oldGroup[0]=='l' && newGroup[0]=='r') newGroup[0]='l';
						if(oldGroup[0]=='R' && newGroup[0]=='L') newGroup[0]='R';
						if(oldGroup[0]=='L' && newGroup[0]=='R') newGroup[0]='L';
						if(oldGroup[0]=='r' && newGroup[0]=='L') newGroup[0]='R';
						if(oldGroup[0]=='l' && newGroup[0]=='R') newGroup[0]='L';
						if(oldGroup[0]=='R' && newGroup[0]=='l') newGroup[0]='r';
						if(oldGroup[0]=='L' && newGroup[0]=='r') newGroup[0]='l';
					}

					//Stop finger swapping
					oldFirst=oldGroup[0]; oldLast=oldGroup[oldGroup.length()-1];
					oldMid=oldGroup.substr(1,oldGroup.length()-2);
					newFirst=newGroup[0]; newLast=newGroup[newGroup.length()-1];
					newMid=newGroup.substr(1,newGroup.length()-2);

					if((oldFirst=="r" || oldFirst=="l" || oldFirst=="R" || oldFirst=="L") &&
					   (oldLast=="1" || oldLast=="2" || oldLast=="3" || oldLast=="4") &&
					   (newFirst=="r" || newFirst=="l" || newFirst=="R" || newFirst=="L") &&
					   (newLast=="1" || newLast=="2" || newLast=="3" || newLast=="4"))
					{
						newGroup=newFirst+oldMid;
						if(newLast!="d") newGroup+=newLast;
					}
				}

				if(newGroup.length()==0)
				{
    				for(i=0;i<(int)m_originSpheres.size();i++)
					{
        				if(curSphere.name==m_originSpheres[i]) newGroup=m_finalGroups[i];
					}
				}

				return newGroup;
			}

			void XD3_Regrouper::Output(std::string fileName)
			{
				std::ofstream outFile;
				int i,j,k;

				outFile.open(fileName.c_str());
				for(i=0;i<(int)m_spheres.size();i++)
				{
    				outFile<<m_spheres[i].name<<" "<<m_spheres[i].center<<" "<<m_spheres[i].radius<<std::endl;
					for(j=0;j<(int)m_spheres[i].groups.size();j++)
					{
        				outFile<<"\t"<<m_spheres[i].groups[j].name<<std::endl;
						for(k=0;k<(int)m_spheres[i].groups[j].planes.size();k++)
						{
            				outFile<<"\t\t"<<m_spheres[i].groups[j].planes[k].group<<" ";
            				outFile<<m_spheres[i].groups[j].planes[k].center<<" ";
            				outFile<<m_spheres[i].groups[j].planes[k].up<<" ";
            				outFile<<m_spheres[i].groups[j].planes[k].dir<<std::endl;
						}
					}
				}
				outFile.close();
			}
		}
	}
}
