#include <iostream>

using namespace std;

int
header( int testStatus, char *testName, int cumStatus )
{
	int status = 0;

	cout << endl;
	cout << "+=======================" << endl;
	cout << "|" << endl;
	cout << "| " << testName << " ";
	if( testStatus == 0 )
	{
		cout << "Passes" << endl;
	}
	else
	{
		cout << "Fails with status " << testStatus << endl;
	}
	cout << "|" << endl;
	cout << "+=======================" << endl;
	cout << endl;

	if( testStatus != 0 || cumStatus != 0 )
	{
		status = 1;
	}

	return( status );
}

bool
isOnline()
{
	if( strcmp( getenv( "DMD_TESTER_MODE" ), "online" ) == 0 )
	{
		return( true );
	}

	return( false );
}

void
printTestingMode()
{
	cout << endl;
	cout << "Testing Mode is ";
	if( isOnline() == false )
	{
		cout << "not ";
	}
	cout << "online" << endl;
	cout << endl;

	return;
}

bool
checkTableName( const char *name, const char **table )
{
	int i = 0;

	while( *( table + i ) != NULL )
	{
		if( strcmp( name, *( table + i )) == 0 )
		{
			return( true );
		}
		i++;
	}

	return( false );
}

