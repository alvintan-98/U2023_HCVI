#ifndef SERDES_APPS_DRIVER_H
#define SERDES_APPS_DRIVER_H

//-------------------------------------------------------------------------------------------------
// SERDES.h
//-------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic SERDES instrument driver defines the APIs for all the SERDES physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all SERDES functions, and have the physical
// drivers ignore APIs that they cannot support.
// This module implements a set of SERDES properties that represent atomic parameters to a SERDES instrument,
// and a set of APIs that breakdown a user's function into property values.  The physical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
//
// IMPLEMENTATION:
// Data classes:
// SERDES_PR is the set of SERDES properties which represent the values that define the state of any SERDES pin.
// SERDES parameter enums which work with the generic APIs.
// UTL_SERDES class contains the API for unison users.
// Initializes property names and IDs for generic and all physical drivers.
// All generic APIs.
//
// 2011-03-10 -jhanson
//-------------------------------------------------------------------------------------------------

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
    @brief Defines the @ref SERDESAPIs "SERDES.*" API calls */
    /** @defgroup SERDES_ENUMS SerDes Support Enums
    @{
        @ingroup SERDESAPIs
        @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.

    @par Enum Typedefs

    The typedefs supply ready-made EnumS, EnumM, and EnumM1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example,

    @code

    @endcode
    */

    /** Serdes Connection */
    enum SERDES_CONNECT_PATH {
        SERDES_DCL_TO_DUT,       /**< Instrument to DUT connection */
        SERDES_DCL_AC_TO_DUT,    /**< Instrument to AC coupled DUT connection */
        SERDES_DCL_DC_TO_DUT,    /**< Instrument to DC coupled DUT connection */
        SERDES_DISCONNECTED      /**< Instrument to DUT disconnected */
    };
    typedef EnumS<SERDES_CONNECT_PATH> SerdesConnectPathS;
    typedef EnumM<SERDES_CONNECT_PATH> SerdesConnectPathM;
    typedef EnumM1D<SERDES_CONNECT_PATH> SerdesConnectPathM1D;

    /** Serdes PinMode */
    enum SERDES_DRV_MODE
    {
        SERDES_DRV_MODE_PAT,     /**< Driver under pattern control */
        SERDES_DRV_MODE_LOW,     /**< P driver always low, N driver always high */
        SERDES_DRV_MODE_HIGH,    /**< P driver always high, N driver always low */
        SERDES_DRV_MODE_LOOPBACK /**< Incoming RX data transmitted onto TX */
    };
    typedef EnumS<SERDES_DRV_MODE>   SerdesDrvModeS;
    typedef EnumM<SERDES_DRV_MODE>   SerdesDrvModeM;
    typedef EnumM1D<SERDES_DRV_MODE> SerdesDrvModeM1D;

    enum SERDES_CMP_MODE
    {
        SERDES_CMP_MODE_PATTERN,    /**< Enable all fails */
        SERDES_CMP_MODE_OFF         /**< Disable all fails */
    };
    typedef EnumS<SERDES_CMP_MODE>   SerdesCmpModeS;
    typedef EnumM<SERDES_CMP_MODE>   SerdesCmpModeM;
    typedef EnumM1D<SERDES_CMP_MODE> SerdesCmpModeM1D;

    enum SERDES_LOAD_MODE
    {
        SERDES_LD_MODE_OFF,               /**< Disable termination */
        SERDES_LD_MODE_VTT                /**< 50 ohm termination */
    };
    typedef EnumS<SERDES_LOAD_MODE>   SerdesLoadModeS;
    typedef EnumM<SERDES_LOAD_MODE>   SerdesLoadModeM;
    typedef EnumM1D<SERDES_LOAD_MODE> SerdesLoadModeM1D;

    enum SERDES_COMMON_MODE
    {
        SERDES_COM_MODE_OFF,              /**< Disable common mode voltage */
        SERDES_COM_MODE_ON                /**< Enable common mode voltage */
    };
    typedef EnumS<SERDES_COMMON_MODE>   SerdesCommonModeS;
    typedef EnumM<SERDES_COMMON_MODE>   SerdesCommonModeM;
    typedef EnumM1D<SERDES_COMMON_MODE> SerdesCommonModeM1D;

    enum SERDES_JITTER_MODE
    {
        SERDES_JT_MODE_OFF,               /**< Jitter inducement disabled */
        SERDES_JT_MODE_PATTERN,           /**< Jitter inducement enabled by pattern */
        SERDES_JT_MODE_ON                 /**< Jitter inducement enabled */
    };
    typedef EnumS<SERDES_JITTER_MODE>   SerdesJitterModeS;
    typedef EnumM<SERDES_JITTER_MODE>   SerdesJitterModeM;
    typedef EnumM1D<SERDES_JITTER_MODE> SerdesJitterModeM1D;

    /** Serdes Disparity */
    enum SERDES_DISPARITY
    {
        SERDES_DISPARITY_NONE,            /**< Disparity off */
        SERDES_DISPARITY_8B10B            /**< 8b10b disparity correction */
    };

    /** Serdes Jitter Waveform */
    enum SERDES_JITTER_WF_TYPE
    {
        SERDES_JT_SINE_WAVE,              /**< Jitter waveform Sine Wave */
        SERDES_JT_TRIANGLE_WAVE,          /**< Jitter waveform Triangle */
        SERDES_JT_SQUARE_WAVE             /**< Jitter waveform Square */
    };
    typedef EnumS<SERDES_JITTER_WF_TYPE>   SerdesJitterWFTypeS;
    typedef EnumM<SERDES_JITTER_WF_TYPE>   SerdesJitterWFTypeM;
    typedef EnumM1D<SERDES_JITTER_WF_TYPE> SerdesJitterWFTypeM1D;

    /** Serdes Status Code */
    enum SERDES_STATUS_CODE
    {
        SERDES_STATUS_NO_ERROR,                 /**< No error detected. This ENUM is not returned by HSIO */
        SERDES_STATUS_SIGNAL_DETECT,            /**< No signal detected. This ENUM is not returned by HSIO  */
        SERDES_STATUS_CLOCK_DATA_RECOVERY,      /**< CDR failed */
        SERDES_STATUS_SYNC_KEY_TIMEOUT,         /**< Sync Key not found */
        SERDES_STATUS_MATCH_KEY_TIMEOUT,        /**< One or more Match Key failed */
        SERDES_STATUS_ACQUISITION_UNDERFLOW,    /**< Acquisition underflow detected */
        SERDES_STATUS_ACQUIRE_COUNT,            /**< Actual acquire count less than expected */
        SERDES_STATUS_ALARM,                    /**< Over-voltage or Power fault detected */
        SERDES_STATUS_MEMORY_INTERFACE,         /**< Memory interface error detected */
        SERDES_STATUS_TRACKING,                 /**< Tracking error detected */
        SERDES_STATUS_PERIOD_LOCK,              /**< Period/Frequency setup lock failed */
        SERDES_STATUS_COMPARE_FAILURES,         /**< Compare failures detected */
        SERDES_STATUS_COMPARE_OVERFLOW,         /**< Compare overflow detected */
        SERDES_STATUS_IDLE,                     /**< Sequencer is Idle */
        SERDES_STATUS_RUNNING,                  /**< Sequencer is Running */
        SERDES_STATUS_INFINITE_REPEAT,          /**< Sequencer is in Infinite Repeat */
        SERDES_STATUS_USER_KEEP_ALIVE,          /**< Sequencer is in User Keep Alive */
        SERDES_STATUS_HOME_KEEP_ALIVE           /**< Sequencer is in Home Keep Alive */
    };
    typedef EnumS<SERDES_STATUS_CODE>   SerdesStatusS;
    typedef EnumM<SERDES_STATUS_CODE>   SerdesStatusM;
    typedef EnumM1D<SERDES_STATUS_CODE> SerdesStatusM1D;

    /** Serdes Alarms */
    enum SERDES_ALARMS
    {
        SERDES_ALARM_NONE = 0,                  /**< No alarm (integer value 0x0) */
        SERDES_ALARM_OVER_VOLTAGE_DETECT = 1,   /**< Over voltage alarm (integer value 0x1) */
        SERDES_ALARM_POWER_FAULT = 2            /**< Power fault alarm (integer value of 0x2) */
    };

    typedef EnumS<SERDES_ALARMS>   SerdesAlarmsS;
    typedef EnumM<SERDES_ALARMS>   SerdesAlarmsM;
    typedef EnumM1D<SERDES_ALARMS> SerdesAlarmsM1D;

    /** Serdes Counters */
    enum SERDES_COUNTER
    {
        SERDES_FAIL_COUNTER   /**< Fail Counter */
    };
    typedef EnumS<SERDES_COUNTER> SerdesCounterS;

    enum SERDES_CONSTR
    {
        SERDES_CONSTR_VSWING,          /**< Vswing voltage for drive channels */
        SERDES_CONSTR_VIL,             /**< Input voltage low limit for drive channels */
        SERDES_CONSTR_VIH,             /**< Input voltage high limit for drive channels */
        SERDES_CONSTR_VOB,             /**< Out of band voltage limit for drive channels */
        SERDES_CONSTR_VCOM,            /**< Common mode voltage for drive channels */
        SERDES_CONSTR_EMPHASIS,        /**< Pre-emphasis percentage for the drive channels */
        SERDES_CONSTR_EMPHASIS_POST_TAP1,        /**< Post-tap1-emphasis percentage for the drive channels */
        SERDES_CONSTR_EMPHASIS_POST_TAP2,        /**< Post-tap2-emphasis percentage for the drive channels */
        SERDES_CONSTR_VOD,             /**< Differential voltage threshold for compare channels */
        SERDES_CONSTR_VREF,            /**< Voltage reference (vterm) for the compare channels */
        SERDES_CONSTR_EQUALIZATION,    /**< Equalization percentage for the compare channels */
        SERDES_CONSTR_EQUALIZATION_DCGAIN,    /**< Equalization DCGain value for the compare channels */
        SERDES_CONSTR_NUM              /**< Number of constraints */
    };

    /** Serdes Emphasis Control */
    enum SERDES_EMPHASIS_CONTROL
    {
        SERDES_EMPHASIS_PRE_TAP,      /**< Controls the pre-emphasis on the data bit before the transition */
        SERDES_EMPHASIS_POST_TAP1,    /**< Controls the post-emphasis on the transition bit */
        SERDES_EMPHASIS_POST_TAP2     /**< Controls the post-emphasis on the following transition bit */
    };
    typedef EnumM<SERDES_EMPHASIS_CONTROL>   SerdesEmphasisControlM;

    /** Serdes Trigger Control */
    enum SERDES_TRIGGER_EVENT {
        SERDES_TRIGGER_HIGH,      ///< Triggering will occur when a high of the trigger signal is detected
        SERDES_TRIGGER_LOW,       ///< Triggering will occur when a low of the trigger signal is detected
        SERDES_TRIGGER_RISING,    ///< Triggering will occur when a rising edge of the trigger signal is detected
        SERDES_TRIGGER_FALLING,   ///< Triggering will occur when a falling edge of the trigger signal is detected
        SERDES_TRIGGER_ANY_EDGE   ///< Triggering will occur when either a rising or falling edge of the trigger signal is detected
    };
    typedef EnumS<SERDES_TRIGGER_EVENT>      SerdesTriggerEventS;
    typedef EnumM<SERDES_TRIGGER_EVENT>      SerdesTriggerEventM;  
    typedef EnumM1D<SERDES_TRIGGER_EVENT>    SerdesTriggerEventM1D;

    /** @} */


    //----------------------------------------------------------------------------------------------------------------------------

    /** @defgroup SERDES_STRUCTS Serdes API Support Structs
    @{
    @ingroup SERDESAPIs
    */

    /** @brief Struct for SERDES.* sequence Dataset info 
    @details
    
    @anchor SERDESDatasetStruct
    @par DatasetStruct

    The DatasetStruct is used to define specific elements of a SERDES sequence. The Dataset configuration definition is implemented as a struct. The 
    following table contains the various DatasetStruct fields and their acceptable values.

    @starttable
      @startrow
         @header{ DatasetStruct Field }
         @header{ Description }
         @header{ Reference }
      @endrow
      @startrow
         @cell{ StringS Mode }
         @cell{ One of "Drive"\, "Compare"\, "Acquire"\, or "Mask". }
         @cell{ @ref SERDESStructMode "DatasetStruct Mode Field". }
      @endrow
      @startrow
         @cell{ StringS Location }
         @cell{ Data destination: "SRAM" or "DRAM". }
         @cell{ @ref SERDESStructLocation "DatasetStruct Location Field". }
      @endrow
      @startrow
         @cell{ StringS BuiltIn }
         @cell{ Supported builtin patterns types. }
         @cell{ @ref SERDESStructBuiltIn "DatasetStruct BuiltIn Field".}
      @endrow
      @startrow
         @cell{ StringS Instr }
         @cell{ Dataset Instruction. i.e. "RPT 2\, SYNC ON". }
         @cell{ @ref SERDESStructInstr "DatasetStruct Instruction Field". }
      @endrow
    @endtable

    @anchor SERDESStructMode
    @par DatasetStruct Mode Field

    Operating modes of the dataset. Must be one of "Drive" (for transmit), "Compare", "Acquire", or "Mask" (for receive).

    @starttable
      @startrow
         @header{ DatasetStruct Mode }
         @header{ Description }
         @stackheaderHSIO_TX
         @stackheaderHSIO_RX
         @stackheaderHSI1x_TX
         @stackheaderHSI1x_RX
         @stackheaderHSI2x_TX
         @stackheaderHSI2x_RX
      @endrow
      @startrow
	 @cell{ Drive }
         @cell{ Define Dataset as a send waveform for transmit. }
         @cell{ X }
	 @emptycell
         @cell{ X }
	 @emptycell
         @cell{ X }
	 @emptycell
      @endrow
      @startrow
	 @cell{ Compare }
         @cell{ Define Dataset as a capture waveform that performs real time compare with data from DUT.  }
	 @emptycell
         @cell{ X }
	 @emptycell
         @cell{ X }
	 @emptycell
         @cell{ X }
      @endrow
      @startrow
	 @cell{ Acquire }
         @cell{ Define Dataset as a capture waveform that captures data from DUT.  }
	 @emptycell
         @cell{ X }
	 @emptycell
	 @emptycell
	 @emptycell
	 @emptycell
      @endrow
      @startrow
	 @cell{ %Mask }
         @cell{ Define Dataset as a capture waveform with no compare or acquire operation. For example, Dataset can be used for training. }
	 @emptycell
	 @cell{ X }
	 @emptycell
	 @emptycell
	 @emptycell
	 @emptycell
      @endrow
    @endtable


    @anchor SERDESStructLocation
    @par DatasetStruct Location Field

    Optional string to indicate the target memory type of the instrument (the default is "SRAM").

    @starttable
      @startrow
         @header{ DatasetStruct Location }
         @header{ Description }
         @stackheaderHSIO_TX
         @stackheaderHSIO_RX
         @stackheaderHSI1x_TX
         @stackheaderHSI1x_RX
         @stackheaderHSI2x_TX
         @stackheaderHSI2x_RX
      @endrow
      @startrow
         @cell{ SRAM }
         @cell{ Short memory }
	 @cell{ X }
	 @cell{ X }
         @emptycell
	 @cell{ X }
         @emptycell
	 @cell{ X }
      @endrow
      @startrow
         @cell{ DRAM }
         @cell{ Deep memory }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
         @emptycell
	 @cell{ X }
         @emptycell
      @endrow
    @endtable

    HSIO SRAM is limited to 16K of symbols
    HSIO DRAM is limited to 128M of symbols
    HSI1<sub>x</sub>/HSI2<sub>x</sub> SRAM is limited to 1M bits (RX only)
    HSI1<sub>x</sub>/HSI2<sub>x</sub> DRAM is limited to 1G bits (TX only)


    How to decide between using DRAM and SRAM for the HSIO instrument:
    - DRAM is deeper, SRAM allows up to 16K total symbols.
    - The use of DRAM restricts all four channels in that half the board to be all transmit or all receive. SRAM allows the selection per channel.
    - When a RPT N is used, the element is loaded into the DRAM N times, consuming N times the element's length in memory.
    - This field is ignored if a \"BuiltIn\" pattern is specified.

    The HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments support SRAM for RX operations and supports DRAM for TX operations.

    @anchor SERDESStructBuiltIn
    @par DatasetStruct Builtin Pattern Type Field
    
    The Dataset can be configured to use builtin pattern generators in
    the hardware. The interpreter of this field will accept either a
    single string or a list of comma separated strings. Each instrument
    will parse the string and take the first pattern that it recognizes.
    If the string is blank, the driver will assume the pattern is
    sourced from the Symbol Data field. If the instrument driver does not
    recognize a pattern in the string, an error condition will occur. The
    following are the names that the SERDES driver will
    recognize as valid builtin patterns:

    @starttable
      @startrow
         @header{ DatasetStruct Builtin }
         @header{ Description }
         @stackheaderHSIO_TX
         @stackheaderHSIO_RX
         @stackheaderHSI1x_TX
         @stackheaderHSI1x_RX
         @stackheaderHSI2x_TX
         @stackheaderHSI2x_RX
      @endrow
      @startrow
         @cell{ PRBS5 }
         @cell{ PRBS algorithm using 5 bits = x^5 + x^4 + x^2 + x + 1 }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS7 }
         @cell{ PRBS algorithm using 7 bits = x^7 + x^6 + 1 }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS9 }
         @cell{ PRBS algorithm using 9 bits = x^9 + x^5 + 1 }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS11 }
         @cell{ PRBS algorithm using 11 bits = x^11 + x^9 + 1 }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS13 }
         @cell{ PRBS algorithm using 13 bits = x^13 + x^12 + x^10 + x^9 + 1 }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS15 }
         @cell{ PRBS algorithm using 15 bits = x^15 + x^14 + 1 }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS21 }
         @cell{ PRBS algorithm using 21 bits = x^21 + x^19 + 1 }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS23 }
         @cell{ PRBS algorithm using 23 bits = x^23 + x^18 + 1 }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS31 }
         @cell{ PRBS algorithm using 31 bits = x^31 + x^28 + 1 }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS5_INV }
         @cell{ Inverse PRBS algorithm using 5 bits = ~(x^5 + x^4 + x^2 + x + 1) }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS7_INV }
         @cell{ Inverse PRBS algorithm using 7 bits = ~(x^7 + x^6 + 1) }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS9_INV }
         @cell{ Inverse PRBS algorithm using 9 bits = ~(x^9 + x^5 + 1) }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS11_INV }
         @cell{ Inverse PRBS algorithm using 11 bits = ~(x^11 + x^9 + 1) }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS13_INV }
         @cell{ Inverse PRBS algorithm using 13 bits = ~(x^13 + x^12 + x^10 + x^9 + 1) }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS15_INV }
         @cell{ Inverse PRBS algorithm using 15 bits = ~(x^15 + x^14 + 1) }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS21_INV }
         @cell{ Inverse PRBS algorithm using 21 bits = ~(x^21 + x^19 + 1) }
         @emptycell
         @emptycell
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS23_INV }
         @cell{ Inverse PRBS algorithm using 23 bits = ~(x^23 + x^18 + 1) }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ PRBS31_INV }
         @cell{ Inverse PRBS algorithm using 31 bits = ~(x^31 + x^28 + 1) }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ TOGGLE }
         @cell{ Toggle between zero and one data }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ ALL_ONE }
         @cell{ All one data }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ ALL_ZERO }
         @cell{ All zero data }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
      @startrow
         @cell{ K28_5 }
         @cell{ Alternate between positive and negative version of K28.5 symbol }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
	 @cell{ X }
      @endrow
    @endtable

    @anchor SERDESStructInstr
    @par DatasetStruct Instruction Field

    The following table shows the syntax for the Dataset based instructions that are defined
    in the configuration struct. These instructions affect the element of the Dataset being
    programming. The instructions are specified as a comma separated string containing
    the instruction followed by the operand for each separate instruction:

    @starttable
      @startrow
         @header{ Dataset<br>Instruction<br>Name }
         @header{ Dataset<br>Instruction<br>Operand }
         @header{ Description }
         @stackheaderHSIO_TX
         @stackheaderHSIO_RX
         @stackheaderHSI1x_TX
         @stackheaderHSI1x_RX
         @stackheaderHSI2x_TX
         @stackheaderHSI2x_RX
      @endrow
      @startrow
         @cell{ RPT }
         @cell{ # or INF }
         @cell{ Capture or Send instruction specifying the waveform
             repeat count\, or INF to repeat until the next trigger occurs.
             When repeat is used with a capture waveform\, the total
             acquired waveform length is the defined waveform length times
             the repeat count. If used in conjunction with a matchword\, the
             match occurs for each integral waveform. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
	 @cell{ SUB }
         @cell{ # }
         @cell{ Capture or Send instruction to divide the frequency of this
                waveform. It defaults to 1\, and may be set to even multiples
                between 2 and 62. For HSIO\, a subrate change may only
                occur once per sequence. There may only be one subrate
                change in a sequence\, i.e.\, two subrates total. The subrate
                setting can be on multiple elements within the sequence. }
	 @cell{ X }
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ OOB }
         @cell{ ON or OFF }
         @cell{ Send instruction to enable the out of band signal level for
                this element of the sequence. The TX differential signal levels collapse to
                the programmed Vob level. In out of band\, the TX
                differential channel outputs are identical - both the P and
                N lines transition to some level between Vih and Vih - 1.0
                volts. Out of band signaling does not take place at the
                same rate as differential signaling. The minimum time that
                can be spent in out of band state is specified 16 symbols.
                Out of band signaling is used to tell the DUT to go into
                sleep mode or some other low power state. }
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ TRACK }
         @cell{ ON or OFF }
         @cell{ Capture instruction to enable Clock Data Recovery
                (tracking) for this waveform. This instruction may not be
        	changed more frequently than every 432 symbols on HSIO.@newline
        	Generally\, an RX channel is taken out of track and put into
        	freeze mode ( track is omitted) when the DUT output
        	transitions to OOB (Out Of Band). OOB modes sets the
        	device outputs to equal voltage. The outputs will have
        	noise and generate asynchronous transitions on the high
        	gain receivers. If the channel is in track mode it will try to
        	find a phase of clock that is synchronous to the noise.
        	Since the noise is asynchronous\, the clock will no longer
        	track data. The preferred method is to set the RX channel
        	in the freeze mode when the DUT enters its OOB state and
        	turn it back to track mode when the DUT reinitiates
        	transmission of valid data.  }
         @emptycell
	 @cell{ X }
         @emptycell
	 @cell{ X }
         @emptycell
	 @cell{ X }
      @endrow
      @startrow
	 @cell{ JITTER }
         @cell{ ON or OFF }
         @cell{ Send instruction to enable jitter for this sequence. }
	 @cell{ X }
         @emptycell
	 @cell{ * }
         @emptycell
	 @cell{ * }
         @emptycell
      @endrow
      @startrow
	 @cell{ CMODE }
         @cell{ ACQ or MASK }
         @cell{ Capture instruction to select the acquisition\, or %Mask
                compare for the waveform. If not specified\, it defaults to MASK mode. }
         @emptycell
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ SYNC }
         @cell{ ON or OFF }
         @cell{ Capture instruction to enable alignment to the sync word
                for this waveform. May not be combined with matchword.
                The HSIO finds the sync word (as defined in the PinType
                Sync Word)\, then executes the waveform. }
         @emptycell
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ MATCH# }
         @cell{ ON or OFF }
         @cell{ Capture instruction to enable alignment to the match word
                for this waveform. In HSIO\, there are four match words
                available per pin; each match word is 40 bits in length.
                More than four unique match words loaded into a
                sequence will produce an error. Valid entries are "0"\, "1"\,
                and "x". X is the mask symbol\, and matches both "0" and
                "1". The latest acquired bit is on the Left\, and the earliest
                is on the right.@newline
                The HSIO finds the match word\, then executes the waveform. }
         @emptycell
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ EYEMASK }
         @cell{ ON or OFF }
         @cell{ Enable or disable @ref SERDES_EyeMask. If not specified\, the eyemask
                will be default to OFF. For the HSIO there can be only one
                element within a sequence with eye mask enabled. See @ref SERDES_EyeMask. }
         @emptycell
	 @cell{ X }
         @emptycell
	 @cell{ * }
         @emptycell
	 @cell{ * }
      @endrow
      @startrow
	 @cell{ LOOP }
         @cell{ # }
         @cell{ The LOOP instruction is not supported as a Dataset Instruction. This instruction is only supported as a Symbol Instruction.}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ ENDLOOP }
         @emptycell
         @cell{ The ENDLOOP instruction is not supported as a Dataset Instruction. This instruction is only supported as a Symbol Instruction.}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ KA }
         @emptycell
         @cell{ Identifies the termination point of a sequence. Without a KA instruction 
                the sequence will terminate into Home Keep Alive. }
	 @cell{ X }
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ COUNT }
         @cell{ # }
         @cell{ The COUNT value and the symbol length value (supplied via the DefineSequence
                API) specify the duration of the Dataset (COUNT value * SymbolLength value = duration in bits). }
	 @cell{ X }
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
	 @cell{ INIT }
         @cell{ # }
         @cell{ The INIT value specifies the seed value for PRBS patterns. }
	 @cell{ X }
	 @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @endtable * - The HSI1<sub>x</sub> and HSI2<sub>x</sub> do not support the ability to control "JITTER" and "EYEMASK" on a per element basis within
                    a sequence. Instead the jitter enable and eye mask enable are controlled outside the scope of a sequence definition.
                    While there are no hardware setup differences for these instructions, the system does allow "JITTER ON" and 
                    "EYEMASK ON"; however, it faults when "JITTER OFF" or "EYEMASK OFF" is encountered.

    See Also @ref SERDESSymbolInstructions "Dataset Symbol Instructions"

    */
    // Global configurations definitions for a Dataset
    struct DatasetStruct                    /** */
    {
        StringS Mode;                       /**< "Drive", "Compare", "Acquire", or "Mask".   */
        StringS Location;                   /**< Data destination: "SRAM" or "DRAM".         */
        StringS BuiltIn;                    /**< Instrument specific builtin patterns.      */
        StringS Instr;                      /**< Element Instruction. i.e. "RPT 2, SYNC ON". */
        // Initialization constructors
        DatasetStruct (const StringS& mode = "Drive") :
            Mode(mode), Location(UTL_VOID), BuiltIn(UTL_VOID), Instr(UTL_VOID)
            {
            // Intentionally kept blank
            }
        DatasetStruct (const StringS& mode,
                       const StringS& location) :
            Mode(mode), Location(location), BuiltIn(UTL_VOID), Instr(UTL_VOID)
            {
            // Intentionally kept blank
            }
        DatasetStruct (const StringS& mode,
                       const StringS& location,
                       const StringS& builtin) :
            Mode(mode), Location(location), BuiltIn(builtin), Instr(UTL_VOID)
            {
            // Intentionally kept blank
            }
        DatasetStruct (const StringS& mode,
                       const StringS& location,
                       const StringS& builtin,
                       const StringS& instruction) :
            Mode(mode), Location(location), BuiltIn(builtin), Instr(instruction)
            {
            // Intentionally kept blank
            }
    };

    /** @} */

    //-------------------------------------------------------------------------------------------------

    /** @brief Class for the @ref SERDESAPIs "SERDES.*" API calls */
    class UTL_SERDES
    {
    /** @defgroup SERDESAPIs Serdes Instruments
    @{
    @ingroup Drivers

    @anchor SerdesTools
    @par Serdes APIs
    These commands are used for controlling the SerDes (Serializer - Deserializer) instruments.

    @anchor SERDESsupport        
    @par Supported Platforms and SERDES Instruments

    @starttable
      @startrow
         @header{ SERDES Instruments }
         @stackheaderHSIO_TX
         @stackheaderHSIO_RX
         @stackheaderHSI1x_TX
         @stackheaderHSI1x_RX
         @stackheaderHSI2x_TX
         @stackheaderHSI2x_RX
      @endrow
      @startrow
         @cell{ Diamond<sub>X</sub> }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ DxV }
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
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable

    The SERDES APIs defined in the Unison language are supported for
    use on HSIO and  HSI1<sub>x</sub>/HSI2<sub>x</sub> instruments in the Diamond<sub>X</sub>, DxV, and X-Series test systems.

    @par HSIO Initialization

    The HSIO automatically goes into an initialize state when the program is
    loaded, and at the end of test for each program run. In this initialize state:
    - The TX %Pattern Sequencer is programmed to OOB mode.
    - The DUT relay is opened to AC coupled
    - The PPMU is set to force Vref on the 8mA range, connected to the DUT through a 1KOhm FET.

    @par HSI1<sub>x</sub> Initialization

    Upon test program load the HSI1<sub>x</sub> automatically goes into the following initialized state:
    - The TX %Pattern Sequencer is programmed to @ref HomeKeepAlive "Home Keep Alive"
    - The instrument is considered "Disconnected"; however, the HSI1<sub>x</sub> does not have an
      isolation mechanism between the instrument and the DUT. Physically, the instrument is always DC coupled to the DUT.

    @par HSI2<sub>x</sub> Initialization

    Upon test program load the HSI2<sub>x</sub> automatically goes into the following initialized state:
    - The TX %Pattern Sequencer is programmed to @ref HomeKeepAlive "Home Keep Alive"

    @anchor HomeKeepAlive @par Home Keep Alive

    Once the instrument clocking starts, it will source a bit stream of all zeros, called 
    a Home Keep Alive pattern. The Home Keep Alive pattern is also asserted upon the end of a burst unless
    the burst terminates in a user defined infinite loop, called a @ref UserKeepAlive "User Keep Alive" pattern.
    The Home Keep Alive state is required when changing the instrument data rate. Upon such
    change the user must perform resynchronization and learn operations in order to get the 
    I/O functional.

    @anchor UserKeepAlive @par User Keep Alive

    If a sequence terminates with a repeat infinite element, it is referred to as
    User Keep Alive, and the sequence element repeats until the sequence is
    stopped or another sequence started. If the sequence concludes without a
    repeat infinite element, the instrument will terminate to the @ref HomeKeepAlive "Home Keep Alive"
    state.  For HSIO, a KA element instruction can be used in DefineDataset() to put an
    element into User Keep Alive state. An element must be less than 4096 symbols.

    @anchor Protocol @par Protocol Operation

    The SerDes instrumentation must synchronize with the DUT for proper operation.

    @par HSIO

    -# First is bit lock - this must be the first element within a sequence - it
    allows the HSIO RX to find the transitions of the DUT data to establish where
    it should place its clock to give the best set up and hold time for the
    incoming data. Often a toggle pattern is used because it has the most
    transitions per unit time. The minimum number of transitions required to
    achieve bit lock is in the specifications. The user attains this lock when
    capturing from the DUT by using track in the sequence, with a waveform that has
    at least as many transition edges as is required for the HSIO to achieve
    clock recovery lock with the DUT.
    -# Next is the Sync Word. It is used to find the word (symbol) boundary. Data
    in HSIO is processed internally in 4 word chunks. The 10 bit words can only
    be interpreted if the word boundaries are known. That is the function of the
    sync word. The user attains this lock when capturing from the DUT by using sync
    in the sequence.
    -# Next is Match Word. The function of the match word is to mark the beginning
    of the payload. When the length of an acquire sequence pattern is specified, it
    is generally measured in reference to the location of the match word. The user
    attains this lock when capturing from the DUT by using the MatchWord StringS in the
    sequence.
    -# Next is payload; this is the data the user typically wants to capture. This
    is stored in the deep DRAM or the shallow SRAM where it can subsequently read back by the CPU.
    -# After data is captured one can end the sequence in @ref UserKeepAlive "User Keep Alive" or
    @ref HomeKeepAlive "Home Keep Alive".

    @par HSI1<sub>x</sub>/HSI2<sub>x</sub>
    -# The HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments establishe RX synchronization using 2000 to 5000 bits.
    The value is set automatically based on the product of the symbol size and the pattern length.
    In case the resultant value is less than 2000 the value will be multiplied until a value
    greater than 2000 is reached.
    -# BERT synchronization is achieved when the number of RX synchronization bits match without error. 

    */
    public:
    /** @defgroup SERDES_Init Initialization
        @{
        @ingroup SERDESAPIs
    */
    /** @} */
    /** @defgroup SERDES_Connect Connection
        @{
        @ingroup SERDESAPIs
    */
    /** @} */
    /** @defgroup SERDES_Level Levels
        @{
        @ingroup SERDESAPIs
    */
    /** @} */

        //////
        // Connect
        //////
    /** @addtogroup SERDES_Connect
        @{
        @ingroup SERDESAPIs

    @par HSIO

    The HSIO instrument has a solid state relay to connect the instrument to
    the DUT when using DC coupling. When disconnected the instrument is still
    AC coupled to the DUT and thus putting an inductive load on the terminal.
    Connect is used to establish the DC coupling for the pins set to a PinType
    coupling of DC. Then the transmit ASIC is taken out of electrical idle
    (OOB). The disconnect puts the transmit ASIC in idle at zero volts (to
    ensure the pin is quiescent), and then sets the pin to AC coupling to
    minimize the current load on the junction.

    @par HSI1<sub>x</sub>

    The HSI1<sub>x</sub> instrument contains 112 DUT connections; 32 differential drivers and 24 differential receivers. The instrument
    does not contain a physical disconnect; the RX and TX channels are always DC coupled to the DUT interface. Even though the instrument
    does not contain a physical disconnect mechanism, the system software still expects the user to "connected" (or "disconnected") the instrument.
    This information is used by certain driver calls in order to understand the user's intent (such as a lane is active or inactive).

    @par HSI2<sub>x</sub>

    The HSI2<sub>x</sub> instrument contains 112 DUT connections; 32 differential drivers and 24 differential receivers. The instrument
    contains DUT isolation relays as well as independent AC and DC connect relays. 

    */
        /**
        @par Synopsis

           - SERDES.Connect(Pins, Path);
        
       @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesConnectPathS Path }
             @cell{ I }
             @stackcell3{ #SERDES_DCL_TO_DUT, #SERDES_DCL_AC_TO_DUT, #SERDES_DCL_DC_TO_DUT }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X, X, X}
             @stackcell3{ X, X, X}
          @endrow
       @endtable
        
        @par Description

        Connects the SerDes instrument to the DUT. 

        For HSIO the Connect() API is used to establish a DC coupled connection for pins utilizing a PinType coupling setting of DC. By
        default the instrument is AC coupled.

        The HSI1<sub>x</sub> pins are always DC coupled (from a hardware perspective). The software utilizes the user's connect state as a statement of intent. 

        For HSI2<sub>x</sub> the pins are either disconnected (HiZ), connected using AC coupling, or connected using DC coupling.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Path }
             @cell{ #SERDES_CONNECT_PATH }
             @cell{ The connect path:
                    - #SERDES_DCL_TO_DUT - Instrument to DUT connection
                    - #SERDES_DCL_AC_TO_DUT - Instrument to AC coupled DUT connection
                    - #SERDES_DCL_DC_TO_DUT - Instrument to DC coupled DUT connection}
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
            SERDES.Connect(serdesTxPins, SERDES_DCL_TO_DUT);
        @endcode

        @par See Also

        - Disconnect() - disconnects the SerDes instrument from the DUT.
        - GetConnectState() - get connection state
        */

        static void Connect(const PinML& Pins, const SerdesConnectPathS& Path);


        /**
        @par Synopsis

           - SERDES.Disconnect(Pins, Path);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesConnectPathS Path }
             @cell{ I }
             @stackcell3{ #SERDES_DCL_TO_DUT, #SERDES_DCL_AC_TO_DUT, #SERDES_DCL_DC_TO_DUT }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X, X, X}
             @stackcell3{ X, X, X}
          @endrow
        @endtable
        
        @par Description

        Disconnects the SerDes instrument from the DUT. For TX pins the transmit circuit is put into HomeKeepAlive (idle at logic 0)

        For HSIO the disconnect method sets the pins to AC coupling to minimize the current load on the junction.

        For HSI1<sub>x</sub> the pins remain DC coupled as the instrument does not support a physical disconnect mechanism.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Path }
             @cell{ #SERDES_CONNECT_PATH }
             @cell{ The connect path:
                    - #SERDES_DCL_TO_DUT - Instrument to DUT connection
                    - #SERDES_DCL_AC_TO_DUT - Instrument to AC coupled DUT connection
                    - #SERDES_DCL_DC_TO_DUT - Instrument to DC coupled DUT connection}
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
            SERDES.Disconnect(serdesTxPins, SERDES_DCL_TO_DUT);
        @endcode

        @par See Also

        - Connect() - connect SerDes to DUT.
        - GetConnectState() - get connection state
        */
        static void Disconnect(const PinML& Pins, const SerdesConnectPathS& Path);


        /**
        @par Synopsis

           - SERDES.GetConnectState(Pins, Path);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesConnectPathS Path }
             @cell{ I }
             @stackcell3{ #SERDES_DCL_TO_DUT, #SERDES_DCL_AC_TO_DUT, #SERDES_DCL_DC_TO_DUT }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X,  ,  }
             @stackcell3{ X, X, X}
             @stackcell3{ X, X, X}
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
          @endrow
          @startrow
             @cell{ #ConnectStateM1D }
             @cell{ O }
             @cell{ One of #CONNECT_STATE }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Returns the connect state of the SerDes pin.

        The HSI1<sub>x</sub> instrument does not support a physical isolation mechanism; the pins are always DC coupled. However, this method will return the 
        connect / disconnect state from the user's intent as defined by the connection statements of the test program.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Path }
             @cell{ The connect path:
                    - #SERDES_DCL_TO_DUT - Instrument to DUT connection
                    - #SERDES_DCL_AC_TO_DUT - Instrument to AC coupled DUT connection
                    - #SERDES_DCL_DC_TO_DUT - Instrument to DC coupled DUT connection}
          @endrow
        @endtable
          @startrow
            @cell{ Return }
            @cell{ #CONNECT_ON or #CONNECT_OFF }
          @endrow

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            ConnectStateM1D connectM1D = SERDES.GetConnectState(serdesTxPins, SERDES_DCL_TO_DUT);
        @endcode

        @par See Also

        - Connect() - connect SerDes to DUT
        - Disconnect() - disconnects the SerDes instrument from the DUT
        */
        static ConnectStateM1D GetConnectState(const PinML& Pins, const SerdesConnectPathS& Path);

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Pin Mode
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_PinMode Pin Mode
            @{
            @ingroup SERDESAPIs
        */


        /**
        @par Synopsis

           - SERDES.SetDriveMode(TXPins, Mode);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ #SerdesDrvModeM Mode }
             @cell{ I }
             @stackcell4{ #SERDES_DRV_MODE_PAT, #SERDES_DRV_MODE_LOW, #SERDES_DRV_MODE_HIGH, #SERDES_DRV_MODE_LOOPBACK }
             @stackcell4{ X, X, X,  }
             @stackcell4{  ,  ,  ,  }
             @stackcell4{ X, X, X, X}
             @stackcell4{  ,  ,  ,  }
             @stackcell4{ X, X, X, X}
             @stackcell4{  ,  ,  ,  }
          @endrow
        @endtable
        
        @par Description

        Sets the Drive mode of the SerDes pin.

        A drive pin mode setting of either #SERDES_DRV_MODE_HIGH or
        #SERDES_DRV_MODE_LOW affects both the P and N channel pair as a
        set. Whether only the P channel or only the N channel or both P
        and N channels are given, it drives the user specified
        state on the P channel and the opposite state is driven on
        the N channel.

        When the user selects #SERDES_DRV_MODE_PAT, data is sourced from the
        memory as set up by the sequence statements. When the user selects
        #SERDES_DRV_MODE_LOOPBACK, the data is sourced from the RX pins of the
        same lane.

	For HSI1<sub>x</sub>/HSI2<sub>x</sub> instruments the #SERDES_DRV_MODE_HIGH and
        the #SERDES_DRV_MODE_LOW pin mode states are implemented using an
        all-high and an all-low sequence execution respectively.

	For HSI1<sub>x</sub>/HSI2<sub>x</sub> the drive pin mode for #SERDES_DRV_MODE_HIGH,
        #SERDES_DRV_MODE_LOW, or #SERDES_DRV_MODE_LOOPBACK will occur
        immediately upon execution of the statement. The drive mode from
        #SERDES_DRV_MODE_HIGH, #SERDES_DRV_MODE_LOW, or #SERDES_DRV_MODE_LOOPBACK
        to #SERDES_DRV_MODE_PAT will take effect upon the next sequence start.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ #SERDES_DRV_MODE }
             @cell{ The drive modes are:
                    - #SERDES_DRV_MODE_PAT - Driver under pattern control
                    - #SERDES_DRV_MODE_LOW - P driver always low\, N driver always high
                    - #SERDES_DRV_MODE_HIGH - P driver always high\, N driver always low
                    - #SERDES_DRV_MODE_LOOPBACK - Incoming RX data transmitted onto TX }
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
            SERDES.SetDriveMode(serdesTxPins,SERDES_DRV_MODE_PAT);
        @endcode

        @par See Also

        - GetDriveMode() - get the programmed drive mode
        */

        static void SetDriveMode(const PinML& Pins, const SerdesDrvModeM& Mode);
        /** See @ref SetDriveMode() */
        static void SetDriveMode(const PinML& Pins, const SerdesDrvModeM1D& Modes);


        /**
        @par Synopsis

           - Mode = SERDES.GetDriveMode(TXPins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesDrvModeM1D }
             @cell{ O }
             @stackcell4{ #SERDES_DRV_MODE_PAT, #SERDES_DRV_MODE_LOW, #SERDES_DRV_MODE_HIGH, #SERDES_DRV_MODE_LOOPBACK }
             @stackcell4{ X, X, X,  }
             @stackcell4{  ,  ,  ,  }
             @stackcell4{ X, X, X, X}
             @stackcell4{  ,  ,  ,  }
             @stackcell4{ X, X, X, X}
             @stackcell4{  ,  ,  ,  }
          @endrow
        @endtable
        
        @par Description

        Return the Drive mode of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ One of #SERDES_DRV_MODE }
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
            SerdesDrvModeM driveModeM = SERDES.GetDriveMode(singlePin);
            SerdesDrvModeM1D driveModeM1D = SERDES.GetDriveMode(serdesTxPins);
        @endcode

        @par See Also

        - SetDriveMode() - set the drive mode
        */
        static SerdesDrvModeM GetDriveMode(const PinM& Pin);
        /** See @ref GetDriveMode() */
        static SerdesDrvModeM1D GetDriveMode(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetCompareMode(RXPins, Mode);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesCmpModeM Mode }
             @cell{ I }
             @stackcell2{ #SERDES_CMP_MODE_PATTERN, #SERDES_CMP_MODE_OFF}
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
          @endrow
        @endtable
        
        @par Description

        Sets the Compare mode of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ #SERDES_CMP_MODE }
             @cell{ The compare modes are:
                    - #SERDES_CMP_MODE_PATTERN - Enable all fails
                    - #SERDES_CMP_MODE_OFF - Disable all fails }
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
            SERDES.SetCompareMode(serdesRxPins, SERDES_CMP_MODE_PATTERN);
        @endcode

        @par See Also

        - GetCompareMode() - get programmed compare mode
        */
        static void SetCompareMode(const PinML& Pins, const SerdesCmpModeM& Mode);
        /** See @ref SetCompareMode() */
        static void SetCompareMode(const PinML& Pins, const SerdesCmpModeM1D& Modes);


        /**
        @par Synopsis

           - Modes = SERDES.GetCompareMode(RXPins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesCmpModeM1D }
             @cell{ O }
             @stackcell2{ #SERDES_CMP_MODE_PATTERN, #SERDES_CMP_MODE_OFF}
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
          @endrow
        @endtable
        
        @par Description

        Return the Compare mode of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ One of #SERDES_CMP_MODE }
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
            SerdesCmpModeM  cmpModeM = SERDES.GetCompareMode(serdesRxPin);
            SerdesCmpModeM1D cmpModeM1D = SERDES.GetCompareMode(serdesRxPins);
        @endcode

        @par See Also

        - SetCompareMode() - set compare mode
        */
        static SerdesCmpModeM GetCompareMode(const PinM& Pin);
        /** See @ref GetCompareMode() */
        static SerdesCmpModeM1D GetCompareMode(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetLoadMode(RXPins, Mode);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesLoadModeM Mode }
             @cell{ I }
             @stackcell2{ #SERDES_LD_MODE_OFF, #SERDES_LD_MODE_VTT }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{  ,   }
             @stackcell2{ X,   }
             @stackcell2{  ,   }
             @stackcell2{ X,   }
          @endrow
        @endtable
        
        @par Description

        Sets the Load mode of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ #SERDES_LOAD_MODE }
             @cell{ The load modes are:
                    - #SERDES_LD_MODE_OFF - Disable termination
                    - #SERDES_LD_MODE_VTT - Provides a 50 Ohm termination to Vref. Vref is the common mode termination 
                      voltage for the RX port. There is a 50 ohm resistor between Vref and RXP, and another between
                      Vref and RXN. }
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
            SERDES.SetLoadMode(serdesRxPins, SERDES_LD_MODE_OFF);
        @endcode

        @par See Also

        - GetLoadMode() - get programmed load mode
        */
        static void SetLoadMode(const PinML& Pins, const SerdesLoadModeM& Mode);
        /** See @ref SetLoadMode() */
        static void SetLoadMode(const PinML& Pins, const SerdesLoadModeM1D& Modes);


        /**
        @par Synopsis

           - Modes = SERDES.GetLoadMode(RXPins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesLoadModeM1D }
             @cell{ O }
             @stackcell2{ #SERDES_LD_MODE_OFF, #SERDES_LD_MODE_VTT }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{  ,   }
             @stackcell2{ X,   }
             @stackcell2{  ,   }
             @stackcell2{ X,   }
          @endrow
        @endtable
        
        @par Description

            Return the Load mode of the SerDes pin.
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Return }
             @cell{ One of #SERDES_LOAD_MODE }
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
            SerdesLoadModeM1D loadMode = SERDES.GetLoadMode(serdesRxPins);
        @endcode

        @par See Also

        - SetLoadMode() - set load mode
        */
        static SerdesLoadModeM GetLoadMode(const PinM& Pin);
        /** See @ref GetLoadMode() */
        static SerdesLoadModeM1D GetLoadMode(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetCommonMode(TXPins, Mode);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesCommonModeM Mode }
             @cell{ I }
             @stackcell2{ #SERDES_COM_MODE_OFF, #SERDES_COM_MODE_ON }
             @stackcell2{ X, X }
             @stackcell2{ X, X }
             @stackcell2{ X,   }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{ *, * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Common mode of the SerDes pin.

        The HSI1<sub>x</sub> instrument does not support a programmable Vcom value; therefore, the common mode is considered to be OFF.

        The HSI2<sub>x</sub> instrument utilizes a voltage bias source (as the Vcom driver) and a resistive power splitter connection to the serdes driver.  
        With common mode enabled, the serdes driver voltage range will be limited by factor of two.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ #SERDES_COMMON_MODE }
             @cell{ The mode choices for common mode are:
                    - #SERDES_COM_MODE_OFF - Disable common mode voltage
                    - #SERDES_COM_MODE_ON - Enable common mode voltage Vcom }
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
            SERDES.SetCommonMode(serdesRxPins, SERDES_COM_MODE_OFF);
        @endcode

        @par See Also

        - GetCommonMode() - get common mode setting
        */
        static void SetCommonMode(const PinML& Pins, const SerdesCommonModeM& Mode);
        /** See @ref SetCommonMode() */
        static void SetCommonMode(const PinML& Pins, const SerdesCommonModeM1D& Modes);


        /**
        @par Synopsis

           - Modes = SERDES.GetCommonMode(TXPins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesCommonModeM1D }
             @cell{ O }
             @stackcell2{ #SERDES_COM_MODE_OFF, #SERDES_COM_MODE_ON }
             @stackcell2{ X, X }
             @stackcell2{ X, X }
             @stackcell2{ X,   }
             @stackcell2{  ,   }
             @stackcell2{ X, X }
             @stackcell2{ X,   }
          @endrow
        @endtable
        
        @par Description

           Return the Common mode of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ One of #SERDES_COMMON_MODE }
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
            SerdesCommonModeM1D comMode = SERDES.GetCommonMode(serdesRxPins);
        @endcode

        @par See Also

        - SetCommonMode() - set serdes common mode
        */
        static SerdesCommonModeM GetCommonMode(const PinM& Pin);
        /** See @ref GetCommonMode() */
        static SerdesCommonModeM1D GetCommonMode(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetJitterMode(TXPins, Mode);
           - SERDES.SetJitterMode(TXPins, Mode, Control);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ #SerdesJitterModeM Mode }
             @cell{ I }
             @stackcell3{ #SERDES_JT_MODE_OFF, #SERDES_JT_MODE_PATTERN, #SERDES_JT_MODE_ON }
             @stackcell3{ X, X,   }
             @stackcell3{  ,  ,   }
             @stackcell3{ X,  , X }
             @stackcell3{  ,  ,   }
             @stackcell3{ X,  , X }
             @stackcell3{  ,  ,   }
          @endrow
          @startrow
             @cell{ #StringM Control }
             @cell{ I }
             @cell{ "DJ", "RJ", "DJ, RJ" }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

           Sets the Jitter mode and the Jitter control of the SerDes pin.
        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ #SERDES_JITTER_MODE }
             @cell{ The jitter mode choices are:
                    - #SERDES_JT_MODE_OFF - Jitter inducement disabled
                    - #SERDES_JT_MODE_PATTERN - Jitter inducement enabled by pattern
                    - #SERDES_JT_MODE_ON - Jitter inducement enabled  }
          @endrow
          @startrow
             @cell{ Control }
             @cell{ #StringM }
             @cell{ The jitter control choices are:
                    - "DJ" - Deterministic Jitter inducement enabled
                    - "RJ" - Random Jitter inducement enabled
                    - "DJ, RJ" - Deterministic and Random Jitter inducement enabled 
                    - If Control is UTL_VOID or an empty string "DJ, RJ" will be used.
                    - This field has an effect when used with #SERDES_JT_MODE_ON; it has no effect when used with other jitter mode selections. }
          @endrow
        @endtable

        #SERDES_JT_MODE_PATTERN enables jitter injection via sequence control for
        the pin driver.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_PATTERN);
            SERDES.SetJitterMode(serdesTxPins, SERDES_JT_MODE_ON, "DJ");
        @endcode

        @par See Also

        - GetJitterMode() - get programmed jitter mode
        */
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM& Mode);
        /** See @ref SetJitterMode() */
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM1D& Modes);
        /** See @ref SetJitterMode() */
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM& Mode, const StringM& Control);
        /** See @ref SetJitterMode() */
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM1D& Modes, const StringM1D& Controls);


        /**
        @par Synopsis

           - Modes = SERDES.GetJitterMode(TXPins);
           - Modes = SERDES.GetJitterMode(TXPins, Control);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
           @startrow
             @cell{ StringM Control }
             @cell{ O }
             @cell{ Control value }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesJitterModeM1D }
             @cell{ O }
             @stackcell3{ #SERDES_JT_MODE_OFF, #SERDES_JT_MODE_PATTERN, #SERDES_JT_MODE_ON }
             @stackcell3{ X, X,   }
             @stackcell3{  ,  ,   }
             @stackcell3{ X,  , X }
             @stackcell3{  ,  ,   }
             @stackcell3{ X,  , X }
             @stackcell3{  ,  ,   }
          @endrow
        @endtable
        
        @par Description

           Returns the Jitter mode and the Jitter control of the SerDes pin.
    
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Control }
            @cell{ Control value. Possible return values are "DJ", "RJ", "DJ, RJ" }
          @endrow
          @startrow
            @cell{ Return }
            @cell{ One of #SERDES_JITTER_MODE }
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
            SerdesJitterModeM jitterModeM = SERDES.GetJitterMode(serdesTxPin);
            SerdesJitterModeM1D jitterModeM1D = SERDES.GetJitterMode(serdesTxPins);
        @endcode

        @par See Also

        - SetJitterMode() - set jitter mode
        */
        static SerdesJitterModeM GetJitterMode(const PinM& Pin);
        /** See @ref GetJitterMode() */
        static SerdesJitterModeM1D GetJitterMode(const PinML& Pins);
        /** See @ref GetJitterMode() */
        static SerdesJitterModeM GetJitterMode(const PinM& Pin, StringM& Control);
        /** See @ref GetJitterMode() */
        static SerdesJitterModeM1D GetJitterMode(const PinML& Pins, StringM1D& Controls);

        /**
        @par Synopsis
        
        - SERDES.SetInstrumentMode(Pins, Modes);
    
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ Serdes pins }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @cell{ * }
          @endrow
          @startrow
             @cell{ StringM\, StringM1D Modes }
             @cell{ I }
             @stackcell2{ "HSI2:EXT_PIN:DIFF", "HSI2:EXT_PIN:C_PHY"}
             @stackcell2{ *, * }
             @stackcell2{ *, * }
             @stackcell2{ *, * }
             @stackcell2{ *, * }
             @stackcell2{ X, X }
             @stackcell2{ *, * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
    
        @par Description
    
        This statement sets the instrument mode for the
        specified serdes pins.@newline
        The Modes argument has syntax HSI2:EXT_PIN:mode.@newline
        @par For the HSI2<sub>x</sub> instrument
                  
        The statement controls these settings for the HSI2<sub>x</sub>:
        - set pins to Differential Mode (this is the default)
        - set pins to C_PHY Mode

        The SetInstrumentMode API should be called at program load for configuration purposes only. SetInstrumentMode is not optimized for run time calls. 
    
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins or pin groups of the applicable tester resources. }
          @endrow
          @startrow
             @cell{ Modes }
             @cell{ Instrument mode. 
                    - "HSI2:EXT_PIN:DIFF"  - set pins to Differential Mode (this is the default)
                    - "HSI2:EXT_PIN:C_PHY" - set pins to C_PHY Mode
                  }
          @endrow
        @endtable
         
       
    
        @par Context
        Not context dependent.
        
        @par Restrictions
        No restrictions apply.
        
        @par Errors
        - #ERR_INVALID_PARAMETER - Unsupported mode. An attempt is made to pass a mode parameter that is not supported for the specified pin.
        - #ERR_GENERIC_WARNING  - Illegal instrument  parameter for HSI2<sub>x</sub> pin
        
        @par Examples
        @code
            SERDES.SetInstrumentMode (MyPins, "HSI2:EXT_PIN:DIFF");
            StringM1D instrMode(MyPins.GetNumPins(),"HSI2:EXT_PIN:DIFF");
            SERDES.SetInstrumentMode(MyPins,instrMode);
        @endcode
        
        @par See Also
        - GetInstrumentMode() - Retrieves the instrument mode.
        
        */
    
        static void SetInstrumentMode (const PinML& Pins, const StringM& Mode);
        static void SetInstrumentMode (const PinML& Pins, const StringM1D& Modes);
    
        /**
        @par Synopsis
        
        - RetModes = DIGITAL.GetInstrumentMode(Pins, Mode);
    
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ Serdes pins }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @cell{ * }
          @endrow
          @startrow
             @cell{ StringS Mode }
             @cell{ I }
             @cell{ "HSI2:EXT_PIN"}
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ StringM1D RetModes }
             @cell{ O }
             @stackcell2{ "HSI2:EXT_PIN:DIFF", "HSI2:EXT_PIN:C_PHY"}
             @stackcell2{ *,* }
             @stackcell2{ *,* }
             @stackcell2{ *,* }
             @stackcell2{ *,* }
             @stackcell2{ X,X }
             @stackcell2{ *,* }
          @endrow
        @endtable * - Not supported, but no fault will be set.
    
        @par Description
    
        This statement returns the instrument mode for the specified serdes pins.@newline
        The Modes argument has syntax: instrument:field.@newline
        All pins which match the instrument type and pin type are returned
        as a full string (instrument:field:value) 
        -e.g. instrument is HSI2<sub>x</sub> and pins also have the type HSI2x.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins or pin groups of the applicable tester resources. }
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ Specifies the instrument and mode type request in 
                    the format instrument:field.
                  }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Instrument mode. 
                    - "HSI2:EXT_PIN:DIFF"  - shows that pins are set to Differential mode
                    - "HSI2:EXT_PIN:C_PHY" - shows that pins are set to C_PHY mode
                  }
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        
        @par Restrictions
        No restrictions apply.
        
        @par Errors
        - #ERR_INVALID_PARAMETER - Must be one of the acceptable Mode values.
        
        @par Examples
        @code
            SERDES.SetInstrumentMode (MyPins, "HSI2:EXT_PIN:C_PHY");
            StringM1D instrMode = SERDES.GetInstrumentMode(MyPins,"HSI2:EXT_PIN");
        @endcode
        
        @par See Also
        - SetInstrumentMode() - Sets the instrument mode.
        
        */
    
        static StringM GetInstrumentMode (const PinM& Pin, const StringS& Mode);
        static StringM1D GetInstrumentMode (const PinML& Pins, const StringS& Mode);
        
        /** @} */
        
        //-------------------------------------------------------------------------------------------------
        //  Trigger
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_Trigger Trigger
            @{
            @ingroup SERDESAPIs
        @par SerDes Triggers

        The SerDes instruments receive and react to triggers for sequence start and sequence resume operations. The use model
        supports three different sequence triggering mechanisms:
            - via CPU
            - via SyncReferences
            - via DUT Trigger
        .
        The CPU trigger is accomplished by passing "false" to the "Triggered" field of the SERDES.Start() API. The SyncRef and
        DUT Trigger can be accomplished by passing "true" to the "Triggered" field of the SERDES.Start() API and by establishing
        the appropriate trigger source. The SERDES.ConnectTrigger() API can be used to connect the SynRef as the source of the
        trigger and the SERDES.ConnectDUTTrigger API can be used to connect the DUT Trigger as the source.

        */


        /**
        @par Synopsis
    
           - SERDES.ConnectDUTTrigger (Pins, Event);
    
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ Pins }
             @emptycell
             @emptycell
             @cell{ X }
             @cell{ * }
             @cell{ X }
             @cell{ * }
          @endrow
          @startrow
             @cell{ SerdesTriggerEventS Event }
             @cell{ I }
             @stackcell5{ #SERDES_TRIGGER_HIGH, #SERDES_TRIGGER_LOW, #SERDES_TRIGGER_RISING, #SERDES_TRIGGER_FALLING, #SERDES_TRIGGER_ANY_EDGE }
             @emptycell
             @emptycell
             @stackcell5{  ,  ,  , X,   }
             @stackcell5{  ,  ,  ,  ,   }
             @stackcell5{  ,  ,  , X,   }
             @stackcell5{  ,  ,  ,  ,   }
          @endrow
        @endtable * - Not supported, but no fault will be set

        @par Description

        Connects a trigger using the DUT as the trigger source, for all pins specified.

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> this API configures the instrument to receive a trigger signal on the "PTRIG1" DUT board pin. The "PTRIG1" pin can be used
        to trigger a sequencer start on the TX pins. There is one "PTRIG1" trigger input pin per instrument. The "PTRIG2" DUT board pin is reserved
        for future use. The HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments do not support triggering the RX pins via this API.

        @starttable
          @startrow
            @header{ Argument }
            @header{ Description }
          @endrow
          @startrow
            @cell{ Pins }
            @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources. }
          @endrow
          @startrow
            @cell{ Event }
            @startcell
              Triggering event
              - #SERDES_TRIGGER_HIGH Indicates that when a high of the trigger signal is detected, that triggering will occur on the instrument
              - #SERDES_TRIGGER_LOW  Indicates that when a low of the trigger signal is detected, that triggering will occur on the instrument
              - #SERDES_TRIGGER_RISING Indicates that when a rising edge of the trigger signal is detected, that triggering will occur on the instrument
              - #SERDES_TRIGGER_FALLING Indicates that when a falling edge of the trigger signal is detected, that triggering will occur on the instrument
              - #SERDES_TRIGGER_ANY_EDGE Indicates that when either a rising or falling edge of the trigger signal is detected, that triggering will occur on the instrument
            @endcell
          @endrow
        @endtable

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
        - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

        @par Examples

        @code
            SERDES.ConnectDUTTrigger (MyPins, SERDES_TRIGGER_FALLING);
        @endcode

        @par See Also

        - ConnectTrigger(const PinML& Pins, const StringS& SyncRef); - Connects a trigger
        - DisconnectTrigger() - Disconnects a trigger.
        */
	static void ConnectDUTTrigger(const PinML& Pins, const SerdesTriggerEventS& Event);


        /**
        @par Synopsis

           - SERDES.ConnectTrigger(Pins, SyncRef);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ StringS SyncRef }
             @cell{ I }
             @cell{ Sync Reference name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{   }
             @cell{ X }
             @cell{   }
          @endrow
        @endtable
        
        @par Description

        This statement connects the specified SerDes pins to listen to the named SyncRef for SyncBus triggers.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources. }
          @endrow
          @startrow
             @cell{ SyncRef }
             @cell{ SyncRef name }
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
            SERDES.ConnectTrigger (serdesTxPins, "SysTrig2");
        @endcode

        @par See Also

        - DisconnectTrigger() - disconnects a trigger
        - GetTriggerConnectState() - returns the state of a trigger
        - GetTriggerSyncRef() - returns the name of a SyncRef used during trigger connection
        */

        static void ConnectTrigger(const PinML& Pins, const StringS& SyncRef);


        /**
        @par Synopsis

           - SERDES.DisconnectTrigger(Pins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Disconnect the pin from listening to the SyncRef triggers.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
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
            SERDES.DisconnectTrigger (serdesAllPins);
        @endcode

        @par See Also

        - ConnectTrigger() - connects a trigger utilizing a SyncRef
        - ConnectDUTTrigger() - connects a trigger utilizing a DUT signal
        - GetTriggerConnectState() - returns the state of a trigger connection
        */
        static void DisconnectTrigger(const PinML& Pins);


        /**
        @par Synopsis

           - Trigs = SERDES.GetTriggerConnectState(Pins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #ConnectStateM1D }
             @cell{ O }
             @cell{ One of #CONNECT_STATE }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Returns the current trigger connections status, established via the ConnectTrigger() or ConnectDUTTrigger() API

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ One of #CONNECT_STATE }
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
            ConnectStateM stateM = SERDES.GetTriggerConnectState(serdesTxPin);
            ConnectStateM1D stateM1D = SERDES.GetTriggerConnectState(serdesTxPins);
        @endcode

        @par See Also

        - DisconnectTrigger() - disconnects a trigger
        - ConnectTrigger() - connects a trigger utilizing a SyncRef
        - ConnectDUTTrigger() - connects a trigger utilizing a DUT signal
        - GetTriggerSyncRef() - returns the name of a SyncRef used during trigger connection
        */
        static ConnectStateM GetTriggerConnectState(const PinM& Pin);
        /** See @ref GetTriggerConnectState() */
        static ConnectStateM1D GetTriggerConnectState(const PinML& Pins);


        /**
        @par Synopsis

           - SyncRefs = SERDES.GetTriggerSyncRef(Pins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ StringS1D }
             @cell{ O }
             @cell{ Sync Reference name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Returns the name of the SyncRef for pins that are connected via the ConnectTrigger() API.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Name of SyncRef driving the SerDes pins }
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
            StringS triggerSynRefS = SERDES.GetTriggerSyncRef (serdesTxPin);
            StringS1D triggerSynRefS1D = SERDES.GetTriggerSyncRef (serdesTxPins);
        @endcode

        @par See Also

        - DisconnectTrigger() - disconnects a trigger
        - ConnectTrigger() - connects a trigger utilizing a SyncRef
        */
        static StringS GetTriggerSyncRef(const PinM& Pin);
        /** See @ref GetTriggerSyncRef() */
        static StringS1D GetTriggerSyncRef(const PinML& Pins);
        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Sequence Definition
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_SeqDef Sequence Definition
            @{
            @ingroup SERDESAPIs
        @par Sequencer

        The HSIO and the HSI1<sub>x</sub>/HSI2<sub>x</sub> data executions are controlled by two sequencers, which provide
        the ability to control (sequence) multiple waveforms. One sequencer
        controls the transmitted data, and the other controls the received data.
        The pin assignments for use in sequences must abide by the Mode Selection
        rules - don't mix transmit and receive pin usage within a 4-channel group
        on the HSIO card, unless you are using the smaller SRAM or builtin 
        patterns for the data source.

        A sequence is defined as a code block consisting of a DefineSequence()
        statement, one or more AddWavelet() and AddDataset() statement
        elements, and closed by an EndSequence() statement. The sequence sets all of the
        hardware controls for the interaction between the instrument and the DUT. Each sequence
        element is a step or command in the sequence, and each issues setups that endure
        for the length of that element.

        @par User Keep Alive

        If a sequence concludes with a repeat infinite element, it is referred to
        as "User Keep Alive", and the sequence element repeats until the sequence is
        stopped or another sequence started. For HSIO if the TX sequence concludes without a
        repeat infinite element, the instrument goes to the @ref HomeKeepAlive "Home
        Keep Alive" state. For HSI1<sub>x</sub>/HSI2<sub>x</sub> the last element of a TX sequence will always
        repeat indefinitely regardless of the repeat infinite instruction. The
        HSI1<sub>x</sub>/HSI2<sub>x</sub> instruments enter "Home Keep Alive" upon a stop TX sequence
        command.

        */


        /**
        @par Synopsis

           - SERDES.DefineSequence(Sequence, Pins, Disparity, SymbolLength);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ StringS Disparity }
             @cell{ I }
             @stackcell2{ #SERDES_DISPARITY_NONE, #SERDES_DISPARITY_8B10B }
             @stackcell2{ X, X }
             @stackcell2{ X, X }
             @stackcell2{ X,   }
             @stackcell2{ X,   }
             @stackcell2{ X,   }
             @stackcell2{ X,   }
          @endrow
          @startrow
             @cell{ UnsignedS SymbolLength }
             @cell{ I }
             @cell{ Number of bits per symbol }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        This statement begins a sequence in the sequencer memory, and assigns the
        starting address in the sequencer memory to the name defined by
        Sequence. This statement must precede any AddWavelet(), AddDataset(), or
        AddMatchWord() statements.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @emptycell
             @cell{ User identifier for the sequence to be created }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Disparity }
             @cell{ #SERDES_DISPARITY }
             @cell{ The Disparity control is applicable for both TX and RX sequences:
                    - #SERDES_DISPARITY_NONE - Disparity off
                    - #SERDES_DISPARITY_8B10B - 8b10b disparity correction }
          @endrow
          @startrow
             @cell{ SymbolLength }
             @emptycell
             @cell{ The symbol length defines the symbol size in bits for
                    the sequences. It must be set to 10 bits or the HSIO driver will error. }
          @endrow
        @endtable

        @par HSIO Disparity Selection

        The Disparity control is applicable for both TX and RX sequences.

        - TX SERDES_DISPARITY_8B10B The HSIO instrument expects the waveforms to be loaded with all positive
        disparity symbols. The HSIO instrument will convert this all positive disparity
        pattern to running disparity (starting at the very 1st symbol of the 1st sequence element).
        HSIO instruments will always starts with negative disparity as the starting
        disparity when running the sequence.@newline
        If the previous burst had ended in @ref UserKeepAlive "User Keep Alive" and that previous burst also
        had disparity_8b10b enabled, the running disparity continues to be computed as
        part of @ref UserKeepAlive "User Keep Alive"; when starting a new burst it continues from there (the
        first symbol of the first sequence element could be either positive or negative depending
        on where the previous @ref UserKeepAlive "User Keep Alive" ended).
        - TX SERDES_DISPARITY_NONE The HSIO instrument expects the waveforms to be loaded with the correct
        user desired disparity symbols. The HSIO instrument does no conversion of
        the running disparity.
        - RX SERDES_DISPARITY_8B10B When the HSIO instrument acquires the symbols in capture memory, it
        always acquires and saves them in native disparity. They are not converted,
        allowing the user to capture the actual data received.@newline
        RX Disparity affects both Sync Key detect and Match Key detect.@newline
        For the 40-bit Match Keys, the user is expected to give only the positive
        disparity version. The HSIO automatically converts each received 10-bit
        symbol to its positive disparity symbol before comparing with the Match Key.
        - RX SERDES_DISPARITY_NONE
        When the HSIO instrument acquires the symbols in capture memory, it
        always acquires and saves them in native disparity. They are not converted,
        allowing the user to capture the actual data received.@newline
        Match and Sync Key matching are to the literal symbol, of either positive or
        negative disparity, but does not match with both.@newline
        The user is expected to give the positive or negative disparity version to match
        to. With disparity_none , the HSIO performs no conversion to positive
        symbols before comparing.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
        - #ERR_INVALID_PARAMETER - Parameters are passed which are invalid for this syntax.

        @par Examples

        @code
            SERDES.DefineSequence ("TxSerdesSeq", TxSerdesPin, SERDES_DISPARITY_NONE, 10);
        @endcode

        @par See Also

        - AddDataset() - add dataset to the sequence
        - AddWavelet() - add sequence components
        - AddMatchWord() - add match words to the sequence
        - EndSequence() - end the sequence definition
        */

        static void DefineSequence(const StringS& Sequence, const PinML& Pins, const SERDES_DISPARITY& Disparity, const UnsignedS& SymbolLength);


        /**
        @par Synopsis

           - SERDES.EndSequence(Sequence);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Ends the definition of the named sequence. Any AddWavelet() or AddDataset() statements that
        occur between the DefineSequence() and EndSequence statements will be
        applied to the Sequence.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ User name to identify the sequence }
          @endrow
        @endtable

        @par Context

        Must be after DefineSequence()

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Sequence must have already been defined using DefineSequence()

        @par Examples

        @code
            SERDES.DefineSequence ("TxSerdesSeq", TxSerdesPin, SERDES_DISPARITY_NONE, 10);
            SERDES.AddWavelet ("TxSerdesSeq", "TxWaveform1k", "RPT 10");
            ...
            SERDES.EndSequence ("TxSerdesSeq");
        @endcode

        @par See Also

        - DefineSequence() - start the sequence definition
        - AddDataset() - add dataset to the sequence
        - AddWavelet() - add sequence components
        - AddMatchWord() - add match words to the sequence
        */
        static void EndSequence(const StringS& Sequence);


        /**
        @anchor AddWavelet
        @par Synopsis

           - SERDES.AddWavelet(Sequence, Waveform, Instructions);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ I }
             @cell{ Waveform name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ StringS Instructions }
             @cell{ I }
             @cell{ Sequence commands }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Add a wavelet towards building the sequence.

        This statement adds a wavelet to a sequence begun by the
        DefineSequence() statement. An element of a sequence contains
        either a capture waveform definition or a data array, plus
        optional loop and sequence control information, optional match
        words, waveform start and stop criteria, and SyncBus strobe
        control. The Dataset (see DefineDataset()) and/or the wavelet are
        the building blocks of a sequence. The Dataset is a superset of
        wavelet capability.

        For HSIO, the length of each wavelet must be modulo 40, with a
        minimum length of 160 UI. A maximum total of 1024 wavelets may
        be defined over all declared sequences.

        For HSI1<sub>x</sub>/HSI2<sub>x</sub> the pattern length (symbol) must be multiple for 512 bits to support the repeat nature of the HSI1<sub>x</sub>/HSI2<sub>x</sub> sequencer.
        For example, PRBS-15 has a symbol length of 32,767 bits ((2^15) - 1), which is not a multiple of 512. To create a compatible image of this 
        manually, a user would need to repeat this pattern 256 times (RPT 256) or 512 (RPT 512), etc. Note, the system automatically checks the symbol
        length to ensure it meets the 512 bit length hardware constraint. If a user does not specify a correct COUNT or RPT, this is flagged as an error 
        by the system. Example: A RPT 255 of a user pattern of PRBS-15 would generate an error.
        
        Note that some combinations of instructions are not supported and will produce an error message.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ User name to identify the sequence }
          @endrow
          @startrow
             @cell{ Waveform }
             @cell{ User name to identify the waveform }
          @endrow
          @startrow
             @cell{ Instructions }
             @cell{ Comma separated list of keyword based instructions with optional operands }
          @endrow
        @endtable

        @par Wavelet Instructions
          
        The following table shows the Wavelet instructions syntax. These instructions affect the 
        element that the wavelet is programming. The instructions are specified as a 
        comma-separated string containing the instruction followed by the operand.


        @starttable
          @startrow
             @header{ Wavelet<br>Instruction<br>Name }
             @header{ Wavelet<br>Instruction<br>Operand }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
      	  @startrow
      	     @cell{ RPT }
             @cell{ # or INF }
             @cell{ Capture or Send instruction specifying the waveform
                 repeat count\, or INF to repeat until the next trigger occurs.
                 When repeat is used with a capture waveform\, the total
                 acquired waveform length is the defined waveform length times
                 the repeat count. If used in conjunction with a matchword\, the
                 match occurs for each integral waveform. }
      	     @cell{ X }
      	     @cell{ X }
      	     @cell{ X }
      	     @cell{ X }
      	     @cell{ X }
      	     @cell{ X }
      	  @endrow
      	  @startrow
      	     @cell{ SUB }
             @cell{ # }
             @cell{ Capture or Send instruction to divide the frequency of this
                    waveform. It defaults to 1\, and may be set to even multiples
                    between 2 and 62. For HSIO\, a subrate change may only
                    occur once per sequence. There may only be one subrate
                    change in a sequence\, i.e.\, two subrates total. The subrate
                    setting can be on multiple elements within the sequence.
             }
      	     @cell{ X }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ OOB }
             @cell{ ON or OFF }
             @cell{ Send instruction to enable the out of band signal level for
                    this sequence. The TX differential signal levels collapse to
            	    the programmed Vob level. In out of band\, the TX
            	    differential channel outputs are identical - both the P and
            	    N lines transition to some level between Vih and Vih - 1.0
            	    volts. Out of band signaling does not take place at the
            	    same rate as differential signaling. The minimum time that
            	    can be spent in out of band state is specified 16 symbols.
            	    Out of band signaling is used to tell the DUT to go into
            	    sleep mode or some other low power state.
             }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ TRACK }
             @cell{ ON or OFF }
             @cell{ Capture instruction to enable Clock Data Recovery
                    (tracking) for this waveform. This instruction may not be
            	    changed more frequently than every 432 symbols.@newline
            	    Generally\, an RX channel is taken out of track and put into
            	    freeze mode ( track is omitted) when the DUT output
            	    transitions to OOB (Out Of Band). OOB modes sets the
            	    device outputs to equal voltage. The outputs will have
            	    noise and generate asynchronous transitions on the high
            	    gain receivers. If the channel is in track mode it will try to
            	    find a phase of clock that is synchronous to the noise.
            	    Since the noise is asynchronous\, the clock will no longer
            	    track data. The preferred method is to set the RX channel
            	    in the freeze mode when the DUT enters its OOB state and
            	    turn it back to track mode when the DUT reinitiates
            	    transmission of valid data.
             }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @cell{ * }
      	     @emptycell
      	     @cell{ * }
      	  @endrow
      	  @startrow
      	     @cell{ JITTER }
             @cell{ ON or OFF }
             @cell{ Send instruction to enable jitter for this sequence. }
      	     @cell{ X }
      	     @emptycell
      	     @cell{ * }
      	     @emptycell
      	     @cell{ * }
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ CMODE }
             @cell{ ACQ or MASK }
             @cell{ Capture instruction to select the acquisition\, or %Mask
                    compare for the waveform. If not specified\, it defaults to MASK mode.
             }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ SYNC }
             @cell{ ON or OFF }
             @cell{ Capture instruction to enable alignment to the sync word
                    for this waveform. May not be combined with matchword.
                    The HSIO finds the sync word (as defined in the PinType
                    Sync Word)\, then executes the waveform.
             }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ MATCH# }
             @cell{ ON or OFF }
             @cell{ Capture instruction to enable alignment to the match word
                    for this waveform. In HSIO\, there are four match words
                    available per pin; each match word is 40 bits in length.
                    More than four unique match words loaded into a
                    sequence will produce an error. Valid entries are "0"\, "1"\,
                    and "x". X is the mask symbol\, and matches both "0" and
                    "1". The latest acquired bit is on the Left\, and the earliest
                    is on the right.@newline
                    The HSIO finds the match word\, then executes the waveform.
             }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ EYEMASK }
             @cell{ ON or OFF }
             @cell{ Enable or disable @ref SERDES_EyeMask. If not specified\, the eyemask
                    will be default to OFF. For the HSIO there can be only one
                    element within a sequence with eye mask enabled.
             }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @cell{ * }
      	     @emptycell
      	     @cell{ * }
      	  @endrow
      	  @startrow
      	     @cell{ LOOP }
      	     @emptycell
      	     @cell{ The LOOP instruction is not supported by the AddWavelet API. This instruction is only supported via the DefineDataset API.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ ENDLOOP }
      	     @emptycell
      	     @cell{ The ENDLOOP instruction is not supported by the AddWavelet API. This instruction is only supported via the DefineDataset API.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ KA }
      	     @emptycell
      	     @cell{ The KA instruction is not supported by the AddWavelet API. This instruction is only supported via the DefineDataset API.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ COUNT }
      	     @emptycell
      	     @cell{ The COUNT instruction is not supported by the AddWavelet API. This instruction is only supported via the DefineDataset API.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ INIT }
      	     @emptycell
      	     @cell{ The INIT instruction is not supported by the AddWavelet API. This instruction is only supported via the DefineDataset API.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      @endtable * - The HSI1<sub>x</sub> and HSI2<sub>x</sub> do not support the ability to control "TRACK", "JITTER", and "EYEMASK" on a per element basis within
                    a sequence. Instead the instrument is always in "TRACK" mode unless an eye measurement setup is active. The jitter enable
                    and eye mask enable are controlled outside the scope of a sequence definition. While there are no hardware setup differences
                    for these instructions, the system does allow "TRACK ON", "JITTER ON", and "EYEMASK ON"; however, it faults when "TRACK OFF", 
                    "JITTER OFF", or "EYEMASK OFF" is encountered.

        @par Context

        Must be declared after a DefineSequence() and before an EndSequence() API call.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - A valid Sequence needs to be defined prior to this API call, see DefineSequence()

        @par Examples

        @code
            SERDES.DefineSequence ("SerdesTxSequence", SerdesTxPins, SERDES_DISPARITY_NONE, 10);
            SERDES.AddWavelet ("SerdesTxSequence", "TxWaveform1k", "RPT 10");
            SERDES.EndSequence ("SerdesTxSequence");
        @endcode

        @par See Also

        - DefineSequence() - start the sequence definition
        - AddDataset() - add dataset to the sequence
        - AddMatchWord() - add match words to the sequence
        - EndSequence() - end the sequence definition
        */
        static void AddWavelet(const StringS& Sequence, const StringS& Waveform, const StringS& Instructions);


        /**
        @par Synopsis

           - SERDES.AddDataset (Sequence, Dataset);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ StringS Dataset }
             @cell{ I }
             @cell{ Dataset name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Add a dataset that was defined by DefineDataset() towards building a sequence.
        AddDataset() statement must occur between the DefineSequence() and EndSequence()
        statements.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ User name to identify the sequence }
          @endrow
          @startrow
             @cell{ Dataset }
             @cell{ Dataset name previously defined by DefineDataset() }
          @endrow
        @endtable

        @par Context

        Must be after DefineSequence() and DefineDataset()

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Sequence must have already been defined using DefineSequence()
        - Dataset must have already been defined using DefineDataset()

        @par Examples

        @code
            DatasetStruct TxDatasetStruct ("Drive", "", "PRBS15", "COUNT 2048, INIT 1, RPT INF");
            SERDES.DefineDataset ("TxDataset", serdesTxPins, TxDatasetStruct);
            SERDES.DefineSequence ("TxSequence", serdesTxPins, SERDES_DISPARITY_NONE, 10);
            SERDES.AddDataset ("TxSequence", "TxDataset");
            SERDES.EndSequence ("TxSequence");
        @endcode

        @par See Also
        - DefineDataset() - define a dataset
        - AddDataset() - add a dataset to a sequence
        - AddWavelet() - add a wavelet to a sequence
        */
         static void AddDataset (const StringS& Sequence, const StringS& Dataset);


        /**
        @par Synopsis

           - SERDES.AddSyncWord(Sequence, Pins, SyncWord);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ StringS SyncWord }
             @cell{ I }
             @cell{ Sync word string }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        
        @par Description

        This statement is used to define the sync key word value
        for the sequence on a per pin basis. It must be called between
        (but can be anywhere between) the DefineSequence() and the
        EndSequence() statement. Only one sync word may be defined per pin per sequence.
        The LSB is the right most bit in the sync word and the MSB is the left most bit. There
        can be at most 10 bits in the sync word with 'X' indicating don't care bits.
        If SyncWord is not defined for a pin within a sequence, it will
        default to its PinType definition.
        The sync key word is used to find 10-bit symbol boundaries within the serial 
        stream. Sync word detect happens after strobe alignment.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ User name to identify the sequence }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ SyncWord }
             @cell{ User defined sync word. 
                In HSIO\, there is one sync word
                per pin;
                A valid SyncWord StringS 
                entry is composed of "0"\, "1"\, and "X". 
                per pin; the sync word is a single 10-bit symbol.
                A valid SyncWord StringS 
                entry is composed of "0"\, "1"\, and "X". 
                X is the mask symbol\, and syncs both "0" and
                "1". The latest synced bit is on the left\, and the earliest
                is on the right.}
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            SERDES.DefineSequence ("RSeq", RxSerdesPin, SERDES_DISPARITY_NONE, 10);
            ...
            SERDES.AddSyncWord ("RSeq", RPin1, "0100110011");
             ...
            SERDES.EndSequence ("RSeq");
            ...
        @endcode

        @par See Also

        - DefineSequence() - start the sequence definition
        - EndSequence() - end the sequence definition
        - DeleteSequence() - delete a specific sequence
        - AddMatchWord() - define match key words
        */

         static void AddSyncWord(const StringS& Sequence, const PinML& Pins, const StringS& SyncWord);


        /**
        @par Synopsis

           - SERDES.AddMatchWord(Sequence, Pins, MatchWord, MatchIndex);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ StringS MatchWord }
             @cell{ I }
             @cell{ Sequence name }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS MatchIndex }
             @cell{ I }
             @cell{ value from 1 to 4  }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        
        @par Description

        This statement is used to define the set of match word values
        for the sequence on a per pin basis. It must be called between
        (but can be anywhere between) the DefineSequence() and the
        EndSequence() statement. Any error processing will be done
        upon reaching the EndSequence() statement.

        The Match Key will align to data by 10-bit symbols, after the alignment of the Sync Key.
        Care must be taken that the Sync Key is in the correct order and working
        before attempting to match to data symbols.
        
        For HSIO, a maximum of 4 unique match words may be defined per sequence. The LSB
        is the right most bit in the match word and the MSB is the left most bit. There
        can be at most 40 bits in the match word with 'X' indicating don't care bits.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ User name to identify the sequence }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ MatchWord }
             @cell{ In HSIO\, there are four match words
                available per pin; each match word is 4 10-bit symbols in length.
                More than four unique match words loaded into a
                sequence will produce an error. Valid MatchWord StringS 
                entries are composed of "0"\, "1"\, and "X". 
                X is the mask symbol\, and matches both "0" and
                "1". The latest acquired bit is on the left\, and the earliest
                is on the right. Any white spaces(space, tab) are ignored when 
                parsing the match key. The MatchWord should be given without
                parity. }
          @endrow
          @startrow
             @cell{ MatchIndex }
             @cell{ Index value from 1 to 4}
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            // 4 10-bit symbols into receiver are first 0x367, 0x234, 0x0AC, and lastly 0x13B for match word 1 below
            SERDES.DefineSequence ("RSeq", RxSerdesPin, SERDES_DISPARITY_NONE, 10);
            SERDES.AddWavelet ("RSeq", "RxWaveform1k", "RPT 10");
            ...
            // match word 1: 40 bits
            SERDES.AddMatchWord ("RSeq", RPin, "0100111011 0010101100 1000110100 1101100111", 1);
            // match word 2: 20 bits
            SERDES.AddMatchWord ("RSeq", RPin, "1000101101 0110110110", 2);
            // match word 3: 40 bits with Don't Care
            SERDES.AddMatchWord ("RSeq", RPin, "1100101101 0011011110 0100110110 010XXXX100", 3);
            ...
            SERDES.EndSequence ("RSeq");
            ...
        @endcode
                
        @note Be careful of the symbol order. In the example above, a match
        to match word 1 requires the 0x367 symbol (the first one) appear rightmost, as shown.
        If the match includes a capture, the match data is captured as 
        the first four symbols:
        @starttable
          @startrow
             @header{ Capture Array }
             @cell{ capture[3] }
             @cell{ capture[2] }
             @cell{ capture[1] }
             @cell{ capture[0] }
          @endrow
          @startrow
             @header{ Symbol (hex) }
             @cell{ 0x13B }
             @cell{ 0x0AC }
             @cell{ 0x234 }
             @cell{ 0x367 }
          @endrow
          @startrow
             @header{ AddMatchWord entry }
             @cell{ 0100111011 }
             @cell{ 0010101100 }
             @cell{ 1000110100 }
             @cell{ 1101100111 }
          @endrow
        @endtable

        @par See Also

        - DefineSequence() - start the sequence definition
        - EndSequence() - end the sequence definition
        - DeleteSequence() - delete a specific sequence
        - AddSyncWord() - set per-pin sync word
        */

        static void AddMatchWord(const StringS& Sequence, const PinML& Pins, const StringS& MatchWord, const IntS& MatchIndex);


        /**
        @par Synopsis

           - SERDES.DeleteAllSequences();

        @starttable
          @startrow
             @header{  }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ Supported: }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        This statement is used to initialize the pointer into sequencer memory. It
        is possible to load several sequences into memory. This statement sets the
        pointer for storing sequence elements in sequencer memory back to zero,
        effectively erasing all previously stored sequences.

        This statement also clears the list of selected Sequences (see the Select()
        statement). In case a Sequence is running the software handles to the started
        Sequence will be removed. The memory consumed by the running Sequence will become
        available after the sequence stops.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            SERDES.DeleteAllSequences ();
        @endcode

        @par See Also

        - DefineSequence() - start the sequence definition
        - DeleteSequence() - delete a specific sequence
        */
        static void DeleteAllSequences();


        /**
        @par Synopsis

           - SERDES.DeleteSequence(Sequence);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
            @cell{ StringS Sequence }
            @cell{ I }
            @cell{ Sequence name }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Deletes the identified Sequence if found. In case the identified Sequence is already selected (via
        the Select() statement), the Sequence will be removed from the selected list. In case the
        identified Sequence is already started (via the Start() statement), the software handles to the
        started Sequence will be removed. The memory consumed by the running Sequence will become available
        after the sequence stops.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name of the sequence to delete }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            SERDES.DeleteSequence ("TxSerdesSeq");
        @endcode

        @par See Also

        - DefineSequence() - start the sequence definition
        - DeleteAllSequences() - delete all sequences

         */
        static void DeleteSequence(const StringS& Sequence);


        /**
        @par Synopsis

           - SeqNames = SERDES.GetSequenceNames(Pins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinM Pin }
             @cell{ I }
             @cell{ SERDES pin }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ StringS1D }
             @cell{ O }
             @cell{ Array of sequence names }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Get the list of sequence names for a given Pin

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pin }
             @cell{ Valid tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Array of sequence names }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            StringS1D PinSeqNames = SERDES.GetSequenceNames (TxSerdesPin);
        @endcode

        @par See Also

        - DefineSequence() - start the sequence definition
        - EndSequence() - end the sequence definition

         */
        static StringS1D GetSequenceNames(const PinM &Pin);


        /**
        @par Synopsis

           - SeqCounts = SERDES.GetSeqEntryCount(Sequence)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ UnsignedS }
             @cell{ O }
             @cell{ number of wavelets }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

         Returns the number of wavelets and datasets added in a sequence.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name of the sequence }
          @endrow
          @startrow
            @cell{ UnsignedS }
            @cell{ Number of wavelets in the sequence }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            UnsignedS NumSeqWavelets = SERDES.GetSeqEntryCount ("TxSerdesSeq");
        @endcode

        @par See Also

        - GetSeqEntrySettings() - get wavelet and dataset settings

         */
        static UnsignedS GetSeqEntryCount(const StringS& Sequence);


        /**
        @par Synopsis

           - SERDES.GetSeqEntrySettings(Sequence, Index, AllSettings);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedS Index }
             @cell{ I }
             @cell{ index of the wavelet }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ BoolS AllSettings }
             @cell{ I }
             @cell{ Choose all settings or user settings }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ StringS }
             @cell{ O }
             @cell{ List of settings }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Returns the settings of a wavelet or dataset of a sequence at a given Index.
        Index is based 0.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name of the sequence }
          @endrow
          @startrow
             @cell{ Index }
             @cell{ Index of the wavelet to retrieve }
          @endrow
          @startrow
             @cell{ AllSettings }
             @cell{ Set to true if to get all settings including system defaults\, false to get what was programmed user }
          @endrow
          @startrow
            @cell{ StringS }
            @cell{ Formatted list of settings }
          @endrow
        @endtable

        The returned string format will depend on the type of wavelet:

        @starttable
          @startrow
             @header{ Waveform Type }
             @header{ Formatted Results }
          @endrow
          @startrow
             @cell{ TX }
             @cell{ RPT #\, JITTER ON/OFF\, OOB ON/OFF }
          @endrow
          @startrow
             @cell{ RX }
             @cell{ RPT #\, SUB #\, TRACK ON/OFF\,
                    CMODE ON/OFF\, SYNC ON/OFF\, MATCH1 ON/OFF\, MATCH2 ON/OFF\,
                    MATCH3 ON/OFF\, MATCH4 ON/OFF\, EYEMASK ON/OFF }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            for (UnsignedS idx = 0; idx < SERDES.GetSeqEntryCount("sequenceName"); ++idx)
            {
                StringS SeqEntrySettings = SERDES.GetSeqEntrySettings ("sequenceName", idx, false);
            }
        @endcode

        @par See Also

        - GetSeqEntryCount() - get count of wavelets

         */
        static StringS GetSeqEntrySettings(const StringS& Sequence, const UnsignedS& Index, const BoolS& AllSettings = false);

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Sequence Control
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_SeqCtl Sequence Control
            @{
            @ingroup SERDESAPIs
        */


        /**
        @par Synopsis

           - SERDES.Select(Sequence);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable * - HSIO does not support the Select() API; however no fault will be set. HSIO prepares the sequence operation as part of the Start() API.
        
        @par Description

        The Select() command works in conjunction with Prepare() and Start(). The Select() command 
        stages a sequence that can be used in a subsequent test. Multiple Select() statements
        can be used in order to stage multiple sequences. The Prepare() statement will evaluate
        the selected sequence(s) and prepare the system for one or more sequence executions.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name identifying the sequence to select}
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Provided Sequence needs to be valid

        @par Examples

        @code
            SERDES.Select ("SerdesTxSequence");
            SERDES.Select ("SerdesRxSequence");
            SERDES.Prepare ();
            SERDES.Start ("SerdesTxSequence", false);
            SERDES.Start ("SerdesRxSequence", false);
        @endcode

        @par See Also

        - Prepare() - wait for a sequence result
        - Start() - start a sequence execution
        - Stop() - stop a sequence execution
        */

        static void Select(const StringS& Sequence);


        /**
        @par Synopsis

           - SERDES.Prepare();

        @starttable
          @startrow
             @emptycell
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ Supported: }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable * - HSIO does not support the Prepare() API; however no fault will be set. HSIO prepares the sequence operation as part of the Start() API.
        
        @par Description

        The Prepare() command works in conjunction with Select() and Start(). The Prepare() command 
        evaluates all of the previously selected sequences and prepares the system for one or more
        sequence executions. After the Prepare() statement completes it clears all of the previously
        selected sequences.

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> this statement evaluates the user data and determines the number of unique
        data streams for the given sequences. A unique data stream is determined by comparing the new
        data against the data already loaded in memory. If the data already resides in memory then that
        memory location is reused; if not, a unique data stream is allocated and loaded.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        @par Examples

        @code
            SERDES.Select ("SerdesTxSequence");
            SERDES.Select ("SerdesRxSequence");
            SERDES.Prepare ();
            SERDES.Start ("SerdesTxSequence", false);
            SERDES.Start ("SerdesRxSequence", false);
        @endcode

        @par See Also

        - Select() - select one or more sequences
        - Start() - wait for a sequence result
        */

        static void Prepare();


        /**
        @par Synopsis

           - SERDES.Start(Sequence, Triggered);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ BoolS Triggered }
             @cell{ I }
             @cell{ Choose triggered or immediate }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        The Start command starts a triggered or immediate start of the selected
        sequence. If the prior sequence ended with repeat infinite, the next
        sequence is started seamlessly at the end of a repeat.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name identifying the sequence to start}
          @endrow
          @startrow
             @cell{ Triggered }
             @cell{ Boolean choice to start immediately\, or when triggered. }
          @endrow
        @endtable

        The Start command only operates on pins in active sites. If transmit
        pins are in @ref UserKeepAlive "User Keep Alive" when the start occurs, the current sequence
        element is completed before starting the new sequence. For receive
        pins left in @ref UserKeepAlive "User Keep Alive", the new sequence is started immediately. If
        the pins were left in @ref UserKeepAlive "User Keep Alive", upon Start the pins belonging
        to inactive sites automatically transition to @ref HomeKeepAlive "Home Keep Alive".

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Provided Sequence needs to be valid

        @par Examples

        @code
            SERDES.Select ("SerdesTxSequence");
            SERDES.Select ("SerdesRxSequence");
            SERDES.Prepare ();
            SERDES.Start ("SerdesTxSequence", false);
            SERDES.Start ("SerdesRxSequence", false);
        @endcode

        @par See Also

        - Select() - select one or more sequences
        - Prepare() - prepare hardware for execution of the selected sequences
        - WaitForSequenceResult() - wait for a sequence result
        - Stop() - stop a sequence execution
        */

        static void Start(const StringS& Sequence, const BoolS& Triggered);


        /**
        @par Synopsis

           - SERDES.Stop(Sequence);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Stop the named sequence.

        Sequences running in a @ref UserKeepAlive "User Keep Alive" will be returned to @ref
        HomeKeepAlive "Home Keep Alive". Has no effect on a sequence already
        halted, i.e. in @ref HomeKeepAlive "Home Keep Alive".

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name of sequence to stop }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Sequence must have defined.

        @par Examples

        @code
            SERDES.Stop ("SerdesTxSequence");
        @endcode

        @par See Also

        - StopAll() - Stops all sequences.
        - Start() - start sequence execution
        - WaitForSequenceResult() - wait for sequence result
        */
        static void Stop(const StringS& Sequence);


        /**
        @par Synopsis

           - SERDES.StopAll();

        @starttable
          @startrow
             @header{ Argument }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ none }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Stop all sequences.

        Sequences running in a @ref UserKeepAlive "User Keep Alive" will be returned to @ref
        HomeKeepAlive "Home Keep Alive". Has no effect on a sequence already
        halted, i.e. in @ref HomeKeepAlive "Home Keep Alive".

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Sequence must have defined.

        @par Examples

        @code
            SERDES.StopAll();
        @endcode

        @par See Also

        - Stop() - Stop a specific sequence
        - Start() - start sequence execution
        - WaitForSequenceResult() - wait for sequence result
        */
        static void StopAll();


        /**
        @par Synopsis

           - Result = SERDES.WaitForSequenceResult (Sequence, SimulatedValue);
           - Result = SERDES.WaitForSequenceResult (Sequence, Waveform, SimulatedValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Sequence name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ I }
             @cell{ Name identifying a dataset or waveform }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #TMResultM SimulatedValue }
             @cell{ I }
             @cell{ Result on simulator }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #TMResultM }
             @cell{ O }
             @stackcell3{ #TM_TIMEOUT, #TM_FAIL, #TM_PASS  }
             @stackcell3{ X, ,X }
             @stackcell3{ X,X,X }
             @stackcell3{ X, ,X }
             @stackcell3{ X,X,X }
             @stackcell3{ X, ,X }
             @stackcell3{ X,X,X }
          @endrow
        @endtable
        
        @par Description

        The WaitForSequenceResult command will cause program execution to wait until the identified
        sequence has finished or has timed out waiting to finish. The time out is set by SetTimeout().
        If sequence is in @ref UserKeepAlive "User Keep Alive", TM_PASS is returned. If the sequence is
        in an infinite repeat, TM_TIMEOUT is returned. For a capture sequence, TM_FAIL will be returned if the
        sequence fails. Use ReadStatus() to determine failure type.
                  
        The optional Waveform argument allows waiting until a specific dataset
        or wavelet has completed, normally only used in debug situations.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
            @cell{ StringS Sequence }
            @cell{ Name identifying the sequence  }
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ Name identifying a dataset or waveform within the sequence }
          @endrow
          @startrow
            @cell{ #TMResultM SimulatedValue }
            @cell{ Result on simulator }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ #TMResultM: #TM_TIMEOUT or #TM_PASS for TX sequences\,
                               #TM_TIMEOUT\,#TM_FAIL\, or #TM_PASS for RX sequences  }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - Sequence must have been started
        - Waveform must be a member of the sequence

        @par Examples

        @code
            SERDES.Start ("SerdesTxSequence");
            TMResultM results = SERDES.WaitForSequenceResult ("SerdesTxSequence");
        @endcode

        @par See Also
        - Start() - start sequence completion
        - Stop() - stop sequence execution
        - SetTimeout() - sets maximum wait time
            */
        static TMResultM WaitForSequenceResult(const StringS& Sequence, const TMResultM& SimulatedValue);
            /** See @ref WaitForSequenceResult() */
        static TMResultM WaitForSequenceResult(const StringS& Sequence, const StringS& Waveform, const TMResultM& SimulatedValue);


        /**
        @par Synopsis

           - SERDES.SetTimeout(time);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ FloatS time }
             @cell{ I }
             @cell{ Time in seconds }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        The length of time to wait for the capture operation to
        complete before timing out. In absence of the timeout
        setting, the system will apply a 5 second time out value. A
        run time error will occur if the system default time out value
        expires.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ time }
             @emptycell
             @cell{ Maximum time duration in seconds before timeout. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            FloatS tVal = 1.0e-3;
            SERDES.SetTimeout (tVal);
        @endcode

        @par See Also

        - WaitForSequenceResult() - wait for sequence result
        - GetTimeout() - get timeout setting
        */
        static void SetTimeout(const FloatS& Time);


        /**
        @par Synopsis

           - Time = SERDES.GetTimeout()

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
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
          @endrow
          @startrow
             @cell{ FloatS }
             @cell{ O }
             @cell{ Timeout setting }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Get the current timeout setting.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
            @cell{ Return }
            @cell{ FloatS timeout setting\, in seconds. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
        @endcode

        @par See Also

        - SetTimeout() - set timeout
        */
        static FloatS GetTimeout();


        /**
        @par Synopsis

           - Status = SERDES.ReadStatus(Pins, SimulatedData)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesStatusM SimulatedData }
             @cell{ I }
             @cell{ Status for simulator }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesStatusM }
             @cell{ O }
             @cell{ One of #SERDES_STATUS_CODE }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Return the status code of the sequencer detected during a sequence run for all sites.
        The status code will indicate either an error or the launch status of the sequencer.

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> the fail counter (accessible via the @ref ReadCounter() API) will return full 
        count (i.e. 4,294,967,295 or 0xFFFFFFFF) when the preceding RX sequence execution resulted in a status 
        error of SERDES_STATUS_PERIOD_LOCK, SERDES_STATUS_CLOCK_DATA_RECOVERY, or SERDES_STATUS_SYNC_KEY_TIMEOUT.
        Note the SERDES_STATUS_CLOCK_DATA_RECOVERY status condition is not latched by the HSI1<sub>x</sub>/HSI2<sub>x</sub>
        instrument.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ SimulatedData }
             @cell{ Status to return when running in the simulator }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ One of #SERDES_STATUS_CODE per site and per pin to indicate whether errors occurred or not}
          @endrow
        @endtable
        
        @par Status Conditions

        @starttable
          @startrow
            @header{ #SERDES_STATUS_CODE Enum }
            @header{ Description }
            @stackheaderHSIO_TX
            @stackheaderHSIO_RX
            @stackheaderHSI1x_TX
            @stackheaderHSI1x_RX
            @stackheaderHSI2x_TX
            @stackheaderHSI2x_RX
          @endrow
          @startrow
            @cell{ SERDES_STATUS_NO_ERROR }
            @cell{ No error detected. }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_SIGNAL_DETECT }
            @cell{ No signal detected. }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_CLOCK_DATA_RECOVERY }
            @cell{ CDR failed }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
          @endrow
          @startrow
            @cell{ SERDES_STATUS_SYNC_KEY_TIMEOUT }
            @cell{ Sync Key not found }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
          @endrow
          @startrow
            @cell{ SERDES_STATUS_MATCH_KEY_TIMEOUT }
            @cell{ One or more Match Key failed }
            @emptycell
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_ACQUISITION_UNDERFLOW }
            @cell{ Acquisition underflow detected }
            @emptycell
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_ACQUIRE_COUNT }
            @cell{ Actual acquire count less than expected }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_ALARM }
            @cell{ Over-voltage or Power fault detected }
            @cell{ X }
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_MEMORY_INTERFACE }
            @cell{ Memory interface error detected }
            @cell{ X }
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_TRACKING }
            @cell{ Tracking error detected }
            @emptycell
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_PERIOD_LOCK }
            @cell{ Period/Frequency setup lock failed }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
          @endrow
          @startrow
            @cell{ SERDES_STATUS_COMPARE_FAILURES }
            @cell{ Compare failures detected }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
          @endrow
          @startrow
            @cell{ SERDES_STATUS_COMPARE_OVERFLOW }
            @cell{ Compare overflow detected }
            @emptycell
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_IDLE }
            @cell{ Sequencer is Idle }
            @cell{ X }
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
          @endrow
          @startrow
            @cell{ SERDES_STATUS_RUNNING }
            @cell{ Sequencer is Running }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_INFINITE_REPEAT }
            @cell{ Sequencer is in Infinite Repeat }
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_USER_KEEP_ALIVE }
            @cell{ Sequencer is in User Keep Alive }
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_STATUS_HOME_KEEP_ALIVE }
            @cell{ Sequencer is in Home Keep Alive }
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
            @cell{ X }
            @emptycell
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
            SerdesStatusM1D sendErrorCode;
            SerdesStatusM1D simErrorCode (Pins.GetNumPins(), expectedCode);
            sendErrorCode = SERDES.ReadStatus (Pins, simErrorCode);
        @endcode

        @par See Also

        - WaitForSequenceResult() - wait for sequence result
        - ReadCounter() - provides access to the RX fail counters

        */

        static SerdesStatusM ReadStatus(const PinM& Pin, const SerdesStatusM& SimulatedData);
            /** See @ref ReadStatus() */
        static SerdesStatusM1D ReadStatus(const PinML& Pins, const SerdesStatusM1D& SimulatedData);


        /**
        @par Synopsis

           - SERDES.ReadCounter(RXPins, CounterType, Value, SimulatedValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SerdesCounterS CounterType }
             @cell{ I }
             @cell{ #SERDES_FAIL_COUNTER }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM Value }
             @cell{ O }
             @cell{ Fail count }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM SimulatedValue }
             @cell{ I }
             @cell{ Simulated value to return if not connected to tester}
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Return compare fail counts of the preceding RX sequence execution.

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> the driver will return full count (i.e. 4,294,967,295 or 0xFFFFFFFF) when the preceding RX sequence execution
        resulted in a status error (see @ref ReadStatus() for additional details). If the RX execution succeeded without a status error the
        API will reflect the true fail count. 

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> this API will return full count (i.e. 4,294,967,295 or 0xFFFFFFFF) while Analog Capture is enabled.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Counter }
            @cell{ Counter type. Current types supported: SERDES_FAIL_COUNTER }
          @endrow
          @startrow
            @cell{ Value }
            @cell{ Fail count }
          @endrow
          @startrow
            @cell{ SimulatedValue }
            @cell{ Simulated value to return if not connected to tester}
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
            UnsignedM1D RetValueM1D;
            SERDES.ReadCounter(serdesRxPins, SERDES_FAIL_COUNTER, RetValueM1D, 0);
        @endcode

        @par See Also
        
        - ReadStatus() - read the error status code indicating any error detected.

        */

        static void ReadCounter (const PinM&  Pin,  const SerdesCounterS& CounterType, UnsignedM   &Value, const UnsignedM& SimulatedValue);
        /** See @ref ReadCounter() */
        static void ReadCounter (const PinML& Pins, const SerdesCounterS& CounterType, UnsignedM1D &Value, const UnsignedM& SimulatedValue);


        /**
        @par Synopsis

           - Alarms = SERDES.ReadAlarms(Pins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesAlarmsM }
             @cell{ O }
             @cell{ Alarm word }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Get the current set of alarms for the given pins.

        The result for each pin is an SERDES_ALARMS value where each alarm is a bit.
        The returned value is the 'or' of the alarms. This provides the
        user with the ability to compare against a single value to see if any alarm
        bits are set and the ability to filter the value to look for specific alarms
        without having to iterate through an array.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
         @endrow
         @startrow
            @cell{ Return }
	    @cell{ Alarm word where one or more of #SERDES_ALARMS bits can be active }
          @endrow
        @endtable

        @par Alarm Conditions

        @starttable
          @startrow
            @header{ #SERDES_ALARMS Enum }
            @header{ Description }
            @stackheaderHSIO_TX
            @stackheaderHSIO_RX
            @stackheaderHSI1x_TX
            @stackheaderHSI1x_RX
            @stackheaderHSI2x_TX
            @stackheaderHSI2x_RX
          @endrow
          @startrow
            @cell{ SERDES_ALARM_NONE }
            @cell{ No alarm is present (integer value 0x0) }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
            @cell{ X }
          @endrow
          @startrow
            @cell{ SERDES_ALARM_OVER_VOLTAGE_DETECT }
            @cell{ Over voltage alarm has been activated (integer value 0x1) }
            @cell{ X }
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
          @endrow
          @startrow
            @cell{ SERDES_ALARM_POWER_FAULT }
            @cell{ Power fault alarm has been activated (integer value of 0x2) }
            @cell{ X }
            @cell{ X }
            @emptycell
            @emptycell
            @emptycell
            @emptycell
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
            SerdesAlarmsM1D Alarms = SERDES.ReadAlarms (MyPins);
            if ((Alarms & SERDES_ALARM_OVER_VOLTAGE_DETECT).AnyEqual(SERDES_ALARM_OVER_VOLTAGE_DETECT))
                // Some channel must have tripped the over voltage detect alarm:
            ...
        @endcode

        @par See Also

        - ReadStatus() - read the error status code indicating any error detected.
        */
        static SerdesAlarmsM ReadAlarms(const PinM& Pin);
        /** See @ref ReadAlarms() */
        static SerdesAlarmsM1D ReadAlarms(const PinML& Pins);

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Datasets and Waveforms
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_Wave Datasets and Waveforms
            @{
            @ingroup SERDESAPIs
                    
        Datasets and Waveforms define the component pieces of SerDes sequences.
        Datasets include a superset of Waveform capabilities.
                    
        To use Datasets, they are first defined using DefineDataset(), then
        added to the sequence definition using AddDataset().
                    
        The DefineCaptureWaveform() and DefineSendWaveform() APIs are only
        for use with Waveforms.
        */

        /**
        @par Synopsis

           - SERDES.DefineCaptureWaveform(Waveform, RXPins, Symbols);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ I }
             @cell{ User identifier for the waveform being defined }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS Symbols }
             @cell{ I }
             @cell{ Number of symbols to capture }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        
        @par Description

        DefineCaptureWaveform creates a capture waveform name reference with
        the specified characteristics. In the case where a waveform name already
        exists, the existing memory associated with the waveform is overwritten by
        the new data.@newline
        These waveforms are loaded as elements of a sequence.@newline
        This API is not used to define a Dataset, see DefineDataset().

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
            SERDES.DefineCaptureWaveform ("SerdesRxWaveform", serdesRxPins, 1024);
        @endcode

        @par See Also

        - AddWavelet() - add a waveform to a sequence
        - ReadWaveform() - get data captured from DUT
        - DefineSendWaveform() - data to send to DUT
        */

        static void DefineCaptureWaveform (const StringS& Waveform, const PinML& Pins, const UnsignedS& Symbols);

        /**
        @par Synopsis

           - SERDES.DefineSendWaveform(Waveform, TXPins, DataArray);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ I }
             @cell{ User identifier for the waveform being defined }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedM1D DataArray }
             @cell{ I }
             @cell{ Array of data to be sent to the DUT }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable

        @par Description

        Define send waveform creates a waveform name reference and fills
        the waveform with the specified data. In the case where a waveform name
        already exists, the existing memory associated with the waveform is
        overwritten by the new data.

        These waveforms can be loaded as elements of a sequence.@newline
        This API is not used to define a Dataset, see DefineDataset().

        @par HSIO Send Data Definition

        For HSIO the data arrays for send waveforms are expected to contain valid
        8b10b symbols. If #SERDES_DISPARITY_8B10B is selected when defining the sequence
        (see DefineSequence()), disparity bits are applied to the data
        in hardware before transmission to the DUT. The data loaded in the array
        should be all positive-disparity symbols. If #SERDES_DISPARITY_NONE is selected, no
        disparity correction is performed during transmission, and the data in the
        array must account for the disparity setting.

        The 10-bit symbol data is packed in the loading array using two bytes per
        symbol, two symbols per array element:

        @starttable
          @startrow
             @header{ MSB Byte }
             @header{ Byte 3 }
             @header{ Byte 2 }
             @header{ LSB Byte }
          @endrow
          @startrow
             @header{ Bits 25-32 }
             @header{ Bits 17-24 }
             @header{ Bits 9-16 }
             @header{ Bits 1-8 }
          @endrow
          @startrow
             @cell{ symbol 2\, bits 9\, 10;<br> bits 27-32 not used}
             @cell{ symbol 2\, bits 1-8 }
             @cell{ symbol 1\, bits 9\, 10;<br> bits 11-16 not used}
             @cell{ symbol 1\, bits 1-8 }
          @endrow
        @endtable

        @par HSI1<sub>x</sub>/HSI2<sub>x</sub> Send Data Definition

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> the pattern length (symbol) must be multiple for 512 bits to support the repeat nature of the HSI1<sub>x</sub> sequencer.
        For example, PRBS-15 has a symbol length of 32,767 bits ((2^15) - 1), which is not a multiple of 512. To create a compatible image of this 
        manually, a user would need to repeat this pattern 256 times (RPT 256) or 512 (RPT 512), etc. Note, the system automatically checks the symbol
        length to ensure it meets the 512 bit length hardware constraint. If a user does not specify a correct COUNT or RPT, this is flagged as an error 
        by the system. Example: A RPT 255 of a user pattern of PRBS-15 would generate an error.
        
        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            UnsignedM1D SymbolData (1024, 0x02AA02AA);
            PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
            SERDES.DefineSendWaveform ("SerdesTxWaveform", serdesTxPins, SymbolData);
        @endcode

        @par See Also

        - DefineCaptureWaveform() - define data capture from DUT
        */
        static void DefineSendWaveform(const StringS& Waveform, const PinML& Pins, const UnsignedM1D& DataArray);
        /** See @ref DefineSendWaveform() */
        static void DefineSendWaveform(const StringS& Waveform, const PinML& Pins, const UnsignedM2D& DataArray);


        /**
        @par Synopsis

           - SERDES.ReadWaveform(Sequence, Waveform, DataArray, SimulatedData);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Sequence }
             @cell{ I }
             @cell{ Name of sequence}
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ I }
             @cell{ Name of capture waveform or dataset }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedM1D DataArray }
             @cell{ O }
             @cell{ Array to receive the captured data.}
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedM1D SimulatedData }
             @cell{ I }
             @cell{ Array to return when running in the simulator }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        
        @par Description

        This statement is used to read back the raw data capture for a waveform or dataset. This statement should be
        preceded by a WaitForSequenceResult() call. If the read is attempted while the waveform
        is still running, an error will occur.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ Name identifying the sequence}
          @endrow
          @startrow
             @cell{ Waveform }
             @cell{ Name identifying the capture waveform or dataset }
          @endrow
          @startrow
             @cell{ DataArray }
             @cell{ Array to receive the captured data. The data array 
                    is an UnsignedM1D when only a single RX lane 
                    (multisite) is captured. Otherwise the data array is 
                    an UnsignedM2D containing an UnsignedM1D per RX lane. }
          @endrow
          @startrow
             @cell{ SimulatedData }
             @cell{ Array to return when running in the simulator }
          @endrow
        @endtable

        @par Receive Symbol Data

        When the HSIO captures symbol data from the DUT, the array of data
        returned to the user includes two symbols per Unsigned array element. The
        data is packed the same as for send data, see DefineSendWaveform(). The
        symbols in the capture array still contain the disparity information.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            UnsignedM1D acqData (1024, 0x0);
            UnsignedM1D simData (1024, 0xA5A5);
            SERDES.ReadWaveform ("sequenceName", "waveformName", acqData, simData);
        @endcode

        @par See Also

        - DefineCaptureWaveform() - define data capture from DUT
        - DefineSendWaveform() - define send data to DUT
        - DefineDataset() - define dataset to/from DUT
        */
        static void ReadWaveform(const StringS& Sequence, const StringS& Waveform, UnsignedM1D& DataArray, const UnsignedM1D& SimulatedData);
        /** See @ref ReadWaveform() */
        static void ReadWaveform(const StringS& Sequence, const StringS& Waveform, UnsignedM2D& DataArray, const UnsignedM2D& SimulatedData);

        /**
        @par Synopsis

           - SERDES.DeleteAllWaveforms();

        @starttable
          @startrow
             @header{  }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ Supported: }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Remove all the SERDES waveforms, datasets and sequences to start all over again.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            SERDES.DeleteAllWaveforms();
        @endcode

        @par See Also

        - DeleteWaveform() - delete a specific waveform or dataset
        */
        static void DeleteAllWaveforms();


        /**
        @par Synopsis

           - SERDES.DeleteWaveform(Waveform);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Waveform }
             @cell{ I }
             @cell{ Waveform name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Remove a serdes waveform or dataset definition.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Waveform }
             @cell{ Name identifying the waveform or dataset to delete }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            SERDES.DeleteWaveform("WaveformName");
        @endcode

        @par See Also

        - DeleteAllWaveforms() - delete all defined waveforms

         */
        static void DeleteWaveform(const StringS& Waveform);


        /**
        @par Synopsis

           - WaveformNames = SERDES.GetWaveformNames(Pins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinM Pin }
             @cell{ I }
             @cell{ SERDES pin }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ StringS1D }
             @cell{ O }
             @cell{ Waveform names }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Get the list of waveform and dataset names for a given Pin

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Valid tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Array of defined waveform and dataset names }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - none

        @par Examples

        @code
            PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
            StringS1D waveformNames = SERDES.GetWaveformNames(serdesRxPins);
        @endcode

        @par See Also

        - DefineCaptureWaveform() - define a capture waveform
        - DefineSendWaveform() - define a send waveform
         */
        static StringS1D GetWaveformNames(const PinM& Pin);


        /**
        @par Synopsis

           - SERDES.DefineDataset(Dataset, Pins, Config);
           - SERDES.DefineDataset(Dataset, Pins, Config, SymbolData, SymbolInstruction);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ StringS Dataset }
             @cell{ I }
             @cell{ Dataset name }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #DatasetStruct Config }
             @cell{ I }
             @cell{ Dataset definition }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedS1D<br>UnsignedM1D<br>UnsignedS2D<br>UnsignedM2D SymbolData }
             @cell{ I }
             @cell{ Symbol data }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ StringS1D SymbolInstruction }
             @cell{ I }
             @cell{ Instructions }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Define a Dataset that can be used by Sequences to generate and configure waveforms.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Dataset }
             @cell{ User identifier for the Dataset to be created }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Config }
             @cell{ The Dataset configuration definition }
          @endrow
          @startrow
             @cell{ SymbolData }
             @cell{ Symbol data\, used for send or compare. }
          @endrow
          @startrow
             @cell{ SymbolInstruction }
             @cell{ Comma-separated list of keyword based instructions with optional operands. }
          @endrow
        @endtable
                  
        @par For HSIO Send or Compare Data Definition

        The data arrays for HSIO send or compare waveforms are expected
        to contain valid 8b10b symbols. If #SERDES_DISPARITY_8B10B is
        selected when defining the sequence (see DefineSequence()),
        disparity bits are applied to the data in hardware before
        transmission to the DUT. The data loaded in the array should be
        all positive-disparity symbols. For compare, the hardware
        detects the running disparity and changes the data to positive
        disparity before performing the compare. If
        #SERDES_DISPARITY_NONE is selected, no disparity correction is
        performed during transmission, and the data in the array must
        account for the disparity setting.

        The 10-bit symbol data is packed in the loading array using two bytes per
        symbol, two symbols per array element:

        @starttable
          @startrow
             @header{ MSB Byte }
             @header{ Byte 3 }
             @header{ Byte 2 }
             @header{ LSB Byte }
          @endrow
          @startrow
             @header{ Bits 25-32 }
             @header{ Bits 17-24 }
             @header{ Bits 9-16 }
             @header{ Bits 1-8 }
          @endrow
          @startrow
             @cell{ symbol 2\, bits 9\, 10;<br> bits 27-32 not used}
             @cell{ symbol 2\, bits 1-8 }
             @cell{ symbol 1\, bits 9\, 10;<br> bits 11-16 not used}
             @cell{ symbol 1\, bits 1-8 }
          @endrow
        @endtable

        @par HSI1<sub>x</sub>/HSI2<sub>x</sub> Send Data Definition

        For HSI1<sub>x</sub> and HSI2<sub>x</sub> the pattern length (symbol) must be multiple for 512 bits to support the repeat nature of the HSI1<sub>x</sub> sequencer.
        For example, PRBS-15 has a symbol length of 32,767 bits ((2^15) - 1), which is not a multiple of 512. To create a compatible image of this 
        manually, a user would need to repeat this pattern 256 times (RPT 256) or 512 (RPT 512), etc. Note, the system automatically checks the symbol
        length to ensure it meets the 512 bit length hardware constraint. If a user does not specify a correct COUNT or RPT, this is flagged as an error 
        by the system. Example: A RPT 255 of a user pattern of PRBS-15 would generate an error.

        @anchor SERDESSymbolInstructions
        @par Dataset Symbol Instructions

        The following table shows the syntax for the Dataset
        Instructions. The instructions are specified as a comma
        separated string containing an instruction followed by an
        operand. There are two methods of specifying the symbol location
        for the instructions to begin: using symbol address labels or
        with NO symbol address labels. The two methods cannot be mixed.
        The symbol locations are relative to the  beginning symbol of
        the Dataset.
        
        These instructions differ from those specified in the @ref SERDESStructInstr "Instruction field" of the DatasetStruct
        in that they are set to execute at the specific symbol specified.
        The @ref SERDESStructInstr "Instruction field" of the DatasetStruct specifies the
        instructions that execute at the beginning of the Dataset. For example,
        the DatasetStruct instruction might include "TRACK ON", and the SymbolInstruction
        might include "256: TRACK OFF" so tracking would be on at the
        beginning of the Dataset but turned off at symbol 256.

        The following table shows the available syntax for the SerDes dataset instructions that can be
        used to affect the execution of the Symbol Data. For the HSIO these instructions
        must be separated by a minimum of 16 symbols and must be aligned to modulo four
        symbol locations (I.E. 0, 4, 8, ... 412, 416 ...).

        @starttable
          @startrow
             @header{ Symbol<br>Instruction<br>Name }
             @header{ Symbol<br>Instruction<br>Operand }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ #: }
      	     @emptycell
             @cell{ The Symbol Address defining the location of the symbol instruction relative to 
                    the beginning of the Symbol Data (starting at 0) }
             @cell{ X }
             @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
      	     @cell{ RPT }
             @cell{ # or INF }
             @cell{ Repeat the symbol n number of times, or repeat infinitely.}
      	     @cell{ X }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
             @cell{ SUB }
             @cell{ # }
             @cell{ Change sub-rate divisor to specified number. If not specified
                    the sub-rate will be continuing with the last defined value.
                    When a sequence is started the default sub-rate is set to one. }
      	     @cell{ X }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
             @cell{ OOB }
             @cell{ ON or OFF }
             @cell{ Enable or disable out of band mode. When a sequence is started
                    the default is out of band disabled. }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
             @cell{ TRACK }
             @cell{ ON or OFF }
             @cell{ Enable or disable clock tracking. If not specified the track mode
                    will continue to be the last defined value. Note: This behavior is
                    different than the same instruction used at the Sequence level. }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
             @cell{ JITTER }
             @cell{ ON or OFF }
             @cell{ Enable or disable jitter injection. If not specified the jitter
                    mode will continue to be the last defined value. When a sequence
                    is started the default is jitter disabled. }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
      	  @startrow
      	     @cell{ CMODE }
             @cell{ ACQ or MASK }
      	     @cell{ The CMODE instruction is not supported as Symbol instruction. This instruction is only supported as a Dataset instruction. }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
          @startrow
             @cell{ SYNC }
             @cell{ ON or OFF }
             @cell{ Enable or disable syncing to the sync word. When a sequence is
                    started the default is sync disabled. Note: This behavior is
                    different than the same instruction used at the Sequence level.
                    For the HSIO no other instruction can change between the
                    ON and OFF of the Sync. }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
             @cell{ MATCH# }
             @cell{ ON or OFF }
             @cell{ Enable or Disable Match for specified MatchWord index.
                    The MatchWord is specified by the AddMatchWord Sequencer driver
                    call. The HSIO supports index one (MATCH1) through four (MATCH4).
                    For the HSIO no other instruction can change between the
                    ON and OFF of the Match. }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
      	  @startrow
      	     @cell{ EYEMASK }
             @cell{ ON or OFF }
      	     @cell{ The EYEMASK instruction is not supported as Symbol instruction. This instruction is only supported as a Dataset instruction. }
      	     @emptycell
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
          @startrow
             @cell{ LOOP }
             @cell{ # }
             @cell{ Single nested loop from this location until the next ENDLOOP
                    instruction. For the HSIO the LOOP and ENDLOOP instructions must be
                    separated by at least 16 symbols. For the HSIO no other instructions
                    can be processed within the loop but they can start on the same
                    location as the loop. }
      	     @cell{ X }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
          @startrow
             @cell{ ENDLOOP }
             @emptycell
             @cell{ End the current LOOP. }
      	     @cell{ X }
      	     @cell{ X }
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
          @endrow
      	  @startrow
      	     @cell{ KA }
      	     @emptycell
      	     @cell{ The KA instruction is not supported as Symbol instruction. This instruction is only supported as a Dataset instruction.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ COUNT }
      	     @emptycell
      	     @cell{ The COUNT instruction is not supported as Symbol instruction. This instruction is only supported as a Dataset instruction.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
      	  @startrow
      	     @cell{ INIT }
      	     @emptycell
      	     @cell{ The INIT instruction is not supported as Symbol instruction. This instruction is only supported as a Dataset instruction.}
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	     @emptycell
      	  @endrow
        @endtable

        See Also @ref SERDESStructInstr "DatasetStruct Dataset Instructions"

        @par Examples

        @code
	    // Code example where only symbol address labels are used.

	    StringS1D SerdesRxSymbolInstr (5, "");
	    SerdesRxSymbolInstr[0] = "0: LOOP 2, SUB 1, TRACK ON";
	    SerdesRxSymbolInstr[1] = "63: TRACK OFF, ENDLOOP";
	    SerdesRxSymbolInstr[2] = "64: SUB 2, SYNC ON";
	    SerdesRxSymbolInstr[3] = "256: SYNC OFF";
	    SerdesRxSymbolInstr[4] = "800: TRACK OFF";
	    SERDES.DefineDataset ("RxDataset", serdesRxPins, RxDatasetStruct, SerdesRxData, SerdesRxSymbolInstr);


	    // Code example where NO symbol address labels are used

	    StringS1D SerdesRxSymbolInstr (1024, "");
	    SerdesRxSymbolInstr[0]   = "LOOP 2, SUB 1, TRACK ON";
	    SerdesRxSymbolInstr[63]  = "TRACK OFF, ENDLOOP";
	    SerdesRxSymbolInstr[64]  = "SUB 2, SYNC ON";
	    SerdesRxSymbolInstr[256] = "SYNC OFF";
	    SerdesRxSymbolInstr[800] = "TRACK OFF";
	    SERDES.DefineDataset ("RxDataset", serdesRxPins, RxDatasetStruct, SerdesRxData, SerdesRxSymbolInstr);
        @endcode


        @par See Also

        - AddDataset() - add a dataset to the sequence

             **/

        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config);
        /** See @ref DefineDataset() */
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedS1D& SymbolData, const StringS1D& SymbolInstruction);
        /** See @ref DefineDataset() */
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedM1D& SymbolData, const StringS1D& SymbolInstruction);
        /** See @ref DefineDataset() */
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedS2D& SymbolData, const StringS1D& SymbolInstruction);
        /** See @ref DefineDataset() */
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedM2D& SymbolData, const StringS1D& SymbolInstruction);

        /** @} */
        

        //-------------------------------------------------------------------------------------------------
        //  Levels
        //-------------------------------------------------------------------------------------------------

        /** @addtogroup SERDES_Level
            @{
            @ingroup SERDESAPIs
        */


        /**
        @par Synopsis

           - SERDES.SetVswing(TXPins, VswingValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM VswingValue }
             @cell{ I }
             @cell{ Vswing level in Volts }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vswing level of the SerDes pin.

        For HSI2<sub>x</sub>, the maximum range of the Vswing is reduced by a factor of two when common mode is enabled via @ref SetCommonMode().

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VswingValue }
             @emptycell
             @cell{ Vswing level in Volts }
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
            SERDES.SetVswing(serdesTxPins, 0.75V);
        @endcode

        @par See Also

        - GetVswing() - get Vswing drive level
        */

        static void SetVswing(const PinML& Pins, const FloatM& VswingValue);
        /** See @ref SetVswing() */
        static void SetVswing(const PinML& Pins, const FloatM1D& VswingValues);


        /**
        @par Synopsis

           - VswingValues = SERDES.GetVswing(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vswing level in Volts }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable * - Not supported, returns #UTL_VOID_VALUE
        
        @par Description

        Return the Vswing level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vswing level in Volts }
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
            FloatM result = SERDES.GetVswing(TxPin);
        @endcode

        @par See Also

        - SetVswing() - set Vswing drive level
        */

        static FloatM GetVswing(const PinM& Pin);
        /** See @ref GetVswing() */
        static FloatM1D GetVswing(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetVih(TXPins, VihValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VihValue }
             @cell{ I }
             @cell{ Vih level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vih level of the SerDes pin.

        If the differential load is 100 Ohms, the swing seen on the device will be
        half of Vih-Vil. The voltage will be centered on (Vih-Vil)/2.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VihValue }
             @emptycell
             @cell{ Vih level in Volts }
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
            SERDES.SetVih(serdesTxPins, 1.4V);
        @endcode

        @par See Also

        - GetVih() - get Vih drive level
        */

        static void SetVih(const PinML& Pins, const FloatM& VihValue);
        /** See @ref SetVih() */
        static void SetVih(const PinML& Pins, const FloatM1D& VihValues);


        /**
        @par Synopsis

           - VihValues = SERDES.GetVih(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vih level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, returns #UTL_VOID_VALUE
        
        @par Description

        Return the Vih level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vih level in Volts }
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
            FloatM result = SERDES.GetVih(TxPin);
        @endcode

        @par See Also

        - SetVih() - set Vih drive level
        */

        static FloatM GetVih(const PinM& Pin);
        /** See @ref GetVih() */
        static FloatM1D GetVih(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetVil(TXPins, VilValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VilValue }
             @cell{ I }
             @cell{ Vih level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vil level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VilValue }
             @emptycell
             @cell{ Vil level in Volts }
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
            SERDES.SetVil(serdesTxPins, -2.4);  // set to -2.4 volts
        @endcode

        @par See Also

        - GetVil() - get Vil drive level
        */

        static void SetVil(const PinML& Pins, const FloatM& VilValue);
        /** See @ref SetVil() */
        static void SetVil(const PinML& Pins, const FloatM1D& VilValues);


        /**
        @par Synopsis

           - VilValues = SERDES.GetVil(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vil level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, returns #UTL_VOID_VALUE
        
        @par Description

        Return the Vil level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vil level in Volts }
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
            FloatM result = SERDES.GetVil(TxPin);
        @endcode

        @par See Also

        - SetVil() - set Vil drive level
        */
        static FloatM GetVil(const PinM& Pin);
        /** See @ref GetVil() */
        static FloatM1D GetVil(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetVihVil(TXPins, VihValue, VilValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VihValue }
             @cell{ I }
             @cell{ Vih level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VilValue }
             @cell{ I }
             @cell{ Vil level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vih and Vil levels of the SerDes pin.

        If the differential load is 100 ohms, the swing seen on the device will be
        half of Vih-Vil. The voltage will be centered on (Vih-Vil)/2.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VihValue }
             @emptycell
             @cell{ Vih level in Volts }
          @endrow
          @startrow
             @cell{ VilValue }
             @emptycell
             @cell{ Vil level in Volts }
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
            SERDES.SetVihVil(serdesTxPins, vih_max, vil_max);
        @endcode

        @par See Also

        - GetVih() - get Vih drive level
        - GetVil() - get Vil drive level
        */
        static void SetVihVil(const PinML& Pins, const FloatM& VihValue, const FloatM& VilValue);
        /** See @ref SetVihVil() */
        static void SetVihVil(const PinML& Pins, const FloatM1D& VihValues, const FloatM1D& VilValues);


        /**
        @par Synopsis

           - SERDES.SetVob(TXPins, VobValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VobValue }
             @cell{ I }
             @cell{ Vob level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vob (out of band) level of the SerDes drive pins.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VobValue }
             @emptycell
             @cell{ Vob (out of band) level in Volts}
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
            SERDES.SetVob(TxPins, 1.3);  // 1.3 volts
        @endcode

        @par See Also

        - GetVob() - get Vob level setting
        */
        static void SetVob(const PinML& Pins, const FloatM& VobValue);
        /** See @ref SetVob() */
        static void SetVob(const PinML& Pins, const FloatM1D& VobValues);


        /**
        @par Synopsis

           - VobValues = SERDES.GetVob(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vob level in Volts }
             @cell{ X }
             @emptycell
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, returns #UTL_VOID_VALUE
        
        @par Description

        Return the Vob (out-of-band) level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vob level in Volts }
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
            FloatM result = SERDES.GetVob(TxPins);
        @endcode

        @par See Also

        - SetVob() - set Vob drive level
        */
        static FloatM GetVob(const PinM& Pin);
        /** See @ref GetVob() */
        static FloatM1D GetVob(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetVcom(TXPins, VcomValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VcomValue }
             @cell{ I }
             @cell{ Vcom level in Volts }
             @cell{ X }
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ X }
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vcom level of the SerDes pin.

        Vcom is the common mode voltage for the drive channels (supported
        by AC coupling only). Note: Both P/N channel pairs get updated
        with the same value.  Also enabling of common mode applies to P/N channel pair.
                  
        For the HSIO instrument, although the API allows setting the Vcom for RX pins, normally
        the RX side would use Vref and DC coupling. Using Vcom on RX
        pins may require the use of AC coupling so that the Vcom value
        does not exceed the comparator voltage range.

        The Vcom value for the HSI1<sub>x</sub> instrument is not programmable. The
        value is fixed at approximately 650mV. 

        The HSI2<sub>x</sub> instrument supports a programmable Vcom value between 0V and 1.2V when common mode is enabled.  
        With common mode disabled, a default Vcom value of approximately 650mV is realized.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VcomValue }
             @emptycell
             @cell{ Vcom level in Volts }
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
            SERDES.SetVcom(TxPins, 0.6);    // 0.6 volts
        @endcode

        @par See Also

        - GetVcom() - get Vcom level setting
        */
        static void SetVcom(const PinML& Pins, const FloatM& VcomValue);
        /** See @ref SetVcom() */
        static void SetVcom(const PinML& Pins, const FloatM1D& VcomValues);


        /**
        @par Synopsis

           - VcomValues = SERDES.GetVcom(TXPin)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vcom level in Volts }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Return the Vcom level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vcom level in Volts }
          @endrow
        @endtable

        The Vcom value for the HSI1<sub>x</sub> instrument is not programmable. The
        value is fixed at approximately 650mV. This API will return 650mV regardless
        of what was programmed.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
           FloatM1D result = SERDES.GetVcom(serdesTxPins);
        @endcode

        @par See Also

        - SetVcom() - set Vcom level
        */
        static FloatM GetVcom(const PinM& Pin);
        /** See @ref GetVcom() */
        static FloatM1D GetVcom(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetEmphasis(TxPins, EmphasisValue);
           - SERDES.SetEmphasis(TxPins  EmphasisControl, EmphasisValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ #SerdesEmphasisControlM Control }
             @cell{ I }
             @stackcell3{ #SERDES_EMPHASIS_PRE_TAP, #SERDES_EMPHASIS_POST_TAP1, #SERDES_EMPHASIS_POST_TAP2 }
             @stackcell3{  ,  ,   }
             @stackcell3{  ,  ,   }
             @stackcell3{ X, X, X }
             @stackcell3{  ,  ,   }
             @stackcell3{ X, X, X }
             @stackcell3{  ,  ,   }
          @endrow
          @startrow
             @cell{ FloatM EmphasisValue }
             @cell{ I }
             @cell{ Emphasis level }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Sets the Emphasis control levels of the SerDes drive pin.

	The HSIO supports the following emphasis setting:
        - 0.0 to 1.0 (32 settings; each step value is 0.03226)
        .
	The HSI1<sub>x</sub> and HSI2<sub>x</sub> support the following emphasis settings:
        - Pre-emphasis: -1.0 to 1.0 (31 settings; each step value is 0.06667)
        - Post-tap1:    -1.0 to 0.0 (31 settings; each step value is 0.03226)
        - Post-tap2:    -1.0 to 1.0 (31 settings; each step value is 0.06667)

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Control }
             @cell{ #SERDES_EMPHASIS_CONTROL }
             @cell{ The emphasis controls  are:
                    - #SERDES_EMPHASIS_PRE_TAP - Controls the pre-emphasis on the data bit before the transition
                    - #SERDES_EMPHASIS_POST_TAP1 - Controls the post-emphasis on the transition bit
                    - #SERDES_EMPHASIS_POST_TAP2 - Controls the post-emphasis on the following transition bit }
          @endrow
          @startrow
             @cell{ EmphasisValue }
             @emptycell
             @cell{ Emphasis level }
          @endrow
        @endtable

        @note
        The emphasis and equalization settings are meant to allow the user to
        make signal adjustments to best match the instrument to the DUT and the
        intervening DUT board. Emphasis may be adjusted by using an oscilloscope on
        the instrument driver at the DUT site, to adjust for the best signal eye.
        Equalization adjustments are harder to evaluate, but users can look for the
        setting with the best bit-error rate.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            SERDES.SetEmphasis(TxPins, 1.0);  // set to 100%
        @endcode

        @par See Also

        - GetEmphasis() - get emphasis level setting
        */
        static void SetEmphasis(const PinML& Pins, const FloatM& EmphasisValue);
        /** See @ref SetEmphasis() */
        static void SetEmphasis(const PinML& Pins, const FloatM1D& EmphasisValues);
        /** See @ref SetEmphasis() */
        static void SetEmphasis(const PinML& Pins, const SerdesEmphasisControlM& Control, const FloatM& EmphasisValue);
        /** See @ref SetEmphasis() */
        static void SetEmphasis(const PinML& Pins, const SerdesEmphasisControlM& Control, const FloatM1D& EmphasisValues);


        /**
        @par Synopsis

           - EmphasisValues = SERDES.GetEmphasis(TXPins)
           - EmphasisValues = SERDES.GetEmphasis(TXPins, EmphasisControl)


        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ #SerdesEmphasisControlM Control }
             @cell{ I }
             @stackcell3{ #SERDES_EMPHASIS_PRE_TAP, #SERDES_EMPHASIS_POST_TAP1, #SERDES_EMPHASIS_POST_TAP2 }
             @stackcell3{  ,  ,   }
             @stackcell3{  ,  ,   }
             @stackcell3{ X, X, X }
             @stackcell3{  ,  ,   }
             @stackcell3{ X, X, X }
             @stackcell3{  ,  ,   }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Emphasis level }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Return the Emphasis level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Control }
             @cell{ #SERDES_EMPHASIS_CONTROL The emphasis controls  are:
                    - #SERDES_EMPHASIS_PRE_TAP - Controls the pre-emphasis on the data bit before the transition
                    - #SERDES_EMPHASIS_POST_TAP1 - Controls the post-emphasis on the transition bit
                    - #SERDES_EMPHASIS_POST_TAP2 - Controls the post-emphasis on the following transition bit }
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Emphasis level. See SetEmphasis() API for possible return values based on instrument type. }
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
            FloatM EmphasisValue = SERDES.GetEmphasis(TxPin);
        @endcode

        @par See Also

        - SetEmphasis() - set emphasis level
        */
        static FloatM GetEmphasis(const PinM& Pin);
        /** See @ref GetEmphasis() */
        static FloatM1D GetEmphasis(const PinML& Pins);
        /** See @ref GetEmphasis() */
        static FloatM GetEmphasis(const PinM& Pin, const SerdesEmphasisControlM& Control);
        /** See @ref GetEmphasis() */
        static FloatM1D GetEmphasis(const PinML& Pins, const SerdesEmphasisControlM& Control);

    
        /**
        @par Synopsis

           - SERDES.SetVod(RXPins, VodValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ * }
             @emptycell
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VodValue }
             @cell{ I }
             @cell{ Vod level in Volts }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ * }
             @emptycell
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vod level of the SerDes pin. Vod is the differential threshold voltage
        for the comparator. Vod should be programmed to 0V for best operation of the RX port.
        Vod can be either positive or negative. For example, if Vod is +100mV, the RX input will be
        considered HI, if RXP-RXN > +100mV. If Vod is specified as -100mV, the RX input
        will be considered HI, if RXP-RXN > -100mV. Note that this is not like hysteresis
        or a symmetrical threshold. There is no zone for which the input is either HI or LO.

        @note
        To minimize jitter on TX lanes whose RX inputs are unused, the system sets
        the Vod on those inputs to 500mV.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VodValue }
             @emptycell
             @cell{ Vod level in Volts}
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
            SERDES.SetVod(RxPins, 1.5);
        @endcode

        @par See Also

        - GetVod() - get Vod level setting
        */
        static void SetVod(const PinML& Pins, const FloatM& VodValue);
        /** See @ref SetVod() */
        static void SetVod(const PinML& Pins, const FloatM1D& VodValues);


        /**
        @par Synopsis

           - VodValues = SERDES.GetVod(RXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vod level in Volts }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Return the Vod compare differential voltage threshold level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vod level in Volts }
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
            FloatM vodM = SERDES.GetVod(serdesRxPin);
        @endcode

        @par See Also

        - SetVod() - set Vod level
        */
        static FloatM GetVod(const PinM& Pin);
        /** See @ref GetVod() */
        static FloatM1D GetVod(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetVref(TXPins, VrefValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ FloatM VrefValue }
             @cell{ I }
             @cell{ Vref level in Volts }
             @emptycell
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, but no fault will be set.
        
        @par Description

        Sets the Vref level of the SerDes pin, which is the reference voltage for
        the comparator. Vref is the common mode termination voltage for the RX
        port. There is a 50 ohm resistor between Vref and RXP, and another between
        RXN and Vref. Vref can be enabled or disabled (gated off, high impedance).
        When disabled, the two resistors act as a single 100 ohm resistor between
        RXP and RXN. If the Vref between the positive and negative channels
        are different, the level will be programmed to the mid-point between them.

        If the RX side is being used to DC terminate the DUT, Vref acts as a
        pull-up to the DUT. If the DUT or the load board provides the pull-up, Vref
        sets an optimal level for the RX differential comparator.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ VrefValue }
             @emptycell
             @cell{ Vref level in Volts }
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
            SERDES.SetVref(RxPins, 0.5);  // 0.5 volt
        @endcode

        @par See Also

        - GetVref() - get Vref level setting
        */
        static void SetVref(const PinML& Pins, const FloatM& VrefValue);
        /** See @ref SetVref() */
        static void SetVref(const PinML& Pins, const FloatM1D& VrefValues);


        /**
        @par Synopsis

           - VrefValues = SERDES.GetVref(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Vref level in Volts }
             @emptycell
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
        @endtable * - Not supported, returns #UTL_VOID_VALUE
        
        @par Description

        Return the Vref level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Vref level in Volts }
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
            FloatM1D vrefM1D = SERDES.GetVref(RxPins);
        @endcode

        @par See Also

        - SetVref() - set Vref level
        */
        static FloatM GetVref(const PinM& Pin);
        /** See @ref GetVref() */
        static FloatM1D GetVref(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetEqualization(RXPins, EqualizationValue);
           - SERDES.SetEqualization(RXPins, EqualizationValue, DCGainValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM EqualizationValue }
             @cell{ I }
             @cell{ Equalization level }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM DCGainValue }
             @cell{ I }
             @cell{ DC gain value }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        Sets the Equalization level of the SerDes pin.

        The HSIO supports the following equalization setting:
        - 0.0 to 1.0 (4 settings; each step value is 0.33333)
        .
        The HSI1<sub>x</sub> and HSI2<sub>x</sub> support the following equalization / dc gain settings:
        - Equalization: 0.0 to 1.0 (16 settings; each step value is 0.0667)

          @starttable
            @startrow
               @header{ Equalization Value }
               @header{ Realized Equalization }
            @endrow
            @startrow
               @cell{ Equalization = 0. 0000 }
               @cell{ 0dB }
            @endrow
            @startrow
               @cell{ 0.0000 < Equalization <= 0.0666 }
               @cell{ 1dB }
            @endrow
            @startrow
               @cell{ 0.0666 < Equalization <= 0.1333 }
               @cell{ 2dB }
            @endrow
            @startrow
               @cell{ 0.1333 < Equalization <= 0.2000 }
               @cell{ 3dB }
            @endrow
            @startrow
               @cell{ 0.2000 < Equalization <= 0.2666 }
               @cell{ 4dB }
            @endrow
            @startrow
               @cell{ 0.2666 < Equalization <= 0.3333 }
               @cell{ 5dB }
            @endrow
            @startrow
               @cell{ 0.3333 < Equalization <= 0.4000 }
               @cell{ 6dB }
            @endrow
            @startrow
               @cell{ 0.4000 < Equalization <= 0.4666 }
               @cell{ 7dB }
            @endrow
            @startrow
               @cell{ 0.4666 < Equalization <= 0.5333 }
               @cell{ 8dB }
            @endrow
            @startrow
               @cell{ 0.5333 < Equalization <= 0.6000 }
               @cell{ 9dB }
            @endrow
            @startrow
               @cell{ 0.6000 < Equalization <= 0.6666 }
               @cell{ 10dB }
            @endrow
            @startrow
               @cell{ 0.6666 < Equalization <= 0.7333 }
               @cell{ 11dB }
            @endrow
            @startrow
               @cell{ 0.7333 < Equalization <= 0.8000 }
               @cell{ 12dB }
            @endrow
            @startrow
               @cell{ 0.8000 < Equalization <= 0.8666 }
               @cell{ 13dB }
            @endrow
            @startrow
               @cell{ 0.8666 < Equalization <= 0.9333 }
               @cell{ 14dB }
            @endrow
            @startrow
               @cell{ 0.9333 < Equalization <= 1.0000 }
               @cell{ 15dB }
            @endrow
          @endtable<br>

        - DC-Gain:      1.0 to 5.0 (5 settings; each step value is 1.0)

          @starttable
            @startrow
               @header{ DC Gain Value }
               @header{ Realized DC Gain }
            @endrow
            @startrow
               @cell{ DC Gain = 1.0 }
               @cell{ 0dB }
            @endrow
            @startrow
               @cell{ 1.0 <  DC Gain <  2.0 }
               @cell{ 2dB }
            @endrow
            @startrow
               @cell{ 2.0 <= DC Gain <  3.0 }
               @cell{ 4dB }
            @endrow
            @startrow
               @cell{ 3.0 <= DC Gain <  4.0 }
               @cell{ 6dB }
            @endrow
            @startrow
               @cell{ 4.0 <= DC Gain <= 5.0  }
               @cell{ 8dB }
            @endrow
          @endtable<br>

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ EqualizationValue }
             @emptycell
             @cell{ Equalization level. Acceptable values are from 0.0 to 1.0 (representing 0% to 100% of maximum). }
          @endrow
          @startrow
             @cell{ DCGainValue }
             @emptycell
             @cell{ DC gain value. Acceptable values are from 1.0 to 5.0 (representing no gain to maximum gain). }
          @endrow
        @endtable

        @note
        The emphasis and equalization settings are meant to allow the user to
        make signal adjustments to best match the SerDes instrument to the DUT and the
        intervening DUT board. Emphasis may be adjusted by using an oscilloscope on
        the SerDes driver at the DUT site, to adjust for the best signal eye.
        Equalization adjustments are harder to evaluate, but users can look for the
        setting with the best bit-error rate.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
            SERDES.SetEqualization(serdesRxPin, 1.0);  // set to 100%
        @endcode

        @par See Also

        - GetEqualization() - get equalization setting
        */
        static void SetEqualization(const PinML& Pins, const FloatM& EqualizationValue);
        /** See @ref SetEqualization() */
        static void SetEqualization(const PinML& Pins, const FloatM1D& EqualizationValues);
        /** See @ref SetEqualization() */
        static void SetEqualization(const PinML& Pins, const FloatM& EqualizationValue, const FloatM& DCGainValue);
        /** See @ref SetEqualization() */
        static void SetEqualization(const PinML& Pins, const FloatM1D& EqualizationValues, const FloatM1D& DCGainValues);


        /**
        @par Synopsis

           - EqualizationValues = SERDES.GetEqualization(RxPins)
           - EqualizationValues = SERDES.GetEqualization(RXPins, DCGainValue)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D DCGainValue }
             @cell{ O }
             @cell{ DC gain value }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Equalization level }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

           Return the Equalization level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ DCGainValue }
             @cell{ DC gain level. Possible return values are from 1.0 to 5.0 (representing no gain to maximum gain). }
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Equalization level. Possible return values are from 0.0 to 1.0 (representing 0% to 100% of maximum). }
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
            FloatM1D equalizationM1D = SERDES.GetEqualization(RxPins);
        @endcode

        @par See Also

        - SetEqualization() - set equalization level
        */
        static FloatM GetEqualization(const PinM& Pin);
        /** See @ref GetEqualization() */
        static FloatM1D GetEqualization(const PinML& Pins);
        /** See @ref GetEqualization() */
        static FloatM GetEqualization(const PinM& Pin, FloatM& DCGainValue);
        /** See @ref GetEqualization() */
        static FloatM1D GetEqualization(const PinML& Pins, FloatM1D& DCGainValues);

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Jitter
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_Jitter Jitter
            @{
            @ingroup SERDESAPIs

        @par Jitter Injection
        
        The HSIO and the HSI1<sub>x</sub>/HSI2<sub>x</sub> transmit hardware uses selectable modulation type jitter as the technique
        for closing the eye to test the DUT receiver capability to recover the data.

        @par HSIO Jitter Injection Calculations

        The maximum jitter frequency available for programming is inversely
        proportional to the maximum jitter magnitude. Here is an equation relating
        peak-to-peak jitter to jitter period in terms of percentage of UI (Unit
        Interval):

        P<sub>jitter</sub> = 2048 * UI * SubRate * R<sub>jitter_p-p_amplitude/UI</sub>

        where:
        - P<sub>jitter</sub> - Minimum jitter period (maximum jitter rate).
        - UI - User Period or Unit Interval.
        - SubRate - SubRate is the integer ratio of the UI to the VCO period. It
        is either 1 or even integers between 2 and 62 inclusive.
        The VCO (voltage controlled oscillator) is a component in
        the jitter generation circuit which can be tuned between
        3.2GHz and 6.4GHz.
        - R<sub>jitter_p-p_amplitude/UI</sub> - This is the ratio of jitter amplitude to the
        UI or user period. If the ratio is expressed as a percentage that
        number must be divided by 100.

        For example, let's assume we have a DUT running at 4GHz and we want to
        source the signals to it with a jitter amplitude of 0.75UI:

        - UI = (1/4GHz) = 250ps
        - SubRate - VCO must be set to 4GHz to be an integer ratio of the UI, hence the
        SubRate is one.
        - R<sub>jitter_p-p_amplitude/UI</sub> = 0.75UI (or 75%)

        These give us a jitter rate of:
        P<sub>jitter</sub> = 2048 * 250ps * 1 * 0.75 = 384ns (2.6MHz maximum jitter frequency)

        These equations are based on triangle waveform jitter. In the limiting case
        square wave modulation becomes triangle modulation, because the edge
        location cannot change instantaneously from max positive displacement to
        max negative displacement. Sinusoidal jitter will have a slower period
        because of the decreased slope near the max and min.

        If the user specifies a higher jitter amplitude than can be achieved for
        that modulation rate, or conversely, a smaller jitter period than can be
        achieved at the specified amplitude, a run-time fault will
        result.
        */


        /**
        @par Synopsis

           - SERDES.SetJitterAmplitude(TXPins, AmplitudeValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM AmplitudeValue }
             @cell{ I }
             @cell{ Jitter Amplitude level of UI }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

           Sets the Deterministic Jitter Amplitude level of the SerDes transmit pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ AmplitudeValue }
             @emptycell
             @cell{ Jitter Amplitude level. Acceptable values are 0.0 to 1.0 (representing 0% to 100% of UI). }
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
            SERDES.SetJitterAmplitude(TxPin1P, 0.5);  // set to 50%
        @endcode

        @par See Also

        - GetJitterAmplitude() - get programmed jitter amplitude
        */

        static void SetJitterAmplitude(const PinML& Pins, const FloatM& AmplitudeValue);
        /** See @ref SetJitterAmplitude() */
        static void SetJitterAmplitude(const PinML& Pins, const FloatM1D& AmplitudeValues);


        /**
        @par Synopsis

           - AmplitudeValues = SERDES.GetJitterAmplitude(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Jitter Amplitude level of UI }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

           Return the Deterministic Jitter Amplitude level of the SerDes pin.
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Jitter Amplitude level. Possible return values are 0.0 to 1.0 (representing 0% to 100% of UI). }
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
            FloatM AmplitudeM = SERDES.GetJitterAmplitude(TxPin1);
            SFloatM1D AmplitudeM1D = SERDES.GetJitterAmplitude(AllTxPins);
        @endcode

        @par See Also

        - SetJitterAmplitude() - set the jitter amplitude
        */
        static FloatM GetJitterAmplitude(const PinM& Pin);
        /** See @ref GetJitterAmplitude() */
        static FloatM1D GetJitterAmplitude(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetJitterFrequency(TXPins, FrequencyValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM FrequencyValue }
             @cell{ I }
             @cell{ Jitter Frequency }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Sets the Jitter Frequency level of the SerDes transmit pin. 
        The HSIO supports Jitter Frequency from 0Hz to 50MHz.

        The HSI1<sub>x</sub> and HSI2<sub>x</sub> support Jitter Frequency from 100Hz to 80MHz.


        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ FrequencyValue }
             @emptycell
             @cell{ Jitter Frequency in Hz }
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
            SERDES.SetJitterFrequency(TxPins, 25800);  // set to 25.8Khz
        @endcode

        @par See Also

        - GetJitterFrequency() - get programmed jitter frequency
        */
        static void SetJitterFrequency(const PinML& Pins, const FloatM& FrequencyValue);
        /** See @ref SetJitterFrequency() */
        static void SetJitterFrequency(const PinML& Pins, const FloatM1D& FrequencyValues);


        /**
        @par Synopsis

           - FrequencyValues = SERDES.GetJitterFrequency(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Jitter Frequency }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

           Return the Jitter Frequency level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Programmed Jitter Frequency in Hz }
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
            const FloatM FrequencyM = SERDES.GetJitterFrequency(TxPin1P);
            const FloatM1D FrequencyM1D = SERDES.GetJitterFrequency(AllPins);
        @endcode

        @par See Also

        - SetJitterFrequency() - set the jitter frequency
        */
        static FloatM GetJitterFrequency(const PinM& Pin);
        /** See @ref GetJitterFrequency() */
        static FloatM1D GetJitterFrequency(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetJitterWaveform(TXPins, Waveform);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ #SerdesJitterWFTypeM Waveform }
             @cell{ I }
             @stackcell3{ #SERDES_JT_SINE_WAVE, #SERDES_JT_TRIANGLE_WAVE, #SERDES_JT_SQUARE_WAVE }
	     @stackcell3{ X, X, X }
	     @stackcell3{  ,  ,   }
	     @stackcell3{ X,  ,   }
	     @stackcell3{  ,  ,   }
	     @stackcell3{ X,  ,   }
	     @stackcell3{  ,  ,   }
          @endrow
        @endtable
        
        @par Description

        Selects the Jitter waveform of the SerDes transmit pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Waveform }
             @cell{ #SERDES_JITTER_WF_TYPE }
             @cell{ The available waveforms are:
                    - #SERDES_JT_SINE_WAVE - Sine Wave jitter
                    - #SERDES_JT_TRIANGLE_WAVE - Triangle Wave jitter
                    - #SERDES_JT_SQUARE_WAVE - Square Wave jitter  }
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
            SERDES.SetJitterWaveform(TxPin1P, SERDES_JT_SINE_WAVE);
        @endcode

        @par See Also

        - GetJitterWaveform() - get the wave shape selection
        */
        static void SetJitterWaveform(const PinML& Pins, const SerdesJitterWFTypeM& Waveform);
        /** See @ref SetJitterWaveform() */
        static void SetJitterWaveform(const PinML& Pins, const SerdesJitterWFTypeM1D& Waveforms);


        /**
        @par Synopsis

           - WaveformTypes = SERDES.GetJitterWaveform(TXPin)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #SerdesJitterWFTypeM1D}
             @cell{ O }
             @stackcell3{ #SERDES_JT_SINE_WAVE, #SERDES_JT_TRIANGLE_WAVE, #SERDES_JT_SQUARE_WAVE }
	     @stackcell3{ X, X, X }
	     @stackcell3{  ,  ,   }
	     @stackcell3{ X,  ,   }
	     @stackcell3{  ,  ,   }
	     @stackcell3{ X,  ,   }
	     @stackcell3{  ,  ,   }
          @endrow
        @endtable
        
        @par Description

           Return the Jitter waveform of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ One of #SERDES_JITTER_WF_TYPE }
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
            SerdesJitterWFTypeM waveformTypeM = SERDES.GetJitterWaveform(TxPin1P);
            SerdesJitterWFTypeM1D waveformTypeM1D = SERDES.GetJitterWaveform(AllPins);
        @endcode

        @par See Also

        - SetJitterWaveform() - select the jitter wave shape
        */
        static SerdesJitterWFTypeM GetJitterWaveform(const PinM& Pin);
        /** See @ref GetJitterWaveform() */
        static SerdesJitterWFTypeM1D GetJitterWaveform(const PinML& Pins);


        /**
        @par Synopsis

           - SERDES.SetRandomJitterAmplitude(TXPins, AmplitudeValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM AmplitudeValue }
             @cell{ I }
             @cell{ Random Jitter Amplitude in UI }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Sets the Random Jitter Amplitude level of the SerDes transmit pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ AmplitudeValue }
             @emptycell
             @cell{ Random Jitter Amplitude level. Acceptable values are 0.0 to 1.0 (representing 0% to 100% of UI). }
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
            SERDES.SetRandomJitterAmplitude(TxPin, 0.45);  // set to 45%
        @endcode

        @par See Also

        - GetRandomJitterAmplitude() - get programmed random jitter
        */
        static void SetRandomJitterAmplitude(const PinML& Pins, const FloatM& AmplitudeValue);
        /** See @ref SetRandomJitterAmplitude() */
        static void SetRandomJitterAmplitude(const PinML& Pins, const FloatM1D& AmplitudeValue);


        /**
        @par Synopsis

           - AmplitudeValues = SERDES.GetRandomJitterAmplitude(TXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ FloatM1D }
             @cell{ O }
             @cell{ Random Jitter Amplitude level of UI }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

           Return the Random Jitter Amplitude level of the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Random Jitter Amplitude level. Possible return values are 0.0 to 1.0 (representing 0% to 100% of UI). }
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
            const FloatM AmplitudeM = SERDES.GetRandomJitterAmplitude(TxPin1P);
            const FloatM1D AmplitudeM1D = SERDES.GetRandomJitterAmplitude(AllTxPins);
        @endcode

        @par See Also

        - SetRandomJitterAmplitude() - set the random jitter
        */
        static FloatM GetRandomJitterAmplitude(const PinM& Pin);
        /** See @ref GetRandomJitterAmplitude() */
        static FloatM1D GetRandomJitterAmplitude(const PinML& Pins);

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Eye Measure
        //-------------------------------------------------------------------------------------------------



        /** @defgroup SERDES_EyeMask Eye Measure
            @{
            @ingroup SERDESAPIs
                    
        @par Eye Measure

        The Eye Measure feature is provided to measure the jitter or eye closure of a DUT
        output (transceiver). The Eye Measurement capability routes the compare errors into
        bins so a pass / fail decision can be made over multiple offsets and levels (shmoo plot). 

        The HSIO contains a mechanism for off-setting the compare
        clock, but first the embedded clock tracking circuit must be frozen. Since low
        frequency jitter can move the DUT center point over time, a mechanism for freezing
        and un-freezing the clock tracking circuit is provided under control instructions.
        This allows the test to be focused on specific portions
        of the Sequence to obtain the eye measurement. The HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments will
        sync and measure on the entire RX pattern.

        The Eye Measure and Test Eye use model is divided in three components: Setup, Execution, and Result processing.

        @par Setup

        Before doing any eye measurement, the user must define the setup for the eye
        measurement using the @ref SetupEyeMeasure() API.

        HSIO supports eye mask testing for 2, 4 or 6 test points, with some test points
        sharing voltage (for example, Vc=Ve and Vd=Vf in a 6-point eye mask) and timing
        values (for example, Tc=Td and Te=Tf in a 6-point eye mask) as identified in
        the following diagram. The selection of which eye mask to use is determined
        by the length of the test point arrays. The HSI1<sub>x</sub> and HSI2<sub>x</sub> support two models,
        Eye %Mask Measure (utilizing the same setup points as HSIO) and Eye Scan using "n"
        number of voltage and time points.

        @image html HSIOEye.jpg "Eye Mask Measure"
        
        @par HSIO Execution

        Once the setup is done for the eye measurement, set the DUT to
        source a valid signal for the duration of the eye measure, such as
        a repeating PRBS. Use the Start() API to either CPU start or
        trigger start the eye measurement sequence. The eye measurement
        test element in the sequence is identified with the EYEMASK
        instruction (See @ref SERDESStructInstr "Instr field").
        Wait for the eye measurement completion by using the
        WaitForSequenceResult() statement. For the HSIO, the amount of
        execution time is directly proportional to the number of test
        points for eye measurement, as it iterates over every test point.
        All pins of the eye mask test must have the same number of test
        points defined.

        On start of a sequence, the sequence will run up to the dataset specifying 
        the microinstruction "EYEMASK ON". The sequence runs the EYEMASK ON element 
        once with unmodified settings to assure a pass. If this does not pass,
        the eye measure for the site is aborted and the count is set to 0xFFFFFFFF.
        
        If the unmodified settings pass, the firmware will then:
        
		-# Program the eye test point (compare amplitude and strobe UI position)
		-# Wait a hardware settling time
		-# Execute the specific EYEMASK ON element
        -# Store the fail statistics
        
        This is repeated for each test point.
 
        @par HSI1<sub>x</sub>/HSI2<sub>x</sub> Execution

        Upon execution the system will perform an RX SYNC operation using unmodified timing
        and level values. If the SYNC operation is successful the system will perform an 
        Eye Scan at 0V. The resultant measurements will be used to center the Eye within
        the diagram (the range of delay points). Once centered all the remaining 
        points provided by the user will be sequenced by system software. The algorithm will
        obtain all delay measurements while holding one level value constant. It will then
        select and program the next voltage point and continue this process until all 
        Eye Scan measurement points are obtained. 

        @par Result processing

        Get the eye measurement result using the following two SERDES APIs.
           - TMResultM @ref ReadEyeMeasureResult (const PinML &Pins);
        This API returns per site pass / fail decision of the last eye measurement.
        The result is a composite of all the pins and their test points, for doing the Test Eye.

           - TMResultM @ref ReadEyeMeasureResult (const PinML &Pins, UnsignedM2D &EyeMeasureFailData);
        This API returns the per-pin fail count for each test point of the eye measurement.
        The first dimension of EyeMeasureFailData is pins and the second dimension is the test point index
        as defined by the SetupEyeMeasure() API, for doing the Test Measure.
        */


        /**
        @par Eye Mask Synopsis
           - SERDES.SetupEyeMeasure (RXPins, TestPointTimeArray, TestPointLevelArray);

        @par Eye Scan Synopsis
           - SERDES.SetupEyeMeasure (RXPins, TimeStartValue, TimeStopValue, NumberOfTimePoints, LevelStartValue, LevelStopValue, NumberOfLevelPoints);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins}
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D TestPointTimeArray }
             @cell{ I }
             @cell{ Array of time values }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D TestPointLevelArray }
             @cell{ I }
             @cell{ Array of voltage levels }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D TimeStartValue }
             @cell{ I }
             @cell{ The start time value of the EyeScan }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D TimeStopValue }
             @cell{ I }
             @cell{ The stop time value of the EyeScan }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM1D NumberOfTimePoints }
             @cell{ I }
             @cell{ The number of time points for the EyeScan }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D LevelStartValue }
             @cell{ I }
             @cell{ The start level value of the EyeScan }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D LevelStopValue }
             @cell{ I }
             @cell{ The stop level value of the EyeScan }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM1D NumberOfLevelPoints }
             @cell{ I }
             @cell{ The number of level points for the EyeScan }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable

        @par Description

        Defines the setup for the @ref SERDES_EyeMask. The interface provides two unique setups, Eye %Mask Test or Eye Scan.

        @par HSIO Setup

	HSIO only supports an Eye %Mask setup. The selection of which eye
        mask to use (2, 4, or 6 point mask) is determined by the length of the
        test point arrays. The driver will issue a fault if an invalid
        setup is detected for its supported eye masks / eye scans. Checks are enforced to
        ensure the size of TestPointTimeArray and TestPointLevelArray are of the
        same length, which must be either 2, 4, or 6 elements.

        @par HSI1<sub>x</sub>/HSI2<sub>x</sub> Setup

	The HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments support either Eye %Mask Test or Eye Scan. The driver
        will recognize the Eye %Mask signature based when either the 2, 4, or 6 point
        array values are used. Conversely additional points can be used for Eye %Mask setups. In
        addition the HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments support an Eye Scan interface by providing the
        start/stop/number-of-point values for both time delay and compare level offset. The 
        execution of an Eye Scan is automatically performed by the Firmware; while the Eye %Mask
        setups are sequenced by system software drivers.

        Once the eye measure setup has been defined, it is used for all subsequent
        eye measure tests for those pins until it is redefined or cleared. The user can
        clear the previously defined setup for the given pins, by passing UTL_VOID for
        both the TestPointTimeArray and TestPointLevelArray arrays.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ TestPointTimeArray }
             @cell{ Array representing the time values for measure test points (X-axis).
                   The time values are specified in percentage of UI (0 to 100%). }
          @endrow
          @startrow
             @cell{ TestPointLevelArray }
             @cell{ Array representing the corresponding voltage level values for measure
                   test points (Y-axis). The compare level values are specified in volts. }
          @endrow
          @startrow
             @cell{ TimeStartValue }
             @cell{ The start time value of the EyeScan }
          @endrow
          @startrow
             @cell{ TimeStopValue }
             @cell{ The stop time value of the EyeScan }
          @endrow
          @startrow
             @cell{ NumberOfTimePoints }
             @cell{ The number of time points for the EyeScan. The time step size will be calculated using (stop - start) / (number of points - 1) }
          @endrow
          @startrow
             @cell{ LevelStartValue }
             @cell{ The start level value of the EyeScan }
          @endrow
          @startrow
             @cell{ LevelStopValue }
             @cell{ The stop level value of the EyeScan }
          @endrow
          @startrow
             @cell{ NumberOfLevelPoints }
             @cell{ The number of level points for the EyeScan. The level step size will be calculated using (stop - start) / (number of points - 1) }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors


        @par Examples

        @code
            double aryT[6]        = { 0.25, 0.75, 0.4,   0.4,  0.6,  0.6 };
            double aryV[6]        = {  0.0,  0.0, 0.4,  -0.4,  0.4, -0.4 };
            FloatM1D testPointsTime = FloatM1D(aryT);
            FloatM1D testPointsVolt = FloatM1D(aryV);
            SERDES.SetupEyeMeasure(serdesRxPins, testPointsTime, testPointsVolt);
        @endcode

        @par See Also

        - ReadEyeMeasureResult() - Get eye measure results.
        - @ref SERDES_EyeMask
        */
        // Eye Measure
        static void SetupEyeMeasure (const PinML& Pins, const FloatM1D& TestPointTimeArray, const FloatM1D& TestPointLevelArray);
        /** @ref SetupEyeMeasure() */
        static void SetupEyeMeasure (const PinML& Pins, const FloatM1D& TimeStartValue, const FloatM1D& TimeStopValue, const UnsignedM1D& NumberOfTimePoints, const FloatM1D& LevelStartValue, const FloatM1D& LevelStopValue, const UnsignedM1D& NumberOfLevelPoints);


        /**
        @par Synopsis

           - Result = SERDES.ReadEyeMeasureResult(RXPins)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ #TMResultM }
             @cell{ O }
             @cell{ Eye measure result }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        This API returns the per-site pass / fail decision of the last @ref SERDES_EyeMask.
        The result is a composite of all the pins and their test points, for doing the Test Eye.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Return per site pass/fail decision of the last @ref SERDES_EyeMask. The result is a composite
                   of all the pins and their test points\, for doing the Test Eye. 
                   If the part of the eye mask measure sequence which uses unmodified settings fails,
                   the eye mask measure for the site aborts, and the count returned for the site is
                   0xFFFFFFFF.  }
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
        @endcode

        @par See Also
        - SetupEyeMeasure() - setup for the eye measurement
        - @ref SERDES_EyeMask
        */

        static TMResultM ReadEyeMeasureResult (const PinML& Pins);


        /**
        @par Synopsis

           - Result = SERDES.ReadEyeMeasureResult(RXPins, EyeMeasureFailData)

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM2D EyeMeasureFailData }
             @cell{ O }
             @cell{ Eye measure result data }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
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
          @endrow
          @startrow
             @cell{ TMResultM }
             @cell{ O }
             @cell{ Eye measure result }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        This API returns per site pass / fail decision of the last @ref SERDES_EyeMask.
        The result is a composite of all the pins and their test points, for doing the Test Eye.
        The per-pin fail count for each test point of the eye measurement are returned in EyeMeasureFailData.
        The first dimension of EyeMeasureFailData is pins and the second dimension is the test point index
        as defined by the SetupEyeMeasure() API, for doing the Test Measure.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ EyeMeasureFailData }
             @cell{ Return per site pass/fail decision of the last @ref SERDES_EyeMask. The result is a composite
                   of all the pins and their test points\, for doing the Test Eye.
                   If the part of the eye mask measure sequence which uses unmodified settings fails,
                   the eye mask measure for the site aborts, and the count returned for the site is
                   0xFFFFFFFF. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Return per site pass/fail decision of the last @ref SERDES_EyeMask. The result is a composite
                   of all the pins and their test points\, for doing the Test Eye. }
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
            UnsignedM2D EyeMeasureFailData(serdesRxPins.GetNumPins(), 6, 0);
            TMResultMresult = SERDES.ReadEyeMeasureResult(serdesRxPins, EyeMeasureFailData);
        @endcode

        @par See Also
        - SetupEyeMeasure() - setup for the eye measurement
        - @ref SERDES_EyeMask
        */

        static TMResultM ReadEyeMeasureResult (const PinML& Pins, UnsignedM2D& EyeMeasureFailData);

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Capture
        //-------------------------------------------------------------------------------------------------



        /** @defgroup SERDES_Capture Capture
            @{
            @ingroup SERDESAPIs

        */

        /**
        @par Synopsis
           - SERDES.SetupBitStreamCapture (RXPins, NumUI);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins}
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedS NumUI }
             @cell{ I }
             @cell{ Number of UI to capture }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable

        @par Description

        BitStreamCapture returns data that was captured by the instrument RX receiver. For the HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments 
        the data is captured upon the start of the RX sequence and is cached by the system until it is read via SERDES.ReadBitStreamCapture() API.
        This API establishes the setup for the RX receiver. The setup will remain active until the user clears the setup via the 
        SERDES.ClearBitStreamCapture() API.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors


        @par Examples

        @code
            UnsignedS NumUI = 64;
            SERDES.SetupBitStreamCapture(RxPins, NumUI);
        @endcode

        @par See Also

        - ReadBitStreamCapture() - reads the Bit Stream Capture data
        - ClearBitStreamCapture() - clears the Bit Stream Capture setup
        */
        static void SetupBitStreamCapture (const PinML& Pins, const UnsignedS& numUI);


        /**
        @par Synopsis

           - SERDES.ReadBitStreamCapture(RXPins, DataArray, SimulatedData);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinM Pin }
             @cell{ I }
             @cell{ SERDES pin }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM1D DataArray }
             @cell{ O }
             @cell{ Array to receive the bitstream capture data }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedM1D SimulatedData }
             @cell{ I }
             @cell{ Array to return when running in the simulator }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        This API returns the result of the Bit Stream Capture of the last RX sequence execution, provided the pin was enabled for Bit Stream Capture.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @par See Also
        - SetupBitStreamCapture() - setup of the Bit Stream Capture
        - ClearBitStreamCapture() - clears the Bit Stream Capture setup
        */

        static void ReadBitStreamCapture (const PinM& Pins, UnsignedM1D& DataArray, const UnsignedM1D& SimulatedData);
        /** See @ref ReadBitStreamCapture() */
        static void ReadBitStreamCapture (const PinML& Pins, UnsignedM2D& DataArray, const UnsignedM2D& SimulatedData);


        /**
        @par Synopsis
           - SERDES.ClearBitStreamCapture (RXPins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins}
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable

        @par Description

        Clears the setup for the Bit Stream Capture.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors


        @par Examples

        @code
            SERDES.ClearBitStreamCapture(RxPins);
        @endcode

        @par See Also

        - SetupBitStreamCapture() - setup the Bit Stream Capture
        - ReadBitStreamCapture() - reads the Bit Stream Capture data
        */
        static void ClearBitStreamCapture (const PinML& Pins);

        /**
        @par Synopsis
           - SERDES.SetupAnalogCapture (RXPins, NumUI, MinVoltage, MaxVoltage, UIOffset);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins}
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedS NumUI }
             @cell{ I }
             @cell{ Number of UI to capture }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatS MinVoltage }
             @cell{ I }
             @cell{ Minimum voltage threshold for the Vod sweep  }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatS MaxVoltage }
             @cell{ I }
             @cell{ Maximum voltage threshold for the Vod sweep  }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ UnsignedS UIOffset }
             @cell{ I }
             @cell{ Offset in terms of UI of the beginning of the expect waveform }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable

        @par Description

        Defines the setup for the Analog capture.

        The Analog Capture feature returns an array of analog voltage points of the waveform as captured by the instrument RX receiver.
        For the HSI1<sub>x</sub> and HSI2<sub>x</sub> instruments the min/max voltage point arguments are used as boundaries for the compare
        threshold (Vod) during the search. The phase delay of the search is automatically established by the instrument and will vary
        depending on the data rate. The actual capture occurs upon the start of the RX sequence and is cached by the system until it is 
        read via SERDES.ReadAnalogCapture() API. This API establishes the setup for the RX receiver. The setup will remain active until
        the user clears the setup via the SERDES.ClearAnalogCapture() API.

        @note
        Analog Capture may take significant time to execute. For example, a PRBS13 may take up to 90 seconds to complete.

        @note
        While Analog Capture is enabled a read of the fail counter (accessible via the @ref ReadCounter() API) will return full 
        count (i.e. 4,294,967,295 or 0xFFFFFFFF).

        @par Context

        Not context dependent.

        @par Restrictions
        The HSI1<sub>x</sub> and HSI2<sub>x</sub> instrument support Analog Capture with patterns up to PRBS13. PRBS patterns greater 
        than 13 will cause an error condition.

        No restrictions apply.

        @par Errors


        @par Examples

        @code
            UnsignedS NumUI(64);
            FloatS MinVoltage(-0.550);
            FloatS MaxVoltage(0.550);
            UnsignedS UIOffset(0);
            SERDES.SetupAnalogCapture(RxPins, NumUI, MinVoltage, MaxVoltage, UIOffset);
        @endcode

        @par See Also

        - ReadAnalogCapture() - reads the Analog Capture data
        - ClearAnalogCapture() - clears the Analog Capture setup
        */
        static void SetupAnalogCapture (const PinML& Pins, const UnsignedS& NumUI, const FloatS &MinVoltage, const FloatS &MaxVoltage, const UnsignedS &UIOffset);


        /**
        @par Synopsis

           - SERDES.ReadAnalogCapture(RXPins, DataArray, SampleInterval, SimulatedData, SimulatedInterval);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinM Pin }
             @cell{ I }
             @cell{ SERDES pin }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D DataArray }
             @cell{ O }
             @cell{ Array to receive the analog voltage values }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM SampleInterval }
             @cell{ O }
             @cell{ Sample interval used during the capture }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D SimulatedData }
             @cell{ I }
             @cell{ Array to return when running in the simulator }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM SimulatedInterval }
             @cell{ I }
             @cell{ Data to return when running in the simulator }
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        This API returns analog voltage values of the last RX sequence execution, provided the pin was enabled for Analog Capture.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples

        @code
        @endcode

        @par See Also
        - SetupAnalogCapture() - setup of the Analog Capture
        - ClearAnalogCapture() - clears the Analog Capture setup

        */

        static void ReadAnalogCapture (const PinM& Pins, FloatM1D& DataArray, FloatM& SampleInterval, const FloatM1D& SimulatedData, const FloatM& SimulatatedInterval);
        /** See @ref ReadAnalogCapture() */
        static void ReadAnalogCapture (const PinML& Pins, FloatM2D& DataArray, FloatM1D& SampleInterval, const FloatM2D& SimulatedData, const FloatM1D& SimulatedInterval);


        /**
        @par Synopsis
           - SERDES.ClearAnalogCapture (RXPins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Description }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SerDes Pins}
             @emptycell
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
          @endrow
        @endtable

        @par Description

        Clears the setup for the Analog Capture.

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        @par Examples

        @code
            SERDES.ClearAnalogCapture(RxPins);
        @endcode

        @par See Also

        - SetupAnalogCapture() - setup of the Analog Capture
        - ReadAnalogCapture() - reads the Analog Capture data
        */
        static void ClearAnalogCapture (const PinML& Pins);


        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Timing Offsets
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_Offsets Timing Offsets
            @{
            @ingroup SERDESAPIs
        */


        /**
        @par Synopsis

           - SERDES.SetDriveOffset(Pins, Value);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM1D Value }
             @cell{ I }
             @cell{ The drive offset value }
             @emptycell
             @emptycell
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Sets the drive offset value in respect to other lanes. The default value is 0ps.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Value }
             @cell{ The drive offset value. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par See Also

        - GetDriveOffset() - Returns the drive offset value

        */
        static void SetDriveOffset(const PinML &pins, const FloatM &value);
        /** See @ref SetDriveOffset() */
        static void SetDriveOffset(const PinML &pins, const FloatM1D &value);


        /**
        @par Synopsis

           - Value = SERDES.GetDriveOffset(Pins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @emptycell
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D Value }
             @cell{ O }
             @cell{ The drive offset value }
             @emptycell
             @emptycell
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

           Gets the drive offset value in respect to other lanes.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Value }
             @cell{ The drive offset value. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par See Also

        - SetDriveOffset() - Sets the drive offset value in respect to other lanes.

        */
        static FloatM GetDriveOffset (const PinM &pins);
        /** See @ref GetDriveOffset() */
        static FloatM1D GetDriveOffset (const PinML &pins);


/// @cond DoNotProcess
        /**
        @par Synopsis

           - SERDES.SetCompareOffset(Pins, Value);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM1D Value }
             @cell{ I }
             @cell{ The compare offset value }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        
        @par Description

        Sets the compare offset value in respect to other lanes. The default value is 0ps.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Value }
             @cell{ The compare offset value. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par See Also

        - GetCompareOffset() - Returns the compare offset value

        */
        static void SetCompareOffset(const PinML &pins, const FloatM &value);
        /** See @ref SetCompareOffset() */
        static void SetCompareOffset(const PinML &pins, const FloatM1D &value);


        /**
        @par Synopsis

           - Value = SERDES.GetCompareOffset(Pins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatM1D Value }
             @cell{ O }
             @cell{ The compare offset value }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        
        @par Description

           Gets the compare offset value in respect to other lanes.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Value }
             @cell{ The compare offset value. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par See Also

        - SetCompareOffset() - Sets the compare offset value in respect to other lanes.

        */
        static FloatM GetCompareOffset (const PinM &pins);
        /** See @ref GetCompareOffset() */
        static FloatM1D GetCompareOffset (const PinML &pins);
/// @endcond

        /** @} */


        //-------------------------------------------------------------------------------------------------
        //  Constraints
        //-------------------------------------------------------------------------------------------------

        /** @defgroup SERDES_Constraints Constraints
            @{
            @ingroup SERDESAPIs
        */


        /**
        @par Synopsis

           - SERDES.GetConstraints(Pins, Property, MaxConstraint, MinConstraint);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #SERDES_CONSTR Property }
             @cell{ I }
             @cell{ One of #SERDES_CONSTR }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ IntS1D, UnsignedS1D, or FloatS1D MaxConstraint }
             @cell{ O }
             @cell{ Maximum allowed setting for the Property }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ IntS1D, UnsignedS1D, or FloatS1D MinConstraint }
             @cell{ O }
             @cell{ Minimum allowed setting for the Property }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

           Return the Constraints for the SerDes pin.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
          @endrow
          @startrow
             @cell{ Property }
             @cell{ One of #SERDES_CONSTR }
          @endrow
          @startrow
             @cell{ MaxConstraint }
             @cell{ Maximum allowed setting for the Property }
          @endrow
          @startrow
             @cell{ MinConstraint }
             @cell{ Minimum allowed setting for the Property }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        */
        static void GetConstraints(const PinM& Pin, SERDES_CONSTR Property, IntS& MaxConstraint, IntS& MinConstraint);
        /** See @ref GetConstraints() */
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, IntS& MaxConstraint, IntS& MinConstraint);
        /** See @ref GetConstraints() */
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, IntS1D& MaxConstraint, IntS1D& MinConstraint);

        /** See @ref GetConstraints() */
        static void GetConstraints(const PinM& Pin, SERDES_CONSTR Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint);
        /** See @ref GetConstraints() */
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint);
        /** See @ref GetConstraints() */
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint);

        /** See @ref GetConstraints() */
        static void GetConstraints(const PinM& Pin, SERDES_CONSTR Property, FloatS& MaxConstraint, FloatS& MinConstraint);
        /** See @ref GetConstraints() */
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, FloatS& MaxConstraint, FloatS& MinConstraint);
        /** See @ref GetConstraints() */
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint);

        /** @} */



        //-------------------------------------------------------------------------------------------------
        //  Initialize
        //-------------------------------------------------------------------------------------------------

        /** @addtogroup SERDES_Init
            @{
            @ingroup SERDESAPIs
        */


        /**
        @par Synopsis

           - SERDES.Initialize(Pins);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderHSIO_TX
             @stackheaderHSIO_RX
             @stackheaderHSI1x_TX
             @stackheaderHSI1x_RX
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ SERDES pins }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        
        @par Description

        The HSIO automatically goes into an initialize state when the program is loaded,
        at the end of test for each program run, or this statement is called. In this initialize state:
        - The TX %Pattern Sequencer is programmed to OOB mode.
        - The DUT relay is opened to AC coupled
        - The PPMU is set to force Vref on the 8mA range, connected to the DUT through a 1KOhm FET.

        The HSI1<sub>x</sub> and HSI2<sub>x</sub> automatically goes into an initialize state when the program is loaded or this statement is called.
        In this initialize state:
        - Vswing is programmed to 20mV.
        - Vcom is programmed to 650mV.
        - Vod is programmed to 0.0V.
        - Emphasis PRE TAP is programmed to 0.0.
        - Emphasis POST TAP1 is programmed to 0.0.
        - Emphasis POST TAP2 is programmed to 0.0.
        - Equalization is programmed to 0.0.  DC Gain is programmed to 1.0.
        - Jitter Mode is programmed to #SERDES_JT_MODE_OFF.
        - Jitter Amplitude is programmed to 0.0.
        - Jitter Frequency is programmed to 100Hz.
        - Random Jitter Amplitude is programmed to 0.0.
        - Connect State is programmed to #CONNECT_OFF.
        - Drive Mode is programmed to #SERDES_DRV_MODE_PAT.
        - Compare Mode is programmed to #SERDES_CMP_MODE_PATTERN.
        - Common Mode is programmed to #SERDES_COM_MODE_OFF.
        
        Additionally, the HSI2<sub>x</sub> initialization state includes:
        - Instrument mode is programmed to "HSI2:EXT_PIN:DIFF". 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups\, or a combination of pins and pin groups\, of the applicable tester resources.}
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
            SERDES.Initialize(allSerDesPins);
        @endcode
        */

        static void Initialize(const PinML& pins);

        /** @} */
      /** @} */


        UTL_SERDES();
        ~UTL_SERDES();

        static TMResultM CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile);

    }; // class UTL_SERDES

    extern UTL_SERDES SERDES;       /**< Instantiated class for the @ref SERDESAPIs "SERDES.*" API calls */

} // namespace UTL

//-------------------------------------------------------------------------------------------------

#endif // #ifndef SERDES_APPS_DRIVER_H
