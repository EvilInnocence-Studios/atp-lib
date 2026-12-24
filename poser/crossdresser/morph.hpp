#ifndef xd_morph_h
#define xd_morph_h

#include "atc/poser.hpp"
#include "atc/geometry.hpp"
#include "atc/algorithms.hpp"

#include <string>

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class Transformer;

			class Morph
			{
				public:
					class Options
					{
						public:
							Options();

							float value;
							std::string target;
							std::set<std::string> rigidMats;
							bool conformToRigid;
							bool useSkirt;
					};

					Morph();
					virtual ~Morph();

					virtual std::auto_ptr<ATC::Geometry::Mesh> morph(ATC::Geometry::Mesh* baseObject, Options options) = 0;

					ATC::Poser::MorphOptions options();
					void options(ATC::Poser::MorphOptions options);

					virtual void setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph) = 0;

					void setResolution(unsigned int x, unsigned int y, unsigned int z, ATC::Math::Vector min, ATC::Math::Vector max);
					unsigned int xRes();
					unsigned int yRes();
					unsigned int zRes();
					ATC::Math::Vector min();
					ATC::Math::Vector max();

					void setBaseFigure(std::string base);

					std::string id();
					void id(std::string id);

					virtual std::auto_ptr<ATC::Geometry::Mesh> getBaseObject() = 0;
					virtual std::auto_ptr<ATC::Geometry::Mesh> getTargetObject() = 0;

					bool load(std::string fileName);
					void save(std::string fileName);

				protected:
					ATC::Geometry::Operators::FFD* _makeFFD(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph);

					virtual bool _load(boost::archive::binary_iarchive& archive) = 0;
					virtual void _save(boost::archive::binary_oarchive& archive) = 0;
					std::string _base();

				private:
					std::string m_baseFigure;
					ATC::Poser::MorphOptions m_options;
					unsigned int m_xRes, m_yRes, m_zRes;
					ATC::Math::Vector m_min, m_max;
					std::string m_id;
			};

			class FigureMorph : public Morph
			{
				public:
					FigureMorph(std::string algorithm = "N");
					~FigureMorph();

					virtual std::auto_ptr<ATC::Geometry::Mesh> morph(ATC::Geometry::Mesh* baseObject, Options options);

					void setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph);
					std::auto_ptr<ATC::Geometry::Mesh> getBaseObject();
					std::auto_ptr<ATC::Geometry::Mesh> getTargetObject();

					void load(std::string baseFileName);

				protected:
					virtual bool _load(boost::archive::binary_iarchive& archive);
					virtual void _save(boost::archive::binary_oarchive& archive);

				private:
					std::string  m_algorithm;
					ATC::Geometry::Operators::FFD* m_ffd;
					ATC::Algorithms::Transformer* m_nnTransformer;
			};

			class UniversalMorph : public Morph
			{
				public:
					UniversalMorph();

				protected:
					virtual bool _load(boost::archive::binary_iarchive& archive) = 0;
					virtual void _save(boost::archive::binary_oarchive& archive) = 0;
					std::auto_ptr<ATC::Geometry::Mesh> _convert(ATC::Geometry::Mesh* baseObject, std::string target, std::string base = "");
			};

			class UniversalFFDMorph : public UniversalMorph
			{
				public:
					UniversalFFDMorph();
					~UniversalFFDMorph();

					virtual std::auto_ptr<ATC::Geometry::Mesh> morph(ATC::Geometry::Mesh* baseObject, Options options);

					void setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph);
					std::auto_ptr<ATC::Geometry::Mesh> getBaseObject();
					std::auto_ptr<ATC::Geometry::Mesh> getTargetObject();

				protected:
					virtual bool _load(boost::archive::binary_iarchive& archive);
					virtual void _save(boost::archive::binary_oarchive& archive);

				private:
					ATC::Geometry::Operators::FFD* m_ffd;
			};

			class UniversalNNMorph : public UniversalMorph
			{
				public:
					UniversalNNMorph();
					~UniversalNNMorph();
					virtual std::auto_ptr<ATC::Geometry::Mesh> morph(ATC::Geometry::Mesh* baseObject, Options options);

					void setBaseMesh(ATC::Geometry::Mesh* mesh);
					void setTargetMesh(ATC::Geometry::Mesh* mesh);

					void setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph);
					std::auto_ptr<ATC::Geometry::Mesh> getBaseObject();
					std::auto_ptr<ATC::Geometry::Mesh> getTargetObject();

				protected:
					virtual bool _load(boost::archive::binary_iarchive& archive);
					virtual void _save(boost::archive::binary_oarchive& archive);

				private:
					ATC::Geometry::Mesh* m_baseMesh;
					ATC::Geometry::Mesh* m_morphedMesh;
			};
		}
	}
}

#endif
