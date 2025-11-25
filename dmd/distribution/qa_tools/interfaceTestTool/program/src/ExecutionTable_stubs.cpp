#include <iostream>
#include "IT_ExecutionTableInterface.h"

static char *TEST_NAME = "verbose";
static char *API_LIST = "api1 api2";

using namespace std;

IT_ExecutionTableInterface::IT_ExecutionTableInterface()
{
}

IT_ExecutionTableInterface::~IT_ExecutionTableInterface()
{
}

void
IT_ExecutionTableInterface::SetVerboseMode( bool flag )
{
	return;
}

const char *
IT_ExecutionTableInterface::GetPrecursor( int testIndex )
{
	return( NULL );
}

const char *
IT_ExecutionTableInterface::GetPrecursor( const char *testName )
{
	return( NULL );
}

IT_TEST_RESULTS
IT_ExecutionTableInterface::ExecuteTest( int testIndex )
{
	return( IT_PASS );
}

IT_TEST_RESULTS
IT_ExecutionTableInterface::ExecuteTest( const char *testName )
{
	return( IT_PASS );
}

const char *
IT_ExecutionTableInterface::GetTestName( int testIndex )
{
	return( TEST_NAME );
}

int
IT_ExecutionTableInterface::FindTest( const char *testName )
{
	return( 1 );
}

const char *
IT_ExecutionTableInterface::GetAPIList( int testIndex )
{
	return( API_LIST );
}

const char *
IT_ExecutionTableInterface::GetAPIList( const char *testName )
{
	return( API_LIST );
}

int
IT_ExecutionTableInterface::GetTableSize()
{
	return( 1 );
}

