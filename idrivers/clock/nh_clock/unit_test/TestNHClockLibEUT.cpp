//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestNHClockLibEUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

namespace 
{

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // SUPPORT
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
    template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
    template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
    template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

    PinML pinNh1;

}   //namespace

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  printf("##### Pins ########################################################\n");

  pinNh1 = "pinNh1";
  CHECK(pinNh1.Valid());  
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Connection State Property
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Connection_State_Property)
{
    // display test
    printf("##### Clock Connection State Property #############################\n");
    ConnectStateM1D cstate;
    
    CLOCK.Connect(pinNh1);
    cstate = CLOCK.GetConnectState (pinNh1);
    CHECK(cstate == CONNECT_ON);
    CLOCK.Disconnect(pinNh1);
    cstate = CLOCK.GetConnectState (pinNh1);
    CHECK(cstate == CONNECT_OFF);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clock Set Frequency, Mode, Level Property
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Set_Freq_Mode_Level)
{
    // display test
    printf("##### Clock Set Feq, Mode, Level Property ##########################\n");

    enum {CLK_MODE_TYPES = 6};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SQUARE, CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_SINE};
    double     freq_vals[CLK_MODE_TYPES] = {10e6, 5e7, 15e7, 10e6, 5e7, 15e7};
    double     level_vals[CLK_MODE_TYPES] = {1.5, 1.0, 0.5, -1.5, -1.0, -0.5};

    FloatM1D setfreqM1D (pinNh1.GetNumPins(), 1e6 );
    FloatM1D setlevelM1D (pinNh1.GetNumPins(), 0.0);
    ClockModeM1D setmodeM1D(pinNh1.GetNumPins(), CLOCK_MODE_SINE);

    FloatM1D getfreq;
    FloatM1D getlevel;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
    {
        // Set to sine mode
        setmodeM1D  = mode_types[i];
        setlevelM1D = level_vals[i];
        setfreqM1D  = freq_vals[i];

        std::cout << "   Set - Freq: " << setfreqM1D << " Level: " << setlevelM1D << " Mode: " << setmodeM1D<< std::endl;
        CLOCK.Set (pinNh1, setfreqM1D, setmodeM1D, setlevelM1D);
        CLOCK.Disconnect(pinNh1);

        //Clock mode property is not supported so we don't check it here.
        
        // Check clock frequency
        getfreq = CLOCK.GetFrequency(pinNh1);
        CHECK(getfreq == setfreqM1D);
        std::cout << "   Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // Check clock level
        getlevel = CLOCK.GetLevel(pinNh1);
        CHECK(getlevel == setlevelM1D);
        std::cout << "   Get Level PostSet for Clk P " << getlevel << std::endl<< std::endl;
    }    
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clock Set Frequency, Mode Property
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Set_Freq_Mode)
{
    // display test
    printf("##### Clock Set Feq, Mode Property ##########################\n");

    enum {CLK_MODE_TYPES = 6};

    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SQUARE, CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_SINE};
    double     freq_vals[CLK_MODE_TYPES] = {10e6, 5e7, 15e7, 10e6, 5e7, 15e7};

    FloatM1D setfreqM1D (pinNh1.GetNumPins(), 1e6 );
    ClockModeM1D setmodeM1D(pinNh1.GetNumPins(), CLOCK_MODE_SINE);

    FloatM1D getfreq;
    FloatM1D getlevel, cachedLevel;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
    {
        // Set to sine mode
        setmodeM1D  = mode_types[i];
        setfreqM1D  = freq_vals[i];

        std::cout << "   Set - Freq: " << setfreqM1D << " Mode: " << setmodeM1D<< std::endl;
        cachedLevel = CLOCK.GetLevel(pinNh1);
        CLOCK.Set (pinNh1, setfreqM1D, setmodeM1D);
        CLOCK.Disconnect(pinNh1);

        //Clock mode property is not supported so we don't check it here.
        
        // Check clock frequency
        getfreq = CLOCK.GetFrequency(pinNh1);
        CHECK(getfreq == setfreqM1D);
        std::cout << "   Get Frequency PostSet for Clk P " << getfreq << std::endl;
        
        // Check clock level
        getlevel = CLOCK.GetLevel(pinNh1);
        CHECK(getlevel == cachedLevel);     //level shouldn't be changed with this property
    }    
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidConstraints)
{
    // display test
    printf("##### Invalid Constraints #########################################\n");

    enum {CLK_MODE_TYPES = 6};

    //Set up the test with the first two iterations with invalid frequencies, second two with invalid levels, and last two invalid modes
    CLOCK_MODE mode_types[CLK_MODE_TYPES] = {CLOCK_MODE_SQUARE, CLOCK_MODE_SQUARE, CLOCK_MODE_SINE, CLOCK_MODE_SQUARE, CLOCK_MODE_SINE, CLOCK_MODE_OFF};
    double     freq_vals[CLK_MODE_TYPES] = {9.99e6, 201e6, 15e7, 5e6, 5e7, 15e7};
    double     level_vals[CLK_MODE_TYPES] = {1.5, 1.0, -20.1, 9.1, -1.0, -0.5};

    FloatM1D setfreqM1D (pinNh1.GetNumPins(), 1e6 );
    FloatM1D setlevelM1D (pinNh1.GetNumPins(), 0.0);
    ClockModeM1D setmodeM1D(pinNh1.GetNumPins(), CLOCK_MODE_SINE);

    FloatM1D getfreq;
    FloatM1D getlevel;

    for (int i = 0; i < CLK_MODE_TYPES; i++)
    {
        // Set to sine mode
        setmodeM1D  = mode_types[i];
        setlevelM1D = level_vals[i];
        setfreqM1D  = freq_vals[i];

        std::cout << "   Set - Freq: " << setfreqM1D << " Level: " << setlevelM1D << " Mode: " << setmodeM1D<< std::endl;
        CLOCK.Set (pinNh1, setfreqM1D, setmodeM1D, setlevelM1D);
    }    
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidProperties)
{
  // display test
  printf("##### Invalid Properties ##########################################\n");
  // Get clock mode
  ClockModeM1D getmode = CLOCK.GetMode(pinNh1);
  CHECK(getmode == (int)UTL_VOID_VALUE);       
}

