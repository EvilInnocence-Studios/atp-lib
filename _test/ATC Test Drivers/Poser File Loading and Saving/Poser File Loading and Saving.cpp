// Poser File Loading and Saving.cpp : Defines the entry point for the console application.
//

#include "atc/poser/node.cpp"

int main(int argc, char* argv[])
{
	std::string fileName1 = "K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Poser\\_files\\source.cr2";
	std::string fileName2 = "K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Poser\\_files\\target.cr2";
	std::string fileName3 = "K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Poser\\_files\\target2.cr2";

	ATC::Poser::Node node;

	node.loadFromFile(fileName1);
	node.saveToFile(fileName2);

	node.clear();

	node.loadFromFile(fileName2);
	node.saveToFile(fileName3);

	return 0;
}

