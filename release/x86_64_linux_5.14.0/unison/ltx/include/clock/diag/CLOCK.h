///////////////////////////////////////////////////////////////////////////////
//
//  CLOCK APPS GENERIC DRIVER 
//
//  Designed to support MultiWave (DIG/AWG), DIGHR, DIGHSB, AWGHR and AWGHSB
//  instruments with a common interface that doesn't distinguish between
//  input and output devices unless necessary.
//
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include "UnisonDriversCommon.h"
#include "GlobalEnums.h"
#include "UnisonVars.h"



namespace UTL
{

  /////////////////////////////////////////////////////////////////////////////
  //
  // UTL_CLOCK
  //
  // This class serves as the user apps API to generically access the
  // underlying CLOCK hardware
  //
  /////////////////////////////////////////////////////////////////////////////

  enum CLOCK_MODE
  {
      CLOCK_MODE_OFF,    // clock capability is disabled.
      CLOCK_MODE_SINE,   // clock circuitry will produce a sine wave.
      CLOCK_MODE_SQUARE, // clock circuitry will produce a square wave.
  };

  typedef EnumS<CLOCK_MODE>   ClockModeS;
  typedef EnumM<CLOCK_MODE>   ClockModeM;
  typedef EnumM1D<CLOCK_MODE> ClockModeM1D;

  class UTL_CLOCK {
  public:
    UTL_CLOCK(void);
    ~UTL_CLOCK();

    // Singleton methods
    ///////////////////////////////////////////////////////////////////////////
    // PIN BASED METHODS
    // The set interfaces must support "M" arguments that pertain to settings
    // which are common to all Pins and "M1D" arguments that pertain to
    // settings that are unique per Pin. The get interfaces must support
    // returning settings pertaining to both multiple Pins or a single Pin.
    ///////////////////////////////////////////////////////////////////////////





    static void             Connect (const PinML& Pins);

    static void             Disconnect (const PinML& Pins);



    static void             Set (const PinM& Pin, const FloatM& Frequency, const ClockModeM& Mode);
    static void             Set (const PinML& Pins, const FloatM1D& Frequency, const ClockModeM1D& Mode);
    static void             Set (const PinM& Pin, const FloatM& Frequency, const ClockModeM& Mode, const FloatM& Level);
    static void             Set (const PinML& Pins, const FloatM1D& Frequency, const ClockModeM1D& Mode, const FloatM1D& Level);




    static ClockModeM GetMode(const PinM& Pin);
    static ClockModeM1D GetMode(const PinML& Pins);



    static FloatM GetFrequency(const PinM& Pin);
    static FloatM1D GetFrequency(const PinML& Pins);



    static FloatM GetLevel(const PinM& Pin);
    static FloatM1D GetLevel(const PinML& Pins);
 


    static ConnectStateM    GetConnectState (const PinM& Pin);
    static ConnectStateM1D  GetConnectState (const PinML& Pins);

  };

  extern UTL_CLOCK CLOCK;        /* Instantiated class for "CLOCK.*" driver API calls */
}