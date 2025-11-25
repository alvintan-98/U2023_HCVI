//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRAVENDualLibHUT.cpp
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
#include <Unison.h>
#include <PinSupport.h>
#include <unit_test/LtxUtso.h>
#include <EVO_SyncReference.hxx>
#include "UnisonDriver.h"
#include <testerbus/manager/TesterBusIf.h>


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define RAVEN_HUT_SOURCE
//#define RAVEN_HUT_SET_MEASURE
#define RAVEN_HUT_SCALAR_MEASURE
#define RAVEN_HUT_PARALLEL_MEASURE
//#define RAVEN_HUT_SET_READBACK_PARAMETERS

using namespace std;

bool AutoCalLoadboardOpened = false;
bool HSBSWG = false;
bool dualBrick = false;
bool RAVENIsHB = false;
bool HUTDebug = false;

namespace
{
	bool isVerbose = false; // for debug verbose mode
	UTL_DRIVER_MANAGER* dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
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
	DutPowerPin = "Slot0_P48V_1";
	if (DutPowerPin.Valid())
	{
		SYS.EnableDUTPower(DutPowerPin);
	}
	DutPowerPin = "Slot0_P15V_1";
	if (DutPowerPin.Valid())
	{
		SYS.EnableDUTPower(DutPowerPin);
	}
	DutPowerPin = "Slot0_P5V_1";
	if (DutPowerPin.Valid())
	{
		SYS.EnableDUTPower(DutPowerPin);
		cout << "waiting 10 seconds for LoadBoard to power up ...." << endl;
		TIME.Wait(10.0);
	}

	// open autocal LB
	RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
	if (lbType == RF_AUTOCAL_NONE)
	{
		printf("-------------------------------------------------------\n");
		printf("-----                                             -----\n");
		printf("----- REQUIRES AUTOCAL LOAD BOARD TO RUN RAVEN HUT -----\n");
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

    //check if it's dual brick
	PinM p1 = "RAVEN_12";
    if(p1.Valid()) dualBrick = true;
    else{
        p1 = "RAVEN_2";
    }
    
    // check sync table
	BaseSymbol* symb = TR_FindSymbol("MySyncTable");
	CHECK(symb ? ((EVO_SyncReference*)symb)->Execute() : false);
	
	// check for HB or HSB
	RF.Initialize();
	RF.DefineSetup("msr", p1, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasure(p1, RF_SCALAR, 0.0, 12e9, 30e3);
	RF.Prepare();
	RAVENIsHB = RF.GetDigitizerConverterRate(p1) == 245.76e6;
	RF.DeleteSetup("msr");
	
	// Check for SWGHSB
	UnsignedSL Brdpin(1);
    StringS TesterType = SYS.GetTestHeadType();
    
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
	double error = 5.0;

        PinM p12 = "RAVEN_9_11";
        PinM p34 = "RAVEN_13_15";
	
        PinM src = p12;
        CHECK(src.Valid());
        if (!src.Valid())
            return;
        PinM msr = p34;
        CHECK(msr.Valid());
        
        // level and frequency
        FloatM frequency(12e9);
        FloatM1D level(2);
        level[SITE_1][0] = -10.0;
        level[SITE_2][0] = -11.0;
        level[SITE_1][1] = -12.0;
        level[SITE_2][1] = -13.0;
        
        // CW
        printf("----- CW ----------------------------------------------------------\n");
        RF.DefineSetup("setup", src, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup("setup");
        RF.SetSource(src, level[0], frequency);
        RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(1e-3);
        RF.MeasureAutoCalLoadBoardPower(src, level[0], frequency, power, UTL_VOID);
        CHECK_CLOSE(level[0], power, error);
        
        // level offset
        printf("----- Level offset ------------------------------------------------\n");
        RF.DefineSetup("setup", src, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup("setup");
        RF.SetSourceLevelOffset(src, 1.0);
        RF.SetSource(src, level[0], frequency);
        RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(1e-3);
        RF.MeasureAutoCalLoadBoardPower(src, level[0], frequency, power, UTL_VOID);
        CHECK_CLOSE(level[0]-1.0, power, error);
        RF.SetSourceLevelOffset(src, 0.0);
        
        
        PinML p1234 = p12 + p34;
        
        // 1 tone 4 ports split
        printf("----- 4 ports split -----------------------------------------------\n");
        RF.DefineSetup("setup", p1234, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup("setup");
        RF.SetSource(p1234, -10.0, 12e9);
        RF.SetSource(p1234, level, FloatM1D(2,frequency));
        Sites sites[4] = {SITE_1+SITE_2,SITE_2,SITE_1,SITE_1+SITE_2};
        for (int s = 0; s < 4; s++)
        {
            RunTime.SetActiveSites(sites[s]);
            for (int i = 0 ; i < 2 ; i++)
            {
                RF.ConnectAutoCalLoadBoard(p1234[i], RF_AUTOCAL_POWER_SENSOR);
                TIME.Wait(1e-3);
                RF.MeasureAutoCalLoadBoardPower(p1234[i], -10.0, 12e9, power, UTL_VOID);
                CHECK_CLOSE(-10.0, power, error);
            }
        }
    
        // clean up
        RF.DeleteSetup("setup");
}
#endif

#ifdef RAVEN_HUT_SCALAR_MEASURE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SCALAR_MEASURE)
{
    // display test
	printf("##### ScalarMeasure ##################################################\n");
    
    PinM p12;
    PinM p34;

        p12 = "RAVEN_24";
        p34 = "RAVEN_13";
	
	
        PinM spins = p12;
        PinM mpins = p34;
        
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
            double filter;
            string title;
        }
        test[] =
        {
           // band avg  utp    offset        rate sample    snr  async  flt  title
            { 1e3, 16,  true,     0.0,   0.000000,     0, false, false, 45e6, "----- 1kHz utp ----------------------------------------------------" },
            { 1e3, 16, false,     0.0,   0.000000,     0, false, false, 45e6, "----- 1kHz pwr ----------------------------------------------------" },
            { 0.0, 16,  true,     0.0,   0.000000,     0, false, false, 45e6, "----- 0Hz utp -----------------------------------------------------" },
            { 0.0, 16, false,     0.0,   0.000000,     0, false, false, 45e6, "----- 0Hz pwr -----------------------------------------------------" },
            { 1e3, 16,  true, 1.101e6,   4.0960e6,  4096, false, false, 45e6, "----- 1kHz utp (user) ---------------------------------------------" },
            { 1e3, 16, false, 1.101e6,   4.0960e6,  4096, false, false, 45e6, "----- 1kHz pwr (user) ---------------------------------------------" },
            { 0.0, 16,  true, 1.101e6,   3.5232e6,    16, false, false, 45e6, "----- 0Hz utp (user) ----------------------------------------------" },
            { 0.0, 16, false, 1.101e6,   3.5232e6,    16, false, false, 45e6, "----- 0Hz pwr (user) ----------------------------------------------" },
            { 1e3, 16,  true, 1.101e6,   4.0960e6,  4096,  true, false, 45e6, "----- 1kHz utp high snr (user) ------------------------------------" },
            { 1e3, 16, false, 1.101e6,   4.0960e6,  4096,  true, false, 45e6, "----- 1kHz pwr high snr (user) ------------------------------------" },
            { 0.0, 16,  true, 1.101e6,   3.5232e6,    16,  true, false, 45e6, "----- 0Hz utp high snr (user) -------------------------------------" },
            { 0.0, 16, false, 1.101e6,   3.5232e6,    16,  true, false, 45e6, "----- 0Hz pwr high snr (user) -------------------------------------" },
            { 1e3, 16,  true, 1.101e6,  65.5360e6, 65536, false, false, 45e6, "----- 1kHz utp 64msps (user) --------------------------------------" },
            { 3e3, 16,  true, 1.101e6, 196.6080e6, 65536, false, false, 45e6, "----- 1kHz utp 192msps (user) -------------------------------------" },
            { 1e3,  1,  true,     0.0,   0.000000,     0, false, true, 45e6, "----- 1kHz async --------------------------------------------------" },
        };
    
        // setup
        RF.DefineSetup("setup", spins, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.DefineSetup("setup", mpins, RF_MEASURE);
        RF.ResolveSetup("setup");
    
        // source
        double level = 0.0;
        double frequency = 12e9;
        RF.SelectSetup("setup");
        RF.SetSource(spins, level, frequency);
    
        // loop sites
        Sites sites[4] = {SITE_2 + SITE_1, SITE_2, SITE_1, SITE_1+SITE_2};
        for (unsigned short s = 0; s < 4; s++)
        {
            // set active stites
            RunTime.SetActiveSites(sites[s]);
            // loadboard
            RF.ConnectAutoCalLoadBoard(spins, mpins, RF_AUTOCAL_THRU);
            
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
                        RF.SetMeasureUser(mpins, RF_SCALAR, level, frequency, test[t].offset, test[t].filter == 45e6 ? RF_FILTER_LOW_PASS : RF_FILTER_BAND_PASS, test[t].filter, UTL_VOID,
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

#ifdef RAVEN_HUT_PARALLEL_MEASURE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ParallelMeasure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ParallelMeasure)
{
    // display test
	printf("##### ParallelScalarMeasure ##############################################\n");
	PinM p12;
    PinM p34;
    PinM p56;
    PinM p78;
    
    // source
	double level = 0.0;
	double frequency = 12e9;
        
        p12 = "RAVEN_12";
        p34 = "RAVEN_34";
        p56 = "RAVEN_56";
        p78 = "RAVEN_78";
    
    
        PinML mpins = p12 + p34 + p56 + p78;
        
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
        }
        test[] = 
        {
         // connection        mode          level  freq     band   avgs utp    sync   title
            { RF_AUTOCAL_50OHM, RF_INCIDENT,  0.0, 12.00e9,   1e3,  16,  true,  true, "----- Incident 8 ports i parallel----------------------------------------------------"},
        };
        
        // tests loop
        double error = 5.0;
        short tests = sizeof(test) / sizeof(TEST);
        for (short i = 0 ; i < 1; i++)
        {
            // title
            cout << test[i].title << endl;
            
            // set active stites
            RunTime.SetActiveSites(SITE_1 + SITE_2);
            
            // setup
            RF.DefineSetup("setup", mpins, RF_SOURCE_CW, RF_GEN_SPLIT);
            RF.DefineSetup("setup", mpins, RF_MEASURE);
            RF.ResolveSetup("setup");
            //RF.ConnectAutoCalLoadBoard(mpins, test[i].conn);
            RF.SelectSetup("setup");
            // source setup
            RF.SetSource(mpins, test[i].level, test[i].freq);
            
            // capture setup
            RF.SetMeasure(mpins, test[i].mode, test[i].level, test[i].freq, test[i].band, test[i].avgs, test[i].utp ? RF_AVERAGE_UTP : RF_AVERAGE_POWER, test[i].sync ? RF_SYNC_MODE_SYNCHRONOUS : RF_SYNC_MODE_ASYNCHRONOUS);
            
            RF.Prepare();
            RF.StartMeasure(mpins);
    
            // loadboard calfactor
            for(int t = 0; t < 4; t++)
            {
            
                // bin and samples
                UnsignedS bin = RF.GetMeasureBin(mpins[t])[*(ActiveSites.Begin())];
                UnsignedS samples = RF.GetMeasureSamples(mpins[t])[*(ActiveSites.Begin())];
                FloatS if_frequency = RF.GetMeasureIFFrequency(mpins[t])[*(ActiveSites.Begin())];
                    
                // calfactors
                FloatM rfg = RF.GetMeasureRFGain(mpins[t]);
                FloatM ifg = RF.GetMeasureIFGain(mpins[t]);
                
                FloatM1D cf; 
                RF.ReadAutoCalLoadBoardFactors(mpins[t], mpins[t], RF_AUTOCAL_THRU, FloatM(frequency), cf, UTL_VOID);
                FloatM target_td = level + MATH.Log(cf[2] * cf[2] + cf[3] * cf[3] + 1e-21) * 10.0;
                FloatM target_fd = target_td - (test[i].sync ? 0.0 : 1.76);
        
                // power
                FloatM p;
                RF.ReadPower(mpins[t], p, UTL_VOID);
                CHECK_CLOSE(target_td, p, error);
            }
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
	PinM mpins = "RAVEN_12";
	
	// define setup
	RF.DefineSetup("setup", mpins, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");

    RF.SelectSetup("setup");

	// connect 75Ohm
	RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_75OHM);

	// build frequency list
	int numFreq = 3;
	FloatS1D frequencies(numFreq);
	frequencies[0] = 11e9;
	frequencies[1] = 12e9;
	frequencies[2] = 13e9;

	// loop sites
	double error = 5.0;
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
		RF.SetMeasure1PortVector(mpins, 0.0, frequencies, 0.0, 1);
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
