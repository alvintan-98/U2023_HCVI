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
#include <fstream>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "EH_ErrorData.h"
#include "UT_Test.h"
#include "XW_Interface.h"

using namespace std;

/////////////////////////////////////////////////////////////////////////////
//
//  UT_Test()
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
//##ModelId=3EA9AFB7034B
UT_Test::UT_Test()
{
	//
	// compiler bug requires we do something mickey mouse like this
	//
	// Since this derived class has no 'Test Table' symbols in it, the
	// table and all accessor methods residing in the base class only,
	// the linker is not loading those modules. so symbol resolution
	// is not happening.  This mickey mouse cr@p gets around that.
	//
	int junk = 0;
	junk = table.getNumTests();
}

/////////////////////////////////////////////////////////////////////////////
//
//  ~UT_Test()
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
//##ModelId=3EA9AFB7034C
UT_Test::~UT_Test()
{
}

//##ModelId=40B25B1D0304
bool
UT_Test::UT_generic( DS_Data *data, const char *path, const char *test )
{
	int result = 0;
	char pathName[ MAX_PATH_EXE_NAME ];
	//
	// path and name of executable
	//
	if( path == NULL || strcmp( path, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test path found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( test == NULL || strcmp( test, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( strlen( path ) + strlen( test ) + 2 > MAX_PATH_EXE_NAME )
	{
		EH_ErrorData warning( EH_WARNING, "test path exceeds length limit", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	sprintf( pathName, "%s/%s", path, test );

	data->set( "Test executed: " );
	data->add( pathName );
	data->add( "\n" );

	result = system( pathName );
	if( result == 0 )
	{
		return( true );
	}

	result = extractResults( result, pathName );
	if( result >= 0 )
	{
		data->add( "Test returns " );
	}
	else
	{
		data->add( "System() call returns " );
	}
	data->add( result );
	data->add( "\n" );

	return( false );
}

bool
UT_Test::GUI_generic( DS_Data *data, const char *path, const char *test )
{
	int result = 0;
	char pathName[ MAX_PATH_EXE_NAME ];
	//
	// path and name of executable
	//
	if( path == NULL || strcmp( path, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test path found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( test == NULL || strcmp( test, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( strlen( path ) + strlen( test ) + 2 > MAX_PATH_EXE_NAME )
	{
		EH_ErrorData warning( EH_WARNING, "test path exceeds length limit", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	sprintf( pathName, "%s/%s", path, test );

	data->set( "Test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	sprintf( pathName, "cd %s;./%s", path, test );
	result = system( pathName );

	if( result == 0 )
	{
		return( true );
	}

	result = extractResults( result, pathName );
	if( result >= 0 )
	{
		data->add( "Test returns " );
	}
	else
	{
		data->add( "System() call returns " );
	}
	data->add( result );
	data->add( "\n" );

	return( false );
}

//##ModelId=418AB6C00346
bool
UT_Test::FT_core( DS_Data *data, const char *basePath, const char *relPath, const char *test )
{
	int result = 0;
	char pathName[ MAX_PATH_EXE_NAME ];
	char instruction[ MAX_PATH_EXE_NAME ];

	//
	// path and name of executable
	//
	if( basePath == NULL || strcmp( basePath, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no base path found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( relPath == NULL || strcmp( relPath, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no relative path found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( test == NULL || strcmp( test, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( strlen( basePath ) + strlen( relPath) + strlen( test ) + 9 > MAX_PATH_EXE_NAME )
	{
		EH_ErrorData warning( EH_WARNING, "test path exceeds length limit", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	sprintf( pathName, "%s/%s", basePath, relPath );
	sprintf( instruction, "cd %s/%s;./%s", basePath, relPath, test );

	data->set( "Test executed: " );
	data->add( instruction );
	data->add( "\n" );

	result = system( instruction );
	if( result == 0 )
	{
		return( true );
	}

	result = extractResults( result, pathName );
	if( result >= 0 )
	{
		data->add( "Test returns " );
	}
	else
	{
		data->add( "System() call returns " );
	}
	data->add( result );
	data->add( "\n" );

	return( false );
}

//##ModelId=40B25B200290
bool
UT_Test::IT_generic( DS_Data *data, 
		     const char *tool_path, 
		     const char *tool_name,
		     const char *script_path,
		     const char *script_name,
		     const char *tool_log_path,
		     const char *tool_log_name,
		     const char *tp_log_name,
	       	     bool tp_log_all )
{
	int result = 0;
	char toolPathName[ MAX_PATH_EXE_NAME ];
	char toolLog[ MAX_PATH_EXE_NAME ];
	char tpLog[ MAX_PATH_EXE_NAME ];
	char message[ MAX_FILE_LENGTH + 1 ]; 

	//
	// check tool
	//
	if( tool_path == NULL || strcmp( tool_path, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no tool path found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( tool_name == NULL || strcmp( tool_name, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no tool found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// check script
	//
	if( script_path == NULL || strcmp( script_path, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no script path found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( script_name == NULL || strcmp( script_name, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no script found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// length of executable string
	//
	if( strlen( tool_path ) + strlen( tool_name ) 
			+ strlen( script_path ) + strlen( script_name ) + 4 > MAX_PATH_EXE_NAME )
	{
		EH_ErrorData warning( EH_WARNING, "tool path too large", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// check script log
	//
	if( tool_log_path != NULL && tool_log_name != NULL )
	{
		if( strcmp( tool_log_path, "" ) == 0 || strcmp( tool_log_name, "" ) == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "empty tool log parameters", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}
		if( strlen( tool_log_path ) + strlen( tool_log_name ) + 2 > MAX_PATH_EXE_NAME )
		{
			EH_ErrorData warning( EH_WARNING, "tool log path too large", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}
	}

	//
	// check tp log
	//
	if( tp_log_name != NULL )
	{
		if( getenv( "DMD" ) == NULL || strcmp( tp_log_name, "" ) == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "empty tp log parameters", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}
		else if( strlen( getenv( "DMD" )) + strlen( "/bin/" ) + strlen( tp_log_name ) + 2 > MAX_PATH_EXE_NAME )
		{
			EH_ErrorData warning( EH_WARNING, "tp log path too large", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}
		else
		{
			sprintf( tpLog,"%s/bin/%s", getenv( "DMD" ), tp_log_name );
		}
	}

	//
	// build the executable string and file string
	//
	sprintf( toolPathName, "%s/%s %s/%s", tool_path, tool_name, script_path, script_name );
	sprintf( toolLog, "%s/%s", tool_log_path, tool_log_name );

	data->set( "Test executed: " );
	data->add( toolPathName );
	data->add( "\n" );

	result = system( toolPathName );
	if( result == 0 && tp_log_all == false )
	{
		return( true );
	}

	result = extractResults( result, toolPathName );
	if( result >= 0 )
	{
		data->add( "Test returns " );
		data->add( result );
		//
		// get the data from the shell file
		//
		if( tool_log_path != NULL && tool_log_name != NULL )
		{
			ifstream finput( toolLog );
			if( finput == 0 )
			{
				//
				// no file found, therefore catasrophic problem with the test itself
				//
				data->set( "Couldn't find tool log file: " );
				data->add( toolLog );
				return( false );
			}
			while( finput.getline( message, MAX_FILE_LENGTH, '\n' )) 
			{
				data->add( message );
				data->add( "\n" );
			}
			finput.close();
		}

		if( getenv( "DMD" ) != NULL && tp_log_name != NULL && ( result != 0 || tp_log_all == true ))
		{
			ifstream flog( tpLog );
			data->add( "\n\tTest Program Data\n" );
			data->add( "\t=================\n" );
			while( flog.getline( message, MAX_FILE_LENGTH, '\n' )) 
			{
				data->add( "\t" );
				data->add( message );
				data->add( "\n" );
			}
			flog.close();
		}
	}
	else
	{
		data->add( "System() call returns " );
	}
	data->add( result );
	data->add( "\n" );

	if( result == 0 )
	{
		return( true );
	}

	return( false );
}

//##ModelId=40C09DEE0227
bool
UT_Test::FD_field_diags( DS_Data *data, const char *path, const char *diags, const char *log )
{
	bool 	status = true;
	int 	result = 0;
	char    temp[ 1000 ];
	int	size = 0;
	int	i = 0;

	//
	// if in offline, don't run diags
	//
	if( strcmp( getenv( "DMD_TESTER_MODE" ), "offline" ) == 0 )
	{
		return( true );
	}

	//
	// check all strings
	//
	if( path == NULL || strcmp( path, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "path string missing", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( diags == NULL || strcmp( diags, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "diags string missing", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}
	if( log == NULL || strcmp( log, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "log string missing", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// make the instruction
	//
	strcpy( temp, path );
	strcat( temp, "/" );
	strcat( temp, diags );
	strcat( temp, " >& " );
	strcat( temp, log );

	//
	// execute the instruction
	// check for negative system return
	//
	data->set( "Diag Executed: " );
	data->add( path );
	data->add( "/" );
	data->add( diags );
	data->add( "\n" );

	result = system( temp );
	
	result = extractResults( result, temp );
	if( result < 0 )
	{
		data->add( "System() call returns " );
		data->add( result );
		data->add( "\n" );
		return( false );
	}
	if( result > 0 )
	{
		data->add( "Test fails\n" );
		return( false );
	}

	//
	// open log
	//
	ifstream diags_log( log );
	if( diags_log.is_open() == false )
	{
		return( false );
	}

	//
	// check log for 'Fail'
	//
	while( !diags_log.eof())
	{
		diags_log.getline( temp, 1000 );
		size = strlen( temp );
		if( size > 1000 )
		{
			diags_log.close();
			EH_ErrorData warning( EH_WARNING, "diags line exceeds 1000 characters" , __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}
		for( i=0 ; i<size && strcmp( &(temp[ i ]), "Fail" )!=0 ; i++ );
		if( strncmp( &(temp[ i ]), "Fail", 4 ) == 0 )
		{
			status = false;
			data->add( "Diags fails: " );
			data->add( temp );
		}
	}

	//
	// close log
	//
	diags_log.close();
	
	return( status );
}

/////////////////////////////////////////////////////////////////////////////
//
//  executeTest()
//
//  Description: execute a unit test
//
//  Arguments: path and name of executable
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
// a positive number returned from the unit test is bit shifted
// left by 16 bits in 'result', i.e. a return of 1 causes
// result to be 0x100
//
// Further, system() returns negative numbers from the kernel
// which are bit shifted also.  Effectively, linux is returning
// an 8bit number bit shifted 8bits, which gives us both problems
// with interpretation right now, and if we fix only that, then 
// potential for our fix to be broken when the perpetrators of linux
// fix this problem.  Thus we will have a strategy which tries
// to anticipate both. Further, when a file cannot return, the kernel
// returns 0x7F00.  Huh?!?, oh well.
//
// STRATEGY:
// Confine user returns to 4bits of values, 1 to 15.
// We will detect the following cases:
// 1) Zero is returned.  In all possible cases this is a pass.
// 2) A return of -1, thus everything has been fixed.
// 3) A sixteen bit number returned with the MSBytes > 0 and
// the LSBytes nonzero, thus a nonshifted 16 bit number.
// 4) A sixteen bit number returned with the MSBytes > 0 and
// the LSBytes == 0, thus a shifted 8 bit number.
// 5) A sixteen bit number with the MSBytes == 0 and the LSBytes > 0,
// thus a 16bit positive number.
// 6) A sixteen bit number with the MSBytes == 0 and the LSBytes == 0,
// thus a shifted 8 bit number.
//
// At the moment this breaks down result more than is strictly 
// neccessary for now, but this allows the easy pick up of the return
// number itself if we need to do that later.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB7034D
bool
UT_Test::executeTest( const char *pathName )
{
	int result = -1;
	
	result = system( pathName );

	return( interpretSystemReturn( result, pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  interpretSystemReturn()
//
//  Description: interpret the return from system
//
//  Arguments: int return from system
//
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EBBD40A00B4
bool
UT_Test::interpretSystemReturn( int result, const char *pathName )
{
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		return( true );
	}

	//
	// got an error, use extract results to issue error log messages
	//
	extractResults( result, pathName );

	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  interpretSystemReturn()
//
//  Description: interpret the return from system
//
//  Arguments: int return from system
//
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F3D5CFA0336
int
UT_Test::extractResults( int result, const char *pathName )
{
	int ms8 = 0;
	int ls8 = 0;
	int signByte = 0;
	int dataByte = 0;
	
	//
	// check for -1
	// 
	if( result < 0 )
	{
		char message[ 1000 ];
		sprintf( message, "couldn't execute test %s", pathName );
		EH_ErrorData warning( EH_WARNING, message, __LINE__, __FILE__ );
		warning.handleError();
		return( -1 );
	}
	else
	{	
		ls8 = 0xFF & result;
		ms8 = ( 0xFF00 & result ) >> 8;
		signByte = ms8 & 0xF0;
		//
		// check bit 16 for sign
		// this is a negative number
		//
		if( signByte > 0 )
		{
			//
			// check if this is bit shifted or not
			// this is not bit shifted
			//
			// these are missing tests, report warnings also
			// 
			if( ls8 > 0 )
			{
				//
				// the return value is ls8
				//
				char message[ 1000 ];
				sprintf( message, "couldn't execute test %s", pathName );
				EH_ErrorData warning( EH_WARNING, message, __LINE__, __FILE__ );
				warning.handleError();
				return( ls8 );
			}
			else
			{
				//
				// the return value is ms8
				//
				char message[ 1000 ];
				sprintf( message, "couldn't execute test %s", pathName );
				EH_ErrorData warning( EH_WARNING, message, __LINE__, __FILE__ );
				warning.handleError();
				return( ms8 );
			}
		}
		//
		// this is a positive number
		//
		else
		{
			//
			// check if this is bit shifted or not
			// this is not bit shifted
			//
			// these are legitimate failed tests
			//
			if( ls8 > 0 )
			{
				//
				// the return value is ls8
				//
				dataByte = ls8 & 0xF;
				return( dataByte );
			}
			else
			{
				//
				// the return value is ms8
				//
				dataByte = ms8 & 0xF;
				return( dataByte );
			}
		}
	}

	return( -1 );
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_benchmark()
//
//  Description: invasive benchmark test
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
//  **THIS IS NOT COMPLETE**
//  This is archived, along with test agent, in an incomplete form
//  to save the methods and code until gnu linux supports p_threads
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EF0161
bool
UT_Test::UT_benchmark( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "./benchmark";
	//TF_TestAgentInterface agent;
	bool result = false;
	//pthread_t timer_id;

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	//
	// sequence:
	// set timer thread
	// set comm connection thread
	// execute test in this thread
	//
	//pthread_create( &timer_id, 0, &UT_Test::benchmarkTimer, 0 );

	result = executeTest( pathName );

	//pthread_exit( NULL );

	return( result );
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_datalogDL_debug()
//
//  Description: datalog .so unittest
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EF0233
bool
UT_Test::UT_datalogDL_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_datalogDL $DMD/bin/debug/libDatalogd.so" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_datalogDL_release()
//
//  Description: datalog .so unittest
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69EF02C0
bool
UT_Test::UT_datalogDL_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_datalogDL $DMD/bin/release/libDatalog.so" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_JFParser_debug()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
bool
UT_Test::UT_JFParser_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_JFParser" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_JFParser_release()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
bool
UT_Test::UT_JFParser_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_JFParser" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_PatFileLoad_debug()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69F00267
bool
UT_Test::UT_PatFileLoad_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_PatFileLoad $DMD/tools/unitTestSupportFiles/myPat1.pat $DMD/tools/unitTestSupportFiles/dest.pat" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_PatFileLoad_release()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69F002FD
bool
UT_Test::UT_PatFileLoad_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_PatFileLoad $DMD/tools/unitTestSupportFiles/myPat1.pat $DMD/tools/unitTestSupportFiles/dest.pat" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_SeqFileLoad_debug()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69F00393
bool
UT_Test::UT_SeqFileLoad_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_SeqFileLoad $DMD/tools/unitTestSupportFiles/myPat1.seq $DMD/tools/unitTestSupportFiles/dest.seq" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_SeqFileLoad_release()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69F10042
bool
UT_Test::UT_SeqFileLoad_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_SeqFileLoad $DMD/tools/unitTestSupportFiles/myPat1.seq $DMD/tools/unitTestSupportFiles/dest.seq" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_SysResSigFilesLoad_debug()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69F100EC
bool
UT_Test::UT_SysResSigFilesLoad_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_SysResSigFilesLoad $DMD/sys/sysdef.txt $DMD/tools/unitTestSupportFiles/resdef.txt $DMD/tools/unitTestSupportFiles/sigmap.txt $DMD/sys/dest_sysdef.txt $DMD/tools/unitTestSupportFiles/dest_resdef.txt $DMD/tools/unitTestSupportFiles/dest_sigmap.txt" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_SysResSigFilesLoad_release()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EFB69F1018C
bool
UT_Test::UT_SysResSigFilesLoad_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_SysResSigFilesLoad $DMD/sys/sysdef.txt $DMD/tools/unitTestSupportFiles/resdef.txt $DMD/tools/unitTestSupportFiles/sigmap.txt $DMD/sys/dest_sysdef.txt $DMD/tools/unitTestSupportFiles/dest_resdef.txt $DMD/tools/unitTestSupportFiles/dest_sigmap.txt" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_SigMapGeneration_debug()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F3D5CFC002C
bool
UT_Test::UT_SigMapGeneration_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_SigMapGeneration $DMD/sys/sysdef.txt $DMD/tools/unitTestSupportFiles/resdef.txt $DMD/tools/unitTestSupportFiles/sigmap.txt $DMD/tools/unitTestSupportFiles/dest_sigmap.tbl $DMD/tools/unitTestSupportFiles/dest_sitemap.tbl $DMD/tools/unitTestSupportFiles/sigmap.tbl.golden $DMD/tools/unitTestSupportFiles/sitemap.tbl.golden" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_SigMapGeneration_release()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F3D5CFC00F4
bool
UT_Test::UT_SigMapGeneration_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_SigMapGeneration $DMD/sys/sysdef.txt $DMD/tools/unitTestSupportFiles/resdef.txt $DMD/tools/unitTestSupportFiles/sigmap.txt $DMD/tools/unitTestSupportFiles/dest_sigmap.tbl $DMD/tools/unitTestSupportFiles/dest_sitemap.tbl $DMD/tools/unitTestSupportFiles/sigmap.tbl.golden $DMD/tools/unitTestSupportFiles/sitemap.tbl.golden" );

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
	return( executeTest( pathName ));
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_Linker_debug()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F3D5CFC01D0
bool
UT_Test::UT_Linker_debug( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, DEBUG_BIN );
	strcat( pathName, "/UT_Linker $DMD/tools/unitTestSupportFiles/multipat.job $DMD/tools/unitTestSupportFiles/dest_sigmapL.tbl $DMD/tools/unitTestSupportFiles/dest_sitemapL.tbl $DMD/tools/unitTestSupportFiles/sigmap.tbl.golden $DMD/tools/unitTestSupportFiles/sitemap.tbl.golden $DMD/tools/unitTestSupportFiles/test.stil $DMD/tools/unitTestSupportFiles/test2.stil $DMD/tools/unitTestSupportFiles/nopat.stil");

	//
	// symbolic links include several necessary files called in the 
	// unit test but not provided as command line args
	//
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rto" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rto" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rto" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rtol" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rtol" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rtol" );
	system( "ln -s $DMD/bin/debug/dsc" );
	system( "ln -s $DMD/bin/debug/Link" );
	system( "ln -s $DMD/sys/sysdef.txt" );
	system( "ln -s $DMD/bin/UT_Linker $DMD/tools/unitTestSupportFiles" );

	bool result = false;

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
	
	result = executeTest( pathName );

	//
	// clean up after ourselves
	// 
	system( "rm -f dsc" );
	system( "rm -f Link" );
	system( "rm -f sysdef.txt" );
	system( "rm -f $DMD/tools/unitTestSupportFiles/UT_Linker" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rto" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rto" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rto" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rtol" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rtol" );
	system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rtol" );
	
	return( result );
}

/////////////////////////////////////////////////////////////////////////////
//
//  UT_Linker_release()
//
//  Description: Compiler Timing Interface
//
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F3D5CFC02A2
bool
UT_Test::UT_Linker_release( DS_Data *data )
{
	//
	// path and name of executable
	// start path with './'
	//
	char pathName[ 1000 ];
	strcpy( pathName, RELEASE_BIN );
	strcat( pathName, "/UT_Linker $DMD/tools/unitTestSupportFiles/multipat.job $DMD/tools/unitTestSupportFiles/dest_sigmapL.tbl $DMD/tools/unitTestSupportFiles/dest_sitemapL.tbl $DMD/tools/unitTestSupportFiles/sigmap.tbl.golden $DMD/tools/unitTestSupportFiles/sitemap.tbl.golden $DMD/tools/unitTestSupportFiles/test.stil $DMD/tools/unitTestSupportFiles/test2.stil $DMD/tools/unitTestSupportFiles/nopat.stil");
	//
	// symbolic links include several necessary files called in the 
	// unit test but not provided as command line args
	//
//	system( "rm -rf $DMD/tools/unitTestSupportFiles/my.rto" );
//	system( "rm -rf $DMD/tools/unitTestSupportFiles/my.rtol" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rto" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rto" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rto" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rtol" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rtol" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rtol" );


	system( "ln -s $DMD/bin/release/dsc" );
	system( "ln -s $DMD/bin/release/Link" );
	system( "ln -s $DMD/sys/sysdef.txt" );
	system( "ln -s $DMD/bin/UT_Linker $DMD/tools/unitTestSupportFiles" );

	bool result = false;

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
	
	result = executeTest( pathName );

	//
	// clean up after ourselves
	// 
	system( "rm -f dsc" );
	system( "rm -f Link" );
	system( "rm -f sysdef.txt" );
	system( "rm -f $DMD/tools/unitTestSupportFiles/UT_Linker" );
//	system( "rm -rf $DMD/tools/unitTestSupportFiles/my.rto" );
//	system( "rm -rf $DMD/tools/unitTestSupportFiles/my.rtol" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rto" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rto" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rto" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test.rtol" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/test2.rtol" );
        system( "rm -rf $DMD/tools/unitTestSupportFiles/nopat.rtol" );

	
	return( result );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_dsc_omni_debug()
//
//  Description: benchmark test of stil compiler
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F9EFA0103D3
bool
UT_Test::SM_dsc_omni_debug( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 2000;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "stil_compiler_benchmark";
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh omni.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing dsc benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( appString, "omniCompile_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses Omni patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// reach here, we have failed
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_dsc_omni_release()
//
//  Description: benchmark test of stil compiler
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F9EFA0201D5
bool
UT_Test::SM_dsc_omni_release( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 2000;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "stil_compiler_benchmark";

	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh omni.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing dsc benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( appString, "omniCompile_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses Omni patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// reach here, we have failed
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_dsc_big_debug()
//
//  Description: benchmark test of stil compiler
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=418AB6C2000A
bool
UT_Test::SM_dsc_big_debug( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 40;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "stil_compiler_big_benchmark";
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh big.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing dsc benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "bigCompile_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses big oddEven patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// reach here, we have failed
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_dsc_big_release()
//
//  Description: benchmark test of stil compiler
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=418AB6C2010E
bool
UT_Test::SM_dsc_big_release( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 40;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "stil_compiler_big_benchmark";
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh big.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing dsc benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "bigCompile_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses big oddEven patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// reach here, we have failed
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_dsc_reallyBig_debug()
//
//  Description: benchmark test of stil compiler
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=418AB6C20213
bool
UT_Test::SM_dsc_reallyBig_debug( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 800;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "stil_compiler_reallyBig_benchmark";
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh reallyBig.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing dsc benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "reallyBigCompile_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses really big oddEven patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// reach here, we have failed
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_dsc_reallyBig_release()
//
//  Description: benchmark test of stil compiler
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=418AB6C20317
bool
UT_Test::SM_dsc_reallyBig_release( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 800;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "stil_compiler_reallyBig_benchmark";
	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh reallyBig.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing dsc benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "reallyBigCompile_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses really big oddEven patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// reach here, we have failed
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_linker_debug()
//
//  Description: benchmark test of stil linker
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F9EFA0203C0
bool
UT_Test::SM_linker_debug( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 1;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "job_linker_benchmark";

	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_Link_d.csh";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "Link_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing linker benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "link_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "Job Linker Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename,  getenv( "DMD_TESTER_MODE" ));
		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses small patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// fail if we reach here
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_linker_release()
//
//  Description: benchmark test of stil linker
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3F9EFA0301D7
bool
UT_Test::SM_linker_release( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 1;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "job_linker_benchmark";

	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_Link.csh";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "Link_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing linker benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "link_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "Stil Compiler Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses small patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// fail if we reach here
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_linker_reallBig_debug()
//
//  Description: benchmark test of stil linker
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
bool
UT_Test::SM_linker_reallyBig_debug( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 30;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "job_linker_reallyBig_benchmark";

	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_LinkReallyBig_d.csh";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "Link_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing linker benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "reallyBigLink_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "ReallyBig Job Linker Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename,  getenv( "DMD_TESTER_MODE" ));
		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses reallyBig oddEven patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// fail if we reach here
	//
	return( false );
}

/////////////////////////////////////////////////////////////////////////////
//
//  SM_linker_reallBig_release()
//
//  Description: benchmark test of stil linker
//  Arguments: none
//
//  Return Value: true if test passes, false if test fails
//  	return data in the DS_Data class
//
//  Comments: `use system() to execute the unit test.  The unit test executable 
//  must return '0' for pass, a positive number for fail.  Negative numbers 
//  are reserved for the kernel fail returns from system().  Fail codes are
//  at the discretion of the desiner, as long as they are all > 0.
//
/////////////////////////////////////////////////////////////////////////////
bool
UT_Test::SM_linker_reallyBig_release( DS_Data *data )
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 30;
	char benchString[ 1000 ];
	char compString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "job_linker_reallyBig_benchmark";

	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_LinkReallyBig.csh";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		EH_ErrorData warning( EH_WARNING, "no test found", __LINE__, __FILE__ );
		warning.handleError();
		return( false );
	}

	data->set( "Profile test executed: " );
	data->add( pathName );
	data->add( "\n" );
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "Link_benchmark" );
		if( finput == 0 )
		{
			EH_ErrorData warning( EH_WARNING, "missing linker benchmark file", __LINE__, __FILE__ );
			warning.handleError();
			return( false );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		sprintf( appString, "reallyBigLink_%s", getenv( "DMD_TESTER_MODE" ));
		con->SetAppName( appString );
		con->DataSetName( "ReallyBig Job Linker Benchmark" );
		sprintf( benchString, "%f", benchmark );
		char pathstring[ 1000 ];
		sprintf( pathstring, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename,  getenv( "DMD_TESTER_MODE" ));
		//
		// compareValue = -1 means it is not used, everything passes
		//
		data->add( "Benchmark value = " );
		data->add( benchmark );
		data->add( " secs.\n" );
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses reallyBig oddEven patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			data->add( "Limit = " );
			data->add( compareValue );
			data->add( " secs.\n" );

			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( pathstring );
				delete( con );
				return( true );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( pathstring );
				delete( con );
				return( false );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "0" );
			con->Write( pathstring );
			delete( con );
			return( true );
		}
	}

	//
	// fail if we reach here
	//
	return( false );
}

