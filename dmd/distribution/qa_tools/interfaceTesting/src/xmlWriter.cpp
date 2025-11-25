//*******************************
//
// xmlWriter application
//
// This application is intended to write 
// xml benchmarks for the interfacetesting applications
//
// argv[1] (required) is application name, saved in 
// 	the file and used as the file name
// argv[2] (required) benchmark value, in microseconds
// argv[3] (required) exit condition
// atgv[4] (required) path, can be "." or "$DMD"
// argv[5] (optional) comments
//
//*******************************
#include <iostream>
#include <string.h>
#include "XW_Interface.h"

using namespace std;

int
main( int argc, char *argv[])
{
	char	*name	= NULL;
	char	*benchmark	= NULL;
	char	*exitCondition	= NULL;
	char	*comments	= NULL;
	char	*path		= NULL;
	char 	*appName	= NULL;
	XW_Interface *writer	= NULL;
	double	bench	= 0;
	
	//cout << "SLEEPING" << endl;
	//sleep( 30 );
	//cout << "AWAKE" << endl;

	try
	{
		//
		// initialize
		//
		// check argc, must be 6 or 7
		//
		if( argc < 6 )
		{
			cout << endl;
			cout << "xmlWriter: TOO FEW ARGS, exiting" << endl;
			return( 1 );
		}
		else if( argc > 7 )
		{
			cout << endl;
			cout << "xmlWriter: TOO MANY ARGS, exiting" << endl;
			return( 1 );
		}
		else if( argv[ 1 ] == NULL
				|| argv[ 2 ] == NULL 
				|| argv[ 3 ] == NULL 
				|| argv[ 4 ] == NULL 
				|| argv[ 5 ] == NULL )
		{
			cout << endl;
			cout << "xmlWriter: NULL ARGUMENT, exiting" << endl;
			return( 1 );
		}
		else if( strcmp( argv[ 1 ], "" ) == 0 
				|| strcmp( argv[ 2 ], "" ) == 0
				|| strcmp( argv[ 3 ], "" ) == 0 
				|| strcmp( argv[ 4 ], "" ) == 0 
				|| strcmp( argv[ 5 ], "" ) == 0 )
		{
			cout << endl;
			cout << "xmlWriter: MISSING ARGUMENT, exiting" << endl;
			return( 1 );
		}
	
		name = new( char[ strlen( argv[ 1 ]) + 1 ]);
		strcpy( name, argv[ 1 ]);

		benchmark = new( char[ strlen( argv[ 2 ]) + 1 ]);
		strcpy( benchmark, argv[ 2 ]);

		exitCondition = new( char[ strlen( argv[ 3 ]) + 1 ]);
		strcpy( exitCondition, argv[ 3 ]);

		path = new( char[ strlen( argv[ 4 ]) + strlen( name ) + strlen( "/" ) + strlen( ".xml" ) + 1 ]);
		strcpy( path, argv[ 4 ]);
		strcat( path, "/" );
		strcat( path, name );
		strcat( path, ".xml" );

		appName = new( char[ strlen( argv[ 5 ]) + 1 ]);
		strcpy( appName, argv[ 5 ]);
		
		if( argc == 7 )
		{
			comments = new( char[ strlen( argv[ 6 ]) + 1 ]);
			strcpy( comments, argv[ 6 ]);
		}

		//
		// xml stuff here
		//
		writer = new XW_Interface( "unused 1", "unused 2" );
		writer->DataSetName( name );
		if( comments != NULL )
		{
			writer->DataSetComments( comments );
		}
		bench = atof( benchmark );
		bench = bench/1000000;		// convert to seconds
		writer->SetAppName( appName );
		writer->BenchmarkValue( bench );
		writer->ExitCondition( exitCondition );
		writer->Write( path );

		//
		// clean up
		//
		if( writer != NULL )
		{
			delete( writer );
		}
		if( name != NULL )
		{
			delete[]( name );
			name = NULL;
		}
		if( benchmark != NULL )
		{
			delete[]( benchmark );
			benchmark = NULL;
		}
		if( exitCondition != NULL )
		{
			delete[]( exitCondition );
			exitCondition = NULL;
		}
		if( path != NULL )
		{
			delete[]( path );
			path = NULL;
		}
		if( appName != NULL )
		{
			delete[]( appName );
			appName = NULL;
		}
		if( comments != NULL )
		{
			delete[]( comments );
			comments = NULL;
		}
	}
	catch( ... )
	{	
		cout << endl;
		cout << "xmlWriter: EXCEPTION CAUGHT, exiting" << endl;
		
		//
		// clean up
		//
		if( writer != NULL )
		{
			delete( writer );
		}
		if( name != NULL )
		{
			delete[]( name );
			name = NULL;
		}
		if( benchmark != NULL )
		{
			delete[]( benchmark );
			benchmark = NULL;
		}
		if( exitCondition != NULL )
		{
			delete[]( exitCondition );
			exitCondition = NULL;
		}
		if( path != NULL )
		{
			delete[]( path );
			path = NULL;
		}
		if( comments != NULL )
		{
			delete[]( comments );
			comments = NULL;
		}
		
		return( 1 );
	}

	return( 0 );
}
