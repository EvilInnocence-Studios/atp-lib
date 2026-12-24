#ifndef alchemy_rigging_skinweights_h
#define alchemy_rigging_skinweights_h

#include "atc/math/vector.hpp"

#include <map>
#include <string>
#include <vector>

namespace ATC
{
	namespace Alchemy
	{
		namespace Rigging
		{
			typedef std::map<unsigned int, float> BoneWeights;
			typedef std::map<unsigned int, float> VertexWeights;
			class SkinWeights
			{
				public:
					void loadFromFile(std::string fileName);
					void loadFromString(std::string text);

					void clear();

					BoneWeights getBoneWeights(std::string boneName);
					BoneWeights getBoneWeights(unsigned int index);

					VertexWeights getVertexWeights(unsigned int index);
					ATC::Math::Vector getVertexLocation(unsigned int index);
					unsigned int getVertexCount();

					std::string getBoneName(unsigned int index);
					unsigned int getBoneIndex(std::string boneName);


				private:
					std::vector<std::string> m_bones;
					std::map<std::string, unsigned int> m_boneIndex;

					std::map<unsigned int, ATC::Math::Vector> m_vertices;

					std::map<unsigned int, BoneWeights> m_boneWeights;
					std::map<unsigned int, VertexWeights> m_vertexWeights;
					
			};
		}
	}
}

#endif
