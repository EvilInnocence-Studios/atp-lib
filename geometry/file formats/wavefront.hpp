#ifndef GEOMETRY_WAVEFRONT_H
#define GEOMETRY_WAVEFRONT_H

#include <vector>
#include <string>
#include <map>
#include <iostream>
#include <exception>

#include "atc/geometry/mesh/mesh.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace File
		{
			class Wavefront
			{
				public:
					class BadNormalException : public std::exception{};
					class BadTextureException : public std::exception{};
					class BadVertexException : public std::exception{};

					static std::auto_ptr<Mesh> load(std::string fileName, bool verticesOnly = false);
					static void save(std::string fileName, Mesh* mesh);

				private:
					static void loadLine(Mesh* mesh, std::string line, std::string& curMaterial, std::string& curGroup, bool verticesOnly);

					static void loadVertex(Mesh* mesh, std::vector<std::string> split);
					static void loadTexture(Mesh* mesh, std::vector<std::string> split);
					static void loadNormal(Mesh* mesh, std::vector<std::string> split);
					static void loadFace(Mesh* mesh, std::vector<std::string> split, std::string curMaterial, std::string curGroup);
					static void loadMaterial(Mesh* mesh, std::vector<std::string> split, std::string& curMaterial);
					static void loadGroup(std::vector<std::string> split, std::string& curGroup);

					static void exportVertex(std::ostream& out, Vertex* v);
					static void exportTexture(std::ostream& out, Vertex* t);
					static void exportNormal(std::ostream& out, Vertex* n);
					static void exportFaces(std::ostream& out, Mesh* mesh);
					static void exportFace(Mesh* mesh, std::ostream& out, Face* f);
			};
		}
	}
}

#endif