#include "IT_StateTableInterface.h"

using namespace std;

IT_StateTableInterface::IT_StateTableInterface()
{
}

IT_StateTableInterface::~IT_StateTableInterface()
{
}

void
IT_StateTableInterface::SetVerboseMode( bool flag )
{
	return;
}

bool
IT_StateTableInterface::GetVerboseMode()
{
	return( false );
}

void
IT_StateTableInterface::SetCurrentTestName( const char *name )
{
	return;
}

bool
IT_StateTableInterface::GetCurrentTestName( char *storage )
{
	strcpy( storage, "myTest" );

	return( true );
}

void
IT_StateTableInterface::SetTestResult( const char *test, IT_TEST_RESULTS result )
{
	return;
}

void
IT_StateTableInterface::SetTestResult( IT_TEST_RESULTS result )
{
	return;
}

IT_TEST_RESULTS
IT_StateTableInterface::GetTestResult( const char *test )
{
	return( IT_PASS );
}

IT_TEST_RESULTS
IT_StateTableInterface::GetTestResult( int index )
{
	return( IT_PASS );
}

IT_TEST_RESULTS
IT_StateTableInterface::GetLastTestResult()
{
	return( IT_PASS );
}

bool
IT_StateTableInterface::GetLastTestName( char *storage )
{
	strcpy( storage, "myTest" );

	return( true );
}

int
IT_StateTableInterface::GetNumberTests()
{
	return( 1 );
}

void
IT_StateTableInterface::SetRecoveryFlag( bool flag )
{
	return;
}

bool
IT_StateTableInterface::GetRecoveryFlag()
{
	return( false );
}

bool
IT_StateTableInterface::GetRecoveryState()
{
	return( false );
}

bool
IT_StateTableInterface::HasTestRun( const char *test )
{
	return( true );
}

bool
IT_StateTableInterface::GetTestName( int num, char *storage )
{
	if( num != 1 || storage == NULL )
	{
		return( false );
	}

	strcpy( storage, "myTest" );

	return( true );
}

