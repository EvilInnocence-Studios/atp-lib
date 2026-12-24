/* Generated file, do not edit */

#ifndef CXXTEST_RUNNING
#define CXXTEST_RUNNING
#endif

#define _CXXTEST_HAVE_STD
#define _CXXTEST_HAVE_EH
#include <cxxtest/TestListener.h>
#include <cxxtest/TestTracker.h>
#include <cxxtest/TestRunner.h>
#include <cxxtest/RealDescriptions.h>

#include "Node.h"

static NodeTestSuite suite_NodeTestSuite;

static CxxTest::List Tests_NodeTestSuite = { 0, 0 };
CxxTest::StaticSuiteDescription suiteDescription_NodeTestSuite( "Node.h", 6, "NodeTestSuite", suite_NodeTestSuite, Tests_NodeTestSuite );

static class TestDescription_NodeTestSuite_testLoad : public CxxTest::RealTestDescription {
public:
 TestDescription_NodeTestSuite_testLoad() : CxxTest::RealTestDescription( Tests_NodeTestSuite, suiteDescription_NodeTestSuite, 9, "testLoad" ) {}
 void runTest() { suite_NodeTestSuite.testLoad(); }
} testDescription_NodeTestSuite_testLoad;

