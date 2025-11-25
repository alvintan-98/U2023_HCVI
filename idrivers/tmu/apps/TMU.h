//------------------------------------------------------------------------------------------------------------------------------------
// TMU.h		TMU APPS DRIVER
//------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic Time Measurement Unit (TMU) instrument driver defines the APIs for all of the TMU physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all TMU functions, and have the physical
// drivers ignore APIs that they cannot support.
// This module implements a set of TMU properties that represent atomic parameters to a TMU instrument,
// and a set of APIs that breakdown a users function into property values.  The physical driver then builds
// hardware manipulation APIs from the properties.
// This scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
//
// IMPLEMENTATION:
// Data classes:
// TMU_PR is the set of TMU properties.
// TMU parameter enums which work with the generic APIs.
// UTL_TMU class contains the API for Unison users.
//
// KRL 01-Aug-09  Added xseries and diamond support
// PMM 31-Mar-08
//------------------------------------------------------------------------------------------------------------------------------------

#ifndef		TMU_APPS_DRVR_H
#define		TMU_APPS_DRVR_H

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"

namespace UTL
{
/** @file
@brief Defines @ref TMUAPIs "TMU.*" driver API calls */
/** @defgroup TMUAPIs TMU
@{
@ingroup Drivers

@par TMU APIs

These commands are used for all of the system time measurement units.

@anchor TMUsupport
@par Supported Platforms and TMU Instruments

There are TMU APIs defined in the Unison language for several instruments, for
use in the Diamond<sub>X</sub>, DxV and X-Series test systems. Not all of them
are fully supported in this release. The following table gives the
supported hardware.

    @starttable
      @startrow
         @header{ TMU Instruments }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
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
       @cell{ DxV }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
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
       @cell{ X-Series }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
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

*/
    /** @defgroup TMU_enums TMU Support Enumerations
    @{
    @ingroup TMUAPIs
    @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.

    @par Enum Typedefs

    The typedefs supply ready-made EnumS, EnumM, and EnumM1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #TMU_MEASURE_MODE values to the my_mode argument.

    @code
IntS MyRoutine(TMUMeasureModeM my_mode)
{
    // user code
}

    @endcode
    */
    enum TMU_CONNECT_PATH
    {
        TMU_DIRECT_TO_DUT,    ///< direct path connected
        TMU_BUFFERED_TO_DUT,  ///< buffered path connected
        TMU_DIGITAL_TO_DUT,   ///< digital path connected
        TMU_DISCONNECTED      ///< used for get statement only
    };

    enum TMU_FILTER_TYPE
    {
        TMU_FILTER_BYPASS,         ///< no filter selection (direct path)
        TMU_FILTER_LOW_PASS,       ///< low-pass filter selection based on the filter frequency
        TMU_FILTER_NOISE_REJECT    ///< noice rejection filter selection based on the filter frequency
    };

    enum TMU_CMP_STATE
    {
		TMU_CMP_STATE_LOW,  ///< the input signal is below both the Voh/Vol or Ioh/Iol levels, depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
		TMU_CMP_STATE_HIGH, ///< the input signal is above both the Voh/Vol or Ioh/Iol levels, depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
		TMU_CMP_STATE_FLOAT ///< the input signal is above the Vol or Iol level and below the Voh or Ioh level, depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
    };

    enum TMU_CMP_TYPE
    {
		TMU_CMP_VOLTAGE,
		TMU_CMP_CURRENT
    };

    enum TMU_MEASURE_MODE    /** TMU is set up for this mode of measurement */
    {
        TMU_MEASURE_VOLTAGE,
        TMU_MEASURE_CURRENT,
        TMU_MEASURE_SE,                 ///< Single ended measurement mode
        TMU_MEASURE_DIFF                ///< Differential measurement mode
    };

    enum TMU_WAVEFORM_TYPE
    {
        TMU_WAVEFORM_REPETITIVE,        ///< Repetitive waveform
        TMU_WAVEFORM_SINGLE_SHOT        ///< Non-repetitive waveform
    };

    enum TMU_TRIGGER_TYPE
    {
		TMU_TRIGGER_IMMEDIATE,
		TMU_TRIGGER_ON_PIN,     ///< The trigger is connected to an instrument pin
		TMU_TRIGGER_ON_SYNCREF  ///< The trigger is connected to a Sync Reference
    };

    enum TMU_COMPARATOR
    {
        TMU_CMP_HIGH,                   ///< Use high voltage comparator (VOH) or high current comparator (IOH), depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
        TMU_CMP_LOW,                    ///< Use low voltage comparator (VOL) or low current comparator (IOL), depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
        TMU_CMP_MID,                    ///< Use mid voltage comparator (VMID)
        TMU_CMP_REF_PIN,                ///< Use reference pin comparator for propagation delay
        TMU_CMP_REF_PIN_MASK            ///< Do not use reference pin comparator for propagation delay, use capture start
    };

    enum TMU_EDGE_TYPE
    {
        TMU_RISING_EDGE,
        TMU_FALLING_EDGE
    };

    enum TMU_MEASURE_TYPE   /** TMU is set up for this type of measurement */
    {
        TMU_MEASURE_FREQUENCY,         ///< Measure frequency of the signal
        TMU_MEASURE_DUTY_CYCLE,        ///< Measure duty-cycle of the signal
        TMU_MEASURE_PERIOD,            ///< Measure period of the signal
        TMU_MEASURE_DELAY,             ///< Measure propagation delay of the signal
        TMU_MEASURE_RISE_TIME,         ///< Measure rise-time of the signal
        TMU_MEASURE_FALL_TIME,         ///< Measure fall-time of the signal
        TMU_MEASURE_DIGITIZED,         ///< Measure digitized event timing of the signal
        TMU_MEASURE_PULSE_WIDTH,       ///< Measure pulse-width of the signal
        TMU_MEASURE_FREQUENCY_COUNTER  ///< Measure the signal frequency using counter
    };

    enum TMU_DELAY_DIRECTION   /** Direction of the TMU delay measurement */
    {
        TMU_DELAY_INPUT_TO_INPUT,      ///< Delay measurement direction is between DUT Input to DUT Input
        TMU_DELAY_INPUT_TO_OUTPUT,     ///< Delay measurement direction is between DUT Input to DUT Output
        TMU_DELAY_OUTPUT_TO_INPUT,     ///< Delay measurement direction is between DUT Output to DUT Input
        TMU_DELAY_OUTPUT_TO_OUTPUT,    ///< Delay measurement direction is between DUT Output to DUT Output
        TMU_DELAY_REF_TO_INPUT,        ///< Delay measurement direction is from REFERENCE Input to DUT Input
        TMU_DELAY_REF_TO_OUTPUT        ///< Delay measurement direction is from REFERENCE Input to DUT Output
    };

    enum TMU_DIGITIZE_MODE
    {
        TMU_DIGITIZE_ABSOLUTE,   ///< measurements returned reflect the total elapsed time since the first event.
        TMU_DIGITIZE_RELATIVE    ///< measurements returned reflect the elapsed time since the previous event.
    };

    enum TMU_MUX_MODE
    {
        TMU_NON_MUXED,
        TMU_DUAL_MUXED
    };

    enum TMU_TRIGGER_MODE
    {
        TMU_TRIGGER_NOW,            ///< Trigger immediately.
        TMU_TRIGGER_START           ///< Start upon trigger.
    };

    enum TMU_STATUS
    {
        TMU_STATUS_IDLE,        ///< TMU is not measuring and there is no error condition
        TMU_STATUS_BUSY,        ///< TMU is either armed or making a measurement
        TMU_STATUS_MEASURING,   ///< TMU trigger has occurred and a measurement is being made
        TMU_STATUS_OVERFLOW     ///< set if the last measurement had an overflow
    };

    struct TMUStatStruct      /** TMU measurement statistics */
    {
        FloatM1D    Max;         ///< Maximum value in sample set
        FloatM1D    Min;         ///< Minimum value in sample set
        FloatM1D    StandDev;    ///< Standard deviation of all values in sample set
        UnsignedM1D EventCount;  ///< Count of samples in sample set

        TMUStatStruct& operator=(const TMUStatStruct& other)
        {
            Max = other.Max;
            Min = other.Min;
            StandDev = other.StandDev;
            EventCount = other.EventCount;
            return *this;
        }

        TMUStatStruct () {}

        TMUStatStruct (const TMUStatStruct& other)
        {(*this) = other;}

        void Resize (unsigned pin_count)
        {
            if (pin_count > (unsigned) Max.GetSize())
            {
                Max.Resize        (pin_count, SV_CONTENT_LOSE);
                Min.Resize        (pin_count, SV_CONTENT_LOSE);
                StandDev.Resize   (pin_count, SV_CONTENT_LOSE);
                EventCount.Resize (pin_count, SV_CONTENT_LOSE);
            }
        }
    };

    struct TMULevelStruct      /** TMU level setup struct */
    {
        FloatM1D    Voh;         ///< Voltage Output High
        FloatM1D    Vmid;        ///< Voltage Output Mid
        FloatM1D    Vol;         ///< Voltage Output Low

        /// Default constructor
        TMULevelStruct();
        /// Constructor for creating common level setup values
        TMULevelStruct(const UnsignedS& NumPins, const FloatM& voh, const FloatM& vmid, const FloatM& vol);
        /// Constructor for creating per-pin level setup values
        TMULevelStruct(const FloatM1D& voh, const FloatM1D& vmid, const FloatM1D& vol);
    };

    enum TMU_CONSTR         /**  TMU hardware constraints */
    {
        TMU_CONSTR_VOH,
        TMU_CONSTR_VOL,
        TMU_CONSTR_VOH_HYST,
        TMU_CONSTR_VOL_HYST,
        TMU_CONSTR_VTRIG,
        TMU_CONSTR_VTRIG_HYST,
        TMU_CONSTR_IOH,
        TMU_CONSTR_IOL,
        TMU_CONSTR_IOH_HYST,
        TMU_CONSTR_IOL_HYST,
        TMU_CONSTR_RANGE_VMAX,
        TMU_CONSTR_RANGE_VMIN,
        TMU_CONSTR_RANGE_IMAX,
        TMU_CONSTR_RANGE_IMIN,
        TMU_CONSTR_FILTER_FREQUENCY,
        TMU_CONSTR_MEASURE_SAMPLES,
        TMU_CONSTR_PRESCALER_DIVIDER,
        TMU_CONSTR_VMID,                          ///< Mid voltage constraint (FloatS1D)
        TMU_CONSTR_MEASURE_WAVEFORM_COUNT,        ///< Measure waveform count constraint (UnsignedS1D)
        // @cond INTERNAL
        TMU_CONSTR_NUM_TMU_PROPS
        // @endcond
    };

    typedef EnumS<TMU_CONNECT_PATH>       TMUConnectPathS;
    typedef EnumM<TMU_CONNECT_PATH>       TMUConnectPathM;
    typedef EnumM1D<TMU_CONNECT_PATH>     TMUConnectPathM1D;

    typedef EnumS<TMU_FILTER_TYPE>        TMUFilterTypeS;
    typedef EnumM<TMU_FILTER_TYPE>        TMUFilterTypeM;
    typedef EnumM1D<TMU_FILTER_TYPE>      TMUFilterTypeM1D;

    typedef EnumS<TMU_CMP_STATE>          TMUCMPStateS;
    typedef EnumM<TMU_CMP_STATE>          TMUCMPStateM;
    typedef EnumM1D<TMU_CMP_STATE>        TMUCMPStateM1D;

    typedef EnumS<TMU_EDGE_TYPE>          TMUEdgeTypeS;
    typedef EnumM<TMU_EDGE_TYPE>          TMUEdgeTypeM;
    typedef EnumM1D<TMU_EDGE_TYPE>        TMUEdgeTypeM1D;

    typedef EnumS<TMU_CMP_TYPE>           TMUCMPTypeS;
    typedef EnumM<TMU_CMP_TYPE>           TMUCMPTypeM;
    typedef EnumM1D<TMU_CMP_TYPE>         TMUCMPTypeM1D;

    typedef EnumS<TMU_MEASURE_MODE>       TMUMeasureModeS;
    typedef EnumM<TMU_MEASURE_MODE>       TMUMeasureModeM;
    typedef EnumM1D<TMU_MEASURE_MODE>     TMUMeasureModeM1D;

    typedef EnumS<TMU_WAVEFORM_TYPE>      TMUWaveformTypeS;
    typedef EnumM<TMU_WAVEFORM_TYPE>      TMUWaveformTypeM;
    typedef EnumM1D<TMU_WAVEFORM_TYPE>    TMUWaveformTypeM1D;

    typedef EnumS<TMU_TRIGGER_TYPE>       TMUTriggerTypeS;
    typedef EnumM<TMU_TRIGGER_TYPE>       TMUTriggerTypeM;
    typedef EnumM1D<TMU_TRIGGER_TYPE>     TMUTriggerTypeM1D;

    typedef EnumS<TMU_COMPARATOR>         TMUComparatorS;
    typedef EnumM<TMU_COMPARATOR>         TMUComparatorM;
    typedef EnumM1D<TMU_COMPARATOR>       TMUComparatorM1D;

    typedef EnumS<TMU_MEASURE_TYPE>       TMUMeasureTypeS;
    typedef EnumM<TMU_MEASURE_TYPE>       TMUMeasureTypeM;
    typedef EnumM1D<TMU_MEASURE_TYPE>     TMUMeasureTypeM1D;

    typedef EnumS<TMU_DELAY_DIRECTION>    TMUDelayDirectionS;
    typedef EnumM<TMU_DELAY_DIRECTION>    TMUDelayDirectionM;
    typedef EnumM1D<TMU_DELAY_DIRECTION>  TMUDelayDirectionM1D;

    typedef EnumS<TMU_DIGITIZE_MODE>      TMUDigitizeModeS;
    typedef EnumM<TMU_DIGITIZE_MODE>      TMUDigitizeModeM;
    typedef EnumM1D<TMU_DIGITIZE_MODE>    TMUDigitizeModeM1D;

    typedef EnumS<TMU_MUX_MODE>           TMUMuxModeS;
    typedef EnumM<TMU_MUX_MODE>           TMUMuxModeM;
    typedef EnumM1D<TMU_MUX_MODE>         TMUMuxModeM1D;

    typedef EnumS<TMU_TRIGGER_MODE>       TMUTriggerModeS;
    typedef EnumM<TMU_TRIGGER_MODE>       TMUTriggerModeM;
    typedef EnumM1D<TMU_TRIGGER_MODE>     TMUTriggerModeM1D;

    typedef EnumS<TMU_STATUS>             TMUStatusS;
    typedef EnumM<TMU_STATUS>             TMUStatusM;
    typedef EnumM1D<TMU_STATUS>           TMUStatusM1D;

    /** @} TMU_enums */
    /** @} TMU */

/** @brief Class for @ref TMUAPIs "TMU.*" driver API calls */
class UTL_TMU
{
public:
//	UTL_TMU( void );
//	~UTL_TMU();
/** @addtogroup TMUAPIs
@{
@ingroup Drivers
*/

    /** @defgroup TMU_connect TMU Connections
    @{
    @ingroup TMUAPIs
    */
    // 1. CONNECT
    /**
    @par Synopsis

    - TMU.Connect (Pins, Path);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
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
         @cell{ #TMUConnectPathS Path }
         @cell{ I }
         @stackcell3{ #TMU_DIRECT_TO_DUT, #TMU_BUFFERED_TO_DUT, #TMU_DIGITAL_TO_DUT }
         @stackcell3{ X,X, }
         @stackcell3{ X,X, }
         @stackcell3{ X,X, }
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell3{ X, , }
         @stackcell3{  , ,X}
      @endrow
    @endtable

    @par Description

    This statement specifies the connection path.

    @note For QTMP and ATMP<sub>x</sub>, the Connect must be performed after SetFilter() and SetRange() setups.

    <br>
    @note For GX1<sub>x</sub>, TMU measurements use the TMU sampling
    path, and doing so takes over the fail path. So while the pin TMU is
    connected, that pin will fail functional tests unless it is masked
    from receiving any functional fails.
    The Disconnect() removes the pin from TMU sampling mode and
    reverts back to the functional pass/fail path. The Connect must be
    performed when the pattern sub-system is not busy.

    <br>
    @note For PD3<sub>x</sub>, the Connect must be
    performed when the pattern sub-system is not busy.

    <br>
    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which are in conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Path }
         @cell{ #TMU_CONNECT_PATH }
         @cell{
                - #TMU_DIRECT_TO_DUT - Indicates that the direct
                path is selected.
                - #TMU_BUFFERED_TO_DUT - indicates
                that buffered path is selected.
                - #TMU_DIGITAL_TO_DUT  - indicates
                that digital path is selected. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.Connect (MyPins, TMU_DIRECT_TO_DUT);
    @endcode

    @par See Also

    - Disconnect() - Disconnects the TMU.
    */
    static  void    Connect         (const PinM&  pin,   const TMUConnectPathS&  path);
    /** See @ref Connect() */
    static  void    Connect         (const PinML& pins,  const TMUConnectPathS&  path);
    /**
    @par Synopsis

    - TMU.Disconnect (Pins, bool instrToMatrix = false);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ bool instrToMatrix }
         @cell{ I }
         @stackcell2{ true, false }
         @stackcell2{  ,X }
         @stackcell2{ X,X }
         @stackcell2{  ,X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ *,* }
         @emptycell
         @stackcell2{ X,X }
         @emptycell
      @endrow
    @endtable * - Not supported but will not fault.

    @par Description

    This statement disconnects the TMU from the operation of the pins.

    @note For GX1<sub>x</sub> and PD3<sub>x</sub>, the Disconnect must be performed when the pattern sub-system is not busy.

    @note For GX1<sub>x</sub>, TMU measurements use the TMU sampling
    path, and doing so takes over the fail path. So while the pin TMU is
    connected, that pin will fail functional pattern tests unless it is masked
    from receiving any functional fails.
    The Disconnect() removes the pin from TMU sampling mode and
    reverts back to the functional pass/fail path.

    <br>
    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which are in conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
        @cell{ instrToMatrix }
        @emptycell
        @startcell
          Applicable to @ref MATRIXsupport "MATRIX capable instruments".
          - true: Disconnect instrument from MATRIX without changing MATRIX-DUT connections.
          - false (default): Fully disconnect instrument channel from DUT.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.Disconnect (MyPins);
    @endcode

    @par See Also
    - Connect() - Connects the TMU.
    */
    static  void    Disconnect      (const PinML& pins, bool instrToMatrix );
    /** See @ref Disconnect() */
    static  void    Disconnect      (const PinM&  pin, bool instrToMatrix );
    /** See @ref Disconnect() with instrToMatrix=false */
    static  void    Disconnect      (const PinML& pins);
    /** See @ref Disconnect() with instrToMatrix=false */
    static  void    Disconnect      (const PinM&  pin );

    /**
    @par Synopsis

    - Path = TMU.GetConnectPath (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUConnectPathM1D Path }
         @cell{ O }
         @stackcell4{ #TMU_DIRECT_TO_DUT, #TMU_BUFFERED_TO_DUT, #TMU_DIGITAL_TO_DUT, #TMU_DISCONNECTED }
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell4{ X,X, ,X}
         @stackcell4{  , ,X,X}
         @stackcell4{  , ,X,X}
         @stackcell4{  , ,X,X}
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @stackcell4{ X, , ,X}
         @stackcell4{  , ,X,X}
      @endrow
    @endtable

    @par Description

    This statement returns the current signal path.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_CONNECT_PATH }
         @cell{
              - #TMU_DIRECT_TO_DUT - Indicates that the direct path is selected.
              - #TMU_BUFFERED_TO_DUT - indicates that buffered path is selected.
              - #TMU_DIGITAL_TO_DUT  - indicates that digital path is selected.
              - #TMU_DISCONNECTED - indicates that the path is disconnected. Used for the GetConnectPath statement. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUConnectPathM1D Path = TMU.GetConnectPath (MyPins);
    @endcode

    @par See Also

    -  Connect() - Connects the TMU.
    */
    static TMUConnectPathM    GetConnectPath(const PinM&   pin);
    /** See @ref GetConnectPath() */
    static TMUConnectPathM1D  GetConnectPath(const PinML&  pins);

    /**
    @par Synopsis

    - TMU.SetRange (Pins, Max, Min, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Max }
         @cell{ I }
         @cell{ Maximum voltage or current to be used with TMu operations, depending on whether the measure mode is #TMU_MEASURE_VOLTAGE or #TMU_MEASURE_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Min }
         @cell{ I }
         @cell{ Minimum voltage or current to be used with TMU operations, depending on whether the measure mode is #TMU_MEASURE_VOLTAGE or #TMU_MEASURE_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUMeasureModeM1D Mode }
         @cell{ I }
         @stackcell2{ #TMU_MEASURE_VOLTAGE, #TMU_MEASURE_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement sets the TMU operational range for the given pins. For buffered
    path connections, the min and max are used to select which of
    two hardware attenuators to use. The min and max are used as
    lower and upper bounds to the settings of the comparator levels
    as set by the levels statements. The Min value must be less than the Max value.

    @note For QTMP, ATMP<sub>x</sub> and FXTMP the allowed values for the min and max clauses are in the range of -15V to +100V.

    <br>
    @note For VIS16 and VI1<sub>x</sub>, with #TMU_MEASURE_VOLTAGE mode, the allowed values for the min and max clauses are in the range of -60V to +60V subject to the current value in effect via the VI instrument. With #TMU_MEASURE_CURRENT mode, the allowed values for the min and max clauses are in the range of -300mA to 300mA times the number of channels ganged together subject to the voltage value in effect via the VI instrument.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Max }
         @cell{ TMU_RANGE_MAX_SPEC }
         @cell{ A value indicating the max voltage or current value allowed for TMU operations. }
      @endrow
      @startrow
         @cell{ Min }
         @cell{ TMU_RANGE_MIN_SPEC }
         @cell{ A value indicating the min voltage or current value allowed for TMU operations. }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #TMU_MEASURE_MODE }
         @cell{
               - #TMU_MEASURE_VOLTAGE
               - #TMU_MEASURE_CURRENT }
      @endrow
    @endtable

    @par Errors

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.SetRange (Pins, 5V, -5V, TMU_MEASURE_VOLTAGE);
    @endcode

    @par See Also

    - GetRangeMax() - Retrieves the maximum value of the selected range.
    - GetRangeMin() - Retrieves the minimum value of the selected range.
    */
    static  void    SetRange        (const PinML& pins, const FloatM& Max,   const FloatM& Min,   const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    /** See @ref SetRange() */
    static  void    SetRange        (const PinML& pins,const  FloatM1D& Max, const FloatM1D& Min, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);

    /**
    @par Synopsis

    - Range = TMU.GetRangeMax(Pins, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUMeasureModeM1D Mode }
         @cell{ I }
         @stackcell2{ #TMU_MEASURE_VOLTAGE, #TMU_MEASURE_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D Range }
         @cell{ O }
         @cell{ Maximum of the range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the maximum value of the range for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #TMU_MEASURE_MODE }
         @cell{
               - #TMU_MEASURE_VOLTAGE
               - #TMU_MEASURE_CURRENT }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_RANGE_MAX_SPEC }
         @cell{ A positive or negative value indicating the maximum voltage or current for TMU operations. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D max = TMU.GetRangeMax (MyPins, TMU_MEASURE_VOLTAGE);
    @endcode

    @par See Also

    -  SetRange() - Set the range.
    */
    static FloatM    GetRangeMax(const PinM&   pin, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    /** See @ref GetRangeMax() */
    static FloatM1D  GetRangeMax(const PinML&  pins, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    /**
    @par Synopsis

    - Range = TMU.GetRangeMin(Pins, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUMeasureModeM1D Mode }
         @cell{ I }
         @stackcell2{ #TMU_MEASURE_VOLTAGE, #TMU_MEASURE_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D Range }
         @cell{ O }
         @cell{ Minimum of the range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the minimum value of the range for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #TMU_MEASURE_MODE }
         @cell{
               - #TMU_MEASURE_VOLTAGE
               - #TMU_MEASURE_CURRENT }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_RANGE_MIN_SPEC }
         @cell{ A positive or negative value indicating the minimum voltage or current for TMU operations. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D min = TMU.GetRangeMin (MyPins, TMU_MEASURE_VOLTAGE);
    @endcode

    @par See Also

    -  SetRange() - Set the range.
    */
    static FloatM    GetRangeMin(const PinM&   pin, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    /** See @ref GetRangeMin() */
    static FloatM1D  GetRangeMin(const PinML&  pins, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);

    /**
    @par Synopsis

    - TMU.SetFilter (Pins, Filter, Frequency);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUFilterTypeS Filter }
         @cell{ I }
         @stackcell3{ #TMU_FILTER_BYPASS, #TMU_FILTER_LOW_PASS, #TMU_FILTER_NOISE_REJECT }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell3{ X, ,X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Frequency }
         @cell{ I }
         @cell{ Filter frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement specifies the filter type and frequency for TMU
    pins. The filters have pass bands of 100kHz, 1MHz and 10MHz.
    The filter with the lowest pass band that allows the frequency
    specified to pass will be selected. A fault occurs if a frequency
    higher than 10MHz is specified. If the filter is set to bypass
    no filter is selected for the direct path connection. The VIS16
    and VI1<sub>x</sub> filter is specified in the VI driver.

    For AT1<sub>x</sub> the #TMU_FILTER_NOISE_REJECT does not alter the input signal.
    By default (i.e. type set to #TMU_FILTER_BYPASS), the AT1<sub>x</sub> instrument uses the WaveformResolution defined by SetupWaveformMeasure() to compute the noise rejection duration (10ns for a WaveformResolution value of less than 20ns, and 3*WaveformResolution for a WaveformResolution value of 20ns or greater).
    The user can specify a larger noise rejection value for their signals by providing the reciprocal of the noise rejection duration as a Filter frequency. For example, 5MHz as Filter frequency will result in a noise rejection value of 200ns.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Filter }
         @cell{ #TMU_FILTER_TYPE }
         @cell{
               - #TMU_FILTER_BYPASS - no filter selected.
               - #TMU_FILTER_LOW_PASS - low-pass filter type select.
               - #TMU_FILTER_NOISE_REJECT - noise rejection filter type select. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.SetFilter (MyPins, TMU_FILTER_LOW_PASS, 1MHz);
    @endcode

    @par See Also

    - GetFilterType() - returns the filter selection for the specified pins.
    - GetFilterFrequency() - returns the filter frequency for the specified pins.
    */
    static  void    SetFilter        (const PinML& pins, const TMUFilterTypeS& Type, const FloatM&   Frequency);
    /** See @ref SetFilter() */
    static  void    SetFilter        (const PinML& pins, const TMUFilterTypeS& Type, const FloatM1D& Frequency);

    /**
    @par Synopsis

    - Type = TMU.GetFilterType (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUFilterTypeM1D Filter }
         @cell{ O }
         @stackcell3{ #TMU_FILTER_BYPASS, #TMU_FILTER_LOW_PASS, #TMU_FILTER_NOISE_REJECT }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell3{ X, ,X }
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the filter type selection for the specified pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_FILTER_TYPE }
         @cell{
               - #TMU_FILTER_BYPASS - no filter selected.
               - #TMU_FILTER_LOW_PASS - filter type selected.
               - #TMU_FILTER_NOISE_REJECT - noise rejection filter type select. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUFilterTypeM1D Filter = TMU.GetFilterType (MyPins);
    @endcode

    @par See Also

    -  SetFilter() - Specifies filter type.
    */
    static TMUFilterTypeM    	GetFilterType     (const PinM&   pin);
    /** See @ref GetFilterType() */
    static TMUFilterTypeM1D  	GetFilterType     (const PinML&  pins);
    /**
    @par Synopsis

    - Frequency = TMU.GetFilterFrequency (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D Frequency }
         @cell{ O }
         @cell{ Filter Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the filter frequency for the specified pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_FILTER_FREQUENCY_SPEC }
         @cell{ A positive value indicating the filter frequency as passed by the user. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Frequency = TMU.GetFilterFrequency (MyPins);
    @endcode

    @par See Also

    -  SetFilter() - Specifies filter type.

    */
    static FloatM    		GetFilterFrequency(const PinM&   pin);
    /** See @ref GetFilterFrequency() */
    static FloatM1D  		GetFilterFrequency(const PinML&  pins);

    /**
    @par Synopsis

    - PathDelay = TMU.GetPathDelay (Pins, Path);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
      @endrow
      @startrow
         @cell{ StringS Path }
         @cell{ I }
         @stackcell3{ "AT1:SIGNAL", "AT1:TIME_REF", "AT1:PASS_THROUGH" }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ *,*,* }
         @stackcell3{ X,X,X }
         @stackcell3{ *,*,* }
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
      @endrow
      @startrow
         @cell{ FloatM1D PathDelay }
         @cell{ O }
         @cell{ Path Delay }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description

    This statement returns the identified path delay for the specified pins.

    @par Valid tokens supported by AT1<sub>x</sub>:<br>
    - "AT1:SIGNAL" for the AT_n digitized waveform compensation. Value is always positive. User either adds or subtracts this value based on the signal direction.
    - "AT1:TIME_REF" for the AT_TIME_REF digitized waveform compensation. Value can be positive or negative indicating adjustment required between SIGNAL and TIME_REF. User adds this value irrespective of the signal direction.
    - "AT1:PASS_THROUGH" for the total pass through delay (between AT_n_DIGITAL to DUT). Value is always positive. User either adds or subtracts this value based on the signal direction.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D PathDelay = TMU.GetPathDelay (MyPins, "AT1:SIGNAL");
    @endcode

    */
    static FloatM   GetPathDelay (const PinM&   pin, const StringS& path);
    /** See @ref GetPathDelay() */
    static FloatM1D GetPathDelay (const PinML& pins, const StringS& path);
    /** @} */

    /** @defgroup TMU_levels TMU Levels
    @{
    @ingroup TMUAPIs
    */
    // 2. LEVELS
     /**
     @par Synopsis

     - TMU.SetVoh(Pins, Voh, VohHyst);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D Voh }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D VohHyst }
          @cell{ I }
          @cell{ Hysteresis level }
          @cell{ X }
          @cell{ X }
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

     - TMU.SetVoh(Pins, Voh);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ FloatM1D Voh }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement will define the threshold levels of the TMU
     voltage high comparators and the Hysteresis if specified. When a
     FXTMP, ATMP<sub>x</sub>, or QTMP measurement is started, the appropriate threshold
     level will be selected depending on which measurement type is selected.

     When programming the hysteresis, the effect is to change the
     trip points and create a virtual dead band (whose peak-to-peak
     is the hysteresis value) centered around the programmed threshold.
     Therefore, the actual threshold detection occurs at a point
     equal to the programmed threshold plus one-half the programmed
     hysteresis value for the positive transitions. For negative
     transitions, it is the programmed threshold - 1/2 hysteresis
     value. Programming hysteresis is often useful to prevent false
     triggering, particularly when measuring signals with slow rise
     and fall times, or signals with noise. Valid hysteresis values
     depend upon the input range used:

     @starttable
       @startrow
          @header{ input path }
          @header{ hysteresis range }
       @endrow
       @startrow
          @cell{ +/-2.5V (direct) }
          @cell{ 20mV to 100mV }
       @endrow
       @startrow
          @cell{ -5V to +25V (buffered) }
          @cell{ 100mV to 500mV }
       @endrow
       @startrow
          @cell{ -15V to +100V (buffered) }
          @cell{ 400mV to 2V }
       @endrow
     @endtable

     Following is the description of the arguments.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Voh }
          @cell{ TMU_VOH_SPEC }
          @cell{ Threshold levels of the TMU high voltage comparators }
       @endrow
       @startrow
          @cell{ VohHyst }
          @cell{ TMU_VOH_HYST_SPEC }
          @cell{ Hysteresis levels of the TMU high voltage comparators }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetVoh(Pins, 2V, 40mV);
     @endcode

     @par See Also

     - GetVoh() - Returns the voltage comparator level.
     - GetVohHysteresis() - Returns the hysteresis value set in the Voh comparator.
     */
     static  void    SetVoh        (const PinML& pins,  const FloatM&   Voh);
     /** See @ref SetVoh() */
     static  void    SetVoh        (const PinML& pins,  const FloatM1D& Voh);
     /** See @ref SetVoh() */
     static  void    SetVoh        (const PinML& pins,  const FloatM&   Voh, const FloatM&   VohHyst);
     /** See @ref SetVoh() */
     static  void    SetVoh        (const PinML& pins,  const FloatM1D& Voh, const FloatM1D& VohHyst);

     /**
     @par Synopsis

     - TMU.SetVol(Pins, Vol, VolHyst);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D Vol }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D VolHyst }
          @cell{ I }
          @cell{ Hysteresis level }
          @cell{ X }
          @cell{ X }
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

     - TMU.SetVol(Pins, Vol);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ FloatM1D Vol }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement will define the threshold levels of the TMU
     low voltage comparators and the Hysteresis if specified. When a
     FXTMP, ATMP<sub>x</sub>, or QTMP measurement is started, the appropriate threshold
     level will be selected depending on which measurement type is selected.

     When programming the hysteresis, the effect is to change the
     trip points and create a virtual dead band (whose peak-to-peak
     is the hysteresis value) centered around the programmed threshold.
     Therefore, the actual threshold detection occurs at a point
     equal to the programmed threshold plus one-half the programmed
     hysteresis value for the positive transitions. For negative
     transitions, it is the programmed threshold - 1/2 hysteresis
     value. Programming hysteresis is often useful to prevent false
     triggering, particularly when measuring signals with slow rise
     and fall times, or signals with noise. Valid hysteresis values
     depend upon the input range used:

     @starttable
       @startrow
          @header{ input path }
          @header{ hysteresis range }
       @endrow
       @startrow
          @cell{ +/-2.5V (direct) }
          @cell{ 20mV to 100mV }
       @endrow
       @startrow
          @cell{ -5V to +25V (buffered) }
          @cell{ 100mV to 500mV }
       @endrow
       @startrow
          @cell{ -15V to +100V (buffered) }
          @cell{ 400mV to 2V }
       @endrow
     @endtable

     Following is the description of the arguments.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Vol }
          @cell{ TMU_VOL_SPEC }
          @cell{ Threshold levels of the TMU low voltage comparators }
       @endrow
       @startrow
          @cell{ VolHyst }
          @cell{ TMU_VOL_HYST_SPEC }
          @cell{ Hysteresis levels of the TMU low voltage comparators }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetVol(Pins, 2V, 40mV);
     @endcode

     @par See Also

     - GetVol() - Returns the voltage comparator level.
     - GetVolHysteresis() - Returns the hysteresis value set in the Vol comparator.
     */
     static  void    SetVol        (const PinML& pins,  const FloatM&   Vol);
     /** See @ref SetVol() */
     static  void    SetVol        (const PinML& pins,  const FloatM1D& Vol);
     /** See @ref SetVol() */
     static  void    SetVol        (const PinML& pins,  const FloatM&   Vol, const FloatM&   VolHyst);
     /** See @ref SetVol() */
     static  void    SetVol        (const PinML& pins,  const FloatM1D& Vol, const FloatM1D& VolHyst);

     /**
     @par Synopsis

     - TMU.SetVohVol(Pins, Voh, Vol);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
       @endrow
       @startrow
          @cell{ FloatM1D Voh }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
       @endrow
       @startrow
          @cell{ FloatM1D Vol }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement will define the threshold levels of the TMU
     voltage comparators. When a FXTMP, ATMP<sub>x</sub>, or QTMP measurement is started,
     the appropriate threshold level will be selected depending on
     which measurement type is selected.

     Following is the description of the arguments.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Voh }
          @cell{ TMU_VOH_SPEC }
          @cell{ Threshold levels of the TMU voltage comparators }
       @endrow
       @startrow
          @cell{ Vol }
          @cell{ TMU_VOL_SPEC }
          @cell{ Threshold levels of the TMU voltage comparators }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetVoHVol(Pins, 2V, -2V);
     @endcode

     @par See Also

     - GetVoh() - Returns the voltage comparator level.
     - GetVol() - Returns the voltage comparator level.
     */
     static  void    SetVohVol     (const PinML& pins,  const FloatM&   Voh, const FloatM&    Vol);
     /** See @ref SetVohVol() */
     static  void    SetVohVol     (const PinML& pins,  const FloatM1D& Voh, const FloatM1D&  Vol);

     /**
     @par Synopsis

     - TMU.SetVtrig(Pins, Vtrig, VtrigHyst);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D Vtrig }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D VtrigHyst }
          @cell{ I }
          @cell{ Hysteresis level }
          @cell{ X }
          @cell{ X }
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

     - TMU.SetVtrig(Pins, Vtrig);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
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
          @cell{ FloatM1D Vtrig }
          @cell{ I }
          @cell{ Threshold level }
          @cell{ X }
          @cell{ X }
          @cell{ X }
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

     This statement will define the threshold levels of the TMU trigger pin
     voltage comparators and the Hysteresis if specified. When a
     FXTMP, ATMP<sub>x</sub>, or QTMP measurement is started, the appropriate threshold
     level will be selected depending on which measurement type is selected.

     When programming the hysteresis, the effect is to change the
     trip points and create a virtual dead band (whose peak-to-peak
     is the hysteresis value) centered around the programmed threshold.
     Therefore, the actual threshold detection occurs at a point
     equal to the programmed threshold plus one-half the programmed
     hysteresis value for the positive transitions. For negative
     transitions, it is the programmed threshold - 1/2 hysteresis
     value. Programming hysteresis is often useful to prevent false
     triggering, particularly when measuring signals with slow rise
     and fall times, or signals with noise. Valid hysteresis values
     depend upon the input range used:

     @starttable
       @startrow
          @header{ input path }
          @header{ hysteresis range }
       @endrow
       @startrow
          @cell{ +/-2.5V (direct) }
          @cell{ 20mV to 100mV }
       @endrow
       @startrow
          @cell{ -5V to +25V (buffered) }
          @cell{ 100mV to 500mV }
       @endrow
       @startrow
          @cell{ -15V to +100V (buffered) }
          @cell{ 400mV to 2V }
       @endrow
     @endtable

     Following is the description of the arguments.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Vtrig }
          @cell{ TMU_VTRIG SPEC }
          @cell{ Threshold levels of the TMU trigger voltage comparators }
       @endrow
       @startrow
          @cell{ VtrigHyst }
          @cell{ TMU_VTRIG_HYST_SPEC }
          @cell{ Hysteresis levels of the TMU trigger voltage comparators. }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetVtrig(Pins, 2V, 40mV);
     @endcode

     @par See Also

     - GetVtrig() - Returns the voltage comparator level.
     - GetVtrigHysteresis() - Returns the hysteresis value set in the Vtrig comparator.
     */
     static  void    SetVtrig      (const PinML& pins, const FloatM&   Vtrig);
     /** See @ref SetVtrig() */
     static  void    SetVtrig      (const PinML& pins, const FloatM1D& Vtrig);
     /** See @ref SetVtrig() */
     static  void    SetVtrig      (const PinML& pins, const FloatM&   Vtrig, const FloatM&   VtrigHyst);
     /** See @ref SetVtrig() */
     static  void    SetVtrig      (const PinML& pins, const FloatM1D& Vtrig, const FloatM1D& VtrigHyst);

     /**
     @par Synopsis

     - TMU.SetIoh(Pins, Ioh);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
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
       @endrow
       @startrow
          @cell{ FloatM1D Ioh }
          @cell{ I }
          @cell{ Threshold level }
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
       @endrow
     @endtable

     @par Description

     This statement will define the high threshold level of the current comparators

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Ioh }
          @cell{ TMU_IOH_SPEC }
          @cell{ Threshold levels of the current comparators }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetIoh(Pins, 2A);
     @endcode

     @par See Also

     - GetIoh() - Returns the current comparator level.
     */
     static  void    SetIoh        (const PinML& pins, const FloatM&   Ioh);
     /** See @ref SetIoh() */
     static  void    SetIoh        (const PinML& pins, const FloatM1D& Ioh);

     /**
     @par Synopsis

     - TMU.SetIol(Pins, Iol);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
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
       @endrow
       @startrow
          @cell{ FloatM1D Iol }
          @cell{ I }
          @cell{ Threshold level }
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
       @endrow
     @endtable

     @par Description

     This statement will define the low threshold level of the current comparators.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Iol }
          @cell{ TMU_IOL_SPEC }
          @cell{ Threshold levels of the current comparators }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetIol(Pins, 2A);
     @endcode

     @par See Also

     - GetIol() - Returns the current comparator level.
     */
     static  void    SetIol        (const PinML& pins, const FloatM&   Iol);
     /** See @ref SetIol() */
     static  void    SetIol        (const PinML& pins, const FloatM1D& Iol);

     /**
     @par Synopsis

     - TMU.SetIohIol(Pins, Ioh, Iol);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid TMU pins }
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
       @endrow
       @startrow
          @cell{ FloatM1D Ioh }
          @cell{ I }
          @cell{ Threshold level }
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
       @endrow
       @startrow
          @cell{ FloatM1D Iol }
          @cell{ I }
          @cell{ Threshold level }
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
       @endrow
     @endtable

     @par Description

     This statement will define the threshold levels of the current comparators.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Ioh }
          @cell{ TMU_IOH_SPEC }
          @cell{ Threshold levels of the current comparators }
       @endrow
       @startrow
          @cell{ Iol }
          @cell{ TMU_IOL_SPEC }
          @cell{ Threshold levels of the current comparators }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_INVALID_PARAMETER - An attempt is made to set
     a parameter to a value that is not valid for the specified pins.

     @par Examples

     @code
TMU.SetIoHIol(Pins, 2A, -2A);
     @endcode

     @par See Also

     - GetIoh() - Returns the current comparator level.
     - GetIol() - Returns the current comparator level.
     */
     static  void    SetIohIol     (const PinML& pins, const FloatM&   Ioh, const FloatM&   Iol);
     /** See @ref SetIohIol() */
     static  void    SetIohIol     (const PinML& pins, const FloatM1D& Ioh, const FloatM1D& Iol);

	 /*
     static  void    SetIohIol     (const PinM&  pin,  const FloatM&   Ioh, const FloatM&   IohHyst, const FloatM&    Iol, const FloatM&    IolHyst);
     static  void    SetIohIol     (const PinML& pins, const FloatM&   Ioh, const FloatM&   IohHyst, const FloatM&    Iol, const FloatM&    IolHyst);
     static  void    SetIohIol     (const PinML& pins, const FloatM1D& Ioh, const FloatM1D& IohHyst, const FloatM1D&  Iol, const FloatM1D&  IolHyst);
    */

    /**
    @par Synopsis

    - Level = TMU.GetVoh(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D Voh }
         @cell{ O }
         @cell{ Value for the Voh comparator }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the value set in the Voh comparator for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_VOH SPEC }
         @cell{ A positive or negative value indicating the threshold levels of the VOH comparator. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM Level = TMU.GetVoh (MyPins);
    @endcode

    @par See Also

    -  SetVoh() - Sets the comparator value for Voh.
    -  SetVohVol() - Sets the comparator value for Voh and Vol.
    */
    static FloatM    GetVoh(const PinM&   pin);
    /** See @ref GetVoh() */
    static FloatM1D  GetVoh(const PinML&  pins);
    /**
    @par Synopsis

    - Level = TMU.GetVohHysteresis(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D VohHyst }
         @cell{ O }
         @cell{ Hysteresis value for the Voh comparator }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable * - Not supported but will not fault.

    @par Description

    This statement returns the hysteresis value set in the Voh comparator for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_VOH_HYST SPEC }
         @cell{ A positive or negative value indicating the hysteresis value of the VOH comparator. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetVohHysteresis (MyPins);
    @endcode

    @par See Also

    -  SetVoh() - Sets the comparator and hysteresis value for Voh.
    */
    static FloatM    GetVohHysteresis(const PinM&   pin);
    /** See @ref GetVohHysteresis() */
    static FloatM1D  GetVohHysteresis(const PinML&  pins);

    /**
    @par Synopsis

    - Level = TMU.GetVol(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D Vol }
         @cell{ O }
         @cell{ Value for the Vol comparator }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the value set in the Vol comparator for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_VOL SPEC }
         @cell{ A positive or negative value indicating the threshold levels of the VOL comparator. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetVol (MyPins);
    @endcode

    @par See Also

    -  SetVol() - Sets the comparator value for Vol.
    -  SetVohVol() - Sets the comparator values for Voh and Vol.
    */
    static FloatM    GetVol(const PinM&   pin);
    /** See @ref GetVol() */
    static FloatM1D  GetVol(const PinML&  pins);
    /**
    @par Synopsis

    - Level = TMU.GetVolHysteresis(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D VolHyst }
         @cell{ O }
         @cell{ Hysteresis value for the Vol comparator }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable * - Not supported but will not fault.

    @par Description

    This statement returns the hysteresis value set in the Vol comparator for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_VOL_HYST SPEC }
         @cell{ A positive or negative value indicating the hysteresis value of the VOL comparator }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetVolHysteresis (MyPins);
    @endcode

    @par See Also

    -  SetVol() - Sets the comparator and hysteresis value for Vol.
    */
    static FloatM    GetVolHysteresis(const PinM&   pin);
    /** See @ref GetVolHysteresis() */
    static FloatM1D  GetVolHysteresis(const PinML&  pins);

    /**
    @par Synopsis

    - Level = TMU.GetVtrig(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ FloatM1D Vtrig }
         @cell{ O }
         @cell{ Value for the Vtrig comparator }
         @cell{ X }
         @cell{ X }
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

    This statement returns the value set in the Vtrig comparator for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_VTRIG SPEC }
         @cell{ A positive or negative value indicating the threshold levels of the trigger comparator. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetVtrig (MyPins);
    @endcode

    @par See Also

    -  SetVtrig() - Sets the comparator value for Vtrig.
    */
    static FloatM    GetVtrig(const PinM&   pin);
    /** See @ref GetVtrig() */
    static FloatM1D  GetVtrig(const PinML&  pins);
    /**
    @par Synopsis

    - Level = TMU.GetVtrigHysteresis(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ FloatM1D VtrigHyst }
         @cell{ O }
         @cell{ Hysteresis value for the Vtrig comparator }
         @cell{ X }
         @cell{ X }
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

    This statement returns the hysteresis value set in the Vtrig comparator for the given TMU pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_VTRIG_HYST SPEC }
         @cell{ A positive or negative value indicating the hysteresis value of the Vtrig comparator }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetVtrigHysteresis (MyPins);
    @endcode

    @par See Also

    -  SetVtrig() - Sets the comparator and hysteresis value for Vtrig.
    */
    static FloatM    GetVtrigHysteresis(const PinM&   pin);
    /** See @ref GetVtrigHysteresis() */
    static FloatM1D  GetVtrigHysteresis(const PinML&  pins);

    /**
    @par Synopsis

    - Level = TMU.GetIoh(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D Ioh }
         @cell{ O }
         @cell{ Value for the Ioh comparator }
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
      @endrow
    @endtable

    @par Description

    This statement returns the value set in the Ioh comparator for the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_IOH SPEC }
         @cell{ A positive or negative value indicating the threshold levels of the IOH comparator }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetIoh (MyPins);
    @endcode

    @par See Also

    -  SetIoh() - Sets the comparator value for Ioh.
    -  SetIohIol() - Sets the comparator value for Ioh and Iol.
    */
    static FloatM    GetIoh(const PinM&   pin);
    /** See @ref GetIoh() */
    static FloatM1D  GetIoh(const PinML&  pins);
    /**
    @par Synopsis

    - Level = TMU.GetIol(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D Iol }
         @cell{ O }
         @cell{ Value for the Iol comparator }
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
      @endrow
    @endtable

    @par Description

    This statement returns the value set in the Iol comparator for the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_IOL SPEC }
         @cell{ A positive or negative value indicating the threshold levels of the IOL comparator }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Level = TMU.GetIol (MyPins);
    @endcode

    @par See Also

    -  SetIol() - Sets the comparator value for Iol.
    -  SetIohIol() - Sets the comparator value for Ioh and Iol.
    */
    static FloatM    GetIol(const PinM&   pin);
    /** See @ref GetIol() */
    static FloatM1D  GetIol(const PinML&  pins);
	/*
    static FloatM    GetIolHysteresis(const PinM&   pin);
    static FloatM1D  GetIolHysteresis(const PinML&  pins);
	*/

    /**
    @par Synopsis

    - TMU.ReadCompareState (Pins, Type, Results, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUCMPTypeS Type }
         @cell{ I }
         @stackcell2{ #TMU_CMP_VOLTAGE, #TMU_CMP_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUCMPStateM1D Results }
         @cell{ O }
         @stackcell3{ #TMU_CMP_STATE_LOW, #TMU_CMP_STATE_HIGH, #TMU_CMP_STATE_FLOAT }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell3{ X,X,X}
         @emptycell
         @emptycell
         @emptycell
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUCMPStateM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement will return the comparator state for the specified pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Type }
         @cell{ #TMU_CMP_TYPE }
         @cell{
               - #TMU_CMP_VOLTAGE
               - #TMU_CMP_CURRENT }
      @endrow
      @startrow
         @cell{ Results }
         @cell{ #TMU_CMP_STATE }
         @cell{
                - #TMU_CMP_STATE_LOW - indicates that the input
                signal is below both the Vol and Voh levels.
                - #TMU_CMP_STATE_HIGH - indicates that the input
                signal is above both the Voh and Vol levels.
                - #TMU_CMP_STATE_FLOAT - indicates that the input
                signal is above the Vol level and below the Voh level. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMUCMPStateM1D Results;
TMU.ReadCompareState(MyPins, TMU_CMP_VOLTAGE, Results, TMU_CMP_STATE_FLOAT);
    @endcode

    @par See Also

    - SetVoh() - Sets the voltage comparator level.
    - SetVol() - Sets the voltage comparator level.
    - SetIoh() - Sets the current comparator level.
    - SetIol() - Sets the current comparator level.
    - TestCompareState() - Sets the result of the comparison.
    */
    static  void  ReadCompareState (const PinM&  pin,  const TMUCMPTypeS& Type, TMUCMPStateM& Results,   const TMUCMPStateM&   SimulatedValue);
    /** See @ref ReadCompareState() */
    static  void  ReadCompareState (const PinML& pins, const TMUCMPTypeS& Type, TMUCMPStateM1D& Results, const TMUCMPStateM&   SimulatedValue);
    /** See @ref ReadCompareState() */
    static  void  ReadCompareState (const PinML& pins, const TMUCMPTypeS& Type, TMUCMPStateM1D& Results, const TMUCMPStateM1D& SimulatedValue);

    /**
    @par Synopsis

    - TMU.TestCompareState (Pins, State, Type, Result);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUCMPStateM1D State }
         @cell{ I }
         @stackcell3{ #TMU_CMP_STATE_LOW, #TMU_CMP_STATE_HIGH, #TMU_CMP_STATE_FLOAT }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell3{ X,X,X}
         @emptycell
         @emptycell
         @emptycell
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUCMPTypeS Type }
         @emptycell
         @stackcell2{ #TMU_CMP_VOLTAGE, #TMU_CMP_CURRENT }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ TMResultM Result }
         @cell{ O }
         @cell{ Multisite Test Result }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement will set the result of the comparison for the specified pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ State }
         @cell{ #TMU_CMP_STATE }
         @cell{
                - #TMU_CMP_STATE_LOW - indicates that the input
                signal is below both the Vol and Voh levels or Iol and
                Ioh levels, depending on the whether the comparison
                type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT.
                - #TMU_CMP_STATE_HIGH - indicates that the input
                signal is above both the Voh and Vol levels or Iol and
                Ioh levels, depending on the whether the comparison
                type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT.
                - #TMU_CMP_STATE_FLOAT - indicates that the input
                signal is above the Vol or Iol level and below the Voh
                or Ioh level, depending on the whether the comparison
                type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT. }
      @endrow
      @startrow
         @cell{ Type }
         @cell{ #TMU_CMP_TYPE }
         @cell{
               - #TMU_CMP_VOLTAGE
               - #TMU_CMP_CURRENT }
      @endrow
      @startrow
         @cell{ Result }
         @emptycell
         @cell{ A multi-site test result. #TM_PASS indicates that all pins of the site are in the specified state.
                #TM_FAIL indicates that not all pins of the site are in the specified state. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMResultM Result;
TMU.TestCompareState(Pins, TMU_CMP_STATE_FLOAT, TMU_CMP_VOLTAGE, Result);
    @endcode

    @par See Also

    - SetVoh() - Sets the voltage comparator level.
    - SetVol() - Sets the voltage comparator level.
    - ReadCompareState() - reads the state of the comparator.
    */
    static  void  TestCompareState      (const PinM&  pin,  const TMUCMPStateS& State,  const TMUCMPTypeS& Type, TMResultM& Result);
    /** See @ref TestCompareState() */
    static  void  TestCompareState      (const PinML& pins, const TMUCMPStateS& State,  const TMUCMPTypeS& Type, TMResultM& Result);

    /** @} */

    /** @defgroup TMU_triggers TMU Trigger Management
    @{
    @ingroup TMUAPIs
    @par Trigger Precautions

    Never provide more triggers than are expected by the instrument. For
    example, the instrument is expecting only a single trigger event
    when a START trigger is selected. Providing unexpected triggers or
    violating the trigger bus timing may cause the instruments to not
    function properly.

    Note also that cage-to-cage delays may apply depending on the tester
    architecture.

    In the case of a pattern trigger, the trigger event may be
    recognized at a later time depending on when the following sync
    clock cycle occurs and the rate of that clock (A0). The sync clock
    can be synchronized with T0 using the I microinstruction.

    An armed instrument can see false trigger events during trigger
    disconnect or initialization statements, which may then start an
    unintended measurement; until the unintended measurement is
    complete, the instrument may not be responsive to following setup
    commands of the test, effectively getting out of sync with its
    driver.
    */
    // 3. TRIGGER MANAGEMENT
    /**
    @par Synopsis

    - TMU.SetTrigger (Pins, TriggerPins, TriggerType);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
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
         @cell{ PinML TriggerPins }
         @cell{ I }
         @cell{ Valid trigger pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUTriggerTypeS TriggerType }
         @cell{ I }
         @stackcell3{ #TMU_TRIGGER_IMMEDIATE, #TMU_TRIGGER_ON_PIN, #TMU_TRIGGER_ON_SYNCREF }
         @stackcell3{ X,X, }
         @stackcell3{ X,X, }
         @stackcell3{ X,X, }
         @stackcell3{ ^,^, }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X,X, }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    - TMU.SetTrigger (Pins, TriggerPins, TriggerType, Edge);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ PinML TriggerPins }
         @cell{ I }
         @cell{ Valid trigger pins }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUTriggerTypeS TriggerType }
         @cell{ I }
         @stackcell3{ #TMU_TRIGGER_IMMEDIATE, #TMU_TRIGGER_ON_PIN, #TMU_TRIGGER_ON_SYNCREF }
         @stackcell3{ X,X, }
         @stackcell3{ X,X, }
         @stackcell3{ X,X, }
         @stackcell3{ ^,^, }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @emptycell
         @stackcell3{ X, , }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @emptycell
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @emptycell
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X,X}
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.


    - TMU.SetTrigger (Pins, TriggerType, SyncRef);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUTriggerTypeS TriggerType }
         @cell{ I }
         @stackcell3{ #TMU_TRIGGER_IMMEDIATE, #TMU_TRIGGER_ON_PIN, #TMU_TRIGGER_ON_SYNCREF }
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , , }
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
         @stackcell3{  , ,X}
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ Sync Ref String }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable

    @par Description

    These statements set the TMU trigger selection for the purpose of triggered measurements.

    @note
    The TriggerPins parameter is not used with the TMU_TRIGGER_IMMEDIATE and TMU_TRIGGER_ON_PATTERN
    TriggerTypes. However, valid pins or pin groups are required by TMU.Start(), so the TriggerPins must
    be filled in. UTL_VOID is <b>NOT</b> considered a valid pin and will cause TMU.Start() to generate an error.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ SyncRef }
         @cell{ A string representing a Sync Reference defined in
                the current context. See the digital programming tools
                for details on the Sync Reference setup. }
      @endrow
      @startrow
         @cell{ TriggerPins }
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table.
                 The TriggerPins argument is valid only for pin-based triggers #TMU_TRIGGER_ON_PIN and is otherwise ignored. <br>
		 When using the PMVI<sub>x</sub>, the trigger pin uses the Comp Hi of any chanel within the segment used to perform the measurement. Trigger pins cannot be used
		 across segments. Segment 1 is pin 1 through 40, segment 2 is pin 41 through 72. }
      @endrow
      @startrow
         @cell{ TriggerType }
         @cell{
               - #TMU_TRIGGER_IMMEDIATE
               - #TMU_TRIGGER_ON_PIN
               - #TMU_TRIGGER_ON_SYNCREF }
      @endrow
      @startrow
         @cell{ Edge }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE

               For GX1<sub>x</sub> it controls which comparator gets used by MeasureFrequencyByCount(). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN);
TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
TMU.SetTrigger (MyPins, MyPins, TMU_TRIGGER_IMMEDIATE);
TMU.SetTrigger (MyPins, TMU_TRIGGER_ON_SYNCREF, MySyncRef);
    @endcode

    @par See Also

    -  GetTriggerType() - Returns the trigger type.
    -  GetTriggerEdge() - Returns the trigger edge.
    -  GetTriggerSyncRef() - Returns a Sync Reference connected to the trigger.
    */
    static  void    SetTrigger    (const PinML&  Pins, const PinML& TriggerPins, const TMUTriggerTypeS& TriggerType);
    /** See @ref SetTrigger() */
    static  void    SetTrigger    (const PinML&  Pins, const PinML& TriggerPins, const TMUTriggerTypeS& TriggerType, const TMUEdgeTypeS& Edge);
    /** See @ref SetTrigger() */
    static  void    SetTrigger    (const PinML&  Pins, const TMUTriggerTypeS& TriggerType, const StringS& SyncRef);

    /**
    @par Synopsis

    - Type = TMU.GetTriggerType (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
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
      @endrow
      @startrow
         @cell{ #TMUTriggerTypeM1D Type }
         @cell{ O }
         @stackcell3{ #TMU_TRIGGER_IMMEDIATE, #TMU_TRIGGER_ON_PIN, #TMU_TRIGGER_ON_SYNCREF }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ ^,^,^}
         @stackcell3{ X, , }
         @stackcell3{ X,X,X}
         @stackcell3{ X, ,X}
         @stackcell3{ X, ,X}
         @stackcell3{ X, ,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X, ,X}
         @stackcell3{ X,X,X}
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the current trigger type.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_TRIGGER_TYPE }
         @cell{ A trigger type.
                - #TMU_TRIGGER_IMMEDIATE
                - #TMU_TRIGGER_ON_PIN
                - #TMU_TRIGGER_ON_SYNCREF   }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUTriggerTypeM1D Type = TMU.GetTriggerType (MyPins);
    @endcode

    @par See Also

    - SetTrigger() - Connects the trigger source.
    - GetTriggerSyncRef() - Returns a Sync Reference connected to the trigger.
    */
    static  TMUTriggerTypeM     GetTriggerType    (const PinM&  pin );
    /** See @ref GetTriggerType() */
    static  TMUTriggerTypeM1D   GetTriggerType    (const PinML& pins);
    /**
    @par Synopsis

    - Edge = TMU.GetTriggerEdge (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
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
     @endrow
      @startrow
         @cell{ #TMUEdgeTypeM1D Edge }
         @cell{ O }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @emptycell
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X,X}
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the current trigger edge.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_EDGE_TYPE }
         @cell{ A trigger edge selection.
                - #TMU_RISING_EDGE
                - #TMU_FALLING_EDGE }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUEdgeTypeM1D Edge = TMU.GetTriggerEdge (MyPins);
    @endcode

    @par See Also

    - SetTrigger() - Connects the trigger source.
    - GetTriggerSyncRef() - Returns a Sync Reference connected to the trigger.
    */
    static  TMUEdgeTypeM        GetTriggerEdge    (const PinM&  pin );
    /** See @ref GetTriggerEdge() */
    static  TMUEdgeTypeM1D      GetTriggerEdge    (const PinML& pins);
    /**
    @par Synopsis

    - SyncRef = TMU.GetTriggerSyncRef (Pin);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinM Pin }
         @cell{ I }
         @cell{ A valid pin }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ StringS }
         @cell{ O }
         @cell{ A Sync Reference }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the Sync Reference connected to the specified
    pin. The return value will be invalid if no such connection is established.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pin }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A string representing a Sync Reference defined in the current context. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
StringS SyncRef = TMU.GetTriggerSyncRef (MyPins);
    @endcode

    @par See Also

    - SetTrigger() - Connects the trigger source.
    */
    static  StringS             GetTriggerSyncRef (const PinM&  pin );
    /** See @ref GetTriggerSyncRef() */
    static  StringS1D           GetTriggerSyncRef (const PinML& pins );

    /**
    @par Synopsis

    - TMU.SetTriggerTimeDelay (Pins, TimeDelay);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D TimeDelay }
         @cell{ I }
         @cell{ Time Delay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description

    This statement defines the time delay for the trigger path. The
    specified time is waited after the trigger signal occurs, before
    starting the start and stop counters.

    @note For VI100 this functionality applies only to MeasureFrequencyByCount(). <BR>

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ TimeDelay }
         @cell{ TMU_TIME_DELAY_SPEC }
         @startcell
            A positive time value indicating the trigger time delay:
            - For AT1<sub>x</sub> pin, the range is from 0.0 to 20ms at 20ns resolution.
            - For VI100 pin, the range is from 0.0 to 127.5us at 500ns resolution.
         @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.SetTriggerTimeDelay(Pins, 1msec);
    @endcode

    @par See Also

    - GetTriggerTimeDelay() - Returns the time delay specified.
    - GetTriggerEventDelay() - Returns the event delay specified.
    */
    static  void    SetTriggerTimeDelay (const PinML& pins, const FloatM&   TimeDelay);
    /** See @ref SetTriggerTimeDelay() */
    static  void    SetTriggerTimeDelay (const PinML& pins, const FloatM1D& TimeDelay);

    /**
    @par Synopsis

    - TMU.SetTriggerEventDelay (Pins, EventDelay);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ * }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D EventDelay }
         @cell{ I }
         @cell{ EventDelay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ * }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @endtable * - Not supported, but no fault will be set.<br>
      ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the number of events to skip prior to the triggered measurement.

    @note For VI100 this functionality applies only when measuring rise time, fall time, pulse width, and delay. <BR>

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ EventDelay }
         @cell{ TMU_EVENT_DELAY_SPEC }
         @cell{ A positive value indicating the number of events to skip. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.SetTriggerEventDelay(Pins, 3);
    @endcode

    @par See Also

    - GetTriggerTimeDelay() - Returns the time delay specified.
    - GetTriggerEventDelay() - Returns the event delay specified.
    */
    static  void    SetTriggerEventDelay (const PinML& pins, const UnsignedM&   EventDelay);
    /** See @ref SetTriggerEventDelay() */
    static  void    SetTriggerEventDelay (const PinML& pins, const UnsignedM1D& EventDelay);

    /**
    @par Synopsis

    - TimeDelay = TMU.GetTriggerTimeDelay (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ FloatM1D TimeDelay }
         @cell{ O }
         @cell{ Time Delay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the current trigger time delay.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_TRIGGER_TIME_DELAY_SPEC }
         @cell{ A positive value indicating the trigger time delay. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D TimeDelay = TMU.GetTriggerTimeDelay (MyPins);
    @endcode

    @par See Also

    - SetTriggerTimeDelay() - Set the delay time for the trigger path.
    */
    static  FloatM   GetTriggerTimeDelay   (const PinM& pin);
    /** See @ref GetTriggerTimeDelay() */
    static  FloatM1D GetTriggerTimeDelay   (const PinML& pins);

    /**
    @par Synopsis

    - Event Delay = TMU.GetTriggerEventDelay (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ UnsignedM1D EventDelay }
         @cell{ O }
         @cell{ Event Delay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the current trigger event delay.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_TRIGGER_EVENT_DELAY_SPEC }
         @cell{ A positive value indicating the number of triggers skipped prior to the triggered measurement. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D EventDelay = TMU.GetTriggerEventDelay (MyPins);
    @endcode

    @par See Also

    - SetTriggerEventDelay() - Set the number of events to skip.
    */
    static  UnsignedM   GetTriggerEventDelay   (const PinM& pin);
    /** See @ref GetTriggerEventDelay() */
    static  UnsignedM1D GetTriggerEventDelay   (const PinML& pins);
    /** @} */

    /** @defgroup TMU_measSetup TMU Measure Setup
    @{
    @ingroup TMUAPIs
    These statements are for time measurement setup on various pins.
    */
    // 4. MEASURE SETUP
    /**
    @par Synopsis

    - TMU.SetInvalidMeasureValue (Pins, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ FloatM1D Value }
         @cell{ I }
         @cell{ Invalid measure value }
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

    @par Description

    This statement defines a value to be passed back when reading
    results in the case of a timeout. It accepts up to a multi-site
    array of values, which allows each pin and site to return a
    different value. The default value is #UTL_FAIL_VALUE.
    The Initialize() statement reinstates the default.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ An invalid result value indicating a timeout in a measurement. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMU.SetInvalidMeasureValue (MyPins, -9999);
    @endcode

    @par See Also

    - Initialize() - Sets the TMU defaults.
    */
    static  void    SetInvalidMeasureValue (const PinML& pins, const FloatM&  Value);
    /** See @ref SetInvalidMeasureValue() */
    static  void    SetInvalidMeasureValue (const PinML& pins, const FloatM1D& Value);

    /**
    @par Synopsis

    - TMU.SetMeasureMode (Pins, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
      @endrow
      @startrow
         @cell{ #TMUMeasureModeS Mode }
         @cell{ I }
         @stackcell2{ #TMU_MEASURE_VOLTAGE, #TMU_MEASURE_CURRENT }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement sets the measure mode.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #TMU_MEASURE_MODE }
         @cell{
             - #TMU_MEASURE_VOLTAGE
             - #TMU_MEASURE_CURRENT }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMU.SetMeasureMode (MyPins, TMU_MEASURE_VOLTAGE);
    @endcode

    @par See Also

    - GetMeasureMode() - Returns the measure mode selection.
    */
    static  void    SetMeasureMode (const PinML& pins, const TMUMeasureModeS&  Mode = TMU_MEASURE_VOLTAGE);

    /**
    @par Synopsis

    - Value = TMU.GetInvalidMeasureValue (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Invalid measure value }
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

    @par Description

    This statement returns the value that is to be passed back when reading results in the case of a timeout.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ An invalid result value indicating a timeout in a measurement. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Value = TMU.GetInvalidMeasureValue (MyPins);
    @endcode

    @par See Also

    - SetInvalidMeasureValue() -Sets the invalid measure value.
    */
    static  FloatM            GetInvalidMeasureValue (const PinM&  pin );
    /** See @ref GetInvalidMeasureValue() */
    static  FloatM1D          GetInvalidMeasureValue (const PinML& pins);
    /**
    @par Synopsis

    - Samples = TMU.GetMeasureSamples (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ UnsignedM1D }
         @cell{ O }
         @cell{ The number of samples in a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the number of requested samples in a measurement.

    Samples is defined as the number of single shot measurements to auto-retrigger.
    You will need a trigger signal with multiple triggers. It is
    the number of samples averaged in a Period, Frequency, or DutyCyle
    measurement. It is also the number of samples for a digitize measurement.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
    UnsignedM1D Samples = TMU.GetMeasureSamples (MyPins);
    @endcode

    @par See Also

    - GetMeasureMode() - Gets the measure mode.
    */
    static  UnsignedM         GetMeasureSamples      (const PinM&  pin );
    /** See @ref GetMeasureSamples() */
    static  UnsignedM1D       GetMeasureSamples      (const PinML& pins);
    /**
    @par Synopsis

    - Mode = TMU.GetMeasureMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUMeasureModeM1D Mode }
         @cell{ O }
         @stackcell4{ #TMU_MEASURE_VOLTAGE, #TMU_MEASURE_CURRENT, #TMU_MEASURE_SE, #TMU_MEASURE_DIFF }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @stackcell4{ , , X,X}
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the measure mode.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_MEASURE_MODE }
         @cell{
               - #TMU_MEASURE_VOLTAGE
               - #TMU_MEASURE_CURRENT
               - #TMU_MEASURE_SE
               - #TMU_MEASURE_DIFF }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
    TMUMeasureModeM1D Mode = TMU.GetMeasureMode (MyPins);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measurement mode.
    */
    static  TMUMeasureModeM   GetMeasureMode         (const PinM&  pin );
    /** See @ref GetMeasureMode() */
    static  TMUMeasureModeM1D GetMeasureMode         (const PinML& pins);

    /**
    @par Synopsis

    - TMU.SetRiseTimeMeasure (Pins);
    - TMU.SetRiseTimeMeasure (Pins, Samples);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure rise time. This API needs
    to be used in conjunction with Start().

    The measurement of rise time starts when the voltage or current
    level rises to the specified VOL or IOL level and stops when it
    reaches VOH or IOH. Measurements based on voltage or current
    comparison levels are determined by the measure mode, which can
    be configured using SetMeasureMode().

    Samples is defined as the number of single shot measurements to auto-retrigger.
    Users need to make sure that the signals to be measured and
    the arming for each sample is provided for long enough to collect
    all of the requested samples.

    When using the VI100, the valid number of samples is between 1 and 256.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 256. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetRiseTimeMeasure (MyPins, Samples);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasureRiseTime() - Sets the TMU to measure the Rise Time, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetRiseTimeMeasure      (const PinML& pins);
    /** See @ref SetRiseTimeMeasure() */
    static  void    SetRiseTimeMeasure      (const PinML& pins, const UnsignedM&   Samples);
    /** See @ref SetRiseTimeMeasure() */
    static  void    SetRiseTimeMeasure      (const PinML& pins, const UnsignedM1D& Samples);

    /**
    @par Synopsis

    - TMU.SetFallTimeMeasure (Pins);
    - TMU.SetFallTimeMeasure (Pins, Samples);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure fall time. This API needs
    to be used in conjunction with Start().

    The measurement of fall time starts when the voltage or current
    level falls to the specified VOH or IOH level and stops when it
    reaches VOL or IOL. Measurements based on voltage or current
    comparison levels are determined by the measure mode, which can
    be configured using SetMeasureMode().

    Samples is defined as the number of single shot measurements to auto-retrigger.
    Users need to make sure that the signals to be measured and
    the arming for each sample is provided for long enough to collect
    all of the requested samples.

    When using the VI100, the valid number of samples is between 1 and 256.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 256. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetFallTimeMeasure (MyPins, Samples);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasureFallTime() - Sets the TMU to measure the Fall Time, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetFallTimeMeasure      (const PinML& pins);
    /** See @ref SetFallTimeMeasure() */
    static  void    SetFallTimeMeasure      (const PinML& pins, const UnsignedM&  Samples);
    /** See @ref SetFallTimeMeasure() */
    static  void    SetFallTimeMeasure      (const PinML& pins, const UnsignedM1D& Samples);

    /**
    @par Synopsis

    - TMU.SetPulseWidthMeasure (Pins, StartEdge, StartComparator, StopComparator);
    - TMU.SetPulseWidthMeasure (Pins, StartEdge, StartComparator, StopComparator, Samples);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure pulse width. This API needs
    to be used in conjunction with Start(). The Stop edge
    is the opposite of the StartEdge. If not specified the Samples
    defaults to 1.

    The measurement starts when the voltage or current level reaches the
    specified start comparator level at the start edge and stops when it reaches
    the stop comparator level at the stop edge. The comparators determine
    whether VOH/VOL or IOH/IOL are used in the start comparator and stop
    comparator path respectively. Measurements based on voltage or current comparison
    levels are determined by the measure mode, which can be configured using
    SetMeasureMode().

    Samples is defined as the number of single shot measurements to auto-retrigger.
    Users need to make sure that the signals to be measured and
    the arming for each sample is provided for long enough to collect
    all of the requested samples.

    When using the VI100, the valid number of samples is between 1 and 256.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
      @endrow
      @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 256. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetPulseWidthMeasure (MyPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, Samples);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasurePulseWidth() - Sets the TMU to measure the pulse width, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetPulseWidthMeasure    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,
     					      						    const TMUComparatorS&  StopComparator);											
    /** See @ref SetPulseWidthMeasure() */
    static  void    SetPulseWidthMeasure    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,
     					      						    const TMUComparatorS&  StopComparator, const UnsignedM&   Samples);												    										
    /** See @ref SetPulseWidthMeasure() */
    static  void    SetPulseWidthMeasure    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,
     					      						    const TMUComparatorS&  StopComparator, const UnsignedM1D&   Samples);

    /**
    @par Synopsis

    - TMU.SetDelayMeasure (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator);
    - TMU.SetDelayMeasure (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator, Samples);
    - TMU.SetDelayMeasure (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator, Direction);
    - TMU.SetDelayMeasure (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Samples );

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ PinML RefPins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @stackcell2{ ^,^ }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS StopEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @stackcell2{ ^,^ }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUDelayDirectionS Direction }
         @cell{ I }
         @stackcell4{ #TMU_DELAY_INPUT_TO_INPUT, #TMU_DELAY_INPUT_TO_OUTPUT, #TMU_DELAY_OUTPUT_TO_INPUT, #TMU_DELAY_OUTPUT_TO_OUTPUT   }
         @emptycell
         @emptycell
         @stackcell4{ X,X,X,X}
         @emptycell
         @emptycell
         @stackcell4{ *,*,*,*}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @stackcell4{ *,*,*,*}
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure delay. This API needs to be
    used in conjunction with Start(). The delay measured is between the
    start edge (StartEdge using StartComparator on RefPins) and the stop
    edge (StopEdge using StopComparator on Pins). The measurements based
    on voltage or current levels are determined by SetMeasureMode().
    The measured result will be negative if the stop edge occurs first.

    Samples is defined as the number of single shot measurements to auto-retrigger.
    Users need to make sure that the signals to be measured and
    the arming for each sample is provided for long enough to collect
    all of the requested samples.

    When performing a delay measurement with the PMVI<sub>x</sub>, the pins used in the measurement must be within a segment.
    Segment 1 includes pin 1 through 40, segment 2 includes pin 41 through 72.

    When performing a delay measurement with the VI100, the Pins and RefPins used in the measurement must be within a board.

    When performing cross segment or cross board delay measurements with PD3x, best practice is to perform measurements with pattern triggers to ensure synchronized measurement starts across PD3x segments and boards.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types
                 as indicated in the synopsis table. These pins are used for
                 the measurement stop edge. }
      @endrow
      @startrow
         @cell{ RefPins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as
                 indicated in the synopsis table. These pins are used for
                 the measurement start edge. }
      @endrow
      @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
      @endrow
      @startrow
         @cell{ StopEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
      @endrow
      @startrow
         @cell{ Direction }
         @cell{ #TMU_DELAY_DIRECTION }
         @cell{
               - #TMU_DELAY_INPUT_TO_INPUT
               - #TMU_DELAY_INPUT_TO_OUTPUT
               - #TMU_DELAY_OUTPUT_TO_INPUT
               - #TMU_DELAY_OUTPUT_TO_OUTPUT

               The input or output choice refers to whether the pin to
                be measured is driven by the DUT (output) or by the
                tester (input). The software applies calibration factors
                to account for the appropriate signal path delay.}
        @endrow
      @startrow
         @cell{ Samples }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetMeasureMode (MyPins, TMU_MEASURE_VOLTAGE);
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetDelayMeasure (MyPins, MyRefPins ,TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, Samples);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasureDelay() - Sets the TMU to measure the delay, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator);							
    /** See @ref SetDelayMeasure() */
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
                                       const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction);

    /** See @ref SetDelayMeasure() */
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const UnsignedM&  Samples);								 						
    /** See @ref SetDelayMeasure() */
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const UnsignedM1D& Samples);
    /** See @ref SetDelayMeasure() */
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&  Samples); 								
    /** See @ref SetDelayMeasure() */
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples);

    /**
    @par Synopsis

    - TMU.SetFrequencyMeasure (Pins, ExpectedFrequency);
    - TMU.SetFrequencyMeasure (Pins, ExpectedFrequency, Edge);
    - TMU.SetFrequencyMeasure (Pins, ExpectedFrequency, Edge, SamplesToAverage);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ ^, ^ }
         @stackcell2{ X, X}
         @stackcell2{ X, X}
         @stackcell2{ X, X}
         @stackcell2{ X, X}
         @stackcell2{ X, X}
         @stackcell2{ X, X}
         @emptycell
         @stackcell2{ X, X}
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToAverage }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure frequency. This API needs
    to be used in conjunction with Start(). If not specified the
    Edge defaults to #TMU_RISING_EDGE, the SamplesToAverage defaults to 1.

    The measurement starts when the voltage or current level reaches the
    specified VOH or IOH level and stops when it reaches VOH or IOH again
    at the next rising or falling edge, depending on which Edge is used.
    Measurements based on voltage or current comparison levels are determined
    by the measure mode, which can be configured using SetMeasureMode().

    The expected frequency is used to define the measurement period
    for counter-based instruments such as DPIN96, GX1<sub>x</sub>, VIS16 and VI1<sub>x</sub>;
    or to determine if mux mode is needed for instruments
    supporting those features (e.g. FXTMP, ATMP<sub>x</sub>, and QTMP).

    SamplesToAverage is defined as the number of period samples averaged
    in a Frequency measurement.

    When using the VI100, the valid number of samples is between 1 and 511.

    @note For GX1<sub>x</sub> the instrument driver uses the ExpectedFrequency parameter to automatically select the correct prescaler value based on the following information:
          - 1 for ExpectedFrequency \<= 66.7 MHz
          - 2 for 66.7 MHz \< ExpectedFrequency \< 166 MHz
          - 4 for 166 MHz \<= ExpectedFrequency \< 332 MHz
          - 8 for ExpectedFrequency \>= 332 MHz <BR>

    @note For GX1<sub>x</sub> when measuring frequencies above 66.7 MHz, the driver selects a prescaler value to ensure that the signal is high for a minimum of 7.5 ns and low for a minimum of 7.5 ns. <BR>
    For GX1<sub>x</sub> in the special case of measuring narrow pulse width signals below 66.7 MHz, using a higher ExpectedFrequency (e.g. 70 MHz) will 'nudge' the driver to a pre-scalar value of 2 when it would normally select 1. <BR>
    For GX1<sub>x</sub> the prescaler value set by SetPrescaler() is not used by this API.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 12.5% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ SamplesToAverage }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 511. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetFrequencyMeasure (MyPins, 20MHz, TMU_RISING_EDGE);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasureFrequency() - Sets the TMU to measure the frequency, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency);
    /** See @ref SetFrequencyMeasure() */
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency);
    /** See @ref SetFrequencyMeasure() */
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge);
    /** See @ref SetFrequencyMeasure() */
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge);
    /** See @ref SetFrequencyMeasure() */
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
    /** See @ref SetFrequencyMeasure() */
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage);
   					      					
    /**
    @par Synopsis

    - TMU.SetPeriodMeasure (Pins, ExpectedFrequency);
    - TMU.SetPeriodMeasure (Pins, ExpectedFrequency, Edge);
    - TMU.SetPeriodMeasure (Pins, ExpectedFrequency, Edge, SamplesToAverage);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ ^, ^ }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @stackcell2{ X, X }
         @emptycell
         @stackcell2{ X, X }
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToAverage }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure period. This API needs
    to be used in conjunction with Start(). If not specified the
    Edge defaults to #TMU_RISING_EDGE, the SamplesToAverage defaults to 1.

    The measurement starts when the voltage or current level reaches the
    specified VOH or IOH level and stops when it reaches VOH or IOH again
    at the next rising or falling edge, depending on which Edge is used.
    Measurements based on voltage or current comparison levels are determined
    by the measure mode, which can be configured using SetMeasureMode().

    The expected frequency is used to define the measurement period
    for counter-based instruments such as DPIN96, GX1<sub>x</sub>, VIS16 and VI1<sub>x</sub>;
    or to determine if mux mode is needed for instruments
    supporting those features (e.g. FXTMP, ATMP<sub>x</sub>, and QTMP).

    SamplesToAverage is defined as the number of period samples averaged
    in a Frequency measurement.

    When using the VI100, the valid number of samples is between 1 and 511.

    @note For GX1<sub>x</sub> the instrument driver uses the ExpectedFrequency parameter to automatically select the correct prescaler value based on the following information:
          - 1 for ExpectedFrequency \<= 66.7 MHz
          - 2 for 66.7 MHz \< ExpectedFrequency \< 166 MHz
          - 4 for 166 MHz \<= ExpectedFrequency \< 332 MHz
          - 8 for ExpectedFrequency \>= 332 MHz <BR>

    @note For GX1<sub>x</sub> when measuring frequencies above 66.7 MHz, the driver selects a prescaler value to ensure that the signal is high for a minimum of 7.5 ns and low for a minimum of 7.5 ns. <BR>
    For GX1<sub>x</sub> in the special case of measuring narrow pulse width signals below 66.7 MHz, using a higher ExpectedFrequency (e.g. 70 MHz) will 'nudge' the driver to a pre-scalar value of 2 when it would normally select 1. <BR>
    For GX1<sub>x</sub> the prescaler value set by SetPrescaler() is not used by this API.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ SamplesToAverage }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 511. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetPeriodMeasure (MyPins, 20MHz, TMU_RISING_EDGE);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasurePeriod() - Sets the TMU to measure the period, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM&   ExpectedFrequency);
    /** See @ref SetPeriodMeasure() */
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM1D& ExpectedFrequency);
    /** See @ref SetPeriodMeasure() */
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge);
    /** See @ref SetPeriodMeasure() */
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge);
    /** See @ref SetPeriodMeasure() */
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
    /** See @ref SetPeriodMeasure() */
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage);

    /**
    @par Synopsis

    - TMU.SetDutyCycleMeasure (Pins, ExpectedFrequency);
    - TMU.SetDutyCycleMeasure (Pins, ExpectedFrequency, Edge);
    - TMU.SetDutyCycleMeasure (Pins, ExpectedFrequency, Edge, SamplesToAverage);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @stackcell2{ X,X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToAverage }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure duty cycle. This API needs to
    be used in conjunction with Start().

    The measurement starts when the voltage or current level reaches the
    specified VOH or IOH level and stops when it reaches VOH or IOH again
    at the next rising or falling edge, depending on which Edge is used.
    If not specified the Edge defaults to #TMU_RISING_EDGE. Measurements
    based on voltage or current comparison levels are determined by the
    measure mode, which can be configured using SetMeasureMode().

    The expected frequency will be used to determine if muxed mode is needed to
    perform the measurement. SamplesToAverage is defined as the number of
    samples averaged in a DutyCyle measurement.

    When using the VI100, the valid number of samples is between 1 and 255.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ SamplesToAverage }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 255. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetDutyCycleMeasure (MyPins, 20MHz, TMU_RISING_EDGE);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasureDutyCycle() - Sets the TMU to measure the duty cycle, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency);
    /** See @ref SetDutyCycleMeasure() */
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency);
    /** See @ref SetDutyCycleMeasure() */
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge);
    /** See @ref SetDutyCycleMeasure() */
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge);
    /** See @ref SetDutyCycleMeasure() */
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
    /** See @ref SetDutyCycleMeasure() */
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage);

    /**
    @par Synopsis

    - TMU.SetDigitizeMeasure (Pins, ExpectedFrequency, Mode);
    - TMU.SetDigitizeMeasure (Pins, ExpectedFrequency, SamplesToCapture, Mode);
    - TMU.SetDigitizeMeasure (Pins, ExpectedFrequency, SamplesToCapture, Edge, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToCapture }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @stackcell2{ ^,^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUDigitizeModeS Mode }
         @cell{ I }
         @stackcell2{ #TMU_DIGITIZE_ABSOLUTE, #TMU_DIGITIZE_RELATIVE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @emptycell
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X,X}
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure digitize. This API needs to
    be used in conjunction with Start().

    If not specified the Edge defaults to #TMU_RISING_EDGE. When events
    are digitized, all edges for the specified input are captured and
    stored. Events are based on the VOH or IOH compare level, depending on
    whether the measure mode is #TMU_MEASURE_VOLTAGE or #TMU_MEASURE_CURRENT.

    The expected frequency will be used to determine if muxed mode is needed to
    perform the measurement.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ SamplesToCapture }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 512. }
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #TMU_DIGITIZE_MODE }
         @cell{
               - #TMU_DIGITIZE_ABSOLUTE
               - #TMU_DIGITIZE_RELATIVE }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

    TMU.SetDigitizeMeasure (MyPins, 10MHz, Samples, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE);
    // start pattern
    TMU.Start (MyPins);

    FloatM1D Average;
    if (TMU.Wait(MyPins).AnyEqual(false))
      TMU.ReadMeasureAverage(MyPins, Average, 0.0);

    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - Start() - This API initiates the measurement.
    - MeasureDigitize() - Sets the TMU to measure digitize, starts the measurements and returns the results.
    - ReadMeasureAverage() - Returns the averaged results of the measurement.
    - ReadMeasureSamples() - Returns results of the measurement.
    */
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUDigitizeModeS&  Mode);
    /** See @ref SetDigitizeMeasure() */
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUDigitizeModeS&  Mode);
    /** See @ref SetDigitizeMeasure() */
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUDigitizeModeS&  Mode);
    /** See @ref SetDigitizeMeasure() */
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUDigitizeModeS&  Mode);
    /** See @ref SetDigitizeMeasure() */
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode);
    /** See @ref SetDigitizeMeasure() */
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode);

    /**
    @par Synopsis

    - TMU.SetupWaveformMeasure (Pins, Mode, RiseLevel, FallLevel, DUTWaveformPeriod, WaveformResolution, WaveformType, Samples);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUMeasureModeS Mode }
         @cell{ I }
         @stackcell2{ #TMU_MEASURE_SE, #TMU_MEASURE_DIFF }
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
         @stackcell2{ X,X }
         @emptycell
      @endrow
      @startrow
         @cell{ #TMULevelStruct RiseLevel }
         @cell{ I }
         @cell{ Rising edge levels setup }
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
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ #TMULevelStruct FallLevel }
         @cell{ I }
         @cell{ Falling edge levels setup }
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
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatS DUTWaveformPeriod }
         @cell{ I }
         @cell{ DUT waveform period to capture for single-shot measurement.<br>DUT repeating waveform period for undersampling measurement. }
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
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatS WaveformResolution }
         @cell{ I }
         @cell{ Minimum waveform capture sample rate resolution }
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
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUWaveformTypeS WaveformType }
         @cell{ I }
         @stackcell2{ #TMU_WAVEFORM_REPETITIVE, #TMU_WAVEFORM_SINGLE_SHOT }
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
         @stackcell2{ X,X }
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement (default = 1) }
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
         @cell{ X }
         @emptycell
      @endrow
    @endtable

    @par Description

    This statement setup the instrument for performing waveform measurements.
    This API needs to be used in conjunction with Start().

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                               10);                      // Samples
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read rise time measurement average result
     FloatM1D RiseTimeAverage;
     TMU.ReadMeasureRiseTimeAverage(Pins, TMU_CMP_LOW, TMU_CMP_HIGH, RiseTimeAverage, simRiseTimeAverage);

     // To read fall time measurement average result
     FloatM1D FallTimeAverage;
     TMU.ReadMeasureFallTimeAverage(Pins, TMU_CMP_HIGH, TMU_CMP_LOW, FallTimeAverage, simFallTimeAverage);

     // To read duty cycle measurement average result
     FloatM1D DutyCycleAverage;
     TMU.ReadMeasureDutyCycleAverage(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, DutyCycleAverage, simDutyCycleAverage);

     // To read pulse width measurement average result
     FloatM1D PulseWidthAverage;
     TMU.ReadMeasurePulseWidthAverage(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, PulseWidthAverage, simPulseWidthAverage);

     // To read propagation delay measurement average result
     FloatM1D PropDelayAverage;
     TMU.ReadMeasureDelayAverage(Pins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, PropDelayAverage, simPropDelayAverage);

     // To read rise time measurement samples
     FloatM2D RiseTimeSamples;
     TMU.ReadMeasureRiseTimeSamples(Pins, TMU_CMP_LOW, TMU_CMP_HIGH, RiseTimeSamples, simRiseTimeSamples);

     // To read fall time measurement samples
     FloatM2D FallTimeSamples;
     TMU.ReadMeasureFallTimeSamples(Pins, TMU_CMP_HIGH, TMU_CMP_LOW, FallTimeSamples, simFallTimeSamples);

     // To read duty cycle measurement samples
     FloatM2D DutyCycleSamples;
     TMU.ReadMeasureDutyCycleSamples(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, DutyCycleSamples, simDutyCycleSamples);

     // To read pulse width measurement samples
     FloatM2D PulseWidthSamples;
     TMU.ReadMeasurePulseWidthSamples(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, PulseWidthSamples, simPulseWidthSamples);

     // To read propagation delay measurement samples
     FloatM2D PropDelaySamples;
     TMU.ReadMeasureDelaySamples(Pins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_INPUT_TO_OUTPUT, PropDelaySamples, simPropDelaySamples);

     // To read raw measurement waveform count
     UnsignedM1D WFCounts;
     TMU.ReadMeasureWaveformCount(Pins, WFCounts, simWFCounts);

     // To read raw time sampled measurement waveform
     // User could apply custom filter, post processing on raw waveform data
     FloatS WFSampleRate;
     FloatM2D WFData;
     TMU.ReadMeasureWaveform(Pins, WFSampleRate, WFData, simWFData);

     // To read raw reference waveform count
     UnsignedM1D RefWFCounts;
     TMU.ReadReferenceWaveformCount(Pins, RefWFCounts, simRefWFCounts);

     // To read raw time sampled reference waveform
     // User could apply custom filter, post processing on raw waveform data
     FloatS RefWFSampleRate;
     FloatM2D RefWFData;
     TMU.ReadReferenceWaveform(Pins, RefWFSampleRate, RefWFData, simRefWFData);

    @endcode

    @par See Also

     - Start() - This API initiates the measurement.
     - GetMeasurementType() - Retrieves the current measure type.
     - ReadMeasureDelayAverage() - Returns the averaged propagation delay waveform measurement for the given pins.
     - ReadMeasureDelaySamples() - Returns the propagation delay waveform measurement samples for the given pins.
     - ReadMeasureDutyCycleAverage() - Returns the averaged duty cycle waveform measurement for the given pins.
     - ReadMeasureDutyCycleSamples() - Returns the duty cycle waveform measurement samples for the given pins.
     - ReadMeasureFallTimeAverage() - Returns the averaged fall time waveform measurement for the given pins.
     - ReadMeasureFallTimeSamples() - Returns the fall time waveform measurement samples for the given pins.
     - ReadMeasurePulseWidthAverage() - Returns the averaged pulse width waveform measurement for the given pins.
     - ReadMeasurePulseWidthSamples() - Returns the pulse width waveform measurement samples for the given pins.
     - ReadMeasureRiseTimeAverage() - Returns the averaged rise time waveform measurement for the given pins.
     - ReadMeasureRiseTimeSamples() - Returns the rise time waveform measurement samples for the given pins.
     - ReadMeasureWaveform() - Returns the raw measured waveform for the given pins.
     - ReadMeasureWaveformCount() - Returns the raw measured waveform count for the given pins.
     - ReadReferenceWaveform() - Returns the raw reference waveform for the given pins.
     - ReadReferenceWaveformCount() - Returns the raw reference waveform count for the given pins.
    */
    static void SetupWaveformMeasure (const PinML& Pins, const TMUMeasureModeS& Mode, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel, const FloatS& DUTWaveformPeriod, const FloatS& WaveformResolution, const TMUWaveformTypeS& WaveformType, const UnsignedS& Samples = UnsignedS(1));

    /** @} */

    /** @defgroup TMU_meas TMU Measure Statements
    @{
    @ingroup TMUAPIs
    */
 // 4a. MEASURE Statements

    /**
    @par Synopsis

    - TMU.MeasureRiseTime (Pins, Results, SimulatedValue);
    - TMU.MeasureRiseTime (Pins, Samples, ResultsM2D, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results from the measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D ResultsM2D }
         @cell{ O }
         @cell{ Array of results from the measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure the Rise Time. Starts
    the measurements and returns the results.

    The measurement of rise time starts when the voltage or current
    level rises to the specified VOL or IOL level and stops when it
    reaches VOH or IOH. Measurements based on voltage or current
    comparison levels are determined by the measure mode, which can
    be configured using SetMeasureMode().

    Samples is defined as number of single shot measurements to auto-retrigger. Users
    need to make sure that the signals to be measured and the arming
    for each sample is provided for long enough to collect all of the requested samples.

    When using the VI100, the valid number of samples is between 1 and 256.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 256. }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ A multi-site float that represents the results of the measurement. }
      @endrow
      @startrow
         @cell{ ResultsM2D }
         @emptycell
         @cell{ A multi-site array that represents the results of the measurement. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code

    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasureRiseTime (MyPins, Results, 0.0);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - SetRiseTimeMeasure() - Sets the TMU to measure the Rise Time.
    */
    static  void    MeasureRiseTime      (const PinM&  pin , FloatM&   Results,  const FloatM&   SimulatedValue );
    /** See @ref MeasureRiseTime() */
    static  void    MeasureRiseTime      (const PinML& pins, FloatM1D& Results,  const FloatM&   SimulatedValue );
    /** See @ref MeasureRiseTime() */
    static  void    MeasureRiseTime      (const PinML& pins, FloatM1D& Results,  const FloatM1D& SimulatedValue );

    /** See @ref MeasureRiseTime() */
    static  void    MeasureRiseTime      (const PinM&  pin , const UnsignedM&   Samples,  FloatM1D& Results,  const FloatM&   SimulatedValue );
    /** See @ref MeasureRiseTime() */
    static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM&   Samples,  FloatM2D& Results,  const FloatM&   SimulatedValue );
    /** See @ref MeasureRiseTime() */
    static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results,  const FloatM&   SimulatedValue );
    /** See @ref MeasureRiseTime() */
    static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results,  const FloatM2D& SimulatedValue );
  //   static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM1D& Results,  const FloatM1D& SimulatedValue );    //not supported

	/**
	@par Synopsis
	
	- TMU.MeasureFallTime (Pins, Results, SimulatedValue);
	- TMU.MeasureFallTime (Pins, Samples, ResultsM2D, SimulatedValue);
	
	@starttable
	  @startrow
	     @header{ Argument }
	     @header{ In/Out }
	     @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
	  @endrow
	  @startrow
	     @cell{ PinML Pins }
	     @cell{ I }
	     @cell{ Valid digital or TMU pins }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ UnsignedM1D Samples }
	     @cell{ I }
	     @cell{ The number of samples for a measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D Results }
	     @cell{ O }
	     @cell{ Results from the measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM2D ResultsM2D }
	     @cell{ O }
	     @cell{ Array of results from the measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D SimulatedValue }
	     @cell{ I }
	     @cell{ A simulated value }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	@endtable ^ - Supported on FX provided FXTMP is installed.
	
	@par Description
	
	This statement sets the TMU to measure the Fall Time. Starts
	the measurements and returns the results.

   The measurement of fall time starts when the voltage or current
   level falls to the specified VOH or IOH level and stops when it
   reaches VOL or IOL. Measurements based on voltage or current
   comparison levels are determined by the measure mode, which can
   be configured using SetMeasureMode().

   Samples is defined as number of single shot measurements to auto-retrigger. Users
	need to make sure that the signals to be measured and the arming
	for each sample is provided for long enough to collect all of the requested samples.

   When using the VI100, the valid number of samples is between 1 and 256.
	
	@starttable
	  @startrow
	     @header{ Argument }
	     @header{ Spec Name }
	     @header{ Description }
	  @endrow
	  @startrow
	     @cell{ Pins }
	     @emptycell
	     @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
	  @endrow
	  @startrow
	     @cell{ Samples }
	     @cell{ TMU_MEASURE_SAMPLES_SPEC }
	     @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 256. }
	  @endrow
	  @startrow
	     @cell{ Results }
	     @emptycell
	     @cell{ A multi-site float that represents the results of the measurement. }
	  @endrow
	  @startrow
	     @cell{ ResultsM2D }
	     @emptycell
	     @cell{ A multi-site array that represents the results of the measurement. }
	  @endrow
	  @startrow
	     @cell{ SimulatedValue }
	     @emptycell
	     @cell{ A simulated value. In simulator mode this value is
	            returned back as a measurement result if it's not
	            overridden by an active simulator database. If #UTL_VOID
	            is passed\, the instrument drivers will be called
	            to produce a simulated result (typically zero). }
	  @endrow
	@endtable
	
	@par Errors
	
	- #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
	
	- #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
	set a parameter to a value that is outside of the range for the specified pins.
	
	@par Examples
	
	@code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasureFallTime (MyPins, Results, 0.0);

	@endcode
	
	@par See Also
	
   - SetMeasureMode() - Sets the measure mode.
	- GetMeasurementType() - Retrieves the current measure type.
   - SetFallTimeMeasure() - Sets the TMU to measure the Fall Time.
    */
	static  void    MeasureFallTime      (const PinM&  pin , FloatM&   Results, const FloatM&   SimulatedValue );
    /** See @ref MeasureFallTime() */
    static  void    MeasureFallTime      (const PinML& pins, FloatM1D& Results, const FloatM&   SimulatedValue );
    /** See @ref MeasureFallTime() */
    static  void    MeasureFallTime      (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValue );

    /** See @ref MeasureFallTime() */
    static  void    MeasureFallTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM2D& SimulatedValue );

    /** See @ref MeasureFallTime() */
	static  void    MeasureFallTime      (const PinM&  pin , const UnsignedM&   Samples,  FloatM1D& Results, const FloatM&   SimulatedValue );
    /** See @ref MeasureFallTime() */
    static  void    MeasureFallTime      (const PinML& pins, const UnsignedM&   Samples,  FloatM2D& Results, const FloatM&   SimulatedValue );
    /** See @ref MeasureFallTime() */
    static  void    MeasureFallTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM&   SimulatedValue );

    /**
    @par Synopsis

    - TMU.MeasurePulseWidth (Pins, StartEdge, StartComparator, StopComparator, Results, SimulatedValue);
    - TMU.MeasurePulseWidth (Pins, StartEdge, StartComparator, StopComparator, Samples, ResultsM2D, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results from the measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D ResultsM2D }
         @cell{ O }
         @cell{ Array of results from the measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure the pulse width. Starts
    the measurements and returns the results. Samples is defined
    as number of single shot measurements to auto-retrigger. If
    samples is greater than 1 you can read the results into an array
    ResultsM2D. Users need to make sure that the signals to be
    measured and the arming for each sample is provided for long
    enough to collect all of the requested samples. The Stop edge
    is the opposite of the StartEdge.

    The measurement starts when the voltage or current level reaches the
    specified start comparator level at the start edge and stops when it reaches
    the stop comparator level at the stop edge. The comparators determine
    whether VOH/VOL or IOH/IOL are used in the start comparator and stop
    comparator path respectively. Measurements based on voltage or current comparison
    levels are determined by the measure mode, which can be configured using
    SetMeasureMode().

    When using the VI100, the valid number of samples is between 1 and 256.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
      @endrow
      @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 256. }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ A multi-site float that represents the results of the measurement. }
      @endrow
      @startrow
         @cell{ ResultsM2D }
         @emptycell
         @cell{ A multi-site array that represents the results of the measurement. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasurePulseWidth (MyPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, Samples, ResultsM2D, 0.0);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - SetPulseWidthMeasure() - Sets the TMU to measure the pulse width.
    */
    static  void    MeasurePulseWidth    (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
     					  FloatM& Results,   const FloatM&   SimulatedValue);					
    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  FloatM1D& Results, const FloatM&   SimulatedValue);					
    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  FloatM1D& Results, const FloatM1D&   SimulatedValue);	

    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
     					  const UnsignedM&   Samples, FloatM1D& Results,   const FloatM&   SimulatedValue);					
    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  const UnsignedM&   Samples, FloatM2D& Results, const FloatM&   SimulatedValue);
    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  const UnsignedM&   Samples, FloatM2D& Results, const FloatM2D&   SimulatedValue);
    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  const UnsignedM1D& Samples, FloatM2D& Results, const FloatM&   SimulatedValue);					   					   			   					   											    										
//    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
//     					  const UnsignedM1D& Samples, FloatM2D& Results, const FloatM1D& SimulatedValue);
    /** See @ref MeasurePulseWidth() */
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
     					  const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);					  	
											
	/**
	@par Synopsis
	
	- TMU.MeasureDelay (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator, Results, SimulatedValue );
	- TMU.MeasureDelay (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator, Samples, Results, SimulatedValue );
	- TMU.MeasureDelay (Pins, RefPins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Samples, Results, SimulatedValue );
	
	@starttable
	  @startrow
	     @header{ Argument }
	     @header{ In/Out }
	     @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
	  @endrow
	  @startrow
	     @cell{ PinML Pins }
	     @cell{ I }
	     @cell{ Valid digital or TMU pins }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ PinML RefPins }
	     @cell{ I }
	     @cell{ Valid digital or TMU pins }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ #TMUEdgeTypeS StartEdge }
	     @cell{ I }
	     @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @cell{ X }
	     @stackcell2{ ^,^ }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @emptycell
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @stackcell2{ X,X }
	  @endrow
	  @startrow
	     @cell{ #TMUComparatorS StartComparator }
	     @cell{ I }
	     @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @cell{ X }
	     @stackcell2{ ^,^ }
	     @stackcell2{ *,* }
	     @stackcell2{ X,X }
	     @emptycell
	     @emptycell
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @stackcell2{ X,X }
	  @endrow
	  @startrow
	     @cell{ #TMUEdgeTypeS StopEdge }
	     @cell{ I }
	     @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @cell{ X }
	     @stackcell2{ ^,^ }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @emptycell
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @stackcell2{ X,X }
	  @endrow
	  @startrow
	     @cell{ #TMUComparatorS StopComparator }
	     @cell{ I }
	     @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_LOW }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @cell{ X }
	     @stackcell2{ ^,^ }
	     @stackcell2{ *,* }
	     @stackcell2{ X,X }
	     @emptycell
	     @emptycell
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @stackcell2{ X,X }
	  @endrow
	  @startrow
	     @cell{ #TMUDelayDirectionS Direction }
	     @cell{ I }
	     @stackcell4{ #TMU_DELAY_INPUT_TO_INPUT, #TMU_DELAY_INPUT_TO_OUTPUT, #TMU_DELAY_OUTPUT_TO_INPUT, #TMU_DELAY_OUTPUT_TO_OUTPUT   }
	     @emptycell
	     @emptycell
	     @stackcell4{ X,X,X,X}
	     @emptycell
	     @stackcell4{ *,*,*,* }
	     @stackcell4{ *,*,*,* }
	     @emptycell
	     @emptycell
	     @stackcell4{ *,*,*,* }
	     @stackcell4{ *,*,*,* }
	     @emptycell
	     @stackcell4{ *,*,*,* }
	  @endrow
	  @startrow
	     @cell{ UnsignedM1D Samples }
	     @cell{ I }
	     @cell{ The number of samples for a measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D Results }
	     @cell{ O }
	     @cell{ Results from the measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM2D ResultsM2D }
	     @cell{ O }
	     @cell{ Array of results from the measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D SimulatedValue }
	     @cell{ I }
	     @cell{ A simulated value }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	@endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.
	
	@par Description
	
	This statement sets the TMU to measure the delay. Starts the
	measurements and returns the results.  The delay measured is between the
   start edge (StartEdge using StartComparator on RefPins) and the stop
   edge (StopEdge using StopComparator on Pins). The measurements based
   on voltage or current levels are determined by SetMeasureMode().
   The measured result will be negative if the stop edge occurs first.

   Samples is defined as the number of single shot measurements to
   auto-retrigger. If samples is greater than 1 you can read the
   results into an array ResultsM2D.
	Users need to make sure that the signals to be measured
	and the arming for each sample is provided for long enough to
	collect all of the requested samples.

   When performing a delay measurement with the PMVI<sub>x</sub>, the pins used in the measurement must be within a segment.
   Segment 1 includes pin 1 through 40, segment 2 includes pin 41 through 72.

   When performing a delay measurement with the VI100, the Pins and RefPins used in the measurement must be within a board.

	When performing cross segment or cross board delay measurements with PD3x, best practice
	is to perform measurements with pattern triggers to ensure synchronized measurement starts across PD3x segments and boards.
	
	@starttable
	  @startrow
	     @header{ Argument }
	     @header{ Spec Name }
	     @header{ Description }
	  @endrow
	  @startrow
	     @cell{ Pins }
	     @emptycell
	     @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
	  @endrow
	  @startrow
	     @cell{ RefPins }
	     @emptycell
	     @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
	  @endrow
	  @startrow
	     @cell{ StartEdge }
	     @cell{ #TMU_EDGE_TYPE }
	     @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
	  @endrow
	  @startrow
	     @cell{ StartComparator }
	     @cell{ #TMU_COMPARATOR }
	     @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
	  @endrow
	  @startrow
	     @cell{ StopEdge }
	     @cell{ #TMU_EDGE_TYPE }
	     @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
	  @endrow
	  @startrow
	     @cell{ StopComparator }
	     @cell{ #TMU_COMPARATOR }
	     @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW }
	  @endrow
	  @startrow
	     @cell{ Direction }
	     @cell{ #TMU_DELAY_DIRECTION }
	     @cell{
               - #TMU_DELAY_INPUT_TO_INPUT
               - #TMU_DELAY_INPUT_TO_OUTPUT
               - #TMU_DELAY_OUTPUT_TO_INPUT
               - #TMU_DELAY_OUTPUT_TO_OUTPUT

               This argument is supported only by the FX-TMP.
               For FX-TMP, calibration factors are applied depending upon whether
               the pins are input (sourced by the tester) or output
               (sourced by the DUT). All other instruments ignore this
               argument and provide #TMU_DELAY_OUTPUT_TO_OUTPUT behavior. }
	  @endrow
	  @startrow
	     @cell{ Samples }
	     @cell{ TMU_MEASURE_SAMPLES_SPEC }
	     @cell{ A positive number of samples requested in a measurement. }
	  @endrow
	  @startrow
	     @cell{ Results }
	     @emptycell
	     @cell{ A multi-site float that represents the results of the measurement. }
	  @endrow
	  @startrow
	     @cell{ ResultsM2D }
	     @emptycell
	     @cell{ A multi-site array that represents the results of the measurement. }
	  @endrow
	  @startrow
	     @cell{ SimulatedValue }
	     @emptycell
	     @cell{ A simulated value. In simulator mode this value is
	            returned back as a measurement result if it's not
	            overridden by an active simulator database. If #UTL_VOID
	            is passed\, the instrument drivers will be called
	            to produce a simulated result (typically zero). }
	  @endrow
	@endtable
	
	@par Errors
	
	- #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
	
	- #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
	set a parameter to a value that is outside of the range for the specified pins.
	
	@par Examples
	
	@code
    TMU.SetMeasureMode (MyPins, TMU_MEASURE_VOLTAGE);
    // start pattern
    TMU.MeasureDelay (MyPins, MyRefPins ,TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, MyResults, 0.0);
	@endcode
	
	@par See Also
	
	- SetMeasureMode() - Sets the measure mode.
	- GetMeasurementType() - Retrieves the current measure type.
	- SetDelayMeasure() - Sets the TMU to measure the delay.
    */
	static  void    MeasureDelay         (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, FloatM&   Results, const FloatM& SimulatedValue);
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM& SimulatedValue);						
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);									 						

    /** See @ref MeasureDelay() */
	static  void    MeasureDelay         (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM&    Samples, FloatM1D&   Results, const FloatM& SimulatedValue);
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM&    Samples, FloatM2D& Results, const FloatM& SimulatedValue);		
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM1D&  Samples, FloatM2D& Results, const FloatM& SimulatedValue);						
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM&    Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);									 						
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM1D&  Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);
					
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&   Samples, FloatM1D&   Results, const FloatM&  SimulatedValue);
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&   Samples, FloatM2D& Results, const FloatM&   SimulatedValue); 	
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&   Samples, FloatM2D& Results, const FloatM2D& SimulatedValue); 	
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM&   SimulatedValue); 						   					   							
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
    				    const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);
    /** See @ref MeasureDelay() */
    static  void    MeasureDelay         (const PinML& pins,  const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
    				    const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);					

	/**
	@par Synopsis
	
	- TMU.MeasureFrequency (Pins, ExpectedFrequency, Edge, SamplesToAverage, Results, SimulatedValue);
	
	@starttable
	  @startrow
	     @header{ Argument }
	     @header{ In/Out }
	     @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
	  @endrow
	  @startrow
	     @cell{ PinML Pins }
	     @cell{ I }
	     @cell{ Valid digital or TMU pins }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D ExpectedFrequency }
	     @cell{ I }
	     @cell{ Expected Frequency }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ * }
	     @cell{ X }
	     @emptycell
	     @cell{ * }
	  @endrow
	  @startrow
	     @cell{ #TMUEdgeTypeS Edge }
	     @cell{ I }
	     @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @stackcell2{ ^,^ }
	     @stackcell2{ *,* }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @stackcell2{ X,X }
	     @emptycell
	     @stackcell2{ X,X }
	  @endrow
	  @startrow
	     @cell{ UnsignedM1D SamplesToAverage }
	     @cell{ I }
	     @cell{ The number of samples for a measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @emptycell
	     @cell{ X }
	     @emptycell
	     @emptycell
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D Results }
	     @cell{ O }
	     @cell{ Results from the measurement }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	  @startrow
	     @cell{ FloatM1D SimulatedValue }
	     @cell{ I }
	     @cell{ A simulated value }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ ^ }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @cell{ X }
	     @emptycell
	     @cell{ X }
	  @endrow
	@endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.
	
	@par Description
	
	This statement sets the TMU to measure the frequency. Starts
	the measurements and returns the results.

   The measurement starts when the voltage or current level reaches the
   specified VOH or IOH level and stops when it reaches VOH or IOH again
   at the next rising or falling edge, depending on which Edge is used.
   Measurements based on voltage or current comparison levels are determined
   by the measure mode, which can be configured using SetMeasureMode().
	
	The expected frequency is used to define the measurement period
    for counter-based instruments such as DPIN96, GX1<sub>x</sub>, VIS16 and VI1<sub>x</sub>;
    or to determine if mux mode is needed for instruments
    supporting those features (e.g. FXTMP, ATMP<sub>x</sub>, and QTMP).

    SamplesToAverage is defined as the number of period samples averaged
    in a Frequency measurement.

    When using the VI100, the valid number of samples is between 1 and 511.

    @note For GX1<sub>x</sub> the instrument driver uses the ExpectedFrequency parameter to automatically select the correct prescaler value based on the following information:
          - 1 for ExpectedFrequency \<= 66.7 MHz
          - 2 for 66.7 MHz \< ExpectedFrequency \< 166 MHz
          - 4 for 166 MHz \<= ExpectedFrequency \< 332 MHz
          - 8 for ExpectedFrequency \>= 332 MHz <BR>

    @note For GX1<sub>x</sub> when measuring frequencies above 66.7 MHz, the driver selects a prescaler value to ensure that the signal is high for a minimum of 7.5 ns and low for a minimum of 7.5 ns. <BR>
    For GX1<sub>x</sub> in the special case of measuring narrow pulse width signals below 66.7 MHz, using a higher ExpectedFrequency (e.g. 70 MHz) will 'nudge' the driver to a pre-scalar value of 2 when it would normally select 1. <BR>
    For GX1<sub>x</sub> the prescaler value set by SetPrescaler() is not used by this API.

	@starttable
	  @startrow
	     @header{ Argument }
	     @header{ Spec Name }
	     @header{ Description }
	  @endrow
	  @startrow
	     @cell{ Pins }
	     @emptycell
	     @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
	  @endrow
	  @startrow
	     @cell{ ExpectedFrequency }
	     @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
	  @endrow
	  @startrow
	     @cell{ Edge }
	     @cell{ #TMU_EDGE_TYPE }
	     @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
	  @endrow
	  @startrow
	     @cell{ SamplesToAverage }
	     @cell{ TMU_MEASURE_SAMPLES_SPEC }
	     @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 511. }
	  @endrow
	  @startrow
	     @cell{ Results }
	     @emptycell
	     @cell{ A multi-site float that represents the average frequency. }
	  @endrow
	  @startrow
	     @cell{ SimulatedValue }
	     @emptycell
	     @cell{ A simulated value. In simulator mode this value is
	            returned back as a measurement result if it's not
	            overridden by an active simulator database. If #UTL_VOID
	            is passed\, the instrument drivers will be called
	            to produce a simulated result (typically zero). }
	  @endrow
	@endtable
	
	@par Errors
	
	- #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
	
	- #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
	set a parameter to a value that is outside of the range for the specified pins.
	
	@par Examples
	
	@code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasureFrequency (MyPins, 20MHz, TMU_RISING_EDGE, 100, MyResults, 0.0);
	@endcode

	@par See Also

  - SetMeasureMode() - Sets the measure mode.
  - GetMeasurementType() - Retrieves the current measure type.
  - SetFrequencyMeasure() - Sets the TMU to measure the frequency.
    */
    static  void    MeasureFrequency     (const PinM&  pin , const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM&   Results,  const FloatM&   SimulatedValues );
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM1D& SimulatedValues );
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D& ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results,  const FloatM1D& SimulatedValues );
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
       					   FloatM& Results, const FloatM& SimulatedValue);
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM& SimulatedValue);    					
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM1D& SimulatedValue);
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
       					   FloatM1D& Results, const FloatM& SimulatedValue);							   					   					   				
    /** See @ref MeasureFrequency() */
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
       					   FloatM1D& Results, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis

    - TMU.MeasurePeriod (Pins, ExpectedFrequency, Edge, SamplesToAverage, Results, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @stackcell2{ *,* }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToAverage }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results from the measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - Not supported, but no fault will be set.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure the period. Starts the measurements
    and returns the results.

    The measurement starts when the voltage or current level reaches the
    specified VOH or IOH level and stops when it reaches VOH or IOH again
    at the next rising or falling edge, depending on which Edge is used.
    Measurements based on voltage or current comparison levels are determined
    by the measure mode, which can be configured using SetMeasureMode().
	
	 The expected frequency is used to define the measurement period
    for counter-based instruments such as DPIN96, GX1<sub>x</sub>, VIS16 and VI1<sub>x</sub>;
    or to determine if mux mode is needed for instruments
    supporting those features (e.g. FXTMP, ATMP<sub>x</sub>, and QTMP).

    SamplesToAverage is defined as the number of period samples averaged
    in a Frequency measurement.

    When using the VI100, the valid number of samples is between 1 and 511.

    @note For GX1<sub>x</sub> the instrument driver uses the ExpectedFrequency parameter to automatically select the correct prescaler value based on the following information:
          - 1 for ExpectedFrequency \<= 66.7 MHz
          - 2 for 66.7 MHz \< ExpectedFrequency \< 166 MHz
          - 4 for 166 MHz \<= ExpectedFrequency \< 332 MHz
          - 8 for ExpectedFrequency \>= 332 MHz <BR>

    @note For GX1<sub>x</sub> when measuring frequencies above 66.7 MHz, the driver selects a prescaler value to ensure that the signal is high for a minimum of 7.5 ns and low for a minimum of 7.5 ns. <BR>
    For GX1<sub>x</sub> in the special case of measuring narrow pulse width signals below 66.7 MHz, using a higher ExpectedFrequency (e.g. 70 MHz) will 'nudge' the driver to a pre-scalar value of 2 when it would normally select 1. <BR>
    For GX1<sub>x</sub> the prescaler value set by SetPrescaler() is not used by this API.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ SamplesToAverage }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 511. }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ A multi-site float that represents the average period. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasurePeriod (MyPins, 40MHz, TMU_RISING_EDGE, 100, MyResults, 0.0);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - SetPeriodMeasure() - Sets the TMU to measure the period.
    */

    static  void    MeasurePeriod        (const PinM&  pin , const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM&   Results,  const FloatM&   SimulatedValues );
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM1D& SimulatedValues );
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D& ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results,  const FloatM1D& SimulatedValues );
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinM&  pin , const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
       					   FloatM& Results, const FloatM& SimulatedValue);
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM& SimulatedValue);
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM1D& SimulatedValue); 					
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM& SimulatedValue); 						   				
    /** See @ref MeasurePeriod() */
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
      					   FloatM1D& Results, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis

    - TMU.MeasureDutyCycle (Pins, ExpectedFrequency, Edge, SamplesToAverage, Results, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ * }
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @stackcell2{ X,X }
         @emptycell
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @emptycell
         @stackcell2{ X,X }
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToAverage }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results from the measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - The field is ignored by instrument driver.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure the duty cycle. Starts
    the measurements and returns the results.

    The measurement starts when the voltage or current level reaches the
    specified VOH or IOH level and stops when it reaches VOH or IOH again
    at the next rising or falling edge, depending on which Edge is used.
    If not specified the Edge defaults to #TMU_RISING_EDGE. Measurements
    based on voltage or current comparison levels are determined by the
    measure mode, which can be configured using SetMeasureMode().

    The expected frequency will be used to determine if muxed mode is
    needed to perform the measurement. SamplesToAverage is defined as
    the number of samples averaged in a DutyCyle measurement.

    When using the VI100, the valid number of samples is between 1 and 255.

    The result of this duty-cycle statement will be a number between 0.0
    and 100% denoting the percentage of the period in which the signal is
    asserted. For example, 30 measured on a rising edge would mean that
    the pulse was high for 30% of the period measured; 30 measured on a
    falling edge would mean the signal was low for 30% of the period measured.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if muxed mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ SamplesToAverage }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 255. }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ A multi-site float that represents the average DutyCycle. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasureDutyCycle (MyPins, 30MHz, TMU_RISING_EDGE, 100, MyResults, 0.0);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - SetDutyCycleMeasure() - Sets the TMU to measure the duty cycle.
    */
    static  void    MeasureDutyCycle     (const PinM&  pin , const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
       					   FloatM& Results, const FloatM& SimulatedValue);
    /** See @ref MeasureDutyCycle() */
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
    					   FloatM1D& Results, const FloatM& SimulatedValue); 					
    /** See @ref MeasureDutyCycle() */
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
    					   FloatM1D& Results, const FloatM1D& SimulatedValue);
    /** See @ref MeasureDutyCycle() */
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
    					   FloatM1D& Results, const FloatM& SimulatedValue); 					
    /** See @ref MeasureDutyCycle() */
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
    					   FloatM1D& Results, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis

    - TMU.MeasureDigitize (Pins, ExpectedFrequency, SamplesToCapture, Edge, Mode, Results, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ExpectedFrequency }
         @cell{ I }
         @cell{ Expected Frequency }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ * }
         @emptycell
         @emptycell
         @cell{ * }
         @cell{ X }
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ UnsignedM1D SamplesToCapture }
         @cell{ I }
         @cell{ The number of samples for a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeS Edge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ #TMUDigitizeModeS Mode }
         @cell{ I }
         @stackcell2{ #TMU_DIGITIZE_ABSOLUTE, #TMU_DIGITIZE_RELATIVE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @emptycell
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ FloatM2D Results }
         @cell{ O }
         @cell{ Results from the Digitize measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable * - The field is ignored by instrument driver.<br>
    ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement sets the TMU to measure digitize. When events are
    digitized, all edges for the specified input are captured and
    stored. Events are based on the VOH or IOH compare level, depending on
    whether the measure mode is #TMU_MEASURE_VOLTAGE or #TMU_MEASURE_CURRENT.
    This command starts the measurements and returns the
    results. The expected frequency is used to determine if muxed
    mode is needed to perform the measurement. SamplesToCapture
    is defined as the number of samples to capture in a digitize
    measurement.

    When using the VI100, the valid number of samples is between 1 and 512.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ ExpectedFrequency }
         @cell{ TMU_MEASURE_EXPECTED_FREQ_SPEC }
         @cell{ A positive frequency to define measurement period with a 10% tolerance
				or to determine if mux mode is needed.
                - 0 to < 20MHz - no muxing
                - 20MHz to 80MHz - mux mode
		
		Note that Channels 2 and 4 can not be used in mux mode.
		}
      @endrow
      @startrow
         @cell{ SamplesToCapture }
         @cell{ TMU_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. <br>
         When using the VI100, the valid number of samples is between 1 and 512. }
      @endrow
      @startrow
         @cell{ Edge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #TMU_DIGITIZE_MODE }
         @cell{
               - #TMU_DIGITIZE_ABSOLUTE
               - #TMU_DIGITIZE_RELATIVE }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ A multi-site array representing the time stamps of
                the edges for a digitize measurement\, the array
                of results for auto-retrigger measurements. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
    TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
    // start pattern
    TMU.MeasureDigitize (MyPins, 20MHz, 100, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, MyResultArray, 0.0);
    @endcode

    @par See Also

    - SetMeasureMode() - Sets the measure mode.
    - GetMeasurementType() - Retrieves the current measure type.
    - SetDigitizeMeasure() - Sets the TMU to measure digitize.
    */
    static  void    MeasureDigitize      (const PinM & pin , const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode,  FloatM1D&   Results,  const FloatM&   SimulatedValue);
    /** See @ref MeasureDigitize() */
    static  void    MeasureDigitize      (const PinML& pins, const FloatM& ExpectedFrequency, const UnsignedM&  SamplesToAverage, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM& SimulatedValue); 					
    /** See @ref MeasureDigitize() */
    static  void    MeasureDigitize      (const PinML& pins, const FloatM& ExpectedFrequency, const UnsignedM&  SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM2D& SimulatedValue);
    /** See @ref MeasureDigitize() */
    static  void    MeasureDigitize      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM& SimulatedValue); 					
    /** See @ref MeasureDigitize() */
    static  void    MeasureDigitize      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode,  FloatM2D& Results,  const FloatM2D&   SimulatedValue);

    /**
    @par Synopsis

    - Type = TMU.GetMeasurementType (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
      @endrow
      @startrow
         @cell{ #TMUMeasureTypeM1D Type }
         @cell{ O }
         @stackcell8{ #TMU_MEASURE_FREQUENCY, #TMU_MEASURE_DUTY_CYCLE,
    #TMU_MEASURE_PERIOD, #TMU_MEASURE_DELAY, #TMU_MEASURE_RISE_TIME,
    #TMU_MEASURE_FALL_TIME, #TMU_MEASURE_DIGITIZED, #TMU_MEASURE_PULSE_WIDTH }
         @stackcell8{ X,X,X,X,X,X,X,X }
         @stackcell8{ X,X,X,X,X,X,X,X }
         @stackcell8{ X,X,X,X,X,X,X,X }
         @stackcell8{ ^,^,^,^,^,^,^,^ }
         @stackcell8{ X, , , , , , , }
         @stackcell8{ X,X,X,X,X,X,X,X }
         @stackcell8{ X, ,X, ,X,X, ,X }
         @stackcell8{ X, ,X, ,X,X, ,X }
         @stackcell8{ X,X,X,X,X,X,X,X }
         @stackcell8{ X,X,X,X,X,X,X,X }
         @stackcell8{  ,X, ,X,X,X, ,X }
         @stackcell8{ X,X,X,X,X,X,X,X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the measure type.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_MEASURE_TYPE }
         @cell{
               - #TMU_MEASURE_FREQUENCY
               - #TMU_MEASURE_DUTY_CYCLE
               - #TMU_MEASURE_PERIOD
               - #TMU_MEASURE_DELAY
               - #TMU_MEASURE_RISE_TIME
               - #TMU_MEASURE_FALL_TIME
               - #TMU_MEASURE_DIGITIZED
               - #TMU_MEASURE_PULSE_WIDTH }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
    TMUMeasureTypeM1D Type = TMU.GetMeasurementType (MyPins);
    @endcode

    @par See Also

    - SetRiseTimeMeasure() - Sets the TMU to measure rise time.
    - SetFallTimeMeasure() - Sets the TMU to measure fall time .
    - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
    - SetDelayMeasure() - Sets the TMU to measure delay.
    - SetFrequencyMeasure() - Sets the TMU to measure frequency.
    - SetPeriodMeasure() - Sets the TMU to measure period.
    - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
    - SetDigitizeMeasure() - Sets the TMU to digitize.
    */
    static  TMUMeasureTypeM   GetMeasurementType    (const PinM& pin);
    /** See @ref GetMeasurementType() */
    static  TMUMeasureTypeM1D GetMeasurementType    (const PinML& pins);
    /** @} */
    /** @addtogroup TMU_measSetup
    @{ */
    /**
    @par Synopsis

    - Comparator = TMU.GetStartComparator (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUComparatorM1D Comparator }
         @cell{ O }
         @stackcell5{ #TMU_CMP_HIGH, #TMU_CMP_LOW, #TMU_CMP_MID, #TMU_CMP_REF_PIN, #TMU_CMP_REF_PIN_MASK }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ ^,^ }
         @emptycell
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell5{ X,X,X,X,X }
         @stackcell2{ X,X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the start comparator setting.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_COMPARATOR }
         @cell{
                - #TMU_CMP_HIGH
                - #TMU_CMP_LOW
                - #TMU_CMP_MID
                - #TMU_CMP_REF_PIN
                - #TMU_CMP_REF_PIN_MASK }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUComparatorM1D Comparator = TMU.GetStartComparator (MyPins);
    @endcode

    @par See Also

    - SetDelayMeasure() - Sets the TMU to measure delay.
    - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
    - ReadMeasureDelayAverage() - Returns the averaged propagation delay waveform measurement for the given pins.
    - ReadMeasureDelaySamples() - Returns the propagation delay waveform measurement samples for the given pins.
    - ReadMeasureDutyCycleAverage() - Returns the averaged duty cycle waveform measurement for the given pins.
    - ReadMeasureDutyCycleSamples() - Returns the duty cycle waveform measurement samples for the given pins.
    - ReadMeasureFallTimeAverage() - Returns the averaged fall time waveform measurement for the given pins.
    - ReadMeasureFallTimeSamples() - Returns the fall time waveform measurement samples for the given pins.
    - ReadMeasurePulseWidthAverage() - Returns the averaged pulse width waveform measurement for the given pins.
    - ReadMeasurePulseWidthSamples() - Returns the pulse width waveform measurement samples for the given pins.
    - ReadMeasureRiseTimeAverage() - Returns the averaged rise time waveform measurement for the given pins.
    - ReadMeasureRiseTimeSamples() - Returns the rise time waveform measurement samples for the given pins.
    */
    static  TMUComparatorM    GetStartComparator    (const PinM& pin);
    /** See @ref GetStartComparator() */
    static  TMUComparatorM1D  GetStartComparator    (const PinML& pins);

    /**
    @par Synopsis

    - Comparator = TMU.GetStopComparator (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUComparatorM1D Comparator }
         @cell{ O }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_LOW, #TMU_CMP_MID }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell2{ ^,^}
         @emptycell
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,  }
         @stackcell3{ X,X,X }
         @stackcell3{ X,X,  }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the stop comparator setting.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_LOW
               - #TMU_CMP_MID }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUComparatorM1D Comparator = TMU.GetStopComparator (MyPins);
    @endcode

    @par See Also

    - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
    - SetDelayMeasure() - Sets the TMU to measure delay.
    - ReadMeasureDelayAverage() - Returns the averaged propagation delay waveform measurement for the given pins.
    - ReadMeasureDelaySamples() - Returns the propagation delay waveform measurement samples for the given pins.
    - ReadMeasureDutyCycleAverage() - Returns the averaged duty cycle waveform measurement for the given pins.
    - ReadMeasureDutyCycleSamples() - Returns the duty cycle waveform measurement samples for the given pins.
    - ReadMeasureFallTimeAverage() - Returns the averaged fall time waveform measurement for the given pins.
    - ReadMeasureFallTimeSamples() - Returns the fall time waveform measurement samples for the given pins.
    - ReadMeasurePulseWidthAverage() - Returns the averaged pulse width waveform measurement for the given pins.
    - ReadMeasurePulseWidthSamples() - Returns the pulse width waveform measurement samples for the given pins.
    - ReadMeasureRiseTimeAverage() - Returns the averaged rise time waveform measurement for the given pins.
    - ReadMeasureRiseTimeSamples() - Returns the rise time waveform measurement samples for the given pins.
    */
    static  TMUComparatorM    GetStopComparator     (const PinM& pin);
    /** See @ref GetStopComparator() */
    static  TMUComparatorM1D  GetStopComparator     (const PinML& pins);

    /**
    @par Synopsis

    - Pins = TMU.GetMeasureRefPins ();

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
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
      @endrow
      @startrow
         @cell{ PinML }
         @cell{ O }
         @cell{ Reference TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the reference pins used in the last delay measurement.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource
                types as indicated in the synopsis table. #UTL_VOID
                will be returned if no delay measurement has been performed yet. }
      @endrow
    @endtable

    @par Errors

    None

    @par Examples

    @code
PinML RefPins = TMU.GetMeasureRefPins();
    @endcode

    @par See Also

    - SetDelayMeasure() - Sets the TMU to measure delay.
    */
    static  PinML             GetMeasureRefPins	    (void);
    	/**
    @par Synopsis

    - Pins = TMU.GetMeasureTriggerPins();

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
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
      @endrow
      @startrow
         @cell{ PinML }
         @cell{ O }
         @cell{ Trigger TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the trigger pins used in the last trigger setup.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource
                types as indicated in the synopsis table. #UTL_VOID
                will be returned if no trigger setup has been performed yet. }
      @endrow
    @endtable

    @par Errors

    None

    @par Examples

    @code
PinML TriggerPins = TMU.GetMeasureTriggerPins();
    @endcode

    @par See Also

    - SetTrigger() - Sets the TMU to trigger setup.
    */

	static  PinML 	      	  GetMeasureTriggerPins (void);

    /**
    @par Synopsis

    - Pin = TMU.GetMeasureRefPin(Pin);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinM Pin }
         @cell{ I }
         @cell{ Valid TMU pin }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ PinM }
         @cell{ O }
         @cell{ Reference TMU pin }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the reference pin used in the last delay
    measurement performed on the input Pin.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pin }
         @emptycell
         @cell{ Pin of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Pin of the resource types as indicated in the synopsis table. #UTL_VOID
                will be returned if no delay measurement has been performed yet. }
      @endrow
    @endtable

    @par Errors

    None

    @par Examples

    @code
PinM RefPin = TMU.GetMeasureRefPin( MyPin );
    @endcode

    @par See Also

    - SetDelayMeasure() - Sets the TMU to measure delay.
    */
    static  PinM              GetMeasureRefPin      (const PinM&  pin);
	  /**
    @par Synopsis

    - Pin = TMU.GetMeasureTriggerPin (Pin);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinM Pin }
         @cell{ I }
         @cell{ Valid TMU pin }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ PinM }
         @cell{ O }
         @cell{ Trigger TMU pin }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the trigger pin used in the last trigger
    setup on the input Pin.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pin }
         @emptycell
         @cell{ Pin of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Pin of the resource types as indicated in the synopsis table. #UTL_VOID
                will be returned if no trigger setup has been performed yet. }
      @endrow
    @endtable

    @par Errors

    None

    @par Examples

    @code
PinM TriggerPin = TMU.GetMeasureTriggerPin( MyPin );
    @endcode

    @par See Also

    - SetTrigger() - Sets the TMU to trigger setup.
    */

    static  PinM 	      	  GetMeasureTriggerPin (const PinM&  pin);
	
    /**
    @par Synopsis

    - Edge = TMU.GetStartEdge (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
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
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeM1D Edge }
         @cell{ O }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
     @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the start edge selection.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUEdgeTypeM1D Edge = TMU.GetStartEdge (MyPins);
    @endcode

    @par See Also

    - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
    - SetDelayMeasure() - Sets the TMU to measure delay.
    - SetFrequencyMeasure() - Sets the TMU to measure frequency.
    - SetPeriodMeasure() - Sets the TMU to measure period.
    - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
    - SetDigitizeMeasure() - Sets the TMU to digitize.
    - ReadMeasureDelayAverage() - Returns the averaged propagation delay waveform measurement for the given pins.
    - ReadMeasureDelaySamples() - Returns the propagation delay waveform measurement samples for the given pins.
    - ReadMeasureDutyCycleAverage() - Returns the averaged duty cycle waveform measurement for the given pins.
    - ReadMeasureDutyCycleSamples() - Returns the duty cycle waveform measurement samples for the given pins.
    - ReadMeasureFallTimeAverage() - Returns the averaged fall time waveform measurement for the given pins.
    - ReadMeasureFallTimeSamples() - Returns the fall time waveform measurement samples for the given pins.
    - ReadMeasurePulseWidthAverage() - Returns the averaged pulse width waveform measurement for the given pins.
    - ReadMeasurePulseWidthSamples() - Returns the pulse width waveform measurement samples for the given pins.
    - ReadMeasureRiseTimeAverage() - Returns the averaged rise time waveform measurement for the given pins.
    - ReadMeasureRiseTimeSamples() - Returns the rise time waveform measurement samples for the given pins.
    */
    static  TMUEdgeTypeM       GetStartEdge        (const PinM& pin);
    /** See @ref GetStartEdge() */
    static  TMUEdgeTypeM1D     GetStartEdge        (const PinML& pins);

    /**
    @par Synopsis

    - Edge = TMU.GetStopEdge (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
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
      @endrow
      @startrow
         @cell{ #TMUEdgeTypeM1D Edge }
         @cell{ O }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the stop edge selection.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUEdgeTypeM1D Edge = TMU.GetStopEdge (MyPins);
    @endcode

    @par See Also

    - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
    - SetDelayMeasure() - Sets the TMU to measure delay.
    - ReadMeasureDelayAverage() - Returns the averaged propagation delay waveform measurement for the given pins.
    - ReadMeasureDelaySamples() - Returns the propagation delay waveform measurement samples for the given pins.
    - ReadMeasureDutyCycleAverage() - Returns the averaged duty cycle waveform measurement for the given pins.
    - ReadMeasureDutyCycleSamples() - Returns the duty cycle waveform measurement samples for the given pins.
    */
    static  TMUEdgeTypeM       GetStopEdge         (const PinM& pin);
    /** See @ref GetStopEdge() */
    static  TMUEdgeTypeM1D     GetStopEdge         (const PinML& pins);

    /**
    @par Synopsis

    - Mode = TMU.GetDigitizeMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUDigitizeModeM1D Mode }
         @cell{ O }
         @stackcell2{ #TMU_DIGITIZE_ABSOLUTE, #TMU_DIGITIZE_RELATIVE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @emptycell
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X,X}
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns the digitize mode. The absolute clause
    indicates that the measurements returned will reflect the total
    elapsed time since the first event. The relative clause indicates
    that the measurements returned will reflect the elapsed time
    since the previous event. The first event is returned as zero.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_DIGITIZE_MODE }
         @cell{
               - #TMU_DIGITIZE_ABSOLUTE
               - #TMU_DIGITIZE_RELATIVE }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUDigitizeModeM1D Mode = TMU.GetDigitizeMode (MyPins);
    @endcode

    @par See Also

    - SetDigitizeMeasure() - Sets the TMU to digitize.
    */
    static  TMUDigitizeModeM   GetDigitizeMode     (const PinM& pin);
    /** See @ref GetDigitizeMode() */
    static  TMUDigitizeModeM1D GetDigitizeMode     (const PinML& pins);           					
    /** @} */
    /** @addtogroup TMU_meas
    @{ */
     /**
     @par Synopsis

     - TMU.Start (Pins);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid pins }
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

     @par Description

     This statement starts the measurements that have been defined for
     the pins specified. This statement is implemented so as to permit
     as many possible concurrent measurements as the hardware will
     allow. Any requested combination of measurements that can't be made
     together will cause a run time fault.

     @note
     When using the VI100 or PMVIx, each pin can be configured with different measurement settings,
     including distinct measurement types, and then started simultaneously using Start().
     When using the PD3x, all pins must be configured with the same measurement settings together.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
     set a parameter to a value that is outside of the range for the specified pins.

     @par Examples

     @code
TMU.Start (MyPins);
     @endcode

     @par See Also

     - SetRiseTimeMeasure() - Sets the TMU to measure rise time.
     - SetFallTimeMeasure() - Sets the TMU to measure fall time .
     - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
     - SetDelayMeasure() - Sets the TMU to measure delay.
     - SetFrequencyMeasure() - Sets the TMU to measure frequency.
     - SetPeriodMeasure() - Sets the TMU to measure period.
     - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
     - SetDigitizeMeasure() - Sets the TMU to digitize.
     */
     static  void    Start    (const PinM&  pins);
     /** See @ref Start() */
     static  void    Start    (const PinML& pins);

     /**
     @par Synopsis

     - TimeoutStatus = TMU.Wait (Pins);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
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
       @endrow
       @startrow
          @cell{ BoolM1D TimeoutStatus }
          @cell{ O }
          @cell{ Boolean value representing a timeout }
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

     @par Description

     This statement returns a BoolM1D representing the timeout status of the specified pins.

     This statement waits for the last operation on the specified pins
     to complete. It is useful in conjunction with the Start()
     statement when a triggered measurement is started and the program
     execution must wait for the trigger to appear and the measurement
     to complete before reading the results. Also, when the measurement
     consists of multiple samples, especially if an inter-sample delay
     is specified, it can take a noticeable amount of time and it has
     to be waited for. The read statements use this routine prior to
     extracting results for convenience. This statement can also be
     used to to quickly identify if a timeout has occurred without
     processing the measurement results.

     See the SetTimeout() routine to adjust the default timeout if necessary.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Return }
          @emptycell
          @cell{ A multi-site array with a timeout status value for each pin. True indicates that a timeout has occurred. }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code
if (TMU.Wait(MyPins).AnyEqual(false))
 // Read results if at least one pin/site didn't timeout:
 ...
     @endcode

     @par See Also

     - Start() - Starts the measurement.
     - SetTimeout() - Sets the timeout.
     */
     static  BoolM   Wait     (const PinM&  pins);
     /** See @ref Wait() */
     static  BoolM1D Wait     (const PinML& pins);

     /**
     @par Synopsis

     - TMU.ReadStatus (Pins, Result, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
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
          @cell{ #TMUStatusM1D Result }
          @cell{ O }
          @stackcell4{ #TMU_STATUS_IDLE, #TMU_STATUS_BUSY, #TMU_STATUS_MEASURING, #TMU_STATUS_OVERFLOW }
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X,X}
          @stackcell4{ X,X,X, }
          @stackcell4{ X,X,X,X}
       @endrow
       @startrow
          @cell{ #TMUStatusM1D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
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

     @par Description

     This statement returns the status of the measurement for the given pins.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Result }
          @cell{ #TMU_STATUS }
          @cell{
                - #TMU_STATUS_IDLE - Indicates the TMU is ready.
                - #TMU_STATUS_BUSY-Indicates that the TMU
                 is either armed or making a measurement.
                - #TMU_STATUS_MEASURING-Indicates the trigger has
                 occurred and a measurement is being made.
                - #TMU_STATUS_OVERFLOW-The TMU is no longer busy\,
                 this is set if the last measurement had an overflow. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @cell{ #TMU_STATUS }
          @cell{ A simulated value. In simulator mode this value is
                 returned back as the result if it's not
                 overridden by an active simulator database. If #UTL_VOID
                 is passed\, the instrument drivers will be called
                 to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code
TMUStatusM1D Status;
TMU.ReadStatus (MyPins, Status, TMU_STATUS_MEASURING);
     @endcode

     @par See Also

     - SetRiseTimeMeasure() - Sets the TMU to measure rise time.
     - SetFallTimeMeasure() - Sets the TMU to measure fall time .
     - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
     - SetDelayMeasure() - Sets the TMU to measure delay.
     - SetFrequencyMeasure() - Sets the TMU to measure frequency.
     - SetPeriodMeasure() - Sets the TMU to measure period.
     - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
     - SetDigitizeMeasure() - Sets the TMU to digitize.
     - Start() - Starts the measurement.
     - MeasureRiseTime() - Sets the TMU to measure the Rise Time, starts the measurements and returns the results.
     - MeasureFallTime() - Sets the TMU to measure the Fall Time, starts the measurements and returns the results.
     - MeasurePulseWidth() - Sets the TMU to measure the pulse width, starts the measurements and returns the results.
     - MeasureDelay() - Sets the TMU to measure the delay, starts the measurements and returns the results.
     - MeasureFrequency() - Sets the TMU to measure the frequency, starts the measurements and returns the results.
     - MeasurePeriod() - Sets the TMU to measure the period, starts the measurements and returns the results.
     - MeasureDutyCycle() - Sets the TMU to measure the duty cycle, starts the measurements and returns the results.
     - MeasureDigitize() - Sets the TMU to measure digitize, starts the measurements and returns the results.
     */
     static  void  ReadStatus (const PinM&  pin,  TMUStatusM &Result,   const TMUStatusM&   SimulatedValue);
     /** See @ref ReadStatus() */
     static  void  ReadStatus (const PinML& pins, TMUStatusM1D &Result, const TMUStatusM&   SimulatedValue);
     /** See @ref ReadStatus() */
     static  void  ReadStatus (const PinML& pins, TMUStatusM1D &Result, const TMUStatusM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureSamples(Pins, Samples, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @emptycell
          @cell{ X }
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @emptycell
          @cell{ X }
       @endrow
       @startrow
          @cell{ FloatM2D Samples }
          @cell{ O }
          @cell{ Samples array returned to the user }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @emptycell
          @cell{ X }
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @emptycell
          @cell{ X }
       @endrow
       @startrow
          @cell{ FloatM2D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @emptycell
          @cell{ X }
          @emptycell
          @emptycell
          @cell{ X }
          @cell{ X }
          @emptycell
          @cell{ X }
       @endrow
     @endtable ^ - Supported on FX provided FXTMP is installed.

     @par Description

     This statement returns results of the measurement for the given pins.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Samples   }
          @emptycell
          @cell{ A multi-site array representing the time stamps of
                 the edges for a digitize measurement\, the array
                 of results for auto-retrigger measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is
                 returned back as a measurement result if it's not
                 overridden by an active simulator database. If #UTL_VOID
                 is passed\, the instrument drivers will be called
                 to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code
     TMU.SetMeasureMode (MyPins, TMU_MEASURE_VOLTAGE);
     TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
     TMU.SetFrequencyMeasure (MyPins, 20MHz, TMU_RISING_EDGE);
     // start pattern
     TMU.Start (MyPins);

     FloatM2D Samples;
     if (TMU.Wait(MyPins).AnyEqual(false))
       TMU.ReadMeasureSamples(MyPins, Samples, 0.0);
     @endcode

     @par See Also

     - SetRiseTimeMeasure() - Sets the TMU to measure rise time.
     - SetFallTimeMeasure() - Sets the TMU to measure fall time .
     - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
     - SetDelayMeasure() - Sets the TMU to measure delay.
     - SetFrequencyMeasure() - Sets the TMU to measure frequency.
     - SetPeriodMeasure() - Sets the TMU to measure period.
     - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
     - SetDigitizeMeasure() - Sets the TMU to digitize.
     - Start() - Starts the measurement.
     */
     static  void  ReadMeasureSamples (const PinM&  pin,   FloatM&     Results,  const FloatM&     SimulatedValue);
     /** See @ref ReadMeasureSamples() */
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM1D&   Results,  const FloatM&     SimulatedValue);
     /** See @ref ReadMeasureSamples() */
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM1D&   Results,  const FloatM1D&   SimulatedValue);
     /** See @ref ReadMeasureSamples() */
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM2D&   Results,  const FloatM&     SimulatedValue);
     //static  void  ReadMeasureSamples (const PinML& pins,  FloatM2D&   Results,  const FloatM1D&   SimulatedValue);  //not supported per Todor 11/5
     /** See @ref ReadMeasureSamples() */
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM2D&   Results,  const FloatM2D&   SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureAverage(Pins, Result, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @cell{ X }
       @endrow
       @startrow
          @cell{ FloatM1D Result }
          @cell{ O }
          @cell{ Result of measurement }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @cell{ X }
       @endrow
       @startrow
          @cell{ FloatM1D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @emptycell
          @cell{ X }
       @endrow
     @endtable ^ - Supported on FX provided FXTMP is installed.

     @par Description

     This statement returns the averaged results of the measurement for the given pins.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Result   }
          @emptycell
          @cell{ A multi-site value per pin representing the average
                 value for the measurements\, or in the case of single
                 shot measurements this is the result. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is
                 returned back as a measurement result if it's not
                 overridden by an active simulator database. If #UTL_VOID
                 is passed\, the instrument drivers will be called
                 to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code
     TMU.SetMeasureMode (MyPins, TMU_MEASURE_VOLTAGE);
     TMU.SetTrigger (MyPins, MyTriggerPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
     TMU.SetFrequencyMeasure (MyPins, 20MHz, TMU_RISING_EDGE);
     // start pattern
     TMU.Start (MyPins);

     FloatM1D Average;
     if (TMU.Wait(MyPins).AnyEqual(false))
       TMU.ReadMeasureAverage(MyPins, Average, 0.0);
     @endcode

     @par See Also

     - SetRiseTimeMeasure() - Sets the TMU to measure rise time.
     - SetFallTimeMeasure() - Sets the TMU to measure fall time .
     - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
     - SetDelayMeasure() - Sets the TMU to measure delay.
     - SetFrequencyMeasure() - Sets the TMU to measure frequency.
     - SetPeriodMeasure() - Sets the TMU to measure period.
     - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
     - SetDigitizeMeasure() - Sets the TMU to digitize.
     - Start() - Starts the measurement.
     */
     static  void  ReadMeasureAverage (const PinM&  pin,    FloatM&     Results,  const FloatM&     SimulatedValue);
     /** See @ref ReadMeasureAverage() */
     static  void  ReadMeasureAverage (const PinML& pin,    FloatM1D&   Results,  const FloatM&     SimulatedValue);
     /** See @ref ReadMeasureAverage() */
     static  void  ReadMeasureAverage (const PinML& pins,   FloatM1D&   Results,  const FloatM1D&   SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureRiseTimeAverage (Pins, StartComparator, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_MID }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the averaged rise time waveform measurement for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @note For the AT1<sub>x</sub> pin, if the number of samples to average are not detected as defined by the SetupWaveformMeasure(), return value will be InvalidMeasureValue.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the average value for the rise time measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read rise time measurement average results
     FloatM1D RiseTimeAverage;
     TMU.ReadMeasureRiseTimeAverage(Pins, TMU_CMP_LOW, TMU_CMP_HIGH, RiseTimeAverage, simRiseTimeAverage);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureRiseTimeSamples() - Returns the rise time waveform measurement samples for the given pins.
     */
     static void ReadMeasureRiseTimeAverage (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     /** See @ref ReadMeasureRiseTimeAverage() */
     static void ReadMeasureRiseTimeAverage (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureFallTimeAverage (Pins, StartComparator, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_MID }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the averaged fall time waveform measurement for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @note For the AT1<sub>x</sub> pin, if the number of samples to average are not detected as defined by the SetupWaveformMeasure(), return value will be InvalidMeasureValue.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the average value for the fall time measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read fall time measurement average results
     FloatM1D FallTimeAverage;
     TMU.ReadMeasureFallTimeAverage(Pins, TMU_CMP_HIGH, TMU_CMP_LOW, FallTimeAverage, simFallTimeAverage);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureFallTimeSamples() - Returns the fall time waveform measurement samples for the given pins.
     */
     static void ReadMeasureFallTimeAverage (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     /** See @ref ReadMeasureFallTimeAverage() */
     static void ReadMeasureFallTimeAverage (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureDutyCycleAverage (Pins, StartEdge, StartComparator, StopEdge, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StopEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the averaged duty cycle waveform measurement for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @note For the AT1<sub>x</sub> pin, if the number of samples to average are not detected as defined by the SetupWaveformMeasure(), return value will be InvalidMeasureValue.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ StopEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the average value for the duty cycle measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read duty cycle measurement average results
     FloatM1D DutyCycleAverage;
     TMU.ReadMeasureDutyCycleAverage(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, DutyCycleAverage, simDutyCycleAverage);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureDutyCycleSamples() - Returns the duty cycle waveform measurement samples for the given pins.
     */
     static void ReadMeasureDutyCycleAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     /** See @ref ReadMeasureDutyCycleAverage() */
     static void ReadMeasureDutyCycleAverage (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasurePulseWidthAverage (Pins, StartEdge, StartComparator, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the averaged pulse width waveform measurement for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @note For the AT1<sub>x</sub> pin, if the number of samples to average are not detected as defined by the SetupWaveformMeasure(), return value will be InvalidMeasureValue.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the average value for the pulse width measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read pulse width measurement average results
     FloatM1D PulseWidthAverage;
     TMU.ReadMeasurePulseWidthAverage(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, PulseWidthAverage, simPulseWidthAverage);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasurePulseWidthSamples() - Returns the pulse width waveform measurement samples for the given pins.
     */
     static void ReadMeasurePulseWidthAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     /** See @ref ReadMeasurePulseWidthAverage() */
     static void ReadMeasurePulseWidthAverage (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureDelayAverage (Pins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell5{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW, #TMU_CMP_REF_PIN, #TMU_CMP_REF_PIN_MASK }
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
         @stackcell5{ X,X,X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StopEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUDelayDirectionS Direction }
         @cell{ I }
         @stackcell2{ #TMU_DELAY_REF_TO_INPUT, #TMU_DELAY_REF_TO_OUTPUT }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the averaged propagation delay waveform measurement for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @note For the AT1<sub>x</sub> pin, use of StartComparator as #TMU_CMP_REF_PIN or #TMU_CMP_REF_PIN_MASK. will result in return of the first sample as an average.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW
               - #TMU_CMP_REF_PIN
               - #TMU_CMP_REF_PIN_MASK}
       @endrow
       @startrow
         @cell{ StopEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ Direction }
         @cell{ #TMU_DELAY_DIRECTION }
         @cell{
               - #TMU_DELAY_REF_TO_INPUT
               - #TMU_DELAY_REF_TO_OUTPUT }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the average value for the propagation delay measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read propagation delay measurement average result with respect to the REF_PIN
     FloatM1D PropDelayAverage;
     TMU.ReadMeasureDelayAverage(Pins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, PropDelayAverage, simPropDelayAverage);

     // To compute the propagation delay measurement between Pin1 and Pin2 without an usage of REF_PIN (i.e., reading per-pin measurement with respect to the start of capture)
     FloatM1D DelayAverage;
     TMU.ReadMeasureDelayAverage(Pin1+Pin2, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, DelayAverage, simDelayAverage);
     // DelayAverage[0] contains Rise, VMid transition seen on Pin1, DelayAverage[1] contains Rise, VMid transition seen on Pin2
     FloatM PropDelay_Pin1_Pin2 = DelayAverage[1] - DelayAverage[0];

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureDelaySamples() - Returns the propagation delay waveform measurement samples for the given pins.
     */
     static void ReadMeasureDelayAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM& Results, const FloatM& SimulatedResult);
     /** See @ref ReadMeasureDelayAverage() */
     static void ReadMeasureDelayAverage (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM1D& Results, const FloatM1D& SimulatedResult);

     /**
     @par Synopsis

     - TMU.ReadMeasureRiseTimeSamples (Pins, StartComparator, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_MID }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the rise time waveform measurement samples for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the sample values for the rise time measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                               10);                      // Samples
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read rise time measurement samples
     FloatM2D RiseTimeSamples;
     TMU.ReadMeasureRiseTimeSamples(Pins, TMU_CMP_LOW, TMU_CMP_HIGH, RiseTimeSamples, simRiseTimeSamples);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureRiseTimeAverage() - Returns the averaged rise time waveform measurement for the given pins.
     */
     static void ReadMeasureRiseTimeSamples (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     /** See @ref ReadMeasureRiseTimeSamples() */
     static void ReadMeasureRiseTimeSamples (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureFallTimeSamples (Pins, StartComparator, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_HIGH, #TMU_CMP_MID }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell2{ #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the fall time waveform measurement samples for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the sample value for the fall time measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                               10);                      // Samples
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read fall time measurement samples
     FloatM2D FallTimeSamples;
     TMU.ReadMeasureFallTimeSamples(Pins, TMU_CMP_HIGH, TMU_CMP_LOW, FallTimeSamples, simFallTimeSamples);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureFallTimeAverage() - Returns the averaged fall time waveform measurement for the given pins.
     */
     static void ReadMeasureFallTimeSamples (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     /** See @ref ReadMeasureFallTimeSamples() */
     static void ReadMeasureFallTimeSamples (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureDutyCycleSamples (Pins, StartEdge, StartComparator, StopEdge, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StopEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the duty cycle waveform measurement samples for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ StopEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the sample values for the duty cycle measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                               10);                      // Samples
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read duty cycle measurement samples
     FloatM2D DutyCycleSamples;
     TMU.ReadMeasureDutyCycleSamples(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, DutyCycleSamples, simDutyCycleSamples);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureDutyCycleAverage() - Returns the averaged duty cycle waveform measurement for the given pins.
     */
     static void ReadMeasureDutyCycleSamples (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     /** See @ref ReadMeasureDutyCycleSamples() */
     static void ReadMeasureDutyCycleSamples (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasurePulseWidthSamples (Pins, StartEdge, StartComparator, StopComparator, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the pulse width waveform measurement samples for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the sample values for the pulse width measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                               10);                      // Samples
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read pulse width measurement samples
     FloatM2D PulseWidthSamples;
     TMU.ReadMeasurePulseWidthSamples(Pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, PulseWidthSamples, simPulseWidthSamples);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasurePulseWidthAverage() - Returns the averaged pulse width waveform measurement for the given pins.
     */
     static void ReadMeasurePulseWidthSamples (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     /** See @ref ReadMeasurePulseWidthSamples() */
     static void ReadMeasurePulseWidthSamples (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureDelaySamples (Pins, StartEdge, StartComparator, StopEdge, StopComparator, Direction, Results, SimulatedValue);

     @starttable
       @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StartEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StartComparator }
         @cell{ I }
         @stackcell5{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW, #TMU_CMP_REF_PIN, #TMU_CMP_REF_PIN_MASK }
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
         @stackcell5{ X,X,X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUEdgeTypeS StopEdge }
         @cell{ I }
         @stackcell2{ #TMU_RISING_EDGE, #TMU_FALLING_EDGE }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUComparatorS StopComparator }
         @cell{ I }
         @stackcell3{ #TMU_CMP_HIGH, #TMU_CMP_MID, #TMU_CMP_LOW }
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
         @stackcell3{ X,X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ #TMUDelayDirectionS Direction }
         @cell{ I }
         @stackcell2{ #TMU_DELAY_REF_TO_INPUT, #TMU_DELAY_REF_TO_OUTPUT }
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
         @stackcell2{ X,X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D Results }
         @cell{ O }
         @cell{ Results of measurement }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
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
         @cell{ X }
         @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the propagation delay waveform measurement samples for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @note For the AT1<sub>x</sub> pin, use of StartComparator as #TMU_CMP_REF_PIN or #TMU_CMP_REF_PIN_MASK will result in returning of only the first sample.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
         @cell{ StartEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StartComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW
               - #TMU_CMP_REF_PIN
               - #TMU_CMP_REF_PIN_MASK}
       @endrow
       @startrow
         @cell{ StopEdge }
         @cell{ #TMU_EDGE_TYPE }
         @cell{
               - #TMU_RISING_EDGE
               - #TMU_FALLING_EDGE }
       @endrow
       @startrow
         @cell{ StopComparator }
         @cell{ #TMU_COMPARATOR }
         @cell{
               - #TMU_CMP_HIGH
               - #TMU_CMP_MID
               - #TMU_CMP_LOW }
       @endrow
       @startrow
         @cell{ Direction }
         @cell{ #TMU_DELAY_DIRECTION }
         @cell{
               - #TMU_DELAY_REF_TO_INPUT
               - #TMU_DELAY_REF_TO_OUTPUT }
       @endrow
       @startrow
          @cell{ Results }
          @emptycell
          @cell{ A multi-site value per pin representing the sample values for the propagation delay measurements. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement results if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated results (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.

     @par Examples

     @code

     // Setup Pins with SignalFreq (5MHz=200nS) repeat rate for
     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                               10);                      // Samples
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read propagation delay measurement samples with respect to the REF_PIN
     FloatM2D PropDelaySamples;
     TMU.ReadMeasureDelaySamples(Pins, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_OUTPUT, PropDelaySamples, simPropDelaySamples);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureDelayAverage() - Returns the averaged propagation delay waveform measurement for the given pins.
     */
     static void ReadMeasureDelaySamples(const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM1D& Results, const FloatM1D& SimulatedResult);
     /** See @ref ReadMeasureDelaySamples() */
     static void ReadMeasureDelaySamples(const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM2D& Results, const FloatM2D& SimulatedResult);

     /**
     @par Synopsis

     - TMU.ReadMeasureWaveform (Pins, DataSampleRate, Waveform, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
         @cell{ FloatS DataSampleRate }
         @cell{ O }
         @cell{ Sampling rate of the measured waveform }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
          @cell{ FloatM2D Waveform }
          @cell{ O }
          @cell{ Waveform result measurement }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ FloatM2D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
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
          @cell{ X }
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the time sampled raw waveform for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Result   }
          @emptycell
          @cell{ A multi-site value per pin representing the time sampled waveform measurement. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement result if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

     @par Examples

     @code

     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read raw time sampled measurement waveform
     // User could apply custom filter, post processing on raw waveform data
     FloatS WFSampleRate;
     FloatM2D WFData;
     TMU.ReadMeasureWaveform(Pins, WFSampleRate, WFData, simWFData);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - GetMeasurementType() - Retrieves the current measure type.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureWaveformCount() - Returns the raw measured waveform count for the given pins.
     - ReadReferenceWaveform() - Returns the raw reference waveform for the given pins.
     - ReadReferenceWaveformCount() - Returns the raw reference waveform count for the given pins.
     */
     static void ReadMeasureWaveform (const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue);
     /** See @ref ReadMeasureWaveform() */
     static void ReadMeasureWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureWaveformCount (Pins, Result, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ UnsignedM1D Result }
          @cell{ O }
          @cell{ Sampled measurement waveform count }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ UnsignedM1D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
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
          @cell{ X }
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the time sampled raw waveform count for the given pins.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Result   }
          @cell{ #TMU_CONSTR_MEASURE_WAVEFORM_COUNT }
          @cell{ A multi-site value per pin representing the time sampled waveform measurement count. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement result if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code

     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read raw measurement waveform count
     UnsignedM1D WFCounts;
     TMU.ReadMeasureWaveformCount(Pins, WFCounts, simWFCounts);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - GetMeasurementType() - Retrieves the current measure type.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureWaveform() - Returns the raw measured waveform for the given pins.
     - ReadReferenceWaveform() - Returns the raw reference waveform for the given pins.
     - ReadReferenceWaveformCount() - Returns the raw reference waveform count for the given pins.
     */
     static void ReadMeasureWaveformCount(const PinM& Pin, UnsignedM& Result, const UnsignedM& SimulatedValue);
     /** See @ref ReadMeasureWaveformCount() */
     static void ReadMeasureWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM& SimulatedValue);
     /** See @ref ReadMeasureWaveformCount() */
     static void ReadMeasureWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadReferenceWaveform (Pins, DataSampleRate, Waveform, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
         @cell{ FloatS DataSampleRate }
         @cell{ O }
         @cell{ Sampling rate of the reference waveform }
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
         @cell{ X }
         @emptycell
       @endrow
       @startrow
          @cell{ FloatM2D Waveform }
          @cell{ O }
          @cell{ Waveform result measurement }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ FloatM2D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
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
          @cell{ X }
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the time sampled raw waveform for the associated reference pin.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Result   }
          @emptycell
          @cell{ A multi-site value per pin representing the time sampled reference waveform. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a reference result if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
     - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

     @par Examples

     @code

     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read raw time sampled reference waveform
     // User could apply custom filter, post processing on raw waveform data
     FloatS RefSampleRate;
     FloatM2D RefWFData;
     TMU.ReadReferenceWaveform(Pins, RefSampleRate, RefWFData, simRefWFData);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - GetMeasurementType() - Retrieves the current measure type.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureWaveform() - Returns the raw measured waveform for the given pins.
     - ReadMeasureWaveformCount() - Returns the raw measured waveform count for the given pins.
     - ReadReferenceWaveformCount() - Returns the raw reference waveform count for the given pins.
     */
     static void ReadReferenceWaveform (const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue);
     /** See @ref ReadReferenceWaveform() */
     static void ReadReferenceWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadReferenceWaveformCount (Pins, Result, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ UnsignedM1D Result }
          @cell{ O }
          @cell{ Sampled reference waveform count }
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
          @cell{ X }
          @emptycell
       @endrow
       @startrow
          @cell{ UnsignedM1D SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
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
          @cell{ X }
          @emptycell
       @endrow
     @endtable

     @par Description

     This statement returns the time sampled raw waveform count for the associated reference pin.
     This API needs to be used in conjunction with SetupWaveformMeasure().

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Result   }
          @emptycell
          @cell{ A multi-site value per pin representing the time sampled reference waveform count. }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is returned back as a measurement result if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated result (typically zero). }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code

     //     Rise level of 80-50-20% of 3V, Fall level of 70-40-30% of 3V
     //     with continous type of waveform measurements at 2nS resolution.
     TMULevelStruct RiseLevel (Pins.GetNumPins(), 2.4V, 1.5V, 0.6V); // 80-50-20 of 3V
     TMULevelStruct FallLevel (Pins.GetNumPins(), 2.1V, 1.2V, 0.9V); // 70-40-30 of 3V
     TMU.SetupWaveformMeasure (Pins, TMU_MEASURE_SE,     // Measure mode
                               RiseLevel, FallLevel,     // Measure levels
                               200ns, 2ns,               // Waveform capture period, Capture resolution
                               TMU_WAVEFORM_REPETITIVE); // Type of waveform
     // start pattern
     TMU.Start(Pins);  // Start the measurement
     TMU.Wait(Pins);   // Wait for measurement to complete

     // To read raw measurement waveform count
     UnsignedM1D RefWFCounts;
     TMU.ReadReferenceWaveformCount(Pins, RefWFCounts, simRefWFCounts);

     @endcode

     @par See Also

     - Start() - This API initiates the measurement.
     - GetMeasurementType() - Retrieves the current measure type.
     - SetupWaveformMeasure() - Setup the instrument for performing waveform measurements.
     - ReadMeasureWaveform() - Returns the raw measured waveform for the given pins.
     - ReadMeasureWaveformCount() - Returns the raw measured waveform count for the given pins.
     - ReadReferenceWaveform() - Returns the raw reference waveform for the given pins.
     */
     static void ReadReferenceWaveformCount(const PinM& Pin, UnsignedM& Result, const UnsignedM& SimulatedValue);
     /** See @ref ReadReferenceWaveformCount() */
     static void ReadReferenceWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM& SimulatedValue);
     /** See @ref ReadReferenceWaveformCount() */
     static void ReadReferenceWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue);

     /**
     @par Synopsis

     - TMU.ReadMeasureStats(Pins, Stats, SimulatedValue);

     @starttable
       @startrow
          @header{ Argument }
          @header{ In/Out }
          @header{ Acceptable Values }
          @stackheaderQTMP
          @stackheaderATMPx
          @stackheaderFXTMP
          @stackheaderFX
          @stackheaderDPIN96
          @stackheaderGX1TMU
          @stackheaderVIS16TMU
          @stackheaderVI1x_TMU
          @stackheaderVI100_TMU
          @stackheaderPMVIxTMU
          @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
       @endrow
       @startrow
          @cell{ PinML Pins }
          @cell{ I }
          @cell{ Valid digital or TMU pins }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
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
          @cell{ #TMUStatStruct Stats }
          @cell{ O }
          @emptycell
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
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
          @cell{ TMUStatStruct SimulatedValue }
          @cell{ I }
          @cell{ A simulated value }
          @cell{ X }
          @cell{ X }
          @cell{ X }
          @cell{ ^ }
          @emptycell
          @emptycell
          @emptycell
          @emptycell
          @emptycell
          @emptycell
          @emptycell
          @emptycell
       @endrow
     @endtable ^ - Supported on FX provided FXTMP is installed.

     @par Description

     This statement returns the result statistics of the measurement for the given pins.

     @starttable
       @startrow
          @header{ Argument }
          @header{ Spec Name }
          @header{ Description }
       @endrow
       @startrow
          @cell{ Pins }
          @emptycell
          @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
       @endrow
       @startrow
          @cell{ Stats }
          @emptycell
          @cell{ A structure of type #TMUStatStruct that has the following results listed:
                 - Max
                 - Min
                 - Standard Deviation
                 - Event Count }
       @endrow
       @startrow
          @cell{ SimulatedValue }
          @emptycell
          @cell{ A simulated value. In simulator mode this value is
                 returned back as a measurement result if it's not
                 overridden by an active simulator database. }
       @endrow
     @endtable

     @par Errors

     - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

     @par Examples

     @code
TMUStatsStruct Stats;
TMU.ReadMeasureStats(MyPins, Stats, SimVal);
     @endcode

     @par See Also

     - SetRiseTimeMeasure() - Sets the TMU to measure rise time.
     - SetFallTimeMeasure() - Sets the TMU to measure fall time .
     - SetPulseWidthMeasure() - Sets the TMU to measure pulse width.
     - SetDelayMeasure() - Sets the TMU to measure delay.
     - SetFrequencyMeasure() - Sets the TMU to measure frequency.
     - SetPeriodMeasure() - Sets the TMU to measure period.
     - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
     - SetDigitizeMeasure() - Sets the TMU to digitize.
     - Start() - Starts the measurement.
     */
     static  void  ReadMeasureStats (const PinML& pins, TMUStatStruct& Stats,  const TMUStatStruct&  SimulatedValue);
 /*
     static  FloatM    ReadMax (const PinM&  pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMax (const PinML& pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMax (const PinML& pins, const FloatM1D&   SimulatedValue);

     static  FloatM    ReadMin (const PinM&  pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMin (const PinML& pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMin (const PinML& pins, const FloatM1D&   SimulatedValue);

     static  FloatM    ReadStandardDeviation (const PinM&  pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadStandardDeviation (const PinML& pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadStandardDeviation (const PinML& pins, const FloatM1D&   SimulatedValue);

     static  UnsignedM    ReadEventCount (const PinM&  pin,  const UnsignedM&     SimulatedValue);
     static  UnsignedM1D  ReadEventCount (const PinML& pin,  const UnsignedM&     SimulatedValue);
     static  UnsignedM1D  ReadEventCount (const PinML& pins, const UnsignedM1D&   SimulatedValue);
*/     	
    /** @} */

    /** @defgroup TMU_freq TMU Frequency Counter
    @{
    @ingroup TMUAPIs
    These statements measure a signal frequency on digital pins by counting periods over a
    specified time duration.
    */
    // 5. MEASURE FREQUENCY BY COUNTING (MeasureFrequencyByCount Methods)
  					
    /**
    @par Synopsis

    - TMU.MeasureFrequencyByCount (Pins, PulseCount, Expected, Result, SimulatedValue);
    - TMU.MeasureFrequencyByCount (Pins, Name, PulseCount, Expected, TriggerMode, Result, SimulatedValue);
    - TMU.MeasureFrequencyByCount (Pins, Name, PulseCount, Expected, TriggerLocation, Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ The name of a valid PatternBurst object\, a valid Pattern object\, or a valid Pattern Label string. }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D PulseCount }
         @cell{ I }
         @cell{ A value representing the number of input pulses to be encompassed }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Expected }
         @cell{ I }
         @cell{ The expected result approximately }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ StringS TriggerLocation }
         @cell{ I }
         @stackcell2{ Pattern Label
                      , #UTL_VOID}
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @stackcell2{ ,X }
         @stackcell2{ ,X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #TMUTriggerModeS TriggerMode }
         @cell{ I }
         @stackcell2{ #TMU_TRIGGER_NOW, #TMU_TRIGGER_START }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X, }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Result }
         @cell{ O }
         @cell{ The measured frequency }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable

    @par Description

    These methods are used to measure frequency on digital pins by
    utilizing a frequency counting technique. Pulses at the specified
    pins are counted during a predetermined time interval (gate
    time). The gate time is determined from the expected value,
    the desired pulse count, and the hardware constraints. The actual
    pulse count, gate time, and resolution of the last measurement
    can be obtained with the ReadPulseCount(), ReadGateTime(),
    and ReadResolution() statements respectively.

    The first method performs an immediate measurement. The other
    methods allow a measurement to be synchronized with a pattern
    burst.

    @note For VI100 only TMU_TRIGGER_IMMEDIATE can be used for this functionality. The TriggerType field of SetTrigger() API can be used to alter the trigger type. <BR>
    For GX1<sub>x</sub> and PD3<sub>x</sub> the high comparator is used by default for this functionality.
    The Edge field of the SetTrigger() API can be used to alter the comparator selection. <BR>
    @note For GX1<sub>x</sub> the instrument driver uses the ExpectedFrequency parameter to automatically select the correct prescaler value based on the following information:
          - 1 for ExpectedFrequency \<= 66.7 MHz
          - 2 for 66.7 MHz \< ExpectedFrequency \< 166 MHz
          - 4 for 166 MHz \<= ExpectedFrequency \< 332 MHz
          - 8 for ExpectedFrequency \>= 332 MHz <BR>

    @note For GX1<sub>x</sub> when measuring frequencies above 66.7 MHz, the driver selects a prescaler value to ensure that the signal is high for a minimum of 7.5 ns and low for a minimum of 7.5 ns. <BR>
    For GX1<sub>x</sub> in the special case of measuring narrow pulse width signals below 66.7 MHz, using a higher ExpectedFrequency (e.g. 70 MHz) will 'nudge' the driver to a pre-scalar value of 2 when it would normally select 1. <BR>
    For GX1<sub>x</sub> the prescaler value set by SetPrescaler() is not used by this API.

    @note When using GX1<sub>x</sub> for frquencies up to 100MHz it is possible to measure frequency by using a digital Capture and post processing
    with MATH.MeasureFrequency(). For low-jitter signals the accuracy of this approach can be better than 5ns, depending on the capture
    window and the capture frequency with respect to signal frequency.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Pattern Name is:
                - The name of valid PatternBurst object. The PatternBurst object must
                 be configured in the active PatternSetup
                 defined in the Entry objects of the Test object.
                - The name of a valid Pattern object\, or a valid
                 Pattern Label string. The Pattern object must
                 be configured in the active PatternSetup object
                 defined in the Entry objects of the Test object.
                 The Pattern Label string is
                 composed of a Pattern object name and a
                 Label separated by a period (&lt;pattern&gt;.&lt;label&gt;). }
      @endrow
      @startrow
         @cell{ PulseCount }
         @cell{ DIGITAL_FREQ_COUNT_SPEC }
         @cell{ A number of input pulses to be considered.
                This parameter affects the accuracy of the measurement
                and the test time. If zero is passed\, the driver
                will select the gate time automatically and the
                resolution may not be satisfactory. The following
                pulse count values are valid: 0\, 10\, 100\, 1000\,
                100000\, 1000000. The actual pulse count might be
                slightly different because of hardware constraints
                or insufficient number of pulses and can be obtained
                with the ReadPulseCount() method. }
      @endrow
      @startrow
         @cell{ Expected }
         @emptycell
         @cell{ This value indicates the expected multi-site
                result per pin. It is used in conjunction with the
                pulse count to determine the gate time\, which can
                be obtained with the ReadGateTime() method.
                Passing a zero will result in an automatic setup
                and the resolution may not be satisfactory. The
                specified pulse count is irrelevant in that case. }
      @endrow
      @startrow
         @cell{ TriggerLocation }
         @emptycell
         @cell{The trigger location is used to trigger the measurement at a specific location within the
            pattern burst. This field needs to be a valid Pattern Label string composed of a Pattern
            object name and a Label separated by a period (&lt;pattern&gt;.&lt;label&gt;). }
      @endrow
      @startrow
         @cell{ TriggerMode }
         @cell{ #TMU_TRIGGER_MODE }
         @cell{ A measure trigger mode.
                - #TMU_TRIGGER_NOW causes the
                measurement to be executed immediately.
                - #TMU_TRIGGER_START requires a single trigger event to start a measurement.
                If a Pattern Burst is specified and
                a serialization is necessary\, the driver will re-execute
                the Pattern Burst repeatedly until it collects measurements
                for all pins and sites. For example\, the FX1 option
                has a frequency counting circuit for every four
                channels and requesting a measurement on such a
                group will require serialization. The
                pattern trigger information is defined by the TriggerLocation.}
      @endrow
      @startrow
         @cell{ Result }
         @cell{ DIGITAL_FREQ_COUNT_SPEC }
         @cell{ A multi-site value per pin representing the
                frequency measurement. If the circuit is used for
                counting pulses\, this value should be disregarded
                and the pulse count should be obtained with the ReadPulseCount() method. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Context

    These methods must be called within the scope of an active Pattern Setup object.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_CONTEXT - An attempt is made to call the routine
    that involves a pattern burst when no proper Pattern Setup object is in scope.

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.

    - #ERR_INVALID_PARAMETER - An attempt is made to pass
    a parameter that is not valid or if #TMU_TRIGGER_START is used
    and the trigger connect path is not equal to #TMU_TRIGGER_ON_SYNCREF.

    @par Examples

    @code
TMU.SetTrigger (MyPins, TMU_TRIGGER_ON_SYNCREF, MySyncRef);
FloatM1D MyFreq;
TMU.MeasureFrequencyByCount (MyPins, MyBurst, 1000, 10MHz, TMU_TRIGGER_START, MyFreq, 9.95MHz);
    @endcode

    @par See Also

    - SetTrigger() - Connects the trigger source.
    - ReadPulseCount() - Returns the actual pulse count from the last measurement.
    - ReadGateTime() - Returns the actual gate time from the last measurement.
    - ReadResolution() - Returns the actual resolution from the last measurement.
    - PatternSetup - See the Pattern Setup object for various services.
    */
    static  void  MeasureFrequencyByCount (const PinM&  pin , const UnsignedM&   PulseCount, const FloatM&   Expected, FloatM&   Results, const FloatM&   SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM&   PulseCount, const FloatM&   Expected, FloatM1D& Results, const FloatM&   SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM&   PulseCount, const FloatM&   Expected, FloatM1D& Results, const FloatM1D& SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected, FloatM1D& Results, const FloatM&   SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected, FloatM1D& Results, const FloatM1D& SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinM& pin, const StringS& Name, const UnsignedM& PulseCount,
                                             const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM& Results, const FloatM& SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM& PulseCount,
                                               const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM& SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount,
                                               const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM& SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM& PulseCount,
                                               const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM1D& SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount,
                                               const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D& SimulatedValue);

// New APIs for synchronous frequency measurements (see next 5 APIs)
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinM  &pin,  const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM   &Results, const FloatM   &SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM   &SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM1D &PulseCount, const FloatM1D &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM   &SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM1D &SimulatedValue);
    /** See @ref MeasureFrequencyByCount() */
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM1D &PulseCount, const FloatM1D &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM1D &SimulatedValue);
/**
    @par Synopsis

    - TMU.ReadPulseCount (Pins, Results, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Results }
         @cell{ O }
         @cell{ The actual pulse count from the last measurement }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D SimulatedValues }
         @cell{ I }
         @cell{ A simulated value }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the number of pulses counted during the last MeasureFrequencyByCount() call.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ The actual pulse count from the last measurement }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D Results(MyPins.GetNumPins());
TMU.ReadPulseCount (MyPins, Results, 100);
    @endcode

    @par See Also

    - MeasureFrequencyByCount() - Measures frequency using pulse counting.
    */
    static  void  ReadPulseCount (const PinM&  pin,  UnsignedM& Result,    const UnsignedM& SimulatedValues);
    /** See @ref ReadPulseCount() */
    static  void  ReadPulseCount (const PinML& pins, UnsignedM1D& Results, const UnsignedM& SimulatedValues);
    /** See @ref ReadPulseCount() */
    static  void  ReadPulseCount (const PinML& pins, UnsignedM1D& Results, const UnsignedM1D& SimulatedValues);

    /**
    @par Synopsis

    - TMU.ReadGateTime (Pins, Results, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ The actual gate time from the last measurement }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValues }
         @cell{ I }
         @cell{ A simulated value }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the actual gate time from the last MeasureFrequencyByCount() call.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Result }
         @emptycell
         @cell{ The gate time (in seconds) from the last measurement }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Results(MyPins.GetNumPins);
TMU.ReadGateTime (MyPins, Results, 10msec);
    @endcode

    @par See Also

    - MeasureFrequencyByCount() - Measures frequency using pulse counting.
    */
    static  void  ReadGateTime (const PinM&  pin,  FloatM&   Result,  const FloatM&   SimulatedValues);
    /** See @ref ReadGateTime() */
    static  void  ReadGateTime (const PinML& pins, FloatM1D& Results, const FloatM&   SimulatedValues);
    /** See @ref ReadGateTime() */
    static  void  ReadGateTime (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValues);

    /**
    @par Synopsis

    - TMU.ReadResolution (Pins, Results, SimulatedValues);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Results }
         @cell{ O }
         @cell{ The actual resolution from the last measurement }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValues }
         @cell{ I }
         @cell{ A simulated value }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the actual resolution from the last MeasureFrequencyByCount()
    call. It's applicable to the frequency measurements done by counting only.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Results }
         @emptycell
         @cell{ The resolution (in Hz) from the last measurement }
      @endrow
      @startrow
         @cell{ SimulatedValues }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's not
                overridden by an active simulator database. If #UTL_VOID
                is passed\, the instrument drivers will be called
                to produce a simulated result (typically zero). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
FloatM1D Results(MyPins.GetNumPins);
TMU.ReadResolution (MyPins, Results, 1Hz);
    @endcode

    @par See Also

    - MeasureFrequencyByCount() - Measures frequency using pulse counting.
    */
    static  void  ReadResolution (const PinM&   pin, FloatM&   Result,  const FloatM&   SimulatedValues);
    /** See @ref ReadResolution() */
    static  void  ReadResolution (const PinML& pins, FloatM1D& Results, const FloatM&   SimulatedValues);
    /** See @ref ReadResolution() */
    static  void  ReadResolution (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValues);

    /** @} */

    /** @addtogroup TMU_triggers
    @{ */
    /**
    @par Synopsis

    - Mode = TMU.GetTriggerMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUTriggerModeM1D Mode }
         @cell{ O }
         @stackcell2{ #TMU_TRIGGER_NOW, #TMU_TRIGGER_START }
         @emptycell
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @stackcell2{ X, }
         @stackcell2{ X, }
         @stackcell2{ X, }
         @stackcell2{ X, }
         @stackcell2{ X, }
         @stackcell2{ X,X}
         @emptycell
         @stackcell2{ X, }
      @endrow
    @endtable

    @par Description

    This statement returns the measure trigger mode.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_TRIGGER_MODE }
         @cell{ A measure trigger mode.
                - #TMU_TRIGGER_NOW
                indicates that the next measurement will be executed
                immediately.
                - #TMU_TRIGGER_START indicates
                that a single trigger event is required to start
                a measurement that may be comprised of multiple samples. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUTriggerModeM1D Mode = TMU.GetTriggerMode (MyPins);
    @endcode

    @par See Also

    - MeasureFrequencyByCount() - Measures frequency using pulse counting.
    */
    static TMUTriggerModeM GetTriggerMode (const PinM& pin);
    /** See @ref GetTriggerMode() */
    static TMUTriggerModeM1D GetTriggerMode (const PinML& pins);
    /** @} */

    /** @defgroup TMU_measSetup TMU Measure Setup
    @{
    @ingroup TMUAPIs
    */
    // 6. TMU MISCELLANEOUS
    /**
    @par Synopsis

    - TMU.SetTimeout (Timeout);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ FloatS Timeout }
         @cell{ I }
         @cell{ Timeout }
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

    @par Description

    This statement sets the timeout. This timeout value will be considered
    in statements where the driver needs to wait for the response
    of the instrument (e.g. waiting for a measurement to complete).
    The maximum valid timeout value is 120 seconds.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Timeout }
         @cell{ TMU_TIMEOUT_SPEC }
         @cell{ A positive timeout value in seconds. The maximum valid timeout value is 120 seconds. }
      @endrow
    @endtable

    @par Errors

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to
    set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
TMU.SetTimeout (1sec);
    @endcode

    @par See Also

    - GetTimeout() - Retrieves the timeout.
    - Initialize() - Sets the TMU defaults.
    */
    static void SetTimeout (const FloatS& Timeout);

    /**
    @par Synopsis

    - Timeout = TMU.GetTimeout ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ FloatS }
         @cell{ I }
         @cell{ Timeout }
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

    @par Description

    This statement returns the timeout. This timeout value will be
    considered in statements where the driver needs to wait for
    the response of the instrument (e.g. waiting for a measurement to complete).

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_TIMEOUT_SPEC }
         @cell{ A positive timeout value in seconds. A zero indicates
                that the timeout is disabled\, which will result
                into an endless loop if the instrument does not
                respond for some reason (e.g. trigger not received\, faulty hardware). }
      @endrow
    @endtable

    @par Errors

    None.

    @par Examples

    @code
FloatS timeout = TMU.GetTimeout();
    @endcode

    @par See Also

    - SetTimeout() - Sets the timeout.
    */
    static FloatS GetTimeout ();

    /**
    @par Synopsis

    - TMU.Initialize (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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

    This statement initializes the TMU setup with the default values as follows.
     - Invalid measure value - #UTL_FAIL_VALUE
     - Expected measure value - 0
     - Desired pulse count - 0
     - Timeout - 1sec
     - Measure trigger mode - #TMU_TRIGGER_NOW
     - Prescaler set to 1 and Mux mode turned off.
     - Trigger edge type - #TMU_RISING_EDGE.
     - Measure digitize mode - #TMU_DIGITIZE_ABSOLUTE.
     - Measure mode - #TMU_MEASURE_VOLTAGE.
     - Measure type - #TMU_MEASURE_RISE_TIME.
     - Samples - 1.
     - Start comparator - #TMU_CMP_LOW.
     - Stop comparator - #TMU_CMP_HIGH.

    This is the condition of the TMU upon program load and upon system reset.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table.. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMU.Initialize (MyPins);
    @endcode

    */
    static void Initialize (const PinML& pins);

    /**
    @par Synopsis

    - MuxMode = TMU.GetMuxMode(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ #TMUMuxModeM1D MuxMode }
         @cell{ O }
         @stackcell2{ #TMU_NON_MUXED, #TMU_DUAL_MUXED }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ^,^}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns a EnumM1D representing the mux mode setting for the TMU.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TMU_MUX_MODE }
         @cell{
              - #TMU_NON_MUXED indicates that the TMU is not in mux
                mode.
              - #TMU_DUAL_MUXED indicates that the tmu is muxed.
                Limitations on ATMP<sub>x</sub> and QTMP channels apply. When muxed
                you can only use 2 of the four channels per ATMP<sub>x</sub> or QTMP board.}
      @endrow
    @endtable

    @par Restrictions

    No restrictions apply. Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
TMUMuxModeM1D Mux = TMU.GetMuxMode (MyPins);
    @endcode

    @par See Also

    - SetFrequencyMeasure() - Sets the TMU to measure frequency.
    - SetPeriodMeasure() - Sets the TMU to measure period.
    - SetDutyCycleMeasure() - Sets the TMU to measure duty cycle.
    - SetDigitizeMeasure() - Sets the TMU to digitize..
    */
    static  TMUMuxModeM   GetMuxMode     (const PinM&  pin);
    /** See @ref GetMuxMode() */
    static  TMUMuxModeM1D GetMuxMode     (const PinML& pins);

    /** @} */
    /** @addtogroup TMU_freq
    @{
    */
    /**
    @par Synopsis

    - Value = TMU.GetPrescaler(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ UnsignedM1D Value }
         @cell{ O }
         @cell{ Prescaler setting }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE<br>
      ^ - Supported on FX provided FXTMP is installed.

    @par Description

    This statement returns a value representing the prescaler setting for the TMU.
    The Prescaler Values can be 1, 2, 4, 8, 16 for FXTMP.
    The Prescaler Values can be 1, 2, 4, 8 for GX1<sub>x</sub>.

    Following is the description of the arguments.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ TMU_PRESCALER_SPEC }
         @cell{ A multi-site array with a prescaler value for each
                pin. This value is set with the SetPrescaler statements. Values can be 1\, 2\, 4\, 8\, 16. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D value = TMU.GetPrescaler (MyPins);
    @endcode

    @par See Also

    - SetPrescaler() - set the prescaler divisor.
    */
    static  UnsignedM   GetPrescaler     (const PinM&  pin);
    /** See @ref GetPrescaler() */
    static  UnsignedM1D GetPrescaler     (const PinML& pins);

    /**
    @par Synopsis

    - TMU.SetPrescaler(Pins, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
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
      @endrow
      @startrow
         @cell{ UnsignedM1D Value }
         @cell{ O }
         @cell{ Prescaler setting }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ ^ }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable ^ - Supported on FX provided FXTMP is installed.

    @par Description

    The signal to be measured can be divided prior to the measure circuitry, in
    order to allow period or frequency measurements of higher frequency signals.
    This statement sets the prescaler setting for the TMU to the specified value.
    The Prescaler Values can be 1, 2, 4, 8, 16 for FXTMP.
    The Prescaler Values can be 1, 2, 4, 8 for GX1<sub>x</sub>.

    Period or frequency measurements made with the prescaler set to a divisor
    other than 1 need to be divided or multiplied (respectively) by the prescaler
    divisor to correct the measurement value.

    @note For GX1<sub>x</sub> the prescaler setting is used for SetDelayMeasure() and MeasureDelay() APIs only.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table. }
      @endrow
      @startrow
         @cell{ Value }
         @cell{ TMU_PRESCALER_SPEC }
         @cell{ A multi-site array with a prescaler value for each
                pin. Values can be 1\, 2\, 4\, 8\, 16. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D value(MyPins.GetNumPins(), 2);
TMU.SetPrescaler (MyPins, value);
    @endcode

    @par See Also

    - GetPrescaler() - retrieve the current prescaler setting.
    - SetFrequencyMeasure() - Sets the TMU to measure frequency.
    - SetPeriodMeasure() - Sets the TMU to measure period.
    - SetDigitizeMeasure() - Sets the TMU to digitize.
    - SetDelayMeasure() - Sets the TMU to measure delay.
    */

    static void SetPrescaler (const PinML& pins, const UnsignedM& Value);
    /** See @ref SetPrescaler() */
    static void SetPrescaler (const PinML& pins, const UnsignedM1D& Value);

    /** @} */

    /** @defgroup TMU_levels TMU Levels
    @{
    @ingroup TMUAPIs
    */
    /**
    @par Synopsis

    - TMU.GetConstraints (Pins, Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
         @stackheaderPD3x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ #TMU_CONSTR Property }
         @cell{ I }
         @cell{ Parameter identifier }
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
         @cell{ FloatS1D&amp; MaxConstraint }
         @cell{ O }
         @cell{ Maximum constraint }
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
         @cell{ FloatS1D&amp; MinConstraint }
         @cell{ O }
         @cell{ Minimum constraint }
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

    - TMU.GetConstraints (Pins, Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ #TMU_CONSTR Property }
         @cell{ I }
         @cell{ Parameter identifier }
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
         @cell{ IntS1D&amp; MaxConstraint }
         @cell{ O }
         @cell{ Maximum constraint }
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
         @cell{ IntS1D&amp; MinConstraint }
         @cell{ O }
         @cell{ Minimum constraint }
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

    - TMU.GetConstraints (Pins, Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderQTMP
         @stackheaderATMPx
         @stackheaderFXTMP
         @stackheaderFX
         @stackheaderDPIN96
         @stackheaderGX1TMU
         @stackheaderVIS16TMU
         @stackheaderVI1x_TMU
         @stackheaderVI100_TMU
         @stackheaderPMVIxTMU
         @stackheaderAT1x_TMU
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital or TMU pins }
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
         @cell{ #TMU_CONSTR Property }
         @cell{ I }
         @cell{ Parameter identifier }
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
         @cell{ UnsignedS1D&amp; MaxConstraint }
         @cell{ O }
         @cell{ Maximum constraint }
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
         @cell{ UnsignedS1D&amp; MinConstraint }
         @cell{ O }
         @cell{ Minimum constraint }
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

    @par Description

    These statements return the constraints for the given pins. For
    every pin the maximum constraint value is computed as the minimum
    for all sites and the minimum constraint value is computed as
    the maximum for all sites. If constraints are defined for the
    pins in the Package Tool, they will prevail over the hardware constraints.

    If there is no constraint for a given parameter, the returned
    value will be the maximum or the minimum value that can fit in the type.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins\, pin groups or combinations of the resource types as indicated in the synopsis table.. }
      @endrow
      @startrow
         @cell{ Property }
         @emptycell
         @cell{ A #TMU_CONSTR parameter identifier. For example\,
                - #TMU_CONSTR_MEASURE_SAMPLES - measure samples (UnsignedS1D) }
      @endrow
      @startrow
         @cell{ MaxConstraint }
         @emptycell
         @cell{ A reference to a single-site array to hold a value
                for each pin representing the maximum constraint for the given parameter. }
      @endrow
      @startrow
         @cell{ MinConstraint }
         @emptycell
         @cell{ A reference to a single-site array to hold a value
                for each pin representing the minimum constraint for the given parameter. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    - #ERR_INVALID_PARAMETER - An attempt is made to pass
    a parameter identifier that is not valid for the specified pins.

    @par Examples

    @code
UnsignedS1D SamplesMax, SamplesMin;
TMU.GetConstraints (MyPins, TMU_CONSTR_MEASURE_SAMPLES, SamplesMax,
  SamplesMin);
    @endcode

    */
    static void GetConstraints (const PinM& pin,    const TMU_CONSTR& Property, FloatS& MaxConstraint,   FloatS& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& pin,   const TMU_CONSTR& Property, FloatS& MaxConstraint,   FloatS& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint);
    /** See @ref GetConstraints() */

    static void GetConstraints (const PinM& pin,    const TMU_CONSTR& Property, IntS& MaxConstraint,     IntS& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& pin,   const TMU_CONSTR& Property, IntS& MaxConstraint,     IntS& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, IntS1D& MaxConstraint,   IntS1D& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinM& pins,   const TMU_CONSTR& Property, UnsignedS& MaxConstraint,   UnsignedS& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, UnsignedS& MaxConstraint,   UnsignedS& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint);
    /** @} TMU_levels */

/** @} TMU */
private:

};//class

extern UTL_TMU TMU;     /**< Instantiated class for @ref TMUAPIs "TMU.*" driver API calls */

}//namespace UTL
#endif
