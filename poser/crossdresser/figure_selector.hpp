#ifndef figure_selector_h
#define figure_selector_h

#include "atc/poser.hpp"

#include <map>
#include <string>
#include <set>

#include <boost/serialization/string.hpp>
#include <boost/serialization/set.hpp>
#include <boost/serialization/map.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class FigureSelector
			{
				public:
					void processFigures(std::string rootDir);
					void addFigure(std::string figure, ATC::Poser::Nodes::RootNode* cr2File);

					std::string selectFigure(ATC::Poser::Nodes::RootNode* clothing);

					void serialize(std::string fileName);
					void unserialize(std::string fileName);

					template<class Archive>
					void serialize(Archive & ar, const unsigned int version)
					{
						ar & boost::serialization::make_nvp("figures",m_figures);
					}

				private:
					std::map<std::string, std::set<std::string> > m_figures;
			};
		}
	}
}

#endif
