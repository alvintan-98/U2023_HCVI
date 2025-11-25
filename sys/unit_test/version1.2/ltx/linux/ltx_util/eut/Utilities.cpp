////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      Utilities.cpp (EUT)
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

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <dlfcn.h>
#include <unistd.h>
#include <iostream>
#include <boost/filesystem.hpp>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <rtm.hxx>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

#include <unit_test/LtxUtso.h>
#include <unit_test/LtxUnitTestReporter.h>

using namespace std;
namespace bfs = boost::filesystem;


// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

extern bool LtxSoftwareUnitTest;

extern char* tr_program_name;
int (*fptr)() = NULL;


// this is so we don't get link errors
int tr_main(int, char**)
{
  printf("\nUnitTest is inside tr_main -- we should not be here!!!\n");
  return 0;
}


void preExit()
{
}


void* UTGetUtsoHandle( const char* utso, bool agut )
{
   if( !utso || !utso[0] ) return NULL;

   static const char* utsoPath[] = { "./", "/vobs/sys/unit_test/examples/hut", NULL };

   string utsoFile( utso );
   size_t at = utsoFile.find_last_of( '/' );

   if ( agut ) 
   {
       if( at == string::npos )
           utsoFile = utsoPath[0] + utsoFile;
       return dlopen( utsoFile.c_str(), RTLD_NOW );           
   }
   else 
   {
   // get the semaphore in case shared memory access is needed for constructing
   // static variables in the utso libraries
   SharedMemory::lock shmLock;

   if( at == string::npos )
      for( int ii = 0; utsoPath[ii]; ++ii )
      {
         string filename( utsoPath[ii] );
         filename += utso;
         if( access( filename.c_str(), F_OK ) == 0 )
         {
            return dlopen( filename.c_str(), RTLD_NOW );
         }
      }
   return dlopen( utso, RTLD_NOW );
   }
}

int UTLoadRunUtso( const char* utso, bool agut )
{
   if( !utso || !utso[0] ) return 1;

   void* handle = UTGetUtsoHandle( utso, agut );
   if( !handle )
   {
      cerr << "  Error in opening " << utso << ": " << dlerror() << endl;
      return 1;
   }

   int numFailures = 0;
   fptr = ( int(*)() )dlsym( handle, "RunHardwareUT" );
   if( fptr )
   {
       if (!agut)
       {
           SharedMemory::lock shmLock;
           numFailures = (( *fptr )() );
       }
       else
       {
           numFailures = (( *fptr )() );
       }
   }
   else
     numFailures = 1;
   
   return numFailures;
}


UnitTest::TestList exceptionTestList;

//==============================================================================
TEST_EX( ExceptionTest, exceptionTestList )
{
  CHECK_ERRORS;
}

int UTTestExceptions()
{
  LtxUnitTestReporter reporter(true, false);
  return UnitTest::RunAllTests(reporter, exceptionTestList, NULL);
}


// single utso file, single evo file
int UTExternalMainBody( int argc, char **argv, const char* utso,
                        const char* evoFile, 
                        UnitTestSetupFunc preSetupFunc,
                        UnitTestSetupFunc postSetupFunc,
                        UnitTestSetupFunc preLoadFunc)
{
  const char *evoFiles[] = { evoFile, NULL };
  const char *utsoFiles[] = { utso, NULL };
  return UTExternalMainBody(argc, argv, utsoFiles, evoFiles,
                            preSetupFunc, postSetupFunc, preLoadFunc);
}


// multiple utso files, single evo file
int UTExternalMainBody( int argc, char **argv, const char* utso[],
                        const char* evoFile,
                        UnitTestSetupFunc preSetupFunc,
                        UnitTestSetupFunc postSetupFunc,
                        UnitTestSetupFunc preLoadFunc)
{
  const char *evoFiles[] = { evoFile, NULL };
  return UTExternalMainBody(argc, argv, utso, evoFiles, preSetupFunc, postSetupFunc, preLoadFunc);
}


// multiple utso files, multiple evo files

int UTExternalMainBody(int, char **argv, const char *utso[],
                       const char *evoFilesToLoad[], 
                       UnitTestSetupFunc preSetupFunc,
                       UnitTestSetupFunc postSetupFunc,
                       UnitTestSetupFunc preLoadFunc)
{
	LtxSoftwareUnitTest = true;

	tr_program_name = argv[0];

	int numFailures = 0;

	if (UTSetupEnvision(argv[0], evoFilesToLoad, preSetupFunc, postSetupFunc, preLoadFunc))
	{
		for (int ii = 0; utso[ii] && numFailures == 0; ++ii)
			numFailures += UTLoadRunUtso(utso[ii], false);
	}
	else
		numFailures = 1;
   
	numFailures += UTTestExceptions();

	UTCleanupEnvision();
	return numFailures;
}


