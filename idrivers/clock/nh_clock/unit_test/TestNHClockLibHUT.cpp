//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestNhLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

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

#ifdef ENABLE_BREAKPOINTS
    extern void EV_BreakPoint(const char* breakPointName);
#else
    #define EV_BreakPoint(str) 
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PinML nhPinML;
PinML nhclkPinML;

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1554, 0, 100))); // DMDx_Night_Hawk_Loop_Back
}

TEST(Pins)
{
    // display test
    printf("##### Pins ########################################################\n");

    nhPinML = "nhP";
    CHECK(nhPinML.Valid());

    nhclkPinML = "nh_clk";
    CHECK(nhclkPinML.Valid());
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Output clocks
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Output_clocks)
    {
    // display test
    printf("##### Output clocks #############################################\n");

    enum {CLK_MODE_TYPES = 6};

    double     freq_vals[CLK_MODE_TYPES] = {10e6, 5e7, 15e7, 10e6, 5e7, 15e7};
    double     level_vals[CLK_MODE_TYPES] = {1.5, 1.0, 0.5, -1.5, -1.0, -0.5};

    nhclkPinML = "nh_clk";
//     nhPinML = "nhP";

    FloatM1D setfreqM1D (nhclkPinML.GetNumPins(), 4.2e6 );
    FloatM1D setlevelM1D (nhclkPinML.GetNumPins(), 0.0);
    ClockModeM1D setmodeM1D(nhclkPinML.GetNumPins(), CLOCK_MODE_SQUARE);

    FloatM1D getfreq;
    FloatM1D getlevel;

//     RF.SetSourceDutClk(nhPinML, setlevelM1D, setfreqM1D);

    for (int i = 0; i < CLK_MODE_TYPES; i++)
        {
        std::cout << "Connecting clock: " << std::endl;
        CLOCK.Connect(nhclkPinML);

        // Set level and freq from table
        setlevelM1D = level_vals[i];
        setfreqM1D  = freq_vals[i];
        std::cout << "Set - Freq: " << setfreqM1D << " Level: " << setlevelM1D << std::endl;
        CLOCK.Set (nhclkPinML, setfreqM1D, setmodeM1D, setlevelM1D);

        EV_BreakPoint("Nh Clock Set Test - verify frequency and level");     
        std::cout << "Disconnecting clock: " << std::endl;

        CLOCK.Disconnect(nhclkPinML);

        EV_BreakPoint("Nh Clock Disconnect Test - verify clock disconnected");     

        // clock frequency
        getfreq = CLOCK.GetFrequency(nhclkPinML);
        CHECK(CLOCK.GetFrequency(nhclkPinML) == setfreqM1D);
        std::cout << "Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // clock level
        getlevel = CLOCK.GetLevel(nhclkPinML);
        CHECK(CLOCK.GetLevel(nhclkPinML) == setlevelM1D);
        std::cout << "Get Level PostSet for Clk P " << getlevel << std::endl;
        }    
    }



