//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: main for unit test
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <string.h>
#include "TF_UserInterface.h"
#include "EH_ErrorData.h"
#include "TT_Test.h"

using namespace std;

int
main( int argc, char *argv[])
{
	try
	{
		TT_Test tests;

		//
		// add tests
		//
		tests.addTest( "functionalExecutableTestTemplate", &TT_Test::functionalExecutableTestTemplate, TT_UNIT_TEST );
		tests.addTest( "benchmarkTestTemplate", &TT_Test::benchmarkTestTemplate, TT_UNIT_TEST );
		tests.addTest( "unitTestTemplate", &TT_Test::benchmarkTestTemplate, TT_UNIT_TEST );

		//
		// hook up the framework
		//
		TF_UserInterface interface( &tests );
		
		//
		// use the command line config file to run the tests
		//
		if( argv[ 1 ] == 0 || strcmp( "help", argv[ 1 ]) == 0 )
		{
			interface.showHelp();
		}
		else
		{
			interface.runTests( argv[ 1 ] );
		}
	}
	catch( EH_ErrorData& error )
	{
		error.handleError();
	}
	catch( ... )
	{
		EH_ErrorData error( "unhandled exception", __LINE__, __FILE__ );
		error.handleError();
	}

	return( 0 );
}
