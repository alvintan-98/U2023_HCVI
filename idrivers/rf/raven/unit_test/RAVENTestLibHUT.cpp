//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRF32LibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-30 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include <utl_PinML.h>


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define RAVEN_HUT_SOURCE
#define RAVEN_HUT_SET_MEASURE
#define RAVEN_HUT_SET_MEASURE_USER
#define RAVEN_HUT_SET_DIGITIZER
#define RAVEN_HUT_SET_READBACK_PARAMETERS
//#define RAVEN_HUT_MODULATION
//#define RAVEN_HUT_MODULATION_CAL_FACTORS
//#define RAVEN_HUT_VECTOR_1_PORT
//#define RAVEN_HUT_VECTOR_2_PORT
#define RAVEN_HUT_TRIGGERED_MEASURE
//#define RAVEN_HUT_TRIGGERED_MEASURE_AND_SOURCE
//#define RAVEN_HUT_SOURCE_TRIGGERED_MEASURE
//#define RAVEN_HUT_SWG_SEQUENCE
//#define RAVEN_HUT_DETECTOR
//#define RAVEN_HUT_ENVELOPE_TRIGGER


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
bool HUTDebug = false;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetupHUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupHUT)
{
  // display test
  printf("##### Setup for HUT  ##############################################\n");
  SetUnitTestCheckAdvisory(true);

	// debug
	HUTDebug = true;//getenv("RAVEN_HUT");

  // check sync table
	BaseSymbol* symb = TR_FindSymbol("MySyncTable");
	CHECK(symb ? ((EVO_SyncReference*)symb)->Execute() : false);

//  // turn autocal loadboard power on
//  PinM DutPowerPin;
//  DutPowerPin = "SDUP48V1";
//  if (DutPowerPin.Valid())  
//		SYS.EnableDUTPower(DutPowerPin);
//  DutPowerPin = "SDUP15V1";
//  if (DutPowerPin.Valid()) 
//		SYS.EnableDUTPower(DutPowerPin);
//  DutPowerPin = "SDUP5V1";
//  if (DutPowerPin.Valid())
//  {
//    SYS.EnableDUTPower(DutPowerPin);
//    cout << "waiting 10 seconds for LoadBoard to power up ...." << endl;
//    TIME.Wait(10.0);
//  }

  // open autocal loadboard
  RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
  if (lbType == RF_AUTOCAL_NONE)
    printf("AUTOCAL Loadboard required\n");
  else
  {
    CHECK_EQUAL(RF.OpenAutoCalLoadBoard(false), RF_AUTOCAL_OK);
    AutoCalLoadboardOpened = true;
  }
}

#ifdef RAVEN_HUT_SOURCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Source
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
  // display test
  printf("##### Source ######################################################\n");

	// local data
	FloatM power;
	double error = 2.0;

	// create pins
	PinM src = "RAVEN_2";
	CHECK(src.Valid());
	if (!src.Valid())
		return;
	PinM msr = "RAVEN_4";
	CHECK(msr.Valid());

	// CW
	printf("----- CW ----------------------------------------------------------\n");
	double level = -10.0;
	double frequency = 12e9;
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(src, level, frequency);
	RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(src, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level, power, error);

	// direct command
	printf("----- Command -----------------------------------------------------\n");
	level += 5.0;
	frequency += 1e9;
	//RF.DefineSetup("setup", src, RF_SOURCE_CW);
	//RF.ResolveSetup("setup");
	//RF.SetSource(src, level, frequency);
	RF.SendGeneratorCommand(src, ":PFAST?");
	char str[100];
	sprintf(str, ":PFAST %f", atof((const char*)(RF.ReadGeneratorResponse(src)[SITE_1])) + 5.0);
	RF.SendGeneratorCommand(src, str);
	RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(src, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level, power, error);

	// level offset
	printf("----- Level offset ------------------------------------------------\n");
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSourceLevelOffset(src, 1.0);
	RF.SetSource(src, level, frequency);
	RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(src, level, frequency, power, UTL_VOID);
	CHECK_CLOSE(level-1.0, power, error);
	RF.SetSourceLevelOffset(src, 0.0);

	// clean up
	RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_SET_MEASURE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasure)
{
	// display test
	printf("##### SetMeasure ##################################################\n");

	PinM src = "RAVEN_4";
	PinM msr = "RAVEN_2";

	struct TEST
	{
		RF_AUTOCAL_CONNECT_MODE conn;
		RF_MEASURE_MODE mode;
		double level;
		double freq;
		double band;
		unsigned long avgs;
		bool utp;
		bool sync;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
	 // connection        mode          level  freq     band   avgs utp    sync   title                                                                  real
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9,   1e3,  16,  true,  true, "----- Scalar -30dBm 12.0GHz 1kHz 16 utp averaging synchronous -----", true  },
		{ RF_AUTOCAL_THRU,  RF_REFLECTED, -10.0, 12.00e9,   1e3,  16,  true,  true, "----- Reflected ---------------------------------------------------", true  },
		{ RF_AUTOCAL_50OHM, RF_INCIDENT,  -10.0, 12.00e9,   1e3,  16,  true,  true, "----- Incident ----------------------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -20.0, 12.00e9,   1e3,  16,  true,  true, "----- -40dBm ------------------------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,      0.0, 12.00e9,   1e3,  16,  true,  true, "----- -20dBm ------------------------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 10.70e9,   1e3,  16,  true,  true, "----- 10.7GHz -----------------------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 14.75e9,   1e3,  16,  true,  true, "----- 14.75GHz ----------------------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 10.70e9, 100e3,  16,  true,  true, "----- 100kHz ------------------------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9,   0e0,  16,  true,  true, "----- 0Hz ---------------------------------------------------------", false },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9,   1e3, 512,  true,  true, "----- 1kHz 512 utp averages ---------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9,   0e0, 128,  true,  true, "----- 0Hz 128 utp averages ----------------------------------------", false },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9, 100e3, 128, false,  true, "----- 100Hz 128 power averages ------------------------------------", true  },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9,   0e0,  16, false,  true, "----- 0Hz 16 power averages ---------------------------------------", false },
		{ RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0, 12.00e9,   1e3,   1,  true, false, "----- Asynchronous ------------------------------------------------", true  },
	};

	// tests loop
	double error = 1.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		RF.DefineSetup("setup", t[i].mode == RF_INCIDENT ? msr : src, RF_SOURCE_CW);
		RF.DefineSetup("setup", msr, RF_MEASURE);
		RF.ResolveSetup("setup");

		// loadboard
		if (t[i].conn == RF_AUTOCAL_THRU)
			RF.ConnectAutoCalLoadBoard(src, msr, t[i].conn);
		else
			RF.ConnectAutoCalLoadBoard(msr, t[i].conn);

		// source setup
		RF.SetSource(t[i].mode == RF_INCIDENT ? msr : src, t[i].level, t[i].freq);

		// capture setup
		RF.SetMeasure(msr, t[i].mode, t[i].level, t[i].freq, t[i].band, t[i].avgs, t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, t[i].sync ? RF_SYNC_MODE_SYNCHRONOUS : RF_SYNC_MODE_ASYNCHRONOUS);
		RF.Prepare();

		// get bin #
		int bin= RF.GetMeasureBin(msr)[SITE_1];

		// calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfc = rfcm[SITE_1];
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];

		// get loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, t[i].conn, FloatM(t[i].freq), cf, UTL_VOID);
		double target_td = t[i].level + (t[i].mode == RF_INCIDENT ? FloatS(0.0) : MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0);
		double target_fd = target_td - (t[i].sync ? 0.0 : 1.76);
		CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

		// run twice
		for (int r = 0 ; r < 2 ; r++)
		{
			// start
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// read power
				FloatM p, pu, ep; 
				RF.ReadPower(msr, p, UTL_VOID);
				CHECK_CLOSE(target_td, p[SITE_1], error);
				RF.ReadPowerUser(msr, RF.GetMeasureIFFrequency(msr)[SITE_1], pu, UTL_VOID);
				CHECK_CLOSE(target_fd, pu[SITE_1], error);
				RF.ReadEnvelopePower(msr, ep, UTL_VOID);
				if ( t[i].real )
					// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
					CHECK_CLOSE(target_td-3.0, ep[SITE_1], error);
				else
					CHECK_CLOSE(target_td, ep[SITE_1], error);
				// read time domain
				FloatM1D tr, tc; 
				RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
				FloatS ptr = (t[i].band == 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);
				RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatS ptc = (t[i].band == 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

				// read frequency domain
				FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
				if (t[i].utp)
				{
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					if (t[i].utp && t[i].band > 0.0)
						CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
					if (t[i].utp && t[i].band > 0.0)
						CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
				}
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg, error);
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				CHECK_CLOSE(target_fd, fmr[SITE_1][bin] - rfg - ifg, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
				CHECK_CLOSE(target_fd, fmc[SITE_1][bin], error);
			}
		}
	}
}
#endif

#ifdef RAVEN_HUT_SET_MEASURE_USER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureUser)
{
	// display test
	printf("##### SetMeasureUser ##############################################\n");

	PinM src = "RAVEN_4";
	PinM msr = "RAVEN_2";

	struct TEST
	{
		RF_AUTOCAL_CONNECT_MODE conn;
		RF_MEASURE_MODE mode;
		double level;
		double freq;
		double offset;
		double filt_freq;
		bool sync;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
  //  conn              mode          level      freq    offset   filt   sync  title                                                                  real
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,  12.00e9,  1.101e6,  45e6,  true, "----- scalar -30dBm 12GHz 1.106MHz 45MHz linearity synchronous ----", true  },
    { RF_AUTOCAL_THRU,  RF_REFLECTED, -10.0,  12.00e9,  1.101e6,  45e6,  true, "----- reflected ---------------------------------------------------", true  },
    { RF_AUTOCAL_50OHM, RF_INCIDENT,  -10.0,  12.00e9,  1.101e6,  45e6,  true, "----- incident ----------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -20.0,  12.00e9,  1.101e6,  45e6,  true, "----- -40dBm ------------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,      0.0,  12.00e9,  1.101e6,  45e6,  true, "----- -20dBm ------------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,  10.70e9,  1.101e6,  45e6,  true, "----- 10.7GHz -----------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,  14.75e9,  1.101e6,  45e6,  true, "----- 14.75GHz ----------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,  12.00e9,  1.200e6,  45e6,  true, "----- 1.2MHz ------------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,  12.00e9,  1.101e6,  45e6,  true, "----- high snr ----------------------------------------------------", true  },
    { RF_AUTOCAL_THRU,  RF_SCALAR,    -10.0,  12.00e9,  1.101e6,  45e6, false, "----- asynchrouns -------------------------------------------------", true  },
	};

	// tests loop
	double error = 1.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		RF.DefineSetup("setup", t[i].mode == RF_INCIDENT ? msr : src, RF_SOURCE_CW);
		RF.DefineSetup("setup", msr, RF_MEASURE);
		RF.ResolveSetup("setup");

		// loadboard
		if (t[i].conn == RF_AUTOCAL_THRU)
			RF.ConnectAutoCalLoadBoard(src, msr, t[i].conn);
		else
			RF.ConnectAutoCalLoadBoard(msr, t[i].conn);

		// source setup
		RF.SetSource(t[i].mode == RF_INCIDENT ? msr : src, t[i].level, t[i].freq);

		// capture setup
		RF.SetMeasureUser(msr, t[i].mode, t[i].level, t[i].freq, t[i].offset, RF_FILTER_LOW_PASS, t[i].filt_freq, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, t[i].sync ? RF_SYNC_MODE_SYNCHRONOUS : RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetDigitizer(msr, 4.096e6, 4096, 16);
		RF.Prepare();

		// get bin #
		int bin= RF.GetMeasureBin(msr)[SITE_1];

		// get calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfc = rfcm[SITE_1];
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];

		// get loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, t[i].conn, FloatM(t[i].freq), cf, UTL_VOID);
		double target_td = t[i].level + (t[i].mode == RF_INCIDENT ? FloatS(0.0) : MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0);
		double target_fd = target_td - (t[i].sync ? 0.0 : 1.76);
		CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

		// run twice
		for (int r = 0 ; r < 2 ; r++)
		{
			// start
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// read power
				FloatM p, pu, ep; 
				RF.ReadPower(msr, p, UTL_VOID);
				CHECK_CLOSE(target_td, p[SITE_1], error);
				RF.ReadPowerUser(msr, t[i].offset, pu, UTL_VOID);
				CHECK_CLOSE(target_fd, pu[SITE_1], error);
				RF.ReadEnvelopePower(msr, ep, UTL_VOID);
				if ( t[i].real )
					// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
					CHECK_CLOSE(target_td-3.0, ep[SITE_1], error);
				else
					CHECK_CLOSE(target_td, ep[SITE_1], error);

				// read time domain
				FloatM1D tr, tc; 
				RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
				FloatS ptr = MATH.PowerFFT(tr[SITE_1])[bin];
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);
				RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatS ptc = MATH.PowerFFT(tc[SITE_1])[bin];
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

				// read frequency domain
				FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
				RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
				CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
				RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
				CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg, error);
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				CHECK_CLOSE(target_fd, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				CHECK_CLOSE(target_fd, fmr[SITE_1][bin] - rfg - ifg, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
				CHECK_CLOSE(target_fd, fmc[SITE_1][bin], error);
			}
		}
	}
}
#endif

#ifdef RAVEN_HUT_SET_DIGITIZER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetDigitzer
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetDigitizer)
{
	// display test
	printf("##### SetDigitizer ################################################\n");

	PinM src = "RAVEN_2";
	PinM msr = "RAVEN_4";

	struct TEST
	{
		double sample_rate;
		short decimation_ratio;
		int samples;
		bool low_precision;
		short averages;
		bool utp;
		bool low_sampling;
		double carrier;
		double offset;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
    {   4.09600e6,  1,    4096, false,   1,  true, false,     0.0,   1.101000e6, "----- 4.096MHz 4096 samples ---------------------------------------", true  },
    {   8.19200e6,  1,    8192, false,   1,  true, false,     0.0,   1.101000e6, "----- 8.192MHz 8192 samples ---------------------------------------", true  },
    {  16.38400e6,  1,   16384, false,   1,  true, false,     0.0,   1.101000e6, "----- 16.384MHz 16384 samples -------------------------------------", true  },
    {  32.76800e6,  1,   32768, false,   1,  true, false,     0.0,   1.101000e6, "----- 32.768MHz 32768 samples -------------------------------------", true  },
    {  50.00000e6,  1,   50000, false,   1,  true, false,     0.0,   1.101000e6, "----- 50MHz 50k samples -------------------------------------------", true  },
    {  65.53600e6,  1,   65536, false,   1,  true, false,     0.0,   1.101000e6, "----- 65.536MHz 105000 samples ------------------------------------", true  },
    { 105.00000e6,  1,  105000, false,   1,  true, false,     0.0,   1.101000e6, "----- 105MHz 105000 samples ---------------------------------------", true  },
    { 125.00000e6,  1,  125000, false,   1,  true, false,     0.0,   1.101000e6, "----- 125MHz 125000 samples ---------------------------------------", true  },
    { 196.60800e6,  1,   65536, false,   1,  true, false,     0.0,   1.101000e6, "----- 196.608MHz 65536 samples-------------------------------------", true  },
    { 250.00000e6,  1,  250000, false,   1,  true, false,     0.0,   1.101000e6, "----- 250MHz 250000 samples ---------------------------------------", true  },
    { 327.68000e6,  1,   65536, false,   1,  true, false,     0.0,   1.100000e6, "----- 327.680MHz 65536 samples-------------------------------------", true  },
    { 400.00000e6,  1,    4000, false,   1,  true, false,     0.0,   1.100000e6, "----- 400MHz 4000 samples -----------------------------------------", true  },
    { 688.12800e6,  1,   32768, false,   1,  true, false,     0.0,   1.092000e6, "----- 688.128MHz 32768 samples-------------------------------------", true  },
    {   4.09600e6,  1, 1048576, false,   1,  true, false,     0.0,   1.101000e6, "----- 1M samples (no utp averaging) -------------------------------", true  },
    {   4.09600e6,  1,    4096, true,    1,  true, false,     0.0,   1.101000e6, "----- low precision -----------------------------------------------", true  },
    {   4.09600e6,  1,    4096, false, 512,  true, false,     0.0,   1.101000e6, "----- 512 utp averages --------------------------------------------", true  },
    { 100.00000e6,  1,  100000, false, 128, false, false,     0.0,   1.101000e6, "----- 128 power averages ------------------------------------------", true  },
    { 125.00000e6,  2,  125000, false,   1,  true, false,     0.0,   1.101000e6, "----- 125MHz 1 stage decimation -----------------------------------", true  },
    { 125.00000e6, 16,  125000, false,   1,  true, false,     0.0,   1.101000e6, "----- 125MHz 4 stages decimation ----------------------------------", true  },
    { 400.00000e6, 64,  400000, false,   1,  true, false,     0.0,   1.101000e6, "----- 400MHz 6 stages decimation ----------------------------------", true  },
    {   1.22880e9,  1,   16384, false,   1,  true, false,     0.0,   9.525000e6, "----- 1.25GHz undersampling ---------------------------------------", true  },
    {   3.07200e6,  1,    4096, false,   1,  true, false, 1.101e6,   1.101000e6, "----- DDC 3.072MHz ------------------------------------------------", false },
    {   393.216e6,256,    1536, false,   1,  true, false, 1.101e6,   1.101000e6, "----- DDC 393.216MHz ----------------------------------------------", false },
    { 400.00000e6,  1,  400000, false,   1,  true, false,     0.0, 150.000000e6, "----- 150MHz BP ---------------------------------------------------", true  }, // FIX
	};

	// setup
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");

	// source setup
	RF.SetSource(src, -10.0, 12e9);

	// measure source signal with power meter
	RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	FloatM power;
	RF.MeasureAutoCalLoadBoardPower(src, -10.0, 12e9, power, UTL_VOID);
	double source = power[SITE_1];

	// loadboard
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

	// tests loop
	double error = 1.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// rf filters
		double ff = (t[i].offset <= 45e6 ? 45e6 : (t[i].offset >= 180e6 ? 180e6 : 100e6));
		RF_FILTER_TYPE ft = (t[i].offset <= 45e6 ? RF_FILTER_LOW_PASS : (t[i].offset >= 180e6 ? RF_FILTER_HIGH_PASS : RF_FILTER_NONE));

		// get loadboard calfactor
   	FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(12e9), cf, UTL_VOID);
	  double target = source + MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

    // ??? needed FIZ
    RF.SetDigitizer(msr, 200e6, 2000);

		// capture FIR disabled (f==0) /enabled (f==1)
		for (int f = 0 ; f < 2 ; f++)
		{
			// measure setup
			RF.SetMeasureUser(msr, RF_SCALAR, target, 12e9, t[i].offset, ft, ff, UTL_VOID);

			// digitizer setup
			if (t[i].decimation_ratio > 1 && t[i].carrier != 0.0)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, DSP_FILTER_LOW_PASS, 0e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].carrier, RF_IF_FREQUENCY, 0.0, true, true);
			else if (t[i].decimation_ratio > 1)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, DSP_FILTER_LOW_PASS, 0e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].low_sampling);
			else if (t[i].carrier != 0.0)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, /*DSP_FILTER_LOW_PASS,*/ 0e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
				                t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].carrier, RF_IF_FREQUENCY, 0.0, true, true);
			else if (t[i].offset > 100e6)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, DSP_FILTER_BANDPASS, 150e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].low_sampling, false, false);
			else
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, /*DSP_FILTER_LOW_PASS,*/ 0e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
				                t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].low_sampling);

			// envelope power
			RF.SetMeasureEnvelopePower(msr, t[i].samples, 0, 1);

			// FIR filter
			if (f == 1 && t[i].sample_rate <= 400e6)
				RF.EnableTimeDomainCalibration(msr);

			// prepare
			RF.Prepare();

			// get bin #
			int bin= RF.GetMeasureBin(msr)[SITE_1];

			// get calfactors
			FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
			double rfc = rfcm[SITE_1];
			double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
			double ifg = RF.GetMeasureIFGain(msr)[SITE_1];
			FloatM iffm; RF.ReadCalFactorsIF(msr, t[i].offset, iffm);
			double iff = (f == 1 && t[i].sample_rate <= 400e6 ? 0.0 : (double)-iffm[SITE_1]);
			CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);

			// start
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// read power
				FloatM p, pu, ep; 
				RF.ReadPower(msr, p, UTL_VOID);
				CHECK_CLOSE(target, p[SITE_1], error);
				RF.ReadPowerUser(msr, t[i].offset, pu, UTL_VOID);
				CHECK_CLOSE(target, pu[SITE_1], error);
        RF.ReadEnvelopePower(msr, ep, UTL_VOID);
				// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
				if (t[i].real)
					CHECK_CLOSE(target-3.0, ep, error);
				else
        	CHECK_CLOSE(target, ep[SITE_1], error);

				// read time domain
				FloatM1D tr, tc; 
				RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
				FloatS ptr = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
				CHECK_CLOSE(target, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg - iff, error);
				RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatS ptc = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
				CHECK_CLOSE(target, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

				FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
				if (t[i].utp)
				{
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					if (t[i].utp && t[i].carrier == 0.0)
						CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0- rfg - ifg - iff, error);
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
					if (t[i].utp && t[i].carrier == 0.0)
						CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
				}
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfg - ifg - iff, error);
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				CHECK_CLOSE(target, fmr[SITE_1][bin] - rfg - ifg - iff, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
				CHECK_CLOSE(target, fmc[SITE_1][bin], error);
			}
		}
	}
}
#endif

#ifdef RAVEN_HUT_SET_READBACK_PARAMETERS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetReadbackParameters
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetReadbackParameters)
{
	// display test
	printf("##### SetReadbackParameters #######################################\n");

	PinM src = "RAVEN_2";
	PinM msr = "RAVEN_4";

	struct TEST
	{
		double sample_rate;
		int samples;
		short averages;
		double offset;
		short ratio;
		double carrier;
		int factor;
		int modulo;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
		{    32.768e6,   32768,  1,  1.101000e6, 1,     0.0, 1,    1, "----- 32.768MHz 32768 samples -------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 2,     0.0, 1,    1, "----- 1 stage of decimation ---------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 4,     0.0, 1,    1, "----- 2 stages of decimation --------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 8,     0.0, 1,    1, "----- 3 stages of decimation --------------------------------------", true  },
		{   196.608e6,  524288,  1,  1.101000e6, 1, 1.101e6, 1,    1, "----- DDC 196.608MHz 524288 samples -------------------------------", false },
		{   393.216e6,  524288,  1,  1.101000e6, 1, 1.101e6, 1,    1, "----- DDC 393.216MHz 524288 samples -------------------------------", false },
		{   245.760e6,   16384,  1,  9.525000e6, 1,     0.0, 5, 3277, "----- 1.2288GHz  --------------------------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 1, 9.525e6, 5, 3277, "----- 1.2288GHz DDC -----------------------------------------------", false },
		{   245.760e6,   16384,  1,  9.525000e6, 2, 9.525e6, 5, 3277, "----- 1.2288GHz DDC and 1 stage decimation ------------------------", false },
	};

	// setup
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loadboard
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

	// source setup
	RF.SetSource(src, -10.0, 12e9);

	// tests loop
	double error = 1.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// rf filters
		double ff = (t[i].offset <= 45e6 ? 45e6 : (t[i].offset >= 180e6 ? 180e6 : 100e6));
		RF_FILTER_TYPE ft = (t[i].offset <= 45e6 ? RF_FILTER_LOW_PASS : (t[i].offset >= 180e6 ? RF_FILTER_HIGH_PASS : RF_FILTER_NONE));

		// digitizer setup
		RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 0e6, RF_HIGH_PRECISION, t[i].averages, RF_AVERAGE_UTP, 1, false);

		// measure setup
   	RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 12e9, t[i].offset, ft, ff);

		// envelope power setup
		RF.SetMeasureEnvelopePower(msr, t[i].samples, 0, 1);

		// prepare
		RF.Prepare();

		// get calfactors
		FloatM rfcm; RF.ReadCalFactorsRF(msr, rfcm);
		double rfg = RF.GetMeasureRFGain(msr)[SITE_1];
		double ifg = RF.GetMeasureIFGain(msr)[SITE_1];
		FloatM iffg; RF.ReadCalFactorsIF(msr, t[i].offset, iffg);
		double rfcf = rfg + ifg - iffg[SITE_1];
		CHECK_CLOSE(rfcm[SITE_1], -(rfg + ifg), 1e-3);

		// get loadboard calfactor
		FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(12e9), cf, UTL_VOID);
		double target = -10.0 + MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

		// run twice
		for (int r = 0 ; r < 2 ; r++)
		{
			// start
			RF.StartMeasure(msr);

			// set readback parameters
			RF.SetReadbackParameters(msr, t[i].ratio, t[i].carrier, RF_IF_FREQUENCY, 0.0, t[i].factor, t[i].modulo);

			// get bin #
			int bin = t[i].carrier == 0.0 ? RF.GetMeasureBin(msr)[SITE_1] : 0;

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// read
				FloatM p, pu, ep; 
				RF.ReadPower(msr, p, UTL_VOID);
				CHECK_CLOSE(target, p[SITE_1], error);
				RF.ReadPowerUser(msr, t[i].offset, pu, UTL_VOID);
				CHECK_CLOSE(target, pu[SITE_1], error);
				RF.ReadEnvelopePower(msr, ep, UTL_VOID);
				// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
				if (t[i].real)
					CHECK_CLOSE(target-3.0, ep, error);
				else
					CHECK_CLOSE(target, ep[SITE_1], error);

				// read time domain
				FloatM1D tr, tc; 
				RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
				FloatS ptr = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tr[SITE_1])[bin] : MATH.PowerFFT(tr[SITE_1])[bin]);
				CHECK_CLOSE(target, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfcf, error);
				RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatS ptc = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tc[SITE_1])[bin] : MATH.PowerFFT(tc[SITE_1])[bin]);
				CHECK_CLOSE(target, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);

				// read time domain
				FloatM1D ffr, ffc, fpr, fpc, fmr, fmc; 
				RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
				if (t[i].carrier == 0.0)
					CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffr[SITE_1][bin*2]*ffr[SITE_1][bin*2] + ffr[SITE_1][bin*2+1]*ffr[SITE_1][bin*2+1]) + 1e-21)) * 10.0 - rfcf, error);
				RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
				if (t[i].carrier == 0.0)
					CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * (ffc[SITE_1][bin*2]*ffc[SITE_1][bin*2] + ffc[SITE_1][bin*2+1]*ffc[SITE_1][bin*2+1]) + 1e-21)) * 10.0, error);
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpr[SITE_1][bin] + 1e-21)) * 10.0 - rfcf, error);
				RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				CHECK_CLOSE(target, MATH.Log(FloatS(10.0 * fpc[SITE_1][bin] + 1e-21)) * 10.0, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				CHECK_CLOSE(target, fmr[SITE_1][bin] - rfcf, error);
				RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
				CHECK_CLOSE(target, fmc[SITE_1][bin], error);
			}
		}
	}
}
#endif

#ifdef RAVEN_HUT_MODULATION
//--------------------------------------------------------------------------------------------------
// Modulation
//--------------------------------------------------------------------------------------------------
TEST(Modulation)
{
  // display test
  printf("##### Modulation ##################################################\n");

  // create pins
  PinML spins = "RAVEN_2";
  PinML mpins = "RAVEN_4";

  // define setup
  RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
  RF.DefineSetup("setup", mpins, RF_MEASURE);
  RF.ResolveSetup("setup");

  // connect loadboard
  RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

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
  RF.SetSource(spins, 0.0, 10.7e9);
  
  // setup measure
  //RF.SetMeasure(mpins, RF_SCALAR, 0.0, 10.7e9, 30e3, 1, RF_AVERAGE_UTP);
  RF.SetMeasureUser (mpins, RF_SCALAR, 0.0, 10.7e9, 30e3, RF_FILTER_LOW_PASS, 40 MHz, 50 MHz );
  RF.SetDigitizer   (mpins, 80 MHz, 1048*64, 40 MHz, RF_LOW_PRECISION, 1, RF_AVERAGE_UTP, 1, false); 

  // measure
  RF.Prepare();
  TIME.Wait(0.1);
  RF.StartMeasure(mpins);
  TIME.Wait(0.1);
  FloatM2D logdbm;
  RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, logdbm, UTL_VOID);
  //logdbm.Print();

  int Ubin = (int)((30e3 - 10e3)/(80e6/(1048*64)));


  FloatS1D    logdbmS1D = logdbm[SITE_1][0];
  UnsignedM1D bin       = RF.GetMeasureBin(mpins);

  FloatS      max       = MATH.Max(logdbmS1D);
  FloatS      min       = MATH.Min(logdbmS1D);
  
  //cout << "logdbmS1D[" << bin << "] : " << logdbmS1D[bin[SITE_1][0]] << endl;
  //cout << "max : " << max << endl;
  //cout << "min : " << min << endl;
  
  RF.StopAWG      (spins, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

  RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_MODULATION_CAL_FACTORS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Modulation Cal Factors
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ModulationCalFactors)
{
  // display test
  printf("##### Modulation CalFactors #######################################\n");

  // create pins
  PinML spins = "RAVEN_2";
  PinML mpins = "RAVEN_4";

  // define setup
  RF.DefineSetup("setup", spins, RF_SOURCE_MOD);
  RF.DefineSetup("setup", mpins, RF_MEASURE);
  RF.ResolveSetup("setup");

  // connect loadboard
  RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

  // setup awg
  RF.DefineSineWaveform("wave", spins, FloatM(50e6), FloatM(1e6), FloatM(0.0), RFModulationModeS(RF_MODULATION_I_Q));
  RF.LoadWaveform("wave", RF_TONE_1);
  RF.SelectWaveform("wave", spins, RFModulationModeS(RF_MODULATION_I_Q));
  RF.ConnectAWG(spins, RF_MODULATION_I_Q, RF_TONE_1);

  EV_BreakPoint("before RF.Prepare()");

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

  RF.SetSource(spins, 0.0, 10.7e9);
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
  RF.SetMeasure(mpins, RF_SCALAR, 0.0, 10.7e9, 30e3, 1, RF_AVERAGE_UTP);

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

  // make sure gain and offset values are changed after calfactors
  CHECK( ((nomAwgGainI-calAwgGainI) == 0.0) ? false : true  );
  CHECK( ((nomAwgGainQ-calAwgGainQ) == 0.0) ? false : true  );
  CHECK( ((nomAwgOffsetI-calAwgOffsetI) == 0.0) ? false : true  );
  CHECK( ((nomAwgOffsetQ-calAwgOffsetQ) == 0.0) ? false : true  );

  TIME.Wait(0.1);
  RF.StartMeasure(mpins);
  TIME.Wait(0.1);
  FloatM2D logdbm;
  RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, logdbm, UTL_VOID);

  RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_VECTOR_1_PORT
//--------------------------------------------------------------------------------------------------
// Vector 1 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector1Port)
{
	// display test
	printf("##### Vector1Port #################################################\n");

	// define pins
	PinML mpins("RAVEN_2");

	// define setup
	RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect 75Ohm
	RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

	// build frequency list
	int numFreq = 2;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 12e9;
	frequencies[1] = 14e9;

	// perform measurement
	RF.SetMeasure1PortVector(mpins, -10.0, frequencies, 0.0, 1);
	RF.Prepare();
	RF.StartMeasure(mpins);

	// read back data
	FloatM2D msr;
	RF.Read1PortVector(mpins[0], RF_VECTOR_CARTESIAN, msr, UTL_VOID);

	// for all frequencies
	double error = 0.2;
	for (int i = 0; i< numFreq; i++)
	{
		// log frequency
		printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i]/1e9);

		// calculate expected magnitude
		FloatM1D cal;
		RF.ReadAutoCalLoadBoardFactors(mpins[0], RF_AUTOCAL_75OHM, frequencies[i], cal, UTL_VOID);
		double stdS11 = cal[SITE_1][0] * cal[SITE_1][0] + cal[SITE_1][1] * cal[SITE_1][1];

		// calculate measure magnitude
		FloatS1D S = msr[SITE_1][0].Slice(i * 2, i * 2 + 1);
		double S11 = S[0] * S[0] + S[1] * S[1];

		// check expected x measured
		CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S11))/(1-sqrt(S11)))*50.0)/(((1+sqrt(stdS11))/(1-sqrt(stdS11)))*50.0)+1e-21), 1.0);
	}

	// clean up
	RF.DeleteSetup("setup");

}
#endif

#ifdef RAVEN_HUT_VECTOR_2_PORT
//--------------------------------------------------------------------------------------------------
// Vector 2 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector2Port)
{
	// display test
	printf("##### Vector2Port #################################################\n");

	PinML mpins1("RAVEN_2");
	PinML mpins2("RAVEN_4");

	// define vector setup 
	RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect to thru 10dB
	RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

	// define frequencies
	int numFreq = 2;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 10.7e9;
	frequencies[1] = 2e9;

	// perform measurement
	RF.SetMeasure2PortVector(mpins1, mpins2, -26.0, frequencies, 0.0, 512);
	RF.Prepare();
	RF.StartMeasure(mpins1);

	// read data
	FloatM2D msr;
	RF.Read2PortVector(mpins1, mpins2, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

	// loop all frequencies
	for (short i = 0 ; i < numFreq ; i++)
	{
		// log frequency
		printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i]/10.7e9);

		// calculate expected magnitudes
		FloatM1D cal;
		RF.ReadAutoCalLoadBoardFactors(mpins1[0], mpins2[0], RF_AUTOCAL_THRU_10DB, frequencies[i], cal, UTL_VOID);
		FloatS1D stdS = cal[SITE_1];
		double stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];
		double stdS21 = stdS[2] * stdS[2] + stdS[3] * stdS[3];
		double stdS12 = stdS[4] * stdS[4] + stdS[5] * stdS[5];
		double stdS22 = stdS[6] * stdS[6] + stdS[7] * stdS[7];

		// calculate measured magnitudes
		FloatS1D S = msr[SITE_1][0].Slice(i * 8, (i + 1) * 8 - 1);
		double S11 = S[0] * S[0] + S[1] * S[1];
		double S21 = S[2] * S[2] + S[3] * S[3];
		double S12 = S[4] * S[4] + S[5] * S[5];
		double S22 = S[6] * S[6] + S[7] * S[7];

		// check expected x measured
		CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S11))/(1-sqrt(S11)))*50.0)/(((1+sqrt(stdS11))/(1-sqrt(stdS11)))*50.0)+1e-21), 1.0);
		CHECK_CLOSE(0.0, 10.0*MATH.Log(S21/stdS21+1e-21), 0.2);
		CHECK_CLOSE(0.0, 10.0*MATH.Log(S12/stdS12+1e-21), 0.2);
		CHECK_CLOSE(0.0, 10.0*log10((((1+sqrt(S22))/(1-sqrt(S22)))*50.0)/(((1+sqrt(stdS22))/(1-sqrt(stdS22)))*50.0)+1e-21), 1.0);
	}

	// clean up
	RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_TRIGGERED_MEASURE
//--------------------------------------------------------------------------------------------------
// Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasure)
{
	printf("##### Triggered Measure ###########################################\n");
	SetUnitTestCheckAdvisory(true);

	// create pins
	PinM tpin = "SYSTRIGOUT1";
	PinM spin = "RAVEN_4";
	PinM mpin = "RAVEN_2";

	// define setup
	RF.DefineSetup("setup", spin, RF_SOURCE_CW);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// connect loadboard to loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

  // get loadboard calfactor
  FloatM1D cf; 
  RF.ReadAutoCalLoadBoardFactors(spin, mpin, RF_AUTOCAL_THRU, 12e9, cf, UTL_VOID);
  double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

	// do regular measure
	RF.SetSource(spin, -10.0, 12e9);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 12e9, 3e3, 1, RF_AVERAGE_UTP);
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	FloatM power1;
	if (HUTDebug) TIME.StartTimer();
	BoolM timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power1, UTL_VOID);
		if (HUTDebug) std::cout << "2.POWER: " << power1-lb << std::endl;
		CHECK_CLOSE(-10.0, power1[SITE_1]-lb, 1.0);
	}
	CHECK_EQUAL(timeout[SITE_1], false);

  // get loadboard calfactor
  RF.ReadAutoCalLoadBoardFactors(spin, mpin, RF_AUTOCAL_THRU, 14e9, cf, UTL_VOID);
  lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;

	// do triggered measure
	RF.SetSource(spin, -15.0, 14e9);
	RF.SetMeasure(mpin, RF_SCALAR, -15.0, 14e9, 3e3, 1, RF_AVERAGE_UTP);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_2");
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_2");
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "3.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	FloatM power2;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power2, UTL_VOID);
		if (HUTDebug) std::cout << "4.POWER: " << power2-lb << std::endl;
		CHECK_CLOSE(power1[SITE_1], power2[SITE_1]-lb, 0.01);
	}
	CHECK_EQUAL(timeout[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "5.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power2, UTL_VOID);
		if (HUTDebug) std::cout << "6.POWER: " << power2-lb << std::endl;
		CHECK_CLOSE(-15.0, power2[SITE_1]-lb, 1.0);
	}
	CHECK_EQUAL(timeout[SITE_1], false);

	// clean up
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);
	RF.DeleteSetup("setup");
}
#endif


#ifdef RAVEN_HUT_TRIGGERED_MEASURE_AND_SOURCE
//--------------------------------------------------------------------------------------------------
// Triggered Measure and Source
//--------------------------------------------------------------------------------------------------
TEST(TriggeredMeasureAndSource)
{
	// display test
	printf("##### Triggered Measure And Source ################################\n");
	UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

	// pins
	PinM tpin = "SYSTRIGOUT2";
	PinM spin = "RAVEN_2";
	PinM mpin = "RAVEN_4";

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// setup src and msr
	RF.SetSource(spin, -10.0, 10.7e9);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 10e3, 0.0, RF_MODULATION_I);
	RF.DefineSineWaveform("sineWave", spin, 50e6, 10e3, 90.0, RF_MODULATION_Q);
	RF.LoadWaveform("sineWave", RF_TONE_1);
	RF.SetWaveformSampleRate("sineWave", 65.536e6, RF_MODULATION_I_Q);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q);
	RF.ConnectAWG(spin, RF_MODULATION_I_Q);
	RF.EnableModulation(spin);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 10.7e9, 1e3);

	// run 
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartAWG(spin, RF_MODULATION_I_Q);
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	BoolM timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd, UTL_VOID);
		if (HUTDebug) { std::cout << "2.POWER: " << std::endl; for (short i = 0 ; i < fd[SITE_1].GetSize() ; i++) if (fd[SITE_1][i] > -40.0) printf("  %4d %f\n", i, fd[SITE_1][i]); }
		CHECK_CLOSE(-23.0, fd[SITE_1][1091], 2.0);
		CHECK_CLOSE(-10.0, fd[SITE_1][1111], 2.0);
		FloatS1D bin = MATH.Xtrm(fd[SITE_1]);
		CHECK_EQUAL(1111, bin[1]);
	}
	RF.StopAWG(spin, RF_MODULATION_I_Q);

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 10.7e9);
	RF.SelectWaveform("sineWave", spin, RF_MODULATION_I_Q);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 10.7e9, 1e3);

	// setup triggers
	RF.ConnectTrigger(spin, DSP_TRIGGER_START, "SyncRef_SrcMsr", RF_MODULATION_I_Q, RF_TONE_1);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START, "SyncRef_SrcMsr");

	// run
	RF.Prepare();
	SYS.ConnectSyncRef(tpin, "SyncRef_SrcMsr");
	RF.StartAWG(spin, RF_MODULATION_I_Q);
	RF.StartMeasure(mpin);
	TIME.Wait(0.1);
	timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout[SITE_1], true);
	SYS.GenerateTrigger(tpin);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "3.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		FloatM1D fd;
		RF.ReadFrequencyDomain(mpin, RF_LOG_DBM, RF_DATA_CALIBRATED, fd, UTL_VOID);
		if (HUTDebug) { std::cout << "4.POWER: " << std::endl; for (short i = 0 ; i < fd[SITE_1].GetSize() ; i++) if (fd[SITE_1][i] > -40.0) printf("  %4d %f\n", i, fd[SITE_1][i]); }
		CHECK_CLOSE(-33.0, fd[SITE_1][1091], 2.0);
		CHECK_CLOSE(-20.0, fd[SITE_1][1111], 2.0);
		FloatS1D bin = MATH.Xtrm(fd[SITE_1]);
		CHECK_EQUAL(1111, bin[1]);
	}
	RF.StopAWG(spin, RF_MODULATION_I_Q);
	SYS.DisconnectSyncRef(tpin);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);

	// clean up
	RF.DisableModulation(spin);
	RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_SOURCE_TRIGGERED_MEASURE
//--------------------------------------------------------------------------------------------------
// Source Triggered Measure
//--------------------------------------------------------------------------------------------------
TEST(SourceTriggeredMeasure)
{
	// display test
	printf("##### Source Triggered Measure ####################################\n");
	UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

	// pins
	PinM spin = "RAVEN_2";
	PinM mpin = "RAVEN_4";

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// setup src and msr
	RF.SetSource(spin, -10.0, 10.7e9);
	RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
	RF.LoadWaveform("dummy", FloatM1D(32, 0.0), UTL_VOID, RF_TONE_1);
	RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 10.7e9, 1e3);

	// run
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	BoolM timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "1.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	FloatM power;
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power, UTL_VOID);
		if (HUTDebug) std::cout << "2.POWER: " << power << std::endl;
		CHECK_CLOSE(-10.0, power[SITE_1], 2.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I);

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 10.7e9);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START,    "SyncRef_SrcToMsr");
	RF.SetMeasure(mpin, RF_SCALAR, -20.0, 10.7e9, 1e3);
	RF.ConnectTrigger(spin, DSP_TRIGGER_MARKER_1, "SyncRef_SrcToMsr", RF_MODULATION_I, RF_TONE_1);

	// run (triggered)
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(0.1);
	if (HUTDebug) TIME.StartTimer();
	timeout = RF.Wait(mpin);
	if (HUTDebug) std::cout << "3.TIMEOUT: " << (timeout[SITE_1] ? "YES" : "NO") << " (" << TIME.StopTimer() << ")" << std::endl;
	CHECK_EQUAL(timeout[SITE_1], false);
	if (!timeout[SITE_1])
	{
		RF.ReadPower(mpin, power, UTL_VOID);
		if (HUTDebug) std::cout << "4.POWER: " << power << std::endl;
		CHECK_CLOSE(-20.0, power[SITE_1], 2.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I);
	RF.DisconnectTrigger(spin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);

	// clean up
	RF.DeleteWaveform("dummy");
	RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_SWG_SEQUENCE
//--------------------------------------------------------------------------------------------------
// SWG Sequence
//--------------------------------------------------------------------------------------------------
TEST(SWGSequence)
{
	printf("##### SWG Sequence ################################################\n");

	PinML srcPinML = "RAVEN_2";
	PinML msrPinML = "RAVEN_4";

	FloatS          Level     = -10.0;
	FloatS          Frequency = 10.7e9;

	FloatS    RF_iffreq     = 8.192e6;

	// ------------------------------------------------------------------------ //
	// Creat Data Arrays 
	// ------------------------------------------------------------------------ //
	UnsignedS       Samples           = 4096;
	FloatS          Sample_rate       =  65.536e6;
	FloatS          tone_amp, tone_phase, tone_freq;
	FloatS1D        tone_array_i  (Samples), tone_array_q (Samples);
	FloatS1D        I_ary  (Samples), Q_ary (Samples);

	tone_freq     = 160e3;
	tone_phase    = 0.0;
	tone_amp      = 1.0;
	IntS swg_tone_bin     = 10;	//RF_MATH.ComputeBinNumber(tone_freq , Sample_rate, Samples);  
	IntS swg_tone_bin2    = 50;	//RF_MATH.ComputeBinNumber(800e3 , Sample_rate, Samples);   

	//  CREATE I TONE
	tone_array_i                   = 0.0;
	tone_array_i[swg_tone_bin*2]   = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_i[swg_tone_bin*2+1] = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_i                   = MATH.InverseFFT (tone_array_i ); 
	I_ary                          = 0.0;
	I_ary[swg_tone_bin2*2]       = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	I_ary[swg_tone_bin2*2+1]     = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	I_ary                      = MATH.InverseFFT (I_ary );   

	//  CREATE Q TONE
	tone_phase                     = 0.0;
	tone_array_q                   = 0.0;
	tone_array_q[swg_tone_bin*2]   = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_q[swg_tone_bin*2+1] = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	tone_array_q                   = MATH.InverseFFT (tone_array_q);
	Q_ary                      = 0.0;
	Q_ary[swg_tone_bin2*2]       = MATH.Cos(MATH.Rad (tone_phase )) * (tone_amp);
	Q_ary[swg_tone_bin2*2+1]     = MATH.Sin(MATH.Rad (tone_phase )) * (tone_amp);
	Q_ary                      = MATH.InverseFFT (Q_ary);

	// ------------------------------------------------------------------------ //
	// Define Sequence 
	// ------------------------------------------------------------------------ //
	FloatS                  Ft;
	DSPSequenceSetupStruct  settings;
	DSPSequenceSetupStruct  get_sequence_wavelet_setting;
	UnsignedM               get_sequence_wavelet_count;   

	FloatM                  Pout;
	static StringS1D        get_sequences;
	FloatM                  get_AWG_interpolation_ratio, get_AWG_carrier_freq;
	FloatM1D                magfft_ary, freq_domain_array ;
	FloatM1D                time_domain_zz(Samples);

	RF.DeleteSetup ("Sequencer_Tester_setup");
	RF.DefineSetup ("Sequencer_Tester_setup", srcPinML,  RF_SOURCE_MOD);
	RF.DefineSetup ("Sequencer_Tester_setup", msrPinML, RF_MEASURE);
	RF.ResolveSetup("Sequencer_Tester_setup");
	RF.SelectSetup ("Sequencer_Tester_setup"); 

	// connect loadboard to loopback
		RF.ConnectAutoCalLoadBoard(srcPinML, msrPinML, RF_AUTOCAL_THRU);

	RF.DeleteSequence ("Myseq");
	RF.DeleteWaveform ("Sequencer_wave1");
	RF.DeleteWaveform ("Sequencer_wave2");

	RF.DefineWaveform ("Sequencer_wave1", srcPinML, Sample_rate, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q);
	RF.DefineWaveform ("Sequencer_wave2", srcPinML, Sample_rate, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q);
	RF.LoadWaveform   ("Sequencer_wave1", tone_array_i, tone_array_q, RF_TONE_1);
	RF.LoadWaveform   ("Sequencer_wave2", I_ary,        Q_ary,        RF_TONE_1);
	RF.DefineSequence ("Myseq",           srcPinML, Sample_rate, 50e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);

	settings.WaveformName   = "Sequencer_wave1";		//160khz
	settings.WaveletName    = "my_seq_label1";
	settings.NotInPhase     = false;
	settings.RepeatCount    = 1;
	settings.ExtraSamples   = 0;
	settings.EnableMarkers  = false; 
	settings.SingleShotMarkers = false;
	settings.LoopCount      = 0;
	settings.LoopToWavelet  = NULL;
	settings.EndTriggerType = DSP_TRIGGER_NONE;
	settings.EnableJump     = false;
	settings.JumpMode       = DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet   ("Myseq",settings,RF_MODULATION_I_Q);

	settings.WaveformName   = "Sequencer_wave2";	 //800khz
	settings.WaveletName    = "my_seq_label2";
	settings.NotInPhase     = false;
	settings.RepeatCount    = 1;
	settings.ExtraSamples   = 0;
	settings.EnableMarkers  = false; 
	settings.SingleShotMarkers = false;
	settings.LoopCount      = 1024;
	settings.LoopToWavelet  = "my_seq_label1";
	settings.EndTriggerType = DSP_TRIGGER_NONE;
	settings.EnableJump     = true;
	settings.JumpMode       = DSP_JUMP_SEAMLESS;
	RF.AddSequenceWavelet   ("Myseq",settings,RF_MODULATION_I_Q);

	Ft  = 10.0 *(Sample_rate/Samples);

	RF.ConnectAWG                   (srcPinML, RF_MODULATION_I_Q);
	RF.SetAWGCommonModeOffset       (srcPinML, 0.0, RF_MODULATION_I_Q);
	RF.SetAWGGain                   (srcPinML, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);

	RF.SetWaveformSampleRate        ("Myseq", Sample_rate, RF_MODULATION_I_Q);
	RF.SetWaveformFilterFrequency   ("Myseq", 50.0e6,      RF_MODULATION_I_Q);
	RF.SelectWaveform               ("Myseq", srcPinML,    RF_MODULATION_I_Q); 

	RF.SetSource                    (srcPinML,Level,Frequency );
	RF.EnableModulation             (srcPinML);

	Sample_rate         = (RF_iffreq)*(4.0);
	RF.SetMeasureUser   (msrPinML, RF_SCALAR, Level, Frequency, RF_iffreq, RF_FILTER_LOW_PASS, 25.0e6, 50e6);
	RF.SetDigitizer     (msrPinML, Sample_rate, Samples, 22.0e6, RF_HIGH_PRECISION, 10, RF_AVERAGE_UTP, 1, false);  

	/**
		 Sample_rate         = (RF_iffreq)*(4.0);
		 RF.SetMeasureUser   (msrPinML,RF_SCALAR,Level,Frequency,RF_iffreq,RF_FILTER_LOW_PASS,25.0MHz,50MHz);
		 RF.SetDigitizer     (msrPinML,Sample_rate,Samples,22.0MHz,RF_HIGH_PRECISION,utp_avg,RF_AVERAGE_UTP,1,true);  
	**/

	/**
		 Sample_rate         =MATH.Abs(RF_iffreq)*(4.0);
		 RF.SetMeasureUser   (msrPinML,RF_SCALAR,Level,Frequency,RF_iffreq,RF_FILTER_LOW_PASS,25MHz,50MHz);//,22.0MHz);
		 RF.SetDigitizer     (msrPinML,Sample_rate,Samples,22.0MHz,RF_LOW_PRECISION,utp_avg,RF_AVERAGE_UTP,1,true);//,RF_iffreq,RF_IF_FREQUENCY,0.0MHz);
	**/

	RF.Prepare();

	// SetAWGSequencerJump;  expand this portion later to test TRIGGER_NEXT
	//    RF.SetAWGSequencerJump  ( srcPinML, "my_seq_label2", RF_MODULATION_I_Q );

	TIME.Wait(10e-3);
	RF.StartAWG         (srcPinML,RF_MODULATION_I_Q);

	RF.StartMeasure     (msrPinML);
	RF.Wait             (msrPinML);
	RF.ReadTimeDomain   (msrPinML[0], RF_DATA_CALIBRATED, time_domain_zz, UTL_VOID); 
	freq_domain_array   = MATH.PowerFFT(time_domain_zz);

	int Ubin160, Lbin160, Ubin800, Lbin800;

	Lbin160 = (int)(RF_iffreq - 160e3)/(Sample_rate/Samples);
	Ubin160 = (int)(RF_iffreq + 160e3)/(Sample_rate/Samples);
	Lbin800 = (int)(RF_iffreq - 800e3)/(Sample_rate/Samples);
	Ubin800 = (int)(RF_iffreq + 800e3)/(Sample_rate/Samples);

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(msrPinML[0])->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
		SITE            siteIndex = (*iter).GetSite();
		const FloatS1D& data      = freq_domain_array[siteIndex];

		// zero out the tone bins and get average value
		FloatS1D  data_wo_tones = data;
		data_wo_tones[Lbin160] = 0.0;
		data_wo_tones[Ubin160] = 0.0;
		data_wo_tones[Lbin800] = 0.0;
		data_wo_tones[Ubin800] = 0.0;
		FloatS avgVal = MATH.Average(data_wo_tones);

		//avgVal.Print();
		//printf("data[%d] = %f\n", Lbin160, (double)data[Lbin160]);
		//printf("data[%d] = %f\n", Ubin160, (double)data[Ubin160]);
		//printf("data[%d] = %f\n", Lbin800, (double)data[Lbin800]);
		//printf("data[%d] = %f\n", Ubin800, (double)data[Ubin800]);

		// check for presence of the tones in both upper and lower bins
		CHECK((double)(data[Lbin160]+data[Ubin160])/(double)avgVal > 100);
		CHECK((double)(data[Lbin800]+data[Ubin800])/(double)avgVal > 100);

	}
	RF.StopAWG(srcPinML, RF_MODULATION_I_Q);
	RF.DisconnectAWG (srcPinML);
	RF.DisableModulation (srcPinML);
	RF.DeleteSequence ("Myseq");
	RF.DeleteWaveform ("Sequencer_wave1");
	RF.DeleteWaveform ("Sequencer_wave2");
	RF.DeleteSetup ("Sequencer_Tester_setup");

}
#endif

#ifdef RAVEN_HUT_DETECTOR
//--------------------------------------------------------------------------------------------------
// Detector
//--------------------------------------------------------------------------------------------------
TEST(Detector)
{
    // display test
    printf("##### Measure using Detector ######################################\n");

    SetUnitTestCheckAdvisory(true);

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
		//{  1, -20.0, 2.5e9, 100e0, 1, -20.0, -40.0 },
               {  9, -10.0, 3.5e9,   3e3, 1, -10.0, -40.0 },
               //{ 11,   5.0, 4.0e9, 100e3, 1,   5.0, -40.0 },
               //{ 31, -25.0, 1.5e9, 100e3, 1, -25.0, -40.0 },
               //{  7,  -5.0, 2.5e9, 100e0, 1,  -5.0, -40.0 },
               //{ 23,  10.0, 5.5e9,  10e3, 1,  10.0, -40.0 },
    };               

    // loop tests
	for (short i = 0; i < (sizeof(test) / sizeof(TEST)); i++)
    {
        // create pins
        char s[8];
        sprintf(s, "RF32_%d", test[i].port);
		PinML spin = s;
		sprintf(s, "RF32_%d", (test[i].port - 1) % 4 ? test[i].port - 2 : test[i].port + 2);
		PinML mpin = s;
        
        // define setup
		RF.DefineSetup("setup", spin, RF_SOURCE_CW);
		RF.DefineSetup("setup", mpin, RF_MEASURE_LOG_AMP);
		RF.ResolveSetup("setup");
		RF.SelectSetup("setup");

		// setup source
		RF.SetSource(spin, test[i].level, test[i].frequency);
		TIME.Wait(0.05);

		FloatM power;

		// connect loadboard to loopback
		RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

		// setup and run measure
		RF.SetMeasure(mpin, RF_SCALAR, power[SITE_1], test[i].frequency, test[i].band, test[i].averages, RF_AVERAGE_UTP);

		RF.Prepare();
		TIME.Wait(0.1);

		RF.StartMeasure(mpin);
		TIME.Wait(0.1);

		// read power
		RF.ReadPower(mpin[0], power, UTL_VOID);
		CHECK_CLOSE(test[i].power, power[SITE_1], fabs(test[i].power * 0.35));

		RF.DeleteSetup("setup");
	}
}
#endif

#ifdef RAVEN_HUT_ENVELOPE_TRIGGER
//--------------------------------------------------------------------------------------------------
// Envelope Trigger
//--------------------------------------------------------------------------------------------------
TEST(EnvelopeTrigger)
{
	// title
	printf("##### Envolope Trigger ############################################\n");

	// pins
	PinM src = "RAVEN_4";
	PinM msr = "RAVEN_2";

	// tests
	struct TEST
	{
		double level;
		double frequency;
		double rate;
		int samples;
		double offset;
		int avgs;
		bool trigger;
		double threshold;
		double window;
		double rising;
		bool timeout;
		string title;
	}
	t[] = 
	{
	 // level     freq        rate  samples   offset avgs  trigger  threshold  window  rising  timeout  title
		{ -10.0, 12.00e9,  131.072e6,   16384, 1.024e6,   1,    true,     -12.0,   8e-9,   true,   false, "----- 11GHz -10dBm 1.024MHz 128MHz 16k -20dBm 8ns rising edge -----"},
		{ -10.0, 12.00e9,  131.072e6,   16384, 1.024e6,   1,    true,      -8.0,   8e-9,   true,    true, "----- -8dBm timeout -----------------------------------------------"},
		{ -10.0, 12.00e9,  131.072e6,   16384, 1.024e6,   1,    true,     -12.0,  64e-9,   true,   false, "----- 64ns --------------------------------------------------------"},
		{ -10.0, 12.00e9,  131.072e6,   16384, 1.024e6,   1,    true,     -12.0, 512e-9,   true,    true, "----- 512ns timeout -----------------------------------------------"},
		{ -10.0, 12.00e9,  131.072e6,   16384, 1.024e6,   1,    true,     -12.0,   8e-9,  false,   false, "----- falling edge ------------------------------------------------"},
		{ -20.0, 12.00e9,  131.072e6,   16384, 1.024e6,   1,    true,     -22.0,   8e-9,   true,   false, "----- -20dBm ------------------------------------------------------"},
		{ -10.0, 10.70e9,  131.072e6,   16384, 1.024e6,   1,    true,     -12.0,   8e-9,   true,   false, "----- 10.7GHz -----------------------------------------------------"},
		{ -10.0, 14.75e9,  131.072e6,   16384, 1.024e6,   1,    true,     -12.0,   8e-9,   true,   false, "----- 14.75GHz ----------------------------------------------------"},
	//{ -10.0, 12.00e9,   32.768e6,   16384, 1.024e6,   1,    true,     -12.0,  32e-9,   true,   false, "----- 32MHz -------------------------------------------------------"},
  //{ -10.0, 12.00e9,  131.072e6,   65536, 1.024e6,   1,    true,     -12.0,   8e-9,   true,   false, "----- 64k ---------------------------------------------------------"},
	};

	// tests loop
	double error = 5.0;
	short tests = sizeof(t) / sizeof(TEST);
	for (short i = 0 ; i < tests; i++)
	{
		// title
		cout << t[i].title << endl;

		// setup
		RF.DefineSetup("setup", src, RF_SOURCE_MOD); 
		RF.DefineSetup("setup", msr, RF_MEASURE); 
		RF.ResolveSetup("setup");
		RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
		RF.DefineWaveform("wave", src, t[i].rate, 100e6, RF_MODULATION_I_Q);
		FloatM1D dataI(t[i].samples, 0.0), dataQ(t[i].samples, 0.0);
		dataI.Slice(t[i].samples/2, 3*t[i].samples/4-1) = 1.0;
		RF.LoadWaveform("wave", dataI, dataQ, RF_TONE_1);
		RF.EnableModulation(src);
		RF.ConnectAWG(src, RF_MODULATION_I_Q);
		RF.SelectWaveform("wave", src, RF_MODULATION_I_Q);
		RF.SetSource(src, t[i].level, t[i].frequency);
		RF.SetMeasureUser(msr, RF_SCALAR, t[i].level, t[i].frequency, t[i].offset, RF_FILTER_LOW_PASS, 200e6, 200e6);
		RF.SetDigitizer(msr, t[i].rate, t[i].samples/8);
		if (t[i].trigger)
		{
			RF.ConnectTrigger(msr, DSP_TRIGGER_ENVELOPE_DETECTOR, t[i].rising ? DSP_TRIGGER_RISING : DSP_TRIGGER_FALLING);
			RF.SetEnvelopeTriggerLevel(msr, t[i].threshold, t[i].window, t[i].rising ? DSP_TRIGGER_RISING : DSP_TRIGGER_FALLING, false);
		}
		RF.Prepare();
		RF.StartMeasure(msr);
		RF.StartAWG(src, RF_MODULATION_I_Q);
		TIME.Wait(0.1);
		bool timeout = RF.Wait(msr).AnyEqual(true);
		CHECK_EQUAL(t[i].timeout, timeout);
		if (!timeout)
		{
			FloatM pwr;
			RF.ReadPower(msr, pwr, UTL_VOID);
			CHECK_CLOSE(FloatM(t[i].level), pwr, error);
			FloatM1D fft;
			RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fft, UTL_VOID);
			CHECK_CLOSE(FloatM(t[i].level), fft[16], error);
		}
		RF.DisableModulation(src);
		if (t[i].trigger)
			RF.DisconnectTrigger(msr, DSP_TRIGGER_ENVELOPE_DETECTOR);
	}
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
