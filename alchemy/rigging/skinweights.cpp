#include "skinweights.hpp"

#include "atc/file.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Rigging
		{
			void SkinWeights::loadFromFile(std::string fileName)
			{
				loadFromString(ATC::File::getContents(fileName));
			}

			void SkinWeights::loadFromString(std::string text)
			{
				clear();

				std::vector<std::string> lines = ATC::String::explode("\n", text);
				m_bones = ATC::String::explode(" ", ATC::String::trim(lines[0]));

				for(unsigned int index = 0; index < m_bones.size(); index++)
				{
					m_boneIndex[m_bones[index]] = index;
				}

				for(unsigned int line = 1; line < lines.size(); line++)
				{
					std::vector<std::string> lineParts = ATC::String::explode(" ", ATC::String::trim(lines[line]));

					std::vector<std::string> idParts = ATC::String::explode(":", ATC::String::trim(lineParts[0]));
					unsigned int vertexIndex = ATC::String::fromString<unsigned int>(ATC::String::trim(idParts[0]));
					ATC::Math::Vector location = ATC::Math::Vector::fromString(ATC::String::trim(idParts[1]));
					m_vertices[vertexIndex] = location;

					for(unsigned int weight = 1; weight < lineParts.size(); weight++)
					{
						std::vector<std::string> weightParts = ATC::String::explode(":", ATC::String::trim(lineParts[weight]));
						unsigned int boneIndex = ATC::String::fromString<unsigned int>(ATC::String::trim(weightParts[0]));
						float weightAmt = ATC::String::fromString<float>(ATC::String::trim(weightParts[1]));

						m_boneWeights[boneIndex][vertexIndex] = weightAmt;
						m_vertexWeights[vertexIndex][boneIndex] = weightAmt;
					}
				}
			}

			void SkinWeights::clear()
			{
				m_bones.clear();
				m_boneIndex.clear();
				m_vertices.clear();
				m_boneWeights.clear();
				m_vertexWeights.clear();
			}

			BoneWeights SkinWeights::getBoneWeights(std::string boneName)
			{
				return getBoneWeights(getBoneIndex(boneName));
			}

			BoneWeights SkinWeights::getBoneWeights(unsigned int index)
			{
				return m_boneWeights.find(index) != m_boneWeights.end() ? m_boneWeights[index] : BoneWeights();
			}

			VertexWeights SkinWeights::getVertexWeights(unsigned int index)
			{
				return m_vertexWeights.find(index) != m_vertexWeights.end() ? m_vertexWeights[index] : VertexWeights();
			}

			ATC::Math::Vector SkinWeights::getVertexLocation(unsigned int index)
			{
				return m_vertices[index];
			}

			unsigned int SkinWeights::getVertexCount()
			{
				return m_vertices.size();
			}

			std::string SkinWeights::getBoneName(unsigned int index)
			{
				return index < m_bones.size() ? m_bones[index] : "";
			}

			unsigned int SkinWeights::getBoneIndex(std::string boneName)
			{
				return m_boneIndex[boneName];
			}

		}
	}
}