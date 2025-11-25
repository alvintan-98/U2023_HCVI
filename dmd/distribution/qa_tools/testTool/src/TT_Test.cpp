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
//   Description: unit test class
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "EH_ErrorData.h"
#include "TT_Test.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
//
//  TT_Test()
//
//  Description: constructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70280
TT_Test::TT_Test()
{
	//
	// compiler bug requires we do something mickey mouse like this
	//
	// Since this derived class has no 'Test Table' symbols in it, the
	// table and all accessor methods residing in the base class only,
	// the linker is not loading those modules, so symbol resolution
	// is not happening.  This mickey mouse cr@p gets around that.
	//
	int junk = 0;
	junk = table.getNumTests();
}

/////////////////////////////////////////////////////////////////////////////
//
//  ~TT_Test()
//
//  Description: destructor
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70281
TT_Test::~TT_Test()
{
}

/////////////////////////////////////////////////////////////////////////////
//
//  unitTestTemplate()
//
//  Description: unit test template
//
//  Arguments: none
//
//  Return Value: true if the test passes, false if it fails
//
//  Comments: uses system() to execute the unit test.  The unit test executable
//  must return '0' for a pass, a positive number for fail.  Negative numbers
//  are reserved for the kernel fail returns from system().  Fail codes are 
//  at the discretion of the designer, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70282
bool
TT_Test::unitTestTemplate( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = 0;

	//
	// result from system()
	//
	int result = 0;

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// a positive number returned from the unit test is bit shifted
	// left by 16 bits in 'result', i.e. a return of 1 causes
	// result to be 0x100
	//
	data->set( "Unit test executed: " );
	data->add( pathName );
	data->add( "\n" );
	result = system( pathName );
	if( result == 0 )
	{
		return( true );
	}
	else if( result > 0 )
	{
		return( false );
	}
	else
	{
		char message[ 1000 ];
		sprintf( message, "couldn't execute test %s", pathName );
		EH_ErrorData warning( EH_WARNING, message, __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70285
bool
TT_Test::benchmarkTestTemplate( DS_Data *data )
{
	clock_t startTime = 0;
	clock_t endTime = 0;
	double time = 0;
	int i = 0;
	double passTime = .01;

	startTime = clock();
	//
	// run test here
	//
	for( i=0 ; i<1000 ; i++ ) ; // delay
	endTime = clock();

	//
	// calculations 
	// this works only for a single process, when using system or
	// other processes use where waiting for a child process to
	// complete use unix times(), see unitTest executeTest()
	// for a detailed example
	//
	time = (( double )( endTime - startTime ))/(( double )CLOCKS_PER_SEC );

	data->set( "Benchmark test executed: " );
	data->add( "addPathName" );	// add pathName here
	data->add( "\n" );
	//
	// set the data
	//
	data->set( "\ntime = " );
	data->add( time );
	data->add( "\n" );
	
	//
	// interpret results
	//
	if( time > passTime )
	{
		return( true );
	}

	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  name()
//
//  Description: 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EB6E2670030
bool
TT_Test::functionalExecutableTestTemplate( DS_Data *data )
{
	//
	// path and name of executable then' >& ' then path to 
	// file that system results are streamed to.
	// start path with './'
	//
	char *pathName = 0;

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// a positive number returned from the unit test is bit shifted
	// left by 16 bits in 'result', i.e. a return of 1 causes
	// result to be 0x100
	//
	system( pathName );
	
	data->set( "Functional test executed: " );
	data->add( pathName );
	data->add( "\n" );

	//
	// open the streamed file, parse for key words such as 'Error'
	// to get the result
	//
	
	return( false );
}
