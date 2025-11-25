//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VI.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic DC power (VI) instrument driver defines the APIs for all the VI physical instrument drivers.
// The stratigy is to have the generic driver provide the superset of all VI functions, and have the phyical 
// drivers ignor APIs that they cannot support.
// This module implements a set of VI properties that represent atomic parameters to a VI instrument,
// amd a set of APIs that breakdown a users function into property values.  The phyical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
// 
// IMPLEMENTATION:
// Data classes:
// VI_PR is the set of VI properties which represent the values that define the state of any VI pin.
// VI parameter enums which work with the generic APIs.
// UTL_VI class contains the API for unison users.
// 
// 2007-11-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "GlobalEnums.h"

namespace UTL
{
// moved to VI_PR /vobs/idrivers/include/user/VISupport.h

/** @file
@brief Defines the @ref VIAPIs "VI.*" API calls 
@details This is even more info about the VI API calls. */
/** @defgroup VIAPIs VI (Voltage/Current) Instruments
@{
@ingroup Drivers
@par VI APIs
        
These commands are used for all of the system VI (voltage/current source) instruments.

@anchor VIsupport        
@par Supported Platforms and VI Instruments

There are VI APIs defined in the Unison language for use in the
Diamond, Diamond<sub>X</sub>, and X-Series test systems. The following
table gives the supported hardware.

    @starttable
      @startrow
         @header{ VI Instruments }
         @stackheader5{ V,I,1,6,B }
         @stackheader4{ V,I,1,6 }
         @stackheader3{ O,V,I }
         @stackheader5{ H,C,O,V,I }
         @stackheader4{ P,P,V,I }
         @stackheader4{ H,V,V,I }
         @stackheader4{ V,S,1,K }
         @stackheader3{ F,C,S }
         @stackheader4{ Q,F,V,I }
         @stackheader5{ D,P,S,1,6 }
         @stackheader4{ H,D,V,I }
         @stackheader5{ V,I,S,1,6 }
         @stackheader7{ M,W, ,P,P,M,U }
         @stackheader8{ F,X,1, ,P,P,M,U }
         @stackheader10{ F,X,-,H,V, ,P,P,M,U }
         @stackheader8{ F,X,2, ,P,P,M,U }
         @stackheader10{ F,X,-,H,S, ,P,P,M,U }
         @stackheader11{ D,P,I,N,9,6, ,P,P,M,U }
         @stackheader9{ H,S,I,O, ,P,P,M,U }
      @endrow
      @startrow
       @cell{ Diamond }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell         
         @emptycell         
         @cell{ X }
         @emptycell         
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell         
         @emptycell         
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
       @cell{ X-Series }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable

*/
    /** @defgroup VI_Enums VI API Support Enums
    @{
    @ingroup VIAPIs
    @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS, EnumM, EnumM1D, and EnumS1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #VI_CONNECT_MODE values to the my_mode argument.

    @code
IntS MyRoutine(VIConnectModeM my_mode)
{
    
    @endcode
*/


// VI parameter enums for user APIs.
    enum VI_CONFIG_MODE
    {
        VI_CONFIG_PULSED,            /**< Configuration is for a pulsed force current */
        VI_CONFIG_CONTINUOUS         /**< Configuration is for a continuous force current */
    };

    enum VI_CONNECT_MODE
    {
        VI_MODE_LOCAL,             /**< Local sense */
        VI_MODE_REMOTE,            /**< Remote sense */
        VI_MODE_REMOTE_HIZ,        /**< High-impedance remote sense */
        VI_MODE_VM,                /**< Voltmeter on the remote sense lines */
        VI_MODE_THROUGH            /**< Close both sense and force loop relays for HDVI only */
    };

    enum VI_GATE_STATE
    {
        VI_GATE_ON,                /**< Gate on */
        VI_GATE_OFF_LOZ,           /**< Gate off, low-impedance mode */
        VI_GATE_OFF_HIZ            /**< Gate off, high-impedance mode */
    };

    enum VI_MEASURE_TYPE
    {
        VI_MEASURE_I,              /**< Measure current. */
        VI_MEASURE_V,              /**< Measure voltage. */
        VI_MEASURE_VDIFF,          /**< Measure diffential voltage. */
        VI_MEASURE_V_I,            /**< Measure voltage and current. */
        VI_MEASURE_RAIL_MAX,       /**< Measure high rail voltage. */
        VI_MEASURE_RAIL_MIN,       /**< Measure high low voltage. */
        VI_MEASURE_MS_HS,          /**< Measure MS-HS difference. */
        VI_MEASURE_MS_LS,          /**< Measure MS-LS difference. */
        VI_MEASURE_VCHARGE,        /**< Measure charge voltage. */
        VI_MEASURE_GROUND,         /**< Measure ground. */
        VI_MEASURE_THEVENIN,       /**< Measure thevenin equivalent voltage. */
        VI_MEASURE_MS_DIFF,        /**< Measure HS-LS difference. */
        VI_MEASURE_UNDEFINED       ///< no definition
    };



    //--------------------------------------------------------------------------
    // Temporary for now
    typedef EnumS<VI_CONFIG_MODE>                VIConfigModeS;
    typedef EnumM<VI_CONFIG_MODE>                VIConfigModeM;
    typedef EnumS1D<VI_CONFIG_MODE>              VIConfigModeS1D;
    typedef EnumM1D<VI_CONFIG_MODE>              VIConfigModeM1D;

    typedef EnumS<VI_CONNECT_MODE>          VIConnectModeS;
    typedef EnumM<VI_CONNECT_MODE>          VIConnectModeM;
    typedef EnumM1D<VI_CONNECT_MODE>        VIConnectModeM1D;

    typedef EnumS<VI_GATE_STATE>            VIGateStateS;
    typedef EnumM<VI_GATE_STATE>            VIGateStateM;
    typedef EnumM1D<VI_GATE_STATE>          VIGateStateM1D;

    typedef EnumS<VI_MEASURE_TYPE>          VIMeasureTypeS;
    typedef EnumM<VI_MEASURE_TYPE>          VIMeasureTypeM;
    typedef EnumM1D<VI_MEASURE_TYPE>        VIMeasureTypeM1D;

  /** @} */
  /** @} */

/** @brief Class for the @ref VIAPIs "VI.*" API calls */
class UTL_VI
{
/** @addtogroup VIAPIs
@{
@ingroup Drivers
*/
public:
    /** @defgroup VI_Initialize Initialization
    @{
    @ingroup VIAPIs
    */
    /**
    @par Synopsis
    void VI.Initialize (Pins);
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheader12{ V,I,1,6, ,&, ,V,I,1,6,B }
         @stackheader3{ O,V,I }
         @stackheader5{ H,C,O,V,I }
         @stackheader4{ P,P,V,I }
         @stackheader4{ H,V,V,I }
         @stackheader4{ V,S,1,K }
         @stackheader3{ F,C,S }
         @stackheader4{ Q,F,V,I }
         @stackheader5{ D,P,S,1,6 }
         @stackheader4{ H,D,V,I }
         @stackheader5{ V,I,S,1,6 }
         @stackheader7{ M,W, ,P,P,M,U }
         @stackheader8{ F,X,1, ,P,P,M,U }
         @stackheader10{ F,X,-,H,V, ,P,P,M,U }
         @stackheader16{ F,X,2, ,&, ,F,X,-,H,S, ,P,P,M,U }
         @stackheader11{ D,P,I,N,9,6, ,P,P,M,U }
         @stackheader9{ H,S,I,O, ,P,P,M,U }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ VI or digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @note
    Instrument initialization may use hardware reset commands that
    effect the whole board. They may act on the specified pins only or
    the whole board. Initialize() is not intended for use in
    production programs. Initialize() statements are intended to help
    debug issues when an instrument is not responding as
    expected.                  

    @par Description
    
    This statement initializes the VI setup with the default values
    as follows.
               
    - Configuration - independent
    - Rails range - minimum, balanced
    - Gate time - 0sec
    - Trigger connection - disconnected 
    - Voltage and current clamps - maximum open
    - Force value - 0A or 0V (if there is no force current capability)
    in the minimum range 
    - Bandwidth - as specified in Package Tool; minimum overshoot
    otherwise
    - Load capacitance - as specified in Package Tool; 0F otherwise
    - Ammeter compensation - disconnected
    - Ripple gain (if applicable) - maximum
    - Measure range - maximum open
    - Number of measure samples - 1
    - Inter-sample measure delay - 0sec
    - Invalid measure value - 2<sup>33</sup>
    - Alarm status - cleared
    - MeasureDelay - minimum constraint value.

    This is the condition of the VI instruments upon program load,
    after each program run, and upon system reset.
    This statement does not delete the loaded waveforms.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups\, or combinations\, of the following
         tester resources: VI16\, VI16B\, OVI\, HCOVI\, PPVI\, HVVI\, VS1K\, FCS\,
         QFVI\, DPS16\, HDVI\, VIS16\, AWGMW\, DIGMW\, FX1\, FX-HV\,
         FX2\, FX-HS\, DPIN96\, HSIO. }
      @endrow
    @endtable
              
    @note X-Series Exceptions - The X-Series OVI, VI16, and VI16B initialize to 
        - Current range 500uA
        - Voltage range 16V

    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples
    @code
    VI.Initialize (MyPins);
    @endcode
    @par See Also
    InitializeMeasure() - Initializes the measure setup for the specified pins.
    */
    static  void    Initialize          (const PinML& Pins);
    /** @} */

    // Config
    /** @defgroup VI_Config Configuration
    @ingroup VIAPIs
    @{ */
    /**
    @par Synopsis
    void VI.SetConfig (Pins, MaxV, MaxI, ConfigMode);
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheader12{ V,I,1,6, ,&, ,V,I,1,6,B }
         @stackheader3{ O,V,I }
         @stackheader5{ H,C,O,V,I }
         @stackheader4{ P,P,V,I }
         @stackheader4{ H,V,V,I }
         @stackheader4{ V,S,1,K }
         @stackheader3{ F,C,S }
         @stackheader4{ Q,F,V,I }
         @stackheader5{ D,P,S,1,6 }
         @stackheader4{ H,D,V,I }
         @stackheader5{ V,I,S,1,6 }
         @stackheader7{ M,W, ,P,P,M,U }
         @stackheader8{ F,X,1, ,P,P,M,U }
         @stackheader10{ F,X,-,H,V, ,P,P,M,U }
         @stackheader16{ F,X,2, ,&, ,F,X,-,H,S, ,P,P,M,U }
         @stackheader11{ D,P,I,N,9,6, ,P,P,M,U }
         @stackheader9{ H,S,I,O, ,P,P,M,U }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ VI\, digital\, or Serdes pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM MaxV }
         @cell{ I }
         @cell{ Maximum desired voltage  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
      @endrow
      @startrow
         @cell{ FloatM MaxI }
         @cell{ I }
         @cell{ Maximum desired current }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
      @endrow
      @startrow
         @cell{ VIConfigModeM ConfigMode }
         @cell{ I }
         @stackcell2{ #VI_CONFIG_PULSED, #VI_CONFIG_CONTINUOUS }
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @cell{   }
         @stackcell2{ *,X}
         @stackcell2{ X,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
         @stackcell2{ *,X}
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description
    This statement configures the selected pins to support the specified
    voltage and current in the given mode, grouping them with additional VI
    channels in parallel and/or serial mode if supported by the hardware.

    @par
    Each pin and site will be configured independently, i.e. other
    VI resources unspecified in this statement will be used to make the required
    voltage and current. The passed tester resources must be the designated master
    channels (the channel with the smallest number of each such group), which
    should be used to identify the group in the consecutive API calls.

    @par
    Simple application methods exist for parallelizing VIs that do not support this by design. For force current mode the channels can be tied
    together and the user needs to divide the current among them. For force voltage
    mode all channels except one have to be in force current mode and the user
    should be careful of not taking an excessive current in the force voltage
    channel. 

    @par
    Note that if the ConfigMode is not specified, pulsed mode is
    selected by default (it is less restrictive - for example, one QFVI channel can
    support up to 5A in a pulsed mode, but only 1.5A in continuous mode). Note that
    if continuous mode is selected by the user, QFVI may switch to the voltage
    supply mode. Please refer to QFVI hardware specifications for voltage supply
    mode limitations. 

    @par
    For Diamond power supplies the configuration is based on the
    maximum current specified in the pin type object associated with the pin and
    cannot be changed with this statement on the fly.
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups\, or combinations\, of the following
         tester resources: VI16\, VI16B\, OVI\, HCOVI\, PPVI\, HVVI\,
         FCS\, QFVI\, DPS16\, HDVI\, VIS16\, AWGMW\, DIGMW\, FX-HV\,
         FX1\, FX2\, FX-HS\, DPIN96\, HSIO. }
         @endrow
      @startrow
         @cell{ MaxV }
         @cell{ FloatM }
         @cell{ Maximum voltage that needs to be supported by the pin }
      @endrow
      @startrow
         @cell{ MaxI }
         @cell{ FloatM }
         @cell{ Maximum current that needs to be supported by the pin }
      @endrow
      @startrow
         @cell{ ConfigMode }
         @cell{ VI_CONFIG_SPEC }
         @startcell
            Requested configuration         
            - #VI_CONFIG_PULSED indicates that the pin doesn't need to supply the specified current continuously.
            - #VI_CONFIG_CONTINUOUS indicates that the pin does need to supply the specified current continuously.
         @endcell
      @endrow
    @endtable

    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is not valid for the
    specified pins.
    @par Examples
    @code
    VI.SetConfig (MyPins, 60V, 10A);
    @endcode
    @par See Also

    <i>GetConfigV() - </i>Retrieves the maximum configured voltage for a pin.

    <i>GetConfigI() - </i>Retrieves the maximum configured current for a pin.

    <i>GetConfigMode() - </i>Retrieves the configuration mode for a pin.
    */
    static  void        SetConfig       (const PinML& Pins, const FloatM& MaxV, const FloatM& MaxI, const VIConfigModeM& Config);
    /** @copydoc SetConfig() */
    static  void        SetConfig       (const PinML& Pins, const FloatM& MaxV, const FloatM& MaxI);

    /**
    @par Synopsis
    void VI.SetConfigIndependent(Pins);
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheader12{ V,I,1,6, ,&, ,V,I,1,6,B }
         @stackheader3{ O,V,I }
         @stackheader5{ H,C,O,V,I }
         @stackheader4{ P,P,V,I }
         @stackheader4{ H,V,V,I }
         @stackheader4{ V,S,1,K }
         @stackheader3{ F,C,S }
         @stackheader4{ Q,F,V,I }
         @stackheader5{ D,P,S,1,6 }
         @stackheader4{ H,D,V,I }
         @stackheader5{ V,I,S,1,6 }
         @stackheader7{ M,W, ,P,P,M,U }
         @stackheader8{ F,X,1, ,P,P,M,U }
         @stackheader10{ F,X,-,H,V, ,P,P,M,U }
         @stackheader16{ F,X,2, ,&, ,F,X,-,H,S, ,P,P,M,U }
         @stackheader11{ D,P,I,N,9,6, ,P,P,M,U }
         @stackheader9{ H,S,I,O, ,P,P,M,U }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ VI\, digital\, or Serdes pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description
    This statement breaks apart groups of tester resources
    previously ganged with the SetConfig statement. 

    @par
    For Diamond power supplies the configuration is based on the
    maximum current specified in the pin type object associated with the pin and
    cannot be changed with this statement on the fly.
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
        @cell{ Pins\, pin groups\, or combinations\, of the following
        tester resources: VI16\, VI16B\, OVI\, HCOVI\, PPVI\, HVVI\,
        FCS\, QFVI\, DPS16\, HDVI\, VIS16\, AWGMW\, DIGMW\, FX-HV\,
        FX1\, FX2\, FX-HS\, DPIN96\, HSIO. }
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
    VI.SetConfig (MyPins, 60V, 10A);
    VI.SetConfigIndependent (MyPins);
    @endcode
    @par See Also

    <i>SetConfig() - </i>Configures a group of tester resources for desired
    voltage and current.
    */
    static  void        SetConfigIndependent       (const PinML& Pins);
    /**
    @par Synopsis
    Type = VI.GetMeasureType (Pins);
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheader12{ V,I,1,6, ,&, ,V,I,1,6,B }
         @stackheader3{ O,V,I }
         @stackheader5{ H,C,O,V,I }
         @stackheader4{ P,P,V,I }
         @stackheader4{ H,V,V,I }
         @stackheader4{ V,S,1,K }
         @stackheader3{ F,C,S }
         @stackheader4{ Q,F,V,I }
         @stackheader5{ D,P,S,1,6 }
         @stackheader4{ H,D,V,I }
         @stackheader5{ V,I,S,1,6 }
         @stackheader7{ M,W, ,P,P,M,U }
         @stackheader8{ F,X,1, ,P,P,M,U }
         @stackheader10{ F,X,-,H,V, ,P,P,M,U }
         @stackheader16{ F,X,2, ,&, ,F,X,-,H,S, ,P,P,M,U }
         @stackheader11{ D,P,I,N,9,6, ,P,P,M,U }
         @stackheader9{ H,S,I,O, ,P,P,M,U }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ VI or digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Return }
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
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ VIMeasureTypeM1D  }
         @cell{ O }
         @stackcell13{ #VI_MEASURE_UNDEFINED, #VI_MEASURE_V, #VI_MEASURE_VDIFF,
                      #VI_MEASURE_I, #VI_MEASURE_RAIL_MAX, #VI_MEASURE_RAIL_MIN, 
                      #VI_MEASURE_MS_HS, #VI_MEASURE_MS_LS, #VI_MEASURE_MS_DIFF, #VI_MEASURE_VCHARGE,
                      #VI_MEASURE_V_I, #VI_MEASURE_GROUND, #VI_MEASURE_THEVENIN }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell8{ X,X,X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell13{ X,X,X,X, , ,X,X,X, ,X,X,X}
         @stackcell10{ X, , , , , , , , ,X }
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell8{ X,X,X,X, , , , }
         @stackcell9{ X,X,X,X, , , , , }
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
      @endrow
    @endtable

    @par Description
    This statement returns the last measure type. 
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups\, or combinations\, of the following tester resources: VI16\, VI16B\, OVI\, HCOVI\, PPVI\, HVVI\, VS1K\, FCS\, QFVI\, DPS16\, HDVI\, VIS16\, AWGMW\, DIGMW\, FX1\, FX-HV\, FX2\, FX-HS\, DPIN96\, HSIO. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_TYPE_SPEC }
         @startcell
            A measure type.
            - #VI_MEASURE_V indicates a voltage measurement through the sense circuit.
            - #VI_MEASURE_I indicates a current measurement.
            - #VI_MEASURE_V_I indicates a simultaneous voltage and current measurement.
            - #VI_MEASURE_VDIFF indicates a differential measurement.
            - #VI_MEASURE_RAIL_MAX indicates a voltage measurement of the high rail.
            - #VI_MEASURE_RAIL_MIN indicates a voltage measurement of the low rail.
            - #VI_MEASURE_MS_HS indicates a voltage measurement on the measure sense path with respect to the high sense line. For VIS16 both #VI_MEASURE_V and #VI_MEASURE_MS_HS return the measure sense voltage if the measure sense is connected.
            - #VI_MEASURE_MS_LS indicates a voltage measurement on the measure sense path with respect to the low sense line.
            - #VI_MEASURE_MS_DIFF indicates a voltage measurement between the measure sense high and low paths
            - #VI_MEASURE_VCHARGE indicates a voltage measurement of the pulse capacitor charge.
            - #VI_MEASURE_GROUND specifies a voltage measurement of the ground
            - #VI_MEASURE_THEVENIN specifies a voltage measurement of the thevenin equivalent
            - #VI_MEASURE_UNDEFINED indicates that no measurement has been performed yet.
         @endcell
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
    VIMeasureTypeM1D Type = VI.GetMeasureType (MyPins);
    @endcode
    @par See Also

    <i>StartMeasure() - </i>A composite measure statement.

    */
    static  VIMeasureTypeM   GetMeasureType (const PinM& Pin);
    /** @copydoc GetMeasureType() */
	static  VIMeasureTypeM1D GetMeasureType (const PinML& Pins);


    /** @} */
    /** @} */

    UTL_VI( void );
    ~UTL_VI();

	
	friend class UTL_VIDIAG;

	//this is used to return the ref Pin to the user.  Its written in the differential measure function.
	 static const PinML& GetCurrentRefPins()  {return CurrentRefPins; }

private:

	 static void SetCurrentRefPins( const PinML& refPins) {    CurrentRefPins =  refPins;   } 
	 static PinML CurrentRefPins;
};//class UTL_VI
extern  UTL_VI VI;      /**< Instantiated class for the @ref VIAPIs "VI.*" API calls */

}   // namespace UTL

