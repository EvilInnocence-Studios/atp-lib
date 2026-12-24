#ifndef figure_list_h
#define figure_list_h

#include <string>
#include <vector>
#include <map>

#include "figure_info.hpp"

#include "atc/math.hpp"
#include "atc/algorithms.hpp"

#include <boost/serialization/string.hpp>
#include <boost/serialization/map.hpp>
#include <boost/archive/xml_oarchive.hpp>
#include <boost/archive/xml_iarchive.hpp>
#include <boost/serialization/base_object.hpp>

#define FIGURE_TYPE_FEMALE 0
#define FIGURE_TYPE_MALE   1

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class FigureList : public std::map<std::string, ATC::Poser::CrossDresser::FigureInfo*>
			{
				public:
					FigureList();
					~FigureList();

					void load(std::string figureDirectory);

					std::vector<std::string> fromFigureNames();
					std::vector<std::string> toFigureNames();

					FigureInfo* byName(std::string name);
					FigureInfo* byGeomPath(std::string path);
			};
		}
	}
}
#endif
