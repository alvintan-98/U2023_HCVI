
///////////////////////////////////////////////////////
//
//              DIGITAL APPS DRIVER
//
//
///////////////////////////////////////////////////////

#ifndef         DIGITAL_APPS_DRVR_H
#define         DIGITAL_APPS_DRVR_H

#include "DIGITAL_SUPPORT.h"

namespace UTL
{
    /** @file
    @brief Defines @ref DIGITALAPIs "DIGITAL.*" driver API calls */

//      methods only; no data
/** @brief Class for @ref DIGITALAPIs "DIGITAL.*" driver API calls */
class UTL_DIGITAL
{
/** @defgroup DIGITALAPIs Digital Instruments
@{
@ingroup Drivers

@anchor DIGITALsupport        
@par Supported Platforms and DIGITAL Instruments

There are DIGITAL APIs defined in the Unison language for several instruments,
for use in the Diamond<sub>X</sub>, DxV and X-Series test systems. The following table
gives the supported hardware.

    @starttable
      @startrow
         @header{ DIGITAL }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2
         @stackheaderFXHS
         @stackheaderDPIN9664
         @stackheaderDPIN9632
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Diamond<sub>X</sub> }
         @emptycell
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
         @cell{ DxV }
         @emptycell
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
         @cell{ X-Series }
         @cell{ X }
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
      @endrow
    @endtable

    @note X-Series FX-HS digital is supported to FX2 16-pin mode functionality.
                
@anchor DigitalTools
@par Digital Driver and Tools
        
The Digital Tools are
composed of a set of declarative setup objects, a set of driver statements, a
set of debug tools, a set of characterization tools, and offline pattern
development features.

The Digital Tools are responsible for supporting four test
legacies - functional test, mixed signal test, memory test, and structural test
(DFT). 
The PWT setup is composed of the following objects (most of these are 
viewed and edited using the 
<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternTool">Pattern Tool</a>):
- Pattern object - Digital patterns with micro-instructions, timing
references, and synchronization controls.
- PatternBurst object - Pattern execution definition along with
exceptions. Pattern loading is inferred from the usage of patterns.
- AliasMap object - Defines alias grouping and definitions.
- FormatSet object - Defines drive and compare formats.
- WaveformTable object - Contains format references, period and timing
definitions to resolve pattern references to timing.
- PatternSetup object - The main setup object that contains a list
of references to Pattern and PatternBurst objects ready for execution and
references to Waveform objects to resolve all the pattern external requirements.

*/
public:
    /** @defgroup DIGITAL_Connection Connection
    @{
    @ingroup DIGITALAPIs
    The Connection section of the DIGITAL driver defines all
    statements for connecting and disconnecting the DIGITAL to and from the DUT.
    */

    // 1. DIGITAL CONNECTION
    /**
    @par Synopsis

    - DIGITAL.Connect (Pins, Path);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalConnectPathS Path }
         @cell{ I }
         @stackcell3{ #DIGITAL_DCL_TO_DUT, #DIGITAL_LIN_DCL_TO_DUT, #DIGITAL_CAN_DCL_TO_DUT }
         @stackcell3{ X, ,  }
         @stackcell3{ X, ,  }
         @stackcell3{ X, ,  }
         @stackcell3{ X, ,  }
         @stackcell3{ X, ,  }
         @stackcell3{ X, ,  }
         @stackcell3{  ,X,X }
         @stackcell3{ X, ,  }
         @emptycell
      @endrow
    @endtable     
    
    @par Description
              
    This statement connects the DUT to the Drive-Compare-Load (DCL)
    circuit of the digital pins and/or system resources, such as the X-series
    Analog Bus. A @ref UTL_SYSTEM::Connect() "SYS.Connect()" call is required to establish a connection to
    other instruments via the analog or cal bus on the X series.

    The DPIN96 channels do not have a DCL-to-DUT relay. However, relay 
    behavior is emulated by system software by manipulating the pin
    driver and termination driver (VTT). The emulation is controlled
    by the DIGITAL.Connect/Disconnect APIs. When the user
    "disconnects" the pin, the pin-driver is set to Hi-Z (i.e., driver
    off), and the termination-driver is set to Hi-Z (i.e.,
    no-termination). When the pin is in the "disconnected" state,
    calls to SetDriveMode() (pin mode driver), and SetLoadMode() (the
    termination driver) are cached and will not be realized by the
    hardware until the pin is "connected" by the Connect() API.

    For the AT1<sub>x</sub> pin, validation will be performed for the RLoad/CLoad values and
    the drive/load mode selections for the given path during the "connect" operation.
    User is responsible to preselect the RLoad/CLoad values and the drive/load mode selections before the "connect" operation using 
    @ref SetRlv(), @ref SetClv(), @ref SetDriveMode() and @ref SetLoadMode() APIs respectively.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Path }
         @cell{ #DIGITAL_CONNECT_PATH }
         @cell{ A path to connect.          
                - #DIGITAL_DCL_TO_DUT connects the DUT to the DCL.
                - #DIGITAL_LIN_DCL_TO_DUT connects the DUT to the LIN DCL.
                - #DIGITAL_CAN_DCL_TO_DUT connects the DUT to the CAN DCL. }
         @endrow
    @endtable

    @note The selection of an Analog Bus line is valid for the whole digital card.
    The DCL, and VI (PPMU) connections are not mutually exclusive.

    <br>
    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid for the specified pins.
    
    @par Examples
    @code
        // Connect the DCL to the DUT:
        DIGITAL.Connect (MyPins, DIGITAL_DCL_TO_DUT);
    @endcode
    
    @par See Also
    - Disconnect() - Disconnects digital paths.
    - GetConnectState() - Retrieves the connection state for a given path.
    - @ref UTL_VI::Connect() "VI.Connect()" - Connects the PPMU for digital pins.

    */

    static void Connect (const PinML& Pins, const DigitalConnectPathS& Path);

    /**
    @par Synopsis
    
    - DIGITAL.Disconnect (Pins, Path, bool instrToMatrix = false);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalConnectPathS Path }
         @cell{ I }
         @stackcell4{ #DIGITAL_DCL_TO_DUT, #DIGITAL_ALL_PATHS, #DIGITAL_LIN_DCL_TO_DUT, #DIGITAL_CAN_DCL_TO_DUT }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{  ,X,X,X }
         @stackcell4{ X,X, ,  }
         @emptycell
      @endrow
      @startrow
         @cell{ bool instrToMatrix }
         @cell{ I }
         @stackcell2{ true, false }
         @stackcell2{  ,X }
         @stackcell2{  ,X }
         @stackcell2{  ,X }
         @stackcell2{  ,X }
         @stackcell2{  ,X }
         @stackcell2{  ,X }
         @stackcell2{ X,X }
         @stackcell2{  ,X }
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
              
    This statement disconnects the specified digital path. 

    The DPIN96 channels do not have a DCL-to-DUT relay. However, relay 
    behavior is emulated by system software by manipulating the pin
    driver and termination driver (VTT). The emulation is controlled
    by the DIGITAL.Connect/Disconnect APIs. When the user
    "disconnects" the pin, the pin-driver is set to Hi-Z (i.e., driver
    off), and the termination-driver is set to Hi-Z (i.e.,
    no-termination). When the pin is in the "disconnected" state, calls
    to SetDriveMode() (pin mode  driver), and SetLoadMode() (the
    termination driver) are cached and  will not be realized by the
    hardware until the pin is "connected" by the Connect() API.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Path }
         @cell{ #DIGITAL_CONNECT_PATH }
         @cell{ A path to disconnect.
                 - #DIGITAL_DCL_TO_DUT disconnects the DCL from the DUT.
                 - #DIGITAL_ALL_PATHS disconnects the DCL from the DUT (does not affect the PPMU connection).
                 - #DIGITAL_LIN_DCL_TO_DUT disconnects the LIN DCL from the DUT.
                 - #DIGITAL_CAN_DCL_TO_DUT disconnects the CAN DCL from the DUT. }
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

    @note The DPIN96 does not have a DCL to DUT relay but the driver will not fault if the DCL_TO_DUT clause is called.

    <br>
    @note For AT1<sub>x</sub> a connection to a new sub-system will automatically disconnect
    other sub-systems which conflict with the newly requested sub-system connection.
    The conflicting sub-systems will be disconnected prior to the connection of the newly requested sub-system.
    Disconnection of a sub-system will not restore the state of a previously disconnected sub-systems.
    Refer to @ref at1x-sub-system-configuration "AT1x valid / invalid sub-system configuration" for more details.

    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid for the specified pins.
    
    @par Examples
    @code
        DIGITAL.Connect (MyPins, DIGITAL_DCL_TO_DUT);
        // Perform a make-before-break connection to PPMU:
        VI.Connect (MyPins, VI_TO_DUT, VI_MODE_LOCAL);
        DIGITAL.Disconnect (MyPins, DIGITAL_DCL_TO_DUT);
    @endcode
    
    @par See Also
    - Connect() - Connects the digital paths.
    - GetConnectState() - Retrieves the connection state for a given path.
    - @ref UTL_VI::Connect() "VI.Connect()" - Connects the PPMU for digital pins.
    
    */

    static void Disconnect (const PinML& Pins, const DigitalConnectPathS& Path, bool instrToMatrix);
    /** See @ref Disconnect() with instrToMatrix=false */
    static void Disconnect (const PinML& Pins, const DigitalConnectPathS& Path);

    /**
    @par Synopsis
    
    - State = DIGITAL.GetConnectState (Pins, Path);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalConnectPathS Path }
         @cell{ I }
         @stackcell4{ #DIGITAL_DCL_TO_DUT, #DIGITAL_ABUS_TO_DUT, #DIGITAL_LIN_DCL_TO_DUT, #DIGITAL_CAN_DCL_TO_DUT }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X,X, ,  }
         @stackcell4{ X, , ,  }
         @stackcell4{ X, , ,  }
         @stackcell4{ X, , ,  }
         @stackcell4{  , ,X,X }
         @stackcell4{ X, , ,  }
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
      @endrow
      @startrow
         @cell{ ConnectStateM1D }
         @cell{ O }
         @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
              
    This statement returns the current connection state of the
    digital pins for a given path as a one-dimensional multi-site array of
    enumerated values.
              

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Path }
         @cell{ #DIGITAL_CONNECT_PATH }
         @cell{ A path for which to obtain the connection state.
                - #DIGITAL_DCL_TO_DUT indicates the path from the DUT to the DCL.
                - #DIGITAL_ABUS_TO_DUT indicates the path from the DUT to line 1 or 3 of the Analog Bus.
                - #DIGITAL_LIN_DCL_TO_DUT indicates the path from the DUT to the LIN DCL.
                - #DIGITAL_CAN_DCL_TO_DUT indicates the path from the DUT to the CAN DCL. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #CONNECT_STATE }
         @cell{ Connection state.
                 - #CONNECT_ON indicates that the connection is present.
                 - #CONNECT_OFF indicates that the connection is not present. }
      @endrow
    @endtable

    @note The DPIN96 does not have a DCL to DUT relay so the driver
    will always return #CONNECT_ON  for the DCL_TO_DUT Path.     

    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid for the specified pins.
    
    @par Examples
    @code
        ConnectStateM1D MyState = DIGITAL.GetConnectState (MyPins, DIGITAL_DCL_TO_DUT);
        if (MyState == CONNECT_ON) {
            // All pins are connected to the DCL.
        }
    @endcode
    
    @par See Also
    - Connect() - Connects the digital paths.
    - Disconnect() - Disconnects the digital paths.

    */

    static ConnectStateM1D GetConnectState (const PinML& Pins, const DigitalConnectPathS& Path);

    /** See @ref GetConnectState()*/
    static ConnectStateM GetConnectState (const PinM& Pin, const DigitalConnectPathS& Path);
    /** @} */

    /** @defgroup DIGITAL_Levels Levels
    @{
    @ingroup DIGITALAPIs
    The Levels section of the DIGITAL driver defines all drivers
    that modify and read digital pin levels.
    */
    // 2. DIGITAL LEVELS

    /**
    @par Synopsis
    
    - DIGITAL.SetVih (Pins, Vih);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vih}
         @cell{ I }
         @cell{ Input high voltage }
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ *}
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.  
    
    @par Description
              
    This statement sets the driver high levels. The
    driver output impedance is 50&Omega; to ensure proper signal integrity for
    high-impedance DUT inputs. When driving low impedance DUT inputs, the drop over
    the driver impedance must be factored into the values passed to these
    statements. For instance, when driving a 50&Omega; DUT input, a 5V value needs to
    be passed to achieve a level of 2.5V. 

    For the AT1<sub>x</sub> the driver high level is applicable only for the connect path #DIGITAL_LIN_DCL_TO_DUT.
    For the connect path #DIGITAL_CAN_DCL_TO_DUT the back-end digital defines the driver high level.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Vih }
         @cell{ DIGITAL_VIH_SPEC }
         @cell{ Input high voltage from the DUT perspective. }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVihVil (MyPins, 2.4V, 0.4V);
        DIGITAL.SetVih (MyPins, 0.2V);
    @endcode
    
    @par See Also
    - GetVil(), GetVih() - Get driver levels.
    - SetVihVil(), SetVil() - Set driver levels.
    
    */

    static void SetVih (const PinML& Pins, const FloatM& Vih);
    /** See @ref SetVih() */
    static void SetVih (const PinML& Pins, const FloatM1D& Vih);

    /**
    @par Synopsis
    
    - DIGITAL.SetVil (Pins, Vil);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vil }
         @cell{ I }
         @cell{ Input low voltage }
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ *}
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
              
    This statement sets the driver low levels. The
    driver output impedance is 50&Omega; to ensure proper signal integrity for
    high-impedance DUT inputs. When driving low impedance DUT inputs, the drop over
    the driver impedance must be factored into the values passed to these
    statements. For instance, when driving a 50&Omega; DUT input, a 5V value needs to
    be passed to achieve a level of 2.5V. 

    For the AT1<sub>x</sub> the driver low level is applicable only for the connect path #DIGITAL_LIN_DCL_TO_DUT.
    For the connect path #DIGITAL_CAN_DCL_TO_DUT the back-end digital defines the driver low level.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Vil }
         @cell{ DIGITAL_VIL_SPEC }
         @cell{ Input low voltage from the DUT perspective. }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVihVil (MyPins, 2.4V, 0.4V);
        DIGITAL.SetVil (MyPins, 0.2V);
    @endcode
    
    @par See Also
    - GetVil(), GetVih() - Get driver levels.
    - SetVihVil(), SetVih() - Set driver levels.
    
    */

    static void SetVil (const PinML& Pins, const FloatM& Vil);
    /** See @ref SetVil() */
    static void SetVil (const PinML& Pins, const FloatM1D& Vil);

    /**
    @par Synopsis
    
    - DIGITAL.SetVihVil(Pins, Vih, Vil);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vih}
         @cell{ I }
         @cell{ Input high voltage }
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vil }
         @cell{ I }
         @cell{ Input low voltage }
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X}
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
              
    This statement sets the driver low and high levels. The
    driver output impedance is 50&Omega; to ensure proper signal integrity for
    high-impedance DUT inputs. When driving low impedance DUT inputs, the drop over
    the driver impedance must be factored into the values passed to these
    statements. For instance, when driving a 50&Omega; DUT input, a 5V value needs to
    be passed to achieve a level of 2.5V. 

    For the AT1<sub>x</sub> the driver low and high levels are applicable only for the connect path #DIGITAL_LIN_DCL_TO_DUT.
    For the connect path #DIGITAL_CAN_DCL_TO_DUT the back-end digital defines the low and high levels.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Vih }
         @cell{ DIGITAL_VIH_SPEC }
         @cell{ Input high voltage from the DUT perspective. }
      @endrow
      @startrow
         @cell{ Vil }
         @cell{ DIGITAL_VIL_SPEC }
         @cell{ Input low voltage from the DUT perspective. }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVihVil (MyPins, 2.4V, 0.4V);
        DIGITAL.SetVil (MyPins, 0.2V);
    @endcode
    
    @par See Also
    - GetVil(), GetVih() - Get driver levels.
    - SetVil(), SetVih() - Set driver levels.
    
    */

    static void SetVihVil (const PinML& Pins, const FloatM& Vih, const FloatM& Vil);
    /** See @ref SetVihVil() */
    static void SetVihVil (const PinML& Pins, const FloatM1D& Vih, const FloatM1D& Vil);

    /**
    @par Synopsis
    
    - Vih = DIGITAL.GetVih (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Actual input high voltage value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
    This statement returns the Vih settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VIH_SPEC }
         @cell{ A value indicating the input high voltage as programmed into hardware. }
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
        FloatM1D Vih = DIGITAL.GetVih (MyPins);
    @endcode
    
    @par See Also
    - GetVil() - Get driver low level.
    - SetVihVil(), SetVih(), SetVil() - Set driver levels.

    */

    static FloatM   GetVih (const PinM& Pin);
    /** See @ref GetVih() */
    static FloatM1D GetVih (const PinML& Pins);

    /**
    @par Synopsis
    
    - Vil = DIGITAL.GetVil (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D }
         @cell{ O }
         @cell{ Actual input low voltage value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable
    
    @par Description
    This statement returns the Vil settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VIL_SPEC }
         @cell{ A value indicating the input low voltage as programmed into hardware. }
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
        FloatM1D Vil = DIGITAL.GetVil (MyPins);
    @endcode
    
    @par See Also
    - GetVih() - Get driver high level.
    - SetVihVil(), SetVih(), SetVil() - Set driver levels.
    */

    static FloatM   GetVil (const PinM& Pin);
    /** See @ref GetVil() */
    static FloatM1D GetVil (const PinML& Pins);

    /**
    @par Synopsis

    - DIGITAL.SetVoh (Pins, Voh, VohHyst=0);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Voh }
         @cell{ I }
         @cell{ Output high voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D VohHyst }
         @cell{ I }
         @cell{ Output high voltage hysteresis }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description

    This statement sets the comparator high levels.

    For the AT1<sub>x</sub> the comparator high level and hysteresis levels are ignored for the connect path #DIGITAL_LIN_DCL_TO_DUT.
    For the connect path #DIGITAL_CAN_DCL_TO_DUT the back-end digital defines the comparator high level.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Voh }
         @cell{ DIGITAL_VOH_SPEC }
         @cell{ Output high voltage from the DUT perspective. }
      @endrow
      @startrow
         @cell{ VohHyst }
         @cell{ DIGITAL_VOH_HYSTERESIS_SPEC }
         @cell{ Output high voltage hysteresis. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVohVol (MyPins, 2V, 0.8V);
        DIGITAL.SetVoh (MyPins, 0.4V);
        DIGITAL.SetVoh (MyPins, 2.4V, 0.2V);
    @endcode
    
    @par See Also
    - GetVol(), GetVoh(), GetVolHysteresis() - Get comparator levels.
    - SetVohVol(), SetVol() - Set comparator levels.

    */

    static void SetVoh (const PinML& Pins, const FloatM& Voh);
    /** See @ref SetVoh() */
    static void SetVoh (const PinML& Pins, const FloatM1D& Voh);
    /** See @ref SetVoh() */
    static void SetVoh (const PinML& Pins, const FloatM& Voh, const FloatM& VohHyst);
    /** See @ref SetVoh() */
    static void SetVoh (const PinML& Pins, const FloatM1D& Voh, const FloatM1D& VohHyst);

    /**
    @par Synopsis

    - DIGITAL.SetVol (Pins, Vol, VolHyst=0);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vol }
         @cell{ I }
         @cell{ Output low voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D VolHyst }
         @cell{ I }
         @cell{ Output low voltage hysteresis }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
                 
    This statement sets the comparator low levels.

    For the AT1<sub>x</sub> the comparator low level and hysteresis levels are applicable only for the connect path #DIGITAL_LIN_DCL_TO_DUT.
    For the connect path #DIGITAL_CAN_DCL_TO_DUT the back-end digital defines the comparator low level.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Vol }
         @cell{ DIGITAL_VOL_SPEC }
         @cell{ Output low voltage from the DUT perspective. }
      @endrow
      @startrow
         @cell{ VolHyst }
         @cell{ DIGITAL_VOL_HYSTERESIS_SPEC }
         @cell{ Output low voltage hysteresis. }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVohVol (MyPins, 2V, 0.8V);
        DIGITAL.SetVol (MyPins, 0.4V);
        DIGITAL.SetVol (MyPins, 1.0V, 0.2V);
    @endcode
    
    @par See Also
    - GetVol(), GetVoh(), GetVolHysteresis() - Get comparator levels.
    - SetVohVol(), SetVoh() - Set comparator levels.

    */

    static void SetVol (const PinML& Pins, const FloatM& Vol);
    /** See @ref SetVol() */
    static void SetVol (const PinML& Pins, const FloatM1D& Vol);
    /** See @ref SetVol() */
    static void SetVol (const PinML& Pins, const FloatM& Vol, const FloatM& VolHyst);
    /** See @ref SetVol() */
    static void SetVol (const PinML& Pins, const FloatM1D& Vol, const FloatM1D& VolHyst);

    /**
    @par Synopsis

    - DIGITAL.SetVohVol (Pins, Voh, Vol);    

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Voh }
         @cell{ I }
         @cell{ Output high voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vol }
         @cell{ I }
         @cell{ Output low voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
              
    This statement sets the comparator low and high levels. The hysteresis level is set to zero for instruments supporting hysteresis.

    For the AT1<sub>x</sub> the comparator low level is applicable for the connect path #DIGITAL_LIN_DCL_TO_DUT.
    For the connect path #DIGITAL_CAN_DCL_TO_DUT the back-end digital defines the comparator low and high levels.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Voh }
         @cell{ DIGITAL_VOH_SPEC }
         @cell{ Output high voltage from the DUT perspective. }
      @endrow
      @startrow
         @cell{ Vol }
         @cell{ DIGITAL_VOL_SPEC }
         @cell{ Output low voltage from the DUT perspective. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVohVol (MyPins, 2V, 0.8V);
        DIGITAL.SetVol (MyPins, 0.4V);
    @endcode
    
    @par See Also
    - GetVol(), GetVoh(), GetVolHysteresis() - Get comparator levels.
    - SetVol(), SetVoh() - Set comparator levels.

    */

    static void SetVohVol (const PinML& Pins, const FloatM& Voh, const FloatM& Vol);
    /** See @ref SetVohVol() */
    static void SetVohVol (const PinML& Pins, const FloatM1D& Voh, const FloatM1D& Vol);

    /**
    @par Synopsis
    
    - Voh = DIGITAL.GetVoh (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output high voltage value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Voh settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VOH_SPEC }
         @cell{ A value indicating the output high voltage as programmed into hardware. }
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
        FloatM1D Voh = DIGITAL.GetVoh (MyPins);
    @endcode
    
    @par See Also
    - GetVol(), GetVolHysteresis() - Get comparator levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static FloatM   GetVoh (const PinM& Pin);
    /** See @ref GetVoh() */
    static FloatM1D GetVoh (const PinML& Pins);

    /**
    @par Synopsis
    
    - Vol = DIGITAL.GetVol (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output low voltage value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Vol settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VOL_SPEC }
         @cell{ A value indicating the output low voltage as programmed into hardware. }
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
        FloatM1D Vol = DIGITAL.GetVol (MyPins);
    @endcode
    
    @par See Also
    - GetVoh(), GetVolHysteresis() - Get comparator levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static FloatM   GetVol (const PinM& Pin);
    /** See @ref GetVol() */
    static FloatM1D GetVol (const PinML& Pins);

    /**
    @par Synopsis
    
    - DIGITAL.SetIoh (Pins, Ioh);
    - DIGITAL.SetIoh (Pins, Ioh, Irange);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Ioh}
         @cell{ I }
         @cell{ Output source current}
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Irange }
         @cell{ I }
         @cell{ Output current range }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
                 
    These statements set the source load current levels for the load.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Ioh }
         @cell{ DIGITAL_IOH_SPEC }
         @cell{ A negative value indicating the output source current 
                 from the DUT perspective. The polarity is such because 
                 the tester is sinking the current. }
      @endrow
      @startrow
         @cell{ Irange }
         @cell{ DIGITAL_IOH_SPEC DIGITAL_IOL_SPEC }
         @cell{ The maximum positive (Iol) or minimum negative (Ioh) 
                 value the range should accommodate. The actual range is
                 chosen to be as close as possible but encompassing this 
                 value. If the value exceeds the specification of the 
                 instrument\, the closest range is chosen and no fault 
                 is set.}
      @endrow
    @endtable
         
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetIoh (MyPins, 2mA);
        DIGITAL.SetVref (MyPins, 1V);
    @endcode
    
    @par See Also
    - SetVihVil(), SetVil(), SetVih() - Set driver levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static void SetIoh (const PinML& Pins, const FloatM& Ioh);
    /** See @ref SetIoh() */
    static void SetIoh (const PinML& Pins, const FloatM1D& Ioh);
    /** See @ref SetIoh() */
    static void SetIoh (const PinML& Pins, const FloatM& Ioh, const FloatM& Irange);
    /** See @ref SetIoh() */
    static void SetIoh (const PinML& Pins, const FloatM1D& Ioh, const FloatM1D& Irange);

    /**
    @par Synopsis

    - DIGITAL.SetIol (Pins, Iol);
    - DIGITAL.SetIol (Pins, Iol, Irange);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Iol }
         @cell{ I }
         @cell{ Output sink current }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Irange }
         @cell{ I }
         @cell{ Output current range }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
                 
    These statements set the load current sink level for the load.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Iol }
         @cell{ DIGITAL_IOL_SPEC }
         @cell{ A positive value indicating the output sink current 
                 from the DUT perspective. The polarity is such because 
                 the tester is sourcing the current. }
      @endrow
      @startrow
         @cell{ Irange }
         @cell{ DIGITAL_IOH_SPEC DIGITAL_IOL_SPEC }
         @cell{ The maximum positive (Iol) or minimum negative (Ioh) 
                 value the range should accommodate. The actual range is
                 chosen to be as close as possible but encompassing this 
                 value. If the value exceeds the specification of the 
                 instrument\, the closest range is chosen and no fault 
                 is set.}
      @endrow
    @endtable
         
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetIol (MyPins, -2mA);
        DIGITAL.SetVref (MyPins, 1V);
    @endcode
    
    @par See Also
    - SetVihVil(), SetVil(), SetVih() - Set driver levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static void SetIol (const PinML& Pins, const FloatM& Iol);
    /** See @ref SetIol() */
    static void SetIol (const PinML& Pins, const FloatM1D& Iol);
    /** See @ref SetIol() */
    static void SetIol (const PinML& Pins, const FloatM& Iol, const FloatM& Irange );
    /** See @ref SetIol() */
    static void SetIol (const PinML& Pins, const FloatM1D& Iol, const FloatM1D& Irange );

    /**
    @par Synopsis

    - DIGITAL.SetVref (Pins, Vref);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vref }
         @cell{ I }
         @cell{ Output current reference voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
                 
    This statement sets reference voltage for the load.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Vref }
         @cell{ DIGITAL_VREF_SPEC }
         @cell{ The reference voltage for the current load or the 
                 DUT output termination voltage in case VTT (or HVTT)
                 is enabled. }
      @endrow
    @endtable
         
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetIohIol (MyPins, -2mA, 2mA, 0V);
        DIGITAL.SetVref (MyPins, 1V);
    @endcode
    
    @par See Also
    - SetVihVil(), SetVil(), SetVih() - Set driver levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static void SetVref (const PinML& Pins, const FloatM& Vref);
    /** See @ref SetVref() */
    static void SetVref (const PinML& Pins, const FloatM1D& Vref);

    /** 
    @par Synopsis
    
    - DIGITAL.SetRlv(Pins, Rlv);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM& Rlv }
         @cell{ I }
         @cell{ Resistive load value }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
              
    @par Description
    
    The DPIN96, GX1<sub>x</sub>, and PD3<sub>x</sub> instruments can present a resistive load to the DUT, referenced to Vref.
              
    For DPIN96, the RLOAD resistive pin load is implemented using the
    current range divider resistors in the DPIN96 PPMU. There is a
    tolerance of (+35&Omega; / -20&Omega;) due to a switch in series with the
    load circuit. The available loads are:
    - 81.25&Omega;
    - 175&Omega;
    - 550&Omega;
    - 2k&Omega;
    - 7.86k&Omega;
    - 31.3k&Omega;
    - 125.05k&Omega;
    - 500.05k&Omega;

    For GX1<sub>x</sub>, the RLOAD resistive pin load is implemented
    using termination resistors in the pin driver circuit. The available
    loads are:    
    - 680&Omega;
    - 820&Omega;
    - 1k&Omega;
    - 4.2k&Omega;
    
    GX1<sub>x</sub> load resistor specifications depend upon whether operation is in
    "GX1:PWRMODE:FASTEDGE", "GX1:PWRMODE:HISPEED" or "GX1:PWRMODE:HIVOLTAGE" mode, refer to 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Diamondx_Specifications&topic=section_GX1xSpecifications">GX1<sub>x</sub> Specifications</a>.

    For PD3<sub>x</sub>, the RLOAD resistive pin load is implemented
    using termination resistors in the PMU and an active load circuit. The available
    loads are:    
    - 50&Omega;
    - 350&Omega;
    - 3k&Omega;
    - 27k&Omega;
    - 252k&Omega;

    AT1<sub>x</sub> load resistors based on the connected path are:
    - For #DIGITAL_LIN_DCL_TO_DUT path:
      - 1k&Omega;
      - 500&Omega;
    - For #DIGITAL_CAN_DCL_TO_DUT path:
      - 45&Omega;
      - 60&Omega;
    .

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. 
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Rlv }
         @emptycell
         @cell{ A value in Ohms representing the requested resistive load. }
      @endrow
    @endtable

    @par Error
    - an error is issued if the Rlv value is greater than 500k&Omega; or less than 0.
  
    @par Example
    @code
        DIGITAL.SetRlv (MyPins, 1950.0);
    @endcode
    
    @par See Also
    - GetRlv() - Get resistive load value.
    - SetClv() - Set capacitive load value.
    - GetClv() - Get capacitive load value.
    - SetVref() - Set the voltage reference.
    - SetLoadMode() - Set the load type.
    
    */

    static void SetRlv(const PinML& Pins, const FloatM& Rlv);
    /** See @ref SetRlv() */
    static void SetRlv(const PinML& Pins, const FloatM1D& Rlv);

    /** 
    @par Synopsis
    
    - DIGITAL.SetClv(Pins, Clv);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM& Clv }
         @cell{ I }
         @cell{ Capacitive load value }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
              
    @par Description

    To set a capacitive load to the DUT.

    AT1<sub>x</sub> load capacitor based on the connected path are:
    - For #DIGITAL_LIN_DCL_TO_DUT path:
      - 1 nF
      - 10 nF
    - For #DIGITAL_CAN_DCL_TO_DUT path:
      - None
      - 100 pF
    .
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. 
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Clv }
         @emptycell
         @cell{ A value in Farads representing the requested capacitive load. }
      @endrow
    @endtable

    @par Error
    - an error is issued if the Clv value does not match the supported loads or less than 0.
  
    @par Example
    @code
        DIGITAL.SetClv (MyPins, 10nF);
    @endcode
    
    @par See Also
    - SetRlv() - Set resistive load value.
    - GetRlv() - Get resistive load value.
    - GetClv() - Get capacitive load value.
    - SetLoadMode() - Set the load type.
    
    */

    static void SetClv(const PinML& Pins, const FloatM& Clv);
    /** See @ref SetClv() */
    static void SetClv(const PinML& Pins, const FloatM1D& Clv);

    /**
    @par Synopsis

    - DIGITAL.SetIohIol (Pins, Ioh, Iol, Vref);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Ioh}
         @cell{ I }
         @cell{ Output source current}
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Iol }
         @cell{ I }
         @cell{ Output sink current }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vref }
         @cell{ I }
         @cell{ Output current reference voltage }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set.
    
    @par Description
                 
    This statement sets the load current levels and the reference
    voltage for the load.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Ioh }
         @cell{ DIGITAL_IOH_SPEC }
         @cell{ A negative value indicating the output source current 
                 from the DUT perspective. The polarity is such because 
                 the tester is sinking the current. }
      @endrow
      @startrow
         @cell{ Iol }
         @cell{ DIGITAL_IOL_SPEC }
         @cell{ A positive value indicating the output sink current 
                 from the DUT perspective. The polarity is such because 
                 the tester is sourcing the current. }
      @endrow
      @startrow
         @cell{ Vref }
         @cell{ DIGITAL_VREF_SPEC }
         @cell{ The reference voltage for the current load or the 
                 DUT output termination voltage in case VTT (or HVTT)
                 is enabled. }
      @endrow
    @endtable
         
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetIohIol (MyPins, -2mA, 2mA, 0V);
        DIGITAL.SetVref (MyPins, 1V);
    @endcode
    
    @par See Also
    - SetVihVil(), SetVil(), SetVih() - Set driver levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static void SetIohIol (const PinML& Pins, const FloatM& Ioh, const FloatM& Iol, const FloatM& Vref);
    /** See @ref SetIohIol() */
    static void SetIohIol (const PinML& Pins, const FloatM1D& Ioh, const FloatM1D& Iol, const FloatM1D& Vref);

    /**
    @par Synopsis
    
    - Ioh = DIGITAL.GetIoh (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output source current value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Ioh settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_IOH_SPEC }
         @cell{ A value indicating the output source current as programmed into hardware. }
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
        FloatM1D Ioh = DIGITAL.GetIoh (MyPins);
    @endcode
    
    @par See Also
    - SetIoh(), SetIol(), SetIohIol() - Set current load levels.

    */

    static FloatM   GetIoh (const PinM& Pin);
    /** See @ref GetIoh() */
    static FloatM1D GetIoh (const PinML& Pins);

    /**
    @par Synopsis
    
    - IohRange = DIGITAL.GetIohRange (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output source current range value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
              
    @par Description
              
    This statement returns the Ioh range settings for the specified
    pins as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_IOH_SPEC }
         @cell{ A value indicating the output source current range as programmed into hardware. 
                For FX digital\, GetIohRange returns the min IOH constraint. }
      @endrow
    @endtable
         
    @note For DPIN96, the driver always returns 0. This behavior is subject to change.
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
        FloatM1D IohRange = DIGITAL.GetIohRange (MyPins);
    @endcode
    
    @par See Also
    - SetIoh(), SetIol(), SetIohIol() - Set current load levels.
    
    */

    static FloatM   GetIohRange (const PinM& Pin);
    /** See @ref GetIohRange() */
    static FloatM1D GetIohRange (const PinML& Pins);

    /**
    @par Synopsis
    
    - Iol = DIGITAL.GetIol (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output sink current value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Iol settings for the specified pins as
    a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_IOL_SPEC }
         @cell{ A value indicating the output sink current as programmed into hardware. }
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
        FloatM1D Iol = DIGITAL.GetIol (MyPins);
    @endcode
    
    @par See Also
    - SetIoh(), SetIol(), SetIohIol() - Set current load levels.

    */

    static FloatM   GetIol (const PinM& Pin);
    /** See @ref GetIol() */
    static FloatM1D GetIol (const PinML& Pins);

    /**
    @par Synopsis
    
    - IolRange = DIGITAL.GetIolRange (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output sink current range value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Iol range settings for the specified
    pins as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_IOL_SPEC }
         @cell{ A value indicating the output sink current range as programmed into hardware. 
                For FX digital\, GetIolRange returns the max IOL constraint. }
      @endrow
    @endtable
    
    @note For DPIN96, the driver always returns 0. This behavior is subject to change.
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
        FloatM1D IolRange = DIGITAL.GetIolRange (MyPins);
    @endcode
    
    @par See Also
    - SetIoh(), SetIol(), SetIohIol() - Set current load levels.

    */

    static FloatM   GetIolRange(const PinM& Pin);
    /** See @ref GetIolRange() */
    static FloatM1D GetIolRange(const PinML& Pins);

    /**
    @par Synopsis
    
    - Vref = DIGITAL.GetVref (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output load reference voltage value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Vref settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VREF_SPEC }
         @cell{ A value indicating the output load reference voltage as programmed into hardware. }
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
        FloatM1D Vref = DIGITAL.GetVref (MyPins);
    @endcode
    
    @par See Also
    - SetVref(), SetIohIol() - Set output load reference voltage.

    */

    static FloatM   GetVref(const PinM& Pin);
    /** See @ref GetVref() */
    static FloatM1D GetVref(const PinML& Pins);

    /** 
    @par Synopsis
    
    - RLoad = DIGITAL.GetRlv(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM& }
         @cell{ I }
         @cell{ Resistive load presented by the pin to the DUT. }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
              
    @par Description
    
    The DPIN96, GX1<sub>x</sub>, PD3<sub>x</sub> instruments can present a resistive load to the DUT, referenced to Vref.
    The resistance value returned is the nominal value. 
              
    For DPIN96, there is a tolerance
    of (+35&Omega; / -20&Omega;) due to a switch in series with the load circuit.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. 
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A value in Ohms representing the resistive load. }
      @endrow
    @endtable

    @par Examples
    @code
        FloatM1D Rlv = DIGITAL.GetRlv (MyPins);
    @endcode
    
    @par See Also
    - SetRlv() - Set resistive load value.
    - GetVref() - Get the voltage reference.

    */

    static FloatM GetRlv(const PinM& Pin);
    /** See @ref GetRlv() */
    static FloatM1D GetRlv(const PinML& Pins);

    /** 
    @par Synopsis
    
    - RLoad = DIGITAL.GetClv(Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM& }
         @cell{ I }
         @cell{ Capacitive load presented by the pin to the DUT. }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
              
    @par Description
    
    The capacitive value returned is the nominal value. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. 
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A value in Farads representing the capacitive load. }
      @endrow
    @endtable

    @par Examples
    @code
        FloatM1D Clv = DIGITAL.GetClv (MyPins);
    @endcode
    
    @par See Also
    - SetClv() - Set capacitive load value.
    - SetRlv() - Set resistive load value.
    - GetRlv() - Get resistive load value.

    */

    static FloatM GetClv(const PinM& Pin);
    /** See @ref GetClv() */
    static FloatM1D GetClv(const PinML& Pins);

    /**
    @par Synopsis

    - DIGITAL.SetVch (Pins, Vch);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vch }
         @cell{ I }
         @cell{ Transmission line clamp high voltage }
         @cell{ X}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description

    This statement sets the transmission line clamp high levels. The
    transmission clamps on the receiving end improve the termination of
    the DUT output path by cutting the overshoots and undershoots caused
    by a line or load impedance mismatch. 

    For AT1<sub>x</sub> the clamp protects the DIGITAL instrument that is connected to AT1xDIGITAL pogo pins from accidental exposure to high voltages.
    It is only applicable for the digital pass through path to the AT1xDIGITAL connection.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Vch }
         @cell{ DIGITAL_VCH_SPEC }
         @cell{ Transmission line clamp high voltage. }
      @endrow
      @startrow
         @cell{ Vcl }
         @cell{ DIGITAL_VCL_SPEC }
         @cell{ Transmission line clamp low voltage. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVchVcl (MyPins, 3V, 0V);
        DIGITAL.SetVch (MyPins, 2.5V);
    @endcode
    
    @par See Also
    - GetVch()

    */

    static void SetVch (const PinML& Pins, const FloatM& Vch);
    /** See @ref SetVch() */
    static void SetVch (const PinML& Pins, const FloatM1D& Vch);

    /**
    @par Synopsis

    - DIGITAL.SetVcl (Pins, Vcl);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vcl }
         @cell{ I }
         @cell{ Transmission line clamp low voltage }
         @cell{ X}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description

    This statement sets the transmission line clamp low levels. The
    transmission clamps on the receiving end improve the termination of
    the DUT output path by cutting the overshoots and undershoots caused
    by a line or load impedance mismatch. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Vcl }
         @cell{ DIGITAL_VCL_SPEC }
         @cell{ Transmission line clamp low voltage. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVchVcl (MyPins, 3V, 0V);
        DIGITAL.SetVcl (MyPins, 2.5V);
    @endcode
    
    @par See Also
    - GetVcl()

    */

    static void SetVcl (const PinML& Pins, const FloatM& Vcl);
    /** See @ref SetVcl() */
    static void SetVcl (const PinML& Pins, const FloatM1D& Vcl);

    /**
    @par Synopsis

    - DIGITAL.SetVchVcl (Pins, Vch, Vcl);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vch }
         @cell{ I }
         @cell{ Transmission line clamp high voltage }
         @cell{ X}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Vcl }
         @cell{ I }
         @cell{ Transmission line clamp low voltage }
         @cell{ X}
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @emptycell
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description
              
    This statement sets the transmission line clamp low and high
    levels. The transmission clamps on the receiving end improve the termination of
    the DUT output path by cutting the overshoots and undershoots caused by a line
    or load impedance mismatch. 

    For AT1<sub>x</sub> the clamp protects the DIGITAL instrument that is connected to AT1xDIGITAL pogo pins from accidental exposure to high voltages.
    It is only applicable for the digital pass through path to the AT1xDIGITAL connection.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Vch }
         @cell{ DIGITAL_VCH_SPEC }
         @cell{ Transmission line clamp high voltage. }
      @endrow
      @startrow
         @cell{ Vcl }
         @cell{ DIGITAL_VCL_SPEC }
         @cell{ Transmission line clamp low voltage. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range
      for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetVchVcl (MyPins, 3V, 0V);
        DIGITAL.SetVch (MyPins, 2.5V);
    @endcode
    
    @par See Also
    - GetVch()
    - GetVcl()

    */

    static void SetVchVcl (const PinML& Pins, const FloatM& Vch, const FloatM& Vcl);
    /** See @ref SetVchVcl() */
    static void SetVchVcl (const PinML& Pins, const FloatM1D& Vch, const FloatM1D& Vcl);

    /**
    @par Synopsis
    
    - Vch = DIGITAL.GetVch (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ X}
         @cell{ *}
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual transmission line clamp high voltage value }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Vch settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. 
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VCH_SPEC }
         @cell{ A value indicating the transmission line clamp high voltage 
                 as programmed into hardware. Note for FX-HV and DPIN96 
                 the value returned will be the last value programmed. }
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
        FloatM1D Vch = DIGITAL.GetVch (MyPins);
    @endcode
    
    @par See Also
    - SetVch(), SetVcl(), SetVchVcl() - Set transmission line clamp levels.

    */

    static FloatM   GetVch (const PinM& Pin);
    /** See @ref GetVch() */
    static FloatM1D GetVch (const PinML& Pins);

    /**
    @par Synopsis
    
    - Vcl = DIGITAL.GetVcl (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ *}
         @cell{ X}
         @cell{ *}
         @cell{ *}
         @cell{ *}
         @cell{ X}
         @cell{ *}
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual transmission line clamp low voltage value }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Vcl settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VCL_SPEC }
         @cell{ A value indicating the transmission line clamp low voltage 
                 as programmed into hardware. Note for FX-HV and DPIN96 the 
                 value returned will be the last value programmed. }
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
        FloatM1D Vcl = DIGITAL.GetVcl (MyPins);
    @endcode
    
    @par See Also
    - SetVch(),  SetVcl(), SetVchVcl() - Set transmission line clamp levels.

    */

    static FloatM   GetVcl (const PinM& Pin);
    /** See @ref GetVcl() */
    static FloatM1D GetVcl (const PinML& Pins);

/// @cond DoNotProcess
    /**
    @par Synopsis
    
    - VohHyst = DIGITAL.GetVohHysteresis (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output high voltage hysteresis value }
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
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Voh hysteresis settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VOH_HYSTERESIS_SPEC }
         @cell{ A value indicating the output high voltage hysteresis as programmed into hardware. }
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
        FloatM1D VohHyst = DIGITAL.GetVohHysteresis (MyPins);
    @endcode
    
    @par See Also
    - GetVol(), GetVoh(), GetVolHysteresis() - Get comparator levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static FloatM   GetVohHysteresis (const PinM& Pin);
    /** See @ref GetVohHysteresis() */
    static FloatM1D GetVohHysteresis (const PinML& Pins);
/// @endcond

    /**
    @par Synopsis
    
    - VolHyst = DIGITAL.GetVolHysteresis (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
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
      @endrow
      @startrow
         @cell{ FloatM1D  }
         @cell{ O }
         @cell{ Actual output low voltage hysteresis value }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ * }
         @emptycell
      @endrow
    @endtable * - Not supported, returns #UTL_VOID_VALUE
     
    
    @par Description
    This statement returns the Vol hysteresis settings for the specified pins
    as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 If the parameter is invalid\, empty\, or contains pins 
                 from other resources than specified the driver will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_VOL_HYSTERESIS_SPEC }
         @cell{ A value indicating the output low voltage hysteresis as programmed into hardware. }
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
        FloatM1D VolHyst = DIGITAL.GetVolHysteresis (MyPins);
    @endcode
    
    @par See Also
    - GetVol(), GetVoh() - Get comparator levels.
    - SetVohVol(), SetVol(), SetVoh() - Set comparator levels.

    */

    static FloatM   GetVolHysteresis (const PinM& Pin);
    /** See @ref GetVolHysteresis() */
    static FloatM1D GetVolHysteresis (const PinML& Pins);

    /** @} */

    /** @defgroup DIGITAL_Modes Modes
    @{
    @ingroup DIGITALAPIs
    The Pin Modes section of the DIGITAL driver defines all methods
    that modify and read the digital pin modes.
    */
    // 3. DIGITAL PIN MODES
    /**
    @par Synopsis
    
    - DIGITAL.SetInstrumentMode(Pins, Modes);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
      @endrow
      @startrow
         @cell{ StringM\, StringM1D Modes }
         @cell{ I }
         @stackcell8{ "GX1:PWRMODE:FASTEDGE", "GX1:PWRMODE:HISPEED", "GX1:PWRMODE:HIVOLTAGE", "GX1:SLEWRATE:MAX", "GX1:SLEWRATE:MIN", "MP1:EXT_XOR:DISABLED", "MP1:EXT_XOR:EN_MAP_A" , "MP1:EXT_XOR:EN_MAP_B" }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ X, X, X, X, X, *, *, * }
         @stackcell8{ *, *, *, *, *, X, X, X }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description

    This statement sets the instrument mode for the
    specified digital pins.@newline
    The Modes argument has syntax instrument:field:mode.@newline

    @par This statement controls the following settings for the GX1<sub>x</sub> instrument:
    - Fast Edge - Provides a maximum voltage swing of 0V to 2.6V with a typical slew rate of 2V/1.5ns.
    - High Speed - Provides a maximum voltage swing of 0V to 3V with a typical slew rate of 2V/1.8ns.
    - High Voltage - Provides a maximum voltage swing of -1V to 5.7V with a typical programmable slew rate of Max=5V/3ns and Min=5V/8ns.
    - Maximum slew rate - The slew rate is set so that the typical driver minimum pulse width is 2.5ns.
    - Minimum slew rate - The slew rate is set so that the typical driver minimum pulse width is 8ns (invalid for Fast Edge and High Speed).
    
    @par This statement controls the following settings for the MP1<sub>x</sub> instrument:
    - XOR Disabled - Disables the External XOR feature 
    - XOR Enabled Map A - Enables the External XOR feature utilizing Channel Map A
    - XOR Enabled Map B - Enables the External XOR feature utilizing Channel Map B<br>
    For additional details on this topic refer to <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=MP1x&topic=subsection_MP1xExternalXOR">MP1<sub>x</sub> External XOR</a>
    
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
         @cell{ GX1<sub>x</sub> Instrument power & slew modes
                - "GX1:PWRMODE:FASTEDGE" - set pins to work in fast edge mode
                - "GX1:PWRMODE:HISPEED" - set pins to work in high speed mode
                - "GX1:PWRMODE:HIVOLTAGE" - set pins to work in high voltage mode
                - "GX1:SLEWRATE:MAX" - set pins to use maximum slew rate
                - "GX1:SLEWRATE:MIN" - set pins to use minimum slew rate<br>

		MP1<sub>x</sub> Instrument XOR modes
                - "MP1:EXT_XOR:DISABLED" - disable the External XOR feature
                - "MP1:EXT_XOR:EN_MAP_A" - enable the External XOR feature with channel map A
                - "MP1:EXT_XOR:EN_MAP_B" - enable the External XOR feature with channel map B
              }
      @endrow
    @endtable

    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - Unsupported mode. An attempt is made to pass a mode parameter that is not supported for the specified pin.
    - #ERR_PARAMETER_OUT_OF_RANGE - Attempt to change HS mode, when voltage levels are set for HV mode.
    - #ERR_GENERIC_WARNING  - Illegal instrument  parameter for GX1<sub>x</sub> pin
    
    @par Examples
    @code
        DIGITAL.SetInstrumentMode (MyPins, "GX1:PWRMODE:HIVOLTAGE");
        StringM1D instrMode(MyPins.GetNumPins(),"GX1:PWRMODE:HISPEED");
        DIGITAL.SetInstrumentMode(MyPins,instrMode);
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
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ * }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ * }
         @cell{ * }
      @endrow
      @startrow
         @cell{ StringS Mode }
         @cell{ I }
         @stackcell8{ "GX1:PWRMODE:FASTEDGE", "GX1:PWRMODE:HISPEED", "GX1:PWRMODE:HIVOLTAGE", "GX1:SLEWRATE:MAX", "GX1:SLEWRATE:MIN", "MP1:EXT_XOR:DISABLED", "MP1:EXT_XOR:EN_MAP_A" , "MP1:EXT_XOR:EN_MAP_B" }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ X, X, X, X, X, *, *, * }
         @stackcell8{ *, *, *, *, *, X, X, X }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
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
      @endrow
      @startrow
         @cell{ StringM1D RetModes }
         @cell{ O }
         @stackcell8{ "GX1:PWRMODE:FASTEDGE", "GX1:PWRMODE:HISPEED", "GX1:PWRMODE:HIVOLTAGE", "GX1:SLEWRATE:MAX", "GX1:SLEWRATE:MIN", "MP1:EXT_XOR:DISABLED", "MP1:EXT_XOR:EN_MAP_A" , "MP1:EXT_XOR:EN_MAP_B" }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ X, X, X, X, X, *, *, * }
         @stackcell8{ *, *, *, *, *, X, X, X }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
         @stackcell8{ *, *, *, *, *, *, *, * }
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description

    This statement returns the instrument mode for the specified digital pins. The Modes input argument
    utilizes syntax: instrument:field. The output value, named RetModes, utilizes the following syntax: 
    instrument:field:mode. A match between the supplied "instrument" token and the pin's instrument
    assignment from the Adapterboard object will return a string in the form of instrument:field:mode
    provided the "field" token is a recognized token.
    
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
         @cell{ GX1<sub>x</sub> Instrument power & slew modes
                - "GX1:PWRMODE:FASTEDGE" - indicates pins are set to Fast Edge mode
                - "GX1:PWRMODE:HISPEED" - indicates pins are set to High Speed mode
                - "GX1:PWRMODE:HIVOLTAGE" - indicates pins are set to High Voltage mode
                - "GX1:SLEWRATE:MAX" - indicates pins are set to use maximum slew rate
                - "GX1:SLEWRATE:MIN" - indicates pins are set to use minimum slew rate<br>

		MP1<sub>x</sub> Instrument XOR modes
                - "MP1:EXT_XOR:DISABLED" - indicates the External XOR feature is disabled
                - "MP1:EXT_XOR:EN_MAP_A" - indicates the External XOR feature is enabled with channel map A
                - "MP1:EXT_XOR:EN_MAP_B" - indicates the External XOR feature is enabled with channel map B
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
        DIGITAL.SetInstrumentMode (MyPins, "GX1:PWRMODE:HIVOLTAGE");
        StringM1D instrMode = DIGITAL.GetInstrumentMode(MyPins,"GX1:PWRMODE");
    @endcode
    
    @par See Also
    - SetInstrumentMode() - Sets the instrument mode.
    
    */

    static StringM GetInstrumentMode (const PinM& Pin, const StringS& Mode);
    static StringM1D GetInstrumentMode (const PinML& Pins, const StringS& Mode);

    /**
    @par Synopsis
    
    - DIGITAL.SetDriveMode (Pins, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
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
         @cell{ DigitalDrvModeM1D Mode }
         @cell{ I }
         @stackcell5{ #DIGITAL_DRV_MODE_PATTERN, #DIGITAL_DRV_MODE_HIGH, #DIGITAL_DRV_MODE_LOW, #DIGITAL_DRV_MODE_OFF, #DIGITAL_DRV_MODE_ON }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{  ,X,X,X,X}
         @stackcell5{  , , ,X, }
         @stackcell5{ X,X,X, ,X}
      @endrow
    @endtable
     
    
    @par Description
    This statement sets the drive mode for the specified digital
    pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #DIGITAL_DRV_MODE }
         @cell{ Drive mode.
                 - #DIGITAL_DRV_MODE_PATTERN enables the pattern to control the driver IO ("On" or "Off") and the driver Data ("High" or "Low").
                 This is the default mode upon initialization.
                 - #DIGITAL_DRV_MODE_HIGH forces the driver IO to "On" and forces the driver Data to "High".
                 This mode overrides the pattern control for the driver IO and the driver Data.
                 - #DIGITAL_DRV_MODE_LOW forces the driver IO to "On" and forces the driver Data to "Low".
                 This mode overrides the pattern control for the driver IO and the driver Data.
                 - #DIGITAL_DRV_MODE_OFF forces the driver IO to "Off".
                 This mode overrides the pattern control for the driver IO.
                 - #DIGITAL_DRV_MODE_ON forces the driver IO to "On" and enables the pattern to control the driver Data ("High" or "Low").
                 Upon execution of this statement the driver state will be "High" or "Low" depending on the last state it was programmed to.
                 This mode overrides the pattern control for the driver IO. }
      @endrow
    @endtable
     
    @par AT1<sub>x</sub> drive modes (based on the connected path)<br>
    The available drive mode options for #DIGITAL_LIN_DCL_TO_DUT path are:
    - #DIGITAL_DRV_MODE_ON (default)
    - #DIGITAL_DRV_MODE_HIGH
    - #DIGITAL_DRV_MODE_LOW
    - #DIGITAL_DRV_MODE_OFF (also disconnects LIN loads)
    @par
    The available drive mode options for #DIGITAL_CAN_DCL_TO_DUT path are:
    - #DIGITAL_DRV_MODE_ON (default)
    .
    
    @par Context
        Not context dependent.
    
    @note The SetDriveMode API is supported by the Sequencer for the <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=GX1x&topic=subsection_GX1xDigital">GX1x</a>
    instrument only. See @ref SEQUENCER operations for additional details.

    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetDriveMode (MyPins, DIGITAL_DRV_MODE_OFF);
    @endcode
    
    @par See Also
    - SetCompareMode() - Sets the compare mode.
    - SetLoadMode() - Sets the load mode.
    - GetDriveMode() - Retrieves the drive mode.
    
    */

    static void SetDriveMode (const PinML& Pins, const DigitalDrvModeM& Mode);
    /** See @ref SetDriveMode() */
    static void SetDriveMode (const PinML& Pins, const DigitalDrvModeM1D& Mode);

    /**
    @par Synopsis
    
    - Mode = DIGITAL.GetDriveMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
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
      @endrow
      @startrow
         @cell{ DigitalDrvModeM1D }
         @cell{ O }
         @stackcell5{ #DIGITAL_DRV_MODE_PATTERN, #DIGITAL_DRV_MODE_HIGH, #DIGITAL_DRV_MODE_LOW, #DIGITAL_DRV_MODE_OFF, #DIGITAL_DRV_MODE_ON }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{  ,X,X,X,X}
         @stackcell5{  , , ,X, }
         @stackcell5{ X,X,X, ,X}
      @endrow
    @endtable
     
    
    @par Description
    This statement returns the drive modes for the specified digital
    pins as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #DIGITAL_DRV_MODE }
         @cell{ Drive mode.
                 - #DIGITAL_DRV_MODE_PATTERN indicates that the pattern controls the driver IO ("On" or "Off") and the driver Data ("High" or "Low").
                 - #DIGITAL_DRV_MODE_HIGH indicates that the driver IO is forced "On" and the driver Data is forced "High".
                 The pattern control for the driver IO and the driver Data is overridden.
                 - #DIGITAL_DRV_MODE_LOW indicates that the driver IO is forced "On" and the driver Data is forced "Low".
                 The pattern control for the driver IO and the driver Data is overridden.
                 - #DIGITAL_DRV_MODE_OFF indicates that the driver IO is forced "Off".
                 The pattern control for the driver IO is overridden.
                 - #DIGITAL_DRV_MODE_ON indicates that the driver IO is forced "On" and that the pattern controls the driver Data ("High" or "Low").
                 The pattern control for the driver IO is overridden. }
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
        DigitalDrvModeM1D MyMode = DIGITAL.GetDriveMode (MyPins);
        if (MyMode == DIGITAL_DRV_MODE_OFF) {
            // The drivers of MyPins are off.
        }
    @endcode
    
    @par See Also
    - SetDriveMode() - Sets the drive mode.
    - SetCompareMode() - Sets the compare mode.
    - SetLoadMode() - Sets the load mode.
    
    */

    static DigitalDrvModeM   GetDriveMode (const PinM& Pin);
    /** See @ref GetDriveMode() */
    static DigitalDrvModeM1D GetDriveMode (const PinML& Pins);

    /**
    @par Synopsis
    
    - DIGITAL.SetCompareMode (Pins, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X } 
     @endrow
      @startrow
         @cell{ DigitalCmpModeM1D Mode }
         @cell{ I }
         @stackcell4{ #DIGITAL_CMP_MODE_PATTERN, #DIGITAL_CMP_MODE_MASK, #DIGITAL_CMP_MODE_ACTIVE, #DIGITAL_CMP_MODE_FLOAT }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @emptycell
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
      @endrow
    @endtable
     
    
    @par Description
              
    This statement sets the compare mode for the specified digital pins.
    This statement can modify the compare mode settings of pins whether
    or not they are in the PatternSetup object.

    @note Activating compare on pins not in the PatternSetup could result
    in false failures from those pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #DIGITAL_CMP_MODE }
         @cell{ Compare mode.
                 - #DIGITAL_CMP_MODE_PATTERN puts the compare under pattern control.
                 - #DIGITAL_CMP_MODE_MASK disables all fails. This overrides the 
                 compare pattern control. The fails are disabled upon initialization.
                 - #DIGITAL_CMP_MODE_ACTIVE enables only the active fails\, i.e. fails\, 
                 produced by compare high\, low or valid events.
                 - #DIGITAL_CMP_MODE_FLOAT enables only the fails produced by 
                 compare float (non-valid) events.  }
      @endrow
    @endtable
     
    The pin compare mode can be set by:
    - Execution of a PatternSetup object with a different context
    - Another SetCompareMode()
    - PatternSetup::SetActivePins()
    - PatternSetup::ReloadPinmodes()
    - PatternSetup::Restore()              
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetCompareMode (MyPins, DIGITAL_CMP_MODE_PATTERN);
    @endcode
    
    @par See Also
    - SetDriveMode() - Sets the drive mode.
    - SetLoadMode() - Sets the load mode.
    - GetCompareMode() - Retrieves the compare mode.
    - PatternSetup::SetActivePins() - set a subset of the PatternSetup pins active.
    - PatternSetup::ReloadPinmodes() - reset the PatternSetup pin modes.
    - PatternSetup::Restore() - reset the PatternSetup pin modes and timing.
    
    */

    static void SetCompareMode (const PinML& Pins, const DigitalCmpModeM& Mode);
    /** See @ref SetCompareMode() */
    static void SetCompareMode (const PinML& Pins, const DigitalCmpModeM1D& Mode);

    /**
    @par Synopsis
    
    - Mode = DIGITAL.GetCompareMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
      @endrow
      @startrow
         @cell{ DigitalCmpModeM1D }
         @cell{ O }
         @stackcell4{ #DIGITAL_CMP_MODE_PATTERN, #DIGITAL_CMP_MODE_MASK, #DIGITAL_CMP_MODE_ACTIVE, #DIGITAL_CMP_MODE_FLOAT }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
         @emptycell
         @stackcell4{ X,X, , }
         @stackcell4{ X,X, , }
      @endrow
    @endtable
     
    
    @par Description
              
    This statement returns the compare modes for the specified
    digital pins as a one-dimensional multi-site array.

    The compare modes can be set by any of:
    - execution of a PatternSetup object with a different context
    - SetCompareMode()
    - PatternSetup::SetActivePins()
    - PatternSetup::ReloadPinmodes()
    - PatternSetup::Restore()             

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #DIGITAL_CMP_MODE }
         @cell{ Compare mode.
                 - #DIGITAL_CMP_MODE_PATTERN indicates that the compare 
                 is under pattern control.
                 - #DIGITAL_CMP_MODE_MASK indicates that all fails are 
                 disabled.
                 - #DIGITAL_CMP_MODE_ACTIVE indicates that only active 
                 fails are enabled.
                 - #DIGITAL_CMP_MODE_FLOAT indicates that only the fails 
                 produced by compare float (non-valid) events are 
                 enabled.  }
      @endrow
    @endtable
     
    @note The compare mode returned may be incorrect when using DPIN96
          pins in simulation.
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
        DigitalCmpModeM1D MyMode = DIGITAL.GetCompareMode (MyPins);
        if (MyMode == DIGITAL_CMP_MODE_PATTERN) {
            // The fails are under pattern control for MyPins.
        }
    @endcode
    
    @par See Also
    - SetCompareMode() - Sets the compare mode.
    - SetDriveMode() - Sets the drive mode.
    - SetLoadMode() - Sets the load mode.
    
    */

    static DigitalCmpModeM   GetCompareMode (const PinM& Pin);
    /** See @ref GetCompareMode() */
    static DigitalCmpModeM1D GetCompareMode (const PinML& Pins);

    /**
    @par Synopsis
    
    - DIGITAL.SetLoadMode (Pins, Mode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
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
         @cell{ DigitalLoadModeM1D Mode }
         @cell{ I }
         @stackcell7{ #DIGITAL_LD_MODE_OFF, #DIGITAL_LD_MODE_ACTIVE_LOAD, #DIGITAL_LD_MODE_VTT, #DIGITAL_LD_MODE_HVTT, #DIGITAL_LD_MODE_RLOAD, #DIGITAL_LD_MODE_CLOAD, #DIGITAL_LD_MODE_RCLOAD }
         @stackcell7{ X,X,X, , , ,  }
         @stackcell7{ X,X, , , , ,  }
         @stackcell7{ X,X,X,X, , ,  }
         @stackcell7{ X, ,X, ,X, ,  }
         @stackcell7{ X, ,X, ,X, ,  }
         @stackcell7{ X, ,X, , , ,  }
         @stackcell7{ X, , , ,X,X,X }
         @stackcell7{ X,X, , ,X, ,  }
         @stackcell7{ X, , , , , ,  }

      @endrow
    @endtable

    @par Description

    This statement sets the active current load mode for the
    specified digital pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #DIGITAL_LOAD_MODE }
         @cell{ Load mode. 
                - #DIGITAL_LD_MODE_OFF - disables any
                form of termination. This is the default mode
                upon initialization.
                - #DIGITAL_LD_MODE_ACTIVE_LOAD - enable the  programmable load
                under pattern control. The active load is on when the
                pin driver is off\, and off when the pin driver is on.
                - #DIGITAL_LD_MODE_VTT -  DUT outputs to be terminated
                to Vref with a 50&Omega; load under pattern control. The
                termination is on when the pin driver is off\, and off
                when the pin driver is on.
                - #DIGITAL_LD_MODE_HVTT -  DUT outputs to be terminated
                to Vref with a 50&Omega; load under pattern control. The
                termination is on when the pin driver is off\, and off
                when the pin driver is on.
                HVTT is valid for FX2 and FX-HS digital only. The user
                must set a constraint for Vref (in the PackageTool >
                Pin Types > Show Parameters) greater than 6.5V to use
                HVTT above 6.5V. The use of transmission clamps is not
                allowed when HVTT is enabled.
                - #DIGITAL_LD_MODE_RLOAD -  enable the resistive load
                termination under pattern control. The termination is on
                when the pin driver is off\, and off when the pin driver
                is on.
                - #DIGITAL_LD_MODE_CLOAD -  enable the capacitive load termination.
                - #DIGITAL_LD_MODE_RCLOAD -  enable both the resistive and capacitive load termination. }
      @endrow
    @endtable
     
    @par DPIN96 Resistive Load
    The DPIN96 resistive load mode (RLOAD) is implemented using the current range divider resistors of the PPMU circuit.
    Given this implementation the user needs to be aware of the following side effects when sequencing between a DCL connection
    (established by the DIGITAL drivers) and a PPMU connection (established by the DCTEST and/or VI drivers).
    - The RLOAD functionality and the FV/FI functionality of the PPMU are mutually exclusive.
    - When the user transitions a pin from DCL with RLOAD to PPMU FV/FI mode, the RLOAD setting in hardware is lost.
    - When the user transitions a pin from PPMU FV/FI to DCL, the RLOAD mode is not necessarily restored. The state of the PPMU is
      determined by a) the last programmed FV/FI condition b) the connection sequence of the DCL to PPMU and back.
    - Because RLOAD mode is not necessarily restored, the user is responsible for re-establishing the RLOAD condition should RLOAD
      be required after a PPMU FV/FI operation on a given pin.
    - When the user transitions a pin from DCL with RLOAD to PPMU FV/FI mode, changes to the digital Vref value and/or digital Rlv value
      will disturb the PPMU setup and therefore need to be avoided until the PPMU has been disconnected.
    .
    @newline
    <b>Note:</b> The dynamic resistive pin load (RLoad) has a 10-12nsec new
    latency between the time the pin electronics driver turns off and
    the resistive load is enabled.

    @par GX1<sub>x</sub> Resistive Load
    The GX1<sub>x</sub> resistive pin load (RLOAD) is implemented using termination
    resistors in the pin driver circuit. See @ref SetRlv().

    @par PD3<sub>x</sub> Resistive Load
    The PD3<sub>x</sub> resistive pin load (RLOAD) is implemented using termination
    resistors in the PMU and active load circuit. See @ref SetRlv().
    
    @par AT1<sub>x</sub> Load Modes (based on the path connected)<br>
    The available load mode options for #DIGITAL_LIN_DCL_TO_DUT path are:
    - #DIGITAL_LD_MODE_RCLOAD (default)
    @par
    The available load mode options for #DIGITAL_CAN_DCL_TO_DUT path are:
    - #DIGITAL_LD_MODE_OFF
    - #DIGITAL_LD_MODE_RLOAD
    - #DIGITAL_LD_MODE_CLOAD
    - #DIGITAL_LD_MODE_RCLOAD (default)

    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetLoadMode (MyPins, DIGITAL_LD_MODE_OFF);
    @endcode
    
    @par See Also
    - SetCompareMode() - Sets the compare mode.
    - SetDriveMode() - Sets the drive mode.
    - GetLoadMode() - Retrieves the load mode.
    - SetRlv() - Sets the RLoad value.
    
    */

    static void SetLoadMode (const PinML& Pins, const DigitalLoadModeM& Mode);
    /** See @ref SetLoadMode() */
    static void SetLoadMode (const PinML& Pins, const DigitalLoadModeM1D& Mode);

    /**
    @par Synopsis
    
    - Mode = DIGITAL.GetLoadMode (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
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
      @endrow
      @startrow
         @cell{ DigitalLoadModeM1D }
         @cell{ O }
         @stackcell7{ #DIGITAL_LD_MODE_OFF, #DIGITAL_LD_MODE_ACTIVE_LOAD, #DIGITAL_LD_MODE_VTT, #DIGITAL_LD_MODE_HVTT, #DIGITAL_LD_MODE_RLOAD, #DIGITAL_LD_MODE_CLOAD, #DIGITAL_LD_MODE_RCLOAD }
         @stackcell7{ X,X,X, , , ,  }
         @stackcell7{ X,X, , , , ,  }
         @stackcell7{ X,X,X,X, , ,  }
         @stackcell7{ X, ,X, ,X, ,  }
         @stackcell7{ X, ,X, ,X, ,  }
         @stackcell7{ X, ,X, , , ,  }
         @stackcell7{ X, , , ,X,X,X }
         @stackcell7{ X,X, , ,X, ,  }
         @stackcell7{ X, , , , , ,  }
      @endrow
    @endtable
     
    
    @par Description
    This statement returns the load modes for the specified digital
    pins as a one-dimensional multi-site array.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #DIGITAL_LOAD_MODE }
         @cell{ Load mode. 

                - #DIGITAL_LD_MODE_OFF - no 
                form of termination is enabled. This is the default mode
                upon initialization.
                - #DIGITAL_LD_MODE_ACTIVE_LOAD - the programmable load is
                under pattern control. The active load is on when the
                pin driver is off\, and off when the pin driver is on.
                - #DIGITAL_LD_MODE_VTT -  DUT outputs are terminated
                to Vref with a 50&Omega; load under pattern control. The
                termination is on when the pin driver is off\, and off
                when the pin driver is on.
                - #DIGITAL_LD_MODE_HVTT -  DUT outputs to be terminated
                to Vref with a 50&Omega; load under pattern control. The
                termination is on when the pin driver is off\, and off
                when the pin driver is on.
                HVTT is valid for FX2 and FX-HS digital only. The user
                must set a constraint for Vref (in the PackageTool >
                Pin Types > Show Parameters) greater than 6.5V to use
                HVTT above 6.5V. The use of transmission clamps is not
                allowed when HVTT is enabled.
                - #DIGITAL_LD_MODE_RLOAD -  the resistive load
                termination is enabled under pattern control. The termination is on
                when the pin driver is off\, and off when the pin driver
                is on.
                - #DIGITAL_LD_MODE_CLOAD -  the capacitive load termination is enabled.
                - #DIGITAL_LD_MODE_RCLOAD -  both the resistive and capacitive load termination are enabled. }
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
        DigitalLoadModeM1D MyMode = DIGITAL.GetLoadMode (MyPins);
        if (MyMode == DIGITAL_LD_MODE_VTT) {
            // The load is under pattern control for MyPins.
        }
    @endcode
    
    @par See Also
    - SetCompareMode() - Sets the compare mode.
    - SetDriveMode() - Sets the drive mode.
    - SetLoadMode() - Sets the load mode.
     
    */

    static DigitalLoadModeM   GetLoadMode (const PinM& Pin);
    /** See @ref GetLoadMode() */
    static DigitalLoadModeM1D GetLoadMode (const PinML& Pins);

    /** @} */

    /** @defgroup DIGITAL_States States
    @{
    @ingroup DIGITALAPIs
    The Pin States section of the DIGITAL driver defines all methods
    that modify and read the digital pin states.
    */
    // 4. DIGITAL PIN STATES
    /**
    @par Synopsis
    
    - DIGITAL.SetDriveState (Pins, State);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalDrvStateM1D State }
         @cell{ I }
         @stackcell3{ #DIGITAL_DRV_STATE_OFF, #DIGITAL_DRV_STATE_LOW, #DIGITAL_DRV_STATE_HIGH }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @stackcell3{ X, , }
         @emptycell
      @endrow
    @endtable
         
    @par Description
              
    This statement sets the pin driver state for the specified digital
    pins, independent of a pattern burst. A subsequent pattern burst
    may change the driver state established by this statement. This
    statement will only affect the driver state for pins which have a
    #DIGITAL_DRV_MODE_PATTERN setting (see SetDriveMode()).

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ State }
         @cell{ #DIGITAL_DRV_STATE }
         @cell{ Driver state.
                 - #DIGITAL_DRV_STATE_OFF turns the driver off.
                 - #DIGITAL_DRV_STATE_LOW sets the driver to the logic low level (Vil).
                 - #DIGITAL_DRV_STATE_HIGH sets the driver to the logic high level (Vih). }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    
    @par Examples
    @code
        DIGITAL.SetDriveState (MyPins, DIGITAL_DRV_STATE_LOW); 
    @endcode
    
    @par See Also
    - SetDriveMode() - Sets the drive mode.
    - GetDriveState() - Gets the drive state.
     
    */

    static void SetDriveState (const PinML& Pins, const DigitalDrvStateM& State);
    /** See @ref SetDriveState() */
    static void SetDriveState (const PinML& Pins, const DigitalDrvStateM1D& State);

    /**
    @par Synopsis
    
    - State = DIGITAL.GetDriveState (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ Return  }
         @emptycell
         @emptycell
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
         @cell{ DigitalDrvStateM1D }
         @cell{ O }
         @stackcell3{ #DIGITAL_DRV_STATE_OFF, #DIGITAL_DRV_STATE_LOW, #DIGITAL_DRV_STATE_HIGH }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @stackcell3{ X, , }
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
    This statement returns the current state of the driver, which
    can be a result of a static pattern mode (see SetDriveMode()) or a
    preset state (see SetDriveState()). The return value is meaningful
    only when a pattern is not running.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ State }
         @cell{ #DIGITAL_DRV_STATE }
         @cell{ Driver state.
                 - #DIGITAL_DRV_STATE_OFF indicates that the driver is currently off.
                 - #DIGITAL_DRV_STATE_LOW indicates that the driver is currently at the logic low level (Vil).
                 - #DIGITAL_DRV_STATE_HIGH indicates that the driver is currently at the logic high level (Vih). }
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
        DigitalDrvStateM1D MyState = DIGITAL.GetDriveState (MyPins);
        if (MyState == DIGITAL_DRV_STATE_OFF) {
            // The drivers of MyPins are disabled.
        }
    @endcode
    
    @par See Also
    - SetDriveMode() - Sets the drive mode.
    - SetDriveState() - Sets the drive state.
     
    */

    static DigitalDrvStateM   GetDriveState (const PinM& Pin);
    /** See @ref GetDriveState() */
    static DigitalDrvStateM1D GetDriveState (const PinML& Pins);

    /**
    @par Synopsis
    
    - DIGITAL.ReadCompareState (Pins, State, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCmpStateM1D }
         @cell{ O }
         @stackcell5{ #DIGITAL_CMP_STATE_LOW, #DIGITAL_CMP_STATE_HIGH, 
                 #DIGITAL_CMP_STATE_FLOAT, #DIGITAL_CMP_STATE_REVERSE,
                 #DIGITAL_CMP_STATE_UNKNOWN }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X, , , }
         @emptycell
         @stackcell5{ X,X,X,X, }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCmpStateM1D SimulatedValue }
         @cell{ O }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
    This statement returns the current compare state for the specified
    pins as a one-dimensional multi-site array. The return value is meaningful only
    when a pattern is not running.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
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
         @cell{ A simulated value. 
                 
                 In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database.
                  
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ State }
         @cell{ #DIGITAL_CMP_STATE }
         @cell{ Comparator state.
                 - #DIGITAL_CMP_STATE_LOW indicates that the input signal is 
                 below both the Vol and Voh levels.
                 - #DIGITAL_CMP_STATE_HIGH indicates that the input signal 
                 is above both the Voh and Vol levels.
                 - #DIGITAL_CMP_STATE_FLOAT indicates that the input signal 
                 is above the Vol level and below the Voh level.
                 - #DIGITAL_CMP_STATE_REVERSE indicates that the input 
                 signal is above the Voh level and below the Vol level\, 
                 which only happens when Voh is programmed below Vol. 
                 - #DIGITAL_CMP_STATE_UNKNOWN for DPIN96 only\, both high and low
                 can be reported by the hardware if a transition occurs at the 
                 time of the read\, leading to an unknown state.}
      @endrow
    @endtable
     
    
    @par Context
              
    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".

    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    
    @par Examples
    @code
        DigitalCmpStateM1D MyCmpState;
        DigitalCmpStateM1D ExpectedCmpState(DIGITAL_CMP_STATE_LOW);
        DIGITAL.ReadCompareState (MyPins, MyCmpState, ExpectedCmpState);
        if (MyCmpState == DIGITAL_CMP_STATE_LOW) {
            // The input signals of MyPins are below Vol.
        }
    @endcode
    
    @par See Also
    - TestCompareState() - Tests the compare state.

    */

    static void ReadCompareState (const PinM& Pin, DigitalCmpStateM &State, const DigitalCmpStateM& SimulatedValue);
    /** See @ref ReadCompareState() */
    static void ReadCompareState (const PinML& Pins, DigitalCmpStateM1D &State, const DigitalCmpStateM& SimulatedValue);
    /** See @ref ReadCompareState() */
    static void ReadCompareState (const PinML& Pins, DigitalCmpStateM1D &State, const DigitalCmpStateM1D& SimulatedValue);

    /**
    @par Synopsis
    
    - Result = DIGITAL.TestCompareState (Pins, State, SimResult);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCmpStateM1D State }
         @cell{ I }
         @stackcell5{ #DIGITAL_CMP_STATE_LOW, #DIGITAL_CMP_STATE_HIGH, 
                 #DIGITAL_CMP_STATE_FLOAT, #DIGITAL_CMP_STATE_REVERSE,
                 #DIGITAL_CMP_STATE_UNKNOWN }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X, , , }
         @emptycell
         @stackcell5{ X,X,X,X, }
         @emptycell
      @endrow
      @startrow
         @cell{ TMResultM SimResult }
         @cell{ I }
         @stackcell3{ TM_PASS, TM_FAIL, TM_NOTEST }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @stackcell3{ X,X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ Return  }
         @emptycell
         @emptycell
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
         @cell{ TMResultM }
         @cell{ O }
         @cell{ Multi-site test result }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
    This statement tests the current state of the comparators for
    the specified pins and returns a multi-site test result. This operation is
    meaningful only when a pattern is not running.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ State }
         @cell{#DIGITAL_CMP_STATE}
         @cell{ Expected state.
                 - #DIGITAL_CMP_STATE_LOW tests for a level below Vol.
                 - #DIGITAL_CMP_STATE_HIGH tests for a level above Voh.
                 - #DIGITAL_CMP_STATE_FLOAT tests for a level between Vol and Voh.
                 - #DIGITAL_CMP_STATE_REVERSE indicates that the input 
                 signal is above the Voh level and below the Vol level\, 
                 which only happens when Voh is programmed below Vol. 
                 - #DIGITAL_CMP_STATE_UNKNOWN for DPIN96 only\, both high and low
                 can be reported by the hardware if a transition occurs at the 
                 time of the read\, leading to an unknown state.}
      @endrow
      @startrow
         @cell{ SimResult }
         @cell{ #TM_RESULT }
         @cell{ In simulate mode this parameter will be returned as the result. The parameter is provided so an expected failure can be induced into the simulate behavior of the test. By default this parameter is set to TM_PASS. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TM_RESULT }
         @cell{ A multi-site test result.
                - TM_PASS indicates that all pins of the site are in the specified state.
                - TM_FAIL indicates that not all pins of the site are in the specified state. }
      @endrow
    @endtable
     
    
    @par Context

    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid for the specified pins.
    
    @par Examples
    @code
        TMResultM Res = DIGITAL.TestCompareState (MyPins, DIGITAL_CMP_STATE_LOW,   TM_PASS);
        if (Res == TM_PASS) {
            // The input signals of MyPins are below Vol.
        }
    @endcode
    
    @par See Also
    - ReadCompareState() - Retrieves the compare state.
    - TestCompareStateSequential() - Tests the compare state sequentially.

    */

    static TMResultM TestCompareState (const PinM& Pin, const DigitalCmpStateM& State, const TMResultM& SimResult = TM_PASS); 
    /** See @ref TestCompareState() */
    static TMResultM TestCompareState (const PinML& Pin, const DigitalCmpStateM& State, const TMResultM& SimResult = TM_PASS); 
    /** See @ref TestCompareState() */
    static TMResultM TestCompareState (const PinML& Pins, const DigitalCmpStateM1D& State, const TMResultM& SimResult = TM_PASS);
     

    /**
    @par Synopsis
    
    - Result = DIGITAL.TestCompareStateSequential (Pins, SetState, TestState, Delay, SimResult);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out}
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalDrvStateM1D SetState }
         @cell{ I }
         @stackcell3{ #DIGITAL_DRV_STATE_OFF, #DIGITAL_DRV_STATE_LOW, #DIGITAL_DRV_STATE_HIGH }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @stackcell3{ X, , }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCmpStateM1D TestState }
         @cell{ I }
         @stackcell5{ #DIGITAL_CMP_STATE_LOW, #DIGITAL_CMP_STATE_HIGH, 
                 #DIGITAL_CMP_STATE_FLOAT, #DIGITAL_CMP_STATE_REVERSE,
                 #DIGITAL_CMP_STATE_UNKNOWN }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X, }
         @stackcell5{ X,X, , , }
         @emptycell
         @stackcell5{ X,X,X,X, }
         @emptycell
      @endrow
      @startrow
         @cell{ FloatM1D Delay }
         @cell{ I }
         @cell{ A non-negative delay value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ TMResultM SimResult }
         @cell{ I }
         @stackcell3{ #TM_PASS, #TM_FAIL, #TM_NOTEST }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @stackcell3{ X,X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ Return  }
         @emptycell
         @emptycell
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
         @cell{ TMResultM }
         @cell{ O }
         @cell{ Multi-site test result }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable

    @par Description
              
    This statement performs a sequential test for the comparator state
    of the specified pins. For each pin, the specified drive state is
    set, then the delay is waited, the comparator state is compared with
    the given test state and the original driver state is restored. It
    is useful for static continuity tests and is meaningful only when
    there is no pattern running.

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
         @cell{ SetState }
         @cell{ #DIGITAL_DRV_STATE }
         @cell{ Driver state to apply.
                - #DIGITAL_DRV_STATE_OFF turns the driver off.
                - #DIGITAL_DRV_STATE_LOW sets the driver to the logic low level (Vil).
                - #DIGITAL_DRV_STATE_HIGH sets the driver to the logic high level (Vih). }
      @endrow
      @startrow
         @cell{ TestState }
         @cell{ #DIGITAL_CMP_STATE }
         @cell{ Expected comparator state.
                - #DIGITAL_CMP_STATE_LOW tests for a level below Vol.
                - #DIGITAL_CMP_STATE_HIGH tests for a level above Voh.
                - #DIGITAL_CMP_STATE_FLOAT tests for a level between Vol and Voh.
                - #DIGITAL_CMP_STATE_REVERSE indicates that the input 
                signal is above the Voh level and below the Vol level\, 
                which only happens when Voh is programmed below Vol. 
                - #DIGITAL_CMP_STATE_UNKNOWN for DPIN96 only\, both high and low
                can be reported by the hardware if a transition occurs at the 
                time of the read\, leading to an unknown state.}
      @endrow
      @startrow
         @cell{ SimResult }
         @cell{ #TM_RESULT }
         @cell{ In simulate mode this parameter will be returned as the result. 
                 The parameter is provided so an expected failure can be induced 
                 into the simulate behavior of the test. By default this parameter 
                 is set to #TM_PASS. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TM_RESULT }
         @cell{ A multi-site test result.
                - #TM_PASS indicates that all pins of the site are in the specified state.
                - #TM_FAIL indicates that not all pins of the site are in the specified state. }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid for the specified pins.

    @par Examples

    @code
        DigitalDrvStateM1D MyDrvState(DIGITAL_DRV_STATE_LOW);
        DigitalCmpStateM1D ExpectedCmpState(DIGITAL_CMP_STATE_LOW);
        TMResultM ExpectedResult = TM_PASS;
        FloatM1D delay(MyPins.GetNumPins(), 3ms);
        TMResultM SeqRes = DIGITAL.TestCompareStateSequential (MyPins, MyDrvState, ExpectedCmpState, delay, TM_PASS);
        if (SeqRes == TM_PASS) {
            // The input signals of MyPins are below Vol.
        }
    @endcode

    @par See Also
    - ReadCompareState() - Retrieves the compare state.
    - TestCompareState() - Tests the compare state.

    */

    static TMResultM TestCompareStateSequential(const PinML& Pins, const DigitalDrvStateM1D& SetState, const DigitalCmpStateM1D& TestState, const FloatM1D& Delay, const TMResultM& SimResult = TM_PASS);

    /** @} */

    // DIGITAL TIMING EXCEPTIONS
    /** @defgroup DIGITAL Timing Exceptions
    @{
    @ingroup DIGITALAPIs
    These APIs allow modification of the digital timing.      
            
    @anchor timingExpressions 
    @par Timing Cell Expressions 
            
    The Timing Exception APIs can be used to modify (or return) the period and / or the marker timing values in
    hardware. The APIs require an expression name which map to fields defined within the WaveformTable object.
    The expression name is used to identify the specific value to be modified (or to be read). The expressions
    utilize the following two formats:<br>
    - Period Expression: \<WaveformTableName\>.T0
    - Waveform Cell Expression: \<WaveformTableName\>.\<WaveformCellRowName\>.[Drive|Compare].\<EventName\>

    The EventName field of the expression will vary depending on whether the waveform cell row utilizes a 
    predefined format or an array of events. For format-based programming, the EventName comes from the
    format definition. For event-based programming, the EventName comes from the waveform cell row and will
    default to "D1", "D2" .."D<n>" for Drive events and "C1", "C2" .. "C<n>" for Compare Events. The 
    WaveformTool supports the ability to copy and paste the expression name via a mouse-button-3 operation.

    Rules and Notes:
    - Waveform sub row cells that inherit their values from the main row cannot be used as cell expressions in
      the DIGITAL.AdjustTiming API.
    - The pin list provided by the DIGITAL.AdjustTiming() API must be equal to, or a subset of, the pins in the 
      target waveform table cell row.
    - These APIs do not alter the content of the WaveformTable setup object; instead these APIs are hardware modifiers.
    - Debug tools (such as WaveformCapture and PatternDebug) will reflect the modified timing values.
    - Ensure the Disable Compression check box is checked in the TestTool Service menu or the PatternSetupTool Timing
      Panel WaveformTable Ref row for any timeset to be varied by this statement.

    @note These APIs are designed for making timing exceptions of an existing timing setup. These APIs are not
    designed for performing timing searches. See the Search %Object Access interface for performing timing 
    searches.

    @par Example Using Format Based Programming
    @code
        Unison objects

            __FormatSet MyFormats {
                __Format RZ {
                    __Type = Drive;
                    __NumData = 1;
                    __EventNames              { Entry, On, Data, Return }    // Source of the EventName field of the waveform cell expression name
                    __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveLow }
                    __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow }
                }
            }

            __WaveformTable MyTable {
                __FormatSet MyFormats;
                __AliasMap LTXC_DigMap;
                __Row WTR0 {
                    __Alias = 0, 1;
                    __Pins = __Expression { __String = "MyPin"; __Type = PIN; }
                    __IOType = IOUnidirect;
                    __Drive RZ {
                        __Expression { __String = "t_data"; __Type = s; },    // Expression name MyTable.WTR0.Drive.Data
                        __Expression { __String = "t_low"; __Type = s; }      // Expression name MyTable.WTR0.Drive.Return
                    }
                }
            }

        Unison code

            // Retrieve the timing value for "MyPin" of an event named "Return" in the "Drive"
            // section of a waveform cell row named "WTR0" of the "MyTable" WaveformTable object.
            FloatM1D DriveLowEdge = DIGITAL.GetTiming (MyPin, "MyTable.WTR0.Drive.Return");

    @endcode

    @par Example Using Event Based Programming
    @code
        // Object Syntax:

        __WaveformTable MyTable {
            __AliasMap LTXC_DigMap;
            __Row WTR0 {
                __Alias = 0, 1;
                __Pins = __Expression { __String = "MyPin"; __Type = PIN; }
                __Drive {
                    __EventNames { Entry, D1, D2 }    // Source of the EventName field of the waveform cell expression name
                    __Events {
                        __DriveOn,
                        __DriveData = __Expression { __String = "t_data"; __Type = s; },  // Expression name MyTable.WTR0.Drive.D1
                        __DriveLow = __Expression { __String = "t_low"; __Type = s; }     // Expression name MyTable.WTR0.Drive.D2
                    }
                }
            }
        }

        // Application code:

        // Retrieve the timing value for "MyPin" of an event named "Return" in the "Drive"
        // section of a waveform cell row named "WTR0" of the "MyTable" WaveformTable object.
        FloatM1D DriveLowEdge = DIGITAL.GetTiming (MyPin, "MyTable.WTR0.Drive.D2");

    @endcode

    */ 
    /**
    @par Synopsis 
     
    - DIGITAL.AdjustPeriod (periodExprName, value); 
     
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS &periodExprName }
         @cell{ I }
         @cell{ period expression name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM &value }
         @cell{ I }
         @cell{ period value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description
              
    This statement modifies the period expression value of a 
    waveform table.  This modification will remain in effect until 
    the digital context changes. The modification affects all loaded 
    sites. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ periodExprName }
         @emptycell
         @cell{ The location expression of a valid period definition cell from a
              waveform table. See @ref timingExpressions "Timing Cell Expressions".}
      @endrow
      @startrow
         @cell{ value }
         @emptycell
         @cell{ A new period value. All sites must contain the same
              period value. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @note Ensure the Disable Compression check box is checked in the TestTool Service menu or the PatternSetupTool Timing Panel WaveformTable Ref row for any timeset
    to be varied by this statement.
    
    @par Errors
    - An error will be thrown if the expression name is not found.
    
    @par Examples
    @code
        DIGITAL.AdjustPeriod ("TS01.T0", FloatM(90e-9));
    @endcode
    
    @par See Also
    - AdjustFrequency() - Adjust the period as a frequency
    - GetPeriod() - Get the period value 
    - GetFrequency() - Get the period value as a frequency 
     
    */

    static void AdjustPeriod (const StringS &periodExprName, const FloatM &value); 

    /**
    @par Synopsis 
     
    - DIGITAL.AdjustFrequency (periodExprName, value); 
     
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS &periodExprName }
         @cell{ I }
         @cell{ period expression name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM &value }
         @cell{ I }
         @cell{ period value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description
              
    This statement modifies the period expression value of a 
    waveform table.  This modification will remain in effect until 
    the digital context changes. The modification affects all loaded 
    sites. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ periodExprName }
         @emptycell
         @cell{ The location expression of a valid period definition cell from a
              waveform table.  See @ref timingExpressions "Timing Cell Expressions".}
      @endrow
      @startrow
         @cell{ value }
         @emptycell
         @cell{ A new frequency value. All sites must contain the
              same value. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @note Ensure the Disable Compression check box is checked in the TestTool Service menu or the PatternSetupTool Timing Panel WaveformTable Ref row for any timeset
    to be varied by this statement.
    
    @par Errors
    - An error will be thrown if the expression name is not found.
    
    @par Examples
    @code
        DIGITAL.AdjustFrequency ("TS01.T0", FloatM(100e6));
    @endcode
    
    @par See Also
    - AdjustPeriod() - Adjust the period as a period
    - GetPeriod() - Get the period value 
    - GetFrequency() - Get the period value as a frequency 
     
    */

    static void AdjustFrequency (const StringS &periodExprName, const FloatM &value); 

    /**
    @par Synopsis 
     
    - Period = DIGITAL.GetPeriod (periodExprName); 
     
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS &periodExprName }
         @cell{ I }
         @cell{ period expression name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Return  }
         @emptycell
         @emptycell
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
         @cell{ FloatM }
         @cell{ O }
         @cell{ Period value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description
              
    This statement returns the period expression value of a waveform
    table. If the period has been modified by a previous 
    AdjustPeriod statement, the value returned will reflect the 
    modification. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ periodExprName }
         @emptycell
         @cell{ The location expression of a valid period definition cell from a
              waveform table.  See @ref timingExpressions "Timing Cell Expressions".}
      @endrow
      @startrow
         @cell{ Period }
         @emptycell
         @cell{ The value of the period }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - An error will be thrown if the expression name is not found.
    
    @par Examples
    @code
        FloatM period = DIGITAL.GetPeriod ("TS01.T0"); 
    @endcode
    
    @par See Also
    - AdjustPeriod() - Adjust the period as a period
    - AdjustFrequency() - Adjust the period as a frequency 
    - GetFrequency() - Get the period value as a frequency 
     
    */

    static FloatM GetPeriod (const StringS &periodExprName);

    /**
    @par Synopsis 
     
    - Frequency = DIGITAL.GetFrequency (periodExprName); 
     
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS &periodExprName }
         @cell{ I }
         @cell{ period expression name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Return  }
         @emptycell
         @emptycell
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
         @cell{ FloatM }
         @cell{ O }
         @cell{ Frequency value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description
              
    This statement returns the period expression value of a waveform
    table as a frequency. If the period has been modified by a 
    previous AdjustPeriod or AdjustFrequency statement, the value 
    returned will reflect the modification. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ periodExprName }
         @emptycell
         @cell{ The location expression of a valid period definition cell from a
              waveform table.  See @ref timingExpressions "Timing Cell Expressions".}
      @endrow
      @startrow
         @cell{ Frequency }
         @emptycell
         @cell{ The frequency value of the period }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - An error will be thrown if the expression name is not found.
    
    @par Examples
    @code
        FloatM return = DIGITAL.GetFrequency ("TS01.T0"); 
    @endcode
    
    @par See Also
    - AdjustPeriod() - Adjust the period as a period
    - AdjustFrequency() - Adjust the period as a frequency 
    - GetPeriod() - Get the period value as a period

    */

    static FloatM GetFrequency (const StringS &periodExprName);

    /**
    @par Synopsis 
     
    - DIGITAL.AdjustTiming (pins, markerExprName, value); 
     
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ StringS &markerExprName }
         @cell{ I }
         @cell{ period expression name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM &value }
         @cell{ I }
         @cell{ marker value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D &value }
         @cell{ I }
         @cell{ marker value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement modifies the edge time of a marker in a waveform 
    table. This modification will remain in effect until the digital
    context changes. The modification affects all active sites. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ pins }
         @emptycell
         @cell{ A list of pins that will be affected by the change.
              The pin list must be the same as or a subset of the
              pins in the timeset row referenced by the expression.
              }
      @endrow
      @startrow
         @cell{ markerExprName }
         @emptycell
         @cell{ The location expression of a valid marker definition cell from a
              waveform table.  See @ref timingExpressions "Timing Cell Expressions".}
      @endrow
      @startrow
         @cell{ value }
         @emptycell
         @cell{ A new edge time value. }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
   
   @note Ensure the Disable Compression check box is checked in the TestTool Service menu or the PatternSetupTool Timing Panel WaveformTable Ref row for any timeset
    to be varied by this statement. 
       
    @par Errors
    - An error will be thrown if the expression name is not found.
    
    @par Examples
    @code
        DIGITAL.AdjustTiming (PinML("allins"), "EDGE_TS01.TSR1.Drive.Data", FloatM(20e-9)); 
    @endcode
    
    @par See Also
    - GetTiming() - Get an edge marker value 
     
    */

    static void AdjustTiming (const PinML &pins, const StringS &markerExprName, const FloatM &value);
    /** See @ref AdjustTiming() */
    static void AdjustTiming (const PinML &pins, const StringS &markerExprName, const FloatM1D &value);

    /**
    @par Synopsis 
     
    - EdgeValue = DIGITAL.GetTiming (pins, markerExprName); 
     
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ StringS &markerExprName }
         @cell{ I }
         @cell{ marker expression name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Return  }
         @emptycell
         @emptycell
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
         @cell{ edge value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description
              
    This statement returns the edge time of a marker from a waveform
    table. If the time has been modified by a previous AdjustTiming
    statement, the value returned will reflect the modification. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ markerExprName }
         @emptycell
         @cell{ The location expression of a valid timing edge definition cell from a
              waveform table.  See @ref timingExpressions "Timing Cell Expressions".}
      @endrow
      @startrow
         @cell{ EdgeValue }
         @emptycell
         @cell{ The edge time of the marker }
      @endrow
    @endtable     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - An error will be thrown if the expression name is not found.
    
    @par Examples
    @code
        FloatM1D return = DIGITAL.GetTiming (PinML("allins"),"TS01.TSR1.Drive.Data");
    @endcode
    
    @par See Also            
    - AdjustTiming() - Modify an edge marker value 
     
    */

    static FloatM1D GetTiming (const PinML &pins, const StringS &markerExprName);

    /** @} */



    // 7. DIGITAL BURST CONTROL

    /** @defgroup DIGITAL_Bursts Burst Control
    @{
    @ingroup DIGITALAPIs
    The Burst Control section of the digital driver defines all
    methods that relate to the execution of a pattern burst. %Pattern burst control
    is part of the @ref DigitalTools "Digital Tools" feature in Unison. 
    
    There are 3 ways to start patterns:
    - ExecutePattern() - Executes a pattern without returning a result.            
    - TestPattern() - Executes a pattern and returns a result and optionally enables @ref PatternDataCollection "Pattern Data Collection".
    - StartPattern() - Starts pattern execution but does not wait for completion. Optionally enables @ref PatternDataCollection "Pattern Data Collection".
     
    The pattern name can be specified as:
    - The name of a valid PatternBurst object
    - A valid Pattern object
    - A valid Pattern Label string

    @par Flags
    
    Starting a pattern, whether from idle or from keep-alive, clears all pattern flags.

    @anchor PatternDataCollection
    @par Pattern Data Collection
              
    %Pattern data collection needs to be turned on for either datalogging the results using 
    @ref UTL_DLOG::Functional() "DLOG.Functional()", or for allowing the readback of pattern
    information using GetPatternInfo() or GetPatternPinInfo(). %Pattern datalog collection can
    cost additional execution time, so the driver inhibits the operation unless explicitly
    specified. If a site is passing, only the pattern information for that site is collected,
    representing where the  burst completed.
    The system senses if any enabled datalog method has the EnableScan2007 attribute enabled.
    If so the datalog collection will be promoted to capture dense Scan data on any pattern
    burst that contains scan patterns. The information can be readback using GetScanInfo().

    %Pattern data collection will occur if either:
    <ol>   
        <li>Datalog is set up by OperatorTool -> Setup -> Datalog, and <br>
        Turned on by controls in the OperatorTool, and <br>
        EnableDlog argument of the burst API is set to True. <br> <br>
    OR <br> <br>
        <li>The CollectMode of the DigitalBurstModes is set, and <br>
        The CollectSize of the DigitalBurstModes is > 0, and <br>
        EnableDlog argument of the burst API is set to True. <br>
    </ol>

    - If condition 1 is true, the data collection mode used is set by the datalog system, depending on whether datalogging is set to "On" or "Fails Only".
    - If condition 2 is true, the data collection mode used is set by the DigitalBurstModes structure.
    - If both condition 1 and 2 are true, the data collection mode used is set to accommodate both the datalog and the user's DigitalBurstModes structure.
    
    Regardless which way pattern data collection was turned on, if pattern data got collected
    then 
    - the @ref UTL_DLOG::Functional() "DLOG.Functional()" API will produce datalog records, if datalogging is set 
    up and turned on.
    - The results of the datalog collection can be read using the GetPatternInfo() and
      GetPatternPinInfo() driver calls. If scan collection was enabled the datalog collection
      can be read using the GetScanInfo() driver call.

    %Pattern functional datalog records require 
    - having collected data and 
    - executing the @ref UTL_DLOG::Functional() "DLOG.Functional()" API
    
    If no records were collected, then 
    no datalog records will be produced by the 
    @ref UTL_DLOG::Functional() "DLOG.Functional()" API.
    
    The maximum number of pattern records to be collected is controlled from two places,
    the CollectSize argument and the datalog "Functional Fail Count" control:
    - If datalogging is set up and turned on, but the CollectMode or CollectSize of the DigitalBurstModes structure are not set, then the Datalog Setup "Functional Fail Count" control sets the maximum number of records collected. 
    - If datalogging is not turned on but the CollectMode of the DigitalBurstModes structure is set, then the CollectSize of the DigitalBurstModes structure sets the maximum number of records collected.
    - If both datalogging is set up and turned on and the CollectMode of the DigitalBurstModes structure is set then the number of records collected is the larger of the Functional Fail Count control and the CollectSize of the DigitalBurstModes structure.
    
    The actual number of records collected will be smaller than the maximum if the number of
    failing cycles is smaller than the maximum.
    */

    /**
    @par Synopsis
    
    - DIGITAL.StartPattern (Name, EnableDlog);
    - DIGITAL.StartPattern (Name, Modes, EnableDlog);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ The name of a valid PatternBurst object\, a valid Pattern object\, or a valid Pattern Label string. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ BoolS EnableDlog }
         @cell{ I }
         @cell{ Set to true to enable datalog collection if required.  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ DigitalBurstModes Modes Struct containing additional execution parameters: }
         @cell{ I }
         @emptycell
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
         @cell{ 
             - IntS IgnoreCount }
         @cell{ I }
         @cell{ Ignore from start of burst until this cycle count. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ 
             - DigitalCollectModeS CollectMode }
         @cell{ I }
         @cell{ User defined collection mode, will be merged with datalog control as needed. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ 
             - IntS CollectSize }
         @cell{ I }
         @cell{ Number of failing cycles to collect, will be merged with datalog control as needed. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description

    Start a pattern without waiting for termination. WaitForPatternResult()
    is then used to await the pattern termination, or WaitForPattern()
    when no test result is needed.
    
    The execution is identified by either the name of a Burst object,
    which may represent a chain of multiple patterns, or by the name 
    of a Pattern object or by a Pattern Label string. The driver starts 
    the pattern and returns CPU control to the user as soon as the pattern 
    has successfully been started. The user can optionally set 
    a number of initial cycle counts to inhibit failures on.

    If the pattern system is already running a Keep Alive pattern,
    this statement will continue pattern execution seamlessly from the end of the Keep Alive pattern. If
    the pattern system is running a previous pattern but not in Keep Alive, this
    statement will abort the previous pattern execution before starting the new one.

    With the Pattern parameter only the <i>IgnoreCount</i> will be set to zero.

    If the IgnoreCount field of the optional Modes parameter is specified on a PatternSetup
    using the Multiple Time Domain feature, the count is expected to be in terms of the
    Reference Domain and DataRatio.

    @note Starting a pattern if there is already a pattern running will
    provoke an error, if the pattern is running on DPIN96 hardware. On
    FX digital, the running pattern is silently aborted and the new
    pattern started; no error or message occurs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Pattern Name is:
                - The name of valid PatternBurst object. The PatternBurst object must 
                 be configured in the active PatternSetup 
                 defined in the Entry objects of the TestGroup object.
                - The name of a valid Pattern object\, or a valid 
                 Pattern Label string. The Pattern object must 
                 be configured in the active PatternSetup object 
                 defined in the Entry objects of the TestGroup object. 
                 The Pattern Label string is 
                 composed of a Pattern object name and a 
                 Label separated by a period (&lt;pattern&gt;.&lt;label&gt;). }
      @endrow
      @startrow
         @cell{ EnableDlog }
         @emptycell
         @cell{ Set to true to enable @ref PatternDataCollection "Pattern Data Collection" 
                 if datalogging is also set up and turned on. Datalog records are available
                 after WaitForPatternResult() is called. Use of WaitForPattern() will not
                 provide datalog records. By default this parameter is set to false. }
      @endrow
      @startrow
         @cell{ Modes:: IgnoreCount }
         @emptycell
         @cell{ Optional integer cycle count to inhibit fails from the beginning of 
                 the pattern burst. The hardware will inhibit failures up 
                 to and including the defined cycle count. Setting this 
                 value to negative one will indicate to the driver to use 
                 the PatternBurst definition. Setting this value to zero 
                 will disable the circuit from ignoring failures. On Multiple
                 Time Domain executions this count is expected to represent the
                 Reference Domain and DataRatio. }
      @endrow
      @startrow
         @cell{ Modes:: CollectMode }
         @emptycell
         @cell{ Optional Functional data collection mode.
                 - DIGITAL_COLLECT_PATTERN - collect only the information 
                 that will be returned from the GetPatternInfo() method in 
                 the DigitalPatternInfoStruct.
                 - DIGITAL_COLLECT_PIN_FAILS - collect the GetPatternInfo 
                 record information and also pin information for failing pins.  
                 The pin information is returned from the GetPatternPinInfo() 
                 method in the DigitalPatternPinStruct.
                 - DIGITAL_COLLECT_ALL_PINS - collect the GetPatternInfo 
                 record and also pin information for all pins in the 
                 pattern. The pin information is returned from the 
                 GetPatternPinInfo() method in the DigitalPatternPinStruct.
                 - DIGITAL_COLLECT_SCAN - collect the GetScanInfo record if
                 the pattern execution contains scan patterns. If not a fault
                 will be issued.

                  This parameter and CollectSize must both be 
                 set to be able to collect pattern or scan data.
                  }
      @endrow
      @startrow
         @cell{ Modes:: CollectSize }
         @emptycell
         @cell{ An integer defining the maximum number of failing cycles to 
                 collect information on. This parameter and CollectMode must both be 
                 set to be able to collect pattern data. 
                 The driver will collect up to the defined number 
                 of failures. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    
    @par Examples
    @code
        DIGITAL.StartPattern("MyBurst", true);
        DIGITAL.StartPattern("MyPattern");
        DIGITAL.StartPattern("MyPattern.MyLabel");
                    
        // collect dlog information, followed by a DLOG call:
        DIGITAL.StartPattern ("Pattern1", true);
        TMResultM test_pattern_result = DIGITAL.WaitForPatternResult (TM_PASS);
        DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), 
        test_pattern_result);
        
        // collect information for GetPatternPinInfo 
        // and GetPatternInfo APIs:
        DIGITAL.StartPattern ("Pattern1",
        DigitalBurstModes (DIGITAL_COLLECT_ALL_PINS, 10), true);
        TMResultM test_pattern_result = DIGITAL.WaitForPatternResult (TM_PASS);
        DIGITAL.GetPatternInfo();
    @endcode
    
    @par See Also
    - ExecutePattern() - Executes a pattern without returning a result.
    - TestPattern() - Executes a pattern and returns a result.
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - WaitForPatternResult() - Finishes a pattern burst and returns a result.
    - ReadPatternStatus() - Tests if a pattern burst is running.
    - GetPatternInfo() - Get the pattern data collected 
    - GetPatternPinInfo() - Get the pattern per-pin data collected 
    - PatternSetup - See the PatternSetup object for various services.

    */

    static void StartPattern (const StringS& Name, const BoolS& EnableDlog = false);
    /** See @ref StartPattern() */
    static void StartPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog = false);

    /**
    @par Synopsis
    
    - DIGITAL.ExecutePattern (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ The name of a valid PatternBurst object\, a valid Pattern object\, or a valid Pattern Label string. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description

    Run a pattern to termination without performing a test.
               
    The execution thread is identified by either the name of a
    Burst object, which may represent a chain of multiple patterns,
    or by the name of a Pattern object or by a Pattern Label string. 
    The driver starts the patterns and waits for it to properly terminate or time out. 

    If the pattern system is already running a Keep Alive pattern,
    this statement will continue seamlessly from the end of the Keep Alive pattern. If
    the pattern system is running a previous pattern but not in Keep Alive, this
    statement will abort the previous pattern execution before starting the new
    one.

    A proper termination for a pattern is one of the following
    conditions:
            
    - The pattern finishes due to the burst definition or pattern micro-instructions.
            
    - The pattern asserts the CPU flag.
            
    - It enters a Keep Alive pattern.

    The hardware will be set up to not terminate due to failures. The
    logging will be set up to capture failures from the beginning of the
    pattern until the log memory is filled. The ignore count will be
    defined by the PatternBurst object definition.

    @note Starting a pattern if there is already a pattern running will
    provoke an error, if the pattern is running on DPIN96 hardware. On
    FX digital, the running pattern is silently aborted and the new
    pattern started; no error or message occurs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Pattern Name is:
                - The name of valid PatternBurst object. The PatternBurst object must 
                 be configured in the active PatternSetup 
                 defined in the Entry objects of the TestGroup object.
                - The name of a valid Pattern object\, or a valid 
                 Pattern Label string. The Pattern object must 
                 be configured in the active PatternSetup object 
                 defined in the Entry objects of the TestGroup object. 
                 The Pattern Label string is 
                 composed of a Pattern object name and a 
                 Label separated by a period (&lt;pattern&gt;.&lt;label&gt;). }
      @endrow
    @endtable
    
    @par Context
              
    These methods must be called within the scope of an active PatternSetup object.

    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no appropriate PatternSetup object is in scope.
    
    @par Examples
    @code
        DIGITAL.ExecutePattern("MyBurst");
        DIGITAL.ExecutePattern("MyPattern");
        DIGITAL.ExecutePattern("MyPattern.MyLabel");
    @endcode
    
    @par See Also
    - StartPattern() - Starts a pattern execution.
    - TestPattern() - Executes pattern and returns a result.
    - SetTimeout() - Defines the timeout.
    - PatternSetup - See the PatternSetup object for various services.

    */

    static void ExecutePattern (const StringS& Name);

    /**
    @par Synopsis
    
    - Result = DIGITAL.TestPattern (Name, EnableDlog, SimResult);
    - Result = DIGITAL.TestPattern (Name, Modes, EnableDlog, SimResult);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ The name of a valid PatternBurst object\, a valid Pattern object\, or a valid Pattern Label string. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ BoolS EnableDlog }
         @cell{ I }
         @cell{ Set to true to enable datalog collection if required.  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ DigitalBurstModes Modes<br> 
                 Struct containing additional execution parameters: }
         @cell{ I }
         @emptycell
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
         @cell{ 
          - IntS IgnoreCount }
         @cell{ I }
         @cell{ Ignore from start of burst until this cycle count. }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ 
             - DigitalCollectModeS CollectMode }
         @cell{ I }
         @cell{ User defined collection mode, will be merged with datalog control as needed. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ 
          - IntS CollectSize }
         @cell{ I }
         @cell{ Number of failing cycles to collect, will be merged with datalog control as needed. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ TMResultM SimResult }
         @cell{ I }
         @stackcell4{ #TM_PASS, #TM_FAIL, #TM_NOTEST, #TM_TIMEOUT }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @emptycell
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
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
      @endrow
      @startrow
         @cell{ TMResultM }
         @cell{ O }
         @stackcell4{ #TM_PASS, #TM_FAIL, #TM_NOTEST, #TM_TIMEOUT }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @emptycell
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
      @endrow
    @endtable
     
    
    @par Description
              
    Run a pattern to termination and get a test result. 

    The execution is identified by either the name of a Burst
    object, which may represent a chain of multiple patterns,
    or by  the name of a Pattern object or by a Pattern Label string. 
    The driver starts the pattern, waits for it to properly terminate 
    or time out, and returns a pass, fail, notest, or timeout result. 
    The user can optionally set a number of initial cycle counts to 
    inhibit failures on.

    @note If the pattern goes to a pause state (CPU flag) the
    driver will return immediately with a #TM_NOTEST result and no datalog processing
    will be done.

    If the pattern system is already running a Keep Alive pattern,
    this statement will continue pattern execution seamlessly 
    from the end of the Keep Alive pattern. If
    the pattern system is running a previous pattern but not in Keep Alive, this
    statement will abort the previous pattern execution before starting the new
    one.

    A proper termination for a pattern execution is one of the following
    conditions:
            
    - The pattern finishes due to the burst definition or pattern micro-instructions.
            
    - The pattern enters a pause condition (CPU flag). Returned result is #TM_NOTEST.
            
    - The pattern enters a Keep Alive pattern.

    For the version with the Pattern parameter only the <i>IgnoreCount</i> will be set to zero.

    If the IgnoreCount field of the optional Modes parameter is specified on a PatternSetup
    using the Multiple Time Domain feature, the count is expected to be in terms of the
    Reference Domain and DataRatio.

    These statements return a multi-site <i>TMResultM</i> variable
    representing the result of the pattern execution.

    @note Starting a pattern if there is already a pattern running will
    provoke an error, if the pattern is running on DPIN96 hardware. On
    FX digital, the running pattern is silently aborted and the new
    pattern started; no error or message occurs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Pattern Name is:
                - The name of valid PatternBurst object. The PatternBurst object must 
                 be configured in the active PatternSetup 
                 defined in the Entry objects of the TestGroup object.
                - The name of a valid Pattern object\, or a valid 
                 Pattern Label string. The Pattern object must 
                 be configured in the active PatternSetup object 
                 defined in the Entry objects of the TestGroup object. 
                 The Pattern Label string is 
                 composed of a Pattern object name and a 
                 Label separated by a period (&lt;pattern&gt;.&lt;label&gt;). }
      @endrow
      @startrow
         @cell{ EnableDlog }
         @emptycell
         @cell{ Set to true to enable @ref PatternDataCollection "Pattern Data Collection" 
                 if datalogging is also set up and turned on. 
                 By default this parameter is set to false. }
      @endrow
      @startrow
         @cell{ Modes:: IgnoreCount }
         @emptycell
         @cell{ Optional integer cycle count to inhibit fails on from the 
                 beginning of the pattern burst. The hardware will 
                 inhibit failures up to and including the defined 
                 cycle count. Setting this value to negative one 
                 will indicate to the driver to use the PatternBurst 
                 definition. Setting this value to zero will disable 
                 the circuit from ignoring failures. On Multiple Time 
                 Domain executions this count is expected to represent the
                 Reference Domain and DataRatio. }
      @endrow
      @startrow
         @cell{ Modes:: CollectMode }
         @cell{ #DIGITAL_COLLECT_MODE }
         @cell{ Optional Functional data collection mode.
                 - #DIGITAL_COLLECT_PATTERN - collect only the information 
                 that will be returned from the GetPatternInfo() method in 
                 the DigitalPatternInfoStruct.
                 - #DIGITAL_COLLECT_PIN_FAILS - collect the GetPatternInfo 
                 record information and also pin information for failing pins.  
                 The pin information is returned from the GetPatternPinInfo() 
                 method in the DigitalPatternPinStruct.
                 - #DIGITAL_COLLECT_ALL_PINS - collect the GetPatternInfo 
                 record and also pin information for all pins in the 
                 pattern. The pin information is returned from the 
                 GetPatternPinInfo() method in the DigitalPatternPinStruct.
                 - #DIGITAL_COLLECT_SCAN - collect the GetScanInfo record if
                 the pattern execution contains scan patterns. If not a fault
                 will be issued.
                  
                 This parameter and CollectSize must both be 
                 set to be able to collect pattern or scan data. 
                  }
      @endrow
      @startrow
         @cell{ Modes:: CollectSize }
         @emptycell
         @cell{ An integer defining the maximum number of failing cycles to 
                 collect information on. This parameter and CollectMode must both be 
                 set to be able to collect pattern data. 
                 The driver will collect up to the defined number 
                 of failures. }
      @endrow
      @startrow
         @cell{ SimResult }
         @cell{ #TM_RESULT }
         @cell{ In simulate mode this parameter will be 
                 returned as the result. The parameter is provided 
                 so an expected failure can be induced into the 
                 simulate behavior of the test. By default this 
                 parameter is set to #TM_PASS. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #TM_RESULT }
         @cell{ A <i>TMResultM</i> variable with the multi-site 
                 result of the pattern burst. Each site in the 
                 variable will contain one of the following settings:
                 - #TM_PASS - %Pattern execution passed on this site.
                 - #TM_FAIL - %Pattern execution failed on this site.
                 - #TM_NOTEST - This site was not active or the CPU
                  flag was sensed. 
                 - #TM_TIMEOUT - %Pattern execution was aborted due to 
                 lapse of either the specified or default timeout. }
      @endrow
    @endtable
              
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no appropriate PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    
    @code
        TMResultM Res = DIGITAL.TestPattern("MyBurst", true);
        TMResultM Res = DIGITAL.TestPattern("MyPattern");
        TMResultM Res = DIGITAL.TestPattern("MyPattern.MyLabel");
        
        // collect dlog information, followed by a DLOG call:
        TMResultM test_pattern_result = DIGITAL.TestPattern ("Pattern1", true);
        DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), TM_PASS);
        
        // collect information for GetPatternPinInfo 
        // and GetPatternInfo APIs:
        TMResultM test_pattern_result = DIGITAL.TestPattern ("Pattern1", 
            DigitalBurstModes (DIGITAL_COLLECT_ALL_PINS, 10), true);
        DIGITAL.GetPatternInfo();
    @endcode
    
    @par See Also
    - ExecutePattern() - Executes a pattern without returning a result.
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - WaitForPatternResult() - Finishes a pattern burst and returns a result.
    - ReadPatternStatus() - Tests if a pattern burst is running.
    - SetTimeout() - Defines the timeout.
    - GetPatternInfo() - Get the pattern data collected 
    - GetPatternPinInfo() - Get the pattern per-pin data collected 
    - PatternSetup - See the PatternSetup object for various services.
     
    */

    static TMResultM TestPattern (const StringS& Name, const BoolS &EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);
    /** See @ref TestPattern() */
    static TMResultM TestPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog = false, const TMResultM& SimulatedValue = TM_PASS);

    /**
    @par Synopsis
    
    - DIGITAL.WaitForPattern ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description

    The <tt>DIGITAL.WaitForPattern</tt> method is used to wait for an
    already running pattern to properly terminate or time out. If there is no
    pattern running, the routine will return immediately. A proper termination for
    a pattern is one of the following conditions:
            
    - The pattern finishes due to the Burst definition or pattern micro-instructions.
            
    - The pattern asserts the CPU flag.
            
    - The burst enters a Keep Alive pattern.

    This is a safe way to check if the pattern is running and wait
    for it to terminate or a timeout to occur.
    
    In simulation, the method returns immediately.
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    No errors apply.
    
    @par Examples
    @code
        DIGITAL.WaitForPattern();
    @endcode
    
    @par See Also
    - StartPattern() - Starts a pattern execution.
    - ExecutePattern() - Executes a pattern without returning a result.
    - ReadPatternStatus() - Tests if a pattern burst is running.
    - SetTimeout() - Defines the timeout.
     
    */

    static void WaitForPattern ();

    /**
    @par Synopsis
    
    - Result = DIGITAL.WaitForPatternResult (SimResult);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ TMResultM SimResult }
         @cell{ I }
         @stackcell4{ #TM_PASS, #TM_FAIL, #TM_NOTEST, #TM_TIMEOUT }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @emptycell
         @emptycell
         @stackcell4{ X,X,X,X}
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
      @endrow
      @startrow
         @cell{ TMResultM }
         @cell{ O }
         @stackcell4{ #TM_PASS, #TM_FAIL, #TM_NOTEST, #TM_TIMEOUT }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @emptycell
         @emptycell
         @stackcell4{ X,X,X,X}
      @endrow
    @endtable
     
    
    @par Description

    The <tt>DIGITAL.WaitForPatternResult</tt> method is used to finish
    a pattern burst execution and to obtain a pass/fail result if applicable. The routine
    will wait for the pattern burst to properly terminate. It is meant to
    be used when the pattern has been started using StartPattern(). If it is
    used when the pattern has been started using ExecutePattern(), the 
    result returned is #TM_NOTEST.
              
    A proper termination for
    a pattern is one of the following conditions:
            
    - The pattern finishes due to the Burst definition or pattern micro-instructions.
            
    - The pattern asserts the CPU flag.
            
    - The burst enters a Keep Alive pattern.

    The driver will return a multi-site <i>TMResultM</i> value
    representing the result of the pattern execution. If the pattern has already
    terminated execution, the driver will return the result of that pattern
    execution if applicable.

    In simulation, the method returns immediately.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SimResult }
         @cell{ #TM_RESULT }
         @cell{ In simulate mode this parameter will be 
                 returned as the result. The parameter is 
                 provided so an expected failure can be 
                 induced into the simulate behavior of the test. 
                 By default this parameter is set to TM_PASS. }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ #TM_RESULT }
         @cell{ A TMResultM variable with the multi-site result 
                 of the pattern burst. Each site in the variable 
                 will contain one of the following settings:
                 - #TM_PASS - %Pattern execution passed on this site.
                 - #TM_FAIL - %Pattern execution failed on this site.
                 - #TM_NOTEST - This site was not active or the 
                 CPU flag was sensed\, or the pattern was started using
                 ExecutePattern().
                 - #TM_TIMEOUT - %Pattern execution was aborted 
                 due to lapse of the defined timeout. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.

    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".

    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    No errors apply.
    
    @par Examples
    @code
        TMResultM MyTestResult = DIGITAL.WaitForPatternResult(TM_PASS);
    @endcode
    
    @par See Also
    - TestPattern() - Executes pattern and returns a result.
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - ReadPatternStatus() - Tests if a pattern burst is running.
    - SetTimeout() - Defines the timeout.
    - PatternSetup - See the PatternSetup object for various services.
     
    */

    static TMResultM WaitForPatternResult (const TMResultM& SimulatedValue);

    /**
    @par Synopsis
    
    - DIGITAL.AbortPattern ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    The <tt>DIGITAL.AbortPattern</tt> method is used to
    unconditionally terminate a running pattern. If there is no pattern running,
    the routine will return immediately.
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    No errors apply.
    
    @par Examples
    @code
        DIGITAL.AbortPattern();
    @endcode
    
    @par See Also
    - StartPattern() - Starts a pattern execution.
    - ExecutePattern() - Executes a pattern without returning a result.
    - ReadPatternStatus() - Tests if a pattern burst is running.

    */

    static void AbortPattern ();

    /**
    @par Synopsis
    
    - DIGITAL.ReadPatternStatus (Status);
    - DIGITAL.ReadPatternStatus (Status, SimulatedValue);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalPatternStatusM Status }
         @cell{ O }
         @stackcell3{ #DIGITAL_PATTERN_IDLE, #DIGITAL_PATTERN_RUNNING, #DIGITAL_PATTERN_KAP }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X, }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
      @endrow
      @startrow
         @cell{ DigitalPatternStatusM SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description
    The <tt>DIGITAL.ReadPatternStatus</tt> method will check to see if
    the pattern system is running and return the result. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ #DIGITAL_PATTERN_STATUS }
         @cell{ A simulated value. In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database. 
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result 
                 (typically zero). }
      @endrow
      @startrow
         @cell{ Status }
         @cell{ #DIGITAL_PATTERN_STATUS }
         @cell{ A multi-site pattern status.
                 - #DIGITAL_PATTERN_IDLE indicates that no pattern 
                 is running for the given site.
                 - #DIGITAL_PATTERN_RUNNING indicates that a non 
                 keep-alive pattern is running for the given site.
                 - #DIGITAL_PATTERN_KAP indicates that a keep-alive 
                 pattern is running for the given site. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    No errors apply.
    
    @par Examples
    @code
        DigitalPatternStatusM Status;
        DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_IDLE);
        if (Status == DIGITAL_PATTERN_IDLE) {
            // The pattern has finished on all sites
            ...
        }
    @endcode
    
    @par See Also
    - StartPattern() - Starts a pattern execution.
     
    */

    static void ReadPatternStatus (DigitalPatternStatusM &status);
    /** See @ref ReadPatternStatus() */
    static void ReadPatternStatus (DigitalPatternStatusM &status, const DigitalPatternStatusM& SimulatedValue);

    /**
    @par Synopsis
    
    - NumRecs = DIGITAL.GetNumPatternInfoRecs ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ IntM NumRecs  }
         @cell{ O }
         @cell{ Number of collected PatternInfo records per site. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
              
    This statement returns the number of PatternInfo records that
    were collected on the last Burst. The collection is done in response to
    explicit instructions or in response to 
    @ref PatternDataCollection "Pattern Data Collection". The
    information can then be read from the GetPatternInfo() and GetPatternPinInfo()
    methods. The collected data will stay persistent until the next
    pattern burst or a change in the active PatternSetup object. This method is
    provided as a convenience in that the same information can be obtained by
    calling the GetPatternInfo() method and reading the NumRecords parameter.
        
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ Total number of records collected per site\, 
                 a number greater than or equal to zero. }
      @endrow
    @endtable
    
    @par Context
    It must be called after a pattern burst and before changing the
    PatternSetup.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    
    @par Examples
    @code
        IntM num_recs = DIGITAL.GetNumPatternInfoRecs();
        if (num_recs != 0) {
            ...
        }
    @endcode
    
    @par See Also
    - GetPatternInfo() - Retrieves pattern burst information.
    - GetPatternPinInfo() - Obtains pin failure information.
    - TestPattern() - Executes pattern and returns a result.
     
    */

    static IntM GetNumPatternInfoRecs ();

    /**
    @par Synopsis
    
    - Info = DIGITAL.GetPatternInfo ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalPatternInfoStruct }
         @cell{ O }
         @cell{ A structure containing the results. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description

    The <tt>DIGITAL.GetPatternInfo</tt> method returns the results,
    pattern locations, cycle counts, and configuration of the previous pattern
    burst. The main purpose for this method is to supply the fields needed for
    functional datalog collection, but the information can be useful for many
    reasons. Requires @ref PatternDataCollection "Pattern Data Collection".

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A DigitalPatternInfoStruct structure 
                 representing a list of logged cycles. 
                 Note that the number of cycles can be 
                 different per site. The log depth is controlled 
                 through the Datalog dialog of the OpTool. }
      @endrow
    @endtable
    
    @par Context
    It must be called after a pattern burst and before changing the
    PatternSetup.
    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    
    @par Examples
    @code
        DigitalPatternInfoStruct PatternInfo = DIGITAL.GetPatternInfo();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
        {
            if (PatternInfo.Result[*siter] == TM_FAIL) {
                // The pattern for this site has failed
                ...
            }
        }
    @endcode
    
    @par See Also
    - GetPatternPinInfo() - Obtains pin failure information.
    - TestPattern(), StartPattern() - can enable @ref PatternDataCollection "Pattern Data Collection"
     
    */

    static DigitalPatternInfoStruct GetPatternInfo ();

    /**
    @par Synopsis
    
    - Info = DIGITAL.GetPatternPinInfo ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalPatternPinStruct }
         @cell{ O }
         @cell{ A structure containing the results. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    
    @par Description

    The <tt>DIGITAL.GetPatternPinInfo</tt> method returns the logged pin
    information representing the previous pattern burst. The main purpose for this
    method is to supply the fields needed for functional datalog collection, but
    the information can be useful for many reasons. This method provides additional
    information to the data returned by GetPatternInfo(). The return
    value is again a list of multi-site records, one per logged cycle.
    Requires @ref PatternDataCollection "Pattern Data Collection".

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Info }
         @emptycell
         @cell{ A DigitalPatternPinStruct structure representing a 
                 list of logged cycles. Note that the number of cycles can 
                 be different per site. The log depth is controlled through 
                 the Datalog dialog of the OpTool. }
      @endrow
    @endtable
    
    @par Context
    It must be called after a pattern burst and before changing the
    PatternSetup.
    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    
    @par Examples
    @code
        PatternInfo = DIGITAL.GetPatternInfo();
        DigitalPatternPinStruct PinInfo = DIGITAL.GetPatternPinInfo();
        for (SiteIter siter = ActiveSites.Begin (); !siter.End(); ++siter) {
            if (PatternInfo.Result[*siter] == TM_FAIL) {
                IntM NumCycles = PatternInfo.NumRecords;
                int NumPins = PinInfo.Pins.GetNumPins();
         
                // Go through the log and print the failing pins:
                for (int cycle_index = 0; cycle_index < NumCycles; cycle_index++) {
                    for (int pin_index = 0; pin_index < NumPins; pin_index++) {
                        if (!PinInfo.PinStatus[*siter][cycle_index][pin_index]) {
                            char DlogChar = PinInfo.DatalogChar[*siter][cycle_index][pin_index];
                            std::cout << " Pin " << PinInfo.Pins[pin_index].GetName() << " is failing: " << DlogChar << "\n";
                        }
                    }
                }
            }
        }
    @endcode
    
    @par See Also
    - GetPatternInfo() - Retrieves pattern burst information.
    - TestPattern(), StartPattern() - can enable @ref PatternDataCollection "Pattern Data Collection"
    */

    static DigitalPatternPinStruct GetPatternPinInfo ();

    /**
    @par Synopsis
    
    - BoolS = DIGITAL.GetScanInfoAvailable ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ BoolS }
         @cell{ O }
         @cell{ Did the last burst collect Scan failure information? }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description

    This statement returns true if the digital driver collected Scan failure
    information on the last pattern burst. There are multiple factors that
    can prevent the driver from collecting Scan failure information. In order
    for Scan failure information to be collected the burst must contain Scan
    patterns\, at least one enabled datalog method has the EnableScan2007
    attribute enabled or the specified COLLECT_MODE parameter to the burst
    execution was set to DIGITAL_COLLECT_SCAN\, and at least one digital
    physical driver in the burst supports Scan failure collection.
    The collection is done in response to explicit instructions or in response to 
    @ref PatternDataCollection "Pattern Data Collection".

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A boolean value where true indicates that Scan failure
                 collection was done. }
      @endrow
    @endtable
    
    @par Context
    It must be called after a pattern burst and before changing the
    PatternSetup.
    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None.            
    
    @par Examples
    @code
        BoolS has_scan_fails = DIGITAL.GetScanInfoAvailable();
        if (has_scan_fails != 0) {
            ...
        }
    @endcode
    
    @par See Also
    - GetNumScanFails() - Retrieves number of Scan failures per site.
    - GetScanInfo() - Obtains Scan failure information.
    - TestPattern() - Executes pattern and returns a result.
     
    */

    static BoolS GetScanInfoAvailable ();

    /**
    @par Synopsis
    
    - NumRecs = DIGITAL.GetNumScanFails ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ BoolS }
         @cell{ O }
         @cell{ Number of collected Scan fails per site. }
         @cell{   }
         @cell{   }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{   }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description

    This statement returns the number of Scan failures per site that
    were collected on the last Burst. The collection is done in response to
    explicit instructions or in response to 
    @ref PatternDataCollection "Pattern Data Collection". The
    information can then be read from the GetScanInfo() method. The collected data 
    will stay persistent until the next pattern burst or a change in the active 
    PatternSetup object. This method is provided as a convenience in that the same 
    information can be obtained by calling the GetScanInfo() method and reading the 
    NumRecords parameter.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Total number of records failures per site\, 
                 a number greater than or equal to zero. }

      @endrow
    @endtable
    
    @par Context
    It must be called after a pattern burst and before changing the
    PatternSetup.
    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None.            
    
    @par Examples
    @code
        IntM num_recs = DIGITAL.GetNumScanFails();
        if (num_recs != 0) {
            ...
        }
    @endcode
    
    @par See Also
    - GetScanInfo() - Obtains Scan failure information.
    - GetPatternInfo() - Retrieves pattern burst information.
    - GetPatternPinInfo() - Obtains pin failure information.
    - TestPattern() - Executes pattern and returns a result.
     
    */

    static IntM GetNumScanFails ();

    /**
    @par Synopsis
    
    - Info = DIGITAL.GetScanInfo ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalScanInfoStruct }
         @cell{ O }
         @cell{ A structure containing the results. }
         @cell{   }
         @cell{   }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{   }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description

    The <i>DIGITAL.GetScanInfo</i> method returns the failing scan pin failures
    with cycle counts relative to the beginning of the scan pattern that the
    failure occurred in. For each failure the expect alias will also be returned.
    The main purpose for this method is to supply the fields needed for scan 2007.1
    datalog collection, but the information can be useful for many reasons. 
    Requires @ref PatternDataCollection "Pattern Data Collection".

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{  A <i>DigitalScanInfoStruct</i> structure representing a list of logged cycles and pin failures. Note that the number of failures can be different per site. The log depth is
                 controlled through the Datalog dialog of the OpTool.
                 - StringS BurstName - String passed into pattern driver.
                 - PatternBurst Burst - Active pattern burst object at time of call if applicable.
                 - PatternSetup Setup - Active PatternSetup object at time of call.
                 - StringS TestName - Name of Test object that scan data was collected within.
                 - UnsignedS BurstCount - Total number of cycle counts in burst.
                 - StringS1D Patterns - List of Scan patterns within burst.
                 - UnsignedS1D PatternCounts - Cycle counts for each Scan pattern.
                 - PinML Pins - Active pattern pins of burst.
                 - UnsignedM TotalFails - Overall number of pin and cycle fails per site for the pattern burst. Read the NumRecords field for the number of fails collected which can be limited.
                 - IntM NumRecords - The number of pin and cycle fails per site. In a passing pattern this will be set to zero. There are multiple associated variables for the collected fail 
                   information\, FailCounts\, FailPins\, ExpectAlias\, PatternIndex\, PatternVec\, ScanRegister (chain number)\, and ScanBit (bit cell number). Each of these arrays will have 
                   the same number of elements. The size of these arrays per site can be greater than the number of fails collected. This variable should be used for size when reading the 
                   failure variables. It should be noted that the specified number of failures to collect in the datalog system or in the CollectSize parameter represent the number of fail 
                   cycles whereas the number of fails identified here represents the number of cycle / pin failures which can be much greater when multiple scan chains are failing.
                 - UnsignedM1D FailCount - Array of failing cycle counts for the burst. The same cycle count can occur multiple times but will have different associated pin indexes. 
                 - UnsignedM1D FailPin - Array of indexes into the Pins variable identifying the failing pin for the associated failure. The same pin index can occur multiple times but will 
                   have different associated fail cycle counts.
                 - StringM ExpectAlias - Array of Alias expected characters for the associated cycle and pin failures.
                 - IntM1D PatternIndex - Index into Patterns variable for failure. 
                 - IntM1D PatternVec - Pattern vector offset of failure. 
                 - IntM1D ScanRegister - Scan vector number (chain number) if applicable. The <i>ScanRegister</i> is the instance number of the scan vector (starting at 1) in the pattern object
                   and the <i>ScanBit</i> is the bit cell number (starting at 1) within the scan vector. If the identified cycle does not represent a scan cycle the variable for the site will be 
                   equal to negative one (-1).
                 - IntM1D ScanBit - Scan bit cell number if applicable. The <i>ScanBit</i> is the bit cell into the scan vector or register representing the identified cycle. If the identified 
                   cycle does not represent a scan cycle the variable for the site will be equal to negative one (-1). The information is available after a pattern burst up to the point of another 
                   pattern burst or the execution of another PatternSetup as context. If called out of context the driver will fault. }

      @endrow
    @endtable
    
    @par Context
    It must be called after a pattern burst and before changing the
    PatternSetup.
    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API, which disables @ref PatternDataCollection "Pattern Data Collection".
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None.            
    
    @par Examples
    @code
        DigitalScanInfoStruct ScanInfo = DIGITAL.GetScanInfo();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            if (PatternInfo.NumRecords[*siter] > 0) {
                // The pattern for this site has failed
                ...
            }
        }
    @endcode
    
    @par See Also
    - GetNumScanFails() - Retrieves number of Scan failures per site.
    - GetPatternInfo() - Retrieves pattern burst information.
    - GetPatternPinInfo() - Obtains pin failure information.
    - TestPattern(), StartPattern() - can enable @ref PatternDataCollection "Pattern Data Collection"
     
    */

    static DigitalScanInfoStruct GetScanInfo ();

    /**
    @par Synopsis
    
    - DIGITAL.SetJSRIAddress (Label);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringM Label }
         @cell{ I }
         @cell{ A valid Pattern label for the active PatternSetup }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.SetJSRIAddress</tt> method defines the indirect pattern subroutine address.
    The two micro-instructions that operate on the indirect subroutine address are JSRI and CJSRI.
    The scope of the address is valid for the duration of a given PatternSetup object.
    The address is cleared upon the end-of-test event and also upon a change in PatternSetup context.
    In case the user sets the address while the pattern system is idle (or in keep-alive mode),
    the JSRI address is intended for subsequent pattern bursts.
    In case the user sets the address while the pattern system is busy (CPU/Flag loops),
    the JSRI address is intended for the current pattern burst and will remain set for subsequent pattern bursts.
    The DIGITAL.SetJSRIAddress method contains Extended Validation checks to ensure that
    the provided pattern address can be realized/resolved within the context of the active or subsequent burst.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Label }
         @cell{ A multi-site string representing a pattern label in 
                 the format &lt;pattern name&gt;.&lt;label&gt;.  }
      @endrow
    @endtable
    
    @par Context
    This method must be called within the scope of an active PatternSetup object.
    
    @note The SetJSIAddress API can be called (1) while the pattern system is in an idle or keep-alive state or (2) while the pattern system is in a busy state.<br>
    When calling the SetJSRIAddress API while the pattern system is in an idle or keep-alive state, the given pattern label is intended to set the JSRI address for subsequent pattern bursts.<br>
    When calling the SetJSRIAddress API while the pattern system is in a busy state, the given pattern label is intended for the current pattern burst and will remain set for subsequent pattern bursts.<br>
    The SetJSRIAddress API must be called before executing a pattern burst containing a JSRI or CJSRI micro-instruction; failure to do so will result in unexpected behavior.

    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a pattern label that is not valid for the active PatternSetup.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    
    @par Examples
    @code
        DIGITAL.SetJSRIAddress("MyPattern.MyJSRISubroutine");
    @endcode
    
    @par See Also
    - GetJSRIAddress() - Returns the JSRI jump address.

    */

    static void SetJSRIAddress (const StringM& Label);

    /**
    @par Synopsis
    
    - Label = DIGITAL.GetJSRIAddress ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringM }
         @cell{ I }
         @cell{ A valid Pattern label for the active PatternSetup }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.GetJSRIAddress</tt> method returns the name of the
    pattern label corresponding to the jump address for the JSRI microinstruction.
    If no such label has been previously set, the return value will be invalid.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A multi-site string representing a pattern label 
                 in the format &lt;pattern name&gt;.&lt;label&gt;.  }
      @endrow
    @endtable
    
    @par Context
    This method must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    
    @par Examples
    @code
        StringM Label = DIGITAL.GetJSRIAddress();
        if (!Label.Valid()) {
            // The JSRI address is undefined in this context.
        }
    @endcode
    
    @par See Also
    - SetJSRIAddress() - Sets the JSRI jump address.

    */

    static StringM GetJSRIAddress ();

    /**
    @par Synopsis
    
    - DIGITAL.SetActiveKeepAlivePattern (Pattrn);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Pattern Pattrn }
         @cell{ I }
         @cell{ Valid keep-alive type of Pattern object that is 
                 referenced in the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
                 
    This statement selects the active keep-alive pattern to be used
    with sub-sequent pattern bursts within the active PatternSetup.

    There are two mechanisms by which the user transitions from the 
    functional pattern to the KeepAlive pattern:
    -# Using the "STOP_KA" micro-instruction
    -# Upon pattern completion, the digital will transition from the 
    last vector of the functional pattern to the KeepAlive pattern 
    (without of the use of the STOP_KA micro-instruction).

    @note The SetActiveKeepAlivePattern() and ClearActiveKeepAlivePattern()
    APIs stage the keep-alive pattern to be used for a subsequent pattern burst.
    The GetActiveKeepAlivePattern() API returns the current keep-alive pattern
    it does not return the staged keep-alive pattern.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pattrn }
         @cell{ A reference to a keep-alive Pattern object. 
                 If this object is not referenced in the 
                 active PatternSetup\, the driver will fault. }
      @endrow
    @endtable
    
    @par Context
    
    This method must be called within the scope of an active 
    PatternSetup object.
    
    @par Restrictions
              
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.            
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a pattern that is not valid for the active PatternSetup.
    
    @par Examples
    
    @code
        DIGITAL.SetActiveKeepAlivePattern("MyKAPattern");
    @endcode
    
    @par See Also
    - ClearActiveKeepAlivePattern() - Clears the active keep-alive pattern object.
    - GetActiveKeepAlivePattern() - Returns a reference to the active keep-alive pattern object.

    */

    static void SetActiveKeepAlivePattern (const Pattern& Pattrn );

    /**
    @par Synopsis
    
    - DIGITAL.ClearActiveKeepAlivePattern ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
                 
    This statement clears the active keep-alive pattern for the 
    subsequent pattern bursts within the active PatternSetup.

    With active keep-alive pattern cleared, all the subsequent 
    PatternBursts will terminate into idle state. Pattern 
    micro-instruction "STOP_KA" behave similar to "STOP_IDLE" when 
    keep-alive is not defined.

    @note The SetActiveKeepAlivePattern() and ClearActiveKeepAlivePattern()
    APIs stage the keep-alive pattern to be used for a subsequent pattern burst.
    The GetActiveKeepAlivePattern() API returns the current keep-alive pattern
    it does not return the staged keep-alive pattern.

    @par Context
    
    This method must be called within the scope of an active 
    PatternSetup object.
    
    @par Restrictions
              
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.            
    
    @par Examples
    
    @code
        DIGITAL.ClearActiveKeepAlivePattern();
    @endcode
    
    @par See Also
    - SetActiveKeepAlivePattern() - Sets the active keep-alive pattern for the active PatternSetup.
    - GetActiveKeepAlivePattern() - Returns a reference to the active keep-alive pattern object.

    */

    static void ClearActiveKeepAlivePattern ();

    /**
    @par Synopsis
    
    - Pattrn = DIGITAL.GetActiveKeepAlivePattern ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Pattern  }
         @cell{ I }
         @cell{ A reference to the active keep-alive Pattern object  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    This statement returns a reference to the active keep-alive Pattern
    object for the active PatternSetup. An invalid value will be returned
    if no keep-alive pattern has been defined for the active PatternSetup.

    @note The SetActiveKeepAlivePattern() and ClearActiveKeepAlivePattern()
    APIs stage the keep-alive pattern to be used for a subsequent pattern burst.
    The GetActiveKeepAlivePattern() API returns the current keep-alive pattern
    it does not return the staged keep-alive pattern.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A reference to the active keep-alive Pattern object for
                 the active setup or an invalid value if such pattern 
                 has not been defined. }
      @endrow
    @endtable
    
    @par Context
    This method must be called within the scope of an active 
    PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    
    @par Examples
    @code
        Pattern KAP = DIGITAL.GetActiveKeepAlivePattern();
        if (!KAP.Valid()) {
            // A keep-alive pattern has not been defined.
        }
    @endcode
    
    @par See Also
    - SetActiveKeepAlivePattern() - Sets the active keep-alive pattern for the active PatternSetup.
    - ClearActiveKeepAlivePattern() - Clears the active keep-alive pattern object.

    */

    static Pattern GetActiveKeepAlivePattern ();

    /** @} */

    /** @defgroup DIGITAL_Flags Flags and Counters
    @{
    @ingroup DIGITALAPIs
    This section describes routines for access to digital flags and
    counters. Flags and counters are all cleared as part of starting 
    pattern execution.
    
    For info on the Global flag, see ConnectFlag() in section 
    @ref DIGITAL_Sync "Synchronization of Instruments".
    */
    // 8. DIGITAL FLAGS AND COUNTERS
    /**
    @par Synopsis
    
    - DIGITAL.SetFlag (Flag, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @stackcell4{ #DIGITAL_FLAG_CPU, #DIGITAL_FLAG_F1, #DIGITAL_FLAG_F2, #DIGITAL_FLAG_F3 }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @emptycell
         @stackcell4{ X,X,X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ BoolM Value }
         @cell{ I }
         @cell{ True or false }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
              
    The <tt>DIGITAL.SetFlag</tt> method is used to set a digital
    hardware flag, which can affect the pattern execution.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.
                 - #DIGITAL_FLAG_CPU - This is the CPU flag of the pattern processor. This flag can only be cleared (i.e. set to false) via this API.
                   Setting this flag to false informs the pattern system to resume from a pattern loop CPU condition.
                 - #DIGITAL_FLAG_F1 - This is a general purpose flag of the pattern processor.
                 - #DIGITAL_FLAG_F2 - This is a general purpose flag of the pattern processor.
                 - #DIGITAL_FLAG_F3 - This is a general purpose flag of the pattern processor. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ A true or false value per site. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    The pattern must be running to set the flags. A %pattern start event causes all flags to be 
    cleared. 
    
    @note The SetFlag API is supported by the Sequencer for the <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=GX1x&topic=subsection_GX1xDigital">GX1x</a>
    instrument only. See @ref SEQUENCER operations for additional details.

    @note #DIGITAL_FLAG_CPU cannot be set true, only false.

    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.SetFlag (DIGITAL_FLAG_F1, false); // Clear F1
        DIGITAL.SetFlag (DIGITAL_FLAG_F2, true);  // Set F2
    @endcode
    
    @par See Also
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - WaitForPatternResult() - Finishes a pattern burst and returns a result.
    - ReadFlag() - Reads the status of a flag.
    - %Pattern micro-instructions LOOP_CPU, ENDLOOP_CPU, SETFLAG, and RESETFLAG
    */

    static void SetFlag (const DigitalFlagS& Flag, const BoolM& Value);

    /**
    @par Synopsis
    
    - DIGITAL.ReadFlag (Flag, &Value, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @stackcell5{ #DIGITAL_FLAG_CPU, #DIGITAL_FLAG_FAIL, #DIGITAL_FLAG_F1, #DIGITAL_FLAG_F2, #DIGITAL_FLAG_F3 }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @emptycell
         @stackcell5{ X,X,X,X,X}
         @stackcell5{  ,X, , , }
      @endrow
      @startrow
         @cell{ BoolM Value}
         @cell{ O }
         @cell{ True or false returned value}
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ BoolM SimulatedValue}
         @cell{ I }
         @cell{ True or false simulation returned value}
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description
    The <tt>DIGITAL.ReadFlag</tt> method is used to read the status of
    a digital hardware flag. This statement reads per-site flags.

    If the PatternSetup is configured for the Multiple Time Domain feature
    the flags will be read from the first driver in the Reference Domain 
    and DataRatio.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.
                 - #DIGITAL_FLAG_CPU - This is the CPU flag of the pattern processor. 
                 - #DIGITAL_FLAG_FAIL - This is the global fail flag of the pattern processor.
                 - #DIGITAL_FLAG_F1 - This is a general purpose flag of the pattern processor.
                 - #DIGITAL_FLAG_F2 - This is a general purpose flag of the pattern processor. 
                 - #DIGITAL_FLAG_F3 - This is a general purpose flag of the pattern processor. }
      @endrow
      @startrow
         @cell{ &Value }
         @emptycell
         @cell{ A true or false value returned per site. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A true or false value\, to be returned in simulation. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @note The #DIGITAL_FLAG_CPU flag is only valid for read while the pattern is busy.
    The other flags can be read at any time during or after pattern execution.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        BoolM F1Status;
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, F1Status, true);
    @endcode
    
    @par See Also
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - WaitForPatternResult() - Finishes a pattern burst and returns a result.
    - SetFlag() - Sets a flag.
    - ReadFlag (Pins, Flag, Value, SimulatedValue) - read the per pin fail flag
     
    */

    static void ReadFlag (const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue); 

    /**
    @par Synopsis
    
    - DIGITAL.ReadFlag(Pin, Flag, &Value, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @stackcell4{ #DIGITAL_FLAG_FAIL, #DIGITAL_FLAG_USEQ_F1, #DIGITAL_FLAG_USEQ_F2, #DIGITAL_FLAG_USEQ_F3 }
         @stackcell4{ X, , , }
         @stackcell4{ X, , , }
         @stackcell4{ X, , , }
         @stackcell4{ X, , , }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X, , , }
         @emptycell
         @stackcell4{ X,X,X,X}
         @stackcell4{ X, , , }
      @endrow
      @startrow
         @cell{ BoolM1D Value}
         @cell{ O }
         @cell{ True or false returned value per pin and per site }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ BoolM1D SimulatedValue}
         @cell{ I }
         @cell{ True or false value\, to be returned in simulation }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    The <tt>DIGITAL.ReadFlag</tt> method is used to read the status of
    a digital hardware flag. This version of the statement reads the 
    per-pin (fail) flags.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.
                 - #DIGITAL_FLAG_FAIL - This is the global fail flag of the pattern processor.
                 - #DIGITAL_FLAG_USEQ_F1 - This is the micro sequencer F1 flag of the pattern processor.
                 - #DIGITAL_FLAG_USEQ_F2 - This is the micro sequencer F2 flag of the pattern processor.
                 - #DIGITAL_FLAG_USEQ_F3 - This is the micro sequencer F3 flag of the pattern processor. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ A true or false value returned per pin and per site. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A true or false value\, to set what is returned in simulation. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        BoolM1D FailStatus;
        DIGITAL.ReadFlag(MyPins, DIGITAL_FLAG_FAIL, FailStatus, false);
    @endcode
    
    @par See Also
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - WaitForPatternResult() - Finishes a pattern burst and returns a result.
    - ReadFlag(Flag, Value, SimulatedValue) - reads the per-site pattern flags
     
    */

    static void ReadFlag (const PinM& Pin, const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue);
    /** See @ref ReadFlag(const PinM& Pin, const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue) */
    static void ReadFlag (const PinML& Pins, const DigitalFlagS& Flag, BoolM1D &Value, const BoolM& SimulatedValue);

    /**
    @par Synopsis
    
    - TimeoutStatus = DIGITAL.WaitForFlag (Flag, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @stackcell4{ #DIGITAL_FLAG_CPU, #DIGITAL_FLAG_F1, #DIGITAL_FLAG_F2, #DIGITAL_FLAG_F3 }
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @stackcell4{ X,X,X,X}
         @emptycell
         @stackcell4{ X,X,X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ BoolM Value }
         @cell{ I }
         @cell{ True or false }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ BoolM }
         @cell{ O }
         @cell{ Timeout status - true or false }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
     
    
    @par Description
              
    The <tt>DIGITAL.WaitForFlag</tt> method is used to wait for the pattern to set a flag to a given value. In simulation, 
    the method returns immediately, regardless of the state of the flag.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.
                 - #DIGITAL_FLAG_CPU - This is the CPU flag of the pattern processor. 
                 - #DIGITAL_FLAG_F1 - This is a general purpose flag of the pattern processor.
                 - #DIGITAL_FLAG_F2 - This is a general purpose flag of the pattern processor. 
                 - #DIGITAL_FLAG_F3 - This is a general purpose flag of the pattern processor. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ A true or false value per site to be waited for. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A timeout status. True if a timeout has occurred\, false otherwise. }
      @endrow
    @endtable
    
    @note The pattern sequencer conceptually has two execution pointers. One pointer is the "T0" pointer. The T0 pointer points
    to the vector that is actively supplying data to the DUT. The second pointer is referred to as the "Instruction"
    pointer. The function of the Instruction pointer is to evaluate and prepare for upcoming pattern micro-instructions.
    Certain micro-instructions, such as branch (JMP / JSR), require several user cycles of preparation before the
    branch can take place. Therefore, the Instruction pointer needs to precede the T0 pointer by \<n\> number of
    user cycles, i.e. it "looks ahead". Certain applications may experience a side effect of the Instruction 
    pointer "look-ahead" when using pattern flags for pattern-to-CPU handshaking. The net result is that the
    <tt>DIGITAL.WaitForFlag</tt> driver may indicate a "true" wait-for-condition prior to the vector containing the 
    set / reset flag micro-instruction. The side effect is amplified when long period values are used. The number
    of "look ahead" user cycles varies by digital instrument:
    @starttable
      @startrow
         @header{ Instrument }
         @header{ Number of "look ahead" cycles }
      @endrow
      @startrow
         @cell{ GX1x }
         @cell{ 5 }
      @endrow
      @startrow
         @cell{ DPIN96 }
         @cell{ 15 }
      @endrow
      @startrow
         @cell{ MP1x }
         @cell{ 128 (16 user vectors) }
      @endrow
      @startrow
         @cell{ FX1, FX2, FXHV, FXHS }
         @cell{ 48 }
      @endrow
    @endtable

    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        BoolM TimeoutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (TimeoutStatus == false) {
            // F1 was set to true for all sites without timing out.
            ...
        }
    @endcode
    
    @par See Also
    - WaitForPattern() - Finishes a pattern burst without returning a result.
    - WaitForPatternResult() - Finishes a pattern burst and returns a result.
    - SetFlag() - Sets a flag.
    - SetTimeout() - Defines the timeout.
    - %Pattern micro-instructions LOOP_CPU, ENDLOOP_CPU, SETFLAG, and RESETFLAG 

    */

    static BoolM WaitForFlag (const DigitalFlagS& Flag, const BoolM& Value);

    /**
    @anchor NonPerPinReadCounter
    @par Synopsis
    
    - DIGITAL.ReadCounter ( Counter, &Value, SimulatedValue)

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalCounterS Counter }
         @cell{ I }
         @stackcell6{ #DIGITAL_CYCLE_COUNTER, #DIGITAL_INHIBIT_CYCLE_COUNTER, 
                 #DIGITAL_COUNTER_CA, 
                 #DIGITAL_COUNTER_CB, #DIGITAL_COUNTER_CC, #DIGITAL_COUNTER_CD }
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X, , , , }
         @stackcell6{ X,X, , , , }
         @stackcell6{ X,X, , , , }
         @emptycell
         @stackcell6{ X,X, , , , }
         @stackcell6{ X, , , , , }
      @endrow
      @startrow
         @cell{ UnsignedM Value }
         @cell{ O }
         @cell{ Counter contents }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description

    The <tt>DIGITAL.ReadCounter</tt> method is used to read the status
    of a digital counter. The loop counters (CA-CD) can be preset, incremented, and
    decremented by pattern micro-instructions. The cycle counters count period
    cycles. The fail counter counts failed cycles. 
    
    There are two versions of the <tt>DIGITAL.ReadCounter</tt> method. This statement reads
    per-site counters and 
    @ref PerPinReadCounter "ReadCounter(Pin, Counter, Value, SimulatedValue)" 
    reads per-pin counters.
    
    If the PatternSetup is configured for the Multiple Time Domain feature
    the flags will be read from the first driver in the Reference Domain 
    and DataRatio.

    The cycle counts can be inhibited by the pattern using the TC_OFF
    (test count inhibit) microinstruction.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Counter }
         @cell{ #DIGITAL_COUNTER }
         @cell{ A digital counter.
                 - #DIGITAL_CYCLE_COUNTER - Indicates the count 
                 of period cycles since the pattern start\, minus any 
                 count-inhibited cycles.
                 - #DIGITAL_INHIBIT_CYCLE_COUNTER - This counter 
                  counts only the count-inhibited period cycles since the 
                  pattern start.
                 - #DIGITAL_COUNTER_CA - Indicates the CA counter.
                 - #DIGITAL_COUNTER_CB - Indicates the CB counter.
                 - #DIGITAL_COUNTER_CC - Indicates the CC counter.
                 - #DIGITAL_COUNTER_CD - Indicates the CD counter. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ The counter value per site. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        UnsignedM CAStatus;
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, CAStatus, 1);
    @endcode
    
    @par See Also
    - @ref PerPinReadCounter "ReadCounter(Pin, Counter, Value, SimulatedValue)" - Reads the per-pin fail counters

    */

    static void ReadCounter (const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue); 

    /**
    @anchor PerPinReadCounter
    @par Synopsis
    
    - DIGITAL.ReadCounter (Pins, Counter, &Value, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCounterS Counter }
         @cell{ I }
         @stackcell3{ #DIGITAL_FAIL_COUNTER, #DIGITAL_CYCLE_COUNTER, #DIGITAL_INHIBIT_CYCLE_COUNTER }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X, , }
         @stackcell3{ X,X, }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X, }
         @stackcell3{  , , }
         @stackcell3{ X,X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Value }
         @cell{ O }
         @cell{ Counter contents }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
     
    
    @par Description

    The <tt>DIGITAL.ReadCounter</tt> method is used to read the status of a digital counter. The 
    fail counter counts failed cycles and the cycle counters count period cycles.
                 
    There are two versions of the <tt>DIGITAL.ReadCounter</tt> method. This statement reads the
    counters for the per pin per-pin fail information and reads the per domain cycle counters
    for Multi Time Domain (MTD) setups given a PinML. The @ref NonPerPinReadCounter "ReadCounter
    (Counter, Value, SimulatedValue)" statement reads per-site counters for non-MTD setups

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Counter }
         @cell{ #DIGITAL_COUNTER }
         @cell{ A digital counter.
                 - #DIGITAL_FAIL_COUNTER - Indicates the counter of 
                 failed cycles since the pattern start.
                 - #DIGITAL_CYCLE_COUNTER - Indicates the count 
                 of period cycles since the pattern start\, minus any 
                 count-inhibited cycles.
                 - #DIGITAL_INHIBIT_CYCLE_COUNTER - This counter 
                  counts only the count-inhibited period cycles since the 
                  pattern start. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database. 
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result 
                 (typically zero). }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ The counter value per site. }
      @endrow
    @endtable
    
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        UnsignedM1D FailCount;
        DIGITAL.ReadCounter(MyPins, DIGITAL_FAIL_COUNTER, FailStatus, 1);
    @endcode
    
    @par See Also
    - ReadCounter() - Reads the per-site counters

    */

    static void ReadCounter (const PinM& Pin, const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue);
    /** See @ref ReadCounter(const PinM& Pin, const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue) */
    static void ReadCounter (const PinML& Pins, const DigitalCounterS& Counter, UnsignedM1D &Value, const UnsignedM& SimulatedValue);

    /** @} */

    /** @defgroup DIGITAL_Flog Fail Log
    @{
    @ingroup DIGITALAPIs
    This section describes a set of statements that collect the fail
    information for a PatternBurst.
    */
    // 9. DIGITAL FAIL LOG
    /**
    @par Synopsis

    - Data = DIGITAL.CaptureFailCycles (Pins, Name, MaxExecs,
    PackMode, StartCycle, MaxFailCycles);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Name of a valid PatternBurst object in the active
                PatternSetup object. Or name of a valid Pattern in
                the PatternList of the active PatternSetup. Or valid
                 Pattern Label from a Pattern in the PatternList of
                 the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxExecs  }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of 
                times the burst can be executed to collect the
                number of fails specified by the MaxFailCycles
                parameter  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalPackModeS PackMode }
         @cell{ I }
         @stackcell2{ #DIGITAL_PACK_BY_PINS, #DIGITAL_PACK_BY_CYCLE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS StartCycle }
         @cell{ I }
         @cell{ A positive value indicating at which cycle to start the collection of data  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxFailCycles }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of fail cycles to capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ DigitalPackedFailsStruct }
         @cell{ O }
         @cell{ A structure containing multi-site results }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    @par Description

    The %Pattern execution is identified by a Name string
    which can be a PatternBurst object, a Pattern object, or a
    PatternLabel string.

    The method executes the specified pattern and returns packed data
    representing failing cycles on the specified pins, starting from the specified
    cycle within the burst. The data will be packed one of two ways with the inside
    dimension aligned on a word boundary. A zero in the data represents a pass and
    a one represents a fail on the specific failing cycle.

    The driver will execute the specified pattern to collect the
    data based on the value specified in the <i>MaxFailCycles</i> and the <i>MaxExecs</i>
    parameters. If the number of <i>MaxFailCycles</i> specified is greater than the
    log capability of the digital option and the <i>MaxExecs</i> parameter is
    greater than one, the driver will re-execute the pattern to achieve the
    specified number of cycles, if possible.

    If the PatternSetup is configured for the Multiple Time Domain feature and the 
    specified <i>Pins</i> parameter spans more than a single time domain or data 
    ratio definition the driver will fault. CaptureDomainFailCycles should be used 
    when spanning more than a single domain or Data Ratio.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Name of a valid PatternBurst object, Pattern object, or
                Pattern Label to execute. If the variable is invalid or 
                if the PatternBurst or Pattern is not part of the active 
                PatternSetup this method will error. }
      @endrow
      @startrow
         @cell{ MaxExecs }
         @emptycell
         @cell{ A maximum number of pattern executions to attempt 
                 to collect the failures of. The digital driver will 
                 collect the maximum possible number of fails per 
                 pattern burst and will re-execute until this or the 
                 <i>MaxFailCycles</i> limit is reached\, or there 
                 are no more fails to capture. }
      @endrow
      @startrow
         @cell{ PackMode }
         @emptycell
         @cell{ Method of packing:
                 - #DIGITAL_PACK_BY_PINS - Pack cycle information inside 
                 of pin information in a single 1D array. The cycle data 
                 will be formatted MSB to LSB representing ascending cycles.
                 - #DIGITAL_PACK_BY_CYCLE - Pack pin information inside 
                 of cycle information in a single 1D array. The pin 
                 information will be formatted in MSB to LSB representing 
                 ascending index into the specified pin group. }
      @endrow
      @startrow
         @cell{ StartCycle }
         @emptycell
         @cell{ A positive value indicating the cycle* to start 
                 collecting data from. If the specified pattern burst 
                 does not execute enough cycles to reach this value 
                 the driver will error. }
      @endrow
      @startrow
         @cell{ MaxFailCycles }
         @emptycell
         @cell{ The maximum number of failing cycles to capture. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A DigitalPackedFailsStruct structure with the following contents.
                 - UnsignedM1D Data - Packed data representing the specified pins and cycles.
                 - UnsignedM DataWordSize - Number of UnsignedS values representing
                 one data element. The total length of the data will be equal to
                 this value times the number of elements (pins or cycles).
                 - UnsignedM CycleCount - Number of failing cycles collected.
                 - UnsignedM1D FailCycles - Cycle counts* of each fail location 
                 of the data in the same order. }
      @endrow
    @endtable

    @note 
    The D96 digital type does not support Test Count Inhibit (TC_OFF) therefore the StartCycle
    and the reported FailCycle counts are the uninhibited cycle counts.
    For FX digital a StartCycle of 0 will ignore all fails. For all other digital types a 
    StartCycle of 0 will be interpreted as a StartCycle of 1.

    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no appropriate PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DigitalPackedFailsStruct Data = DIGITAL.CaptureFailCycles(MyPins, "MyBurst", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100);
    @endcode
    
    Consider the following results based on the packing in an
    example of 25 cycles on 16 pins and every fifth cycle failing all pins.
            
    #DIGITAL_PACK_BY_PINS - The Data field will be 16 words long with
    each word value equal to 0xF8000000 (MSB to LSB by cycle), one bit
    for each failing cycle.
            
    #DIGITAL_PACK_BY_CYCLE - The Data field will be 5 words long with
    each word equal to 0xFFFF0000, one high for each for the 16 failing
    pins.

    In both pack modes the <i>CycleCount</i> field will be equal to
    five and the <i>FailCycles</i> field will be an array five elements long
    containing the values 5, 10, 15, 20, and 25.

    @par See Also
    - CaptureAllCycles() - Executes a burst and returns all cycles.
    - CaptureDomainFailCycles() - Executes a burst and returns failing cycles.

    */

    static DigitalPackedFailsStruct CaptureFailCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxFailCycles);

    /**
    @par Synopsis
    
    - Data = DIGITAL.CaptureDomainFailCycles (Pins, Name, MaxExecs,
    PackMode, StartCycle, MaxFailCycles);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Name of a valid PatternBurst object in the active
                PatternSetup object. Or name of a valid Pattern in
                the PatternList of the active PatternSetup. Or valid
                 Pattern Label from a Pattern in the PatternList of
                 the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxExecs  }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of 
                times the burst can be executed to collect the
                number of fails specified by the MaxFailCycles
                parameter  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalPackModeS PackMode }
         @cell{ I }
         @stackcell2{ #DIGITAL_PACK_BY_PINS, #DIGITAL_PACK_BY_CYCLE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS StartCycle }
         @cell{ I }
         @cell{ A positive value indicating at which cycle to start the collection of data  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxFailCycles }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of fail cycles to capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ DigitalPackedFailsStructArray }
         @cell{ O }
         @cell{ A structure containing multi-site results per domain and data ratio }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    @par Description

    This method is the same as the CaptureFailCycles method except this version will 
    concurrently collect fail cycles across multiple time domains and multiple data 
    ratios when running in a Multiple Time Domain configuration.  The <i>Pins</i> 
    parameter is used to determine which domain and data ratio combinations to capture 
    failures on. This method can be also be used when not in the Multiple Time
    Domain configuration where the result structure will contain a single element
    in the arrays. All results will be in the perspective of the domain and data
    ratio that it was collected on.
                 
    The %Pattern execution is identified by a Name string
    which can be a PatternBurst object, a Pattern object, or a
    PatternLabel string.

    The method executes the specified pattern and returns packed data
    representing failing cycles on the specified pins, starting from the specified
    cycle within the burst. The data will be packed one of two ways with the inside
    dimension aligned on a word boundary. A zero in the data represents a pass and
    a one represents a fail on the specific failing cycle.

    The driver will execute the specified pattern to collect the
    data based on the value specified in the <i>MaxFailCycles</i> and the <i>MaxExecs</i>
    parameters. If the number of <i>MaxFailCycles</i> specified is greater than the
    log capability of the digital option and the <i>MaxExecs</i> parameter is
    greater than one, the driver will re-execute the pattern to achieve the
    specified number of cycles, if possible.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Name of a valid PatternBurst object, Pattern object, or
                Pattern Label to execute. If the variable is invalid or 
                if the PatternBurst or Pattern is not part of the active 
                PatternSetup this method will error. }
      @endrow
      @startrow
         @cell{ MaxExecs }
         @emptycell
         @cell{ A maximum number of pattern executions to attempt 
                 to collect the failures of. The digital driver will 
                 collect the maximum possible number of fails per 
                 pattern burst and will re-execute until this or the 
                 <i>MaxFailCycles</i> limit is reached\, or there 
                 are no more fails to capture. }
      @endrow
      @startrow
         @cell{ PackMode }
         @emptycell
         @cell{ Method of packing:
                 - #DIGITAL_PACK_BY_PINS - Pack cycle information inside 
                 of pin information in a single 1D array. The cycle data 
                 will be formatted MSB to LSB representing ascending cycles.
                 - #DIGITAL_PACK_BY_CYCLE - Pack pin information inside 
                 of cycle information in a single 1D array. The pin 
                 information will be formatted in MSB to LSB representing 
                 ascending index into the specified pin group. }
      @endrow
      @startrow
         @cell{ StartCycle }
         @emptycell
         @cell{ A positive value indicating the cycle* to start 
                 collecting data from. If the specified pattern burst 
                 does not execute enough cycles to reach this value 
                 the driver will error. }
      @endrow
      @startrow
         @cell{ MaxFailCycles }
         @emptycell
         @cell{ The maximum number of failing cycles to capture. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A DigitalPackedFailsStructArray structure with the following contents.
                 - UnsignedM1D Data - Packed data representing 
                 the specified pins and cycles.
                 - ArrayOfUnsignedM DataWordSize - Number of UnsignedS values 
                 representing one data element. The total length 
                 of the data will be equal to this value times the 
                 number of elements (pins or cycles).
                 - ArrayOfUnsignedM CycleCount - Number of failing cycles collected.
                 - ArrayOfUnsignedM1D FailCycles - Cycle counts* of each fail location 
                 of the data in the same order.
                 - ArrayOfStringS DomainNames - Domain name for each index of the array.
                 Will be empty if the context is not configured for Multiple Time Domains.
                 - ArrayOfIntS DataRatio - Data Ratio for each index of the array. }
      @endrow
    @endtable
    
    @note 
    The D96 digital type does not support Test Count Inhibit (TC_OFF) therefore the StartCycle
    and the reported FailCycle counts are the uninhibited cycle counts.
    For FX digital a StartCycle of 0 will ignore all fails. For all other digital types a 
    StartCycle of 0 will be interpreted as a StartCycle of 1.

    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no appropriate PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DigitalPackedFailsStructArray Data = DIGITAL.CaptureDomainFailCycles(MyPins, "MyBurst", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100);
    @endcode
    
    Consider the following results based on the packing in an
    example of 25 cycles on 16 pins and every fifth cycle failing all pins.
            
    #DIGITAL_PACK_BY_PINS - The Data field will be 16 words long with
    each word value equal to 0xF8000000 (MSB to LSB by cycle), one bit
    for each failing cycle.
            
    #DIGITAL_PACK_BY_CYCLE - The Data field will be 5 words long with
    each word equal to 0xFFFF0000, one high for each for the 16 failing
    pins.

    In both pack modes the <i>CycleCount</i> field will be equal to
    five and the <i>FailCycles</i> field will be an array five elements long
    containing the values 5, 10, 15, 20, and 25.

    @par See Also
    - CaptureFailCycles() - Executes a burst and returns failing cycles.
    - CaptureAllDomainCycles() - Executes a burst and returns all cycles.

    */

    static DigitalPackedFailsStructArray CaptureDomainFailCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxFailCycles);

    /**
    @par Synopsis
    
    - Data = DIGITAL.CaptureAllCycles (Pins, Name, MaxExecs, PackMode,
    StartCycle, MaxCycles);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Name of a valid PatternBurst object in the active
                PatternSetup object. Or name of a valid Pattern in
                the PatternList of the active PatternSetup. Or valid
                 Pattern Label from a Pattern in the PatternList of
                 the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxExecs  }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of 
                times the burst can be executed to collect the
                number of fails specified by the MaxFailCycles
                parameter  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalPackModeS PackMode }
         @cell{ I }
         @stackcell2{ #DIGITAL_PACK_BY_PINS, #DIGITAL_PACK_BY_CYCLE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS StartCycle }
         @cell{ I }
         @cell{ A positive value indicating at which cycle to 
                 start the collection of data  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxCycles }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of cycles to capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ DigitalPackedFailsStruct }
         @cell{ O }
         @cell{ A structure containing multi-site results }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    @par Description
                 
    The %Pattern execution is identified by a Name string
    which can be a PatternBurst object, a Pattern object, or a
    PatternLabel string.

    The method executes the specified pattern and return the pass /
    fails result of an array of contiguous cycles on the specified set of pins,
    packed together in an array of data. The data is packed one of two ways
    with the inside dimension aligned on a word boundary. In the data a zero will
    represent a pass and a one will represent a fail on the specific cycle.

    The driver executes the specified pattern to collect the
    data based off the value specified in the <i>MaxCycles</i> parameter. If the
    number of cycles specified is greater than the log capability of the digital
    option, the driver will re-execute the pattern to achieve the specified number
    of cycles, if possible.

    If the active PatternSetup is configured for the Multiple Time Domain feature 
    and the specified <i>Pins</i> parameter spans more than a single time domain 
    or Data Ratio definition the driver will fault. CaptureAllDomainCycles should 
    be used when spanning more than a single domain or Data Ratio.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Name of a valid PatternBurst object, Pattern object, or
                Pattern Label to execute. If the variable is invalid or 
                if the PatternBurst or Pattern is not part of the active 
                PatternSetup this method will error. }
      @endrow
      @startrow
         @cell{ MaxExecs }
         @emptycell
         @cell{ A maximum number of pattern executions to attempt 
                 to collect the cycles of. The digital driver will 
                 collect the maximum possible number of cycles per 
                 pattern burst and will re-execute until this or the 
                 <i>MaxCycles</i> limit is reached\, or there are no 
                 more cycles to capture. }
      @endrow
      @startrow
         @cell{ PackMode }
         @cell{ DIGITAL_PACK_MODE }
         @cell{ Method of data packing:       
                 - #DIGITAL_PACK_BY_PINS - Pack cycle information inside 
                 of pin information in a single 1D array. The cycle 
                 data will be formatted MSB to LSB representing ascending cycles.              
                 - #DIGITAL_PACK_BY_CYCLE - Pack pin information inside 
                 of cycle information in a single 1D array. The pin 
                 information will be formatted in MSB to LSB representing 
                 ascending index into the specified pin group. }
      @endrow
      @startrow
         @cell{ StartCycle }
         @emptycell
         @cell{ Cycle count* to start collecting data from. If the specified 
                 pattern burst does not execute enough cycles to reach this 
                 value the driver will error. }
      @endrow
      @startrow
         @cell{ MaxCycles }
         @emptycell
         @cell{ The maximum number of cycles to capture. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A DigitalPackedFailsStruct structure with the following contents.
                 - UnsignedM1D Data - Packed data representing the specified 
                 pins and cycles.
                 - UnsignedM DataWordSize - Number of UnsignedS values representing 
                 one data element. The total length of the data will be equal to
                 this value times the number of elements (pins or cycles).
                 - UnsignedM CycleCount - Number of cycles collected.
                 - UnsignedM1D FailCycles - Not applicable to this method. }
      @endrow
    @endtable
    
    @note *
    For all digital except DPIN96, the StartCycle cycle
    count is from the cycle counter which can be inhibited by the TC_OFF
    microinstruction. For DPIN96, the StartCycle cycle count
    is the actual (uninhibited) cycle count.

    @par Context
    This method must be called within the scope of an active
    PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DigitalPackedFailsStruct Data = DIGITAL.CaptureAllCycles (MyPins, "MyBurst", 1, DIGITAL_PACK_BY_CYCLE, 10366, 800);
    @endcode
    
    Consider the following results based on the packing in an
    example of 25 cycles on 16 pins and every fifth cycle failing all pins.
            
    #DIGITAL_PACK_BY_PINS - The Data field will be 16 words long, with
    each word value equal to 0x08421080 (MSB to LSB by cycle), one bit
    per failing cycle.
            
    #DIGITAL_PACK_BY_CYCLE: The Data field will be 25 words long, with
    the 5<sup>th</sup>, 10<sup>th</sup>, 15<sup>th</sup>, 20<sup>th</sup>, and 25<sup>th</sup>
    location equal to 0xFFFF0000, one bit per failing pin, and all other locations equal 
    to zero.

    @par See Also
    - CaptureFailCycles() - Executes a burst and returns failing cycles.
    - CaptureAllDomainCycles() - Executes a burst and returns all cycles.

    */

    static DigitalPackedFailsStruct CaptureAllCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxCycles);

    /**
    @par Synopsis

    - Data = DIGITAL.CaptureAllDomainCycles (Pins, Name, MaxExecs, PackMode,
    StartCycle, MaxCycles);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Name of a valid PatternBurst object in the active
                PatternSetup object. Or name of a valid Pattern in
                the PatternList of the active PatternSetup. Or valid
                 Pattern Label from a Pattern in the PatternList of
                 the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxExecs  }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of 
                times the burst can be executed to collect the
                number of fails specified by the MaxFailCycles
                parameter  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalPackModeS PackMode }
         @cell{ I }
         @stackcell2{ #DIGITAL_PACK_BY_PINS, #DIGITAL_PACK_BY_CYCLE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS StartCycle }
         @cell{ I }
         @cell{ A positive value indicating at which cycle to 
                 start the collection of data  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxCycles }
         @cell{ I }
         @cell{ A positive value indicating the maximum number of cycles to capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ DigitalPackedFailsStructArray }
         @cell{ O }
         @cell{ A structure containing multi-site results per domain and data ratio }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    @par Description

    This method is the same as the CaptureAllCycles method except this version will 
    concurrently collect fail cycles across multiple time domains and multiple data 
    ratios when running in a Multiple Time Domain configuration.  The <i>Pins</i> 
    parameter is used to determine which domain and data ratio combinations to capture 
    failures on. This method can be also be used when not in the Multiple Time
    Domain configuration where the result structure will contain a single element
    in the arrays. All results will be in the perspective of the domain and data
    ratio that it was collected on.
                 
    The %Pattern execution is identified by a Name string
    which can be a PatternBurst object, a Pattern object, or a
    PatternLabel string.

    The method executes the specified pattern and return the pass /
    fails result of an array of contiguous cycles on the specified set of pins,
    packed together in an array of data. The data is packed one of two ways
    with the inside dimension aligned on a word boundary. In the data a zero will
    represent a pass and a one will represent a fail on the specific cycle.

    The driver executes the specified pattern to collect the
    data based off the value specified in the <i>MaxCycles</i> parameter. If the
    number of cycles specified is greater than the log capability of the digital
    option, the driver will re-execute the pattern to achieve the specified number
    of cycles, if possible.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ Name of a valid PatternBurst object, Pattern object, or
                Pattern Label to execute. If the variable is invalid or 
                if the PatternBurst or Pattern is not part of the active 
                PatternSetup this method will error. }
      @endrow
      @startrow
         @cell{ MaxExecs }
         @emptycell
         @cell{ A maximum number of pattern executions to attempt 
                 to collect the cycles of. The digital driver will 
                 collect the maximum possible number of cycles per 
                 pattern burst and will re-execute until this or the 
                 <i>MaxCycles</i> limit is reached\, or there are no 
                 more cycles to capture. }
      @endrow
      @startrow
         @cell{ PackMode }
         @emptycell
         @cell{ Method of data packing:       
                 - #DIGITAL_PACK_BY_PINS - Pack cycle information inside 
                 of pin information in a single 1D array. The cycle 
                 data will be formatted MSB to LSB representing ascending cycles.              
                 - #DIGITAL_PACK_BY_CYCLE - Pack pin information inside 
                 of cycle information in a single 1D array. The pin 
                 information will be formatted in MSB to LSB representing 
                 ascending index into the specified pin group. }
      @endrow
      @startrow
         @cell{ StartCycle }
         @emptycell
         @cell{ Cycle count* to start collecting data from. If the specified 
                 pattern burst does not execute enough cycles to reach this 
                 value the driver will error. }
      @endrow
      @startrow
         @cell{ MaxCycles }
         @emptycell
         @cell{ The maximum number of cycles to capture. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A DigitalPackedFailsStructArray structure with the following contents.
                 - UnsignedM1D Data - Packed data representing 
                 the specified pins and cycles.
                 - ArrayOfUnsignedM DataWordSize - Number of UnsignedS values 
                 representing one data element. The total length 
                 of the data will be equal to this value times the 
                 number of elements (pins or cycles).
                 - ArrayOfUnsignedM CycleCount - Number of cycles collected.
                 - ArrayOfUnsignedM1D FailCycles - Not applicable to this method.
                 - ArrayOfStringS DomainNames - Domain name for each index of the array.
                 Will be empty if the context is not configured for Multiple Time Domains.
                 - ArrayOfIntS DataRatio - Data Ratio for each index of the array. }
      @endrow
    @endtable
    
    @note *
    For all digital except DPIN96, the StartCycle cycle
    count is from the cycle counter which can be inhibited by the TC_OFF
    microinstruction. For DPIN96, the StartCycle cycle count
    is the actual (uninhibited) cycle count.

    @par Context
    This method must be called within the scope of an active
    PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DigitalPackedFailsStructArray Data = DIGITAL.CaptureAllDomainCycles (MyPins, "MyBurst", 1, DIGITAL_PACK_BY_CYCLE, 10366, 800);
        int num_sections = Data.DomainNames.GetSize();
        for (int si = 0; si < num_sections; si++) {
        }
    @endcode
    
    Consider the following results based on the packing in an
    example of 25 cycles on 16 pins and every fifth cycle failing all pins.
            
    #DIGITAL_PACK_BY_PINS - The Data field will be 16 words long, with
    each word value equal to 0x08421080 (MSB to LSB by cycle), one bit
    per failing cycle.
            
    #DIGITAL_PACK_BY_CYCLE: The Data field will be 25 words long, with
    the 5<sup>th</sup>, 10<sup>th</sup>, 15<sup>th</sup>, 20<sup>th</sup>, and 25<sup>th</sup>
    location equal to 0xFFFF0000, one bit per failing pin, and all other locations equal 
    to zero.

    @par See Also
    - CaptureAllCycles() - Executes a burst and returns all cycles.
    - CaptureDomainFailCycles() - Executes a burst and returns failing cycles.

    */

    static DigitalPackedFailsStructArray CaptureAllDomainCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxCycles);

    /** @} */

    /** @defgroup DIGITAL_Search Parameter Search
    @{
    @ingroup DIGITALAPIs
    This section describes a set of statements for performing a
    parameter search. By definition a parameter search is the process of sweeping
    the value of a parameter between two boundaries while performing an action at
    each step and collecting results. These routines assume a pattern burst
    execution as the action. 

    There are two parameter search models. In the low-level model
    the user defines the search setup and then invokes a statement for every step
    of the search to pass parameter values and execute a pattern burst. The
    high-level model is implemented as a single ExecuteSearch() statement 
    in which the user passes
    an Axis object to identify the parameter and the limits, the system takes care
    of the search and returns the results.
    */

    // 10. DIGITAL PARAMETER SEARCH 
    /**
    @par Synopsis

    - DIGITAL.SetupSearch(Pins, Param, Minimum, Maximum);
    - DIGITAL.SetupSearch(Pins, Param, Minimum, Maximum, Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital output pins of the device to perform the search on }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Param Parameter }
         @cell{ I }
         @cell{ A valid parameter object  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Minimum  }
         @cell{ I }
         @cell{ The minimum parameter value for the search }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Maximum  }
         @cell{ I }
         @cell{ The maximum parameter value for the search }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ The name of a valid PatternBurst object\, a valid Pattern object\, or a valid Pattern Label string. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description

    These statements can be used to set up a search on the specified
    parameter. They are intended for edge searching on digital pins. The parameter
    is passed using a <i>Param</i> type of reference to an object created in the
    corresponding graphical tool. 

    An optional Pattern can be
    executed to establish the search conditions. 
    
    The minimum and maximum limits define the search span and are
    used for parameter checking at each subsequent call of the ExecuteSearchStep()
    method. 

    @note A proper termination for a pattern is one of the
    following conditions:
            
    - The pattern finishes due to the burst definition or pattern micro-instructions.
            
    - The pattern asserts the CPU flag.
            
    - The burst enters a Keep Alive pattern.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins or pin groups of the applicable tester resources. These are the pins
                to monitor (or test) as a function of the search. The API ExecuteSearchStep()
                will use the pins and their order to compose the FailCount return values. 
                See ExecuteSearchStep() for details. }
      @endrow
      @startrow
         @cell{ Parameter }
         @cell{ A valid parameter object reference }
      @endrow
      @startrow
         @cell{ Minimum }
         @cell{ The minimum parameter value for the search }
      @endrow
      @startrow
         @cell{ Maximum }
         @cell{ The maximum parameter value for the search }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ %Pattern Name is:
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
    @endtable
     
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.SetupSearch (MyPins, "Ts", 10ns, 20ns); 
    @endcode
    
    @par See Also
    - ExecuteSearchStep() - Executes a search step.
    - RestoreSearchParam() - Restores a given parameter after a search.
     
    */

    static void SetupSearch (const PinML& Pins, const Parameter& Param,  const FloatS& Minimum, const FloatS& Maximum);
    /** See @ref SetupSearch() */
    static void SetupSearch (const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum, const StringS& Name);

    /**
    @par Synopsis

    - FailCount = DIGITAL.ExecuteSearchStep (Name, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Pattern Name }
         @cell{ I }
         @cell{ Valid PatternBurst object that is referenced in the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM1D Value  }
         @cell{ I }
         @cell{ A value per pin to be applied to the search parameter  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D }
         @cell{ O }
         @stackcell2{ A positive value representing the per-pin fail counter\, with zero indicating a passing pin.,
                      A positive value representing the per-pin fail status\, with zero indicating a pass and one indicating a fail.}
         @stackcell2{ X, }
         @stackcell2{ X, }
         @stackcell2{ X, }
         @stackcell2{ ,X }
         @stackcell2{ X, }
         @stackcell2{ X, }
         @emptycell
         @stackcell2{ X, }
         @stackcell2{ X, }
      @endrow
    @endtable
     
    
    @par Description
    
    The statement returns the per-pin fail counters during a parameter search and should
    be used in conjunction with SetupSearch(). The specified values are applied to the
    parameter, and the tester hardware is updated accordingly before running a pattern.

    The RestoreSearchParam() statement can be used to restore the parameter and the
    associated hardware status after the search is complete.

    @note In the case the burst parameter differs from a previous pattern execution, the 
    ExecuteSearchStep() API runs the burst before setting the search parameters. This
    applies when the burst is different from the last one executed by either
    ExecuteSearchStep() or SetupSearch(). If SetupSearch() is called without specifying
    a burst, the first call to ExecuteSearchStep() afterward will always run the provided
    burst.

    <br>
    @note A proper termination for a pattern is one of the following
    conditions:
            
    - The pattern finishes due to the burst definition or pattern micro-instructions.
            
    - The pattern asserts the CPU flag.
            
    - The burst enters a Keep Alive pattern.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BurstName }
         @cell{ A valid PatternBurst object reference to execute. 
                 If the variable is invalid or if the PatternBurst 
                 is not part of the active PatternSetup this method will error. }
      @endrow
      @startrow
         @cell{ Value }
         @cell{ A multi-site array containing a value per pin for 
                 the parameter and the pins defined in the previous 
                 SetupSearch() call. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A multi-site array containing a fail count per pin. 
                On zero (pass) or one (fail) is returned. The pins 
                and their order are defined by the "Pins" field of
                the SetupSearch API}
      @endrow
    @endtable
     
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    
    @code
        IntS NumPins = MyPins.GetNumPins();
        StringS myPat = "MyBurst";
        
        // search the whole cycle width
        FloatS cycleLength = 100ns;
        const FloatS minimum = 0;
        const FloatS maximum = cycleLength * 0.9;
        const FloatS failToPassEdge = cycleLength/2;
        DIGITAL.SetupSearch(MyPins, "W0_st5", minimum, maximum);
        
        int numSteps = 90;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(NumPins, 0);
        
        double expect = failToPassEdge;
        FloatM1D values(NumPins, (double) minimum);
        
        // do linear search for fail-to-pass transition
        BoolM1D edgeFound(NumPins, false);
        BoolM1D failFound(NumPins, false);
        for (int step = 0; step <= numSteps; step++) {
            // With each call to ExecuteSearchStep(), the supplied values are checked to determine that they are
            // within the range recorded by SetupSearch().
            failCounts = DIGITAL.ExecuteSearchStep(myPat, values);    
            // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
            if (failCounts == UTL_VOID) {
                values = static_cast <double> (DIGITAL.GetInvalidFloatValue());
                break;
            }
            bool continueSearch = false;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int pin = 0; pin < NumPins; pin++) {
                    if (!edgeFound[*siteItr][pin]) {
                        if (failCounts[*siteItr][pin] > 0) {
                            // failing step
                            failFound[*siteItr][pin] = true;
                            values[*siteItr][pin] += stepSize;
                            continueSearch = true;
                        }
                        else {
                            // passing step: must have seen fail before a fail-to-pass edge can be seen
                            if (failFound[*siteItr][pin])
                                edgeFound[*siteItr][pin] = true;
                            else
                                continueSearch = true;
                        }
                        // if edge still not found on last step, set the value to invalidFloat (not found)
                        if (step == numSteps && !edgeFound[*siteItr][pin])
                            values[*siteItr][pin] = DIGITAL.GetInvalidFloatValue();
                    }
                }
            }
            if (!continueSearch)
                break;
        }
        DIGITAL.RestoreSearchParam();
    @endcode
    
    @par See Also
    - SetupSearch() - Sets up a parameter search.
    - RestoreSearchParam() - Restores a given parameter after a search.

    */

    static UnsignedM1D ExecuteSearchStep (const StringS& Name, const FloatM1D& Value);

    /**
    @par Synopsis
    
    - DIGITAL.RestoreSearchParam ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    This statement can be used in conjunction with SetupSearch()
    and ExecuteSearchStep() statements to restore the parameter and
    the associated hardware status after performing a search.
    
    @par Context
    It must be called after a search has been started with the SetupSearch()
    statement.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no parameter state has been stored.
    
    @par Examples
    @code
        DIGITAL.SetupSearch (MyPins, "Ts", Start, Stop); 
        // Perform a search:
        ...
        DIGITAL.RestoreSearchParam();
    @endcode
    
    @par See Also
    - SetupSearch() - Sets up a parameter search.
    - ExecuteSearchStep() - Executes a search step.

    */

    static void RestoreSearchParam ();

    /**
    @par Synopsis

    - Status = DIGITAL.ExecuteSearch(Pins, AxisObject, Name, Algorithm);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital output pins of the device to perform the search on }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Axis AxisObject }
         @cell{ I }
         @cell{ A valid Axis object  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ The name of a valid PatternBurst object\, a valid Pattern object\, or a valid Pattern Label string. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ DigitalSearchAlgorithmS Algorithm  }
         @cell{ I }
         @stackcell6{ #DIGITAL_SEARCH_LINEAR, #DIGITAL_SEARCH_BINARY, 
                 #DIGITAL_SEARCH_BINARY_LINEAR, #DIGITAL_SEARCH_LINEAR_LINEAR, 
                 #DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL, #DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS }
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @emptycell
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
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalSearchStatusM }
         @cell{ O }
         @stackcell5{ #DIGITAL_SEARCH_SUCCESSFUL, #DIGITAL_SEARCH_NO_TRANSITION_FAIL, 
                 #DIGITAL_SEARCH_NO_TRANSITION_PASS,
                 #DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, 
                 #DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL }
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
         @emptycell
         @stackcell5{ X,X,X,X,X}
         @stackcell5{ X,X,X,X,X}
      @endrow
    @endtable
     
    
    @par Description

    This statement executes a parameter search for a pass/fail transition when the pass/fail determination is the result 
    of a pattern execution. The parameter is specified through a reference to an Axis object (see the Axis Tool). The given
    pattern is executed at every step of the search. At each step, pins are examined for a pass-to-fail transition. In the
    case of a pass-to-fail transition, the parameter transition value will be recorded for those pins.

    The statement ReadSearchResult() can be used to obtain the parameter value for the pass/fail transition found by
    the search. The statements ReadSearchAllPass() and ReadSearchLastPass() can be used to obtain the parameter values
    at the transition boundaries. The parameter and the associated hardware status are restored automatically at the
    end of the search.

    Use the SetupSearch() and ExecuteSearchStep() APIs when setting up your own parameter search separately from using
    an Axis object, along with your own for-loop logic.

    @note The search is performed on the specified Pins. Pins in the
    Axis object are ignored. This allows using a single Axis object for
    multiple pin configurations.

    <br>
    @note A proper termination for a pattern is one of the following
    conditions:
            
    - The pattern finishes due to the burst definition or pattern micro-instructions.
            
    - The pattern asserts the CPU flag.
            
    - The burst enters a Keep Alive pattern.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources.  
                 These are the pins on which the search is performed. }
      @endrow
      @startrow
         @cell{ AxisObject }
         @emptycell
         @cell{ A valid Axis object reference }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A valid PatternBurst object reference to execute. 
                 If the variable is invalid or if the PatternBurst is 
                 not part of the active PatternSetup this method will error. }
      @endrow
      @startrow
         @cell{ Algorithm }
         @cell{ #DIGITAL_SEARCH_ALGORITHM }
         @cell{ A search algorithm.              
                 - #DIGITAL_SEARCH_LINEAR - Indicates a linear search 
                 for any transition (pass to fail or fail to pass)              
                 - #DIGITAL_SEARCH_BINARY - Indicates a binary search 
                 for any transition (pass to fail or fail to pass)              
                 - #DIGITAL_SEARCH_BINARY_LINEAR - Indicates a coarse 
                 binary / fine linear search for any transition (pass to fail or fail to pass)              
                 - #DIGITAL_SEARCH_LINEAR_LINEAR - Indicates a coarse 
                 linear / fine linear search for any transition (pass to fail or fail to pass)              
                 - #DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL - Indicates a 
                 linear search algorithm to find the first transition 
                 from pass to fail for every pin.              
                 - #DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS- Indicates a 
                 linear search algorithm to find the first transition 
                 from fail to pass for every pin. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #DIGITAL_SEARCH_STATUS }
         @cell{ Multi-site search status:              
                 - #DIGITAL_SEARCH_SUCCESSFUL - Indicates that the search 
                 has been successful and a transition has been found.              
                 - #DIGITAL_SEARCH_NO_TRANSITION_FAIL - Indicates that the 
                 search has not encountered a transition on any of the 
                 pins and all pins have failed.              
                 - #DIGITAL_SEARCH_NO_TRANSITION_PASS - Indicates that the 
                 search has not encountered a transition on any of the 
                 pins and all pins have passed.              
                 - #DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS - Indicates 
                 that the search has not encountered a fail-to-pass 
                 transition on any of the pins.              
                 - #DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL - Indicates 
                 that the search has not encountered a pass-to-fail 
                 transition on any of the pins. }
      @endrow
    @endtable
     
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.ExecuteSearch (MyPins, MyAxis, "MyPattern", DIGITAL_SEARCH_BINARY); 
        FloatM1D TransitionValues(MyPins.GetNumPins()); 
        FloatM1D expected(MyPins.GetNumPins(), 1.2V);
        DIGITAL.ReadSearchResult(TransitionValues, expected);
    @endcode
    
    @par See Also
    - ReadSearchResult() - Returns the transition values found by the search.
    - ReadSearchAllPass() - Retrieves the parameter value at a transition boundary.
    - ReadSearchLastPass() - Retrieves the parameter value at a transition boundary.
     
    */

    static DigitalSearchStatusM ExecuteSearch (const PinML& Pins, const Axis& AxisObject, const StringS& Name, const DigitalSearchAlgorithmS& Algorithm);

    /**
    @par Synopsis
    
    - DIGITAL.ReadSearchResult (Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ FloatM1D Result }
         @cell{ O }
         @cell{ The transition value found by the search }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    This statement should
    be used in conjunction with the ExecuteSearch() method to obtain
    the parameter value for which the search has found the desired transitions. In
    the case when no transition has been found for a pin, the invalid float value
    will be returned for that pin (see the SetInvalidFloatValue()
    method).

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ A simulated value. In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database. 
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result 
                 (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ An array of multi-site per-pin values found by the search }
      @endrow
    @endtable
     
    
    @par Context
    It must be called after a search has been executed with the ExecuteSearch()
    routine.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no call to the ExecuteSearch() routine has been made previously.
    
    @par Examples
    @code
        DIGITAL.ExecuteSearch (MyPins, MyAxis, "MyBurst", DIGITAL_SEARCH_BINARY); 
        FloatM1D TransitionValues;
        FloatM1D expected(MyPins.GetNumPins(), 100ns);
        DIGITAL.ReadSearchResult(TransitionValues, expected);
    @endcode
    
    @par See Also
    - ExecuteSearch() - Executes a parameter search.
    - ReadSearchLastPass() - Retrieves the parameter value at a transition boundary.
    - SetInvalidFloatValue() - Sets the invalid floating-point value.
     
    */

    static void ReadSearchResult (FloatM1D &Result, const FloatM1D& SimulatedValue);

    /**
    @par Synopsis
    
    - DIGITAL.ReadSearchAllPass (Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ FloatM Result }
         @cell{ O }
         @cell{ The transition boundary value found by the search }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    This statement can be
    used in conjunction with the ExecuteSearch() method to obtain the
    parameter value for which all pins pass and at least one pin or site fails at
    the adjacent step.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ A simulated value. In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database. 
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ A multi-site parameter value found by the search 
                 to represent the all-pass boundary. }
      @endrow
    @endtable
     
    
    @par Context
    It must be called after a search has been executed with the 
    ExecuteSearch() routine.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no call to the ExecuteSearch() routine has been made previously.
    
    @par Examples
    @code
        DIGITAL.ExecuteSearch (MyPins, MyAxis, "MyBurst", DIGITAL_SEARCH_BINARY); 
        FloatM AllPassValue;
        DIGITAL.ReadSearchAllPass (AllPassValue, 100ns); 
    @endcode
    
    @par See Also
    - ExecuteSearch() - Executes a parameter search.
    - ReadSearchLastPass() - Retrieves the parameter value at a transition boundary.

    */

    static void ReadSearchAllPass (FloatM &Result, const FloatM& SimulatedValue);

    /**
    @par Synopsis
    
    - DIGITAL.ReadSearchLastPass (Result, SimulatedValue);

    @starttable
      @startrow
         @header{ Arguments }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ FloatM Result }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ FloatM SimulatedValue }
         @cell{ O }
         @cell{ The transition boundary value found by the search }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    
    @par Description
    This statement can be
    used in conjunction with the ExecuteSearch() method to obtain the
    parameter value for which at least one pin or site passes and they all fail at
    the adjacent step.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ A simulated value. In simulator mode this value is 
                 returned back as a measurement result if it's not 
                 overridden by an active simulator database. 
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A multi-site parameter value found by the search 
                 to represent the last-pass boundary. }
      @endrow
    @endtable
     
    
    @par Context
    It must be called after a search has been executed 
    with the ExecuteSearch() routine.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no call to the ExecuteSearch() routine has been made previously.
    
    @par Examples
    @code
        DIGITAL.ExecuteSearch (MyPins, MyAxis, "MyBurst", DIGITAL_SEARCH_BINARY); 
        FloatM LastPassValue;
        DIGITAL.ReadSearchLastPass (LastPassValue, 120ns); 
    @endcode
    
    @par See Also
    - ExecuteSearch() - Executes a parameter search.
    - ReadSearchAllPass() -Retrieves the parameter value at a transition boundary.

    */

    static void ReadSearchLastPass (FloatM &Result, const FloatM& SimulatedValue);

    /** @} */

    /** @defgroup DIGITAL_Memory Memory Test
    @{
    @ingroup DIGITALAPIs
    The memory test option (MTO)  is composed of a
    set of declarative objects, a driver function, and a couple of GUI
    tools for visibility into the data. The MTO provides services to test embedded
    memories within the device under test (DUT). The type of memory test supported
    here is memory BIST (built-in self test).

    The nature of memory faults is typically
    based on bridge faults or damage to a layer of the DUT in manufacturing within
    the memory circuit. For this reason memory test typically involves a physical
    view of the internal memory. From the physical view the nature of the issue can
    be viewed and diagnosed. The MTO option supports two physical address buses,
    row and column. The MTO option provides tools to translate the logical view to
    physical view.

    The memory BIST interface is an interface to a memory BIST
    controller which is built into the DUT. The controller interfaces with a BIST
    engine to collect memory failure information and output it through a small set
    of DUT pins. The MTO option provides tools to read this data and transform it
    into logical memory results.

    The MTO option is embedded in the following objects:
            
    - MemoryDescriptor object - The Memory Descriptor object supplies
    the user with the definition of the logical buses including scrambling,
    definition of logical to physical translation, definition of BIST controller
    attributes, definition of redundant memory elements within the DUT, and
    definition of a few execution attributes. A Memory Descriptor object is
    associated with a Pattern object, which is required for the pattern to supply
    MTO features.
            
    - BitMap object - The Bit Map object supplies the user with the
    container to store logical and physical fail information, to supply controls to
    reset or accumulate failures, to supply a software based compression of the
    fail data, and to supply a procedural interface to interpreting the failures.
    The Bit Map object also supports the composition of a full DUT physical view of
    the failures called a global Bit Map.
    */


    // 11. DIGITAL MEMORY TEST

    /**
    @par Synopsis

    - DIGITAL.ProcessMemoryBISTData (Data, Map, CollectMode,
    FrameDescriptor, MemoryNumber, Result);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalBISTDataStruct Data }
         @cell{ I }
         @cell{ BIST data struct obtained by the DSP Capture drivers}
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ BitMap Map }
         @cell{ IO }
         @cell{ A valid Bit Map object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ CollectModeS CollectMode }
         @cell{ I }
         @stackcell2{ #COLLECT_RESET, #COLLECT_ACCUMULATE }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS FrameDescriptor }
         @cell{ I }
         @cell{ A valid string value describing the data frame }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MemoryNumber }
         @cell{ I }
         @cell{ A variable indicating the number of a memory to process }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell 
     @endrow
      @startrow
         @cell{ DigitalMemoryResultM }
         @cell{ IO }
         @stackcell6{ #DIGITAL_MEM_PASS, #DIGITAL_MEM_FAIL, #DIGITAL_MEM_REPAIRABLE, 
                 #DIGITAL_MEM_NON_REPAIRABLE, #DIGITAL_MEM_DEAD, #DIGITAL_MEM_TIMEOUT }
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @stackcell6{ X,X,X,X,X,X}
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    
    @par Description

    The <tt>DIGITAL.ProcessMemoryBISTData</tt> statement converts the
    data bit stream in the provided DigitalBISTDataStruct 
    into memory number, X-address, Y-address, Z-address and Q bit value and, if the
    memory number encoded in the data matches the <i>MemoryNumber</i> parameter, it
    adds the location as a failure into the specified Bit Map object. The data bit
    stream is an array of frames, each frame indicating some sort of failure.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Data }
         @emptycell
         @cell{ Data struct filled using the DSP Capture drivers. 
                 If the data is empty\, the driver will return the pass condition. 
                 If the data is not modulo with the number of frame bits defined in 
                 the <i>FrameDescriptor</i> or if the data is not valid\, the 
                 method will fault. }
      @endrow
      @startrow
         @cell{ Map }
         @emptycell
         @cell{ A Bit Map object to stuff the result into. If the Bit Map is 
                 invalid\, the driver will fault. }
      @endrow
      @startrow
         @cell{ CollectMode }
         @cell{ #COLLECT_MODE }
         @cell{ Bit Map collection mode:
                 - #COLLECT_RESET - Reset the Bit Map failures before testing.
                 - #COLLECT_ACCUMULATE - Accumulate failures from this test 
                 into existing failures. }
      @endrow
      @startrow
         @cell{ FrameDescriptor }
         @emptycell
         @cell{ A string containing comma separated tokens (e.g. M1\, M16\, Q127) 
                 identifying each bit of a frame:          
                 - Mnn - Bit number of the memory number (e.g. M1). 
                 Bits 0 - 31 are supported.          
                 - Xnn - Bit number of the X address (e.g. X15). 
                 Bits 0 - 15 are supported.
                 - Ynn - Bit number of the Y address (e.g. Y15). 
                 Bits 0 - 15 are supported.
                 - Zn - Bit number of the Z address (e.g. Z1). 
                 Bits 0 - 7 are supported.
                 - Qnnn - Bit number of the Q data field (e.g. Q15). 
                 Bits 0 - 255 are supported.
                 - NA - Unused bit\, needed to keep order aligned. }
      @endrow
      @startrow
         @cell{ MemoryNumber }
         @emptycell
         @cell{ A memory number to match before converting the data. }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ #DIGITAL_MEMORY_RESULT }
         @cell{ Multi-site result of memory test:              
                 - #DIGITAL_MEM_PASS - Indicates the test passed and 
                 there were no failing memory locations.              
                 - #DIGITAL_MEM_FAIL - Indicates that there were failures in the memory.
                 - #DIGITAL_MEM_REPAIRABLE - Indicates that redundancy 
                 was defined and the result is a repairable memory.              
                 - #DIGITAL_MEM_NON_REPAIRABLE - Indicates that redundancy 
                 was defined and the result is a non repairable memory.              
                 - #DIGITAL_MEM_DEAD - Indicates that the memory failed all positions.              
                 - #DIGITAL_MEM_TIMEOUT - Indicates that a timeout has occurred. }
      @endrow
    @endtable
    
    @par Context
    It must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no PatternSetup object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        StringS MyFrameDesc = "Q3, X3, X2, X1, X0, Q0, M1, M0, NA, Y3, Y2, Y1, Y0, Q1, Q2";
        DIGITAL.ProcessMemoryBISTData (Data, MyMap, COLLECT_RESET, MyFrameDesc, 2, MyResult);
    @endcode
    
    @par See Also
    - BitMap object - Various services.
     
    */

    static void ProcessMemoryBISTData (const DigitalBISTDataStruct& Data, BitMap& Map, const CollectModeS& CollectMode, const StringS& FrameDescriptor, const UnsignedS& MemoryNumber, DigitalMemoryResultM& Result);

    /** @} */

    /** @defgroup DIGITAL_DSP_Send DSP Send
    @{
    @ingroup DIGITALAPIs

    This section describes all methods for
    sending run-time variable data or waveforms to the device under test. This
    functionality will be referred to as "send" for simplicity. Two types of send
    are supported - parallel and serial. In the former, data words are sent to pins
    representing a parallel bus and in the latter, data words are serialized
    through a single pin. Send data words may be 1-128 bits wide.

    The places in the pattern where data points are sent out are
    specified on a per vector basis in the pattern language through an extended
    microcode and DSP alias characters.

    Two types of send are supported by X-Series digital - Register Send and DSP
    send. The data for the former is stored in a small memory that allows access
    from the workstation during pattern execution\, if data is not being sourced out.
    It also provides offset based access. The DSP send data is stored in deep memory, which
    has greater capacity but is shared with other patterns.

    Send Reference names must be associated with the pattern (see the
    Pattern Tool) in order to enable columns for send micro-instructions
    S (START), N (NEXT), and H (HOLD). The send type (Register Send or
    DSP Send) is identified in that process. Upon definition, each send
    has to be associated with a Send Reference from the active PatternSetup. 
    
    The SELECT microinstruction is required for DSP Send. For
    X-Series digital it has to be applied at least 64 cycles before the
    first send event, and it can not be placed within the first 4 (SVM)
    or 8 (DVM) vectors of the pattern. For DPIN96-32, and DPIN96-64 it
    has to be applied at  least 96 cycles before the first send event.

    DPIN96 Send Restrictions:
    - For DPIN96-32 and DPIN96-64, when multiple DSP references are used
    within the pattern, all DSP reference instructions need to be in
    lock step with one another with the same instruction across all DSP
    references.    
    - DPIN96-32 and DPIN96-64 support the DSP type of send only.
    - For DPIN96-32 and DPIN96-64 the S (START) send microinstruction is
    not supported.     
    - For DPIN96-32 or DPIN96-64, any or all channels may be used. The
    channels used can belong to any site in any mix, with certain
    restrictions. Parallel data may span multiple 48-channel groups.

    */


    // 12. DIGITAL DSP SEND
    /**
    @par Synopsis
    
    - DIGITAL.DefineParallelSend (Pins, Name, WordCount);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ A positive number indicating the number of words in the send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.DefineParallelSend
    (Pins, Name, SendRef, WordCount);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS SendRef }
         @cell{ I }
         @cell{ Send Reference  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ A positive number indicating the number of words in the send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.DefineParallelSend
    (Pins, Name, SendRef, GroupName, WordCount);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS SendRef }
         @cell{ I }
         @cell{ Send Reference  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS GroupName }
         @cell{ I }
         @cell{ Group Name  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ A positive number indicating the number of words in the send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable

    @par Description
                 
    These statements define a parallel send on the specified digital
    pins. The word size of the send is determined by the number of pins and the
    order of bits in the word is determined by the order of the pins, such that the
    last pin in the list will be presented by the LSB in the word. If a send with
    the specified name exists already, it will be redefined. 

    Upon definition, a send must be associated with a Send Reference
    from the active PatternSetup. The first routine assumes that the Send Name and
    the Send Reference utilize the same name. The second and third routines allow these to be different for the
    purpose of reusing the same pattern for sending various data, such as when writing
    device registers or sourcing waveforms at different conditions. 

    The type of the Send Reference (Register Send or DSP Send)
    indicates to the driver which memory to allocate space from for the send. For DSP
    Send the driver tries to accommodate all defined sends in the memory. If it
    is insufficient to hold them, the user needs to define and clear them dynamically.

    For Register Send the driver tries to accommodate all defined sends in the
    memory until it's full. If it is insufficient to hold them, the user needs to
    define and clear them dynamically. Register send is not supported on DPIN96.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A send name identifier. 
                 Assumes the same Send Reference name if that is 
                 not specified. A Send Reference name has to be 
                 defined for the same pins in a pattern of the 
                 active PatternSetup\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ SendRef }
         @emptycell
         @cell{ A Send Reference identifier. A Send Reference 
                 name has to be defined for the same pins in a 
                 pattern of the active PatternSetup\, 
                 otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ GroupName }
         @emptycell
         @cell{ A group name identifier. Waveform definitions using a 
                common group name will all utilize a common load/start address.
                This is a requirement in order to run multiple waveforms
                (across different pins) concurrently.

                Note: All waveforms, sharing a common group, must be defined
                before any of the waveforms are loaded. When defining a new
                waveform using an existing group of which some waveforms are
                already loaded, will result in a run time error. }
      @endrow
      @startrow
         @cell{ WordCount }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ The number of words to reserve in the send memory. }
      @endrow
    @endtable
     
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions           
    - Data words may be 1-128 bits wide.
    - The waveform definition cannot span multiple hardware types. When
      using send on multiple hardware types, create a separate send 
      definition for each type.
    - For DPIN96-32 any DPIN96-64, any or all channels may be used. The
      channels used can belong to any site in any mix, with certain
      restrictions. Parallel data may span multiple  48-channel groups.

    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INSUFFICIENT_CRITICAL_MEMORY - An attempt is made to allocate memory, but there is not enough available.
    
    @par Examples
    
    @code
        DIGITAL.DefineParallelSend (MyPins, "MySend", 1024);
    @endcode
    
    @par See Also
    - DefineSerialSend() - Defines a serial send.
    - LoadSend() - Loads the send data.
    - StartSend() - Enables a send.
    - ClearSend() - Clears a specified send.
    - GetSendInfo() - Returns send information.

    */

    static void DefineParallelSend (const PinML& Pins, const StringS& Name, const UnsignedS& WordCount);
    /** See @ref DefineParallelSend() */
    static void DefineParallelSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const UnsignedS& WordCount);
    /** See @ref DefineParallelSend() */
    static void DefineParallelSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const StringS& GroupName, const UnsignedS& WordCount);

    /**
    @par Synopsis
    
    - DIGITAL.DefineSerialSend (Pins, Name, WordsCount, WordSize, WordOrientation);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ A positive number indicating the number of serial data words in the send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordSize }
         @cell{ I }
         @cell{ A positive number indicating the number of bits per serial data word }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ WordOrientationS WordOrientation }
         @cell{ I }
         @stackcell2{ #WORD_MSB_FIRST, #WORD_LSB_FIRST }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.DefineSerialSend (Pins, Name, SendRef, WordCount, WordSize, WordOrientation);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS SendRef }
         @cell{ I }
         @cell{ Send Reference  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ A positive number indicating the maximum number of serial data words in the send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordSize }
         @cell{ I }
         @cell{ A positive number indicating the number of bits per serial data word. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ WordOrientationS WordOrientation }
         @cell{ I }
         @stackcell2{ #WORD_MSB_FIRST, #WORD_LSB_FIRST }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.DefineSerialSend (Pins, Name, SendRef, GroupName, WordCount, WordSize, WordOrientation);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS SendRef }
         @cell{ I }
         @cell{ Send Reference  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS GroupName }
         @cell{ I }
         @cell{ Group name  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ A positive number indicating the maximum number of serial data words in the send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordSize }
         @cell{ I }
         @cell{ A positive number indicating the number of bits per serial data word. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ WordOrientationS WordOrientation }
         @cell{ I }
         @stackcell2{ #WORD_MSB_FIRST, #WORD_LSB_FIRST }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
    
    @par Description
                 
    This statement defines a serial send on the specified digital
    pins. If a send with the specified name exists already, it will be redefined. 

    Upon definition, a send must be associated with a Send Reference
    from the active PatternSetup. The first routine assumes that the Send Name and
    the Send Reference utilize the same name. The second and third routines allow these to be different for the
    purpose of reusing the same pattern for sending various data, such as when writing
    device registers or sourcing waveforms at different conditions. 

    The type of the Send Reference (Register Send or DSP Send)
    indicates to the driver which memory to allocate space from for the send. For DSP
    Send the driver tries to accommodate all defined sends in the memory. If it
    is insufficient to hold them, the user needs to define and clear them
    dynamically. For Register Send the driver tries to accommodate all defined
    sends in the memory until it's full, then it starts using overlays in
    workstation memory to manage the send data. Register send is not supported on DPIN96.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A send name identifier. 
                 Assumes the same Send Reference name if that is not 
                 specified. Such a reference name has to be defined 
                 for the same pins in a pattern of the active PatternSetup\, 
                 otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ SendRef }
         @emptycell
         @cell{ A Send Reference identifier. Such a reference name 
                 has to be defined for the same pins in a pattern 
                 of the active PatternSetup\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ GroupName }
         @emptycell
         @cell{ A group name identifier. Waveform definitions using a 
                common group name will all utilize a common load/start address.
                This is a requirement in order to run multiple waveforms
                (across different pins) concurrently.

                Note: All waveforms, sharing a common group, must be defined
                before any of the waveforms are loaded. When defining a new
                waveform using an existing group of which some waveforms are
                already loaded, will result in a run time error. }
      @endrow
      @startrow
         @cell{ WordCount }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ The number of serial data words to reserve space for in the send memory. }
      @endrow
      @startrow
         @cell{ WordSize }
         @cell{
               - #DIGITAL_CONSTR_REG_SEND_WORD_SIZE
               - #DIGITAL_CONSTR_DSP_SEND_WORD_SIZE }
         @cell{ The number of bits per serial data word. 
                Data words may be 1-128 bits wide, for all hardware types.}
      @endrow
      @startrow
         @cell{ WordOrientation }
         @emptycell
         @cell{ The device word orientation.
                 - #WORD_MSB_FIRST - Indicates that the MSB will be sent first.
                 - #WORD_LSB_FIRST - Indicates that the LSB will be sent first. }
      @endrow
    @endtable
     
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    - The waveform definition cannot span multiple hardware types. When
      using send on multiple hardware types, create a separate send 
      definition for each type.

    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.            
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.            
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.            
    - #ERR_INSUFFICIENT_CRITICAL_MEMORY - An attempt is made to allocate memory, but there is not enough available.
    
    @par Examples
    
    @code
        DIGITAL.DefineSerialSend (MyPins, "MySend", 1024, 8, WORD_MSB_FIRST);
    @endcode
    
    @par See Also
    - DefineParallelSend() - Defines a parallel send.
    - LoadSend() - Loads the send data.
    - StartSend() - Enables a send.
    - ClearSend() - Clears a specified send.
    - GetSendInfo() - Returns send information.
     
    */

    static void DefineSerialSend (const PinML& Pins, const StringS& Name, const UnsignedS& WordCount, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
    /** See @ref DefineSerialSend() */
    static void DefineSerialSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const UnsignedS& WordCount, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
    /** See @ref DefineSerialSend() */
    static void DefineSerialSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const StringS& GroupName, const UnsignedS& WordCount, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);

    /**
    @par Synopsis
    
    - SendNames = DIGITAL.GetSendNames ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS1D  }
         @cell{ O }
         @cell{ An array of send names }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description
    This statement returns the names of all defined sends. It can be
    used in conjunction with the GetSendInfo() statement to obtain send
    information. The names are returned in an indeterminate order.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An array of send names. }
      @endrow
    @endtable
     
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
        StringS1D SendNames = DIGITAL.GetSendNames ();
    @endcode
    
    @par See Also
    - GetSendInfo() - Returns send information.

    */

    static StringS1D GetSendNames ();

    /**
    @par Synopsis
    
    - Info = DIGITAL.GetSendInfo (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ DigitalSendInfoStruct }
         @cell{ O }
         @cell{ Send information structure }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.GetSendInfo</tt> method is used to obtain
    information on a given send.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid send name. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A DigitalSendInfoStruct structure.
                 - DigitalSendTypeS Type - The send type 
                 (#DIGITAL_SEND_PARALLEL or #DIGITAL_SEND_SERIAL)
                 - PinML Pins - Pins for which the send is defined.
                 - StringS SendRef - The name of the SendRef associated to a send definition
                 - StringS GroupName - The name of the group associated to a send definition
                 - UnsignedS WordCount - The number of words in the send.
                 - UnsignedS WordSize - The number of bits in the send word.
                 - WordOrientationS WordOrientation - The send word orientation 
                 (#WORD_MSB_FIRST or #WORD_LSB_FIRST). }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        StringM1D SendNames = DIGITAL.GetSendNames();
        for (int index = 0; index < SendNames.GetSize(); index++) {
            DigitalSendInfoStruct Info = DIGITAL.GetSendInfo(SendNames[index]);
            ...
        }
    @endcode
    
    @par See Also
    - GetSendNames() - Retrieves the names of existing sends.
    - DefineParallelSend() - Defines a parallel send.
    - DefineSerialSend() - Defines a serial send.
     
    */

    static DigitalSendInfoStruct GetSendInfo (const StringS& Name);

    /**
    @par Synopsis
    
    - DIGITAL.ClearSend (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.ClearSend</tt> method can be used to release the
    memory reserved for a given send.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid send name. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.ClearSend ("MySend");
    @endcode
    
    @par See Also
    - DefineParallelSend() - Defines a parallel send.
    - DefineSerialSend() - Defines a serial send.

    */

    static void ClearSend (const StringS& Name);

    /**
    @par Synopsis
    
    - DIGITAL.ClearAllSends ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.ClearAllSends</tt> method can be used to release
    the DSP and Register send memories. 
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
        DIGITAL.ClearAllSends ();
    @endcode
    
    @par See Also
    - DefineParallelSend() - Defines a parallel send.
    - DefineSerialSend() - Defines a serial send.
    - ClearSend() - Clears a specified send.
     
    */

    static void ClearAllSends ();

    /**
    @par Synopsis
    
    - DIGITAL.LoadSend (Name, Data);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ UnsignedM1D Data }
         @cell{ I }
         @cell{ Send data }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    - DIGITAL.LoadSend (Name, Data, Offset, WordCount);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Data }
         @cell{ I }
         @cell{ Send data }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM Offset }
         @cell{ I }
         @cell{ An offset to load the data from }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM WordCount }
         @cell{ I }
         @cell{ A number of send words to load }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.LoadSend (Name, Data, Offset, WordCount, Ratio);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Data }
         @cell{ I }
         @cell{ Send data }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM Offset }
         @cell{ I }
         @cell{ An offset to load the data from }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM WordCount }
         @cell{ I }
         @cell{ A number of send words to load }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM Ratio }
         @cell{ I }
         @cell{ The ratio between send events and increments of the memory pointer. }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable    

    @par Description

    The send memory is allocated via the DefineSerialSend() and
    DefineParallelSend() statements. The LoadSend() statement loads 
    the previously allocated send memory with send data. There are two 
    distinct versions of the LoadSend() API. One version is for loading
    the entire Data array. The other version is for loading a part (or
    a slice) of the Data array.

    For both serial and parallel operations the bits in the send Data 
    array have to be right-aligned.

    If the defined send WordSize is greater than the size of Unsigned
    (32-bits), the bits in the Data array must be padded up to a 32-bit boundary
    and presented in consecutive Unsigned words starting with the least
    significant one. In the case of WordSize 33 to 64 bits, for example,
    the number of array elements in the Data array must be twice the WordCount.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A valid send name }
      @endrow
      @startrow
         @cell{ Data }
         @emptycell
         @cell{ A multi-site array of unsigned integers representing send data words. }
      @endrow
      @startrow
         @cell{ Offset }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ An offset in terms of words from the beginning 
                 of the send memory segment allocated by the 
                 DefineParallelSend() or DefineSerialSend() 
                 statement. Must be within the memory segment\, 
                 otherwise the driver will fault. Zero will be 
                 assumed if no offset is specified. }
      @endrow
      @startrow
         @cell{ WordCount }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ A positive value representing the number of send 
                 words to load. Must not overrun the memory segment 
                 allocated by the DefineParallelSend() or 
                 DefineSerialSend() statement. The whole 
                 contents of the Data array will be loaded if the 
                 WordCount is not specified. @newline
                 For serial send definitions the WordCount is in 
                 terms of the WordSize argument of the Define statement. }
      @endrow
      @startrow
         @cell{ Ratio }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ The ratio between send events and increments of 
                 the memory pointer. 1 means that a new data element
                 will be sourced at each increment event. A bigger 
                 number will inhibit the memory pointer increment 
                 until this count expires and then the counter will 
                 be reloaded with the same value\, ready for the next event.
                 This argument is only valid for DSP type of send
                 memory. Use of this argument for Register type
                 of send memory will result in an error. }
      @endrow
    @endtable

    @par LoadSend Data Array Validation

    The amount of data to be loaded needs to be equal to, or smaller than,
    the amount of memory allocated by the Define statement (via the WordCount
    argument).  The following list describes the behavior in case the Data 
    size to be loaded is larger than the size allocated.

    - FX Digital
      - Register Send 
        - LoadSend without Offset and WordCount - No error is raised to the user
        - LoadSend with Offset and WordCount - Produces a run-time fault
      - DSP Send
        - LoadSend without Offset and WordCount - No error is raised to the user
        - LoadSend with Offset and WordCount - N/A (API is not supported)
    - D96 Digital
      - DSP Send
        - LoadSend without Offset and WordCount - No error is raised to the user
        - LoadSend with Offset and WordCount - N/A (API is not supported)
    - GX Digital
      - Register Send 
        - LoadSend without Offset and WordCount - Produces a run-time fault
        - LoadSend with Offset and WordCount - Produces a run-time fault
      - DSP Send
        - LoadSend without Offset and WordCount - Produces a run-time fault
        - LoadSend with Offset and WordCount - Produces a run-time fault <br>

    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.DefineSerialSend (MyPins, "MySend", 1024, 8, WORD_MSB_FIRST);
        UnsignedM1D sendData(1024);
        DIGITAL.LoadSend ("MySend", sendData);
    @endcode
    
    @par See Also
    - DefineParallelSend() - Defines a parallel send.
    - DefineSerialSend() - Defines a serial send.
     
    */

    static void LoadSend (const StringS& Name, const UnsignedM1D& DataM);
    /** See @ref LoadSend() */
    static void LoadSend (const StringS& Name, const UnsignedM1D& Data, const UnsignedM& Offset, const UnsignedM& WordCount);
    /** See @ref LoadSend() */
    static void LoadSend (const StringS& Name, const UnsignedM1D& Data, const UnsignedM& Offset, const UnsignedM& WordCount, const UnsignedM& Ratio);

    /**
    @par Synopsis
    
    - DIGITAL.StartSend (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set

    - DIGITAL.StartSend (Names);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS1D Names }
         @cell{ I }
         @cell{ An array of send names }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable * Array accepted, but only the first send name can be used in the pattern.
     
    - DIGITAL.StartSend (Name, Offset, WordCount, SwitchMode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid send name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Offset }
         @cell{ I }
         @cell{ An offset in terms of words for each send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D WordCount }
         @cell{ I }
         @cell{ The number of words to send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalSendSwitchModeS SwitchMode }
         @cell{ I }
         @stackcell3{ #DIGITAL_SEND_SWITCH_START, #DIGITAL_SEND_SWITCH_NEXT, 
                 #DIGITAL_SEND_SWITCH_LAST }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.StartSend (Names, Offset, WordCount, SwitchMode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS1D Names }
         @cell{ I }
         @cell{ An array of send names }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Offset }
         @cell{ I }
         @cell{ An offset in terms of words for each send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D WordCount }
         @cell{ I }
         @cell{ The number of words to send }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalSendSwitchModeS SwitchMode }
         @cell{ I }
         @stackcell3{ #DIGITAL_SEND_SWITCH_START, #DIGITAL_SEND_SWITCH_NEXT, 
                 #DIGITAL_SEND_SWITCH_LAST }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable * Array accepted, but only the first send name can be used in the pattern.
     
    @par Description
                 
    These statements enable a single send or an array of sends to be
    performed during the subsequent pattern execution. The second statement allows
    the sending to start at an offset from the beginning of the memory reserved for
    the send and the length to be limited.

    DSP Send allows multiple sends per pin to be enabled. The SELECT
    microinstruction must be used in the pattern to prepare a send a sufficient
    number of cycles (64 at least) before the first word is sourced. 
    
    All Sends required by a pattern have to be started before the start
    of the pattern. If the end of the program is reached without a
    pattern burst execution, Sends marked for Start are unmarked. Sends
    must be Started prior to each pattern burst in which they are to be
    used.

    For Register Send if a transition from one send to another on
    the same pin is required, this routine has to be used while the pattern is
    running (e.g. waiting for a flag). The <i>SwitchMode</i> argument indicates
    when the new send will start. There can be only one active send per pin card
    and if an attempt is made to enable multiple sends on the same card before the
    pattern is started, the last one will prevail and this condition will be
    brought to the user's attention as a warning. 

    @note It is valid for a pattern to utilize send instructions without starting
    a send waveform. This allows for send and non-send operations to be defined / used
    within the same pattern (using different vectors / labels). However, utilizing send
    alias characters and or send instructions on pins for which there is no active
    waveform, will result in undefined behavior. The system will not raise an error 
    in such case.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A valid send name. If the Send Reference 
                 associated with the send upon definition is not valid 
                 for the active PatternSetup\, the driver will fault. }
      @endrow
      @startrow
         @cell{ Names }
         @emptycell
         @cell{ An array of valid send names. If the Send Reference 
                 associated with a send upon definition is not valid 
                 for the active PatternSetup\, the driver will fault. }
      @endrow
      @startrow
         @cell{ Offset }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ An offset in terms of words from the beginning of 
                 the send memory segment allocated by the 
                 DefineParallelSend() or DefineSerialSend() 
                 statement. Must be within the memory segment\, 
                 otherwise the driver will fault. Zero is assumed if not specified.  }
      @endrow
      @startrow
         @cell{ WordCount }
         @cell{ DIGITAL_SEND_SPEC }
         @cell{ The number of words to send. Must fit the send 
                 memory segment as defined with the DefineParallelSend() or 
                 DefineSerialSend() statement\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ SwitchMode }
         @cell{ #DIGITAL_SEND_SWITCH_MODE }
         @cell{ Waveform switch mode.              
                 - #DIGITAL_SEND_SWITCH_START - Indicates that the next START 
                 microinstruction will start the send enabled with the last 
                 StartSend() statement. The is the default behavior 
                 if the switch mode is not specified.              
                 - #DIGITAL_SEND_SWITCH_NEXT - Indicates that the next NEXT 
                 microinstruction will start the send enabled with the last 
                 StartSend() statement.              
                 - #DIGITAL_SEND_SWITCH_LAST - Indicates that the send 
                 enabled with the last StartSend() statement 
                 will be started after the current send reaches its end. 
                 No START microinstruction is required. }
      @endrow
    @endtable
     
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    
    - DPIN96 only supports one DSP Send name in a pattern burst.
    
    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - Attempting to Start more Sends than are defined for the pattern burst will cause an error when the burst is started.
    
    @par Examples
    @code
        DIGITAL.DefineSerialSend (MyPins, "MySend", 1024, 8, WORD_MSB_FIRST);
        DIGITAL.LoadSend ("MySend", Data);
        DIGITAL.StartSend ("MySend");
        DIGITAL.ExecutePattern ("MyBurst");
    @endcode
    
    @par See Also
    - DefineParallelSend() - Defines a parallel send.
    - DefineSerialSend() - Defines a serial send.
    - LoadSend() - Loads the send data.
     
    */

    static void StartSend (const StringS& Name);
    /** See @ref StartSend() */
    static void StartSend (const StringS1D& Names);
    /** See @ref StartSend() */
    static void StartSend (const StringS& Name, const UnsignedM1D& Offset, const UnsignedM1D& WordCount, const DigitalSendSwitchModeS& SwitchMode);
    /** See @ref StartSend() */
    static void StartSend (const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedM1D& WordCount, const DigitalSendSwitchModeS& SwitchMode);

    /** @} */

    /** @defgroup DIGITAL_Capture DSP Capture
    @{
    @ingroup DIGITALAPIs
    This section describes all methods for performing a device
    output capture. Two types of captures are supported - parallel and serial. In
    the former, data words are captured from pins representing a parallel bus and
    in the latter, a bit stream is captured from a pin and de-serialized into data
    words.

    For FX1 the device output state is captured at the high
    comparator path and a one in the capture data indicates that the device output
    was above Voh. 

    The places in the pattern where a capture point is taken are
    specified on a per vector basis in the pattern language through an extended
    microcode and DSP alias characters.

    Capture Reference names must be associated with the pattern (see
    the Pattern Tool) in order to enable columns for capture micro-instructions - S
    (START) and N (NEXT). Upon definition, each capture has to be associated with a
    Capture Reference from the active PatternSetup.
    
    For Capture restrictions regarding different digital instrument options, see 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Programming&topic=subsection_CaptureHdwRestrictions">Capture Hardware Restrictions</a>.

    */


    // 13. DIGITAL DSP CAPTURED
    /**
    @par Synopsis
    
    - DIGITAL.DefineParallelCapture (Pins, Name, MaxWords);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxWords }
         @cell{ I }
         @cell{ A positive number indicating the maximum number of words to collect }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.DefineParallelCapture
    (Pins, Name, CaptureRef, MaxWords);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS CaptureRef }
         @cell{ I }
         @cell{ Capture Reference  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxWords }
         @cell{ I }
         @cell{ A positive number indicating the maximum number of words to collect }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
    
    @par Description
              
    These statements define a parallel capture on the specified
    digital pins. The word size of the capture is determined by the number of pins
    and the order of bits in the word is determined by the order of the pins, such
    that the last pin in the list will be presented by the LSB in the word. If a
    capture with the specified name exists already, it will be redefined. The
    driver tries to accommodate all defined captures in the memory. If the
    memory is insufficient to hold all necessary captures, the user needs to define
    and clear them dynamically.

    Upon definition, a capture must be associated with a Capture
    Reference from the active PatternSetup. The first routine assumes that the
    Capture Name and the Capture Reference utilize the same name. The second one allows these to be
    different for the purpose of reusing the same pattern for capturing various
    data, such as when reading device registers or acquiring device waveforms at different
    conditions.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A capture name identifier. 
                 Assumes the same Capture Reference name if that is 
                 not specified. Such a reference name has to be 
                 defined for the same pins in a pattern of the active 
                 PatternSetup\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ CaptureRef }
         @emptycell
         @cell{ A Capture Reference identifier. Such a reference name 
                 has to be defined for the same pins in a pattern of 
                 the active PatternSetup\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ MaxWords }
         @cell{ DIGITAL_CAPTURE_SPEC }
         @cell{ The maximum number of words to accommodate. The actual 
                 number of words captured may be smaller. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions

    - The waveform definition cannot span multiple hardware types. When using capture on multiple hardware types, create a separate capture 
      definition for each type.
    - For DPIN96, all of the channels used for parallel capture on each site must reside in the same half of the DPIN96 board (i.e., 
      channels 0..47, or 48..95). However, each DPIN96 board half can support multiple sites.
    - For DPIN96, capture words must be 1-32 bits (no more than 32 channels).
    - For more details, see <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Programming&topic=subsection_CaptureHdwRestrictions">Capture Hardware Restrictions</a>.

    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INSUFFICIENT_CRITICAL_MEMORY - An attempt is made to allocate memory, but there is not enough available.
    
    @par Examples
    
    @code
        DIGITAL.DefineParallelCapture (MyPins, "MyCapture", 1024);
    @endcode
    
    @par See Also
    - DefineSerialCapture() - Defines a serial capture.
    - StartCapture() - Enables a capture.
    - WaitForCapture() - Waits for a capture to complete.
    - ReadCapture() - Retrieves the capture data.
    - ClearCapture() - Clears a specified capture.
    - GetCaptureInfo() - Returns capture information.

    */

    static void DefineParallelCapture (const PinML& Pins, const StringS& Name, const UnsignedS& MaxWords);
    /** See @ref DefineParallelCapture() */
    static void DefineParallelCapture (const PinML& Pins, const StringS& Name, const StringS& CaptureRef, const UnsignedS& MaxWords);

    /**
    @par Synopsis
    
    - DIGITAL.DefineSerialCapture(Pins, Name, MaxWords, WordSize, WordOrientation);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxWords }
         @cell{ I }
         @cell{ A positive number indicating the maximum number of words to collect }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordSize }
         @cell{ I }
         @cell{ A positive number indicating the number of bits in a word }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ WordOrientationS WordOrientation }
         @cell{ I }
         @stackcell2{ #WORD_MSB_FIRST, #WORD_LSB_FIRST }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.DefineSerialCapture(Pins, Name, CaptureRef, MaxWords, WordSize, WordOrientation);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS CaptureRef }
         @cell{ I }
         @cell{ Capture Reference  }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS MaxWords }
         @cell{ I }
         @cell{ A positive number indicating the maximum number of words to collect }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordSize }
         @cell{ I }
         @cell{ A positive number indicating the number of bits in a word }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ WordOrientationS WordOrientation }
         @cell{ I }
         @stackcell2{ #WORD_MSB_FIRST, #WORD_LSB_FIRST }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
    
    @par Description

    This statement defines a serial capture on the specified digital
    pins. If a capture with the specified name exists already, it will be
    redefined. The driver tries to accommodate all defined captures in the memory.
    If the memory is insufficient to hold all necessary captures, the user
    needs to define and clear them dynamically.

    Upon definition, a capture must be associated with a Capture
    Reference from the active PatternSetup. The first routine assumes that the
    Capture Name and the Capture Reference utilize the same name. The second one allows these to be
    different for the purpose of reusing the same pattern for capturing various
    data, such as when reading device registers or acquiring device waveforms at different
    conditions.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins or pin groups of the applicable tester resources. } 
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A capture name identifier. 
                 Assumes the same Capture Reference name if that is 
                 not specified. Such a reference name has to be 
                 defined for the same pins in a pattern of the active 
                 PatternSetup\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ CaptureRef }
         @emptycell
         @cell{ A Capture Reference identifier. A Capture Reference name 
                 has to be defined for the same pins in a pattern of 
                 the active PatternSetup\, otherwise the driver will fault. }
      @endrow
      @startrow
         @cell{ MaxWords }
         @cell{ DIGITAL_CAPTURE_SPEC }
         @cell{ The maximum number of words to accommodate. The actual 
                 number of words captured may be smaller. }
      @endrow
      @startrow
         @cell{ WordSize }
         @cell{#DIGITAL_CONSTR_CAPTURE_WORD_SIZE}
         @cell{ The number of bits in a word. }
      @endrow
      @startrow
         @cell{ WordOrientation }
         @emptycell
         @cell{ The device word orientation.
                 - #WORD_MSB_FIRST - Indicates that the device will send the MSB first.
                 - #WORD_LSB_FIRST - Indicates that the device will send the LSB first. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions

    - Data words may be 1-128 bits wide on FX digital.
    - Data words may be 4-128 bits wide on GX1<sub>x</sub> digital.
    - Data words may be 8-32 bits wide on DPIN96 digital.
    - The waveform definition cannot span multiple hardware types. When using capture on multiple hardware types, create a separate capture 
      definition for each type.
    - For DPIN96, up to four channels per half-board (i.e., channels 0-47 or 48-95) may be used for serial capture. Each channel must be
      assigned to a different site.
    - For more details, see <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Programming&topic=subsection_CaptureHdwRestrictions">Capture Hardware Restrictions</a>.

    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INSUFFICIENT_CRITICAL_MEMORY - An attempt is made to allocate memory, but there is not enough available.
    
    @par Examples
    
    @code
        DIGITAL.DefineSerialCapture (MyPins, "MyCapture", 1024, 8, WORD_MSB_FIRST);
    @endcode
    
    @par See Also
    - DefineParallelCapture() - Defines a parallel capture.
    - StartCapture() - Enables a capture.
    - WaitForCapture() - Waits for a capture to complete.
    - ReadCapture() - Retrieves the capture data.
    - ClearCapture() - Clears a specified capture.
    - GetCaptureInfo() - Returns capture information.
     
    */

    static void DefineSerialCapture (const PinML& Pins, const StringS& Name, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);
    /** See @ref DefineSerialCapture() */
    static void DefineSerialCapture (const PinML& Pins, const StringS& Name, const StringS& CaptureRef, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation);

    /**
    @par Synopsis
    
    - CaptureNames = DIGITAL.GetCaptureNames ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS1D  }
         @cell{ O }
         @cell{ An array of capture names }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description
    This statement returns the names of all defined captures. It can
    be used in conjunction with the GetCaptureInfo() statement to
    obtain capture information. The names are returned in an 
    indeterminate order.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An array of capture names. }
      @endrow
    @endtable
     
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
        StringS1D CaptureNames = DIGITAL.GetCaptureNames ();
    @endcode
    
    @par See Also
    - GetCaptureInfo() - Returns capture information.

    */

    static StringS1D GetCaptureNames ();

    /**
    @par Synopsis
    
    - Info = DIGITAL.GetCaptureInfo (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ DigitalCaptureInfoStruct }
         @cell{ O }
         @cell{ Capture information structure }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.GetCaptureInfo</tt> method is used to obtain information
    on a given capture.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid capture name. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A DigitalCaptureInfoStruct structure.
                 - DigitalCaptureType Type - The capture type 
                 (#DIGITAL_CAPTURE_PARALLEL or #DIGITAL_CAPTURE_SERIAL)
                 - PinML Pins - Pins for which the capture is defined.
                 - StringS CaptureRef - The name of the CaptureRef associated to a capture definition.
                 - UnsignedS MaxWords - The maximum number of words in the capture.
                 - UnsignedS WordSize - The number of bits in the capture word.
                 - WordOrientationS WordOrientation - The device word orientation 
                 (#WORD_MSB_FIRST or #WORD_LSB_FIRST). }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        StringS1D CapNames = DIGITAL.GetCaptureNames();
        for (int index = 0; index < CapNames.GetSize(); index++) {
            DigitalCaptureInfoStruct Info = DIGITAL.GetCaptureInfo(CapNames[index]);
            ...
        }
    @endcode
    
    @par See Also
    - GetCaptureNames() - Retrieves the names of existing captures.
    - DefineParallelCapture() - Defines a parallel capture.
    - DefineSerialCapture() - Defines a serial capture.
     
    */

    static DigitalCaptureInfoStruct GetCaptureInfo (const StringS& Name);

    /**
    @par Synopsis
    
    - DIGITAL.ClearCapture (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.ClearCapture</tt> method can be used to release the
    memory reserved for a given capture.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid capture name. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.ClearCapture ("MyCapture");
    @endcode
    
    @par See Also
    - DefineParallelCapture() - Defines a parallel capture.
    - DefineSerialCapture() - Defines a serial capture.

    */

    static void ClearCapture (const StringS& Name);

    /**
    @par Synopsis
    
    - DIGITAL.ClearAllCaptures ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    The <tt>DIGITAL.ClearAllCaptures</tt> method can be used to release
    the capture memory. 
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
        DIGITAL.ClearAllCaptures ();
    @endcode
    
    @par See Also
    - DefineParallelCapture() - Defines a parallel capture.
    - DefineSerialCapture() - Defines a serial capture.
    - ClearCapture() - Clears a specified capture.
     
    */

    static void ClearAllCaptures ();

    /**
    @par Synopsis
    
    - DIGITAL.StartCapture (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    - DIGITAL.StartCapture (Names);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS1D Names }
         @cell{ I }
         @cell{ An array of valid capture names }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable

    - DIGITAL.StartCapture (Name, Offset, MaxWords);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ A valid capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Offset }
         @cell{ I }
         @cell{ An offset in terms of words for each capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS1D MaxWords }
         @cell{ I }
         @cell{ The maximum number of words to acquire for each capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    - DIGITAL.StartCapture (Names, Offset, MaxWords);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS1D Names }
         @cell{ I }
         @cell{ An array of capture names }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Offset }
         @cell{ I }
         @cell{ An offset in terms of words for each capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS1D MaxWords }
         @cell{ I }
         @cell{ The maximum number of words to acquire for each capture }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    
    @par Description

    These statements enable a single capture or an array of captures to be acquired
    during a subsequent pattern execution. Only one capture for a given pin can be
    started at a time. Starting a new capture on a pin while there is a capture in progress will
    abort the current capture and start the new one. When starting an array of captures,
    the array identifies a set of different waveforms for different pins (not an array
    of different waveforms for the same pin(s)).

    The second statement allows the data to be positioned at an offset from the beginning 
    of the memory reserved for the capture and the length to be limited.

    All Captures required by a pattern have to be Started before the
    start of the pattern. If the end of the program is reached without a
    pattern burst execution, captures marked for Start are unmarked.
    Captures must be Started prior to each pattern burst in which they
    are to be used.

    Queued captures are not supported, i.e. if a capture is
    restarted, the previously acquired data for that capture is lost. However, multiple
    different captures can be acquired across multiple pattern burst and the results
    can be read after each burst.

    @note It is valid for a pattern to utilize capture instructions without starting a
    capture waveform. This allows for both capture and non-capture operations to be 
    defined / used within the same pattern (using different vectors / labels).
    Attempting to read capture data from a non started capture waveform will result in an error.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A valid capture name. If the Capture Reference 
                 associated with the capture upon definition is not valid 
                 for the active PatternSetup\, the driver will fault. }
      @endrow
      @startrow
         @cell{ Names }
         @emptycell
         @cell{ An array of valid capture names. If the Capture Reference 
                 associated with a capture upon definition is not valid 
                 for the active PatternSetup\, the driver will fault. }
      @endrow
      @startrow
         @cell{ Offset }
         @emptycell
         @cell{ An offset in terms of words from the beginning of the 
                 capture memory segment allocated by the 
                 DefineParallelCapture() or 
                 DefineSerialCapture() statement. 
                 Must be within the memory segment\, otherwise 
                 the driver will fault. Zero will be assumed 
                 if no offset is specified. }
      @endrow
      @startrow
         @cell{ MaxWords }
         @emptycell
         @cell{ The maximum number of words to capture. Must 
                 fit the capture memory segment as defined with 
                 the DefineParallelCapture() or 
                 DefineSerialCapture() statement\, 
                 otherwise the driver will fault. }
      @endrow
    @endtable
     
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    - For X-Series digital, only one serial capture can be started per pin card. It
      is possible to start multiple parallel captures on the FX1 instrument, but
      they have to be started with the same statement, they have to have the same
      maximum number of words, and the capture events in the pattern for all such
      captures have to be at the same vectors. 
    - On X-Series digital a serial and parallel capture can not be started together 
      on the same X-Series digital instrument.
    - For FX2 and FX-HS up to 4 simultaneous captures can be run
      simultaneously on a group of 128 consecutive pins (e.g. 0..127, 128..255, etc.)
    - For DPIN96-32/DPIN96-64 a single capture can be run on a group
      of 48 consecutive pins (e.g. 0..47, 48..95, etc.)
    - For more details, see <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Programming&topic=subsection_CaptureHdwRestrictions">Capture Hardware Restrictions</a>.
    
    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - An error will result if attempting to read data from a Capture that was not Started.
    - Attempting to Start more Captures than are defined for the pattern burst will cause an error when the burst is started.

    
    @par Example Using a Single Active Capture 
    @code
        DIGITAL.DefineSerialCapture (MyPin, "MyCapture", 1024, 8, WORD_MSB_FIRST);
        DIGITAL.StartCapture ("MyCapture");
        DIGITAL.ExecutePattern ("MyBurst");
        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("MyCapture");
        if (TimeoutStatus.AnyEqual (true)) {
            // The capture did not complete on one or more sites
            ...
        }
        else {
            UnsignedM1D MyCaptureData;
            DIGITAL.ReadCapture ("MyCapture", MyCaptureData, UTL_VOID);
            ...
        }
    @endcode
    
    @par Example Using Multiple Active Captures
    @code
        StringS1D MyCaptures (2);
        MyCaptures[0] = "MyCapture1";
        MyCaptures[1] = "MyCapture2";

        DIGITAL.DefineSerialCapture (MyPin1, "MyCapture1", 1024, 8, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (MyPin2, "MyCapture2", 1024, 8, WORD_MSB_FIRST);
        
        DIGITAL.StartCapture (MyCaptures);
        DIGITAL.ExecutePattern ("MyBurst");
        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("MyCapture1");
        TimeoutStatus |= DIGITAL.WaitForCapture ("MyCapture2");
        if (TimeoutStatus.AnyEqual (true)) {
            // The capture did not complete on one or more sites for either "MyPin1" or "MyPin2" or both
            ...
        }
        else {
            UnsignedM1D MyCaptureData1;
            UnsignedM1D MyCaptureData2;
            DIGITAL.ReadCapture ("MyCapture1", MyCaptureData1, UTL_VOID);
            DIGITAL.ReadCapture ("MyCapture2", MyCaptureData2, UTL_VOID);
            // Process MyCaptureData1 from MyPin1
            ...
            // Process MyCaptureData2 from MyPin2
            ...
        }
    @endcode
    
    @par See Also
    - DefineParallelCapture() - Defines a parallel capture.
    - DefineSerialCapture() - Defines a serial capture.
    - WaitForCapture() - Waits for a capture to complete.
    - ReadCapture() - Reads capture data.

    */

    static void StartCapture (const StringS& Name);
    /** See @ref StartCapture() */
    static void StartCapture (const StringS1D& Names);
    /** See @ref StartCapture() */
    static void StartCapture (const StringS& Name, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords);
    /** See @ref StartCapture() */
    static void StartCapture (const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords);

    /**
    @par Synopsis
    
    - TimeoutStatus = DIGITAL.WaitForCapture (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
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
         @cell{ * }
      @endrow
      @startrow
         @cell{ BoolM }
         @cell{ O }
         @cell{ True indicates a timeout }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
              
    The <tt>DIGITAL.WaitForCapture</tt> method can be used to obtain
    an indication if a capture has completed or timed out. Note that the capture
    might need extra time to complete after the end of the pattern due to pipe
    lines. The requested number of words is determined by the <i>MaxWord</i>
    setting in the <i>Define</i> or <i>Start</i> statement and if it's greater than
    the number of collected samples, a timeout will be reported. 

    In simulation, the method returns immediately.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ The name of a capture }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A multi-site timeout status. True indicates a timeout. }
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    No errors apply.
    
    @par Examples
    @code
        DIGITAL.DefineSerialCapture (MyPins, "MyCapture", 1024, 8, WORD_MSB_FIRST);
        DIGITAL.StartCapture ("MyCapture");
        DIGITAL.ExecutePattern ("MyBurst");
        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("MyCapture");
        if (TimeoutStatus.AnyEqual(true)) {
            // The capture did not complete on one site at least.
            ...
        }
    @endcode
    
    @par See Also
    - StartCapture() - Enables a capture.
    - SetTimeout() - Defines the timeout.

    */

    static BoolM WaitForCapture (const StringS& Name);

    /**
    @par Synopsis
    
    - DIGITAL.ReadCapture (Name, Data, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ UnsignedM1D Data }
         @cell{ O }
         @cell{ Capture data }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ UnsignedM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    - DIGITAL.ReadCapture (Name, Offset, WordCount, Data, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM Offset }
         @cell{ I }
         @cell{ An offset in terms of words }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedS WordCount }
         @cell{ I }
         @cell{ The number of words to read }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D Data }
         @cell{ O }
         @cell{ Capture data }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
     
    
    @par Description

    These statements read the capture data from hardware. Each capture word is returned in
    consecutive Unsigned (32bit) elements of the capture data array. If the capture WordSize
    is wider than 32 bits, multiple consecutive Unsigned (32bit) elements of the capture
    data array will be used for a single capture word; ordered starting with the least 
    significant one. Each capture word is padded with zeroes for bits that are not read from
    hardware.

    The number of capture words the first statement returns is equal
    to the <i>MaxWords</i> setting for the capture. The second statement allows for
    a partial read to start at an offset from the beginning of the memory allocated
    for the capture. 

    If the capture has been started with no offset and is being
    read with no offset, it is padded after the valid capture words up to
    the requested length with capture words containing the invalid integer value right-aligned
    (see the SetInvalidIntegerValue() statement).

    If a capture is started or read with an offset, no padding with
    the invalid value will be performed. In that case the user should read the
    exact number of points taken (see the ReadCaptureWordCount()
    routine), or be aware that there may be garbage in the capture memory or results
    from a previous test.

    Data capture can be read while the pattern subsystem is busy provided the ReadCapture CPU operation occurs while
    the pattern is not sending additional capture data to the capture memory (via the "NEXT" pattern instruction).
    Violating this rule will result in a capture memory corruption. The system does not support capturing data and
    offloading captured data at the same time. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @emptycell
         @cell{ A valid capture name }
      @endrow
      @startrow
         @cell{ Offset }
         @emptycell
         @cell{ An offset in terms of words from the beginning 
                 of the capture memory segment allocated by the 
                 DefineParallelCapture() or 
                 DefineSerialCapture() statement. 
                 Must be within the memory segment\, otherwise 
                 the driver will fault. Zero will be assumed 
                 if no offset is specified. }
      @endrow
      @startrow
         @cell{ WordCount }
         @emptycell
         @cell{ The number of words to read. Must fit the capture 
                 memory segment as defined with the 
                 DefineParallelCapture() or 
                 DefineSerialCapture() statement. 
                 Otherwise the driver will fault. The remaining 
                 data up to the end of the capture memory segment 
                 will be read if a word count is not specified.  }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @emptycell
         @cell{ A simulated value. In simulator mode this value 
                 is returned back as a measurement result if it's 
                 not overridden by an active simulator database. 
                 If UTL_VOID is passed\, the instrument drivers 
                 will be called to produce a simulated result 
                 (typically zero). }
      @endrow
      @startrow
         @cell{ Data }
         @emptycell
         @cell{ A multi-site array of capture words }
      @endrow
    @endtable
     
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.

    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API.
    
    @par Restrictions
    - For GX1<sub>x</sub> the "Offset" parameter must have the same values across all sites.
    - For MP1<sub>x</sub> the pattern must not be running when the ReadCapture is performed.
    - For DPIN96 on Diamond<sub>x</sub>, ReadCapture() may error when reading capture data from 10 or more boards.
    - For X-series digital instruments do not support reading partial capture data while the
      pattern is busy. 
    - For more details, see <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Programming&topic=subsection_CaptureHdwRestrictions">Capture Hardware Restrictions</a>.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.DefineSerialCapture (MyPins, "MyCapture", 1024, 8, WORD_MSB_FIRST);
        DIGITAL.StartCapture ("MyCapture");
        DIGITAL.ExecutePattern ("MyBurst");
        UnsignedM1D MyCaptureData;
        DIGITAL.ReadCapture ("MyCapture", MyCaptureData, MySimulatedCapture);
    @endcode
    
    @par See Also
    - DefineParallelCapture() - Defines a parallel capture.
    - DefineSerialCapture() - Defines a serial capture.
    - WaitForCapture() - Waits for a capture to complete.
    - ReadCaptureWordCount() - Retrieves the number of captured words.
    - SetTimeout() - Defines the timeout.

    */

    static void ReadCapture (const StringS& Name, UnsignedM1D &Data, const UnsignedM1D& SimulatedValue);
    /** See @ref ReadCapture() */
    static void ReadCapture (const StringS& Name, const UnsignedM& Offset, const UnsignedS& WordCount, UnsignedM1D &Data, const UnsignedM1D& SimulatedValue);

    /**
    @par Synopsis
    
    - DIGITAL.ReadCaptureWordCount(Name, Count, SimulatedValue);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Capture name }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ UnsignedM Count }
         @cell{ O }
         @cell{ The number of capture words collected }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ UnsignedM SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description

    This statement waits for the specified capture to finish or time
    out and returns the number of words collected. It can be used in conjunction
    with the ReadCapture() statement when the capture length is not
    deterministic.
              
    @note
    On FX digital hardware only, in the case when the number of words
    captured by the pattern burst (via the NEXT instruction) is less than
    the word count programmed via the DefineSerialCapture() or
    DefineParallelCapture() APIs, the hardware can only return a number
    with a resolution of modulo 4. There are no issues related to reading
    back the actual captured data.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid capture name }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ A simulated capture. In simulator mode this 
                 value is returned back as a measurement 
                 result if it's not overridden by an active 
                 simulator database. If UTL_VOID is passed\, 
                 the instrument drivers will be called to 
                 produce a simulated result (typically zero). }
      @endrow
      @startrow
         @cell{ Count }
         @cell{ A multi-site value representing the captured words per site }
      @endrow
    @endtable
     
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.

    @note This API may fail to work correctly if it is executed after
    stopping at a breakpoint where the user ran either the
    PatternDebugTool or the CaptureTool. These tools use the ExecutePattern()
    API.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.DefineSerialCapture (MyPins, "MyCapture", 1024, 8, WORD_MSB_FIRST);
        DIGITAL.StartCapture ("MyCapture");
        DIGITAL.ExecutePattern ("MyBurst");
        UnsignedM1D MyCaptureData;
        DIGITAL.ReadCapture ("MyCapture", MyCaptureData, MySimCapture);
        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount ("MyCapture", WordCount, 100);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            for (int word = 0; word < WordCount[*siter]; word++) {
                // Process the current point:
                wd = MyCaptureData[*siter][word];
                ... 
           }
        }
    @endcode
    
    @par See Also
    - WaitForCapture() - Waits for a capture to complete.
    - ReadCapture() - Reads capture data.
    - SetTimeout() - Defines the timeout.

    */

    static void ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue);

    /** @} */

    /** @defgroup DIGITAL_Sync Synchronization of Instruments
    @{
    @ingroup DIGITALAPIs
            
    The Digital instrument can participate in the synchronization of
    instruments both as a driver and a receiver. The synchronization is performed
    through events on a trigger bus. For the X-series this is the Sync Bus.

    Only the X-series digital options can receive trigger events.
    For FX1 the events come from the System Sync Bus and for FX-HV from the local
    Sync Bus for the given crate. Trigger bus lines can be connected to drive
    digital flags and thus control the pattern execution (see the pattern language
    manual for details on flag conditions).

    The digital instrument can be connected to drive trigger bus
    lines and produce trigger events through micro-instructions (see the pattern
    language manual for details on these micro-instructions). The trigger events on
    each trigger line have to be clocked by clock events at a corresponding clock
    line in order to be propagated through the bus. The digital instrument provides
    a programmable clock (A0) for clocking trigger events originating from the
    pattern. 

    The Sync Reference concept provides a portable solution for
    handling of trigger paths. The corresponding GUI panel allows the user to
    define Sync References, which get resolved by the system to trigger
    resources for the given platform (global and local Sync Bus lines for the
    X-series). A Sync Reference setup object can be
    added as an entry object for the test, which will make the system allocate
    trigger resources and connect them to establish a trigger path. 

    While the Sync Reference setup object defines the path between, it's the
    user's responsibility to connect both the source drivers and the destination
    receivers.

    There are two types for Sync References - pattern-controlled and
    pin-controlled. 

    The trigger signals for pattern-controlled Sync References are driven from
    pattern memory.

    Pin-controlled Sync References can be driven by any other trigger and clock
    source - AWG, digital pin, dedicated pins at the DUT site. A system clock is
    selected by default.

    All instruments that support triggers can be connected to Sync
    References by name in which the corresponding driver obtains from the system
    the information about the physical trigger path and connects the instrument to
    drive it or receive from it.

    */


    // 14. DIGITAL SYNCHRONIZATION OF INSTRUMENTS
    /**
    @par Synopsis
    
    - DIGITAL.ConnectSyncRefs (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Valid PatternBurst or Pattern object name that is referenced in the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    @par Description

    This statement connects digital resources to drive all pattern-controlled
    Sync References required by the specified PatternBurst. 
              
    @note DisconnectSyncRefs() must be called before running a different PatternBurst.
              
    For the X-series both the clock and trigger paths for a Sync Bus
    line are connected to digital resources. The trigger is driven by
    pattern memory. The clock period is specified through the A0 clock frequency.
    
    DPIN96 can support pin-based or pattern based triggers, but not both
    at once. If ConnectSyncRefs() is called and it uses a DPIN96 pin then
    an error will be generated if ConnectSyncRefTrigger() is called and
    it also uses a DPIN96 pin. 
    
    MP1<sub>x</sub> supports pattern-based SyncRefs but not pin-based.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid PatternBurst or Pattern object name. 
                 If the variable is invalid or if the PatternBurst 
                 is not part of the active PatternSetup this 
                 method will error. }
      @endrow
    @endtable
    
    @par Context
    This method must be called within the scope of an active
    PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.    
    - DisconnectSyncRefs() must be called before running a different PatternBurst. An error is issued if any of 
      the following are run on a different PatternBurst without first disconnecting:
        - ConnectSyncRefs()
        - TestPattern()
        - StartPattern()
        - ExecutePattern()
        - CaptureFailCycles()
        - CaptureAllCycles() 

    
    @par Examples

    @code
        // A triggered VI measure of 100 samples delayed by 10usec:
        DIGITAL.ConnectSyncRefs ("MyBurst");
        VI.ConnectMeasureTrigger (MyPins, VI_TRIGGER_START, "MySyncRef");
        VI.ClearMeasurements (MyPins);
        VI.StartMeasure (MyPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5V, 100, 10us, VI_TRIGGER_START);
        DIGITAL.ExecutePattern ("MyBurst");
        FloatM1D Result;
        VI.ReadMeasureAverage (MyPins, Result, 3.2V); 
        DIGITAL.DisconnectSyncRefs();
    @endcode
    
    @par See Also
    - DisconnectSyncRefs() - Disconnects the digital sources from all Sync References.
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a pin-based Sync Reference.
    - GetSyncRefPinInfo() - Returns information about the driving end of a Sync Reference.
     
    */

    static void ConnectSyncRefs (const StringS& Name);

    /**
    @par Synopsis

    - SyncRefs = DIGITAL.GetSyncRefs (Name);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Valid PatternBurst or Pattern object name that is referenced in the active PatternSetup object }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @emptycell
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
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ StringS1D  }
         @cell{ I }
         @cell{ An array of Sync References for the given Burst }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    @par Description
    This statement returns the names of pattern-controlled Sync
    References valid for the specified PatternBurst. The
    connection status of a Sync Reference can be obtained with the GetSyncRefPinInfo()
    statement.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ A valid PatternBurst object name or Pattern Object name. 
                 If the variable is invalid or if the Pattern or
                 PatternBurst is not part of the active PatternSetup 
                 this method will error. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A string array with the names of valid 
                 pattern-controlled Sync References for the given Burst. }
      @endrow
    @endtable
    
    @par Context
    This method must be called within the scope of an active
    PatternSetup object.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper PatternSetup object is in scope.
    
    @par Examples
    @code
        StringS1D SyncRefs = DIGITAL.GetSyncRefs ("MyBurst");
        DigitalSyncRefInfoStruct Info;
        for (int i = 0; i < SyncRefs.GetSize(); i++) {
            Info = DIGITAL.GetSyncRefPinInfo(SyncRefs[i]);
            if (!Info.TriggerPin.Valid()) {
                // The Sync Reference trigger pin is not set
                ...
            }
        }
    @endcode
    
    @par See Also
    - GetSyncRefPinInfo() - Returns information about the driving end of a Sync Reference.
            
    */

    static StringS1D GetSyncRefs (const StringS& Name);

    /**
    @par Synopsis
    
    - DIGITAL.ConnectSyncRefTrigger (SyncRef, Pin, CmpPath, EdgeType, TriggerMode);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ A valid Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ PinM Pin }
         @cell{ I }
         @cell{ A valid digital pin }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCmpPathS CmpPath }
         @cell{ I }
         @stackcell2{ #DIGITAL_CMP_VOL, #DIGITAL_CMP_VOH }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ ,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ EdgeTypeS EdgeType }
         @cell{ I }
         @stackcell2{ #EDGE_RISING, #EDGE_FALLING }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X, }
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @stackcell2{ X,X}
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalTriggerModeS TriggerMode }
         @cell{ I }
         @stackcell3{ #DIGITAL_TRIGGER_EDGE, #DIGITAL_TRIGGER_PULSE, #DIGITAL_TRIGGER_LATCH }
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{ X,X,X}
         @stackcell3{  ,X, }
         @stackcell3{  ,X, }
         @emptycell
         @emptycell
         @stackcell3{  ,X, }
         @emptycell
      @endrow
    @endtable     
    
    @par Description

    This statement connects a digital pin to drive the trigger line of a
    pin-controlled Sync Reference. The driver will fault if an attempt
    is made to use this with a pattern-controlled Sync Reference. It is
    possible for the same pin to be used to drive the trigger lines of
    multiple Sync References. 
              
    On most X-Series instruments, the clock
    line of the Sync Reference has to be driven as well for trigger
    events to be recognized. This statement selects a default 33MHz
    system clock for X-Series. If using #DIGITAL_TRIGGER_PULSE
    TriggerMode on X-Series, a user clock must be supplied with a call
    to the ConnectSyncRefClock() statement.

    DPIN96 can support pin-based or pattern based triggers, but not both
    at once. If ConnectSyncRefTrigger() is called and it uses a
    DPIN96 pin then an error will be generated if ConnectSyncRefs()
    is called and it also uses a DPIN96 pin.
    For DPIN96, only single active pin-based trigger connection per instrument
    (group of 96 resources) is supported.

    For GX1<sub>x</sub>, pin based trigger references use the TMU sampling path for 
    generating the trigger, and doing so takes over the fail path. So while the pin
    based SyncRef is connected, that pin is masked from receiving any functional fails.
    The DisconnectSyncRefs() will remove the pin from TMU sampling mode and revert
    back to the functional pass/fail path. 

    For GX1<sub>x</sub> and PD3<sub>x</sub>, only single active pin-based trigger connection per hardware segment
    (group of 64 resources for GX1<sub>x</sub>) (group of 80 resources for PD3<sub>x</sub>) is supported.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SyncRef }
         @emptycell
         @cell{ A string representing a pin-controlled Sync Reference. 
                 See the digital programming tools for details on the Sync Reference setup. }
      @endrow
      @startrow
         @cell{ Pin }
         @emptycell
         @cell{ Digital pin to connect to. The Pin must be the same as the SyncRef source pin. }
      @endrow
      @startrow
         @cell{ CmpPath }
         @cell{ #DIGITAL_CMP_PATH }
         @cell{ A comparator path.              
                 - #DIGITAL_CMP_VOL - Indicates that the Vol comparator 
                 output will be used to drive the Sync Bus trigger line.              
                 - #DIGITAL_CMP_VOH - Indicates that the Voh comparator 
                 output will be used to drive the Sync Bus trigger line. }
      @endrow
      @startrow
         @cell{ EdgeType }
         @cell{ #EDGE_TYPE }
         @cell{ Edge polarity.
                 - #EDGE_RISING - Indicates that the rising edge will be used as a trigger event.
                 - #EDGE_FALLING - Indicates that the falling edge will be used as a trigger event. }
      @endrow
      @startrow
         @cell{ TriggerMode }
         @cell{ #DIGITAL_TRIGGER_MODE }
         @cell{ Trigger mode.              
                 - #DIGITAL_TRIGGER_EDGE - Indicates that the specified 
                 edges of the input signal will be regarded as trigger 
                 events\, but the actual trigger pulse will be produced 
                 internally with a fixed duration (30nsec). This will 
                 result into missing trigger events if they come at 
                 a higher rate. This mode is useful if the input signal 
                 has pulses that are too narrow to be recognized otherwise.
                 The setting of ConnectSyncRefClock() is ignored.
                 - #DIGITAL_TRIGGER_PULSE - Indicates that the input signal 
                 will be brought on the Sync Bus unchanged and if the 
                 trigger pulse is narrower than the bus specification\, 
                 it may not be recognized. The setting of ConnectSyncRefClock()
                 is required for X-Series and must use the same SyncRef.
                 - #DIGITAL_TRIGGER_LATCH - Indicates that a trigger 
                 pulse with a fixed duration (30nsec) will be produced 
                 upon the first edge of the input signal with the 
                 specified polarity and all further edges will be 
                 ignored until the latch is cleared with the 
                 ClearSyncRefTriggerLatch() statement. 
                 The setting of ConnectSyncRefClock() is ignored. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    
    @code
        DIGITAL.ConnectSyncRefTrigger ("MySyncRef", MyTriggerPin, 
                   DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH); 
    @endcode
    
    @par See Also
    - DisconnectSyncRef()- Disconnects a Sync Reference from the digital instrument.
    - ConnectSyncRefClock() - Connects a source for the clock line of a Sync Reference for use with #DIGITAL_TRIGGER_PULSE.
    - ClearSyncRefTriggerLatch() - Clears the trigger latch.
    - GetSyncRefs() - Returns the names of all Sync References in the context.
    - GetSyncRefPinInfo() - Returns information about the driving pins of a Sync Reference.
    - ConnectSyncRefs() - Connects digital resources to drive pattern-controlled Sync References.
            
     
    */

    static void ConnectSyncRefTrigger (const StringS& SyncRef, const PinM& Pin, const DigitalCmpPathS& CmpPath, const EdgeTypeS& EdgeType, const DigitalTriggerModeS& TriggerMode);

    /**
    @par Synopsis
    
    - DIGITAL.ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ A valid Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ PinM Pin }
         @cell{ I }
         @cell{ A valid digital pin }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ DigitalCmpPathS CmpPath }
         @cell{ I }
         @stackcell2{ #DIGITAL_CMP_VOL, #DIGITAL_CMP_VOH }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ EdgeTypeS EdgeType }
         @cell{ I }
         @stackcell2{ #EDGE_RISING, #EDGE_FALLING }
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @stackcell2{ X,X}
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable
    
    @par Description
    
    This statement connects an FX digital pin to drive the clock line of a
    pin-controlled Sync Reference. The driver will fault if an attempt
    is made to do that with a pattern-controlled Sync Reference. This
    statement is used if ConnectSyncRefTrigger() uses
    #DIGITAL_TRIGGER_PULSE. It is ignored if ConnectSyncRefTrigger()
    uses #DIGITAL_TRIGGER_LATCH or #DIGITAL_TRIGGER_EDGE.
    ConnectSyncRefClock() and ConnectSyncRefTrigger() must use the same
    SyncRef.
    
    Specific timing relationships between the clock and trigger signals 
    must be met.
    <!--, see 
   <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=FX&topic=subsection_TMBD3Timing">TMBD3 to SyncBus Timing Relationships</a>
    -->
    
    Note that although the software does not prevent the use of the
    same pin as both clock and trigger, using the same pin violates the
    setup time requirements. This means the clocks would appear on the
    bus but likely not the trigger. This may be OK in cases where only
    the clocks are used.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SyncRef }
         @emptycell
         @cell{ A string representing a pin-controlled Sync Reference. 
                 See the digital programming tools for details on the Sync Reference setup. }
      @endrow
      @startrow
         @cell{ Pin }
         @emptycell
         @cell{ Digital pin to connect to. The Pin must be in the same crate as the Syncref source pin. }
      @endrow
      @startrow
         @cell{ CmpPath }
         @cell{ #DIGITAL_CMP_PATH }
         @cell{ A comparator path.              
                 - #DIGITAL_CMP_VOL - Indicates that the Vol comparator 
                 output will be used to drive the Sync Bus clock line.              
                 - #DIGITAL_CMP_VOH - Indicates that the Voh comparator 
                 output will be used to drive the Sync Bus clock line. }
      @endrow
      @startrow
         @cell{ EdgeType }
         @cell{ #EDGE_TYPE }
         @cell{ Edge polarity.
                 - #EDGE_RISING - Indicates that the 
                 rising edge will be used as a clock event.
                 - #EDGE_FALLING - Indicates that the falling 
                 edge will be used as a clock event. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.ConnectSyncRefTrigger ("MySyncRef", MyTriggerPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_EDGE); 
        DIGITAL.ConnectSyncRefClock ("MySyncRef", MyClockPin, DIGITAL_CMP_VOH, EDGE_RISING);
    @endcode
    
    @par See Also
    - DisconnectSyncRef() - Disconnects a Sync Reference from the digital instrument.
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a Sync Reference.
    - GetSyncRefs() - Returns the names of all Sync References in the context.
    - GetSyncRefPinInfo() - Returns information about the driving end of a Sync Reference.
     
    */

    static void ConnectSyncRefClock (const StringS& SyncRef, const PinM& Pin, const DigitalCmpPathS& CmpPath, const EdgeTypeS& EdgeType);

    /**
    @par Synopsis
    
    - DIGITAL.DisconnectSyncRefs ();

    @starttable
      @startrow
         @header{  }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ Supported: }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set

    @par Description

    This statement disconnects the digital sources from both the
    clock and trigger lines of all pattern- and pin-controlled Sync References.
    
    This statement is required in the case that a PatternBurst has had
    SyncRefs connected using ConnectSyncRefs(), before executing a
    different PatternBurst.

    For GX1<sub>x</sub> and PD3<sub>x</sub>, pin based trigger references use the TMU
    sampling path for generating the trigger, and doing so takes over
    the fail path. So while the pin based SyncRef is connected, that pin
    is masked from receiving any functional fails. DisconnectSyncRefs or
    DisconnectSyncRef() will remove the pin from TMU sampling mode and
    revert back to the functional pass/fail path. 
    
    @note The DisconnectSyncRefs can cause trigger signals to appear on
    the trigger hardware. Users are advised to disconnect the SyncRefs
    only after the measurement or activity on the listening triggered
    instruments is complete.


    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None
    
    @par Examples
    @code
        DIGITAL.DisconnectSyncRefs ();
    @endcode
    
    @par See Also
    - ConnectSyncRefs() - Connects digital resources to drive pattern-controlled Sync References.
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a pin-based Sync Reference.
    - GetSyncRefPinInfo() - Returns information about the driving end of a Sync Reference.
     
    */

    static void DisconnectSyncRefs ();

    /**
    @par Synopsis
    
    - DIGITAL.DisconnectSyncRef(SyncRef);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ A valid Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description
              
    This statement disconnects both the trigger and clock lines for
    a given Sync Reference from digital sources, if connected previously. It is
    only valid for pin-controlled Sync References. 

    MP1<sub>x</sub> supports pattern-based SyncRefs but not pin-based.

    For GX1<sub>x</sub> and PD3<sub>x</sub>, pin based trigger references use the TMU
    sampling path for generating the trigger, and doing so takes over
    the fail path. So while the pin based SyncRef is connected, that pin
    is masked from receiving any functional fails. DisconnectSyncRef or
    DisconnectSyncRefs() will remove the pin from TMU sampling mode and
    revert back to the functional pass/fail path. 

    @note The DisconnectSyncRef can cause trigger signals to appear on
    the trigger hardware. Users are advised to disconnect the SyncRefs
    only after the measurement or activity on the listening triggered
    instruments is complete.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SyncRef }
         @cell{ A string representing a Pin source type Sync Reference. 
                 See the digital programming tools for 
                 details on the Sync Reference setup. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    The API cannot be used with Pattern source type SyncRefs.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.DisconnectSyncRef ("MySyncRef"); 
    @endcode
    
    @par See Also
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a pin-based Sync Reference.
    - ConnectSyncRefClock() - Connects a source for the clock line of a Sync Reference.
    - DisconnectSyncRefs() - Disconnects the digital sources from all SyncRefs
    - GetSyncRefPinInfo() - Returns information about the driving end of a Sync Reference.
     
    */

    static void DisconnectSyncRef (const StringS& SyncRef);

    /**
    @par Synopsis
    
    - Info = DIGITAL.GetSyncRefPinInfo(SyncRef);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ A Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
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
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ DigitalSyncRefInfoStruct }
         @cell{ O }
         @cell{ Sync Reference drive pins information }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ * }
         @emptycell
         @cell{ X }
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    This statement returns a structure describing the driving end
    for a pin-controlled Sync Reference driven by digital pins. The return value
    will be invalid if the specified Sync Reference is not driven by digital pins
    at the given moment. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SyncRef }
         @cell{ A string representing a Sync Reference.  }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A structure describing the Sync Reference driver.
                 - PinM TriggerPin - Indicates the pin driving the 
                 trigger line. May be invalid if only the clock line is driven.
                 - DigitalCmpPathS TriggerCmpPath - A comparator 
                 path for the trigger pin. May be invalid if only the clock line is driven.           
                    - #DIGITAL_CMP_VOL - Indicates that the Vol 
                    comparator output is used to drive the Sync Bus trigger line.
                    - #DIGITAL_CMP_VOH - Indicates that the Voh 
                    comparator output is used to drive the Sync Bus trigger line.
                 - EdgeTypeS TriggerEdgeType - Trigger edge polarity. 
                 May be invalid if only the clock line is driven.
                    - #EDGE_RISING - Indicates that the rising edge is used as a trigger event.
                    - #EDGE_FALLING - Indicates that the falling edge is used as a trigger event.
                 - DigitalTriggerModeS TriggerMode - Trigger mode.
                    - #DIGITAL_TRIGGER_EDGE - Indicates that the 
                    specified edges of the input signal will be 
                    regarded as trigger events\, but the actual 
                    trigger pulse will be produced internally with 
                    a fixed duration (30nsec). This will result in 
                    missing trigger events if they come at a higher 
                    rate. This mode is useful if the input signal has 
                    pulses that are too narrow to be recognized otherwise.
                    - #DIGITAL_TRIGGER_PULSE - Indicates that the input signal 
                    will be brought onto the Sync Bus unchanged. If the 
                    trigger pulse is narrower than the bus specification\, 
                    it may not be recognized.
                    - #DIGITAL_TRIGGER_LATCH - Indicates that a trigger pulse 
                    with a fixed duration (30nsec) will be produced upon the 
                    first edge of the input signal with the specified polarity 
                    and all further edges will be ignored until the latch is 
                    cleared with the ClearSyncRefTriggerLatch() 
                    statement.
                 - PinM ClockPin - Indicates the pin driving the clock line. 
                 May be invalid if the default clock is selected.
                    - DigitalCmpPathS ClockCmpPath - A comparator path for 
                    the clock pin. May be invalid if the default clock is selected.
                    - #DIGITAL_CMP_VOL - Indicates that the Vol comparator 
                    output is used to drive the Sync Bus clock line.
                    - #DIGITAL_CMP_VOH - Indicates that the Voh comparator 
                    output is used to drive the Sync Bus clock line.
                 - EdgeTypeS ClockEdgeType - Clock edge polarity. May be 
                 invalid if the default clock is selected.
                    - #EDGE_RISING - Indicates that the rising edge is used as a clock event.
                    - #EDGE_FALLING - Indicates that the falling edge is used as a clock event. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    None.
    
    @par Examples
    @code
        DigitalSyncRefInfoStruct
        SyncRefInfo = DIGITAL.GetSyncRefPinInfo ("MySyncref"); 
        if (!SyncRefInfo.TriggerPin.Valid()) {
            // The Sync Reference is not connected to digital pins.
        }
    @endcode
    
    @par See Also
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a Sync Reference.
    - ConnectSyncRefClock() - Connects a source for the clock line of a Sync Reference.
    */

    static DigitalSyncRefInfoStruct GetSyncRefPinInfo (const StringS& SyncRef);
             

    /**
    @par Synopsis
    
    - DIGITAL.ClearSyncRefTriggerLatch(SyncRef);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ A valid Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    
    This statement clears the trigger latch for a pin-controlled
    Sync Reference, which allows a new trigger event to be recognized. It is
    applicable if the Sync Reference is driven by a digital pin and the trigger
    mode is #DIGITAL_TRIGGER_LATCH. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SyncRef }
         @cell{ A string representing a pin-controlled Sync Reference. 
                 See the digital programming tools for details on the Sync Reference setup. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.ClearSyncRefTriggerLatch ("MySyncRef"); 
    @endcode
    
    @par See Also
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a Sync Reference.
     
    */

    static void ClearSyncRefTriggerLatch (const StringS& SyncRef);

    /**
    @par Synopsis
    
    - DIGITAL.ConnectFlag (Flag, SyncRef);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @cell{ #DIGITAL_FLAG_GF }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ I }
         @cell{ A Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    This statement connects a Sync Reference to drive a digital flag.
    This feature can be used to control the pattern execution by external signal or
    analog instruments (e.g. AWG). If the flag has been previously connected to
    another Sync Reference, the last connection will prevail.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.              
                 - #DIGITAL_FLAG_GF - Indicates the global flag for FX1. The 
                 pattern needs to be in a tight loop\, because a very short 
                 pulse is generated on the GF line upon a Sync Bus trigger event.}
      @endrow
      @startrow
         @cell{ SyncRef }
         @emptycell
         @cell{ A string representing a Sync Reference. See the digital 
                 programming tools for details on the Sync Reference setup. }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.ConnectFlag (DIGITAL_FLAG_GF, "MySyncRef");
    @endcode
    
    @par See Also
    - DisconnectFlag() - Disconnects a digital flag from a Sync Reference.
     
    */

    static void ConnectFlag (const DigitalFlagS& Flag, const StringS& SyncRef);

    /**
    @par Synopsis
    
    - DIGITAL.DisconnectFlag(Flag);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @cell{ #DIGITAL_FLAG_GF }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
     
    
    @par Description
    This statement disconnects a digital flag from a Sync Reference
    if connected previously.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.              
                 - #DIGITAL_FLAG_GF - Indicates the global flag for X-Series  }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        DIGITAL.DisconnectFlag (DIGITAL_FLAG_GF);
    @endcode
    
    @par See Also
    - ConnectFlag() - Connects a digital flag to be driven by a Sync Reference.
    */

    static void DisconnectFlag (const DigitalFlagS& Flag);

    /**
    @par Synopsis
    
    - SyncRef = DIGITAL.GetFlagSyncRef(Flag);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ DigitalFlagS Flag }
         @cell{ I }
         @cell{ #DIGITAL_FLAG_GF }
         @cell{ X }
         @cell{ X }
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
      @endrow
      @startrow
         @cell{ StringS SyncRef }
         @cell{ O }
         @cell{ A Sync Reference }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ * }
      @endrow
    @endtable * - Not supported, but no fault will be set
    
    @par Description
    This statement returns the name of a pin- or pattern-controlled
    Sync Reference that drives the specified flag or an invalid value if the flag
    has not been connected to receive from a Sync Reference. 

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #DIGITAL_FLAG }
         @cell{ A digital flag.              
                 - #DIGITAL_FLAG_GF - Indicates the global flag for X-Series. }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @cell{ A string representing a Sync Reference. An invalid value 
                 indicates that the specified resource is not connected to a Sync Reference. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid.
    
    @par Examples
    @code
        StringS SyncRef = DIGITAL.GetFlagSyncRef (DIGITAL_FLAG_GF); 
        if (!SyncRef.Valid()) {
            // The global flag is not connected to a Sync Reference
        }
    @endcode
    
    @par See Also
    - ConnectSyncRefTrigger() - Connects a digital pin to drive a Sync Reference.
    - ConnectSyncRefClock() - Connects a source for the clock line of a Sync Reference.
    - ConnectFlag() - Connects a digital flag to be driven by a Sync Reference.
    */

    static StringS GetFlagSyncRef (const DigitalFlagS& Flag);

    /** @} */

    /** @defgroup DIGITAL_Misc Miscellaneous
    @{
    @ingroup DIGITALAPIs
    */


    // 15. DIGITAL MISCELLANEOUS
    /**
    @par Synopsis
    
    - DIGITAL.SetTimeout (Timeout);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ FloatS Timeout }
         @cell{ I }
         @cell{ Timeout value }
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
    The <tt>DIGITAL.SetTimeout</tt> is used to program the pattern
    burst timeout. The timeout takes effect where the program execution waits for a
    pattern to finish or switch to keep-alive mode. If the specified time is
    exceeded, the pattern will be aborted. The default timeout value is 600sec.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Timeout }
         @cell{ DIGITAL_TIMEOUT_SPEC }
         @cell{ A non-negative value representing the burst 
                 timeout in seconds. Passing a zero will disable the timeout\, 
                 which will result into an endless loop if the burst cannot 
                 finish for some reason. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    
    @par Examples
    @code
        DIGITAL.SetTimeout(10ms);
    @endcode
    
    @par See Also
    - ExecutePattern() - Execute pattern without return result.
    - StartPattern() - Start a pattern execution.
    - TestPattern() - Execute pattern with return result.
    - WaitForPatternResult() - Waits for a pattern burst to finish or time out.
    - GetTimeout() - Retrieve the burst timeout setting.
    - Initialize() - Sets the digital defaults.
     
    */

    static void SetTimeout (const FloatS& Timeout);

    /**
    @par Synopsis
    
    - Timeout = DIGITAL.GetTimeout ();

    @starttable
      @startrow
         @header{ Return }
         @header{ In/Out }
         @header{ Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ FloatS }
         @cell{ O }
         @cell{ A non-negative floating point value }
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
    The <tt>DIGITAL.GetTimeout</tt> routine returns the pattern burst
    timeout setting. The timeout takes effect where the program execution waits for
    a pattern to finish or switch to keep-alive mode. If the specified time is
    exceeded, the pattern will be aborted. The default timeout value is 600sec.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ DIGITAL_TIMEOUT_SPEC }
         @cell{ A non-negative value representing the burst 
                 timeout in seconds. A zero indicates that the 
                 timeout is disabled\, which will result into an 
                 endless loop if the burst cannot finish for some reason. }
      @endrow
    @endtable
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    No errors apply.
    
    @par Examples
    @code
        FloatS Timeout = DIGITAL.GetTimeout();
    @endcode
    
    @par See Also
    - ExecutePattern() - Execute pattern without return result.
    - StartPattern() - Start a pattern execution.
    - TestPattern() - Execute pattern with return result.
    - SetTimeout() - Set the burst timeout.
    
    */

    static FloatS GetTimeout ();

    /**
    @par Synopsis
    
    - DIGITAL.SetInvalidFloatValue (Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ FloatS Value }
         @cell{ I }
         @cell{ Invalid floating-point value }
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
    This statement defines a value to be passed back
    when reading floating-point results in the case of a timeout or
    unsuccessful operation in general. The default value is
    2<sup>33</sup>.  The Initialize() statement reinstates the
    default.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Value }
         @cell{ An invalid result value  }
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
        DIGITAL.SetInvalidFloatValue ( -9999);
    @endcode
    
    @par See Also
    - Initialize() - Sets the digital defaults.
    */

    static void SetInvalidFloatValue (const FloatS& Value);

    /**
    @par Synopsis
    
    - Value = DIGITAL.GetInvalidFloatValue();

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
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
      @endrow
      @startrow
         @cell{ FloatS }
         @cell{ O }
         @cell{ Invalid floating-point value }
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
    This statement returns the value to be passed back when reading
    floating-point results in the case of a timeout or unsuccessful operation in
    general.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An invalid result value  }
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
        FloatS Value = DIGITAL.GetInvalidFloatValue();
    @endcode
    
    @par See Also
    - SetInvalidFloatValue() - Sets the invalid floating-point value.
    */

    static FloatS   GetInvalidFloatValue ();

    /**
    @par Synopsis
    
    - DIGITAL.SetInvalidIntegerValue (Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ IntS Value }
         @cell{ I }
         @cell{ Invalid integer value }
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
    This statement defines a value to be passed back
    when reading signed or unsigned integer results in the case of a
    timeout or unsuccessful operation in general. The default value is
    2147483630. The Initialize() statement reinstates the
    default.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Value }
         @cell{ An invalid result value  }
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
        DIGITAL.SetInvalidIntegerValue ( -9999);
    @endcode
    
    @par See Also
    - Initialize() - Sets the digital defaults.
    */

    static void SetInvalidIntegerValue (const IntS& Value);

    /**
    @par Synopsis
    
    - Value = DIGITAL.GetInvalidIntegerValue ();

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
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
      @endrow
      @startrow
         @cell{ IntS }
         @cell{ O }
         @cell{ Invalid integer value }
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
    This statement returns the value to be passed back when reading signed
    and unsigned integer results in the case of a timeout or unsuccessful operation
    in general.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An invalid result value  }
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
        IntS Value = DIGITAL.GetInvalidIntegerValue ();
    @endcode
    
    @par See Also
    - SetInvalidIntegerValue() - Sets the invalid integer value.
    */

    static IntS   GetInvalidIntegerValue ();

    /**
    @anchor Digital_API_ModifyLoopCounter
    @par Synopsis
    
    - DIGITAL.ModifyLoopCounter (PatternLabel, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS PatternLabel }
         @cell{ I }
         @cell{ A valid Pattern.Label string that identifies the loop micro-instruction }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM& Value  }
         @cell{ I }
         @cell{ A valid loop count to be used }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
     
    @par Description

    The <tt>DIGITAL.ModifyLoopCounter</tt> statement modifies the loop
    count setting of the conditional or non-conditional loop
    micro-instruction (LOOPA - LOOPH or CLOOPA - CLOOPH, as supported
    in the hardware) at the specified PatternLabel location.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PatternLabel }
         @emptycell
         @cell{ A valid pattern label name to define the 
                 pattern to modify and the valid label in the pattern
                 identifying the micro-instruction to modify in the  
                 format &lt;pattern-name&gt;.&lt;label&gt;
                 If the value is invalid or if the PatternLabel is 
                 not part of the active PatternSetup this method will error.
                 If the PatternLabel is not the label of a loop micro-instruction
                 the method will error. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ A multi-site value specifying the new counter/loop value. If different site values are passed for a non per-site pattern
         context, the method will error. If the value is not in the valid range for the loop micro-instruction the method will error.<br>
         GX and D96 support 1 <= Value <= 2,147,483,647 <br> 
         MP supports 2 <= Value <= 2,147,483,647 <br>
         FX supports 1 <= Value <= 65,535 (see addition notes below)}
      @endrow
    @endtable
    
    @par Context
    These methods must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    On FX Digital: 
    - DIGITAL.ModifyLoopCounter is used with the LC<n> and/or the LOOP<n> micro-instructions.
    - Per site LC<n> and/or LOOP<n> (LC) values are not supported. The LC value from first site will be applied to all sites. 
    - On vectors that will be used by the ModifyLoopCounter API, the LC value has to be compiled with a counter value 1 <= value <= 65,535. If a
      value outside the specified range is used during pattern compilation, the API will fault at run-time. 
    - The modified LC value has to be greater than or equal to the LC value that was used during pattern compilation; the system will fault otherwise.

    @par Errors
    - #ERR_INVALID_PARAMETER - Pattern does not point to a loop micro-instruction.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper Pattern Sequence object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    
    @par Examples
    
    @code
        const StringS PatternLabel = "TestPattern.VariableLoop";
        UnsignedM Counts(20);
        DIGITAL.ModifyLoopCounter( PatternLabel, Counts);
    @endcode
    
    @par See Also
    - ModifyRepeatCounter() - change a repeat counter setting
    */

    static void ModifyLoopCounter (const StringS& PatternLabel, const UnsignedM& Count);

   /**
    @anchor Digital_API_ModifyRepeatCounter
    @par Synopsis
    
    - DIGITAL.ModifyRepeatCounter (PatternLabel, Value);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ StringS PatternLabel }
         @cell{ I }
         @cell{ A valid Pattern.Label string that identifies the RPT micro-instruction }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM& Value  }
         @cell{ I }
         @cell{ A valid repeat count to be used }
         @cell{ X }
         @cell{   }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
     
    @par Description

    The <tt>DIGITAL.ModifyRepeatCounter</tt> statement modifies the repeat
    count setting of the RPT micro-instruction at the location specified
    by PatternLabel.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PatternLabel }
         @emptycell
         @cell{ A valid PatternLabel name to define the 
                 pattern to modify and the valid label in the pattern
                 identifying the micro-instruction to modify in the  
                 format &lt;pattern-name&gt;.&lt;label&gt;
                 If the value is invalid or if the PatternLabel is 
                 not part of the active PatternSetup this method will error.
                 If the PatternLabel is not the label of a repeat micro-instruction
                 the method will error. }
      @endrow
      @startrow
         @cell{ Value }
         @emptycell
         @cell{ A multi-site value specifying the new repeat value. If different site values are passed for a non per-site pattern
         context, the method will error. If the value is not in the valid range for the repeat micro-instruction the method will error. <br>
         GX and D96 supports 1 <= Value <= 2,147,483,647 <br> 
         MP supports 2 <= Value <= 2,147,483,647 <br>
         FX supports 2 <= Value <= 65,535 (see addition notes below)}
      @endrow
    @endtable
    
    @par Context
    Must be called within the scope of an active PatternSetup object.
    
    @par Restrictions
    On FX Digital: 
    - Per site RPT values are not supported. The RPT value from first site will be applied to all sites. 
    - On vectors that will be used by the ModifyRepeatCounter API, the RPT value has to be compiled with a counter value 2 <= value <= 65,535. If a 
      value outside the specified range is used during pattern compilation, the API will fault at run-time. 
    - The modified RPT value has to be greater than or equal to the RPT value that was used during pattern compilation; the system will fault otherwise.
    
    @par Errors
    - #ERR_INVALID_PARAMETER - Pattern does not point to a RPT micro-instruction.
    - #ERR_INVALID_CONTEXT - An attempt is made to call this routine when no proper Pattern Sequence object is in scope.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to an invalid value.
    
    @par Examples
    
    @code
        const StringS Pattern2Label = "TestPattern.RepeatLoop";
        UnsignedM Counts(20);
        DIGITAL.ModifyRepeatCounter(Pattern2Label, Counts);
    @endcode
    
    @par See Also
    - ModifyLoopCounter() - change a loop counter setting
    */

    static void ModifyRepeatCounter (const StringS& Name, const UnsignedM& Value);

    /**
    @par Synopsis
    
    - DIGITAL.Initialize (Pins);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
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

    This statement initializes the specified digital pins and global
    settings with the default values as follows. 

    - Invalid float value - 2<sup>33</sup>

    - Invalid integer value - 2147483630

    - Timeout - 600sec

    - Sync References - disconnected from digital

    - Voh, Vol, Vih, Vil, Vref - 0V

    - Vch, Vcl - max and min constraint of the instrument respectively

    - Ioh, Iol - 0A

    - Path to DCL - disconnected

    - Path to analog bus - disconnected

    - Driver mode:
        - DPIN96, PD3<sub>x</sub> - #DIGITAL_DRV_MODE_OFF
        - FX, HSI2<sub>x</sub> - #DIGITAL_DRV_MODE_PATTERN
        - AT1<sub>x</sub> - #DIGITAL_DRV_MODE_ON

    - Comparator mode:
        - DPIN96, PD3<sub>x</sub> - #DIGITAL_CMP_MODE_MASK
        - DPIN96, HSI2<sub>x</sub> - #DIGITAL_CMP_MODE_MASK
        - FX - #DIGITAL_CMP_MODE_PATTERN

    - Current load mode
        - DPIN96, FX, GX1<sub>x</sub>, MP1<sub>x</sub>, PD3<sub>x</sub> - #DIGITAL_LD_MODE_OFF
        - DPIN96, FX, GX1<sub>x</sub>, MP1<sub>x</sub>, HSI2<sub>x</sub> - #DIGITAL_LD_MODE_OFF
        - AT1<sub>x</sub> - #DIGITAL_LD_MODE_RCLOAD

    - All flags - false

    - All DSP captures deleted

    - All DSP send waveforms deleted

    This is the condition of the digital instrument upon program
    load, after each program run, and upon system reset.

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
        DIGITAL.Initialize (MyPins);
    @endcode
    
    */

    static void Initialize (const PinML& Pins);

    /**
    @par Synopsis
    
    - DIGITAL.GetConstraints (Pins,
    Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
      @endrow
      @startrow
         @cell{ #DIGITAL_CONSTR Property }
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
         @emptycell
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
         @emptycell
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
         @emptycell
      @endrow
    @endtable
     
    DIGITAL.GetConstraints (Pins,
    Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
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
         @cell{ #DIGITAL_CONSTR Property }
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
      @endrow
    @endtable
     
    DIGITAL.GetConstraints (Pins,
    Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2FXHS
         @stackheaderDPIN963264
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderAT1x_DIGITAL
         @stackheaderPD3x_DIGITAL
         @stackheaderHSI2x_TX_DIGITAL
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid digital pins }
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
         @cell{ #DIGITAL_CONSTR Property }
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
      @endrow
    @endtable
     
    
    @par Description

    These statements return the constraints (the maximum and minimum allowed settings) 
    for the given pins. For
    every pin the maximum constraint value is computed as the minimum for all sites
    and the minimum constraint value is computed as the maximum for all sites. 
    There can be different constraints across pins and sites if a mix of digital hardware 
    resources are assigned to the specified pins. If
    constraints are defined for the pins in the Package Tool, they will prevail
    over the hardware constraints. 

    If there is no constraint for a given parameter, the returned
    value will be the maximum or the minimum value that can fit in the type.

    @starttable
      @startrow
         @header{ Argument }
         @header{ %Spec Name }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @emptycell
         @cell{ Pins, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Property }
         @cell{ #DIGITAL_CONSTR }
         @cell{ A parameter identifier.              
                 - #DIGITAL_CONSTR_VIL - Vil (FloatS1D)              
                 - #DIGITAL_CONSTR_VIH - Vih (FloatS1D)              
                 - #DIGITAL_CONSTR_VOL - Vol (FloatS1D)              
                 - #DIGITAL_CONSTR_VOH - Voh (FloatS1D)              
                 - #DIGITAL_CONSTR_IOL - Iol (FloatS1D)              
                 - #DIGITAL_CONSTR_IOH - Ioh (FloatS1D)              
                 - #DIGITAL_CONSTR_IOLR - Iolr (FloatS1D)              
                 - #DIGITAL_CONSTR_IOHR - Iohr (FloatS1D)              
                 - #DIGITAL_CONSTR_VREF - Vref (FloatS1D)
                 - #DIGITAL_CONSTR_VCH - Vch (FloatS1D)
                 - #DIGITAL_CONSTR_VCL - Vcl (FloatS1D)
                 - #DIGITAL_CONSTR_RLV - Rlv (FloatS1D)
                 - #DIGITAL_CONSTR_REG_SEND_WORD_SIZE - Register Send WordSize (UnsignedS1D)
                 - #DIGITAL_CONSTR_DSP_SEND_WORD_SIZE - DSP Send WordSize (UnsignedS1D)
                 - #DIGITAL_CONSTR_CAPTURE_WORD_SIZE - Capture WordSize (UnsignedS1D)
                 - #DIGITAL_CONSTR_CLV - Clv (FloatS1D)
                 - #DIGITAL_CONSTR_VOH_HYSTERESIS - VohHyst (FloatS1D)
                 - #DIGITAL_CONSTR_VOL_HYSTERESIS - VolHyst (FloatS1D) }
      @endrow
      @startrow
         @cell{ MaxConstraint }
         @emptycell
         @cell{ A reference to a single-site array to hold a value for 
                 each pin representing the maximum constraint for the given parameter.  }
      @endrow
      @startrow
         @cell{ MinConstraint }
         @emptycell
         @cell{ A reference to a single-site array to hold a value for 
                 each pin representing the minimum constraint for the given parameter.  }
      @endrow
    @endtable
     
    
    @par Context
    Not context dependent.
    
    @par Restrictions
    No restrictions apply.
    
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter identifier that is not valid for the specified pins.
    
    @par Examples
    @code
        UnsignedS1D VohMax, VohMin;
        DIGITAL.GetConstraints (MyPins, DIGITAL_CONSTR_VOH, VohMax, VohMin);
    @endcode
    
    */

    static void GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, IntS1D& MaxConstraint, IntS1D& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint); 
    /** See @ref GetConstraints() */
    static void GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint); 
    /** @} */
  /** @} */

    static TMResultM CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile);
    static TMResultM CalibrateTiming (const PinML& Pins, const StringS& CalObject, const BoolS& LoadFromFile, const StringS& FileName = UTL_VOID);
};

        extern  UTL_DIGITAL     DIGITAL;        /**< Instantiated class for @ref DIGITALAPIs "DIGITAL.*" driver API calls */

}


#endif




