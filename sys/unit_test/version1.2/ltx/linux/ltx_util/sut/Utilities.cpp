////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      Utilities.cpp (SUT)
// Created:     Jul 11, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/11/07       Initial implementation by juliet
//              02/23/10  REP  Fix SPR125722, SPR128208.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <unit_test/LtxUnitTestReporter.h>
#include <unit_test/UnitTest++.h>
#include <UTLErrorHandlerSA.hxx>
#include <rtm.hxx>

extern char* tr_program_name;

extern bool LtxSoftwareUnitTest;

// this is so we don't get link errors
int tr_main(int, char**)
{
  printf("\nUnitTest is inside tr_main -- we should not be here!!!\n");
  return 0;
}


void preExit()
{
}


int UTRunAllTests()
{
  LtxUnitTestReporter reporter;

  SharedMemory::lock shmLock;
  int testStatus = UnitTest::RunAllTests(reporter, UnitTest::Test::GetTestList(), NULL);
  return testStatus;
}


UnitTest::TestList exceptionTestList;

//==============================================================================
TEST_EX( ExceptionTest, exceptionTestList )
{
  CHECK_ERRORS;
}


static int UTTestExceptions()
{
  LtxUnitTestReporter reporter(true, false); // SPR128208. Only report failures
  return UnitTest::RunAllTests(reporter, exceptionTestList, NULL);
}


int UTSoftwareMainBody(int argc, char **argv, const char *evoFileToLoad,
                       UnitTestSetupFunc preSetupFunc, UnitTestSetupFunc postSetupFunc, 
                       UnitTestSetupFunc preLoadFunc)
{
  const char *evoFiles[] = { evoFileToLoad, NULL };
  return UTSoftwareMainBody(argc, argv, evoFiles, preSetupFunc, postSetupFunc, preLoadFunc);
}

int UTSoftwareMainBody(int, char **argv, const char *evoFilesToLoad[],
                       UnitTestSetupFunc preSetupFunc,
                       UnitTestSetupFunc postSetupFunc, 
                       UnitTestSetupFunc preLoadFunc)
{
	LtxSoftwareUnitTest = true;

	tr_program_name = argv[0];

	int numFailures = 0;
  
	if (UTSetupEnvision(argv[0], evoFilesToLoad, preSetupFunc, postSetupFunc, preLoadFunc))
	{
		numFailures = UTRunAllTests();
  	}
	else
		numFailures = 1;

	numFailures += UTTestExceptions();

	UTCleanupEnvision();
	return numFailures;
}

