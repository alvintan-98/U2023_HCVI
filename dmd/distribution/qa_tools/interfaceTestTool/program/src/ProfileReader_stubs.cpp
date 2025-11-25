#include <iostream>
#include "IT_ProfileReaderInterface.h"

using namespace std;

static char *TEST_NAME = "verbose";
static char *LOG_NAME = "test.log";

IT_ProfileReaderInterface::IT_ProfileReaderInterface()
{
}

IT_ProfileReaderInterface::~IT_ProfileReaderInterface()
{
}

bool
IT_ProfileReaderInterface::SetProfileName( const string& name )
{
	return( true );
}

bool
IT_ProfileReaderInterface::GetVerboseMode()
{
	return( false );
}

const char *
IT_ProfileReaderInterface::GetTestName( int index )
{
	return( TEST_NAME );
}

const char *
IT_ProfileReaderInterface::GetLogfileName()
{
	return( LOG_NAME );
}

int
IT_ProfileReaderInterface::GetNumTests()
{
	return( 1 );
}

