#include <iostream>
#include <vector>
#include <string.h>

#ifdef WIN32
#include "csc_stubs.h"
extern fakeTester *cscTester;
#else
#include "CscDmd.h"
#endif

using namespace std;

extern bool isOnline();
extern bool checkTableName( const char *, const char ** );

int
timingTest( char *buf )
{
 int status = 0; //pass

 try
 {
	char	temp[ 1000 ];
	bool online = isOnline();
	strcpy( buf, "" );

	//
	//cscTester->getTimingNames()
	//
	vector<string> timingNames;
	cout << "Testing cscTester->getTimingNames()" << endl;
	strcat( buf, "Testing cscTester->getTimingNames()\n" );
	cscTester->getTimingNames( timingNames );
	if( timingNames.size() != 1 )
	{
		cout << "fails size" << endl;
		cout << "is: " << timingNames.size() << " should be: 1" << endl;
		sprintf( temp, "fails size\nis: %d should be: 1\n", timingNames.size());
		strcat( buf, temp );
		status = 1;
	}
	if( strcmp(( timingNames[ 0 ]).data(), "def" ) != 0 )
	{
		cout << "fails name" << endl;
		cout << "is: " << ( timingNames[ 0 ]).data() << " should be: def" << endl;
		strcat( buf, "fails name\n" );
		strcat( buf, "is: " );
		strcat( buf, ( timingNames[ 0 ]).data());
	    	strcat( buf, "should be: def\n" );
		status = 1;
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()
	//
	CSCTimingInterface *myTiming = NULL;
	cout << "Testing cscTester->Timing()" << endl;
	strcat( buf, "Testing cscTester->Timing()\n" );
	myTiming = cscTester->Timing( "def" );
	if( myTiming == NULL )
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()->getWftNames()
	//
	vector<string> wftNames;
	cout << "Testing cscTester->Timing()->getWftNames()" << endl;
	strcat( buf, "Testing cscTester->Timing()->getWftNames()\n" );
	cscTester->Timing( "def" )->getWftNames( wftNames );
	if( wftNames.size() != 2 )
	{
		cout << "fails size" << endl;
		cout << "is: " << wftNames.size() << " should be: 2 " << endl;
		sprintf( temp, "fails size\nis: %d should be: 2\n", wftNames.size());
		strcat( buf, temp );
		status = 1;
	}
	
	char *tableNames[ 2 ] = 
	{ 
		"one", 
		"two" 
	};

	int i = 0;
	for( i=0 ; i<2 && i<wftNames.size() ; i++ )
	{
		if( strcmp(( wftNames[ i ]).data(), tableNames[ i ]) != 0 )
		{
			status = 1;
			cout << "fails name " << tableNames[ i ] << endl;
			cout << "is: " << ( wftNames[ i ]).data() << " should be: " << tableNames[ i ] << endl;
			sprintf( temp, "fails name %s\nis: %s should be: %s\n", tableNames[ i ], ( wftNames[ i ]).data(), tableNames[ i ]);
			strcat( buf, temp );
		}
		else
		{
			cout << tableNames[ i ] << "passes" << endl;
			sprintf( temp, "%s passes\n", tableNames[ i ]);
			strcat( buf, temp );
		}
	}

	//
	//cscTester->Timing()->Wft()
	//
	CSCWaveformTableInterface *myWft = NULL;
	cout << "Testing cscTester->Timing()->Wft()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()\n" );
	myWft = cscTester->Timing( "def" )->Wft( "one" );
	if( myWft == NULL )
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()->Wft()->setPeriod()/getPeriod
	//
	double set = 100e-6;
	double get = 0;
	cout << "Testing cscTester->Timing()->Wft()->setPeriod()/getPeriod()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->setPeriod()/getPeriod()\n" );
	cscTester->Timing( "def" )->Wft( "one" )->setPeriod( set );
	get = cscTester->Timing( "def" )->Wft( "one" )->getPeriod();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()->Wft()->getSignalNames()
	//
	vector<string> signalNames;
	cout << "Testing cscTester->Timing()->Wft()->getSignalNames()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->getSignalNames()\n" );
	cscTester->Timing( "def" )->Wft( "one" )->getSignalNames( signalNames );
#if 0
	//
	// DEBUG
	//
	cout << "DEBUG" << endl;
	cout << "size = " << signalNames.size() << endl;
	cout << "signal names:" << endl;
	for( int j=0 ; j<signalNames.size() ; j++ )
	{
		cout << signalNames[ j ].data() << endl;
	}
	cout << "end DEBUG" << endl;
	//
	// end DEBUG
	//
#endif
	
	if( signalNames.size() != 6 )
	{
		cout << "fails size" << endl;
		cout << "is: " << signalNames.size() << " should be: 24" << endl;
		sprintf( temp, "fails size\nis: %d should be: 24\n", signalNames.size());
		strcat( buf, temp );
		status = 1;
	}
	
	const char *sigTableNames[ 7 ] =
	{
		"INS",
		"BBUS",
		"ScanClk1", "ScanClk2",
		"SI1", "SO1", NULL
	};

	for( i=0 ; i<7 && i<signalNames.size() ; i++ )
	{
		if( checkTableName(( signalNames[ i ]).data(), sigTableNames ) == false )
		{
			status = 1;
			cout << "fails name " << sigTableNames[ i ] << endl;
			strcat( buf, "fails name " );
			strcat( buf, sigTableNames[ i ] );
			strcat( buf, "\n" );
		}
		else
		{
			cout << "passes name " << sigTableNames[ i ] << endl;
			strcat( buf, "passes name " );
			strcat( buf, sigTableNames[ i ] );
			strcat( buf, "\n" );
		}
	}

	//
	//cscTester->Timing()->Wft()->Signal()
	//
	CSCTimingPerSignalInterface *mySignal = NULL;
	cout << "Testing cscTester->Timing()->Wft()->Signal()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->Signal()\n" );
	mySignal = cscTester->Timing( "def" )->Wft( "one" )->Signal( "SO1" );
	if( mySignal == NULL )
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()->Wft()->Signal()->getWfcNames()
	//
	vector<char> wfcNames;
	cout << "Testing cscTester->Timing()->Wft()->Signal()->getWfcNames()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->Signal()->getWfcNames()\n" );
	mySignal->getWfcNames( wfcNames );
	//
	// DEBUG
	//
#ifdef DEBUG
	cout << "DEBUG" << endl;
	cout << "size = " << wfcNames.size() << endl;
	cout << "names:" << endl;
	for( int j=0 ; j<wfcNames.size() ; j++ )
	{
		cout << wfcNames[ j ] << endl;
	}
	cout << "end DEBUG" << endl;
	//
	// end DEBUG
	// 
#endif
	if( wfcNames.size() != 4 )
	{
		cout << "fails size" << endl;
		cout << "is: " << wfcNames.size() << " should be: 3" << endl;
		sprintf( temp, "fails size\nis: %d should be: 3\n", wfcNames.size());
		strcat( buf, temp );
		status = 1;
	}

	char wfcTable[ 4 ] =
	{
		'*',
		'H',
		'L',
		'X'
	};

	for( i=0 ; i<3 && i<wfcNames.size() ; i++ )
	{
		if( wfcNames[ i ] != wfcTable[ i ])
		{
			cout << "fails name" << endl;
			cout << "is: " << wfcNames[ i ] << " should be: " << wfcTable[ i ] << endl;
			sprintf( temp, "fails name\nis: %c should be: %c\n", wfcNames[ i ], wfcTable[ i ]);
			strcat( buf, temp );
		}
		else
		{
			cout << "passes name: " << wfcTable[ i ] << endl;
			sprintf( temp, "passes name: %c\n", wfcTable[ i ]);
		}
	}

	//
	//cscTester->Timing()->Wft()->Signal()->Wfc()
	//
	CSCWaveformCharacterInterface *myWfc = NULL;
	cout << "Testing cscTester->Timing()->Wft()->Signal()->Wfc()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->Signal()->Wfc()\n" );
	myWfc = mySignal->Wfc( 'H' );
	if( myWfc == NULL )
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()->Wft()->Signal()->Wfc()->setTime()/getTime()
	//
	set = 10e-9;
	get = 0;
	cout << "Testing cscTester->Timing()->Wft()->Signal()->Wfc()->setTime()/getTime()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->Signal()->Wfc()->setTime()/getTime()\n" );
	myWfc->setTime( 0, set );
	get = myWfc->getTime( 0 );
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}
	
	//
	//cscTester->Timing()->Wft()->Signal()->Wfc()->getEvent()
	//
	cout << "Testing cscTester->Timing()->Wft()->Signal()->Wfc()->getEvent()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->Signal()->Wfc()->getEvent()\n" );
	if( strcmp(( myWfc->getEvent( 0 )).data(), "H" ) != 0 )
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	//cscTester->Timing()->Wft()->Signal()->Wfc()->getNumberOfEvents()
	//
	cout << "Testing cscTester->Timing()->Wft()->Signal()->Wfc()->getNumberOfEvents()" << endl;
	strcat( buf, "Testing cscTester->Timing()->Wft()->Signal()->Wfc()->getNumberOfEvents()\n" );
	if( myWfc->getNumberOfEvents() != 1 )
	{
		status = 1;
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( status );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}
 }
 catch( CSCErrorException )
 {
	cout << "CSCErrorException caught" << endl;
        strcat( buf, "CSCErrorException caught\n" );
	status = 1;
 }

 return( status );
}


