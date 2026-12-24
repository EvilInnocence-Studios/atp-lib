// MyTestSuite.h
#include <cxxtest/TestSuite.h>

#include "atc/poser/node.hpp"

class NodeTestSuite : public CxxTest::TestSuite 
{
	public:
		void testLoad( void )
		{
			std::string fileName1 = "K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Poser\\_files\\source.cr2";
			std::string fileName2 = "K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Poser\\_files\\target.cr2";
			std::string fileName3 = "K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Poser\\_files\\target2.cr2";

			ATC::Poser::Node node;

			TS_ASSERT_THROWS_NOTHING(node.loadFromFile(fileName1));
			TS_ASSERT_THROWS_NOTHING(node.saveToFile(fileName2));

			node.clear();

			TS_ASSERT_THROWS_NOTHING(node.loadFromFile(fileName2));
			TS_ASSERT_THROWS_NOTHING(node.saveToFile(fileName3));
		}
};
