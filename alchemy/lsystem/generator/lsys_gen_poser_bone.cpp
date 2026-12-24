#include "poser_bone.hpp"
#include "../environment.hpp"

#include "atc/geometry.hpp"
#include "../atom.hpp"
#include "../property.hpp"

#include "atc/poser.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Generators
			{
				PoserBone::PoserBone(Environment* env) : Generator(env)
				{
				}

				void PoserBone::generate()
				{
					std::string cr2File = require("cr2File");
					std::string bone = require("group");
					std::string parent = require("parentGroup");
					bool bend = require("bend");

					ATC::Poser::Nodes::RootNode* figure = dynamic_cast<ATC::Poser::Nodes::RootNode*>((ATC::Poser::Node*)((*env())[cr2File]));

					ATC::Math::Vector start = require("origin");
					ATC::Math::Vector end = start + require("yAxis");

					figure->addActor(bone, parent, start, end);

					figure->actor(bone)->bend(bend);
				}
			}
		}
	}
}