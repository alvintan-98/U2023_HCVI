#pragma once
/*************************************************************************\
* (c) Copyright 2013-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

// generic matrix driver header file - apps

#include "UnisonVars.h"
#include "GlobalEnums.h"

namespace UTL {

// UTL_MATRIX provides the API for the user
// All functions in this class must be declared as static
// No data members are allowed in this class

/** @file
@brief Defines @ref MATRIXAPIs "MATRIX.*" driver API calls */
/** @defgroup MATRIXAPIs MATRIX
@ingroup Drivers
@{
These commands are used for controlling the Smart MUX on the 
applicable instruments on the Diamond<sub>X</sub> test system.

For normal operation the instrument connection to the DUT is controlled by 
the instrument [VI | DSP | TMU | DIGITAL ] CONNECT or DISCONNECT statements.

The MATRIX API control is intended for conditions where the user wants to 
overlay or cross-connect other DUT channels or different instruments through 
the switches available for the given instrument.

Usage of the overlay mode with the single pin connect or disconnect statements allows the user 
to create arbitrary break or make operations with the MATRIX switches to cleanly 
transition the Instrument and DUT setup without inducing transients that could harm the DUT or the tester hardware.

@note
The MATRIX commands do not perform any gate or other protective
operations. It is up to the user to avoid hot switching the instruments
when making connection changes.

In cases where multiple pins are allocated to the same hardware channel,
such as a measure channel, it is up to the user to serialize the usage.
@ref SERMAP "SerMap" Adapterboard Serialization Map objects can be used 
for this purpose.

@anchor MATRIXsupport        
@par Supported Instruments on Diamond<sub>X</sub> and DxV systems

There are MATRIX APIs defined in the Unison language for use in the
Diamond<sub>X</sub> and DxV. The following table lists the instruments with the MATRIX hardware support.
      
    @starttable
      @startrow
        @header{ MATRIX Instruments }
        @stackheaderDCTMx_MATRIX
        @stackheaderHPVIx_MATRIX
        @stackheaderFPVIxFPVI_MATRIX
        @stackheaderVI1x_MATRIX
        @stackheaderATMPx_MATRIX
        @stackheaderAT1x_MATRIX
        @stackheaderPRISM_MATRIX
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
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
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
       @cell{ X-Series }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable

@anchor MATRIXusage        
<H2>Smart Mux Connections</H2>

By default, the instrument in the initialized state has all of the Smart Mux
connections open, including sense lines.
@image html smart_mux-1.gif "Default Smart Mux connections"

Although the drawings show the switches as relays, the hardware implementations
use either relays or semiconductor switches as appropriate.

<h3>Class Connect API</h3>

The instrument class <tt>Connect()</tt> API (@ref UTL_VI::Connect() "VI.Connect",
@ref UTL_DSP::Connect() "DSP.Connect", @ref UTL_TMU::Connect() "TMU.Connect", or @ref UTL_DIGITAL::Connect()
"DIGITAL.Connect") closes the instrument switches through to the Smart Mux A, B, C,
or D DUT site connection, according to the selection in the PackageTool resource
assignment for the pins and active sites.

For instruments with force and sense lines, all of the switches appropriate for
the pin are closed.

For the VI instruments operating in switch mode #VI_SWITCH_AUTO,
the VI connection operation includes the appropriate sequence of
gating off the instrument before connecting, and restoring the gate state after
connecting, to avoid hot-switching the instrument hardware.

@par Single Pin Connection

For example, if PinC is set to the instrument resource C in the PackageTool,
then <tt>Connect("PinC")</tt> will close the channel switch and the switch for
the DUT site connection at C.
@image html smart_mux-2.gif "Smart Mux connections for pin at C"

By default, the connection for PinC will disconnect any other instrument
connections. If the <tt>Connect()</tt> API includes pins which are on different
Smart Mux connections of the same channel, an error is produced.

@par Connecting to Another Instrument

The Alt paths are meant for connecting to another instrument via connections the
user makes on the loadboard. Although the Alt connections can be programmed the
same as the A, B, C, and D connections, the additional switches used mean that
instrument specifications are not always met when using the Alt connections.

For example, suppose we have another instrument we wish to connect to. We can
define a pin named "PinAltA" with an instrument resource AltA in the
PackageTool. On the loadboard we would wire the other instrument to the AltA
connection. Then <tt>Connect("PinAltA")</tt> would connect the other instrument
to PinAltA.
@image html smart_mux-3.gif "Smart Mux connections for pin at AltA"

<h3>MATRIX Connections</h3>

Other connections require the use of the @ref UTL_MATRIX "MATRIX" APIs. These
APIs can control the Smart Mux switches, but cannot open or close the instrument
switch.

@note The MATRIX commands do not perform any gate or other protective
operations. It is up to the user to avoid hot-switching the instruments when
making connection changes.

@par Connect With <tt>Overlay</tt> False

For example, suppose we have another instrument we wish to connect to PinC. We
can define a pin named "PinAltA" with an instrument resource AltA in the
PackageTool. On the loadboard we would wire the other instrument to the AltA
connection. Then, assuming we started from a disconnected state,

<tt>MATRIX.Connect("PinC", "PinAltA", false);</tt>

would connect the other instrument to PinC.
@image html smart_mux-4.gif "Smart Mux connections for pins at A and AltA"

The use of "false" for the <tt>Overlay</tt> argument means that any prior Smart
Mux connections get removed. However, @ref UTL_MATRIX::Connect() "MATRIX.Connect()" does not
open the instrument switch. Had the instrument been connected, and we didn't
want it connected, we would first use the instrument class
<tt>Disconnect("PinC")</tt> API to disconnect the instrument from PinC.

@par Connect With Overlay True

If the <tt>Overlay</tt> argument is set "true" when PinC was already connected,
then PinA and PinC can be connected, and both would connect to the other
instrument. This shorts PinA to PinC, which may or may not be what is intended.

<tt>MATRIX.Connect("PinA", "PinAltA", true);</tt>
@image html smart_mux-5.gif "Smart Mux connections for pins at A, C, and AltA"

@par Connecting to Multiple DUT Site Connections

If the instrument <tt>Connect()</tt> API includes pins which are on different Smart Mux
connections of the same channel, an error is produced. For example, if we also
have a pin PinA set to instrument resource A in the PackageTool, then
<tt>Connect("PinA+PinC")</tt> will result in an error. If this is really the desired
connection, @ref UTL_MATRIX::Connect() "MATRIX.Connect" can make it.

First use the instrument class <tt>Connect</tt> API to close the channel switch and the
switch for the DUT site connection at A. Then overlay the PinC connection using

<tt>MATRIX.Connect("PinC", "PinA", true);</tt>
@anchor smartmux_AandC
@image html smart_mux-6.gif "Smart Mux connections for pins at A and C"

@par Connect of Force and Sense Lines

By default, @ref UTL_MATRIX::Connect() "MATRIX.Connect" connects the Kelvin
force and sense lines of those pins which have them. This is the default case,
which uses Mode set to #MATRIX_MODE_TRACKING. In some cases, such as when
connecting a Kelvin instrument to a non-Kelvin instrument, it is desired to only
connect the force or only the sense. The Mode set to #MATRIX_MODE_FORCE_ONLY or
#MATRIX_MODE_SENSE_ONLY will accommodate these cases.

<tt>MATRIX.Connect("PinC", "PinA", true, MATRIX_MODE_SENSE_ONLY);</tt>

<h3>Disconnect</h3>
@par Class Disconnect API

The instrument class <tt>Disconnect()</tt> API (@ref UTL_VI::Disconnect() "VI.Disconnect",
@ref UTL_DSP::Disconnect() "DSP.Disconnect", @ref UTL_TMU::Disconnect() "TMU.Disconnect", or
@ref UTL_DIGITAL::Disconnect() "DIGITAL.Disconnect") allows disconnecting the instrument but
leaving the Smart Mux connections intact, or disconnecting everything.

For instruments with force and sense lines, all of the switches appropriate for
the pin are opened.

For the VI instruments, the disconnection includes the appropriate sequence of
gating off the instrument before disconnecting, to avoid hot-switching the
instrument hardware. 

For example if we start with the connections shown in 
@ref smartmux_AandC "Smart Mux connections for pins at A and C", 
with the instrument connected to PinA and
PinC, then <tt>Disconnect("PinA", true)</tt> would only open the instrument switch,
leaving the Smart Mux connections intact, as shown below.
@image html smart_mux-7.gif "Disconnect except Smart Mux connections"
Otherwise, <tt>Disconnect("PinA", false)</tt> would open all the switches.
@image html smart_mux-8.gif "Disconnect Smart Mux connections"

@par MATRIX.Disconnect API

The @ref UTL_MATRIX::Disconnect() "MATRIX.Disconnect()" API requires the user to first set
the instruments to a state that avoids hot-switching.

The @ref UTL_MATRIX::Disconnect() "MATRIX.Disconnect()" API cannot open the instrument
switch. It can disconnect a specific pin from the existing Smart Mux
connections, or remove them all.

For example, if we start with the connections shown in @ref smartmux_AandC
"Smart Mux connections for pins at A and C", then 

<tt>MATRIX.Disconnect("PinA", false);</tt>

only opens the Smart Mux switch for PinA. 
@image html smart_mux-9.gif "Smart Mux connections for PinA disconnected"
Alternatively, if we set the <tt>Clean</tt> argument true, then

<tt>MATRIX.Disconnect("PinA", true);</tt>
@image html smart_mux-10.gif "Smart Mux disconnected"
would open all the Smart Mux switches for the instrument channel.

By default all Kelvin force and sense lines associated with the pin are 
disconnected. The @ref UTL_MATRIX::Disconnect() "MATRIX.Disconnect()" accepts
a Mode argument which can be set to disconnect only specific lines.

@} */

// MATRIX parameter enums for user APIs.
    enum MATRIX_CONNECT_MODE
    {
        MATRIX_MODE_TRACKING,        ///< Sense lines track force.
        MATRIX_MODE_FORCE_ONLY,      ///< Force line only. 
        MATRIX_MODE_SENSE_ONLY,      ///< Sense line only. 
        MATRIX_MODE_LOSENSE_ONLY     ///< Lo-Sense line only (HPVIx). 
    };
    typedef EnumS<MATRIX_CONNECT_MODE>          MatrixConnectModeS;
    typedef EnumM<MATRIX_CONNECT_MODE>          MatrixConnectModeM;
    typedef EnumM1D<MATRIX_CONNECT_MODE>        MatrixConnectModeM1D;

/** @brief Class for @ref MATRIXAPIs "MATRIX.*" driver API calls */
class UTL_MATRIX {

public:
    /** @defgroup MATRIX_CONNECT Connections 
    @{
    @ingroup MATRIXAPIs
    */
    // Path connect interface.
    /**
    @par Synopsis
    - MATRIX.Connect (PinA, PinB, Overlay, Mode = MATRIX_MODE_TRACKING);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderDCTMx_MATRIX
         @stackheaderHPVIx_MATRIX
         @stackheaderFPVIxFPVI_MATRIX
         @stackheaderVI1x_MATRIX
         @stackheaderATMPx_MATRIX
         @stackheaderAT1x_MATRIX
         @stackheaderPRISM_MATRIX
      @endrow
      @startrow
         @cell{ PinML PinA }
         @cell{ I }
         @cell{ Valid MATRIX Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ PinML PinB }
         @cell{ I }
         @cell{ Valid Matrix Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ bool Overlay }
         @cell{ I }
         @stackcell2{ true, false }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{  ,X }
         @stackcell2{  ,X }
      @endrow
      @startrow
         @cell{ MatrixConnectModeM Mode }
         @cell{ I }
         @stackcell4{ #MATRIX_MODE_TRACKING, #MATRIX_MODE_FORCE_ONLY, #MATRIX_MODE_SENSE_ONLY, #MATRIX_MODE_LOSENSE_ONLY }
         @stackcell4{ X,X,X, }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X, }
         @stackcell4{ X,X,X, }
         @stackcell4{ *,*,*,*}
         @stackcell4{ *,*,*,*}
         @stackcell4{ *,*,*,*}
      @endrow
    @endtable * - Not supported, but no fault will be set.
     
    @par Description
              
    Connect PinA to PinB using the MATRIX.
    This statement causes a connection between pairs of pins of the two
    pin lists, one each from PinA and PinB, in the order declared.
    For AT1<sub>x</sub>, only the DUT pogo (AT_n) pins are allowed as PinA, and the pass through pogo (AT_n_DIGITAL, AT_n_DC) pins are allowed as PinB.
              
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
         @cell{ Overlay }
         @startcell
          - true:  Connect path without changing existing MATRIX configuration.
          - false: Create a unique path, disconnecting any prior MATRIX connections.
         @endcell
      @endrow
      @startrow
         @cell{ Mode }
         @startcell
             ConnectMode
             - #MATRIX_MODE_TRACKING (default): Pin Force and Sense line connections track one another, all are connected.
             - #MATRIX_MODE_FORCE_ONLY: Only Force line connection is made.
             - #MATRIX_MODE_SENSE_ONLY: Only Sense line connection is made.
             - #MATRIX_MODE_LOSENSE_ONLY: For HPVIx, Lo-Sense line connection is made.
         @endcell
      @endrow
    @endtable

    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which are in conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @note For PRISM connection, a new connection path will automatically disconnect any other conflicting paths
    before connecting the new path in a safe and efficient manner, giving the "Disconnect Before Connect" (Break Before Make)
    and "Last One Wins" behavior. Disconnection of a new path will not restore back the previously disconnected path.
    Disconnection request on path which is not connected, results in no-action. Use @ref UTL_MATRIX::Connect() "MATRIX.Connect(PinA, PinB, false)" API
    syntax for making connection between the [AWG,DIG]_\#_[AP,BP,AN,BN] and corresponding [AWG,DIG]_\#_[ALTP,ALTN] pins (similarly between [AWG,DIG]_\#_[VCM1,VCM2]
    pins and corresponding [AWG,DIG]_\#_VCM_ALT pins). Use @ref UTL_MATRIX::Connect(const PinML&, const MatrixConnectModeM&) "MATRIX.Connect(Pins)" API syntax for switching between [AWG,DIG]_\#_VCM1 and [AWG,DIG]_\#_VCM2 pins
    for providing the DUT based common-mode voltage reference.

    @note For VI1<sub>x</sub>, a connect request that involves the sense path of the A or Alt ports will cause the A High Sense path
    to be connected.  A disconnect request that involves the sense path of the A or Alt ports will only disconnect
    the A High Sense path if both the A and Alt High Force Paths are disconnected.

   @par Errors
    - #ERR_INVALID_PARAMETER - A parameter value that is not valid for the specified pins was specified.
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_SETUP - An attempt is made to use pin lists that are not the same size
      or that cannot be connected together through the available MATRIX topology.
    @par Examples
    @code
    MATRIX.Connect (PinA, PinB, false);
    @endcode
    @par See also
    - Disconnect() - Disconnects MATRIXs.
    */
    static void Connect(const PinML& PinA, const PinML& PinB, bool Overlay, const MatrixConnectModeM &Mode=MATRIX_MODE_TRACKING);

    /**
    @par Synopsis
    - MATRIX.Connect (Pins, Mode = MATRIX_MODE_TRACKING);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderDCTMx_MATRIX
         @stackheaderHPVIx_MATRIX
         @stackheaderFPVIxFPVI_MATRIX
         @stackheaderVI1x_MATRIX
         @stackheaderATMPx_MATRIX
         @stackheaderAT1x_MATRIX
         @stackheaderPRISM_MATRIX
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid MATRIX Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ MatrixConnectModeM Mode }
         @cell{ I }
         @stackcell4{ #MATRIX_MODE_TRACKING, #MATRIX_MODE_FORCE_ONLY, #MATRIX_MODE_SENSE_ONLY, #MATRIX_MODE_LOSENSE_ONLY }
         @stackcell4{ X,X,X, }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X, }
         @stackcell4{ X,X,X, }
         @stackcell4{ *,*,*,*}
         @stackcell4{ *,*,*,*}
         @stackcell4{ *,*,*,*}
      @endrow
    @endtable * - Not supported, but no fault will be set.
     
    @par Description
    
    Connect Pin to the MATRIX; this connection adds this pin to the 
    existing MATRIX connections.
    For AT1<sub>x</sub>, only the pass through pogo (AT_n_DIGITAL, AT_n_DC) pins are allowed as Pins.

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
         @cell{ Mode }
         @startcell
             ConnectMode
             - #MATRIX_MODE_TRACKING (default): Pin Force and Sense line connections track one another, all are connected.
             - #MATRIX_MODE_FORCE_ONLY: Only Force line connection is made.
             - #MATRIX_MODE_SENSE_ONLY: Only Sense line connection is made.
             - #MATRIX_MODE_LOSENSE_ONLY: For HPVIx, Lo-Sense line connection is made.
         @endcell
      @endrow
    @endtable

    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which are in conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @note For PRISM connection, a new connection path will automatically disconnect any other conflicting paths
    before connecting the new path in a safe and efficient manner, giving the "Disconnect Before Connect" (Break Before Make)
    and "Last One Wins" behavior. Disconnection of a new path will not restore back the previously disconnected path.
    Disconnection request on path which is not connected, results in no-action. Use @ref UTL_MATRIX::Connect() "MATRIX.Connect(PinA, PinB, false)" API
    syntax for making connection between the [AWG,DIG]_\#_[AP,BP,AN,BN] and corresponding [AWG,DIG]_\#_[ALTP,ALTN] pins (similarly between [AWG,DIG]_\#_[VCM1,VCM2]
    pins and corresponding [AWG,DIG]_\#_VCM_ALT pins). Use @ref UTL_MATRIX::Connect(const PinML&, const MatrixConnectModeM&) "MATRIX.Connect(Pins)" API syntax for switching between [AWG,DIG]_\#_VCM1 and [AWG,DIG]_\#_VCM2 pins
    for providing the DUT based common-mode voltage reference.

    @par Errors
    - #ERR_INVALID_PARAMETER - A parameter value that is not valid for the specified pins was specified.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    @par Examples
    @code
    MATRIX.Connect (PinX);
    @endcode
    @par See also
    - Disconnect() - Disconnects MATRIXs.
    */
    static void Connect(const PinML& Pins, const MatrixConnectModeM &Mode=MATRIX_MODE_TRACKING);

    /**
    @par Synopsis
    - MATRIX.Disconnect (Pins, Clean = false, Mode = MATRIX_MODE_TRACKING);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderDCTMx_MATRIX
         @stackheaderHPVIx_MATRIX
         @stackheaderFPVIxFPVI_MATRIX
         @stackheaderVI1x_MATRIX
         @stackheaderATMPx_MATRIX
         @stackheaderAT1x_MATRIX
         @stackheaderPRISM_MATRIX
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ bool Clean }
         @cell{ I }
         @stackcell2{ true, false }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ X,X }
         @stackcell2{ *,* }
      @endrow
      @startrow
         @cell{ MatrixConnectModeM Mode }
         @cell{ I }
         @stackcell4{ #MATRIX_MODE_TRACKING, #MATRIX_MODE_FORCE_ONLY, #MATRIX_MODE_SENSE_ONLY, #MATRIX_MODE_LOSENSE_ONLY }
         @stackcell4{ X,X,X, }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X, }
         @stackcell4{ X,X,X, }
         @stackcell4{ *,*,*,*}
         @stackcell4{ *,*,*,*}
         @stackcell4{ *,*,*,*}
      @endrow
    @endtable * - Not supported, but no fault will be set.
     
    @par Description
              
    Disconnect the selected pins from the MATRIX.
              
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
         @cell{ Clean }
         @startcell
          - true: Disconnect all associated MATRIX paths for this instrument channel.
          - false (default): Only disconnect the given pin from the MATRIX preserving other connected paths.
         @endcell
      @endrow
      @startrow
         @cell{ mode }
         @startcell
             ConnectMode
             - #MATRIX_MODE_TRACKING (default): Pin Force and Sense line connections track one another, all are disconnected.
             - #MATRIX_MODE_FORCE_ONLY: Only Force line connection is disconnected.
             - #MATRIX_MODE_SENSE_ONLY: Only Sense line connection is disconnected.
             - #MATRIX_MODE_LOSENSE_ONLY: For HPVIx, Lo-Sense line connection is disconnected.
         @endcell
      @endrow
    @endtable

    @note For AT1<sub>x</sub> with Clean = false, only the pass through pogo (AT_n_DIGITAL, AT_n_DC) pins are allowed as Pins.
    @note For AT1<sub>x</sub> with Clean = true, both the DUT pogo (AT_n) pins and the pass through pogo (AT_n_DIGITAL, AT_n_DC) pins are allowed as Pins.
    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which are in conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @note For PRISM connection, a new connection path will automatically disconnect any other conflicting paths
    before connecting the new path in a safe and efficient manner, giving the "Disconnect Before Connect" (Break Before Make)
    and "Last One Wins" behavior. Disconnection of a new path will not restore back the previously disconnected path.
    Disconnection request on path which is not connected, results in no-action. Use @ref UTL_MATRIX::Connect() "MATRIX.Connect"(PinA, PinB, false) API
    syntax for making connection between the [AWG,DIG]_\#_[AP,BP,AN,BN] and corresponding [AWG,DIG]_\#_[ALTP,ALTN] pins (similarly between [AWG,DIG]_\#_[VCM1,VCM2]
    pins and corresponding [AWG,DIG]_\#_VCM_ALT pins). Use @ref UTL_MATRIX::Connect(const PinML&, const MatrixConnectModeM&) "MATRIX.Connect"(Pins) API syntax for switching between [AWG,DIG]_\#_VCM1 and [AWG,DIG]_\#_VCM2 pins
    for providing the DUT based common-mode voltage reference.

    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    MATRIX.Disconnect (myPinB);
    @endcode
    @par See also
    - Connect() - Connects MATRIXs.
    */
    static void Disconnect(const PinML& Pins, bool Clean=false, const MatrixConnectModeM &Mode=MATRIX_MODE_TRACKING);

    /**
    @par Synopsis    
    - State = MATRIX.GetConnectState (PinA, PinB, Mode = MATRIX_MODE_FORCE_ONLY);
    - State = MATRIX.GetConnectState (Pins, Mode = MATRIX_MODE_FORCE_ONLY);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderDCTMx_MATRIX
         @stackheaderHPVIx_MATRIX
         @stackheaderFPVIxFPVI_MATRIX
         @stackheaderVI1x_MATRIX
         @stackheaderATMPx_MATRIX
         @stackheaderAT1x_MATRIX
         @stackheaderPRISM_MATRIX
      @endrow
      @startrow
         @cell{ PinML PinA }
         @cell{ I }
         @cell{ Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ PinML PinB }
         @cell{ I }
         @cell{ Pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ MatrixConnectModeM Mode }
         @cell{ I }
         @stackcell4{ #MATRIX_MODE_TRACKING, #MATRIX_MODE_FORCE_ONLY, #MATRIX_MODE_SENSE_ONLY, #MATRIX_MODE_LOSENSE_ONLY }
         @stackcell4{ ,X,X, }
         @stackcell4{ ,X,X,X}
         @stackcell4{ ,X,X, }
         @stackcell4{X,X,X, }
         @stackcell4{*,*,*,*}
         @stackcell4{*,*,*,*}
         @stackcell4{*,*,*,*}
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
      @endrow
      @startrow
        @cell{ ConnectStateM1D State }
        @cell{ O }
        @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description

    Returns the connection status for the specified path or pin.
    - MATRIX.GetConnectState (PinA, PinB) - return #CONNECT_ON if there is a path from PinA to PinB connected.
      When PinA and PinB are lists, a ConnectState is returned per pin pair.
    - MATRIX.GetConnectState (PinX) - return #CONNECT_ON if the Matrix relay is closed for this pin.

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
         @cell{ Mode }
         @startcell
             ConnectMode
             - #MATRIX_MODE_TRACKING: Force and Sense line connect state is returned
 (#CONNECT_ON means both the Force and Sense path are connected).
             - #MATRIX_MODE_FORCE_ONLY (default): Force line connect state is returned.
             - #MATRIX_MODE_SENSE_ONLY: Sense line connect state is returned.
             - #MATRIX_MODE_LOSENSE_ONLY: HPVIx Lo-Sense line connect state is returned.
         @endcell
      @endrow
    @endtable

    @par Errors
    - #ERR_INVALID_PARAMETER - A parameter value that is not valid for the specified pins was specified.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_SETUP - An attempt is made to use pin lists that are not the same size.

    @par Examples
    @code
ConnectStateM1D state = MATRIX.GetConnectState (MyAPin, MyBPin);
if (state == CONNECT_ON) {
    // AdapterBoard PinA is connected to AdapterBoard PinB.
}
    @endcode

    @par See Also

    - <i>Connect()</i> connects various paths of the MATRIX
    - <i>Disconnect()</i> disconnects the MATRIX paths previously connected.
    */
    static ConnectStateM  GetConnectState(const PinM& PinA, const PinM& PinB, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);
    /** See @ref GetConnectState() */
    static ConnectStateM1D GetConnectState(const PinML& PinA, const PinML& PinB, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);
    /** See @ref GetConnectState() */
    static ConnectStateM    GetConnectState(const PinM& Pin, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);
    /** See @ref GetConnectState() */
    static ConnectStateM1D GetConnectState(const PinML& Pins, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);

    /** @} */

};

// single object of this type is declared in matrix.cpp
extern UTL_MATRIX MATRIX;       /**< Instantiated class for @ref MATRIXAPIs "MATRIX.*" driver API calls */

} // namespace UTL

