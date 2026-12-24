#ifndef ATC_POSER_XD_MORPHER_H
#define ATC_POSER_XD_MORPHER_H

#include <string>
#include <map>
#include <set>

#include "atc/geometry.hpp"
#include "atc/poser.hpp"
#include "atc/poser/crossdresser/morph.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class Morph;
			class Morph::Options;

			class Morpher
			{
				public:
					class Id
					{
						public:
							std::string description();

							std::string figure;
							std::string package;
							std::string morph;
							std::string altFileName;
					};

					struct MorphData
					{
						std::string name;
						std::string type;
						std::string algorithm;
					};

					typedef std::map<std::string, Morph*> MorphList;
					typedef std::map<std::string, MorphList> MorphPackageList;
					typedef std::vector<Id> IdList;

					typedef std::map<std::string, MorphData> PackageInfo;
					typedef std::map<std::string, PackageInfo> FigureInfo;
					typedef std::map<std::string, FigureInfo> MorphInfo;

					Morpher();
					~Morpher();

					void addMorph(
						Id id,
						ATC::Geometry::Mesh* baseObj,
						ATC::Geometry::Mesh* morphObj,
						std::string baseFigure,
						std::string algorithm,
						unsigned int xRes = 0,
						unsigned int yRes = 0,
						unsigned int zRes = 0,
						ATC::Math::Vector min = ATC::Math::Vector::Null,
						ATC::Math::Vector max = ATC::Math::Vector::Null
					);

					void apply(ATC::Geometry::Mesh* mesh, Id id, Morph::Options options);
					void apply(ATC::Poser::Nodes::RootNode* cr2File, ATC::Geometry::Mesh* baseMesh, Id id, Morph::Options options);

					IdList getMorphIds(std::string figure = "", std::string package = "");
					std::set<std::string> getMorphNames(std::string figure = "", std::string package = "");
					std::set<std::string> getPackageNames(std::string figure = "");
					std::set<std::string> getFigureNames();

					Morph* getMorph(Id id);

					bool loadPackage(std::string figure, std::string package);

					std::string packageDir(std::string figure, std::string package);

				protected:
					std::string _morphFileName(Id id);

				private:
					Morph* _createMorph(std::string figure, std::string algorithm);
					bool _morphLoaded(Id id);

					bool _loadMorphs(std::string figure, std::string package);
					bool _loadMorph(Id id);

					std::map<std::string, MorphPackageList> m_morphs;
					MorphInfo m_info;
			};
		}
	}
}

#endif
