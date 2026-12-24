/* Generated file, do not edit */

#ifndef CXXTEST_RUNNING
#define CXXTEST_RUNNING
#endif

#define _CXXTEST_HAVE_EH
#include <cxxtest/TestListener.h>
#include <cxxtest/TestTracker.h>
#include <cxxtest/TestRunner.h>
#include <cxxtest/RealDescriptions.h>

#include "Wavefront.h"

static WavefrontTestSuite suite_WavefrontTestSuite;

static CxxTest::List Tests_WavefrontTestSuite = { 0, 0 };
CxxTest::StaticSuiteDescription suiteDescription_WavefrontTestSuite( "Wavefront.h", 6, "WavefrontTestSuite", suite_WavefrontTestSuite, Tests_WavefrontTestSuite );

static class TestDescription_WavefrontTestSuite_testLoad : public CxxTest::RealTestDescription {
public:
 TestDescription_WavefrontTestSuite_testLoad() : CxxTest::RealTestDescription( Tests_WavefrontTestSuite, suiteDescription_WavefrontTestSuite, 9, "testLoad" ) {}
 void runTest() { suite_WavefrontTestSuite.testLoad(); }
} testDescription_WavefrontTestSuite_testLoad;

static class TestDescription_WavefrontTestSuite_testSave : public CxxTest::RealTestDescription {
public:
 TestDescription_WavefrontTestSuite_testSave() : CxxTest::RealTestDescription( Tests_WavefrontTestSuite, suiteDescription_WavefrontTestSuite, 24, "testSave" ) {}
 void runTest() { suite_WavefrontTestSuite.testSave(); }
} testDescription_WavefrontTestSuite_testSave;

