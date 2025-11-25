
/*************************************************************************\
* (c) Copyright 2013-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-11-18 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif
#include "UnisonDriver.h"
#include "config/icpi_dighb/DIGHBGlobals.h"
#include "unit_test/LtxUtso.h"

//	#define		SHOW_VALUES

#define EPSILON_LOW     1e-6 
#define EPSILON_HIGH    1e-3 

namespace {
    UTL_DRIVER_MANAGER *const dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_DRIVER *const drvDighb(dvrMgr->GetDriver(LTXC::DIGHB::DRIVER_NAME_DIGHB));
    UTL_PROPERTY_MANAGER *const dspPM(drvDighb->GetPropertyManager());

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM			M(double v1)														{ FloatM			v;		v[SITE_1] = v1;   	v[SITE_2] = v1;			return v; }
FloatM			M(double v1, double v2)									{ FloatM			v;		v[SITE_1] = v1;   	v[SITE_2] = v2;			return v; }
UnsignedM		UM(unsigned int v1)											{ UnsignedM		v;		v[SITE_1] = v1;   	v[SITE_2] = v1;			return v; }
UnsignedM  	UM(unsigned int v1, unsigned int v2)		{ UnsignedM		v;		v[SITE_1] = v1;   	v[SITE_2] = v2;			return v; }
IntM1D      M1D(int   v1)                       { IntM1D   v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v1; return v; }
BoolM1D			M1D(bool   v1)													{ BoolM1D			v(1);	v[SITE_1][0] = v1;	v[SITE_2][0] = v1;	return v; }
FloatM1D		M1D(double v1)													{ FloatM1D		v(1);	v[SITE_1][0] = v1;	v[SITE_2][0] = v1;	return v; }
FloatM1D		M1D(double v1, double v2)								{ FloatM1D		v(1);	v[SITE_1][0] = v1;	v[SITE_2][0] = v2;	return v; }
StringM1D		M1D(const char *v1)											{ StringM1D		v(1);	v[SITE_1][0] = v1;	v[SITE_2][0] = v1;	return v; }
UnsignedM1D UM1D(unsigned int v1)										{ UnsignedM1D	v(1);	v[SITE_1][0] = v1;	v[SITE_2][0] = v1;	return v; }
UnsignedM1D UM1D(unsigned int v1, unsigned int v2)	{ UnsignedM1D	v(1);	v[SITE_1][0] = v1;	v[SITE_2][0] = v2;	return v; }
template<typename E> EnumM<E>		EM(E v1, E v2)			{ EnumM<E>    v;    v[SITE_1] = v1; 		v[SITE_2] = v2;     return v; }
template<typename E> EnumM1D<E>	EM1D(E v1)					{ EnumM1D<E>  v(1); v[SITE_1][0] = v1;	v[SITE_2][0] = v1;  return v; }
template<typename E> EnumM1D<E>	EM1D(E v1, E v2)		{ EnumM1D<E>  v(1); v[SITE_1][0] = v1;	v[SITE_2][0] = v2;  return v; }


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PinML pinsDighb("DIGHB_1_2");
    PinM pin1(pinsDighb[0]);

    template<typename T>
    T GetPropVal(PinML const &pins, int property_id) {
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        T valueT(iPins.GetNumPins());
        UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvDighb, &pins);
        dspPM->GetProperty(property_id, iPins, valueT);
        return valueT;
    }

    class SiteSetRestore
    {
    public:
        SiteSetRestore(Sites const &sites) : savedSites(ActiveSites) {
            RunTime.SetActiveSites(sites);
        }

        ~SiteSetRestore() {
            RunTime.SetActiveSites(savedSites);
        }

    private:
        Sites const savedSites;
    };

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void PrintTestName(const char* test) 
{ 
	printf("%8s   %-34s %s\n", "#####", test, "###########################################################################"); 
}

void subTestHeader(const char* subtest) 
{ 
	printf("%12s   %-24s       %s\n", "-----", subtest, "---------------------------------------------------------------------------");
}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define DIGHB_TEST_TESTER_TYPE
#define DIGHB_TEST_SYNC_TABLE
#define DIGHB_TEST_PINS
#define DIGHB_TEST_CACHE_AFTER_LOAD
#define DIGHB_TEST_CACHE_AFTER_INITIALIZE_AT_START
#define DIGHB_TEST_PROPERTIES_NOT_SUPPORTED
#define DIGHB_TEST_PROPERTIES_WITH_CACHE
#define DIGHB_TEST_DECIMATION_RATIO
#define DIGHB_TEST_WAVEFORMS
#define DIGHB_TEST_PROPERTIES_NOT_FOUND
#define DIGHB_TEST_PROPERTY_CONSTRAINTS
#define DIGHB_TEST_ERROR_MESSAGES
#define DIGHB_TEST_CACHE_AFTER_INITIALIZE_AT_END
#define DIGHB_TEST_CLOCK_PARAMS
#define DIGHB_TEST_TUNING_WORD

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTER TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_TESTER_TYPE
TEST(TesterType)
{
	PrintTestName("Tester Type");

	// check for X
	CHECK( SYS.GetTestHeadType() == "LX" || SYS.GetTestHeadType() == "MX" || SYS.GetTestHeadType() == "EX");
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNC TABLE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_SYNC_TABLE
TEST(SyncTable)
{
	PrintTestName("Sync Table");

	// check sync table
	BaseSymbol *symb = TR_FindSymbol( "DIGHBSyncTable");
	CHECK( symb ? ((EVO_SyncReference*)symb)->Execute() : false);
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_PINS
TEST(Pins)
{
	PrintTestName("Pins");

	CHECK_EQUAL(true, pinsDighb.Valid());
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIAL CACHE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_CACHE_AFTER_LOAD
TEST(CacheAfterLoad)
{
	PrintTestName("Cache After Load");

	// check cache
	CHECK_EQUAL( M1D(0.0), 										DSP.GetCarrier(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO), 		DSP.GetClockReference(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL), 	DSP.GetClockSource(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT), 			DSP.GetConfiguration(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX2));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX3));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX4));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( UM1D(1), 										DSP.GetDecimationRatio(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetDownconversionMode(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetDUTImpedance(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_FUNCTION>(DSP_FUNCTION_AC), 			DSP.GetFunction(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetIF(pinsDighb));
	CHECK_EQUAL( UTL_FAIL_VALUE, 								DSP.GetInvalidMeasureValue(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetLOFrequency(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetLowPrecisionMode(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetLowSamplingMode(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS), 		DSP.GetResolution(pinsDighb));
	CHECK_EQUAL( M1D(""), 										DSP.GetSelectedPatternNames(pinsDighb));
	CHECK_EQUAL( 1.0, 											DSP.GetTimeout());
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetTriggerDelay(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING), 	DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( M1D(""), 										DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_START));
	//CHECK( DSP.GetWaveformNames(pin1));

    UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvDighb, &pinsDighb);
	utl_IPinML 			internalPins = UTL_GetInternalPinML( pinsDighb );
    IntM1D				ivalue( internalPins.GetNumPins() );
    FloatM1D			value ( internalPins.GetNumPins() );
    UnsignedM1D			uvalue( internalPins.GetNumPins() );
    StringM1D			svalue( internalPins.GetNumPins() );
    BoolM1D				bvalue( internalPins.GetNumPins() );

    dspPM->GetProperty( UTL_DSP_PR_SAMPLE_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Sample Rate            : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(200.0e6), value );
    dspPM->GetProperty( UTL_DSP_PR_CONVERTER_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Converter Rate         : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(200.0e6), 	value );
    dspPM->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Filter Frequency       : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(0.0), 		value );
    dspPM->GetProperty( UTL_DSP_PR_LOOP_COUNT, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Loop Count             : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_POINTS, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Data Points            : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_UTP_AVERAGES, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Averages           : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Sync               : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Synchronize DDC        : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, internalPins, svalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Ref Start : " << svalue << std::endl;
#endif
	CHECK_EQUAL( M1D(""), 		svalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCLINE_START, internalPins, ivalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Line      : " << ivalue << std::endl;
#endif
	CHECK_EQUAL( M1D(-1), 		ivalue );

    DSPFilterTypeM1D	expectedfilter( internalPins.GetNumPins(), DSP_FILTER_BYPASS );
    DSPFilterTypeM1D	dspfilter( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_FILTER, internalPins, dspfilter );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  DSP Filter             : " << dspfilter << std::endl;
#endif
	CHECK_EQUAL( expectedfilter, 	dspfilter );

    ConnectStateM1D	expectedconn( internalPins.GetNumPins(), CONNECT_OFF );
    ConnectStateM1D	connectstate( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, internalPins, connectstate );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Connect State          : " << connectstate << std::endl;
#endif
	CHECK_EQUAL( expectedconn, 	connectstate );

#if 0
	DSPWaveformTypeS 		waveType = DSP.GetWaveformType( "myWave" );
	UnsignedS	index;
	DSPSequenceSetupStruct 	settings = DSP.GetWaveletSettings( "mySequence", index);
	UnsignedS 				count	 = DSP.GetWaveletCount( "mySequence");
	StringS1D 				names	 = DSP.GetSequenceNames( pin1 );
	FloatM 					amp 	 = DSP.GetSineAmplitude( "myWave" );
	FloatM 					offset	 = DSP.GetSineOffset( "myWave" );
	FloatM 					freq	 = DSP.GetSineFrequency( "myWave" );
	FloatM 					phase	 = DSP.GetSinePhase( "myWave" );
	FloatM 					rstart	 = DSP.GetRampStartLevel( "myWave" );
	FloatM 					rstop	 = DSP.GetRampStopLevel( "myWave" );
	FloatM 					tstart	 = DSP.GetTriangleStartLevel( "myWave" );
	FloatM 					tpeak	 = DSP.GetTrianglePeakLevel( "myWave" );
	UnsignedM 				points	 = DSP.GetPoints( "myWave" );
	UnsignedS 				utpave	 = DSP.GetUTPAveraging( "myWave" );
	UnsignedM 				loopcount= DSP.GetLoopCount( "myWave" );
	UnsignedS 				spp		 = DSP.GetSamplesPerPoint( "myWave" );
	DSPMeasureModeS 		mmode	 = DSP.GetMeasureMode( "myWave" );
#endif

}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CACHE AFTER INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_CACHE_AFTER_INITIALIZE_AT_START
TEST(CacheAfterInitializeAtStart)
{
	PrintTestName("Cache After Initialize at Start");

	// initialize
	DSP.Initialize(pinsDighb);

	// check cache
	CHECK_EQUAL( M1D(0.0), 										DSP.GetCarrier(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO), 		DSP.GetClockReference(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL), 	DSP.GetClockSource(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT), 			DSP.GetConfiguration(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX2));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX3));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX4));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( UM1D(1), 										DSP.GetDecimationRatio(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetDownconversionMode(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetDUTImpedance(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_FUNCTION>(DSP_FUNCTION_AC), 			DSP.GetFunction(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetIF(pinsDighb));
	CHECK_EQUAL( UTL_FAIL_VALUE, 								DSP.GetInvalidMeasureValue(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetLOFrequency(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetLowPrecisionMode(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetLowSamplingMode(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS), 		DSP.GetResolution(pinsDighb));
	CHECK_EQUAL( M1D(""), 										DSP.GetSelectedPatternNames(pinsDighb));
	CHECK_EQUAL( 1.0, 											DSP.GetTimeout());
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetTriggerDelay(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING), 	DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( M1D(""), 										DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_START));
	//CHECK( DSP.GetWaveformNames(pin1));


    UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvDighb, &pinsDighb);
	utl_IPinML 			internalPins = UTL_GetInternalPinML( pinsDighb );
    IntM1D				ivalue( internalPins.GetNumPins() );
    FloatM1D			value( internalPins.GetNumPins() );
    UnsignedM1D			uvalue( internalPins.GetNumPins() );
    StringM1D			svalue( internalPins.GetNumPins() );
    BoolM1D				bvalue( internalPins.GetNumPins() );

    dspPM->GetProperty( UTL_DSP_PR_SAMPLE_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Sample Rate      : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(200.0e6), 		value );
    dspPM->GetProperty( UTL_DSP_PR_CONVERTER_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Converter Rate   : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(200.0e6), 	value );
    dspPM->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Filter Frequency : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(0.0), 		value );
    dspPM->GetProperty( UTL_DSP_PR_LOOP_COUNT, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Loop Count       : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_POINTS, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Data Points      : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_UTP_AVERAGES, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Averages     : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Sync         : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Synchronize DDC  : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, internalPins, svalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Ref Start : " << svalue << std::endl;
#endif
	CHECK_EQUAL( M1D(""), 		svalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCLINE_START, internalPins, ivalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Line      : " << ivalue << std::endl;
#endif
	CHECK_EQUAL( M1D(-1), 		ivalue );

    DSPFilterTypeM1D	expectedfilter( internalPins.GetNumPins(), DSP_FILTER_BYPASS );
    DSPFilterTypeM1D	dspfilter( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_FILTER, internalPins, dspfilter );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  DSP Filter       : " << dspfilter << std::endl;
#endif
	CHECK_EQUAL( expectedfilter, 	dspfilter );

    ConnectStateM1D	expectedconn( internalPins.GetNumPins(), CONNECT_OFF );
    ConnectStateM1D	connectstate( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, internalPins, connectstate );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Connect State    : " << connectstate << std::endl;
#endif
	CHECK_EQUAL( expectedconn, 	connectstate );

}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES NOT SUPPORTED
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_PROPERTIES_NOT_SUPPORTED
TEST(PropertiesNotSupported)
{
	PrintTestName("Properties Not Supported");

	// band reject filter
	DSP.DefineWaveform("wave", pinsDighb);
	DSP.SetPoints("wave", 1);
	DSP.SetSampleRate("wave", 125e6);
	DSP.SetBandRejectFilter("wave", DSP_FILTER_BAND_REJECT);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	CHECK( DSP.GetBandRejectFilter("wave", pinsDighb) == DSPFilterTypeM(DSP_FILTER_BYPASS));
	// configuration
	DSP.SetConfiguration(pinsDighb, DSP_CONFIG_NULL);
	CHECK( DSP.GetConfiguration(pinsDighb) == DSPConfigM(DSP_CONFIG_DIRECT));
	// clock reference
	DSP.SetClockReference(pinsDighb, DSP_CLOCK_REF_DDS1);
	CHECK( DSP.GetClockReference(pinsDighb) == DSPClockRefM(DSP_CLOCK_REF_AUTO));
	// clock source
	DSP.SetClockSource(pinsDighb, DSP_CLOCK_AWG);
	CHECK( DSP.GetClockSource(pinsDighb) == DSP_CLOCK_INTERNAL);
	// dut impedance
	DSP.SetDUTImpedance(pinsDighb, M1D(50.0));
	CHECK( DSP.GetDUTImpedance(pinsDighb) == M1D(0.0));
	// function
	DSP.SetFunction(pinsDighb, DSP_FUNCTION_DC);
	CHECK( DSP.GetFunction(pinsDighb) == DSPFunctionM(DSP_FUNCTION_AC));
	// low sampling mode
	DSP.EnableLowSamplingMode(pinsDighb);
	CHECK( DSP.GetLowSamplingMode(pinsDighb) == M1D(false));
	DSP.DisableLowSamplingMode(pinsDighb);
	CHECK( DSP.GetLowSamplingMode(pinsDighb) == M1D(false));
	// range
	DSP.SetRange("wave", M(2.0, 3.0));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	CHECK( DSP.GetRange("wave", pinsDighb) == M(1.0));
	// resolution
	DSP.SetResolution(pinsDighb, DSP_RESOLUTION_HR);
	CHECK( DSP.GetResolution(pinsDighb) == DSPResolutionM(DSP_RESOLUTION_HS));
	// trigger delay
	DSP.SetTriggerDelay(pinsDighb, 1.0);
	CHECK( DSP.GetTriggerDelay(pinsDighb) == M1D(0.0));
	// interpolation ratio
	DSP.SetInterpolationRatio("wave", UM(0));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	//Dig FIR Filter Samples
	UnsignedM1D numFirSamples(pinsDighb.GetNumPins());
	dspPM->GetProperty( UTL_DSP_PR_FIR_FILTER_SAMPLES, pinsDighb, numFirSamples );
	CHECK(numFirSamples == 192);
	// digitizer trigger skew
	UnsignedM1D data, sim_data;
	DSP.ReadDigitizerTriggerSkew(pinsDighb, data, sim_data);
	//	API meant for DCTM only
	//BoolM1D	result; 
  //DSP.ExecuteDCSrcCal (pinsDighb, result);

	// ReadWaveform for Sequence
	DSP.DefineSequence("seq2", pinsDighb);
	FloatM2D data2(pinsDighb.GetNumPins(), 100, 1.23);
	FloatM2D sim_data2(pinsDighb.GetNumPins(), 100, 1.23);
	DSP.ReadWaveform("seq2", pinsDighb, data2, sim_data2);
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES WITH CACHE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_PROPERTIES_WITH_CACHE
TEST(PropertiesWithCache)
{
	PrintTestName("Properties with Cache");

	// connections
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_SE);
	CHECK( DSP.GetConnectMode(pinsDighb, DSP_TO_COAX1) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX3) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX4) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	DSP.Disconnect(pinsDighb, DSP_TO_COAX1);
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	DSP.Connect(pinsDighb, DSP_TO_COAX2, DSP_MODE_SE);
	CHECK( DSP.GetConnectMode(pinsDighb, DSP_TO_COAX2) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX3) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX4) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	DSP.Disconnect(pinsDighb, DSP_TO_COAX2);
	CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	// ONLY CHANNEL 1 ALLOWED - FIX
	//DSP.Connect(pinsDighb, DSP_TO_COAX3, DSP_MODE_SE);
	//CHECK( DSP.GetConnectMode(pinsDighb, DSP_TO_COAX3) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
	//CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX3) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
	//CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	//CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	//DSP.Disconnect(pinsDighb, DSP_TO_COAX3);
	//CHECK( DSP.GetConnectState(pinsDighb, DSP_TO_COAX3) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	// low precision mode
	DSP.EnableLowPrecisionMode(pinsDighb);
	CHECK( DSP.GetLowPrecisionMode(pinsDighb) == M1D(true));
	DSP.DisableLowPrecisionMode(pinsDighb);
	CHECK( DSP.GetLowPrecisionMode(pinsDighb) == M1D(false));

	// down conversion
	DSP.EnableDownconversionMode(pinsDighb, M1D(100e3,200e3), M1D(30e3,40e3));
	CHECK( DSP.GetDownconversionMode(pinsDighb) == M1D(true));
	CHECK( DSP.GetCarrier(pinsDighb) == M1D(100e3,200e3));
	CHECK( DSP.GetLOFrequency(pinsDighb) == M1D(70e3,160e3));
	CHECK( DSP.GetIF(pinsDighb) == M1D(30e3,40e3));
	DSP.DisableDownconversionMode(pinsDighb);
	CHECK( DSP.GetDownconversionMode(pinsDighb) == M1D(false));
	CHECK( DSP.GetCarrier(pinsDighb) == M1D(0.0));
	CHECK( DSP.GetLOFrequency(pinsDighb) == M1D(0.0));
	CHECK( DSP.GetIF(pinsDighb) == M1D(0.0));
	// prepare
	DSP.DefineWaveform("wave", pinsDighb);
	DSP.SetPoints("wave", M(1024, 2048));
	DSP.SetSampleRate("wave", M(60e6, 60e6));
	DSP.SetUTPAveraging("wave", 512);
	DSP.SetFilter("wave", DSP_FILTER_BANDPASS, M(150e6, 300e6));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	CHECK( DSP.GetSampleRate("wave", pinsDighb) == M1D(60e6));
	CHECK( DSP.GetFilter("wave", pinsDighb) == EM<DSP_FILTER_TYPE>(DSP_FILTER_BANDPASS, DSP_FILTER_BANDPASS));
	FloatM	Val;
	Val[ SITE_1 ] = 150e6; 
	Val[ SITE_2 ] = 300e6; 
	CHECK_EQUAL( Val, DSP.GetFilterFrequency("wave", pinsDighb) );
	CHECK( DSP.GetDecimationRatio(pinsDighb) == UM1D(4, 4));
	// invalid measure value
	DSP.SetInvalidMeasureValue(pinsDighb, M1D(100.0,200.0));
	CHECK( DSP.GetInvalidMeasureValue(pinsDighb) == M1D(100.0,200.0));

	// SPR 156560 - remove when sync support for Xseries available
	// triggers
#if 0
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_START, "DIGHBSyncRef");
	CHECK( DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
	CHECK( DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_START) == EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING));
	CHECK( DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_START) == EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS));
	CHECK( DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_START) == M1D("DIGHBSyncRef"));
	DSP.DisconnectTrigger(pinsDighb, DSP_TRIGGER_START);
	CHECK( DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK( DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_START) == M1D(""));
#endif

#if 1
	utl_IPinML 			internalPins = UTL_GetInternalPinML( pinsDighb );
    IntM1D				ivalue( internalPins.GetNumPins() );
    FloatM1D			value ( internalPins.GetNumPins() );
    UnsignedM1D			uvalue( internalPins.GetNumPins() );
    StringM1D			svalue( internalPins.GetNumPins() );
    BoolM1D				bvalue( internalPins.GetNumPins() );

    UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvDighb);

    dspPM->GetProperty( UTL_DSP_PR_SAMPLE_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Sample Rate            : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(60.0e6), value );
    dspPM->GetProperty( UTL_DSP_PR_CONVERTER_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Converter Rate         : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(240.0e6), 	value );
    dspPM->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Filter Frequency       : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(150e6, 300e6), 		value );
    dspPM->GetProperty( UTL_DSP_PR_LOOP_COUNT, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Loop Count             : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_POINTS, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Data Points            : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1024, 2048), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_UTP_AVERAGES, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Averages           : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(512), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Sync               : " << bvalue << std::endl;
#endif
    dspPM->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Synchronize DDC        : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, internalPins, svalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Ref Start : " << svalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCLINE_START, internalPins, ivalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Line      : " << ivalue << std::endl;
#endif
	CHECK_EQUAL( M1D(-1), 		ivalue );

    DSPFilterTypeM1D	dspfilter( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_FILTER, internalPins, dspfilter );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  DSP Filter             : " << dspfilter << std::endl;
#endif
	CHECK_EQUAL( DSP_FILTER_BANDPASS, 	dspfilter );

    ConnectStateM1D	expectedconn( internalPins.GetNumPins(), CONNECT_OFF );
    ConnectStateM1D	connectstate( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, internalPins, connectstate );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Connect State          : " << connectstate << std::endl;
#endif
	CHECK_EQUAL( expectedconn, 	connectstate );
#endif

}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DECIMATION RATIO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_DECIMATION_RATIO
TEST(DecimationRatio)
{
	PrintTestName("Decimation Ratio");

	// decimation ratio
	DSP.DefineWaveform("wave", pinsDighb);
	DSP.SetPoints("wave", M(1024, 1024));
	DSP.DisableDownconversionMode(pinsDighb);
	double sample_rate = 125e6;
	unsigned short decimation_ratio = 1;
	for (unsigned short i = 0 ; i < 8 ; i++)
	{
		DSP.SetSampleRate("wave", M(sample_rate+0.00001, sample_rate+0.00001));
		DSP.Select("wave", pinsDighb);
		DSP.Prepare();
		CHECK_EQUAL( decimation_ratio, DSP.GetDecimationRatio(pinsDighb));
		decimation_ratio *= 2;
		DSP.SetSampleRate("wave", M(sample_rate, sample_rate));
		DSP.Select("wave", pinsDighb);
		DSP.Prepare();
		CHECK_EQUAL( decimation_ratio, DSP.GetDecimationRatio(pinsDighb));
		DSP.SetSampleRate("wave", M(sample_rate-0.00001, sample_rate-0.00001));
		DSP.Select("wave", pinsDighb);
		DSP.Prepare();
		CHECK_EQUAL( decimation_ratio, DSP.GetDecimationRatio(pinsDighb));
		sample_rate /= 2.0;
	}
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WAVEFORMS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_WAVEFORMS
TEST(WaveformReadback)
{
	PrintTestName("Waveform Readback");

	// read waveform
	DSP.DefineWaveform("wave", pinsDighb);
	DSP.SetPoints("wave", 1024);
	DSP.SetSampleRate("wave", 125e6);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetTimeout(1.0);
	DSP.Start(pinsDighb);
	DSP.Stop(pinsDighb);
	FloatM2D data, sim_data;
	CHECK_EQUAL( DSP.Wait(pinsDighb), M1D(false));
	DSP.ReadWaveform("wave", pinsDighb, data, sim_data);
	DSP.ReadOverrangeFlag(pinsDighb);
	// complex waveform
	DSP.DefineComplexWaveform("wave", pinsDighb);
	DSP.SetPoints("wave", 1024);
	DSP.SetSampleRate("wave", 125e6);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES NOT FOUND
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_PROPERTIES_NOT_FOUND
TEST(PropertiesNotFound)
{
	PrintTestName("Properties Not Found");

	// check for not found properties
	DSP.ClearMarker("wave", pinsDighb);
	DSP.ConnectDZ(pinsDighb, DSP_DZ_LOCAL);
	DSP.DisableInterpolationMode(pinsDighb);
	DSP.DisableMarker(pinsDighb, DSP_MARKER_1);
	DSP.DisableMarker(pinsDighb, DSP_MARKER_2);
	DSP.DisableMarker(pinsDighb, DSP_MARKER_ALL);
	DSP.DisableUpconversionMode(pinsDighb);
	DSP.EnableInterpolationMode(pinsDighb);
	DSP.EnableMarker(pinsDighb, DSP_MARKER_1);
	DSP.EnableMarker(pinsDighb, DSP_MARKER_2);
	DSP.EnableMarker(pinsDighb, DSP_MARKER_ALL);
	DSP.EnableUpconversionMode(pinsDighb, M(0.0,0.0), DSP_Q_INVERTED);
	BoolM1D r;
	DSP.ExecuteDCSrcCal(pinsDighb, r);
	StringS srcref = DSP.GetClockSourceSyncRef(pinsDighb);
	CHECK(srcref == "");
	FloatM1D cmo = DSP.GetCommonModeOffset(pinsDighb);
	CHECK(cmo == UTL_VOID_VALUE);
	DSPConnectDZModeM1D dzmod = DSP.GetConnectDZMode(pinsDighb);
	CHECK(dzmod == (int)UTL_VOID_VALUE);
	DSPConnectModeM1D cmod = DSP.GetConnectMode(pinsDighb, DSP_TO_DUT);
	CHECK(cmod == (int)UTL_VOID_VALUE);
	cmod = DSP.GetConnectMode(pinsDighb, DSP_LOOPBACK);
	CHECK(cmod == (int)UTL_VOID_VALUE);
	cmod = DSP.GetConnectMode(pinsDighb, DSP_TO_IF); // WHY LOG LOOP BACK?
	CHECK(cmod == (int)UTL_VOID_VALUE);
	ConnectStateM1D cst = DSP.GetConnectState(pinsDighb, DSP_TO_DUT);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetConnectState(pinsDighb, DSP_LOOPBACK);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetConnectState(pinsDighb, DSP_TO_IF); // WHY LOG LOOP BACK?
	CHECK(cst == (int)UTL_VOID_VALUE);
	FloatM1D g = DSP.GetGain(pinsDighb, DSP_ANALOG_GAIN);
	CHECK(g == UTL_VOID_VALUE);
	g = DSP.GetGain(pinsDighb, DSP_DIGITAL_GAIN);
	CHECK(g == UTL_VOID_VALUE);
	BoolM1D imod = DSP.GetInterpolationMode(pinsDighb);
	CHECK(imod == (int)UTL_VOID_VALUE);
	UnsignedM1D ir = DSP.GetInterpolationRatio(pinsDighb);
	CHECK(ir == (unsigned)UTL_VOID_VALUE);
	BoolM1D mst = DSP.GetMarkerState(pinsDighb, DSP_MARKER_1);
	CHECK(mst == (int)UTL_VOID_VALUE);
	mst = DSP.GetMarkerState(pinsDighb, DSP_MARKER_2);
	CHECK(mst == (int)UTL_VOID_VALUE);
	BoolM1D fl = DSP.GetMeasureInvertFlag(pinsDighb);
	CHECK(fl == (int)UTL_VOID_VALUE);
	DSPOffsetModeM1D omod = DSP.GetOffsetMode(pinsDighb);
	CHECK(omod == (int)UTL_VOID_VALUE);
	UnsignedM1D div = DSP.GetPointClockDivider(pinsDighb);
	CHECK(div == (unsigned)UTL_VOID_VALUE);
	DSPQInversionM1D inv = DSP.GetQInversion(pinsDighb);
	CHECK(inv == (int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_GATE);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_NEXT);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_STEP);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_STOP);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_MARKER_1);
	CHECK(cst == (int)(int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_MARKER_2);
	CHECK(cst == (int)UTL_VOID_VALUE);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_ENVELOPE_DETECTOR); // WHERE IS PROPERTY?
	CHECK(cst == CONNECT_OFF);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_START_TOGETHER); // WHERE IS PROPERTY?
	CHECK(cst == CONNECT_OFF);
	cst = DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_AWG_START); // WHERE IS PROPERTY?
	CHECK(cst == CONNECT_OFF);
	DSPTriggerEventM1D tev = DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_GATE);
	CHECK(tev == (int)UTL_VOID_VALUE);
	tev = DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_NEXT);
	CHECK(tev == (int)UTL_VOID_VALUE);
	tev = DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_STEP);
	CHECK(tev == (int)UTL_VOID_VALUE);
	tev = DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_STOP);
	CHECK(tev == (int)UTL_VOID_VALUE);
	DSPTriggerSourceM1D ts = DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_GATE);
	CHECK(ts == (int)UTL_VOID_VALUE);
	ts = DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_NEXT);
	CHECK(ts == (int)UTL_VOID_VALUE);
	ts = DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_STEP);
	CHECK(ts == (int)UTL_VOID_VALUE);
	ts = DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_STOP);
	CHECK(ts == (int)UTL_VOID_VALUE);
	StringM1D tref = DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_GATE);
	CHECK(tref == "");
	tref = DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_NEXT);
	CHECK(tref == "");
	tref = DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_STEP);
	CHECK(tref == "");
	tref = DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_STOP);
	CHECK(tref == "");
	BoolM1D umod = DSP.GetUpconversionMode(pinsDighb);
	CHECK(umod == (int)UTL_VOID_VALUE);
	UnsignedM2D data;
	DSP.LoadMarkers("wave", pinsDighb, data);
	DSP.ReadMarkers("wave", pinsDighb, data, data);
	DSP.ReadAllSequencerFlags(pinsDighb);
	DSP.ReadSequencerFlag(pinsDighb, EM1D<DSP_SEQUENCER_FLAG>(DSP_SEQUENCER_FLAG_1, DSP_SEQUENCER_FLAG_1));
	DSP.SetCommonModeOffset(pinsDighb, M(0.0));
	DSP.SetGain(pinsDighb, DSP_ANALOG_GAIN);
	DSP.SetOffsetMode(pinsDighb, DSP_OFFSET_DUT);
	DSP.SetSequencerJump(pinsDighb, M1D(""));
	DSP.SetSequencerFlag(pinsDighb, DSP_SEQUENCER_FLAG_ALL, M1D(false));
	DSP.SetStaticDCOutput(pinsDighb, M(0.0));
	DSP.SetStaticDCOutputOnStop(pinsDighb, M(0.0));
	DSP.WaitForSequencerFlag(pinsDighb, DSP_SEQUENCER_FLAG_1, M1D(false));

	FloatS1D    minFloat, maxFloat; 
	UnsignedS1D minUnsigned, maxUnsigned; 
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_RANGE, 					maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_ANALOG_GAIN, 			maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_DIGITAL_GAIN, 			maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_AUTO_GAIN, 				maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_INTERPOLATION_RATIO,		maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, 	maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_STATIC_DC_OUTPUT, 		maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
	//DSP.GetConstraints ( pinsDighb, DSP_CONSTR_POINTS, 					maxFloat, minFloat ); 
	DSP.GetConstraints ( pinsDighb, DSP_CONSTR_OFFSET, 					maxFloat, minFloat ); 
	CHECK(maxFloat == UTL_VOID_VALUE);
	CHECK(minFloat == UTL_VOID_VALUE);
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_PROPERTY_CONSTRAINTS
TEST(PropertiesConstraints)
{
	PrintTestName("Properties Constraints");

	//FloatS1D minFloat, maxFloat;
	//UnsignedS1D minUnsigned, maxUnsigned;
	//IntS1D minInt, maxInt;
	//
	//DSP.GetConstraints(pinsDighb, DSP_CONSTR_SAMPLE_RATE, maxFloat, minFloat);
	//CHECK_CLOSE(400.0e6 * 3.0, maxFloat[0], EPSILON_LOW);
	//CHECK_CLOSE(125.0e6 / 256.0, minFloat[0], EPSILON_LOW);
	//
	//DSP.GetConstraints(pinsDighb, DSP_CONSTR_FILTER_FREQUENCY, maxFloat, minFloat);
	//CHECK_CLOSE(DBL_MAX, maxFloat[0], EPSILON_LOW);
	//CHECK_CLOSE(0.0, minFloat[0], EPSILON_LOW);
	//
	//DSP.GetConstraints(pinsDighb, DSP_CONSTR_UTP_AVERAGES, maxUnsigned, minUnsigned);
	//CHECK_EQUAL(1024, maxUnsigned[0]);
	//CHECK_EQUAL(1, minUnsigned[0]);
	//
	//DSP.GetConstraints(pinsDighb, DSP_CONSTR_LOOP_COUNT, maxUnsigned, minUnsigned);
	//CHECK_EQUAL(65535, maxUnsigned[0]);
	//CHECK_EQUAL(0, minUnsigned[0]); 

	// waves
	DSP.DefineWaveform("wave", pinsDighb);
	DSP.DefineComplexWaveform("wave_c", pinsDighb);
	// filter frequency
	subTestHeader("Filter Frequency");
	DSP.SetPoints("wave", 1);
	DSP.SetSampleRate("wave", 125e6);
	DSP.SetFilter("wave", DSP_FILTER_BANDPASS, M(121e6, 301e6));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	// filter type
	subTestHeader("Filter Type");
	DSP.SetFilter("wave", DSP_FILTER_NOISE, 150e6);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetFilter("wave", DSP_FILTER_BYPASS, 0.0);
	// points
	subTestHeader("Points");
	DSP.SetPoints("wave", UM(1,64*1024*1024+1));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetPoints("wave", UM(0,64*1024*1024));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.EnableDownconversionMode(pinsDighb, 1e6, 0.0);
	DSP.SetSampleRate("wave_c", 125e6);
	DSP.SetPoints("wave_c", UM(1,32*1024*1024+1));
	DSP.Select("wave_c", pinsDighb);
	DSP.Prepare();
	DSP.SetPoints("wave", 1);
	DSP.SetPoints("wave_c", 1);
	DSP.DisableDownconversionMode(pinsDighb);
	// sample rate
	subTestHeader("Sample Rate");
	DSP.SetSampleRate("wave", M(4.5e9, 1.2e9));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetSampleRate("wave", M(488.280e3, 1.2e9));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.EnableDownconversionMode(pinsDighb, 1e6, 0.0);
	DSP.SetSampleRate("wave_c", 201e6);
	DSP.Select("wave_c", pinsDighb);
	DSP.Prepare();
	DSP.SetSampleRate("wave", 125e6);
	DSP.SetSampleRate("wave_c", 125e6);
	DSP.DisableDownconversionMode(pinsDighb);
	// utp averages
	subTestHeader("UTP Averages");
	DSP.SetUTPAveraging("wave", 0);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetUTPAveraging("wave", 513);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetUTPAveraging("wave", 1);
	DSP.EnableDownconversionMode(pinsDighb, 1e6, 0.0);
	DSP.SetUTPAveraging("wave_c", 1023);
	DSP.Select("wave_c", pinsDighb);
	DSP.Prepare();
	DSP.DisableDownconversionMode(pinsDighb);
	DSP.SetUTPAveraging("wave_c", 1);
	// loop count
	subTestHeader("Loop Count");
	DSP.SetPoints("wave", 1);
	DSP.SetLoopCount("wave", UM(-1,65535));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetLoopCount("wave", UM(1,65536));
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetPoints("wave", 1024*1024);
	DSP.SetLoopCount("wave", 128);
	DSP.Select("wave", pinsDighb);
	DSP.Prepare();
	DSP.SetLoopCount("wave", 1);
	DSP.EnableDownconversionMode(pinsDighb, 1e6, 0.0);
	DSP.SetLoopCount("wave_c", (1024 * 1024 * 64) / ( 1024 * 2 ) + 1 );
	DSP.Select("wave_c", pinsDighb);
	DSP.Prepare();
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ERROR MESSAGES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_ERROR_MESSAGES
TEST(ErrorMessages)
{
	PrintTestName("Error Messages");

	// waves
	DSP.DefineWaveform("wave", pinsDighb);
	DSP.DefineComplexWaveform("wave_c", pinsDighb);
	// connect
	subTestHeader("Connect");
	DSP.Connect(pinsDighb, DSP_TO_DUT, DSP_MODE_SE);
	DSP.Connect(pinsDighb, DSP_LOOPBACK, DSP_MODE_SE);
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_DIFF);
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_SE_REMOTE);
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_DIFF_REMOTE);
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_DIFF_AC);
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_PSEUDO_DIFF);
	DSP.Connect(pinsDighb, DSP_TO_COAX1, DSP_MODE_SE, CONNECT_ADD);
	// SPR 156560 - remove when sync support for Xseries available
#if 0
	// connect trigger
	subTestHeader("ConnectTrigger");
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_GATE, "DIGHBSyncRef");
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_NEXT, "DIGHBSyncRef");
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_STEP, "DIGHBSyncRef");
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_STOP, "DIGHBSyncRef");
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_START, "DIGHBSyncRef", DSP_TRIGGER_HIGH);
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_START, "DIGHBSyncRef", DSP_TRIGGER_LOW);
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_START, "DIGHBSyncRef", DSP_TRIGGER_FALLING);
	DSP.ConnectTrigger(pinsDighb, DSP_TRIGGER_START, "DIGHBSyncRef", DSP_TRIGGER_ANY_EDGE);
	// disconnect trigger
	subTestHeader("DisconnectTrigger");
	DSP.DisconnectTrigger(pinsDighb, DSP_TRIGGER_GATE);
	DSP.DisconnectTrigger(pinsDighb, DSP_TRIGGER_LOOP);
	DSP.DisconnectTrigger(pinsDighb, DSP_TRIGGER_NEXT);
	DSP.DisconnectTrigger(pinsDighb, DSP_TRIGGER_STEP);
	DSP.DisconnectTrigger(pinsDighb, DSP_TRIGGER_STOP);
#endif
	// clock source syncref
	subTestHeader("SetClockSourceSyncRef");
	DSP.SetClockSourceSyncRef(pinsDighb, "syncref");
	// Invalid task
	subTestHeader("Invalid Task");
	DSP.ConnectDUTTrigger(pinsDighb, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
	//DSP.SetEnvelopeTriggerLevel( pinsDighb, M(0.0), 0.0, DSP_TRIGGER_HIGH, false);
	//	wave errors
	subTestHeader("ReadWaveform");
	DSP.DefineWaveform("wave_err", pinsDighb);
	DSP.SetPoints("wave_err", 1024);
	DSP.SetSampleRate("wave_err", 125e6);
	DSP.SetLoopCount("wave_err", UM(2,2));
	DSP.Select("wave_err", pinsDighb);
	DSP.Prepare();
	FloatM1D myData( 128 );
	DSP.ReadWaveform( "wave_err", pin1, myData, (FloatM1D)(UTL_VOID) );
	DSP.ReadWaveform( "no_wave", pin1, myData, (FloatM1D)(UTL_VOID) );
	FloatM1D myData2( 1024 * 3 );
	DSP.ReadWaveform( "wave_err", pin1, 2049, 10, myData2, (FloatM1D)(UTL_VOID) );
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CACHE AFTER INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_CACHE_AFTER_INITIALIZE_AT_END
TEST(CacheAfterInitializeAtEnd)
{
	PrintTestName("Cache After Initialize at End");

	// initialize
	DSP.Initialize(pinsDighb);

	// check cache
	CHECK_EQUAL( M1D(0.0), 										DSP.GetCarrier(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO), 		DSP.GetClockReference(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL), 	DSP.GetClockSource(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT), 			DSP.GetConfiguration(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX2));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX3));
	CHECK_EQUAL( EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE), 			DSP.GetConnectMode(pinsDighb, DSP_TO_COAX4));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetConnectState(pinsDighb, DSP_TO_COAX1));
	CHECK_EQUAL( UM1D(1), 										DSP.GetDecimationRatio(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetDownconversionMode(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetDUTImpedance(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_FUNCTION>(DSP_FUNCTION_AC), 			DSP.GetFunction(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetIF(pinsDighb));
	CHECK_EQUAL( UTL_FAIL_VALUE, 								DSP.GetInvalidMeasureValue(pinsDighb));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetLOFrequency(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetLowPrecisionMode(pinsDighb));
	CHECK_EQUAL( M1D(false), 									DSP.GetLowSamplingMode(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HS), 		DSP.GetResolution(pinsDighb));
	CHECK_EQUAL( M1D(""), 										DSP.GetSelectedPatternNames(pinsDighb));
	CHECK_EQUAL( 1.0, 											DSP.GetTimeout());
	CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_OFF), 				DSP.GetTriggerConnectState(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( M1D(0.0), 										DSP.GetTriggerDelay(pinsDighb));
	CHECK_EQUAL( EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING), 	DSP.GetTriggerEvent(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(pinsDighb, DSP_TRIGGER_START));
	CHECK_EQUAL( M1D(""), 										DSP.GetTriggerSyncRef(pinsDighb, DSP_TRIGGER_START));
	//CHECK( DSP.GetWaveformNames(pin1));

    UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvDighb, &pinsDighb);
	utl_IPinML 			internalPins = UTL_GetInternalPinML( pinsDighb );
    IntM1D				ivalue( internalPins.GetNumPins() );
    FloatM1D			value( internalPins.GetNumPins() );
    UnsignedM1D			uvalue( internalPins.GetNumPins() );
    StringM1D			svalue( internalPins.GetNumPins() );
    BoolM1D				bvalue( internalPins.GetNumPins() );

    dspPM->GetProperty( UTL_DSP_PR_SAMPLE_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Sample Rate      : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(200.0e6), value );
    dspPM->GetProperty( UTL_DSP_PR_CONVERTER_RATE, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Converter Rate   : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(200.0e6), 	value );
    dspPM->GetProperty( UTL_DSP_PR_FILTER_FREQUENCY, internalPins, value );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Filter Frequency : " << value << std::endl;
#endif
	CHECK_EQUAL( M1D(0.0), 		value );
    dspPM->GetProperty( UTL_DSP_PR_LOOP_COUNT, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Loop Count       : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_POINTS, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Data Points      : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_UTP_AVERAGES, internalPins, uvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Averages     : " << uvalue << std::endl;
#endif
	CHECK_EQUAL( UM1D(1), 		uvalue );
    dspPM->GetProperty( UTL_DSP_PR_ENABLE_UTP_SYNC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  UTP Sync         : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_SYNCHRONIZE_DDC, internalPins, bvalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Synchronize DDC  : " << bvalue << std::endl;
#endif
	CHECK_EQUAL( M1D(false), 	bvalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCREF_START, internalPins, svalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Ref Start : " << svalue << std::endl;
#endif
	CHECK_EQUAL( M1D(""), 		svalue );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_SYNCLINE_START, internalPins, ivalue );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Trigger Sync Line      : " << ivalue << std::endl;
#endif
	CHECK_EQUAL( M1D(-1), 		ivalue );

    DSPFilterTypeM1D	expectedfilter( internalPins.GetNumPins(), DSP_FILTER_BYPASS );
    DSPFilterTypeM1D	dspfilter( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_FILTER, internalPins, dspfilter );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  DSP Filter       : " << dspfilter << std::endl;
#endif
	CHECK_EQUAL( expectedfilter, 	dspfilter );

    ConnectStateM1D	expectedconn( internalPins.GetNumPins(), CONNECT_OFF );
    ConnectStateM1D	connectstate( internalPins.GetNumPins() );
    dspPM->GetProperty( UTL_DSP_PR_TRIGGER_STATUS_START, internalPins, connectstate );
#ifdef	SHOW_VALUES
	std::cout << "\t #####  Connect State    : " << connectstate << std::endl;
#endif
	CHECK_EQUAL( expectedconn, 	connectstate );

}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLOCK_PARAMS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_CLOCK_PARAMS
TEST(ClockParams)
{
  // display test
  PrintTestName("ClockParams");

  UTL_DRIVER_MANAGER   *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DRIVER           *pUD  = pUDM->GetDriver("dighb");
  UTL_PROPERTY_MANAGER *pUPM = pUD->GetPropertyManager();

  {
    // Invalid Clock Params #1
    FloatS    sampleRate (100000000); // invalid
    UnsignedS decimationRatio(1);
    UnsignedS samples(1);
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    pUPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinsDighb, st);

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    // Invalid Clock Params #2
    FloatS    sampleRate (4400000001); // invalid
    UnsignedS decimationRatio(UTL_VOID);
    UnsignedS samples(1);
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    pUPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinsDighb, st);

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    // Invalid Clock Params #3
    FloatS    sampleRate (UTL_VOID); // invalid
    UnsignedS decimationRatio(UTL_VOID);
    UnsignedS samples(1);
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    pUPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinsDighb, st);

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    // Invalid Clock Params #4
    FloatS    sampleRate (200000000);
    UnsignedS decimationRatio(UTL_VOID);
    UnsignedS samples(UTL_VOID); // invalid
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    pUPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinsDighb, st);

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    // Valid Clock Params real
    FloatS    sampleRate (200000000); // min
    UnsignedS decimationRatio(UTL_VOID);
    UnsignedS samples(1);
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    pUPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinsDighb, st);

    CHECK_EQUAL(sampleRate, st.ComputedSampleRate);
    CHECK_EQUAL(sampleRate, st.ComputedConverterRate);
    CHECK_EQUAL(1,          st.ComputedDecimationRatio);
    CHECK_EQUAL(1,          st.ComputedModulo);
  }

  {
    // Valid Clock Params complex
    FloatS    sampleRate (400000000); // max
    UnsignedS decimationRatio(2);
    UnsignedS samples(1);
    bool      isDdc(true);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    pUPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinsDighb, st);

    CHECK_EQUAL(sampleRate/decimationRatio, st.ComputedSampleRate);
    CHECK_EQUAL(sampleRate,                 st.ComputedConverterRate);
    CHECK_EQUAL(decimationRatio,            st.ComputedDecimationRatio);
    CHECK_EQUAL(1,                          st.ComputedModulo);
  }
}
#endif


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TUNING_WORD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DIGHB_TEST_TUNING_WORD
TEST(TuningWord)
{
  // display test
  PrintTestName("TuningWord");

  double freqs[] = {0.0, 45.0e6, 90.0e6};
  unsigned64 tws[] = {7009386627072, 68582037782528, 130429566844928};
  int numFreqs = sizeof(freqs)/sizeof(double);
  unsigned64 tw(0);
  unsigned dummyAvgs(0);
  std::vector<double> dummyFirFilters;

  // Test a few frequencies
  for (int i = 0; i < numFreqs; i++)
  {
    dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_GET_FTW_TASK, tw, freqs[i], dummyAvgs, dummyFirFilters));
    CHECK_EQUAL(tws[i], tw);

    // write the value
    dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, tw, dummyAvgs, dummyFirFilters));
  }

  // Negative test for write
  tw = 0x123456789012345; // over 14 bits
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, tw, dummyAvgs, dummyFirFilters));

  // enable
  unsigned64 dummyTW = 0;
  unsigned points(32*1024*1024); // 32 MS max for ddc
  unsigned utpAvgs(10);
  unsigned loops(20);
  unsigned maxUtpAvgs(0);
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, dummyFirFilters));
  CHECK_EQUAL(utpAvgs, maxUtpAvgs);

  // Negative test for enable
  points = (32*1024*1024) + 1; // 32M + 1  should give error
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, dummyFirFilters));

  points = (32*1024*1024);
  utpAvgs = 1024 + 1; // 1024 + 1 should error
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, dummyFirFilters));

  points = (32*1024*1024);
  utpAvgs = 1024;
  loops = 0xFFFF + 1; // 64K + 1 should error
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, dummyFirFilters));

  points = (32*1024*1024);
  utpAvgs = 0xFFFF;
  loops = 0xFFFF;
  // invalid task should error
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_TASK_ENUM(-1), dummyTW, points, utpAvgs, loops, maxUtpAvgs, dummyFirFilters));

  //disable (NOP)
  dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinsDighb, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters));

}
#endif
