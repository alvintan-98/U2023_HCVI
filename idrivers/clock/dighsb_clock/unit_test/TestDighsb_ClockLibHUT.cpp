///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestDighsbLibHUT.cpp
//
// HUT for DIGHSB (requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "AwgHsb/AwgHsbIDriver.h"

// Include Files
#include <utl_PinML.h>
#include "UnisonDriver.h"

#include <unit_test/LtxUtso.h>
 
// Definitions
//#define HUT_TRACE

#ifdef HUT_TRACE
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

//#define USE_ANALOG_BUS

// Constants
const char*			debugFilesFolder	= ".";
const bool			saveToFile 			= false;

namespace {

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

}

// Externs
extern double *UTL_GetInternalMemory(FloatM2D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatM2D &var, int &num_elements);
extern double *UTL_GetInternalMemory(FloatS1D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatS1D &var, int &num_elements);

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an appropriately typed SV for non pin related values.
//--------------------------------------------------------------------------------------------------------------------------
FloatS    S(double v1)                              { FloatS    v;  v = v1;  return v; }
template <typename E> EnumS<E> ES(E v1)             { EnumS<E>  v;  v = v1;  return v; }

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an initialized SV for a single pin (index of zero) with two sites having distinct values per site.
//--------------------------------------------------------------------------------------------------------------------------
FloatM    M(double v1, double v2)                   { FloatM      v;      v[SITE_1] = v1;       v[SITE_2] = v2;       return v; }
template <typename E> EnumM<E> EM(E v1, E v2)       { EnumM<E>    v;      v[SITE_1] = v1;       v[SITE_2] = v2;       return v; }
UnsignedM1D M1D(unsigned v1, unsigned v2)           { UnsignedM1D v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }
BoolM1D     M1D(bool v1, bool v2)                   { BoolM1D     v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }
FloatM1D    M1D(double v1, double v2)               { FloatM1D    v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }
StringM1D   S1D(const char* v1, const char* v2)     { StringS1D   v(1);   v[0] = v1;    v[0] = v2;    return v; }
template <typename E> EnumM1D<E>  EM1D(E v1, E v2)  { EnumM1D<E>  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an appropriately typed SV for a two pins with two sites with all combinations having distinct values.
//--------------------------------------------------------------------------------------------------------------------------
FloatM1D  M1D(double v1, double v2, double v3, double v4)     { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }
template <typename E> EnumM1D<E> EM1D(E v1, E v2, E v3, E v4) { EnumM1D<E>  v(2); v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Output clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Output_clocks)
    {
    // display test
    printf("##### Output clocks #############################################\n");

    PinML dighsb_pin = "MsrPins";
    DSP.Initialize(dighsb_pin);

        

    PinML dighsbclkPinML;
    enum {CLK_MODE_TYPES = 3};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_OFF};
    double     freq_vals[CLK_MODE_TYPES] = {1.5e7, 5e7, 10e7};

    dighsbclkPinML = "dighsb_clk";
    CHECK(dighsbclkPinML.Valid());
    printf("##### passed validity check #############################################\n");

    int numpins = dighsbclkPinML.GetNumPins();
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

        UTL::CLOCK.Set (dighsbclkPinML, setfreqM1D, setmodeM1D);

        EV_BreakPoint("Dighsb Clock Test");        

        // clock frequency
        getfreq = UTL::CLOCK.GetFrequency(dighsbclkPinML);
        CHECK(UTL::CLOCK.GetFrequency(dighsbclkPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // clock mode
        getmode = UTL::CLOCK.GetMode(dighsbclkPinML);
        CHECK(UTL::CLOCK.GetMode(dighsbclkPinML) == setmodeM1D);
        std::cout << "Get Mode PostSet for Clk P " << getmode << std::endl;
        
        }    

    }
#ifdef HUT_TRACE
TEST(GDT_Output_clocks)
    {
    // display test
    printf("##### Output clocks #############################################\n");

    PinML dighsb_pin = "dighsbAP";
    DSP.Initialize(dighsb_pin);
    DSP.DefineComplexWaveform ("MeasureWave", dighsb_pin);
    DSP.SetLoopCount          ("MeasureWave", 4);
    DSP.SetSampleRate         ("MeasureWave", 3.2e6);
    DSP.SetPoints             ("MeasureWave", 16);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MeasureWave", 1.0);

    DSP.Select                ("MeasureWave", dighsb_pin);
    DSP.Prepare               ();
      
    FloatM1D sr_vals = DSP.GetSampleRate("WaveformName", dighsb_pin);
    std::cout << "Sample Rate after program is: " << sr_vals << std::endl;

    PinML dighsbclkPinML;
    enum {CLK_MODE_TYPES = 3};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_OFF};
    double     freq_vals[CLK_MODE_TYPES] = {15.0e6, 50e6, 10e7};

    EV_BreakPoint("Setup dighsb");        


    dighsbclkPinML = "dighsb_clk";
    CHECK(dighsbclkPinML.Valid());
    printf("##### passed validity check #############################################\n");

    int numpins = dighsbclkPinML.GetNumPins();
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

        UTL::CLOCK.Set (dighsbclkPinML, setfreqM1D, setmodeM1D);
        sr_vals = DSP.GetSampleRate("WaveformName", dighsb_pin);
        std::cout << "Sample Rate after CLOCK Set is: " << sr_vals << std::endl;

        EV_BreakPoint("Dighsb Clock Test");        

        // clock frequency
        getfreq = UTL::CLOCK.GetFrequency(dighsbclkPinML);
        CHECK(UTL::CLOCK.GetFrequency(dighsbclkPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // clock mode
        getmode = UTL::CLOCK.GetMode(dighsbclkPinML);
        CHECK(UTL::CLOCK.GetMode(dighsbclkPinML) == setmodeM1D);
        std::cout << "Get Mode PostSet for Clk P " << getmode << std::endl;
        
        }    

    }
#endif
