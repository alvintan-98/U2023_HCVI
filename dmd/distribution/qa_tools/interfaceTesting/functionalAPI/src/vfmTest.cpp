//********************************
//
// vfm test
//
//*********************************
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

int
vfmTest( char *buf )
{
 int status = 0; // pass

 try
 {
	char temp[ 1000 ];
	unsigned int i = 0;
	unsigned long a = 0;
	double x = 0;

	bool online = isOnline();
	strcpy( buf, "" );

	//
	// seq->VFM()
	//
	cout << "Testing cscTester->VFM()" << endl;
	strcat( buf, "Testing cscTester->VFM()\n" );
	CSCVFMInterface *vfm = cscTester->VFM();
	if( vfm == NULL )
	{
		cout << "fails" << endl;
		strcat( buf, "fails\n" );
		return( 1 );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// setIndex/getIndex()
	//
	cout << "Testing cscTester->VFM()->getIndex() default" << endl;
	strcat( buf, "Testing cscTester->VFM()->getIndex() default\n" );
	a = vfm->getIndex( 1 );
	if( a!= 0 )
	{
		cout << "fails" << endl;
		cout << "is: " << a << " should be: 0" << endl;
		sprintf( temp, "fails\nis: %u should be: 0\n", a );
		strcat( buf, temp );
		status = 1;
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	cout << "Testing cscTester->VFM()->set/getIndex()" << endl;
	strcat( buf, "Testing cscTester->VFM()->set/getIndex()\n" );
	vfm->setIndex( 1, 1 );
	a = vfm->getIndex( 1 );
	if( online == true )
	{
		if( a!= 0 )
		{
			cout << "fails" << endl;
			cout << "is: " << a << " should be: 1" << endl;
			sprintf( temp, "fails\nis: %u should be: 1\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}
	else
	{
		if( a!= 0 )
		{
			cout << "fails" << endl;
			cout << "is: " << a << " should be: 1" << endl;
			sprintf( temp, "fails\nis: %u should be: 1\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}

	//
	// acquireFailStatus()
	//
	cout << "Testing cscTester->VFM()->acquireFailStatus()" << endl;
	strcat( buf, "Testing cscTester->VFM()->acquireFailStatus()\n" );
	vfm->acquireFailData(); // does it seg fault?
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// getFailSites()
	//
	cout << "Testing cscTester->VFM()->getFailSites()" << endl;
	strcat( buf, "Testing cscTester->VFM()->getFailSites()\n" );
	vector<unsigned long> siteList;
	vfm->getFailSites( siteList );
	a = ( unsigned long )siteList.size();
	if( online == true )
	{
		if( a != 0 )
		{
			cout << "fails" << endl;
			cout << "Number failing sites: " << a << " should be: 1" << endl;
			sprintf( temp, "fails\nNumber failing sites: %u should be: 1\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
#if 0
			if( siteList[ 0 ] != 1 )
			{
				cout << "fails" << endl;
				cout << "Failing site: " << siteList[ 0 ] << " should be: 1" << endl;
				sprintf( temp, "fails\nFailing site: %u should be: 1\n", siteList[ 0 ]);
				strcat( buf, temp );
				status = 1;
			}
			else
			{
#endif
				cout << "passes" << endl;
				strcat( buf, "passes\n" );
#if 0
			}
#endif
		}
	}
	else
	{
		if( a != 0 )
		{
			cout << "fails" << endl;
			cout << "Number failing sites: " << a << " should be: 0" << endl;
			sprintf( temp, "fails\nNumber failing sites: %u should be: 0\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
 	}

	//
	// getSiteStatus()
	//
	cout << "Testing cscTester->VFM()->getSiteStatus()" << endl;
	strcat( buf, "Testing cscTester->VFM()->getSiteStatus()\n" );
	if( online == true )
	{
		if( vfm->getSiteStatus( 1 ) != PASS )
		{
			cout << "fails" << endl;
			cout << "is: PASS should be: PASS" << endl;
			sprintf( temp, "is: PASS should be: PASS\n" );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}
	else
	{
		if( vfm->getSiteStatus( 1 ) == FAIL )
		{
			cout << "fails" << endl;
			cout << "is: FAIL should be: PASS" << endl;
			sprintf( temp, "is: FAIL should be: PASS\n" );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}


	//
	// getFailCount()
	//
	cout << "Testing cscTester->VFM()->getFailCount()" << endl;
	strcat( buf, "Testing cscTester->VFM()->getFailCount()\n" );
	a = vfm->getFailCount( 1 );
	if( online == true )
	{
		if(  a != 0 )
		{
			cout << "fails" << endl;
			cout << "is: " << a << " should be: 1" << endl;
			sprintf( temp, "is: %u should be: 1\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}
	else
	{
		if(  a != 0 )
		{
			cout << "fails" << endl;
			cout << "is: " << a << " should be: 0" << endl;
			sprintf( temp, "is: %u should be: 0\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}
	//
	// getFailSignals()
	//
	cout << "Testing cscTester->VFM()->getFailSignals()" << endl;
	strcat( buf, "Testing cscTester->VFM()->getFailSignals()\n" );
	vector<string> signalList;
	vfm->getFailSignals( 1, signalList );
	a = ( unsigned long )signalList.size();
	if( online == true )
	{
		if( a != 0 )
		{
			cout << "fails" << endl;
			cout << "Number failing signals: " << a << " should be: 1" << endl;
			sprintf( temp, "fails\nNumber failing signals: %u should be: 1\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
#if 0
			if( strcmp(( signalList[ 0 ]).data() , "_ALL" ) != 0 )
			{
				cout << "fails" << endl;
				cout << "is: " <<  ( signalList[ 0 ]).data() << " should be: _ALL" << endl;
				sprintf( temp, "fails\nis: %s should be: _ALL\n", ( signalList[ 0 ]).data());
				strcat( buf, temp );
				status = 1;
			}
			else
			{
#endif
				cout << "passes" << endl;
				strcat( buf, "passes\n" );
#if 0
			}
#endif
		}
	}
	else
	{
		if( a != 0 )
		{
			cout << "fails" << endl;
			cout << "Number failing signals: " << a << " should be: 0" << endl;
			sprintf( temp, "fails\nNumber failing signals: %u should be: 0\n", a );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
	}

	//
	// getCycleCount()
	//
	cout << "Testing cscTester->VFM()->getCycleCount()" << endl;
	strcat( buf, "Testing cscTester->VFM()->getCycleCount()\n" );
	a = vfm->getCycleCount( 1 );
	if(  a != 0 )
	{
		cout << "fails" << endl;
		cout << "is: " << a << " should be: 0" << endl;
		sprintf( temp, "is: %u should be: 0\n", a );
		strcat( buf, temp );
		status = 1;
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}
	//
	// getVmemAddress()
	//
	cout << "Testing cscTester->VFM()->getVmemAddress()" << endl;
	strcat( buf, "Testing cscTester->VFM()->getVmemAddress()\n" );
	a = vfm->getVmemAddress( 1 );
	if(  a != 0 )
	{
		cout << "fails" << endl;
		cout << "is: " << a << " should be: 0" << endl;
		sprintf( temp, "is: %u should be: 0\n", a );
		strcat( buf, temp );
		status = 1;
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

 }
#ifndef WIN32
 catch( CSCErrorException )
 {
	 cout << "CSCErrorException caught" << endl;
	 strcat( buf, "CSCErrorException caught\n" );
	 status = 1;
 }
#endif
 catch( ... )
 {
	cout << "unknown exception caught" << endl;
        strcat( buf, "unknown exception caught\n" );
	status = 1;
 }
	
 return( status );
}

