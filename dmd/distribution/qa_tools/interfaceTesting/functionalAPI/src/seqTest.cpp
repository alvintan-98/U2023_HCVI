//***********************************
//
// Sequencer test
//
// At this simplistic level of test we can only check defaults
// and make sure that a seg fault doesn't occur for some of these
//
// strategy:
//	1) check default on start address, do set/getStartAddress()
//	2) get defaults on getCurrentAddress/getCurrentFailMemoryAddress/
//		getRunStatus/getFailStatus()
//	3) check default then set/getTimeOut()
//	4) start() followed by getRunStatus() and getFailStatus()
//	5) setContinuousTimeout()
//
//*****************************************
#include <iostream>
#include <vector>
#include <string.h>

#ifdef WIN32
#include "csc_stubs.h"
extern fakeTester *cscTester;
#else
#include <unistd.h>
#include "CscDmd.h"
#endif

using namespace std;

extern bool isOnline();

int
seqTest( char *buf )
{
 int status = 0; // pass
 CSCSequencerInterface *seq = NULL;

 try
	{
		char temp[ 1000 ];
		unsigned long a = 0;
		double x = 0;

		bool online = isOnline();
		strcpy( buf, "" );

		//
		// cscTester->Seq()
		//
		cout << "Testing cscTester->Seq()" << endl;
		strcat( buf, "Testing cscTester->Seq()\n" );
		seq = cscTester->Seq();
		if( seq == NULL )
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
		// check default on start address, do set/getStartAddress()
		//
		cout << "Testing cscTester->Seq()->getStartAddress() default" << endl;
		strcat( buf, "Testing cscTester->Seq()->getStartAddress() default\n" );
		a = seq->getStartAddress();
		if( a != 0 )
		{
			cout << "fails" << endl;
			strcat( buf, "fails\n" );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}

		cout << "Testing cscTester->Seq()->set/getStartAddress()" << endl;
		strcat( buf, "Testing cscTester->Seq()->set/getStartAddress()\n" );
		seq->setStartAddress( 1 );
		a = seq->getStartAddress();
		if( a != 1 )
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
		seq->setStartAddress( 0 );

		//
		// getCurrentAddress()
		//
		cout << "Testing cscTester->Seq()->getCurrentAddress()" << endl;
		strcat( buf, "Testing cscTester->Seq()->getCurrentAddress()\n" );
		if( seq->getCurrentAddress() != 0 )
		{
			cout << "fails" << endl;
			strcat( buf, "fails\n" );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}

		//
		// setTimeOut()/getTimeOut()/setContinuousTimeOut()
		//
		cout << "Testing cscTester->Seq()->set/get/setContinuousTimeOut()" << endl;
		strcat( buf, "Testing cscTester->Seq()->set/get/setContinuousTimeOut()\n" );
		seq->setTimeOut( 10 );
		x = seq->getTimeOut();
		//seq->setContinuousTimeOut( 1000 );
		if( x != 10 )
		{
			cout << "fails" << endl;
			cout << "is: " << x << " should be: 10" << endl;
			sprintf( temp, "fails\nis: %f should be: 10\n", x );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}

		//
		// getCurrentCycleCount()
		//
		cout << "Testing cscTester->Seq()->getCurrentCycleCount()" << endl;
		strcat( buf, "Testing cscTester->Seq()->getCurrentCycleCount()\n" );
		a = seq->getCurrentCycleCount();
		if( a != 0 )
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

		//
		// start()/getRunStatus()
		// set time out to one second, just in case something is wrong on hardware
		// and use sleep() to get past it
		//
		cout << "Testing cscTester->Seq()->start()/getRunStatus()" << endl;
		strcat( buf, "Testing cscTester->Seq()->start()/getRunStatus()\n" );
		seq->setTimeOut( 1 );
		seq->start();
		sleep( 1 );
		if( seq->getRunStatus() == BUSY )
		{
			cout << "fails" << endl;
			cout << "is: BUSY should be: READY" << endl;
			sprintf( temp, "fails\nis: BUSY should be: READY\n" );
			strcat( buf, temp );
			status = 1;
			//
			// try again for timeout, if still BUSY
			// something is wrong, abort rest of test
			//
#ifndef WIN32
			sleep( 2 );
#endif
			if( seq->getRunStatus() == BUSY )
			{
				cout << "Failed to timeout, aborting sequencer test" << endl;
				sprintf( temp, "Failed to timeout, aborting sequencer test" );
				strcat( buf, temp );
				return( 1 );
			}
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
		
		//
		// start( long address )/getRunStatus()
		//
		cout << "Testing cscTester->Seq()->start( long address )/getRunStatus()" << endl;
		strcat( buf, "Testing cscTester->Seq()->start( long address )/getRunStatus()\n" );
		seq->setTimeOut( 1 );
		seq->start( 0 );
		sleep( 1 );
		if( seq->getRunStatus() == BUSY )
		{
			cout << "fails" << endl;
			cout << "is: BUSY should be: READY" << endl;
			sprintf( temp, "fails\nis: BUSY should be: READY\n" );
			strcat( buf, temp );
			status = 1;
			//
			// try again for timeout, if still BUSY
			// something is wrong, abort rest of test
			//
#ifndef WIN32
			sleep( 2 );
#endif
			if( seq->getRunStatus() == BUSY )
			{
				cout << "Failed to timeout, aborting sequencer test" << endl;
				sprintf( temp, "Failed to timeout, aborting sequencer test" );
				strcat( buf, temp );
				delete( seq );
				return( 1 );
			}
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
		//
		// getFailStatus()
		//
		cout << "Testing cscTester->Seq()->getFailStatus()" << endl;
		strcat( buf, "Testing cscTester->Seq()->getFailStatus()\n" );
		if( seq->getFailStatus() == FAIL )
		{
			cout << "fails" << endl;
			cout << "is: FAIL should be: PASS" << endl;
			sprintf( temp, "fails\nis: FAIL should be: PASS\n" );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}

		//
		// getCurrentMemoryFailAddress()
		//
#if 0
		cout << "Testing cscTester->Seq()->getCurrentMemoryFailAddress()" << endl;
		strcat( buf, "Testing cscTester->Seq()->getCurrentMemoryFailAddress()\n" );
		if( seq->getCurrentMemoryFailAddress() == 0 )
		{
			cout << "fails" << endl;
			sprintf( temp, "fails\n" );
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << "passes" << endl;
			strcat( buf, "passes\n" );
		}
#endif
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
