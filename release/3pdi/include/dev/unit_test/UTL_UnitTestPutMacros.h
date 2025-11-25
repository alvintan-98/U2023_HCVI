#pragma once

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation 2016
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#include "UTL_UnitTestUtilities.h"

#define SIMPLE_PERFORMANCE_TEST( applicationFilename, bin ) \
   int main( int argc, char** argv ) \
   { return UTPerformanceMainBody( argc, argv, applicationFilename, bin ); }
   
#define SIMPLE_PERFORMANCE_TEST_WITH_PRE_SETUP( applicationFilename, bin, prefunc ) \
   int main( int argc, char** argv ) \
   { return UTPerformanceMainBody( argc, argv, applicationFilename, bin, prefunc ); }

   
#define SIMPLE_PERFORMANCE_TEST_WITH_POST_SETUP( applicationFilename, bin, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTPerformanceMainBody( argc, argv, applicationFilename, bin, NULL, postfunc ); }

   
#define SIMPLE_PERFORMANCE_TEST_WITH_PRE_AND_POST_SETUP( applicationFilename, bin, prefunc, postfunc ) \
   int main( int argc, char** argv ) \
   { return UTPerformanceMainBody( argc, argv, applicationFilename, bin, prefunc, postfunc ); }


