#ifndef POSER_ROOT_NODE_H
#define POSER_ROOT_NODE_H

#include "../node.hpp"
#include "actor.hpp"
#include "figure.hpp"
#include "prop.hpp"
#include "../weightmap.hpp"

#include <map>
#include <vector>
#include <set>
#include <string>

namespace ATC
{
	namespace Poser
	{
		typedef std::map<std::string, Nodes::ActorNode*> ActorList;
		typedef std::map<std::string, Nodes::PropNode*> PropList;
		typedef std::map<std::string, Node*> NodeMap;

		namespace Nodes
		{
			class RootNode : public Node
			{
				public:

					RootNode();

					std::string version();
					void version(std::string newVersion);

					std::string geomPath();
					std::string geomPathRelative();
					void geomPath(std::string fileName);

					std::string binaryMorphFilePath();
					void binaryMorphFilePath(std::string fileName);

					void postDeleteNode(Node* deletedNode);

					bool hasFigureNode();
					FigureNode* figureNode();

					unsigned int fileNumber();
					void fileNumber(unsigned int num);
					std::string figureName();
					void figureName(std::string name);

					bool useStubs();
					void useStubs(bool u);

					ActorNode* actor(std::string actorName, bool createNode = false);
					ActorNode* actor(unsigned int index);
					ActorList actors();
					std::vector<ActorNode*> actorsInOrder();
					unsigned int actorCount();
					ActorNode* addActor(std::string newBoneName, std::string parentBoneName, ATC::Math::Vector start, ATC::Math::Vector end);

					PropNode* prop(std::string propName, bool createNode = false);
					PropNode* prop(unsigned int index);
					PropList props();
					std::vector<PropNode*> propsInOrder();
					unsigned int propCount();

					ActorNode* item(std::string type, std::string itemName, bool createNode = false);
					ActorNode* item(std::string type, unsigned int index);
					std::vector<Node*> itemsInOrder(std::string type);

					Node* stubActor(std::string actorName);
					Node* stubActor(unsigned int index);
					PropStubNode* stubProp(std::string propName);
					PropStubNode* stubProp(unsigned int index);
					Node* stubItem(std::string type, std::string itemName);
					Node* stubItem(std::string type, unsigned int index);

					Node* stubInsertionPoint();

					std::set<std::string> boneNames();
					std::string boneType(std::string boneName);
					void renameBone(std::string oldName, std::string newName);

					MaterialList materials();
					std::set<std::string> materialNames();

					std::set<std::string> morphNames();

					void deleteBone(std::string boneName);
					void deleteBones(std::string boneName);

					bool hasWeightMaps();
					void hasWeightMaps(bool b);
					void compileWeightMaps(ATC::Geometry::Mesh* mesh);
					WeightMap* compiledWeightMap(std::string mapId);
					void convertWeightMaps(ATC::Geometry::Mesh* oldMesh, ATC::Geometry::Mesh* newMesh, unsigned int influencePoints = 20);

					Node* createNode(std::string name);
					void postAddNode(Node* newNode);

				private:
					void _changeFileNumber(Node* curNode, std::string search, std::string replace);
					Node* m_versionNode;
					FigureNode* m_figureNode;

					bool m_useStubs, m_hasWeightMaps;

					unsigned int m_fileNumber;

					std::vector<Node*> m_geomNodes;
					std::vector<Node*> m_binMorphNodes;

					std::map<std::string, std::map<std::string,Node*> > m_items;
					std::map<std::string, std::map<std::string,Node*> > m_stubItems;

					std::map<std::string, std::vector<Node*> > m_itemsInOrder;

					std::map<std::string, WeightMap> m_weightMapsCompiled;
			};
		}
	}
}

#endif
