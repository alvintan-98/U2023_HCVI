//-----------------------------------------------------------------------------
// TestHsioJitterLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

bool isEUT = false;

using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

    PinML serdesRxPins = "RHsioPins";
    PinML serdesTxPins = "THsioPins";
    PinML AllPins   = "AllPins";
    PinML AllTxPins = "AllTxPins";
    PinML AllRxPins = "AllRxPins";
    PinM TxPin1P = "TxPin1P";
    PinM TxPin1N = "TxPin1N";
    PinM RxPin1P = "RxPin1P";
    PinM RxPin1N = "RxPin1N";
    PinML TxPin1 = "TxPin1";
}

// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

TEST(TestHsioJitter)
{
    cout << endl << "=== Start of TestHsioJitter test ===" << endl;

    // Amplitude FloatM, FloatM1D, transmitter, receiver pin differential pair check
    //
    cout << "    Test JitterAmplitude..." << endl;
    const FloatM AmplitudeM (0.5);       // 50%
    SERDES.SetJitterAmplitude(TxPin1P, AmplitudeM);
    CHECK( SERDES.GetJitterAmplitude(TxPin1P) == AmplitudeM );
    CHECK( SERDES.GetJitterAmplitude(TxPin1N) == AmplitudeM ); // differential pair get updated
    CHECK( SERDES.GetJitterAmplitude(RxPin1P) != AmplitudeM ); // not the receiver pair
    CHECK( SERDES.GetJitterAmplitude(RxPin1N) != AmplitudeM );

    const FloatM1D AmplitudeM1D ( AllPins.GetNumPins(), 0.25); // 25%
    SERDES.SetJitterAmplitude(AllPins, AmplitudeM1D);
    CHECK( SERDES.GetJitterAmplitude(AllTxPins) == 0.25 );
    CHECK( SERDES.GetJitterAmplitude(AllRxPins) != 0.25 );

    // Amplitude min max range check
    SERDES.SetJitterAmplitude(AllPins, 0); 
    CHECK( SERDES.GetJitterAmplitude(AllTxPins) == 0 );

    SERDES.SetJitterAmplitude(AllPins, 1.0);                  // 100%
    CHECK( SERDES.GetJitterAmplitude(AllTxPins) == 1.0 );
    CHECK( SERDES.GetJitterAmplitude(AllRxPins) != 1.0 );

    // JitterFrequency FloatM, FloatM1D, transmitter, receiver pin differential pair check
    //
    cout << "    Test JitterFrequency..." << endl;
    const FloatM FrequencyM (25800); // 25.8KHz
    SERDES.SetJitterFrequency(TxPin1P, FrequencyM);
    CHECK( SERDES.GetJitterFrequency(TxPin1P) == FrequencyM );
    CHECK( SERDES.GetJitterFrequency(TxPin1N) == FrequencyM );
    CHECK( SERDES.GetJitterFrequency(RxPin1P) != FrequencyM );
    CHECK( SERDES.GetJitterFrequency(RxPin1N) != FrequencyM );

    const FloatM1D FrequencyM1D( AllPins.GetNumPins(), 20500); // 20.5KHz
    SERDES.SetJitterFrequency(AllPins, FrequencyM1D);
    CHECK( SERDES.GetJitterFrequency(AllTxPins) == 20500 );
    CHECK( SERDES.GetJitterFrequency(AllRxPins) != 20500 );

    // Frequency min max range check
    SERDES.SetJitterFrequency(AllPins, 16000);
    CHECK( SERDES.GetJitterFrequency(AllTxPins) == 16000 );
    CHECK( SERDES.GetJitterFrequency(AllRxPins) != 16000);

    SERDES.SetJitterFrequency(AllPins, 50000);
    CHECK( SERDES.GetJitterFrequency(AllTxPins) == 50000 );
    CHECK( SERDES.GetJitterFrequency(AllRxPins) != 50000 );

    cout << "    Test JitterWaveform..." << endl;
    SERDES.SetJitterWaveform(TxPin1P, SERDES_JT_SINE_WAVE);
    CHECK( SERDES.GetJitterWaveform(TxPin1P) == SERDES_JT_SINE_WAVE );
    CHECK( SERDES.GetJitterWaveform(TxPin1N) == SERDES_JT_SINE_WAVE );
    SERDES.SetJitterWaveform(AllPins, SERDES_JT_SINE_WAVE);
    CHECK( SERDES.GetJitterWaveform(AllTxPins) == SERDES_JT_SINE_WAVE );
    CHECK( SERDES.GetJitterWaveform(AllTxPins) == SERDES_JT_SINE_WAVE );

    SERDES.SetJitterWaveform(TxPin1P, SERDES_JT_TRIANGLE_WAVE);
    CHECK( SERDES.GetJitterWaveform(TxPin1P) == SERDES_JT_TRIANGLE_WAVE );
    CHECK( SERDES.GetJitterWaveform(TxPin1N) == SERDES_JT_TRIANGLE_WAVE );
    CHECK( SERDES.GetJitterWaveform(RxPin1P) != SERDES_JT_TRIANGLE_WAVE );
    CHECK( SERDES.GetJitterWaveform(RxPin1P) != SERDES_JT_TRIANGLE_WAVE );

    SERDES.SetJitterWaveform(TxPin1P, SERDES_JT_SQUARE_WAVE);
    CHECK( SERDES.GetJitterWaveform(TxPin1P) == SERDES_JT_SQUARE_WAVE );
    CHECK( SERDES.GetJitterWaveform(TxPin1N) == SERDES_JT_SQUARE_WAVE );
    CHECK( SERDES.GetJitterWaveform(RxPin1P) != SERDES_JT_SQUARE_WAVE);
    CHECK( SERDES.GetJitterWaveform(RxPin1P) != SERDES_JT_SQUARE_WAVE);

    cout << "=== End of TestHsioJitter test ===" << endl;

} // TEST(TestHsioJitter)

#if 1
TEST(NegativeHsioJitter)
{
    if (! isEUT ) return;
    cout << "    Test NegativeHsioJitter..." << endl;

    SERDES.SetJitterAmplitude(TxPin1P, -0.01);    // no negative numbers
    SERDES.SetJitterFrequency(TxPin1P, -1);

    SerdesJitterWFTypeM1D WaveformM1D( AllPins.GetNumPins());
    utl_IPinML iPins  = UTL_GetInternalPinML (serdesTxPins);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 3) == 0)
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_SINE_WAVE;
        else if ((pinIndex % 3) == 1)
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_TRIANGLE_WAVE;
        else
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_SQUARE_WAVE;
    }
    SERDES.SetJitterWaveform(AllPins, WaveformM1D);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 3) == 0)
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_SINE_WAVE;
        else
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_TRIANGLE_WAVE;
    }
    SERDES.SetJitterWaveform(AllPins, WaveformM1D);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); piter++) {
        int pinIndex = (*piter).GetPinIndex();
        if ((pinIndex % 3) == 0)
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_SQUARE_WAVE;
        else
            WaveformM1D[(*piter).GetSite()][pinIndex] = SERDES_JT_TRIANGLE_WAVE;
    }
    SERDES.SetJitterWaveform(AllPins, WaveformM1D);

    cout << "=== End of NegativeHsioJitter test ===" << endl;

} // TEST(NegativeHsioJitter)
#endif
