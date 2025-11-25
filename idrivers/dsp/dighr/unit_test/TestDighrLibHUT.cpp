//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestDighrLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <iostream>
#include <iomanip>

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//PinML pinmh1;
//PinML pinhf1;


PinML awghrPinML;
PinML dighrPinML;

namespace {

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    bool isDumpDebug() {
        static bool debug = !!::getenv("DUMP_DEBUG");
        return debug;
    }

    void Breakpoint (const std::string BPName, const std::string UserStr)
    {
        if (RunTime.BreakpointActive(BPName.c_str())) { 
            RunTime.Breakpoint(BPName.c_str(), UserStr.c_str()); 
        }
    }

    void DumpCaptureM2D(const StringS &name, FloatM2D const &floatM2D) 
    {
        if (isDumpDebug()) {
            int nSamples(floatM2D.GetSize(1));
            int nPins   (floatM2D.GetSize(2));

            std::stringstream filename;
            filename << name << ".csv";

            std::ofstream ofs;
            ofs.precision(2);
            ofs.open(filename.str().c_str());
            if (ofs.is_open()) {
                // Header for csv
                ofs << "sample_num";
                for(int pin(0); pin<nPins; ++pin) {
                    for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                        ofs << std::noshowpos << ", P" << pin << "_S" << *sitr;
                    }
                }
                ofs << std::endl;

                // Dump comma separated data
                for ( int sample(0); sample < nSamples; ++sample ) {
                    ofs << std::noshowpos << std::setw(3) << std::setfill('0') << sample;
                    for ( int pin(0); pin < nPins; ++pin ) {
                        for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                            ofs << ", " << std::showpos << std::scientific << floatM2D[pin][sample][*sitr];
                        }
                    }
                    ofs << std::endl;
            
                }
            }
        }
    }
}

FloatM2D DigitizerStart(const PinML& InputPins, const StringS& WaveformName,
                        const UnsignedS& NumSamples, const FloatS& SampleRate,
                        const FloatS& Range,
                        bool useAnalogBus)
{

    DSP.Initialize(InputPins);

    // Define a waveform to contain the digitized input signal
    DSP.DefineWaveform             (WaveformName, InputPins);
    DSP.SetSampleRate              (WaveformName, SampleRate);
    DSP.SetPoints                  (WaveformName, NumSamples);
    DSP.SetFilter                  (WaveformName, DSP_FILTER_LOW_PASS, 500e3);
    DSP.SetRange                   (WaveformName, Range);

    DSP.Connect                (InputPins, DSP_TO_DUT, DSP_MODE_SE);

    if (useAnalogBus)
    {
        DSP.Disconnect(awghrPinML, DSP_TO_DUT);
        DSP.Disconnect(InputPins,   DSP_TO_DUT);
        SYS.Connect (awghrPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
                     InputPins,   SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);
    }


    // Select and prepare waveform
    DSP.Select(WaveformName, InputPins);
    DSP.Prepare();

    // A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
    //StiIDriver::WaitmSec(100);
    TIME.Wait(100e-6);

    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(((float)NumSamples/(float)SampleRate) * 2);
    DSP.Start(InputPins);
    DSP.Wait(InputPins);

    // Read the waveform
    FloatM2D simData(InputPins.GetNumPins(), NumSamples);
    FloatM2D waveData(InputPins.GetNumPins(), NumSamples);
    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);

    if (useAnalogBus)
    {
        SYS.Disconnect (awghrPinML, InputPins);
    }

    return waveData;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{

    // display test
    printf("##### Pins ########################################################\n");

    dighrPinML = "dighrP";
    CHECK(dighrPinML.Valid());

    awghrPinML = "awghrP";
    CHECK(awghrPinML.Valid());
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Connect and Initialze
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Connect_Initialize)
{
  // display test
  printf("##### Connect and Initialze #######################################\n");

  PinML pins( "dighrP" );

  DSP.Initialize( pins );

  DSP.Connect( pins, DSP_TO_DUT, DSP_MODE_SE );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_DUT ) );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_COAX1 ) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode( pins, DSP_TO_DUT ) );
  DSP.Disconnect( pins, DSP_TO_DUT );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_DUT ) );

  DSP.Connect( pins, DSP_TO_DUT, DSP_MODE_DIFF );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_DUT ) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode( pins, DSP_TO_DUT ) );

  DSP.Connect( pins, DSP_TO_COAX1, DSP_MODE_SE, CONNECT_REPLACE );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_COAX1 ) );
  //FIXME CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_DUT ) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode( pins, DSP_TO_COAX1 ) );

  DSP.Connect( pins, DSP_TO_COAX1, DSP_MODE_DIFF );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_COAX1 ) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode( pins, DSP_TO_COAX1 ) );
  DSP.Disconnect( pins, DSP_TO_COAX1 );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_COAX1 ) );

  DSP.SetResolution( pins, DSP_RESOLUTION_HR );
  CHECK_EQUAL( DSP_RESOLUTION_HR, DSP.GetResolution( pins ) );
  // DSP_RESOLUTION_HS ignored by HR instruments
  DSP.SetResolution( pins, DSP_RESOLUTION_HS );
  CHECK_EQUAL( DSP_RESOLUTION_HR, DSP.GetResolution( pins ) );

  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode( pins, DSP_TO_COAX1 ) );
  DSP.Initialize( pins );
  //FIXME CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode( pins, DSP_TO_COAX1 ) );
}


//-------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------
TEST(SineWaveform)
{
    printf("##### SineWaveforms ###############################################\n");

    DSP.Initialize( awghrPinML );

    // test data structure
    struct TEST
    {
        double            amplitude;
        double            toneFrequency;
        signed int              numPoints;
        double            range;
        double            offset;
        DSP_FILTER_TYPE   filterType;
        unsigned           bin;
        const char*       description;
    }

    //      amp   Freq   Pts    range    offset      filter            peak    description
    //
    test[] = {
        { 3.0,   200,   1000,  6.0,    0.0,     DSP_FILTER_LOW_PASS, 10,"Freq 200Hz, Range = 6V" },  // 200hz    3V
    };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        // awghr waveform

        DSP.DefineSineWaveform ("SourceWave", awghrPinML, test[i].amplitude, 0.0, test[i].toneFrequency, test[i].offset, test[i].numPoints);
        //DSP.SetRange           ("SourceWave", test[i].range);
        DSP.SetFilter          ("SourceWave", test[i].filterType, 500e3);
        DSP.LoadWaveform       ("SourceWave");

        // sample rate is calculated using toneFreq*numPoints in the waveform manager
        FloatM1D srcSampleRate = DSP.GetSampleRate("SourceWave", awghrPinML);

        //	DSP.SetOffsetMode       (awghrPinML, DSP_OFFSET_GROUND);

        DSP.Connect  (awghrPinML, DSP_TO_DUT, DSP_MODE_SE);
        //	DSP.SetGain  (awghrPinML, 1.0, DSP_DIGITAL_GAIN);
        //	DSP.SetGain  (awghrPinML, 1.0, DSP_ANALOG_GAIN);

        DSP.Select   ("SourceWave", awghrPinML);
        DSP.Prepare  ();
        DSP.Start    (awghrPinML);

        // wait for delay to start
	    TIME.Wait(100e-3);

        //	EV_BreakPoint("use scope to verify source");

        unsigned msrSamples = 1000;
        double   msrSampleRate = 20000;

        FloatM2D waveData =  DigitizerStart(dighrPinML, StringS("MeasureWave"),
                                            UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(test[i].range),       // waveform info
                                            true);                                                                    // use analog bus

        DSP.Stop(awghrPinML);
        DSP.Stop(dighrPinML);

        DSP.DeleteAllWaveforms();
        DSP.DeleteAllSequences();


        // check results
        printf("    %s\n", test[i].description);

        for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
        {
            for (int k = 0; k < dighrPinML.GetNumPins(); k++)
            {
                const FloatS1D& data1     = waveData[*site][k];
                FloatS1D        magfft    = MATH.MagFFT(data1);

                double     binWidth = msrSampleRate/msrSamples;
                unsigned   bin      = (unsigned)(floor((test[i].toneFrequency/binWidth)));

                // Find the total magnitude of the signal and then determine the average magnitude of the signal.
                double maxMagnitude = 0.0;
                int		maxMagIndex = 0;

                for (int idx=0; idx<magfft.GetSize(); idx++)
                {
                    double  mag = magfft[idx];
                    if (mag > maxMagnitude)
                    {
                        maxMagnitude = mag;
                        maxMagIndex = idx;
                    }
                }
                if (isSim())
                {
                    maxMagIndex = test[i].bin;
                    maxMagnitude = test[i].amplitude;
                }
                CHECK_EQUAL(test[i].bin,maxMagIndex);
                CHECK_CLOSE(test[i].amplitude, maxMagnitude,0.1);
            }
        }
        // delete waveform
        DSP.Stop(awghrPinML);
        DSP.Disconnect(awghrPinML, DSP_TO_DUT);
        DSP.Disconnect(dighrPinML, DSP_TO_DUT);
        DSP.DeleteAllWaveforms();
        DSP.DeleteAllSequences();

    }
}


TEST(VI_ABUS_DIGHR_CONNECT)
{
    // test connection from VI to DIGHR
    printf("##### VI_ABUS_DIGHR_CONNECT #######################################\n");
    // ovipins is OVI_1
    // if OVI_1 is OVI1,OVI2 both site work correctly

    PinML ovipins("OVI_1");
    PinML dighrPin ("dighrP");  // group of @DIGHR1P + @DIGHR2P
    StringS WaveformName("MeasureWave");
    SYS.DisconnectAll  () ;

    VI.ForceV     (ovipins, 0.0) ;
    VI.Gate       (ovipins, VI_GATE_ON) ;
    VI.ConnectDZ  (ovipins, VI_MODE_REMOTE) ; // Default

    DSP.Initialize(dighrPin);

    // Define a waveform to contain the digitized input signal
    unsigned NumSamples = 1000;
    unsigned SampleRate = 4000;

    DSP.DefineWaveform             (WaveformName, dighrPin);
    DSP.SetSampleRate              (WaveformName, SampleRate);
    DSP.SetPoints                  (WaveformName, NumSamples);
    DSP.SetFilter                  (WaveformName, DSP_FILTER_LOW_PASS, 500e3); //50.0e6);
    DSP.SetRange                   (WaveformName, 6.0);
    // Select and prepare waveform
    DSP.Select(WaveformName, dighrPin);
    DSP.Prepare();
    for (int i = -6 ; i < 7; i++)
    {
        //    SYS.Connect (ovipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dighrPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);
        SYS.Connect (dighrPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
        VI.ForceV(ovipins,i);

        TIME.Wait(50e-3);
        DSP.SetTimeout(400e-3);
        DSP.Start(dighrPin);
        DSP.Wait(dighrPin);

        // Read the waveform
        FloatM2D simData(dighrPin.GetNumPins(), NumSamples);
        FloatM2D waveData(dighrPin.GetNumPins(), NumSamples);
        DSP.ReadWaveform(WaveformName, dighrPin, waveData, simData);
        for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
        {
            for (int k = 0; k < dighrPin.GetNumPins(); k++)
            {
                FloatS1D data1 = waveData[*site][k];
                if (isSim())
                    data1[0] = data1[100] = i;
                CHECK_CLOSE(i,data1[0],  0.2);
                CHECK_CLOSE(i,data1[100],  0.2);

//                FloatS1D result = MATH.MagFFT(data1);
//                cout << "\n--------MATH.MagFFT ----  " <<  data1[0] <<"  " << data1[100]<< endl;
//                for (int i = 0; i < result.GetSize(); ++i)
//                {
//                    if (result[i] > 1.0e-4)
//                        cout << i << ": i bin  "  << result[i]  << endl;
//                }
            }
        }
    }

    SYS.DisconnectAll  () ;
    VI.Disconnect(ovipins);
    VI.Gate      (ovipins, VI_GATE_OFF_LOZ);
}



/*
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Waveforms)
{
  // display test
  printf("##### Waveforms ###################################################\n");

  // test data structure
  struct TEST
  {
    double            src_amplitude;

    DSP_CONNECT_PATH  path;
    DSP_CONNECT_MODE  mode;
    double            range;
    double            sample_rate;
    long              samples;
    double            offset;
    DSP_FILTER_TYPE   br_filter;
    short             bin;
    double            fundamental;
    double            dc;
    double            noise;
    const char*       description;
  }

// FIXME: need to remove DSP_TO_ABUS from DSP.Connect and DSP.Disconnect
  test[] = { { 0.2, DSP_TO_ABUS, DSP_MODE_SE,   0.375, 500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 0.2,   2e-3, 100e-6, "RANGE = 0.375V"        },
             { 0.6, DSP_TO_ABUS, DSP_MODE_SE,   0.75,  500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 0.6,   4e-3, 200e-6, "RANGE = 0.75V"         },
             { 1.2, DSP_TO_ABUS, DSP_MODE_SE,   1.5,   500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 1.2,   8e-3, 400e-6, "RANGE = 1.5V"          },
             { 2.5, DSP_TO_ABUS, DSP_MODE_SE,   3.0,   500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 2.5,  16e-3, 800e-6, "RANGE = 3V"            },
             { 5.5, DSP_TO_ABUS, DSP_MODE_SE,   6.0,   500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 5.5,  32e-3, 1.6e-3, "RANGE = 6V"            },
             { 5.5, DSP_TO_ABUS, DSP_MODE_SE,   6.0,   100e3,  10000, 0.0, DSP_FILTER_BYPASS,   500, 5.5,  32e-3, 1.6e-3, "SAMPLE RATE = 100kHz"  },
             { 5.0, DSP_TO_ABUS, DSP_MODE_SE,   6.0,   500e3, 100000, 0.0, DSP_FILTER_BYPASS,  1000, 5.0,  32e-3, 200e-6, "SAMPLES = 100,000"     },
             { 4.0, DSP_TO_ABUS, DSP_MODE_SE,   6.0,   500e3,  10000, 0.0, DSP_FILTER_NOISE,    100, 4.0,  32e-3, 1.6e-3, "FILTER = NOISE"        },
             { 4.0, DSP_TO_ABUS, DSP_MODE_SE,   6.0,   500e3,  10000, 0.0, DSP_FILTER_LOW_PASS, 100, 4.0,  32e-3, 1.6e-3, "FILTER = ANTI-ALIAS"   },
             { 5.5, DSP_TO_DUT,  DSP_MODE_SE,   6.0,   500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 0.0, 500e-3, 100e-6, "PATH = DUT"            },
             { 2.5, DSP_TO_ABUS, DSP_MODE_DIFF, 6.0,   500e3,  10000, 0.0, DSP_FILTER_BYPASS,   100, 5.0,  32e-3, 1.6e-3, "MODE = BALANCED"       },
             { 4.0, DSP_TO_ABUS, DSP_MODE_SE,   6.0,   500e3,  10000, 0.5, DSP_FILTER_BYPASS,   100, 4.0,  32e-3, 1.6e-3, "OFFSET = 0.5V"         },
           };

  short tests = sizeof(test) / sizeof(TEST);

  // sim data
  FloatM2D sim_data(pinmh1.GetNumPins(), 100, 1.23);

  // loop tests
  for (short i = 0 ; i < tests ; i++)
  {
    // awghr waveform
    DSP.DefineSineWaveform("Wave2", pinhf1, test[i].src_amplitude, 0.0, 200.0, 0.0, 100);

// FIXME: need to remove DSP_TO_ABUS from DSP.Connect
    DSP.Connect(pinhf1, DSP_TO_ABUS, DSP_MODE_DIFF);
    DSP.LoadWaveform("Wave2");
    DSP.SetSampleRate("Wave2", 500e3);
    DSP.Select("Wave2", pinhf1);
    DSP.Prepare();
    DSP.Start(pinhf1);
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(1.0);

    // dighr waveform
    DSP.DefineWaveform("Wave1", pinmh1);


// FIXME: need to remove DSP_TO_ABUS (int test[i].path) from DSP.Connect
    DSP.Connect(pinmh1, test[i].path, test[i].mode);
    DSP.SetPoints("Wave1", test[i].samples);
    DSP.SetSampleRate("Wave1", test[i].sample_rate);
    DSP.SetRange("Wave1", test[i].range);
    DSP.SetBandRejectFilter("Wave1", test[i].br_filter);
    DSP.SetTimeout(test[i].samples / test[i].sample_rate * 2.0);
    DSP.Select("Wave1", pinmh1);
    DSP.Prepare();
    DSP.Start(pinmh1);
    DSP.Wait(pinmh1);
    FloatM2D data;
    DSP.ReadWaveform("Wave1", pinmh1, data, sim_data);

    // check results
    printf("----- %s\n", test[i].description);
    FloatS1D fft = MATH.MagFFT(data[SITE_1][0]);
    CHECK_CLOSE(test[i].offset, fabs(fft[0]), test[i].dc);
    CHECK_CLOSE(test[i].fundamental, fft[test[i].bin], 0.01);
    CHECK_CLOSE(test[i].noise, MATH.Average(fft), 0.01);

    // delete waveform


// FIXME: need to remove DSP_TO_ABUS from DSP.Disconnect
    DSP.Disconnect(pinhf1, DSP_TO_ABUS);
    DSP.Stop(pinhf1);
// FIXME: need to remove DSP_TO_ABUS (in test[i].path) from DSP.Disconnect
    DSP.Disconnect(pinmh1, test[i].path);
    DSP.DeleteWaveform("Wave2");
    DSP.DeleteWaveform("Wave1");
  }
}
*/

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Triggers clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Tests the functionality of the DIG trigger and internal/external clock source
// Connect AWG to a pattern based trigger, connect DIG to pin based trigger
// -- Avoid connecting AWG and DIG to both pin-based or both pattern-based, need two different digital boards for that.
// Start both, send AWG trigger, wait, send DIG trigger 
// Should measure waveform when AWG is partway through a cycle

TEST(Triggers_clocks)
{
    // display test
    printf("##### Triggers clocks #############################################\n");

    UnitTestSetupObjects setupObjects("DefaultPatternSetup", "SyncTableAwgDig");
    CHECK(setupObjects.Valid());

    PinML AwgHrPins                 ( "awghrP+awghrN" );
    PinML DigHrPins                 ( "dighrP+dighrN" );
    PinML HrPins                    ( AwgHrPins + DigHrPins );
    PinML DigitalPins               ( "DigitalPins" );

    DigitalPatternStatusM Status;
    DIGITAL.SetTimeout              ( 0.2 );
    DIGITAL.SetVihVil               ( DigitalPins , 1.0 , 0.0 );
    DIGITAL.SetVohVol               ( DigitalPins , 0.5 , 0.5 );
    DIGITAL.SetIohIol               ( DigitalPins , -1e-3 , +1e-3 , 1.0 );
    DIGITAL.SetRlv                  ( DigitalPins , 1e3 );
    DIGITAL.SetVref                 ( DigitalPins , 2 );
    DIGITAL.SetDriveState           ( DigitalPins , DIGITAL_DRV_STATE_LOW );
    DIGITAL.SetDriveMode            ( DigitalPins , DIGITAL_DRV_MODE_PATTERN );
    DIGITAL.Connect                 ( DigitalPins , DIGITAL_DCL_TO_DUT );
    TIME.Wait                       ( 1e-3 );

    int sampleSize                  ( 1000 );
    FloatS dspSampleRate            ( 10000 ); // DSP SR: 10,000... Digital SR: 320,000
    FloatS1D myDataInitial          ( 100, -0.5 );
    FloatS1D myData                 ( 100, 0.0 );
    myData.Slice                    ( 0,  24 ) = 0.4;
    myData.Slice                    ( 25, 49 ) = 0.6;
    myData.Slice                    ( 50, 74 ) = 0.8;
    myData.Slice                    ( 75, 99 ) = 1.0;

    std::vector <DSPClockSourceS> clockSources = { DSP_CLOCK_INTERNAL/*, DSP_CLOCK_SYNCBUS*/ };
    // Using syncbus as a clock source for DIGHR is currently not functional. See SPR172712 
    std::vector <StringS> patBursts = { //"Clock0_Trig0",
                                        "Clock0_Trig1", 
                                        //"Clock1_Trig0",
                                        "Clock1_Trig1" };
    // Garbage data is measured when trigger is not sent. See SPR172746

    for (auto itr(clockSources.begin()), etr(clockSources.end()); itr != etr; ++itr) {
        DSPClockSourceS clockSource(*itr);
        std::cout << "\nSetting clock source to " << clockSource
                  << "\n-----------------------------------------------------------\n\n";

        // Loop through pattern bursts
        for (auto itr2(patBursts.begin()), etr2(patBursts.end()); itr2 != etr2; ++itr2) {
            StringS patBurst (*itr2);
            std::cout << "------------------------ \n"
                      << "Testing for " << patBurst
                      << "\n------------------------ \n";

            // ----------------------------------------------------------
            // Initialize the waveform to -0.5 before every pattern burst
            DSP.Initialize                  ( HrPins ); 
            DSP.SetGain                     ( AwgHrPins, 1.0 );
            DSP.SetCommonModeOffset         ( AwgHrPins, 0 );
            DSP.DeleteAllWaveforms          ();
            DSP.DefineWaveform              ( "InitWave", AwgHrPins );
            DSP.SetFilter                   ( "InitWave", DSP_FILTER_LOW_PASS, 10e3 ); 
            DSP.SetSampleRate               ( "InitWave", dspSampleRate ); 
            DSP.SetLoopCount                ( "InitWave", 0 );
            DSP.LoadWaveform                ( "InitWave", myDataInitial );
            DSP.Select                      ( "InitWave", AwgHrPins );  
            DSP.SetClockSource              ( AwgHrPins, DSP_CLOCK_INTERNAL );

            DSP.DefineWaveform              ( "InitCaptureWave", DigHrPins );
            DSP.SetFilter                   ( "InitCaptureWave", DSP_FILTER_LOW_PASS, 10e3 ); 
            DSP.SetRange                    ( "InitCaptureWave", 1.5 );
            DSP.SetSampleRate               ( "InitCaptureWave", dspSampleRate );
            DSP.SetPoints                   ( "InitCaptureWave", sampleSize );
            DSP.Select                      ( "InitCaptureWave", DigHrPins );  
            DSP.SetClockSource              ( DigHrPins, DSP_CLOCK_INTERNAL );
            DSP.SetTimeout                  ( 1.0 );

            DSP.Prepare                     ();
            SYS.Connect                     ( AwgHrPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, 
                                              DigHrPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE );
            DSP.Start                       ( HrPins );
            DSP.Wait                        ( HrPins );
            DSP.Stop                        ( HrPins );
            FloatM2D InitList               ( 2, 1000, -1.0 );
            FloatM2D InitSimList            ( 2, 1000, -1.0 );
            DSP.ReadWaveform                ( "InitCaptureWave", DigHrPins, InitList, InitSimList );
            SYS.Disconnect                  ( AwgHrPins, DigHrPins );
            // ----------------------------------------------------------

            // pin based DIG trigger:
            if (clockSource == DSP_CLOCK_INTERNAL) 
                DIGITAL.ConnectSyncRefTrigger   ( "SyncRef_TrigClk_Dig_Pin", "fx_trig_dig", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH );
            else { // clockSource == DSP_CLOCK_SYNCBUS
                DIGITAL.ConnectSyncRefTrigger   ( "SyncRef_TrigClk_Dig_Pin", "fx_trig_dig", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE );
                DIGITAL.ConnectSyncRefClock     ( "SyncRef_TrigClk_Dig_Pin", "fx_clk_dig", DIGITAL_CMP_VOH, EDGE_RISING );
            }
            // pattern based AWG trigger:
            DIGITAL.ConnectSyncRefs         ( patBurst );

            FloatM2D samplesList            ( 2, 1000, -1.0 );
            FloatM2D simList                ( 2, 1000, -1.0 );

            DSP.Initialize                  ( HrPins ); 
            DSP.SetGain                     ( AwgHrPins, 1.0 );
            DSP.SetCommonModeOffset         ( AwgHrPins, 0 );
            DSP.DeleteAllWaveforms          ();
            DSP.SetTimeout                  ( 1.0 );

            // Set up AWG waveform
            DSP.DefineWaveform              ( "SourceWave", AwgHrPins );
            DSP.SetFilter                   ( "SourceWave", DSP_FILTER_LOW_PASS, 10e3 ); 
            DSP.SetSampleRate               ( "SourceWave", dspSampleRate ); 
            if (clockSource == DSP_CLOCK_INTERNAL)
                DSP.SetLoopCount            ( "SourceWave", 5 );
            else // clockSource == DSP_CLOCK_SYNCBUS
                DSP.SetLoopCount            ( "SourceWave", 0 );
            DSP.LoadWaveform                ( "SourceWave", myData );
            DSP.Select                      ( "SourceWave", AwgHrPins );  
            DSP.SetClockSource              ( AwgHrPins, DSP_CLOCK_INTERNAL );

            // Set up DIG waveform
            DSP.DefineWaveform              ( "CaptureWave", DigHrPins );
            DSP.SetFilter                   ( "CaptureWave", DSP_FILTER_LOW_PASS, 10e3 ); 
            DSP.SetRange                    ( "CaptureWave", 1.5 );
            DSP.SetSampleRate               ( "CaptureWave", dspSampleRate );
            DSP.SetPoints                   ( "CaptureWave", sampleSize );
            DSP.Select                      ( "CaptureWave", DigHrPins );  
            DSP.SetClockSource              ( DigHrPins, clockSource );
            if (clockSource == DSP_CLOCK_SYNCBUS)
                DSP.SetClockSourceSyncRef   ( DigHrPins, "SyncRef_TrigClk_Dig_Pin" );

            DSP.ConnectTrigger              ( AwgHrPins, DSP_TRIGGER_START, "SyncRef_Trig_Awg", DSP_TRIGGER_RISING );
            DSP.ConnectTrigger              ( DigHrPins, DSP_TRIGGER_START, "SyncRef_TrigClk_Dig_Pin", DSP_TRIGGER_RISING );

            // Prepare and connect
            DSP.Prepare                     ();
            SYS.Connect                     ( AwgHrPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, 
                                              DigHrPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE );

            // DSP Start and Execute pattern
            DSP.Start                       ( HrPins );
            DIGITAL.ExecutePattern          ( patBurst );
            DIGITAL.ReadPatternStatus       ( Status, DIGITAL_PATTERN_IDLE );
            CHECK_EQUAL                     ( DIGITAL_PATTERN_IDLE, Status );
            Breakpoint                      ( "AfterBurst", (const char *) (patBurst) );
            LTXC::Cosmos::CpuTickTime startTime; 
            BoolM1D status = DSP.Wait       ( DigHrPins ); 
            double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
            DSP.Stop                        ( HrPins );
            DSP.ReadWaveform                ( "CaptureWave", DigHrPins, samplesList, simList );

            // Verify that waveform was measured when expected
            if (!isSim()) {
                if (isDumpDebug()) {
                    std::cout << "Initial List:          " << InitList    << std::endl
                              << "Samples List:          " << samplesList << std::endl
                              << "Elapsed time for Wait: " << elapsedTime << std::endl
                              << "DSP.Wait() returned:   " << status      << std::endl;
                }

                // DIG trigger is never sent, so should not measure any data
                if (patBurst == "Clock0_Trig0" || patBurst == "Clock1_Trig0" || (patBurst == "Clock0_Trig1" && clockSource == DSP_CLOCK_SYNCBUS)) {
                    for (int pitr = 0; pitr < samplesList.GetSize(2); ++pitr) {
                        for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
                            for (int ii = 25; ii < 1000; ii += 25)
                                CHECK_EQUAL (-1.0, samplesList[pitr][ii][*sitr]);
                        }
                    }
                }
                else { // DIG trigger is sent, so should measure waveform
                    for (int pitr = 0; pitr < samplesList.GetSize(2); ++pitr) {
                        for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
                            CHECK_CLOSE (0.6, samplesList[pitr][5][*sitr], 7e-2);
                            CHECK_CLOSE (0.8, samplesList[pitr][30][*sitr], 7e-2);
                            CHECK_CLOSE (1.0, samplesList[pitr][55][*sitr], 7e-2);
                            CHECK_CLOSE (0.4, samplesList[pitr][80][*sitr], 7e-2);
                            CHECK_CLOSE (0.6, samplesList[pitr][105][*sitr], 7e-2);
                            CHECK_CLOSE (0.8, samplesList[pitr][130][*sitr], 7e-2);
                            CHECK_CLOSE (1.0, samplesList[pitr][155][*sitr], 7e-2);
                            CHECK_CLOSE (0.4, samplesList[pitr][180][*sitr], 7e-2);
                            CHECK_CLOSE (0.6, samplesList[pitr][205][*sitr], 7e-2);
                            CHECK_CLOSE (0.8, samplesList[pitr][230][*sitr], 7e-2);
                            CHECK_CLOSE (1.0, samplesList[pitr][255][*sitr], 7e-2);
                            CHECK_CLOSE (0.4, samplesList[pitr][280][*sitr], 7e-2);
                            CHECK_CLOSE (0.6, samplesList[pitr][305][*sitr], 7e-2);
                            CHECK_CLOSE (0.8, samplesList[pitr][330][*sitr], 7e-2);

                            if (clockSource == DSP_CLOCK_INTERNAL) {
                                for (int j = 355; j < 1000; j += 25)
                                    CHECK_CLOSE (1.0, samplesList[pitr][j][*sitr], 7e-2);
                            }
                            else { // This is purely theoretical & untested since SYNCBUS clock is not yet functional for DIG
                                for (int j = 355; j < 1000; j += 25)
                                    CHECK_EQUAL (-1.0, samplesList[pitr][j][*sitr]);
                            }
                        }
                    }
                }

                // Dump waveform to csv file (setenv DUMP_DEBUG 1)
                std::stringstream fileName;
                std::string clockSrc = "internal";
                if (clockSource == DSP_CLOCK_SYNCBUS)
                    clockSrc = "syncbus";
                fileName << "dighr_" << patBurst << "_" << clockSrc;
                DumpCaptureM2D(fileName.str().c_str(), samplesList);
            }

            // Disconnect
            DSP.DisconnectTrigger                 ( HrPins, DSP_TRIGGER_START );
            SYS.Disconnect                        ( AwgHrPins, DigHrPins );
            if (clockSource == DSP_CLOCK_INTERNAL)
                DIGITAL.ClearSyncRefTriggerLatch  ( "SyncRef_TrigClk_Dig_Pin" );
            DIGITAL.DisconnectSyncRefs            ();
        }
    }
    DIGITAL.Disconnect                            ( DigitalPins , DIGITAL_DCL_TO_DUT );
}
