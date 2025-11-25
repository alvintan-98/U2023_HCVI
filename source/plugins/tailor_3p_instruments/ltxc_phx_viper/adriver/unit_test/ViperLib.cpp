/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "Unison.h"
#include "UnisonDriver.h"
#include "../include/Viper.h"
#include "../include/ViperDiag.h"
#include "unit_test/LtxUtso.h"
//#include "testerbus/manager/TesterBusIf.h"
//#include "testerbus/manager/ThreadInfo.h"
//#include "testerbus/manager/InstrumentTable.h"
//#include "instrument_generic/generic/Instrument.h"

//	#define		CHECK_LOCKS

using namespace LTXC;

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
#if 1
TEST(Defaults)
{
    std::cout << "\n Testing Defaults..." << std::endl;

	UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
	dvrMgr->ProcessEvent( UTL_DRIVER_EVENT_PROGRAM_START );

	PinM	myPin("P001");
	CHECK( myPin.Valid() );

	std::cout << "    DDS Post Delay : " << VIPERDIAG.GetDDSDelay( myPin ) << std::endl;

#if 1
	std::cout << "    Src I Pins : " << VIPERDIAG.GetSrcDspPinI() << std::endl;
	std::cout << "    Src Q Pins : " << VIPERDIAG.GetSrcDspPinQ() << std::endl;
	std::cout << "    Msr I Pins : " << VIPERDIAG.GetMsrDspPinI() << std::endl;
	std::cout << "    Msr Q Pins : " << VIPERDIAG.GetMsrDspPinQ() << std::endl;
#endif

	FloatM	freq;
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 );
	std::cout << "    Ref Clock 1 : " << VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 ) << std::endl;
    CHECK_CLOSE(    0.0e6, freq, 10.0);
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 );
	std::cout << "    Ref Clock 2 : " << VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 ) << std::endl;
    CHECK_CLOSE(    0.0e6, freq, 10.0);

/*
//This is failing because getcalfactors and initalize has been disabled in ViperTailor.cpp
    freq = VIPER.GetCarrierFrequency( myPin );
	std::cout << "    Carrier Freq : " << VIPER.GetCarrierFrequency( myPin ) << std::endl;
    CHECK_CLOSE( 100.0e6 * 224.0 * 2, freq, 10.0);
    freq = VIPER.GetLoFrequency( myPin );
	std::cout << "    LO      Freq : " << VIPER.GetLoFrequency( myPin ) << std::endl;
    CHECK_CLOSE( 100.0e6 * 196.0 * 2, freq, 10.0);
*/



	CHECK_CLOSE( 20.0, VIPER.GetLevel( myPin ), 1.0e-3);
	CHECK_CLOSE( 20.0, VIPER.GetRange( myPin ), 1.0e-3);

	CHECK_CLOSE( 1.25,		VIPERDIAG.GetSWGRange		( myPin ), 1.0e-3);
	CHECK_CLOSE( 1.0,		VIPERDIAG.GetSWGAnalogGain	( myPin ), 1.0e-3);
	CHECK_CLOSE( 0.8,		VIPERDIAG.GetSWGDigitalGain	( myPin ), 1.0e-3);
	CHECK_CLOSE( 0.077,     VIPERDIAG.GetDIGRange		( myPin ), 1.0e-3);
}
#endif

#if 1 
TEST(Connections)
{
    std::cout << "\n Testing Connections ..." << std::endl;

	const PinM	myPin("P001");
	CHECK( myPin.Valid() );

	VIPER_ConnectModeM1D	txConn;
	VIPER_ConnectModeM1D	rxConn;

	VIPER.Connect( myPin, VIPER_AWG_TO_TX, VIPER_I_Q );
	VIPER.Connect( myPin, VIPER_DIG_TO_RX, VIPER_I_Q );
	VIPERDIAG.ShowWaveguideConnections( myPin );
	std::cout << std::endl; 
	VIPERDIAG.DumpVTHATRegisters( myPin, true );
	VIPERDIAG.DumpVTHATRegisters( myPin, false );
	VIPER.GetConnectMode( myPin, txConn, rxConn );
	std::cout << "\t  TX side connections : " << txConn << std::endl; 
	std::cout << "\t  RX side connections : " << rxConn << std::endl; 

	VIPER.Connect( myPin, VIPER_EXT_TO_TX, VIPER_I_Q );
	VIPER.Connect( myPin, VIPER_EXT_TO_RX, VIPER_I_Q );
	VIPERDIAG.ShowWaveguideConnections( myPin );
	std::cout << std::endl; 
	VIPERDIAG.DumpVTHATRegisters( myPin, true );
	VIPERDIAG.DumpVTHATRegisters( myPin, false );
	VIPER.GetConnectMode( myPin, txConn, rxConn );
	std::cout << "\t  TX side connections : " << txConn << std::endl; 
	std::cout << "\t  RX side connections : " << rxConn << std::endl; 

	VIPER.Connect( myPin, VIPER_AWG_TO_DUT, VIPER_I_Q );
	VIPER.Connect( myPin, VIPER_DIG_TO_DUT, VIPER_I_Q );
	VIPERDIAG.ShowWaveguideConnections( myPin );
	std::cout << std::endl; 
	VIPERDIAG.DumpVTHATRegisters( myPin, true );
	VIPERDIAG.DumpVTHATRegisters( myPin, false );
	VIPER.GetConnectMode( myPin, txConn, rxConn );
	std::cout << "\t  TX side connections : " << txConn << std::endl; 
	std::cout << "\t  RX side connections : " << rxConn << std::endl; 

	VIPER.Connect( myPin, VIPER_AWG_TO_TX, VIPER_I_Q );
	VIPER.Connect( myPin, VIPER_DIG_TO_RX, VIPER_I_Q );
	VIPERDIAG.ShowWaveguideConnections( myPin );
	std::cout << std::endl; 
	VIPERDIAG.DumpVTHATRegisters( myPin, true );
	VIPERDIAG.DumpVTHATRegisters( myPin, false );
	VIPER.GetConnectMode( myPin, txConn, rxConn );
	std::cout << "\t  TX side connections : " << txConn << std::endl; 
	std::cout << "\t  RX side connections : " << rxConn << std::endl; 

	VIPER.Disconnect( myPin );
	VIPERDIAG.ShowWaveguideConnections( myPin );
	std::cout << std::endl; 
	VIPERDIAG.DumpVTHATRegisters( myPin, true );
	VIPERDIAG.DumpVTHATRegisters( myPin, false );
	VIPER.GetConnectMode( myPin, txConn, rxConn );
	std::cout << "\t  TX side connections : " << txConn << std::endl; 
	std::cout << "\t  RX side connections : " << rxConn << std::endl; 

}
#endif

#if 1 
TEST(Freq)
{
	std::cout << "\n Testing Set and Get Freq..." << std::endl;

	const PinM	myPin("P001");
	CHECK( myPin.Valid() );

	double testData[] = { 
		60.0e5, 		100.0e6, 		127.25e6, 	129.4875e6, 	130.1875e6,
		132.593750e6, 	135.015625e6, 	135.0625e6, 138.40625e6, 	140.640625e6, 
		142.250e6, 		144.625e6, 		141.750e6,	0.00e6 };
	int	numTestData = sizeof( testData ) / sizeof( testData[0] );
	FloatM	freq;

	std::cout << "    DDS Post Delay : " << VIPERDIAG.GetDDSDelay( myPin ) << std::endl;
	VIPERDIAG.SetDDSDelay( myPin, 10.0e-6 );
	std::cout << "    DDS Post Delay : " << VIPERDIAG.GetDDSDelay( myPin ) << std::endl;
	VIPERDIAG.SetDDSDelay( myPin, 1.0e-6 );
	std::cout << "    DDS Post Delay : " << VIPERDIAG.GetDDSDelay( myPin ) << std::endl;
	std::cout << std::endl;

	FloatM	myVal( 999.9e3 );
    VIPER.SetRefClock(myPin, VIPER_REFCLK_1, myVal);
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 );
    CHECK_CLOSE(  999.9e3, freq, 10.0);

    VIPER.SetRefClock(myPin, VIPER_REFCLK_2, myVal);
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 );
    CHECK_CLOSE(  999.9e3, freq, 10.0);

    VIPER.TerminateClock(myPin, VIPER_REFCLK_1);
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 );
    CHECK_CLOSE(  0.0e3, freq, 10.0);

    VIPER.TerminateClock(myPin, VIPER_REFCLK_2);
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 );
    CHECK_CLOSE(  0.0e3, freq, 10.0);

    VIPER.Initialize();

    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 );
    CHECK_CLOSE(  0.0e6, freq, 10.0);
    freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 );
    CHECK_CLOSE(  0.0e6, freq, 10.0);
    freq = VIPER.GetCarrierFrequency( myPin );
    CHECK_CLOSE( 100.0e6 * 224.0 * 2, freq, 10.0);
    freq = VIPER.GetLoFrequency( myPin );
    CHECK_CLOSE( 100.0e6 * 196.0 * 2, freq, 10.0);

	CHECK_CLOSE( 20.0, VIPER.GetLevel( myPin ), 1.0e-3);
	CHECK_CLOSE( 20.0, VIPER.GetRange( myPin ), 1.0e-3);

	for ( int idx = 0; idx < numTestData; ++idx )
	{
		VIPER.SetRefClock( myPin, VIPER_REFCLK_1, testData[idx] );
		freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 );
		std::cout << "    Ref Clock 1 : " << VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 ) << std::endl;
		CHECK_EQUAL(testData[idx], freq);

		VIPER.SetRefClock( myPin, VIPER_REFCLK_2, testData[(idx+1) % numTestData] );
		freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 );
		std::cout << "    Ref Clock 2 : " << VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 ) << std::endl;
		CHECK_EQUAL(testData[(idx+1) % numTestData], freq);
		std::cout << std::endl;
	}

	VIPER.SetRefClock( myPin, VIPER_REFCLK_1, 0.0 );
	freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 );
	std::cout << "    Ref Clock 1 : " << VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_1 ) << std::endl;
	CHECK_EQUAL(0.0, freq);

	VIPER.SetRefClock( myPin, VIPER_REFCLK_2, 0.0 );
	freq = VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 );
	std::cout << "    Ref Clock 2 : " << VIPER.GetRefClockFrequency( myPin, VIPER_REFCLK_2 ) << std::endl;
	CHECK_EQUAL(0.0, freq);
	std::cout << std::endl;

	BoolM	srcLocked( false );
	BoolM	msrLocked( false );
	for ( int idx = 0; idx < 21; ++idx )
	{
		double  freq = 52.5e9 + 0.60e9 * idx;
		VIPERDIAG.SetCarrierFrequency( myPin, freq );
		srcLocked = VIPERDIAG.IsSourceLocked( myPin );
#ifdef	CHECK_LOCKS
		std::cout << "\t Source  : Freq = " << VIPER.GetCarrierFrequency( myPin ) 
			<< "  : Lock : " << srcLocked << std::endl;
#endif

		VIPERDIAG.SetLOFrequency ( myPin, freq );
		msrLocked = VIPERDIAG.IsMeasureLocked( myPin );
#ifdef	CHECK_LOCKS
		std::cout << "\t Measure : Freq = " << VIPER.GetLoFrequency( myPin )
			<< "  : Lock : " << msrLocked << std::endl;
#endif
	}
	std::cout << std::endl;

	UnsignedS averages	 = 300;
	UnsignedS numSamples = 30720;
	FloatM	  level		 = 1.0;
	FloatM	  refFreq	 = 59.5e9;
	FloatM	  sampleRate = 245.76e6;
	FloatM	  swgFilter	 = 50.0e6;
	FloatM	  loOffset	 = 15.36e9;
	FloatM	  measRate	 = 61.44e6;
	FloatM	  digFilter	 = 28.0e6;
	FloatM	  ddcLoFreq	 = 0.0;
	StringS	  testWave	 = "TestWave";
	BoolS	  reload( true );
	UnsignedS loops	( 1 );

	FloatM	  expSrcFreq = refFreq;
	FloatM	  expMsrFreq = refFreq - loOffset;

	FloatM1D  iarray = MATH.SineFrequency(sampleRate, numSamples, level, 1000.0e3, 0.0);
    FloatM1D  qarray = MATH.SineFrequency(sampleRate, numSamples, level, 1000.0e3, MATH.Rad(90.0));

	VIPER.SetSource( myPin, refFreq, level, iarray[ SITE_1 ], qarray[ SITE_1 ], sampleRate, swgFilter, reload, testWave, loops );
	CHECK_CLOSE( expSrcFreq, 	VIPER.GetCarrierFrequency( myPin ), 10.0e2 );
	CHECK_CLOSE( 20.0, 			VIPER.GetLevel			 ( myPin ), 0.001);
	std::cout << "\t Source  : Freq = " << VIPER.GetCarrierFrequency( myPin ) << " : Level = " <<
		VIPER.GetLevel( myPin ) << std::endl;
		
	VIPER.SetMeasure( myPin, refFreq, level, measRate, loOffset, numSamples, digFilter, averages, ddcLoFreq, VIPER_I );
	CHECK_CLOSE( expMsrFreq, 	VIPER.GetLoFrequency( myPin ), 10.0e2 );
	CHECK_CLOSE( 20.0, 			VIPER.GetRange	    ( myPin ), 0.001);
	std::cout << "\t Measure : Freq = " << VIPER.GetLoFrequency( myPin ) << " : Range = " <<
		VIPER.GetRange( myPin ) << std::endl;
	std::cout << std::endl;

	VIPERDIAG.SetSource( myPin, refFreq / 2.0, level / 2.0 );
	CHECK_CLOSE( expSrcFreq / 2.0, 	VIPER.GetCarrierFrequency( myPin ), 10.0e2 );
	CHECK_CLOSE( 20.0, 				VIPER.GetLevel			 ( myPin ), 0.001);
	std::cout << "\t Source  : Freq = " << VIPER.GetCarrierFrequency( myPin ) << " : Level = " <<
		VIPER.GetLevel( myPin ) << std::endl;

	VIPERDIAG.SetMeasure( myPin, refFreq / 2.0, loOffset, level / 2.0 );
	CHECK_CLOSE( refFreq / 2.0 - loOffset, 	VIPER.GetLoFrequency( myPin ), 10.0e2 );
	CHECK_CLOSE( 20.0, 			VIPER.GetRange	    ( myPin ), 0.001);
	std::cout << "\t Measure : Freq = " << VIPER.GetLoFrequency( myPin ) << " : Range = " <<
		VIPER.GetRange( myPin ) << std::endl;

	VIPER.TerminateClock ( myPin, VIPER_TX );
	VIPER.TerminateClock ( myPin, VIPER_RX );
	CHECK_CLOSE( 100.0e6 * 224 * 2, 	VIPER.GetCarrierFrequency( myPin ), 10.0e2 );
	CHECK_CLOSE( 100.0e6 * 196 * 2, 	VIPER.GetLoFrequency     ( myPin ), 10.0e2 );
		
	std::cout << std::endl;
}
#endif

#if 1
TEST(DCVFunctionalTests)
{
    std::cout << "\n Testing DCV Functions..." << std::endl;

	const PinM	myPin("P001");
	CHECK( myPin.Valid() );

	UnsignedS	dataOut( 0xFFFF );
	UnsignedM	dataIn ( 0x0000 );
	int	idx( 0 );
	
	for ( idx = 0; idx < 16; ++idx )
	{
		VIPERDIAG.SetTxRefFrequency( myPin, 255.0e6 + 1.2e6 * idx );
	}
	for ( idx = 0; idx < 16; ++idx )
	{
		VIPERDIAG.SetRxRefFrequency( myPin, 255.0e6 + 1.2e6 * idx );
	}
	for ( idx = 0; idx < 16; ++idx )
	{
		VIPERDIAG.SetTxIfAttenIndex( myPin, idx );
	}
	for ( idx = 0; idx < 10; ++idx )
	{
		VIPERDIAG.SetTxIfFilterIndex( myPin, idx );
	}
	for ( idx = 0; idx < 16; ++idx )
	{
		VIPERDIAG.SetRxIfAttenIndex( myPin, idx );
	}
	for ( idx = 0; idx < 10; ++idx )
	{
		VIPERDIAG.SetRxIfFilterIndex( myPin, idx );
	}
	for ( idx = 0; idx < 6; ++idx )
	{
		for ( int idx2 = 0; idx2 < 6; ++idx2 )
		{
			VIPERDIAG.SetRxBBFilterIndex( myPin, idx, idx2 );
		}
	}
	for ( idx = 0; idx < 8; ++idx )
	{
		VIPERDIAG.SetRxBBAttenCoarseIndex( myPin, idx, idx );
	}
	for ( idx = 0; idx < 8; ++idx )
	{
		VIPERDIAG.SetRxBBAttenFineIndex( myPin, idx, idx );
	}

	PinML		dspPin;
	FloatS1D  	pDacValue;
	FloatS1D  	nDacValue;

#if 1
	dspPin = VIPERDIAG.GetSrcDspPinI();
	//	VIPERDIAG.SetCompensationDacs( dspPin, 0.75, 0.75 );
	DSP.SetStaticDCOutput ( dspPin, 0.0 );
	VIPERDIAG.GetCompensationDacs( dspPin, pDacValue, nDacValue );
	CHECK_CLOSE( 0.0, 	pDacValue, 1.0e-3);
	CHECK_CLOSE( 0.0, 	nDacValue, 1.0e-3);
	std::cout << "\t #####  dspPin : " << dspPin << " = " << pDacValue << ", " << nDacValue << std::endl;

	dspPin = VIPERDIAG.GetSrcDspPinQ();
	//	VIPERDIAG.SetCompensationDacs( dspPin, 0.85, 0.65 );
	DSP.SetStaticDCOutput ( dspPin, 2.25 );
	VIPERDIAG.GetCompensationDacs( dspPin, pDacValue, nDacValue );
	CHECK_CLOSE( -2.25, 	pDacValue, 1.0e-2);
	CHECK_CLOSE(  2.25, 	nDacValue, 1.0e-2);
	std::cout << "\t #####  dspPin : " << dspPin << " = " << pDacValue << ", " << nDacValue << std::endl;

	dspPin = VIPERDIAG.GetSrcDspPinI() + VIPERDIAG.GetSrcDspPinQ();
	//	VIPERDIAG.SetCompensationDacs( dspPin, 0.55, -0.65 );
	DSP.SetStaticDCOutput ( dspPin, 2.25 / 2 );
	VIPERDIAG.GetCompensationDacs( dspPin, pDacValue, nDacValue );
	CHECK_CLOSE( -2.25, pDacValue, 1.0e-2);
	CHECK_CLOSE(  2.25, nDacValue, 1.0e-2);
	std::cout << "\t #####  dspPin : " << dspPin << " = " << pDacValue << ", " << nDacValue << std::endl;
#endif

	VIPERDIAG.SetSWGRange		( myPin, 2.5 );
	VIPERDIAG.SetSWGAnalogGain	( myPin, 0.25 );
	VIPERDIAG.SetSWGDigitalGain	( myPin, 0.5 );
	VIPERDIAG.SetDIGRange		( myPin, 3.75 );
	CHECK_CLOSE( 2.5,		VIPERDIAG.GetSWGRange		( myPin ), 1.0e-3);
	CHECK_CLOSE( 0.25,		VIPERDIAG.GetSWGAnalogGain	( myPin ), 1.0e-3);
	CHECK_CLOSE( 0.5,		VIPERDIAG.GetSWGDigitalGain	( myPin ), 1.0e-3);
	CHECK_CLOSE( 3.75,		VIPERDIAG.GetDIGRange		( myPin ), 1.0e-3);

	VIPER.Initialize();
	CHECK_CLOSE( 1.25,		VIPERDIAG.GetSWGRange		( myPin ), 1.0e-3);
	CHECK_CLOSE( 1.0,		VIPERDIAG.GetSWGAnalogGain	( myPin ), 1.0e-3);
	CHECK_CLOSE( 0.8,		VIPERDIAG.GetSWGDigitalGain	( myPin ), 1.0e-3);
	CHECK_CLOSE( 0.077,	    VIPERDIAG.GetDIGRange		( myPin ), 1.0e-3);
	std::cout << std::endl;
}
#endif

#if 0
TEST(RegisterTests)
{

    std::cout << "\n Testing Register Access..." << std::endl;

	const PinM	myPin("P001");
	CHECK( myPin.Valid() );

	UnsignedS	dataOut( 0xFFFF );
	UnsignedM	dataIn ( 0x0000 );

	VIPERDIAG.WriteRegVTHAT( myPin, VTHAT_RX1_SW, dataOut );
	dataIn = VIPERDIAG.ReadRegVTHAT( myPin, VTHAT_RX1_SW );

	std::cout << "\t    Read back : " << std::hex << dataIn << std::dec << std::endl;


}
#endif

#if 0
TEST(NegativeTests)
{

}

#endif
