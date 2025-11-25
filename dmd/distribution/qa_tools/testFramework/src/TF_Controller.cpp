//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 20 $
//   $Date: 3/06/03 9:51a $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version: 1.0
//
//   Date: 3/19/03
//
//   Author: dhoskin
//
//   Description: unit test controller
//
//-----------------------------------------------------------------------------
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#ifndef WIN32
#include <unistd.h>
#include <sys/param.h>
#endif

#include "TF_Controller.h"
#include "EH_ErrorData.h"
#include "DS_Data.h"

using namespace std;

//##ModelId=3EA9AFB70166
/////////////////////////////////////////////////////////////////////////////
//
//  TF_Controller()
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
TF_Controller::TF_Controller()
{
	m_name 	= 0;
	m_logPathName 	= 0;
	m_reportingMode = TF_REPORTING_MODE_ALL;
	m_testCaseList 	= 0;
	m_testCaseListEnd = 0;
	m_runAll = false;
	m_overAllPass = true;
	m_numFails = 0;
	m_numRun = 0;
	putenv( "DMD_TESTER_MODE=online" );	// default to hardware mode
}

//##ModelId=3EA9AFB70167
/////////////////////////////////////////////////////////////////////////////
//
//  TF_Controller()
//
//  Description: copy constructor
//
//  Arguments: controller to be copied
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
TF_Controller::TF_Controller(const TF_Controller& right)
{
	m_name = 0;
	m_logPathName = 0;
	m_testCaseList = 0;
	m_testCaseListEnd = 0;
	TF_TestCaseName	*tempLeft = 0;
	TF_TestCaseName *tempRight = 0;
	m_runAll = right.m_runAll;
	m_overAllPass = right.m_overAllPass;
	m_numFails = right.m_numFails;
	m_numRun = right.m_numRun;
	putenv( "DMD_TESTER_MODE=online" );	// default to hardware mode

	if( right.m_name != 0 )
	{
		m_name = new( char[ strlen( right.m_name ) + 1 ]);
		strcpy( m_name, right.m_name );
	}

	m_reportingMode = right.m_reportingMode;

	if( right.m_logPathName )
	{
		m_logPathName = new( char[ strlen( right.m_logPathName ) + 1 ]);
		strcpy( m_logPathName, right.m_logPathName );
	}

	if( right.m_testCaseList != 0 )
	{
		m_testCaseList = new( struct TF_TestCaseName );
		m_testCaseList->name = 0;
		if( right.m_testCaseList->name != 0 )
		{
			m_testCaseList->name = new( char[ strlen( right.m_testCaseList->name ) + 1 ]);
			strcpy( m_testCaseList->name, right.m_testCaseList->name );
		}
		
		tempLeft = m_testCaseList;
		tempRight = right.m_testCaseList->next;
		while( tempRight != 0 )
		{
			tempLeft->next = new( struct TF_TestCaseName );
			tempLeft = tempLeft->next;
			tempLeft->next = 0;
			if( tempRight->name != 0 )
			{
				tempLeft->name = new( char[ strlen( tempRight->name ) + 1 ]);
				strcpy( tempLeft->name, tempRight->name );
			}
			tempRight = tempRight->next;
		}
		m_testCaseListEnd = tempLeft;
	}
}

//##ModelId=3EA9AFB70176
/////////////////////////////////////////////////////////////////////////////
//
//  ~TF_Controller()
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
TF_Controller::~TF_Controller()
{
	cleanUp();
}

//##ModelId=3EA9AFB70177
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
void
TF_Controller::runTests( const char *const configPathName )
{
	cout << "\nStarting Unit Test\n";

	//
	// get the tests
	//
	if( configPathName == 0 )
	{
		throw EH_ErrorData( "no config file specified", __LINE__, __FILE__ );
	}
	cout << "Opening the Config File\n";
	getTestsFromDisk( configPathName );

	//
	// open log
	//
	cout << "Opening the Log File\n";
	openLog();
	
	//
	// do some error checking
	//
	cout << "Error Checking the Config File\n";
	if( m_logPathName == 0 )
	{
		throw EH_ErrorData( "no log file specified to write to", __LINE__, __FILE__ );
	}

	//
	// try block starts here because these errors are 
	// added to the test log, anything outside this block
	// are errors which occur when there is no test log open
	//
	try
	{
		if( m_name == 0 )
		{
	 		EH_ErrorData warning( EH_WARNING, "no test suite name specified", __LINE__, __FILE__ );
	 		warning.handleError();
		}
		if( m_runAll == false && m_testCaseList == 0 )
		{
			throw EH_ErrorData( "no tests specified", __LINE__, __FILE__ );
		}
	
		//
		// run and log tests
		//
		cout << "Running the Tests\n";
		run();
		cout << "Finished testing\n";
	}
	catch( EH_ErrorData& error )
	{
		error.handleError();
		cout << "Going belly up!\n";
	}
	catch( ... )
	{
		EH_ErrorData error( "unhandled exception", __LINE__, __FILE__ );
		error.handleError();
		cout << "Going belly up!\n";
	}

	//
	// close log and clean up
	//
	cout << "Checking for an error log\n";
	addErrorLog();
	cout << "Cleaning up\n";
	cleanUp();
	cout << "Leaving Unit Test\n";
	cout << "Bye\n\n";

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  run()
//
//  Description: open the results log
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70189
void
TF_Controller::run()
{
	int 			numTests = 0;
	int 			i = 0;
	struct TF_TestCaseName 	*thisTest = 0;
	bool 			result = false;
	DS_Data 		data;
	int 			testNum = 0;

	numTests = m_CUTInterface.getNumTests();
	if( numTests <= 0 )
	{
		char message[ 1000 ];
		sprintf( message, "illegal number of tests returned from the testsuite: %d", numTests );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	if( m_runAll == true )
	{
		for( i=1 ; i<=numTests ; i++ )
		{
			m_numRun++;
			testNum++;
			if( m_reportingMode == TF_REPORTING_MODE_ALL )
			{
				cout << "==============================================\n";
				cout << "Test # " << testNum << " " << m_CUTInterface.getTestName( i ) << " start\n";
				cout << "==============================================\n";
			}
			result = m_CUTInterface.runTest( i, &data );
			if( result == false )
			{
				m_numFails++;
				m_overAllPass = false;
			}
			if( m_reportingMode == TF_REPORTING_MODE_ALL || result == false )
			{
				m_flog << "Test # " << testNum << " " << m_CUTInterface.getTestName( i ) << "\n";
				m_flog << "Result: ";
				cout << "Test # " << testNum << " " << m_CUTInterface.getTestName( i ) << " end\n";
				cout << "Result: ";
				if( result == false )
				{
					m_flog << "Fail\n";
					cout << "Fail\n";
				}
				else
				{
					m_flog << "Pass\n";
					cout << "Pass\n";
				}
				if( data.get() != 0 )
				{
					m_flog << data.get();
					cout << data.get();
					data.clear();
				}
				m_flog << "\n";
				cout << "\n";
			}
		}
	}
	else
	{
		thisTest = m_testCaseList;
		while( thisTest != 0 )
		{
			//
			// validate if the test represented by temp is available
			//
			i = 1;
			while( i <= numTests && strcmp( thisTest->name, m_CUTInterface.getTestName( i )) != 0 )
			{
				i++;
			}
			
			if( i <= numTests && strcmp( thisTest->name, m_CUTInterface.getTestName( i )) == 0 )
			{
				m_numRun++;
				testNum++;
				if( m_reportingMode == TF_REPORTING_MODE_ALL )
				{
					cout << "==============================================\n";
					cout << "Test # " << testNum << " " << m_CUTInterface.getTestName( i ) << " start\n";
					cout << "==============================================\n";
				}
				result = m_CUTInterface.runTest( i, &data );
				if( result == false )
				{
					m_numFails++;
					m_overAllPass = false;
				}
				if( m_reportingMode == TF_REPORTING_MODE_ALL || result == false )
				{
					m_flog << "Test # " << testNum << " " << thisTest->name << "\n";
					m_flog << "Result: ";
					cout << "Test # " << testNum << " " << m_CUTInterface.getTestName( i ) << " end\n";
					cout << "Result: ";
					if( result == false )
					{
						m_flog << "Fail\n";
						cout << "Fail\n";
					}
					else
					{
						m_flog << "Pass\n";
						cout << "Pass\n";
					}
					if( data.get() != 0 )
					{
						m_flog << data.get();
						cout << data.get();
						data.clear();
					}
					m_flog << "\n";
					cout << "\n";
				}
			}
			else
			{
				char message[ 1000 ];
				sprintf( message, "could not find test: %s", thisTest->name );
				EH_ErrorData warning( EH_WARNING, message, __LINE__, __FILE__ );
				warning.handleError();
			}
			thisTest = thisTest->next;
		}
	}

	//
	// finish logging
	//
	m_flog << "Total Tests Run: " << m_numRun << "\n";
	m_flog << "Number Failures: " << m_numFails << "\n";
	m_flog << "Overall Result: ";
	cout << "Total Tests Run: " << m_numRun << "\n";
	cout << "Number Failures: " << m_numFails << "\n";
	cout << "Overall Result: ";
	if( m_overAllPass == false )
	{
		m_flog << "Fail\n\n";
		cout << "Fail\n\n";
	}
	else
	{
		m_flog << "Pass\n\n";
		cout << "Pass\n\n";
	}

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  openLog()
//
//  Description: open the results log
//
//  Arguments: none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70188
void
TF_Controller::openLog()
{
	time_t systime;
#ifndef WIN32
	char hostName[ MAXHOSTNAMELEN + 1 ];
#else
	char *hostName = "UNKNOWN";
#endif

	systime = time( 0 );

	m_flog.open( m_logPathName );
	if( m_flog == 0 || m_flog.is_open() == false )
	{
		throw EH_ErrorData( "cannot open the log file", __LINE__, __FILE__ );
	}

#ifndef WIN32
	if( gethostname( hostName, MAXHOSTNAMELEN ) != 0 )
	{
		throw EH_ErrorData( "Cannot get hostname" , __LINE__, __FILE__ );
	}
#endif

	m_flog << "Test Log Results\n";
	m_flog << "=====================\n";
	m_flog << "Test Name: " << m_name << "\n";
	m_flog << "Date and Time: " << ctime( &systime );
	m_flog << "Host: " << hostName << "\n\n";

	return;
}

//##ModelId=3EA9AFB70179
/////////////////////////////////////////////////////////////////////////////
//
//  getTestsFromDisk()
//
//  Description: load from the config file
//
//  Arguments: path and name of the config file
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void
TF_Controller::getTestsFromDisk( const char *const configPathName )
{
	char token[ TF_CONFIG_BUFFER_SIZE ];

	m_finput.open( configPathName );
	if( m_finput == 0 )
	{
		char message[ 1000 ];
		sprintf( message, "failed to open config file %s", configPathName );
		throw EH_ErrorData( message, __LINE__, __FILE__ );
	}

	//
	// parse config file
	//
	while( !m_finput.eof() && strcmp( "END_FILE", token ) != 0 )
	{
		getToken( token );
		//
		// figure out what the token is, if can't figure
		// out what it is, send message to screen and write
		// warning to error log, but continue on
		//
		if( strcmp( "TEST_NAME", token ) == 0 )
		{
			getToken( token );
			if( !m_finput.eof())
			{
				if( m_name != 0 )
				{
					delete[]( m_name );
					m_name = 0;
				}
				m_name = new( char[ strlen( token ) + 1 ]);
				strcpy( m_name, token );
			}
		}
		else if( strcmp( "REPORTING_MODE_ALL", token ) == 0 )
		{
			m_reportingMode = TF_REPORTING_MODE_ALL;
		}
		else if( strcmp( "REPORTING_MODE_FAILS_ONLY", token ) == 0 )
		{
			m_reportingMode = TF_REPORTING_MODE_FAILS_ONLY;
		}
		else if( strcmp( "LOG_NAME_PATH", token ) == 0 )
		{
			getToken( token );
			if( !m_finput.eof())
			{
				if( m_logPathName != 0 )
				{
					delete[]( m_logPathName );
					m_logPathName = 0;
				}
				m_logPathName = new( char[ strlen( token ) + 1 ]);
				strcpy( m_logPathName, token );
			}
		}
		else if( strcmp( "TEST_ALL", token ) == 0 )
		{
			m_runAll = true;
		}
		else if( strcmp( "OFFLINE_MODE", token ) == 0 )
		{
			putenv( "DMD_TESTER_MODE=offline" ); 	// offline mode is one
#ifdef WIN32
#else
			unsetenv( "DriverHome" );
#endif
		}
		else if( strcmp( "ONLINE_MODE", token ) == 0 )
		{
			putenv( "DMD_TESTER_MODE=online" );	// online mode is zero
			putenv( "DriverHome=REAL" );
		}
		else if( strcmp( "START_TEST", token ) == 0 )
		{	
			//
			// yank names
			//
			getToken( token );
			while( !m_finput.eof() && strcmp( "END_TEST", token ) != 0 )
			{
				if( m_testCaseList == 0 )
				{
					m_testCaseList = new( struct TF_TestCaseName );
					m_testCaseList->name = new( char[ strlen( token ) + 1 ]);
					strcpy( m_testCaseList->name, token );
					m_testCaseList->next = 0;
					m_testCaseListEnd = m_testCaseList;
				}
				else
				{
					m_testCaseListEnd->next = new( struct TF_TestCaseName );
					m_testCaseListEnd = m_testCaseListEnd->next;
					m_testCaseListEnd->name = new( char[ strlen ( token ) + 1 ]);
					strcpy( m_testCaseListEnd->name, token );
					m_testCaseListEnd->next = 0;
				}
				getToken( token );
			}
		}
		else
		{
			if( strcmp( "END_FILE", token ) != 0 )
			{
				m_finput.close();
				char message[ 1000 ];
				sprintf( message, "unrecognized token found during parsing of config file: %s", token );
				throw EH_ErrorData( message, __LINE__, __FILE__ );
			}
		}
	}

	m_finput.close();

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  getToken()
//
//  Description: get a token and parse out comments
//
//  Arguments: pointer to the buffer where the token will be put
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EB8350C01EE
void
TF_Controller::getToken( char *token )
{
	char *position;
	m_finput >> token;

	//
	// first strip out comments starting with this token
	//
	while( strncmp( token, "//", 2 ) == 0 )
	{	
		m_finput.getline( token, TF_CONFIG_BUFFER_SIZE, '\n' );
		m_finput >> token;
	}

	//
	// now look to see if a comment is part of this token
	// then take it out
	//
	if(( position = strstr( token, "//" )) != 0 )
	{
		*position = '\0';
	}

	return;
}

//##ModelId=3EA9AFB70187
/////////////////////////////////////////////////////////////////////////////
//
//  cleanUp()
//
//  Description: clean up all data members, close all files, etc.
//
//  Arguments:  none
//
//  Return Value: none
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
void
TF_Controller::cleanUp()
{
	m_flog.close();

	TF_TestCaseName *temp = 0;
	if( m_name != 0 )
	{
		delete[]( m_name );
		m_name = 0;
	}
	if( m_logPathName != 0 )
	{
		delete[]( m_logPathName );
		m_logPathName = 0;
	}
	while( m_testCaseList != 0 )
	{
		temp = m_testCaseList->next;
		delete[]( m_testCaseList->name );
		delete( m_testCaseList );
		m_testCaseList = temp;
	}
}

/////////////////////////////////////////////////////////////////////////////
//
//  showHelp()
//
//  Description: print out a description of how to 
//
//  Arguments: 
//
//  Return Value: 
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB7018A
void
TF_Controller::showHelp()
{
	cout << "\n";
	cout << "HELP\n";
	cout << "====\n";
	cout << "Unit test is run with the command line instruction:\n";
	cout << "\tunitTest <path and name of config file>\n";
	cout << "\n";
	cout << "The config file contains information required by unitTest to run\n";
	cout << "and the tokens needed by unitTest to interpret the information\n";
	cout << "\n";
	cout << "The config file tokens are:\n";
	cout << "TEST_NAME <name> is used to set the name used in the results log.\n";
	cout << "REPORTING_MODE_ALL and TF_REPORTING_MODE_FAILS_ONLY set the\n";
	cout << "\tlog reporting mode\n";
	cout << "LOG_NAME_PATH <path/name> sets the name and path of the results log\n";
	cout << "START_TEST <test 1 name> <test 2 name> etc. UT_END_TEST\n";
	cout << "\tdelineates the tests to be run.  These are the test names embedded\n";
	cout << "\tin the test suite\n";
	cout << "RUN_ALL runs all tests in the suite.  It supersedes the UT_START_TEST/\n";
	cout << "\tEND_TEST block. If UT_RUN_ALL is used a UT_START_TEST/UT_END_TEST\n";
	cout << "\tneed not be in the config file\n";
	cout << "END_FILE must be at the end of the file\n\n";
	
	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  setTests()
//
//  Description: set the tests object pointer
//
//  Arguments: pointer to tests object
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70195
void
TF_Controller::setTests( TF_Test *tests )
{
	m_CUTInterface.setTests( tests );

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  addErrorLog()
//
//  Description: add error log to the test log
//
//  Arguments: void
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EA9AFB70197
void
TF_Controller::addErrorLog()
{
	ifstream errorLog( "EH_errorLog" );
	char e;

	if( errorLog == 0 )
	{
		//
		// no error log, just return
		// 
		return;
	}

	m_flog << "\n";
	m_flog << "Errors and Warnings detected.\n";
	m_flog << "=============================\n";
	
	while( !errorLog.eof())
	{
		e = errorLog.get();
		if( e != EOF )
		{
			m_flog << e;
		}
	}	
	
	m_flog << "\n";

	errorLog.close();

	return;
}

/////////////////////////////////////////////////////////////////////////////
//
//  getTestType()
//
//  Description: get type of test
//
//  Arguments: void
//
//  Return Value: void
//
//  Comments: 
//
/////////////////////////////////////////////////////////////////////////////
//##ModelId=3EC163AE00AD
void
TF_Controller::getTestType()
{
	return;
}

