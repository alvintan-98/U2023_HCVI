#include "IT_LogInterface.h"

using namespace std;

IT_LogInterface::IT_LogInterface()
{
}

IT_LogInterface::IT_LogInterface( IT_StateTableInterface *stateTable )
{
}

IT_LogInterface::~IT_LogInterface()
{
}

void
IT_LogInterface::SetVerboseMode( bool flag )
{
	return;
}

void
IT_LogInterface::WriteLog( const char *testName )
{
	return;
}

bool
IT_LogInterface::GetVerboseMode()
{
	return( false );
}

