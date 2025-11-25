#include <string.h>
#include "IT_StateTableController.h"

using namespace std;

//##ModelId=4059E83102CE
IT_StateTableController::IT_StateTableController()
{
	init();
}

//##ModelId=404E3F45030C
IT_StateTableController::~IT_StateTableController()
{
}

//##ModelId=047237974617
void
IT_StateTableController::SetVerboseMode( bool mode )
{
	bool recoveryFlag = false;
	bool verboseMode = true;
	char	curTest[ 100 ];

	//
	// get current ctrls
	//
	recoveryFlag = GetRecoveryFlag();
	verboseMode = mode;
	if( GetCurrentTestName( curTest ) == false )
	{
		strcpy( curTest, "no_test" );
	}

	writeCtrl( curTest, recoveryFlag, verboseMode );

	return;
}

//##ModelId=4058FA4701E9
bool
IT_StateTableController::GetVerboseMode()
{
	char	temp[ 100 ];
	
	ifstream ctrl_r( CTRL_FILE );

	if( ctrl_r.is_open() == false )
	{
		return( true );
	}

	ctrl_r >> temp;		// test name
	ctrl_r >> temp;		// recovery flag
	ctrl_r >> temp;		// verbose mode
	
	ctrl_r.close();

	if( strcmp( "false", temp ) == 0 )
	{
		return( false );
	}

	return( true );
}

//##ModelId=4058FA47029E
void
IT_StateTableController::SetCurrentTestName( const char *name )
{
	bool 	recoveryFlag 	= false;
	bool	verboseMode 	= true;
	char	curTest[ 100 ];

	if( name != NULL )
	{
		//
		// get current ctrls
		//
		recoveryFlag = GetRecoveryFlag();
		verboseMode = GetVerboseMode();
		strcpy( curTest, name );

		writeCtrl( curTest, recoveryFlag, verboseMode );
	}

	return;
}

//##ModelId=4058FA48005A
bool
IT_StateTableController::GetCurrentTestName( char *storage )
{
	char	temp[ 100 ];

	ifstream ctrl_r( CTRL_FILE );

	if( storage == NULL )
	{
		return( false );
	}
	if( ctrl_r.is_open() == false )
	{
		return( false );
	}

	ctrl_r >> storage;

	ctrl_r.close();

	return( true );
}

//##ModelId=237374764617
void
IT_StateTableController::SetTestResult( const char *test, IT_TEST_RESULTS result )
{
	int	numTests = 0;
	char	temp[ 100 ];
	
	ofstream	results_w( TEST_RESULTS, ios_base::app );
	if( results_w.is_open() == false )
	{
		return;
	}

	numTests = GetNumberTests();
	numTests++;
	
	results_w << numTests << "\t";
	results_w << test << "\t";
	switch( result )
	{
		case IT_PASS:
			results_w << "IT_PASS";
			break;
		case IT_FAIL:
			results_w << "IT_FAIL";
			break;
		case IT_SEG_FAULT:
			results_w << "IT_SEG_FAULT";
			break;
		case IT_UNKNOWN:
			results_w << "IT_UNKNOWN";
			break;
		case IT_ACCESS_VIOLATION:
			results_w << "IT_ACCESS_VIOLATION";
			break;
		case IT_NOT_RUN:
			results_w << "IT_NOT_RUN";
			break;
		default:
			results_w << "IT_UNKNOWN";
	}
	results_w << endl;
	
	results_w.close();
	
	return;
}

//##ModelId=4058FE0F020A
void
IT_StateTableController::SetTestResult( IT_TEST_RESULTS result )
{
	char	temp[ 100 ];

	if( GetCurrentTestName( temp ) == true )
	{
		SetTestResult( temp, result );
	}

	return;
}

//##ModelId=4058FA4802DB
IT_TEST_RESULTS
IT_StateTableController::GetTestResult( const char *test )
{
	return( GetTestResult( findTest( test )));
}

//##ModelId=4058FA490065
IT_TEST_RESULTS
IT_StateTableController::GetTestResult( int index )
{
	char	temp_name[ 100 ];
	char	temp_results[ 100 ];
	int	test_num = 0;

	if( index > GetNumberTests() || index <= 0 )
	{
		return( IT_ACCESS_VIOLATION );
	}

	ifstream	results_r( TEST_RESULTS );

	if( results_r.is_open() == false )
	{
		return( IT_UNKNOWN );
	}
	
	while( !results_r.eof() && test_num!=index )
	{
		results_r >> test_num;
		results_r >> temp_name;
		results_r >> temp_results;
	}
	
	results_r.close();
	
	if( strcmp( "IT_PASS", temp_results ) == 0 )
	{
		return( IT_PASS );
	}
	else if( strcmp( "IT_FAIL", temp_results ) == 0 )
	{
		return( IT_FAIL );
	}
	else if( strcmp( "IT_SEG_FAULT", temp_results ) == 0 )
	{
		return( IT_SEG_FAULT );
	}
	else if( strcmp( "IT_UNKNOWN", temp_results ) == 0 )
	{
		return( IT_UNKNOWN );
	}
	else if( strcmp( "IT_ACCESS_VIOLATION", temp_results ) == 0 )
	{
		return( IT_ACCESS_VIOLATION );
	}
	else if( strcmp( "IT_NOT_RUN", temp_results ) == 0 )
	{
		return( IT_NOT_RUN );
	}
	
	return( IT_UNKNOWN );
}

//##ModelId=4058FA490200
IT_TEST_RESULTS
IT_StateTableController::GetLastTestResult()
{
	return( GetTestResult( GetNumberTests()));
}

//##ModelId=4058FA490296
bool
IT_StateTableController::GetLastTestName( char *storage )
{
	int	test_num = 0;
	char	temp[ 100 ];

	if( storage == NULL )
	{
		return( false );
	}

	ifstream results_r( TEST_RESULTS );
	if( results_r.is_open() == false )
	{
		return( false );
	}

	while( !results_r.eof())
	{
		results_r >> test_num;
		results_r >> storage;	// test name
		results_r >> temp;	// results
	}

	results_r.close();
	
	return( true );
}

//##ModelId=4058FA490318
int
IT_StateTableController::GetNumberTests()
{
	int	numTests = 0;
	char	temp[ 100 ];

	ifstream results_r( TEST_RESULTS );

	if( results_r.is_open() == false )
	{
		return( 0 );
	}

	while( !results_r.eof())
	{
		results_r >> numTests;
		results_r >> temp;	// test name
		results_r >> temp;	// test results
	}

	results_r.close();

	return( numTests );
}

//##ModelId=4059D2BD02B6
void
IT_StateTableController::SetRecoveryFlag( bool flag )
{
	bool	recoveryFlag	= false;
	bool 	verboseMode	= true;
	char	curTest[ 100 ];

	//
	// get current ctrls
	//
	recoveryFlag = flag;
	verboseMode = GetVerboseMode();
	if( GetCurrentTestName( curTest ) == false )
	{
		strcpy( curTest, "no_test" );
	}

	writeCtrl( curTest, recoveryFlag, verboseMode );

	return;
}

//##ModelId=4059D2BD02E8
bool
IT_StateTableController::GetRecoveryState()
{
	char	temp[ 100 ];
	char	temp1[ 100 ];

	//
	// check that both files exist
	// if not, no recovery
	//
	ifstream	ctrl_r( CTRL_FILE );
	if( ctrl_r.is_open() == false )
	{
		return( false );
	}
	
	ifstream	results_r( TEST_RESULTS );
	if( results_r.is_open() == false )
	{
		ctrl_r.close();
		return( false );
	}

	//
	// test that there is something in the files
	//
	ctrl_r >> temp;
	results_r >> temp1;

	if( strcmp( "", temp ) == 0 || strcmp( "", temp1 ) == 0 )
	{
		ctrl_r.close();
		results_r.close();
		return( false );
	}

	//
	// check recovery flag
	//
	if( GetRecoveryFlag() == true )
	{
		ctrl_r.close();
		results_r.close();
		return( true );
	}
	
	//
	// check that the number of tests stored is greater than 0
	// and that current test name is not 'no_test', this
	// will allow us to easily make first line of the test results
	// file a header
	// if fail here, no recovery
	//
	if( GetNumberTests() < 1 )
	{
		if( GetCurrentTestName( temp ) == true )
		{
			if( strcmp( NO_TEST, temp ) == 0 )
			{
				ctrl_r.close();
				results_r.close();
				return( false );
			}
		}
	}

	//
	// check that current test name and test results last name are 
	// the same, if so no recovery
	// if different, then recover
	//
	if( GetCurrentTestName( temp ) == true )
	{
		if( GetLastTestName( temp1 ) == true )
		{
			if( strcmp( temp, temp1 ) != 0 )
			{
				ctrl_r.close();
				results_r.close();
				return( true );
			}
		}
	}
	
	ctrl_r.close();
	results_r.close();

	return( false );
}

//##ModelId=40609E28028D
bool
IT_StateTableController::HasTestRun( const char * test )
{
	if( segFault( test ) == true )
	{
		return( false );
	}
	if( findTest( test ) < 0 )
	{
		return( false );
	}

	return( true );
}

//##ModelId=4072F5960399
bool
IT_StateTableController::segFault( const char *test )
{
	//
	// get the LAST in the file, that is the most recent
	//
	int	num_lines = 0;
	int	line = 0;
	int	i = 0;
	char	temp[ 100 ];
	char	num[ 100 ];
	char	name[ 100 ];
	char	results[ 100 ];

	ifstream	results_r( TEST_RESULTS );

	if( results_r.is_open() == false )
	{
		return( false );
	}
	
	//
	// count the number of lines in the file
	//
	while( !results_r.eof())
	{
		results_r.getline( temp, 100 );
		num_lines++;
	}
	results_r.close();
	
	//
	// get last line, check then move backwards in file
	// ignore first line
	//
	for( line=num_lines ; line>1 ; line-- )
	{
		 ifstream myResults_r( TEST_RESULTS );
		 for( i=0 ; i<line ; i++ )
		 {
			 myResults_r >> num;
			 myResults_r >> name;
			 myResults_r >> results;
		 }
		 if( strcmp( "IT_SEG_FAULT", results ) == 0 )
		 {
			 results_r.close();
			 return( true );
		 }
		 if( strcmp( test, name ) == 0 )
		 {
			 results_r.close();
			 return( false );
		 }
	}
	
	return( false );
}

//##ModelId=40609E280388
int
IT_StateTableController::findTest( const char *test )
{
	//
	// get the LAST in the file, that is the most recent
	//
	int	num_lines = 0;
	int	line = 0;
	int	i = 0;
	char	temp[ 100 ];
	char	num[ 100 ];
	char	name[ 100 ];
	char	results[ 100 ];

	ifstream	results_r( TEST_RESULTS );

	if( results_r.is_open() == false )
	{
		return( -1 );
	}
	
	//
	// count the number of lines in the file
	//
	while( !results_r.eof())
	{
		results_r.getline( temp, 100 );
		num_lines++;
	}
	results_r.close();
	
	//
	// get last line, check then move backwards in file
	// ignore first line
	//
	for( line=num_lines ; line>=0 ; line-- )
	{
		ifstream myResults_r( TEST_RESULTS );
		for( i=0 ; i<=line ; i++ )
		{
			myResults_r >> num;
			myResults_r >> name;
			myResults_r >> results;
		}
		if( strcmp( test, name ) == 0 )
		{
			myResults_r.close();
			return( atoi( num ));
		}
		myResults_r.close();
	}

	return( -1 );
}

//##ModelId=4068BE7B01CA
bool
IT_StateTableController::GetTestName( int test_num, char *storage )
{
	int 	num = 0;
	char	name[ 100 ];
	char	results[ 100 ];

	if( storage == NULL )
	{
		return( false );
	}

	if( test_num <= 0 || test_num > GetNumberTests())
	{
		return( false );
	}

	ifstream	results_r( TEST_RESULTS );

	if( results_r.is_open() == false )
	{
		return( false );
	}

	while( !results_r.eof())
	{
		results_r >> num;
		results_r >> name;
		results_r >> results;
		if( num == test_num )
		{
			strcpy( storage, name );
			return( true );
		}
	}

	return( false );
}

			
//##ModelId=40609E290004
void
IT_StateTableController::init()
{
	char	temp[ 100 ];
	
	if( GetRecoveryState() == false )
	{
		ofstream	ctrl_w( CTRL_FILE );
		ctrl_w << "no_test\tfalse\ttrue" << endl;
		ctrl_w.close();

		ofstream	results_w( TEST_RESULTS );
		results_w << "0\tTEST\tRESULTS" << endl;
		results_w.close();

		SetRecoveryFlag( false );
	}
	else
	{
		SetRecoveryFlag( true );
	}

	return;
}

void
IT_StateTableController::writeCtrl( const char *testName, 
					bool recoveryFlag,
					bool verboseMode )
{
	ofstream ctrl_w( CTRL_FILE );
	if( ctrl_w.is_open() == true )
	{
		ctrl_w << testName;
		if( recoveryFlag == true )
		{
			ctrl_w << "\ttrue";
		}
		else
		{
			ctrl_w << "\tfalse";
		}
		if( verboseMode == false )
		{
			ctrl_w << "\tfalse";
		}
		else
		{
			ctrl_w << "\ttrue";
		}
		ctrl_w << endl;
		
		ctrl_w.close();
	}

	return;
}

//##ModelId=4061D14802BE
bool
IT_StateTableController::GetRecoveryFlag()
{
	char 	temp[ 100 ];

	ifstream ctrl_r( CTRL_FILE );
	
	if( ctrl_r.is_open() == true )
	{
		ctrl_r >> temp;	// name
		ctrl_r >> temp; // recovery flag
		ctrl_r.close();
		if( strcmp( "true", temp ) == 0 )
		{
			return( true );
		}
	}

	return( false );
}

