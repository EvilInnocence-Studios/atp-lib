#ifndef crypto_xor_h
#define crypto_xor_h

#include <vector>
#include <string>

namespace ATC
{
	namespace Crypto
	{
		class Xor
		{
			public:
				class Key : public std::vector<bool>
				{
					public:
						std::string toString();

						char byte(unsigned int byteOffset);
				};

				typedef std::vector<char> EncryptedText;

				static Key generateKey(unsigned int bits);
				static Key keyFromString(std::string keyStr);

				static EncryptedText encrypt(std::string plainText, Key key);
				static std::string decrypt(EncryptedText encryptedText, Key key);

				static std::string decryptFromFile(std::string fileName, Key key);
				static void encryptToFile(std::string fileName, Key key, std::string plainText);

				static std::string loadAndEncryptFile(std::string fileName, Key key);
		};
	}
}

#endif
