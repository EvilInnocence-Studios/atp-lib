#ifndef POSER_UTILITY_H
#define POSER_UTILITY_H

#include <string>
#include <vector>
#include <set>

#include "atc/geometry.hpp"
#include "atc/poser/nodes/root.hpp"
#include "atc/poser/nodes/actor.hpp"

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Poser
	{
		//This function only works on files in the libraries or geometries folders
		std::string relativePath(std::string fileName);

		bool inRuntime(std::string fileName);

		std::string getRuntimeRoot(std::string fileName);

		std::string getFullPath(std::string relativePath, std::string runtimeRoot);

		std::string findFile(std::string file, std::set<std::string> runtimes = std::set<std::string>());

		void mirrorObject(ATC::Geometry::Mesh* obj);

		void addFBMInjection(ATC::Poser::Nodes::RootNode* pp2File, std::string morphName, std::vector<std::string> bones, std::string groupName = "");

		void copyJointParameters(ATC::Poser::Nodes::ActorNode* src, ATC::Poser::Nodes::ActorNode* dest);

		void copyMaterials(ATC::Poser::Nodes::RootNode* src, ATC::Poser::Nodes::RootNode* dest);

		void removeFalloffs(Nodes::RootNode* cr2File, std::string actorName);

		std::string nextWeightMapId();

		std::auto_ptr<ATC::Geometry::Mesh> extractMorph(std::string morphName, Nodes::RootNode* cr2File, ATC::Geometry::Mesh* baseMesh);

		class MorphOptions
		{
			public:
				MorphOptions() : conforming(false), fbm(false), jcm(false) {}
				bool conforming;
				bool fbm;
				bool jcm;
				std::string jcmBone;
				std::string jcmAxis;
				std::string jcmValue;

				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & boost::serialization::make_nvp("conforming",conforming);
					ar & boost::serialization::make_nvp("fbm",fbm);
					ar & boost::serialization::make_nvp("jcm",jcm);
					ar & boost::serialization::make_nvp("jcmBone",jcmBone);
					ar & boost::serialization::make_nvp("jcmAxis",jcmAxis);
					ar & boost::serialization::make_nvp("jcmValue",jcmValue);
				}
		};

		void addMorph(
			std::string morphName,
			Nodes::RootNode* cr2File,
			ATC::Geometry::Mesh* baseMesh,
			ATC::Geometry::Mesh* morphMesh,
			MorphOptions options);
	}
}

#endif
