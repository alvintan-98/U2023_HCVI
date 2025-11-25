//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CPMU.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic DC power (CPMU) instrument driver defines the APIs for all the CPMU physical instrument drivers.
// The stratigy is to have the generic driver provide the superset of all CPMU functions, and have the phyical 
// drivers ignor APIs that they cannot support.
// This module implements a set of CPMU properties that represent atomic parameters to a CPMU instrument,
// amd a set of APIs that breakdown a users function into property values.  The phyical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
// 
// IMPLEMENTATION:
// Data classes:
// CPMU_PR is the set of CPMU properties which represent the values that define the state of any CPMU pin.
// CPMU parameter enums which work with the generic APIs.
// UTL_CPMU class contains the API for unison users.
// The CPMU uses other generic drivers, namely VI.
// 
// 2008-01-16 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef		CPMU_APPS_DRVR_H
#define		CPMU_APPS_DRVR_H

#include <UnisonDriversCommon.h>
#include "../../vi/apps/VI.h"

namespace UTL
{


enum CPMU_CONSTR
    {
        CPMU_CONSTR_VFORCE,       /**< force voltage range (FloatS1D) */
	CPMU_CONSTR_IFORCE,       /**< force current range (FloatS1D) */
	CPMU_CONSTR_VCLAMP_MAX,   /**< upper voltage clamp range (FloatS1D) */
	CPMU_CONSTR_VCLAMP_MIN,   /**< lower voltage clamp range (FloatS1D) */
	CPMU_CONSTR_ICLAMP_MAX,   /**< upper current clamp range (FloatS1D) */
	CPMU_CONSTR_ICLAMP_MIN,   /**< lower current clamp range (FloatS1D) */
	CPMU_CONSTR_VMEASURE,     /**< measure voltage range (FloatS1D) */
	CPMU_CONSTR_IMEASURE,     /**< measure current range (FloatS1D) */
	CPMU_CONSTR_MEASURE_SAMPLES,  /**< measure samples (UnsignedS1D) */
	CPMU_CONSTR_MEASURE_DELAY,  /**< measure delay (FloatS1D) */
	CPMU_CONSTR_NUM 
    };

/** @file
@brief Defines @ref CPMUAPIs "CPMU.*" driver API calls */
/** @brief Class for @ref CPMUAPIs "CPMU.*" driver API calls */
class UTL_CPMU
{
public:
/** @defgroup CPMUAPIs CPMU
@{
@ingroup Drivers
        
@anchor CPMUsupport        
@par Supported Platforms and CPMU Instruments

There are Central Precision measure unit (CPMU) APIs defined in the
Unison language for use only in the X-Series test systems. The OVI
instrument in the first slot of each crate is the CPMU. The following
table gives the supported hardware.

    @starttable
      @startrow
         @header{ CPMU }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2
         @stackheaderFXHS
         @stackheaderDIGHSB
         @stackheaderAWGHSB
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
       @cell{ DxV }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
       @cell{ X-Series }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
*/

    /** @defgroup CONNECT Connect
    @{
    @ingroup CPMUAPIs
    */
    // Connect Execute
    /**
    @par Synopsis
    - CPMU.Connect (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement connects the specified DUT pins to a Central
    Parametric Measurement Unit (CPMU) without affecting the connection to the
    primary tester resource providing these tester pins (digital, AWGHSB, DIGHSB,
    SMS). This allows a make-before-break behavior to be achieved. The following
    details apply.
            
    For FX1 the OVI channels 1, 65, 129, and 193 (the first in each
    crate) are used as CPMUs through Analog Bus 1 in local sense mode.
            
    For DIG and AWG HSB the OVI channels 1, 2, 65, 66, 129, 130, 193,
    and 194 are used as CPMUs, such that the positive terminal of the HSB channel
    is connected to an odd OVI channel through Analog Bus 1 with Analog Bus 2 as
    remote sense and the negative terminal is connected to an even OVI channel
    through Analog Bus 3 with Analog Bus 4 as remote sense. This allows
    simultaneous measurements on both terminals in remote sense mode.
    Due to the fact that the FX1 connection to the OVI is in local
    sense mode and the HSB connection is in remote sense, a fault will be generated
    when an attempt is made to connect an FX1 pin if an HSB pin is already
    connected and vice versa. Also, a fault will be generated if the corresponding
    CPMU resource (OVI) is assigned to a DUT pin on the adapter board.
    It is possible to connect multiple pins to the same CPMU at the
    same time.

    The drivers will automatically gate the output off before
    switching the relays and then set the gate to its previous state if the
    automatic switch mode is selected (see the SetSwitchMode()).

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_RESOURCE_UNAVAILABLE     - An attempt is made to use a CPMU, but it's not installed, it is allocated on
    the adapter board, or it is connected to another pin that cannot be connected
    at the same time (e.g. FX1 vs. HSB).
    
    @par Examples
    @code
    CPMU.Connect (MyPins);
    @endcode
    
    @par See Also
            
    - Gate() - Gates the CPMU on or off.
            
    - Disconnect() - Disconnects the CPMU.
            
    - GetConnectState() - Indicates if the CPMU is connected or not.
            
    - SetSwitchMode() - Defines the switch mode (hot or automatic).
     
     
    */
    static void    Connect         (const PinML& Pins);

    /**
    @par Synopsis
    
    - CPMU.Disconnect (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement disconnects the CPMU from the specified pins. 
    The drivers will automatically gate the output off before
    switching the relays and then the gate will be set to its previous state if the
    automatic switch mode is selected (see the SetSwitchMode()).

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    CPMU.Connect (MyPins);
    ...
    CPMU.Disconnect (MyPins);
    @endcode
    
    @par See Also
            
    - Gate() - Gates the CPMU on or off.
            
    - Connect() - Connects the CPMU.
            
    - GetConnectState() - Indicates if the CPMU is connected or not.
            
    - SetSwitchMode() - Defines the switch mode (hot or automatic).
    */
    static void    Disconnect      (const PinML& Pins);

    /**
    @par Synopsis
    
    - CPMU.SetSwitchMode (Pins, SwitchMode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VISwitchModeM1D Mode }
         @cell{ I }
         @stackcell2{ #VI_SWITCH_AUTO, #VI_SWITCH_HOT }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description

    This statement defines the switch control mode for the CPMUs
    identified by the specified pins. It affects the connection statements. The
    specified control mode will be in effect until it's changed with this method or
    the instrument is initialized.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ VI_SWITCH_MODE_SPEC }
         @cell{ Switch control mode.
                - #VI_SWITCH_AUTO indicates
                to the driver to take care of the connection/disconnection
                sequence. This implies that the output will
                be automatically gated off before relays are
                connected or disconnected and then the gate
                will be set to its previous state. This is to
                extend the life of the output relays and it
                is the default setting upon initialization.
                - #VI_SWITCH_HOT indicates that the user
                will be taking care of the connect sequence
                to ensure relays are not connecting/disconnecting
                substantial currents. No automatic gating will
                be performed\, which will allow the user to
                accomplish make-before-break where necessary. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PARAMETER     - An attempt is made to set a parameter to a value that is not valid.
    
    @par Examples
    @code
    CPMU.SetSwitchMode (MyPins, VI_SWITCH_HOT);
    CPMU.Disconnect (MyPins); // Perform a "hot" disconnect.
    @endcode
    
    @par See Also
            
    - Connect() - Connects the CPMU.
            
    - Disconnect() - Disconnects the CPMU.
            
    - GetSwitchMode() - Retrieves the current switch control mode.
    */

    static void    SetSwitchMode   (const PinML& Pins, const VISwitchModeM&   Mode);

    /** See @ref SetSwitchMode() */
    static void    SetSwitchMode   (const PinML& Pins, const VISwitchModeM1D& Mode);

    /**
    @par Synopsis
    
    - CPMU.Gate (Pins, State);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIGateStateM1D State }
         @cell{ I }
         @stackcell2{ #VI_GATE_ON, #VI_GATE_OFF_LOZ }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
     
    @par Description

    This statement operates the output gate. It should be used in
    hot-switch mode (see SetSwitchMode()) for a precise control of the
    connection/disconnection sequence or in automatic mode for quickly turning the
    output off and on. Gating off preserves the setup of the pins and a subsequent
    gating on will restore it if it hasn't been changed in the meantime.  
    The output connection is not affected by this statement.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ State }
         @cell{ VI_GATE_SPEC }
         @cell{ Gate state.
                - #VI_GATE_ON gates on the output.
                - #VI_GATE_OFF_LOZ turns off the output
                and presents a low impedance at it. This is
                the gate state upon initialization.
                  - OVI - force 0V at the 500uA range with 50uA clamps. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_INVALID_PARAMETER     - An attempt is made to set a parameter to a value that is not valid for the
    specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetSwitchMode (MyPins, VI_SWITCH_HOT); 
    CPMU.Gate (MyPins, VI_GATE_OFF_LOZ);
    CPMU.Connect (MyPins);
    // Wait for relay settling
    CPMU.Gate (MyPins, VI_GATE_ON); 
    @endcode
    
    @par See Also
            
    - Connect() - Connects the CPMU.
            
    - Disconnect() - Disconnects the CPMU.
            
    - SetSwitchMode() - Sets the switch control mode.
            
    - GetGateState() - Retrieves the current gate status.
    */
    static void    Gate            (const PinML& Pins, const VIGateStateM&    State);
    /** See @ref Gate() */
    static void    Gate            (const PinML& Pins, const VIGateStateM1D&  State);

    // Connect Get
    /**
    @par Synopsis
    
    - State = CPMU.GetConnectState(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ ConnectStateM1D }
         @cell{ O }
         @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description

    This statement can be used to figure out if the specified pins
    are connected to the CPMU or not.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ CPMU_CONNECT_SPEC }
         @cell{ Connection state.
                - #CONNECT_ON indicates that
                the specified pins are connected to the CPMU.
                - #CONNECT_OFF indicates that the specified pins are not connected to the CPMU. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    ConnectStateM1D MyConnectState = CPMU.GetConnectState
    (MyPins);
    if (MyConnectState == CONNECT_ON)
    {
     // The pins are connected to the CPMU.
    }
    @endcode
    
    @par See Also
            
    - Connect() - Connects the CPMU.
            
    - Disconnect() - Disconnects the CPMU.
     
    */
    static ConnectStateM    GetConnectState    (const PinM&  Pins);
    /** See @ref GetConnectState() */
    static ConnectStateM1D  GetConnectState    (const PinML& Pins);

    /**
    @par Synopsis
    
    - Mode = CPMU.GetSwitchMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ VISwitchModeM1D }
         @cell{ O }
         @stackcell2{ #VI_SWITCH_AUTO, #VI_SWITCH_HOT }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description

    This statement returns the switch control mode for the CPMUs
    identified by the specified pins. Note that this is a CPMU instance property as
    opposed to a pin property.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_SWITCH_MODE_SPEC }
         @cell{ Switch control mode.
                - #VI_SWITCH_AUTO indicates
                to the driver to take care of the connection/disconnection
                sequence. This implies that the output will
                be automatically gated off before relays are
                connected or disconnected and then the gate
                will be set to its previous state. This is to
                prevent an excessive wear of the relays.   
                - #VI_SWITCH_HOT indicates that the user
                will be taking care of the connect sequence
                to ensure relays are not connecting/disconnecting
                substantial currents. No automatic gating will
                be performed\, which will allow the user to
                accomplish make-before-break where necessary. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    VISwitchModeM1D MyMode = CPMU.GetSwitchMode
    (MyPins);
    if (MyMode == VI_SWITCH_HOT)
    {
     // The user is controlling the switch sequence himself.
    }
    @endcode
    
    @par See Also
            
    - Connect() - Connects the CPMU.
            
    - Disconnect() - Disconnects the CPMU.
            
    - SetSwitchMode() - Sets the switch control mode.
    */

    static VISwitchModeM    GetSwitchMode      (const PinM&  Pins);

    /** See @ref GetSwitchMode() */
    static VISwitchModeM1D  GetSwitchMode      (const PinML& Pins);

    /**
    @par Synopsis
    
    - State = CPMU.GetGateState (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ VIGateStateM1D }
         @cell{ O }
         @stackcell2{ #VI_GATE_ON, #VI_GATE_OFF_LOZ }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description

    This statement returns the current gate state for the CPMUs
    identified by the specified pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_GATE_SPEC }
         @cell{ Gate state.
                - #VI_GATE_ON indicates that the
                gate is on.
                - #VI_GATE_OFF_LOZ indicates
                that the gate is off in a low-impedance state. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    VIGateStateM1D MyGateState = CPMU.GetGateState
    (MyPins);
    if (MyGateState == VI_GATE_ON)
    {
     // The gate is on on all pins.
    }
    @endcode
    
    @par See Also
            
    - Gate() - Turns the CPMU gate on or off.
    */
    static VIGateStateM     GetGateState       (const PinM&  Pins);
    /** See @ref GetGateState() */
    static VIGateStateM1D   GetGateState       (const PinML& Pins);
    /** @} */

    /** @defgroup CLAMPS Clamps
    @{
    @ingroup CPMUAPIs
    */
    // Clamps Execute
    /**
    @par Synopsis
    
    - Flags = CPMU.SetClampsI(Pins, Iclamp);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Iclamp }
         @cell{ I }
         @cell{ Source and sink current clamp value }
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
      @endrow
      @startrow
         @cell{ BoolM1D }
         @cell{ O }
         @cell{ Indicates if clamps have been programmed for the given pins. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    - Flags = CPMU.SetClampsI (Pins,
    Isrc, Isnk);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Imax }
         @cell{ I }
         @cell{ Source current clamp value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Imin }
         @cell{ I }
         @cell{ Sink current clamp value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    These statements should be used to set the current clamps of the
    CPMUs indicated by the specified pins. Two statements are provided. The first
    one is supported by all CPMU types that feature current clamps and it defines a
    single clamp value for sink and source currents. The second one is supported by
    instruments that feature separate clamps for sink and source currents. 

    The clamps are open upon initialization, i.e. they are set to the maximum
    possible values. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Iclamp }
         @cell{ VI_CLAMP_IMAX_SPEC VI_CLAMP_IMIN_SPEC }
         @cell{ Source/sink current clamp value. This should be a
                positive value translated directly to the source
                current clamp and inverted for instruments that
                support separate source and sink clamps.  }
      @endrow
      @startrow
         @cell{ Imax }
         @cell{ VI_CLAMP_IMAX_SPEC }
         @cell{ A positive value indicating the source current clamp.  }
      @endrow
      @startrow
         @cell{ Imin }
         @cell{ VI_CLAMP_IMIN_SPEC }
         @cell{ A negative value indicating the sink current clamp.
                For instruments that don't support separate
                clamps the absolute value of this parameter
                must be equal to <i>Imax</i>\, otherwise a fault will be generated. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Flags indicating if the clamps have really been programmed (TRUE) or not (FALSE).  }
      @endrow
    @endtable
    
            
    OVI 

    The current clamps are tied to the measure current range. If a value outside of
    that range is passed, the corresponding clamp will be set to the maximum
    possible absolute value for the range and if a higher range that can
    accommodate the clamp setting is selected later on, the correct clamp value
    will be set automatically. In other words, the driver will always try to
    accommodate the clamp setting while clamps, ranges and modes are being changed,
    and if it can't, it will use the maximum possible absolute value for the
    current range. The current clamps are enabled in force voltage mode only. 
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetClampsI (MyPins, 20mA);
    CPMU.SetClampsI (MyPins, 20mA, -25mA);
    BoolM1D Flags = CPMU.SetClampsI (MyPins, 20mA);
    if (Flags.AnyEqual(false))
    {
     // problem with setting pin clamps
    }
    @endcode
    
    @par See Also
            
    - GetClampImax(), GetClampImin() -
    Retrieve the clamp settings.
            
    - ForceV() - Puts the CPMU in force voltage mode.
            
    - SetClampsV() - Sets voltage clamps.
    */

    static BoolM   SetClampsI  (const PinM&  Pins,  const FloatM&  Iclamp);
    /** See @ref SetClampsI() */
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM&   Iclamp);
    /** See @ref SetClampsI() */
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM1D& Iclamp);
    /** See @ref SetClampsI() */
    static BoolM   SetClampsI  (const PinM&  Pins,  const FloatM&  Imax, const FloatM&   Imin);
    /** See @ref SetClampsI() */
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM&   Imax, const FloatM&   Imin);
    /** See @ref SetClampsI() */
    static BoolM1D SetClampsI  (const PinML& Pins, const FloatM1D& Imax, const FloatM1D& Imin);

    
    /**
    @par Synopsis
    
    - Flags = CPMU.SetClampsV (Pins, Vmax, Vmin);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Vmax }
         @cell{ I }
         @cell{ Maximum voltage clamp value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Vmin }
         @cell{ I }
         @cell{ Minimum voltage clamp value }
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
      @endrow
      @startrow
         @cell{ BoolM1D }
         @cell{ O }
         @cell{ Indicates if clamps have been programmed for the given pins. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement should be used to set the voltage clamps of the
    CPMUs identified by the given pins. The clamps are open upon initialization,
    i.e. they are set to the maximum possible values. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Vmax }
         @cell{ VI_CLAMP_VMAX_SPEC }
         @cell{ A positive or negative value indicating the maximum voltage clamp.  }
      @endrow
      @startrow
         @cell{ Vmin }
         @cell{ VI_CLAMP_VMIN_SPEC }
         @cell{ A positive or negative value indicating the minimum voltage clamp. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Flags indicating if the clamps have really been programmed (TRUE) or not (FALSE).  }
      @endrow
    @endtable
            
    OVI  

    The voltage clamps are tied to the measure voltage range. If a value outside of
    that range is passed, the corresponding clamp will be set to the maximum
    possible absolute value for the range and if a higher range that can
    accommodate the clamp setting is selected later on, the correct clamp value
    will be set automatically. In other words, the driver will always try to
    accommodate the clamp setting while clamps, ranges and modes are being changed,
    and if it can't, it will use the maximum possible absolute value for the
    voltage range. The voltage clamps are enabled in force current mode only. 
            
    DDP  
    The DDP CPMU does not support clamps.
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetClampsV (MyPins, 5V, -1V);
    BoolM1D Flags = CPMU.SetClampsV
      (MyPins, 5V, -1V);
    if (Flags.AnyEqual(false))
    {
     // Problem with setting pin clamps
    }
     
    @endcode
    
    @par See Also
            
    - GetClampVmax(), GetClampVmin() -
    Retrieve the clamp settings.
            
    - ForceI() - Puts the VI pins in force current mode.
            
    - SetClampsI() - Sets current clamps.
    */
    static BoolM   SetClampsV  (const PinM&  Pins,  const FloatM&  Vmax, const FloatM&   Vmin);
    /** See @ref SetClampsV() */
    static BoolM1D SetClampsV  (const PinML& Pins, const FloatM&   Vmax, const FloatM&   Vmin);
    /** See @ref SetClampsV() */
    static BoolM1D SetClampsV  (const PinML& Pins, const FloatM1D& Vmax, const FloatM1D& Vmin);

    
    // Clamps Get
    /**
    @par Synopsis
    
    - Imax = CPMU.GetClampImax (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Source current clamp setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the source current clamp settings for the
    CPMUs identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_CLAMP_IMAX_SPEC }
         @cell{ A positive value indicating the source current clamp setting as passed by the user.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyImax = CPMU.GetClampImax (MyPins);
    @endcode
    
    @par See Also
            
    - GetClampImin() - Retrieves the sink current clamp setting.
    */
    static FloatM      GetClampImax    (const PinM&  Pins);
    /** See @ref GetClampImax() */
    static FloatM1D    GetClampImax    (const PinML& Pins);

    /**
    @par Synopsis
    
    - Imin = CMPU.GetClampImin(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Sink current clamp setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the sink current clamp settings of the
    CPMUs identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_CLAMP_IMIN_SPEC }
         @cell{ A negative value indicating the sink current clamp setting as passed by the user.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyImin = CPMU.GetClampImin (MyPins);
    @endcode
    
    @par See Also
            
    - GetClampImax() - Retrieves the source current clamp setting.
    */
    static FloatM      GetClampImin    (const PinM&  Pins);
    /** See @ref GetClampImin() */
    static FloatM1D    GetClampImin    (const PinML& Pins);

    /**
    @par Synopsis
    
    - Vmax = CPMU.GetClampVmax(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Maximum voltage clamp setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the maximum voltage clamp settings for
    the CPMUs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_CLAMP_VMAX_SPEC }
         @cell{ A positive or negative value indicating the maximum voltage clamp setting as passed by the user.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyVmax = CPMU.GetClampVmax (MyPins);
    @endcode
    
    @par See Also
    - GetClampVmin() - Retrieves the minimum voltage clamp setting.
    */

    static FloatM      GetClampVmax    (const PinM&  Pins);
    /** See @ref GetClampVmax() */
    static FloatM1D    GetClampVmax    (const PinML& Pins);

    /**
    @par Synopsis
    
    - Vmin = CPMU.GetClampVmin (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Minimum voltage clamp setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the minimum voltage clamp settings of the
    CPMUs identified by the given pins

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_CLAMP_VMIN_SPEC }
         @cell{ A positive or negative value indicating the minimum voltage clamp setting as passed by the user.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyVmin = CPMU.GetClampVmin (MyPins);
    @endcode
    
    @par See Also
    - GetClampVmax() - Retrieves the maximum voltage clamp setting.
    */

    static FloatM      GetClampVmin    (const PinM&  Pins);
    /** See @ref GetClampVmin() */
    static FloatM1D    GetClampVmin    (const PinML& Pins);
    /** @} */

    /** @defgroup FORCE Force
    @{
    @ingroup CPMUAPIs
    */
    // Force Execute
    /**
    @par Synopsis

    - CPMU.ForceV (Pins, Vforce);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Vforce }
         @cell{ I }
         @cell{ Output voltage to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    - CPMU.ForceV (Pins, Vforce, Vrange);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Vforce }
         @cell{ I }
         @cell{ Output voltage to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Vrange }
         @cell{ I }
         @cell{ Output voltage range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    These statements put the CPMUs identified by the given pins into
    force voltage mode. Two statements are provided. The first one chooses the best
    range based on the force value. The second one lets the user specify the range
    in terms of the maximum intended force value. This is useful when a smooth
    transition between force voltages is required and auto-ranging is not
    acceptable.

    Note that for most CPMUs only the current clamps operate in
    force voltage mode.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Vforce }
         @cell{ VI_FORCE_V_SPEC }
         @cell{ The voltage to be forced.  }
      @endrow
      @startrow
         @cell{ Vrange }
         @cell{ VI_FORCE_V_SPEC }
         @cell{ The maximum positive or minimum negative force value
                the range should accommodate. The actual range
                is chosen to be as close as possible but encompassing
                this value. In the case when the value exceeds
                the specification of the instrument\, the closest range is chosen and no fault is set.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.Connect (MyPins);
    CPMU.SetClampsI (MyPins, 100mA);
    CPMU.ForceV (MyPins, 5V);
    CPMU.Gate (MyPins, VI_GATE_ON);
    @endcode
    
    @par See Also
            
    - SetClampsI() -Sets the current clamps.
            
    - GetForceV() - Retrieves the force voltage.
            
    - GetForceVRange() - Retrieves the force voltage range.
    */
    static void ForceV (const PinML& Pins, const FloatM&   Vforce);
    /** See @ref ForceV() */
    static void ForceV (const PinML& Pins, const FloatM1D& Vforce);
    /** See @ref ForceV() */
    static void ForceV (const PinML& Pins, const FloatM&   Vforce, const FloatM&   Vrange);
    /** See @ref ForceV() */
    static void ForceV (const PinML& Pins, const FloatM1D& Vforce, const FloatM1D& Vrange);

    /**
    @par Synopsis

    - CPMU.ForceI (Pins, Iforce);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Iforce }
         @cell{ I }
         @cell{ Output current to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    - CPMU.ForceI (Pins, Iforce,
    Irange);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Iforce }
         @cell{ I }
         @cell{ Output current to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Irange }
         @cell{ I }
         @cell{ Output current range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    These statements put the CPMUs identified by the given pins into
    force current mode. Two statements are provided. The first one chooses the best
    range based on the force value. The second one lets the user specify the range
    in terms of the maximum intended force value. This is useful when a smooth
    transition between force currents is required and auto-ranging is not
    acceptable.

    Note that for most CPMUs only the voltage clamps operate in
    force current mode.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Iforce }
         @cell{ VI_FORCE_I_SPEC }
         @cell{ The current to be forced. Note that forcing 0A can be used for the purpose of measuring voltage. }
      @endrow
      @startrow
         @cell{ Irange }
         @cell{ VI_FORCE_I_SPEC }
         @cell{ The maximum positive or minimum negative force value
                the range should accommodate. The actual range
                is chosen to be as close as possible but encompassing
                this value. In the case when the value exceeds
                the specification of the instrument\, the closest range is chosen and no fault is set.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.Connect (MyPins);
    CPMU.SetClampsV (MyPins, 5V, -1V);
    CPMU.ForceI (MyPins, 10mA);
    CPMU.Gate (MyPins, VI_GATE_ON);
    @endcode
    
    @par See Also
            
    - SetClampsV() -Sets the voltage clamps.
            
    - GetForceI() - Retrieves the force current.
            
    - GetForceIRange() - Retrieves the force current range.
    */
    static void ForceI (const PinML& Pins, const FloatM&   Iforce);
    /** See @ref ForceI() */
    static void ForceI (const PinML& Pins, const FloatM1D& Iforce);
    /** See @ref ForceI() */
    static void ForceI (const PinML& Pins, const FloatM&   Iforce, const FloatM&   Irange);
    /** See @ref ForceI() */
    static void ForceI (const PinML& Pins, const FloatM1D& Iforce, const FloatM1D& Irange);

    /**
    @par Synopsis

    - CPMU.Force (Pins, ForceType, ForceValue, ForceRange, ClampValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIForceTypeS ForceType }
         @cell{ I }
         @stackcell2{ #VI_FORCE_V, #VI_FORCE_I }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ FloatM1D ForceValue }
         @cell{ I }
         @cell{ Voltage or current to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ForceRange }
         @cell{ I }
         @cell{ Force voltage or current range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampValue }
         @cell{ I }
         @cell{ Absolute current or voltage clamp value }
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
      @endrow
      @startrow
         @cell{ BoolM1D }
         @cell{ O }
         @cell{ Indicates if clamps have been programmed for the given pins. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
         
    - CPMU.Force (Pins, ForceType,
    ForceValue, ForceRange, ClampMaxValue, ClampMinValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIForceTypeS ForceType }
         @cell{ I }
         @stackcell2{ #VI_FORCE_V, #VI_FORCE_I }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ FloatM1D ForceValue }
         @cell{ I }
         @cell{ Voltage or current to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ForceRange }
         @cell{ I }
         @cell{ Force voltage or current range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampMaxValue }
         @cell{ I }
         @cell{ Upper current or voltage clamp }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampMinValue }
         @cell{ I }
         @cell{ Lower current or voltage clamp }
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
      @endrow
      @startrow
         @cell{ BoolM1D }
         @cell{ O }
         @cell{ Indicates if clamps have been programmed for the given pins. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    - CPMU.Force (Pins, ForceType,
    ForceValue, ForceRange, MeasureRange, ClampMaxValue, ClampMinValue,
    ForceControl);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIForceTypeS ForceType }
         @cell{ I }
         @stackcell2{ #VI_FORCE_V, #VI_FORCE_I }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ FloatM1D ForceValue }
         @cell{ I }
         @cell{ Voltage or current to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ForceRange }
         @cell{ I }
         @cell{ Force voltage or current range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D MeasureRange }
         @cell{ I }
         @cell{ Measure range for the opposite force type }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampMaxValue }
         @cell{ I }
         @cell{ Upper current or voltage clamp }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampMinValue }
         @cell{ I }
         @cell{ Lower current or voltage clamp }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIForceControlS ForceControl }
         @cell{ I }
         @stackcell6{ #VI_FORCE_APPLY, #VI_FORCE_REMOVE, #VI_FORCE_ENABLE, 
                      #VI_FORCE_DISABLE, #VI_FORCE_CONNECT, #UTL_VOID }
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ BoolM1D }
         @cell{ O }
         @cell{ Indicates if clamps have been programmed for the given pins. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    These composite statements allow all CPMU force parameters to be
    programmed with a single call. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ ForceType }
         @emptycell
         @cell{ Force type:
                - #VI_FORCE_V will put the instrument
                into force-voltage mode.
                - #VI_FORCE_I will put the instrument into force-current mode. }
      @endrow
      @startrow
         @cell{ ForceValue }
         @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
         @cell{ The voltage or current to be forced.  }
      @endrow
      @startrow
         @cell{ ForceRange }
         @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
         @cell{ The maximum positive or minimum negative force value
                the force range should accommodate. The actual
                range is chosen to be as close as possible but
                encompassing this value. In the case when the
                value exceeds the specification of the instrument\,
                the closest range is chosen and no fault is set.  }
      @endrow
      @startrow
         @cell{ MeasureRange }
         @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
         @cell{ The maximum positive or minimum negative force value
                the measure range should accommodate. The actual
                range is chosen to be as close as possible but
                encompassing this value. In the case when the
                value exceeds the specification of the instrument\,
                the closest range is chosen and no fault is
                set. If the force type is voltage\, this is a measure range and vice versa. }
      @endrow
      @startrow
         @cell{ ClampValue }
         @cell{ VI_CLAMP_IMAX_SPEC VI_CLAMP_VMAX_SPEC }
         @cell{ This is an absolute current or voltage (opposite
                to the force mode) clamp value. It's useful
                when a single clamp value is appropriate and
                when dealing with instruments that do not support separate current clamps.  }
      @endrow
      @startrow
         @cell{ ClampMaxValue }
         @cell{ VI_CLAMP_IMAX_SPEC VI_CLAMP_VMAX_SPEC }
         @cell{ This is a positive value that indicates the source
                current clamp for instruments that support separate
                clamps in force-voltage mode or a voltage indicating
                the upper voltage clamp in force current mode.  }
      @endrow
      @startrow
         @cell{ ClampMinValue }
         @cell{ VI_CLAMP_IMIN_SPEC }
         @cell{ This is a negative value that indicates the sink
                current clamp in force-voltage mode or a voltage
                indicating the lower voltage clamp in force
                current mode. For instruments that don't support
                separate clamps the absolute value of this parameter
                must be equal to <i>ClampMaxValue</i>\, otherwise a fault will be generated. }
      @endrow
      @startrow
         @cell{ ForceControl }
         @emptycell
         @cell{ This argument allows the connection and the gate
                to be controlled with the Force() statement.
                The following options apply:
                - #VI_FORCE_APPLY will gate off\, connect\, force\, and gate on.
                - #VI_FORCE_REMOVE will gate off\, force\, and
                disconnect.
                - #VI_FORCE_CONNECT will connect and force.
                - #VI_FORCE_ENABLE will force and gate on.
                - #VI_FORCE_DISABLE will gate off and force
                - #UTL_VOID will simply force\, i.e. no connection/gate 
                control will be applied. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Flags indicating if the clamps have really been programmed (TRUE) or not (FALSE).  }
      @endrow
    @endtable
    
    The force control options are equivalent to the following
    statements:

    #VI_FORCE_APPLY
    @code
    CPMU.Gate (Pins, VI_GATE_OFF_LOZ);
    TIME_WaitForAllDelays (); // Wait for the gate to settle
    CPMU.Connect (Pins);
    CPMU.Force (Pins, ForceType,
      ForceValue, ForceRange, ClampMaxValue, 
       ClampMinValue);
    if (ForceType == VI_FORCE_V) 
       CPMU.SetMeasureIRange (Pins, MeasureRange);
    else 
       CPMU.SetMeasureVRange (Pins, MeasureRange);
    CPMU.Gate (Pins, VI_GATE_ON); // Will wait for queued system delays
    @endcode
            
    #VI_FORCE_REMOVE
    @code
    CPMU.Gate (Pins, VI_GATE_OFF_LOZ);
    TIME_WaitForAllDelays (); // Wait for the gate to settle
    CPMU.Force (Pins, ForceType,
      ForceValue, ForceRange, ClampMaxValue, 
      ClampMinValue);
    if (ForceType == VI_FORCE_V) 
       CPMU.SetMeasureIRange (Pins, MeasureRange);
    else 
       CPMU.SetMeasureVRange (Pins, MeasureRange);
    CPMU.Disconnect (Pins);
    @endcode
            
    #VI_FORCE_CONNECT
    @code
    CPMU.Connect (Pins);
    TIME_WaitForAllDelays (); // Wait for the connect to settle
    CPMU.Force (Pins, ForceType,
      ForceValue, ForceRange, ClampMaxValue, 
      ClampMinValue);
    if (ForceType == VI_FORCE_V) 
       CPMU.SetMeasureIRange (Pins, MeasureRange);
    else 
       CPMU.SetMeasureVRange (Pins, MeasureRange);
    @endcode
            
    #VI_FORCE_ENABLE
    @code
    CPMU.Force (Pins, ForceType,
      ForceValue, ForceRange, ClampMaxValue, 
       ClampMinValue);
    if (ForceType == VI_FORCE_V) 
       CPMU.SetMeasureIRange (Pins, MeasureRange);
    else 
       CPMU.SetMeasureVRange (Pins, MeasureRange);
    CPMU.Gate (Pins, VI_GATE_ON); // Will wait for queued system delays
            
    @endcode
            
    #VI_FORCE_DISABLE
    @code
    CPMU.Gate (Pins, VI_GATE_OFF_LOZ);
    TIME_WaitForAllDelays (); // Wait for the gate to settle
    CPMU.Force (Pins, ForceType,
      ForceValue, ForceRange, ClampMaxValue, 
      ClampMinValue);
    if (ForceType == VI_FORCE_V) 
       CPMU.SetMeasureIRange (Pins, MeasureRange);
    else 
       CPMU.SetMeasureVRange (Pins, MeasureRange);
    @endcode
            
    #UTL_VOID
    @code
    CPMU.Force (Pins, ForceType,
      ForceValue, ForceRange, ClampMaxValue, 
      ClampMinValue);
    if (ForceType == VI_FORCE_V) 
       CPMU.SetMeasureIRange (Pins, MeasureRange);
    else 
       CPMU.SetMeasureVRange (Pins, MeasureRange);
     @endcode
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.Connect (MyPins);
    CPMU.Force (MyPins, VI_FORCE_V, 5V, 5V, 100mA);
    CPMU.Gate (MyPins, VI_GATE_ON);
    @endcode
    
    @par See Also
            
    - SetClampsI() - Sets the current clamps.
            
    - SetClampsV() - Sets the voltage clamps.
            
    - ForceV() - Forces voltage.
            
    - ForceI() - Forces current.
            
    - GetForceType() - Retrieves the force type.
    */
    static BoolM   Force (const PinM& Pins,    const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampValue);
    /** See @ref Force() */
    static BoolM1D Force (const PinML& Pins,   const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampValue);
    /** See @ref Force() */
    static BoolM1D Force (const PinML& Pins,   const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                          const FloatM1D& ForceRange, const FloatM1D& ClampValue);

    /** See @ref Force() */
    static BoolM   Force (const PinM& Pins,         const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue);
    /** See @ref Force() */
    static BoolM1D Force (const PinML& Pins,        const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue);
    /** See @ref Force() */
    static BoolM1D Force (const PinML& Pins,        const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                          const FloatM1D& ForceRange, const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue);

    /** See @ref Force() */
    static BoolM   Force (const PinM& Pins,         const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& MeasureRange,    const FloatM& ClampMaxValue,
                          const FloatM& ClampMinValue, VIForceControlS& ForceControl);
    /** See @ref Force() */
    static BoolM1D Force (const PinML& Pins,   const VIForceTypeS& ForceType, const FloatM& ForceValue,
                          const FloatM& ForceRange, const FloatM& MeasureRange,
                          const FloatM& ClampMaxValue, const FloatM& ClampMinValue, VIForceControlS& ForceControl);
    /** See @ref Force() */
    static BoolM1D Force (const PinML& Pins,      const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                           const FloatM1D& ForceRange, const FloatM1D& MeasureRange,
                           const FloatM1D& ClampMaxValue, const FloatM1D& ClampMinValue, VIForceControlS& ForceControl);
    // Force Get
    /**
    @par Synopsis
    
    - Vset = CPMU.GetForceV (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Output voltage setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the force voltage settings of the CPMUs
    identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_FORCE_V_SPEC }
         @cell{ The force voltage setting as passed by the user. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyVset = CPMU.GetForceV (MyPins);
    @endcode
    
    @par See Also
            
    - ForceV() -Forces output voltage.
            
    - GetForceVRange() - Retrieves the force voltage range.
    */
    static FloatM      GetForceV       (const PinM&  Pins);
    /** See @ref GetForceV() */
    static FloatM1D    GetForceV       (const PinML& Pins);

    /**
    @par Synopsis
    
    - Vrange = CPMU.GetForceVRange(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Output voltage range setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the force voltage range settings of the
    CPMUs identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_FORCE_V_SPEC }
         @cell{ The force voltage range setting as passed by the user. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyVrange =
      CPMU.GetForceVRange (MyPins);
    @endcode
    
    @par See Also
            
    - ForceV() - Forces output voltage.
            
    - GetForceV() - Retrieves the force voltage setting.
    */
    static FloatM      GetForceVRange  (const PinM&  Pins);
    /** See @ref GetForceVRange() */
    static FloatM1D    GetForceVRange  (const PinML& Pins);

    /**
    @par Synopsis
    
    - Iset = CPMU.GetForceI (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Output current setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the force current settings of the CPMUs
    identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_FORCE_I_SPEC }
         @cell{ The force current setting as passed by the user. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyIset = CPMU.GetForceI (MyPins);
    @endcode
    
    @par See Also
            
    - ForceI() - Forces output current.
            
    - GetForceIRange() - Retrieves the force current range.
    */
    static FloatM      GetForceI       (const PinM&  Pins);
    /** See @ref GetForceI() */
    static FloatM1D    GetForceI       (const PinML& Pins);

    /**
    @par Synopsis
    
    - Irange = CPMU.GetForceIRange(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Output current range setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the force current range settings of the
    CPMUs identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_FORCE_I_SPEC }
         @cell{ The force current range setting as passed by the user. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyIrange = CPMU.GetForceIRange
      (MyPins);
    @endcode
    
    @par See Also
            
    - ForceI() - Forces output current.
            
    - GetForceI() - Retrieves the force current setting.
    */
    static FloatM      GetForceIRange  (const PinM&  Pins);
    /** See @ref GetForceIRange() */
    static FloatM1D    GetForceIRange  (const PinML& Pins);

    /**
    @par Synopsis
    
    - Type = CPMU.GetForceType (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ VIForceTypeM1D  }
         @cell{ O }
         @stackcell2{ #VI_FORCE_V, #VI_FORCE_I }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description

    This statement returns the force type for the CPMUs identified
    by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A force type.
                - #VI_FORCE_V indicates the instrument
                is in force voltage mode.
                - #VI_FORCE_I indicates the instrument is in force current mode. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    VIForceTypeM1D Type = CPMU.GetForceType
      (MyPins);
    @endcode
    
    @par See Also
            
    - Force() - Forces voltage or current.
    */
    static VIForceTypeM    GetForceType(const PinM&  Pins);
    /** See @ref GetForceType() */
    static VIForceTypeM1D  GetForceType(const PinML& Pins);
    /** @} */

    /** @defgroup MEASURE Measure
    @{
    @ingroup CPMUAPIs
    */
    // Measure Execute
    /**
    @par Synopsis
    
    - CPMU.SetInvalidMeasureValue(Pins, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
    @endtable
    
    @par Description

    This statement defines a value to be used for padding when
    reading results of different sample counts per CPMU. Note that the values are
    associated with the CPMUs identified by the given pins as opposed to the pins
    themselves. The default value is #UTL_FAIL_VALUE.

    The InitializeMeasure() statement reinstates the default.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ An invalid result value }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    CPMU.SetInvalidMeasureValue
      (MyPins, -9999);
    @endcode
    
    @par See Also
            
    - InitializeMeasure() -Sets the measure defaults.
    
    */
    static void SetInvalidMeasureValue (const PinML& Pins, const FloatM&   Value);
    /** See @ref SetInvalidMeasureValue() */
    static void SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value);

    /**
    @par Synopsis
    
    - CPMU.SetMeasureVRange (Pins, Vrange);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Vrange }
         @cell{ I }
         @cell{ Measure voltage range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement sets the measure voltage range for the CPMUs
    identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Vrange }
         @cell{ VI_MEASURE_V_SPEC }
         @cell{ The maximum positive or minimum negative voltage
                value the range should accommodate. The actual
                range is chosen to be as close as possible but
                encompassing this value. In the case when the
                value exceeds the specification of the instrument\,
                the closest range is chosen and no fault is set.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetMeasureVRange (MyPins, 5V);
    @endcode
    
    @par See Also
            
    - GetMeasureVRange() - Retrieves the measure voltage range.
    */
    static void SetMeasureVRange    (const PinML& Pins, const FloatM&   Vrange);
    /** See @ref SetMeasureVRange() */
    static void SetMeasureVRange    (const PinML& Pins, const FloatM1D& Vrange);

    /**
    @par Synopsis
    - CPMU.SetMeasureIRange (Pins,
    Irange);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Irange }
         @cell{ I }
         @cell{ Measure current range }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement sets the measure current range for the given VI
    pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Irange }
         @cell{ VI_MEASURE_I_SPEC }
         @cell{ The maximum positive or minimum negative current
                value the range should accommodate. The actual
                range is chosen to be as close as possible but
                encompassing this value. In the case when the
                value exceeds the specification of the instrument\,
                the closest range is chosen and no fault is set.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetMeasureIRange (MyPins, 5mA);
    @endcode
    
    @par See Also
            
    - GetMeasureIRange() - Retrieves the measure current range.
    */
    static void SetMeasureIRange    (const PinML& Pins, const FloatM&   Irange);
    /** See @ref SetMeasureIRange() */
    static void SetMeasureIRange    (const PinML& Pins, const FloatM1D& Irange);

    /**
    @par Synopsis
    - CPMU.SetMeasureSamples
    (Pins, Samples);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples in a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement sets the number of samples in a measurement for
    the CPMUs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ VI_MEASURE_SAMPLES_SPEC }
         @cell{ A positive value representing the number samples in a measurement. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetMeasureSamples (MyPins, 100);
    @endcode
    
    @par See Also
            
    - GetMeasureSamples() - Retrieves the number of requested measure samples.
    */
    static void SetMeasureSamples   (const PinML& Pins, const UnsignedM&   Samples);
    /** See @ref SetMeasureSamples() */
    static void SetMeasureSamples   (const PinML& Pins, const UnsignedM1D& Samples);

    /**
    @par Synopsis
    - CPMU.SetMeasureDelay (Pins, Delay);

    @starttable
      @startrow
          @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Delay }
         @cell{ I }
         @cell{ Inter-sample delay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement sets the delay between each two samples in a multi-sample
    measurement for the CPMUs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Delay }
         @cell{ VI_MEASURE_DELAY_SPEC }
         @cell{ A non-negative value representing the delay between samples in a measurement. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    CPMU.SetMeasureDelay (MyPins, 5usec);
    @endcode
    
    @par See Also
            
    - GetMeasureDelay() - Retrieves the measure delay.
    */
    static void SetMeasureDelay     (const PinML& Pins, const FloatM&   Delay);
    /** See @ref SetMeasureDelay() */
    static void SetMeasureDelay     (const PinML& Pins, const FloatM1D& Delay);

    /**
    @par Synopsis
    - CPMU.SetMeasureMethod(Method);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ MeasureMethodS Method }
         @cell{ I }
         @stackcell2{ #MEASURE_SERIAL, #MEASURE_PARALLEL }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description
    This statement sets the measure method. It affects the following
    statements: MeasureVAverage(), MeasureVSamples(), MeasureIAverage(),
    MeasureISamples().
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Method }
         @emptycell
         @cell{ Measurement method.
                - #MEASURE_PARALLEL indicates
                that the measurements should be taken in parallel
                where possible for optimal performance. This
                is the default method.
                - #MEASURE_SERIAL indicates that the measurements should be serialized.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
    CPMU.SetMeasureMethod
    (MEASURE_PARALLEL);
    @endcode
    
    @par See Also
            
    - GetMeasureMethod() - Retrieves the measure method.
            
    - InitializeMeasure() - Sets the measure settings to their defaults.
    */
    static void SetMeasureMethod    (const MeasureMethodS& Method);

    /**
    @par Synopsis
    - CPMU.InitializeMeasure(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement initializes the measure setup for the CPMUs
    identified by the given pins with the default values as follows.
            
    - Number of samples - 1
            
    - Inter-sample delay - 0sec
            
    - Measure range - maximum open
            
    - Invalid measure value - #UTL_FAIL_VALUE
            
    - Measure method - #MEASURE_PARALLEL

    Note that the range change can affect the output current
    capability of the instrument in force voltage mode and also contribute with an
    unnecessary overhead if a subsequent range change is needed. In those cases
    selectively defining the measure setup may be more appropriate. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    CPMU.InitializeMeasure (MyPins);
    @endcode
    
    @par See Also
    - Initialize()
    */
    static void InitializeMeasure   (const PinML& Pins);

    /**
    @par Synopsis
    - CPMU.ClearMeasurements
    (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement clears the measurement FIFO for the CPMUs
    identified by the given pins. It should be used with Measure() to
    start a new series of measurements. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    CPMU.ClearMeasurements (MyPins);
    @endcode
    
    @par See Also
            
    - Measure() - A composite measure statement.
    */
    static void ClearMeasurements   (const PinML& Pins);

    /**
    @par Synopsis
    - CPMU.Measure (Pins, ForceMeasureType,
    MeasureMethod, ForceValue, 
     ClampMaxValue,
    ClampMinValue, ConnectSequence, SettlingDelay, 
     MeasureRange,
    MeasureMode, Samples, MeasureDelay);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIForceMeasureTypeS ForceMeasureMode }
         @cell{ I }
         @stackcell4{ #VI_FORCE_V_MEASURE_I, #VI_FORCE_I_MEASURE_V, #VI_FORCE_V_MEASURE_V, #VI_FORCE_I_MEASURE_I }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
      @endrow
      @startrow
         @cell{ MeasureMethodS MeasureMethod }
         @cell{ I }
         @stackcell2{ #MEASURE_PARALLEL, #MEASURE_SERIAL }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ FloatM1D ForceValue }
         @cell{ I }
         @cell{ Voltage or current to force }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampMaxValue }
         @cell{ I }
         @cell{ Upper current or voltage clamp }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D ClampMinValue }
         @cell{ I }
         @cell{ Lower current or voltage clamp }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIConnectSequenceS ConnectSequence }
         @cell{ I }
         @stackcell3{ #VI_MAKE_BEFORE_BREAK, #VI_BREAK_BEFORE_MAKE, #VI_NO_BREAK }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
      @endrow
      @startrow
         @cell{ FloatS SettlingDelay }
         @cell{ I }
         @cell{ A settling delay after establishing the connection }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D MeasureRange }
         @cell{ I }
         @cell{ Measure range value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ VIMeasureModeM1D MeasureMode }
         @cell{ I }
         @stackcell2{ #VI_MEASURE_AVERAGE, #VI_MEASURE_SAMPLES }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
      @startrow
         @cell{ UnsignedM1D Samples }
         @cell{ I }
         @cell{ The number of samples in a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D MeasureDelay }
         @cell{ I }
         @cell{ Inter-sample delay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This composite measure statement offers the following features
    that the others don't.
            
    Performs measurements on multiple pins by serializing to overcome
    hardware constraints.
            
    Use in a hardware sequence and obtaining the results after the
    sequence execution. This is valid for OVI, which utilizes a measure FIFO to
    store the results.
            
    This approach is less prone to test order dependency issues that
    are due to partial setups.

    The routine will connect, force, measure, and disconnect the
    specified pins using the available CPMUs and serialize when that process uses
    resources that do not allow parallel execution. The user can also force
    serialization in order to meet the DUT power rating. For OVI multiple
    measurements can be collected and stored in a FIFO during a hardware sequence
    and subsequently read back. To start a new sequence of measurements, the ClearMeasurements()
    statements should be used to clear the FIFO.

    If the measurement returns multiple results per pin as in the
    #VI_MEASURE_SAMPLES mode, the ReadMeasureSamples() statement can be
    used to retrieve all samples or the ReadMeasureAverage() routine can
    be used to retrieve the average. The ReadMeasureGanged() routine can
    be used to obtain a ganged result per site.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ ForceMeasureType }
         @emptycell
         @cell{ Force type:
                - #VI_FORCE_V_MEASURE_I will put
                the instrument into force-voltage/measure-current
                mode.
                - #VI_FORCE_I_MEASURE_V will put
                the instrument into force-current/measure-voltage mode.
                - #VI_FORCE_V_MEASURE_V will put
                the instrument into force-voltage/measure-voltage
                mode.
                - #VI_FORCE_I_MEASURE_I will put
                the instrument into force-current/measure-current mode. }
      @endrow
      @startrow
         @cell{ MeasureMethod }
         @emptycell
         @cell{ Measurement method.
                - #MEASURE_PARALLEL indicates
                that the measurements should be taken in parallel
                where possible for optimal performance.    
                - #MEASURE_SERIAL indicates that the measurements should be serialized. }
      @endrow
      @startrow
         @cell{ ForceValue }
         @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
         @cell{ The voltage or current to be forced.  }
      @endrow
      @startrow
         @cell{ ClampMaxValue }
         @cell{ VI_CLAMP_IMAX_SPEC VI_CLAMP_VMAX_SPEC }
         @cell{ This is a positive value that indicates the source
                current clamp for instruments that support separate
                clamps in force-voltage mode or a voltage indicating
                the upper voltage clamp in force current mode.  }
      @endrow
      @startrow
         @cell{ ClampMinValue }
         @cell{ VI_CLAMP_IMIN_SPEC }
         @cell{ This is a negative value that indicates the sink
                current clamp in force-voltage mode or a voltage
                indicating the lower voltage clamp in force
                current mode. For instruments that don't support
                separate clamps the absolute value of this parameter
                must be equal to <i>ClampMaxValue</i>\, otherwise a fault will be generated. }
      @endrow
      @startrow
         @cell{ ConnectSequence }
         @emptycell
         @cell{ Connection sequence. It indicates the order in which
                the CPMU and the primary resource of the pin
                (digital\, AWG\, DIG) will be connected and
                disconnected.
                - #VI_MAKE_BEFORE_BREAK
                indicates that the CPMU resource will be connected
                before the primary resource is disconnected
                and the reverse sequence will be applied after
                the measurement.
                - #VI_BREAK_BEFORE_MAKE
                indicates that the primary resource will be
                disconnected before the CPMU resource is connected
                and the reverse sequence will be applied after
                the measurement.
                - #VI_NO_BREAK indicates
                that the primary resource connection will not be touched. }
      @endrow
      @startrow
         @cell{ SettlingDelay }
         @emptycell
         @cell{ A settling delay to be performed right before taking
                the measurement. A default settling delay is
                added to this user-defined value so that a zero
                will result into the minimum settling delay assuming no load at the pin. }
      @endrow
      @startrow
         @cell{ MeasureRange }
         @cell{ VI_MEASURE_V_SPEC VI_MEASURE_I_SPEC }
         @cell{ The maximum positive or minimum negative value the
                measure range should accommodate. The actual
                range is chosen to be as close as possible but
                encompassing this value. In the case when the
                value exceeds the specification of the instrument\,
                the closest range is chosen and no fault is set.  }
      @endrow
      @startrow
         @cell{ MeasureMode }
         @cell{ VI_MEASURE_MODE_SPEC }
         @cell{ A measure mode. 
                - #VI_MEASURE_AVERAGE indicates that
                the instrument should compute the average on
                the fly if possible\, in order to limit the
                data transfer time. It will not be possible
                to read the individual samples in this mode.
                This is the default mode of operation.
                - #VI_MEASURE_SAMPLES
                indicates that the instrument should collect
                the measurement samples and make them available
                for reading. An average can still be obtained
                at read time with the ReadMeasureAverage() statement. }
      @endrow
      @startrow
         @cell{ Samples }
         @cell{ VI_MEASURE_SAMPLES_SPEC }
         @cell{ A positive value representing the number samples in a measurement. }
      @endrow
      @startrow
         @cell{ MeasureDelay }
         @cell{ VI_MEASURE_DELAY_SPEC }
         @cell{ A non-negative value representing the delay between samples in a measurement. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
    for the specified CPMUs.
    
    @par Examples
    @code
    // An average measure of 100 samples, delayed by 10usec:
    CPMU.ClearMeasurements (MyPins);
    CPMU.Measure (MyPins, VI_FORCE_V_MEASURE_I,
      MEASURE_PARALLEL, 15V, 100mA, -100mA, 
      VI_BREAK_BEFORE_MAKE, 5msec, 50mA, 
      VI_MEASURE_AVERAGE, 100, 10usec);
    FloatM1D Result;
    CPMU.ReadMeasureAverage (MyPins, Result, 10mA); 
    @endcode
    
    @par See Also
            
    - ClearMeasurements() - Clears the measurement FIFO.
            
    - ReadMeasureAverage() - Returns an average per pin.
            
    - ReadMeasureSamples() - Returns an array of samples per pin.
            
    - ReadMeasureGanged() - Returns a ganged result per site.
    */
    static void Measure (const PinM& Pins, const VIForceMeasureTypeS& ForceMeasureMode,
                         const MeasureMethodS& MeasureMethod, const FloatM& ForceValue,
                         const FloatM& ClampMaxValue, const FloatM& ClampMinValue, 
                         const VIConnectSequenceS& ConnectSequence,
                         const FloatS& SettlingDelay, const FloatM& MeasureRange, 
                         const VIMeasureModeS& MeasureMode, const UnsignedM& Samples,
                         const FloatM& MeasureDelay);
    /** See @ref Measure() */
    static void Measure (const PinML& Pins, const VIForceMeasureTypeS& ForceMeasureMode,
                         const MeasureMethodS MeasureMethod, const FloatM1D ForceValue,
                         const FloatM1D ClampMaxValue, const FloatM1D ClampMinValue, 
                         const VIConnectSequenceS ConnectSequence,
                         const FloatS& SettlingDelay, const FloatM1D& MeasureRange,
                         const VIMeasureModeS& MeasureMode, const UnsignedM1D& Samples,
                         const FloatM1D& MeasureDelay);

    // Measure Get
    /**
    @par Synopsis
    - Value = CPMU.GetInvalidMeasureValue (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Invalid measure value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the invalid measure value for the CPMUs
    identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ An invalid result  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D Value = CPMU.GetInvalidMeasureValue
    (MyPins);
    @endcode
    
    @par See Also
            
    - SetInvalidMeasureValue() - Sets the invalid measure value.
    */
    static FloatM      GetInvalidMeasureValue (const PinM&  Pins);
    /** See @ref GetInvalidMeasureValue() */
    static FloatM1D    GetInvalidMeasureValue (const PinML& Pins);

    /**
    @par Synopsis
    - Vrange = CPMU.GetMeasureVRange(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Measure voltage range setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the measure voltage range settings for
    the CPMUs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_V_SPEC }
         @cell{ The measure voltage range setting as passed by the user. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyVrange = CPMU.GetMeasureVRange
    (MyPins);
    @endcode
    
    @par See Also
            
    - SetMeasureVRange() -Sets the measure voltage range.
    */
    static FloatM      GetMeasureVRange    (const PinM&  Pins);
    /** See @ref GetMeasureVRange() */
    static FloatM1D    GetMeasureVRange    (const PinML& Pins);

    /**
    @par Synopsis
    - Irange = CPMU.GetMeasureIRange(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Measure current range setting }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the measure current range settings of the
    CPMUs identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_I_SPEC }
         @cell{ The measure current range setting as passed by the user. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D MyIrange = CPMU.GetMeasureIRange
    (MyPins);
    @endcode
    
    @par See Also
            
    - SetMeasureIRange() -Sets the measure current range.
    */
    static FloatM      GetMeasureIRange    (const PinM&  Pins);
    /** See @ref GetMeasureIRange() */
    static FloatM1D    GetMeasureIRange    (const PinML& Pins);

    /**
    @par Synopsis
    - Samples = CPMU.GetMeasureSamples(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ UnsignedM1D }
         @cell{ O }
         @cell{ The number of samples in a measurement }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the number of requested samples in a
    measurement for the CPMUs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_SAMPLES_SPEC }
         @cell{ A positive number of samples requested in a measurement. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    UnsignedM1D Samples = CPMU.GetMeasureSamples
    (MyPins);
    @endcode
    
    @par See Also
            
    - SetMeasureSamples() - Sets the measure samples.
    */
    static UnsignedM   GetMeasureSamples   (const PinM&  Pins);
    /** See @ref GetMeasureSamples() */
    static UnsignedM1D GetMeasureSamples   (const PinML& Pins);

    /**
    @par Synopsis
    
    - Delay = CPMU.GetMeasureDelay(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Inter-sample delay }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement returns the delay between each two samples in a
    multi-sample measurement for the CPMUs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_DELAY_SPEC }
         @cell{ A non-negative value representing the delay between
                samples in a measurement. A zero will be returned
                for instruments that do not support this delay feature. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    FloatM1D Delay = CPMU.GetMeasureDelay
    (MyPins);
    @endcode
    
    @par See Also
            
    - SetMeasureDelay() - Sets the measure delay.
     
    */
    static FloatM      GetMeasureDelay     (const PinM&  Pins);
    /** See @ref GetMeasureDelay() */
    static FloatM1D    GetMeasureDelay     (const PinML& Pins);
    /**
    @par Synopsis
    
    - Method = CPMU.GetMeasureMethod ();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ MeasureMethodS }
         @cell{ O }
         @stackcell2{ #MEASURE_SERIAL, #MEASURE_PARALLEL }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description
              
    This statement returns the measure method. 
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Measurement method.
                - #MEASURE_PARALLEL indicates
                that the measurements will be taken in parallel
                where possible for optimal performance.    
                - #MEASURE_SERIAL indicates that the measurements will be serialized. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
    MeasureMethodS Method = CPMU.GetMeasureMethod();
    @endcode
    
    @par See Also
            
    - SetMeasureMethod() - Sets the measure method.
     
    */
    static MeasureMethodS GetMeasureMethod     ();

    /**
    @par Synopsis
    - Type = CPMU.GetMeasureType(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ VIMeasureTypeM1D  }
         @cell{ O }
         @stackcell3{ #VI_MEASURE_UNDEFINED, #VI_MEASURE_V, #VI_MEASURE_I }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
      @endrow
    @endtable
    
    @par Description

    This statement returns the last measure type for the CPMUs
    identified by the given pins. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_TYPE_SPEC }
         @cell{ A measure type.
                - #VI_MEASURE_V indicates a
                voltage measurement.
                - #VI_MEASURE_I indicates
                a current measurement.
                - #VI_MEASURE_UNDEFINED
                indicates that no measurement has been performed yet. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    VIMeasureTypeM1D Type = CPMU.GetMeasureType
    (MyPins);
    @endcode
    
    @par See Also
            
    - Measure() - A composite measure statement.
     
    */
    static VIMeasureTypeM   GetMeasureType (const PinM&  Pins);
    /** See @ref GetMeasureType() */
    static VIMeasureTypeM1D GetMeasureType (const PinML& Pins);

    /**
    @par Synopsis
    - Mode = CPMU.GetMeasureMode(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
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
      @endrow
      @startrow
         @cell{ VIMeasureModeM1D Mode }
         @cell{ O }
         @stackcell2{ #VI_MEASURE_AVERAGE, #VI_MEASURE_SAMPLES }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
      @endrow
    @endtable
    
    @par Description

    This statement returns the last measure mode for the CPMUs
    identified by the given pins. The result is irrelevant if no measurement has
    been performed yet.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ VI_MEASURE_MODE_SPEC }
         @cell{ A measure mode. 
                - #VI_MEASURE_AVERAGE indicates that
                the instrument will compute the average on the
                fly if possible\, in order to limit the data
                transfer time. It will not be possible to read
                the individual samples in this mode. This is
                the default mode of operation.
                - #VI_MEASURE_SAMPLES
                indicates that the instrument will collect the
                measurement samples and make them available
                for reading. An average can still be obtained
                at read time with the ReadMeasurementAverage() statement. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    VIMeasureModeM1D Mode = CPMU.GetMeasureMode
    (MyPins);
    @endcode
    
    @par See Also
            
    - Measure() - A composite measure statement.
    */
    static VIMeasureModeM   GetMeasureMode (const PinM&  Pins);
    /** See @ref GetMeasureMode() */
    static VIMeasureModeM1D GetMeasureMode (const PinML& Pins);
    /** @} */

    /** @defgroup MEAS_READ Measure Read
    @{
    @ingroup CPMUAPIs
    */
	
    /**
    @par Synopsis
    - CPMU.MeasureVAverage (Pins, Result,
    SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Result }
         @cell{ O }
         @cell{ The measured average voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement measures the average voltage on the CPMUs
    identified by the given pins. It requires all measurement setup parameters
    (range, samples, delay) to be set prior to the measurement. The InitializeMeasure()
    method can be used to establish the default settings. 

    This routine will not alter the connection state of the CPMUs,
    i.e. all pins must have been previously connected to the CPMUs. 

    Note that the behavior of this routine depends on the measure
    method established with the InitializeMeasure() or SetMeasureMethod()
    calls. If the method is equal to #MEASURE_SERIAL, for each pin all active sites
    will be measured in order before traversing to the next pin. If the method is
    equal to #MEASURE_PARALLEL, the driver will attempt to parallelize as much as
    possible based on resource availability and the order of pins and sites is not
    guaranteed, unless the measurement can be accomplished entirely in parallel.

    If the pin group contains a mix of resources of different
    instruments, the serialization order between the instruments is not guaranteed.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ VI_MEASURE_V_SPEC }
         @cell{ An array of multi-site values\, one for each pin\, representing the average voltage. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    // A single measure of one sample:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureVRange (MyPins, 5V);
    FloatM1D Vout;
    CPMU.MeasureVAverage (MyPins, Vout, 2.5V);
     
    // An average of 100 samples:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureVRange (MyPins, 5V);
    CPMU.SetMeasureSamples (MyPins, 100);
    CPMU.MeasureVAverage (MyPins, Vout, 2.5V);
     
    // An average of 100 samples, delayed by 10usec each:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureVRange (MyPins, 5V);
    CPMU.SetMeasureSamples (MyPins, 100);
    CPMU.SetMeasureDelay (MyPins, 10usec);
    CPMU.MeasureVAverage (MyPins, Vout, MySimulatedArray);
    @endcode
    
    @par See Also
            
    - InitializeMeasure() - Sets the measure settings to their defaults.
            
    - SetMeasureSamples() - Sets the number of samples in a measurement.
            
    - SetMeasureDelay() - Sets the inter-sample delay in a measurement.
            
    - SetMeasureVrange() - Sets the measure voltage range.
    */
    static void MeasureVAverage    (const PinM&  pins, FloatM&   Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureVAverage() */
    static void MeasureVAverage    (const PinML& pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureVAverage() */
    static void MeasureVAverage    (const PinML& pins, FloatM1D& Result, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis
    - CPMU.MeasureVSamples (Pins, Result,
    SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D Result }
         @cell{ O }
         @cell{ An array of measured voltage samples }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement takes multiple voltage samples on the CPMUs
    identified by the given pins and returns them in a two-dimensional multi-site
    array. The first dimension corresponds to the pin index and the second one is
    the sample index. It requires all measurement setup parameters (range, samples,
    delay) to be set prior to the measurement. The InitializeMeasure()
    method can be used to establish the default settings. 

    If the number of samples collected is not the same for all
    identified CPMUs, the minor dimension of the result will correspond to the
    maximum number of samples taken per channel and the other per-channel results
    will be padded with the invalid value (see SetInvalidMeasureValue()).

    This routine will not alter the connection state of the CPMUs,
    i.e. all pins must have been previously connected to the CPMUs. 

    Note that the behavior of this routine depends on the measure
    method established with the InitializeMeasure() or SetMeasureMethod()
    calls. If the method is equal to #MEASURE_SERIAL, for each pin all active sites
    will be measured in order before traversing to the next pin. If the method is
    equal to #MEASURE_PARALLEL, the driver will attempt to parallelize as much as
    possible based on resource availability and the order of pins and sites is not
    guaranteed, unless the measurement can be accomplished entirely in parallel.

    If the pin group contains a mix of resources of different
    instruments, the serialization order between the instruments is not guaranteed.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ VI_MEASURE_V_SPEC }
         @cell{ A two-dimensional array of multi-site values\, representing the voltage samples for each pin. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    // A measure of 100 samples:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureVRange (MyPins, 5V);
    CPMU.SetMeasureSamples (MyPins, 100);
    FloatM2D Vsamples;
    CPMU.MeasureVSamples (MyPins, Samples, 2.5V);
    @endcode
    
    @par See Also
            
    - InitializeMeasure() - Sets the measure settings to their defaults.
            
    - SetMeasureSamples() - Sets the number of samples in a measurement.
            
    - SetMeasureDelay() - Sets the inter-sample delay in a measurement.
            
    - SetMeasureVRange() - Sets the measure voltage range.
            
    - SetInvalidMeasureValue() - Defines the invalid measure value.
    */
    static void MeasureVSamples    (const PinM&  pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureVSamples() */
    static void MeasureVSamples    (const PinM&  pins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    /** See @ref MeasureVSamples() */
    static void MeasureVSamples    (const PinML& pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureVSamples() */
    static void MeasureVSamples    (const PinML& pins, FloatM2D& Result, const FloatM2D& SimulatedValue);

    /**
    @par Synopsis
    - CPMU.MeasureIAverage (Pins, Result,
    SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Result }
         @cell{ O }
         @cell{ The measured average current }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement measures the average current through the CPMUs
    identified by the given pins. It requires all measurement setup parameters
    (range, samples, delay) to be set prior to the measurement. The InitializeMeasure()
    method can be used to establish the default settings. 

    This routine will not alter the connection state of the CPMUs,
    i.e. all pins must have been previously connected to the CPMUs. 

    Note that the behavior of this routine depends on the measure
    method established with the InitializeMeasure() or SetMeasureMethod()
    calls. If the method is equal to #MEASURE_SERIAL, for each pin all active sites
    will be measured in order before traversing to the next pin. If the method is
    equal to #MEASURE_PARALLEL, the driver will attempt to parallelize as much as
    possible based on resource availability and the order of pins and sites is not
    guaranteed, unless the measurement can be accomplished entirely in parallel.

    If the pin group contains a mix of resources of different
    instruments, the serialization order between the instruments is not guaranteed.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ VI_MEASURE_I_SPEC }
         @cell{ An array of multi-site values\, one for each pin\, representing the average current. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code

    // A single measure of one sample:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureIRange (MyPins, 5mA);
    FloatM1D Iout;
    CPMU.MeasureIAverage (MyPins, Iout, 2.5uA);
     
    // An average of 100 samples:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureIRange (MyPins, 5mA);
    CPMU.SetMeasureSamples (MyPins, 100);
    CPMU.MeasureIAverage (MyPins, Iout, 2.5uA);
     
    // An average of 100 samples, delayed by 10usec each:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureIRange (MyPins, 5mA);
    CPMU.SetMeasureSamples (MyPins, 100);
    CPMU.SetMeasureDelay (MyPins, 10usec);
    CPMU.MeasureIAverage (MyPins, Iout, MySimulatedArray);
    @endcode
    
    @par See Also
            
    - InitializeMeasure() - Sets the measure settings to their defaults.
            
    - SetMeasureSamples() - Sets the number of samples in a measurement.
            
    - SetMeasureDelay() - Sets the inter-sample delay in a measurement.
            
    - SetMeasureIRange() - Sets the measure current range.
    */
    static void MeasureIAverage    (const PinM&  pins, FloatM&   Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureIAverage() */
    static void MeasureIAverage    (const PinML& pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureIAverage() */
    static void MeasureIAverage    (const PinML& pins, FloatM1D& Result, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis
    - CPMU.MeasureISamples (Pins, Result,
    SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D Result }
         @cell{ O }
         @cell{ An array of measured current samples }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement takes multiple current samples on the CPMUs
    identified by the given pins and returns them in a two-dimensional multi-site
    array. The first dimension corresponds to the pin index and the second one is
    the sample index. It requires all measurement setup parameters (range, samples,
    delay, trigger, etc.) to be set prior to the measurement. The InitializeMeasure()
    method can be used to establish the default settings. 

    If the number of samples collected is not the same for all
    identified CPMUs, the minor dimension of the result will correspond to the
    maximum number of samples taken per channel and the other per-channel results
    will be padded with the invalid value (see SetInvalidMeasureValue()).

    This routine will not alter the connection state of the CPMUs,
    i.e. all pins must have been previously connected to the CPMUs. 

    Note that the behavior of this routine depends on the measure
    method established with the InitializeMeasure() or SetMeasureMethod()
    calls. If the method is equal to #MEASURE_SERIAL, for each pin all active sites
    will be measured in order before traversing to the next pin. If the method is
    equal to #MEASURE_PARALLEL, the driver will attempt to parallelize as much as
    possible based on resource availability and the order of pins and sites is not
    guaranteed, unless the measurement can be accomplished entirely in parallel.

    If the pin group contains a mix of resources of different
    instruments, the serialization order between the instruments is not guaranteed.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ VI_MEASURE_I_SPEC }
         @cell{ A two-dimensional array of multi-site values\, representing the current samples for each pin. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    // A measure of 100 samples:
    CPMU.InitializeMeasure (MyPins);
    CPMU.SetMeasureIRange (MyPins, 5mA);
    CPMU.SetMeasureSamples (MyPins, 100);
    FloatM2D Isamples;
    CPMU.MeasureISamples (MyPins, Result, 2.5mA);
    @endcode
    
    @par See Also
            
    - InitializeMeasure() - Sets the measure settings to their defaults.
            
    - SetMeasureSamples() - Sets the number of samples in a measurement.
            
    - SetMeasureDelay() - Sets the inter-sample delay in a measurement.
            
    - SetMeasureIRange() - Sets the measure current range.
            
    - SetInvalidMeasureValue() - Defines the invalid measure value.
     
    */
    static void MeasureISamples    (const PinM&  pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureISamples() */
    static void MeasureISamples    (const PinM&  pins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    /** See @ref MeasureISamples() */
    static void MeasureISamples    (const PinML& pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    /** See @ref MeasureISamples() */
    static void MeasureISamples    (const PinML& pins, FloatM2D& Result, const FloatM2D& SimulatedValue);

    /**
    @par Synopsis
    - CPMU.ReadMeasureAverage
    (Pins, Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Result }
         @cell{ O }
         @cell{ Average measurement result }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement must be used in conjunction with Measure()
    obtain an average value for each pin/site.

    If the measurement has been started in #VI_MEASURE_SAMPLES mode,
    an average will be computed and returned.

    For instruments that utilize a FIFO (OVI), it is possible to
    read the results of a given measurement for a subset of pins. The driver keeps
    track of which results have been read from the FIFO and emulates a per-channel
    FIFO even if it's a shared resource on the board. Each read for a channel will
    advance the FIFO so that a subsequent read can obtain the next result for the
    channel. If all measurements have been read from a FIFO, the FIFO will be
    cleared and prepared for a new measurement. Otherwise the ClearMeasurements()
    statement must be issued to do that.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ VI_MEASURE_V_SPEC VI_MEASURE_I_SPEC }
         @cell{ An average voltage or current result depending on the measure type. }
      @endrow
    @endtable
    
    @par Context
    It can only be used
    after a call to Measure() for the given pins.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_INVALID_CONTEXT     - An attempt is made to read measurement results and the last measurement for
    the given pins has not been started with Measure().
            
    - #ERR_INSUFFICIENT_DATA     - An attempt is made to read measurement results beyond the end of the FIFO.
    
    @par Examples
    @code
    // Do measurement 1:
    CPMU.ClearMeasurements (MyPins);
    CPMU.Measure (MyPins,
      VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, 
      15V, 100mA, -100mA, VI_BREAK_BEFORE_MAKE, 5msec, 
      50mA, VI_MEASURE_AVERAGE, 100, 10usec);
     
    // Do measurement 2:
    CPMU.Measure (MyPins,
    VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, 
      15V, 100mA, -100mA, VI_BREAK_BEFORE_MAKE, 5msec, 
      50mA, VI_MEASURE_AVERAGE, 100, 10usec);
     
    // Read the results:
    FloatM1D I1, I2;
    CPMU.ReadMeasureAverage (MyPins, I1, 25mA); 
    CPMU.ReadMeasureAverage (MyPins, I2, 25mA); 
    @endcode
    
    @par See Also
            
    - Measure() - A composite measure statement.
            
    - ClearMeasurements() - Clears the measurement FIFO.
    */
    static void ReadMeasureAverage (const PinM&  pins, FloatM&   Result, const FloatM&   SimulatedValue);
    /** See @ref ReadMeasureAverage() */
    static void ReadMeasureAverage (const PinML& pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    /** See @ref ReadMeasureAverage() */
    static void ReadMeasureAverage (const PinML& pins, FloatM1D& Result, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis
    - CPMU.ReadMeasureGanged (Pins,
    Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM Result }
         @cell{ O }
         @cell{ Ganged measurement result }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement must be used in conjunction with Measure()
    to obtain a ganged value for each site, i.e. a sum of the values for all
    pins.

    If the measurement has been started in #VI_MEASURE_SAMPLES mode,
    an average will be computed for each pin and added to the ganged result.

    For instruments that utilize a FIFO (OVI), it is possible to
    read the results of a given measurement for a subset of pins. The driver keeps
    track of which results have been read from the FIFO and emulates a per-channel
    FIFO even if it's a shared resource on the board. Each read for a channel will
    advance the FIFO so that a subsequent read can obtain the next result for the
    channel. If all measurements have been read from a FIFO, the FIFO will be
    cleared and prepared for a new measurement. Otherwise the ClearMeasurements()
    statement must be issued to do that.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ VI_MEASURE_V_SPEC VI_MEASURE_I_SPEC }
         @cell{ A multi-site ganged voltage or current result depending on the measure type. }
      @endrow
    @endtable
    
    @par Context
    It can only be used
    after a call to Measure() for the given pins.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_INVALID_CONTEXT     - An attempt is made to read measurement results and the last measurement for
    the given pins has not been started with Measure().
            
    - #ERR_INSUFFICIENT_DATA     - An attempt is made to read measurement results beyond the end of the FIFO.
    
    @par Examples
    @code
    // Perform a ganged leakage current measurement:
    CPMU.ClearMeasurements (MyPins);
    CPMU.Measure (MyPins,
      VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, 
      VI_BREAK_BEFORE_MAKE, 5msec, 1uA,
      VI_MEASURE_AVERAGE, 100, 10usec);
    FloatM Itotal;
    CPMU.ReadMeasureGanged (MyPins, Itotal, 0.5uA); 
    @endcode
    
    @par See Also
            
    - Measure() - A composite measure statement.
            
    - ClearMeasurements() - Clears the measurement FIFO.
    */
    static void ReadMeasureGanged  (const PinML& pins, FloatM&   Result, const FloatM&   SimulatedValue);
    /**
    @par Synopsis
    - CPMU.ReadMeasureSamples
    (Pins, Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D Result }
         @cell{ O }
         @cell{ Array of measurement samples }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM2D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    This statement must be used in conjunction with Measure()
    to obtain an array of values for each pin/site.

    
    If the number of samples collected is not the same for all pins
    and sites, the minor dimension of the result will correspond to the maximum
    number of samples taken per channel and the other per-channel results will be
    padded with the invalid value (see SetInvalidMeasureValue()).

    For instruments that utilize a FIFO (OVI), it is possible to
    read the results of a given measurement for a subset of pins. The driver keeps
    track of which results have been read from the FIFO and emulates a per-channel
    FIFO even if it's a shared resource on the board. Each read for a channel will
    advance the FIFO so that a subsequent read can obtain the next result for the
    channel. If all measurements have been read from a FIFO, the FIFO will be
    cleared and prepared for a new measurement. Otherwise the ClearMeasurements()
    statement must be issued to do that.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is
                returned back as a measurement result if it's
                not overridden by an active simulator database.
                If #UTL_VOID is passed\, the instrument drivers
                will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ VI_MEASURE_V_SPEC VI_MEASURE_I_SPEC }
         @cell{ An array of voltage or current samples depending on the measure type. }
      @endrow
    @endtable
    
    @par Context
    It can only be used
    after a call to Measure() for the given pins.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_INVALID_CONTEXT     - An attempt is made to read measurement results and the last measurement for
    the given pins has not been started with Measure().
            
    - #ERR_TYPE_MISMATCH     - An attempt is made to read measurement results and the measure mode is
    #VI_MEASURE_AVERAGE, which returns a single result per channel.
            
    - #ERR_INSUFFICIENT_DATA     - An attempt is made to read measurement results beyond the end of the FIFO.
    
    @par Examples
    @code
    CPMU.ClearMeasurements (MyPins);
    CPMU.Measure (MyPins,
      VI_FORCE_V_MEASURE_I, MEASURE_PARALLEL, 
      15V, 1mA, -1mA, VI_BREAK_BEFORE_MAKE, 5msec, 
      1uA, VI_MEASURE_SAMPLES, 100, 10usec);
    // Read the results:
    FloatM2D Isamples;
    CPMU.ReadMeasureSamples (MyPins, Isamples, 1uA); 
    @endcode
    
    @par See Also
            
    - Measure() - A composite measure statement.
            
    - ClearMeasurements() - Clears the measurement FIFO.
    */
    static void ReadMeasureSamples (const PinM&  pins, FloatM1D& Result, const FloatM&   SimulatedValue);
    /** See @ref ReadMeasureSamples() */
    static void ReadMeasureSamples (const PinM&  pins, FloatM1D& Result, const FloatM1D& SimulatedValue);
    /** See @ref ReadMeasureSamples() */
    static void ReadMeasureSamples (const PinML& pins, FloatM2D& Result, const FloatM&   SimulatedValue);
    /** See @ref ReadMeasureSamples() */
    static void ReadMeasureSamples (const PinML& pins, FloatM2D& Result, const FloatM1D& SimulatedValue);
    /** See @ref ReadMeasureSamples() */
    static void ReadMeasureSamples (const PinML& pins, FloatM2D& Result, const FloatM2D& SimulatedValue);


    /** @} */

    /** @defgroup MISC Miscellaneous
    @{
    @ingroup CPMUAPIs
    */
    // Miscellaneous Execute
    /**
    @par Synopsis
    - CPMU.Initialize (Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description
    This statement initializes the CPMUs identified by the given
    pins with the default values as follows. 
            
    - Connect state - #CONNECT_OFF
            
    - Switch mode - #VI_SWITCH_AUTO
            
    - Gate state - #VI_GATE_OFF_LOZ
            
    - Voltage and current clamps - maximum open
            
    - Force value - 0A in the minimum range 
            
    - Measure range - maximum open
            
    - Number of measure samples - 1
            
    - Inter-sample measure delay - 0sec
            
    - Invalid measure value - #UTL_FAIL_VALUE
            
    - Measure method - #MEASURE_PARALLEL
            
    - Timeout - 1sec
    
    This is the condition of the CPMU instruments upon program load,
    after each program run, and upon system reset. Note that the following
    additional settings are applied to all CPMUs upon program load to ensure the VI
    features that are not exposed to the user through the CPMU syntax are properly
    configured.
            
    - Measure sense state (if applicable) - #CONNECT_OFF
            
    - Gate mode - #VI_GATE_NO_AUTO_OFF
            
    - Gate time - 0sec
            
    - Trigger connection - disconnected 
            
    - Bandwidth - minimum overshoot otherwise
            
    - Load capacitance - 0F
            
    - Ripple connect path (if applicable) - #VI_RIPPLE_DISCONNECTED
            
    - Ripple gain (if applicable) - maximum
            
    - Measure filter mode - #VI_FILTER_BYPASS
            
    - Alarm status - cleared
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
    CPMU.Initialize (MyPins);
    @endcode
    
    @par See Also
            
    - InitializeMeasure() - Initializes the measure setup for the specified pins.
    */
    static void Initialize      (const PinML& pins);

    /**
    @par Synopsis
    - CPMU.GetConstraints (Pins,
    Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ CPMU_CONSTR Property }
         @cell{ I }
         @cell{ Parameter identifier }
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
      @endrow
      @startrow
         @cell{ FloatS1D&amp; MinConstraint }
         @cell{ O }
         @cell{ Minimum constraint }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    - CPMU.GetConstraints (Pins,
    Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @header{ FX (OVI) }
         @header{ DIGHSB (OVI) }
         @header{ AWGHSB (OVI) }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital and analog pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ CPMU_CONSTR Property }
         @cell{ I }
         @cell{ Parameter identifier }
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
      @endrow
      @startrow
         @cell{ UnsignedS1D&amp; MinConstraint }
         @cell{ O }
         @cell{ Minimum constraint }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    These statements return the constraints for the CPMUs identified
    by the given pins. For every pin the maximum constraint value is computed as
    the minimum for all sites and the minimum constraint value is computed as the
    maximum for all sites. If constraints are defined for the pins in the Package
    Tool, they will prevail over the hardware constraints. 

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
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Property }
         @emptycell
         @cell{ A parameter identifier. Note that for parameters
                that have ranges\, constraints are returned
                for the widest range.
                - CPMU_CONSTR_VFORCE - force voltage range (FloatS1D)
                - CPMU_CONSTR_IFORCE - force current range (FloatS1D)
                - CPMU_CONSTR_VCLAMP_MAX - upper voltage clamp range (FloatS1D)       
                - CPMU_CONSTR_VCLAMP_MIN - lower voltage clamp range (FloatS1D)
                - CPMU_CONSTR_ICLAMP_MAX - upper current clamp range (FloatS1D)       
                - CPMU_CONSTR_ICLAMP_MIN - lower current clamp (FloatS1D)
                - CPMU_CONSTR_VMEASURE - measure voltage range (FloatS1D)
                - CPMU_CONSTR_IMEASURE - measure current range (FloatS1D)
                - CPMU_CONSTR_MEASURE_SAMPLES - measure samples (UnsignedS1D)
                - CPMU_CONSTR_MEASURE_DELAY - measure delay (FloatS1D) }
      @endrow
      @startrow
         @cell{ MaxConstraint }
         @emptycell
         @cell{ A reference to a single-site array to hold a value
                for each pin representing the maximum constraint for the given parameter.  }
      @endrow
      @startrow
         @cell{ MinConstraint }
         @emptycell
         @cell{ A reference to a single-site array to hold a value
                for each pin representing the minimum constraint for the given parameter.  }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
            
    - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.
            
    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter identifier that is not valid for the
    specified pins.
    
    @par Examples
    @code
    FloatS1D Vforcemax, Vforcemin;
    CPMU.GetConstraints
      (MyPins, CPMU_CONSTR_VFORCE, Vforcemax, Vforcemin);
    @endcode
    
    */
    static void GetConstraints(const PinML& Pins, CPMU_CONSTR Property, UnsignedS1D& MaxConstraint,
                                UnsignedS1D& MinConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints(const PinML& Pins, CPMU_CONSTR Property, FloatS1D&    MaxConstraint,
                                FloatS1D&    MinConstraint);

    /** @} */

    /** @cond OMIT */
    static void        SetDebugTrace (const UnsignedS& Trace);

    static UnsignedS   GetDebugTrace (void);

    /** See @ref SetDebugTrace() */
    static void        SetDebugTrace (const PinML& Pins, const UnsignedS& Trace);

    /** See @ref GetDebugTrace() */
    static UnsignedS   GetDebugTrace (const PinML& Pins);
    /** @endcond */
    /** @} */

    UTL_CPMU( void );
    ~UTL_CPMU();
};
extern  UTL_CPMU CPMU;      /**< Instantiated class for @ref CPMUAPIs "CPMU.*" driver API calls */

}   // namespace UTL

#endif


