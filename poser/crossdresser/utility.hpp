#ifndef ATC_POSER_XD_UTILITY_h
#define ATC_POSER_XD_UTILITY_h

#include "atc/geometry.hpp"
#include "atc/poser.hpp"
#include "atc/poser/crossdresser/figure_list.hpp"

#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			std::auto_ptr<ATC::Geometry::Mesh> regroup(ATC::Geometry::Mesh* object);

			std::auto_ptr<ATC::Poser::Nodes::RootNode> createCr2File(
				ATC::Poser::Nodes::RootNode* templateCr2File,
				ATC::Poser::Nodes::RootNode* sourceCr2File,
				std::string target,
				std::string objFileName,
				bool removeHHF,
				bool removeFalloffs,
				std::set<std::string> falloffBones,
				bool removeBones,
				std::set<std::string> bonesToRemove,
				bool useSkirt,
				bool relativePaths
			);

			std::string figureDirectory();
			std::string morphDirectory();

			FigureList& getFigures();
			std::auto_ptr<ATC::Poser::Nodes::RootNode> targetCr2File(std::string target);
		}
	}
}

#endif
