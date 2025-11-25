#pragma once

///////////////////////////////////////////////////////
//
//      DMM APPS DRIVER
//
///////////////////////////////////////////////////////

#include "EnumVars.h"
#include "GlobalEnums.h"
#include "FloatVars.h"

namespace UTL
{

/** @defgroup DMMAPIs Digital Multimeter
@{
@ingroup Drivers
@} */
/** @file
@brief Defines @ref DMMAPIs "DMM.*", driver API calls.
*/
/** @defgroup DMM_Enums DMM Support Enums
@{
@ingroup DMMAPIs
    @details
    @par DMM Support Enums

    These measurement types are supported on the meters and systems as shown.
        
    @starttable
        @startrow
          @header{Mode}
          @header{34401A}
          @header{3458A}
          @header{URV5}
          @emptycell
          @header{X-Series}
          @header{Diamond<sub>x</sub>}      
        @endrow
        @startrow
          @cell{#DMM_MODE_MEASURE_V}
          @cell{X}
          @cell{X}
          @emptycell
          @emptycell
          @cell{X}
          @cell{X}
        @endrow
        @startrow
          @cell{#DMM_MODE_MEASURE_I}
          @cell{X}
          @cell{X}
          @emptycell
          @emptycell
          @cell{X}
          @emptycell
        @endrow
        @startrow
          @cell{#DMM_MODE_MEASURE_R2W}
          @cell{X}
          @cell{X}
          @emptycell
          @emptycell
          @cell{X}
          @emptycell
        @endrow
        @startrow
          @cell{#DMM_MODE_MEASURE_R4W}
          @cell{X}
          @cell{X}
          @emptycell
          @emptycell
          @cell{X}
          @emptycell
        @endrow
        @startrow
          @cell{#DMM_MODE_MEASURE_POWER}
          @emptycell
          @emptycell
          @cell{X}
          @emptycell
          @cell{X}
          @emptycell
        @endrow
        @startrow
          @cell{#DMM_DISCONNECTED}
          @cell{X}
          @cell{X}
          @cell{X}
          @emptycell
          @cell{X}
          @cell{X}
        @endrow
      @endtable
*/
enum DMM_MEASURE_MODE
{
	DMM_MODE_MEASURE_V,		///< Measure voltage
	DMM_MODE_MEASURE_I,		///< Measure current
	DMM_MODE_MEASURE_R2W,	///< Measure resistance, 2-wire
	DMM_MODE_MEASURE_R4W,	///< Measure resistance, 4-wire
	DMM_MODE_MEASURE_POWER,	///< Measure power
	DMM_DISCONNECTED		///< The DMM is disconnected
};
typedef EnumS<DMM_MEASURE_MODE> DMMMeasureModeS;
typedef EnumM<DMM_MEASURE_MODE> DMMMeasureModeM;
typedef EnumM1D<DMM_MEASURE_MODE> DMMMeasureModeM1D;
/** @} */


/** @brief Class for @ref DMMAPIs "DMM.*" driver API calls */
class UTL_DMM
{
/** @addtogroup DMMAPIs
@{
@ingroup Drivers
    This section includes routines to control system multimeters.

    X-series systems use the following meters:
    - GPIB-controlled Agilent 34401A meter for system calibration
    - GPIB-controlled Agilent 34461A meter for system calibration
    - USB-controlled Agilent 34461A meter for system calibration
    - GPIB-controlled R&amp;S URV5 meter for RF calibration
    - USB-controlled R&amp;S NRP power meter embedded in the RFAutocal loadboard
    - GPIB-controlled Agilent 3458A meter for the calibration of the DCTM instrument

    The Diamond<sub>X</sub> systems use the following meters:
    - RS232-controlled Agilent DC34401A meter for system calibration
    - GPIB-controlled Agilent 34461A meter for system calibration
    - USB-controlled Agilent 34461A meter for system calibration
    - GPIB-controlled Agilent 3458A meter for system calibration
    
    The DxV systems use the following meter:
    - USB-controlled Agilent 34461A meter for system calibration

    The Agilent 34401A, 34461A  or 3458A meter is supported with specific system
    APIs in Unison. These meters can be connected to the DUT site for all tester
    types.
    
    On Diamond<sub>X</sub> systems the meter can be connected to
    the DUT site for 2-wire voltage measurements only. The meter connections
    are to SDU pins labeled SDUCAL_MH and SDUCAL_ML.
    
    @note The connection between the Diamond<sub>X</sub> test system and the 
    meter includes a 100 Ohm protection resistor on each line. Keep 
    this in mind when attempting to perform measurements at the loadboard.

    The URV5 meter is supported with system APIs on the X-series testers only.

    User APIs for the NRP power meter are provided as part of the RF
    syntax. The Agilent 3458A meter can be controlled with the generic syntax
    described in the GPIB section of this manual.

    To be able to distinguish between different meters, all APIs are pin-based
    and the following tester resource types are provided for pin maps.
            
    - <b>Slot[208-214].DMM_1</b> - There can be only one such resource (DMM_1) at this time
      and it can be defined as shared in the Adapter Board object using the
      Resource or Analog pin types.
    - <b>DMM34461A</b> - There can be only one such resource (DMM34461A1) at this time
      and it can be defined as shared in the Adapter Board object using the
      Resource or Analog pin types.
    - <b>DMMURV5</b> - There can be only one such resource (DMMURV5_1) at this time
      and it can be defined as shared in the Adapter Board object using the
    Resource or Analog pin types. 
*/
/** @defgroup DMM_Commands DMM Commands
@{
@ingroup DMMAPIs
*/
public:
    /**
    @par Synopsis

    - DMM.Initialize(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Meter pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement initializes the meter. The meter should be
    initialized before attempting to perform measurements. 

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.
        
    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples
    @code
DMM.Initialize(MyDMMPin);
    @endcode

    @par See Also

    - Measure() - performs a DMM measurement
    */
	static void Initialize(const PinM &Pin);

    /**
    @par Synopsis

    - DMM.SetMeasureMode(Pin, Mode);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin  }
        @cell{ I }
        @cell{ DMM pin }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DMMMeasureModeS Mode }
        @cell{ I }
        @stackcell6{ #DMM_MODE_MEASURE_V, #DMM_MODE_MEASURE_I, #DMM_MODE_MEASURE_R2W,
                #DMM_MODE_MEASURE_R4W, #DMM_MODE_MEASURE_POWER, #DMM_DISCONNECTED }
        @stackcell6{ X,X, , , ,X}
        @stackcell6{ X,X, , , ,X}
        @stackcell6{ X,X, , , ,X}
        @stackcell5{  , , , ,X}
      @endrow
    @endtable

    @par Description

    This statement sets the measure mode for the DMM. It is reserved for future
    support of DMMs that are exposed directly to the DUT site (e.g. DCTM DMM)
    and do not require a connect statement. The measurement mode for the
    system DMMs is specified in the SYS.Connect() statement.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ A DMM pin. }
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Measure mode:
                - #DMM_MODE_MEASURE_V - voltage measurement
                - #DMM_MODE_MEASURE_I - current measurement
                - #DMM_DISCONNECTED - the DVM is not connected. This 
                  is the default connection state.
        @endcell
      @endrow
    @endtable

    @par Context
    - This statement is not valid during sequence recording.
    - In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    None

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples
    @code
DMM.Initialize(MyDMMPin);
DMM.SetMeasureMode(MyDMMPin, DMM_MODE_MEASURE_V);
FloatM Result;
DMM.Measure(MyDMMPin, 5V, 10uV, Result, 2V);
    @endcode

    @par See Also

    - GetMeasureMode() - retrieves the measure mode.
    */
	static void SetMeasureMode(const PinM &Pin, const DMMMeasureModeS &Mode);

    /**
    @par Synopsis

    - Mode = DMM.GetMeasureMode(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin  }
        @cell{ I }
        @cell{ DMM pin }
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
      @endrow
      @startrow
        @cell{ DMMMeasureModeM  }
        @cell{ O }
        @stackcell6{ #DMM_MODE_MEASURE_V, #DMM_MODE_MEASURE_I, #DMM_MODE_MEASURE_R2W,
                #DMM_MODE_MEASURE_R4W, #DMM_MODE_MEASURE_POWER, #DMM_DISCONNECTED }
        @stackcell6{ X,X,X,X, ,X}
        @stackcell6{ X,X,X,X, ,X}
        @stackcell6{ X,X,X,X, ,X}
        @stackcell5{  , , , ,X}
      @endrow
    @endtable

    @par Description

    This statement returns current DMM measurement mode. Note that the actual
    connection is established either by the SYS.Connect() or SetMeasureMode() statement.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ A DMM pin. }
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Measure mode:
                - #DMM_MODE_MEASURE_V - voltage measurement
                - #DMM_MODE_MEASURE_I - current measurement
                - #DMM_DISCONNECTED - the DMM is not connected. This is the default connection state.
        @endcell
      @endrow
    @endtable

    @par Context
    - This statement is not valid during sequence recording.
    - In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    None

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples

    @code
DMM.Initialize(MyDMMPin);

// Measure voltage at the DUT site. It requires an ABUS, DIBUCAL or SDUCAL pin 
// representing the location at the DUT site where the DMM needs to be connected.
SYS.Connect (MyDUTPin, SYS_PATH_DUT, SYS_MODE_ABUS,
 MyDMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
FloatM Result;
DMM.Measure(MyDMMPin, 5V, 10uV, Result, 2V);
...
DMMMeasureModeM Mode = DMM.GetMeasureMode(DMMPin);
if (Mode == DMM_MODE_MEASURE_V)
  // The DMM is connected in measure voltage mode
  ...
SYS.Disconnect(MyDUTPin, MyDMMPin);
Mode = DMM.GetMeasureMode(DMMPin);
if (Mode == DMM_DISCONNECTED)
  // The DMM is disconnected.
    @endcode

    @par See Also

    - SYS.Connect() - connects instrument pins together.
    - SetMeasureMode() - sets the measure mode.
    */
	static DMMMeasureModeM GetMeasureMode(const PinM &Pin);

    /**
    @par Synopsis

    - State = DMM.GetConnectState (Pins1);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pins }
        @cell{ I }
        @cell{ DMM pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ O }
        @cell{ ConnectStateM connection state}
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description
              
    This statement returns the connection status for the given DMM.
              
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ DMM pin }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Connection state.
                - #CONNECT_ON - the DMM is
                connected to the DUT site.
                - #CONNECT_OFF -
                the DMM is disconnected from the DUT site. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples

    @code
// Bring the DMM to the DUT - same on X-Series just different pins
SYS.Connect (MyDUTPin, SYS_PATH_DUT, SYS_MODE_ABUS,
   MyDMMPin, SYS_PATH_INSTRUMENT, DMM_MODE_MEASURE_V);

// Get the state of the connection between the ABUS and the DUT site:
ConnectStateM1D MyState = DMM.GetConnectState (MyDUTPins);
if (MyState == CONNECT_ON)
{
 // All pins are connected to the DUT.
}
    @endcode

    @par See Also
            
    - SYS.Connect() - Connects DMM instruments.
    - SYS.Disconnect() - Disconnects DMM.
     
    */
	static ConnectStateM GetConnectState(const PinM &Pin);

    /**
    @par Synopsis

    - DMM.Measure(Pin, Range, Resolution, Result, SimulatedValue);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ DMM Pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatS Range }
        @cell{ I }
        @cell{ Measure range }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatS Resolution }
        @cell{ I }
        @cell{ Measure resolution }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Result }
        @cell{ O }
        @cell{ Measurement result }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM SimulatedValue }
        @cell{ I }
        @cell{ Simulated value }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement performs a DMM measurement and returns the measurement result.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ DMM pin }
      @endrow
      @startrow
        @cell{ Range }
        @cell{ Measurement range }
      @endrow
      @startrow
        @cell{ Resolution }
        @cell{ Measurement resolution }
      @endrow
      @startrow
        @cell{ Result }
        @cell{ Measurement result }
      @endrow
      @startrow
        @cell{ SimulatedValue }
        @cell{ Simulated value }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.
    - #ERR_INVALID_PARAMETER - One of the statement arguments is not valid.

    @par Examples
    @code
DMM.Initialize(MyDMMPin);

// Measure voltage at the DUT site. It requires an ABUS, DIBUCAL or SDUCAL pin
// representing the location at the DUT site where the DMM needs to be connected.
SYS.Connect(MyDUTPin, SYS_PATH_DUT, SYS_MODE_ABUS,
            MyDMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
FloatM Result;
DMM.Measure(MyDMMPin, 5V, 10uV, Result, 2V);
SYS.Disconnect(MyDUTPin, MyDMMPin);
    @endcode

    @par See Also

    - SetMeasureSamples() - sets the number of samples to be used during
    averaging. 
    - GetMeasureRange() - returns the last measure range used.
    */
	static void Measure(const PinM &Pin, const FloatS &Range, const FloatS &Resolution, FloatM &Result, const FloatM &SimulatedValue);

    /**
    @par Synopsis

    - DMM.SetMeasureSamples(Pin, Samples);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ DMM Pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS Samples }
        @cell{ I }
        @cell{ Number of samples to be used in averaging. }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement sets the number of samples to be used in the averaging.@newline
    The setting of 1 disables averaging.
     
    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.
    - #ERR_INVALID_PARAMETER - The specified number of samples is not valid.

    @par Examples
    @code
DMM.Initialize(MyDMMPin);

// Measure voltage at the DUT site. It requires an ABUS, DIBUCAL or SDUCAL pin
// representing the location at the DUT site where the DMM needs to be connected.
SYS.Connect(MyDUTPin, SYS_PATH_DUT,        SYS_MODE_ABUS,
            MyDMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
DMM.SetMeasureSamples(MyDMMPin, 10);
FloatM Result;
DMM.Measure(MyDMMPin, 5V, 10uV, Result, 2V);
SYS.Disconnect(MyDUTPin, MyDMMPin);
    @endcode

    @par See Also

    - GetMeasureSamples() - retrieves the number of samples used during averaging. 
    */
	static void SetMeasureSamples(const PinM &Pin, const UnsignedS &Samples);

    /**
    @par Synopsis

    - Samples = DMM.GetMeasureSamples(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ DMM Pin }
        @cell{ X }
        @cell{ X }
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
      @endrow
      @startrow
        @cell{ UnsignedM }
        @cell{ O }
        @cell{ Number of samples used during averaging. }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement retrieves the number of samples used in the averaging.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples
    @code
UnsignedM Samples = DMM.GetMeasureSamples(MyDMMPin);
    @endcode

    @par See Also

    - SetMeasureSamples() - sets the number of samples used during averaging.
    */
	static UnsignedM GetMeasureSamples(const PinM &Pin);

    /**
    @par Synopsis

    - Range = DMM.GetMeasureRange(Pin, SimulatedValue);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ DMM Pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM SimulatedValue }
        @cell{ I }
        @cell{ Measure range to be returned when run in simulator }
        @cell{ X }
        @cell{ X }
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
      @endrow
      @startrow
        @cell{ FloatM Range }
        @cell{ O }
        @cell{ Measure range }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the DMM range that was used for the last measurement.
		The range is associated with a particular measure mode; if the context is 
		uncertain, you should call SetMeasureMode (or GetMeasureMode) before calling
		GetMeasureRange.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.
     
    @par Examples
    @code
DMM.SetMeasureMode(MyDMMPin, DMM_MODE_MEASURE_V);
FloatM Result;
DMM.Measure(MyDMMPin, 5V, 10uV, Result, 2V);
FloatM Range = DMM.GetMeasureRange(MyDMMPin);
    @endcode

    @par See Also

    - Measure() - performs a DMM measurement.
    */
	static FloatM GetMeasureRange(const PinM &Pin, FloatM SimulatedValue = 0.0);

    /**
    @par Synopsis

    - Resolution = DMM.GetMeasureResolution(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ DMM Pin }
        @cell{ X }
        @cell{ X }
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
      @endrow
      @startrow
        @cell{ FloatM  }
        @cell{ O }
        @cell{ Measure resolution }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the DMM resolution that was used for the last measurement.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples
    @code
FloatM Result;
DMM.Measure(MyDMMPin, 5V, 10uV, Result, 2V);
FloatM Resolution = DMM.GetMeasureResolution(MyDMMPin);
    @endcode

    @par See Also

    - Measure() - performs a DMM measurement.
    */
	static FloatM GetMeasureResolution(const PinM &Pin);

    /**
    @par Synopsis

    - DMM.MeasurePower(Pin, Level, Result, SimulatedValue);
    - DMM.MeasurePower(Pin, Frequency, Level, Result, SimulatedValue);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Power meter pin }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatS Frequency }
        @cell{ I }
        @cell{ Measure frequency }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatS Level }
        @cell{ I }
        @cell{ Expected level\, dBm }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM Result }
        @cell{ O }
        @cell{ Measurement result\, dBm }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM SimulatedValue }
        @cell{ I }
        @cell{ Simulated value }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    These statements perform a power measurement.@newline
    The frequency correction is turned off if the frequency argument is omitted.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Power meter pin }
      @endrow
      @startrow
        @cell{ Frequency }
        @cell{ The frequency for which to measure the power }
      @endrow
      @startrow
        @cell{ Level }
        @cell{ Expected level in dBm. This parameter affects the measurement time. }
      @endrow
      @startrow
        @cell{ Result }
        @cell{ Measurement result }
      @endrow
      @startrow
        @cell{ SimulatedValue }
        @cell{ Simulated value }
      @endrow
    @endtable

    @par Context
    - This statement is not valid during sequence recording.
    - In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    None

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.
    - #ERR_INVALID_PARAMETER - One of the statement arguments is not valid.

    @par Examples
    @code
DMM.Initialize(MyDMMPin);
DMM.MeasurePower(MyDMMPin, -30dBm, Result, -30dBm);
    @endcode

    @par See Also

    - GetPowerFrequency() - returns the last measure power frequency.
    - GetPowerLevel() - returns the last measure power level.
    */
	static void MeasurePower(const PinM &Pin, const FloatS &Level, FloatM &Result, const FloatM &SimulatedValue);
    /** See @ref MeasurePower() */
	static void MeasurePower(const PinM &Pin, const FloatS &Frequency, const FloatS &Level, FloatM &Result, const FloatM &SimulatedValue);

    /**
    @par Synopsis

    - Frequency = DMM.GetPowerFrequency(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Power meter pin }
        @emptycell
        @emptycell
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
      @endrow
      @startrow
        @cell{ FloatM  }
        @cell{ O }
        @cell{ Measure frequency }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the power meter frequency used in the last measurement.
    Negative one is returned if the frequency has not been specified.

    @par Context
    - This statement is not valid during sequence recording.
    - In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    None

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples
    @code
FloatM Result;
DMM.MeasurePower(MyPowerPin, 2GHz, -30dBm, Result, -30dBm);
FloatM Frequency = DMM.GetPowerFrequency(MyDMMPin);
    @endcode

    @par See Also

    - MeasurePower() - performs a power measurement.
    */
	static FloatM GetPowerFrequency(const PinM &Pin);

    /**
    @par Synopsis

    - Level = DMM.GetPowerLevel(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ 34401A }
        @header{ 34461A }
        @header{ 3458A }
        @header{ URV5 }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Power meter pin }
        @emptycell
        @emptycell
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
      @endrow
      @startrow
        @cell{ FloatM  }
        @cell{ O }
        @cell{ Power level }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the expected level used in the last power measurement.

    @par Context
    - This statement is not valid during sequence recording.
    - In test programs using Instancing, this API can only be used within an OwnershipContext of the DMM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    None

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while the sequence is being recorded.

    @par Examples
    @code
FloatM Result;
DMM.MeasurePower(MyPowerPin, 2GHz, -30dBm, Result, -30dBm);
FloatM Level = DMM.GetPowerLevel(MyDMMPin);
    @endcode

    @par See Also

    - MeasurePower() - performs a power measurement.
    */
	static FloatM GetPowerLevel(const PinM &Pin);
    /** @} */
  /** @} */
};   // UTL_DMM

#define GPIB_EOS_TERMINATE 0x04
#define GPIB_EOS_END 0x08
#define GPIB_EOS_8BIT 0x10
#define GPIB_EOS_DEFAULT 0x14
#define GPIB_EOS_NEWLINE 0x0A

#define GPIB_MAX_ADDRESS 30


extern UTL_DMM DMM;         /**< Instantiated class for @ref DMMAPIs "DMM." driver APIs */

} // namespace UTL

