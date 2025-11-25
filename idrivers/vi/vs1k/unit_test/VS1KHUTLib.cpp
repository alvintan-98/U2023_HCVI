// -----------------------------------------------------------------
// VS1KHUTLib.cpp
//
// Hardware Unit Test for VS1K.  
// This test is still under development.
// Requires a VS1K in slot 8 (channels 1-8), and uses two sites.
// -----------------------------------------------------------------

#include <RunTimeData.hxx>
#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>

#if 0
#define BREAK_FOR_GDT
#endif

#define	TEST_GDT
#ifdef	TEST_GDT
extern void EV_BreakPoint (const char *name);
#else
#define	EV_BreakPoint( name ) 
#endif

#define VS1K_MIN_VOLTAGE  		0.0
#define VS1K_MAX_VOLTAGE   		1000.0

#define VS1K_INIT_VRANGE  		100.0
#define VS1K_INIT_MVRANGE  		1000.0
#define VS1K_INIT_MIRANGE  		20.0e-6

#define SAMPLE_PERIOD_MINIMUM   1
#define SAMPLE_PERIOD_MAXIMUM  1023

using namespace std;

bool  debugPrint = false;
const double Precision = .0001;

// Filling an M1D with a checker pattern:
#define CHECKER_FILL_M1D(var,dim,val1,val2)	 							\
{																		\
	var.Resize(dim, SV_CONTENT_LOSE);									\
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)	\
    	for (int i = 0; i < dim; i++)									\
        	var[*siter][i] = (((*siter & 1) && !(i & 1)) ||				\
            				  (!(*siter & 1) && (i & 1))) ? val1: val2;	\
}																		\

// Filling an M1D with a column pattern:
#define COL_FILL_M1D(var,dim,val1,val2)	 								\
{																		\
	var.Resize(dim, SV_CONTENT_LOSE);									\
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)	\
    	for (int i = 0; i < dim; i++)									\
        	var[*siter][i] = (i & 1) ? val2: val1;						\
}																		\
            
// Filling an M1D with a row pattern:
#define ROW_FILL_M1D(var,dim,val1,val2)	 								\
{																		\
	var.Resize(dim, SV_CONTENT_LOSE);									\
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)	\
    	for (int i = 0; i < dim; i++)									\
        	var[*siter][i] = (*siter & 1) ? val1: val2;					\
}																		\

#define 	TEST_VS1K_TO_VS1K
#define 	TEST_VS1K_TO_OVI
#define 	TEST_GASGAUGE
#define         TEST_DIFF_MEASURE
#define 	TEST_SETBANDWIDTH
#define 	TEST_INTERCONNECT  
#define 	TEST_INTERCONNECT_MS
#define         TEST_INTERCONNECT_GUARD

////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
//
//		CAN NOT DO THESE TESTS SINCE CALBUS
//		CONNECTED TO DIVIDE BY 100 AND THERE
///		IS A BUFFER
//
//	#define 	TEST_OVI_V_TO_VS1K
//	#define 	TEST_OVI_I_TO_VS1K
//
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////




#ifdef TEST_VS1K_TO_VS1K

TEST(vs1k_vs1k)
{
    printf ("===== vs1k to vs1k ...\n");

    PinML	vs1kPins("allvs1kpins");
	int		numPins = vs1kPins.GetNumPins();

    // test data structure
    struct TEST
    {
        double                          srcLevel;
        double                          srcRange;
        double                          srcBandwidth;  // 200-1600
        VI_GATE_STATE                   srcGateState;  // VI_GATE_ON, VI_GATE_OFF_LOZ

        VI_FILTER_TYPE                  msrFilter;     // VI_FILTER_BYPASS, VI_FILTER_LOWPASS
        VI_MEASURE_TYPE                 msrType;       // VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_V_I
        VI_MEASURE_MODE                 msrMode;       // VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES
        signed int                            msrSamples;
        double                          msrVRange;
        double                          msrIRange;

        double                          expectedValue;
        double                          error;
    } test[] = 
          {
              //srcLevel_srcRange_srcBandwidth_srcGateState______msrFilter__________msrType_________msrMode______________msrSamples_msrVRange_msrIRange_expectedValue_error
              {1000.0,   1000.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,    1000.0,    2e-5,     1000.0,        10.0},
              { 500.0,   1000.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,    1000.0,    2e-5,      500.0,        10.0},
              { 500.0,    500.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     500.0,    2e-5,      500.0,        10.0},
              { 100.0,    100.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,      100.0,         1.0},
              {  50.0,     50.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,       50.0,         0.5},
              {  10.0,     10.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,       10.0,         1.0},
              {   1.0,      1.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,        1.0,         0.5},
              { 100.0,    100.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_SAMPLES,      1,     100.0,    2e-5,      100.0,         1.0},
              {  50.0,     50.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_SAMPLES,     32,     100.0,    2e-5,       50.0,         1.6},
              {  10.0,     10.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_SAMPLES,    512,     100.0,    2e-5,       10.0,         1.0},
              {   1.0,      1.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_SAMPLES,   1023,     100.0,    2e-5,        1.0,         0.5},
              {  10.0,     10.0,   200.0,       VI_GATE_OFF_LOZ, VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,        0.0,         0.5},
              {   1.0,      1.0,   200.0,       VI_GATE_OFF_LOZ, VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,        0.0,         0.5},
              {   0.0,      1.0,   200.0,       VI_GATE_ON,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,     32,     100.0,    2e-5,        0.0,         0.5},
          };
    short testNum = sizeof(test) / sizeof(TEST);

    VI.Initialize(vs1kPins);

    for (short serialMethod = 0; serialMethod < 2; serialMethod++)
    {

    for (short idx=0; idx<testNum; idx++)
    {
        printf(" ---- SRC:vs1k( Level = %6.1f, Range = %6.1f, BW = %6.1f, Gate = %-8s)  MSR:vs1k( Methode = %8s Type = %1s, Mode = %7s, Filter = %7s, Samples = %4u, VRange = %6.1f )\n",
               test[idx].srcLevel, test[idx].srcRange, test[idx].srcBandwidth, 
               (test[idx].srcGateState==VI_GATE_ON) ? "ON" : "OFF_LOZ",
	       (serialMethod) ? "SERIAL" : "PARALLEL",
               (test[idx].msrType==VI_MEASURE_V) ? "V" : (test[idx].msrType==VI_MEASURE_I) ? "I" : "V_I",
               (test[idx].msrMode==VI_MEASURE_AVERAGE) ? "AVG" : "SAMPLES",
               (test[idx].msrFilter==VI_FILTER_BYPASS) ? "BYPASS" : "LOWPASS",
               test[idx].msrSamples, test[idx].msrVRange);

        VI.Disconnect(vs1kPins);   // do not go out to dut; just stay within for this test

        ////////////////////////
        // Setup vs1k as source
        ////////////////////////

        VI.SetBandwidth(vs1kPins, test[idx].srcBandwidth);
        VI.ForceV(vs1kPins, test[idx].srcLevel, test[idx].srcRange);

        VI.Gate(vs1kPins, test[idx].srcGateState);

        // using relatively long wait for source to settle 
        // to account for long rise time due to minimum bandwidth
        // we just want clean source for accurate measurements for this test
        TIME.Wait(50e-3);   

        ////////////////////////
        // setup vs1k as measure
        /////////////////////////

        VI.ClearMeasurements(vs1kPins);

	
	(serialMethod) ? VI.SetMeasureMethod(MEASURE_SERIAL) : VI.SetMeasureMethod(MEASURE_PARALLEL);

        VI.SetMeasureSamples(vs1kPins, test[idx].msrSamples);

        VI.SetMeasureVRange(vs1kPins, test[idx].msrVRange);

        // FROG Wait is needed - may need to post extra delays in the driver
        TIME.Wait(10e-3);

        VI.StartMeasure(vs1kPins, test[idx].msrType, test[idx].msrMode);
        VI.Wait(vs1kPins);

        FloatM1D average;
        VI.ReadMeasureAverage(vs1kPins, average, test[idx].expectedValue);
        CHECK_CLOSE(test[idx].expectedValue, average, test[idx].error);
        if (debugPrint) cout << "average : " << average << endl;

        FloatM2D samples;
        VI.ReadMeasureSamples(vs1kPins, samples, test[idx].expectedValue);
        CHECK_CLOSE(test[idx].expectedValue, samples, test[idx].error);
        if (debugPrint) cout << "samples : " << samples << endl;

        UnsignedM1D count, simCount(vs1kPins.GetNumPins(), test[idx].msrSamples);
        VI.ReadMeasureCount(vs1kPins, count, simCount);
        CHECK_EQUAL(test[idx].msrSamples, count);
    }
    }
	printf( "\n" );

}

#endif



#ifdef TEST_VS1K_TO_OVI

TEST(vs1k_ovi)
{
    printf ("===== vs1k to ovi...\n");
    PinML vs1kPins      ("pin1");
    PinML oviPins       ("ovipin");

    FloatM1D avg;

    // test data structure
    struct TEST
    {
        double                          srcLevel;
        double                          srcRange;
        double                          srcBandwidth;  // 200-1600
        VI_GATE_STATE                   srcGateState;  // VI_GATE_ON, VI_GATE_OFF_LOZ

        double                          expectedValue;
        double                          error;
    }
    test[] = 
        {
            // srcLevel_srcRange_srcBandwidth_srcGateState_expectedValue_error
            {  10.0,     10.0,     800.0,       VI_GATE_ON,  1.0e-1,       0.3 },
            {  20.0,     20.0,     800.0,       VI_GATE_ON,  2.0e-1,       0.3 },
            {  40.0,     40.0,     800.0,       VI_GATE_ON,  4.0e-1,       0.3 },
            {  80.0,     80.0,     800.0,       VI_GATE_ON,  8.0e-1,       0.3 },
        };
    short testNum = sizeof(test) / sizeof(TEST);

    VI.Initialize(oviPins);
    VI.Initialize(vs1kPins);


    for (short idx=0; idx<testNum; idx++)
    {
        printf(" ---- SRC:vs1k( Level = %6.1f, Range = %6.1f, BW = %6.1f, Gate = %-8s)  MSR:ovi( Type = V, Mode = SAMPLES, Samples = 4096, VRange = 16.0 )\n",
               test[idx].srcLevel, test[idx].srcRange, test[idx].srcBandwidth, 
               (test[idx].srcGateState==VI_GATE_ON ) ? "ON" : "OFF_LOZ");

        //////////////////////////
        // Setup vs1k as Source
        //////////////////////////
        VI.Disconnect(vs1kPins);                              // don't put anything to DUT
        VI.SetBandwidth(vs1kPins, test[idx].srcBandwidth);
        VI.Force(vs1kPins, VI_FORCE_V, test[idx].srcLevel, test[idx].srcRange, 0.002);

        VI.Gate(vs1kPins, test[idx].srcGateState);
        TIME.Wait(10e-3);

        //////////////////////////
        // Setup ovi to measure
        //////////////////////////
        VI.Gate(oviPins,  VI_GATE_ON);
        VI.SetMeasureDelay   (oviPins, 5.04 usec);
        VI.SetMeasureSamples (oviPins, 16);
        VI.SetMeasureVRange  (oviPins, 16.0);

        // ovi measurement done one site at a time
        Sites savedSites = ActiveSites;
        FloatM2D measConnected, measDisconnected;
        //for (int piter=0; piter < oviPins.GetNumPins(); piter++)
        {
            for (SiteIter siteIter=savedSites.Begin(); !siteIter.End(); ++siteIter)
            {
                RunTime.SetActiveSites(*siteIter);
                
                // connect ovi to vs1k
                SYS.Connect(vs1kPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                            oviPins,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

                // measure using ovi
                VI.ClearMeasurements(oviPins );
                TIME.Wait(10e-3);
                VI.StartMeasure(oviPins , VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.ReadMeasureSamples(oviPins , measConnected, test[idx].expectedValue);
                
                CHECK_CLOSE( test[idx].expectedValue, MATH.Min(measConnected[siteIter.GetValue()][0]), test[idx].error);
                CHECK_CLOSE( test[idx].expectedValue, MATH.Max(measConnected[siteIter.GetValue()][0]), test[idx].error);
                if (debugPrint) cout << "measConnected : " << measConnected << endl;

                // disconnect ovi from dctm
                SYS.Disconnect(vs1kPins, oviPins);
                
                // measure using ovi
                VI.ClearMeasurements(oviPins );
                VI.StartMeasure(oviPins , VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.ReadMeasureSamples(oviPins , measDisconnected, 0.00);
                
                CHECK_CLOSE( 0.0, MATH.Min(measDisconnected[siteIter.GetValue()][0]), 0.01);
                CHECK_CLOSE( 0.0, MATH.Max(measDisconnected[siteIter.GetValue()][0]), 0.01);
                if (debugPrint) cout << "measDisconnected : " << measDisconnected << endl;
            }
        }

        RunTime.SetActiveSites(savedSites);

    }
	printf( "\n" );

	VI.Gate (oviPins, VI_GATE_OFF_LOZ);
	VI.Force(oviPins, VI_FORCE_V, 0.0, 16.0, 15e-3);
}

#endif



#ifdef TEST_OVI_V_TO_VS1K

TEST(oviV_vs1k)
{
    printf ("===== ovi V to vs1k ...\n");
    PinML vs1kPins("pin1");
    PinML oviPins("ovipin");

    // test data structure
    struct TEST
    {
        double                          srcLevel;

        VI_FILTER_TYPE                  msrFilter;     // VI_FILTER_BYPASS, VI_FILTER_LOWPASS
        VI_MEASURE_TYPE                 msrType;       // VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_V_I
        VI_MEASURE_MODE                 msrMode;       // VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES
        signed int                            msrSamples;
        double                          msrVRange;
        double                          msrIRange;

        double                          expectedValue;
        double                          error;
    }
    test[] = 
        {
            // srcLevel__msrFilter__________msrType_________msrMode______________msrSamples_msrVRange_msrIRange_expectedValue_error
            {  1.0,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,  32,        100.0,    1e-6,     1.0,         0.8},
            {  2.0,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,  32,        100.0,    1e-6,     2.0,         0.8},
            {  4.0,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,  32,        100.0,    1e-6,     4.0,         1.0},
            {  8.0,      VI_FILTER_BYPASS,  VI_MEASURE_V,   VI_MEASURE_AVERAGE,  32,        100.0,    1e-6,     8.0,         1.0},
        };
    short testNum = sizeof(test) / sizeof(TEST);


    VI.Initialize(oviPins);
    VI.Initialize(vs1kPins);

    for (short idx=0; idx<testNum; idx++)
    {
        printf(" ---- SRC:ovi( Level = %6.1f, Range = %6.1f )  MSR:vs1k( Type = %s, Mode = %7s, Filter = %7s, Samples = %4u, VRange = %6.1f, IRange = %8.6f )\n",
               test[idx].srcLevel, test[idx].srcLevel,
               (test[idx].msrType==VI_MEASURE_V) ? "V" : (test[idx].msrType==VI_MEASURE_I) ? "I" : "V_I",
               (test[idx].msrMode==VI_MEASURE_AVERAGE) ? "AVG" : "SAMPLES",
               (test[idx].msrFilter==VI_FILTER_BYPASS) ? "BYPASS" : "LOWPASS",
               test[idx].msrSamples, test[idx].msrVRange, test[idx].msrIRange);
        
        //////////////////////////////////
        // set up ovi as source - ForceV
        //////////////////////////////////

        VI.Gate             (oviPins, VI_GATE_ON);
        VI.SetMeasureIRange (oviPins, 1.0);
        VI.ForceV           (oviPins, test[idx].srcLevel, 16.0);

        VI.Disconnect(vs1kPins);                              // don't put anything to DUT
        VI.Gate(vs1kPins, VI_GATE_ON);
        //TIME.Wait(50e-3);

        Sites    savedSites = ActiveSites;
        SiteIter siteIter   = savedSites.Begin();
        
        for ( siteIter.Begin(); !siteIter.End(); siteIter++)
        {      
            SITE site = siteIter.GetValue();
            RunTime.SetActiveSites(site);

            //////////////////////////
            // set up measure using vs1k
            //////////////////////////

            VI.ClearMeasurements(vs1kPins);
            VI.SetMeasureVRange(vs1kPins, test[idx].msrVRange);

            SYS.Connect(vs1kPins,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                        oviPins,   SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
            
            VI.SetMeasureSamples(vs1kPins, test[idx].msrSamples);
            
            TIME.Wait(50e-6);
            
            VI.StartMeasure(vs1kPins, test[idx].msrType, test[idx].msrMode);
            VI.Wait(vs1kPins);

            FloatM1D avg;
            VI.ReadMeasureAverage(vs1kPins, avg, test[idx].expectedValue);
            CHECK_CLOSE(test[idx].expectedValue, avg, test[idx].error);
            if (debugPrint) cout << "average : " << avg << endl;
            
            FloatM2D samples;
            VI.ReadMeasureSamples(vs1kPins, samples, test[idx].expectedValue);
            CHECK_CLOSE(test[idx].expectedValue, samples, test[idx].error);
            if (debugPrint) cout << "samples : " << samples << endl;

            SYS.Disconnect(vs1kPins, oviPins);

            VI.ClearMeasurements(vs1kPins);
            TIME.Wait(500e-3);

#ifdef USE_ALTERNATE_APIS
            VI.StartMeasure(vs1kPins, test[idx].msrType, test[idx].msrMode);
            VI.Wait(vs1kPins);

            VI.ReadMeasureAverage(vs1kPins, avg, test[idx].expectedValue);
            CHECK_CLOSE(0.0, avg, 0.2);
            if (debugPrint) cout << "average : " << avg << endl;
            VI.ReadMeasureSamples(vs1kPins, samples, test[idx].error);
            CHECK_CLOSE(0.0, samples, 0.2);
            if (debugPrint) cout << "samples : " << samples << endl;
#else
            VI.MeasureVAverage(vs1kPins, avg, FloatM(0.0));
            CHECK_CLOSE(0.0, avg, 0.2);
            if (debugPrint) cout << "average : " << avg << endl;
            VI.MeasureVSamples(vs1kPins, samples, FloatM(0.0));
            CHECK_CLOSE(0.0, samples, 0.2);
            if (debugPrint) cout << "samples : " << samples << endl;
#endif

        }

        RunTime.SetActiveSites(savedSites);

    }
	printf( "\n" );

	VI.Gate (oviPins, VI_GATE_OFF_LOZ);
	VI.Force(oviPins, VI_FORCE_V, 0.0, 16.0, 15e-3);
}

#endif



#ifdef TEST_OVI_I_TO_VS1K

TEST(oviI_vs1k)
{
    printf ("===== ovi I to vs1k ...\n");
    PinML vs1kPins("pin1");
    PinML oviPins("ovipin");

    // test data structure
    struct TEST
    {
        double                          srcLevel;

        VI_FILTER_TYPE                  msrFilter;     // VI_FILTER_BYPASS, VI_FILTER_LOWPASS
        VI_MEASURE_TYPE                 msrType;       // VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_V_I
        VI_MEASURE_MODE                 msrMode;       // VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES
        signed int                            msrSamples;
        double                          msrIRange;

        double                          expectedValue;
        double                          error;
    }
    test[] = 
        {
            // srcLevel__msrFilter__________msrType_________msrMode______________msrSamples_msrIRange_expectedValue_error
            {  2e-3,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,        0.002,      2e-3,       3e-4},
            {  1e-3,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,        0.002,      1e-3,       1e-4},
            {100e-6,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,        0.002,    100e-6,      10e-6},
            { 20e-6,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,        0.002,     20e-6,      10e-6},
            {  2e-3,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,       0.0002,      2e-3,       3e-4},
            {  1e-3,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,       0.0002,      1e-3,       1e-4},
            {100e-6,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,       0.0002,    100e-6,      10e-6},
            { 20e-6,     VI_FILTER_BYPASS,  VI_MEASURE_I,   VI_MEASURE_SAMPLES,  32,       0.0002,     20e-6,      10e-6},

        };
    short testNum = sizeof(test) / sizeof(TEST);

    VI.Initialize(oviPins);
    VI.Initialize(vs1kPins);

    for (short idx=0; idx<testNum; idx++)
    {
        printf(" ---- SRC:ovi( Level = %8.6f )  MSR:vs1k( Type = %s, Mode = %7s, Filter = %7s, Samples = %4u, IRange = %8.6f )\n",
               test[idx].srcLevel, 
               (test[idx].msrType==VI_MEASURE_V) ? "V" : (test[idx].msrType==VI_MEASURE_I) ? "I" : "V_I",
               (test[idx].msrMode==VI_MEASURE_AVERAGE) ? "AVG" : "SAMPLES",
               (test[idx].msrFilter==VI_FILTER_BYPASS) ? "BYPASS" : "LOWPASS",
               test[idx].msrSamples, test[idx].msrIRange);


        // vorce vs1k to source 0.0V initially
        VI.ForceV(vs1kPins, 0.0, 100.0);

        /////////////////////////////////
        // set up OVI to source current
        /////////////////////////////////

        VI.Gate(oviPins, VI_GATE_OFF_LOZ);
        VI.Force(oviPins, VI_FORCE_V, 0.0, 16.0, 15e-3);
        VI.Gate(oviPins, VI_GATE_ON);
        VI.Force(oviPins, VI_FORCE_I, test[idx].srcLevel, test[idx].srcLevel,  16.0, -16.0);        

	VI.Disconnect(vs1kPins);    // nothing to DUT

        Sites    savedSites = ActiveSites;
        SiteIter siteIter   = savedSites.Begin();
        
        for ( siteIter.Begin(); !siteIter.End(); siteIter++)
        {      
            SITE site = siteIter.GetValue();
            RunTime.SetActiveSites(site);

            // connect ovi to vs1k via ABUS
            SYS.Connect(vs1kPins,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                        oviPins,   SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

            /////////////////////////////////
            // set up vs1k to measure current
            /////////////////////////////////
            VI.ClearMeasurements(vs1kPins);
            VI.SetMeasureIRange(vs1kPins, test[idx].msrIRange);
            VI.SetMeasureSamples(vs1kPins, test[idx].msrSamples);

            VI.StartMeasure(vs1kPins, test[idx].msrType, test[idx].msrMode);
            VI.Wait(vs1kPins);

            FloatM1D average;
            FloatM2D samples;
            IntM1D   alarms = VI.ReadAlarms(vs1kPins);
            if (debugPrint) cout << "alarms : " << alarms << endl;
            if ( ( test[idx].srcLevel > test[idx].msrIRange ) && ! using_sim )
            {
				CHECK_EQUAL (VI_ALARM_MEASURE_OVERFLOW, alarms);
            }
            else
            {
                // no alarm
                CHECK_EQUAL (VI_ALARM_NONE, alarms);

#ifdef USE_ALTERNATE_APIS
                VI.ReadMeasureAverage(vs1kPins, average, test[idx].expectedValue);
                CHECK_CLOSE(-test[idx].expectedValue, average, test[idx].error);
                if (debugPrint) cout << "average : " << average << endl;
                
                VI.ReadMeasureSamples(vs1kPins, samples, test[idx].expectedValue);
                CHECK_CLOSE(-test[idx].expectedValue, samples, test[idx].error);
                if (debugPrint) cout << "samples : " << samples << endl;
#else
                VI.MeasureIAverage(vs1kPins, average, FloatM( - test[idx].expectedValue));
                CHECK_CLOSE(-test[idx].expectedValue, average, test[idx].error);
                if (debugPrint) cout << "average : " << average << endl;
                VI.MeasureISamples(vs1kPins, samples, FloatM( - test[idx].expectedValue));
                CHECK_CLOSE(-test[idx].expectedValue, samples, test[idx].error);
                if (debugPrint) cout << "samples : " << samples << endl;
#endif
            }

            // disconnect ovi from vs1k
            SYS.Disconnect(vs1kPins, oviPins);
            
            VI.StartMeasure(vs1kPins, test[idx].msrType, test[idx].msrMode);
            VI.Wait(vs1kPins);
            
            VI.ReadMeasureAverage(vs1kPins, average, 0.0 );
            CHECK_CLOSE(0.0, average, 10e-6);
            
            VI.ReadMeasureSamples(vs1kPins, samples, 0.0 );
            CHECK_CLOSE(0.0, samples, 10e-6);
        }

        RunTime.SetActiveSites(savedSites);

    }
	printf( "\n" );

	VI.Gate (oviPins, VI_GATE_OFF_LOZ);
	VI.Force(oviPins, VI_FORCE_V, 0.0, 16.0, 15e-3);
}

#endif


#ifdef	TEST_SETBANDWIDTH

TEST(SetBandwidth)
{
    printf ("===== SetBandwidth ...\n");

    PinML       vs1kPins("allvs1kpins");
    int         numPts  = 32;
    
    double      forceValue = 800.0;
    
    //////////////////////////////////////////////////////////////////////
    // REQUIRED : disable system delays posted by the driver to capture any 'ramp-up' to the level
    //////////////////////////////////////////////////////////////////////
    TIME.DisableSystemDelays();  

    VI.Initialize( vs1kPins );
    VI.Disconnect( vs1kPins );   // do not go out to dut; just stay within for this test

    ////////////////////////////
    //  make sure the voltage is set to 0.0
    ////////////////////////////
    //
    VI.Gate     ( vs1kPins, VI_GATE_OFF_LOZ );
    VI.ForceV   ( vs1kPins, 0.0, forceValue );
    TIME.Wait   ( 100.0e-3 );
    
    VI.ClearMeasurements( vs1kPins) ;
    VI.SetMeasureSamples( vs1kPins,  numPts     );
    VI.SetMeasureVRange ( vs1kPins,  forceValue );

    printf( " ---- Initial reading for 0.0 \n" );
    FloatM1D    average1;

    VI.StartMeasure(vs1kPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    VI.Wait(vs1kPins);
    VI.ReadMeasureAverage(vs1kPins, average1, forceValue );

    if (debugPrint) cout << "\t RRRRRR  average1 : " << average1 << endl;
    CHECK_CLOSE (0.0, average1, 1);

    
    ////////////////////////
    // Setup vs1k as source at BW = 200Hz
    ////////////////////////
    //
    VI.SetBandwidth     ( vs1kPins, 200.0 );
    VI.ForceV           ( vs1kPins, forceValue, forceValue );
    VI.Gate             ( vs1kPins, VI_GATE_ON );
    
    printf( " ---- Reading for BW = 200 Hz \n" );
    FloatM1D    average200;

    VI.StartMeasure(vs1kPins, VI_MEASURE_V, VI_MEASURE_SAMPLES );
    VI.Wait(vs1kPins);
    VI.ReadMeasureAverage(vs1kPins, average200, forceValue );

    if (debugPrint) cout << "\t RRRRRR  average200 : " << average200 << endl;

    ////////////////////////////
    //  reset the voltage to 0 for new ramp
    ////////////////////////////
    //
    VI.ForceV   ( vs1kPins, 0.0, forceValue );
    TIME.Wait   ( 100.0e-3 );
    
    printf( " ---- Second reading for 0 \n" );
    FloatM1D    average2;

    VI.StartMeasure(vs1kPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    VI.Wait(vs1kPins);
    VI.ReadMeasureAverage(vs1kPins, average2, forceValue );

    if (debugPrint) cout << "\t RRRRRR  average2 : " << average2 << endl;
    CHECK_CLOSE(0.0, average2, 1.0);


    ////////////////////////
    // Setup vs1k as source at BW = 1600Hz
    ////////////////////////
    //
    VI.Gate             ( vs1kPins, VI_GATE_ON );
    VI.SetBandwidth     ( vs1kPins, 1600.0 );
    VI.ForceV           ( vs1kPins, forceValue, forceValue );
    
    printf( " ---- Reading for BW = 1600 Hz\n" );
    FloatM1D    average1600;

    VI.StartMeasure(vs1kPins, VI_MEASURE_V, VI_MEASURE_SAMPLES );
    VI.Wait(vs1kPins);
    VI.ReadMeasureAverage(vs1kPins, average1600, forceValue );

    if (debugPrint) cout << "\t RRRRRR  average1600 : " << average1600 << endl;
    CHECK ( average200 < average1600 );

    // re-enable system delays; disabled at the beginning of this test to allow capturing of 'ramp-up'
    TIME.EnableSystemDelays();

    printf( "\n" );

    VI.ForceV   ( vs1kPins, 0.0, 100.0 );
    VI.Gate             ( vs1kPins, VI_GATE_OFF_LOZ );
}

#endif

#ifdef TEST_GASGAUGE

TEST(GasGauge)
{
    printf ("===== GasGauge Test ...\n");

    PinML vs1kPins( "allvs1kpins" );

    IntM1D              Fault_start;
    IntM1D              Fault_draw_down;
    IntM1D              Fault_exhausted;
    IntM1D              Fault_recharged;
    FloatM1D    Curr_start        (  10, 0);
    FloatM1D    Curr_draw_down(1023, 0);
    FloatM1D    Curr_exhausted(1023, 0);
    FloatM1D    Curr_recharged(  10, 0);
    FloatM1D    GG_start;
    FloatM1D    GG_draw_down1;
    FloatM1D    GG_draw_down2;
    FloatM1D    GG_exhausted;
    FloatM1D    GG_recharged;
    double      chargeThreshold[2] = {0.20, 0.80};  //80% and 10%

    for (int idx=0; idx<2; idx++)
    {
    
        cout << " ---- Charge Threshold = " << chargeThreshold[idx] << endl;

        VI.Initialize( vs1kPins );
        VI.Disconnect( vs1kPins );   // do not go out to dut; just stay within for this test
        
        VI.SetChargeWaitThreshold( vs1kPins, chargeThreshold[idx] );
        
        VI.SetBandwidth ( vs1kPins, 800 );
        VI.ForceV               ( vs1kPins, 75.0 );
        VI.Gate                 ( vs1kPins, VI_GATE_ON );
        
        // verify that waiting for required charge level was success
        CHECK_EQUAL( false, VI.WaitForCharge( vs1kPins ) );   // false = not timed out while waiting
        
        // check that the start DutyCycleCredit met the level set by SetChargeWaitThreshold()
        GG_start        = VI.ReadDutyCycleCredit( vs1kPins );
        CHECK( chargeThreshold[idx]*0.9 < GG_start );
        //cout << "GG_start : " << GG_start << endl;
        
        // set number of samples to 10
        VI.SetMeasureSamples ( vs1kPins, 10 );
        VI.StartMeasure          ( vs1kPins, VI_MEASURE_I, VI_MEASURE_AVERAGE );
        VI.ReadMeasureAverage( vs1kPins, Curr_start, 1.0 );
        
        GG_draw_down1 = VI.ReadDutyCycleCredit( vs1kPins );
        
        VI.StartMeasure          ( vs1kPins, VI_MEASURE_I, VI_MEASURE_AVERAGE );
        VI.ReadMeasureAverage( vs1kPins, Curr_start, 1.0 );
        
        GG_draw_down2 = VI.ReadDutyCycleCredit( vs1kPins );
        
        // make sure the DutyCyleCredit decreases with each current measure
        // GG_start < GG_draw_down1 < GG_draw_down2
        CHECK ( GG_draw_down1 < GG_start );
        CHECK ( GG_draw_down2 < GG_draw_down1 );
        
        // Wait for charge again
        CHECK_EQUAL( false, VI.WaitForCharge( vs1kPins ) );   // false = not timed out while waiting
        
        // make sure the level is above previously specified level
        GG_start        = VI.ReadDutyCycleCredit( vs1kPins );
        CHECK( (chargeThreshold[idx]*0.90) < GG_start );
        //cout << "GG_start : " << GG_start << endl;

        //      Clean Up
        //
        VI.ForceV ( vs1kPins, 0.0);
        VI.Gate( vs1kPins, VI_GATE_OFF_LOZ );
        TIME.Wait(3e-3);
        VI.Disconnect ( vs1kPins );


    }

    // Now run it down to zero and test recovery and alarms

    cout << " ---- Run energy down to zero" << endl;

    VI.Initialize( vs1kPins );

    /////////////////////////////////////////////////////////////////////
    // NOTE: Modified to iterate thru (dual-sited) pins to pass on 'lx21'
    //       This test passed on 'hydra4' without using pin iterator.
    //////////////////////////////////////////////////////////////////////
    for (int piter = 0; piter < vs1kPins.GetNumPins(); ++piter)
    {

	FloatM e0_draw_down1 = VI.ReadDutyCycleCredit( vs1kPins[piter] );        
	FloatM e0_draw_down2 = e0_draw_down2;
	int count = 1000;

	while (count > 0) {

	    VI.StartMeasure          ( vs1kPins[piter], VI_MEASURE_I, VI_MEASURE_AVERAGE );
	    TIME.Wait(0.5);
	    VI.ReadMeasureAverage( vs1kPins[piter], Curr_start, 1.0 );
        
	    e0_draw_down2 = VI.ReadDutyCycleCredit( vs1kPins[piter] );

	    if (e0_draw_down2 <= 0.0) break;
	
	    CHECK ( e0_draw_down2 < e0_draw_down1 );
	    
	    e0_draw_down1 = e0_draw_down2;

	    count--;
	}
    }
	
    // Let it recover some energy so the alarm clears on readback
    TIME.Wait(0.5);
    
    // Test alarm
    IntM1D alarms = VI.ReadAlarms(vs1kPins);
    CHECK_EQUAL(VI_ALARM_GATE, alarms);
    
    // Test alarm again, should have been cleared by ReadAlarms()
    alarms = VI.ReadAlarms(vs1kPins);
    CHECK_EQUAL(VI_ALARM_NONE, alarms);

    // Wait for charge again
    CHECK_EQUAL( false, VI.WaitForCharge( vs1kPins ) );   // false = not timed out while waiting
        
    //      Clean Up
    //
    VI.ForceV ( vs1kPins, 0.0);
    VI.Gate( vs1kPins, VI_GATE_OFF_LOZ );
    TIME.Wait(3e-3);

    printf( "\n" );
}

#endif



#ifdef TEST_DIFF_MEASURE

TEST(DiffMeasures)
{
    printf ("===== Diff Measure Test ... \n");

    PinML      loPins ( "pin1+pin3"   );
    PinML      hiPins ( "pin2+pin4"   );
    PinML      allPins( loPins+hiPins );

    FloatM1D   measres( loPins.GetNumPins() );

    // test data structure
    struct TEST
    {
        double                          forceV;
	double                          referenceV;

        double                          expectedV;
    }
    test[] = 
        {
            // forceV___referenceV___expectedV___
            {   500.0,  100.0,       400.0      },
            {   250.0,  100.0,       150.0      },
            {   100.0,   90.0,        10.0      },
            {   100.0,   80.0,        20.0      },
            {   100.0,   70.0,        30.0      },
            {   100.0,   60.0,        40.0      },
            {   100.0,   50.0,        50.0      },
            {   100.0,   40.0,        60.0      },
            {   100.0,   30.0,        70.0      },
            {   100.0,   20.0,        80.0      },
            {   100.0,   10.0,        90.0      },
            {   100.0,    0.0,       100.0      },
            {   100.0,  150.0,       -50.0      },

        };
    short testNum = sizeof(test) / sizeof(TEST);

    VI.Initialize( allPins );

    for (short loopNum=0; loopNum < 4 ; loopNum++)
    {

	for (short idx=0; idx < testNum; idx++)
	{
    
	    printf(" ---- V = %6.2f  Vref = %6.2f uses %20s\n", 
		   test[idx].forceV, test[idx].referenceV,
		   (loopNum == 0) ? "MeasureVdiffAverage" : ((loopNum == 1) ? "MeasureVdiffSamples" : ((loopNum==2) ? "StartMeasureDiff(SAMPLES)" : "StartMeasureDiff(AVERAGES)")));
	    
	    VI.Disconnect( allPins );   // DO NOT go out to dut; just stay within for this test
	    
	    VI.ForceV                 ( allPins, 0.0 );
	    
	    VI.SetBandwidth ( allPins, 800 );
	    VI.ForceV       ( hiPins, test[idx].referenceV );
	    VI.ForceV       ( loPins, test[idx].forceV );
	    VI.Gate         ( allPins, VI_GATE_ON );
	    
	    // set number of samples to 10
	    VI.SetMeasureSamples ( loPins, 10 );
	    VI.SetMeasureVRange  ( loPins, (test[idx].forceV > test[idx].referenceV) ? test[idx].forceV : test[idx].referenceV );
	    
	    // serializing - Do I need to serialize these pins (on same board) ?
	    Sites savedSites = ActiveSites;
	    FloatM   avgVal;
	    FloatM1D avgValM1D;
	    
	    for (int piter = 0; piter < loPins.GetNumPins(); ++piter)
	    {
		for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
		{
		    RunTime.SetActiveSites (*siter);
		    VI.ClearMeasurements ( loPins[piter] );

		    switch (loopNum)
		    {
			case 0:
			    VI.MeasureVdiffAverage( loPins[piter], hiPins[piter], avgVal,    test[idx].expectedV);
			    CHECK_CLOSE(test[idx].expectedV, avgVal, fabs(test[idx].expectedV*0.10));
			    break;
			case 1:
			    VI.MeasureVdiffSamples( loPins[piter], hiPins[piter], avgValM1D, test[idx].expectedV);
			    CHECK_CLOSE(test[idx].expectedV, avgValM1D, fabs(test[idx].expectedV*0.10));
			    break;
			case 2:
			    VI.StartMeasureDiff  ( loPins[piter], hiPins[piter], VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES );
			    VI.ReadMeasureSamples( loPins[piter], avgValM1D, test[idx].expectedV );
			    CHECK_CLOSE(test[idx].expectedV, avgValM1D, fabs(test[idx].expectedV*0.10));
			    break;
			default:
			    VI.StartMeasureDiff  ( loPins[piter], hiPins[piter], VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE );
			    VI.ReadMeasureAverage( loPins[piter], avgVal, test[idx].expectedV );
			    CHECK_CLOSE(test[idx].expectedV, avgVal, fabs(test[idx].expectedV*0.10));
		    }
		}
		
		RunTime.SetActiveSites (savedSites);    
	    }
	    
	}

    }

    printf( "\n" );  
}

#endif



void OpenAllCBits ()
{
   // open all OVICBITs used on AUT loadboard
    CBIT.Open("k101_k201+k102_k202+k103_k203+k104_k204+k105_k205+k106_k206+k107_k207");

    // open all FXCBITs used on AUT loadboard
    CBIT.Open("k1_k2+k3_k4");
    CBIT.Open("u101_u201+u102_u202+u103_u203+u104_u204+u105_u205+u106_u206+u107_u207");
}

#ifdef TEST_INTERCONNECT

TEST(ConnectDUT)
{
    printf ("===== ConnectDUT Test ...\n");

    // cbits pins
    PinML k105k205("k105_k205");  // connect to vs1k_1_f
    PinML k106k206("k106_k206");  // connect to vs1k_2_f
    PinML k102k202("k102_k202");  // 50k Ohms path
    PinML k104k204("k104_k204");  //  1M Ohms path

    PinML vs1kPins("pin1+pin2");
    CHECK(vs1kPins.Valid());

    OpenAllCBits();

    double CurrClamp = 2.0e-3;
    unsigned MeasSamples = 256;


    VI.Initialize   ( vs1kPins );
    VI.SetBandwidth ( vs1kPins, 800.0 );

    VI.Connect  ( vs1kPins, VI_TO_DUT,  VI_MODE_REMOTE );
    VI.Force    ( vs1kPins, VI_FORCE_V, 0.0, 100.0, CurrClamp ); 
    VI.Gate     ( vs1kPins, VI_GATE_ON);

    Sites    savedSites = ActiveSites;
    SiteIter siteIter   = savedSites.Begin();

    FloatM1D Vresult;
    FloatM1D Iresult;
    FloatM2D Presult(vs1kPins.GetNumPins(), MeasSamples*2);

    for (int ii = 1; ii < 5; ii++)
    {
        double forceVal = 100.0*ii;
        for ( SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter)
        {      
            SITE siteIndex = siteIter.GetValue();
            RunTime.SetActiveSites(siteIndex);
            
            for (int pinIndex=0; pinIndex < vs1kPins.GetNumPins(); pinIndex++)
            {
                double load;
                // close needed cbits
                switch (pinIndex)
                {
                    case 0:
                        CBIT.Close ( k102k202 ); // 50K Ohms Path
                        CBIT.Close ( k105k205 ); // connect VS1K_1_F
                        load = 50.0e3;
                        printf(" ---- Site:%d Pin:1  Sourcing %5.3f V with 50K load\n", siteIndex, forceVal);
                        break;
                    default:
                        CBIT.Close ( k104k204 ); // 1M Ohms Path
                        CBIT.Close ( k106k206 ); // connect VS1K_2_F
                        load = 1.0e6;
                        printf(" ---- Site:%d Pin:2  Sourcing %5.3f V with  1M load\n", siteIndex, forceVal);
                        break;
                }
                TIME.Wait(5e-3);
                
                //////////// test at forceVal
                VI.Force             ( vs1kPins[pinIndex], VI_FORCE_V, forceVal, forceVal, CurrClamp);
                VI.SetMeasureIRange  ( vs1kPins[pinIndex], 0.02);
                VI.SetMeasureSamples ( vs1kPins[pinIndex], MeasSamples );
                TIME.Wait(3e-3);
                VI.Gate              ( vs1kPins[pinIndex], VI_GATE_ON );
                
                VI.MeasureVAverage ( vs1kPins[pinIndex], Vresult, forceVal );
                VI.MeasureIAverage ( vs1kPins[pinIndex], Iresult, forceVal/load );
                
                CHECK_CLOSE ( forceVal,      Vresult[siteIndex][0], forceVal*0.10 );
                CHECK_CLOSE ( forceVal/load, Iresult[siteIndex][0], forceVal/load*0.10 );
                
                VI.StartMeasure       ( vs1kPins[pinIndex], VI_MEASURE_V_I, VI_MEASURE_SAMPLES, forceVal*2, MeasSamples, 0.0); 
                VI.ReadMeasureSamples ( vs1kPins[pinIndex], Presult, 0.1);
                
                FloatS1D viData = Presult[siteIndex][0];
                FloatS1D viData_v[MeasSamples];
                FloatS1D viData_i[MeasSamples];
                for (int idx=0, jdx=0; idx < MeasSamples; idx+=2, jdx++)
                {
                    CHECK_CLOSE(forceVal,      viData[idx],   forceVal*0.20      );
                    CHECK_CLOSE(forceVal/load, viData[idx+1], forceVal/load*0.20 );
                }
                
                VI.Gate ( vs1kPins, VI_GATE_OFF_LOZ );    
                
                OpenAllCBits();
            }
        }
    }
    
    RunTime.SetActiveSites(savedSites);

    VI.Force      ( vs1kPins, VI_FORCE_V, 0.0, 1.0, CurrClamp); 
    TIME.Wait     ( 3e-3 );
    VI.Gate       ( vs1kPins, VI_GATE_OFF_LOZ);    
    VI.Disconnect ( vs1kPins );

    OpenAllCBits();

    printf( "\n" );  
}

#endif


#ifdef TEST_INTERCONNECT_MS

TEST(ConnectMS)
{
    printf ("===== ConnectMS Test ... \n");

    // 
    // cbits pins
    PinML k105k205("k105_k205");  // connect to vs1k_1_f
    PinML k106k206("k106_k206");  // connect to vs1k_2_f
    PinML k102k202("k102_k202");  // 50k Ohms path
    PinML k104k204("k104_k204");  //  1M Ohms path
    PinML u101u201("u101_u201");  // VS1K_1_
    PinML u102u202("u102_u202");  // VS1K_1_
    PinML u103u203("u103_u203");  // VS1K_1_MH
    PinML u104u204("u104_u204");  // VS1K_1_ML


    // vs1k pins
    PinML vs1kPins("pin1");

    // validate pins
    CHECK(vs1kPins.Valid());
    CHECK(k105k205.Valid());
    CHECK(k106k206.Valid());
    CHECK(k102k202.Valid());
    CHECK(k104k204.Valid());

    // open all cbits to start
    OpenAllCBits();

    VI.Initialize   ( vs1kPins );
    VI.SetBandwidth ( vs1kPins, 800.0 );

    double CurrClamp = 10.0e-3;
    double Irange    = 10.0e-3;
    double Vrange    = 200.0;
    double Vforce    = 100.0;
    unsigned MeasSamples = 256;

    for (int connectMS = 0; connectMS < 2; connectMS++)
    {
	for (int ii = 0; ii < 4; ii++)
	{
	    // close necessary cbits
	    CBIT.Close(k105k205);
	    switch (ii)
	    {
		case 1: CBIT.Close(u103u203); CBIT.Close(u104u204); break;  //MS_DIFF
		case 2: CBIT.Close(u103u203); break;                        //MEASURE_MS_HS
		case 3: CBIT.Close(u101u201); break;                        //MEASURE_MS_LS
		default: CBIT.Open(k105k205); break;                        //MEASURE_V
	    }
	
	    VI.Connect   ( vs1kPins, VI_TO_DUT,  VI_MODE_REMOTE );

	    if (connectMS)
		VI.ConnectMS ( vs1kPins, VI_CONNECT_MS_BOTH );
	    else
		VI.DisconnectMS ( vs1kPins );

	    VI.Force     ( vs1kPins, VI_FORCE_V, 0.0, Vrange, CurrClamp);
	    VI.Gate      ( vs1kPins, VI_GATE_ON);
	    
	    //////////// test at Vforce = 100.0V
	    VI.Force             ( vs1kPins, VI_FORCE_V, Vforce, Vrange, CurrClamp);
	    VI.SetMeasureIRange  ( vs1kPins, Irange );
	    VI.SetMeasureSamples ( vs1kPins, MeasSamples );
	    TIME.Wait(3e-3);
	    
	    
	    FloatM1D simValue(vs1kPins.GetNumPins(), 100.0);
	    FloatM1D Result_V;
	    switch (ii)
	    {
		case 1 :
		{
		    VI.StartMeasure (vs1kPins, VI_MEASURE_MS_DIFF, VI_MEASURE_AVERAGE, Vrange, MeasSamples, 0.0); 
		    printf(" ---- %-32s and VI.StartMeasure(VI_MEASURE_MS_DIFF)\n", (connectMS) ? "VI.ConnectMS(VI_CONNECT_MS_BOTH)" : "VI.DisconnectMS()");
		    break;
		}
		case 2 :
		{       
		    VI.StartMeasure (vs1kPins, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE, Vrange, MeasSamples, 0.0); 
		    printf(" ---- %-32s and VI.StartMeasure(VI_MEASURE_MS_HS  )\n", (connectMS) ? "VI.ConnectMS(VI_CONNECT_MS_BOTH)" : "VI.DisconnectMS()");
		    break;
		}
		case 3 :
		{       
		    VI.StartMeasure (vs1kPins, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE, Vrange, MeasSamples, 0.0); 
		    printf(" ---- %-32s and VI.StartMeasure(VI_MEASURE_MS_LS  )\n", (connectMS) ? "VI.ConnectMS(VI_CONNECT_MS_BOTH)" : "VI.DisconnectMS()");
		    break;
		}
		default :
		{       
		    VI.StartMeasure (vs1kPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, Vrange, MeasSamples, 0.0); 
		    printf(" ---- %-32s and VI.StartMeasure(VI_MEASURE_V      )\n", (connectMS) ? "VI.ConnectMS(VI_CONNECT_MS_BOTH)" : "VI.DisconnectMS()");
		    break;
		}
	    }
	    VI.ReadMeasureAverage (vs1kPins, Result_V, simValue);
	    
	    VI.Gate         ( vs1kPins, VI_GATE_OFF_LOZ );    
	    VI.Disconnect   ( vs1kPins );
	    VI.DisconnectMS ( vs1kPins );
	    OpenAllCBits();

	    if (connectMS)
		CHECK_CLOSE (Vforce, Result_V, 1.0);   // verify that ms measurements are correct
	    else if (ii == 0)  // not ms measure
		CHECK_CLOSE (Vforce, Result_V, 1.0);
	    else
		CHECK_CLOSE (0.0,    Result_V, 1.0);   // verify that ms measurements are zero during DisconnectMS()
		
	}
    }
    
    VI.Force      ( vs1kPins, VI_FORCE_V, 0.0, 1.0, CurrClamp); 
    TIME.Wait     ( 3e-3 );
    VI.Gate       ( vs1kPins, VI_GATE_OFF_LOZ);    
    VI.Disconnect ( vs1kPins );

    OpenAllCBits();
    printf("\n");
}

#endif



#ifdef TEST_INTERCONNECT_GUARD

TEST(ConnectGurard)
{
    printf ("===== GuardDisconnectMode Test ... \n");

    // vs1k pins
    PinML vs1kPins("pin2");
    
    // ovi pins
    PinML oviPins("ovipin");
    
    // open all cbits to start
    OpenAllCBits();

    VI.Initialize   ( vs1kPins );
    VI.SetBandwidth ( vs1kPins, 800.0 );

    VI.Connect   ( vs1kPins, VI_TO_DUT,  VI_MODE_REMOTE );
    VI.ConnectMS ( vs1kPins, VI_CONNECT_MS_BOTH );
    VI.Connect   ( oviPins,  VI_TO_DUT,  VI_MODE_REMOTE );

    VI.ForceV    ( vs1kPins, 0.0 );
    VI.Gate      ( vs1kPins, VI_GATE_ON );
    VI.Gate      ( oviPins,  VI_GATE_ON );
    TIME.Wait    ( 3.0e-3);

    // close 
    CBIT.Close("u105_u205");
    CBIT.Close("u106_u206");
    CBIT.Close("k106_k206");
    CBIT.Close("k107_k207");

    printf(" ---- Guard connection verification\n");
    VI.ForceI (oviPins,  -800e-6, 1e-3); // was -500e-6
    VI.ForceV (vs1kPins, 1.0,     100); 
    TIME.Wait(3e-3);
    FloatM1D GuardFloating;
    VI.StartMeasure       ( vs1kPins, VI_MEASURE_MS_DIFF, VI_MEASURE_AVERAGE, 100, 100, 0.0 ); 
    VI.ReadMeasureAverage ( vs1kPins, GuardFloating, 1.0 );
    CHECK_CLOSE (2.5, GuardFloating, 1.0);
    
    printf(" ---- Measure (2.5V floating power supply) using Ovi while vs1k guard grounded\n");
    FloatM1D GuardGrounded;
    VI.ForceV                 ( vs1kPins, 0.0);
    VI.SetGuardDisconnectMode ( vs1kPins, VI_GUARD_GROUNDED);
    VI.Gate                   ( vs1kPins, VI_GATE_OFF_LOZ);
    VI.Disconnect             ( vs1kPins );
    TIME.Wait                 ( 100.0e-3 );
    VI.MeasureVAverage        ( oviPins, GuardGrounded, 1.0);
    //cout << "GuardGrounded : " << GuardGrounded << endl;
    CHECK_CLOSE ( 2.5, GuardFloating, 0.5 );                   

    printf(" ---- Measure on Ovi (-16V) while vs1k guard floating\n");
    FloatM1D GuardFloating2;
    VI.Connect                ( vs1kPins, VI_TO_DUT, VI_MODE_REMOTE); 
    VI.SetGuardDisconnectMode ( vs1kPins, VI_GUARD_FLOATING);
    VI.Gate                   ( vs1kPins, VI_GATE_OFF_LOZ);
    VI.Disconnect             ( vs1kPins );
    TIME.Wait(3e-3);
    VI.MeasureVAverage(oviPins, GuardFloating2, 1.0);
    //cout << "GuardFloating2 : " << GuardFloating2 << endl;
    CHECK_CLOSE ( -16.0, GuardFloating2, 1.0 );                   


    VI.ForceV ( oviPins,  0, 2);
    VI.ForceV ( vs1kPins, 0, 100);
    VI.Gate   ( vs1kPins, VI_GATE_OFF_LOZ);
    VI.Gate   ( oviPins,  VI_GATE_OFF_LOZ);
    VI.Disconnect   ( oviPins );
    VI.DisconnectMS ( vs1kPins );

    CBIT.Open("u105_u205");
    CBIT.Open("k106_k206"); 
    CBIT.Open("k107_k207");
    TIME.Wait(3e-3);

    printf(" ---- Measure (buffered) vs. Measure (via Guard)\n");
    VI.Connect   ( vs1kPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectMS ( vs1kPins, VI_CONNECT_MS_HS); 
    VI.Gate      ( vs1kPins, VI_GATE_ON);
    FloatM1D MeasForce_100, MeasGuard_100, Delta_100;
    VI.SetMeasureVRange ( vs1kPins, 100.0);
    VI.ForceV           ( vs1kPins, 100, 100);
    TIME.Wait(5e-3);
    VI.MeasureVAverage  ( vs1kPins, MeasForce_100, 100.0);
    VI.StartMeasure     ( vs1kPins, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE, 100, 100, 0.0); 
    VI.ReadMeasureAverage (vs1kPins, MeasGuard_100, 100.0);
    Delta_100 = (MeasForce_100 - MeasGuard_100);
    //cout << "MeasForce_100 : " << MeasForce_100 << endl;
    //cout << "MeasGuard_100 : " << MeasGuard_100 << endl;
    //cout << "Delta_100 : " << Delta_100 << endl;

    // verify that buffer measures are 2.5V lower than the guard measures
    CHECK_CLOSE( -2.5, Delta_100, 1.0 );

    VI.ForceV (vs1kPins, 0.0);
    VI.SetGuardDisconnectMode(vs1kPins, VI_GUARD_GROUNDED);
    VI.Gate (vs1kPins, VI_GATE_OFF_LOZ);
    TIME.Wait(3e-3);
    VI.Disconnect(vs1kPins);

    OpenAllCBits();
    printf("\n");
}

#endif




#if 0
TEST(EnableExtendedValidation)
{
	// Note that this must be the very first thing we do, otherwise
    // once used, the pins will no pick up the validation HW types,
    // because their dirty flags will be cleared.
    
    printf ("\nEnabling the extended validation...\n");
    
    int ht;
    ht = UTL_RESOURCE_MANAGER::instance()->GetHardwareType ("VS1K");
    UTL_AddValidationTypes ("pin1", &ht, 1);  

    UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("vi")->
    	GetPropertyManager()->SetExtendedValidation(true);
}

TEST(CheckerHack)
{
    printf ("\nChecker Hack...\n");
    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");

    //    VI.SetDefaultBandwidth(allpins);
}
#endif

#ifdef BREAK_FOR_GDT
TEST(GDT_PANELS)
{
    PinML allpins( "allvs1kpins" );

    VI.Gate					 ( allpins, VI_GATE_OFF_LOZ );
    VI.SetMeasureSamples	 ( allpins, 1 );
    VI.SetMeasureIRange		 ( allpins, 1e-3 );
    VI.SetMeasureVRange 	 ( allpins, 10 );
    VI.SetBandwidthV		 ( allpins, VI_COMP_MIN_SETTLING_TIME, 0.0 );
    VI.SetBandwidth			 ( allpins, 200 Hz );
    VI.SetGuardDisconnectMode( allpins, VI_GUARD_FLOATING );
    VI.SetSwitchMode 		 ( allpins, VI_SWITCH_AUTO );
    //	VI.SetMeasureDelay 	 ( allpins, 5 sec);    
    VI.SetMeasureMethod		 ( MEASURE_PARALLEL );
    VI.StartMeasure			 ( allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    VI.SetChargeWaitThreshold( allpins, 1.0 );

    VI.SetMeasureFilter		 ( allpins, VI_FILTER_LOW_PASS, 0.0 );
    VIFilterTypeM1D		ft = VI.GetMeasureFilterType( allpins );
    VIMeasureTypeM1D	mt = VI.GetMeasureType( allpins );

    VI.ForceV				 ( allpins, 1, 75 );
    VI.Disconnect			 ( allpins );
    VI.DisconnectMS			 ( allpins );
    VI.ConnectMS			 ( allpins, VI_CONNECT_MS_BOTH );
    //	VI.ConnectMS			 ( allpins );

	cout << "  Connect     Path      : " << VI.GetConnectPath	( allpins )		<< endl;
	cout << "  Connect     Mode      : " << VI.GetConnectMode	( allpins )		<< endl;
	cout << "  Connect MS  Mode      : " << VI.GetConnectMSMode	( allpins )		<< endl;
	cout << "  Filter type           : " << ft << endl;
	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) 	<< endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  ConnectMS BOTH" );
#endif

    VI.Gate					 ( allpins, VI_GATE_OFF_LOZ );
    VI.SetMeasureSamples	 ( allpins, 32 );
    VI.SetMeasureIRange		 ( allpins, 2e-3 );
    VI.SetMeasureVRange 	 ( allpins, 50 );
    VI.SetBandwidthV		 ( allpins, VI_COMP_MIN_SETTLING_TIME, 0.0 );
    VI.SetBandwidth			 ( allpins, 700 Hz );
    VI.SetGuardDisconnectMode( allpins, VI_GUARD_FLOATING );
    VI.SetSwitchMode 		 ( allpins, VI_SWITCH_AUTO );
    //	VI.SetMeasureDelay 	 ( allpins, 5 sec);    
    VI.SetMeasureMethod		 ( MEASURE_SERIAL );
    VI.StartMeasure			 ( allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    VI.SetChargeWaitThreshold( allpins, 0.95 );

    VI.SetMeasureFilter		 ( allpins, VI_FILTER_LOW_PASS, 0.0 );
    ft = VI.GetMeasureFilterType( allpins );
    mt = VI.GetMeasureType( allpins );

    VI.Force				 ( allpins, VI_FORCE_V, 80, 90, 10 mA );
    VI.Connect				 ( allpins, VI_TO_DUT, VI_MODE_THROUGH );
    VI.ConnectMS			 ( allpins, VI_CONNECT_MS_HS );
    VI.DisconnectMS			 ( allpins );

	cout << "  Connect     Path      : " << VI.GetConnectPath	( allpins )		<< endl;
	cout << "  Connect     Mode      : " << VI.GetConnectMode	( allpins )		<< endl;
	cout << "  Connect MS  Mode      : " << VI.GetConnectMSMode	( allpins )		<< endl;
	cout << "  Filter type           : " << ft << endl;
	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) 	<< endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  ConnectMS Open (MS_HS) " );
#endif

	VI.SetTimeout			 ( 10.0 sec );
    VI.SetMeasureSamples	 ( allpins, 32 * 4 );
    VI.SetMeasureVRange 	 ( allpins, 80 );
    VI.SetBandwidthV		 ( allpins, VI_COMP_MIN_RISE_TIME, 0.0 );
    VI.SetBandwidth			 ( allpins, 1600 Hz );
    VI.SetGuardDisconnectMode( allpins, VI_GUARD_GROUNDED );
    VI.SetSwitchMode 		 ( allpins, VI_SWITCH_AUTO );
    VI.SetMeasureMethod		 ( MEASURE_PARALLEL );
    VI.StartMeasure			 ( allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE );

    VI.SetChargeWaitThreshold( allpins, 0.73 );

    VI.SetMeasureFilter 	 ( allpins, VI_FILTER_BYPASS, 0.0 );
    ft = VI.GetMeasureFilterType( allpins );
    //	VI.SetMeasureDelay 	 ( allpins, 15 sec);    
    mt = VI.GetMeasureType( allpins );

    VI.ForceV				 ( allpins, 400, 800 );
    VI.Gate					 ( allpins, VI_GATE_ON );
    VI.Connect				 ( allpins, VI_TO_DUT, VI_MODE_LOCAL );
    //	VI.ConnectMS			 ( allpins, VI_CONNECT_MS_LS );
    VI.ConnectMS			 ( allpins );

	cout << "  Connect     Path      : " << VI.GetConnectPath	( allpins )		<< endl;
	cout << "  Connect     Mode      : " << VI.GetConnectMode	( allpins ) 	<< endl;
	cout << "  Connect MS  Mode      : " << VI.GetConnectMSMode	( allpins ) 	<< endl;
	cout << "  Filter type           : " << ft << endl;
	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  ConnectMS MS_HS ??" );
#endif

    VI.Gate					 ( allpins, VI_GATE_OFF_LOZ );
    VI.SetMeasureSamples	 ( allpins, 32 * 2 );
    VI.SetMeasureIRange		 ( allpins, 2e-3 );
    VI.SetMeasureVRange 	 ( allpins, 1.0 kHz );
    VI.SetBandwidthV		 ( allpins, VI_COMP_MIN_OVERSHOOT, 0.0 );
    VI.SetBandwidth			 ( allpins, 900 Hz );
    VI.SetGuardDisconnectMode( allpins, VI_GUARD_FLOATING );
    VI.StartMeasure			 ( allpins, VI_MEASURE_THEVENIN, VI_MEASURE_AVERAGE );
    VI.SetChargeWaitThreshold( allpins, 0.975 );

    VI.SetMeasureFilter 	 ( allpins, VI_FILTER_BYPASS, 0.0 );
    ft = VI.GetMeasureFilterType( allpins );
    mt = VI.GetMeasureType	 ( allpins );

    //	VI.SetMeasureDelay 	 ( allpins, 1.5 sec);    
    VI.Connect				 ( allpins, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectMS			 ( allpins, VI_CONNECT_MS_LS );
    //	VI.ConnectMS			 ( allpins );

	cout << "  Connect     Path      : " << VI.GetConnectPath	( allpins )		<< endl;
	cout << "  Connect     Mode      : " << VI.GetConnectMode	( allpins ) 	<< endl;
	cout << "  Connect MS  Mode      : " << VI.GetConnectMSMode	( allpins ) 	<< endl;
	cout << "  Filter type           : " << ft << endl;
	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  ConnectMS MS_LS" );
#endif

    VI.StartMeasure			 ( allpins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE );
    mt = VI.GetMeasureType( allpins );
    VI.Disconnect  ( allpins );
    VI.DisconnectMS( allpins );

	cout << "  Connect     Path      : " << VI.GetConnectPath	( allpins )		<< endl;
	cout << "  Connect     Mode      : " << VI.GetConnectMode	( allpins ) 	<< endl;
	cout << "  Connect MS  Mode      : " << VI.GetConnectMSMode	( allpins ) 	<< endl;
	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  ConnectMS Open" );
#endif

    VI.StartMeasure			 ( allpins, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE );
    mt = VI.GetMeasureType( allpins );
    VI.Disconnect( allpins );

	cout << "  Connect     Path      : " << VI.GetConnectPath	( allpins )		<< endl;
	cout << "  Connect     Mode      : " << VI.GetConnectMode	( allpins ) 	<< endl;
	cout << "  Connect MS  Mode      : " << VI.GetConnectMSMode	( allpins ) 	<< endl;
	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  VI_MEASURE_MS_HS" );
#endif

    VI.StartMeasure			 ( allpins, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE );
    mt = VI.GetMeasureType( allpins );

	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

    VI.Disconnect( allpins );

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( " VI_MEASURE_MS_LS " );
#endif

    VI.StartMeasure			 ( allpins, VI_MEASURE_MS_DIFF, VI_MEASURE_AVERAGE );
    mt = VI.GetMeasureType( allpins );

	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

    VI.Disconnect( allpins );

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  VI_MEASURE_MS_DIFF" );
#endif

    VI.StartMeasure			 ( allpins, VI_MEASURE_GROUND, VI_MEASURE_AVERAGE );
    mt = VI.GetMeasureType( allpins );

	cout << "  Measure type          : " << mt << endl;
	cout << "  Charge Wait Threshold : " << VI.GetChargeWaitThreshold( allpins ) << endl;
	cout << "  Duty Cycle Credit     : " << VI.ReadDutyCycleCredit( allpins ) << endl;
	cout << "  Get Bandwidth         : " << VI.GetBandwidth( allpins ) 			<< endl;
	cout << "  Get Compensation      : " << VI.GetCompensationVType( allpins ) 	<< endl;
	cout << endl;

    VI.Disconnect( allpins );

#ifdef	BREAK_FOR_GDT
	EV_BreakPoint( "  VI_MEASURE_GROUND" );
#endif


}
#endif


#if 0
    

TEST(MeasureBringup)
{
    printf ("\nMeasure Bringup...\n");
    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");

    FloatM1D avg;

    VI.SetMeasureFilter(allpins, VI_FILTER_LOW_PASS, 0.0);
    VIFilterTypeM1D ft = VI.GetMeasureFilterType(allpins);
    VI.SetMeasureFilter(allpins, VI_FILTER_BYPASS, 0.0);
    ft = VI.GetMeasureFilterType(allpins);

    VI.ForceV(allpins, 40, 100);
    VI.Gate(allpins, VI_GATE_ON);
    VI.SetMeasureSamples(allpins, 32);
    VI.SetMeasureVRange(allpins, 100);
    VI.StartMeasure(allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(allpins);
    VI.ReadMeasureAverage(allpins, avg, 40);
    // this won't work but do it anyway
    CHECK(avg == 40);

    FloatM2D samples;
    VI.ReadMeasureSamples(allpins, samples, 40);

    VI.ForceV(allpins, 20, 100);
    //    VI.SetMeasureSamples(allpins, 32);
    //    VI.SetMeasureVRange(allpins, 100);
    VI.StartMeasure(allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.Wait(allpins);
    VI.ReadMeasureAverage(allpins, avg, 20);
    // this won't work but do it anyway
    CHECK(avg == 20);

    FloatM2D samples2;
    VI.ReadMeasureSamples(allpins, samples2, 20);

    VI.ForceV(allpins, 100);
    VI.StartMeasure(allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 250, 234, 1);
    VI.Wait(allpins);
    VI.ReadMeasureAverage(allpins, avg, 100);
    // this won't work but do it anyway
    CHECK(avg == 100);
    FloatM2D samples3;
    VI.ReadMeasureSamples(allpins, samples3, 100);

    VI.ForceV(allpins, 50);
    VI.SetMeasureSamples(allpins, 55);
    VI.SetMeasureVRange(allpins, 100);
    VI.SetMeasureMethod(MEASURE_SERIAL);
    VI.MeasureVAverage(allpins, avg, 50);
    // this won't work but do it anyway
    CHECK(avg == 50);

    FloatM2D samples35;
    VI.MeasureVSamples(allpins, samples35, 50);




    // Make sure the bulk is up
    VI.Initialize(allpins);

    // 20M impedance, if I recall correctly - aargh, that was rev A
    VI.ForceV(allpins, 1000);
    VI.Gate(allpins, VI_GATE_ON);
    VI.SetMeasureSamples(allpins, 123);
    VI.SetMeasureIRange(allpins, 2e-3);
    VI.StartMeasure(allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.Wait(allpins);
    VI.ReadMeasureAverage(allpins, avg, 10e-9);
    // this won't work but do it anyway
    CHECK(avg == 10e-9);
    FloatM2D samples4;
    VI.ReadMeasureSamples(allpins, samples4, 10e-9);

    VI.ForceV(allpins, 100);
    VI.StartMeasure(allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 20e-6, 234, 1);
    VI.Wait(allpins);
    VI.ReadMeasureAverage(allpins, avg, 5e-9);
    // this won't work but do it anyway
    CHECK(avg == 5e-9);
    FloatM2D samples5;
    VI.ReadMeasureSamples(allpins, samples5, 5e-9);

}



TEST(EnergyBringup)
{
    printf ("\nEnergy Bringup...\n");
    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");

    // Note, this test depends on bumping the channel current, currently hacked
    // into WaitForEnergy() in VS1Khdw.cpp.  Otherwise it'll take forever.
    // With current = 5mA, takes about 2sec to run out of energy.

    VI.ForceV(allpins, 1000);
    VI.Gate(allpins, VI_GATE_ON);

    // Set the threshold high...
    VI.SetChargeWaitThreshold(allpins, 95.0);

    // Wait 1sec, this should timeout
    VI.SetTimeout(1.0);
    BoolM1D tmo = VI.WaitForCharge(allpins);
    CHECK(tmo == true);

    // This should be around 50%
    FloatM1D credit;
    credit = VI.ReadDutyCycleCredit(allpins);

    // Set the threshold low...
    VI.SetChargeWaitThreshold(allpins, 10.0);

    // This should not timeout
    BoolM1D tmo2 = VI.WaitForCharge(allpins);
    CHECK(tmo2 == false);

    FloatM1D credit2;
    credit2 = VI.ReadDutyCycleCredit(allpins);
    
    VI.ForceV(allpins, 0);
    VI.Gate(allpins, VI_GATE_OFF_LOZ);


}



TEST(ConnectBringup)
{
    printf ("\nConnect Bringup...\n");
    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");

    VI.ForceV(allpins, 5.0);

    
    // Gate all channels off
    VI.Gate(allpins, VI_GATE_OFF_LOZ);
    VIGateStateM1D gatestate = VI.GetGateState(allpins); 
    CHECK(gatestate == VI_GATE_OFF_LOZ);

    // Connect, then disconnect
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VIConnectPathM1D connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    VIConnectModeM1D connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_LOCAL);

    VI.Gate(allpins, VI_GATE_ON);
    VI.Gate(allpins, VI_GATE_OFF_LOZ);


    VI.Disconnect(allpins);  //ground guard
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    // Connect to Remote, test mapping to Local
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_LOCAL);

    VI.Disconnect(allpins);  //ground guard
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    // Connect to Through
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_THROUGH);

    VI.Disconnect(allpins);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    // Test guard to floating
    VI.SetGuardDisconnectMode(allpins, VI_GUARD_FLOATING);
    VIGuardModeM1D guardmode = VI.GetGuardDisconnectMode (allpins); 
    CHECK(guardmode == VI_GUARD_FLOATING);
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_LOCAL);
    VI.Disconnect(allpins);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    // Test guard to ground
    VI.SetGuardDisconnectMode(allpins, VI_GUARD_GROUNDED);
    guardmode = VI.GetGuardDisconnectMode (allpins); 
    CHECK(guardmode == VI_GUARD_GROUNDED);
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_LOCAL);
    VI.Disconnect(allpins);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    // Test that disconnecting from alt leaves guard open
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_THROUGH);

    VI.Disconnect(allpins);  //guard open
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_TO_DUT);
    connectmode = VI.GetConnectMode(allpins); 
    CHECK(connectmode == VI_MODE_LOCAL);

    VI.Disconnect(allpins);  // guard grounded
    connectpath = VI.GetConnectPath(allpins); 
    CHECK(connectpath == VI_DISCONNECTED);

    // Test switching
    VISwitchModeM1D switchmode = VI.GetSwitchMode(allpins);
    CHECK(switchmode == VI_SWITCH_AUTO);

    VI.ForceV(allpins, 5.0);
    VI.Gate(allpins, VI_GATE_ON);
    VI.Connect(allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(allpins);

    VI.Gate(allpins, VI_GATE_OFF_LOZ);

    VI.Initialize(allpins);
}

 
            
TEST(Defaults)
{
    printf ("\nTesting default settings...\n");
    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");

	// Config:
    FloatM1D config_v = VI.GetConfigV (vs1kpins); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vs1kpins); 
    CHECK(config_v < VS1K_MAX_VOLTAGE + Precision && config_v > VS1K_MAX_VOLTAGE - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

	// Connect:
    VISwitchModeM1D switch_mode = VI.GetSwitchMode (vs1kpins); 
    CHECK(switch_mode == VI_SWITCH_AUTO);
    VIConnectPathM1D connect_path = VI.GetConnectPath (vs1kpins); 
    CHECK(connect_path == VI_DISCONNECTED);

    //FROG this throws an exception, why?
    //VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_LOCAL);

    //    connect_mode = VI.GetConnectDZMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_REMOTE);

    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);

	// Triggers:
    //    ConnectStateM1D connect_state = VI.GetMeasureTriggerConnectState (
    //    	allpins, VI_TRIGGER_START);
    //    CHECK(connect_state == CONNECT_OFF);
    //    connect_state = VI.GetMeasureTriggerConnectState(
    //    	allpins, VI_TRIGGER_STEP);
    //    CHECK(connect_state == CONNECT_OFF);

    //    StringS1D sync_ref = VI.GetMeasureTriggerSyncRef (
    //    	allpins, VI_TRIGGER_START);
    //    CHECK(sync_ref == "");
    //    sync_ref = VI.GetMeasureTriggerSyncRef (
    //    	allpins, VI_TRIGGER_STEP);
    //    CHECK(sync_ref == "");
    
    // Rails:
    //    FloatM1D vmax = VI.GetRailVmax(allpins);
    //    CHECK(vmax == VS1K_MAX_VOLTAGE);
    //    FloatM1D vmin = VI.GetRailVmin(vs1kpins);
    //    CHECK(vmin == VS1K_MIN_VOLTAGE);

    // Accuracy:
    //    VIAccuracyM1D accuracy = VI.GetAccuracy (allpins);
    //    CHECK(accuracy == VI_ACCURACY_HIGH);

    // Compensation:
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    //    FloatM1D cload = VI.GetCompensationVCload (allpins);
    //    CHECK(cload == 0);

	// Force:
    //    FloatM1D clamp = VI.GetClampImax (allpins);
    //    CHECK(clamp == VS1K_INIT_ICLAMP_MAX);
    //    clamp = VI.GetClampImin (allpins);
    //    CHECK(clamp == VS1K_INIT_ICLAMP_MIN);
    //    clamp = VI.GetClampVmax (allpins);
    //    CHECK(clamp == VS1K_INIT_VCLAMP_MAX);
    //    clamp = VI.GetClampVmin (allpins);
    //    CHECK(clamp == VS1K_INIT_VCLAMP_MIN);
    
    FloatM1D force = VI.GetForceV (allpins);
    CHECK(force == 0);
    //    force = VI.GetForceI (allpins);
    //    CHECK(force == VS1K_INIT_IRANGE);
    
    FloatM1D force_range = VI.GetForceVRange (allpins);
    CHECK(force_range == VS1K_INIT_VRANGE);
    //    force_range = VI.GetForceIRange (allpins);
    //    CHECK(force_range == VS1K_INIT_IRANGE);
    
    VIForceTypeM1D force_type = VI.GetForceType (allpins);
    CHECK(force_type == VI_FORCE_V);

	// Measure setup:
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 1);

    FloatM1D meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VS1K_INIT_MVRANGE);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VS1K_INIT_MIRANGE);
    
    UnsignedM1D samples = VI.GetMeasureSamples(allpins);
    CHECK(samples == 1);

    //    FloatM1D delay = VI.GetMeasureDelay(allpins);
    //    CHECK(delay == SAMPLE_PERIOD_MINIMUM);

    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

    //    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(allpins);
    //    CHECK(filter_freq == 100e3);

    VIMeasureTypeM1D meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_UNDEFINED);

    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);

}

TEST(Initialize)
{
    printf ("\nTesting the Initialize API...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");

    // Start from different settings:
    VI.SetBandwidthV (allpins, VI_COMP_MIN_RISE_TIME, DBL_MAX);
    //    VI.SetSwitchMode (allpins, VI_SWITCH_HOT);
    //    VI.ConnectDZ (allpins, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Force (allpins, VI_FORCE_V, 100 V, 1000 V, 2 uA);
    VI.Gate (allpins, VI_GATE_ON);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5 V, 100, 1);
    VI.SetInvalidMeasureValue (allpins, 9999);

    // FROG see if there are more that we can mess with

    VI.Initialize (allpins);

	// Config:
    //    FloatM1D config_v = VI.GetConfigV (vs1kpins); 
    //    FloatM1D config_i = VI.GetConfigI (vs1kpins); 
    //    VIConfigModeM1D config_mode = VI.GetConfigMode (vs1kpins); 
    //    CHECK(config_v < VS1K_MAX_VOLTAGE + Precision && config_v > VS1K_MAX_VOLTAGE - Precision);
    //    CHECK(config_i < VS1K_MAX_CURRENT + Precision && config_i > VS1K_MAX_CURRENT - Precision);
    //    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

    //    config_v = VI.GetConfigV (vs1kbpins); 
    //    config_i = VI.GetConfigI (vs1kbpins); 
    //    config_mode = VI.GetConfigMode (vs1kbpins); 
    //    CHECK(config_v < VS1K_MAX_VOLTAGE + Precision && config_v > VS1K_MAX_VOLTAGE - Precision);
    //    CHECK(config_i < VS1K_MAX_CURRENT + Precision && config_i > VS1K_MAX_CURRENT - Precision);
    //    CHECK(config_mode == VI_CONFIG_CONTINUOUS);

	// Connect:
    VISwitchModeM1D switch_mode = VI.GetSwitchMode (allpins); 
    CHECK(switch_mode == VI_SWITCH_AUTO);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    //    connect_mode = VI.GetConnectDZMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_REMOTE);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);

	// Triggers:
    //    ConnectStateM1D connect_state = VI.GetMeasureTriggerConnectState (
    //    	allpins, VI_TRIGGER_START);
    //    CHECK(connect_state == CONNECT_OFF);
    //    connect_state = VI.GetMeasureTriggerConnectState(
    //    	allpins, VI_TRIGGER_STEP);
    //    CHECK(connect_state == CONNECT_OFF);

    //    StringS1D sync_ref = VI.GetMeasureTriggerSyncRef (
    //    	allpins, VI_TRIGGER_START);
    //    CHECK(sync_ref == "");
    //    sync_ref = VI.GetMeasureTriggerSyncRef (
    //    	allpins, VI_TRIGGER_STEP);
    //    CHECK(sync_ref == "");
    
    // Rails:
    //    FloatM1D vmax = VI.GetRailVmax(allpins);
    //    CHECK(vmax == VS1K_MAX_VOLTAGE);
    //    FloatM1D vmin = VI.GetRailVmin(vs1kpins);
    //    CHECK(vmin == VS1K_MIN_VOLTAGE);
    //    FloatM1D vminb = VI.GetRailVmin(vs1kbpins);
    //    CHECK(vminb == VS1K_MIN_VOLTAGE);

    // Accuracy:
    //    VIAccuracyM1D accuracy = VI.GetAccuracy (allpins);
    //    CHECK(accuracy == VI_ACCURACY_HIGH);

    // Compensation:
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    //    FloatM1D cload = VI.GetCompensationVCload (allpins);
    //    CHECK(cload == 0);

	// Force:
    //    FloatM1D clamp = VI.GetClampImax (allpins);
    //    CHECK(clamp == VS1K_INIT_ICLAMP_MAX);
    //    clamp = VI.GetClampImin (allpins);
    //    CHECK(clamp == VS1K_INIT_ICLAMP_MIN);
    //    clamp = VI.GetClampVmax (allpins);
    //    CHECK(clamp == VS1K_INIT_VCLAMP_MAX);
    //    clamp = VI.GetClampVmin (allpins);
    //    CHECK(clamp == VS1K_INIT_VCLAMP_MIN);

    FloatM1D force = VI.GetForceV (allpins);
    CHECK(force == 0);
    //    force = VI.GetForceI (allpins);
    //    CHECK(force == VS1K_INIT_IRANGE);
    
    FloatM1D force_range = VI.GetForceVRange (allpins);
    CHECK(force_range == VS1K_INIT_VRANGE);
    //    force_range = VI.GetForceIRange (allpins);
    //    CHECK(force_range == VS1K_INIT_IRANGE);
    
    VIForceTypeM1D force_type = VI.GetForceType (allpins);
    CHECK(force_type == VI_FORCE_V);

	// Measure setup:
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 1);

    FloatM1D meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VS1K_INIT_MVRANGE);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VS1K_INIT_MIRANGE);
    
    UnsignedM1D samples = VI.GetMeasureSamples(allpins);
    CHECK(samples == 1);

    //    FloatM1D delay = VI.GetMeasureDelay(allpins);
    //    CHECK(delay == SAMPLE_PERIOD_MINIMUM);

    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK(filter_freq == 100e3);

    VIMeasureTypeM1D meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_UNDEFINED);

    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);

}

TEST(ForceV)
{

    printf ("\nTesting force voltage APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");


    // Force a small voltage
    VI.ForceV (allpins, 10, 100);
    FloatM1D force = VI.GetForceV(allpins);
    CHECK(force == 10);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

    // It should be off...gate it on
    VI.Gate (allpins, VI_GATE_ON);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);

    // Now try gating it off again
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);

    // Now turn it on again
    VI.Gate (allpins, VI_GATE_ON);


    // Force a larger voltage
    VI.ForceV (allpins, 50, 100);
    force = VI.GetForceV(allpins);
    CHECK(force == 50);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

    // Try the 1000V range
    VI.ForceV (allpins, 50, 1000);
    force = VI.GetForceV(allpins);
    CHECK(force == 50);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    // Just for kicks, gate off and back on using the 1000V range
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Gate (allpins, VI_GATE_ON);

    VI.ForceV (allpins, 150, 1000);
    force = VI.GetForceV(allpins);
    CHECK(force == 150);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    VI.ForceV (allpins, 500, 1000);
    force = VI.GetForceV(allpins);
    CHECK(force == 500);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    VI.ForceV (allpins, 1000, 1000);
    force = VI.GetForceV(allpins);
    CHECK(force == 1000);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    // Try autorange
    VI.ForceV(allpins, 10);
    force = VI.GetForceV(allpins);
    CHECK(force == 10);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

    VI.ForceV(allpins, 100);
    force = VI.GetForceV(allpins);
    CHECK(force == 100);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

    VI.ForceV(allpins, 200);
    force = VI.GetForceV(allpins);
    CHECK(force == 200);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    VI.ForceV(allpins, 1000);
    force = VI.GetForceV(allpins);
    CHECK(force == 1000);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    // Put back to a reasonable level
    VI.ForceV(allpins, 10, 100);


    // Try all the bandwidth settings, and a few in between
    VI.6etBandwidth(allpins, 100 Hz);
    FloatM1D bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 100);

    VI.SetBandwidth(allpins, 150 Hz);
    bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 100);

    VI.SetBandwidth(allpins, 200 Hz);
    bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 200);

    VI.SetBandwidth(allpins, 300 Hz);
    bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 200);

    VI.SetBandwidth(allpins, 400 Hz);
    bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 400);

    VI.SetBandwidth(allpins, 700 Hz);
    bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 400);

    VI.SetBandwidth(allpins, 800 Hz);
    bandwidth = VI.GetBandwidth(allpins);
    CHECK(bandwidth == 800);

    VI.SetDefaultBandwidth(allpins);

    // Try compensation type
    VI.SetBandwidthV(allpins, VI_COMP_MIN_RISE_TIME, 0.0);
    VI.SetBandwidthV(allpins, VI_COMP_MIN_OVERSHOOT, 0.0);
    VI.SetBandwidthV(allpins, VI_COMP_MIN_SETTLING_TIME, 0.0);


#if 0
    VI.ForceV (vs1kpins, VS1K_MIN_VOLTAGE);
    FloatM1D force1 = VI.GetForceV(vs1kpins);
    CHECK(force1 == VS1K_MIN_VOLTAGE);
    FloatM1D range1 = VI.GetForceVRange(vs1kpins);
    //    CHECK(range1 == VS1K_MIN_VOLTAGE);
    CHECK(range1 == 100.0);

    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);

    // Force V with range
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE);
    force = VI.GetForceV(allpins);
    CHECK(force == VS1K_MAX_VOLTAGE);
    range = VI.GetForceVRange(allpins);
    CHECK(range == VS1K_MAX_VOLTAGE);

    VI.ForceV (vs1kpins, VS1K_MIN_VOLTAGE, VS1K_MIN_VOLTAGE);
    force1 = VI.GetForceV(vs1kpins);
    CHECK(force1 == VS1K_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vs1kpins);
    //    CHECK(range1 == VS1K_MIN_VOLTAGE);
    CHECK(range1 == 100.0);

    VI.ForceV(vs1kpins, 50);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 50);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 100);

    VI.ForceV(vs1kpins, 150);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 150);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 1000);

    VI.ForceV(vs1kpins, 750);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 750);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 1000);

    VI.ForceV(vs1kpins, 50, 100);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 50);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 100);

    VI.ForceV(vs1kpins, 50, 1000);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 50);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 1000);

    VI.ForceV(vs1kpins, 0, 100);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 100);

    VI.ForceV(vs1kpins, 50, 1000);
    force = VI.GetForceV(vs1kpins);
    CHECK(force == 50);
    range = VI.GetForceVRange(vs1kpins);
    CHECK(range == 1000);

    //    printf("\nerror....\n");
    //    VI.ForceV(vs1kpins, 500, 100);
    //    force = VI.GetForceV(vs1kpins);
    //    CHECK(force == 50);
    //    range = VI.GetForceVRange(allpins);
    //    CHECK(range == 1000);

    // We don't have clamps, but run a simple test to make sure the function works.
    // Note that clamp arguments are ignored.

    VI.Force (allpins, VI_FORCE_V, 60, 100, 12345, 23456);
    force = VI.GetForceV(allpins);
    CHECK(force == 60);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

	// Single clamp with range:
    VI.Force (allpins, VI_FORCE_V, 200, 1000, 34567);

    force = VI.GetForceV(allpins);
    CHECK(force == 200);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);
    //    clamp_max = VI.GetClampImax(allpins);
    //    CHECK(clamp_max == VS1K_MAX_CURRENT);
    //    clamp_min = VI.GetClampImin(allpins);
    //    CHECK(clamp_min == VS1K_MIN_CURRENT);

    VI.Force (vs1kpins, VI_FORCE_V, VS1K_MIN_VOLTAGE, VS1K_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vs1kpins);
    CHECK(force1 == VS1K_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vs1kpins);
    CHECK(range1 == 100);
    //    FloatM1D clamp_max1 = VI.GetClampImax(vs1kpins);
    //    CHECK(clamp_max1 == .0005*.01);
    //    FloatM1D clamp_min1 = VI.GetClampImin(vs1kpins);
    //    CHECK(clamp_min1 == -.0005*.01);

    VI.Force (vs1kbpins, VI_FORCE_V, VS1K_MIN_VOLTAGE, VS1K_MIN_VOLTAGE, 
    	.0005*.01, -.0005*.01);
    force1 = VI.GetForceV(vs1kpins);
    CHECK(force1 == VS1K_MIN_VOLTAGE);
    range1 = VI.GetForceVRange(vs1kbpins);
    CHECK(range1 == 100);
    //    clamp_max1 = VI.GetClampImax(vs1kbpins);
    //    CHECK(clamp_max1 == .0005*.01);
    //    clamp_min1 = VI.GetClampImin(vs1kbpins);
    //    CHECK(clamp_min1 == -.0005*.01);


    //------------------------ Test the range selection ------------------------

	// In autorange mode:
    VI.ForceV (allpins, 9.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

    VI.ForceV (allpins, 999.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

	// Force V with range mode:
    VI.ForceV (allpins, 0, 99.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 100);

    VI.ForceV (allpins, 0, 999.99);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 1000);

    //-------------------------- Test multisite --------------------------------
	FloatM1D force_set, range_set, range_expect, clamp_min_set, clamp_max_set;
    CHECKER_FILL_M1D (force_set, allpins.GetNumPins(), 
    	30, 150);
    CHECKER_FILL_M1D (range_set, allpins.GetNumPins(), 
    	100, 1000);
    CHECKER_FILL_M1D (range_expect, allpins.GetNumPins(), 
    	100, 1000);
    //    CHECKER_FILL_M1D (clamp_min_set, allpins.GetNumPins(), 
    //    	-.02, -.03);
    //    CHECKER_FILL_M1D (clamp_max_set, allpins.GetNumPins(), 
    //    	.01, .005);

    VI.ForceV (allpins, force_set);
    force = VI.GetForceV(allpins);
    CHECK(force == force_set);
    range = VI.GetForceVRange(allpins);
    CHECK(range == range_expect);

	// Change the cache to go around the redundancy check:
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE);

    VI.ForceV (allpins, force_set, range_set);
    force = VI.GetForceV(allpins);
    CHECK(force == force_set);
    range = VI.GetForceVRange(allpins);
    CHECK(range == range_expect);

	// Change the cache to go around the redundancy check:
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE);

    VI.Force (allpins, VI_FORCE_V, force_set, range_set, clamp_max_set, clamp_min_set);
    force = VI.GetForceV(allpins);
    CHECK(force == force_set);
    range = VI.GetForceVRange(allpins);
    CHECK(range == range_expect);
    //    clamp_max = VI.GetClampImax(allpins);
    //    CHECK(clamp_max == clamp_max_set);
    //    clamp_min = VI.GetClampImin(allpins);
    //    CHECK(clamp_min == clamp_min_set);

#endif

}






TEST(Newstuff)
{

    printf ("\nTesting new stuff...\n");
    PinML vs1kpins 	("pin1");

    VIGuardModeM1D mode = VI.GetGuardDisconnectMode (vs1kpins); 
    CHECK(mode == VI_GUARD_FLOATING);
    VI.SetGuardDisconnectMode (vs1kpins, VI_GUARD_GROUNDED); 
    mode = VI.GetGuardDisconnectMode (vs1kpins); 
    CHECK(mode == VI_GUARD_GROUNDED);

    VIConnectMSModeM1D msmode = VI.GetConnectMSMode(vs1kpins);
    CHECK(msmode == VI_CONNECT_MS_BOTH);
    VI.ConnectMS(vs1kpins, VI_CONNECT_MS_HS);
    msmode = VI.GetConnectMSMode(vs1kpins);
    CHECK(msmode == VI_CONNECT_MS_HS);

    FloatM1D thresh = VI.GetChargeWaitThreshold(vs1kpins);
    CHECK(thresh == 50.0);
    VI.SetChargeWaitThreshold(vs1kpins, 75);
    thresh = VI.GetChargeWaitThreshold(vs1kpins);
    CHECK(thresh == 75.0);

}


TEST(Errors)
//void Errors()
{
#if 0
    printf ("\nTesting errors...\n");
    
    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");
    PinML dvmpin	("dvmpin");

    // Config
    //    VI.SetConfig (vs1kpins, VS1K_MAX_VOLTAGE + Precision, VS1K_MAX_CURRENT, VI_CONFIG_CONTINUOUS);
    //    VI.SetConfig (vs1kpins, VS1K_MIN_VOLTAGE - Precision, VS1K_MIN_CURRENT, VI_CONFIG_CONTINUOUS);
    //    VI.SetConfig (allpins, VS1K_MAX_VOLTAGE, VS1K_MAX_CURRENT + Precision, VI_CONFIG_CONTINUOUS);
    //    VI.SetConfig (allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_CURRENT - Precision, VI_CONFIG_CONTINUOUS);
    //    VI.SetConfig (allpins, VS1K_MIN_VOLTAGE, VS1K_MIN_CURRENT, (VIConfigModeS)100);

	// Connect:
    VI.ConnectMS (allpins);							// not supported
    VI.DisconnectMS (allpins);						// not supported
    VI.GetMSState (allpins);						// not supported
    VI.SetGateMode (allpins, VI_GATE_NO_AUTO_OFF);	// not supported
    VI.GetGateMode (allpins);						// not supported
    VI.SetGateTime (allpins, 0.0);					// not supported
    VI.GetGateTime (allpins);						// not supported
    VI.SetSwitchMode (allpins, (VISwitchModeS)100);
    VI.Connect (allpins, VI_LOOPBACK, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_ABUS, VI_MODE_LOCAL);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE_HIZ);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.ConnectDZ (allpins, (VIConnectModeS)100);
    VI.Gate (allpins, VI_GATE_OFF_HIZ);

	// Triggers:
    VI.ConnectMeasureTrigger (allpins, VI_TRIGGER_START, "");
    VI.DisconnectMeasureTrigger (allpins, (VITriggerTypeS)100);

	// Triggers - unsupported:
    VI.ConnectSourceTrigger (allpins, VI_TRIGGER_START, "");
    VI.DisconnectSourceTrigger (allpins, VI_TRIGGER_START);
    VI.GetSourceTriggerConnectState (allpins, VI_TRIGGER_START);
    VI.GetSourceTriggerSyncRef (allpins, VI_TRIGGER_START);

    // Rails:
    VI.SetRailsV(vs1kpins, VS1K_MAX_VOLTAGE + Precision, VS1K_MIN_VOLTAGE);
    VI.SetRailsV(vs1kpins, -Precision, VS1K_MIN_VOLTAGE);
    VI.SetRailsV(vs1kpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE - Precision);
    VI.SetRailsV(vs1kpins, VS1K_MAX_VOLTAGE, Precision);

    // Ripple - unsupported:
    VI.ConnectRipple (allpins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_NONINVERTED);
    VI.DisconnectRipple (allpins);
    VI.GetRippleConnectPath (allpins);
    VI.GetRippleMode (allpins);
    VI.SetRippleGain (allpins, 1.6);
    VI.GetRippleGain (allpins);
	
    // Timeout:
    VI.SetTimeout (-1);    
    VI.SetTimeout (120 + Precision);    
    
    // Source - unsupported:
    VI.SetSource (allpins, VI_SOURCE_VIS);
    VI.GetSource (allpins);
    
    // Waveforms - unsupported:
    VI.DefineWaveform ("Wave1", allpins);
    VI.GetWaveformSampleRate ("Wave1", allpins);
    VI.GetWaveformRange ("Wave1", allpins);
    VI.LoadWaveform ("Wave1", FloatS1D(100));
    VI.SelectWaveform("Wave1", allpins);
    VI.PrepareWaveform();
    VI.StartWaveform(allpins);
    VI.StopWaveform (allpins);
    VI.DeleteWaveform ("Wave1");

    // Compensation - unsupported:
    VI.SetBandwidth (allpins, 10 kHz); 
    VI.GetBandwidth (allpins); 
    VI.SetAmmeterCompensation (allpins, true); 
    VI.GetAmmeterCompensationState (allpins); 
    VI.SetBandwidthFactors (allpins, 1, 2, 3);
    FloatM1D t1(allpins.GetNumPins());
    FloatM1D t2(allpins.GetNumPins());
    FloatM1D g(allpins.GetNumPins());
    VI.GetBandwidthFactors (allpins, t1, t2, g);

	// Compensation:    
    VI.SetBandwidthV (allpins, (VICompensationTypeS)100, 0);

	// Force V autorange:
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE + Precision);
    VI.ForceV (vs1kpins, VS1K_MIN_VOLTAGE - Precision);

	// Force V with range:
    VI.ForceV (allpins, 0, VS1K_MAX_VOLTAGE + Precision);
    VI.ForceV (vs1kpins, 0, VS1K_MIN_VOLTAGE - Precision);
    VI.ForceV (allpins, VS1K_MAX_VOLTAGE + Precision, VS1K_MAX_VOLTAGE);
    VI.ForceV (vs1kpins, VS1K_MIN_VOLTAGE - Precision, VS1K_MIN_VOLTAGE);
    VI.ForceV (vs1kpins, VS1K_MIN_VOLTAGE - Precision, -VS1K_MIN_VOLTAGE);

	// I clamps down to 4% of measure range:
	VI.SetMeasureIRange (allpins, .0005);
    VI.SetClampsI (vs1kpins, VS1K_MAX_CURRENT + Precision, VS1K_MIN_CURRENT);
    VI.SetClampsI (vs1kpins, - Precision, VS1K_MIN_CURRENT);
    VI.SetClampsI (vs1kpins, VS1K_MAX_CURRENT, VS1K_MIN_CURRENT - Precision);
    VI.SetClampsI (vs1kpins, VS1K_MAX_CURRENT, Precision);

	// Force V with range and clamps:
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE + Precision, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (vs1kpins, VI_FORCE_V, 0, VS1K_MIN_VOLTAGE - Precision, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, VS1K_MAX_VOLTAGE + Precision, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (vs1kpins, VI_FORCE_V, VS1K_MIN_VOLTAGE - Precision, VS1K_MIN_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (vs1kpins, VI_FORCE_V, VS1K_MIN_VOLTAGE - Precision, -VS1K_MIN_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT + Precision, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	- Precision, VS1K_MIN_CURRENT);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT -  Precision);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, Precision);

	// Force I autorange:
    VI.ForceI (allpins, VS1K_MAX_CURRENT + Precision);
    VI.ForceI (allpins, VS1K_MIN_CURRENT - Precision);

	// Force I with range:
    VI.ForceI (allpins, 0, VS1K_MAX_CURRENT + Precision);
    VI.ForceI (allpins, 0, VS1K_MIN_CURRENT - Precision);
    VI.ForceI (allpins, VS1K_MAX_CURRENT + Precision, VS1K_MAX_CURRENT);
    VI.ForceI (allpins, VS1K_MIN_CURRENT - Precision, VS1K_MIN_CURRENT);
    VI.ForceI (allpins, VS1K_MIN_CURRENT - Precision, VS1K_MAX_CURRENT);

	// V clamps and separation down to 4% of 16V:
    VI.SetClampsV (vs1kpins, VS1K_MAX_VOLTAGE + Precision, VS1K_MIN_VOLTAGE);
    VI.SetClampsV (vs1kpins, VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION - 
    	Precision, VS1K_MIN_VOLTAGE);
    VI.SetClampsV (vs1kpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE - Precision);
    VI.SetClampsV (vs1kpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE - 
    	VS1K_VCLAMP_SEPARATION + Precision);

	// Force I with range and clamps:
    VI.Force (allpins, VI_FORCE_I, 0, VS1K_MAX_CURRENT + Precision, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, VS1K_MIN_CURRENT - Precision, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VS1K_MAX_CURRENT + Precision, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, VS1K_MIN_CURRENT - Precision, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (vs1kpins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE + Precision, VS1K_MIN_VOLTAGE);
    VI.Force (vs1kpins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION - 
    	Precision, VS1K_MIN_VOLTAGE);
    VI.Force (vs1kpins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE -  Precision);
    VI.Force (vs1kpins, VI_FORCE_I, 0, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE - 
    	VS1K_VCLAMP_SEPARATION + Precision);

	// Measure:
    VI.SetMeasureVRange (allpins, VS1K_MAX_VOLTAGE + Precision);
    VI.SetMeasureVRange (vs1kpins, VS1K_MIN_VOLTAGE - Precision);
    VI.SetMeasureIRange (allpins, VS1K_MAX_CURRENT + Precision);
    VI.SetMeasureIRange (allpins, VS1K_MIN_CURRENT - Precision);

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasure (vs1kpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE - Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT + Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_CURRENT - Precision, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_CURRENT, 1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE + Precision, 1, 10 usec);
    VI.StartMeasureDiff (vs1kpins, vs1kpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE - Precision, 1, 10 usec);


	// Insufficient FIFO:
	VI.ClearMeasurements (allpins);
	VI.SetMeasureSamples (allpins, 1);    
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
	VI.SetMeasureSamples (allpins, VS1K_MAX_SAMPLES);    
    VI.StartMeasure (vs1kpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE,
    	VS1K_MAX_VOLTAGE, VS1K_MAX_SAMPLES, 10 usec);
    VI.StartMeasure (vs1kpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE, VS1K_MAX_SAMPLES, 10 usec);
    
	// Samples:
	VI.SetMeasureSamples (allpins, 0);    
	VI.SetMeasureSamples (allpins, VS1K_MAX_SAMPLES+1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES+1, 10 usec);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 0, 10 usec);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES+1, 10 usec);

	// Measure delay:
    //	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM - Precision);    
    //	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MAXIMUM + Precision);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM - Precision);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM + Precision);

	// Measure method:
    VI.SetMeasureMethod((MeasureMethodS)100);
    
    // ABUS connection:
    SYS.Connect (vs1kpins, SYS_PATH_DUT, SYS_VI_MODE_LOCAL, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vs1kpins, SYS_PATH_RIPPLE, SYS_VI_MODE_LOCAL, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vs1kpins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vs1kpins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_SE, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
    SYS.Connect (vs1kpins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_DIFF, 
    			 dvmpin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
#endif    
}

TEST(Config)
{
#if 0
    printf ("\nTesting config APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");

	VI.SetConfigIndependent (allpins);
    
    // VS1K limits:
    VI.SetConfig (vs1kpins, VS1K_MAX_VOLTAGE/2, VS1K_MAX_CURRENT/2);
    FloatM1D config_v = VI.GetConfigV (vs1kpins); 
    FloatM1D config_i = VI.GetConfigI (vs1kpins); 
    VIConfigModeM1D config_mode = VI.GetConfigMode (vs1kpins); 
    CHECK(config_v < VS1K_MAX_VOLTAGE + Precision && config_v > VS1K_MAX_VOLTAGE - Precision);
    CHECK(config_i < VS1K_MAX_CURRENT + Precision && config_i > VS1K_MAX_CURRENT - Precision);
    CHECK(config_mode == VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vs1kpins, VS1K_MAX_VOLTAGE - Precision, VS1K_MAX_CURRENT - Precision, VI_CONFIG_CONTINUOUS);
    VI.SetConfig (vs1kpins, VS1K_MIN_VOLTAGE + Precision, VS1K_MIN_CURRENT + Precision, VI_CONFIG_CONTINUOUS);

#endif
}

TEST(Connect)
{
    printf ("\nTesting connect APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML allpins	("allvs1kpins");

	// Switch mode:
    VISwitchModeM1D switch_mode_set;
    CHECKER_FILL_M1D (switch_mode_set, allpins.GetNumPins(), 
    	VI_SWITCH_AUTO, VI_SWITCH_AUTO);
    VI.SetSwitchMode (allpins, switch_mode_set);
    VISwitchModeM1D switch_mode_get = VI.GetSwitchMode (allpins); 
    CHECK(switch_mode_set == switch_mode_get);

    VIConnectModeM1D connect_mode_set, connect_mode_get;
    
	// Connect DZ:
    //    COL_FILL_M1D (connect_mode_set, allpins.GetNumPins(), 
    //    	VI_MODE_LOCAL, VI_MODE_REMOTE);
    //    VI.ConnectDZ (allpins, connect_mode_set);
    //    VIConnectModeM1D connect_mode_get = VI.GetConnectDZMode (allpins); 
    //    CHECK(connect_mode_get == connect_mode_set);
	
    // Check that the DZ is a per board feature (last row/site prevails):
    //    VI.ConnectDZ (allpins, VI_MODE_REMOTE);
    //    ROW_FILL_M1D (connect_mode_set, allpins.GetNumPins(), 
    //    	VI_MODE_LOCAL, VI_MODE_REMOTE);
    // this will all be ditched eventually -hmb
    //    VI.ConnectDZ (PinML("vs1kbpin2+vs1kbpin3"), connect_mode_set);
    //    connect_mode_get = VI.GetConnectDZMode (PinML("vs1kbpin2+vs1kbpin3")); 
    //    CHECK(connect_mode_get == VI_MODE_REMOTE);

	// Check scalar Connect and Gate:
    VI.SetSwitchMode (allpins,  VI_SWITCH_AUTO);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_LOCAL);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL); //REMOTE maps to LOCAL
    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_THROUGH); //REMOTE maps to LOCAL
    
    //    VI.Connect (allpins, VI_TO_DUT, VI_MODE_VM);
    //    connect_path = VI.GetConnectPath (allpins); 
    //    CHECK(connect_path == VI_TO_DUT);
    //    connect_mode = VI.GetConnectMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_VM);

    VI.Gate (allpins, VI_GATE_ON);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    
    // Check non-scalar Connect:
    VI.SetSwitchMode (vs1kpins,  VI_SWITCH_AUTO);
    //    VI.SetSwitchMode (vs1kbpins, VI_SWITCH_HOT);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_LOCAL);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_THROUGH);
    
    //    VI.Connect (allpins, VI_TO_DUT, VI_MODE_VM);
    //    connect_path = VI.GetConnectPath (allpins); 
    //    CHECK(connect_path == VI_TO_DUT);
    //    connect_mode = VI.GetConnectMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_VM);
    
    // Check multisite:
    VI.SetSwitchMode (allpins, VI_SWITCH_AUTO);
    CHECKER_FILL_M1D (connect_mode_set, allpins.GetNumPins(), 
    	VI_MODE_LOCAL, VI_MODE_THROUGH);
    VI.Connect (allpins, VIConnectPathM1D(allpins.GetNumPins(), VI_TO_DUT), 
    	connect_mode_set);
    connect_mode_get = VI.GetConnectMode (allpins); 
    CHECK(connect_mode_set == connect_mode_get);

	// Gate:
    VIGateStateM1D gate_state_set;
    CHECKER_FILL_M1D (gate_state_set, allpins.GetNumPins(), 
    	VI_GATE_ON, VI_GATE_OFF_LOZ);
    VI.Gate (allpins, gate_state_set);
    VIGateStateM1D gate_state_get = VI.GetGateState (allpins); 
    CHECK(gate_state_set == gate_state_get);
    
	// Disconnect
    VI.Disconnect (allpins);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    //    connect_mode = VI.GetConnectMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_LOCAL);

    //    connect_mode = VI.GetConnectDZMode (allpins); 
    //    CHECK(connect_mode == VI_MODE_REMOTE);
    
    // Walk through the redundancy check code:    
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.Connect (allpins, VI_TO_DUT, VI_MODE_THROUGH);
    VI.Gate (allpins, VI_GATE_ON);
    VI.Gate (allpins, VI_GATE_ON);
    VI.Disconnect (allpins);
    VI.Disconnect (allpins);
}

TEST(Triggers)
{
#if 0
    printf ("\nTesting trigger APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");

	// Can't test the connect in EUT. Will do the others:
    
    VI.DisconnectMeasureTrigger (allpins, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger (allpins, VI_TRIGGER_STEP);

    ConnectStateM1D connect_state = VI.GetMeasureTriggerConnectState (
    	allpins, VI_TRIGGER_START);
    CHECK(connect_state == CONNECT_OFF);
    connect_state = VI.GetMeasureTriggerConnectState(
    	allpins, VI_TRIGGER_STEP);
    CHECK(connect_state == CONNECT_OFF);

    StringS1D sync_ref = VI.GetMeasureTriggerSyncRef (
    	allpins, VI_TRIGGER_START);
    CHECK(sync_ref == "");
    sync_ref = VI.GetMeasureTriggerSyncRef (
    	allpins, VI_TRIGGER_STEP);
    CHECK(sync_ref == "");
#endif
}

TEST(Rails)
{
#if 0
    printf ("\nTesting rails APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");
    PinML vs1kbpin2	("vs1kbpin2");
    PinML vs1kbboard("vs1kbboardpins");
    PinML vs1kbsurround("vs1kbsurroundpins");

    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.SetRailsV(vs1kpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.SetRailsV(vs1kbpins, 40 V, -2 V);
    FloatM1D vmax = VI.GetRailVmax(vs1kbboard);
    CHECK(vmax == VS1K_MAX_VOLTAGE);
    FloatM1D vmin = VI.GetRailVmin(vs1kbboard);
    CHECK(vmin == VS1K_MIN_VOLTAGE);
    FloatM1D vmaxsur = VI.GetRailVmax(vs1kbsurround);
    CHECK(vmaxsur == VS1K_MAX_VOLTAGE);

    VI.SetMeasureVRange (vs1kbpins, 40);
    FloatM1D meas_range = VI.GetMeasureVRange (vs1kbpins);
    CHECK(meas_range == VS1K_MAX_VOLTAGE);

    VI.SetRailsV(vs1kbpins, 10 V, -2 V);
    vmax = VI.GetRailVmax(vs1kbboard);
    CHECK(vmax == VS1K_MAX_VOLTAGE);
    vmin = VI.GetRailVmin(vs1kbboard);
    CHECK(vmin == VS1K_MIN_VOLTAGE);

    VI.SetRailsV(vs1kpins, 10 V, -10 V);
    FloatM1D vmaxa = VI.GetRailVmax(vs1kpins);
    CHECK(vmaxa == VS1K_MAX_VOLTAGE);
    FloatM1D vmina = VI.GetRailVmin(vs1kpins);
    CHECK(vmina == VS1K_MIN_VOLTAGE);
    meas_range = VI.GetMeasureVRange (vs1kbpins);
    CHECK(meas_range == VS1K_MAX_VOLTAGE);
#endif
}



TEST(ForceI)
{
#if 0
    printf ("\nTesting force current APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");

    //--------------------------- Test the limits ------------------------------
	// Force I autorange
	// Start from the opposite mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.SetClampsV (allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.ForceI (allpins, VS1K_MAX_CURRENT);
    FloatM1D force = VI.GetForceI(allpins);
    CHECK(force == VS1K_MAX_CURRENT);
    FloatM1D range = VI.GetForceIRange(allpins);
    CHECK(range == VS1K_MAX_CURRENT);

    VI.ForceI (allpins, VS1K_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -VS1K_MIN_CURRENT);

    //Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.ForceI (vs1kbpins, VS1K_MAX_CURRENT);
    FloatM1D force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MAX_CURRENT);
    FloatM1D range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == VS1K_MAX_CURRENT);   // legacy keeps he range at 100mA

    VI.ForceI (vs1kbpins, VS1K_MIN_CURRENT);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MIN_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == -VS1K_MIN_CURRENT);	// legacy keeps he range at 100mA

    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

	// Force I with range
	// Start from the opposite mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.SetClampsV (allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.ForceI (allpins, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VS1K_MAX_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == VS1K_MAX_CURRENT);

    VI.ForceI (allpins, VS1K_MIN_CURRENT, VS1K_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -VS1K_MIN_CURRENT);

    VI.ForceI (allpins, VS1K_MIN_CURRENT, -VS1K_MIN_CURRENT);
    force = VI.GetForceI(allpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(allpins);
    CHECK(range == -VS1K_MIN_CURRENT);

    //Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.ForceI (vs1kbpins, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MAX_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == VS1K_MAX_CURRENT);   // legacy keeps he range at 100mA

    VI.ForceI (vs1kbpins, VS1K_MIN_CURRENT, VS1K_MIN_CURRENT);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MIN_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == -VS1K_MIN_CURRENT);	// legacy keeps he range at 100mA

    VI.ForceI (vs1kbpins, VS1K_MIN_CURRENT, -VS1K_MIN_CURRENT);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MIN_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == -VS1K_MIN_CURRENT);	// legacy keeps he range at 100mA

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

	// V clamps and separation down to 4% of 16V:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.SetClampsV (vs1kpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    FloatM1D clamp_max = VI.GetClampVmax(vs1kpins);
    CHECK(clamp_max == VS1K_MAX_VOLTAGE);
    FloatM1D clamp_min = VI.GetClampVmin(vs1kpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.SetClampsV (vs1kpins, VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION, VS1K_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vs1kpins);
    CHECK(clamp_max == VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION);
    VI.SetClampsV (vs1kpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE - VS1K_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vs1kpins);
    CHECK(clamp_min == VS1K_MAX_VOLTAGE - VS1K_VCLAMP_SEPARATION);

    VI.SetClampsV (vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vs1kbpins);
    CHECK(clamp_max == VS1K_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vs1kbpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.SetClampsV (vs1kbpins, VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION, VS1K_MIN_VOLTAGE);
    clamp_max = VI.GetClampVmax(vs1kbpins);
    CHECK(clamp_max == VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION);
    VI.SetClampsV (vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MAX_VOLTAGE - VS1K_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vs1kbpins);
    CHECK(clamp_min == VS1K_MAX_VOLTAGE - VS1K_VCLAMP_SEPARATION);

	// Force I with range and clamps:
	// Start from the opposite mode:
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.SetClampsV (allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.Force (vs1kpins, VI_FORCE_I, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kpins);
    CHECK(force == VS1K_MAX_CURRENT);
    range = VI.GetForceIRange(vs1kpins);
    CHECK(range == VS1K_MAX_CURRENT);
    clamp_max = VI.GetClampVmax(vs1kpins);
    CHECK(clamp_max == VS1K_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vs1kpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.Force (vs1kpins, VI_FORCE_I, VS1K_MIN_CURRENT, VS1K_MIN_CURRENT, 
    	VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(vs1kpins);
    CHECK(range == -VS1K_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vs1kpins);
    CHECK(clamp_max == VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vs1kpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.Force (vs1kpins, VI_FORCE_I, VS1K_MIN_CURRENT, -VS1K_MIN_CURRENT, 
    	VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(vs1kpins);
    CHECK(range == -VS1K_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vs1kpins);
    CHECK(clamp_max == VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vs1kpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.Force (vs1kbpins, VI_FORCE_I, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kbpins);
    CHECK(force == VS1K_MAX_CURRENT);
    range = VI.GetForceIRange(vs1kbpins);
    CHECK(range == VS1K_MAX_CURRENT);
    clamp_max = VI.GetClampVmax(vs1kbpins);
    CHECK(clamp_max == VS1K_MAX_VOLTAGE);
    clamp_min = VI.GetClampVmin(vs1kbpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.Force (vs1kbpins, VI_FORCE_I, VS1K_MIN_CURRENT, VS1K_MIN_CURRENT, 
    	VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kbpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(vs1kbpins);
    CHECK(range == -VS1K_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vs1kbpins);
    CHECK(clamp_max == VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vs1kbpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    VI.Force (vs1kbpins, VI_FORCE_I, VS1K_MIN_CURRENT, -VS1K_MIN_CURRENT, 
    	VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kbpins);
    CHECK(force == VS1K_MIN_CURRENT);
    range = VI.GetForceIRange(vs1kbpins);
    CHECK(range == -VS1K_MIN_CURRENT);
    clamp_max = VI.GetClampVmax(vs1kbpins);
    CHECK(clamp_max == VS1K_MIN_VOLTAGE + VS1K_VCLAMP_SEPARATION);
    clamp_min = VI.GetClampVmin(vs1kbpins);
    CHECK(clamp_min == VS1K_MIN_VOLTAGE);

    //Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.Force (vs1kbpins, VI_FORCE_I, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MAX_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == VS1K_MAX_CURRENT);   // legacy keeps he range at 100mA

    VI.Force (vs1kbpins, VI_FORCE_I, VS1K_MIN_CURRENT, VS1K_MIN_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MIN_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == -VS1K_MIN_CURRENT);	// legacy keeps he range at 100mA

    VI.Force (vs1kbpins, VI_FORCE_I, VS1K_MIN_CURRENT, -VS1K_MIN_CURRENT, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force1 = VI.GetForceI(vs1kbpins);
    CHECK(force1 == VS1K_MIN_CURRENT);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == -VS1K_MIN_CURRENT);	// legacy keeps he range at 100mA

    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);

    //------------------------ Test the range selection ------------------------

	// In autorange mode:
    VI.SetRailsV(allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.ForceI (allpins, 4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.ForceI (allpins, -4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.ForceI (allpins, 4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.ForceI (allpins, -4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.ForceI (allpins, 4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.ForceI (allpins, -4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.ForceI (allpins, 4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.ForceI (allpins, -4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.ForceI (allpins, .099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);
    VI.ForceI (allpins, -.099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);

	// Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.ForceI (vs1kbpins, .049);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == .1);
    VI.ForceI (vs1kbpins, -.049);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == .1);

	// Force I with range mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.ForceI (allpins, 0, 4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.ForceI (allpins, 0, -4.99e-6);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.ForceI (allpins, 0, 4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.ForceI (allpins, 0, -4.99e-5);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.ForceI (allpins, 0, 4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.ForceI (allpins, 0, -4.99e-4);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.ForceI (allpins, 0, 4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.ForceI (allpins, 0, -4.99e-3);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.ForceI (allpins, 0, .099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);
    VI.ForceI (allpins, 0, -.099);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);

	// Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.ForceI (vs1kbpins, 0, .049);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == .1);
    VI.ForceI (vs1kbpins, 0, -.049);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == .1);

	// Force I with range and clamps:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-6, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-6, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-6);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-5, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-5, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-5);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-4, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-4, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);

    VI.Force (allpins, VI_FORCE_I, 0, 4.99e-3, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    VI.Force (allpins, VI_FORCE_I, 0, -4.99e-3, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);

    VI.Force (allpins, VI_FORCE_I, 0, .099, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);
    VI.Force (allpins, VI_FORCE_I, 0, -.099, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range = VI.GetForceIRange(allpins);
    CHECK(range == .1);

	// Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (vs1kbpins, VI_FORCE_I, 0, .049, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == .1);
    VI.Force (vs1kbpins, VI_FORCE_I, 0, -.049, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    range1 = VI.GetForceIRange(vs1kbpins);
    CHECK(range1 == .1);

    //-------------------------- Test multisite --------------------------------
	FloatM1D force_set, range_set, range_expect, clamp_min_set, clamp_max_set;
    CHECKER_FILL_M1D (force_set, allpins.GetNumPins(), 
    	.003, .015);
    CHECKER_FILL_M1D (range_set, allpins.GetNumPins(), 
    	.00499, .099);
    CHECKER_FILL_M1D (range_expect, allpins.GetNumPins(), 
    	.005, .1);
    CHECKER_FILL_M1D (clamp_min_set, allpins.GetNumPins(), 
    	-2, -3);
    CHECKER_FILL_M1D (clamp_max_set, allpins.GetNumPins(), 
    	1, 5);

    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.ForceI (allpins, force_set);
    force = VI.GetForceI(allpins);
    CHECK(force == force_set);
    range = VI.GetForceIRange(allpins);
    CHECK(range == range_expect);

	// Change the cache to go around the redundancy check:
    VI.ForceI (allpins, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT);

    VI.ForceI (allpins, force_set, range_set);
    force = VI.GetForceI(allpins);
    CHECK(force == force_set);
    range = VI.GetForceIRange(allpins);
    CHECK(range == range_expect);

	// Change the cache to go around the redundancy check:
    VI.ForceI (allpins, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT);

    VI.Force (allpins, VI_FORCE_I, force_set, range_set, clamp_max_set, clamp_min_set);
    force = VI.GetForceI(allpins);
    CHECK(force == force_set);
    range = VI.GetForceIRange(allpins);
    CHECK(range == range_expect);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == clamp_max_set);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == clamp_min_set);

	//-------------------- Test clipping when reducing rails -------------------
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.ForceI (vs1kbpins, VS1K_MAX_CURRENT, VS1K_MAX_CURRENT);
    VI.SetMeasureIRange (vs1kbpins, VS1K_MAX_CURRENT);
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kbpins);
    CHECK(force == VS1K_MAX_CURRENT);
    range = VI.GetForceIRange(vs1kbpins);
    CHECK(range == VS1K_MAX_CURRENT);
    FloatM1D meas_range = VI.GetMeasureIRange(vs1kbpins);
    CHECK(meas_range == VS1K_MAX_CURRENT);    

    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.ForceI (vs1kbpins, VS1K_MIN_CURRENT, VS1K_MAX_CURRENT);
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    force = VI.GetForceI(vs1kbpins);
    CHECK(force == VS1K_MIN_CURRENT);
#endif
}

TEST(ConnectSequence)
{
#if 0
    printf ("\nTesting connect sequence APIs...\n");

    PinML allpins	("allvs1kpins");
	// Start from the opposite mode:
    VI.SetRailsV(allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Force (allpins, VI_FORCE_I, 0, .0005, 
    	VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.SetClampsI (allpins, VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (allpins);

    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_APPLY);
    FloatM1D force = VI.GetForceV(allpins);
    CHECK(force == 1);
    FloatM1D range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == 0.005);
    FloatM1D clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .02);
    FloatM1D clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.01);
    VIForceTypeM1D force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    VIGateStateM1D gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    VIConnectModeM1D connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, 4.99e-4, .002, -0.001, VI_FORCE_REMOVE);
    force = VI.GetForceV(allpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == 0.0005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .002);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.001);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);
    
    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_CONNECT);
    force = VI.GetForceV(allpins);
    CHECK(force == 1);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == 0.005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .02);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.01);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, 4.99e-4, .002, -0.001, VI_FORCE_ENABLE);
    force = VI.GetForceV(allpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == .0005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .002);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.001);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
    
    VI.Force (allpins, VI_FORCE_V, 1, 3.99, 4.99e-3, .020, -0.010, VI_FORCE_DISABLE);
    force = VI.GetForceV(allpins);
    CHECK(force == 1);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 4);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == .005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .02);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.01);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_V, 0, 15.99, 4.99e-4, .002, -0.001, UTL_VOID);
    force = VI.GetForceV(allpins);
    CHECK(force == 0);
    range = VI.GetForceVRange(allpins);
    CHECK(range == 16);
    range = VI.GetMeasureIRange(allpins);
    CHECK(range == .0005);
    clamp_max = VI.GetClampImax(allpins);
    CHECK(clamp_max == .002);
    clamp_min = VI.GetClampImin(allpins);
    CHECK(clamp_min == -.001);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_V);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.SetClampsV (allpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Gate (allpins, VI_GATE_OFF_LOZ);
    VI.Disconnect (allpins);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_APPLY);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 4);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 5);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -3);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .0001, 4.99e-4, 15.99, 4, -2, VI_FORCE_REMOVE);
    force = VI.GetForceI(allpins);
    CHECK(force == .0001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 4);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -2);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_DISCONNECTED);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_LOCAL);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_CONNECT);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 4);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 5);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -3);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .0001, 4.99e-4, 15.99, 4, -2, VI_FORCE_ENABLE);
    force = VI.GetForceI(allpins);
    CHECK(force == .0001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 4);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -2);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_ON);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .001, 4.99e-3, 3.99, 5,  -3, VI_FORCE_DISABLE);
    force = VI.GetForceI(allpins);
    CHECK(force == .001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-3);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 4);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 5);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -3);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);

    VI.Force (allpins, VI_FORCE_I, .0001, 4.99e-4, 15.99, 4, -2, UTL_VOID);
    force = VI.GetForceI(allpins);
    CHECK(force == .0001);
    range = VI.GetForceIRange(allpins);
    CHECK(range == 5e-4);
    range = VI.GetMeasureVRange(allpins);
    CHECK(range == 16);
    clamp_max = VI.GetClampVmax(allpins);
    CHECK(clamp_max == 4);
    clamp_min = VI.GetClampVmin(allpins);
    CHECK(clamp_min == -2);
    force_type = VI.GetForceType(allpins);
    CHECK(force_type == VI_FORCE_I);
    gate_state = VI.GetGateState (allpins); 
    CHECK(gate_state == VI_GATE_OFF_LOZ);
    connect_path = VI.GetConnectPath (allpins); 
    CHECK(connect_path == VI_TO_DUT);
    connect_mode = VI.GetConnectMode (allpins); 
    CHECK(connect_mode == VI_MODE_REMOTE);
#endif
}

TEST(Measure)
{
    printf ("\nTesting measure APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");
	// Invalid measure value:
    VI.SetInvalidMeasureValue(allpins, DBL_MAX);
    FloatM1D invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == DBL_MAX);
    VI.SetInvalidMeasureValue(allpins, -DBL_MAX);
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == -DBL_MAX);

	// V Range:
    //    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.SetMeasureVRange (allpins, VS1K_MAX_VOLTAGE);
    FloatM1D meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VS1K_MAX_VOLTAGE);    
    VI.SetMeasureVRange (vs1kpins, VS1K_MIN_VOLTAGE);
    FloatM1D meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == 100);
    VI.SetMeasureVRange (vs1kbpins, VS1K_MIN_VOLTAGE);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == 100);

    VI.SetMeasureVRange (allpins, 999.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 1000);
        
    VI.SetMeasureVRange (allpins, 499.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 500);

    VI.SetMeasureVRange (allpins, 199.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 200);
        
    VI.SetMeasureVRange (allpins, 99.99);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 100);
        
	// I Range:
    VI.ForceV (allpins, 0 V);
    //    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.SetMeasureIRange (allpins, 20.0e-6);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 20.0e-6);    
    VI.SetMeasureIRange (allpins, 100.0e-6);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 200.0e-6);    

    VI.SetMeasureIRange (allpins, 19.99e-3);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 20e-3);    

    VI.SetMeasureIRange (allpins, 1.99e-3);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 2e-3);    

    VI.SetMeasureIRange (allpins, 199.99e-6);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 200e-6);    

    VI.SetMeasureIRange (allpins, 20e-6);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 20e-6);    

#if 0
    // I range should not change in FI mode:
    VI.ForceI (allpins, 1 mA);
    VI.SetMeasureIRange (allpins, 5 uA);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5 mA);    


	// V Range with Start:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VS1K_MAX_VOLTAGE);    
    VI.StartMeasure (vs1kpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == -VS1K_MIN_VOLTAGE);    
    VI.StartMeasure (vs1kbpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == -VS1K_MIN_VOLTAGE);    

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 15.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 16);
    VI.StartMeasure (vs1kpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -15.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == 16);
        
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 8);
    VI.StartMeasure (vs1kpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -7.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == 8);

    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
        
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, -1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);


    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VS1K_MAX_VOLTAGE);    
    VI.StartMeasureDiff (vs1kpins, vs1kpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == -VS1K_MIN_VOLTAGE);    
    VI.StartMeasureDiff (vs1kbpins, vs1kbpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == -VS1K_MIN_VOLTAGE);    

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 15.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 16);
    VI.StartMeasureDiff (vs1kpins, vs1kpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -15.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == 16);
        
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 7.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 8);
    VI.StartMeasureDiff (vs1kpins, vs1kpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -7.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kpins);
    CHECK(meas_range1 == 8);

    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -3.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 4);
        
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, -1.99, 1, 10 usec);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == 2);
                
	// Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.StartMeasure (vs1kbpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == VS1K_MAX_VOLTAGE);    

    VI.StartMeasure (vs1kbpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 43.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == 44);

    VI.StartMeasureDiff (vs1kbpins, vs1kbpins, VI_MEASURE_VDIFF, 
    	VI_MEASURE_AVERAGE, VS1K_MAX_VOLTAGE, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == VS1K_MAX_VOLTAGE);    

    VI.StartMeasureDiff (vs1kbpins, vs1kbpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	43.99, 1, 10 usec);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == 44);

	// I Range with Start:
    VI.ForceV (allpins, 0 V);
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VS1K_MAX_CURRENT);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_CURRENT, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == -VS1K_MIN_CURRENT);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-6, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-6);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-6, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-6);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-5, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-5);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-5, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-5);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-4, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-4);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-4, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-4);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 4.99e-3, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-3);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -4.99e-3, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5e-3);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, .099, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -.099, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    

	// Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.StartMeasure (vs1kbpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, 10 usec);
    meas_range1 = VI.GetMeasureIRange(vs1kbpins);
    CHECK(meas_range1 == VS1K_MAX_CURRENT);    
    VI.StartMeasure (vs1kbpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MIN_CURRENT, 1, 10 usec);
    meas_range1 = VI.GetMeasureIRange(vs1kbpins);
    CHECK(meas_range1 == -VS1K_MIN_CURRENT);    

    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, .049, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, -.049, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == .1);    
    
    // I range should not change in FI mode:
    VI.ForceI (allpins, 1 mA);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 uA, 1, 10 usec);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == 5 mA);    

	// Multisite range test----------------------------------------------------
    FloatM1D meas_range_set, meas_range_exp;
    CHECKER_FILL_M1D (meas_range_set, allpins.GetNumPins(), 1, 5);
    CHECKER_FILL_M1D (meas_range_exp, allpins.GetNumPins(), 2, 8);

    VI.ForceV (allpins, 0 V);
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.SetMeasureVRange (allpins, meas_range_set);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == meas_range_exp);    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureVRange (allpins, VS1K_MAX_VOLTAGE);
    VI.StartMeasure (allpins, VI_MEASURE_V, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(allpins.GetNumPins(), 1), 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == meas_range_exp);    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureVRange (allpins, VS1K_MAX_VOLTAGE);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(allpins.GetNumPins(), 1), 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == meas_range_exp);    

    CHECKER_FILL_M1D (meas_range_set, allpins.GetNumPins(), 1e-3, 2e-4);
    CHECKER_FILL_M1D (meas_range_exp, allpins.GetNumPins(), 5e-3, 5e-4);
    VI.SetMeasureIRange (allpins, meas_range_set);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == meas_range_exp);    

	// Change the cache to go around the redundancy check:
    VI.SetMeasureIRange (allpins, VS1K_MAX_CURRENT);
    VI.StartMeasure (allpins, VI_MEASURE_I,
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	meas_range_set, FloatM1D(allpins.GetNumPins(), 1), 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == meas_range_exp);    

	// Samples ---------------------------------------------------------------
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
	VI.SetMeasureSamples (allpins, 1);
    UnsignedM1D samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
	VI.SetMeasureSamples (allpins, VS1K_MAX_SAMPLES);    
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VS1K_MAX_SAMPLES);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VS1K_MAX_SAMPLES);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VS1K_MAX_SAMPLES);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, 10 usec);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == VS1K_MAX_SAMPLES);    

	// Samples multisite:
    UnsignedM1D samples_set;
    CHECKER_FILL_M1D (samples_set, allpins.GetNumPins(), 2, 5);
	VI.SetMeasureSamples (allpins, samples_set);
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == samples_set);    

	VI.SetMeasureSamples (allpins, 1);
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1), samples_set, 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == samples_set);    

	VI.SetMeasureSamples (allpins, 1);
    VI.StartMeasure (allpins, VI_MEASURE_I, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1 mA), samples_set, 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == samples_set);    

	VI.SetMeasureSamples (allpins, 1);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1), samples_set, 
        FloatM1D(allpins.GetNumPins(), 10 usec));
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == samples_set);    

	// Delay ---------------------------------------------------------------
    //VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    //	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    //    FloatM1D delay = VI.GetMeasureDelay (allpins);
    //    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    //	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MAXIMUM);    
    //    delay = VI.GetMeasureDelay (allpins);
    //    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    //    delay = VI.GetMeasureDelay (allpins);
    //    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, 1, SAMPLE_PERIOD_MINIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    VI.ClearMeasurements (allpins);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 
    	VS1K_MAX_CURRENT, VS1K_MAX_SAMPLES, SAMPLE_PERIOD_MAXIMUM);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MAXIMUM, delay, 1e-9);    

	// Delay multisite:
    FloatM1D delay_set;
    CHECKER_FILL_M1D (delay_set, allpins.GetNumPins(), 1 msec, 2 msec);
	VI.SetMeasureDelay (allpins, delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

    VI.ClearMeasurements (allpins);
	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    VI.StartMeasure (allpins, VI_MEASURE_V, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1),
        FloatM1D(allpins.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1 mA), 
        FloatM1D(allpins.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	VI.SetMeasureDelay (allpins, SAMPLE_PERIOD_MINIMUM);
    VI.StartMeasureDiff (allpins, allpins, VI_MEASURE_VDIFF, 
    	VIMeasureModeM1D(allpins.GetNumPins(), VI_MEASURE_AVERAGE), 
    	FloatM1D(allpins.GetNumPins(), 1),
        FloatM1D(allpins.GetNumPins(), 1), delay_set);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(delay_set, delay, 1e-9);    

	// Filter - should not change
   	VI.SetMeasureFilter (allpins, VI_FILTER_LOW_PASS, 10 kHz);
    VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

    FloatM1D filter_freq = VI.GetMeasureFilterFrequency(allpins);
    CHECK(filter_freq == 100e3);
   
   	VI.SetMeasureFilter (allpins, VI_FILTER_BYPASS, 10 kHz);
    filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);

	// Measure method:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
	MeasureMethodS meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL);

    VI.SetMeasureMethod (MEASURE_SERIAL);
	meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_SERIAL);
    
  	// Initialize measure:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
   	VI.SetMeasureFilter (allpins, VI_FILTER_LOW_PASS, 10 kHz);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1, 20, 10 usec);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 10 mA, 20, 10 usec);
	VI.SetMeasureMethod(MEASURE_SERIAL);
    VI.InitializeMeasure (allpins);
    delay = VI.GetMeasureDelay (allpins);
    CHECK_CLOSE(SAMPLE_PERIOD_MINIMUM, delay, 1e-9);    
    samples = VI.GetMeasureSamples (allpins);
    CHECK(samples == 1);    
    invalid_measure = VI.GetInvalidMeasureValue(allpins);
    CHECK(invalid_measure == UTL_FAIL_VALUE);
    filter_type = VI.GetMeasureFilterType(allpins);
    CHECK(filter_type == VI_FILTER_BYPASS);
    meas_range = VI.GetMeasureVRange(allpins);
    CHECK(meas_range == VS1K_MAX_VOLTAGE);
    meas_range = VI.GetMeasureIRange(allpins);
    CHECK(meas_range == VS1K_MAX_CURRENT);
	meas_method = VI.GetMeasureMethod();
    CHECK(meas_method == MEASURE_PARALLEL); 
    // Extended mode
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.InitializeMeasure (allpins);
    meas_range1 = VI.GetMeasureVRange(vs1kbpins);
    CHECK(meas_range1 == VS1K_MAX_VOLTAGE);
    meas_range1 = VI.GetMeasureIRange(vs1kbpins);
    CHECK(meas_range1 == VS1K_MAX_CURRENT);
  
  	// Immediate measures: -----------------------------------------------------  
	// Start from the opposite mode:
    FloatM2D dummy;
    VI.SetMeasureSamples (allpins, 100);
    VI.MeasureISamples (allpins, dummy, 1 mA);
    VI.SetInvalidMeasureValue (allpins, 9999);    
    
    // V average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resvM1D;  
    VI.MeasureVAverage (allpins, resvM1D, 1 V); 		// Unsized, sim val
    VIMeasureTypeM1D meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    VIMeasureModeM1D meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resvM1D == 1);
    CHECK(resvM1D.GetSize() == allpins.GetNumPins());    

    FloatM1D sim_setM1D;
    CHECKER_FILL_M1D (sim_setM1D, allpins.GetNumPins(), 2, 3);
    VI.MeasureVAverage (allpins, resvM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resvM1D == sim_setM1D);

	resvM1D = 0;
    VI.MeasureVAverage (allpins, resvM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvM1D == 9999);

    FloatM resvpM;  
    VI.MeasureVAverage (vs1kpins[0], resvpM, 1 V);		// Single pin
    CHECK(resvpM == 1);

    // V average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVAverage (allpins, resvM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resvM1D == 9999);

    // V samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resvM2D;  
    VI.MeasureVSamples (allpins, resvM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resvM2D == 1);
    CHECK(resvM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resvM2D.GetSize(1) == 100);    

    FloatM2D sim_setM2D (allpins.GetNumPins(), 100);
    sim_setM2D.SetValue(0, FloatM1D(100, 1 V));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 V));
    VI.MeasureVSamples (allpins, resvM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resvM2D == sim_setM2D);

	resvM2D = 0;
    VI.MeasureVSamples (allpins, resvM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvM2D == 9999);

    FloatM1D resvpM1D;  
    VI.MeasureVSamples (vs1kpins[0], resvpM1D, 1 V);		// Single pin
    CHECK(resvpM1D == 1);

    // V samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVSamples (allpins, resvM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resvM2D == 9999);

    // Vdiff average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resvdM1D;  
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, 1 V); 	// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resvdM1D == 1);
    CHECK(resvdM1D.GetSize() == allpins.GetNumPins());    
	PinML refs = VI.GetMeasureRefPins();
    CHECK(refpins == refs);
    
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resvdM1D == sim_setM1D);

	resvdM1D = 0;
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvdM1D == 9999);

    VI.MeasureVdiffAverage (vs1kpins[0], refpins[0], resvpM, 1 V);		// Single pin
    CHECK(resvpM == 1);
	refs = VI.GetMeasureRefPins();
    CHECK(PinML(refpins[0]) == refs);

    // Vdiff average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvdM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVdiffAverage (allpins, refpins, resvdM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resvdM1D == 9999);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resvdM2D;  
    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resvdM2D == 1);
    CHECK(resvdM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resvdM2D.GetSize(1) == 100);    
	refs = VI.GetMeasureRefPins();
    CHECK(refpins == refs);

    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resvdM2D == sim_setM2D);

	resvdM2D = 0;
    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resvdM2D == 9999);

    FloatM1D resvpdM1D;  
    VI.MeasureVdiffSamples (vs1kpins[0], refpins[0], resvpdM1D, 1 V);		// Single pin
    CHECK(resvpdM1D == 1);
	refs = VI.GetMeasureRefPins();
    CHECK(PinML(refpins[0]) == refs);

    // Vdiff  samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resvdM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureVdiffSamples (allpins, refpins, resvdM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resvdM2D == 9999);

    // I average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resiM1D;  
    VI.MeasureIAverage (allpins, resiM1D, 1 mA); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resiM1D == 1 mA);
    CHECK(resiM1D.GetSize() == allpins.GetNumPins());    

    CHECKER_FILL_M1D (sim_setM1D, allpins.GetNumPins(), 2 mA, 3 mA);
    VI.MeasureIAverage (allpins, resiM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resiM1D == sim_setM1D);

	resiM1D = 0;
    VI.MeasureIAverage (allpins, resiM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resiM1D == 9999);

    FloatM resipM;  
    VI.MeasureIAverage (vs1kpins[0], resipM, 1 mA);		// Single pin
    CHECK(resipM == 1 mA);

    // I average, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resiM1D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureIAverage (allpins, resiM1D, FloatM1D(UTL_VOID)); // VOID M sim val
    CHECK(resiM1D == 9999);

    // V samples, parallel:
    VI.MeasureVAverage (allpins, resvM1D, 1 V);
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM2D resiM2D;  
    VI.MeasureISamples (allpins, resiM2D, 1 mA); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resiM2D == 1 mA);
    CHECK(resiM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resiM2D.GetSize(1) == 100);    

    sim_setM2D.SetValue(0, FloatM1D(100, 1 mA));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 mA));
    VI.MeasureISamples (allpins, resiM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resiM2D == sim_setM2D);

	resiM2D = 0;
    VI.MeasureISamples (allpins, resiM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resiM2D == 9999);

    FloatM1D resipM1D;  
    VI.MeasureISamples (vs1kpins[0], resipM1D, 1 mA);		// Single pin
    CHECK(resipM1D == 1 mA);

    // V samples, serial:
    VI.SetMeasureMethod (MEASURE_SERIAL);
	resiM2D = 0;
	// FIXME - use M type after 129599 gets fixed:
    VI.MeasureISamples (allpins, resiM2D, FloatM2D(UTL_VOID)); // VOID M sim val
    CHECK(resiM2D == 9999);

	// Immediate measurements with StartMeasure.
    // The parallel/serial doesn't need to be varied here since it's the
    // same code being executed as in the above cases. Also the sim values,
    // pin interface need to be checked once since it's the same Read for all
    // types of measures.
    // V average, parallel:
    VI.SetMeasureMethod (MEASURE_PARALLEL);
    FloatM1D resrM1D;  
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);
    CHECK(resrM1D == 1);
    CHECK(resrM1D.GetSize() == allpins.GetNumPins());    

    CHECKER_FILL_M1D (sim_setM1D, allpins.GetNumPins(), 2, 3);
    VI.MeasureVAverage (allpins, resrM1D, sim_setM1D); 	// Sized, MS sim val
    CHECK(resrM1D == sim_setM1D);

	resrM1D = 0;
	VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);

    FloatM resrpM;  
    VI.StartMeasure (vs1kpins[0], VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (vs1kpins[0], resrpM, 1 V); 	// Single pin
    CHECK(resrpM == 1);

    // V samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    FloatM2D resrM2D;  
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, 1 V); 		// Unsized, sim val
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    CHECK(resrM2D == 1);
    CHECK(resrM2D.GetSize(2) == allpins.GetNumPins());    
    CHECK(resrM2D.GetSize(1) == 100);    

    sim_setM2D.SetValue(0, FloatM1D(100, 1 V));
    sim_setM2D.SetValue(1, FloatM1D(100, 2 V));
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, sim_setM2D); 	// Sized, MS sim val
    CHECK(resrM2D == sim_setM2D);

	resrM2D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);

    FloatM1D resrpM1D;  
    VI.StartMeasure (vs1kpins[0], VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (vs1kpins[0], resrpM1D, 1 V);		// Single pin
    CHECK(resrpM1D == 1);

	// Vdiff average, parallel
	resrM1D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
	resrM2D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// I average, parallel
	resrM1D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // I samples, parallel:
    VI.MeasureVAverage (allpins, resvM1D, 1 V);
	resrM2D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// Immediate measurements with StartMeasure composite.
    // The parallel/serial doesn't need to be varied here since it's the
    // same code being executed as in the above cases. Also the sim values,
    // pin interface have been checked once above.
    // V average, parallel:
	resrM1D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 16 V, 100, 10 usec);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // V samples, parallel:
	resrM2D = 0;
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
    VI.StartMeasure (allpins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 16 V, 100, 10 usec);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_V);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// Vdiff average, parallel
	resrM1D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 16 V, 100, 10 usec);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    // Vdiff samples, parallel:
    VI.MeasureIAverage (allpins, resvM1D, 1 mA);
	resrM2D = 0;
    VI.StartMeasureDiff (allpins, refpins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 16 V, 100, 10 usec);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_VDIFF);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);

	// I average, parallel
	resrM1D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 100, 10 usec);
    VI.ReadMeasureAverage (allpins, resrM1D, FloatM1D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM1D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_AVERAGE);

    FloatM ganged;
    VI.ReadMeasureGanged (allpins, ganged, UTL_VOID); // VOID M sim val
    CHECK(ganged == 2*9999);

    VI.ReadMeasureGanged (allpins, ganged, 1 mA); // sim val
    CHECK(ganged == 1 mA);

    // I samples, parallel:
    VI.MeasureVAverage (allpins, resvM1D, 1 V);
	resrM2D = 0;
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5 mA, 100, 10 usec);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); // VOID M1D sim val
    CHECK(resrM2D == 9999);
    meas_type = VI.GetMeasureType (allpins);
    CHECK(meas_type == VI_MEASURE_I);
    meas_mode = VI.GetMeasureMode (allpins);
    CHECK(meas_mode == VI_MEASURE_SAMPLES);
    
    // Clear measurements, measure count, wait:
    VI.ClearMeasurements (allpins);
    VI.StartMeasure (allpins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5 mA, 100, 10 usec);
    BoolM1D tmout = VI.Wait (allpins);
    CHECK(tmout == false);
    VI.ReadMeasureSamples (allpins, resrM2D, FloatM2D(UTL_VOID)); 

	UnsignedM1D countM1D;
    VI.ReadMeasureCount (allpins, countM1D, 100); //M1D unsized
    CHECK(countM1D == 100);    

    VI.ReadMeasureCount (allpins, countM1D, UnsignedM1D(UTL_VOID)); //M1D sized, void sim val
    CHECK(countM1D == 0);    
    
	UnsignedM countM;
    VI.ReadMeasureCount (allpins[0], countM, 50); //pin based
    CHECK(countM == 50);    

#endif
}

TEST(Compensation)
{
#if 0
    printf ("\nTesting compensation APIs...\n");

    PinML allpins	("allvs1kpins");
    VI.Force (allpins, VI_FORCE_V, 0, VS1K_MAX_VOLTAGE, 
    	VS1K_MAX_CURRENT, VS1K_MIN_CURRENT);
 	VI.SetBandwidthV (allpins, VI_COMP_MIN_RISE_TIME, DBL_MAX);
    VICompensationTypeM1D comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_SETTLING_TIME);
    FloatM1D cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == DBL_MAX);

    VICompensationTypeM1D comp_type_set;
    CHECKER_FILL_M1D (comp_type_set, allpins.GetNumPins(), 
    	VI_COMP_MIN_OVERSHOOT, VI_COMP_MIN_SETTLING_TIME);

	VI.ForceI (allpins, 0);
 	VI.SetBandwidthV (allpins, comp_type_set, FloatM1D(allpins.GetNumPins(), DBL_MAX));
    comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == comp_type_set);
    cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == DBL_MAX);

 	VI.SetDefaultBandwidth (allpins);
    comp_type = VI.GetCompensationVType (allpins);
    CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
    cload = VI.GetCompensationVCload (allpins);
    CHECK(cload == 0);
#endif
}

TEST(Miscellaneous)
{
#if 0
    printf ("\nTesting miscellaneous APIs...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");

	// Timeout:
    VI.SetTimeout (2 sec);
    FloatS timeout = VI.GetTimeout();
    CHECK(timeout == 2);

	// Charge:
    BoolM1D charge_timeout = VI.WaitForCharge (allpins);
    CHECK(charge_timeout == false);
    FloatM1D credit = VI.ReadDutyCycleCredit (allpins);
    CHECK(credit == 1);

    // Accuracy:
    VI.SetAccuracy (allpins, VI_ACCURACY_HIGH);
    VIAccuracyM1D accuracy = VI.GetAccuracy (allpins);
    CHECK(accuracy == VI_ACCURACY_HIGH);
    VI.SetAccuracy (allpins, VI_ACCURACY_LOW);
    accuracy = VI.GetAccuracy (allpins);
    CHECK(accuracy == VI_ACCURACY_HIGH);

	// Alarms:
    IntM1D alarms = VI.ReadAlarms(allpins);
    CHECK(alarms == VI_ALARM_NONE);
#endif
}


TEST(Constraints)
{
#if 0    
    printf ("\nTesting constraints...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");

    FloatS1D 	cmin, cmax, cmin1, cmax1;
    UnsignedS1D ucmin, ucmax;
    
	// Force and ranges, non-extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kbpins, VI_CONSTR_VFORCE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kpins, VI_CONSTR_VFORCE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);

    VI.GetConstraints (vs1kbpins, VI_CONSTR_VMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kpins, VI_CONSTR_VMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);

    VI.GetConstraints (allpins, VI_CONSTR_IFORCE, cmax, cmin);
    CHECK(cmax == VS1K_MAX_CURRENT);
    CHECK(cmin == VS1K_MIN_CURRENT);

    VI.GetConstraints (allpins, VI_CONSTR_IMEASURE, cmax, cmin);
    CHECK(cmax == VS1K_MAX_CURRENT);
    CHECK(cmin == VS1K_MIN_CURRENT);

    // Extended mode:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kbpins, VI_CONSTR_VFORCE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);

    VI.GetConstraints (vs1kbpins, VI_CONSTR_VMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);

    VI.GetConstraints (vs1kbpins, VI_CONSTR_IFORCE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_CURRENT);
    CHECK(cmin1 == VS1K_MIN_CURRENT);

    VI.GetConstraints (vs1kbpins, VI_CONSTR_IMEASURE, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_CURRENT);
    CHECK(cmin1 == VS1K_MIN_CURRENT);

	// Clamps:
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kbpins, VI_CONSTR_VCLAMP_MAX, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kpins, VI_CONSTR_VCLAMP_MAX, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);

    VI.GetConstraints (vs1kbpins, VI_CONSTR_VCLAMP_MIN, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);
    VI.GetConstraints (vs1kpins, VI_CONSTR_VCLAMP_MIN, cmax1, cmin1);
    CHECK(cmax1 == VS1K_MAX_VOLTAGE);
    CHECK(cmin1 == VS1K_MIN_VOLTAGE);

    VI.GetConstraints (allpins, VI_CONSTR_ICLAMP_MAX, cmax, cmin);
    CHECK(cmax == VS1K_MAX_CURRENT);
    CHECK(cmin == 0);
    VI.GetConstraints (allpins, VI_CONSTR_ICLAMP_MIN, cmax, cmin);
    CHECK(cmin == VS1K_MIN_CURRENT);
    CHECK(cmax == 0);

	// Measure parameters:
    VI.GetConstraints (allpins, VI_CONSTR_MEASURE_SAMPLES, ucmax, ucmin);
    CHECK(ucmin == 1);
    CHECK(ucmax == VS1K_MAX_SAMPLES);
    
    //    VI.GetConstraints (allpins, VI_CONSTR_MEASURE_DELAY, cmax, cmin);
    //    CHECK(cmin == SAMPLE_PERIOD_MINIMUM);
    //    CHECK(cmax == SAMPLE_PERIOD_MAXIMUM);
    
    //    VI.GetConstraints (allpins, VI_CONSTR_CLOAD, cmax, cmin);
    //    CHECK(cmin == 0);
    //    CHECK(cmax == DBL_MAX);
#endif
}    

TEST(ABUSConnection)
{
#if 0    
    printf ("\nTesting ABUS connection...\n");

    PinML vs1kpin 	("pin1");
    PinML vs1kbpin	("pin1");
    PinML dvmpin	("dvmpin");
    Sites saved_sites = ActiveSites; 
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) 	
    {
    	RunTime.SetActiveSites (*siter);

		// Cal bus local:
	    SYS.Connect (vs1kpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     dvmpin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); 
        
    	VIConnectPathM1D connect_path = VI.GetConnectPath (vs1kpin); 
    	CHECK(connect_path == VI_TO_ABUS);

	    SYS.Disconnect (vs1kpin, dvmpin); 
    	connect_path = VI.GetConnectPath (vs1kpin); 
    	CHECK(connect_path == VI_DISCONNECTED);

		// ABUS local:
	    SYS.Connect (vs1kpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
    			     vs1kbpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); 
        
    	connect_path = VI.GetConnectPath (vs1kpin); 
    	CHECK(connect_path == VI_TO_ABUS);
    	connect_path = VI.GetConnectPath (vs1kbpin); 
    	CHECK(connect_path == VI_TO_ABUS);

	    SYS.Disconnect (vs1kpin, vs1kbpin); 
    	connect_path = VI.GetConnectPath (vs1kpin); 
    	CHECK(connect_path == VI_DISCONNECTED);
    	connect_path = VI.GetConnectPath (vs1kbpin); 
    	CHECK(connect_path == VI_DISCONNECTED);

    }
    RunTime.SetActiveSites (saved_sites);    
#endif
}

TEST(Delays)
{
#if 0    
    printf ("\nTesting settling delays...\n");

    PinML vs1kpins 	("pin1");
    PinML vs1kbpins	("pin1");
    PinML allpins	("allvs1kpins");
    UTL_DELAY_MANAGER* delay_man = UTL_DELAY_MANAGER::GetDelayManager();
    VI.Disconnect (allpins);

	// Connect:
    VI.Connect (vs1kpins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE(500 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (vs1kpins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE(500 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (vs1kpins);
	CHECK_CLOSE(200 usec, delay_man->GetLastQueuedDelay(), 1 usec);

    VI.Connect (vs1kbpins, VI_TO_DUT, VI_MODE_LOCAL);
	CHECK_CLOSE(2000 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Connect (vs1kbpins, VI_TO_DUT, VI_MODE_REMOTE);
	CHECK_CLOSE(2000 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    VI.Disconnect (vs1kbpins);
	CHECK_CLOSE(1000 usec, delay_man->GetLastQueuedDelay(), 1 usec);
    
    // Gate on:
	VI.SetBandwidthV (allpins, VI_COMP_MIN_SETTLING_TIME, 0);    
    VI.SetMeasureIRange(allpins, 50 uA);
    VI.ForceV (vs1kpins, 5 V);						  // won't post
    VI.Connect (vs1kpins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (vs1kpins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE(104 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (vs1kpins);						  // post disconnect delay
    VI.Gate (vs1kpins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE(104 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay

    VI.ForceV (vs1kbpins, 5 V);						  // won't post
    VI.Connect (vs1kbpins, VI_TO_DUT, VI_MODE_LOCAL);  // post a connect delay
    VI.Gate (vs1kbpins, VI_GATE_ON);					  // post ForceV delay
	CHECK_CLOSE(136 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    VI.Disconnect (vs1kbpins);						  // post disconnect delay
    VI.Gate (vs1kbpins, VI_GATE_OFF_LOZ);				  // post ForceV delay
	CHECK_CLOSE(136 usec, delay_man->GetLastQueuedDelay(), 1 usec); // check ForceV delay
    
    struct test_data
    {
    	double vforce, irange, texp;
        VICompensationTypeS comp;
    } vs1k_test_data[] =
    {
    	{9, 	5 uA, 	1664 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	50 uA, 	144 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	500 uA, 133 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	5 mA, 	218 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{9, 	50 mA, 	127 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-9, 	50 mA, 	127 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{16, 	5 uA, 	2895 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	50 uA, 	230 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	500 uA, 124 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	5 mA, 	126 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{16, 	50 mA, 	125 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-16, 	50 mA, 	125 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{9, 	5 uA, 	1778 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	50 uA, 	1345 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	500 uA, 1327 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	5 mA, 	1327 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{9, 	50 mA, 	1300 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-9, 	50 mA, 	1300 usec, 	VI_COMP_MIN_OVERSHOOT},

    	{16, 	5 uA, 	2812 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	50 uA, 	1284 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	500 uA, 1290 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	5 mA, 	1290 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{16, 	50 mA, 	1290 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-16, 	50 mA, 	1290 usec, 	VI_COMP_MIN_OVERSHOOT},

        {9999}
    };
    
	// VS1K ForceV
    VI.Gate(vs1kpins, VI_GATE_ON);					
	for (int i = 0; vs1k_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vs1kpins, vs1k_test_data[i].comp, 0);    
    	VI.ForceV (vs1kpins, 0 V);
    	VI.SetMeasureIRange (vs1kpins, vs1k_test_data[i].irange);
    	VI.ForceV (vs1kpins, vs1k_test_data[i].vforce);						  
		CHECK_CLOSE(vs1k_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// VS1K ForceV with clamps
	for (int i = 0; vs1k_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vs1kpins, vs1k_test_data[i].comp, 0);    
    	VI.Force (vs1kpins, VI_FORCE_V, 0 V, 16 V, 100 mA);
    	VI.SetMeasureIRange (vs1kpins, vs1k_test_data[i].irange);
    	VI.ForceV (vs1kpins, vs1k_test_data[i].vforce);						  
		CHECK_CLOSE(vs1k_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}

    test_data vs1kb_test_data[] =
    {
    	{20, 	5 uA,  1900 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	50 uA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	500 uA, 136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	5 mA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{20, 	50 mA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{-4, 	50 mA, 	136 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{44, 	5 uA,  4180 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	50 uA, 	171 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	500 uA, 171 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	5 mA, 	171 usec, 	VI_COMP_MIN_SETTLING_TIME},
    	{44, 	50 mA, 	171 usec, 	VI_COMP_MIN_SETTLING_TIME},

    	{17, 	5 uA,  1615 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	50 uA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	500 uA, 156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	5 mA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{17, 	50 mA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{-4, 	50 mA, 	156 usec, 	VI_COMP_MIN_OVERSHOOT},

    	{44, 	5 uA,  4180 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	50 uA, 	198 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	500 uA, 198 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	5 mA, 	198 usec, 	VI_COMP_MIN_OVERSHOOT},
    	{44, 	50 mA, 	198 usec, 	VI_COMP_MIN_OVERSHOOT},

        {9999}
	};
    
	// VS1K ForceV
    VI.SetRailsV(vs1kbpins, VS1K_MAX_VOLTAGE, VS1K_MIN_VOLTAGE);
    VI.Gate(vs1kbpins, VI_GATE_ON);					
	for (int i = 0; vs1kb_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vs1kbpins, vs1kb_test_data[i].comp, 0);    
    	VI.ForceV (vs1kbpins, 0 V);
    	VI.SetMeasureIRange (vs1kbpins, vs1kb_test_data[i].irange);
    	VI.ForceV (vs1kbpins, vs1kb_test_data[i].vforce);						  
		CHECK_CLOSE(vs1kb_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
    
	// VS1K ForceV with clamps
	for (int i = 0; vs1kb_test_data[i].vforce < 9999; i++)
    {
		VI.SetBandwidthV (vs1kbpins, vs1kb_test_data[i].comp, 0);    
    	VI.Force (vs1kbpins, VI_FORCE_V, 0 V, 44 V, 50 mA);
    	VI.SetMeasureIRange (vs1kbpins, vs1kb_test_data[i].irange);
    	VI.ForceV (vs1kbpins, vs1kb_test_data[i].vforce);						  
		CHECK_CLOSE(vs1kb_test_data[i].texp, delay_man->GetLastQueuedDelay(), 1 usec); 
	}
#endif
}

#endif
TEST(EndOfTests)
{
    PinML allpins	("allvs1kpins");

    //FROG I don't think parameters get reset at program start, so do it here
    VI.Initialize(allpins);
}

// A decision was made to not disconnect at EOT and leave the user to do so
// in the OnPowerDown flow.
// TEST(EOT)
// {
//     printf ("\nTesting EOT disconnect...\n");
//     PinML vs1kpins 	("pin1");
//     PinML vs1kbpins	("pin1");
//     PinML allpins	("allvs1kpins");
// 
// 	// Connect:
//     VI.ConnectDZ (allpins, VI_MODE_REMOTE);
//     VI.Connect (allpins, VI_TO_DUT, VI_MODE_REMOTE);
//     VI.Gate (allpins, VI_GATE_ON);
//     
//     // Issue EOT:
//     UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent (
//     	UTL_DRIVER_EVENT_END_OF_TEST);
//         
//     // Check for disconnect. DZ should not be touched.    
//     VIConnectModeM1D connect_mode = VI.GetConnectDZMode (allpins); 
//     CHECK(connect_mode == VI_MODE_REMOTE);
//     VIConnectPathM1D connect_path = VI.GetConnectPath (allpins); 
//     CHECK(connect_path == VI_DISCONNECTED);
//     connect_mode = VI.GetConnectMode (allpins); 
//     CHECK(connect_mode == VI_MODE_LOCAL);
//     VIGateStateM1D gate_state = VI.GetGateState (allpins); 
//     CHECK(gate_state == VI_GATE_OFF_LOZ);
// }
