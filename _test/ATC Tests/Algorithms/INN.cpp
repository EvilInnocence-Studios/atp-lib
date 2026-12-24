/* Generated file, do not edit */

#ifndef CXXTEST_RUNNING
#define CXXTEST_RUNNING
#endif

#define _CXXTEST_HAVE_STD
#include <cxxtest/TestListener.h>
#include <cxxtest/TestTracker.h>
#include <cxxtest/TestRunner.h>
#include <cxxtest/RealDescriptions.h>

#include "INN.h"

static INNTestSuite suite_INNTestSuite;

static CxxTest::List Tests_INNTestSuite = { 0, 0 };
CxxTest::StaticSuiteDescription suiteDescription_INNTestSuite( "INN.h", 7, "INNTestSuite", suite_INNTestSuite, Tests_INNTestSuite );

static class TestDescription_INNTestSuite_testBasic : public CxxTest::RealTestDescription {
public:
 TestDescription_INNTestSuite_testBasic() : CxxTest::RealTestDescription( Tests_INNTestSuite, suiteDescription_INNTestSuite, 10, "testBasic" ) {}
 void runTest() { suite_INNTestSuite.testBasic(); }
} testDescription_INNTestSuite_testBasic;

