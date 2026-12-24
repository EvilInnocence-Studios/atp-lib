#include "root.hpp"
#include "atc/string.hpp"
#include "atc/poser.hpp"
#include "atc/atc.hpp"
#include "atc/logging.hpp"
#include "atc/concurrency/status.hpp"

#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			RootNode::RootNode()
			{
				m_versionNode = NULL;
				m_figureNode = NULL;
				m_fileNumber = 0;
				m_useStubs = true;
				m_hasWeightMaps = false;
				root(this);
			}

			std::string RootNode::version()
			{
				return m_versionNode->subNode(0)->name();
			}

			void RootNode::version(std::string newVersion)
			{
				if(m_versionNode == NULL)
				{
					addSubNode("version");
				}

				if(m_versionNode->subNodeCount() == 0)
				{
					m_versionNode->addSubNode(newVersion);
				}
				else
				{
					m_versionNode->subNode(0)->name("number " + newVersion);
				}
			}

			std::string RootNode::geomPath()
			{
				std::string path;
				if(m_geomNodes.size() == 0)
				{
					LOG_INFO("Getting prop geom path");
					//Prop geometry path
					ATC::Poser::Node* geomNode = find("prop");
					if(geomNode != NULL)
					{
						path = geomNode->find("objFileGeom")->name();
						path = ATC::String::str_replace(path,"objFileGeom 0 0 ","");
					}
				}
				else
				{
					LOG_INFO("Getting figure geom path");
					//figure geometry path
					path = m_geomNodes[0]->name();
					path = ATC::String::str_replace(path,"figureResFile ","");
				}

				path = ATC::String::str_replace(path,"\"","");
				return path;
			}

			std::string RootNode::geomPathRelative()
			{
				return ATC::Poser::relativePath(geomPath());
			}

			void RootNode::geomPath(std::string fileName)
			{
				if(fileName.find("\"") == std::string::npos)
				{
					fileName = std::string("\"") + fileName + std::string("\"");
				}

				fileName = std::string("figureResFile ") + fileName;

				for(unsigned int i=0;i<m_geomNodes.size();i++)
				{
					m_geomNodes[i]->name(fileName);
				}
			}

			std::string RootNode::binaryMorphFilePath()
			{
				if(m_binMorphNodes.size() == 0) return "";
				
				std::string path = m_binMorphNodes[0]->name();
				path = ATC::String::str_replace(path,"morphBinaryFile ","");
				path = ATC::String::str_replace(path,"\"","");
				return path;
			}

			void RootNode::binaryMorphFilePath(std::string fileName)
			{
				if(fileName.find("\"") == std::string::npos)
				{
					fileName = std::string("\"") + fileName + std::string("\"");
				}

				fileName = std::string("morphBinaryFile ") + fileName;

				for(unsigned int i=0;i<m_binMorphNodes.size();i++)
				{
					m_binMorphNodes[i]->name(fileName);
				}
			}

			bool RootNode::hasFigureNode()
			{
				return m_figureNode != NULL;
			}

			FigureNode* RootNode::figureNode()
			{
				if(m_figureNode == NULL)
				{
					addSubNode("figure");
				}

				return m_figureNode;
			}

			unsigned int RootNode::fileNumber()
			{
				return m_fileNumber;
			}

			void RootNode::fileNumber(unsigned int num)
			{
				std::string search  = ":" + ATC::String::toString<>(m_fileNumber);
				std::string replace = ":" + ATC::String::toString<>(num);
				m_fileNumber = num;

				_changeFileNumber(this,search,replace);
			}

			std::string RootNode::figureName()
			{
				return ATC::String::str_replace(figureNode()->find("name")->name(), "name ", "");
			}

			void RootNode::figureName(std::string name)
			{
				figureNode()->find("name")->name("name " + name);
			}

			void RootNode::_changeFileNumber(Node* curNode, std::string search, std::string replace)
			{
				curNode->name(ATC::String::str_replace(curNode->name(),search,replace));

				//Brute force, tests lots of nodes it really doesn't need to
				for(unsigned int i=0; i<curNode->subNodeCount();i++)
				{
					_changeFileNumber(curNode->subNode(i),search,replace);
				}
			}

			bool RootNode::useStubs()
			{
				return m_useStubs;
			}

			void RootNode::useStubs(bool u)
			{
				m_useStubs = u;
			}

			ActorNode* RootNode::actor(std::string actorName, bool createNode)
			{
				return item("actor",actorName,createNode);
			}

			ActorNode* RootNode::actor(unsigned int index)
			{
				return item("actor",index);
			}

			ActorList RootNode::actors()
			{
				ActorList actors;

				FOREACH(m_items["actor"],actor)
				{
					actors[actor->first] = (ActorNode*)(actor->second);
				}

				return actors;
			}

			std::vector<ActorNode*> RootNode::actorsInOrder()
			{
				std::vector<Node*> items = itemsInOrder("actor");

				std::vector<ActorNode*> actors;
				FOREACH(items, curItem)
				{
					actors.push_back(dynamic_cast<ActorNode*>(*curItem));
				}

				return actors;
			}

			unsigned int RootNode::actorCount()
			{
				return actors().size();
			}

			ActorNode* RootNode::addActor(std::string newBoneName, std::string parentBoneName, ATC::Math::Vector start, ATC::Math::Vector end)
			{
				//Add to figure node
				figureNode()->addNewBone(newBoneName, parentBoneName);

				//Get the file number and create full bone name
				std::string fileNum = ATC::String::toString<>(fileNumber());
				std::string boneNameFull = newBoneName + ":" + fileNum;

				//Add new stub
				addSubNode(std::string("actor ") + boneNameFull, stubInsertionPoint())
					->addSubNode("storageOffset 0 0 0")->parent()
					->addSubNode("geomHandlerGeom 13 " + newBoneName);

				//Add new bone and basic bone structure
				addSubNode(std::string("actor ") + boneNameFull, dynamic_cast<ATC::Poser::Node*>(figureNode()))
					->addSubNode(std::string("name ") + newBoneName)->parent()
					->addSubNode("on")->parent()
					->addSubNode("bend 1")->parent()
					->addSubNode("animatableOrigin 0")->parent()
					->addSubNode("dynamicsLock\t\t0")->parent()
					->addSubNode("hidden 0")->parent()
					->addSubNode("addToMenu 1")->parent()
					->addSubNode("castsShadow \t1")->parent()
					->addSubNode("includeInDepthCue 1")->parent()
					->addSubNode("useZBuffer 1")->parent()
					->addSubNode("parent " + parentBoneName + ":" + fileNum)->parent()
					->addSubNode("creaseAngle 80")->parent()
					->addSubNode("channels")->parent()
					->addSubNode("endPoint 0 0 0")->parent()
					->addSubNode("origin 0 0 0")->parent()
					->addSubNode("orientation 0 0 0")->parent()
					->addSubNode("displayOrigin 0")->parent()
					->addSubNode("displayMode USEPARENT")->parent()
					->addSubNode("customMaterial 0")->parent()
					->addSubNode("locked 0")->parent()
					->addSubNode("backfaceCull 0")->parent()
					->addSubNode("visibleInReflections 1")->parent()
					->addSubNode("visibleInRender 1")->parent()
					->addSubNode("visibleInCamera 1")->parent()
					->addSubNode("visibleInIDL 1")->parent()
					->addSubNode("displacementBounds 0")->parent()
					->addSubNode("shadingRate 0.2")->parent()
					->addSubNode("smoothPolys 1");

				//Get the relevant bones
				ActorNode* newBone = actor(newBoneName);
				ActorNode* parentBone = actor(parentBoneName);

				//Set the origin and endpoint
				newBone->origin(start);
				newBone->endPoint(end);

				//TODO:  Calculate the orientation

				//Generate the default channels
				newBone->channels()->createDefaultChannels();

				//Create channels in parent actor
				parentBone->channels()->createChannelsFor(newBoneName);

				return newBone;
			}

			PropList RootNode::props()
			{
				PropList props;

				FOREACH(m_items["prop"],prop)
				{
					props[prop->first] = (PropNode*)(prop->second);
				}

				FOREACH(m_items["hairProp"],prop)
				{
					props[prop->first] = (PropNode*)(prop->second);
				}

				return props;
			}

			unsigned int RootNode::propCount()
			{
				return props().size();
			}

			Node* RootNode::stubActor(std::string actorName)
			{
				return m_stubItems["actor"][actorName];
			}

			Node* RootNode::stubActor(unsigned int index)
			{
				return stubItem("actor",index);
			}

			PropNode* RootNode::prop(std::string propName, bool createNode)
			{
				return (PropNode*)item("prop",propName,createNode);
			}

			PropNode* RootNode::prop(unsigned int index)
			{
				return (PropNode*)item("prop",index);
			}

			std::vector<PropNode*> RootNode::propsInOrder()
			{
				std::vector<Node*> items = itemsInOrder("prop");

				std::vector<PropNode*> props;
				FOREACH(items, curItem)
				{
					props.push_back(dynamic_cast<PropNode*>(*curItem));
				}

				return props;
			}

			PropStubNode* RootNode::stubProp(std::string propName)
			{
				return (PropStubNode*)stubItem("prop",propName);
			}

			PropStubNode* RootNode::stubProp(unsigned int index)
			{
				return (PropStubNode*)stubItem("prop",index);
			}

			ActorNode* RootNode::item(std::string type, std::string itemName, bool createNode)
			{
				if(createNode && m_items[type].find(itemName) == m_items[type].end())
				{
					addSubNode(type + " " + itemName);
				}

				return (ActorNode*)(m_items[type][itemName]);
			}

			ActorNode* RootNode::item(std::string type, unsigned int index)
			{
				NodeMap::iterator iter = m_items[type].begin();
				for(unsigned int i=0;i<index;i++) iter++;
				return (ActorNode*)(iter->second);
			}

			std::vector<Node*> RootNode::itemsInOrder(std::string type)
			{
				return m_itemsInOrder[type];
			}

			Node* RootNode::stubItem(std::string type, std::string itemName)
			{
				return m_stubItems[type][itemName];
			}

			Node* RootNode::stubItem(std::string type, unsigned int index)
			{
				NodeMap::iterator iter = m_stubItems[type].begin();
				for(unsigned int i=0;i<index;i++) iter++;
				return iter->second;
			}

			std::set<std::string> RootNode::boneNames()
			{
				std::set<std::string> bones;

				FOREACH(m_items,itemList)
				{
					FOREACH(itemList->second,item)
					{
						bones.insert(item->first);
					}
				}

				return bones;
			}

			Node* RootNode::stubInsertionPoint()
			{
				return m_binMorphNodes.size() == 0
					? m_geomNodes[1]
					: m_binMorphNodes[1];
			}

			std::string RootNode::boneType(std::string boneName)
			{
				FOREACH(m_items,itemList)
				{
					if(itemList->second.find(boneName) != itemList->second.end())
					{
						return itemList->first;
					}
				}

				return "";
			}

			void RootNode::renameBone(std::string oldName, std::string newName)
			{
				//Rename stub
				Node* stub = stubActor(oldName);
				if(stub) stub = stub->find("geomHandlerGeom");
				if(stub) stub->name("geomHandlerGeom 13 " + newName);

				//Rename actor
				ActorNode* bone = actor(oldName);
				if(bone) bone->find("name ")->name("name " + newName);

				//Build full bone names
				std::string fileNum = ATC::String::toString<>(fileNumber());
				std::string oldNameFull = oldName + ":" + fileNum;
				std::string newNameFull = newName + ":" + fileNum;

				//change all other references
				NodeList nodes = findAll(oldNameFull,true);
				FOREACH(nodes,node)
				{
					(*node)->name(ATC::String::str_replace((*node)->name(),oldNameFull,newNameFull));
				}
			}

			std::set<std::string> RootNode::morphNames()
			{
				std::set<std::string> allMorphs;

				ActorList actorList = actors();
				FOREACH(actorList,iter)
				{
					std::set<std::string> actorMorphs = iter->second->channels()->morphNames();
					allMorphs.insert(actorMorphs.begin(),actorMorphs.end());
				}

				PropList propList = props();
				FOREACH(propList,iter)
				{
					std::set<std::string> propMorphs = iter->second->channels()->morphNames();
					allMorphs.insert(propMorphs.begin(), propMorphs.end());
				}

				return allMorphs;
			}

			MaterialList RootNode::materials()
			{
				MaterialList allMats;

				if(m_figureNode != NULL)
				{
					allMats = m_figureNode->materials();
				}

				PropList propList = props();
				FOREACH(propList, iter)
				{
					MaterialList propMats = iter->second->materials();
					allMats.insert(propMats.begin(), propMats.end());
				}

				return allMats;
			}

			std::set<std::string> RootNode::materialNames()
			{
				std::set<std::string> allMats;

				//Figure node materials
				if(m_figureNode != NULL)
				{
					allMats = m_figureNode->materialNames();
				}

				PropList propList = props();
				FOREACH(propList, iter)
				{
					std::set<std::string> propMats = iter->second->materialNames();
					allMats.insert(propMats.begin(), propMats.end());
				}

				return allMats;
			}

			void RootNode::deleteBones(std::string boneName)
			{
				boneName = ATC::String::toLower(boneName);

				std::set<std::string> boneNames;

				FOREACH(m_items, typeIter)
				{
					std::map<std::string, Node*> items = typeIter->second;
					FOREACH(items, itemIter)
					{
						std::string name = itemIter->first;
						Node* node = itemIter->second;
						if(ATC::String::toLower(name).find(boneName) != std::string::npos)
						{
							boneNames.insert(name);
						}
					}
				}

				FOREACH(boneNames, curName)
				{
					deleteBone(*curName);
				}
			}

			void RootNode::deleteBone(std::string boneName)
			{
				std::string type = boneType(boneName);

				if(m_items[type].find(boneName) == m_items[type].end()) return;

				//Recursively delete child bones
				FigureNode::BoneList children = figureNode()->getChildBones(boneName);
				FOREACH(children,childBoneName)
				{
					deleteBone(*childBoneName);
				}

				//Delete bone actors from root node
				deleteSubNode(item(type,boneName));
				deleteSubNode(stubItem(type,boneName));

				//Delete joint parameters from parent that reference the deleted bones
				std::string parentBoneName = figureNode()->getParentBone(boneName);
				ChannelsNode* channels = item(boneType(parentBoneName),parentBoneName)->channels();
				channels->deleteSubNode(channels->find(std::string("twistX ") + boneName + std::string("_twistx")));
				channels->deleteSubNode(channels->find(std::string("twistY ") + boneName + std::string("_twisty")));
				channels->deleteSubNode(channels->find(std::string("twistZ ") + boneName + std::string("_twistz")));
				channels->deleteSubNode(channels->find(std::string("jointX ") + boneName + std::string("_jointx")));
				channels->deleteSubNode(channels->find(std::string("jointY ") + boneName + std::string("_jointy")));
				channels->deleteSubNode(channels->find(std::string("jointZ ") + boneName + std::string("_jointz")));
				channels->deleteSubNode(channels->find(std::string("smoothScaleX ") + boneName + std::string("_smooX")));
				channels->deleteSubNode(channels->find(std::string("smoothScaleY ") + boneName + std::string("_smooY")));
				channels->deleteSubNode(channels->find(std::string("smoothScaleZ ") + boneName + std::string("_smooZ")));
				
				//Delete bone information from the figure node
				figureNode()->deleteBone(boneName);
			}

			bool RootNode::hasWeightMaps()
			{
				return m_hasWeightMaps;
			}

			void RootNode::hasWeightMaps(bool b)
			{
				m_hasWeightMaps = b;
			}

			void RootNode::compileWeightMaps(ATC::Geometry::Mesh* mesh)
			{
				PUSH_STATUS();
				SET_STATUS("Compiling weightmaps");

				LOG_DEBUG("Compiling weightmaps");
				std::map<std::string, std::vector<WeightMap::Weight> > rawWeights;

				LOG_DEBUG("Finding all weightmaps");
				NodeList nodes = findPath("actor > weightMap");

				FOREACH(nodes, node)
				{
					WeightMapNode* wmNode = dynamic_cast<WeightMapNode*>(*node);
					std::string mapId = wmNode->mapId();

					ActorNode* actor = dynamic_cast<ActorNode*>(wmNode->parent());
					std::string actorName = actor->actorName();

					LOG_DEBUG("Map id for node" + actorName + " - " + wmNode->name() + ": " + mapId);

					if(rawWeights.find(mapId) == rawWeights.end())
					{
						LOG_DEBUG("No existing weightmaps found.  Creating a new one.");
						rawWeights[mapId] = std::vector<WeightMap::Weight>();
					}

					std::map<unsigned int, float> weights = wmNode->weights();
					LOG_DEBUG(ATC::String::toString<>(weights.size()) + " new weights");
					
					//Keep track of which points have weights
					std::set<unsigned int> insertedIndices;

					//Insert weights into rawWeights structure
					FOREACH(weights, weightNode)
					{
						unsigned int indexLocal = weightNode->first;
						unsigned int indexTrue = mesh->trueVertexIndex(actorName, indexLocal);
						float curWeight = weightNode->second;

						WeightMap::Weight w;
						w.point = mesh->vertex(indexTrue)->location();
						w.weight = curWeight;
						rawWeights[mapId].push_back(w);
						insertedIndices.insert(indexTrue);
					}

					//Insert zero weights for the rest of the mesh group to
					//prevent weights form affecting far away points
					for(unsigned int i=0; i<mesh->group(actorName)->vertices().size(); i++)
					{
						//Get the true index
						unsigned int indexTrue = mesh->trueVertexIndex(actorName, i);
						
						//Insert a zero weight if this point does not have an actual weight
						if(insertedIndices.find(indexTrue) == insertedIndices.end())
						{
							WeightMap::Weight w;
							w.point = mesh->vertex(indexTrue)->location();
							w.weight = 0.0f;
							rawWeights[mapId].push_back(w);
						}
					}

					LOG_DEBUG(ATC::String::toString<>(rawWeights[mapId].size()) + " total weights");
				}

				LOG_DEBUG("Clearing compiled weight maps");
				m_weightMapsCompiled.clear();

				FOREACH(rawWeights, rawWeightNode)
				{
					std::string mapId = rawWeightNode->first;
					std::vector<WeightMap::Weight> weights = rawWeightNode->second;

					LOG_DEBUG("Weightmap " + mapId + " has " + ATC::String::toString<>(weights.size()) + " weights");

					m_weightMapsCompiled[mapId] = WeightMap();
					m_weightMapsCompiled[mapId].reset(weights);
				}

				LOG_DEBUG("Finished compiling weight maps");
				POP_STATUS();
			}

			WeightMap* RootNode::compiledWeightMap(std::string mapId)
			{
				if(m_weightMapsCompiled.find(mapId) != m_weightMapsCompiled.end())
				{
					return &(m_weightMapsCompiled[mapId]);
				}

				return NULL;
			}

			void RootNode::convertWeightMaps(ATC::Geometry::Mesh* oldMesh, ATC::Geometry::Mesh* newMesh, unsigned int influencePoints)
			{
				PUSH_STATUS();
				SET_STATUS("Converting weightmaps");

				LOG_INFO("Compiling weightmaps");
				compileWeightMaps(oldMesh);

				ATC::Poser::ActorList actors = this->actors();
				FOREACH(actors, curActor)
				{
					std::string msg = "Converting weight maps: " + curActor->second->actorName();
					LOG_INFO(msg);
					SET_STATUS(msg);
					std::vector<Nodes::WeightMapNode*> maps = curActor->second->weightMaps();
					FOREACH(maps, map)
					{
						(*map)->convert(oldMesh, newMesh, influencePoints);
					}
				}

				POP_STATUS();
			}

			Node* RootNode::createNode(std::string name)
			{
				Node* newNode;

				//version
				if(name.find("version") != std::string::npos)
				{
					newNode = createDefaultNode(name);
				}
				//geom
				else if(name.find("figureResFile") != std::string::npos)
				{
					newNode = createDefaultNode(name);
				}
				//binary morphs
				else if(name.find("morphBinaryFile") != std::string::npos)
				{
					newNode = createDefaultNode(name);
				}
				//figure
				else if(name == "figure")
				{
					newNode = dynamic_cast<Node*>(new FigureNode(this,name));
				}
				//only other node that isn't a bone
				else if(name.find("setGeomHandlerOffset") != std::string::npos)
				{
					newNode = createDefaultNode(name);
				}
				//bones:  actors, props, deformers, magnets, etc.
				else
				{
					using namespace ATC::String;

					std::string type = explode(" ",name)[0];
					std::string boneName = explode(":",str_replace(trim(name),type +" ",""))[0];
					if(m_useStubs && m_stubItems[type].find(boneName) == m_stubItems[type].end())
					{
						newNode = 
							type == "prop" || type == "hairProp"
								? dynamic_cast<Node*>(new PropStubNode(this,name))
								: new Node(this,name);
					}
					else
					{
						newNode = dynamic_cast<Node*>(
							type == "prop" || type == "hairProp"
								? new PropNode(this,name)
								: new ActorNode(this,name));
					}
				}

				return newNode;
			}

			void RootNode::postAddNode(Node* newNode)
			{
				std::string name = newNode->name();

				//geom
				if(name.find("figureResFile") != std::string::npos)
				{
					m_geomNodes.push_back(newNode);
				}
				//binary morphs
				else if(name.find("morphBinaryFile") != std::string::npos)
				{
					m_binMorphNodes.push_back(newNode);
				}
				//version
				else if(name.find("version") != std::string::npos)
				{
					m_versionNode = newNode;
				}
				//figure
				else if(name == "figure")
				{
					m_figureNode = (FigureNode*)newNode;
				}
				//only other node that isn't a bone
				else if(name.find("setGeomHandlerOffset") != std::string::npos)
				{
				}
				//bones:  actors, props, deformers, magnets, etc.
				else
				{
					using namespace ATC::String;

					std::string type = explode(" ",name)[0];
					std::vector<std::string> boneParts = explode(":",str_replace(trim(name),type +" ",""));
					std::string boneName = boneParts[0];
					if(boneParts.size() > 1) m_fileNumber = ATC::String::fromString<unsigned int>(boneParts[1]);
					if(m_useStubs && m_stubItems[type].find(boneName) == m_stubItems[type].end())
					{
						m_stubItems[type][boneName] = newNode;
					}
					else
					{
						m_items[type][boneName] = newNode;
						m_itemsInOrder[type].push_back(newNode);
					}
				}
			}

			void RootNode::postDeleteNode(Node* deletedNode)
			{
				//TODO: Check if an actor, stub actor, or geometry node was deleted
				if(m_versionNode == deletedNode) m_versionNode = NULL;
				if(m_figureNode == deletedNode) m_figureNode = NULL;
				if(m_geomNodes[0] == deletedNode) m_geomNodes[0] = NULL;
				if(m_geomNodes[1] == deletedNode) m_geomNodes[1] = NULL;

				if(m_binMorphNodes.size() > 0)
				{
					if(m_binMorphNodes[0] == deletedNode) m_binMorphNodes[0] = NULL;
					if(m_binMorphNodes[1] == deletedNode) m_binMorphNodes[1] = NULL;
				}

				FOREACH(m_items,itemList)
				{
					FOREACH(itemList->second,item)
					{
						if(item->second == deletedNode)
						{
							itemList->second.erase(item);
							return;
						}
					}
				}

				FOREACH(m_items,itemList)
				{
					FOREACH(itemList->second,item)
					{
						if(item->second == deletedNode)
						{
							itemList->second.erase(item);
							return;
						}
					}
				}
			}
		}
	}
}
