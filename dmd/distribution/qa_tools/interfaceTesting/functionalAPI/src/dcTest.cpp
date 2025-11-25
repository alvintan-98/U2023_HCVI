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

using namespace std;

extern bool isOnline();

int
dcTest( char *buf )
{
 int status = 0; // pass

 try
 {
	char temp[ 1000 ];
	int i = 0;

	bool online = isOnline();
	strcpy( buf, "" );

	//
	// cscTester->createDCLevels()
	//
	char *levelNames[ 3 ] =
	{
		"dc1",
		"dc2",
		"dc3"
	};

	CSCDCLevelsInterface *level = NULL;
	cout << "Testing cscTester->createDCLevels()" << endl;
	strcat( buf, "Testing cscTester->createDCLevels()\n" );
	for( i=0 ; i<3 ; i++ )
	{
		level = cscTester->createDCLevels( levelNames[ i ]);
		cout << levelNames[ i ];
		strcat( buf, levelNames[ i ]);
		if( level == NULL )
		{
			status = 1;
			cout << " fails" << endl;
			strcat( buf, " fails\n" );
			return( status );
		}
		else
		{
			cout << " passes" << endl;
			strcat( buf, " passes\n" );
		}
	}

	//
	// cscTester->getDCLevelsNames()
	//
	vector<string> dcNames;
	cout << "Testing cscTester->getDCLevelsNames()" << endl;
	strcat( buf, "Testing cscTester->getDCLevelsNames()\n" );
	cscTester->getDCLevelsNames( dcNames );
	if( dcNames.size() != 3 )
	{
		cout << "fails size" << endl;
		cout << "is: " << dcNames.size() << " should be: 3" << endl;
		sprintf( temp, "fails size\nis: %d should be: 3\n", dcNames.size());
		strcat( buf, temp );
		status = 1;
	}
			
	for( i=0 ; i<3 && i<dcNames.size() ; i++ )
	{
		if( strcmp(( dcNames[ i ]).data(), levelNames[ i ]) != 0 )
		{
			status = 1;
			cout << "fails name" << endl;
			cout << "is: " << dcNames[ i ].data() << " should be: " << levelNames[ i ] << endl;
			sprintf( temp, "fails name\nis: %s should be %s\n", dcNames[ i ].data(), levelNames[ i ]);
			strcat( buf, temp );
		}
		else
		{
			cout << levelNames[ i ] << " passes" << endl;
			sprintf( temp, "%s passes\n", levelNames[ i ]);
			strcat( buf, temp );
		}
	}

	//
	// cscTester->removeDCLevels()
	//
	vector<string> newNames;
	cout << "Testing cscTester->removeDCLevels()" << endl;
	strcat( buf, "Testing cscTester->removeDCLevels()\n" );
	cscTester->removeDCLevels( levelNames[ 2 ]);
	cscTester->getDCLevelsNames( newNames );
	if( newNames.size() != 2 )
	{
		cout << "fails size" << endl;
		cout << "is: " << newNames.size() << " should be: 2" << endl;
		sprintf( temp, "fails size\nis: %d should be: 2\n", newNames.size());
		strcat( buf, temp );
		status = 1;
	}
		
	for( i=0 ; i<2 && i<newNames.size() ; i++ )
	{
		if( strcmp(( newNames[ i ]).data(), levelNames[ i ]) != 0 )
		{
			status = 1;
			cout << "fails name" << endl;
			cout << "is: " << newNames[ i ].data() << " should be: " << levelNames[ i ] << endl;
			sprintf( temp, "fails name\nis: %s should be %s\n", newNames[ i ].data(), levelNames[ i ]);
			strcat( buf, temp );
		}
		else
		{
			cout << levelNames[ i ] << " passes" << endl;
			sprintf( temp, "%s passes\n", levelNames[ i ]);
			strcat( buf, temp );
		}
	}

	//
	// cscTester->DCLevels()
	//
	CSCDCLevelsInterface *myDC = NULL;
	cout << "Testing cscTester->DCLevels()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()\n" );
	myDC = cscTester->DCLevels( levelNames[ 0 ]);
	if( myDC == NULL )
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
	// cscTester->DCLevels()->addSignal()
	//
	char *signalNames[ 4 ] =
	{
		"A0",
		"A1",
		"A2",
		"A3"
	};
#if 0
	CSCDCLevelsPerSignalInterface *signal = NULL;
	cout << "Testing cscTester->DCLevels()->addSignal()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->addSignal()\n" );
	for( i=0 ; i<4 ; i++ )
	{
		signal = cscTester->DCLevels( levelNames[ 0 ])->addSignal( signalNames[ i ]);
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
			strcat( buf, signalNames[ i ]);
			strcat( buf, " passes\n" );
		}
	}
	//
	// cscTester->DCLevels()->getSignalNames()
	//
	vector<string> sigNames;
	cout << "Testing cscTester->DCLevels()->getSignalNames()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->getSignalNames()\n" );
	cscTester->DCLevels( levelNames[ 0 ])->getSignalNames( sigNames );
	if( sigNames.size() != 4 )
	{
		cout << "fails size" << endl;
		cout << "is: " << sigNames.size() << "should be: 4" << endl;
		sprintf( temp, "fails size\nis: %d should be: 4\n", sigNames.size()); 
		strcat( buf, temp );
		status = 1;
	}
	
	
	for( i=0 ; i<4 && i<sigNames.size() ; i++ )
	{
		if( strcmp(( sigNames[ i ]).data(), signalNames[ i ]) != 0 )
		{
			cout << signalNames[ i ] << " fails" << endl;
			cout << "is: " << ( sigNames[ i ]).data() << " should be: " << signalNames[ i ] << endl;
			sprintf( temp, "%s fails\nis: %s should be: %s\n", signalNames[ i ], ( sigNames[ i ]).data(), signalNames[ i ]);
			strcat( buf, temp );
			status = 1;
		}
		else
		{
			cout << signalNames[ i ] << " passes" << endl;
			sprintf( temp, "%s passes\n", signalNames[ i ]);
			strcat( buf, temp );
		}
	}
	//
	// cscTester->DCLevels()->releaseSignal()
	//
	vector<string> newSigNames;
	cout << "Testing cscTester->DCLevels()->releaseSignal()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->releaseSignal()\n" );
	cscTester->DCLevels( levelNames[ 0 ])->releaseSignal( signalNames[ 3 ]);
	cscTester->DCLevels( levelNames[ 0 ])->getSignalNames( newSigNames );
	if( newSigNames.size() != 3 )
	{
		cout << "fails size" << endl;
		cout << "is: " << newSigNames.size() << " should be: 3" << endl;
		sprintf( temp, "fails size\nis: %d should be: 3\n", newSigNames.size() );
		strcat( buf, temp );
		status = 1;
	}
	for( i=0 ; i<3 && i< newSigNames.size(); i++ )
	{
		if( strcmp(( newSigNames[ i ]).data(), signalNames[ i ]) != 0 )
		{
			status = 1;
			cout << "fails name " << signalNames[ i ] << endl;
			cout << "is: " << ( newSigNames[ i ]).data() << " should be: " << signalNames[ i ] << endl;
			sprintf( temp, "fails name %s\nis: %s should be: %s\n", signalNames[ i ], ( newSigNames[ i ]).data(), signalNames[ i ]);
			strcat( buf, temp );
		
		}
		else
		{
			cout << signalNames[ i ] << " passes" << endl;
			sprintf( temp, "%s passes\n", signalNames[ i ]);
			strcat( buf, temp );
		}
	}
#endif
	//
	// cscTester->DCLevels()->setDelay()/getDelay()
	//
	double set = 100e-6;
	double get = 0;
#if 0		// removed due to API change
	cout << "Testing cscTester->DCLevels()->setDelay()/getDelay()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->setDelay()/getDelay()\n" );
	cscTester->DCLevels( levelNames[ 0 ])->setDelay( set );
	get = cscTester->DCLevels( levelNames[ 0 ])->getDelay();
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
#endif
	//
	// cscTester->DCLevels()->Signal()
	//
	CSCDCLevelsPerSignalInterface *mySig = NULL;
	cout << "Testing cscTester->DCLevels()->Signal()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()\n" );
	mySig = cscTester->DCLevels( levelNames[ 0 ])->Signal( signalNames[ 0 ]);
	if( mySig == NULL )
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
	// cscTester->DCLevels()->Signal()->setVIH()/getVIH()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVIH()/getVIH()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVIH()/getVIH()\n" );
	mySig->setVIH( set, VOLTAGE_RANGE );
	get = mySig->getVIH();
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
	// cscTester->DCLevels()->Signal()->setVIHH()/getVIHH()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVIHH()/getVIHH()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVIHH()/getVIHH()\n" );
	mySig->setVIHH( set, VOLTAGE_RANGE );
	get = mySig->getVIHH();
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
	// cscTester->DCLevels()->Signal()->setVIL()/getVIL()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVIL()/getVIL()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVIL()/getVIL()\n" );
	mySig->setVIL( set, VOLTAGE_RANGE );
	get = mySig->getVIL();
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
	// cscTester->DCLevels()->Signal()->setVOH()/setVOH()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVOH()/getVOH()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVOH()/setVOH()\n" );
	mySig->setVOH( set, VOLTAGE_RANGE );
	get = mySig->getVOH();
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
	// cscTester->DCLevels()->Signal()->setVOL()/getVOL()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVOL()/getVOL()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVOL()/getVOL()\n" );
	mySig->setVOL( set, VOLTAGE_RANGE );
	get = mySig->getVOL();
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
	// cscTester->DCLevels()->Signal()->setVClampHi()/getVClampHi()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVClampHi()/getVClampHi()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVClampHi()/getVClampHi()\n" );
	mySig->setVClampHi( set, VOLTAGE_RANGE );
	get = mySig->getVClampHi();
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
	// cscTester->DCLevels()->Signal()->setVClampLo()/getVClampLo()
	//
	set = 1;
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->setVClampLo()/getVClampLo()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setVClampLo()/getVClampLo()\n" );
	mySig->setVClampLo( set, VOLTAGE_RANGE );
	get = mySig->getVClampLo();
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
	// cscTester->DCLevels()->Signal()->getDriveVRange()
	//
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->getDriveVRange()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getDriveVRange()\n" );
	get = mySig->getDriveVRange();
	if( online == true && ( get < .99 * VOLTAGE_RANGE || get > 1.01 * VOLTAGE_RANGE ))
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
	// cscTester->DCLevels()->Signal()->getCompareVRange()
	//
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->getCompareVRange()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getCompareVRange()\n" );
	get = mySig->getCompareVRange();
	if( online == true && ( get < .99 * VOLTAGE_RANGE || get > 1.01 * VOLTAGE_RANGE ))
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
	// cscTester->DCLevels()->Signal()->getForceClampVRange()
	//
	get = 0;
	cout << "Testing cscTester->DCLevels()->Signal()->getForceClampVRange()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getForceClampVRange()\n" );
	get = mySig->getCompareVRange();
	if( online == true && ( get < .99 * VOLTAGE_RANGE || get > 1.01 * VOLTAGE_RANGE ))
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
	// cscTester->DCLevels()->Signal()->setForceHi()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->setForceHi()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setForceHi()\n" );
	mySig->setForceHi();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DCLevels()->Signal()->getForce()
	//
	CSCVForceMode forceMode = FORCE_LO;
	cout << "Testing cscTester->DCLevels()->Signal()->getForce()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getForce()\n" );
	forceMode = mySig->getForce();
	if( forceMode != FORCE_HI )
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
	// cscTester->DCLevels()->Signal()->setForceLo()
	//
	forceMode = FORCE_HI;
	cout << "Testing cscTester->DCLevels()->Signal()->setForceLo()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setForceLo()\n" );
	mySig->setForceLo();
	forceMode = mySig->getForce();
	if( forceMode != FORCE_LO )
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
	// cscTester->DCLevels()->Signal()->setForcePattern()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->setForcePattern()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setForcePattern()\n" );
	mySig->setForcePattern();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );
	
	//
	// cscTester->DCLevels()->Signal()->enableDriver()
	//
	CSCDriverStatus drvStatus = DRIVER_DISABLE;
	cout << "Testing cscTester->DCLevels()->Signal()->enableDriver()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->enableDriver()\n" );
	mySig->enableDriver();
	drvStatus = mySig->getDriverStatus();
	if( drvStatus != DRIVER_ENABLE )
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
	// cscTester->DCLevels()->Signal()->forceOverrideDriver()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->forceOverrideDriver()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->forceOverrideDriver()\n" );
	mySig->forceOverrideDriver();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DCLevels()->Signal()->disableDriver()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->disableDriver()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->disableDriver()\n" );
	mySig->disableDriver();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );
	
	//
	// cscTester->DCLevels()->Signal()->getDriverStatus()
	//
	drvStatus = DRIVER_ENABLE;
	cout << "Testing cscTester->DCLevels()->Signal()->getDriverStatus()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getDriverStatus()\n" );
	drvStatus = mySig->getDriverStatus();
	if( drvStatus != DRIVER_DISABLE )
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
	// cscTester->DCLevels()->Signal()->enableComparator()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->enableComparator()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->enableComparator()\n" );
	mySig->enableComparator();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DCLevels()->Signal()->getComparatorStatus()
	//
	CSCCmpStatus compStatus = CMP_DISABLE;
	cout << "Testing cscTester->DCLevels()->Signal()->getComparatorStatus()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getComparatorStatus()\n" );
	compStatus = mySig->getComparatorStatus();
	if( compStatus != CMP_ENABLE )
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
	// cscTester->DCLevels()->Signal()->disableComparator()
	//
	compStatus = CMP_ENABLE;
	cout << "Testing cscTester->DCLevels()->Signal()->disableComparator()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->disableComparator()\n" );
	mySig->disableComparator();
	compStatus = mySig->getComparatorStatus();
	if( compStatus != CMP_DISABLE )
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
	// cscTester->DCLevels()->Signal()->enableVClamp()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->enableVClamp()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->enableVClamp()\n" );
	mySig->enableVClamp();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DCLevels()->Signal()->getVClampStatus()
	//
	CSCVClampStatus clampStatus = VCLAMP_DISABLE;
	cout << "Testing cscTester->DCLevels()->Signal()->getVClampStatus()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getVClampStatus()\n" );
	clampStatus = mySig->getVClampStatus();
	if( clampStatus != VCLAMP_ENABLE )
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
	// cscTester->DCLevels()->Signal()->disableVClamp()
	//
	clampStatus = VCLAMP_ENABLE;
	cout << "Testing cscTester->DCLevels()->Signal()->disableVClamp()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->disableVClamp()\n" );
	mySig->disableVClamp();
	clampStatus = mySig->getVClampStatus();
	if( clampStatus != VCLAMP_DISABLE )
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
	// cscTester->DCLevels()->Signal()->setDriveModeVIHH()
	//
	cout << "Testing cscTester->DCLevels()->Signal()->setDriveModeVIHH()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setDriveModeVIHH()\n" );
	mySig->setDriveModeVIHH();
	cout << "passes" << endl;
	strcat( buf, "passes\n" );

	//
	// cscTester->DCLevels()->Signal()->getDriveMode()
	//
	CSCDriveMode dmStatus = DRIVE_HIZ;
	cout << "Testing cscTester->DCLevels()->Signal()->getDriveMode()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->getDriveMode()\n" );
	dmStatus = mySig->getDriveMode();
	if( dmStatus != DRIVE_VIHH )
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
	// cscTester->DCLevels()->Signal()->setDriveModeHiZ()
	//
	dmStatus = DRIVE_VIHH;
	cout << "Testing cscTester->DCLevels()->Signal()->setDriveModeHiZ()" << endl;
	strcat( buf, "Testing cscTester->DCLevels()->Signal()->setDriveModeHiZ()\n" );
	mySig->setDriveModeHiZ();
	dmStatus = mySig->getDriveMode();
	if( dmStatus != DRIVE_HIZ )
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

