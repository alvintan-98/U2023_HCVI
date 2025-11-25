#include <iostream>
#include <vector>
#include <string.h>

#ifdef WIN32
#include "csc_stubs.h"
extern fakeTester *cscTester;
#else
#include "CscDmd.h"
#endif

#define VOLTAGE_RANGE 8
#define CURRENT_RANGE 8e-3

using namespace std;

extern bool isOnline();

int
ppmuTest( char *buf )
{
 int status = 0; //pass

 try
 {
	int i = 0;
	char temp [ 1000 ];
	bool online = isOnline();
	strcpy( buf, "" );

	//
	// cscTester->PinPMU()
	//
	CSCPinPMUInterface *ppmu = NULL;
	cout << "Testing cscTester->PinPMU()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()\n" );
	ppmu = cscTester->PinPMU();
	if( ppmu == NULL )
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
	// cscTester->PinPMU()->setDelay()/getDelay()
	//
	double set = 100e-6;
	double get = 0;
#if 0 		// API removed
	cout << "Testing cscTester->PinPMU()->setDelay()/getDelay()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->setDelay()/getDelay()\n" );
	cscTester->PinPMU()->setDelay( set );
	get = cscTester->PinPMU()->getDelay();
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
#endif
	//
	// cscTester->PinPMU()->Signal()
	//
	CSCPinPMUPerSignalInterface *signal = NULL;
	cout << "Testing cscTester->PinPMU()->Signal()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()\n" );
	signal = cscTester->PinPMU()->Signal( "INS" );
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
	// cscTester->PinPMU()->Signal()->setVForce()/getVForce()
	//
	set = 1;
	get = 0;
	double setR = VOLTAGE_RANGE;
	double getR = 0;
	cout << "Testing cscTester->PinPMU()->Signal()->setVForce()/getVForce()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setVForce()/getVForce()\n" );
	signal->setVForce( set, setR );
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
	// cscTester->PinPMU()->Signal()->setIForce()/getIForce()
	//
	set = 100e-6;
	get = 0;
	setR = CURRENT_RANGE;
	getR = 0;
	cout << "Testing cscTester->PinPMU()->Signal()->setIForce()/getIForce()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setIForce()/getIForce()\n" );
	signal->setIForce( set, setR );
	get = signal->getIForce();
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
	// cscTester->PinPMU()->Signal()->setForceMode()/getForceMode()
	//
	CSCForceMode fMode = IFVM;
	cout << "Testing cscTester->PinPMU()->Signal()->setForceMode()/getForceMode()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setForceMode()/getForceMode()\n" );
	signal->setForceMode( VFIM );
	fMode = signal->getForceMode();
	if( fMode != VFIM )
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
	// cscTester->PinPMU()->Signal()->setVLimitHi()/getVLimitHi()
	// cscTester->PinPMU()->Signal()->getLimitVRange()
	//
	set = 2;
	get = 0;
	setR = VOLTAGE_RANGE;
	getR = 0;
	cout << "Testing cscTester->PinPMU()->Signal()->setVLimitHi()/getVLimitHi()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setVLimitHi()/getVLimitHi()\n" );
	signal->setVLimitHi( set, setR );
	get = signal->getVLimitHi();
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
	cout << "Testing cscTester->PinPMU()->Signal()->getLimitVRange()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->getLimitVRange()\n" );
	getR = signal->getLimitVRange();
	if( online == true && ( getR < .99 * setR || getR > 1.01 * setR ))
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
	// cscTester->PinPMU()->Signal()->setVLimitLo()/getVLimitLo()
	//
	set = 1;
	get = 0;
	setR = VOLTAGE_RANGE;
	getR = 0;
	cout << "Testing cscTester->PinPMU()->Signal()->setVLimitLo()/getVLimitLo()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setVLimitLo()/getVLimitLo()\n" );
	signal->setVLimitLo( set, setR );
	get = signal->getVLimitLo();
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
	// cscTester->PinPMU()->Signal()->setILimitHi()/getILimitHi()
	// cscTester->PinPMU()->Signal()->getIRange()
	//
	set = 100e-6;
	get = 0;
	setR = CURRENT_RANGE;
	getR = 0;
	cout << "Testing cscTester->PinPMU()->Signal()->setILimitHi()/getILimitHi()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setILimitHi()/getILimitHi()\n" );
	signal->setILimitHi( set, setR );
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
	cout << "Testing cscTester->PinPMU()->Signal()->getIRange()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->getIRange()\n" );
	getR = signal->getIRange();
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
	// cscTester->PinPMU()->Signal()->setILimitLo()/getILimitLo()
	//
	set = 100e-6;
	get = 0;
	setR = CURRENT_RANGE;
	getR = 0;
	cout << "Testing cscTester->PinPMU()->Signal()->setILimitLo()/getILimitLo()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->setILimitLo()/getILimitLo()\n" );
	signal->setILimitLo( set, setR );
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
	// cscTester->PinPMU()->Signal()->connect()
	// cscTester->PinPMU()->Signal()->disconnect()
	// cscTester->PinPMU()->Signal()->getConnectStatus()
	//
	CSCConnectStatus conStatus = DISCONNECT;
	cout << "Testing cscTester->PinPMU()->Signal()->connect()/getConnectStatus()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->connect()/getConnectStatus()\n" );
	signal->connect();
	conStatus = signal->getConnectStatus();
	if( conStatus != CONNECT )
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
	cout << "Testing cscTester->PinPMU()->Signal()->disconnect()/getConnectStatus()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->disconnect()/getConnectStatus()\n" );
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
	// cscTester->PinPMU()->Signal()->turnOn()
	// cscTester->PinPMU()->Signal()->turnOff()
	// cscTester->PinPMU()->Signal()->getPinPMUStatus()
	//
	CSCPinPMUStatus turnStatus = PINPMU_OFF;
	cout << "Testing cscTester->PinPMU()->Signal()->turnOn()/getPinPMUStatus()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->turnOn()/getPinPMUStatus()\n" );
	signal->turnOn();
	turnStatus = signal->getPinPMUStatus();
	if( turnStatus != PINPMU_ON )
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
	cout << "Testing cscTester->PinPMU()->Signal()->turnOff()/getPinPMUStatus()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->turnOff()/getPinPMUStatus()\n" );
	signal->turnOff();
	turnStatus = signal->getPinPMUStatus();
	if( turnStatus != PINPMU_OFF )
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
	// cscTester->PinPMU()->Signal()->getFailStatus()
	// cscTester->PinPMU()->Signal()->getFailSites()
	// cscTester->PinPMU()->Signal()->getFailSignals()
	//
	CSCControlFlags flagStatus = FAIL;
	cout << "Testing cscTester->PinPMU()->Signal()->getFailStatus()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->getFailStatus()\n" );
	signal->getFailStatus();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );
	
	vector<unsigned long> siteList;
	cout << "Testing cscTester->PinPMU()->Signal()->getFailSites()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->getFailSites()\n" );
	signal->getFailSites( siteList );
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	vector<string> nameList;
	cout << "Testing cscTester->PinPMU()->Signal()->getFailSignals()" << endl;
	strcat( buf, "Testing cscTester->PinPMU()->Signal()->getFailSignals()\n" );
	signal->getFailSignals( nameList );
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


