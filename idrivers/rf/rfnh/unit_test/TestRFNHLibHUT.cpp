//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRFNHLibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-30 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <math.h>
#include <utl_PinML.h>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

//
//#include "../rf32_math.h"

//#define ENABLE_BREAKPOINTS
//#define TEST_SETUP_HUT
//#define TEST_SCALAR_MEASURE
//#define TEST_MODULATION

#define TEST_SOURCE
#define TEST_MEASURE
#define TEST_LOOPBACK
#define TEST_SPR152603
#define TEST_MOD_CALFACTORS
#define TEST_TRIGGERED_MEASURE
#define TEST_TRIGGER_MSR_AND_SRC
#define TEST_TRIGGERED_MSR

#ifdef ENABLE_BREAKPOINTS
extern void EV_BreakPoint(const char *str);
#else
#define EV_BreakPoint(str) 
#endif

/*
extern FloatS3D multiply2by2Matrix (FloatS3D matrix1, FloatS3D matrix2);
extern FloatS3D RF32_MATH::inverse2by2Matrix (FloatS3D matrix);
extern FloatS3D convert2by2StoTmatrix (FloatS3D matrix);
extern FloatS3D convert2by2TtoSmatrix (FloatS3D matrix);
*/
namespace RF32_Matrix_Math
{

} //namespace RF32_Matrix_Math

//bool AutoCalLoadboardOpened = false;

#ifdef TEST_SETUP_HUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Open loadboard
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupHUT)
{
    // display test
    printf("##### Setup for HUT  ##############################################\n");

    SetUnitTestCheckAdvisory(true);

    // prepare sync table
    CHECK(PrepSyncTable("MySyncTable"));

    //  AutoCalLoadboardOpened = false;

    //Turn on RF32 LoadBoard Power
    PinM DutPowerPin;
    DutPowerPin = "SDUP48V1";
    if (DutPowerPin.Valid())  
    {
        SYS.EnableDUTPower(DutPowerPin);
    }
    DutPowerPin = "SDUP15V1";
    if (DutPowerPin.Valid()) 
    {
        SYS.EnableDUTPower(DutPowerPin); 
    }
    DutPowerPin = "SDUP5V1";
    if (DutPowerPin.Valid())
    {
        SYS.EnableDUTPower(DutPowerPin);
        cout << "waiting 20 seconds for LoadBoard to power up ...." << endl;
        TIME.Wait(20.0);
    }

    #if 0
      // open autocal LB
      RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
      if (lbType == RF_AUTOCAL_NONE)
      {
          printf("-------------------------------------------------------\n");
          printf("-----                                             -----\n");
          printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN RF32 HUT -----\n");
          printf("-----                                             -----\n");
          printf("-------------------------------------------------------\n");
      }
      else
      {
          // open loadboard
          RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
          CHECK(LBStatus == RF_AUTOCAL_OK);

          AutoCalLoadboardOpened = true;
          cout << endl;
      }
    #endif

}
#endif 

void NHSetMeasure(  PinM            msrPin, 
                    RFMeasureModeS  mode, 
                    FloatM          maxLevel, 
                    FloatM          freq, 
                    FloatM          resBand, 
                    UnsignedS       averages, 
                    RFAverageModeS  avgMode, 
                    RFSyncModeS     syncMode,
                    BoolS           lowP)
{
    //*** RF Source to Measure CW Loopback
    IntS ARY_SZ = (1024*32);
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5 * MATH.Abs(loOffset);
    FloatS dig_filter=100e6;

    RF.SetMeasureUser( msrPin, mode, maxLevel, freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, syncMode);

    if(lowP)
        RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_LOW_PRECISION, averages, avgMode, 1, false);
    else
        RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, averages, avgMode, 1, false);
}

FloatM NHReadPower(PinM MsrPin)
{
    //*** RF Source to Measure CW Loopback
    IntS ARY_SZ = (1024*32);
    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);
    FloatM rf_msr_cf;
    FloatM power;

    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
	//printf("   loOffset: %.2f\n", loOffset.GetScalarValue());
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
	//printf("   if_bin: %d\n", if_bin.GetScalarValue());
    FloatM1D spectrum(rdData.GetSize()/2+1);

    RF.ReadCalFactorsRF(MsrPin , rf_msr_cf);
	//printf("rf_msr_cf: "); rf_msr_cf[SITE_1].Print();
    RF.ReadTimeDomain  (MsrPin , RF_DATA_RAW, rdData, simData );

    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50.0 ) + rf_msr_cf;

	//for (int i=if_bin-10; i<if_bin+10; i++)
	//{
	//	printf("bin %d: ",i); spectrum[i][SITE_1].Print();
	//}

    power = spectrum [if_bin];
	//printf("Power in bin: "); power[SITE_1].Print();
    return power;
}

IntM NHReadMaxScaled(PinM MsrPin, IntS ScaleFactor)
{
    //*** RF Source to Measure CW Loopback
    IntS ARY_SZ = (1024*32);
    IntM1D rdData(ARY_SZ);
    IntM1D simData(ARY_SZ);
    IntM maxValue;

    RF.ReadTimeDomain  (MsrPin , rdData, simData, ScaleFactor );
    maxValue = MATH.Max(rdData);
    return maxValue;
}

FloatM MeasurePower(PinM MsrPin, FloatS test_level, FloatS test_freq)
{
    //*** RF Source to Measure CW Loopback
    IntS ARY_SZ = (1024*32);
    IntS UTP_AVGS = 128;
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5 * MATH.Abs(loOffset);
    FloatS dig_filter=100e6;
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);
    FloatM rf_msr_cf;
    FloatM1D spectrum(rdData.GetSize()/2+1);
    BoolM rf_wait;
    FloatM power;

    RF.DefineSetup ( "CW_LOOPBACK" , MsrPin, RF_MEASURE);
    RF.ResolveSetup( "CW_LOOPBACK" );

    RF.SelectSetup ( "CW_LOOPBACK" );

    RF.SetMeasureUser( MsrPin, RF_SCALAR, test_level, test_freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_ASYNCHRONOUS);

    RF.SetDigitizer  ( MsrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, UTP_AVGS, RF_AVERAGE_UTP, 1, false);

    RF.ReadCalFactorsRF(MsrPin, rf_msr_cf);
    RF.Prepare(); 

    RF.SetTimeout( 500e-3 );
    RF.StartMeasure(MsrPin);
    BoolM rf_tmout = RF.Wait( MsrPin );
    if(false != rf_tmout) printf("************ Timeout Error in MeasurePower ************\n");
    

    RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50.0 ) + rf_msr_cf;

    power = spectrum [if_bin];

	RF.DeleteSetup("CW_LOOPBACK");

    return power;
}

#ifdef TEST_SOURCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Source
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
  // display test
  printf("##### Source ######################################################\n");

	// local data
	double level = -10.0;
	double frequency = 1.5e9;
	FloatM power;
	double error = 3.0;

	// create pins
	printf("----- Creating RF Pins -----------------------------------------------\n");
	PinM p1 = "RFNH_1";
	CHECK(p1.Valid());
	if (!p1.Valid())
		return;

	PinM p2 = "RFNH_2";
	CHECK(p2.Valid());
    
	PinM p3 = "RFNH_3";
	CHECK(p3.Valid());

	PinM p4 = "RFNH_4";
	CHECK(p4.Valid());

	PinML p13 = p1 + p3;
	CHECK(p13.Valid());

	PinML p24 = p2 + p4;
	CHECK(p24.Valid());

	PinML p1234 = p1 + p2 + p3 + p4;
	CHECK(p1234.Valid());

    //EV_BreakPoint("Creating RF Pins SubTest Complete\n");
    RF.Initialize();

	// 1 tone 1 port
	printf("----- 1 tone 1 port -----------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(p1, level, frequency);
    power = MeasurePower(p2, level, frequency);
	CHECK_CLOSE(level, power, error);

    //EV_BreakPoint("1 tone 1 port SubTest Complete\n");

	// 1 tone 1 port high snr
	printf("----- 1 tone 1 port high snr --------------------------------------\n");
	RF.SetSource(p1, level, frequency, RF_PERFORMANCE_HIGH_SNR);
    power = MeasurePower(p2, level, frequency);
	CHECK_CLOSE(level, power, error);

    //EV_BreakPoint("1 tone 1 port high snr SubTest Complete\n");

	// 1 tone 1 port interpolated
	printf("----- 1 tone 1 port interpolated ----------------------------------\n");
	RF.SetSource(p1, level, frequency+10e6, RF_PERFORMANCE_HIGH_LINEARITY);
    power = MeasurePower(p2, level, frequency+10e6);
	CHECK_CLOSE(level, power, error);

    //EV_BreakPoint("1 tone 1 port interpolated SubTest Complete\n");

	// 1 tone 2 ports
	printf("----- 1 tone 2 ports ----------------------------------------------\n");
	RF.DefineSetup("setup", p13, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(p13, level, frequency);
	for (short i = 0 ; i < 2 ; i++)
	{
        power = MeasurePower(p24[i], level, frequency);
		CHECK_CLOSE(level, power, error);
	}

    //EV_BreakPoint("1 tone 2 ports SubTest Complete\n");

	// level offset
	printf("----- Level offset ------------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSourceLevelOffset(p1, 1.0);
	RF.SetSource(p1, level, frequency);

    power = MeasurePower(p2, level, frequency);
	CHECK_CLOSE(level-1.0, power, error);
	RF.SetSourceLevelOffset(p1, 0.0);

    //EV_BreakPoint("Level offset SubTest Complete\n");

	// clean up
	RF.DeleteSetup("setup");
}
#endif

#ifdef TEST_MEASURE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Measure)
{
    // display test
    printf("##### Measure #####################################################\n");

    // local data
    double level = -10.0;
    double frequency = 1.5e9;
    FloatM power;
    double error = 3.0;

	// create pins
	printf("----- Creating RF Pins -----------------------------------------------\n");
	PinM p1 = "RFNH_1";
	CHECK(p1.Valid());
	if (!p1.Valid())
		return;

	PinM p2 = "RFNH_2";
	CHECK(p2.Valid());
    
	PinM p3 = "RFNH_3";
	CHECK(p3.Valid());

	PinM p4 = "RFNH_4";
	CHECK(p4.Valid());

	PinML p13 = p1 + p3;
	CHECK(p13.Valid());

	PinML p24 = p2 + p4;
	CHECK(p24.Valid());

	PinML p1234 = p1 + p2 + p3 + p4;
	CHECK(p1234.Valid());

    //EV_BreakPoint("Creating RF Pins SubTest Complete\n");
    printf("  SetMeasureUser SubTest \n");

    // test measure with utp averaging
    printf("----- -10dBm/1.5GHz/1kHz/16 utp -------------------------------------\n");

    RF.DefineSetup("setup", p1, RF_SOURCE_CW);
    RF.ResolveSetup("setup");
    RF.SetSource(p1, level, frequency);
    TIME.Wait(0.1);

    power = MeasurePower(p2, level, frequency);
	CHECK_CLOSE(level, power, error);
    //EV_BreakPoint("SetMeasureUser SubTest Complete\n");
	RF.DeleteSetup("setup");

    RF.DefineSetup("setup", p1, RF_SOURCE_CW);
    RF.DefineSetup("setup", p2, RF_MEASURE);
    RF.ResolveSetup("setup");
    RF.SelectSetup ("setup");
    RF.SetSource(p1, level, frequency);

    printf("  SetMeasure SubTest \n");
    printf("----- -10dBm/1.5GHz/1kHz/16 utp -------------------------------------\n");
    #ifdef USE_RF_SET_MEASURE
        RF.SetMeasure(p2, RF_SCALAR, level, frequency, 1e3, 16, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
    #else
        NHSetMeasure(p2, RF_SCALAR, level, frequency, 1e3, 16, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false);
    #endif
    RF.Prepare();
    TIME.Wait(0.1);

    RF.StartMeasure(p2);
    RF.SetTimeout( 100e-3 );
    BoolM rf_timeout = RF.Wait( p2 );
    CHECK(false == rf_timeout);
    power = NHReadPower(p2);
    CHECK_CLOSE(level, power, error);
    //EV_BreakPoint("SetMeasure SubTest Complete\n");
	RF.DeleteSetup("setup");

    // test measure with 0Hz bandwidth
    RF.DefineSetup("setup", p1, RF_SOURCE_CW);
    RF.DefineSetup("setup", p2, RF_MEASURE);
    RF.ResolveSetup("setup");
    RF.SelectSetup ("setup");
    printf("----- -10dBm/1.5GHz/0Hz/512 utp -------------------------------------\n");
    RF.SetSource(p1, level, frequency);
    #ifdef USE_RF_SET_MEASURE
        RF.SetMeasure(p2, RF_SCALAR, level, frequency, 0.0, 512, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
    #else
        NHSetMeasure(p2, RF_SCALAR, level, frequency, 0.0, 512, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false);
    #endif
    RF.Prepare();
    RF.SetTimeout( 3200e-3 );
    RF.StartMeasure(p2);
    rf_timeout = RF.Wait( p2 );
    CHECK(false == rf_timeout);
    power = NHReadPower(p2);
    CHECK_CLOSE(level, power, error);
    //EV_BreakPoint("-10dBm/1.5GHz/0Hz/512 utp SubTest Complete\n");

    // clean up
    RF.DeleteSetup("setup");
}
#endif

#ifdef TEST_SCALAR_MEASURE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Scalar Measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ScalarMeasure)
{
	PinM spins = "RFNH_1";
	PinM mpins = "RFNH_2";

    // display test
    printf("##### Scalar Measure #####################################################\n");

	struct TEST
	{
		double band;
		uint32_t avgs;
		bool utp;
		double offset;
		double rate;
		uint32_t samples;
		bool snr;
		bool async;
		double diplexer;
		double filter;
		string title;
	}
	test[] = 
	{
	//     band avgs    utp    offset       rate   samp    snr  async    dip   flt  title
		{  1e3,  16,  true,      0.0,       0.0,     0, false, false,   7e6,  1e6, "----- 1kHz utp ----------------------------------------------------"}, // SetMeasure
		{  0.0,  16,  true,      0.0,       0.0,     0, false, false,   7e6,  1e6, "----- 0Hz utp -----------------------------------------------------"}, // SetMeasure
		{  1e3,  16,  true,  1.101e6,   4.096e6,  4096, false, false,   7e6,  1e6, "----- 1kHz utp (user) ---------------------------------------------"}, // SetMeasureUser/SetDigitizer
		{  0.0,  16,  true,  1.101e6,  3.5232e6,    16, false, false,   7e6,  1e6, "----- 0Hz utp (user) ----------------------------------------------"}, // SetMeasureUser/SetDigitizer
		{  1e3,  16,  true,  1.101e6,   4.096e6,  4096,  true, false,   7e6,  1e6, "----- 1kHz utp high snr (user) ------------------------------------"}, // SetMeasureUser/SetDigitizer
		{  0.0,  16,  true,  1.101e6,  3.5232e6,    16,  true, false,   7e6,  1e6, "----- 0Hz utp high snr (user) -------------------------------------"}, // SetMeasureUser/SetDigitizer
		{  1e3,  16,  true,  1.101e6,  65.536e6, 65536, false, false,   7e6,  1e6, "----- 1kHz utp 64msps (user) --------------------------------------"}, // SetMeasureUser/SetDigitizer
		{  1e3,   1,  true,      0.0,       0.0,    0,  false,  true,   7e6,  1e6, "----- 1kHz async --------------------------------------------------"}, // SetMeasure
	};

	// setup
	RF.DefineSetup("setup", spins, RF_SOURCE_CW);
	RF.DefineSetup("setup", mpins, RF_MEASURE);
	RF.ResolveSetup("setup");

	// source
	double level = -10.0;
	double frequency = 1.5e9;
	RF.SetSource(spins, level, frequency);

	// loop tests
	unsigned short tests = sizeof(test) / sizeof(TEST);
	double error = 1.0;
	for (unsigned short t = 0 ; t < tests; t++)
	{
		// title
		cout << test[t].title << endl;

		// measure
		if (test[t].offset == 0.0)
        {
            #ifdef USE_RF_SET_MEASURE
                RF.SetMeasure(mpins, RF_SCALAR, level, frequency, test[t].band, test[t].avgs, RF_AVERAGE_UTP, 
                                        test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
            #else
                NHSetMeasure (mpins, RF_SCALAR, level, frequency, test[t].band, test[t].avgs, RF_AVERAGE_UTP, 
                                        test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS, false);
            #endif
        }
		else
		{
			if (test[t].band > 0.0)
				RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, RF_AVERAGE_UTP, 1, false);
			else
			    RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, RF_AVERAGE_UTP, 1, test[t].offset, RF_IF_FREQUENCY, FloatS(0.0));
			
            RF.SetMeasureUser(mpins, RF_SCALAR, level, frequency, test[t].offset, test[t].filter == 1e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS, test[t].filter, test[t].diplexer, 
												test[t].snr ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY, test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
		}

		// capture
		RF.Prepare();
		RF.StartMeasure(mpins);

		// read
		FloatM1D tr; RF.ReadTimeDomain(mpins, RF_DATA_RAW, tr, UTL_VOID);
//		FloatM1D trs; RF.ReadTimeDomain(mpins, 2, 3, RF_DATA_RAW, trs, UTL_VOID);
		FloatM1D tc; RF.ReadTimeDomain(mpins, RF_DATA_CALIBRATED, tc, UTL_VOID);

		// checks
		uint32_t bin;
		uint32_t samples;
		double rfg;
		double ifg;
		double rfc;
        
        // these need to be calculated values not hard coded
        double target_tr=-70.0; 
        double target_tc=3.0;

		// bin
		bin= RF.GetMeasureBin(mpins)[SITE_1];
		samples = RF.GetMeasureSamples(mpins)[SITE_1];

		// calfactors
		FloatM rfcm;
		RF.ReadCalFactorsRF(mpins, rfcm);
		rfc= rfcm[SITE_1];
		rfg= RF.GetMeasureRFGain(mpins)[SITE_1];
		ifg= RF.GetMeasureIFGain(mpins)[SITE_1];

		// checks
        //Power Raw
//		FloatS ptr = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
//		CHECK_CLOSE(target_tr, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);

        printf("       Power Check Raw\n");
        FloatM1D spectrum_tr(tr.GetSize()/2+1);
        spectrum_tr = MATH.Sqrt((MATH.PowerFFT(tr)+1e-18)/2.0);
        spectrum_tr = CONV.VoltsTodBm( spectrum_tr, 50.0 ) + rfc;
        FloatM power_tr;
        power_tr = spectrum_tr [bin];
        CHECK_CLOSE(level, power_tr, error);

        //Power calibrated
//		FloatS ptc = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
//		CHECK_CLOSE(target_tc, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

        printf("       Power Check Calibrated\n");
        FloatM1D spectrum_tc(tc.GetSize()/2+1);
        spectrum_tc = MATH.Sqrt((MATH.PowerFFT(tc)+1e-18)/2.0);
        spectrum_tc = CONV.VoltsTodBm( spectrum_tc, 50.0 );
        FloatM power_tc;
        power_tc = spectrum_tc [bin];
        CHECK_CLOSE(level, power_tc, error);

        //Power sliced?
//		CHECK(trs[SITE_1][i], tr[SITE_1][i].Slice(2*(test[t].band==0.0?2:1), (2+3)*(test[t].band==0.0?2:1)-1));
        
//        EV_BreakPoint(test[t].title.c_str());
	} // for tests
}
#endif

#ifdef TEST_MODULATION
//--------------------------------------------------------------------------------------------------
// Modulation
//--------------------------------------------------------------------------------------------------
TEST(Modulation)
{
  // display test
  printf("##### Modulation ##################################################\n");

  // create pins
  PinML spins = "RFNH_1";
  PinML mpins = "RFNH_2";

  // define setup
  RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
  RF.DefineSetup("setup", mpins, RF_MEASURE);
  RF.ResolveSetup("setup");

  // setup awg
  RF.DefineSineWaveform("wave", spins, 10.0e3, 1e6, 0.0,           RF_MODULATION_I, RF_TONE_1);
  RF.DefineSineWaveform("wave", spins, 10.0e3, 1e6, 3.1415926/2.0, RF_MODULATION_Q, RF_TONE_1);
  RF.LoadWaveform      ("wave", RF_TONE_1);
  RF.SelectWaveform    ("wave", spins, RF_MODULATION_I_Q, RF_TONE_1 );
  RF.ConnectAWG        (spins, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare           ();
  RF.StartAWG          (spins, RF_MODULATION_I_Q);

  RF.SelectSetup("setup");
  RF.EnableModulation(spins);
  RF.SetSource(spins, 0.0, 1e9);
  
  // setup measure
  RF.SetMeasureUser (mpins, RF_SCALAR, 0.0, 1.5e9, 30e3, RF_FILTER_LOW_PASS, 40 MHz, 50 MHz );
  RF.SetDigitizer   (mpins, 80 MHz, 1048*64, 40 MHz, RF_LOW_PRECISION, 1, RF_AVERAGE_UTP, 1, false); 

  // measure
  RF.Prepare();
  TIME.Wait(0.1);
  RF.StartMeasure(mpins);
  TIME.Wait(0.1);

//  FloatM2D logdbm;
//  RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, logdbm, UTL_VOID);
//  logdbm.Print();

  int Ubin = (int)((30e3 - 10e3)/(80e6/(1048*64)));


//  FloatS1D    logdbmS1D = logdbm[SITE_1][0];
  UnsignedM1D bin       = RF.GetMeasureBin(mpins);

//  FloatS      max       = MATH.Max(logdbmS1D);
//  FloatS      min       = MATH.Min(logdbmS1D);
  
//  cout << "logdbmS1D[" << bin << "] : " << logdbmS1D[bin[SITE_1][0]] << endl;
//  cout << "max : " << max << endl;
//  cout << "min : " << min << endl;
  
  RF.StopAWG      (spins, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

  RF.DeleteSetup("setup");
//  EV_BreakPoint("Modulation test complete");
}
#endif

#ifdef TEST_LOOPBACK
//--------------------------------------------------------------------------------------------------
// Loopback
//--------------------------------------------------------------------------------------------------
TEST(Loopback)
{
	// display test
	printf("##### Loopback ####################################################\n");

	// test data structure
	struct TEST
	{
		unsigned short  port;
		double          level;
		double          frequency;
		double          band;
		unsigned short  averages;
		double          power;
		double          noise;
	}
  test[] = { {  1, -20.0, 2.5e9, 100e0, 1, -20.0, -40.0 },
             {  3, -10.0, 1.5e9,   3e3, 1, -10.0, -40.0 },
	};               

	// loop tests
	for (short i = 0 ; i < (sizeof(test) / sizeof(TEST)) ; i++)
	{
		// create pins
		char s[8];
		snprintf(s, sizeof(s), "RFNH_%d", test[i].port);
		PinM spin = s;
		snprintf(s, sizeof(s), "RFNH_%d", (test[i].port+1));
		PinM mpin = s;

		// define setup
		RF.DefineSetup("setup", spin, RF_SOURCE_CW);
		RF.DefineSetup("setup", mpin, RF_MEASURE);
		RF.ResolveSetup("setup");

		// setup source
		RF.SetSource(spin, test[i].level, test[i].frequency);
		TIME.Wait(0.05);

		FloatM power;

		// setup and run measure
        #ifdef USE_RF_SET_MEASURE
            RF.SetMeasure(mpin, RF_SCALAR, test[i].level, test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP, 
                                    RF_SYNC_MODE_SYNCHRONOUS);
        #else
            NHSetMeasure (mpin, RF_SCALAR, test[i].level, test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP, 
                                    RF_SYNC_MODE_SYNCHRONOUS, false);
        #endif

		RF.Prepare();
		TIME.Wait(0.1);
		RF.StartMeasure(mpin);
		TIME.Wait(0.1);

		// read power
        power = NHReadPower(mpin);
		CHECK_CLOSE(test[i].power, power[SITE_1], fabs(test[i].power*0.3));
        //EV_BreakPoint("Loopback subtest complete");
	}

	RF.DeleteSetup("setup");

}
#endif

#ifdef TEST_SPR152603
//--------------------------------------------------------------------------------------------------
// SPR 152603 - Scaling parameter for ReadTimeDomain
//--------------------------------------------------------------------------------------------------
TEST(SPR152603)
{
	// display test
	printf("##### SPR152603 ####################################################\n");

	// test data structure
    int  expectedMax = 3325000;
    
    BoolM   rf_tmout;
	IntM    rmsPower;
	IntM    max;
    FloatM  power;
    double level = -10.0;
    double frequency = 1.5e9;
    double error = 3.0;
    
	// create pins
	PinM p1 = "RFNH_1";
	CHECK(p1.Valid());

	PinM p2 = "RFNH_2";
	CHECK(p2.Valid());
        
	PinM p3 = "RFNH_3";
	CHECK(p3.Valid());

	PinM p4 = "RFNH_4";
	CHECK(p4.Valid());
        
    printf("  Checking Power with SetMeasureUser \n");
	// define setup
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");

	// setup source
	RF.SetSource(p1, level, frequency);
    power = MeasurePower(p2, level, frequency);
	CHECK_CLOSE(level, power, error);
	RF.DeleteSetup("setup");

    printf("  High Precision Sub-test\n");
    for(int i=0; i<4; i++)
    {
        printf("  Checking Power with RF.ReadTimeDomain() and scale factor %d\n", i);
        RF.DefineSetup("setup", p1, RF_SOURCE_CW);
        RF.DefineSetup("setup", p2, RF_MEASURE);
        RF.ResolveSetup("setup");
        RF.SelectSetup ("setup");
        RF.SetSource(p1, level, frequency);

		// setup and run measure
        #ifdef USE_RF_SET_MEASURE
            RF.SetMeasure(p2, RF_SCALAR, level, frequency, 1e3, 16, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
        #else
            NHSetMeasure(p2, RF_SCALAR, level, frequency, 1e3, 16, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false);
        #endif

		RF.Prepare();
        RF.SetTimeout(100e-3);
		RF.StartMeasure(p2);
        rf_tmout = RF.Wait( p2 );
        CHECK(false == rf_tmout);

        // read max
        max = NHReadMaxScaled(p2, i);
        error = (expectedMax>>i) * 0.3;
		CHECK_CLOSE((expectedMax>>i), max, error);

    	RF.DeleteSetup("setup");
    }

    // Check low precision mode
    printf("  Low Precision Sub-test Chan 2 dig\n");
    expectedMax = 13000;
    for(int i=0; i<4; i++)
    {
        printf("  Checking Power with RF.ReadTimeDomain() and scale factor %d\n", i);
        RF.DefineSetup("setup", p1, RF_SOURCE_CW);
        RF.DefineSetup("setup", p2, RF_MEASURE);
        RF.ResolveSetup("setup");
        RF.SelectSetup ("setup");
        RF.SetSource(p1, level, frequency);

		// setup and run measure
        NHSetMeasure(p2, RF_SCALAR, level, frequency, 1e3, 1, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, true);
        
		RF.Prepare();
        RF.SetTimeout(100e-3);
		RF.StartMeasure(p2);
        rf_tmout = RF.Wait( p2 );
        CHECK(false == rf_tmout);

        // read max
        max = NHReadMaxScaled(p2, i);
        error = (expectedMax>>i) * 0.3;
		CHECK_CLOSE((expectedMax>>i), max, error);

    	RF.DeleteSetup("setup");
    }

    printf("  Low Precision Sub-test Chan 1 dig\n");
    for(int i=0; i<4; i++)
    {
        printf("  Checking Power with RF.ReadTimeDomain() and scale factor %d\n", i);
        RF.DefineSetup("setup", p2, RF_SOURCE_CW);
        RF.DefineSetup("setup", p1, RF_MEASURE);
        RF.ResolveSetup("setup");
        RF.SelectSetup ("setup");
        RF.SetSource(p2, level, frequency);

		// setup and run measure
        NHSetMeasure(p1, RF_SCALAR, level, frequency, 1e3, 1, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, true);
        
		RF.Prepare();
        RF.SetTimeout(100e-3);
		RF.StartMeasure(p1);
        rf_tmout = RF.Wait( p1 );
        CHECK(false == rf_tmout);

        // read max
        max = NHReadMaxScaled(p1, i);
        error = (expectedMax>>i) * 0.3;
		CHECK_CLOSE((expectedMax>>i), max, error);

    	RF.DeleteSetup("setup");
    }
}
#endif

#ifdef TEST_MOD_CALFACTORS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Modulation Cal Factors
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ModulationCalFactors)
{
    // display test
    printf("##### Modulation CalFactors #######################################\n");

    // create pins
    PinML spins = "RFNH_1";
    PinML mpins = "RFNH_3";

    // define setup
    RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
    RF.DefineSetup("setup", mpins, RF_MEASURE);
    RF.ResolveSetup("setup");

    // setup awg
    //  RF.DefineSineWaveform("wave", spins, FloatM(50e6), FloatM(1e6), FloatM(0.0), RFModulationModeS(RF_MODULATION_I_Q));
    FloatM1D  waveSourceData = MATH.SineBin(100, 0.6, 1);
    RF.DefineWaveform("wave", spins, 100e6, 50e6, RFModulationModeS(RF_MODULATION_I_Q));
    RF.LoadWaveform("wave", waveSourceData, waveSourceData, RF_TONE_1);
    RF.SelectWaveform("wave", spins, RFModulationModeS(RF_MODULATION_I_Q));
    RF.ConnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

    //EV_BreakPoint("before RF.Prepare()");

    FloatM1D nomAwgGainI  (spins.GetNumPins());
    FloatM1D nomAwgGainQ  (spins.GetNumPins());
    FloatM1D nomAwgOffsetI(spins.GetNumPins());
    FloatM1D nomAwgOffsetQ(spins.GetNumPins());
    FloatM1D calAwgGainI  (spins.GetNumPins());
    FloatM1D calAwgGainQ  (spins.GetNumPins());
    FloatM1D calAwgOffsetI(spins.GetNumPins());
    FloatM1D calAwgOffsetQ(spins.GetNumPins());

    // Read initial Gain and Offset
    nomAwgGainI = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
    nomAwgGainQ = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
    nomAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
    nomAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

    RF.SetSource(spins, 0.0, 1.5e9);
    RF.DisableModulation(spins);
    RF.Prepare();

    // Modulation Disabled - Modulation calfactors NOT applied here
    calAwgGainI   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
    calAwgGainQ   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
    calAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
    calAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

    CHECK_EQUAL(nomAwgGainI,   calAwgGainI  );
    CHECK_EQUAL(nomAwgGainQ,   calAwgGainQ  );
    CHECK_EQUAL(nomAwgOffsetI, calAwgOffsetI);
    CHECK_EQUAL(nomAwgOffsetQ, calAwgOffsetQ);

    RF.StartAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

    // setup source
    RF.EnableModulation(spins);

    // setup measure
    RF.SetMeasure(mpins, RF_SCALAR, 0.0, 1.5e9, 30e3, 1, RF_AVERAGE_UTP);

    // Read initial Gain and Offset
    nomAwgGainI = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
    nomAwgGainQ = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
    nomAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
    nomAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

    // measure
    RF.Prepare();

    // Modulation Enabled - Modulation calfactors are applied here
    calAwgGainI   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
    calAwgGainQ   = RF.GetAWGGain(spins, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
    calAwgOffsetI = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_I, RF_TONE_1);
    calAwgOffsetQ = RF.GetAWGCommonModeOffset(spins, RF_MODULATION_Q, RF_TONE_1);

    //Nighthawk doesn't apply calfactors to gain or offset, so they should not have changed
    CHECK_EQUAL(nomAwgGainI,   calAwgGainI  );
    CHECK_EQUAL(nomAwgGainQ,   calAwgGainQ  );
    CHECK_EQUAL(nomAwgOffsetI, calAwgOffsetI);
    CHECK_EQUAL(nomAwgOffsetQ, calAwgOffsetQ);

    //EV_BreakPoint("Mod Calfactors test complete\n");
    RF.DeleteSetup("setup");
}
#endif


#ifdef TEST_TRIGGERED_MEASURE
TEST(TriggeredMeasure)
{
    // display test
    printf("##### Triggered Measure ###########################################\n");

    // test data structure
    struct TEST
    {
      unsigned short  port;
      double          level;
      double          frequency;
      double          band;
      unsigned short  averages;
      double          power;
      double          noise;
    }
	test[] = 
	{ 
		{  1, -20.0, 2.5e9, 100e0, 1, -20.0, -40.0 },
        {  3, -10.0, 1.5e9,   3e3, 1, -10.0, -40.0 },
    };               

    // loop tests
    for (short i = 0 ; i < (sizeof(test) / sizeof(TEST)) ; i++)
    {
        // create pins
        char s[8];
        snprintf(s, sizeof(s), "RFNH_%d", test[i].port);
        PinM spin = s;
		//printf("Source Pin: %s\n",s);
        snprintf(s, sizeof(s), "RFNH_%d", test[i].port+1);
        PinM mpin = s;
		//printf("Measure Pin: %s\n",s);
        
        // define setup
        RF.DefineSetup("setup", spin, RF_SOURCE_CW);
        RF.DefineSetup("setup", mpin, RF_MEASURE);
        RF.ResolveSetup("setup");
	    RF.SelectSetup("setup");

        // setup source
        RF.SetSource(spin, test[i].level, test[i].frequency);
        TIME.Wait(0.05);
        
        FloatM power;
        
        // setup and run measure
        //RF.SetMeasure(mpins, RF_SCALAR, power[SITE_1], test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP);
        #ifdef USE_RF_SET_MEASURE
            RF.SetMeasure(mpin, RF_SCALAR, test[i].level, test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP, 
                                    RF_SYNC_MODE_SYNCHRONOUS);
        #else
            NHSetMeasure (mpin, RF_SCALAR, test[i].level, test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP, 
                                    RF_SYNC_MODE_SYNCHRONOUS, false);
        #endif
    
        // trigger connection management
        RF.ConnectDUTTrigger  (mpin,      DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR));
        RF.ConnectDUTTrigger  (spin,      DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR),DSP_TRIGGER_RISING,RF_MODULATION_I_Q,RF_TONE_1);

        RF.SetEnvelopeTriggerLevel(mpin, test[i].level-10, 50e9, DSPTriggerEventS(DSP_TRIGGER_RISING), true);
        
        RF.Prepare();
        TIME.Wait(0.1);
        
        RF.StartMeasure(mpin);
        TIME.Wait(0.1);
        
        // setup source
        RF.SetSource(spin, test[i].level, test[i].frequency);
        TIME.Wait(1);


        // read power
        power = NHReadPower(mpin);
        CHECK_CLOSE(test[i].power, power[SITE_1], fabs(test[i].power*0.3));
        
        // trigger connection management
        RF.DisconnectTrigger  (mpin, DSP_TRIGGER_START);

	    RF.DeleteSetup("setup");
    }
}
#endif


#ifdef TEST_TRIGGER_MSR_AND_SRC
TEST(TriggeredMeasureAndSource)
{
    // display test
    printf("##### Triggered Measure And Source ################################\n");

    // test data structure
    struct TEST
    {
      unsigned short  port;
      double          level;
      double          frequency;
      double          band;
      unsigned short  averages;
      double          power;
      double          noise;
    }
    test[] = { {  1, -20.0, 2.5e9, 100e0, 1, -20.0, -40.0 },
	           {  3, -10.0, 1.5e9,   3e3, 1, -10.0, -40.0 },
    };               

    FloatS fs_src = 65.536e6;
    FloatS Ft = 10.0 * (fs_src*4096.0);
    FloatS RF_iffreq = 8.192e6;;
    FloatS samples = 8192;
    FloatM1D capture_ary(samples);
    FloatM1D sim_data(samples);
    FloatM1D magfft_ary(samples/2+1);
    UnsignedS utp_avg = 4;

    // loop tests
    for (short i = 0 ; i < (sizeof(test) / sizeof(TEST)) ; i++)
    {
        // create pins
        char s[8];
        snprintf(s, sizeof(s), "RFNH_%d", test[i].port);
        PinM spin = s;
        snprintf(s, sizeof(s), "RFNH_%d", test[i].port+1);
        PinM mpin = s;
        
        // define setup
        RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
        RF.DefineSetup("setup", mpin, RF_MEASURE);
        RF.ResolveSetup("setup");
	    RF.SelectSetup("setup");

	    // define waveforms
	    //RF.DefineSineWaveform ("sineWave", spins, 50e6, 0.16e6, 90.0, RF_MODULATION_I);
	    //RF.DefineSineWaveform ("sineWave", spins, 50e6, 0.16e6,  0.0, RF_MODULATION_Q);

        // Create Sinewave
        int ARY_SZ = 100;
        FloatS1D awgDataI(ARY_SZ);
        FloatS1D awgDataQ(ARY_SZ);
        FloatS radd=2*3.14159/ARY_SZ;
        for(int  i =0; i<ARY_SZ; i++){
          awgDataQ[i] =0.5*sin(i*radd);
          awgDataI[i] =0.5*sin(i*radd + 3.14159/2);
        }

        RF.DefineWaveform("sineWave", spin, 100e6, 50e6, RFModulationModeS(RF_MODULATION_I_Q));
        RF.LoadWaveform("sineWave", awgDataI, awgDataQ, RF_TONE_1);
        RF.SelectWaveform("sineWave", spin, RFModulationModeS(RF_MODULATION_I_Q));

	    RF.ConnectAWG(spin, RF_MODULATION_I_Q);

	    RF.SetWaveformSampleRate     ("sineWave", fs_src, RF_MODULATION_I_Q);
	    RF.SetWaveformFilterFrequency("sineWave", 50.0e6, RF_MODULATION_I_Q);
	    RF.SelectWaveform            ("sineWave", spin, RF_MODULATION_I_Q);

	    RF.SetSource        (spin, -10.0, 2.4e9);
	    RF.EnableModulation (spin);

	    // trigger connection management

	    RF.SetMeasureUser(mpin, RF_SCALAR, -10.0, 2.4e9, RF_iffreq, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	    RF.SetDigitizer  (mpin, (RF_iffreq*4.0), samples, 22.0e6, RF_HIGH_PRECISION, utp_avg, RF_AVERAGE_UTP, 1, false); 

	    RF.Prepare();
	    TIME.Wait(10e-3);

	    RF.StartAWG     (spin,RF_MODULATION_I_Q);
	    RF.StartMeasure (mpin);
	    BoolM timeout = RF.Wait(mpin);

//        SYS.GenerateTrigger(triggerPin);

	    // should not time out 
	    //CHECK_EQUAL(BoolM1D(mpins.GetNumPins(), false), timeout);

	    //RF.ReadFrequencyDomain(mpins,RF_LOG_DBM,RF_DATA_CALIBRATED,magfft_ary,my_sim); 
	    RF.ReadTimeDomain(mpin, RF_DATA_RAW, capture_ary, sim_data); 
	    magfft_ary = MATH.MagFFT(capture_ary); 

	    FloatM1D rslt = MATH.Xtrm(magfft_ary);
	    // expect the tone at bin 1884 - would be better if this was dynamic instead of hard coded
	    //CHECK_EQUAL(1884, rslt[1]);   

        RF.DisconnectTrigger  (spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
        RF.DisconnectTrigger  (mpin, DSP_TRIGGER_START);

	    RF.DeleteSetup("setup");
//        EV_BreakPoint("Triggered Measure And Source test complete\n");
    }
    
}
#endif


#ifdef TEST_TRIGGERED_MSR
TEST(SourceTriggeredMeasure)
{
	// display test
	printf("##### Source Triggered Measure ####################################\n");

	// create pins
	PinM spin = "RFNH_1";
	CHECK(spin.Valid());
	PinM mpin = "RFNH_2";
	CHECK(spin.Valid());

	// define setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SelectSetup("setup");

	// define and start source
	RF.SetSource(spin, -10.0, 1.5e9);
	RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
	RF.LoadWaveform("dummy", FloatM1D(32, 1.0), UTL_VOID, RF_TONE_1);
	RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);

	// define and start measure
	#ifdef USE_RF_SET_MEASURE
		RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1.5e9, 1e3);
	#else
		NHSetMeasure (mpin, RF_SCALAR, -10.0, 1.5e9, 1e3, 1, RF_AVERAGE_UTP, 
								RF_SYNC_MODE_SYNCHRONOUS, false);
	#endif


	// connect trigger
	RF.ConnectDUTTrigger(mpin, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING);

	// prepare and start 
	RF.Prepare();
	TIME.Wait(0.1);

	RF.StartMeasure(mpin);
    TIME.Wait(0.1);

	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(1);

	BoolM timeout = RF.Wait(mpin);

    CHECK(false == timeout);
    
	// read back data
	FloatM power;
	//RF.ReadPower(mpin, pwr, UTL_VOID);
    power = NHReadPower(mpin);
	CHECK_CLOSE(-11.0, power, 4.0);

	// clean up
	RF.StopAWG(spin, RF_MODULATION_I, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START); 
	RF.DeleteWaveform("dummy");
	RF.DeleteSetup("setup");
//    EV_BreakPoint("Source Triggered Measure test complete\n");
}
#endif

