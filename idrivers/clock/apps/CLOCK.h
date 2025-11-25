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

/** @file
@brief Defines @ref CLOCKAPIs "CLOCK.*" driver API calls */
/** @defgroup CLOCKAPIs CLOCK
@ingroup Drivers
@{
These commands are used for controlling all of the AWG and Digitizer
CLOCK instruments.

@anchor CLOCKsupport        
@par Supported Platforms and CLOCK Instruments

There are CLOCK APIs defined in the Unison language for use in the 
Diamond<sub>X</sub>, DxV and X-Series test systems. The following
table gives the supported hardware.

    @starttable
      @startrow
        @header{ Instruments }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
       @cell{ DxV }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
      @cell{ X-Series }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
    @endtable
@}
*/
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
      CLOCK_MODE_OFF,    ///< clock capability is disabled.
      CLOCK_MODE_SINE,   ///< clock circuitry will produce a sine wave.
      CLOCK_MODE_SQUARE, ///< clock circuitry will produce a square wave.
  };

  typedef EnumS<CLOCK_MODE>   ClockModeS;
  typedef EnumM<CLOCK_MODE>   ClockModeM;
  typedef EnumM1D<CLOCK_MODE> ClockModeM1D;

  /** @brief Class for @ref CLOCKAPIs "CLOCK.*" driver API calls */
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

  /** @addtogroup CLOCKAPIs
  @{
  */

    /** @defgroup CLOCK_CONNECT Connections
    @{
    @ingroup CLOCKAPIs
    */
    /**   @par Synopsis
    
    - CLOCK.Connect (Pins);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CLOCK pins }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    @par Description
    
    This statement opens the CLOCKs identified by the given pins.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    CLOCK.Open (MyPins);
    @endcode
    @par See also
    - Set() - Sets CLOCKs from a list or a bit mask.
    */
    static void             Connect (const PinML& Pins);
    /**
    @par Synopsis
    
    - CLOCK.Disconnect (Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CLOCK pins }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    @par Description
    
    This statement closes the CLOCKs identified by the given pins.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    CLOCK.Close (MyPins);
    @endcode
    @par See also
    - Set() - Sets CLOCKs from a list or a bit mask.
    */
    static void             Disconnect (const PinML& Pins);
    /** @} */

    /** @defgroup CLOCK_SET Set
    @{
    @ingroup CLOCKAPIs
    */
    /**
    @par Synopsis

    - CLOCK.Set (Pins, Frequency, Mode, Level);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Frequency }
        @cell{ I }
        @cell{ Frequency }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ CLOCKClockModeS Mode }
        @cell{ I }
        @stackcell3{ #CLOCK_MODE_OFF, #CLOCK_MODE_SINE, #CLOCK_MODE_SQUARE }
        @emptycell
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Level }
        @cell{ I }
        @cell{ Level }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Changes the mode and the frequency of the programmable clock
    that is output to the DUT board via the PCLK pin on DIGHR instrument.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Clock mode
          - #CLOCK_MODE_OFF indicates that the clock capability is disabled.
          - #CLOCK_MODE_SINE indicates that the clock circuitry will produce a sine wave.
          - #CLOCK_MODE_SQUARE indicates that the clock circuitry will produce a square wave.
        @endcell
      @endrow
      @startrow
        @cell{ Frequency }
        @cell{ Clock frequency: 1 MHz to 25 MHz }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
CLOCK.Set (MyPins, FloatM1D(MyPins.GetNumPins(), 2MHz), CLOCK_MODE_SINE, FloatM1D(MyPins.GetNumPins(), 1.0));
    @endcode

    @par See Also

    - GetMode() - gets the clock mode.
    - GetFrequency() - gets the clock frequency.
    - GetLevel() - gets the clock level.
    */
    static void             Set (const PinM& Pin, const FloatM& Frequency, const ClockModeM& Mode);
    /** @copydoc Set() */
    static void             Set (const PinML& Pins, const FloatM1D& Frequency, const ClockModeM1D& Mode);
    /** @copydoc Set() */
    static void             Set (const PinM& Pin, const FloatM& Frequency, const ClockModeM& Mode, const FloatM& Level);
    /** @copydoc Set() */
    static void             Set (const PinML& Pins, const FloatM1D& Frequency, const ClockModeM1D& Mode, const FloatM1D& Level);

    /** @} */

    /** @defgroup CLOCK_MODE Mode
    @{
    @ingroup CLOCKAPIs
    */
    /**
    @par Synopsis

    - Mode = CLOCK.GetMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ CLOCKClockModeM1D Mode }
        @cell{ O }
        @stackcell3{ #CLOCK_MODE_OFF, #CLOCK_MODE_SINE, #CLOCK_MODE_SQUARE }
        @emptycell
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the DUT clock mode (off, sine wave or square wave).

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Clock mode
          - #CLOCK_MODE_OFF indicates that the clock capability is disabled.
          - #CLOCK_MODE_SINE indicates that the clock circuitry will produce a sine wave.
          - #CLOCK_MODE_SQUARE indicates that the clock circuitry will produce a square wave.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
ClockModeM1D ClockMode = CLOCK.GetMode (MyPins);
if (ClockMode == CLOCK_MODE_SINE)
{
  // Pins are using clock to produce a sine wave
}
    @endcode

    @par See Also

    - Set() - sets the clock mode.
    */
    static ClockModeM GetMode(const PinM& Pin);
    /** @copydoc GetMode() */
    static ClockModeM1D GetMode(const PinML& Pins);
    /** @} */

    /** @defgroup CLOCK_FREQ Frequency
    @{
    @ingroup CLOCKAPIs
    */
    /**
    @par Synopsis

    - Freq = CLOCK.GetFrequency (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Frequency }
        @cell{ I }
        @cell{ Frequency }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the frequency used for the programmable clock that is
    output to the DUT board via the PCLK pin on DIGHR instrument.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Clock frequency }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D Freq = CLOCK.GetFrequency (MyPins);
    @endcode

    @par See Also

    - Set() - sets the clock frequency.
    */
    static FloatM GetFrequency(const PinM& Pin);
    /** @copydoc GetFrequency() */
    static FloatM1D GetFrequency(const PinML& Pins);
    /** @} */

    /** @defgroup CLOCK_LEVEL Level
    @{
    @ingroup CLOCKAPIs
    */
    /**
    @par Synopsis

    - Lvl = CLOCK.GetLevel (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Level }
        @cell{ I }
        @cell{ Level }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the level used for the programmable clock that is
    output to the DUT board via the PCLK pin on DIGHR instrument.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Clock level }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D Freq = CLOCK.GetLevel (MyPins);
    @endcode

    @par See Also

    - Set() - sets the clock level.
    */
    static FloatM GetLevel(const PinM& Pin);
    /** @copydoc GetLevel() */
    static FloatM1D GetLevel(const PinML& Pins);
    /** @} */
 
    /** @defgroup CLOCK_CONNECT Connections
    @{
    @ingroup CLOCKAPIs
    */
    /**
    @par Synopsis

    - State = CLOCK.GetConnectState (Pins, Path);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderRFNH
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ ConnectStateM1D State }
        @cell{ O }
        @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
        @stackcell2{ X,X}
        @stackcell2{ X,}
        @stackcell2{ X,}
        @stackcell2{ , }
        @stackcell2{ , }
        @stackcell2{ X,}
        @stackcell2{ X,}
        @stackcell2{ , }
        @stackcell2{ , }
        @stackcell2{ , }
      @endrow
    @endtable

    @par Description

    Returns the connection status for the specified path.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Path }
        @startcell
          Connection path
          - #DSP_TO_DUT connects the instrument to DUT.
          - #DSP_TO_ABUS connects the instrument to the analog bus.
          - #DSP_TO_COAX1 connects the instrument to the coaxial 1 input.
            This corresponds to the "user coax" port for the HSB and
            the AUX port for the HR.
          - #DSP_TO_COAX2 connects the instrument to the coaxial 2 input.
            This corresponds to the "system coax" port for the HSB.
          - #DSP_TO_COAX3 connects the instrument to the coaxial 3 input.
            This corresponds to the "cal coax" port for the HSB.
          - #DSP_ABUS_TO_DUT bypasses the digitizer and connects the analog bus
            directly to the DUT for HSB instruments only.
          - #DSP_LOOPBACK makes internal connections when available.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Connection state
          - #CONNECT_ON
          - #CONNECT_OFF
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
ConnectStateM1D State = CLOCK.GetConnectState (MyPins, DSP_TO_DUT);
if (State == CONNECT_ON)
{
  // The DSP instrument is connected to the DUT.
}
    @endcode

    @par See Also

    - Connect() - connects various paths of the DSP instrument.
    - Disconnect() - disconnects the DSP instrument from the specified path.
    - GetConnectMode() - gets the connection mode for the current path.
    */
    static ConnectStateM    GetConnectState (const PinM& Pin);
    /** @copydoc GetConnectState() */
    static ConnectStateM1D  GetConnectState (const PinML& Pins);
    /** @} */

  /** @} */
  };

  extern UTL_CLOCK CLOCK;        /**< Instantiated class for @ref CLOCKAPIs "CLOCK.*" driver API calls */
}