// MyTestSuite.h
#include <cxxtest/TestSuite.h>

class MainTestSuite : public CxxTest::TestSuite 
{
	public:
		void testDummy( void )
		{
			TS_ASSERT(1+1==2);
		}
};
