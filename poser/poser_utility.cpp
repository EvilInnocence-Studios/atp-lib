#include "poser_utility.hpp"

#include "atc/file.hpp"
#include "atc/string/utility.hpp"
#include "atc/poser.hpp"
#include "atc/atc.hpp"
#include "atc/logging.hpp"

#include "boost/filesystem.hpp"

namespace ATC
{
	namespace Poser
	{
		std::string relativePath(std::string fileName)
		{
			//Already a relative path
			if(fileName[0] == ':') return fileName;

			//Normalize path
			fileName = ATC::String::str_replace(fileName,"/","\\");

			std::string runtimeRoot = getRuntimeRoot(fileName);

			if(runtimeRoot.length()>0)
			{
				fileName = ATC::String::str_replace(fileName,runtimeRoot,"");
				fileName = ATC::String::str_replace(fileName,"\\",":");
			}

			return fileName;
		}

		bool inRuntime(std::string fileName)
		{
			return getRuntimeRoot(fileName).length() > 0;
		}

		std::string getRuntimeRoot(std::string fileName)
		{
			std::string delimiter = ATC::File::pathDelimiter(fileName);
			std::vector<std::string> pathParts = ATC::String::explode(delimiter,fileName);

			while(
				   pathParts.size() > 0
				&& ATC::String::toLower(pathParts[pathParts.size()-1]) != "libraries"
				&& ATC::String::toLower(pathParts[pathParts.size()-1]) != "geometries"
				&& ATC::String::toLower(pathParts[pathParts.size()-1]) != "textures"
			)
			{
				pathParts.pop_back();
			}

			if(pathParts.size()>1)
			{
				pathParts.pop_back();
				pathParts.pop_back();
			}

			return ATC::String::implode("\\",pathParts);
		}

		std::string getFullPath(std::string relativePath, std::string runtimeRoot)
		{
			//Normalize paths
			runtimeRoot = ATC::String::str_replace(runtimeRoot,"/","\\");
			relativePath = ATC::String::str_replace(relativePath,"/","\\");

			//Just in case the path is already full
			if(relativePath.find("\\") != std::string::npos	&& relativePath.find(":") != std::string::npos)
			{
				return relativePath;
			}

			if(relativePath[0] != ':') relativePath = ":" + relativePath;

			std::string fixedPath = ATC::String::str_replace(relativePath,":","\\");

			return runtimeRoot + fixedPath;
		}

		std::string findFile(std::string fileName, std::set<std::string> runtimes)
		{
			std::string compressedFileName = fileName.substr(0, fileName.size() - 1) + "z";

			//See if the exact file exists
			if(boost::filesystem::exists(fileName.c_str())) return fileName;
			if(boost::filesystem::exists(compressedFileName.c_str())) return fileName;

			//Get the relative filename
			std::string relativeFileName = relativePath(fileName);
			std::string relativeCompressedFileName = relativePath(compressedFileName);

			//Check for the exact object in other runtimes
			FOREACH(runtimes, runtime)
			{
				std::string fullFileName = getFullPath(relativeFileName,*runtime);
				if(boost::filesystem::exists(fullFileName.c_str())) return fullFileName;

				std::string fullCompressedFileName = getFullPath(relativeCompressedFileName,*runtime);
				if(boost::filesystem::exists(fullCompressedFileName.c_str())) return fullCompressedFileName;
			}

			//Check for file anywhere in any runtime
			runtimes.insert(getRuntimeRoot(fileName));
			fileName = ATC::File::fileName(fileName);
			compressedFileName = ATC::File::fileName(compressedFileName);
			FOREACH(runtimes,runtime)
			{
				std::set<std::string> fileList = ATC::File::fileList(*runtime, ATC::File::ShowFiles | ATC::File::FullPaths | ATC::File::Recursive);
				FOREACH(fileList,curFile)
				{
					if(ATC::File::fileName(*curFile) == fileName) return *curFile;
					if(ATC::File::fileName(*curFile) == compressedFileName) return *curFile;
				}
			}

			//Found nothing
			return std::string("");
		}

		void mirrorObject(ATC::Geometry::Mesh* obj)
		{
			//Reverse x-coordinate of vertices
			int numVertices = obj->vertices().size();
			#pragma omp parallel for
			for(int i=0;i<numVertices;i++)
			{
				try {
					obj->vertex(i)->location().x *= -1.0;
				}
				catch(...) {
					LOG_ERROR("Unknown error mirroring mesh vertex " + ATC::String::toString<>(i));
				}
			}

			//Reverse x-coordinate of normals
			int numNormals = obj->normals().size();
			#pragma omp parallel for
			for(int i=0;i<numNormals;i++)
			{
				try {
					obj->normal(i)->location().x *= -1.0;
				}
				catch(...) {
					LOG_ERROR("Unknown error mirroring mesh normal " + ATC::String::toString<>(i));
				}
			}

			//Reverse face vertex ordering
			int numFaces = obj->faces().size();
			#pragma omp parallel for
			for(int i=0;i<numFaces;i++)
			{
				try {
					obj->face(i)->reverseVertexOrdering();
				}
				catch(...) {
					LOG_ERROR("Unknown error mirroring mesh face " + ATC::String::toString<>(i));
				}
			}

			//Flip names of groups (r->l, l->r)
			ATC::Geometry::Mesh::GroupIterator iter;
			for(iter = obj->groups().begin();iter != obj->groups().end();iter++)
			{
				std::string name = iter->second->name();

				switch(name[0])
				{
					case 'r': name[0] = 'l'; break;
					case 'R': name[0] = 'L'; break;
					case 'l': name[0] = 'r'; break;
					case 'L': name[0] = 'R'; break;
				}

				iter->second->name(name);
			}
		}

		//TODO:  This should be removed if the injection utility doesn't work out.
		void addFBMInjection(ATC::Poser::Nodes::RootNode* pp2File, std::string morphName, std::vector<std::string> bones, std::string groupName)
		{
			pp2File->actor("BODY")->channels()->addDial(morphName,groupName);

			for(unsigned int i=0;i<bones.size();i++)
			{
				pp2File->actor(bones[i],true)->channels(true)->addFBMInjection(morphName);
			}
		}

		void copyJointParameters(ATC::Poser::Nodes::ActorNode* src, ATC::Poser::Nodes::ActorNode* dest)
		{
			dest->origin(src->origin());
			dest->endPoint(src->endPoint());
			dest->orientation(src->orientation());
		}

		void copyMaterials(ATC::Poser::Nodes::RootNode* src, ATC::Poser::Nodes::RootNode* dest)
		{
			dest->figureNode()->clearMaterials();

			ATC::Poser::MaterialList materials = src->materials();
			FOREACH(materials,material)
			{
				dest->figureNode()->addSubNode(material->second,NULL,true);
			}
		}

		void removeFalloffs(Nodes::RootNode* cr2File, std::string actorName)
		{
			Nodes::ActorNode* curActor = cr2File->actor(actorName);
			std::string otherActorName = cr2File->figureNode()->getParentBone(actorName);

			curActor->channels()->removeFalloffs(actorName);
			curActor->channels()->removeFalloffs(otherActorName);

			if(otherActorName == "") return;

			Nodes::ActorNode* otherActor = cr2File->actor(cr2File->figureNode()->getParentBone(actorName));
			otherActor->channels()->removeFalloffs(actorName);
		}

		std::string nextWeightMapId()
		{
			static int mapCount = 1;
			return ATC::String::toString<>(time(NULL)) + "_" + ATC::String::toString<>(mapCount++);
		}

		std::auto_ptr<ATC::Geometry::Mesh> extractMorph(std::string morphName, Nodes::RootNode* cr2File, ATC::Geometry::Mesh* baseMesh)
		{
			std::string nodeName = "targetGeom " + morphName;
			NodeList nodes = cr2File->findAll(nodeName,true);

			std::auto_ptr<ATC::Geometry::Mesh> morph(new ATC::Geometry::Mesh(baseMesh));
			std::vector<bool> vertexMoved;
			vertexMoved.resize(morph->vertices().size(),false);

			FOREACH(nodes,node)
			{
				MorphData data = dynamic_cast<ATC::Poser::Nodes::TargetGeomNode*>(*node)->morphData();
				FOREACH(data.deltas,delta)
				{
					unsigned int index = delta->first;
					ATC::Math::Vector offset = delta->second;
					unsigned int actualIndex = morph->trueVertexIndex(data.bone,index);
					if(!vertexMoved[actualIndex])
					{
						morph->vertex(actualIndex)->location() += offset;
						vertexMoved[actualIndex] = true;
					}
				}
			}

			return morph;
		}

		void addMorph(
			std::string morphName,
			Nodes::RootNode* cr2File,
			ATC::Geometry::Mesh* baseMesh,
			ATC::Geometry::Mesh* morphMesh,
			MorphOptions options)
		{
			LOG_DEBUG("Adding morph " + morphName + " to CR2 file");

			//Create diff
			LOG_DEBUG("  Creating diff");
			std::auto_ptr<ATC::Geometry::Mesh> diff(new ATC::Geometry::Mesh(morphMesh));
			for(unsigned int i=0; i<diff->vertices().size(); i++)
			{
				diff->vertex(i)->location() -= baseMesh->vertex(i)->location();
			}

			std::set<std::string> groups = diff->groupNames();
			FOREACH(groups,groupName)
			{
				std::string bone = *groupName;

				LOG_DEBUG("  Adding morph to " + bone + " bone");

				if(cr2File->actor(bone) == NULL)
				{
					LOG_DEBUG("    No bone. skipping");
					continue;
				}

				LOG_DEBUG("    Getting channels node");
				Nodes::ChannelsNode* channels = cr2File->actor(bone)->channels();

				//Create the targetGeom node
				LOG_DEBUG("    Creating targetGeom node");
				std::auto_ptr<Nodes::TargetGeomNode> targetGeomNode(dynamic_cast<Nodes::TargetGeomNode*>(channels->createNode("targetGeom " + morphName)));

				//Create the deltas node
				LOG_DEBUG("    Getting diff vertices");
				ATC::Geometry::Mesh::VertexList vertices = diff->group(bone)->vertices();
				LOG_DEBUG("    " + ATC::String::toString<>(vertices.size()) + " vertices found");

				LOG_DEBUG("    Creating deltas node");
				std::auto_ptr<Node> deltas(targetGeomNode->createNode("deltas"));
				for(unsigned int i=0; i<vertices.size(); i++)
				{
					ATC::Geometry::Vertex* vertex = vertices[i];
					if(vertex->location().length2() == 0.0f) continue;

					std::string deltaText = "d ";
					deltaText += ATC::String::toString<>(i) + " ";
					deltaText += ATC::String::toString<>(vertex->location().x) + " ";
					deltaText += ATC::String::toString<>(vertex->location().y) + " ";
					deltaText += ATC::String::toString<>(vertex->location().z);
					deltas->addSubNode(deltaText);
				}

				if(deltas->subNodeCount() == 0)
				{
					LOG_DEBUG("    No deltas for this bone. skipping");
					continue;
				}

				//Populate the targetGeom node
				LOG_DEBUG("    Populating targetGeom node");
				targetGeomNode->addSubNode("name " + morphName)->parent()
					->addSubNode("initValue 0")->parent()
					->addSubNode("hidden 0")->parent()
					->addSubNode("forceLimits 4")->parent()
					->addSubNode("min -10000")->parent()
					->addSubNode("max 10000")->parent()
					->addSubNode("trackingScale 0.01")->parent()
					->addSubNode("keys")
						->addSubNode("static 0")->parent()
						->addSubNode("k 0  0")->parent()
						->parent()
					->addSubNode("interpStyleLocked 0");

				//Add fbm and conforming ERC params
				if(options.fbm || options.conforming)
				{
					LOG_DEBUG("    Adding fbm parameters to targetGeom node");
					targetGeomNode->addSubNode("valueOpDeltaAdd")->parent()
						->addSubNode("Figure")->parent()
						->addSubNode("BODY")->parent()
						->addSubNode(morphName)->parent()
						->addSubNode("deltaAddDelta 1");
				}

				//Add jcm ERC params
				if(options.jcm)
				{
					LOG_DEBUG("    Adding jcm parameters to targetGeom node");
					targetGeomNode->addSubNode("valueOpDeltaAdd")->parent()
						->addSubNode("Figure")->parent()
						->addSubNode(options.jcmBone)->parent()
						->addSubNode(options.jcmAxis)->parent()
						->addSubNode("deltaAddDelta " + options.jcmValue);
				}

				//Add the delta nodes
				LOG_DEBUG("    Adding deltas node to targetGeom node");
				targetGeomNode->addSubNode("indexes " + ATC::String::toString<>(deltas->subNodeCount()));
				targetGeomNode->addSubNode("numbDeltas " + ATC::String::toString<>(vertices.size()));
				targetGeomNode->addSubNode(deltas.release());

				//Add blend type node
				targetGeomNode->addSubNode("blendType 0");

				LOG_DEBUG("    Adding targetGeom node to channels node");
				channels->addSubNode(targetGeomNode.release(), channels->targetGeomInsertNode());
			}

			//Add dial to body
			if(options.fbm || options.conforming)
			{
				LOG_DEBUG("  Getting body's channels node");
				Nodes::ChannelsNode* channels = cr2File->actor("BODY")->channels();

				LOG_DEBUG("  Adding dial to morphs group");
				channels->groups()->group("Morphs",true)->addSubNode("parmNode " + morphName);

				LOG_DEBUG("  Creating valueparm node");
				channels->addSubNode("valueParm " + morphName)
					->addSubNode("name " + morphName)->parent()
					->addSubNode("initValue 0")->parent()
					->addSubNode("hidden 0")->parent()
					->addSubNode("forceLimits 0")->parent()
					->addSubNode("min -10000")->parent()
					->addSubNode("max 10000")->parent()
					->addSubNode("trackingScale 0.04")->parent()
					->addSubNode("keys")
						->addSubNode("static 0")->parent()
						->addSubNode("k 0  0")->parent()
						->parent()
					->addSubNode("interpStyleLocked 0");
			}
		}
	}
}
