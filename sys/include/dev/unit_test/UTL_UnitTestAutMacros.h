#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#include "UTL_UnitTestUtilities.h"

//
// Various "main" macros for the AUT unit tests to use.
//


#define SIMPLE_LOAD_RUN_APPLICATION( applicationFilename, bin ) \
   int main( int argc, char** argv ) \
   { return UTApplicationMainBody( argc, argv, applicationFilename, bin ); }

   
#define SIMPLE_LOAD_RUN_APPLICATION_WITH_PRE_SETUP( applicationFilename, bin, prefunc ) \
   int main( int argc, char** argv ) \
   { return UTApplicationMainBody( argc, argv, applicationFilename, bin, prefunc ); }

   
#define SIMPLE_LOAD_RUN_APPLICATION_WITH_POST_SETUP( applicationFilename, bin, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTApplicationMainBody( argc, argv, applicationFilename, bin, NULL, postfunc ); }

   
#define SIMPLE_LOAD_RUN_APPLICATION_WITH_PRE_AND_POST_SETUP( applicationFilename, bin, prefunc, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTApplicationMainBody( argc, argv, applicationFilename, bin, prefunc, postfunc ); }

#define BUILDNUM_RUN_UNIT_TEST_BN( unitTestFilename, buildnum ) \
   int main( int argc, char** argv ) \
   { return UTExecBuildnumUT( argc, argv, unitTestFilename, -1, buildnum); }

#define BUILDNUM_RUN_UNIT_TEST_PH( unitTestFilename, phase ) \
   int main( int argc, char** argv ) \
   { return UTExecBuildnumUT( argc, argv, unitTestFilename, phase, 0); }

#define BUILDNUM_RUN_UNIT_TEST_ALL( unitTestFilename ) \
   int main( int argc, char** argv ) \
   { return UTExecBuildnumUT( argc, argv, unitTestFilename, -1, 0); }
