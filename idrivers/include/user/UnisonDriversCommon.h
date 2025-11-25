////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation  2008-2018
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      VIEnums.h
// Created:     Jan 11, 2008
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/01/11       Initial implementation by aday
//
////////////////////////////////////////////////////////////////////////////////

#ifndef  UNISON_DRIVERS_COMMON_H
#define UNISON_DRIVERS_COMMON_H

#include "UnisonRFCommon.h"
#include "UTLRFUserCal.h"
//#include <dev/UTLRFUserCal.h>
//#include "../dev/UTLSyncManager.h"


// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// STRUCT DECLARATIONS ***********************************************************

// ENUM DECLARATIONS ***********************************************************

// UTL NAMESPACE

namespace UTL
{
/** @file
@brief Defines @ref Driver_Enums "Driver API Support Enums" and
@ref ERR_Enums "Error Support Enums" */
/** @defgroup Driver_Enums Driver API Support Enums
@{
@ingroup Drivers
    @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS, EnumM, EnumM1D, and EnumS1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #DIGITAL_LOAD_MODE values to the my_mode argument.

    @code
IntS MyRoutine(DigitalLoadModeM my_mode)
{
    
    @endcode
*/
    enum VI_CONNECT_SEQUENCE
    {
        VI_MAKE_BEFORE_BREAK,      ///< Connect the VI resource before
                                   ///< disconnecting the functional one.

        VI_BREAK_BEFORE_MAKE,      ///< Disconnecting the functional resource
                                   ///< before connecting the VI.

        VI_NO_BREAK,               ///< Don't touch the functional resource.

        // The following 4 items are used for the DCTest.Measure() test time improvement (SPR 168892)
        VI_CONNECT_BEFORE,         ///< Connect the VI resource before making the measurement.

        VI_DISCONNECT_AFTER,       ///< Disconnecting the VI resource after making the measurement.

        VI_CONNECT_AND_DISCONNECT, ///< Connect the VI resource before making the measurement
                                   ///< and disconnect the VI resource after making the measurement.

        VI_NO_CONNECT,             ///< Don't touch the connection.
    };

    enum VI_FORCE_TYPE
    {
        VI_FORCE_V,                ///< Force voltage
        VI_FORCE_I,                ///< Force current
        VI_FORCE_R                 ///< Force resistive load
    };


    enum VI_FORCE_CONTROL
    {
        VI_FORCE_APPLY,           ///<will gate off, connect, force and gate on      
        VI_FORCE_REMOVE,          ///<will gate off, force and disconnect     
		VI_FORCE_CONNECT,		  ///<will connect and force				   
		VI_FORCE_ENABLE,		  ///<will force and gate on
		VI_FORCE_DISABLE		  ///<will gate off and force
    };



    enum VI_MEASURE_TYPE
    {
        VI_MEASURE_UNDEFINED,      ///< No measurement has been taken yet.
        VI_MEASURE_I,              ///< Measure current.
        VI_MEASURE_V,              ///< Measure voltage.
        VI_MEASURE_VDIFF,          ///< Measure differential voltage.
        VI_MEASURE_V_I,            ///< Measure voltage and current.
        VI_MEASURE_RAIL_MAX,       ///< Measure high rail voltage.
        VI_MEASURE_RAIL_MIN,       ///< Measure high low voltage.
        VI_MEASURE_MS_HS,          ///< Measure MS-HS difference.
        VI_MEASURE_MS_LS,          ///< Measure MS-LS difference.
        VI_MEASURE_VCHARGE,        ///< Measure charge voltage.
        VI_MEASURE_GROUND,         ///< Measure ground voltage.
        VI_MEASURE_THEVENIN,       ///< Measure thevenin equivalent voltage.
        VI_MEASURE_MS_DIFF,        ///< Measure HS-LS difference.
        VI_MEASURE_V_SEQUENTIAL_CONTINUITY,  ///< Sequentially connect the selected pins to Continuity DAC and perform a measurement and return the pin to prior state.
        VI_MEASURE_V_SEQUENTIAL_LEAKAGE, ///< Sequentially connect the selected pin to leakage DAC and perform a measurement and return the pin to prior state.
        VI_MEASURE_I_VDIFF         ///< Measure current and differential voltage.
    };
    enum VI_FORCE_MEASURE_TYPE
    {
        VI_FORCE_V_MEASURE_I,      ///< FVMI mode
        VI_FORCE_I_MEASURE_V,      ///< FIMV mode
        VI_FORCE_V_MEASURE_V,      ///< FVMV mode
        VI_FORCE_I_MEASURE_I       ///< FIMI mode
    };

    enum VI_TRANSIENT_STATUS
    {
    	VI_TRANSIENT_TRIP_HIGH,    ///< Transient detection on high boundary
    	VI_TRANSIENT_TRIP_LOW,     ///< Transient detection on low boundary
    	VI_TRANSIENT_TRIP_BOTH,    ///< Transient detection on both boundaries
    	VI_TRANSIENT_TRIP_NONE,    ///< Transient detection disabled
    };


    enum DIGITAL_EDGE_EVENT
    {
        DIGITAL_EDGE_NO_ACTION,    ///< No action on edge.
        DIGITAL_EDGE_DRV_DATA,     ///< Drive to data.
        DIGITAL_EDGE_DRV_DATANOT,  ///< Drive to invert of data.
        DIGITAL_EDGE_DRV_LOW,      ///< Drive low.
        DIGITAL_EDGE_DRV_HIGH,     ///< Drive high.
        DIGITAL_EDGE_DRV_PREVIOUS, ///< Drive to previous state.
        DIGITAL_EDGE_DRV_LOW_IF0,  ///< Drive low if data is zero. Not supported on DPIN96.
        DIGITAL_EDGE_DRV_HIGH_IF1, ///< Drive high if data is one. Not supported on DPIN96.
        DIGITAL_EDGE_STB_DATA,     ///< Edge strobe data.
        DIGITAL_EDGE_STB_DATA_H,   ///< Edge strobe data, hold calibration. Not supported on DPIN96.
        DIGITAL_EDGE_STB_LOW,      ///< Edge strobe low.
        DIGITAL_EDGE_STB_LOW_H,    ///< Edge strobe low, hold calibration. Not supported on DPIN96.
        DIGITAL_EDGE_STB_HIGH,     ///< Edge strobe high.
        DIGITAL_EDGE_STB_HIGH_H,   ///< Edge strobe high, hold calibration. Not supported on DPIN96.
        DIGITAL_EDGE_STB_LOW_IF0,  ///< Edge strobe low if zero. Not supported on DPIN96.
        DIGITAL_EDGE_STB_HIGH_IF1, ///< Edge strobe high if one. Not supported on DPIN96.
        DIGITAL_EDGE_STB_FLOAT,    ///< Edge strobe float.
        DIGITAL_EDGE_STB_VALID,    ///< Edge strobe valid.
        DIGITAL_EDGE_STB_DPRO,     ///< Edge strobe to capture. Not supported on DPIN96.
        DIGITAL_EDGE_WIN_DATA,     ///< Open window data.
        DIGITAL_EDGE_WIN_LOW,      ///< Open window low. Not supported on DPIN96.
        DIGITAL_EDGE_WIN_HIGH,     ///< Open window high. Not supported on DPIN96.
        DIGITAL_EDGE_WIN_FLOAT,    ///< Open window float. Not supported on DPIN96.
        DIGITAL_EDGE_WIN_VALID,    ///< Open window valid. Not supported on DPIN96.
        DIGITAL_EDGE_WIN_DPRO,     ///< Open window to capture. Not supported on DPIN96.
        DIGITAL_EDGE_WIN_CLOSE,    ///< Close window.
	DIGITAL_EDGE_DRV_OFF       ///< Drive off (inhibit)
    };

    enum DIGITAL_LOAD_MODE
    {
        DIGITAL_LD_MODE_OFF,         ///< No form of termination enabled
        DIGITAL_LD_MODE_ACTIVE_LOAD, ///< Active load under pattern control, on when driver is off, off when driver is on
        DIGITAL_LD_MODE_VTT,         ///< 50 Ohm Voltage termination to Vref, on when driver is off, off when driver is on.
        DIGITAL_LD_MODE_HVTT,        ///< 50 Ohm High voltage termination to Vref, on when driver is off, off when driver is on.
        DIGITAL_LD_MODE_RLOAD,       ///< Programmable resistive load to Vref under pattern control, on when driver is off, off when driver is on
        DIGITAL_LD_MODE_CLOAD,       ///< Programmable capacitive load
        DIGITAL_LD_MODE_RCLOAD       ///< Programmable resistive and capacitive load
    };

    enum CONNECT_METHOD
    {
      CONNECT_REPLACE,      ///< The existing connection is replaced with the new one.
      CONNECT_ADD           ///< The existing connection remains, the 
                            ///< new connection is made in addition
    };

    /** @} */
    /** @defgroup ERR_Enums Error Support Enums
    @{
    @ingroup ERRAPIs
    @par Error Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of error codes and error severities.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #ERR_CODE values to the my_code argument.

    @code
IntS MyRoutine(ErrCodeS my_code)
{
    
    @endcode
    */
    enum ERR_CODE           /// enum of Error categories
    {
       /// Error handling failure - fatal
       ERR_RECURSIVE_ERROR_HANDLER,

       /// Internal error - fatal.  An internal error has been detected by system
       /// software.
       ERR_INTERNAL,

       /// Generic advisory.  Can be used to pass a generic advisory message.
       ERR_GENERIC_ADVISORY,

       /// Generic warning.  Can be used to pass a generic warning message.
       ERR_GENERIC_WARNING,

       /// Generic critical error. Can be used to report a generic critical error
       /// and terminate the user program.
       ERR_GENERIC_CRITICAL,

       /// This has a warning type of critical
       /// severity in Unison. It is intended for errors originating from
       /// Steptech legacy drivers and infrastructure. 
       ERR_XLEGACY_CRITICAL,

       /// Generic yes/no dialog.
       ERR_GENERIC_YES_NO_DIALOG,

       /// Invalid pin - critical. An invalid pin has been passed to a driver,
       /// BIF, or object access statement. The statement does not support this 
       /// type of pin.
       ERR_INVALID_PIN,

       /// Invalid site - critical. Attempt to operate on a driver, BIF, object,
       /// or a structured variable with an invalid site.
       ERR_INVALID_SITE,

       /// Invalid parameter - critical. The user has passed a value to a driver,
       /// BIF, or object access statement which is not supported.
       ERR_INVALID_PARAMETER,

       /// Invalid object - critical. A method was called on an invalid object. 
       ERR_INVALID_OBJECT,

       /// Called out of context - critical. A driver, BIF, or object access
       /// statement was called out of context.
       ERR_INVALID_CONTEXT,

       /// Name already in use - critical. Attempt to create a new object with a
       /// name that is already in  use or reserved. 
       ERR_INVALID_NAME,

       /// Invalid setup - critical. For example, no valid DCTest setup has been
       /// found in the current context.
       ERR_INVALID_SETUP,

       /// Parameter out of range - critical. The user has passed a value that is
       /// out of range for the given instrument, object or BIF. 
       ERR_PARAMETER_OUT_OF_RANGE,

       /// Object not found - critical.  Attempt to get an object that was not
       /// found.
       ERR_OBJECT_NOT_FOUND,

       /// Object does not match specified type - critical. Attempt to Get an
       /// object by name using an object of a different type.
       ERR_TYPE_MISMATCH,

       /// Change of type - critical. Attempt to change type or configuration of
       /// a variable with protected type or configuration.
       ERR_TYPE_CHANGE,

       /// Attempt to delete a protected object - critical. Attempt to delete an
       /// object.
       ERR_DELETE_NOT_ALLOWED,

       /// Change of protected object - critical. Attempt to change an object
       /// that is owned by Unison.
       ERR_CHANGE_NOT_ALLOWED,

       /// Resource unavailable - critical. For example, DCTest or CPMU methods
       /// requiring a CPMU resource cannot be executed, because the resource is
       /// unavailable or allocated at the Adapter Board.
       ERR_RESOURCE_UNAVAILABLE,

       /// An attempt is made to read or write insufficient data.
       ERR_INSUFFICIENT_DATA,

       /// A critical code for insufficient memory (e.g. instrument memory). 
       ERR_INSUFFICIENT_CRITICAL_MEMORY,

       /// A fatal code for insufficient memory (e.g. workstation memory). 
       ERR_INSUFFICIENT_FATAL_MEMORY,

       /// Generic OK dialog.
       ERR_GENERIC_OK_DIALOG
    };

    enum ERR_SEVERITY     /// enum of Error severity levels
    {
       ERR_FATAL,         ///< A fatal error causing a hard reset.
       ERR_CRITICAL,      ///< A critical error causing program termination.
       ERR_WARNING,       ///< A warning not causing program termination.
       ERR_ADVISORY,      ///< An advisory.
       ERR_DIALOG_YES_NO, ///< A yes/no dialog.
       ERR_DIALOG_OK      ///< An OK dialog.
    };

    /** @} */

       /** @addtogroup Driver_Enums
       @{
       @ingroup Drivers
       */
       // this enum has order dependent. digital levels, VI levels and timing
       // should be defined in each section. each section has the start and stop.
       // this is used to decide which physical driver to be involved.
       enum PARAMS_ENUM {
           ///< Levels
           DIG_LEVELS_BEGIN,
           DIG_VIL = DIG_LEVELS_BEGIN,
           DIG_VIH,
           DIG_VOL,
           DIG_VOH,
           DIG_IOL,
           DIG_IOH,
           DIG_VREF,
           DIG_RLV,
           DIG_CLAMP_HI,
           DIG_CLAMP_LO,
           DIG_DELAY,
           DIG_LEVELS_END = DIG_DELAY, 
       
		   VI_POWER_SEQ_LEVELS_BEGIN, 	
           VI_POWER_SEQ_VCC = VI_POWER_SEQ_LEVELS_BEGIN,
           VI_POWER_SEQ_STEP_VALUE,
           VI_POWER_SEQ_STEP_DELAY,
           VI_POWER_SEQ_TRIGGER,
		   VI_POWER_SEQ_LEVELS_END = VI_POWER_SEQ_TRIGGER, 	
           VI_POWER_SEQ_DUMMY_TRIGGER,

           VI_LEVELS_BEGIN,
           VI_POWER_VCC = VI_LEVELS_BEGIN,

           VI_DCREF_FORCE_V,
           VI_DCREF_FORCE_I,
           VI_DCREF_FORCE_RANGE,
           VI_DCREF_MEAS_RANGE,
           VI_DCREF_CLAMP_HI,
           VI_DCREF_CLAMP_LO,

           VI_PT_COMP,
           VI_PT_TIME_CONST,
           VI_PT_GAIN,
           VI_PT_RESERVED,
           VI_LEVELS_END = VI_PT_RESERVED,

		   VI_DCTEST_BEGIN,	
           VI_DCTEST_CLEAR_CACHE = VI_DCTEST_BEGIN,
           VI_DCTEST_FORCE_V,
           VI_DCTEST_FORCE_I,
           VI_DCTEST_FORCE_RANGE,
           VI_DCTEST_MEASURE_RANGE_V,
           VI_DCTEST_MEASURE_RANGE_I,
           VI_DCTEST_CLAMP_HI,
           VI_DCTEST_CLAMP_LO,
           VI_DCTEST_LIMIT_HI,
           VI_DCTEST_LIMIT_LO,
           VI_DCTEST_END = VI_DCTEST_LIMIT_LO,

          ///<Timing
           DIG_TG1,
           DIG_TIMING_START = DIG_TG1,
           DIG_TG2,
           DIG_TG3,
           DIG_TG4,
           DIG_PERIOD,
           DIG_TIMING_END = DIG_PERIOD,

           // Serdes levels
           SERDES_LEVELS_BEGIN,
           SERDES_VSWING = SERDES_LEVELS_BEGIN,
           SERDES_VIL,
           SERDES_VIH,
           SERDES_VOB,
           SERDES_VCOM,
           SERDES_EMPHASIS,
           SERDES_VOD,
           SERDES_VREF,
           SERDES_EQUALIZATION,
           SERDES_LEVELS_END = SERDES_EQUALIZATION,

           NUM_PARAM
     };
       //
    
    enum DIGITAL_FLAG
    {
        DIGITAL_FLAG_CPU,          ///< CPU flag
        DIGITAL_FLAG_FAIL,         ///< Fail flag
        DIGITAL_FLAG_GF,           ///< Global flag
        DIGITAL_FLAG_F1,           ///< F1 flag
        DIGITAL_FLAG_F2,           ///< F2 flag
        DIGITAL_FLAG_F3,           ///< F3 flag
        DIGITAL_FLAG_TA0,          ///< TA0 flag (DDP)
        DIGITAL_FLAG_TA1,          ///< TA0 flag (DDP)
        DIGITAL_FLAG_USEQ_F1,      ///< Microsequencer F1 flag
        DIGITAL_FLAG_USEQ_F2,      ///< Microsequencer F2 flag
        DIGITAL_FLAG_USEQ_F3       ///< Microsequencer F3 flag
    };

    //--------------------------------------------------------------------------
    // Temporary for now

    typedef EnumS<VI_CONNECT_SEQUENCE>      VIConnectSequenceS;
    typedef EnumM<VI_CONNECT_SEQUENCE>      VIConnectSequenceM;
    typedef EnumS1D<VI_CONNECT_SEQUENCE>    VIConnectSequenceS1D;
    typedef EnumM1D<VI_CONNECT_SEQUENCE>    VIConnectSequenceM1D;

    typedef EnumS<VI_FORCE_TYPE>            VIForceTypeS;
    typedef EnumM<VI_FORCE_TYPE>            VIForceTypeM;
    typedef EnumS1D<VI_FORCE_TYPE>          VIForceTypeS1D;
    typedef EnumM1D<VI_FORCE_TYPE>          VIForceTypeM1D;

    typedef EnumS<VI_MEASURE_TYPE>          VIMeasureTypeS;
    typedef EnumM<VI_MEASURE_TYPE>          VIMeasureTypeM;
    typedef EnumS1D<VI_MEASURE_TYPE>        VIMeasureTypeS1D;
    typedef EnumM1D<VI_MEASURE_TYPE>        VIMeasureTypeM1D;

    typedef EnumS<VI_FORCE_MEASURE_TYPE>    VIForceMeasureTypeS;
    typedef EnumM<VI_FORCE_MEASURE_TYPE>    VIForceMeasureTypeM;
    typedef EnumS1D<VI_FORCE_MEASURE_TYPE>  VIForceMeasureTypeS1D;
    typedef EnumM1D<VI_FORCE_MEASURE_TYPE>  VIForceMeasureTypeM1D;

    typedef EnumS<VI_TRANSIENT_STATUS>      VITransientStatusS;
    typedef EnumM<VI_TRANSIENT_STATUS>      VITransientStatusM;
    typedef EnumM1D<VI_TRANSIENT_STATUS>    VITransientStatusM1D;


    typedef EnumS<DIGITAL_EDGE_EVENT>        DigitalEdgeEventS;
    typedef EnumM<DIGITAL_EDGE_EVENT>        DigitalEdgeEventM;
    typedef EnumS1D<DIGITAL_EDGE_EVENT>      DigitalEdgeEventS1D;
    typedef EnumM1D<DIGITAL_EDGE_EVENT>      DigitalEdgeEventM1D;

    typedef EnumS<DIGITAL_LOAD_MODE>         DigitalLoadModeS;
    typedef EnumM<DIGITAL_LOAD_MODE>         DigitalLoadModeM;
    typedef EnumM1D<DIGITAL_LOAD_MODE>       DigitalLoadModeM1D;

    typedef EnumS<VI_FORCE_CONTROL>          VIForceControlS;
    typedef EnumM<VI_FORCE_CONTROL>          VIForceControlM;
    typedef EnumS1D<VI_FORCE_CONTROL>        VIForceControlS1D;
    typedef EnumM1D<VI_FORCE_CONTROL>        VIForceControlM1D;
    /** @} */

    /** @addtogroup ERR_Enums Error Support Enums
    @{
    @ingroup ERRAPIs
    */
    typedef EnumS<ERR_CODE> ErrCodeS;    
    typedef EnumS<ERR_SEVERITY> ErrSeverityS;
    /** @} */

    /** @addtogroup Driver_Enums
    @{
    @ingroup Drivers
    */
    typedef EnumS<CONNECT_METHOD>           ConnectMethodS;
    typedef EnumM<CONNECT_METHOD>           ConnectMethodM;
    typedef EnumM1D<CONNECT_METHOD>         ConnectMethodM1D;

    typedef EnumS<DIGITAL_FLAG>              DigitalFlagS;
  /** @} */


} // UTL namespace

//#include "dev/UTLRFCalObject.h"

//------------------------------------------------------------------------------

#endif // UNISON_DRIVERS_COMMON_H
