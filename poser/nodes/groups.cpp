#include "channels.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace Nodes
		{
			GroupsNode* GroupsNode::group(std::string name, bool createNode)
			{
				if(name!="" && createNode && !hasGroup(name))
				{
					addSubNode("groupNode " + name)
						->addSubNode("collapsed 1");
				}

				return name=="" ? this : m_groups[name];
			}

			Node* GroupsNode::parameter(std::string name, bool createNode)
			{
				if(name!="" && createNode && !hasParameter(name))
				{
					addSubNode("parmNode " + name);
				}

				return m_parameters[name];
			}

			bool GroupsNode::hasGroup(std::string name)
			{
				return m_groups.find(name) != m_groups.end();
			}

			bool GroupsNode::hasParameter(std::string name)
			{
				return m_parameters.find(name) != m_parameters.end();
			}

			Node* GroupsNode::createNode(std::string name)
			{
				Node* newNode;

				//channels
				if(name.find("groupNode ") != std::string::npos)
				{
					using namespace ATC::String;
					std::string groupName = str_replace(trim(name),"groupNode ","");
					newNode = dynamic_cast<Node*>(new GroupsNode(this,name));
				}
				else if(name.find("parmNode ") != std::string::npos)
				{
					using namespace ATC::String;
					std::string paramName = str_replace(trim(name),"parmNode ","");
					newNode =  createDefaultNode(name);
				}
				else
				{
					newNode = createDefaultNode(name);
				}

				return newNode;
			}

			void GroupsNode::postAddNode(Node* newNode)
			{
				using namespace ATC::String;

				std::string name = newNode->name();

				//channels
				if(name.find("groupNode ") != std::string::npos)
				{
					std::string groupName = str_replace(trim(name),"groupNode ","");
					m_groups[groupName] = dynamic_cast<GroupsNode*>(newNode);
				}
				else if(name.find("parmNode ") != std::string::npos)
				{
					std::string paramName = str_replace(trim(name),"parmNode ","");
					m_parameters[paramName] = newNode;
				}
			}
		}
	}
}
