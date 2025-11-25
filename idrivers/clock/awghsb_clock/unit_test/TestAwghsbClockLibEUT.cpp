//-------------------------------------------------------------------------------
// TestAwghsb_ClockLibHUT.cpp
//-------------------------------------------------------------------------------
// 20013-08-03 kbasque
//-------------------------------------------------------------------------------


//-------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <math.h>
#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

//
#include "AwgHsb/AwgHsbIDriver.h"




//#define RUN_TEST_GDT  // just used for GDT testing

#ifdef RUN_TEST_GDT  // just used for GDT testing
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str) 
#endif


//#define DEBUG_TEST

//-------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
UnsignedS S   (int v1)                                      { UnsignedS v;      v = v1;                                                                                 return v; }
StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
FloatM    M   (double v1, double v2)                        { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
BoolM1D   M1D (bool   v1, bool   v2)                        { BoolM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2)                        { FloatM1D  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2, double v3, double v4)  { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }
UnsignedM1D M1D (unsigned int v1, unsigned int v2)          { UnsignedM1D v(1); v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

BoolS HSBSWG = FALSE;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Output clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Output_clocks)
    {
    // display test
    printf("##### Output clocks #############################################\n");

    PinML awghsbclkPinML;
    enum {CLK_MODE_TYPES = 3};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_OFF};
    double     freq_vals[CLK_MODE_TYPES] = {15.0e6, 50e6, 10e7};

    awghsbclkPinML = "awghsb_clk";
    CHECK(awghsbclkPinML.Valid());
    printf("##### passed validity check #############################################\n");

    int numpins = awghsbclkPinML.GetNumPins();
    FloatM1D setfreqM1D (numpins, 1e6 );
    ClockModeM1D setmodeM1D(numpins, CLOCK_MODE_SINE);

    FloatM1D getfreq;
    ClockModeM1D getmode;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
        {
        // Set to sine mode
        setmodeM1D = ClockModeM1D(numpins,mode_types[i]);
        setfreqM1D = FloatM1D(numpins,freq_vals[i]);

        // ********** CLOCK.Set crashes in EUT... works in HUT.  Suspect bad
        // instance, or incorrect instance calculation.

// //         std::cout << "Set for Clk " << setmodeM1D << " ; " << setfreqM1D << std::endl;

//         UTL::CLOCK.Set (awghsbclkPinML, setfreqM1D, setmodeM1D);

//         // clock frequency
//         getfreq = UTL::CLOCK.GetFrequency(awghsbclkPinML);
//         CHECK(UTL::CLOCK.GetFrequency(awghsbclkPinML) == setfreqM1D);
// //         std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
//         // clock mode
//         getmode = UTL::CLOCK.GetMode(awghsbclkPinML);
//         CHECK(UTL::CLOCK.GetMode(awghsbclkPinML) == setmodeM1D);
// //         std::cout << "Get Mode PostSet for Clk P " << getmode << std::endl;
        
        }    

    }

#ifdef RUN_TEST_GDT  // just used for GDT testing
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Output clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(GDT_Output_clocks)
    {
    // display test
    printf("##### Output clocks #############################################\n");

    PinML awghsb_pin = "awghsbAP";
    DSP.Initialize(awghsb_pin);
//     DSP.SetSampleRate(awghsb_pin, DSP_CLOCK_MODE_SINE, 1.23e6);
    DSP.DefineWaveform             ("WaveformName", awghsb_pin);
    DSP.SetSampleRate              ("WaveformName", 13.20e6);
    DSP.SetPoints                  ("WaveformName", 10);
    DSP.SetFilter                  ("WaveformName", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange                   ("WaveformName", 1.0);
    DSP.Select("WaveformName", awghsb_pin);
    DSP.Prepare();
      
    FloatM1D sr_vals = DSP.GetSampleRate("WaveformName", awghsb_pin);
    std::cout << "Sample Rate after program is: " << sr_vals << std::endl;

    PinML awghsbclkPinML;
    enum {CLK_MODE_TYPES = 3};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_OFF};
    double     freq_vals[CLK_MODE_TYPES] = {15.0e6, 50e6, 10e7};

    EV_BreakPoint("Setup awghsb");        


    awghsbclkPinML = "awghsb_clk";
    CHECK(awghsbclkPinML.Valid());
    printf("##### passed validity check #############################################\n");

    int numpins = awghsbclkPinML.GetNumPins();
    FloatM1D setfreqM1D (numpins, 1e6 );
    ClockModeM1D setmodeM1D(numpins, CLOCK_MODE_SINE);

    FloatM1D getfreq;
    ClockModeM1D getmode;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
        {
        // Set to sine mode
        setmodeM1D = ClockModeM1D(numpins,mode_types[i]);
        setfreqM1D = FloatM1D(numpins,freq_vals[i]);
        std::cout << "Set for Clk " << setmodeM1D << " ; " << setfreqM1D << std::endl;

        UTL::CLOCK.Set (awghsbclkPinML, setfreqM1D, setmodeM1D);
        sr_vals = DSP.GetSampleRate("WaveformName", awghsb_pin);
        std::cout << "Sample Rate after CLOCK Set is: " << sr_vals << std::endl;

        EV_BreakPoint("Awghsb Clock Test");        

        // clock frequency
        getfreq = UTL::CLOCK.GetFrequency(awghsbclkPinML);
        CHECK(UTL::CLOCK.GetFrequency(awghsbclkPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // clock mode
        getmode = UTL::CLOCK.GetMode(awghsbclkPinML);
        CHECK(UTL::CLOCK.GetMode(awghsbclkPinML) == setmodeM1D);
        std::cout << "Get Mode PostSet for Clk P " << getmode << std::endl;
        
        }    

    }
#endif
