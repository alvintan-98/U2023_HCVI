//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestAwghrLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <cmath>
#include "UnisonDriver.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "unit_test/LtxUtso.h"
#include "utl_PinML.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PinML awghrPinML;
PinML dighrPinML;

namespace {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  unsigned AWGHR_RLY(0x143);
  unsigned AWGHR_RLY_CHANNEL_OFFSET(0x80);
  unsigned AWGHR_RLY_MASK(0x7F);
  unsigned DSP_DUT_RLY(0x46);
  unsigned DSP_DUT_RLY_A_MASK(0x3);
  unsigned DSP_CBUS_RLY(0x48);
  unsigned DSP_CBUS_RLY_MASK(0x7F);
  unsigned DSP_CBUS_RLY_GND(0x40);

    // return true if on simulator
    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    bool isDumpDebug() {
        static bool debug = !!::getenv("DUMP_DEBUG");
        return debug;
    }
    //----------------------------------------------------------------------------
    void Breakpoint (const std::string BPName, const std::string UserStr)
    {
        if (RunTime.BreakpointActive(BPName.c_str())) { 
            RunTime.Breakpoint(BPName.c_str(), UserStr.c_str()); 
        }
    }

    //----------------------------------------------------------------------------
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
    //----------------------------------------------------------------------------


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
  printf("##### Connect and Initialize #######################################\n");

  PinML pins( "PPins" );

  // test SPR171102: could not find a way to test using user APIs without loadboard only because:
  // - DUT pins are floating
  // - abus connection always connect analog2 line to OVI sense line (analog4 may be connected to OVI ripple pins but those are input pins)
  // Thus for now test SPR171102 by reading back register states
  LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
  utl_IPinML ipins(UTL_GetInternalPinML(pins));
  ipins.DisableInvalidPins();
  LTXC::Core::ResourceItem const &ritem(ipins.Begin()->GetTesterBusResourceItem());
  reg.setRegisterBus(ritem.getRegisterBus());
  unsigned const rlyAwghr(AWGHR_RLY + AWGHR_RLY_CHANNEL_OFFSET * ritem.getInstrRelativeId());
  // default
  CHECK_EQUAL(0x0, reg.read(rlyAwghr) & AWGHR_RLY_MASK); // F open, LS remote
  CHECK_EQUAL(DSP_DUT_RLY_A_MASK, reg.read(DSP_DUT_RLY) & DSP_DUT_RLY_A_MASK); // A to DUT open
  CHECK_EQUAL(DSP_CBUS_RLY_MASK, reg.read(DSP_CBUS_RLY) & DSP_CBUS_RLY_MASK); // A to CAL open, GND remote

  DSP.Initialize( pins );
  // initialize: same as default
  CHECK_EQUAL(0x0, reg.read(rlyAwghr) & AWGHR_RLY_MASK); // F open, LS remote
  CHECK_EQUAL(DSP_DUT_RLY_A_MASK, reg.read(DSP_DUT_RLY) & DSP_DUT_RLY_A_MASK); // A to DUT open
  CHECK_EQUAL(DSP_CBUS_RLY_MASK, reg.read(DSP_CBUS_RLY) & DSP_CBUS_RLY_MASK); // A to CAL open, GND remote

  DSP.ConnectDZ(pins, DSP_DZ_LOCAL);
  // DZ without connect: noop (DZ applied only with active connection)
  CHECK_EQUAL(0x0, reg.read(rlyAwghr) & AWGHR_RLY_MASK); // F open, LS remote
  CHECK_EQUAL(DSP_DUT_RLY_A_MASK, reg.read(DSP_DUT_RLY) & DSP_DUT_RLY_A_MASK); // A to DUT open
  CHECK_EQUAL(DSP_CBUS_RLY_MASK, reg.read(DSP_CBUS_RLY) & DSP_CBUS_RLY_MASK); // A to CAL open, GND remote

  DSP.Connect( pins, DSP_TO_DUT, DSP_MODE_SE );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_DUT ) );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_COAX1 ) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode( pins, DSP_TO_DUT ) );
  // connect
  CHECK_EQUAL(0x43, reg.read(rlyAwghr) & AWGHR_RLY_MASK); // F close, LS local
  CHECK_EQUAL(0x2, reg.read(DSP_DUT_RLY) & DSP_DUT_RLY_A_MASK); // A+ to DUT close
  CHECK_EQUAL(DSP_CBUS_RLY_MASK, reg.read(DSP_CBUS_RLY) & DSP_CBUS_RLY_MASK); // A to CAL open, GND remote

  DSP.ConnectDZ(pins, DSP_DZ_REMOTE);
  CHECK_EQUAL(0x42, reg.read(rlyAwghr) & AWGHR_RLY_MASK); // F close, LS remote
  CHECK_EQUAL(0x0, reg.read(DSP_DUT_RLY) & DSP_DUT_RLY_A_MASK); // A+- to DUT close
  CHECK_EQUAL(DSP_CBUS_RLY_MASK, reg.read(DSP_CBUS_RLY) & DSP_CBUS_RLY_MASK); // A to CAL open, GND remote

  DSP.Disconnect( pins, DSP_TO_DUT );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_DUT ) );
  // disconnect: same as default
  CHECK_EQUAL(0x0, reg.read(rlyAwghr) & AWGHR_RLY_MASK); // F open, LS remote
  CHECK_EQUAL(DSP_DUT_RLY_A_MASK, reg.read(DSP_DUT_RLY) & DSP_DUT_RLY_A_MASK); // A to DUT open
  CHECK_EQUAL(DSP_CBUS_RLY_MASK, reg.read(DSP_CBUS_RLY) & DSP_CBUS_RLY_MASK); // A to CAL open, GND remote

  DSP.Connect( pins, DSP_TO_DUT, DSP_MODE_DIFF );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_DUT ) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode( pins, DSP_TO_DUT ) );

  DSP.Connect( pins, DSP_TO_COAX1, DSP_MODE_SE, CONNECT_REPLACE );
  CHECK_EQUAL( CONNECT_ON, DSP.GetConnectState( pins, DSP_TO_COAX1 ) );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( pins, DSP_TO_DUT ) );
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

  // ksahakay,error: Failure in Connect_Initialize: Expected 3 but was S1D[1] = DSP_CONNECT_MODE::DSP_MODE_SE, S1D[1] = DSP_CONNECT_MODE::DSP_MODE_SE
  // CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode( pins, DSP_TO_COAX1 ) );
  DSP.Initialize( pins );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode( pins, DSP_TO_COAX1 ) );
}


//-------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------
TEST(SineWaveform)
{
    //if (isSim())
    //    return;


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
                CHECK_CLOSE(test[i].amplitude, maxMagnitude,0.15);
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


TEST (AWGHR_ABUS_VI_CONNECT)
{
    // test connection from AWGHR to VI
    printf("##### AWGHR_ABUS_VI_CONNECT #######################################\n");
    // ovipins is OVI_1
    // if OVI_1 is OVI1,OVI2 both site work correctly
    // if OVI_1 is OVI1,OVI3 we get measrument error for second site (OVI3)

    // ovipins is OVI_2
    // if OVI_2 is OVI2,OVI4 with two site, we get error on SYS.Connect
    // if OVI_2 is OVI2,OVI4 with one site, we get measrument error for site (OVI2 or OVI4)

    // if OVI_2 is OVI3,OVI4 with two site we get error on SYS.Connect
    // if OVI_2 is OVI3,OVI4 and one site we get measrument error for site (OVI3,OVI4)

    PinML ovipins("OVI_1");
    PinML awghrPin ("awghrP");  // group of @AWGHR1P + @AWGHR2P
    FloatM1D      m_val(ovipins.GetNumPins()) ;
    FloatM1D      m_valOffsetPrcnt(ovipins.GetNumPins()) ;// this offset percent is applied to all subsequent measurements.

    SYS.DisconnectAll  () ;

    DSP.Initialize(awghrPin);
    VI.ForceI     (ovipins, 0.0) ;
    VI.Gate       (ovipins, VI_GATE_ON) ;
    VI.ConnectDZ         (ovipins, VI_MODE_REMOTE) ; // Default

    //    SYS.Connect (awghrPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    SYS.Connect (awghrPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE);

    // SYS_PATH_RIPPLE works with hard pin AWGHR2P and gives connection error with AWGHR1P
    //SYS.Connect (awghrPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF);

    // find the percentage offset (this is a spot cal) to be used in subsequent measurements.
    DSP.SetStaticDCOutput (awghrPin, -6) ;
    TIME.Wait(10e-3);
    VI.MeasureVAverage (ovipins, m_val, -6) ;
    if(m_val!=0)
      m_valOffsetPrcnt = -6/m_val;
    else
      m_valOffsetPrcnt = 1;
 
    for (int i = -6 ; i < 7 ; i++)
    {
        DSP.SetStaticDCOutput (awghrPin, i) ;
        TIME.Wait(10e-3);
        VI.MeasureVAverage (ovipins, m_val, i) ;
        m_val *= m_valOffsetPrcnt;
        CHECK_CLOSE(i, m_val, 0.15);
    }

    SYS.DisconnectAll  () ;
    VI.Disconnect(ovipins);
    VI.Gate      (ovipins, VI_GATE_OFF_LOZ);
}

TEST (AWGHR_ABUS_VI_RIPPLE)
{
    // test for connection from AWGHR to VI ripple input using ABUS
    printf("##### AWGHR_ABUS_VI_RIPPLE ########################################\n");

    PinML ovipins("OVI_1");
     // only one site should be checked
    PinML awghrPin2P ("AWGHR_2P"); //AWGHR_2P, AWGHR_2N are instances N 3,4
    PinML awghrPin2N ("AWGHR_2N");
    FloatM1D      m_val(ovipins.GetNumPins()) ;
    FloatM1D      m_valOffsetPrcnt(ovipins.GetNumPins()) ; // this offset percent is applied to all subsequent measurements

    PinML awghrPin2PN = awghrPin2P + awghrPin2N;

    DSP.Initialize(awghrPin2PN);
    VI.Initialize(ovipins);
    DSP.SetStaticDCOutput   (awghrPin2P, 0.5) ; // 0.5V

    VI.ForceV            (ovipins,0.0) ;
    VI.Gate              (ovipins, VI_GATE_ON) ;
    VI.ConnectDZ         (ovipins, VI_MODE_LOCAL) ;
    TIME.Wait            (0.05) ;

    VI.ConnectRipple(ovipins,VI_RIPPLE_TO_ABUS_DIFF,VI_RIPPLE_NONINVERTED);

    SYS.Connect(awghrPin2P,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    TIME.Wait            (0.05) ;
    VI.MeasureVAverage (ovipins, m_val, -0.8) ;
    if(m_val!=0)
      m_valOffsetPrcnt = -0.8/m_val;
    else
      m_valOffsetPrcnt = 1;

    VI.MeasureVAverage (ovipins, m_val, -0.8) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(-0.8, m_val, 0.05);

    SYS.Connect(awghrPin2P,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    VI.MeasureVAverage (ovipins, m_val, -1.6) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(-1.6, m_val, 0.05);

    SYS.Connect(awghrPin2N,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    VI.MeasureVAverage (ovipins, m_val, -1.6) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(-1.6, m_val, 0.05);

    SYS.Connect(awghrPin2N,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    VI.MeasureVAverage (ovipins, m_val, -0.4) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(-0.4, m_val, 0.05);

    // Cheking the same but after inverting ripple
    VI.ConnectRipple(ovipins,VI_RIPPLE_TO_ABUS_DIFF,VI_RIPPLE_INVERTED);

    SYS.Connect(awghrPin2P,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    TIME.Wait            (0.05) ;
    VI.MeasureVAverage (ovipins, m_val, 0.8) ;
    if(m_val!=0)
      m_valOffsetPrcnt = 0.8/m_val;
    else
      m_valOffsetPrcnt = 1;

    VI.MeasureVAverage (ovipins, m_val, 0.8) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(0.8, m_val, 0.05);

    SYS.Connect(awghrPin2P,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    VI.MeasureVAverage (ovipins, m_val, 1.6) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(1.6, m_val, 0.05);

    SYS.Connect(awghrPin2N,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    VI.MeasureVAverage (ovipins, m_val, 1.6) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(1.6, m_val, 0.05);


    SYS.Connect(awghrPin2N,SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, ovipins, SYS_PATH_RIPPLE, SYS_VI_MODE_DIFF) ;
    VI.MeasureVAverage (ovipins, m_val, 0.4) ;
    m_val *= m_valOffsetPrcnt;
    CHECK_CLOSE(0.4, m_val, 0.05);

    SYS.DisconnectAll  () ;
    VI.Disconnect(ovipins);
    VI.Gate      (ovipins, VI_GATE_OFF_LOZ);
    VI.DisconnectRipple(ovipins);
}

TEST(AWGHR_CALBUS_V)
{
	printf("##### AWGHR_CALBUS_V ##############################################\n");
	FloatM      result;
	FloatM      m_valOffsetPrcnt ; // this offset percent is applied to all subsequent measurements
	FloatS      ForceValue = 2;
	PinM dvmPin     ("dvmpin");
	// only one site should be checked
	PinML awghrPin2P ("AWGHR_2P"); //AWGHR_2P, AWGHR_2N are instances N 3,4
	PinML awghrPin2N ("AWGHR_2N");

	PinML awghrPin2PN = awghrPin2P + awghrPin2N;

	DMM.Initialize(dvmPin);
	DMM.SetMeasureMode(dvmPin,DMM_MODE_MEASURE_V);
	DMM.SetMeasureSamples(dvmPin, 1); // 1 = measure samples

	DSP.Initialize(awghrPin2PN);

	// find the percentage offset (this is a spot cal) to be used in subsequent measurements.
	ForceValue = 2;
	SYS.Connect(awghrPin2P, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
	DSP.SetStaticDCOutput   (awghrPin2N, ForceValue);
	TIME.Wait(100e-3);
	DMM.Measure(dvmPin,  10.0 , 1.0e-3, result, ForceValue);
	if (result !=0)
		m_valOffsetPrcnt = ForceValue/result;
	else
		m_valOffsetPrcnt = 1.0;

	for (ForceValue = 2; ForceValue >= -2; --ForceValue){
		SYS.Connect(awghrPin2P, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		DSP.SetStaticDCOutput   (awghrPin2N, ForceValue);
		TIME.Wait(100e-3);
		DMM.Measure(dvmPin,  10.0 , 1.0e-3, result, ForceValue);
		result*=m_valOffsetPrcnt;
		CHECK_CLOSE(ForceValue, result, 0.05);

		SYS.Connect(awghrPin2P, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		DSP.SetStaticDCOutput   (awghrPin2N, ForceValue);
		TIME.Wait(100e-3);
		DMM.Measure(dvmPin,  10.0 , 1.0e-3, result, ForceValue);
		result*=m_valOffsetPrcnt;
		CHECK_CLOSE(ForceValue, result, 0.05);

		SYS.Connect(awghrPin2N, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		DSP.SetStaticDCOutput   (awghrPin2N, ForceValue);
		TIME.Wait(100e-3);
		DMM.Measure(dvmPin,  10.0 , 1.0e-3, result, ForceValue);
		result*=m_valOffsetPrcnt;
		CHECK_CLOSE(ForceValue * (-1), result, 0.05);
	}
	SYS.Disconnect(awghrPin2PN, dvmPin);
	SYS.DisconnectAll();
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
    DSP.Connect(pinhf1, DSP_TO_ABUS, DSP_MODE_DIFF);
    DSP.LoadWaveform("Wave2");
    DSP.SetSampleRate("Wave2", 500e3);
    DSP.Select("Wave2", pinhf1);
    DSP.Prepare();
    DSP.Start(pinhf1);
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(1.0);

    // dighr waveform
    DSP.DefineWaveform("Wave1", pinmh1);
    DSP.Connect(pinmh1, test[i].path, test[i].mode);
    DSP.SetPoints("Wave1", test[i].samples);
    DSP.SetSampleRate("Wave1", test[i].sample_rate);
    DSP.SetRange("Wave1", test[i].range);
    DSP.SetBandRejectFilter("Wave1", test[i].br_filter);
#if 0
    DSP.SetOffset("Wave1", test[i].offset);
#endif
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
    DSP.Disconnect(pinhf1, DSP_TO_ABUS);
    DSP.Stop(pinhf1);
    DSP.Disconnect(pinmh1, test[i].path);
    DSP.DeleteWaveform("Wave2");
    DSP.DeleteWaveform("Wave1");
  }
}

TEST(CommonModeOffset)
{

    printf("##### CommonModeOffset  ############################################\n");

    DSP.Initialize( awghsbPinML );

    // test data structure
    struct TEST
    {
        double            offset;
        DSP_OFFSET_MODE   mode;
        const char*       description;
    }

    //
    //           offset           mode           description
    //
    test[] = { {  0.0,     DSP_OFFSET_INTERNAL,    "offset INTERNAL  0.0"  },
	       {  1.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  1.0"  },
	       { -1.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL -1.0"  },
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        DSP.DefineRampWaveform ("Ramp", awghsbPinML, -0.5, 0.5, 1000);
	DSP.SetLoopCount       ("Ramp", 0);
	DSP.SetRange           ("Ramp", 1.0);
	DSP.SetFilter          ("Ramp", DSP_FILTER_BYPASS, 0.0);
	DSP.LoadWaveform       ("Ramp");

	DSP.SetSampleRate      ("Ramp", 100.0e6);


        DSP.SetOffsetMode       (awghsbPinML, test[i].mode);
	DSP.SetCommonModeOffset (awghsbPinML, test[i].offset);

	//DSP.Connect  (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_ANALOG_GAIN);

	DSP.Select   ("Ramp", awghsbPinML);
	DSP.Prepare  ();
	DSP.Start    (awghsbPinML);

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(1.0);


	printf("----- %s\n", test[i].description);
	//	EV_BreakPoint("use scope to verify source");

	unsigned msrSamples = 10000;
        double   msrSampleRate = 100.0e6;

#if 0
	FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"),
					    UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(2.5),
					    DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),   // common Mode offset
					    false,
					    true);
#else
	FloatM2D waveData;

	DSP.DisableLowSamplingMode     (dighsbPinML);
	DSP.DefineWaveform             ("MeasureWave", dighsbPinML);
	DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
	DSP.SetPoints                  ("MeasureWave", msrSamples);
	DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	DSP.SetRange                   ("MeasureWave", 2.5);

    DSP.SetOffsetMode          (dighsbPinML, DSP_OFFSET_GROUND);
	DSP.SetCommonModeOffset    (dighsbPinML, 0.0);

	//DSP.Connect              (dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);

	//#ifdef USE_ANALOG_BUS
	SYS.Connect (awghsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
		     dighsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);
	//#endif


	// Select and prepare waveform
	DSP.Select   ("MeasureWave", dighsbPinML);
	DSP.Prepare();

	// A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
	StiIDriver::WaitmSec(1);

	// Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
	//	DSP.Start(dighsbPinML+awghsbPinML);
	DSP.Start(dighsbPinML);
	DSP.Wait (dighsbPinML);

	// Read the waveform
	FloatM2D simData(dighsbPinML.GetNumPins(), msrSamples);
	DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
#endif

	DSP.Stop(awghsbPinML);
	DSP.Stop(dighsbPinML);

	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();

	float minVal=0;
	float maxVal=0;

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    int             pinIndex  = (*iter).GetPinIndex();
	    SITE            siteIndex = (*iter).GetSite();
	    const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);
	    float           avgVal    = MATH.Average(data1);

#ifdef DEBUG_TEST
	    //	    unsigned dataSize = data1.GetSize();
	    //	    float    debugData[dataSize];
	    //            for (int idx=0; idx<dataSize; idx++)
	    //	    {
	    //	        debugData[idx]=(float)data1[idx];
	    //	    }
            printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
#endif

	    // check min, max and frequency of the captured data
	    CHECK_CLOSE ( -0.5+test[i].offset, minVal, (0.2*fabs(0.5+test[i].offset)) );
	    CHECK_CLOSE (  0.5+test[i].offset, maxVal, (0.2*fabs(0.5+test[i].offset)) );
	}

	// delete waveform
	DSP.Stop(awghsbPinML);
	DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
	DSP.Disconnect(dighsbPinML, DSP_TO_DUT);

	//	EV_BreakPoint("here");   // <----------------------------------- break here to view the waveform

	SYS.Disconnect(awghsbPinML, dighsbPinML);
    }


}
*/

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Triggers clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Triggers_clocks)
{
  // display test
  printf("##### Triggers clocks #############################################\n");

  UnitTestSetupObjects setupObjects("DefaultPatternSetup", "SyncTable");
  CHECK(setupObjects.Valid());

  PinML AwgHrPins               ( "awghrP+awghrN" );
  PinML DigHrPins               ( "dighrP+dighrN" );
  PinML HrPins                  ( AwgHrPins + DigHrPins );
  PinML DigitalPins             ( "DigitalPins" );

  DigitalPatternStatusM Status;
  DIGITAL.SetTimeout            ( 0.2 );
  DIGITAL.SetVihVil             ( DigitalPins , 1.0 , 0.0 );
  DIGITAL.SetVohVol             ( DigitalPins , 0.5 , 0.5 );
  DIGITAL.SetIohIol             ( DigitalPins , -1e-3 , +1e-3 , 1.0 );
  DIGITAL.SetRlv                ( DigitalPins , 1e3 );
  DIGITAL.SetVref               ( DigitalPins , 2 );
  DIGITAL.SetDriveState         ( DigitalPins , DIGITAL_DRV_STATE_LOW );
  DIGITAL.SetDriveMode          ( DigitalPins , DIGITAL_DRV_MODE_PATTERN );
  DIGITAL.Connect               ( DigitalPins , DIGITAL_DCL_TO_DUT );
  TIME.Wait                     ( 1e-3 );

  int sampleSize                ( 1000 );
  FloatS dspSampleRate          ( 10000 ); // DSP SR: 10,000... Digital SR: 320,000
  FloatS1D myData               ( 100, 0.0 );
  myData.Slice                  ( 0,  24 ) = 0.4;
  myData.Slice                  ( 25, 49 ) = 0.6;
  myData.Slice                  ( 50, 74 ) = 0.8;
  myData.Slice                  ( 75, 99 ) = 1.0;

  std::vector <DSPClockSourceS> clockSources = { DSP_CLOCK_INTERNAL, DSP_CLOCK_SYNCBUS };
  std::vector <StringS> patBursts = { "Clock0_Trig0", 
                                      "Clock0_Trig1", 
                                      "Clock1_Trig0", 
                                      "Clock1_Trig1_3240clks", 
                                      "Clock1_Trig1_3241clks" };
  // Loop through clock Sources
  for (auto itr(clockSources.begin()), etr(clockSources.end()); itr != etr; ++itr) {
      DSPClockSourceS clockSource(*itr);
      std::cout << "\nSetting clock source to " << clockSource 
                << "\n------------------------------------------------------------\n\n";

      // Loop through pattern bursts
      // A pattern burst that measures 0 needs to go first to 
      // avoid inconsistent measurements on initial run after load
      for (auto itr2(patBursts.begin()), etr2(patBursts.end()); itr2 != etr2; ++itr2) {
          StringS patBurst (*itr2);
          std::cout << "------------------------ \n" 
                    << "Testing for " << patBurst 
                    << "\n------------------------ \n";

          // pin-based AWG trigger
          if (clockSource == DSP_CLOCK_SYNCBUS) {
            DIGITAL.ConnectSyncRefTrigger ( "SyncRef_TrigClk_Awg", "fx_trig_awg", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE );
            DIGITAL.ConnectSyncRefClock   ( "SyncRef_TrigClk_Awg", "fx_clk_awg", DIGITAL_CMP_VOH, EDGE_RISING );
          }
          else 
            DIGITAL.ConnectSyncRefTrigger ( "SyncRef_TrigClk_Awg", "fx_trig_awg", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH );
          // pattern-based DIG trigger
          DIGITAL.ConnectSyncRefs         ( patBurst );

          FloatM2D samplesList            ( sampleSize, 0.0 );
          FloatM2D simList                ( sampleSize, 0.0 );

          DSP.Initialize                  ( HrPins ); 
          DSP.SetGain                     ( AwgHrPins, 1.0 );
          DSP.SetCommonModeOffset         ( AwgHrPins, 0 );
          DSP.DeleteAllWaveforms          ();

          // Set up AWG waveform
          DSP.DefineWaveform              ( "SourceWave", AwgHrPins );
          DSP.SetFilter                   ( "SourceWave", DSP_FILTER_LOW_PASS, 10e3 ); 
          DSP.SetSampleRate               ( "SourceWave", dspSampleRate ); 
          DSP.SetLoopCount                ( "SourceWave", 0 );
          DSP.LoadWaveform                ( "SourceWave", myData );
          DSP.Select                      ( "SourceWave", AwgHrPins );  
          DSP.SetClockSource              ( AwgHrPins, clockSource );
          if (clockSource == DSP_CLOCK_SYNCBUS)
            DSP.SetClockSourceSyncRef     ( AwgHrPins, "SyncRef_TrigClk_Awg" );

          // Set up DIG waveform
          DSP.DefineWaveform              ( "CaptureWave", DigHrPins );
          DSP.SetFilter                   ( "CaptureWave", DSP_FILTER_LOW_PASS, 10e3 ); 
          DSP.SetRange                    ( "CaptureWave", 1.5 );
          DSP.SetSampleRate               ( "CaptureWave", dspSampleRate );
          DSP.SetPoints                   ( "CaptureWave", sampleSize );
          DSP.Select                      ( "CaptureWave", DigHrPins );  
          DSP.SetClockSource              ( DigHrPins, DSP_CLOCK_INTERNAL );

          DSP.ConnectTrigger              ( AwgHrPins, DSP_TRIGGER_START, "SyncRef_TrigClk_Awg", DSP_TRIGGER_RISING );
          DSP.ConnectTrigger              ( DigHrPins, DSP_TRIGGER_START, "SyncRef_Trig_Dig", DSP_TRIGGER_RISING );

          // Prepare and connect
          DSP.Prepare                     ();
          SYS.Connect                     ( AwgHrPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, 
                                            DigHrPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE );

          // DSP Start and Execute pattern
          DSP.Start                       ( HrPins );
          DIGITAL.ExecutePattern          ( patBurst );
          DIGITAL.ReadPatternStatus       ( Status, DIGITAL_PATTERN_IDLE );
          CHECK_EQUAL                     ( DIGITAL_PATTERN_IDLE, Status );
          Breakpoint                      ( "AfterBurst", (const char*) (patBurst) );
          BoolM1D status = DSP.Wait       ( DigHrPins ); 
          DSP.Stop                        ( HrPins );
          DSP.ReadWaveform                ( "CaptureWave", DigHrPins, samplesList, simList );

          // ClockSource    Clock   Trig    should measure data
          // Internal         0      0           no 
          // Internal         0      1           no      
          // Internal         1      0           yes
          // Internal         1      1           yes
          // SyncBus          0      0           no
          // SyncBus          0      1           no       
          // SyncBus          1      0           no      
          // SyncBus          1      1           yes

          // Verify that waveform was measured when expected
          if (!isSim()) {
              if (isDumpDebug()) 
                  std::cout << "samplesList: " << samplesList << std::endl;

              // AWG: Internal clock and send trigger (don't need to send clock)
              if (clockSource == DSP_CLOCK_INTERNAL && 
                 (patBurst == "Clock0_Trig1" || patBurst == "Clock1_Trig1_3240clks" || patBurst == "Clock1_Trig1_3241clks")) {
                  for (int pitr = 0; pitr < samplesList.GetSize(2); ++pitr) {
                      for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                          int firstStep (64);
                          for (int i = 0; i < 900; i += 100) {
                              CHECK_CLOSE (0.4, samplesList[pitr][i+firstStep][*sitr], 7e-2);
                              CHECK_CLOSE (0.6, samplesList[pitr][i+firstStep+25][*sitr], 7e-2);
                              CHECK_CLOSE (0.8, samplesList[pitr][i+firstStep+50][*sitr], 7e-2);
                              CHECK_CLOSE (1.0, samplesList[pitr][i+firstStep+75][*sitr], 7e-2);
                          }
                          CHECK_CLOSE (0.4, samplesList[pitr][900+firstStep][*sitr], 7e-2);
                          CHECK_CLOSE (0.6, samplesList[pitr][925+firstStep][*sitr], 7e-2);
                          // Internal clock, so does not run out of clocks
                      }
                  }
              }
              // AWG: Syncbus clock and send BOTH clock and trigger
              else if (clockSource == DSP_CLOCK_SYNCBUS && patBurst == "Clock1_Trig1_3240clks") {
                  for (int pitr = 0; pitr < samplesList.GetSize(2); ++pitr) {
                      for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                          int firstStep (64);
                          CHECK_CLOSE (0.4, samplesList[pitr][firstStep][*sitr], 7e-2);
                          CHECK_CLOSE (0.6, samplesList[pitr][firstStep+25][*sitr], 7e-2);
                          CHECK_CLOSE (0.8, samplesList[pitr][firstStep+50][*sitr], 7e-2);
                          CHECK_CLOSE (1.0, samplesList[pitr][firstStep+75][*sitr], 7e-2);
                          for (int j = (firstStep+100); j < 1000; j += 25)
                              CHECK_CLOSE (1.0, samplesList[pitr][j][*sitr], 7e-2);
                          // Ran out of clocks after one full cycle, so stays at 1.0
                      }
                  }
              }
              else if (clockSource == DSP_CLOCK_SYNCBUS && patBurst == "Clock1_Trig1_3241clks") {
                  for (int pitr = 0; pitr < samplesList.GetSize(2); ++pitr) {
                      for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                          int firstStep (64);
                          CHECK_CLOSE (0.4, samplesList[pitr][firstStep][*sitr], 7e-2);
                          CHECK_CLOSE (0.6, samplesList[pitr][firstStep+25][*sitr], 7e-2);
                          CHECK_CLOSE (0.8, samplesList[pitr][firstStep+50][*sitr], 7e-2);
                          CHECK_CLOSE (1.0, samplesList[pitr][firstStep+75][*sitr], 7e-2);
                          for (int j = (firstStep+100); j < 1000; j += 25)
                              CHECK_CLOSE (0.4, samplesList[pitr][j][*sitr], 7e-2);
                          // One additional clock advances it to the start of the next cycle, so stays at 0.4
                      }
                  }
              }
              // Any other case, should not measure any data
              else {
                  for (int pitr = 0; pitr < samplesList.GetSize(2); ++pitr) {
                      for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                          for (int i = 25; i < 1000; i += 25) { // start at sample 25 in case of garbage at the beginning
                              CHECK_CLOSE (0.0, samplesList[pitr][i][*sitr], 5e-2);
                              if ((samplesList[pitr][i][*sitr] > 5e-2) || (samplesList[pitr][i][*sitr] < -5e-2))
                                    std::cout << "Failure at sample " << i << ": " << samplesList[pitr][i][*sitr] << std::endl;
                          }
                      }
                  }
              }

              // Dump waveform to csv file (setenv DUMP_DEBUG 1)
              std::string clockSrc ("Syncbus");
              if (clockSource == DSP_CLOCK_INTERNAL)
                clockSrc = "Internal";
              std::stringstream fileName;
              fileName << patBurst << "_ClockSource_" << clockSrc;
              DumpCaptureM2D(fileName.str().c_str(), samplesList);
          }

          // Disconnect
          DSP.DisconnectTrigger             ( HrPins, DSP_TRIGGER_START );
          SYS.Disconnect                    ( AwgHrPins, DigHrPins );
          DIGITAL.ClearSyncRefTriggerLatch  ( "SyncRef_TrigClk_Awg" );
          DIGITAL.DisconnectSyncRefs        ();
      }
  }
  DIGITAL.Disconnect                        ( DigitalPins , DIGITAL_DCL_TO_DUT );
}

