//
// main
//
#include <iostream>
#include <fstream>
#include <string.h>
#include "IT_ProgramInterface.h"
#include "IT_ProfileReaderInterface.h"
#include "IT_ExecutionTableInterface.h"
#include "IT_LogInterface.h"
#include "IT_StateTableInterface.h"

#define PASS 0
#define FAIL 1

using namespace std;

int
main( int argc, char*argv[])
{
	int 	status	= PASS;
	char	temp[ 100 ];
	time_t	systime;
	IT_ProgramInterface		*program 	= NULL;
	IT_ProfileReaderInterface	*pri		= NULL;
	IT_ExecutionTableInterface	*eti		= NULL;
	IT_LogInterface			*li		= NULL;
	IT_StateTableInterface		*sti		= NULL;

	try
	{
		//
		// profile reader interface
		//
		if( status == PASS )
		{
			cout << "profile reader interface ";
			pri = new( IT_ProfileReaderInterface );
			cout << "constructor ";
		}
		if( pri == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}

		//
		// execution table interface
		//
		if( status == PASS )
		{
			cout << "execution table interface ";
			eti = new( IT_ExecutionTableInterface );
			cout << "constructor ";
		}
		if( eti == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}

		//
		// state table interface
		//
		if( status == PASS )
		{
			cout << "state table interface ";
			sti = new( IT_StateTableInterface );
			cout << "constructor ";
		}
		if( sti == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}

		//
		// log interface
		//
		if( status == PASS )
		{
			cout << "log interface ";
			li = new( IT_LogInterface )( sti );
			cout << "constructor ";
		}
		if( li == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}
		
		//
		// program interface
		//
		if( status == PASS )
		{
			cout << "program interface ";
			program = new( IT_ProgramInterface )( pri, eti, li, sti );
			cout << "constructor ";
		}
		if( program == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}
		//
		// OK, about all this can do is check 
		// that no segmentation faults are thrown
		//
		if( status == PASS )
		{
			cout << "testing Start() ";
			if( program->Start( "myTest" ) == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		delete( program );
		}
		if( pri != NULL )
		{
			delete( pri );
		}
		if( eti != NULL )
		{
			delete( eti );
		}
		if( li != NULL )
		{
			delete( li );
		}
		if( sti != NULL )
		{
			delete( sti );
		}
	}
	catch( ... )
	{
		cout << "Exception caught in main" << endl;
		status = FAIL;
	}

	cout << endl;
	if( status == 0 )
	{
		cout << "==> UT_Program Passes <==" << endl;
	}
	else
	{
		cout << "==> UT_Program Fails <==" << endl;
	}

	return( status );
}

