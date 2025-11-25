//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRF32DualLibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-04-30 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <math.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <testerbus/manager/TesterBusIf.h>

using namespace std;

bool AutoCalLoadboardOpened = false;
bool RF32IsHB = false;
bool HSBSWG = false;

namespace
{
	bool isVerbose = false; // for debug verbose mode
	UTL_DRIVER_MANAGER* dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	// return true is on simulator
	bool isSim()
	{
		static bool isSim = dvrMgr->isSimulator();
		return isSim;
	}
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Open loadboard
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetupHUT)
{
	// display test
	printf("##### Setup for HUT  ##############################################\n");

	SetUnitTestCheckAdvisory(true);

	AutoCalLoadboardOpened = false;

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

	// check sync table
	BaseSymbol* symb = TR_FindSymbol("MySyncTable");
	CHECK(symb ? ((EVO_SyncReference*)symb)->Execute() : false);

	// check for HB or HSB
	PinM p1 = "RF32_12";
	RF.Initialize();
	RF.DefineSetup("msr", p1, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasure(p1, RF_SCALAR, 0.0, 1e9, 30e3);
	RF.Prepare();
	RF32IsHB = RF.GetDigitizerConverterRate(p1) == 245.76e6;
	RF.DeleteSetup("msr");

	// Check for SWGHSB
	UnsignedSL Brdpin(1);

	StringS TesterType = SYS.GetTestHeadType();

// FIXME
//	if (TesterType == "DMDx") {
//			  if (SYS.InventoryUnitPresent("swghsb") || SYS.InventoryUnitPresent("awghsb", Brdpin)) {
//				 HSBSWG = true; 
//				 printf("#### SWGHSB PRESENT ############################\n");
//			  } else {
//				 printf("#### SWGHSB not detected in system ###########\n");
//			  }  
//	} else {
//			  Brdpin = 27; // X-series configuration for loadboard with specific slot
//			  if (SYS.InventoryUnitPresent("swghsb", Brdpin)) {
//				 HSBSWG = true; 
//				 printf("#### SWGHSB PRESENT ############################\n");
//			  } else {
//				 printf("#### SWGHSB not detected in System ###########\n");
//			  }
//
//	}
}

#if 1   
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Source
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
	// display test
	printf("##### Source ######################################################\n");

	// local data
	FloatM power;
	double error = 1.0;

	// level and frequency
	FloatM frequency(1e9);
	FloatM1D level(2);
	level[SITE_1][0] = -10.0;
	level[SITE_2][0] = -11.0;
	level[SITE_1][1] = -12.0;
	level[SITE_2][1] = -13.0;

	// pins
	PinM p13 = "RF32_13";
	PinM p57 = "RF32_57";
	PinML p1357 = p13+p57;

	// 1 tone 2 ports
	printf("----- 1 tone 2 ports ----------------------------------------------\n");
	RF.DefineSetup("setup", p13, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSource(p13, level[0], frequency);
	RF.ConnectAutoCalLoadBoard(p13, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p13, level[0], frequency, power, UTL_VOID);
	CHECK_CLOSE(level[0], power, error);

	// high snr
	printf("----- high snr ----------------------------------------------------\n");
	RF.SetSource(p13, level[0], frequency, RF_PERFORMANCE_HIGH_SNR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p13, level[0], frequency, power, UTL_VOID);
	CHECK_CLOSE(level[0], power, error);

	// interpolated
	printf("----- interpolated ------------------------------------------------\n");
	RF.SetSource(p13, level[0], frequency+10e6, RF_PERFORMANCE_HIGH_LINEARITY);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p13, level[0], frequency+10e6, power, UTL_VOID);
	CHECK_CLOSE(level[0], power, error);

	// 1 tone 4 ports split
	printf("----- 4 ports split -----------------------------------------------\n");
	RF.DefineSetup("setup", p1357, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("setup");
	RF.SetSource(p1357, level, FloatM1D(2,frequency));
	Sites sites[4] = {SITE_1+SITE_2,SITE_2,SITE_1,SITE_1+SITE_2};
	for (int s = 0; s < 4; s++)
	{
		RunTime.SetActiveSites(sites[s]);
		for (int i = 0 ; i < 2 ; i++)
		{
			RF.ConnectAutoCalLoadBoard(p1357[i], RF_AUTOCAL_POWER_SENSOR);
			TIME.Wait(1e-3);
			RF.MeasureAutoCalLoadBoardPower(p1357[i], level[i], frequency, power, UTL_VOID);
			CHECK_CLOSE(level[i], power, error);
		}
	}
	
	//// 2 tones 1 port
	//printf("----- 2 tones 1 port ----------------------------------------------\n");
	//double expected = 10.0 * log10(2.0 * pow(10.0, level / 10.0));
	//double offset = 1e6;
	//RF.DefineSetup("setup", p5, RF_SOURCE_2TONE);
	//RF.DefineSetup("setup", p7, RF_MEASURE);
	//RF.ResolveSetup("setup");
	//RF.SetSource(p5, level, frequency, level, frequency + offset);
	//RF.ConnectAutoCalLoadBoard(p5, RF_AUTOCAL_POWER_SENSOR);
	//TIME.Wait(1e-3);
	//RF.MeasureAutoCalLoadBoardPower(p5, expected, frequency, power, UTL_VOID);
	//CHECK_CLOSE(expected, power, error);
	//RF.ConnectAutoCalLoadBoard(p5, p7, RF_AUTOCAL_THRU);
	//RF.SetMeasureUser(p7, RF_SCALAR, level, frequency, 3.101e6, RF_FILTER_LOW_PASS, 20e6, 1e6);
	// RF.SetDigitizer(p7, 8.192e6, 8192, 50e6, RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 1, false);
	//RF.Prepare();
	//TIME.Wait(1e-3);
	//RF.StartMeasure(p7);
	//RF.ReadPower(p7, power, UTL_VOID);
	//FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(p5, p7, RF_AUTOCAL_THRU, FloatM(frequency), cf, UTL_VOID);
	//double lb = MATH.Log(FloatS(cf[SITE_1][2]*cf[SITE_1][2] + cf[SITE_1][3]*cf[SITE_1][3] + 1e-21)) * 10.0;
	//CHECK_CLOSE(level+lb, power, error);
	//FloatM1D pu(2);
	//FloatS1D fs(2);
	//fs[0] = 3.101e6;
	//fs[1] = fs[0] - offset;
	//RF.ReadPowerUser(p7, fs, pu, UTL_VOID);
	//CHECK_CLOSE(level+lb, pu[SITE_1][0], error);
	//CHECK_CLOSE(level+lb, pu[SITE_1][1], error);
	//FloatM1D fd1;
	//RF.ReadFrequencyDomain(p7, RF_LOG_DBM, RF_DATA_CALIBRATED, fd1, UTL_VOID);
	//CHECK_CLOSE(level+lb, fd1[SITE_1][RF.GetMeasureBin(p7)[SITE_1]], error);
	//RF.SetMeasureUser(p7, RF_SCALAR, level, frequency + offset, 3.101e6, RF_FILTER_LOW_PASS, 20e6, 1e6);
	//RF.Prepare();
	//TIME.Wait(1e-3);
	//RF.StartMeasure(p7);
	//RF.ReadPower(p7, power, UTL_VOID);
	//CHECK_CLOSE(level+lb, power, error);
	//FloatM1D fd2;
	//RF.ReadFrequencyDomain(p7, RF_LOG_DBM, RF_DATA_CALIBRATED, fd2, UTL_VOID);
	//CHECK_CLOSE(level+lb, fd2[SITE_1][RF.GetMeasureBin(p7)[SITE_1]], error);
	
	//// 2 tones 4 ports split
	//printf("----- 2 tones 4 ports split ---------------------------------------\n");
	//expected = 10.0 * log10(2.0 * pow(10.0, level / 10.0));
	//RF.DefineSetup("setup", p1357, RF_SOURCE_2TONE, RF_GEN_SPLIT);
	//RF.ResolveSetup("setup");
	//RF.SetSource(p1357, level, frequency, level, frequency + 1e6);
	//for (short i = 0 ; i < 3 ; i++)
	//{
	//	RF.ConnectAutoCalLoadBoard(p1357[i], RF_AUTOCAL_POWER_SENSOR);
	//	TIME.Wait(1e-3);
	//	RF.MeasureAutoCalLoadBoardPower(p1357[i], expected, frequency, power, UTL_VOID);
	//	CHECK_CLOSE(expected, power, error);
	//}

	// direct command
	//printf("----- command -----------------------------------------------------\n");
	//FloatS offset(5.0);
	//RF.DefineSetup("setup", p13, RF_SOURCE_CW);
	//RF.ResolveSetup("setup");
	//RF.SetSource(p13, level[0], frequency);
	//RF.SendGeneratorCommand(p13, ":SOUR:POW:LEV:IMM:AMPL?");
	//RF.ReadGeneratorResponse(p13).Print();
	//char str[100];
	//sprintf(str, ":SOUR:POW:LEV:IMM:AMPL %f", atof((const char*)(RF.ReadGeneratorResponse(p13)[SITE_1])) + (double)offset);
	//RF.SendGeneratorCommand(p13, str);
	//RF.ConnectAutoCalLoadBoard(p13, RF_AUTOCAL_POWER_SENSOR);
	//TIME.Wait(1e-3);
	//RF.MeasureAutoCalLoadBoardPower(p13, level[0]+offset, frequency, power, UTL_VOID);
	//CHECK_CLOSE(level[0]+offset, power, error);

	// level offset
	printf("----- level offset ------------------------------------------------\n");
	RF.DefineSetup("setup", p13, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
	RF.SetSourceLevelOffset(p13, 1.0);
	RF.SetSource(p13, level[0], frequency);
	RF.ConnectAutoCalLoadBoard(p13, RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
	RF.MeasureAutoCalLoadBoardPower(p13, level[0], frequency, power, UTL_VOID);
	CHECK_CLOSE(level[0]-1.0, power, error);
	RF.SetSourceLevelOffset(p13, 0.0);

	//// noise source
	//printf("----- noise source ------------------------------------------------\n");
	//RF.DefineSetup("setup", p1, RF_SOURCE_NOISE);
	//RF.DefineSetup("setup", p3, RF_MEASURE);
	//RF.ResolveSetup("setup");
	//RF.SetSourceNoise(p1, frequency);
	//RF.ConnectAutoCalLoadBoard(p1, p3, RF_AUTOCAL_THRU);
	//RF.SetMeasure(p3, RF_SCALAR, -100.0, frequency, 30e3, 1, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
	//RF.Prepare();
	//TIME.Wait(1e-3);
	//RF.StartMeasure(p3);
	//FloatM1D fdoff;
	//RF.ReadFrequencyDomain(p3, RF_LOG_DBM, RF_DATA_RAW, fdoff, UTL_VOID);
	//RF.SetNoiseSource(p1, RF_NOISE_ON);
	//RF.Prepare();
	//TIME.Wait(1e-3);
	//RF.StartMeasure(p3);
	//FloatM1D fdon;
	//RF.ReadFrequencyDomain(p3, RF_LOG_DBM, RF_DATA_RAW, fdon, UTL_VOID);
	//CHECK(MATH.Average(fdon) > MATH.Average(fdoff));
	//RF.SetNoiseSource(p1, RF_NOISE_OFF);

	// clean up
	RF.DeleteSetup("setup");
}
#endif

#if 1   
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Scalar Measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ScalarMeasure)
{
	// display test
	printf("##### Measure #####################################################\n");

	PinM spins = "RF32_24";
	PinM mpins = "RF32_13";

	struct TEST
	{
		double band;
		unsigned int avgs;
		bool utp;
		double offset;
		double rate;
		unsigned int samples;
		bool snr;
		bool async;
		double diplexer;
		double filter;
		string title;
	}
	test[] =
	{
	// band avg    utp   offset        rate sample    snr  async  dip  flt  title
		{ 1e3, 16,  true,     0.0,   0.000000,     0, false, false, 7e6, 1e6, "----- 1kHz utp ----------------------------------------------------" },
		{ 1e3, 16, false,     0.0,   0.000000,     0, false, false, 7e6, 1e6, "----- 1kHz pwr ----------------------------------------------------" },
		{ 0.0, 16,  true,     0.0,   0.000000,     0, false, false, 7e6, 1e6, "----- 0Hz utp -----------------------------------------------------" },
		{ 0.0, 16, false,     0.0,   0.000000,     0, false, false, 7e6, 1e6, "----- 0Hz pwr -----------------------------------------------------" },
		{ 1e3, 16,  true, 1.101e6,   4.0960e6,  4096, false, false, 7e6, 1e6, "----- 1kHz utp (user) ---------------------------------------------" },
		{ 1e3, 16, false, 1.101e6,   4.0960e6,  4096, false, false, 7e6, 1e6, "----- 1kHz pwr (user) ---------------------------------------------" },
		{ 0.0, 16,  true, 1.101e6,   3.5232e6,    16, false, false, 7e6, 1e6, "----- 0Hz utp (user) ----------------------------------------------" },
		{ 0.0, 16, false, 1.101e6,   3.5232e6,    16, false, false, 7e6, 1e6, "----- 0Hz pwr (user) ----------------------------------------------" },
		{ 1e3, 16,  true, 1.101e6,   4.0960e6,  4096,  true, false, 7e6, 1e6, "----- 1kHz utp high snr (user) ------------------------------------" },
		{ 1e3, 16, false, 1.101e6,   4.0960e6,  4096,  true, false, 7e6, 1e6, "----- 1kHz pwr high snr (user) ------------------------------------" },
		{ 0.0, 16,  true, 1.101e6,   3.5232e6,    16,  true, false, 7e6, 1e6, "----- 0Hz utp high snr (user) -------------------------------------" },
		{ 0.0, 16, false, 1.101e6,   3.5232e6,    16,  true, false, 7e6, 1e6, "----- 0Hz pwr high snr (user) -------------------------------------" },
		{ 1e3, 16,  true, 1.101e6,  65.5360e6, 65536, false, false, 7e6, 1e6, "----- 1kHz utp 64msps (user) --------------------------------------" },
		{ 3e3, 16,  true, 1.101e6, 196.6080e6, 65536, false, false, 7e6, 1e6, "----- 1kHz utp 192msps (user) -------------------------------------" },
		{ 1e3,  1,  true,     0.0,   0.000000,     0, false,  true, 7e6, 1e6, "----- 1kHz async --------------------------------------------------" },
	};

	// loadboard
	RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

	// setup
	RF.DefineSetup("setup", spins, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.DefineSetup("setup", mpins, RF_MEASURE);
	RF.ResolveSetup("setup");

	// source
	double level = -10.0;
	double frequency = 1e9;
	RF.SetSource(spins, level, frequency);

	// loop sites
	Sites sites[4] = {SITE_1+SITE_2,SITE_2,SITE_1,SITE_1+SITE_2};
	for (unsigned short s = 0; s < 4; s++)
	{
		// set active stites
		RunTime.SetActiveSites(sites[s]);

		// loop tests
		unsigned short tests = sizeof(test) / sizeof(TEST);
		double error = 2.0;
		for (unsigned short t = 0; t < tests; t++)
		{
			// title
			cout << test[t].title << endl;

			// measure
			if (test[t].offset == 0.0)
				RF.SetMeasure(mpins, RF_SCALAR, level, frequency, test[t].band, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER,
											test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
			else
			{
				if (test[t].band > 0.0)
					RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, false);
				else
					RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, test[t].offset, RF_IF_FREQUENCY, FloatS(0.0));
				RF.SetMeasureUser(mpins, RF_SCALAR, level, frequency, test[t].offset, test[t].filter == 1e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS, test[t].filter, test[t].diplexer,
													test[t].snr ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY, test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
			}

			// capture
			RF.Prepare();
			RF.StartMeasure(mpins);

			// bin and samples
			UnsignedS bin = RF.GetMeasureBin(mpins)[*(ActiveSites.Begin())];
			UnsignedS samples = RF.GetMeasureSamples(mpins)[*(ActiveSites.Begin())];
			FloatS if_frequency = RF.GetMeasureIFFrequency(mpins)[*(ActiveSites.Begin())];

			// calfactors
			FloatM rfg = RF.GetMeasureRFGain(mpins);
			FloatM ifg = RF.GetMeasureIFGain(mpins);

			// loadboard calfactor
			FloatM1D cf;
			RF.ReadAutoCalLoadBoardFactors(spins, mpins, RF_AUTOCAL_THRU, FloatM(frequency), cf, UTL_VOID);
			FloatM target_td = level + MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
			FloatM target_fd = target_td - (test[t].async ? 1.76 : 0.0);

			// power
			FloatM p;
			RF.ReadPower(mpins, p, UTL_VOID);
			CHECK_CLOSE(target_td, p, error);

			// power user
			FloatM pu;
			RF.ReadPowerUser(mpins, if_frequency, pu, UTL_VOID);
			CHECK_CLOSE(target_fd, pu, error);

			// time domain raw
			FloatM1D tr;
			RF.ReadTimeDomain(mpins, RF_DATA_RAW, tr, UTL_VOID);
			FloatM ptr = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
			ptr = MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg;
			CHECK_CLOSE(target_td, ptr, error);

			// time domain slice FIX ME
			FloatM1D trs;
			RF.ReadTimeDomain(mpins, 2, 3, RF_DATA_RAW, trs, UTL_VOID);
			int factor = (test[t].band == 0.0 ? 2 : 1);
			if (test[t].rate <= 105e6 && (!test[t].async) && (test[t].utp))
				CHECK_EQUAL(tr.Slice(2*factor, (2+3)*factor-1), trs);

			// time domain calibrated
			FloatM1D tc;
			RF.ReadTimeDomain(mpins, RF_DATA_CALIBRATED, tc, UTL_VOID);
			FloatM ptc = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
			ptc = MATH.Log(10.0 * ptc + 1e-21) * 10.0;
			CHECK_CLOSE(target_td, ptc, error);

			// fft raw
			if (test[t].utp && test[t].band > 0.0)
			{
				FloatM1D ffr;
				RF.ReadFrequencyDomain(mpins, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
				FloatM pffr = MATH.Log(10.0 * (ffr[bin*2]*ffr[bin*2] + ffr[bin*2+1]*ffr[bin*2+1]) + 1e-21) * 10.0 - rfg - ifg;
				CHECK_CLOSE(target_fd, pffr, error);
			}

			// fft calibrated
			if (test[t].utp && test[t].band > 0.0)
			{
				FloatM1D ffc;
				RF.ReadFrequencyDomain(mpins, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
				FloatM pffc = MATH.Log(10.0 * (ffc[bin*2]*ffc[bin*2] + ffc[bin*2+1]*ffc[bin*2+1]) + 1e-21) * 10.0;
				CHECK_CLOSE(target_fd, pffc, error);
			}

			// power fft raw
			FloatM1D fpr;
			RF.ReadFrequencyDomain(mpins, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
			FloatM pfpr = MATH.Log(10.0 * fpr[bin] + 1e-21) * 10.0 - rfg - ifg;
			CHECK_CLOSE(target_fd, pfpr, error);

			// power fft calibrated
			FloatM1D fpc;
			RF.ReadFrequencyDomain(mpins, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
			FloatM pfpc = MATH.Log(10.0 * fpc[bin] + 1e-21) * 10.0;
			CHECK_CLOSE(target_fd, pfpc, error);

			// log dBm fft raw
			FloatM1D fmr;
			RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
			FloatM pfmr = fmr[bin] - rfg - ifg;
			CHECK_CLOSE(target_fd, pfmr, error);

			// log dBm fft calibrated
			FloatM1D fmc;
			RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
			FloatM pfmc = fmc[bin];
			CHECK_CLOSE(target_fd, pfmc, error);

			// log dBc fft raw
			FloatM1D fcr;
			RF.ReadFrequencyDomain(mpins, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID);
			FloatM pfcr = fcr[bin];
			CHECK_CLOSE(0.0, pfcr, 0.0);

			// log dBc fft calibrated
			FloatM1D fcc;
			RF.ReadFrequencyDomain(mpins, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID);
			FloatM pfcc = fcc[bin];
			CHECK_CLOSE(0.0, pfcc, 0.0);
		}
	}
}
#endif

#if 1 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetDigitzer
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetDigitizer)
{
	// display test
	printf("##### SetDigitizer ################################################\n");

	PinM src = "RF32_24";
	PinM msr = "RF32_13";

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
		bool fir;
		bool hsb;
		bool hb;
		string title;
		bool real; // true if the capture will be real (not using DDC); false if the capture will be complex (using DDC)
	}
	t[] = 
	{
		// FIX ME { 763.00000e0,  1,     763, false,   1,  true, false,     0.0, 1.101000e6, false,  true, false, "----- 763Hz 763 samples -------------------------------------------", true  },
		{   4.09600e6,  1,    4096, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 4.096MHz 4096 samples ---------------------------------------", true  },
		{   8.19200e6,  1,    8192, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 8.192MHz 8192 samples ---------------------------------------", true  },
		{  16.38400e6,  1,   16384, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 16.384MHz 16384 samples -------------------------------------", true  },
		{  32.76800e6,  1,   32768, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 32.768MHz 32768 samples -------------------------------------", true  },
		{  50.00000e6,  1,   50000, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 50MHz 50k samples -------------------------------------------", true  },
		{  65.53600e6,  1,   65536, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 65.536MHz 105000 samples ------------------------------------", true  },
		{ 105.00000e6,  1,  105000, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 105MHz 105000 samples ---------------------------------------", true  },
		{ 125.00000e6,  1,  125000, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 125MHz 125000 samples ---------------------------------------", true  },
		{ 196.60800e6,  1,   65536, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 196.608MHz 65536 samples-------------------------------------", true  },
		{ 250.00000e6,  1,  250000, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 250MHz 250000 samples ---------------------------------------", true  },
		{ 327.68000e6,  1,   65536, false,   1,  true, false,     0.0, 1.100000e6, false,  true,  true, "----- 327.680MHz 65536 samples-------------------------------------", true  },
		{ 400.00000e6,  1,    4000, false,   1,  true, false,     0.0, 1.100000e6, false, false,  true, "----- 400MHz 4000 samples -----------------------------------------", true  },
		{ 688.12800e6,  1,   32768, false,   1,  true, false,     0.0, 1.092000e6, false,  true,  true, "----- 688.128MHz 32768 samples-------------------------------------", true  },
		{   4.09600e6,  1, 1048576, false,   1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 1M samples (no utp averaging) -------------------------------", true  },
		{   4.09600e6,  1,    4096, true,    1,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- low precision -----------------------------------------------", true  },
		{   4.09600e6,  1,    4096, false, 512,  true, false,     0.0, 1.101000e6, false,  true,  true, "----- 512 utp averages --------------------------------------------", true  },
		{ 100.00000e6,  1,  100000, false, 128, false, false,     0.0, 1.101000e6, false,  true,  true, "----- 128 power averages ------------------------------------------", true  },
		{ 105.00000e6,  2,  105000, false,   1,  true, false,     0.0, 1.101000e6, false,  true, false, "----- 105MHz 1 stage decimation -----------------------------------", true  },
		{ 125.00000e6,  2,  125000, false,   1,  true, false,     0.0, 1.101000e6, false, false,  true, "----- 125MHz 1 stage decimation -----------------------------------", true  },
		{ 105.00000e6, 16,  105000, false,   1,  true, false,     0.0, 1.101000e6, false,  true, false, "----- 105MHz 4 stages decimation ----------------------------------", true  },
		{ 125.00000e6, 16,  125000, false,   1,  true, false,     0.0, 1.101000e6, false, false,  true, "----- 125MHz 4 stages decimation ----------------------------------", true  },
		{ 400.00000e6, 64,  400000, false,   1,  true, false,     0.0, 1.101000e6, false, false,  true, "----- 400MHz 6 stages decimation ----------------------------------", true  },
		{  16.38400e3,  1,    4096, false,   1,  true,  true,     0.0, 1.101000e6, false,  true, false, "----- low sampling ------------------------------------------------", true  },
		{   1.22880e9,  1,   16384, false,   1,  true, false,     0.0, 9.525000e6, false, false,  true, "----- 1.25GHz undersampling ---------------------------------------", true  },
		{   4.09600e6,  1,    4096, false,   1,  true, false,     0.0, 1.101000e6,  true, false,  true, "----- FIR Filter --------------------------------------------------", true  },
		{   3.07200e6,  1,    4096, false,   1,  true, false, 1.101e6, 1.101000e6, false, false,  true, "----- DDC 3.072MHz ------------------------------------------------", false  },
		{   393.216e6,256,    1536, false,   1,  true, false, 1.101e6, 1.101000e6, false, false,  true, "----- DDC 393.216MHz ----------------------------------------------", false  },
	};

	// setup
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loadboard
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

	// source setup
	RF.SetSource(src, -10.0, 1e9);

	// loop sites
	Sites sites[4] = {SITE_1+SITE_2,SITE_2,SITE_1,SITE_1+SITE_2};
	for (unsigned short s = 0; s < 4; s++)
	{
		// set active stites
		RunTime.SetActiveSites(sites[s]);

		// tests loop
		double error = 2.0;
		short tests = sizeof(t) / sizeof(TEST);
		for (short i = 0 ; i < tests; i++)
		{
			// hb/hsb
			if ((RF32IsHB && !t[i].hb) || (!RF32IsHB && !t[i].hsb))
				continue;

			// title
			cout << t[i].title << endl;

			// measure setup
			if (t[i].sample_rate < 2.5e6)
				RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_LOW_PASS, 25e6);
			else if (t[i].sample_rate > 1e9)
				RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_LOW_PASS, 50e6, 50e6);
			else
				RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_BAND_PASS, 1e6);

			// digitizer setup
			if (t[i].decimation_ratio > 1 && t[i].carrier != 0.0)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].carrier, RF_IF_FREQUENCY, 0.0, true, true);
			else if (t[i].decimation_ratio > 1)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].decimation_ratio, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, 
												t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, t[i].low_sampling);
			else if (t[i].carrier != 0.0)
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, 
												t[i].carrier, RF_IF_FREQUENCY, 0.0, true, true);
			else
				RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 50e6, t[i].low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION, t[i].averages, t[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, 
												t[i].low_sampling);
			if (RF32IsHB)
				RF.SetMeasureEnvelopePower(msr, t[i].samples, 0, 1);
			if (RF32IsHB && t[i].fir)
				RF.EnableTimeDomainCalibration(msr);

			// start capture
			RF.Prepare();
			TIME.Wait(100e-3);
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// capture read
				FloatM p; RF.ReadPower(msr, p, UTL_VOID);
				FloatM ep; 
				if (RF32IsHB)
					RF.ReadEnvelopePower(msr, ep, UTL_VOID);
				FloatM1D tr; RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
				FloatM1D tc; RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatM1D ffr; 
				FloatM1D ffc; 
				if (t[i].utp)
				{
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
				}
				FloatM1D fpr; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				FloatM1D fpc; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				FloatM1D fmr; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				FloatM1D fmc; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);

				// loadboard calfactor
				FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
				FloatM target_td = -10.0 + MATH.Log(FloatM(cf[2]*cf[2] + cf[3]*cf[3] + 1e-21)) * 10.0;
				FloatM target_fd = target_td;

				// bin
				UnsignedS bin = RF.GetMeasureBin(msr)[*(ActiveSites.Begin())];

				// calfactors
				FloatM rfc; RF.ReadCalFactorsRF(msr, rfc);
				FloatM rfg = RF.GetMeasureRFGain(msr);
				FloatM ifg = RF.GetMeasureIFGain(msr);

				// checks
				CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);
				CHECK_CLOSE(target_td, p, error);
				if (RF32IsHB)
				{
					// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
					if (t[i].real)
						CHECK_CLOSE(target_td-3.0, ep, error);
					else
						CHECK_CLOSE(target_td, ep, error);
				}
				FloatM ptr = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);
				FloatM ptc = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);
				if (t[i].utp && t[i].carrier == 0.0)
					CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * (ffr[bin*2]*ffr[bin*2] + ffr[bin*2+1]*ffr[bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
				if (t[i].utp && t[i].carrier == 0.0)
					CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * (ffc[bin*2]*ffc[bin*2] + ffc[bin*2+1]*ffc[bin*2+1]) + 1e-21)) * 10.0, error);
				CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * fpr[bin] + 1e-21)) * 10.0 - rfg - ifg, error);
				CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * fpc[bin] + 1e-21)) * 10.0, error);
				CHECK_CLOSE(target_fd, fmr[bin] - rfg - ifg, error);
				CHECK_CLOSE(target_fd, fmc[bin], error);
			}
		}
	}
}
#endif

#if 1 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetReadbackParameters
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetReadbackParameters)
{
	// avoid HSB
	if (!RF32IsHB)
		return;

	// display test
	printf("##### SetReadbackParameters #######################################\n");

	PinM src = "RF32_24";
	PinM msr = "RF32_13";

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
		{    32.768e6,   32768,  1,  1.101000e6, 2,     0.0, 1,    1, "----- 1 stages of decimation --------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 4,     0.0, 1,    1, "----- 2 stages of decimation --------------------------------------", true  },
		{    32.768e6,   32768,  1,  1.101000e6, 8,     0.0, 1,    1, "----- 3 stages of decimation --------------------------------------", true  },
		{   196.608e6,  524288,  1,  1.101000e6, 1, 1.101e6, 1,    1, "----- DDC 196.608MHz ----------------------------------------------", true  },
		{   393.216e6,  524288,  1,  1.101000e6, 1, 1.101e6, 1,    1, "----- DDC 393.216MHz ----------------------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 1,     0.0, 5, 3277, "----- 1.25GHz undersampling ---------------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 1, 9.525e6, 5, 3277, "----- 1.25GHz undersampling ---------------------------------------", true  },
		{   245.760e6,   16384,  1,  9.525000e6, 2, 9.525e6, 5, 3277, "----- 1.25GHz undersampling ---------------------------------------", true  },
	};

	// setup
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");

	// loadboard
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);

	// source setup
	RF.SetSource(src, -10.0, 1e9);

	// loop sites
	Sites sites[4] = {SITE_1+SITE_2,SITE_2,SITE_1,SITE_1+SITE_2};
	for (unsigned short s = 0; s < 4; s++)
	{
		// activate sites
		RunTime.SetActiveSites(sites[s]);

		// tests loop
		double error = 2.0;
		short tests = sizeof(t) / sizeof(TEST);
		for (short i = 0 ; i < tests; i++)
		{
			// title
			cout << t[i].title << endl;

			// measure setup
			if (t[i].offset < 1.2e6)
				RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_BAND_PASS, 1e6);
			else if (t[i].offset < 50e6)
				RF.SetMeasureUser(msr, RF_SCALAR, -10.0, 1e9, t[i].offset, RF_FILTER_LOW_PASS, 50e6, 50e6);

			// digitizer setup
			RF.SetDigitizer(msr, t[i].sample_rate, t[i].samples, 50e6, RF_HIGH_PRECISION, t[i].averages, RF_AVERAGE_UTP, 1, false);

			// envelope power setup
			RF.SetMeasureEnvelopePower(msr, t[i].samples, 0, 1);

			// start capture
			RF.Prepare();
			TIME.Wait(100e-3);
			RF.StartMeasure(msr);

			// check timeout
			BoolM timeout = RF.Wait(msr);
			CHECK_EQUAL(BoolM(false), timeout);
			if (!(timeout.AnyEqual(true)))
			{
				// set readback parameters
				RF.SetReadbackParameters(msr, t[i].ratio, t[i].carrier, RF_IF_FREQUENCY, 0.0, t[i].factor, t[i].modulo);

				// read
				FloatM p; RF.ReadPower(msr, p, UTL_VOID);
				FloatM ep; RF.ReadEnvelopePower(msr, ep, UTL_VOID);
				FloatM1D tr; RF.ReadTimeDomain(msr, RF_DATA_RAW, tr, UTL_VOID);
				FloatM1D tc; RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatM1D ffr; RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
				FloatM1D ffc; RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
				FloatM1D fpr; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				FloatM1D fpc; RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				FloatM1D fmr; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				FloatM1D fmc; RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);

				// loadboard calfactor
				FloatM1D cf; RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, FloatM(1e9), cf, UTL_VOID);
				FloatM target_td = -10.0 + MATH.Log(FloatM(cf[2]*cf[2] + cf[3]*cf[3] + 1e-21)) * 10.0;
				FloatM target_fd = target_td;

				// bin
				UnsignedS bin = RF.GetMeasureBin(msr)[*(ActiveSites.Begin())];

				// calfactors
				FloatM rfc; RF.ReadCalFactorsRF(msr, rfc);
				FloatM rfg = RF.GetMeasureRFGain(msr);
				FloatM ifg = RF.GetMeasureIFGain(msr);

				// checks
				CHECK_CLOSE(rfc, -(rfg + ifg), 1e-3);
				CHECK_CLOSE(target_td, p, error);
				// real captures of periodic sinusoidal waveforms have 50% less (-3dB) envelope power for DIGHB
				if (t[i].real)
					CHECK_CLOSE(target_td-3.0, ep, error);
				else
					CHECK_CLOSE(target_td, ep, error);
				FloatM ptr = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg, error);
				FloatM ptc = (t[i].carrier > 0.0 ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
				CHECK_CLOSE(target_td, MATH.Log(10.0 * ptc + 1e-21) * 10.0, error);
				if (t[i].carrier == 0.0)
					CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * (ffr[bin*2]*ffr[bin*2] + ffr[bin*2+1]*ffr[bin*2+1]) + 1e-21)) * 10.0- rfg - ifg, error);
				if (t[i].carrier == 0.0)
					CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * (ffc[bin*2]*ffc[bin*2] + ffc[bin*2+1]*ffc[bin*2+1]) + 1e-21)) * 10.0, error);
				CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * fpr[bin] + 1e-21)) * 10.0 - rfg - ifg, error);
				CHECK_CLOSE(target_fd, MATH.Log(FloatM(10.0 * fpc[bin] + 1e-21)) * 10.0, error);
				CHECK_CLOSE(target_fd, fmr[bin] - rfg - ifg, error);
				CHECK_CLOSE(target_fd, fmc[bin], error);
			}
		}
	}
}
#endif

#if 1 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//  SITE Serialization Scalar Measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ScalarMeasure_SSMAP)
{
	// display test
	printf("##### Scalar Measure Site Serialization Map #######################\n");

	PinM spins = "RF32_13";
	PinM mpins = "RF32_24";

	StringS SMapBName = "Site_Map_Both";
	StringS SMapSName = "Site_Map_Single";
	StringS SMapName;

	struct TEST
	{
		double band;
		unsigned int avgs;
		bool utp;
		double offset;
		double rate;
		unsigned int samples;
		bool snr;
		bool async;
		double diplexer;
		double filter;
		string title;
	}
	test[] =
	{
	// band avgs    utp    offset         rate   samp     snr   async   dip   flt  title
		{ 1e3,	16,	true, 	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 1kHz utp ----------------------------------------------------" }, // SetMeasure
		{ 1e3,	16,	false,	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 1kHz pwr ----------------------------------------------------" }, // SetMeasure
		{ 0.0,	16,	true, 	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 0Hz utp -----------------------------------------------------" }, // SetMeasure
		{ 0.0,	16,	false,	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 0Hz pwr -----------------------------------------------------" }, // SetMeasure
		{ 1e3,	16,	true, 	1.101e6,		4.096e6,	 4096,	false,	false,	7e6,	1e6, "----- 1kHz utp (user) ---------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	false,	1.101e6,		4.096e6,	 4096,	false,	false,	7e6,	1e6, "----- 1kHz pwr (user) ---------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	true, 	1.101e6,		3.5232e6,	 	 16,	false,	false,	7e6,	1e6, "----- 0Hz utp (user) ----------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	false,	1.101e6,		3.5232e6,		 16,	false,	false,	7e6,	1e6, "----- 0Hz pwr (user) ----------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	true, 	1.101e6,		4.096e6,	 4096,	true,		false,	7e6,	1e6, "----- 1kHz utp high snr (user) ------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	false,	1.101e6,		4.096e6,	 4096,	true,		false,	7e6,	1e6, "----- 1kHz pwr high snr (user) ------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	true, 	1.101e6,		3.5232e6,		 16,	true,		false,	7e6,	1e6, "----- 0Hz utp high snr (user) -------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	false,	1.101e6,		3.5232e6,		 16,	true,		false,	7e6,	1e6, "----- 0Hz pwr high snr (user) -------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	true, 	1.101e6,	 65.536e6,	65536,	false,	false,	7e6,	1e6, "----- 1kHz utp 64msps (user) --------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 3e3,	16,	true, 	1.101e6,	196.608e6,	65536,	false,	false,	7e6,	1e6, "----- 1kHz utp 192msps (user) -------------------------------------" }, // SetMeasureUser/SetDigitizer
		//{  5e3,  16,  true,    1.1e6,  327.68e6, 65536, false, false,   7e6,  1e6, "----- 1kHz utp 320msps (user) -------------------------------------"}, // SetMeasureUser/SetDigitizer
		{	1e3,	 1,	true,		0.0,				0.0,					0,	false,	true,		7e6,	1e6,	"----- 1kHz async --------------------------------------------------" }, // SetMeasure
	};

	// loadboard
	RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

	// loop sites
	for (unsigned short s = 0; s < 3; s++)
	{
		// Switch Serializatrion Maps
		switch(s)
		{
		case 0 :
			SMapName = SMapBName;
			break;
		case 1 :
			SMapName = SMapSName;
			break;
		case 2 :
			SMapName = SMapBName;
			break;
		}
		RF.Initialize();
		RF.DefineSetup("setup", spins, RF_SOURCE_CW, RF_GEN_SPLIT);
		RF.DefineSetup("setup", mpins, RF_MEASURE);
		RF.ResolveSetup("setup", SMapName);
		SerMap SMap = SMapName;
		SerMapIter smap_iter(SMap);

		for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
		{
			// source
			double level = -10.0;
			double frequency = 1e9;
			RF.SetSource(spins, level, frequency);

			// loop tests
			unsigned short tests = sizeof(test) / sizeof(TEST);
			double error = 2.0;
			for (unsigned short t = 0; t < tests; t++)
			{
				// title
				cout << test[t].title << endl;

				// measure
				if (test[t].offset == 0.0)
					RF.SetMeasure(mpins, RF_SCALAR, level, frequency, test[t].band, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER,
												test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
				else
				{
					if (test[t].band > 0.0)
						RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, false);
					else
						RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, test[t].offset, RF_IF_FREQUENCY, FloatS(0.0));
					RF.SetMeasureUser(mpins, RF_SCALAR, level, frequency, test[t].offset, test[t].filter == 1e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS, test[t].filter, test[t].diplexer,
														test[t].snr ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY, test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
				}

				// capture
				RF.Prepare();
				RF.StartMeasure(mpins);

				// bin and samples
				UnsignedS bin = RF.GetMeasureBin(mpins)[*(ActiveSites.Begin())];
				UnsignedS samples = RF.GetMeasureSamples(mpins)[*(ActiveSites.Begin())];
				FloatS if_frequency = RF.GetMeasureIFFrequency(mpins)[*(ActiveSites.Begin())];

				// calfactors
				FloatM rfg = RF.GetMeasureRFGain(mpins);
				FloatM ifg = RF.GetMeasureIFGain(mpins);

				// loadboard calfactor
				FloatM1D cf;
				RF.ReadAutoCalLoadBoardFactors(spins, mpins, RF_AUTOCAL_THRU, FloatM(frequency), cf, UTL_VOID);
				FloatM target_td = level + MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
				FloatM target_fd = target_td - (test[t].async ? 1.76 : 0.0);

				// power
				FloatM p;
				RF.ReadPower(mpins, p, UTL_VOID);
				CHECK_CLOSE(target_td, p, error);

				// power user
				FloatM pu;
				RF.ReadPowerUser(mpins, if_frequency, pu, UTL_VOID);
				CHECK_CLOSE(target_fd, pu, error);

				// time domain raw
				FloatM1D tr;
				RF.ReadTimeDomain(mpins, RF_DATA_RAW, tr, UTL_VOID);
				FloatM ptr = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
				ptr = MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg;
				CHECK_CLOSE(target_td, ptr, error);

				// time domain slice
				FloatM1D trs;
				RF.ReadTimeDomain(mpins, 2, 3, RF_DATA_RAW, trs, UTL_VOID);
				//CHECK_EQUAL(trs, tr.Slice(2*(test[t].band==0.0?2:1), (2+3)*(test[t].band==0.0?2:1)-1));

				// time domain calibrated
				FloatM1D tc;
				RF.ReadTimeDomain(mpins, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatM ptc = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
				ptc = MATH.Log(10.0 * ptc + 1e-21) * 10.0;
				CHECK_CLOSE(target_td, ptc, error);

#if 0 // FIX ME
				// fft raw
				if (test[t].utp && test[t].band > 0.0)
				{
					FloatM1D ffr;
					RF.ReadFrequencyDomain(mpins, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					FloatM ffrr = ffr[bin*2] / (samples / 2);
					FloatM ffri = ffr[bin*2+1] / (samples / 2);
					FloatM pffr = MATH.Log(10.0 * (ffrr*ffrr + ffri*ffri) + 1e-21) * 10.0 - rfg - ifg;
					CHECK_CLOSE(target_fd, pffr, error);
				}

				// fft calibrated
				if (test[t].utp && test[t].band > 0.0)
				{
					FloatM1D ffc;
					RF.ReadFrequencyDomain(mpins, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
					FloatM ffcr = ffc[bin*2] / (samples / 2);
					FloatM ffci = ffc[bin*2+1] / (samples / 2);
					FloatM pffc = MATH.Log(10.0 * (ffcr*ffcr + ffci*ffci) + 1e-21) * 10.0;
					CHECK_CLOSE(target_fd, pffc, error);
				}
#endif

				// power fft raw
				FloatM1D fpr;
				RF.ReadFrequencyDomain(mpins, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				FloatM pfpr = MATH.Log(10.0 * fpr[bin] + 1e-21) * 10.0 - rfg - ifg;
				CHECK_CLOSE(target_fd, pfpr, error);

				// power fft calibrated
				FloatM1D fpc;
				RF.ReadFrequencyDomain(mpins, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				FloatM pfpc = MATH.Log(10.0 * fpc[bin] + 1e-21) * 10.0;
				CHECK_CLOSE(target_fd, pfpc, error);

				// log dBm fft raw
				FloatM1D fmr;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				FloatM pfmr = fmr[bin] - rfg - ifg;
				CHECK_CLOSE(target_fd, pfmr, error);

				// log dBm fft calibrated
				FloatM1D fmc;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
				FloatM pfmc = fmc[bin];
				CHECK_CLOSE(target_fd, pfmc, error);

				// log dBc fft raw
				FloatM1D fcr;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID);
				FloatM pfcr = fcr[bin];
				CHECK_CLOSE(0.0, pfcr, 0.0);

				// log dBc fft calibrated
				FloatM1D fcc;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID);
				FloatM pfcc = fcc[bin];
				CHECK_CLOSE(0.0, pfcc, 0.0);
			}
		}
		RF.DeleteSetup("setup");

	}
}
#endif


#if 1   
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PIN Serialization Scalar Measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ScalarMeasure_PSMAP)
{
	// display test
	printf("##### Scalar Measure Pin Serialization Map ########################\n");

	PinM spins = "RF32_13";
	PinM mpins = "RF32_24";

	StringS SMapBName = "Pin_Ser_Map_Both";
	StringS SMapSName = "Pin_Ser_Map_Single";
	StringS SMapName;

	struct TEST
	{
		double band;
		unsigned int avgs;
		bool utp;
		double offset;
		double rate;
		unsigned int samples;
		bool snr;
		bool async;
		double diplexer;
		double filter;
		string title;
	}
	test[] =
	{
	// band avgs    utp    offset         rate   samp     snr   async   dip   flt  title
		{ 1e3,	16,	true, 	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 1kHz utp ----------------------------------------------------" }, // SetMeasure
		{ 1e3,	16,	false,	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 1kHz pwr ----------------------------------------------------" }, // SetMeasure
		{ 0.0,	16,	true, 	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 0Hz utp -----------------------------------------------------" }, // SetMeasure
		{ 0.0,	16,	false,	0.0,				0.0,					0,	false,	false,	7e6,	1e6, "----- 0Hz pwr -----------------------------------------------------" }, // SetMeasure
		{ 1e3,	16,	true, 	1.101e6,		4.096e6,	 4096,	false,	false,	7e6,	1e6, "----- 1kHz utp (user) ---------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	false,	1.101e6,		4.096e6,	 4096,	false,	false,	7e6,	1e6, "----- 1kHz pwr (user) ---------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	true, 	1.101e6,		3.5232e6,	 	 16,	false,	false,	7e6,	1e6, "----- 0Hz utp (user) ----------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	false,	1.101e6,		3.5232e6,		 16,	false,	false,	7e6,	1e6, "----- 0Hz pwr (user) ----------------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	true, 	1.101e6,		4.096e6,	 4096,	true,		false,	7e6,	1e6, "----- 1kHz utp high snr (user) ------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	false,	1.101e6,		4.096e6,	 4096,	true,		false,	7e6,	1e6, "----- 1kHz pwr high snr (user) ------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	true, 	1.101e6,		3.5232e6,		 16,	true,		false,	7e6,	1e6, "----- 0Hz utp high snr (user) -------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 0.0,	16,	false,	1.101e6,		3.5232e6,		 16,	true,		false,	7e6,	1e6, "----- 0Hz pwr high snr (user) -------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 1e3,	16,	true, 	1.101e6,	 65.536e6,	65536,	false,	false,	7e6,	1e6, "----- 1kHz utp 64msps (user) --------------------------------------" }, // SetMeasureUser/SetDigitizer
		{ 3e3,	16,	true, 	1.101e6,	196.608e6,	65536,	false,	false,	7e6,	1e6, "----- 1kHz utp 192msps (user) -------------------------------------" }, // SetMeasureUser/SetDigitizer
		//{  5e3,  16,  true,    1.1e6,  327.68e6, 65536, false, false,   7e6,  1e6, "----- 1kHz utp 320msps (user) -------------------------------------"}, // SetMeasureUser/SetDigitizer
		{	1e3,	 1,	true,		0.0,				0.0,					0,	false,	true,		7e6,	1e6,	"----- 1kHz async --------------------------------------------------" }, // SetMeasure
	};

	// loadboard
	RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);

	// loop sites
	for (unsigned short s = 0; s < 3; s++)
	{
		// Switch Serializatrion Maps
		switch(s)
		{
		case 0 :
			SMapName = SMapBName;
			break;
		case 1 :
			SMapName = SMapSName;
			break;
		case 2 :
			SMapName = SMapBName;
			break;
		}
		RF.Initialize();
		RF.DefineSetup("setup", spins, RF_SOURCE_CW, RF_GEN_SPLIT);
		RF.DefineSetup("setup", mpins, RF_MEASURE);
		RF.ResolveSetup("setup", SMapName);
		SerMap SMap = SMapName;
		SerMapIter smap_iter(SMap);

		for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
		{
			//             cout << "Pin Map Loops,  src pins " << spins << "  Meas pins " << mpins << endl;
			// source
			double level = -10.0;
			double frequency = 1e9;
			RF.SetSource(spins, level, frequency);

			// loop tests
			unsigned short tests = sizeof(test) / sizeof(TEST);
			double error = 2.0;
			for (unsigned short t = 0; t < tests; t++)
			{
				// title
				cout << test[t].title << endl;

				// measure
				if (test[t].offset == 0.0)
					RF.SetMeasure(mpins, RF_SCALAR, level, frequency, test[t].band, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER,
												test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
				else
				{
					if (test[t].band > 0.0)
						RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, false);
					else
						RF.SetDigitizer(mpins, test[t].rate, test[t].samples, 50e6, RF_HIGH_PRECISION, test[t].avgs, test[t].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, 1, test[t].offset, RF_IF_FREQUENCY, FloatS(0.0));
					RF.SetMeasureUser(mpins, RF_SCALAR, level, frequency, test[t].offset, test[t].filter == 1e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS, test[t].filter, test[t].diplexer,
														test[t].snr ? RF_PERFORMANCE_HIGH_SNR : RF_PERFORMANCE_HIGH_LINEARITY, test[t].async ? RF_SYNC_MODE_ASYNCHRONOUS : RF_SYNC_MODE_SYNCHRONOUS);
				}

				// capture
				RF.Prepare();
				RF.StartMeasure(mpins);

				// bin and samples
				UnsignedS bin = RF.GetMeasureBin(mpins)[*(ActiveSites.Begin())];
				UnsignedS samples = RF.GetMeasureSamples(mpins)[*(ActiveSites.Begin())];
				FloatS if_frequency = RF.GetMeasureIFFrequency(mpins)[*(ActiveSites.Begin())];

				// calfactors
				FloatM rfg = RF.GetMeasureRFGain(mpins);
				FloatM ifg = RF.GetMeasureIFGain(mpins);

				// loadboard calfactor
				FloatM1D cf;
				RF.ReadAutoCalLoadBoardFactors(spins, mpins, RF_AUTOCAL_THRU, FloatM(frequency), cf, UTL_VOID);
				FloatM target_td = level + MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
				FloatM target_fd = target_td - (test[t].async ? 1.76 : 0.0);

				// power
				FloatM p;
				RF.ReadPower(mpins, p, UTL_VOID);
				CHECK_CLOSE(target_td, p, error);

				// power user
				FloatM pu;
				RF.ReadPowerUser(mpins, if_frequency, pu, UTL_VOID);
				CHECK_CLOSE(target_fd, pu, error);

				// time domain raw
				FloatM1D tr;
				RF.ReadTimeDomain(mpins, RF_DATA_RAW, tr, UTL_VOID);
				FloatM ptr = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tr)[bin] : MATH.PowerFFT(tr)[bin]);
				ptr = MATH.Log(10.0 * ptr + 1e-21) * 10.0 - rfg - ifg;
				CHECK_CLOSE(target_td, ptr, error);

				// time domain slice
				FloatM1D trs;
				RF.ReadTimeDomain(mpins, 2, 3, RF_DATA_RAW, trs, UTL_VOID);
				//CHECK_EQUAL(trs, tr.Slice(2*(test[t].band==0.0?2:1), (2+3)*(test[t].band==0.0?2:1)-1));

				// time domain calibrated
				FloatM1D tc;
				RF.ReadTimeDomain(mpins, RF_DATA_CALIBRATED, tc, UTL_VOID);
				FloatM ptc = (test[t].band == 0.0 ? MATH.ComplexPowerFFT(tc)[bin] : MATH.PowerFFT(tc)[bin]);
				ptc = MATH.Log(10.0 * ptc + 1e-21) * 10.0;
				CHECK_CLOSE(target_td, ptc, error);

#if 0 // FIX ME
				// fft raw
				if (test[t].utp && test[t].band > 0.0)
				{
					FloatM1D ffr;
					RF.ReadFrequencyDomain(mpins, RF_FFT, RF_DATA_RAW, ffr, UTL_VOID);
					FloatM ffrr = ffr[bin*2] / (samples / 2);
					FloatM ffri = ffr[bin*2+1] / (samples / 2);
					FloatM pffr = MATH.Log(10.0 * (ffrr*ffrr + ffri*ffri) + 1e-21) * 10.0 - rfg - ifg;
					CHECK_CLOSE(target_fd, pffr, error);
				}

				// fft calibrated
				if (test[t].utp && test[t].band > 0.0)
				{
					FloatM1D ffc;
					RF.ReadFrequencyDomain(mpins, RF_FFT, RF_DATA_CALIBRATED, ffc, UTL_VOID);
					FloatM ffcr = ffc[bin*2] / (samples / 2);
					FloatM ffci = ffc[bin*2+1] / (samples / 2);
					FloatM pffc = MATH.Log(10.0 * (ffcr*ffcr + ffci*ffci) + 1e-21) * 10.0;
					CHECK_CLOSE(target_fd, pffc, error);
				}
#endif

				// power fft raw
				FloatM1D fpr;
				RF.ReadFrequencyDomain(mpins, RF_POWER_FFT, RF_DATA_RAW, fpr, UTL_VOID);
				FloatM pfpr = MATH.Log(10.0 * fpr[bin] + 1e-21) * 10.0 - rfg - ifg;
				CHECK_CLOSE(target_fd, pfpr, error);

				// power fft calibrated
				FloatM1D fpc;
				RF.ReadFrequencyDomain(mpins, RF_POWER_FFT, RF_DATA_CALIBRATED, fpc, UTL_VOID);
				FloatM pfpc = MATH.Log(10.0 * fpc[bin] + 1e-21) * 10.0;
				CHECK_CLOSE(target_fd, pfpc, error);

				// log dBm fft raw
				FloatM1D fmr;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_RAW, fmr, UTL_VOID);
				FloatM pfmr = fmr[bin] - rfg - ifg;
				CHECK_CLOSE(target_fd, pfmr, error);

				// log dBm fft calibrated
				FloatM1D fmc;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBM, RF_DATA_CALIBRATED, fmc, UTL_VOID);
				FloatM pfmc = fmc[bin];
				CHECK_CLOSE(target_fd, pfmc, error);

				// log dBc fft raw
				FloatM1D fcr;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBC, RF_DATA_RAW, fcr, UTL_VOID);
				FloatM pfcr = fcr[bin];
				CHECK_CLOSE(0.0, pfcr, 0.0);

				// log dBc fft calibrated
				FloatM1D fcc;
				RF.ReadFrequencyDomain(mpins, RF_LOG_DBC, RF_DATA_CALIBRATED, fcc, UTL_VOID);
				FloatM pfcc = fcc[bin];
				CHECK_CLOSE(0.0, pfcc, 0.0);
			}
		}
		RF.DeleteSetup("setup");

	}
}
#endif


#if 1   
//--------------------------------------------------------------------------------------------------
// Vector 1 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector1Port)
{
	// display test
	printf("##### Vector1Port #################################################\n");

	// define pins
	PinM mpins = "RF32_13";

	// define setup
	RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect 75Ohm
	RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

	// build frequency list
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;
	frequencies[2] = 4e9;

	// loop sites
	double error = 0.2;
	for (unsigned short s = 0; s < 4; s++)
	{
		// activate sites
		switch(s)
		{
		case 0 :
			RunTime.SetActiveSites(SITE_1 + SITE_2);
			break;
		case 1 :
			RunTime.SetActiveSites(SITE_2);
			break;
		case 2 :
			RunTime.SetActiveSites(SITE_1);
			break;
		case 3 :
			RunTime.SetActiveSites(SITE_1 + SITE_2);
			break;
		}

		// perform measurement
		RF.SetMeasure1PortVector(mpins, -25.0, frequencies, 0.0, 1);
		RF.Prepare();
		RF.StartMeasure(mpins);
		TIME.Wait(100e-3);

		// read back data
		FloatM2D msr;
		RF.Read1PortVector(mpins, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

		// for all frequencies
		for (int i = 0; i < numFreq; i++)
		{
			// log frequency
			printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i] / 1e9);

			// calculate expected magnitude
			FloatM1D stdS;
			RF.ReadAutoCalLoadBoardFactors(mpins, RF_AUTOCAL_75OHM, FloatM(frequencies[i]), stdS, UTL_VOID);
			FloatM stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];

			// calculate measure magnitude
			FloatM1D S = msr[0].Slice(i * 2, i * 2 + 1);
			FloatM S11 = S[0] * S[0] + S[1] * S[1];

			// check expected x measured
			CHECK_CLOSE(0.0, 10.0*MATH.Log((((1+MATH.Sqrt(S11))/(1-MATH.Sqrt(S11)))*50.0)/(((1+MATH.Sqrt(stdS11))/(1-MATH.Sqrt(stdS11)))*50.0)+1e-21), 1.0);
		}
	}

	// clean up
	RF.DeleteSetup("setup");

}
#endif


#if 1   
//--------------------------------------------------------------------------------------------------
//  SITE Serialization Vector 1 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector1Port_SSMAP)
{
	// display test
	printf("##### Vector1Port Site Serialization Maps #########################\n");

	// define pins
	PinM mpins = "RF32_13";

	StringS SMapBName = "Site_Map_Both";
	StringS SMapSName = "Site_Map_Single";
	StringS SMapName;

	// 	// define setup
	// 	RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);

	// connect 75Ohm
	RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

	// build frequency list
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;
	frequencies[2] = 4e9;

	// loop sites
	double error = 0.2;
	for (unsigned short s = 0; s < 3; s++)
	{
		// Switch Serializatrion Maps
		switch(s)
		{
		case 0 :
			SMapName = SMapBName;
			break;
		case 1 :
			SMapName = SMapSName;
			break;
		case 2 :
			SMapName = SMapBName;
			break;
		}

		// define setup
		RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);
		RF.ResolveSetup("setup", SMapName);

		SerMap SMap = SMapName;
		SerMapIter smap_iter(SMap);

		for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
		{
			// perform measurement
			RF.SetMeasure1PortVector(mpins, -25.0, frequencies, 0.0, 1);
			RF.Prepare();
			RF.StartMeasure(mpins);
			TIME.Wait(100e-3);

			// read back data
			FloatM2D msr;
			RF.Read1PortVector(mpins, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

			// for all frequencies
			for (int i = 0; i < numFreq; i++)
			{
				// log frequency
				printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i] / 1e9);

				// calculate expected magnitude
				FloatM1D stdS;
				RF.ReadAutoCalLoadBoardFactors(mpins, RF_AUTOCAL_75OHM, FloatM(frequencies[i]), stdS, UTL_VOID);
				FloatM std_mag = stdS[0] * stdS[0] + stdS[1] * stdS[1];

				// calculate measure magnitude
				FloatM1D S = msr[0].Slice(i * 2, i * 2 + 1);
				FloatM msr_mag = S[0] * S[0] + S[1] * S[1];

				// check expected x measured
				CHECK_CLOSE(0.0, 10.0*MATH.Log((((1+MATH.Sqrt(msr_mag))/(1-MATH.Sqrt(msr_mag)))*50.0)/(((1+MATH.Sqrt(std_mag))/(1-MATH.Sqrt(std_mag)))*50.0)+1e-21), 1.0);
				//CHECK_CLOSE(std_mag, msr_mag, std_mag * error);
			}
		}
		RF.DeleteSetup("setup");
	}


}
#endif


#if 1   
//--------------------------------------------------------------------------------------------------
//  PIN Serialization Vector 1 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector1Port_PSMAP)
{
	// display test
	printf("##### Vector1Port Pin Serialization Maps ##########################\n");

	// define pins
	PinM mpins = "RF32_13";

	StringS SMapBName = "Pin_Ser_Map_Both";
	StringS SMapSName = "Pin_Ser_Map_Single";
	StringS SMapName;

	// 	// define setup
	// 	RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);

	// connect 75Ohm
	RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

	// build frequency list
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;
	frequencies[2] = 4e9;

	// loop sites
	double error = 0.2;
	for (unsigned short s = 0; s < 3; s++)
	{
		// Switch Serializatrion Maps
		switch(s)
		{
		case 0 :
			SMapName = SMapBName;
			break;
		case 1 :
			SMapName = SMapSName;
			break;
		case 2 :
			SMapName = SMapBName;
			break;
		}

		// define setup
		RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);
		RF.ResolveSetup("setup", SMapName);

		SerMap SMap = SMapName;
		SerMapIter smap_iter(SMap);

		for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
		{
			// perform measurement
			RF.SetMeasure1PortVector(mpins, -25.0, frequencies, 0.0, 1);
			RF.Prepare();
			RF.StartMeasure(mpins);
			TIME.Wait(100e-3);

			// read back data
			FloatM2D msr;
			RF.Read1PortVector(mpins, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

			// for all frequencies
			for (int i = 0; i < numFreq; i++)
			{
				// log frequency
				printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i] / 1e9);

				// calculate expected magnitude
				FloatM1D stdS;
				RF.ReadAutoCalLoadBoardFactors(mpins, RF_AUTOCAL_75OHM, FloatM(frequencies[i]), stdS, UTL_VOID);
				FloatM std_mag = stdS[0] * stdS[0] + stdS[1] * stdS[1];

				// calculate measure magnitude
				FloatM1D S = msr[0].Slice(i * 2, i * 2 + 1);
				FloatM msr_mag = S[0] * S[0] + S[1] * S[1];

				// check expected x measured
				CHECK_CLOSE(0.0, 10.0*MATH.Log((((1+MATH.Sqrt(msr_mag))/(1-MATH.Sqrt(msr_mag)))*50.0)/(((1+MATH.Sqrt(std_mag))/(1-MATH.Sqrt(std_mag)))*50.0)+1e-21), 1.0);
				//CHECK_CLOSE(std_mag, msr_mag, std_mag * error);
			}
		}
		RF.DeleteSetup("setup");
	}


}
#endif


#if 1   
//--------------------------------------------------------------------------------------------------
// Vector 2 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector2Port)
{
	// display test
	printf("##### Vector2Port #################################################\n");

	PinM mpins2 = "RF32_13";
	PinM mpins1 = "RF32_24";

	// 	// define vector setup
	RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

	// connect to thru 10dB
	RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

	// define frequencies
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;
	frequencies[2] = 4e9;

	// loop sites
	for (unsigned short s = 0; s < 4; s++)
	{
		// activate sites
		switch(s)
		{
			case 0 : RunTime.SetActiveSites(SITE_1 + SITE_2); break;
			case 1 : RunTime.SetActiveSites(SITE_2);          break;
			case 2 : RunTime.SetActiveSites(SITE_1);					break;
			case 3 : RunTime.SetActiveSites(SITE_1 + SITE_2); break;
		}

		// perform measurement
		RF.SetMeasure2PortVector(mpins1, mpins2, -26.0, frequencies, 0.0, 512);
		TIME.Wait(100e-3);
		RF.Prepare();

		RF.StartMeasure(mpins1);
		TIME.Wait(100e-3);

		// read data
		FloatM2D msr;
		RF.Read2PortVector(mpins1, mpins2, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

		// loop all frequencies
		for (short i = 0; i < numFreq; i++)
		{
			// log frequency
			printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i] / 1e9);

			// calculate expected magnitudes
			FloatM1D stdS;
			RF.ReadAutoCalLoadBoardFactors(mpins1, mpins2, RF_AUTOCAL_THRU_10DB, FloatM(frequencies[i]), stdS, UTL_VOID);
			FloatM stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];
			FloatM stdS21 = stdS[2] * stdS[2] + stdS[3] * stdS[3];
			FloatM stdS12 = stdS[4] * stdS[4] + stdS[5] * stdS[5];
			FloatM stdS22 = stdS[6] * stdS[6] + stdS[7] * stdS[7];

			// calculate measured magnitudes
			FloatM1D S = msr[0].Slice(i * 8, (i + 1) * 8 - 1);
			FloatM S11 = S[0] * S[0] + S[1] * S[1];
			FloatM S21 = S[2] * S[2] + S[3] * S[3];
			FloatM S12 = S[4] * S[4] + S[5] * S[5];
			FloatM S22 = S[6] * S[6] + S[7] * S[7];

			// check expected x measured
			CHECK_CLOSE(0.0, 10.0 * MATH.Log((((1 + MATH.Sqrt(S11)) / (1 - MATH.Sqrt(S11))) * 50.0) / (((1 + MATH.Sqrt(stdS11)) / (1 - MATH.Sqrt(stdS11))) * 50.0) + 1e-21), 1.0);
			CHECK_CLOSE(0.0, 10.0 * MATH.Log(1.0 - ((stdS[2] - S[2]) * (stdS[2] - S[2]) + (stdS[3] - S[3]) * (stdS[3] - S[3])) / stdS21 + 1e-21), 0.3);
			CHECK_CLOSE(0.0, 10.0 * MATH.Log(1.0 - ((stdS[4] - S[4]) * (stdS[4] - S[4]) + (stdS[5] - S[5]) * (stdS[5] - S[5])) / stdS12 + 1e-21), 0.3);
			CHECK_CLOSE(0.0, 10.0 * MATH.Log((((1 + MATH.Sqrt(S22)) / (1 - MATH.Sqrt(S22))) * 50.0) / (((1 + MATH.Sqrt(stdS22)) / (1 - MATH.Sqrt(stdS22))) * 50.0) + 1e-21), 1.0);
			CHECK_CLOSE(0.0, 10.0*MATH.Log(S21/stdS21+1e-21), 0.3);
			CHECK_CLOSE(0.0, 10.0*MATH.Log(S12/stdS12+1e-21), 0.3);
		}
	}

	// clean up
	RF.DeleteSetup("setup");
}
#endif

#if 1   
//--------------------------------------------------------------------------------------------------
//  SITE Serialization Vector 2 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector2Port_SSMAP)
{
	// display test
	printf("##### Vector2Port SITE Serialization Maps #########################\n");

	StringS SMapBName = "Site_Map_Both";
	StringS SMapSName = "Site_Map_Single";
	StringS SMapName;

	PinM mpins2 = "RF32_13";
	PinM mpins1 = "RF32_24";

	RunTime.SetActiveSites(SITE_1 + SITE_2);

	// connect to thru 10dB
	RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

	// define frequencies
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;
	frequencies[2] = 4e9;

	// loop sites
	for (unsigned short s = 0; s < 3; s++)
	{
		// Switch Serializatrion Maps
		switch(s)
		{
			case 0 : SMapName = SMapBName; break;
			case 1 : SMapName = SMapSName; break;
			case 2 : SMapName = SMapBName; break;
		}

		// define vector setup
		RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_VECTOR);
		RF.ResolveSetup("setup", SMapName);

		SerMap SMap = SMapName;
		SerMapIter smap_iter(SMap);

		for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
		{
			// perform measurement
			RF.SetMeasure2PortVector(mpins1, mpins2, -26.0, frequencies, 0.0, 512);
			TIME.Wait(100e-3);
			RF.Prepare();

			RF.StartMeasure(mpins1);
			TIME.Wait(100e-3);

			// read data
			FloatM2D msr;
			RF.Read2PortVector(mpins1, mpins2, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

			if (!isSim())
			{
				// loop all frequencies
				for (short i = 0; i < numFreq; i++)
				{
					// log frequency
					printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i] / 1e9);

					// calculate expected magnitudes
					FloatM1D stdS;
					RF.ReadAutoCalLoadBoardFactors(mpins1, mpins2, RF_AUTOCAL_THRU_10DB, FloatM(frequencies[i]), stdS, UTL_VOID);
					FloatM stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];
					FloatM stdS21 = stdS[2] * stdS[2] + stdS[3] * stdS[3];
					FloatM stdS12 = stdS[4] * stdS[4] + stdS[5] * stdS[5];
					FloatM stdS22 = stdS[6] * stdS[6] + stdS[7] * stdS[7];

					// calculate measured magnitudes
					FloatM1D S = msr[0].Slice(i * 8, (i + 1) * 8 - 1);
					FloatM S11 = S[0] * S[0] + S[1] * S[1];
					FloatM S21 = S[2] * S[2] + S[3] * S[3];
					FloatM S12 = S[4] * S[4] + S[5] * S[5];
					FloatM S22 = S[6] * S[6] + S[7] * S[7];

					// check expected x measured
					CHECK_CLOSE(0.0, 10.0 * MATH.Log((((1 + MATH.Sqrt(S11)) / (1 - MATH.Sqrt(S11))) * 50.0) / (((1 + MATH.Sqrt(stdS11)) / (1 - MATH.Sqrt(stdS11))) * 50.0) + 1e-21), 1.0);
					CHECK_CLOSE(0.0, 10.0 * MATH.Log(1.0 - ((stdS[2] - S[2]) * (stdS[2] - S[2]) + (stdS[3] - S[3]) * (stdS[3] - S[3])) / stdS21 + 1e-21), 0.3);
					CHECK_CLOSE(0.0, 10.0 * MATH.Log(1.0 - ((stdS[4] - S[4]) * (stdS[4] - S[4]) + (stdS[5] - S[5]) * (stdS[5] - S[5])) / stdS12 + 1e-21), 0.3);
					CHECK_CLOSE(0.0, 10.0 * MATH.Log((((1 + MATH.Sqrt(S22)) / (1 - MATH.Sqrt(S22))) * 50.0) / (((1 + MATH.Sqrt(stdS22)) / (1 - MATH.Sqrt(stdS22))) * 50.0) + 1e-21), 1.0);
				}
			}
		}

		// clean up
		RF.DeleteSetup("setup");
	}
}
#endif


#if 1   
//--------------------------------------------------------------------------------------------------
//  PIN Serialization Vector 2 Port
//--------------------------------------------------------------------------------------------------
TEST(Vector2Port_PSMAP)
{
	// display test
	printf("##### Vector2Port PIN Serialization Maps ##########################\n");

	StringS SMapBName = "Pin_Ser_Map_Both";
	StringS SMapSName = "Pin_Ser_Map_Single";
	StringS SMapName;

	PinM mpins2 = "RF32_13";
	PinM mpins1 = "RF32_24";

	RunTime.SetActiveSites(SITE_1 + SITE_2);

	// connect to thru 10dB
	RF.ConnectAutoCalLoadBoard(mpins1, mpins2, RF_AUTOCAL_THRU_10DB);

	// define frequencies
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 1e9;
	frequencies[1] = 2e9;
	frequencies[2] = 4e9;

	// loop sites
	for (unsigned short s = 0; s < 3; s++)
	{
		// Switch Serializatrion Maps
		switch(s)
		{
			case 0 : SMapName = SMapBName; break;
			case 1 : SMapName = SMapSName; break;
			case 2 : SMapName = SMapBName; break;
		}

		// define vector setup
		RF.DefineSetup("setup", mpins1, mpins2, RF_MEASURE_VECTOR);
		RF.ResolveSetup("setup", SMapName);

		SerMap SMap = SMapName;
		SerMapIter smap_iter(SMap);

		for (smap_iter.Begin(); !smap_iter.End(); smap_iter++)
		{
			// perform measurement
			RF.SetMeasure2PortVector(mpins1, mpins2, -26.0, frequencies, 0.0, 512);
			TIME.Wait(100e-3);
			RF.Prepare();

			RF.StartMeasure(mpins1);
			TIME.Wait(100e-3);

			// read data
			FloatM2D msr;
			RF.Read2PortVector(mpins1, mpins2, RF_VECTOR_CARTESIAN, msr, UTL_VOID);

			if (!isSim())
			{
				// loop all frequencies
				for (short i = 0; i < numFreq; i++)
				{
					// log frequency
					printf("----- %5.3fGHz ----------------------------------------------------\n", frequencies[i] / 1e9);

					// calculate expected magnitudes
					FloatM1D stdS;
					RF.ReadAutoCalLoadBoardFactors(mpins1, mpins2, RF_AUTOCAL_THRU_10DB, FloatM(frequencies[i]), stdS, UTL_VOID);
					FloatM stdS11 = stdS[0] * stdS[0] + stdS[1] * stdS[1];
					FloatM stdS21 = stdS[2] * stdS[2] + stdS[3] * stdS[3];
					FloatM stdS12 = stdS[4] * stdS[4] + stdS[5] * stdS[5];
					FloatM stdS22 = stdS[6] * stdS[6] + stdS[7] * stdS[7];

					// calculate measured magnitudes
					FloatM1D S = msr[0].Slice(i * 8, (i + 1) * 8 - 1);
					FloatM S11 = S[0] * S[0] + S[1] * S[1];
					FloatM S21 = S[2] * S[2] + S[3] * S[3];
					FloatM S12 = S[4] * S[4] + S[5] * S[5];
					FloatM S22 = S[6] * S[6] + S[7] * S[7];

					// check expected x measured
					CHECK_CLOSE(0.0, 10.0 * MATH.Log((((1 + MATH.Sqrt(S11)) / (1 - MATH.Sqrt(S11))) * 50.0) / (((1 + MATH.Sqrt(stdS11)) / (1 - MATH.Sqrt(stdS11))) * 50.0) + 1e-21), 1.0);
					CHECK_CLOSE(0.0, 10.0 * MATH.Log(1.0 - ((stdS[2] - S[2]) * (stdS[2] - S[2]) + (stdS[3] - S[3]) * (stdS[3] - S[3])) / stdS21 + 1e-21), 0.3);
					CHECK_CLOSE(0.0, 10.0 * MATH.Log(1.0 - ((stdS[4] - S[4]) * (stdS[4] - S[4]) + (stdS[5] - S[5]) * (stdS[5] - S[5])) / stdS12 + 1e-21), 0.3);
					CHECK_CLOSE(0.0, 10.0 * MATH.Log((((1 + MATH.Sqrt(S22)) / (1 - MATH.Sqrt(S22))) * 50.0) / (((1 + MATH.Sqrt(stdS22)) / (1 - MATH.Sqrt(stdS22))) * 50.0) + 1e-21), 1.0);
				}
			}
		}

		// clean up
		RF.DeleteSetup("setup");
	}
}
#endif

//----------------------------------------------------------------------------
class KillCout
{
public:
    KillCout() { std::cout.setstate(std::ios_base::badbit); }
    ~KillCout() { std::cout.clear(); }
};

//----------------------------------------------------------------------------
void ClearEvents()
{
    KillCout kc;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
}

#if 1   
//--------------------------------------------------------------------------------------------------
// Source Triggered Measure Split
//--------------------------------------------------------------------------------------------------
TEST(SourceTriggeredMeasureSplit)
{
	// display test
	printf("##### Source Triggered Measure ####################################\n");

	// pins
	PinM spin = "RF32_13";
	PinM mpin = "RF32_24";

	// loopback
	RF.ConnectAutoCalLoadBoard(spin, mpin, RF_AUTOCAL_THRU);

	// RF setup
	RF.DefineSetup("setup", spin, RF_SOURCE_MOD, RF_GEN_SPLIT);
	RF.DefineSetup("setup", mpin, RF_MEASURE);
	RF.ResolveSetup("setup");

	// setup src and msr
	RF.SetSource(spin, -10.0, 1e9);
	RF.DefineWaveform("dummy", spin, 65.536e6, 50e6, RF_MODULATION_I, RF_TONE_1);
	RF.LoadWaveform("dummy", FloatM1D(32, 0.0), UTL_VOID, RF_TONE_1);
	RF.LoadAWGMarkers("dummy", spin, UnsignedM2D(1, 1, 1), RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.SetMeasure(mpin, RF_SCALAR, -10.0, 1e9, 1e3);

	// run
    // ClearEvents();
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(0.1);
	BoolM timeout = RF.Wait(mpin);
	CHECK_EQUAL(timeout, BoolM(false));
	FloatM power;
	if (!timeout.AnyEqual(true))
	{
		RF.ReadPower(mpin, power, UTL_VOID);
		CHECK_CLOSE(FloatM(-10.0), power, 2.0);
	}
	RF.StopAWG(spin, RF_MODULATION_I);

	// setup src and msr (triggered)
	RF.SetSource(spin, -20.0, 1e9);
	RF.SelectWaveform("dummy", spin, RF_MODULATION_I);
	RF.ConnectTrigger(mpin, DSP_TRIGGER_START,    "SyncRef_SrcToMsr");
	RF.SetMeasure(mpin, RF_SCALAR, -20.0, 1e9, 1e3);
	RF.ConnectTrigger(spin, DSP_TRIGGER_MARKER_1, "SyncRef_SrcToMsr", RF_MODULATION_I, RF_TONE_1);

	// run (triggered)
	RF.Prepare();
	RF.SetTimeout(2.0);
	RF.StartMeasure(mpin);
	RF.StartAWG(spin, RF_MODULATION_I, RF_TONE_1);
	TIME.Wait(0.1);
	timeout = RF.Wait(mpin);
    // std::cout << "Timeout: "; timeout.Print();
	CHECK_EQUAL(timeout, BoolM(false));
	if (!timeout.AnyEqual(true))
	{
		RF.ReadPower(mpin, power, UTL_VOID);
		CHECK_CLOSE(FloatM(-20.0), power, 2.0);
        // std::cout << "PWR: "; power.Print();
	}
	RF.StopAWG(spin, RF_MODULATION_I);

    // LTXC::Core::TesterBusIf().displayEvents(std::cout);

	RF.DisconnectTrigger(spin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	RF.DisconnectTrigger(mpin, DSP_TRIGGER_START);

	// clean up
	RF.DeleteWaveform("dummy");
	RF.DeleteSetup("setup");
}
#endif

#if 1
TEST(SPR160307)
{
	printf("##### SPR 160307 ##################################################\n");
	PinM shr = "RF32_11";
	PinM src = "RF32_13";
	PinM msr = "RF32_24";
	RF.DefineSetup("setup", src, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
	RF.SetSource(src, -20.0, 1e9);
	RF.SetMeasure(msr, RF_SCALAR, -20.0, 1e9, 1e3);
	RF.Prepare();
	RF.StartMeasure(msr);
	BoolM timeout = RF.Wait(msr);
	CHECK_EQUAL(timeout, BoolM(false));
	if (!timeout.AnyEqual(true))
	{
		FloatM power;
		RF.ReadPower(msr, power, UTL_VOID);
		CHECK_CLOSE(FloatM(-20.0), power, 1.0);
	}
	RF.SetSource(src, -120.0, 1e9);
	RF.DefineSetup("setup", shr, RF_SOURCE_CW);
	RF.DefineSetup("setup", msr, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetSource(shr, -10.0, 1e9);
	RF.SetMeasure(msr, RF_SCALAR, -10.0, 1e9, 1e3);
	RF.Prepare();
	RF.StartMeasure(msr);
	timeout = RF.Wait(msr);
	CHECK_EQUAL(timeout, BoolM(false));
	if (!timeout.AnyEqual(true))
	{
		FloatM power;
		RF.ReadPower(msr, power, UTL_VOID);
		CHECK_CLOSE(-10.0, (double)power[SITE_1], 1.0);
		CHECK((double)power[SITE_2] < -60.0);
	}
}
#endif

#if 1
TEST(SPR162564)
{
	printf("##### SPR 162564 ##################################################\n");
	PinM pin = "RF32_13";
	RF.DefineSetup("setup", pin, RF_MEASURE);
	RF.ResolveSetup("setup");
	FloatM level(0.0);
	level[SITE_2] = -2.0;
	RF.SetDigitizer(pin, 200e6, 65000);
	RF.SetMeasureUser(pin, RF_SCALAR, level, 1e9, 1.101e6, RF_FILTER_BAND_PASS, 1e6);
	RF.Prepare();
	FloatM gain1 = RF.GetMeasureRFGain(pin);
	level += 1.5;
	RF.SetDigitizer(pin, 200e6, 65000);
	RF.SetMeasureUser(pin, RF_SCALAR, level, 1e9, 1.101e6, RF_FILTER_BAND_PASS, 1e6);
	RF.Prepare();
	FloatM gain2 = RF.GetMeasureRFGain(pin);
	CHECK(gain1[SITE_1] != gain2[SITE_1]);
}
#endif




// SVM MaxLevel Limits
double GetMaxLevelLimits(double freq, double level)
{
    const int numLevels = 10;
    const int numFreqs = 5;
    const double levels[numLevels] = {10, 7, 4, 0, -10, -20, -40, -60, -80, -120};
    const double freqs[numFreqs] =   {1e9, 3e9, 4.2e9, 5.5e9, 6.0e9};

    int freqTarget = 0;
    int levelTarget = 0;

    double limits[numLevels][numFreqs] = 
    {          /*1GHz   3GHz   4.2GHz 5.5GHz  6GHz */
     /*10 */   { 0.385, 0.510, 0.510, 0.560, 0.560},
     /*7.0*/   { 0.385, 0.510, 0.510, 0.510, 0.560},
     /*4.0*/   { 0.385, 0.385, 0.510, 0.510, 0.510},
     /*0.0*/   { 0.260, 0.385, 0.510, 0.510, 0.510},
     /*-10*/   { 0.260, 0.385, 0.510, 0.510, 0.510},
     /*-20*/   { 0.260, 0.385, 0.510, 0.510, 0.510},
     /*-40*/   { 0.385, 0.560, 0.760, 0.760, 0.760},
     /*-60*/   { 0.510, 0.560, 0.760, 0.760, 0.760},
     /*-80*/   { 0.510, 0.560, 0.760, 0.760, 0.760},
    /*-120*/   { 0.510, 0.560, 0.760, 0.760, 0.760}
    };

    for (int freqIndex =numFreqs-1; freqIndex >=0; --freqIndex)
        if (freq  >  freqs[freqIndex])
        {
            freqTarget = freqIndex + 1;
            freqIndex = -1;
        }

    for (int levelIndex = 0; levelIndex < numLevels; ++levelIndex)
        if (level >= levels[levelIndex])
        {
            levelTarget = levelIndex;
            levelIndex = numLevels;
        }

    return limits[levelTarget][freqTarget];
}





//For MaxLevel below
FloatM2D GetReference(PinM srcPins, PinM msrPins, FloatS1D freqsS1D, FloatS1D levelsS1D)
{
    double RBW = 1000;
    int averages = 64;
    PinM srcPin, msrPin;


//--********************************     Select Odd-Even or Odd-Odd    *****************************************************
	PinML srcPinML(StringS("RF32_1") + "+" + StringS("RF32_5") +"+"+ StringS("RF32_11") +"+"+ StringS("RF32_15"));
	PinML msrPinML(StringS("RF32_2") + "+" + StringS("RF32_6") +"+"+ StringS("RF32_12") +"+"+ StringS("RF32_16"));
	//PinML msrPinML(StringS("RF32_3") + "+" + StringS("RF32_7") +"+"+ StringS("RF32_9") +"+"+ StringS("RF32_13"));   //For Single Brick
//--********************************     end Select Odd-Even or Odd-Odd   **************************************************

    FloatM2D powerLBM2D(freqsS1D.GetSize(), levelsS1D.GetSize(),0);
    FloatM2D digPowerM2D(freqsS1D.GetSize(), levelsS1D.GetSize(),0);
    FloatM2D refValuesM2D(freqsS1D.GetSize(), levelsS1D.GetSize(),0);
    
	RF.DefineSetup("setupMaxLevel_Refs", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.DefineSetup("setupMaxLevel_Refs", msrPins, RF_MEASURE);
	RF.ResolveSetup("setupMaxLevel_Refs");
    RF.SelectSetup("setupMaxLevel_Refs");

    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
    {
        RunTime.SetActiveSites(*str);

        if (!isSim()) RF.ConnectAutoCalLoadBoard(srcPinML[SITE(*str)-1], RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(0.05);

		//Get LB reference
        for (int freqIndex=0; freqIndex< freqsS1D.GetSize(); ++freqIndex)
        {
            for (int levelIndex  = 0; levelIndex < levelsS1D.GetSize(); ++levelIndex)
            {   
                RF.SetSource(srcPins, levelsS1D[levelIndex], freqsS1D[freqIndex], RF_PERFORMANCE_HIGH_LINEARITY);
                FloatM ps;
                if (!isSim()) RF.MeasureAutoCalLoadBoardPower(srcPinML[SITE(*str)-1], FloatM( levelsS1D[levelIndex]), FloatM( freqsS1D[freqIndex]), ps, UTL_VOID);
                powerLBM2D[SITE(*str)][freqIndex][levelIndex] = ps[SITE(*str)];              
            }//level
        }//freqIndex

		//Get Dig Ref measurement
        if (!isSim()) RF.ConnectAutoCalLoadBoard(srcPinML[SITE(*str)-1], msrPinML[SITE(*str)-1], RF_AUTOCAL_THRU);
        TIME.Wait(0.05);
        for (int freqIndex=0; freqIndex < freqsS1D.GetSize(); ++freqIndex)
        {
			FloatM1D cf;
            RF.ReadAutoCalLoadBoardFactors(srcPinML[SITE(*str)-1], msrPinML[SITE(*str)-1], RF_AUTOCAL_THRU, FloatM(freqsS1D[freqIndex]), cf, UTL_VOID);
            double lb = MATH.Log(FloatS(cf[SITE(*str)][2]*cf[SITE(*str)][2] + cf[SITE(*str)][3]*cf[SITE(*str)][3] + 1e-21)) * 10.0;
            for (int levelIndex  = 0; levelIndex < levelsS1D.GetSize(); ++levelIndex)
            { 
                RF.SetSource(srcPins, levelsS1D[levelIndex], freqsS1D[freqIndex], RF_PERFORMANCE_HIGH_LINEARITY);
                RF.SetMeasure(msrPins, RF_SCALAR, levelsS1D[levelIndex],  freqsS1D[freqIndex], RBW, averages, RF_AVERAGE_UTP);
                RF.Prepare();
				TIME.Wait(0.02);
                RF.StartMeasure(msrPins);
                RF.Wait(msrPins);
                FloatM tmpMsrM(0.0);
                RF.ReadPower(msrPins, tmpMsrM, tmpMsrM);
                digPowerM2D[SITE(*str)][freqIndex][levelIndex]= tmpMsrM[SITE(*str)];
				//Calculate the Ref Value
                refValuesM2D[SITE(*str)]=powerLBM2D[SITE(*str)] - digPowerM2D[SITE(*str)];  
                if (isVerbose)  
					cout<<"SrcPin: " << srcPinML[SITE(*str)-1]   <<"\tMsrPin:" << msrPinML[SITE(*str)-1] <<"\tFreq: " <<  freqsS1D[freqIndex]  <<"\tLevel: " <<  levelsS1D[levelIndex]   <<  "\tDig: " <<  digPowerM2D[SITE(*str)][freqIndex][levelIndex]  << "\tPS: " <<  powerLBM2D[SITE(*str)][freqIndex][levelIndex]  <<"\tRef: " <<  refValuesM2D[SITE(*str)][freqIndex][levelIndex]  <<endl;
            }//level
        }//freqIndex
    }//SiteIter
    RF.DeleteSetup("setupMaxLevel_Refs"); 
    return refValuesM2D;
}

TEST(Test_Source_MaxLevel)
{
	printf("##### Source MaxLevel. SPR189366 ##################################\n"); 

//--********************************     Change Adapter    *****************************************************
    const char *adapterBoardName("autocalLB_Split");
    Adapterboard adapterBoard(adapterBoardName);
    if (adapterBoard.Valid())
    {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardName);
        if (adapterBoardSymbol != NULL)
        {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
            if (isVerbose) std::cout << "Setting Adapterboard to " << adapterBoardName << std::endl;
        }
    }
//--******************************    End Change Adapter    ***************************************************


//--********************************     Loop controls    *****************************************************
	const int numSiteSets(14);
    Sites sitesArray[numSiteSets] = {SITE_1+SITE_2+SITE_3+SITE_4, 
		                  SITE_1, SITE_2, SITE_3, SITE_4, 
		                  SITE_1+SITE_2, SITE_1+SITE_3, 
		                  SITE_1+SITE_4, SITE_2+SITE_3, 
		                  SITE_2+SITE_4, SITE_3+SITE_4, 
		                  SITE_1+SITE_2+SITE_3, 
		                  SITE_1+SITE_2+SITE_4, 
		                  SITE_2+SITE_3+SITE_4};
	
    double startLevel = 0;
    double stopLevel = -60.0; //-100; 
    double stepLevel =  30.0; //-3.0dB
    FloatS1D levelsS1D(1000,0.0); 

	double startFreq = 0.999e9;
    double stopFreq = 6e9;
    double stepFreq = 0.200e9;
    FloatS1D freqsS1D(1000,0.0); 

    //Measure knobs
    double RBW = 1000;
    int averages = 64;
//--*****************************    End Loop controls    *****************************************************



//--***************************     Odd-Even or Odd-Odd   *****************************************************
	PinM srcPins = "RF32_1_5_11_15";
	PinML srcPinML(StringS("RF32_1") + "+" + StringS("RF32_5") +"+"+ StringS("RF32_11") +"+"+ StringS("RF32_15"));
	//PinM msrPins = "RF32_3_7_9_13";
    //PinML msrPinML(StringS("RF32_3") + "+" + StringS("RF32_7") +"+"+ StringS("RF32_9") +"+"+ StringS("RF32_13"));  //For Single Brick Testing
	PinM msrPins = "RF32_2_6_12_16";
	PinML msrPinML(StringS("RF32_2") + "+" + StringS("RF32_6") +"+"+ StringS("RF32_12") +"+"+ StringS("RF32_16"));
//--*************************    End Odd-Even or Odd-Odd   ***************************************************


	FloatM digPower;
    FloatM levels(0.0);
    double msrLevel(0.0);
    double limit(0.0);

    //Get the Freq List
    int index=0; 
	for (double freq = startFreq; freq <= stopFreq; freq +=stepFreq)  
    {
        freqsS1D[index] = freq;
        ++index;
    }
    freqsS1D.Resize(index);

	//Set the measure reference levels.
    levelsS1D.Resize(3);
    levelsS1D[0] = 0.0;
    levelsS1D[1] = -20.0;
    levelsS1D[2] = -40.0;

    RunTime.SetActiveSites(sitesArray[0]); //All sites
    FloatM2D refValsM2D = GetReference( srcPins,  msrPins, freqsS1D, levelsS1D); 
    RunTime.SetActiveSites(sitesArray[0]);
	RF.DefineSetup("setup_MaxLevel", srcPins, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.DefineSetup("setup_MaxLevel", msrPins, RF_MEASURE);
	RF.ResolveSetup("setup_MaxLevel");
    RF.SelectSetup("setup_MaxLevel");

	for (int sitesIndex=0; sitesIndex < numSiteSets; ++sitesIndex )
	{
		RunTime.SetActiveSites(sitesArray[sitesIndex]);
        cout<<"----- "<< sitesArray[sitesIndex]  <<" -------------------------"<<endl;
		int numActiveSites = ActiveSites.GetNumSites();
        for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) 
        {
            RunTime.SetActiveSites(*str);
			if (!isSim()) RF.ConnectAutoCalLoadBoard(srcPinML[SITE(*str)-1], msrPinML[SITE(*str) -1], RF_AUTOCAL_THRU);
			TIME.Wait(0.05);
            for (int freqIndex =0;  freqIndex < freqsS1D.GetSize(); ++freqIndex)
            {        
        		for (double maxLevel = startLevel; maxLevel >= stopLevel; maxLevel -=stepLevel) 
                {
					limit = GetMaxLevelLimits(freqsS1D[freqIndex], levels[SITE(*str)]);
        			//Set the level offsets from maxlevel SVM says +/- 3? assume Maxlevel-6 is the range
        			levels[SITE_1] = maxLevel-7;
        			levels[SITE_2] = maxLevel-5;			
        			levels[SITE_3] = maxLevel-3;
        			levels[SITE_4] = maxLevel-1;

        			//Set the Measure level. These equate to the references
        			int refLevelIndex =0;
                    if (maxLevel <=-40)
                        refLevelIndex = 2;
                    else if (maxLevel <=-20)
                        refLevelIndex = 1;

					averages = 64;
					if (maxLevel <-72)
						averages = 256;
					
					RunTime.SetActiveSites(sitesArray[sitesIndex]);
        			msrLevel = levelsS1D[refLevelIndex];
        			RF.SetSource(srcPins, levels, freqsS1D[freqIndex], RF_PERFORMANCE_HIGH_LINEARITY, (FloatS)maxLevel);
        			RF.SetMeasure(msrPins, RF_SCALAR, msrLevel, freqsS1D[freqIndex], RBW, averages, RF_AVERAGE_UTP);
        			RF.Prepare();
                    RunTime.SetActiveSites(*str);
					TIME.Wait(0.02);
        			RF.StartMeasure(msrPins);
        			RF.Wait(msrPins);
        			RF.ReadPower(msrPins, digPower, UTL_VOID);

        			if(!isSim()) CHECK_CLOSE(0.0, levels[SITE(*str)] - digPower[SITE(*str)]  - refValsM2D[SITE(*str)][freqIndex][refLevelIndex]  , limit);
                    
        			if (isVerbose) 
        				cout<<"NumActiveSites: " << numActiveSites << "\tSite: " <<  SITE(*str) <<"\tSrcPort: "<< srcPinML[SITE(*str) -1].GetName() << "\tMsrPort: "<<  msrPinML[SITE(*str) -1].GetName() <<"\tFreq: "<< freqsS1D[freqIndex]  
        					<<"\tMaxLevel: " << maxLevel  << "\tSrcLevel: "<<  levels[SITE(*str)]<< "\tDigPower: " << digPower[SITE(*str)] <<"\tLB+MsrError: " << refValsM2D[SITE(*str)][freqIndex][refLevelIndex] 
        					<<"\tSrcError: "<< levels[SITE(*str)] - digPower[SITE(*str)]  - refValsM2D[SITE(*str)][freqIndex][refLevelIndex] << "\tHiLimit: " << limit <<"\tLoLimit: " << -limit <<  endl; 

        		}//for maxLevel
        	}//for freq
        }//for SiteIter
	}//for sitesIndex




//--********************************     Put Adapter Back   *****************************************************
	//Put adapter board back
	const char *adapterBoardName1 = "autocalLB_DMDx";;
	adapterBoard = adapterBoardName1;
    if (adapterBoard.Valid())
    {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardName1);
        if (adapterBoardSymbol != NULL)
        {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
            if (isVerbose) std::cout << "Setting Adapterboard to " << adapterBoardName1 << std::endl;
        }
    }
//--********************************  End Put Adapter Back   ***************************************************
}//MaxLevel



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clean up after hut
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

