#include "utility.hpp"

#include "atc/string.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Ogre3D
	{
		Ogre::ManualObject* convert(ATC::Geometry::Mesh* mesh, Ogre::SceneManager* scene, std::string name)
		{
			mesh->generateNormals();

			scene->destroyManualObject(name.c_str());
			Ogre::ManualObject* newObj = scene->createManualObject(name.c_str());
			newObj->setDynamic(false);

			newObj->begin("blank", Ogre::RenderOperation::OT_TRIANGLE_LIST);

			//Define vertices
			for(unsigned int i=0; i<mesh->vertices().size(); i++)
			{
				ATC::Math::Vector location = mesh->vertex(i)->location();
				ATC::Math::Vector normal = mesh->vertex(i)->averageNormal();
				newObj->position(location.x, location.y, location.z);
				newObj->normal(normal.x, normal.y, normal.z);
			}

			//Define faces
			for(unsigned int i=0; i<mesh->faces().size(); i++)
			{
				ATC::Geometry::Face* face = mesh->face(i);
				if(face->size() < 3)
				{
					continue;
				}
				else if(face->size() == 4)
				{
					unsigned int a, b, c, d;
					a = mesh->vertexIndex(face->vertex(0).vertex);
					b = mesh->vertexIndex(face->vertex(1).vertex);
					c = mesh->vertexIndex(face->vertex(2).vertex);
					d = mesh->vertexIndex(face->vertex(3).vertex);
					newObj->quad(a, b, c, d);
				}
				else
				{
					unsigned int first, prev, cur;
					first = mesh->vertexIndex(face->vertex(0).vertex);
					for(unsigned int j=2; j<face->size(); j++)
					{
						prev = mesh->vertexIndex(face->vertex(j-1).vertex);
						cur = mesh->vertexIndex(face->vertex(j).vertex);
						newObj->triangle(first, prev, cur);
					}
				}
			}

			newObj->end();

			return newObj;
		}

		Ogre::Vector3 convert(ATC::Math::Vector v)
		{
			return Ogre::Vector3(v.x, v.y, v.z);
		}

		ATC::Math::Vector convert(Ogre::Vector3 v)
		{
			return ATC::Math::Vector(v.x, v.y, v.z);
		}
	}
}
