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

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
FloatM    M   (double v1, double v2)                        { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
BoolM1D   M1D (bool   v1, bool   v2)                        { BoolM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2)                        { FloatM1D  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2, double v3, double v4)  { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

extern void EV_BreakPoint(const char* breakPointName);

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//PinML pinmh1;
//PinML pinhf1;


PinML awghrPinML;
PinML dighrPinML;
PinML dighrclkPinML;
PinML dighrclknPinML;

TEST(Pins)
{

    // display test
    printf("##### Pins ########################################################\n");

    dighrPinML = "dighrP";
    CHECK(dighrPinML.Valid());

    dighrclkPinML = "dighr_clk";
    CHECK(dighrclkPinML.Valid());

    awghrPinML = "awghrP";
    CHECK(awghrPinML.Valid());
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Init)
{
 
  // display test
    printf("##### Initialization ##############################################\n");

    dighrPinML = "dighrP";
    dighrclkPinML = "dighr_clk";
    dighrclknPinML = "dighr_clkn";

    DSP.Initialize( dighrPinML );

    FloatM1D TestFreqM1D (dighrclkPinML.GetNumPins(), 1e6 );

    // clock frequency
    FloatM1D getfreq = CLOCK.GetFrequency(dighrclkPinML);
    CHECK(CLOCK.GetFrequency(dighrclkPinML) == TestFreqM1D);
    std::cout << "Get Frequency for Clk P" << getfreq << std::endl;

    FloatM1D getfreqn = CLOCK.GetFrequency(dighrclknPinML);
    CHECK(CLOCK.GetFrequency(dighrclknPinML) == TestFreqM1D);
    std::cout << "Get Frequency for Clk N" << getfreqn << std::endl;

  // clock mode
  
    ClockModeM1D getmode= CLOCK.GetMode(dighrclkPinML);
    CHECK(CLOCK.GetMode(dighrclkPinML) == EM1D<DSP_CLOCK_MODE>(DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF));
    std::cout << "Get Mode for Clk P" << getmode << std::endl;

    ClockModeM1D getmoden= CLOCK.GetMode(dighrclknPinML);
    CHECK(CLOCK.GetMode(dighrclknPinML) == EM1D<DSP_CLOCK_MODE>(DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF));
    std::cout << "Get Mode for Clk N" << getmoden << std::endl;

}




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Output clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Output_clocks)
    {
    // display test
    printf("##### Output clocks #############################################\n");

    enum {CLK_MODE_TYPES = 3};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_OFF};
    double     freq_vals[CLK_MODE_TYPES] = {1.5e6, 5e6, 1e7};

    dighrclkPinML = "dighr_clk";
    dighrclknPinML = "dighr_clkn";

    FloatM1D setfreqM1D (dighrclkPinML.GetNumPins(), 1e6 );
    ClockModeM1D setmodeM1D(dighrclkPinML.GetNumPins(), CLOCK_MODE_SINE);

    FloatM1D getfreq;
    FloatM1D getfreqn;
    ClockModeM1D getmode;
    ClockModeM1D getmoden;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
        {
        // Set to sine mode
        setmodeM1D = mode_types[i];
        setfreqM1D = freq_vals[i];
        CLOCK.Set (dighrclkPinML, setfreqM1D, setmodeM1D);
        CLOCK.Set (dighrclknPinML, setfreqM1D, setmodeM1D);

        EV_BreakPoint("Dighr Clock Test");        

        // clock frequency
        getfreq = CLOCK.GetFrequency(dighrclkPinML);
        CHECK(CLOCK.GetFrequency(dighrclkPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        getfreqn = CLOCK.GetFrequency(dighrclknPinML);
        CHECK(CLOCK.GetFrequency(dighrclknPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk N " << getfreqn << std::endl;
        
        // clock mode
        getmode = CLOCK.GetMode(dighrclkPinML);
        CHECK(CLOCK.GetMode(dighrclkPinML) == setmodeM1D);
        std::cout << "Get Mode PostSet for Clk P " << getmode << std::endl;
        
        getmoden = CLOCK.GetMode(dighrclknPinML);
        CHECK(CLOCK.GetMode(dighrclknPinML) == setmodeM1D);
        std::cout << "Get Mode PostSet for Clk N " << getmoden << std::endl;
        }    

    }

