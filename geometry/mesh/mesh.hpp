//---------------------------------------------------------------------------

#ifndef GEOMETRY_MESH_H
#define GEOMETRY_MESH_H

#include <vector>
#include <string>
#include <map>
#include <set>
#include <iostream>
#include <fstream>	

#include <boost/serialization/string.hpp>
#include <boost/serialization/map.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

#include "vertex.hpp"
#include "face.hpp"
#include "group.hpp"
#include "../diff.hpp"

namespace ATC
{
	namespace Geometry
	{
		class Vertex;
		class Face;
		class Group;
		class Diff;
		
		enum GroupType {MESH_GROUP,MESH_MATERIAL,MESH_ELEMENT};
		enum NormalMode {NORMALS_SMOOTH, NORMALS_FACETED};
		
		class Mesh
		{
			public:
				typedef std::map<std::string,Group*>::iterator MaterialIterator;
				typedef std::map<std::string,Group*>::iterator GroupIterator;
				typedef std::map<std::string,Group*> GroupList;
				typedef std::map<std::string,Group*> MaterialList;
				typedef std::vector<Face*> FaceList;
				typedef std::vector<Vertex*> VertexList;

				static const unsigned int ALL_ELEMENTS = 9999999;

				Mesh(){}
				Mesh(const Mesh& src);
				Mesh(const Mesh* src);
				virtual ~Mesh();

				void clear();
				
				void append(const Mesh* obj,bool rebuild = true);
				void append(const Mesh& obj,bool rebuild = true);
				void finalize();
				
				void addVertex(Vertex* vertex);
				void addTexture(Vertex* vertex);
				void addNormal(Vertex* vertex);
				void addFace(Face* face, std::string groupName, std::string materialName);

				void add(Diff* d);
				std::auto_ptr<Diff> subtract(Mesh* m);

				Vertex* vertex(unsigned int index);
				Vertex* texture(unsigned int index);
				Vertex* normal(unsigned int index);
				Face* face(unsigned int index);

				Group* group(std::string name);
				Group* material(std::string name);
				Group* element(unsigned int index);

				bool hasGroup(std::string name);
				bool hasMaterial(std::string name);

				void deleteVertex(unsigned int index, bool rebuild = true);
				void deleteVertex(Vertex* vertex, bool rebuild = true);
				void deleteFace(unsigned int index, bool rebuild = true);

				void generateNormals(NormalMode = NORMALS_SMOOTH);
				
				void weldVertices(std::set<unsigned int> vertices, bool rebuild = true);
				void weldVertices(std::vector<std::set<unsigned int> > vertexIndices, bool rebuild = true);

				unsigned int trueVertexIndex(std::string groupName, unsigned int groupIndex);
				unsigned int groupVertexIndex(std::string groupName, unsigned int trueIndex);

				void rebuildElements();
				void rebuildGroupIndex();
				void rebuildVertexIndex();
				void reverseFaceVertexOrdering();
				
				std::vector<Vertex*>& vertices(unsigned int elementIndex = ALL_ELEMENTS);
				ATC::Math::PointList vertexLocations(unsigned int elementIndex = ALL_ELEMENTS);
				VertexList& textures();
				VertexList& normals();
				GroupList& groups();
				MaterialList& materials();
				std::set<std::string> materialNames();
				std::set<std::string> groupNames();
				std::vector<Group*>& elements();
				FaceList& faces(unsigned int elementIndex = ALL_ELEMENTS);
				FaceList& faces(std::string groupName, GroupType type);

				unsigned int vertexIndex(Vertex* v);
				unsigned int textureIndex(Vertex* t);
				unsigned int normalIndex(Vertex* n);

				void serialize(std::string fileName);
				void unserialize(std::string fileName);

				/*NOTE: extracting and repopulating the pointers in the vertex and face sub-objects
				        is necessary to avoid stack overflow errors due to the depth-first nature of
						the serialization process and the dense graph-like nature of the mesh objects
				 */
				
				void preSerialize();
				void postUnserialize();

				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					//Unserialize mesh
					ar & m_vertices;
					ar & m_textures;
					ar & m_normals;
					ar & m_faces;
					ar & m_groups;
					ar & m_materials;
					ar & m_elements;
					ar & m_reverseVertexIndex;
					ar & m_reverseTextureIndex;
					ar & m_reverseNormalIndex;

					ar & ms_vertexElements;
					ar & ms_vertexFaces;
					ar & ms_textureElements;
					ar & ms_textureFaces;
					ar & ms_normalElements;
					ar & ms_normalFaces;
					ar & ms_faceGroups;
					ar & ms_faceMaterials;
					ar & ms_faceElements;
				}
				
			private:
				void preSerializeVertexList(std::vector<Vertex*>& vList,std::vector<Group*>& elements, std::vector<std::vector<Face*> >& faces);
				void preSerializeFaces();

				void postUnserializeVertexList(std::vector<Vertex*>& vList,std::vector<Group*>& elements, std::vector<std::vector<Face*> >& faces);
				void postUnserializeFaces();

				VertexList m_vertices;
				VertexList m_textures;
				VertexList m_normals;
				FaceList m_faces;
				GroupList m_groups;
				MaterialList m_materials;
				std::vector<Group*> m_elements;

				std::map<Vertex*,unsigned int> m_reverseVertexIndex;
				std::map<Vertex*,unsigned int> m_reverseTextureIndex;
				std::map<Vertex*,unsigned int> m_reverseNormalIndex;

				//Temporary serialization structures
				std::vector<Group*> ms_vertexElements;
				std::vector<std::vector<Face*> > ms_vertexFaces;

				std::vector<Group*> ms_textureElements;
				std::vector<std::vector<Face*> > ms_textureFaces;

				std::vector<Group*> ms_normalElements;
				std::vector<std::vector<Face*> > ms_normalFaces;

				std::vector<Group*> ms_faceGroups;
				std::vector<Group*> ms_faceMaterials;
				std::vector<Group*> ms_faceElements;
		};
	}
}

#endif
