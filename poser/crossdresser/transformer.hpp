#ifndef ATC_POSER_XD_TRANSFORMER_H
#define ATC_POSER_XD_TRANSFORMER_H

#include "atc/poser/crossdresser/figure_list.hpp"
#include "atc/poser/crossdresser/morpher.hpp"
#include "atc/poser/crossdresser/morph.hpp"
#include "atc/geometry.hpp"
#include "atc/poser.hpp"

#include "boost/shared_ptr.hpp"

#include <string>
#include <set>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class UniversalNNMorph;
			class Morpher;

			class Transformer
			{
				public:
					class Options
					{
						public:
							Options();
							~Options();

							std::string toString();

							boost::shared_ptr<ATC::Poser::Nodes::RootNode> cr2File;
							std::string clothingFileName;
							std::string runtimeRoot;

							std::string from;
							std::string to;

							bool useNewAlgorithm;
							bool useSkirt;
							bool copyMaterials;
							bool includeHHF;
							bool weld;
							bool perturb;
							bool relativePaths;
							float perturbValue;

							bool regroup;
							std::set<std::string> regroupingExclusions;

							bool addSkirtHandles;
							std::string skirtHandlesPath;

							bool removeFalloffs;
							std::set<std::string> falloffBones;

							bool transferMorphs;
							std::set<std::string> morphs;
							std::set<std::string> allMorphs;

							bool useRigidGroups;
							std::set<std::string> rigidMaterials;
							std::set<std::string> allMaterials;
							bool conformToRigidGroups;

							bool addFixMorphs;
							std::set<std::string> fixMorphs;

							bool removeBones;
							std::set<std::string> bonesToRemove;
							std::set<std::string> allBones;

							bool addAdjustments;
							std::map<std::string, float> adjustmentValues;

							std::set<std::string> runtimeDirectories;

							bool saveObject;
							std::string objFileName;
							bool saveCr2File;
							std::string cr2FileName;
					};

					struct Result
					{
						std::auto_ptr<ATC::Geometry::Mesh> object;
						std::auto_ptr<ATC::Poser::Nodes::RootNode> cr2Node;
					};

					Transformer();
					~Transformer();

					void setMorpher(ATC::Poser::CrossDresser::Morpher* morpher);

					void options(Options o);
					Options options();

					void convertAsync();
					Result convert();
					Result convert(ATC::Geometry::Mesh* object, ATC::Poser::Nodes::RootNode* cr2Node = NULL, ATC::Poser::Nodes::RootNode* targetCr2File = NULL);

					ATC::Poser::CrossDresser::Regrouper* regrouper();

				protected:
					void from(std::string figure);
					std::string from();
					void to(std::string figure);
					std::string to();

				private:
					std::auto_ptr<ATC::Geometry::Mesh> transformObject(ATC::Geometry::Mesh* object, bool reuseGroups = false, bool reuseWelding = false, bool useAdjustments = true);

					void _convertMesh(ATC::Geometry::Mesh* mesh, bool useAdjustments = true);
					void _convertMeshHybrid(ATC::Geometry::Mesh* mesh, ATC::Geometry::Operators::FFD* ffd, ATC::Algorithms::Transformer* nn, ATC::Math::Vector handLocation, float handRadius);
					bool _needHandNN(ATC::Math::Vector handLocation, float handRadius, ATC::Math::Vector point);
					float _nnFactor(ATC::Math::Vector handLocation, float handRadius, ATC::Math::Vector point);

					void addConversionAdjustments(ATC::Geometry::Mesh* mesh);

					Options m_options;
					std::string m_from, m_to;
					std::string m_skirtHandlesPath;

					ATC::Geometry::Mesh* m_sourceMesh;
					ATC::Poser::Nodes::RootNode* m_sourceCr2;

					ATC::Geometry::Operators::FFD* m_fromFFDFull;
					ATC::Geometry::Operators::FFD* m_fromFFDNoHHF;
					ATC::Geometry::Operators::FFD* m_toFFDFull;
					ATC::Geometry::Operators::FFD* m_toFFDNoHHF;

					ATC::Algorithms::Transformer* m_fromNNFull;
					ATC::Algorithms::Transformer* m_fromNNNoHHF;
					ATC::Algorithms::Transformer* m_toNNFull;
					ATC::Algorithms::Transformer* m_toNNNoHHF;

					ATC::Poser::CrossDresser::Morpher* m_morpher;

					ATC::Poser::CrossDresser::Regrouper* m_regrouper;
					std::auto_ptr<ATC::Geometry::Operators::Welder> m_welder;
					std::vector<std::string> m_groups;
			};
		}
	}
}

#endif
