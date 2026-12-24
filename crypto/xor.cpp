#include "xor.hpp"

#include "atc/math/utility.hpp"
#include "atc/file.hpp"

#include "boost\filesystem.hpp"

namespace ATC
{
	namespace Crypto
	{
		std::string Xor::Key::toString()
		{
			std::string keyText = "";

			for(unsigned int i=0; i<size(); i++)
			{
				keyText += (*this)[i] ? "1" : "0";
			}

			return keyText;
		}

		char Xor::Key::byte(unsigned int byteOffset)
		{
			char b = 0;
			for(unsigned int i=0; i<8; i++)
			{
				unsigned int bit = (byteOffset * 8 + i) % size();
				if(at(bit))
				{
					b |= 1 << i;
				}
				else
				{
					b &= ~(1 << i);
				}
			}

			return b;
		}

		Xor::Key Xor::generateKey(unsigned int bits)
		{
			Key key;
			for(unsigned int i=0; i<bits; i++)
			{
				key.push_back(ATC::Math::rand(0, 1) == 1 ? true : false);
			}

			return key;
		}

		Xor::Key Xor::keyFromString(std::string keyStr)
		{
			Key key;
			for(unsigned int i=0; i<keyStr.size(); i++)
			{
				key.push_back(keyStr[i] == '1' ? true : false);
			}

			return key;
		}

		Xor::EncryptedText Xor::encrypt(std::string plainText, Key key)
		{
			EncryptedText encryptedText;

			for(unsigned int i=0; i<plainText.size(); i++)
			{
				encryptedText.push_back(plainText[i] ^ key.byte(i));
			}

			return encryptedText;
		}

		std::string Xor::decrypt(EncryptedText encryptedText, Key key)
		{
			std::string decryptedText;

			for(unsigned int i=0; i<encryptedText.size(); i++)
			{
				decryptedText.push_back(encryptedText[i] ^ key.byte(i));
			}

			return decryptedText;
		}
	
		std::string Xor::decryptFromFile(std::string fileName, Key key)
		{
			ATC::Crypto::Xor::EncryptedText encText;
			std::ifstream inFile(fileName.c_str(), std::ios_base::binary);
			unsigned int size;
			inFile >> size;
			for(unsigned int i=0; i<size; i++)
			{
				char curChar;
				inFile.read(&curChar,1);
				encText.push_back(curChar);
			}

			return ATC::Crypto::Xor::decrypt(encText, key);
		}

		void Xor::encryptToFile(std::string fileName, Key key, std::string plainText)
		{
			ATC::Crypto::Xor::EncryptedText encText = ATC::Crypto::Xor::encrypt(plainText,key);
			std::ofstream outFile(fileName.c_str(),std::ios_base::binary);
			outFile << encText.size();
			for(unsigned int i=0; i<encText.size(); i++)
			{
				outFile << encText[i];
			}
			outFile.close();
		}

		std::string Xor::loadAndEncryptFile(std::string fileName, Key key)
		{
			std::string plainTextFile = fileName + ".txt";
			std::string encTextFile = fileName + ".dat";

			//Load, encrypt, and save plain text options if they exist
			if(boost::filesystem::exists(plainTextFile))
			{
				encryptToFile(encTextFile, key, ATC::File::getContents(plainTextFile));
			}

			//Load encrypted options
			return decryptFromFile(encTextFile, key);
		}
	}
}
