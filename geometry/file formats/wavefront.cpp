#include "wavefront.hpp"

#include <iostream>
#include <fstream>
#include <stdlib.h>

#include "boost/filesystem.hpp"

#include "boost/thread.hpp"

#include "atc/string.hpp"
#include "atc/geometry/mesh/vertex.hpp"
#include "atc/geometry/mesh/face.hpp"
#include "atc/geometry/mesh/group.hpp"
#include "atc/file.hpp"
#include "atc/concurrency/status.hpp"
#include "atc/logging.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace File
		{
			std::auto_ptr<Mesh> Wavefront::load(std::string fileName, bool verticesOnly)
			{
				PUSH_STATUS();
				SET_STATUS("Loading wavefront object");

				std::auto_ptr<Mesh> mesh(new Mesh());

				char line[2048];

				mesh->clear();

				//Look for compressed object if we can't find the uncompressed object
				if(!boost::filesystem::exists(boost::filesystem::system_complete(boost::filesystem::path(fileName.c_str()))))
				{
					fileName = ATC::String::str_replace(fileName,".obj",".obz");
				}
		        
				//Handle compressed objects
				std::string ext = ATC::File::extension(fileName);
				if(ext[2] == 'z')
				{
					std::string tempFile = ATC::File::fullPath("temp.obj");
					ATC::File::Gzip::decompress(fileName, tempFile);
					fileName = tempFile;
				}

				std::ifstream inFile(fileName.c_str());
				int begin = (int)(inFile.tellg());

				std::string curMaterial = "";
				std::string curGroup = "";
				unsigned int count = 0;
				while(inFile)
				{
					count++;
					if(count%1000 == 0)
					{
						boost::this_thread::interruption_point();
					}
					
					inFile.getline(line,2048);

					try {
						loadLine(mesh.get(), line,curMaterial,curGroup, verticesOnly);
					} catch(BadNormalException& e) {
						LOG_ERROR("Error loading wavefront file - Bad normal index on line " + ATC::String::toString<>(count) + ": \"" + std::string(line) + "\"");
					} catch(BadTextureException& e) {
						LOG_ERROR("Error loading wavefront file - Bad texture index on line " + ATC::String::toString<>(count) + ": \"" + std::string(line) + "\"");
					} catch(BadVertexException& e) {
						LOG_ERROR("Error loading wavefront file - Bad vertex index on line " + ATC::String::toString<>(count) + ": \"" + std::string(line) + "\"");
					} catch(...) {
						LOG_ERROR("Error loading wavefront file - General error on line " + ATC::String::toString<>(count) + ": \"" + std::string(line) + "\"");
						return std::auto_ptr<Mesh>();
					}
				}

				try {
					mesh->finalize();
				} catch(...) {
					LOG_ERROR("Error finalizing mesh");
					return std::auto_ptr<Mesh>();
				}

				inFile.close();

				POP_STATUS();

				return mesh;
			}

			void Wavefront::save(std::string fileName, Mesh* mesh)
			{
				ATC::File::createDirectory(fileName);

				std::stringstream strStream;

				PUSH_STATUS();
				SET_STATUS("Saving wavefront file");

				unsigned int i;
				for(i=0;i<mesh->vertices().size();i++) exportVertex(strStream,mesh->vertex(i));
				for(i=0;i<mesh->textures().size();i++) exportTexture(strStream,mesh->texture(i));
				for(i=0;i<mesh->normals().size();i++) exportNormal(strStream,mesh->normal(i));
				exportFaces(strStream,mesh);

				std::ofstream outFile;
				outFile.open(fileName.c_str());
				outFile << strStream.str();
				outFile.close();

				//Handle compressed objects
				std::string ext = ATC::File::extension(fileName);
				if(ext[2] == 'z')
				{
					ATC::File::Gzip::compress(fileName,ATC::File::getContents(fileName));
				}

				POP_STATUS();
			}

			void Wavefront::loadLine(Mesh* mesh, std::string line, std::string& curMaterial, std::string& curGroup, bool verticesOnly)
			{
				std::string trimmedLine = String::shrinkWhiteSpace(line);

				if(trimmedLine.size() == 0) return;

				std::vector<std::string> split = String::explode(" ",trimmedLine);
				
				if(split[0]=="v")			loadVertex(mesh,split);
				else if(verticesOnly)		return;
				else if(split[0]=="vt")		loadTexture(mesh,split);
				else if(split[0]=="vn")		loadNormal(mesh,split);
				else if(split[0]=="f")		loadFace(mesh,split,curMaterial,curGroup);
				else if(split[0]=="g")		loadGroup(split,curGroup);
				else if(split[0]=="usemtl")	loadMaterial(mesh,split,curMaterial);
			}

			void Wavefront::loadVertex(Mesh* mesh, std::vector<std::string> split)
			{
				if(split.size() < 4) return;

				Math::Vector v;

				v.x = ATC::String::fromString<float>(split[1].c_str());
				v.y = ATC::String::fromString<float>(split[2].c_str());
				v.z = ATC::String::fromString<float>(split[3].c_str());

				mesh->addVertex(new Vertex(v));
			}

			void Wavefront::loadTexture(Mesh* mesh, std::vector<std::string> split)
			{
				if(split.size() < 3) return;

				Math::Vector v;

				v.x = ATC::String::fromString<float>(split[1].c_str());
				v.y = ATC::String::fromString<float>(split[2].c_str());
				v.z = 0.0;

				mesh->addTexture(new Vertex(v));
			}

			void Wavefront::loadNormal(Mesh* mesh, std::vector<std::string> split)
			{
				if(split.size() < 4) return;

				Math::Vector v;

				v.x = ATC::String::fromString<float>(split[1].c_str());
				v.y = ATC::String::fromString<float>(split[2].c_str());
				v.z = ATC::String::fromString<float>(split[3].c_str());

				mesh->addNormal(new Vertex(v));
			}

			void Wavefront::loadFace(Mesh* mesh, std::vector<std::string> split, std::string curMaterial, std::string curGroup)
			{
				if(split.size() < 2) return;

				Face* face = new Face();

				unsigned int i;
				for(i=1;i<split.size();i++)
				{
					if(split[i].length() == 0) continue;

					std::vector<std::string> parts = String::explode("/",split[i]);
					Face::Point p;
					int index;
					switch(parts.size())
					{
						case 3:
							index = atoi(parts[2].c_str());
							if(index < 0) index = mesh->normals().size() + index + 1;
							if(index > 0 && index <= mesh->normals().size()) p.normal  =  mesh->normal(index-1);
						case 2:
							index = atoi(parts[1].c_str());
							if(index < 0) index = mesh->textures().size() + index + 1;
							if(index > 0 && index <= mesh->textures().size()) p.texture = mesh->texture(index-1);
						case 1:
							index = atoi(parts[0].c_str());
							if(index < 0) index = mesh->vertices().size() + index + 1;
							if(index > 0 && index <= mesh->vertices().size()) p.vertex  =  mesh->vertex(index-1);
						//all breaks intentionally omitted
					}
					face->addVertex(p);
				}

				mesh->addFace(face,curGroup,curMaterial);
			}

			void Wavefront::loadGroup(std::vector<std::string> split, std::string& curGroup)
			{
				if(split.size() < 2) return;
				curGroup = split[1];
			}

			void Wavefront::loadMaterial(Mesh* mesh, std::vector<std::string> split, std::string& curMaterial)
			{
				if(split.size() < 2) return;
				curMaterial = split[1];
				mesh->material(curMaterial)->name(curMaterial);
			}

			void Wavefront::exportVertex(std::ostream& out, Vertex* v)
			{
				Math::Vector loc = v->location();

				out<<"v "<<loc.x<<" "<<loc.y<<" "<<loc.z<<"\n";
			}

			void Wavefront::exportTexture(std::ostream& out, Vertex* t)
			{
				Math::Vector loc = t->location();

				out<<"vt "<<loc.x<<" "<<loc.y<<"\n";
			}

			void Wavefront::exportNormal(std::ostream& out, Vertex* n)
			{
				Math::Vector loc = n->location();

				out<<"vn "<<loc.x<<" "<<loc.y<<" "<<loc.z<<"\n";
			}

			void Wavefront::exportFaces(std::ostream& out, Mesh* mesh)
			{
				typedef std::vector<Face*> FaceList;
				typedef std::map<std::string, FaceList> MatFaceIndex;
				typedef std::map<std::string, MatFaceIndex> GroupMatFaceIndex;
				//Build a group/material index of faces
				GroupMatFaceIndex faceIndex;

				for(unsigned int i=0; i<mesh->faces().size();i++)
				{
					Face* curFace = mesh->face(i);
					std::string groupName = curFace->group()->name();
					std::string matName = curFace->material()->name();
					faceIndex[groupName][matName].push_back(curFace);
				}

				for(GroupMatFaceIndex::iterator groupIter = faceIndex.begin(); groupIter != faceIndex.end();groupIter++)
				{
					out<<"g "<<groupIter->first<<"\n";
					MatFaceIndex curGroup = groupIter->second;

					for(MatFaceIndex::iterator matIter = curGroup.begin(); matIter != curGroup.end(); matIter++)
					{
						out<<"usemtl "<<matIter->first<<"\n";
						FaceList curMat = matIter->second;
						for(unsigned int i=0;i<curMat.size(); i++)
						{
							exportFace(mesh, out, curMat[i]);
						}
					}
				}
			}

			void Wavefront::exportFace(Mesh* mesh, std::ostream& out, Face* f)
			{
				out<<"f";

				unsigned int i;
				for(i=0;i<f->size();i++)
				{
					Face::Point p = f->vertex(i);

					out<<" "<<(mesh->vertexIndex(p.vertex)+1);

					if(p.texture != NULL)
					{
						out<<"/"<<(mesh->textureIndex(p.texture)+1);
						if(p.normal != NULL)
						{
							out<<"/"<<(mesh->normalIndex(p.normal)+1);
						}
					}
					else if(p.normal != NULL)
					{
						out<<"//"<<(mesh->normalIndex(p.normal)+1);
					}
				}

				out<<"\n";
			}
		}
	}
}
