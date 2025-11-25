//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestAwghrLib.cpp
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
PinML awghrnPinML;
PinML dighrPinML;
PinML awghrclkPinML;
PinML awghrclknPinML;

TEST(Pins)
{

    // display test
    printf("##### Pins ########################################################\n");

    awghrPinML = "awghrP";
    CHECK(awghrPinML.Valid());

    awghrclkPinML = "awghr_clk";
    CHECK(awghrclkPinML.Valid());

    awghrPinML = "awghrP";
    CHECK(awghrPinML.Valid());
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

    awghrclkPinML = "awghr_clk";

    FloatM1D setfreqM1D (awghrclkPinML.GetNumPins(), 1e6 );
    ClockModeM1D setmodeM1D(awghrclkPinML.GetNumPins(), CLOCK_MODE_SINE);

    FloatM1D getfreq;
    FloatM1D getfreqn;
    ClockModeM1D getmode;
    ClockModeM1D getmoden;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
        {
        // Set to sine mode
        setmodeM1D = mode_types[i];
        setfreqM1D = freq_vals[i];
        CLOCK.Set (awghrclkPinML, setfreqM1D, setmodeM1D);

        EV_BreakPoint("Awghr Clock Test");        

        // clock frequency
        getfreq = CLOCK.GetFrequency(awghrclkPinML);
        CHECK(CLOCK.GetFrequency(awghrclkPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // clock mode
        getmode = CLOCK.GetMode(awghrclkPinML);
        CHECK(CLOCK.GetMode(awghrclkPinML) == setmodeM1D);
        std::cout << "Get Mode PostSet for Clk P " << getmode << std::endl;
        }    

    }



