//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMMTestLibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2014-12-03 bjoss - adapted from RF32 Xseries HUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <math.h>
#include <unit_test/LtxUtso.h>
//#include <EVO_SyncReference.hxx>
//#include <utl_PinML.h>
#include "UnisonDriver.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEBUG GDT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//#define DEBUG_GDT
#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char *str);
#else
#define EV_BreakPoint(str) 
#endif


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool AutoCalLoadboardOpened = false;
bool RF32IsHB;
bool HUTDebug = false;

#define HARMONIC_MEASURE_TEST true
#define USER_MEASURE_TEST true

#define ENABLE_DEBUGGER_WAIT false
#define ENABLE_CALIBRATED_CHECKS true
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetupHUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupHUT)
{
	// display test
	printf("##### Setup for HUT  ##############################################\n");
	SetUnitTestCheckAdvisory(true);

	// debug
	HUTDebug = getenv("RF32_HUT");

	// open autocal loadboard
	RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
	printf("-----------------------------------------------------------\n");
	printf("-----                                                 -----\n");
	printf("----- REQUIRES HMM AUTOCAL LOAD BOARD TO RUN HMM HUT  -----\n");
	printf("-----                                                 -----\n");
	printf("-----------------------------------------------------------\n");
	cout << endl;

	// open loadboard
	CHECK_EQUAL(RF.OpenAutoCalLoadBoard(false), RF_AUTOCAL_OK);
	AutoCalLoadboardOpened = true;

	// check for HB or HSB
	PinM p1 = "RF32_9";
	RF.Initialize();
	RF.DefineSetup("msr", p1, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasure(p1, RF_SCALAR, 0.0, 1e9, 30e3);
	RF.Prepare();
	RF32IsHB = RF.GetDigitizerConverterRate(p1) == 245.76e6;
    printf("HummingBird is %spresent.\n",RF32IsHB?"":"not ");
	RF.DeleteSetup("msr");
}

#if HARMONIC_MEASURE_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureHarmonic)
{
	// display test
	printf("##### SetMeasureHarmonic ##################################################\n");

	RF_MEASURE_MODE mode = RF_REFLECTED;

	struct TEST
	{
		PinM	pins;
		double level;
		double freq;
        unsigned harm;
		double band;
		unsigned int avgs;
		string title;
	}
	t[] = 
	{
	   //  Pins             level    freq   harm band  avgs title
		{ "RF32_9",   10.0,   2e9,   2,   1e3,  16,  "--- RF32_9   10dBm 2GHz   2nd Harmonic uses DragonRF ------------------------------------"},
//		{ "RF32_10",  10.0,   2e9,   2,   1e3,  16,  "--- RF32_10  10dBm 2GHz   2nd Harmonic uses DragonRF if only 4 HMM channels installed ---"},
 		{ "RF32_11",  10.0,   2e9,   2,   1e3,  16,  "--- RF32_11  10dBm 2GHz   2nd Harmonic uses DragonRF ------------------------------------"},
		{ "RF32_13",  10.0,   2e9,   2,   1e3,  16,  "--- RF32_13  10dBm 2GHz   2nd Harmonic uses DragonRF ------------------------------------"},
		{ "RF32_15",  10.0,   2e9,   2,   1e3,  16,  "--- RF32_15  10dBm 2GHz   2nd Harmonic uses DragonRF ------------------------------------"},
		{ "RF32_9",   10.0,   3e9,   2,   1e3,  16,  "--- RF32_9   10dBm 3GHz   2nd Harmonic uses DragonRF ------------------------------------"},
		{ "RF32_9",  -10.0,   5.5e9, 2,   1e3,  16,  "--- RF32_9  -10dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_11", -10.0,   5.5e9, 2,   1e3,  16,  "--- RF32_11 -10dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_13", -10.0,   5.5e9, 2,   1e3,  16,  "--- RF32_13 -10dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_15", -10.0,   5.5e9, 2,   1e3,  16,  "--- RF32_15 -10dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_9",  -15.0,   5.5e9, 2,   1e3,  16,  "--- RF32_9  -15dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_9",  -5.0,   5.5e9, 2,   1e3,  16,  "--- RF32_9  -5dBm 5.5GHz 2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_9",  -5.0,   5.5e9, 3,   1e3,  16,  "--- RF32_9  -5dBm 5.5GHz 3rd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_9",  -5.0,   6e9,   2,   1e3,  16,  "--- RF32_9  -5dBm 6GHz   2nd Harmonic uses HMM -----------------------------------------"},
		{ "RF32_9",  -5.0,   6e9,   3,   1e3,  16,  "--- RF32_9  -5dBm 6GHz   3rd Harmonic uses HMM -----------------------------------------"},
	};

	// tests loop
	double error = 2;
	short tests = sizeof(t) / sizeof(TEST);

	RF.SetAutoCalLoadBoardExternalSourceOn();
    //TIME.Wait(1);

    #if ENABLE_DEBUGGER_WAIT
    bool wait = true;
    while (wait)
    {
        printf("waiting for debugger to clear wait in HMMTestLibHUT.cpp\n");
        TIME.Wait(1);
    }
    #endif
    
   	for (short i = 0 ; i < tests; i++)
	{
		PinM msr = t[i].pins;

		// title
		cout << t[i].title << endl;

		// setup
		if (t[i].freq * t[i].harm < 8e9)
		{
			RF.DefineSetup("setup", msr, RF_MEASURE);
		}
		else
		{
			RF.DefineSetup("setup", msr, RF_MEASURE_EXTENDED);
		}
		RF.ResolveSetup("setup");

		// setup source on the autocal loadboard 
        //printf("Initializing RF Generator level: %f dB, frequency: %.3e Hz \n", t[i].level, t[i].freq * t[i].harm); 
		RF.SetAutoCalLoadBoardExternalSource (t[i].level, (t[i].freq * t[i].harm));
		//        TIME.Wait(1);

		// capture setup
		// loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(msr, RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(t[i].freq*t[i].harm), cf, UTL_VOID);
		//printf("LoadBoard Calfactors: %f, %f \n", cf[SITE_1][2], cf[SITE_1][3]);
		double target_td = t[i].level + (MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0);
		//printf("LoadBoard Gain: %f\n", (target_td - t[i].level));

		double target_fd = target_td;

		RF.SetMeasureHarmonic(msr, target_td, t[i].freq, t[i].harm, t[i].band, t[i].avgs);
		RF.Prepare();
		RF.StartMeasure(msr);
//		TIME.Wait(1);

		// capture read
		FloatM    p;  RF.ReadPower(msr, p, UTL_VOID);
		FloatM1D tr;  RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
		FloatM1D ffr; RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
		FloatM1D fpr; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
		FloatM1D fmr; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
		FloatM1D fcr; RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID);
		
		#if ENABLE_CALIBRATED_CHECKS
		FloatM1D tc;  RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
		FloatM1D ffc; RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
		FloatM1D fpc; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
		FloatM1D fmc; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
		FloatM1D fcc; RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID);
		#endif


		// bin
		int bin= RF.GetMeasureBin(msr)[SITE_1];
		int samples = RF.GetMeasureSamples(msr)[SITE_1];

		// calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfc = rfcm[SITE_1];
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];

		//printf("RF Calfactor: %f, rf_gain: %f, if_gain: %f\n", rfc, rfg, ifg);
		// checks
		printf("   Checking RF calfactor against RF + IF gain\n");
		CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

		printf("   Checking Time Domain Raw Power\n");
		CHECK_CLOSE(target_td, p[SITE_1], error);

		printf("   Checking FFT Power Raw from Time Domain\n");
		FloatS ptr = MATH.PowerFFT(tr[SITE_1])[bin];
		CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);

		printf("   Checking RF FFT Raw\n");
		if (t[i].band > 0.0)
        {
			CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
        }

		printf("   Checking RF Power FFT Raw\n");
		CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg, error);


		printf("   Checking RF Log DBM Raw\n");
		CHECK_CLOSE(target_fd, fmr[SITE_1][bin] - rfg - ifg, error);

		printf("   Checking RF Log DBC Raw\n");
		CHECK_CLOSE(0, fcr[SITE_1][bin], 0.0);

		#if ENABLE_CALIBRATED_CHECKS
		printf("   Checking FFT Power Calibrated from Time Domain\n");
		FloatS ptc = (t[i].band == 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
		CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

		printf("   Checking RF FFT Calibrated\n");
		if (t[i].band > 0.0)
		{
			CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
		}

		printf("   Checking RF Power FFT Calibrated\n");
	    CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);

		printf("   Checking RF Log DBM Calibrated\n");
		CHECK_CLOSE(target_fd, fmc[SITE_1][bin], error);

		printf("   Checking RF Log DBC Calibrated\n");
		CHECK_CLOSE(0, fcc[SITE_1][bin], 0.0);
		#endif
		RF.DeleteSetup("setup");
	}

	RF.SetAutoCalLoadBoardExternalSourceOff();
//    TIME.Wait(1);
}
#endif

#if USER_MEASURE_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureUser)
{
	// display test
	printf("##### SetMeasureUser ##############################################\n");

	PinM msr = "RF32_9";
	RF_MEASURE_MODE mode = RF_REFLECTED;

	struct TEST
	{
		double level;
		double freq;
        unsigned harm;
		double offset;
		RF_FILTER_TYPE filt;
		double filt_freq;
		RF_PERFORMANCE perf;
		RF_SYNC_MODE sync;
		string title;
	}
	t[] = 
	{
	 //   level   freq  harm offset   filter                filt  perf                           sync                       title
		{  10.0,   1.0e9, 2,   1.101e6, RF_FILTER_BAND_PASS,   1e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "-----  10dBm 1.0GHz 2nd Harm, 1.101MHz IF,  1MHz BP Filter, High Linearity, Synchronous ----"},
		{  10.0,   2.0e9, 2,   1.101e6, RF_FILTER_BAND_PASS,   1e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "------------ 2.0GHz 2nd Harm, --------------------------------------------------------------"},
		{  10.0,   3.0e9, 2,   1.101e6, RF_FILTER_BAND_PASS,   1e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "------------ 3.0GHz 2nd Harm, --------------------------------------------------------------"},
		{ -10.0,   5.0e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -10dBm 5.0GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
		{ -15.0,   5.0e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -15dBm 5.0GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
		{ -5.0,   5.0e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -5dBm 5.0GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
		{ -10.0,   5.5e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -10dBm 5.5GHz 2nd Harm, --------------------------------------------------------------"},
		{ -15.0,   5.5e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -15dBm 5.5GHz 2nd Harm, --------------------------------------------------------------"},
		{ -5.0,   5.5e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -5dBm 5.5GHz 2nd Harm, --------------------------------------------------------------"},
		{  10.0,   1.0e9, 2,   1.101e6, RF_FILTER_BAND_PASS,  25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "-----  10dBm 1.0GHz 2nd Harm, ------------ 25MHz BP Filter ---------------------------------"},
		{ -10.0,   5.5e9, 2,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----- -10dBm 5.5GHz 2nd Harm, ------------ 50MHz LP Filter ---------------------------------"},
		{ -10.0,   4.0e9, 3,   1.200e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "------------ 4.0GHz 3rd Harm, 1.200MHz IF, -------------------------------------------------"},
		{ -10.0,   4.0e9, 3,   1.101e6, RF_FILTER_LOW_PASS,   50e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,  "----------------------------- 1.101MHz IF, 50MHz LP Filter ---------------------------------"},
		{ -10.0,   4.0e9, 3,   1.101e6, RF_FILTER_LOW_PASS,  201e6, RF_PERFORMANCE_HIGH_SNR,       RF_SYNC_MODE_SYNCHRONOUS,  "------------------------------------------ 201MHz LP Filter, High SNR ----------------------"},
		{ -10.0,   4.0e9, 3,   1.101e6, RF_FILTER_LOW_PASS,  201e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS, "-----------------------------------------------------------, High Linearity, Asynchronous --"},
	};

	RF.SetAutoCalLoadBoardExternalSourceOn();
//    TIME.Wait(1);

	// tests loop
	double error = 2.5;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		if (t[i].freq * t[i].harm < 8e9)
		{
			RF.DefineSetup("setup", msr, RF_MEASURE);
		}
		else
		{
			RF.DefineSetup("setup", msr, RF_MEASURE_EXTENDED);
		}
		RF.ResolveSetup("setup");

		// setup source on the autocal loadboard 
		//printf("Initializing RF Generator level: %f dB, frequency: %.3e Hz \n", t[i].level, t[i].freq * t[i].harm); 
		RF.SetAutoCalLoadBoardExternalSource (t[i].level, (t[i].freq * t[i].harm));
//        TIME.Wait(1);

		// loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(msr, RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(t[i].freq*t[i].harm), cf, UTL_VOID);
		double target_td = t[i].level + (MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0);
		double target_fd = target_td;

		// capture setup
//		RF.SetMeasureUser(msr, mode, t[i].level, t[i].freq, t[i].offset, t[i].filt, t[i].filt_freq, UTL_VOID, t[i].perf, t[i].sync, t[i].harm);
		RF.SetMeasureUser(msr, mode, target_td, t[i].freq, t[i].offset, t[i].filt, t[i].filt_freq, UTL_VOID, t[i].perf, t[i].sync, t[i].harm);
		RF.SetDigitizer(msr, 4.096e6, 4096, 16);
		RF.Prepare();
		RF.StartMeasure(msr);

		// capture read
		FloatM p; RF.ReadPower(msr, p, UTL_VOID);
		FloatM1D tr; RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
		FloatM1D ffr; RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
		FloatM1D fpr; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
		FloatM1D fmr; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
		FloatM1D fcr; RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID);

		#if ENABLE_CALIBRATED_CHECKS
		FloatM1D tc; RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
		FloatM1D ffc; RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
		FloatM1D fpc; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
		FloatM1D fmc; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
		FloatM1D fcc; RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID);
		#endif


		// bin
		int bin= RF.GetMeasureBin(msr)[SITE_1];
		int samples = RF.GetMeasureSamples(msr)[SITE_1];

		// calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfc = rfcm[SITE_1];
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];

		// checks
		printf("   Checking RF calfactor against RF + IF gain\n");
		CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

		printf("   Checking Time Domain Raw Power\n");
		CHECK_CLOSE(target_td, p[SITE_1], error);

		printf("   Checking FFT Power Raw from Time Domain\n");
		FloatS ptr = MATH.PowerFFT(tr[SITE_1])[bin];
		CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);

		printf("   Checking RF FFT Raw\n");
		CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);

		printf("   Checking RF Power FFT Raw\n");
		CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg, error);

		printf("   Checking RF Log DBM Raw\n");
		CHECK_CLOSE(target_fd, fmr[SITE_1][bin] - rfg - ifg, error);

		printf("   Checking RF Log DBC Raw\n");
		CHECK_CLOSE(0.0, fcr[SITE_1][bin], 0.0);

		#if ENABLE_CALIBRATED_CHECKS
		printf("   Checking FFT Power Calibrated from Time Domain\n");
		FloatS ptc = MATH.PowerFFT(tc[SITE_1])[bin];
		CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

		printf("   Checking RF FFT Calibrated\n");
		CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);

		printf("   Checking RF Power FFT Calibrated\n");
		CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);

		printf("   Checking RF Log DBM Calibrated\n");
		CHECK_CLOSE(target_fd, fmc[SITE_1][bin], error);

		printf("   Checking RF Log DBC Calibrated\n");
		CHECK_CLOSE(0.0, fcc[SITE_1][bin], 0.0);
		#endif

		RF.DeleteSetup("setup");
	}

	RF.SetAutoCalLoadBoardExternalSourceOff();
//    TIME.Wait(1);
}
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clean up
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CleanUP)
{
	// display test
	printf("##### Clean Up ####################################################\n");

	if (AutoCalLoadboardOpened)
	{
		RF.CloseAutoCalLoadBoard(false);
		AutoCalLoadboardOpened = false;
	}
}

