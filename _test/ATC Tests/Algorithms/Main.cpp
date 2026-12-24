/* Generated file, do not edit */

#ifndef CXXTEST_RUNNING
#define CXXTEST_RUNNING
#endif

#include <cxxtest/TestListener.h>
#include <cxxtest/TestTracker.h>
#include <cxxtest/TestRunner.h>
#include <cxxtest/RealDescriptions.h>
#include <cxxtest/ParenPrinter.h>

int main() {
 return CxxTest::ParenPrinter().run();
}
#include "Main.h"

static MainTestSuite suite_MainTestSuite;

static CxxTest::List Tests_MainTestSuite = { 0, 0 };
CxxTest::StaticSuiteDescription suiteDescription_MainTestSuite( "Main.h", 4, "MainTestSuite", suite_MainTestSuite, Tests_MainTestSuite );

static class TestDescription_MainTestSuite_testDummy : public CxxTest::RealTestDescription {
public:
 TestDescription_MainTestSuite_testDummy() : CxxTest::RealTestDescription( Tests_MainTestSuite, suiteDescription_MainTestSuite, 7, "testDummy" ) {}
 void runTest() { suite_MainTestSuite.testDummy(); }
} testDescription_MainTestSuite_testDummy;

#include <cxxtest/Root.cpp>
