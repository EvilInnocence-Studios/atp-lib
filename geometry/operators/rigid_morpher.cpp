#include "rigid_morpher.hpp"

#include "atc/math/vector.hpp"
#include "atc/algorithms/transformer.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			RigidMorpher::RigidMorpher()
			{
			}

			void RigidMorpher::makeRigid(ATC::Geometry::Mesh* originalObject, ATC::Geometry::Mesh* newObject, std::set<std::string> rigidGroups, bool conformToRigid)
			{
				//Get rigid groups
				std::vector<std::set<unsigned int> > vertexGroups = getRigidGroups(originalObject, rigidGroups);

				//Get all rigid vertex indices
				std::set<unsigned int> vertexIndices;
				FOREACH(vertexGroups,indexList)
				{
					FOREACH((*indexList),index)
					{
						vertexIndices.insert(*index);
					}
				}

				//Get original transformed points;
				std::vector<ATC::Math::Vector> originalPoints;
				FOREACH(vertexIndices,index)
				{
					originalPoints.push_back(newObject->vertex(*index)->location());
				}

				//Re-transform each rigid group
				FOREACH(vertexGroups,vertices)
				{
					std::set<unsigned int> vertexList = *vertices;

					//Get average translation
					ATC::Math::Vector avgInitial, avgFinal;
					avgInitial = ATC::Math::Vector::Null;
					avgFinal = ATC::Math::Vector::Null;
					getAvgDelta(originalObject, newObject, vertexList, avgInitial, avgFinal);

					//Get average rotation
					ATC::Math::Vector axis;
					float angle;
					axis = ATC::Math::Vector::Null;
					angle = 0.0f;
					getAvgRotation(originalObject, newObject, vertexList, avgInitial, avgFinal, axis, angle);

					//Get average scaling factor
					float scaling = getAvgScaling(originalObject, newObject, vertexList, avgInitial, avgFinal);

					FOREACH(vertexList,index)
					{
						ATC::Math::Vector point = originalObject->vertex(*index)->location();

						//Move to origin
						point -= avgInitial;

						//Rotate about the calculated axis by the calculated angle
						point = point.rotate(axis,angle);

						//Scale by the calculated scaling factor
						point *= scaling;

						//Move back from origin
						point += avgFinal;

						//Set the new point
						newObject->vertex(*index)->location(point);
					}
				}

				//Get rigidly transformed points;
				std::vector<ATC::Math::Vector> rigidPoints;
				FOREACH(vertexIndices,index)
				{
					rigidPoints.push_back(newObject->vertex(*index)->location());
				}

				//Create transformer
				if(conformToRigid)
				{
					ATC::Algorithms::Transformer transformer;
					transformer.addDiff(originalPoints,rigidPoints);
					transformer.numFixedPoints(30);
					transformer.fade(0.01f);
					transformer.rebuild();
				
					//Re-transform mesh
					std::auto_ptr<ATC::Geometry::Mesh> convertedObj = transformer.convert(newObject);

					//Set transformed vertices
					std::vector<ATC::Math::Vector> vertices = convertedObj->vertexLocations();
					for(unsigned int index = 0; index < vertices.size(); index++)
					{
						newObject->vertex(index)->location(vertices[index]);
					}

					//Re-fix rigid groups
					unsigned int i = 0;
					FOREACH(vertexIndices,index)
					{
						newObject->vertex(*index)->location(rigidPoints[i]);
						i++;
					}
				}
			}

			std::vector<std::set<unsigned int> > RigidMorpher::getRigidGroups(ATC::Geometry::Mesh* object, std::set<std::string> rigidGroups)
			{
				//Get elements from materials
				std::set<ATC::Geometry::Group*> elements;
				FOREACH(rigidGroups,mat)
				{
					ATC::Geometry::Mesh::FaceList faces = object->material(*mat)->faces();
					FOREACH(faces,face)
					{
						elements.insert((*face)->element());
					}
				}

				//Get vertices for each element
				std::vector<std::set<unsigned int> > vertexGroups;
				FOREACH(elements,element)
				{
					std::set<unsigned int> curVertices;
					curVertices.clear();

					ATC::Geometry::Mesh::VertexList vertices = (*element)->vertices();
					FOREACH(vertices,vertex)
					{
						curVertices.insert(object->vertexIndex(*vertex));
					}
					vertexGroups.push_back(curVertices);
				}

				return vertexGroups;
			}

			void RigidMorpher::getAvgDelta(
				ATC::Geometry::Mesh* originalObject,
				ATC::Geometry::Mesh* newObject,
				std::set<unsigned int> vertices,
				ATC::Math::Vector& avgInitial,
				ATC::Math::Vector& avgFinal
			)
			{
				avgInitial.Set(0.0f,0.0f,0.0f);
				avgFinal.Set(0.0f,0.0f,0.0f);

				FOREACH(vertices,index)
				{
					avgInitial += originalObject->vertex(*index)->location();
					avgFinal += newObject->vertex(*index)->location();
				}

				avgInitial /= (float)vertices.size();
				avgFinal /= (float)vertices.size();
			}

			void RigidMorpher::getAvgRotation(
				ATC::Geometry::Mesh* originalObject,
				ATC::Geometry::Mesh* newObject,
				std::set<unsigned int> vertices,
				ATC::Math::Vector avgInitial,
				ATC::Math::Vector avgFinal,
				ATC::Math::Vector& axis,
				float& angle
			)
			{
				// Calculate best fit rotation axis wieghted by the rotation angle of each vertex
				axis.Set(0.0f,0.0f,0.0f);
				FOREACH(vertices,index)
				{
					ATC::Math::Vector initialDiff = originalObject->vertex(*index)->location() - avgInitial;
					ATC::Math::Vector finalDiff = newObject->vertex(*index)->location() - avgFinal;

					ATC::Math::Vector curAxis = (finalDiff^initialDiff).normalize();
					float weight = 1.0f - finalDiff*initialDiff;
					axis += curAxis * weight;
				}
				axis = axis.normalize();

				// Calculate rotation angles for points around the calculated rotation axis
				angle = 0.0f;
				FOREACH(vertices,index)
				{
					ATC::Math::Vector initialDiff = originalObject->vertex(*index)->location() - avgInitial;
					ATC::Math::Vector finalDiff = newObject->vertex(*index)->location() - avgFinal;

					//Get projections of diff vectors on plane perpendicular to axis
					ATC::Math::Vector projInitial	= (initialDiff - (initialDiff*axis)*axis.normalize()).normalize();
					ATC::Math::Vector projFinal		= (finalDiff	- (finalDiff*axis)*axis.normalize()).normalize();

					//Calculate the rotation angle
					float dotProd = projInitial*projFinal;
					if(dotProd > 1.0f) dotProd = 1.0f;		//Slight rounding errors sometimes make the dot product go out of bounds
					float weight = acos(dotProd);
					angle +=((projFinal^projInitial)*axis > 0) ? -weight : weight;
				}
				angle /= (float)vertices.size();
			}

			float RigidMorpher::getAvgScaling(
				ATC::Geometry::Mesh* originalObject,
				ATC::Geometry::Mesh* newObject,
				std::set<unsigned int> vertices,
				ATC::Math::Vector avgInitial,
				ATC::Math::Vector avgFinal
			)
			{
				float scaling = 0.0f;

				FOREACH(vertices,index)
				{
					float initialLength = (originalObject->vertex(*index)->location() - avgInitial).length();
					float finalLength = (newObject->vertex(*index)->location() - avgFinal).length();

					if(initialLength > 0.0f)
					{
						scaling += finalLength / initialLength;
					}
				}
				
				return scaling / (float)vertices.size();
			}
		}
	}
}