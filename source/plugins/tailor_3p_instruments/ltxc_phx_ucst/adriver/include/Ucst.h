#pragma once
/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file
    @brief UCST Application Library */


#include "Unison.h"

/// A name space to differentiate between vendors
namespace LTXC {

  /// Enumeraton for the UCST_ConnectMode
  enum UCST_ConnectMode_ENUM {
    UCST_Disconnected,
    UCST_Connect_HvModeEnabled,
    UCST_Connect_HvModeDisabled
  };

  typedef EnumS   <UCST_ConnectMode_ENUM>  UCST_ConnectModeS;
  typedef EnumM   <UCST_ConnectMode_ENUM>  UCST_ConnectModeM;
  typedef EnumM1D <UCST_ConnectMode_ENUM>  UCST_ConnectModeM1D;

  /// UCST driver API set
  class Ucst
  {
  public:
    Ucst();

    /** @addtogroup UCSTSoftware
    @{ 
    The uCSTx is controlled using APIs and the digital pattern. The pattern provides the
    source of the event which switches the path on the uCSTx from the GX1<sub>x</sub> output to the
    high voltage drive output. The user must set the pins to be enabled at the beginning of
    the program execution and disable them at the end of the program execution. The pattern
    based event is routed through system event bus connections to the uCSTx, via the
    SCTHx installed in the test head slot 18. 

    To use these APIs in an ApplicationLibrary, 
    -# The ApplicationLibrary object needs to set the include path to include the directory containing the header file: <br>
    "<release>/$ARCH_NAME/plugins/generic/required/ucst/<revision, e.g. '1.0'>/include"
    -# The ApplicationLibrary source code needs to have "#include <Ucst.h>"

    To stay locked to a specific version of the plugin as newer versions get installed, the 
    TestTool > Services > Set Qualified OS menu can be used to select the current OS as the one to 
    be used when loading the program from the Launcher.
    */     
    /** @par Synopsis

        - UCST.Initialize()

        @par Description

        This is utilized to put the UCST into a default (reset) state.
        - All GX channels are setup into normal mode.
        - The HV Trigger Event is disconnected and hard-wired to logic 0.
        - The HighVoltage level is set to the lowest value supported by the HW.

        The full setup sequence needs to be re-applied after the UCST has been initialized.<br>
        Initialization is part of the standard Test-Program Pre-load startup sequence.

        @note Under Instancing environment care should be taken while calling this API, as it affects all installed UCSTs regardless of the Instance which issued the initialization.
              Recommended to perform one time under OnLoadFlow execution. */
    static void Initialize();

    /** @par Synopsis

        - UCST.Connect(pins, mode)

        <table>
            <tr><th>Argument                </th><th>In/Out</th><th>Acceptable Values          </th><th>Comments                                           </th></tr>
            <tr><td>PinML pins              </td><td>I     </td><td>GX1<sub>x</sub> pins       </td><td>GX1<sub>x</sub> pins on slot(s) supported in UCST  </td></tr>
            <tr><td>UCST_ConnectModeM1D mode</td><td>I     </td><td>UCST_Disconnected          </td><td>Disconnect both from the GX normal mode and HV mode</td></tr>
            <tr><td>                        </td><td>      </td><td>UCST_Connect_HvModeEnabled </td><td>Connect the HV mode                                </td></tr>
            <tr><td>                        </td><td>      </td><td>UCST_Connect_HvModeDisabled</td><td>Connect the GX normal mode                         </td></tr>
        </table>

        @par Description

        These pins will be connected in either GX normal mode or HV mode, based on the mode parameter setting. Pins not defined remain in their prior connect/disconnect state. 

        @par Examples
        @code
        UCST.Connect(discHvPins, UCST_Connect_HvModeEnabled);
        @endcode
        @sa
        - Disconnect() - disconnect pins from both GX normal mode and HV mode 
        - SetHvMode() - set pins to use HV
        - DisableHvMode() - disable pins from HV
        - SetHvLevel() - set HV DUT VIH level
        - ConnectTrigger() - connect trigger pin
        */
    static void Connect(const PinML &pins, const UCST_ConnectModeM &mode);
    static void Connect(const PinML &pins, const UCST_ConnectModeM1D &modes);

    /** @par Synopsis

        - UCST.Disconnect(pins)

        <table>
            <tr><th>Argument  </th><th>In/Out</th><th>Acceptable Values   </th><th>Comments                                         </th></tr>
            <tr><td>PinML pins</td><td>I     </td><td>GX1<sub>x</sub> pins</td><td>GX1<sub>x</sub> pins on slot(s) supported in UCST</td></tr>
        </table>

        @par Description

        The pins are disconnected from both GX normal mode and HV mode. Pins not defined remain in their prior connect/disconnect state. 

        @par Examples
        @code
        UCST.Disconnect(discHvPins);
        @endcode
        @sa
        - Connect() - connect pins to either GX normal mode or HV mode
        - SetHvMode() - set pins to use HV
        - ConnectTrigger() - connect trigger pin
        - GetHvLevel() - return the HV level setting
        */
    static void Disconnect(const PinML &pins);


    /** @par Synopsis

        - UCST.SetHvMode(enableHvPins)

        @par Description
 
        The enableHvPins are enabled for HV gate control.<br>
        These pins will either be in GX normal mode or HV mode based on the current state of the HV gate pin, see ConnectTrigger(). Other pins not defined remain in their prior state. 

        @sa
        - DisableHvMode() - disable pins from HV
        - SetHvLevel() - set HV DUT VIH level
        - ConnectTrigger() - connect trigger pin
        */
    static void SetHvMode(PinML const &enableHvPins);

    /** @par Synopsis

        - UCST.DisableHvMode(disableHvPins)

        @par Description

        The disableHvPins are disabled from HV gate control and are always in GX normal mode. Other pins not defined remain in their prior state. 

        @sa
        - SetHvMode() - set pins to use HV
        */
    static void DisableHvMode(PinML const &disableHvPins);

    /** @par Synopsis

        - UCST.SetHvLevel(hvLevel)

        @par Description

        The UCST HighVoltage level is set to the given value.
        Out-of-range values will produce an error. 

        This voltage level is the DUT VIH on the pins that are high-voltage enabled when the
        trigger pin is high, see ConnectTrigger().

        @note Under Instancing environment care should be taken while calling this API, as it affects all installed UCSTs regardless of the Instance which issued the HighVoltage level change.
              Recommended to perform one time under OnLoadFlow execution.

        @sa
        - SetHvMode() - set pins to use HV
        - ConnectTrigger() - connect trigger pin
        - GetHvLevel() - return the HV level setting
        */
    static void SetHvLevel(FloatS const &hvLevel);

    /** @par Synopsis

        - UCST.ConnectTrigger(hvGatePin)

        @par Description
 
        This will connect the UCST HighVoltage gate control to the defined HvGatePin.<br>
        If more than one pin is given an error will be generated.
        The enabled HV pins will output per this table:

        <table>
            <tr><th>HV gate pin state</th><th>HV Enabled pins</th><th>DUT pin level</th></tr>
            <tr><td>Logic 0</td><td>Logic 0</td><td>GX1<sub>x</sub> VIL</td></tr>
            <tr><td>Logic 0</td><td>Logic 1</td><td>GX1<sub>x</sub> VIH</td></tr>
            <tr><td>Logic 1</td><td>don't care</td><td>High Voltage level</td></tr>
        </table>

        The HV Gate pin requires specific set-up, see 
        @ref UcstHVGatePin "High Voltage Control Pin".         
        The digital HV Gate pin must be programmed as a bi-directional
        pin and the position of the comparator strobe in the vector will
        determine when the high voltage is enabled. The high voltage 
        signal is set on the first cycle the "1" in the pattern occurs
        and remains high until a "0" is encountered.

        The HV Enabled pins are defined using SetHvMode().

        The High Voltage level is set using SetHvLevel().

        @sa
        - DisconnectTrigger() - disconnect trigger pin
        - SetHvMode() - set pins to use HV
        - SetHvLevel() - return the HV level setting
        - @ref UcstHVGatePin "High Voltage Control Pin" - required HV Gate pin set-up
        */
    static void ConnectTrigger(PinM const &hvGatePin);

    /** @par Synopsis

        - UCST.DisconnectTrigger()

        @par Description

        This will disconnect the current HV gate control pin and hard-wire the gate control to a logic 0 value so all pins are in GX normal mode. 

        @sa
        - ConnectTrigger() - connect trigger pin
        */
    static void DisconnectTrigger();

    /** @par Synopsis

        - ConnectModeM1D connectMode = UCST.GetConnectMode(pins)

        <table>
            <tr><th>Argument           </th><th> In/Out</th><th>Acceptable Values          </th><th>Comments                                         </th></tr>
            <tr><td>PinML pins         </td><td> I     </td><td>GX1<sub>x</sub> pins       </td><td>GX1<sub>x</sub> pins on slot(s) supported in UCST</td></tr>
            <tr><th>Return             </th><th>       </th><th>                           </th><th>                                                 </th></tr>
            <tr><td>UCST_ConnectModeM1D</td><td> O     </td><td>UCST_Disconnected          </td><td>                                                 </td></tr>
            <tr><td>                   </td><td>       </td><td>UCST_Connect_HvModeEnabled </td><td>                                                 </td></tr>
            <tr><td>                   </td><td>       </td><td>UCST_Connect_HvModeDisabled</td><td>                                                 </td></tr>
        </table>

        @par Description

        This will return a UCST_ConnectMode_ENUM array for the pins.<br>
        Pins returning a UCST_Disconnected are disconnected from both GX normal mode and HV mode.<br>
        Pins returning a UCST_Connect_HvModeEnabled are connected with HV mode enabled.<br>
        Pins returning a UCST_Connect_HvModeDisabled are connected with HV mode disabled.<br>

        @par Examples
        @code
        UCST_ConnectModeM1D connectMode = UCST.GetConnectMode(discHvPins);
        @endcode
        @sa
        - Connect() - connect pins to either GX normal mode or HV mode
        - Disconnect() - disconnect pins from both GX normal mode and HV mode
        */
    static UCST_ConnectModeM GetConnectMode(const PinM &pin);
    static UCST_ConnectModeM1D GetConnectMode(const PinML &pins);

    /** @par Synopsis

        - BoolM1D HVMode = UCST.GetHvMode(hvEnabledPinsToCheck)

        @par Description
 
        Here the result will be the hvEnabledPinsToCheck size.<br>
        This will return a Boolean array for the hvEnabledPinsToCheck.<br>
        Pins returning a true are enabled for HV mode, false indicates the pin is fixed in GX mode. 

        @sa
        - SetHvMode() - assign pins to HV mode
        */
    static BoolM1D GetHvMode(PinML const &hvEnabledPinsToCheck);

    /** @par Synopsis

        - FloatS HVLevel = UCST.GetHvLevel()
 
        @par Description

        This will return the HighVoltage level the UCST module is programmed to output. 
 
        @sa
        - SetHvLevel() - set the HV level
        */
    static FloatS GetHvLevel();

    /** @par Synopsis

        - UCST.ReadHvState(state, simValue)

        @par Description

        This will return the state value per IMA indicating the HV gate state of the UCST.<br>
        The value will track the assigned HV trigger pin logic value.<br>
        If the HV trigger pin is not assigned, the HvState will always return false.
        In simulation, simValue is returned. If simValue is UTL_VOID, the driver is called to produce false as the simulated value. 

        @note Under Instancing environment, only the state value of the current Instance's IMA will be valid. 

        @sa
        - ConnectTrigger() - set the HV trigger pin
        */
    static void ReadHvState(BoolS1D &state, BoolS1D const &simValue);

    /** @par Synopsis

        - BoolM1D PinIsTrigger = UCST.GetTrigger(triggerPinsToCheck)

        @par Description

        Here the result will be the triggerPinsToCheck size.<br>
        This will return a Boolean array for the triggerPinsToCheck.<br>
        The single pin that represents the currently assigned triggerPin will be true, all other pins will be false. 

        @sa
        - ConnectTrigger() - set the HV trigger pin
        */
    static BoolM1D GetTrigger(PinML const &triggerPinsToCheck); 

    /** @} */
  };
  extern Ucst UCST; ///< Global Ucst instance
}
