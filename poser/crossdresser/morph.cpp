#include "morph.hpp"

#include "atc/logging.hpp"
#include "atc/geometry.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"
#include "atc/file.hpp"
#include "atc/poser/crossdresser/transformer.hpp"

#include "boost/interprocess/sync/named_mutex.hpp"

#include <iostream>
#include <fstream>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			Morph::Options::Options()
			{
				conformToRigid = true;
				useSkirt = false;
				value = 1.0f;
			}

			Morph::Morph()
			{
			}

			Morph::~Morph()
			{
			}

			std::string Morph::id()
			{
				return m_id;
			}

			void Morph::id(std::string id)
			{
				m_id = id;
			}

			ATC::Poser::MorphOptions Morph::options()
			{
				return m_options;
			}

			void Morph::options(ATC::Poser::MorphOptions options)
			{
				m_options = options;
			}

			void Morph::save(std::string fileName)
			{
				std::ofstream outFile;
				ATC::File::createDirectory(fileName);
				outFile.open(fileName.c_str(),std::ios::binary);
				boost::archive::binary_oarchive archive(outFile);
				_save(archive);
				outFile.close();
			}

			bool Morph::load(std::string fileName)
			{
				try {
					std::ifstream inFile;
					inFile.open(fileName.c_str(),std::ios::binary);
					boost::archive::binary_iarchive archive(inFile);
					if(!_load(archive)) return false;
					inFile.close();
				}
				catch(...)
				{
					return false;
				}

				return true;
			}

			void Morph::setBaseFigure(std::string base)
			{
				m_baseFigure = base;
			}

			std::string Morph::_base()
			{
				return m_baseFigure;
			}

			void Morph::setResolution(unsigned int x, unsigned int y, unsigned int z, ATC::Math::Vector min, ATC::Math::Vector max)
			{
				m_xRes = x;
				m_yRes = y;
				m_zRes = z;
				m_min = min;
				m_max = max;
			}

			unsigned int Morph::xRes()
			{
				return m_xRes;
			}

			unsigned int Morph::yRes()
			{
				return m_yRes;
			}

			unsigned int Morph::zRes()
			{
				return m_zRes;
			}

			ATC::Math::Vector Morph::min()
			{
				return m_min;
			}

			ATC::Math::Vector Morph::max()
			{
				return m_max;
			}

			ATC::Geometry::Operators::FFD* Morph::_makeFFD(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph)
			{
				std::auto_ptr<ATC::Algorithms::Transformer> transformer(new ATC::Algorithms::Transformer(base,morph));

				ATC::Geometry::Operators::FFD* ffd = new ATC::Geometry::Operators::FFD();
				ffd->setBlockCount(xRes(), yRes(), zRes());
				ffd->setExtents(min(), max());

				for(unsigned int x=0; x<=xRes(); x++)
				{
					for(unsigned int y=0; y<=yRes(); y++)
					{
						for(unsigned int z=0; z<=zRes(); z++)
						{
							ffd->vertex(x,y,z) = transformer->convert(ffd->vertex(x, y, z));
						}
					}
				}

				return ffd;
			}

			//--------------------------------------//

			FigureMorph::FigureMorph(std::string algorithm)
			{
				m_ffd = NULL;
				m_nnTransformer = NULL;
				m_algorithm = algorithm;
			}

			FigureMorph::~FigureMorph()
			{
				if(m_ffd != NULL) delete m_ffd;
				if(m_nnTransformer != NULL) delete m_nnTransformer;
			}

			std::auto_ptr<ATC::Geometry::Mesh> FigureMorph::morph(ATC::Geometry::Mesh* baseObject, Morph::Options options)
			{
				std::auto_ptr<ATC::Geometry::Mesh> morphedMesh(new ATC::Geometry::Mesh(baseObject));

				if(m_ffd != NULL)
				{
					LOG_INFO("Applying " + id() + ": Transforming");
					m_ffd->transform(morphedMesh.get());
				}
				else if(m_nnTransformer != NULL)
				{
					m_nnTransformer->useSkirt(options.useSkirt);
					morphedMesh = m_nnTransformer->convert(baseObject);
				}

				if(options.rigidMats.size() > 0)
				{
					LOG_INFO("Applying " + id() + ": Rigid groups");
					ATC::Geometry::Operators::RigidMorpher morpher;
					morpher.makeRigid(baseObject,morphedMesh.get(),options.rigidMats,options.conformToRigid);
				}

				return morphedMesh;
			}

			void FigureMorph::setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph)
			{
				if(m_algorithm == "N")
				{
					m_nnTransformer = new ATC::Algorithms::Transformer(base,morph);
				}
				else
				{
					m_ffd = _makeFFD(base,morph);
				}
			}

			std::auto_ptr<ATC::Geometry::Mesh> FigureMorph::getBaseObject()
			{
				std::auto_ptr<ATC::Geometry::Mesh> mesh(new ATC::Geometry::Mesh());

				if(m_algorithm == "N")
				{
					ATC::Math::PointList points = m_nnTransformer->source();
					FOREACH(points,point)
					{
						mesh->addVertex(new ATC::Geometry::Vertex(*point));
					}
				}
				else
				{
					//TODO: get FFD
				}

				return mesh;
			}

			std::auto_ptr<ATC::Geometry::Mesh> FigureMorph::getTargetObject()
			{
				std::auto_ptr<ATC::Geometry::Mesh> mesh(new ATC::Geometry::Mesh());

				if(m_algorithm == "N")
				{
					ATC::Math::PointList points = m_nnTransformer->target();
					FOREACH(points,point)
					{
						mesh->addVertex(new ATC::Geometry::Vertex(*point));
					}
				}
				else
				{
					//TODO: get FFD
				}

				return mesh;
			}

			bool FigureMorph::_load(boost::archive::binary_iarchive& archive)
			{
				try{
					MorphOptions options;
					archive & options;
					this->options(options);
					archive & m_ffd;
					archive & m_nnTransformer;
				}
				catch(...)
				{
					return false;
				}

				return true;
			}

			void FigureMorph::_save(boost::archive::binary_oarchive& archive)
			{
				MorphOptions options = this->options();
				archive & options;
				archive & m_ffd;
				archive & m_nnTransformer;
			}

			//--------------------------------------//

			UniversalMorph::UniversalMorph()
			{
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalMorph::_convert(ATC::Geometry::Mesh* baseObject, std::string target, std::string base)
			{
				Transformer transformer;

				Transformer::Options options;
				options.from = base.length() == 0
					? _base()
					: base;
				options.to = target;
				options.regroup = false;
				options.saveCr2File = false;
				options.saveObject = false;
				transformer.options(options);

				return transformer.convert(baseObject).object;
			}

			//--------------------------------------//

			UniversalNNMorph::UniversalNNMorph()
			{
				m_baseMesh = NULL;
				m_morphedMesh = NULL;
			}

			UniversalNNMorph::~UniversalNNMorph()
			{
				if(m_baseMesh != NULL) delete m_baseMesh;
				if(m_morphedMesh != NULL) delete m_morphedMesh;
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalNNMorph::morph(ATC::Geometry::Mesh* baseObject, Morph::Options options)
			{
				std::auto_ptr<ATC::Geometry::Mesh> baseMesh;
				std::auto_ptr<ATC::Geometry::Mesh> morphMesh;
				if(options.target != _base())
				{
					LOG_INFO("Applying " + id() + ": Converting meshes");
					baseMesh = _convert(m_baseMesh,options.target);
					morphMesh = _convert(m_morphedMesh,options.target);
				}
				else
				{
					LOG_INFO("Applying " + id() + ": Initializing meshes");
					baseMesh.reset(new ATC::Geometry::Mesh(m_baseMesh));
					morphMesh.reset(new ATC::Geometry::Mesh(m_morphedMesh));
				}

				std::set<std::string> legGroups;
				legGroups.insert("buttock");
				legGroups.insert("thigh");
				legGroups.insert("knee");
				legGroups.insert("shin");
				legGroups.insert("calf");
				legGroups.insert("ankle");
				legGroups.insert("foot");
				legGroups.insert("toe");

				LOG_INFO("Applying " + id() + ": Creating transformer");
				ATC::Algorithms::Transformer transformer(baseMesh.get(),morphMesh.get());
				transformer.useSkirt(options.useSkirt);
				transformer.fade(0.1f);

				LOG_INFO("Applying " + id() + ": Transforming");
				std::auto_ptr<ATC::Geometry::Mesh> morphedMesh = transformer.convert(baseObject,legGroups);

				if(options.rigidMats.size() > 0)
				{
					LOG_INFO("Applying " + id() + ": Rigid groups");
					ATC::Geometry::Operators::RigidMorpher morpher;
					morpher.makeRigid(baseObject,morphedMesh.get(),options.rigidMats, options.conformToRigid);
				}

				return morphedMesh;
			}

			void UniversalNNMorph::setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph)
			{
				setBaseMesh(base);
				setTargetMesh(morph);
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalNNMorph::getBaseObject()
			{
				return std::auto_ptr<ATC::Geometry::Mesh>(new ATC::Geometry::Mesh(m_baseMesh));
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalNNMorph::getTargetObject()
			{
				return std::auto_ptr<ATC::Geometry::Mesh>(new ATC::Geometry::Mesh(m_morphedMesh));
			}

			void UniversalNNMorph::setBaseMesh(ATC::Geometry::Mesh* mesh)
			{
				m_baseMesh = new ATC::Geometry::Mesh(mesh);
			}

			void UniversalNNMorph::setTargetMesh(ATC::Geometry::Mesh* mesh)
			{
				m_morphedMesh = new ATC::Geometry::Mesh(mesh);
			}

			bool UniversalNNMorph::_load(boost::archive::binary_iarchive& archive)
			{
				try {
					MorphOptions options;
					archive & options;
					this->options(options);

					std::string base;
					archive & base;
					setBaseFigure(base);

					archive & m_baseMesh;
					m_baseMesh->postUnserialize();

					archive & m_morphedMesh;
					m_morphedMesh->postUnserialize();
				}
				catch(...)
				{
					return false;
				}

				return true;
			}

			void UniversalNNMorph::_save(boost::archive::binary_oarchive& archive)
			{
				MorphOptions options = this->options();
				archive & options;

				std::string base = _base();
				archive & base;

				m_baseMesh->preSerialize();
				archive & m_baseMesh;

				m_morphedMesh->preSerialize();
				archive & m_morphedMesh;
			}

			//--------------------------------------//

			UniversalFFDMorph::UniversalFFDMorph()
			{
				m_ffd = NULL;
			}

			UniversalFFDMorph::~UniversalFFDMorph()
			{
				if(m_ffd != NULL) delete m_ffd;
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalFFDMorph::morph(ATC::Geometry::Mesh* baseObject, Morph::Options options)
			{
				//Convert morphedMesh from options.target to morph's base figure
				LOG_INFO("Applying " + id() + ": Pre-converting object");
				std::auto_ptr<ATC::Geometry::Mesh> morphedMesh = _convert(baseObject,_base(),options.target);

				//Get copy of converted mesh
				LOG_INFO("Applying " + id() + ": Copying pre-converted object");
				std::auto_ptr<ATC::Geometry::Mesh> baseMesh(new ATC::Geometry::Mesh(morphedMesh.get()));

				//Apply the morph
				LOG_INFO("Applying " + id() + ": Transforming");
				m_ffd->allowOutOfRange(true);
				m_ffd->transform(morphedMesh.get());

				//Convert morphedMesh and unmorphed mesh from morph's base figure to options.target
				LOG_INFO("Applying " + id() + ": Post-converting objects");
				baseMesh = _convert(baseMesh.get(),options.target,_base());
				morphedMesh = _convert(morphedMesh.get(),options.target,_base());

				//Apply difference to original mesh
				LOG_INFO("Applying " + id() + ": Applying difference");
				std::auto_ptr<ATC::Geometry::Mesh> finalMorph(new ATC::Geometry::Mesh(baseObject));
				for(unsigned int i=0; i<morphedMesh->vertices().size(); i++)
				{
					finalMorph->vertex(i)->location() += morphedMesh->vertex(i)->location() - baseMesh->vertex(i)->location();
				}

				if(options.rigidMats.size() > 0)
				{
					LOG_INFO("Applying " + id() + ": Rigid groups");
					ATC::Geometry::Operators::RigidMorpher morpher;
					morpher.makeRigid(baseObject,finalMorph.get(),options.rigidMats, options.conformToRigid);
				}

				return finalMorph;
			}

			void UniversalFFDMorph::setObjects(ATC::Geometry::Mesh* base, ATC::Geometry::Mesh* morph)
			{
				m_ffd = _makeFFD(base,morph);
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalFFDMorph::getBaseObject()
			{
				//TODO: implement
				return std::auto_ptr<ATC::Geometry::Mesh>(new ATC::Geometry::Mesh());
			}

			std::auto_ptr<ATC::Geometry::Mesh> UniversalFFDMorph::getTargetObject()
			{
				//TODO: implement
				return std::auto_ptr<ATC::Geometry::Mesh>(new ATC::Geometry::Mesh());
			}

			bool UniversalFFDMorph::_load(boost::archive::binary_iarchive& archive)
			{
				try {
					MorphOptions options;
					archive & options;
					this->options(options);

					std::string base;
					archive & base;
					setBaseFigure(base);

					archive & m_ffd;
				}
				catch(...)
				{
					return false;
				}

				return true;
			}

			void UniversalFFDMorph::_save(boost::archive::binary_oarchive& archive)
			{
				MorphOptions options = this->options();
				archive & options;

				std::string base = _base();
				archive & base;

				archive & m_ffd;
			}
		}
	}
}
