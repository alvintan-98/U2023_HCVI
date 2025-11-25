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
dpsTest( char *buf )
{
 int status = 0; //pass

 try
 {
	int i = 0;
	char temp[ 1000 ];
	bool online = isOnline();
	strcpy( buf, "" );

	//
	// cscTester->DPS()
	//
	CSCDPSInterface *dps = NULL;
	cout << "Testing cscTester->DPS()" << endl;
	strcat( buf, "Testing cscTester->DPS()\n" );
	dps = cscTester->DPS();
	if( dps == NULL )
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
	// cscTester->DPS()->Signal()
	//
	CSCDPSPerSignalInterface *signal = NULL;
	cout << "Testing cscTester->DPS()->Signal()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()\n" );
	signal = cscTester->DPS()->Signal( "vdd" );
	if( signal == NULL )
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
	// cscTester->DPS()->Signal()->connect()
	//
	cout << "Testing cscTester->DPS()->Signal()->connect()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->connect()\n" );
	signal->connect();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DPS()->Signal()->getConnectStatus()
	//
	CSCConnectStatus conStatus = DISCONNECT;
	cout << "Testing cscTester->DPS()->Signal()->getConnectStatus()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getConnectStatus()\n" );
	conStatus = signal->getConnectStatus();
	if( online == true && conStatus != CONNECT || online == false && conStatus == CONNECT )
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
	// cscTester->DPS()->Signal()->disconnect()
	//
	conStatus = CONNECT;
	cout << "Testing cscTester->DPS()->Signal()->disconnect()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->disconnect()\n" );
	signal->disconnect();
	conStatus = signal->getConnectStatus();
	if( conStatus != DISCONNECT )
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
	// cscTester->DPS()->Signal()->setILimitHi()/getILimitHi()
	//
	double set = .1;
	double get = 0;
	cout << "Testing cscTester->DPS()->Signal()->setILimitHi()/getILimitHi()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setILimitHi()/getILimitHi()\n" );
	signal->setILimitHi( set );
	get = signal->getILimitHi();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << set << " get = " << get << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", set, get );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->setILimitLo()/getILimitLo()
	//
	set = .1;
	get = 0;
	cout << "Testing cscTester->DPS()->Signal()->setILimitLo()/getILimitLo()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setILimitLo()/getILimitLo()\n" );
	signal->setILimitLo( set );
	get = signal->getILimitLo();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << set << " get = " << get << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", set, get );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->setVForce()
	//
	set = 1;
	get = 0;
	double setR = 6;
	double getR = 0;
	cout << "Testing cscTester->DPS()->Signal()->setVForce()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setVForce()\n" );
	signal->setVForce( set, setR );
	cout << "passes" << endl;
	strcat( buf, "passes\n" );
	
	//
	// cscTester->DPS()->Signal()->getVForce()
	//
	cout << "Testing cscTester->DPS()->Signal()->getVForce()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getVForce()\n" );
	get = signal->getVForce();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << set << " get = " << get << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", set, get );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->getVRange()
	//
	cout << "Testing cscTester->DPS()->Signal()->getVRange()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getVRange()\n" );
	getR = signal->getVRange();
	if( online == true && ( getR < .99 * setR || getR > 1.01 * setR ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << setR << " get = " << getR << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", setR, getR );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->setIClamp()
	//
	set = .1;
	get = 0;
	setR = 2;
	getR = 0;
	cout << "Testing cscTester->DPS()->Signal()->setIClamp()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setIClamp()\n" );
	signal->setIClamp( set, setR );
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DPS()->Signal()->getIClamp()
	//
	cout << "Testing cscTester->DPS()->Signal()->getIClamp()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getIClamp()\n" );
	get = signal->getIClamp();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << set << " get = " << get << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", set, get );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->getIClampRange()
	//
	cout << "Testing cscTester->DPS()->Signal()->getIClampRange()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getIClampRange()\n" );
	getR = signal->getIClampRange();
	if( online == true && ( getR < .99 * setR || getR > 1.01 * setR ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << setR << " get = " << getR << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", setR, getR );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->setIRange()/getIRange()
	//
	set = 2;
	get = 0;
	cout << "Testing cscTester->DPS()->Signal()->setIRange()/getIRange()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setIRange()/getIRange()\n" );
	signal->setIRange( set );
	get = signal->getIRange();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << set << " get = " << get << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", set, get );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->setMeasFilter()/getMeasFilter()
	//
	set = 270e-6;
	get = 0;
	cout << "Testing cscTester->DPS()->Signal()->setMeasFilter()/getMeasFilter" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setMeasFilter()/getMeasFilter\n" );
	signal->setMeasFilter( set );
	get = signal->getMeasFilter();
	if( online == true && ( get < .99 * set || get > 1.01 * set ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "set = " << set << " get = " << get << endl;
		sprintf( temp, "fails\nset = %d get = %d\n", set, get );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->setMeasParam()/getMeasParam()
	//
	const unsigned long index	= 1;
	const double setDelay		= 1e-3;
	const double setInt		= 50e-6;
	const unsigned long setNum	= 10;
	double getDelay			= 0;
	double getInt			= 0;
	unsigned long getNum		= 0;
	cout << "Testing cscTester->DPS()->Signal()->setMeasParam()/getMeasParam" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->setMeasParam()/getMeasParam\n" );
	signal->setMeasParam( index, setDelay, setInt, setNum );
	signal->getMeasParam( index, getDelay, getInt, getNum );
	if( online == true && ( getDelay < .99 * setDelay || getDelay > 1.01 * setDelay ||
							getInt < .99 * setInt || getInt > 1.01 * setInt ||
							setNum != getNum ))
	{
		status = 1;
		cout << "fails" << endl;
		cout << "setDelay = " << setDelay << " getDelay = " << getDelay << endl;
		cout << "setInt = " << setInt << " getInt = " << getInt << endl;
		sprintf( temp, "fails\nsetDelay = %d getDelay = %d\n", setDelay, getDelay );
		strcat( buf, temp );
		sprintf( temp, "setInt = %d getInt = %d\n", setInt, getInt );
		strcat( buf, temp );
	}
	else
	{
		cout << "passes" << endl;
		strcat( buf, "passes\n" );
	}

	//
	// cscTester->DPS()->Signal()->measure()
	//
	double data1 = 0;
	double data2 = 0;
	cout << "Testing cscTester->DPS()->Signal()->measure()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->measure()\n" );
	data1 = signal->measure( 1 );
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DPS()->Signal()->getMeasData()
	//
	cout << "Testing cscTester->DPS()->Signal()->getMeasData()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getMeasData()\n" );
	data1 = signal->getMeasData();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );
	if( online == true && ( data1 < .99 * data2 || data1 > 1.01 * data2 ))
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
	// cscTester->DPS()->Signal()->startMeas()
	//
	cout << "Testing cscTester->DPS()->Signal()->startMeas()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->startMeas()\n" );
	signal->startMeas( 1 );
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DPS()->Signal()->getMeasDataBySite()
	//
	cout << "Testing cscTester->DPS()->Signal()->getMeasDataBySite()" << endl;
	strcat( buf, "Testing cscTester->DPS()->Signal()->getMeasDataBySite()\n" );
	get = signal->getMeasDataBySite( 0 );
	cout << "passes" << endl;
	strcat( buf, "passes\n" );
 }
 catch( CSCErrorException )
 {
	cout << "CSCErrorException caught" << endl;
	strcat( buf, "CSCErrorException caught\n" );
	status = 1;
 }
 
 return( status );
}


