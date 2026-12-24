#include "mesh.hpp"
#include "../diff.hpp"

#include "atc/atc.hpp"

#include <iostream>
#include <fstream>

namespace ATC
{
	namespace Geometry
	{
		Mesh::Mesh(const Mesh* src)
		{
			append(src);
		}

		Mesh::Mesh(const Mesh& src)
		{
			append(src);
		}

		Mesh::~Mesh()
		{
			clear();
		}

		void Mesh::clear()
		{
			unsigned int i;
			for(i=0;i<m_vertices.size();i++) delete(m_vertices[i]);
			m_vertices.clear();
			m_reverseVertexIndex.clear();

			for(i=0;i<m_textures.size();i++) delete(m_textures[i]);
			m_textures.clear();
			m_reverseTextureIndex.clear();

			for(i=0;i<m_normals.size();i++) delete(m_normals[i]);
			m_normals.clear();
			m_reverseNormalIndex.clear();

			for(i=0;i<m_faces.size();i++) delete(m_faces[i]);
			m_faces.clear();

			for(i=0;i<m_elements.size();i++) delete(m_elements[i]);
			m_elements.clear();

			std::map<std::string, Group*>::iterator iter;

			for(iter = m_groups.begin();iter!=m_groups.end();iter++) delete(iter->second);
			m_groups.clear();

			for(iter = m_materials.begin();iter!=m_materials.end();iter++) delete(iter->second);
			m_materials.clear();
		}

		void Mesh::append(const Mesh& obj, bool rebuild)
		{
			append(&obj,rebuild);
		}
		
		void Mesh::append(const Mesh* obj,bool rebuild)
		{
			std::map<Vertex*,Vertex*> vertexMap;

			unsigned int i;
			Vertex* newVertex;
			for(i=0;i<obj->m_vertices.size();i++)
			{
				newVertex = new Vertex(obj->m_vertices[i]);
				vertexMap[obj->m_vertices[i]] = newVertex;
				addVertex(newVertex);
			}
			for(i=0;i<obj->m_textures.size();i++)
			{
				newVertex = new Vertex(obj->m_textures[i]);
				vertexMap[obj->m_textures[i]] = newVertex;
				addTexture(newVertex);
			}
			for(i=0;i<obj->m_normals.size();i++)
			{
				newVertex = new Vertex(obj->m_normals[i]);
				vertexMap[obj->m_normals[i]] = newVertex;
				addNormal(newVertex);
			}

			for(i=0;i<obj->m_faces.size();i++)
			{
				Face* curFace = obj->m_faces[i];

				Face* newFace = new Face();

				unsigned int j;
				for(j=0;j<curFace->size();j++)
				{
					Face::Point curPoint = curFace->vertex(j);
					Face::Point newPoint;

					newPoint.vertex  = vertexMap[curPoint.vertex ];
					newPoint.texture = vertexMap[curPoint.texture];
					newPoint.normal  = vertexMap[curPoint.normal ];

					newFace->addVertex(newPoint);
				}

				newFace->group(group(curFace->groupName()));
				newFace->material(material(curFace->materialName()));

				addFace(newFace,curFace->groupName(),curFace->materialName());
			}

			if(rebuild) finalize();
		}

		void Mesh::finalize()
		{
			rebuildGroupIndex();
			rebuildElements();
			rebuildVertexIndex();
		}
		
		void Mesh::addVertex(Vertex* vertex)
		{
			m_reverseVertexIndex[vertex] = (unsigned int)(m_vertices.size());
			m_vertices.push_back(vertex);
		}

		void Mesh::addTexture(Vertex* vertex)
		{
			m_reverseTextureIndex[vertex] = (unsigned int)(m_textures.size());
			m_textures.push_back(vertex);
		}

		void Mesh::addNormal(Vertex* vertex)
		{
			m_reverseNormalIndex[vertex] = (unsigned int)(m_normals.size());
			m_normals.push_back(vertex);
		}

		void Mesh::addFace(Face* face, std::string groupName, std::string materialName)
		{
			face->group(group(groupName));
			face->material(material(materialName));
			m_faces.push_back(face);
			group(groupName)->addFace(face);
			material(materialName)->addFace(face);
		}

		void Mesh::add(Diff* d)
		{
			unsigned int i;
			for(i=0;i<m_vertices.size();i++)
			{
				m_vertices[i]->location() += d->vertex(i);
			}
		}

		std::auto_ptr<Diff> Mesh::subtract(Mesh* m)
		{
			std::auto_ptr<Diff> d(new Diff(m,this));
			return d;
		}

		Vertex* Mesh::vertex(unsigned int index)
		{
			return m_vertices[index];
		}

		Vertex* Mesh::texture(unsigned int index)
		{
			return m_textures[index];
		}

		Vertex* Mesh::normal(unsigned int index)
		{
			return m_normals[index];
		}

		Face* Mesh::face(unsigned int index)
		{
			return m_faces[index];
		}

		Group* Mesh::group(std::string name)
		{
			if(m_groups.find(name) == m_groups.end())
			{
				m_groups[name] = new Group();
				m_groups[name]->name(name);
			}

			return m_groups[name];
		}

		Group* Mesh::material(std::string name)
		{
			if(m_materials.find(name) == m_materials.end())
			{
				m_materials[name] = new Group();
				m_materials[name]->name(name);
			}

			return m_materials[name];
		}

		Group* Mesh::element(unsigned int index)
		{
			while(m_elements.size() <= index)
			{
				m_elements.push_back(new Group());
			}

			return m_elements[index];
		}

		bool Mesh::hasGroup(std::string name)
		{
			return m_groups.find(name) != m_groups.end();
		}

		bool Mesh::hasMaterial(std::string name)
		{
			return m_materials.find(name) != m_materials.end();
		}

		void Mesh::deleteVertex(unsigned int index, bool rebuild)
		{
			m_vertices.erase(m_vertices.begin() + index);
			if(rebuild) finalize();
		}

		void Mesh::deleteVertex(Vertex* vertex, bool rebuild)
		{
			deleteVertex(vertexIndex(vertex),rebuild);
		}

		void Mesh::deleteFace(unsigned int index, bool rebuild)
		{
			//TODO
		}

		void Mesh::generateNormals(NormalMode mode)
		{
			FOREACH(m_faces, face)
			{
				Face* curFace = *face;

				for(unsigned int i=0; i< curFace->size(); i++)
				{
					Face::Point& curPoint = curFace->vertex(i);

					if(curPoint.normal == NULL)
					{
						ATC::Math::Vector a, b, c, ac, ab, n;
						unsigned int nextVertex, prevVertex;

						switch(mode)
						{
							case NORMALS_SMOOTH:
							case NORMALS_FACETED:
							default:
								nextVertex = (i+1)%curFace->size();
								prevVertex = (i==0) ? curFace->size()-1 : i-1;
								a = curFace->vertex(i).vertex->location();
								b = curFace->vertex(nextVertex).vertex->location();
								c = curFace->vertex(prevVertex).vertex->location();
								ac = c - a;
								ab = b - a;
								n = (ac^ab).normalize();
								Vertex* newNormal = new Vertex(n);
								addNormal(newNormal);
								curFace->vertex(i).normal = newNormal;
								break;
						}
					}
				}
			}
		}

		void Mesh::weldVertices(std::set<unsigned int> vertices, bool rebuild)
		{
			std::vector<std::set<unsigned int> > vertexList;
			vertexList.push_back(vertices);
			weldVertices(vertexList, rebuild);
		}

		void Mesh::weldVertices(std::vector<std::set<unsigned int> > vertexIndices, bool rebuild)
		{
			//Change index lists to vertex pointer lists.
			//  We're changing around vertices, so we can't rely on indices once we start deleting vertices
			std::vector<std::vector<ATC::Geometry::Vertex*> > weldSets;
			FOREACH(vertexIndices,indexList)
			{
				if((*indexList).size() <= 1) continue;

				std::vector<ATC::Geometry::Vertex*> weldVertices;
				weldVertices.clear();
				std::set<unsigned int> weldIndices = *indexList;
				FOREACH(weldIndices,index)
				{
					weldVertices.push_back(vertex(*index));
				}
				weldSets.push_back(weldVertices);
			}

			std::set<unsigned int> verticesToDelete;
			FOREACH(weldSets,weldSet)
			{
				std::vector<ATC::Geometry::Vertex*> vertices = *weldSet;

				//Calculate average position
				ATC::Math::Vector avgLocation;
				FOREACH(vertices,curVertex)
				{
					avgLocation += (*curVertex)->location();
				}
				avgLocation /= (float)vertices.size();

				//Set first vertex's location to average position
				Vertex* firstVertex = *(vertices.begin());
				vertices.erase(vertices.begin());
				firstVertex->location(avgLocation);

				FOREACH(vertices,curVertex)
				{
					//Update face associations
					FaceList faces = (*curVertex)->faces();
					FOREACH(faces,face)
					{
						for(unsigned int i=0; i<(*face)->size(); i++)
						{
							if((*face)->vertex(i).vertex == *curVertex)
							{
								(*face)->vertex(i).vertex = firstVertex;
							}
						}
					}

					//Delete old vertex
					verticesToDelete.insert(vertexIndex(*curVertex));
				}
			}

			//Delete all vertices
			FOREACHR(verticesToDelete,index)
			{
				deleteVertex(*index,false);
			}

			if(rebuild) finalize();
		}

		unsigned int Mesh::trueVertexIndex(std::string groupName, unsigned int groupIndex)
		{
			Group* g = group(groupName);
			if(g == NULL) return groupIndex;

			if(g->vertices().size() == 0) return groupIndex;

			return m_reverseVertexIndex[group(groupName)->vertex(groupIndex)];
		}

		unsigned int Mesh::groupVertexIndex(std::string groupName, unsigned int trueIndex)
		{
			return group(groupName)->groupVertexIndex(m_vertices[trueIndex]);
		}

		void Mesh::rebuildElements()
		{
			//Create lists for unassigned elements
			std::set<Face*> unassignedFaces;
			std::set<Vertex*> unassignedVertices;

			//Clear all vertex assignments and add them to the unassigned queue
			for(unsigned int i=0; i<m_vertices.size();i++)
			{
				m_vertices[i]->element(NULL);
				unassignedVertices.insert(m_vertices[i]);
			}

			//Clear all face assignments and add them to the unassigned queue
			for(unsigned int i=0; i<m_faces.size(); i++)
			{
				m_faces[i]->element(NULL);
				unassignedFaces.insert(m_faces[i]);
			}

			//Clear all element assignments
			for(unsigned int i=0;i<m_elements.size();i++) delete(m_elements[i]);
			m_elements.clear();

			//While we still have unassigned faces
			while(unassignedFaces.size() > 0)
			{
				//Create a new element
				Group* curGroup = new Group();
				m_elements.push_back(curGroup);

				//Create lists of unvisited elements in this element
				std::set<Face*> facesToAdd;
				std::set<Vertex*> verticesToAdd;

				//Add the first unassigned face to the list of faces to add
				Face* firstFace = *(unassignedFaces.begin());
				facesToAdd.insert(firstFace);
				unassignedFaces.erase(firstFace);

				//While there is still stuff to add to this element
				while(facesToAdd.size() > 0 || verticesToAdd.size() > 0)
				{
					//Get the first unvisited face and assign it to the current element
					if(facesToAdd.size() > 0)
					{
						Face* curFace = *(facesToAdd.begin());
						facesToAdd.erase(curFace);
						curFace->element(curGroup);
						curGroup->addFace(curFace);

						//Add all of this face's vertices which are unassigned to the list of vertices to visit for this element
						for(unsigned int i=0;i<curFace->size();i++)
						{
							Vertex* curVertex = curFace->vertex(i).vertex;
							if(unassignedVertices.find(curVertex) != unassignedVertices.end())
							{
								verticesToAdd.insert(curVertex);
								unassignedVertices.erase(curVertex);
							}
						}
					}

					//Get the first unvisited vertex and assign it to the current element
					if(verticesToAdd.size() > 0)
					{
						Vertex* curVertex = *(verticesToAdd.begin());
						verticesToAdd.erase(curVertex);
						curVertex->element(curGroup);
						curGroup->addVertex(curVertex);

						//Add all of this vertex's faces which are unassigned to the list of face to visit for this element
						for(unsigned int i=0; i<curVertex->faces().size(); i++)
						{
							Face* curFace = curVertex->face(i);
							if(unassignedFaces.find(curFace) != unassignedFaces.end())
							{
								facesToAdd.insert(curFace);
								unassignedFaces.erase(curFace);
							}
						}
					}
				}
			}
		}

		void Mesh::rebuildGroupIndex()
		{
			Mesh::GroupList groupList = groups();

			//Clear the old index
			FOREACH(groupList,group)
			{
				group->second->faces().clear();
				group->second->vertices().clear();
			}

			//Rebuild the face index
			Mesh::FaceList faceList = faces();
			FOREACH(faceList,face)
			{
				(*face)->group()->addFace((*face));
			}

			//Rebuild the vertex index
			Mesh::VertexList vertexList = vertices();
			FOREACH(vertexList,vertex)
			{
				//Get this vertex's faces
				Mesh::FaceList vertexFaces = (*vertex)->faces();

				//Get a list of all groups this vertex is in
				std::set<Group*> groups;
				FOREACH(vertexFaces,face)
				{
					groups.insert((*face)->group());
				}

				//Insert the vertex into the groups
				FOREACH(groups,group)
				{
					(*group)->addVertex(*vertex);
				}
			}
		}

		void Mesh::rebuildVertexIndex()
		{
			m_reverseVertexIndex.clear();
			m_reverseTextureIndex.clear();
			m_reverseNormalIndex.clear();

			for(unsigned index=0; index<m_vertices.size(); index++)
			{
				m_reverseVertexIndex[m_vertices[index]] = index;
			}

			for(unsigned index=0; index<m_textures.size(); index++)
			{
				m_reverseTextureIndex[m_textures[index]] = index;
			}
			for(unsigned index=0; index<m_normals.size(); index++)
			{
				m_reverseNormalIndex[m_normals[index]] = index;
			}
		}

		void Mesh::reverseFaceVertexOrdering()
		{
			int i;
			for(i=0;i<(int)m_faces.size();i++)
			{
				m_faces[i]->reverseVertexOrdering();
			}
		}

		Mesh::VertexList& Mesh::vertices(unsigned int elementIndex)
		{
			if(elementIndex == ALL_ELEMENTS) return m_vertices;

			return m_elements[elementIndex]->vertices();
		}

		ATC::Math::PointList Mesh::vertexLocations(unsigned int elementIndex)
		{
			std::vector<Vertex*> verts = vertices(elementIndex);

			ATC::Math::PointList locations;
			FOREACH(verts,vertex)
			{
				locations.push_back((*vertex)->location());
			}

			return locations;
		}

		Mesh::VertexList& Mesh::textures()
		{
			return m_textures;
		}

		Mesh::VertexList& Mesh::normals()
		{
			return m_normals;
		}

		Mesh::GroupList& Mesh::groups()
		{
			return m_groups;
		}

		Mesh::MaterialList& Mesh::materials()
		{
			return m_materials;
		}

		std::set<std::string> Mesh::materialNames()
		{
			std::set<std::string> names;

			MaterialIterator iter;
			for(iter=m_materials.begin();iter!=m_materials.end();iter++)
			{
				names.insert(iter->first);
			}

			return names;
		}

		std::set<std::string> Mesh::groupNames()
		{
			std::set<std::string> names;

			GroupIterator iter;
			for(iter=m_groups.begin();iter!=m_groups.end();iter++)
			{
				names.insert(iter->first);
			}

			return names;
		}

		std::vector<Group*>& Mesh::elements()
		{
			return m_elements;
		}

		Mesh::FaceList& Mesh::faces(unsigned int elementIndex)
		{
			if(elementIndex == ALL_ELEMENTS) return m_faces;

			return m_elements[elementIndex]->faces();
		}

		std::vector<Face*>& Mesh::faces(std::string groupName, GroupType type)
		{
			if(groupName == "") return m_faces;

			return (type == MESH_GROUP)
				? group(groupName)->faces()
				: material(groupName)->faces();
		}

		unsigned int Mesh::vertexIndex(Vertex* v)
		{
			return m_reverseVertexIndex[v];
		}

		unsigned int Mesh::textureIndex(Vertex* t)
		{
			return m_reverseTextureIndex[t];
		}

		unsigned int Mesh::normalIndex(Vertex* n)
		{
			return m_reverseNormalIndex[n];
		}

		void Mesh::serialize(std::string fileName)
		{
			std::ofstream outFile;
			outFile.open(fileName.c_str(),std::ios::binary);
			boost::archive::binary_oarchive archive(outFile);

			preSerialize();
			archive << *this;

			outFile.close();
		}

		void Mesh::unserialize(std::string fileName)
		{
			std::ifstream inFile;
			inFile.open(fileName.c_str(),std::ios::binary);
			boost::archive::binary_iarchive archive(inFile);

			archive >> *this;
			postUnserialize();

			inFile.close();
		}

		void Mesh::preSerialize()
		{
			preSerializeVertexList(m_vertices,ms_vertexElements,ms_vertexFaces);
			preSerializeVertexList(m_textures,ms_textureElements,ms_textureFaces);
			preSerializeVertexList(m_normals,ms_normalElements,ms_normalFaces);
			preSerializeFaces();
		}

		void Mesh::postUnserialize()
		{
			postUnserializeVertexList(m_vertices,ms_vertexElements,ms_vertexFaces);
			postUnserializeVertexList(m_textures,ms_textureElements,ms_textureFaces);
			postUnserializeVertexList(m_normals,ms_normalElements,ms_normalFaces);
			postUnserializeFaces();
		}

		void Mesh::preSerializeVertexList(std::vector<Vertex*>& vList,std::vector<Group*>& elements, std::vector<std::vector<Face*> >& faces)
		{
			for(unsigned int i=0;i<vList.size();i++)
			{
				elements.push_back(vList[i]->element());
				vList[i]->element(NULL);
				faces.push_back(vList[i]->faces());
				vList[i]->faces().clear();
			}
		}

		void Mesh::postUnserializeVertexList(std::vector<Vertex*>& vList,std::vector<Group*>& elements, std::vector<std::vector<Face*> >& faces)
		{
			for(unsigned int i=0;i<vList.size();i++)
			{
				vList[i]->element(elements[i]);
				vList[i]->faces() = faces[i];
			}
			elements.clear();
			faces.clear();
		}

		void Mesh::preSerializeFaces()
		{
			for(unsigned int i=0;i<m_faces.size();i++)
			{
				ms_faceGroups.push_back(m_faces[i]->group());
				ms_faceMaterials.push_back(m_faces[i]->material());
				ms_faceElements.push_back(m_faces[i]->element());
				m_faces[i]->group(NULL);
				m_faces[i]->material(NULL);
				m_faces[i]->element(NULL);
			}
		}

		void Mesh::postUnserializeFaces()
		{
			for(unsigned int i=0;i<m_faces.size();i++)
			{
				m_faces[i]->group(ms_faceGroups[i]);
				m_faces[i]->material(ms_faceMaterials[i]);
				m_faces[i]->element(ms_faceElements[i]);
			}
			ms_faceGroups.clear();
			ms_faceMaterials.clear();
			ms_faceElements.clear();
		}
	}
}
