#pragma once
///////////////////////////////////////////////////////
//
//      SYSTEM APPS DRIVER
//
///////////////////////////////////////////////////////

#include "EnumVars.h"
#include "UnsignedVars.h"
#include "FloatVars.h"
#include "GlobalEnums.h"

namespace UTL
{
//#if 0 // Moved to idrivers/include/dev/UTLSysDupport.h
// TODO: need to move these enums to a place where they are user accessible
/** @file
@brief Defines @ref SYSTEM "SYS.*", @ref SEQUENCER "SEQ.*", @ref DMMAPIs "DMM.*",
and @ref GPIBAPIs "GPIB.*" driver API calls */
/** @defgroup SYSTEM System
@{
@ingroup Drivers
@}
*/
/** @defgroup SYSTEM_Enums SYSTEM Support Enums
@{
@ingroup SYSTEM
    @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.

    @par Enum Typedefs

    The typedefs supply ready-made EnumS, EnumM, and EnumM1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #SYS_CONNECT_MODE values to the my_mode argument.

    @code
    IntS MyRoutine(SYSConnectModeM my_mode);
    @endcode
*/
enum SYS_CONNECT_PATH
{
    SYS_PATH_INSTRUMENT,         ///< Connects the instrument
    SYS_PATH_DUT,                ///< Connects the DUT
    SYS_PATH_RIPPLE,             ///< Connect the ripple input of the instrument.
    SYS_PATH_LOCAL,              ///< Connect using digital local bus
    SYS_PATH_INSTRUMENT_REPLACE, ///< Connects the instrument with possible replacement of existing connection.
    SYS_PATH_LAST
};

#define SYS_LAST_CONNECT_PATH = SYS_PATH_LOCAL

enum SYS_CONNECT_MODE
{
    SYS_DSP_MODE_SE,              ///< Single-ended
    SYS_DSP_MODE_SE_SHORTED,      ///< Single-ended on two analog bus lines
    SYS_DSP_MODE_DIFF,            ///< Differential
    SYS_DSP_MODE_DIFF_SHORTED,    ///< Differential on four lines
    SYS_DSP_MODE_DIFF_AC,         ///< AC differential
    SYS_DSP_MODE_DIFF_AC_SHORTED, ///< AC differential on four lines
    SYS_DSP_MODE_PSEUDO_DIFF,     ///< Pseudo-differential
    SYS_VI_MODE_LOCAL,            ///< Local
    SYS_VI_MODE_REMOTE,           ///< Remote
    SYS_VI_MODE_REMOTE_HIZ,       ///< Remote with high impedance
    SYS_VI_MODE_VM,               ///< Voltmeter
    SYS_VI_MODE_SE,               ///< Single-ended for VIs
    SYS_VI_MODE_DIFF,             ///< Differential for VIs
    SYS_DIGITAL_MODE_SE_SHORTED,  ///< Digital on two analog bus lines
    SYS_DMM_MODE_MEASURE_V,       ///< Measure voltage
    SYS_DMM_MODE_MEASURE_I,       ///< Measure current
    SYS_DMM_MODE_MEASURE_R2W,     ///< Measure resistance, 2-wire
    SYS_DMM_MODE_MEASURE_R4W,     ///< Measure resistance, 4-wire
    SYS_MODE_ABUS,                ///< Analog or cal bus lines
    SYS_DIGITAL_MODE_LOCAL,       ///< Connect digital to calibration bus
    /** @cond INTERNAL */
    SYS_TAILOR_MODE_LOCAL,        ///< Local
    SYS_TAILOR_MODE_REMOTE,       ///< Remote
    /** @endcond */
    SYS_VI_MODE_DIFF_HIGH,        ///< Differential 2 high sense lines for VIs
    SYS_VI_MODE_DIFF_CME_HIGH,    ///< Differential common mode error on the high sense line for VIs
    //SYS_VI_MODE_DIFF_LOW,         ///< Removed due to SPR192983. Differential 2 low sense lines for VIs
    //SYS_VI_MODE_DIFF_CME_LOW,     ///< Removed due to SPR192983. Differential common mode error on the low sense line for VIs
    SYS_MODE_LAST
};

#define SYS_LAST_CONNECT_MODE = SYS_MODE_ABUS

enum SYS_POWER_STATE
{
    SYS_POWER_ON,
    SYS_POWER_OFF
};

enum SYSTEM_BUS_TYPE
{
  SYS_BUS_PARALLEL,  ///< X-Series & Diamondx DUT Bus. Required Param: Address.
  SYS_BUS_I2C,       ///< Diamondx & DxV User I2C Bus. Required Param: ClockFrequency, SlaveID, AddressLength. ("SPIMode" and "SPIEnable" are N/A)
  SYS_BUS_SPI        ///< Diamondx & DxV User SPI Bus. Required Param: ClockFrequency, SPIMode, SPIEnable. ("AddressLength" and "SlaveID" are N/A)
};

enum SYS_SPI_MODE
{
  SYS_SPI_CPOL0_CPHA0=0,
  SYS_SPI_CPOL0_CPHA1=1,
  SYS_SPI_CPOL1_CPHA0=2,
  SYS_SPI_CPOL1_CPHA1=3
};

enum DUT_BOARD_IDPROM
{
    DUT_BOARD_MAIN, ///< MAIN on X-Series,   I2c 0 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX1, ///< AUX  on X-Series,   I2c 1 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX2, ///< unused on X-Series, I2c 2 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX3, ///< unused on X-Series, I2c 3 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX4, ///< unused on X-Series, I2c 4 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX5, ///< unused on X-Series, I2c 5 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX6, ///< unused on X-Series, I2c 6 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX7  ///< unused on X-Series, I2c 7 on Diamond<sub>X</sub>/DxV
};

enum TESTER_CRATE
{
    RACK_CRATE,
    TESTHEAD_CRATE
};

enum SYNC_REF_SOURCE_TYPE
{
    SYNC_REF_SOURCE_CPU,              ///< trigger is source is CPU
    SYNC_REF_SOURCE_SEQUENCE          ///< trigger is source is sequence
};

//#endif

// Diag-specific enums
#if 1
enum SYSTEM_DIAG_EVSW_RX_CHECKER_MODE {
  RX_NO_CHECKER     = 0,
  RX_CRC_CHECKER    = 1,
  RX_PRBS_CHECKER   = 2,
  RX_UNSPECIFIED
};

enum SYSTEM_DIAG_EVSW_SRC {
  EVSW_NORMAL         = 0,
  EVSW_ALIGNMENT_DATA = 1,
  EVSW_PRBS           = 2,
  EVSW_FORCE_FDAT     = 3,
  EVSW_UNSPECIFIED
};

enum SYSTEM_DIAG_PRBS_START_STOP {
  STOP_PRBS  = 0,
  START_PRBS = 1,
  PRBS_UNSPECIFIED
};

enum SYSTEM_DIAG_PRBS_RECEIVE {
  PRBS_RECEIVE_DISABLE  = 0,
  PRBS_RECEIVE_ENABLE   = 1,
  PRBS_RECEIVE_UNSPECIFIED
};

enum SYSTEM_DIAG_PRBS_TRANSMIT {
  PRBS_TRANSMIT_DISABLE  = 0,
  PRBS_TRANSMIT_ENABLE   = 1,
  PRBS_TRANSMIT_UNSPECIFIED
};

enum SYSTEM_DIAG_REF_RESISTOR {
  REF_RESISTOR_80_KOHM = 0,
  REF_RESISTOR_10_KOHM = 1,
  REF_RESISTOR_1_KOHM  = 2,
  REF_RESISTOR_100_OHM = 3,
  REF_RESISTOR_10_OHM  = 4,
  REF_RESISTOR_HIZ     = 5, // Disconnected
  REF_RESISTOR_UNSPECIFIED
};
#endif


typedef EnumS<SYS_CONNECT_PATH> SYSConnectPathS;
typedef EnumS<SYS_CONNECT_MODE> SYSConnectModeS;
typedef EnumM<SYS_CONNECT_MODE> SYSConnectModeM;
typedef EnumM1D<SYS_CONNECT_MODE> SYSConnectModeM1D;
typedef EnumS<SYS_POWER_STATE> SYSPowerStateS;
typedef EnumM<SYS_POWER_STATE> SYSPowerStateM;
typedef EnumM1D<SYS_POWER_STATE> SYSPowerStateM1D;
typedef EnumS<SYS_SPI_MODE> DUTBusSpiModeS;
typedef EnumS<DUT_BOARD_IDPROM> DUTBoardIDPromS;
typedef EnumS<TESTER_CRATE> TesterCrateS;
typedef EnumS<SYNC_REF_SOURCE_TYPE> SyncRefSourceTypeS;
typedef EnumS<SYSTEM_BUS_TYPE> SYSBusTypeS;
/** @} */

// Diag-specific enums
#if 1
typedef EnumS<SYSTEM_DIAG_EVSW_RX_CHECKER_MODE> SYSDiagRxCheckerModeS;
typedef EnumS<SYSTEM_DIAG_EVSW_SRC> SYSDiagEvswSrcS;
typedef EnumS<SYSTEM_DIAG_PRBS_START_STOP> SYSDiagPrbsStartStopS;
typedef EnumS<SYSTEM_DIAG_PRBS_RECEIVE> SYSDiagPrbsReceiveS;
typedef EnumS<SYSTEM_DIAG_PRBS_TRANSMIT> SYSDiagPrbsTransmitS;
typedef EnumS<SYSTEM_DIAG_REF_RESISTOR> SYSDiagRefResistorS;
#endif

/** @defgroup SYSTEM_Structs SYSTEM Support Structs
@{
@ingroup SYSTEM
*/
/** @brief Struct for SYS.ReadDUTBoardInfo and SYS.TesterBoardInfo API calls */
struct BoardInfoStruct
{
    UnsignedS Prefix;       ///< 3-digit part number prefix
    UnsignedS PartNumber;   ///< 4-digit part number
    UnsignedS Variation;    ///< the board variation
    StringS Revision;       ///< the board revision
    StringS SerialNumber;   ///< the board serial number
    StringS Date;           ///< the date the board EEPROM was last programmed
    StringS PartName;       ///< the board name

    BoardInfoStruct& operator =(const BoardInfoStruct& other)
    {
        Prefix = other.Prefix;
        PartNumber = other.PartNumber;
        Variation = other.Variation;
        Revision = other.Revision;
        SerialNumber = other.SerialNumber;
        Date = other.Date;
        PartName = other.PartName;
        return *this;
    }
    BoardInfoStruct() {}
    BoardInfoStruct(const BoardInfoStruct& other)
    { *this = other; }
};

/** @brief Struct for SYS.ConfigDUTBus API call (Note, this struct is deprecated, use SYSBusExtendedConfigInfoStruct instead) */
struct SYSBusConfigInfoStruct
{
    FloatS    ClockFrequency;   /**< Bus clock frequency. */
    UnsignedS SlaveID;          /**< GPI2C: The slave ID of the I2C slave device to talk to. For GPSPI: The SlaveID is N/A.  */
    UnsignedS AddressLength;    /**< GPI2C: The number of address bytes to send (0..4) to an I2C device. For GPSPI: The AddressLength is N/A.*/

    SYSBusConfigInfoStruct& operator =(const SYSBusConfigInfoStruct& other)
    {
        ClockFrequency = other.ClockFrequency;
        SlaveID = other.SlaveID;
        AddressLength = other.AddressLength;
        return *this;
    }
    SYSBusConfigInfoStruct() {}
    SYSBusConfigInfoStruct(const SYSBusConfigInfoStruct& other)
    { *this = other; }
};

/** @brief Struct for SYS.ConfigDUTBus API call, use this version */
struct SYSBusExtendedConfigInfoStruct
{
    FloatS    ClockFrequency;/**< Bus clock frequency. */
    UnsignedS SlaveID; /**< GPI2C: The slave ID of the I2C slave device to talk to. For GPSPI: The SlaveID is N/A. */
    UnsignedS AddressLength; /**< GPI2C: The number of address bytes to send (0..4) . For GPSPI: The AddressLength is N/A.*/
    DUTBusSpiModeS SPIMode; /**< GPSPI: The SPI Mode.*/
    BoolS SPIEnable;   /**< GPSPI: Whether to init or disable the SPI port.*/

    SYSBusExtendedConfigInfoStruct& operator =(const SYSBusExtendedConfigInfoStruct& other)
    {
        ClockFrequency = other.ClockFrequency;
        SlaveID = other.SlaveID;
        AddressLength = other.AddressLength;
        SPIMode = other.SPIMode;
        SPIEnable = other.SPIEnable;
        return *this;
    }
    SYSBusExtendedConfigInfoStruct() {}
    SYSBusExtendedConfigInfoStruct(const SYSBusExtendedConfigInfoStruct& other)
    { *this = other; }
};

/** @} */

//typedef Struct<BOARD_INFO_STRUCT> BoardInfoStruct;
//typedef Struct<SYSTEM_BUS_CONFIG_INFO_STRUCT> SYSBusConfigInfoStruct;

//  methods only; no data
/** @brief Class for @ref SYSTEM "SYS.*" driver API calls */
class UTL_SYSTEM
{
public:
/** @addtogroup SYSTEM
@{
@ingroup Drivers
*/
    // API
    //
    /** @defgroup SYSTEM_DUT_Power DUT Board Power
    @{
    @ingroup SYSTEM
    This section includes the routines for control of the DUT site power supplies.

    For the X-series the user cannot control the DUT board power through APIs.

    The Diamond<sub>X</sub> SDU board provides on/off control for the fixed power supplies
    at the DUT site. A pin-based interface is used in order to be able to
    differentiate between power pins provided by multiple SDU boards in a
    configuration. The following tester resources are provided:
    - <b>SDUP5V1..40</b> - +5V power per slot.
    - <b>SDUN5V1..40</b> - -5V power per slot.
    - <b>SDUR5V1..40</b> - +5V CBIT relay return path power per slot.
    - <b>SDUP12V1..40</b> - +12V power per slot.
    - <b>SDUP15V1..40</b> - +15V power per slot.
    - <b>SDUN15V1..40</b> - -15V power per slot.
    - <b>SDUP48V1..40</b> - +48V power per slot.

    The DxV SDU3 board provides on/off control for the fixed power supplies
    at the DUT site. The following tester resources are provided:
    - <b>SDUP5V_1</b> - +5V power per slot.
    - <b>SDUP15V_1</b> - +15V power per slot.
    - <b>SDUN15V_1</b> - -15V power per slot.

    @par Typical DUT Supply Control

    The user needs to control turning on the DUT board utility power
    supplies. Typically the supplies would be turned on and left on for
    the duration of the program load. If the loadboard gets removed from
    the tester, all the supplies automatically shut off, and the program
    needs to turn them back on again. The program should turn off the
    supplies when unloaded, although the test system software also
    performs this action.

    To implement this scenario the user would turn on the supplies in a
    routine called from the OnLoad entry subflow. To turn on the
    supplies, use the @ref ConnectionsMethod "Connections" test method,
    or use a call to EnableDUTPower(). If there is any particular
    sequence the supplies must follow on power-up, the user can invoke
    the @ref ConnectionsMethod "Connections" method or call
    EnableDUTPower() multiple times with waits in between for different
    pin lists as needed. ReadDUTPowerStatus() can be used to check that
    the supplies came on.

    Users may wish to detect whether the loadboard has been removed,
    which turns off the DUT board utility supplies. To do this, for each
    program run, the program needs to check that the supplies are still
    turned on. This would normally be done in the OnInit entry subflow,
    using a call to DUTBoardPowered(). If this BIF returns false,
    the program should check that the loadboard is present (using
    DUTBoardPresent()), and the power-up routine needs to be
    re-executed.

    If for some reason a DUT site supply needs to be turned on and off
    with each device run, it could be turned on during the OnInit entry
    subflow and turned off in the OnPowerDown and OnReset entry
    subflows.

    In the user OnUnload entry subflow, the user should execute a
    routine to turn off the supplies, using the
    @ref ConnectionsMethod "Connections" method or call
    DisableDUTPower(). It is advisable to turn off the  supplies in
    OnReset as well.

    */
    // DUT Power Control
    /**
    @par Synopsis

    - SYS.EnableDUTPower(Pins);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of power pins }
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement turns on the specified power pins. All power pins
    are off by default.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }        
        @startcell
           A pin list containing power resources.
           - On Diamond<sub>X</sub>, power resources could be of the following types: SDUP5V, SDUN5V, SDUR5V, SDUP12V, SDUP15V, SDUN15V, SDUP48V.
           - On DxV, power resources could be of the following types: SDUP5V, SDUN5V, SDUR5V, SDUP15V, SDUN15V.
        @endcell
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the SDUPower, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An invalid pin has been passed.

    @par Examples
    @code
    SYS.EnableDUTPower(MyPowerPins);
    @endcode

    @par See Also

    - DisableDUTPower() - turns power pins off.
    - ReadDUTPowerStatus() - returns the status of a power pin.
    */
    static void EnableDUTPower(const PinML& Pins);

    /**
    @par Synopsis

    - SYS.DisableDUTPower(Pins);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of power pins }
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement turns off the specified power pins. 

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @startcell
          A pin list containing power resources.
          - On Diamond<sub>X</sub>, power resources could be of the following types: SDUP5V, SDUN5V, SDUR5V, SDUP12V, SDUP15V, SDUN15V, SDUP48V.
          - On DxV, power resources could be of the following types: SDUP5V, SDUN5V, SDUR5V, SDUP15V, SDUN15V.
        @endcell
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the SDUPower, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An invalid pin has been passed.

    @par Examples
    @code
    SYS.DisableDUTPower(MyPowerPins);
    @endcode

    @par See Also

    - EnableDUTPower() - turns power pins on.
    - ReadDUTPowerStatus() - returns the status of a power pin.
    */
    static void DisableDUTPower(const PinML& Pins);

    /**
    @par Synopsis

    - Status = SYS.ReadDUTPowerStatus(Pins);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ A list of power pins }
        @emptycell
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
      @endrow
      @startrow
        @cell{ SYSPowerStateM1D }
        @cell{ O }
        @stackcell2{ #SYS_POWER_ON, #SYS_POWER_OFF }
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
      @endrow
    @endtable

    @par Description

    This statement returns the status of the specified power pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @startcell
          A pin list containing power resources.
          - On Diamond<sub>X</sub>, power resources could be of the following types: SDUP5V, SDUN5V, SDUR5V, SDUP12V, SDUP15V, SDUN15V, SDUP48V.
          - On DxV, power resources could be of the following types: SDUP5V, SDUN5V, SDUR5V, SDUP15V, SDUN15V.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Power status:
          - #SYS_POWER_ON indicates that the power is enabled and on.
          - #SYS_POWER_OFF indicates that the power is either not enabled or has failed to come on.
        @endcell
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the SDUPower, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An invalid pin has been passed.

    @par Examples
    @code
    SYSPowerStateM1D status = SYS.ReadDUTPowerStatus(MyPowerPins);
    if (status == SYS_POWER_ON) {
        // MyPowerPins are on...
    }
    @endcode

    @par See Also

    - EnableDUTPower() - turns power pins on.
    - DisableDUTPower() - turns power pins off.
    */
    static SYSPowerStateM1D ReadDUTPowerStatus(const PinML& Pins);

    /** @} */

    // System Information
    /** @defgroup SYSTEM_Inventory Inventory
    @{
    @ingroup SYSTEM
    This section includes the routines for obtaining information about the system.
    */
    /**
    @par Synopsis

    - Value = SYS.TesterSimulated();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if the tester is simulated\, false otherwise }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns a boolean value that indicates if the tester is simulated.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if the tester is simulated\, false otherwise }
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
    if (SYS.TesterSimulated()) {
        // Running a simulator
        ...
    }
    @endcode

    @par See Also
    - GetTesterName() - get the name of the tester
    - GetTesterOS() - get the name of the tester operating system
    */
    static BoolS TesterSimulated();

    /**
    @par Synopsis

    - Value = SYS.TestHeadPowered();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if the test head power is on\, false otherwise }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns a boolean value that indicates if the
    test head power is on.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if the test head power is on\, false otherwise. }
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
    if (!SYS.TestHeadPowered()) {
        // The power is off
        ...
    }
    @endcode

    @par See Also

    - DUTBoardPowered() - indicates if the DUT board power is on.

    */
    static BoolS TestHeadPowered();

    /**
    @par Synopsis

    - Value = SYS.DUTBoardPresent();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if the DUT board is present\, false otherwise }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns a boolean value that indicates if the
    loadboard is present.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if the DUT board is present. }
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
    if (!SYS.DUTBoardPresent ()) {
        // The loadboard is not present
        ...
    } 
    @endcode

    @par See Also

    - DUTBoardPowered() - Indicates if the DUT board power is on.
    */
    static BoolS DUTBoardPresent();

    /**
    @par Synopsis

    - Value = SYS.DUTBoardPowered();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if the DUT board power is on\, false otherwise }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns a boolean value that indicates if the DUT board power is on.
    Note that the DUT board power is off if the test head power is off.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if the DUT board power is on\, false otherwise.
               See ReadDUTPowerStatus() for the status of the individual power supplies. }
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
    if (!SYS.DUTBoardPowered ()) {
        // The power is off
        ...
    }
    @endcode

    @par See Also

    - TestHeadPowered() - indicates if the test head power is on.
    */
    static BoolS DUTBoardPowered();

    /**
    @par Synopsis

    - Info = SYS.ReadDUTBoardInfo (IDProm);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ DUTBoardIDPromS IDProm }
        @cell{ I }
        @stackcell8{ #DUT_BOARD_MAIN, #DUT_BOARD_AUX1, #DUT_BOARD_AUX2,
                #DUT_BOARD_AUX3, #DUT_BOARD_AUX4,
                #DUT_BOARD_AUX5, #DUT_BOARD_AUX6,
                #DUT_BOARD_AUX7 }
        @stackcell2{ X,X}
        @stackcell8{ X,X,X,X,X,X,X,X }
        @stackcell8{ X,X,X,X,X,X,X,X }
      @endrow
      @startrow
        @cell{ BoardInfoStruct }
        @cell{ O }
        @cell{ A structure containing board information for the specified DUT board IDProm }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement allows the user to obtain board information for the installed
    loadboard and adapters.

    The DUT board ID EEPROM is written to using the dutwrite utility program.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ IDProm }
        @cell{ A DUT board IDProm.
                - #DUT_BOARD_MAIN -
                MAIN on X-Series\, I2c 0 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX1 -
                AUX on X-Series\, I2c 1 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX2 -
                unused on X-Series\, I2c 2 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX3 -
                unused on X-Series\, I2c 3 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX4 -
                unused on X-Series\, I2c 4 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX5 -
                unused on X-Series\, I2c 5 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX6 -
                unused on X-Series\, I2c 6 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX7 -
                unused on X-Series\, I2c 7 on Diamond<sub>X</sub>/DxV. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A structure containing board information.
                - UnsignedS Prefix - An unsigned integer
                containing the 3-digit part number prefix.
                - UnsignedS PartNumber - An unsigned integer
                containing the 4-digit part number without the
                prefix.
                - UnsignedS Variation - An unsigned
                integer containing the board variation.
                - StringS Revision - A two-character string
                containing the board revision.
                - StringS SerialNumber - A string containing the board
                serial number.
                - StringS Date - A string
                containing the date the board EEPROM was last programmed.
                - StringS PartName - A string containing the board name. (Not used for ReadDUTBoardInfo.) }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the EEPROM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples
    @code
    BoardInfoStruct Info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    IO.Print (IO.Stdout, "DUT board %4d-%2d-%2d-%s was found!",
    Info.Prefix, Info.PartNumber, Info.Variation, Info.Revision);
    @endcode

    @par See Also

    - @ref BoardIDTestMethod "BoardIDTest method" - Board ID Test Method
    */
    static BoardInfoStruct ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm);

    /**
    @par Synopsis

    - SYS.ReadDUTBoardInfo (IDProm, Address, Data, SimulatedData);
    - SYS.ReadDUTBoardInfo (IDProm, Address, Count, Data, SimulatedData);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ DUTBoardIDPromS IDProm }
        @cell{ I }
        @stackcell8{ #DUT_BOARD_MAIN, #DUT_BOARD_AUX1, #DUT_BOARD_AUX2,
                #DUT_BOARD_AUX3, #DUT_BOARD_AUX4,
                #DUT_BOARD_AUX5, #DUT_BOARD_AUX6,
                #DUT_BOARD_AUX7 }
        @stackcell2{ X,X}
        @stackcell8{ X,X,X,X,X,X,X,X }
        @stackcell8{ X,X,X,X,X,X,X,X }
      @endrow
      @startrow
        @cell{ UnsignedS& Address }
        @cell{ I }
        @cell{ The address to read data from }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS& Count }
        @cell{ I }
        @cell{ The number of bytes to read }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS&, UnsignedS1D& Data }
        @cell{ O }
        @cell{ The data from the IDProm }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS&, UnsignedS1D& SimulatedData }
        @cell{ I }
        @cell{ The value of DUT board IDProm data to use if the tester is simulated}
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement allows the user to read user data from the DUT board IDProm.
    This data is stored and read from memory space outside of that used by the
    ReadDUTBoardInfo() and the @ref BoardIDTestMethod "BoardIDTest method".

    The DUT board ID EEPROM user data can be written to using WriteDUTBoardInfo().

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ IDProm }
        @cell{ A DUT board IDProm.
                - #DUT_BOARD_MAIN -
                MAIN on X-Series\, I2c 0 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX1 -
                AUX on X-Series\, I2c 1 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX2 -
                unused on X-Series\, I2c 2 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX3 -
                unused on X-Series\, I2c 3 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX4 -
                unused on X-Series\, I2c 4 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX5 -
                unused on X-Series\, I2c 5 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX6 -
                unused on X-Series\, I2c 6 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX7 -
                unused on X-Series\, I2c 7 on Diamond<sub>X</sub>/DxV. }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ The address to read data from. The addresses start from 0 in the available user memory space.}
      @endrow
      @startrow
        @cell{ Count }
        @cell{ The number of bytes to read. }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ The data from the IDProm. Each byte of data is inserted into an UnsignedS, right justified. }
      @endrow
      @startrow
        @cell{ SimulatedData }
        @cell{ The value of DUT board IDProm data to use if the tester is simulated.}
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the EEPROM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    @anchor IDEEPROMUserSpace
    There are limitations on the available ID EEPROM user data space.

    @starttable
      @startrow
        @header{ Tester Type }
        @header{ ID EEPROM }
        @header{ Available User Memory, in Bytes }
      @endrow
      @startrow
        @cell{ Diamond<sub>X</sub> }
        @cell{ 24LC512 }
        @cell{ 61436 }
      @endrow
       @startrow
        @cell{ DxV }
        @cell{ 24LC512 }
        @cell{ 61436 }
      @endrow
      @startrow
        @cell{ X-Series }
        @cell{ 24LC16 }
        @cell{ 1536 }
      @endrow
    @endtable

    @par Errors
    None

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the EEPROM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Examples
    @code
    UnsignedS DUTboardUserInfoByte;
    SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN, 0, DUTboardUserInfoByte, 0xA);
    @endcode

    @par See Also

    - @ref BoardIDTestMethod "BoardIDTest method" - Board ID Test Method
    - @ref ReadDUTBoardInfo() - read DUT board ID struct
    - @ref WriteDUTBoardInfo() - write DUT board IDProm user data
    */
    static void ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData);
    /** See @ref ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData) "ReadDUTBoardInfo()" */
    static void ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS& Count, UnsignedS1D& Data, const UnsignedS1D& SimulatedData);

    /**
    @par Synopsis

    - SYS.WriteDUTBoardInfo (IDProm, Address, Data);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ DUTBoardIDPromS IDProm }
        @cell{ I }
        @stackcell8{ #DUT_BOARD_MAIN, #DUT_BOARD_AUX1, #DUT_BOARD_AUX2,
                #DUT_BOARD_AUX3, #DUT_BOARD_AUX4,
                #DUT_BOARD_AUX5, #DUT_BOARD_AUX6,
                #DUT_BOARD_AUX7 }
        @stackcell2{ X,X}
        @stackcell8{ X,X,X,X,X,X,X,X }
        @stackcell8{ X,X,X,X,X,X,X,X }
      @endrow
      @startrow
        @cell{ UnsignedS& Address }
        @cell{ I }
        @cell{ The address to write data to }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @stackcell2{ UnsignedS& Data, UnsignedS1D& Data}
        @stackcell2{ I, I}
        @cell{ The data to write to the IDProm }
        @stackcell2{ X, X }
        @stackcell2{ X, X }
        @stackcell2{ X, X }
      @endrow
    @endtable

    @par Description

    This statement allows the user to write user data to the DUT board IDProm.
    This data is stored in memory space outside of that used by the
    ReadDUTBoardInfo() and the @ref BoardIDTestMethod "BoardIDTest method".

    The DUT board ID EEPROM user data can be read to using
    @ref ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData) "ReadDUTBoardInfo()".

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ IDProm }
        @cell{ A DUT board IDProm.
                - #DUT_BOARD_MAIN -
                MAIN on X-Series\, I2c 0 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX1 -
                AUX on X-Series\, I2c 1 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX2 -
                unused on X-Series\, I2c 2 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX3 -
                unused on X-Series\, I2c 3 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX4 -
                unused on X-Series\, I2c 4 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX5 -
                unused on X-Series\, I2c 5 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX6 -
                unused on X-Series\, I2c 6 on Diamond<sub>X</sub>/DxV.
                - #DUT_BOARD_AUX7 -
                unused on X-Series\, I2c 7 on Diamond<sub>X</sub>/DxV. }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ The address to write data to. The addresses start from 0 in the available user memory space.}
      @endrow
      @startrow
        @cell{ Data }
        @cell{ The data to write to the IDProm. Each byte of data is from a separate UnsignedS, right justified. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the EEPROM, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions

    There are limitations on the available ID EEPROM user data space, see
    @ref IDEEPROMUserSpace "ID EEPROM user data space".

    @par Errors
    None

    @par Examples
    @code
    UnsignedS DUTboardUserInfoByte;
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, 0, DUTboardUserInfoByte);
    @endcode

    @par See Also

    - @ref BoardIDTestMethod "BoardIDTest method" - Board ID Test Method
    - @ref ReadDUTBoardInfo() - read DUT board ID struct
    - @ref ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData) "ReadDUTBoardInfo()" - read DUT board IDProm user data
    */
    static void WriteDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS& Data);
    /** See @ref WriteDUTBoardInfo() */
    static void WriteDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS1D& Data);

/**
    @par Synopsis

    - Info = SYS.TesterBoardInfo (Crate, Slot, SlotValid);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ const TesterCrateS Crate }
        @cell{ I }
        @stackcell2{ #RACK_CRATE, #TESTHEAD_CRATE }
        @stackcell2{ X, X }
        @stackcell2{ X, X }
        @stackcell2{ X, X }
      @endrow
      @startrow
        @cell{ const IntS Slot }
        @cell{ I }
        @cell{ Slot number }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ const BoolS SlotValid }
        @cell{ O }
        @cell{ True if a board is installed in the slot }
        @cell{ X}
        @cell{ X}
        @cell{ X}
      @endrow
      @startrow
        @cell{ BoardInfoStruct }
        @cell{ O }
        @cell{ A structure containing board information
                for the specified crate and slot }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement allows the user to obtain board information if a board
    is installed in the specified crate and specified slot. <br>
    For test programs that utilize instancing, this API executes for each instance and
    returns board information specific to that instance. Note that two separate instances
    may return the same board information for the same slot, indicating that they share
    portions of the selected slot due to hardware segmentation.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Crate }
        @cell{ A tester crate type
                - #RACK_CRATE - DMMs, RF generators, etc.
                - #TESTHEAD_CRATE - Instrumentation crate.  }
      @endrow
      @startrow
        @cell{ IntS Slot }
        @cell{ Slot number }
      @endrow
      @startrow
        @cell{ BoolS SlotValid }
        @cell{ True if a board is installed in the slot }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A structure containing board information.
                - UnsignedS Prefix - An unsigned integer
                containing the 3-digit part number prefix.
                - UnsignedS PartNumber - An unsigned integer
                containing the 4-digit part number without the
                prefix.
                - UnsignedS Variation - An unsigned
                integer containing the board variation.
                - StringS Revision - A two-character string
                containing the board revision.
                - StringS SerialNumber - A string containing the board
                serial number.
                - StringS Date - A string
                containing the date the board EEPROM was last programmed.
                - StringS PartName - A string containing the board name.  }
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
    BoardInfoStruct Info = SYS.TesterBoardInfo( TESTHEAD_CRATE, 4, SlotValid );
    IO.Print (IO.Stdout, "DUT board %4d-%2d-%2d-%2s  %-30s was found!",
              Info.Prefix, Info.PartNumber, Info.Variation, Info.Revision, Info.PartName);
    @endcode

    @par See Also
    - GetHardwareType() - read the instrument name(s) for the board in the slot

    */
    static BoardInfoStruct TesterBoardInfo(const TesterCrateS& Crate, const IntS& Slot, BoolS& SlotValid);

   /**
    @par Synopsis

    - Info = SYS.GetHardwareType (Slot, SlotValid);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ const IntS Slot }
        @cell{ I }
        @cell{ Slot number }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ const BoolS SlotValid }
        @cell{ O }
        @cell{ True if a board is installed in the slot }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ StringS1D }
        @cell{ O }
        @cell{ A string array of hardware type names. }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement allows the user to obtain the hardware type names for a board
    installed in the specified slot. While many instruments return only one name
    string, some instruments (such as Multiwave or the SDU) report multiple
    string names to the output array.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ IntS Slot }
        @cell{ Slot number }
      @endrow
      @startrow
        @cell{ BoolS SlotValid }
        @cell{ True if a board is installed in the slot }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string array containing one or more names of hardware
                types for the board in the specified test head slot.  }
      @endrow
    @endtable

    The following are the hardware type name strings returned, for Diamond<sub>X</sub>-Series hardware:

    @starttable
      @startrow
        @header{ Diamond<sub>X</sub>, DxV Series Instrument }
        @header{ Hardware Types returned }
      @endrow
      @startrow
        @cell{ AT1<sub>x</sub> }
        @cell{ AT1x, AT1xDIGITAL, AT1xDC }
      @endrow
      @startrow
        @cell{ ATMP<sub>x</sub> }
        @cell{ QTMP }
      @endrow
      @startrow
        @cell{ DCTM<sub>x</sub> }
        @cell{ DCTMAC_MTX, DCTMDC_MTX }
      @endrow
      @startrow
        @cell{ DIG-HSB }
        @cell{ DIGHSB_BASELINE_3, DIGHSBCLK }
      @endrow
      @startrow
        @cell{ DMM }
        @cell{ DMM34401A, DMM34461A or DMM3458A }
      @endrow
      @startrow
        @cell{ DPIN96 }
        @cell{ DD1096_32 or DD1096_64 }
      @endrow
      @startrow
        @cell{ DPS16 }
        @cell{ DPS16 }
      @endrow
      @startrow
        @cell{ DPS1<sub>x</sub> }
        @cell{ DPS1, DPS1CBIT }
      @endrow
      @startrow
        @cell{ DragonRF }
        @cell{ HMM, RF32 }
      @endrow
      @startrow
        @cell{ FPVI<sub>x</sub> }
        @cell{ QFVI }
      @endrow
      @startrow
        @cell{ FPVI }
        @cell{ FPVI }
      @endrow
      @startrow
        @cell{ GX1<sub>x</sub> }
        @cell{ GX1 or GX1_256 }
      @endrow
      @startrow
        @cell{ HCVI }
        @cell{ HCVI }
      @endrow
      @startrow
        @cell{ HDVI }
        @cell{ HDVI }
      @endrow
      @startrow
        @cell{ HPVI<sub>x</sub> }
        @cell{ HVVI }
      @endrow
      @startrow
        @cell{ HSI1<sub>x</sub> }
        @cell{ HSI1x_TX }
      @endrow
      @startrow
        @cell{ HSI2<sub>x</sub> }
        @cell{ HSI2x_TX }
      @endrow
      @startrow
        @cell{ HSIO }
        @cell{ HSIO_TX }
      @endrow
      @startrow
        @cell{ MP1<sub>x</sub> }
        @cell{ MP1 }
      @endrow
      @startrow
        @cell{ Multiwave }
        @cell{ AWGMW, DIGMW }
      @endrow
      @startrow
        @cell{ Nighthawk }
        @cell{ AWGNH, DIGNH, RFNH, RFNHCLK }
      @endrow
      @startrow
        @cell{ PD1 }
        @cell{ PD1 }
      @endrow
      @startrow
        @cell{ PD2 }
        @cell{ PD2 }
      @endrow
      @startrow
        @cell{ PD3<sub>x</sub> }
        @cell{ PD3x }
      @endrow
      @startrow
        @cell{ PMVI<sub>x</sub> }
        @cell{ PMVIx, PMVIxCBIT }
      @endrow
      @startrow
        @cell{ PXI_M9037A }
        @cell{ AWGKS }
      @endrow
      @startrow
        @cell{ PRISM }
        @cell{ AWGPRISM, DIGPRISM, AWGPRISM_VCM, DIGPRISM_VCM, AWGPRISM_ALT, DIGPRISM_ALT, AWGPRISM_VCM_ALT, DIGPRISM_VCM_ALT }
      @endrow
      @startrow
        @cell{ Raven }
        @cell{ RAVEN }
      @endrow
      @startrow
        @cell{ RedDragon }
        @cell{ RED_DRAGON }
      @endrow
      @startrow
        @cell{ SDU }
        @cell{ SDUCBIT, SDUP5V, SDUN5V, SDUR5V, SDUP12V, SDUP15V, SDUN15V, SDUP48V, SDUI2C, SDUSPI, SDUCAL, SDUABUS, SDUIO, SDUSYNC, SYSTEM, SYSTRIGIN, SYSTRIGOUT }
      @endrow
      @startrow
        @cell{ SWG }
        @cell{ SWGHSB, SWGHSBCLK }
      @endrow
      @startrow
        @cell{ VIS16 }
        @cell{ VIS16 }
      @endrow
      @startrow
        @cell{ VI1<sub>x</sub> }
        @cell{ VI1 }
      @endrow
      @startrow
        @cell{ VI100 }
        @cell{ VI100_16 or VI100_32 }
      @endrow
      @startrow
        @cell{ WDSP }
        @cell{ WDSPDIG }
      @endrow
    @endtable

    The following are the hardware type name strings returned, for X-Series hardware:

    @starttable
      @startrow
        @header{ X-Series Instrument }
        @header{ Hardware Types returned }
      @endrow
      @startrow
        @cell{ AWGHR }
        @cell{ AWGHR, AWGHRCLK }
      @endrow
      @startrow
        @cell{ DCTM }
        @cell{ DCTM }
      @endrow
      @startrow
        @cell{ DIGHR }
        @cell{ DIGHR, DIGHRCLK }
      @endrow
      @startrow
        @cell{ DIG-HSB }
        @cell{ DIGHSB, DIGHSBCLK, DIGHSB_BASELINE_3 }
      @endrow
      @startrow
        @cell{ DMM }
        @cell{ DMM34401A, DMM34461A or DMM3458A }
      @endrow
      @startrow
        @cell{ DragonRF }
        @cell{ HMM, RF32 }
      @endrow
      @startrow
        @cell{ FX1 }
        @cell{ FX1 }
      @endrow
      @startrow
        @cell{ FX2 }
        @cell{ FX2 }
      @endrow
      @startrow
        @cell{ FX-HS }
        @cell{ FXHS }
      @endrow
      @startrow
        @cell{ FX-HV }
        @cell{ FXHV }
      @endrow
      @startrow
        @cell{ FX-TMP }
        @cell{ FXTMP, FXCBIT }
      @endrow
      @startrow
        @cell{ HCOVI }
        @cell{ HCOVI, HCOVICBIT }
      @endrow
      @startrow
        @cell{ HPRF DI }
        @cell{ THOR_RF, HPRFDICBIT }
      @endrow
      @startrow
        @cell{ HSIO }
        @cell{ HSIO_RX, HSIO_TX }
      @endrow
      @startrow
        @cell{ HVVI }
        @cell{ HVVI }
      @endrow
      @startrow
        @cell{ OVI }
        @cell{ OVI, OVICBIT }
      @endrow
      @startrow
        @cell{ PADPS1 }
        @cell{ PADPS1 }
      @endrow
      @startrow
        @cell{ PXI_M9037A }
        @cell{ AWGKS }
      @endrow
      @startrow
        @cell{ QFVI }
        @cell{ QFVI }
      @endrow
      @startrow
        @cell{ QTMP }
        @cell{ QTMP }
      @endrow
      @startrow
        @cell{ RedDragon }
        @cell{ RED_DRAGON }
      @endrow
      @startrow
        @cell{ RF16, XRF }
        @cell{ RF16 }
      @endrow
      @startrow
        @cell{ SSBA }
        @cell{ ABUS, SSBASYNC, SYSTEM, SYSTRIGIN, SYSTRIGOUT, XIO }
      @endrow
      @startrow
        @cell{ SWG }
        @cell{ SWGHSB, SWGHSBCLK }
      @endrow
      @startrow
        @cell{ VI16 }
        @cell{ VI16 }
      @endrow
      @startrow
        @cell{ VI16B }
        @cell{ VI16B }
      @endrow
      @startrow
        @cell{ VS1K }
        @cell{ VS1K }
      @endrow
      @startrow
        @cell{ WDSP }
        @cell{ WDSPDIG }
      @endrow
    @endtable

    @note
    For rack inventory instruments the instrument name is returned for the given slot, for example RFE_GEN_SGMA_6G, RFE_GEN_SGMA_12G, ... HP34401A, HP3458A, etc.

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples

    @code
    BoolS SlotValid = false;
    StringS1D InstrumentFound = SYS.GetHardwareType( 7, SlotValid );
    if ( SlotValid ) {
        for (RStringS1DIter instr = InstrumentFound.Begin(); ! instr.End(); ++instr) {
            std::cout << "Instrument: " << *instr << std::endl;
        }
    }   
    @endcode

    @par See Also

    - TesterBoardInfo() - Read a struct of board info
    - @ref Adapterboard::GetPinInfo() "Adapterboard GetPinInfo()" - read info on the pin, including the board slot and channel

    */
    static StringS1D GetHardwareType( const IntS& Slot, BoolS& SlotValid);

    /**
    @par Synopsis

    - Name = SYS.GetTesterName();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The name of the tester or simulator }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the name of the tester or simulator. If Instancing is used, the returned 
    string includes <.InstanceNumber>. For example, 'MyTesterName.3' represents the fourth Instance.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string containing the name of the tester or simulator. }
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
    StringS Tester = SYS.GetTesterName();
    @endcode

    @par See Also
    - TesterSimulated() - returns true if not on hardware
    - GetTesterOS() - get the tester operating system name
    */
    static StringS GetTesterName();

    /**
    @par Synopsis

    - Name = SYS.GetTesterOS();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
     @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The name of the tester OS }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the name of the tester operating system (OS).

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string containing the name of the tester OS. }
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
    StringS TesterOS = SYS.GetTesterOS();
    @endcode

    @par See Also
    - GetTesterName() - get the name of the tester
    - TesterSimulated() - get true if not on hardware
    */
    static StringS GetTesterOS();

    /**
    @par Synopsis

    - Name = SYS.GetTesterBuildNumber();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
     @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The current build number }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the build number for the version of Unison in which the current test program is loaded.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A StringS with the current build number. }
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
    StringS BuildNumber = SYS.GetTesterBuildNumber();
    @endcode

    @par See Also
    - GetTesterName() - get the name of the tester
    - TesterSimulated() - get true if not on hardware
    */
    static StringS GetTesterBuildNumber();

    /**
    @par Synopsis

    - Type = SYS.GetTestHeadType();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The name of the test head type }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the name of the test head type.
    @note DMDx is returned for Diamond<sub>X</sub>.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string containing the name of the test head type (e.g. LX\, MX\, EX\, DMD\, DMDx and DxV). }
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
    StringS Type = SYS.GetTestHeadType();
    @endcode

    @par See Also
    - GetTesterOS() - get the name of the tester operating system
    - TesterSimulated() - return true if not on hardware
    */
    static StringS GetTestHeadType();

    /**
    @par Synopsis

    - Name = SYS.GetProgramFileName();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The file name of the loaded test program }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the file name of the loaded test program.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string containing the file name of the loaded test program. }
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
    StringS Name = SYS.GetProgramFileName();
    @endcode

    @par See Also

    - GetProgramPath() - returns the program load path.
    */
    static StringS GetProgramFileName();

    /**
    @par Synopsis

    - Path = SYS.GetProgramPath();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The path where the files of the loaded program reside }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the path where the files of the loaded
    program reside.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string containing the program load path. }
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
    StringS Path = SYS.GetProgramPath();
    @endcode

    @par See Also

    - GetProgramFileName() - returns the program file name.

    */
    static StringS GetProgramPath();

    /** @} */
    /** @addtogroup SYSTEM_Callback System Callback
    @{
    @ingroup SYSTEM
    */
    /**
    @par Synopsis

    - Context = SYS.GetProgramContext();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ ObjectSL }
        @cell{ O }
        @cell{ The list of objects representing the program context. }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the current program context as a list of
    objects representing the traversal from a flow down to a test block. This
    routine is useful to determine the program context from a driver callback
    handler, but it's not limited to that.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A list of objects representing the current program context. }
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
    ObjectSL Context = SYS.GetProgramContext();
    @endcode

    @par See Also

    - GetStatementName() - returns the name of the current instrument or BIF statement.
    - InstallDriverCallbackHandler() - installs a driver callback handler.
    */
    static ObjectSL GetProgramContext();

    /**
    @par Synopsis

    - Name = SYS.GetStatementName();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS }
        @cell{ O }
        @cell{ The name of the current statement. }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This routine returns the name of the current instrument or BIF
    statement. It's intended for use in a driver callback handler.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A string holding the name of the current instrument
                of BIF statement. The returned string will be
                invalid if called outside a callback handler. }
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
    void MyCallbackHandler() {
        ObjectSL Context = SYS.GetProgramContext();
        StringS Statement = SYS.GetStatementName();
        ...
    }
    ...
    // Install the handler:
    SYS.InstallDriverCallbackHandler(MyCallbackHandler);

    @endcode

    @par See Also

    - GetProgramContext() - returns the program context.
    - InstallDriverCallbackHandler() - installs a driver callback handler.
    */
    static StringS GetStatementName();

    /**@} */

    /** @addtogroup SYSTEM_Inventory
    @{
    @ingroup SYSTEM
    */
    /**
    @par Synopsis

    - Bin = SYS.GetSoftwareBin();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ IntM }
        @cell{ O }
        @cell{ The software bin per site }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the current software bins per site. A negative
    one (-1) is returned for all sites which are not being tested or have
    not been binned yet.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ The current software bin per site }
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
    IntM Bin = SYS.GetSoftwareBin();
    @endcode

    @par See Also
    - Bin object
    */
    static IntM GetSoftwareBin();

/// @cond DoNotProcess
    /**
    @par Synopsis

    - Value = SYS.ModuleIMAMode();

    @starttable
      @startrow

        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ true or false }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the current status of MIMA (Module IMA) mode.
    A tester is normally SIMA (System IMA) mode unless configured in MIMA mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ The statement will return true if running in a valid MIMA mode
                and otherwise the statement will return false. }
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
    if (SYS.ModuleIMAMode()) {
        IntS NumModules = SYS.GetNumberOfIMAModules();
        if (SYS.IMAHost()) {    // I'm the host process
        }
        else {                  // I'm one of the IMA modules
            IntS ModuleNum = SYS.GetIMAModuleNumber();
        }
    }
    @endcode

    @par See Also

    - GetNumberOfIMAModules() - Returns number of MIMA modules.
    - GetIMAModuleNumber() - Returns MIMA module number.
    - IMAHost() - Returns if running on the IMA host computer.
    */
    static BoolS ModuleIMAMode();
/// @endcond

/// @cond DoNotProcess
    /**
    @par Synopsis

    - Value = SYS.IMAHost();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ true or false }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns true if running in MIMA (Module IMA) mode on the IMA 
    host computer. In MIMA mode the test program runs on multiple computers, the 
    host computer and an array of IMA module computers.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ The statement will return true if running on the IMA host computer 
                and otherwise the statement will return false. }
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
    if (SYS.ModuleIMAMode()) {
        IntS NumModules = SYS.GetNumberOfIMAModules();
        if (SYS.IMAHost()) {    // I'm the host process
        }
        else {                  // I'm one of the IMA modules
            IntS ModuleNum = SYS.GetIMAModuleNumber();
        }
    }   
    @endcode

    @par See Also

    - ModuleIMAMode() - Returns if the program is running in MIMA mode.
    - GetNumberOfIMAModules() - Returns number of MIMA modules.
    - GetIMAModuleNumber() - Returns MIMA module number.
    */
    static BoolS IMAHost();
/// @endcond

/// @cond DoNotProcess
    /**
    @par Synopsis

    - Value = SYS.GetNumberOfIMAModules();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ IntS }
        @cell{ O }
        @cell{ Zero or greater integer number. }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the number of IMA modules when running in MIMA (Module IMA) 
    mode. A tester is normally SIMA (System IMA) mode unless configured in MIMA mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ The statement will return positive number if in a valid MIMA module 
                test program and otherwise the statement will return zero. }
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
    if (SYS.ModuleIMAMode()) {
        IntS NumModules = SYS.GetNumberOfIMAModules();
        if (SYS.IMAHost()) {    // I'm the host process
        }
        else {                  // I'm one of the IMA modules
            IntS ModuleNum = SYS.GetIMAModuleNumber();
        }
    }    
    @endcode

    @par See Also

    - ModuleIMAMode() - Returns if the program is running in MIMA mode.
    - GetIMAModuleNumber() - Returns MIMA module number.
    - IMAHost() - Returns if running on the IMA host computer.
    */
    static IntS GetNumberOfIMAModules();
/// @endcond

/// @cond DoNotProcess
    /**
    @par Synopsis

    - Value = SYS.GetIMAModuleNumber();

    @starttable
      @startrow

        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ IntS }
        @cell{ O }
        @cell{ Negative one (-1) or greater integer number. }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the IMA module number when running on a module computer 
    in MIMA (Module IMA) mode. A tester is normally SIMA (System IMA) mode unless 
    configured in MIMA mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ The statement will return zero or a positive number when running 
                in a valid MIMA module computer and otherwise the statement will 
                return negative one (-1). }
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
    if (SYS.ModuleIMAMode()) {
        IntS NumModules = SYS.GetNumberOfIMAModules();
        if (SYS.IMAHost()) {    // I'm the host process
        }
        else {                  // I'm one of the IMA modules
            IntS ModuleNum = SYS.GetIMAModuleNumber();
        }
    }   
    @endcode

    @par See Also

    - ModuleIMAMode() - Returns if the program is running in MIMA mode.
    - GetNumberOfIMAModules() - Returns number of MIMA modules.
    - IMAHost() - Returns if running on the IMA host computer.
    */
    static IntS GetIMAModuleNumber();
/// @endcond

        /**
        @par Synopsis

        - Value = SYS.GetNumberOfInstances();

        @starttable
          @startrow
            @header{ Return }
            @header{ In/Out }
            @header{ Values }
            @header{ X-Series }
            @header{ Diamond<sub>X</sub> }
            @header{ DxV }
          @endrow
          @startrow
            @cell{ IntS }
            @cell{ O }
            @cell{ integer number }
            @emptycell
            @cell{ X }
            @cell{ X }
          @endrow
        @endtable

        @par Description

        This statement returns the number of Instances of the test program. If Instancing is not used, it returns 0.

        @starttable
          @startrow
            @header{ Argument }
            @header{ Description }
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Returns the number of Instances. }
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
        IntS NumInstances = SYS.GetNumberOfInstances();
        @endcode

        @par See Also

        - GetInstanceNumber() - Returns instance number.
        */
        static IntS GetNumberOfInstances();

        /**
        @par Synopsis

        - Value = SYS.GetInstanceNumber();

        @starttable
          @startrow

            @header{ Return }
            @header{ In/Out }
            @header{ Values }
            @header{ X-Series }
            @header{ Diamond<sub>X</sub> }
            @header{ DxV }
          @endrow
          @startrow
            @cell{ IntS }
            @cell{ O }
            @cell{ integer number }
            @emptycell
            @cell{ X }
            @cell{ X }
          @endrow
        @endtable

        @par Description

        This statement returns the Instance number of the Unison session, starting at 0. If Instancing is not used, it returns -1.

        @starttable
          @startrow
            @header{ Argument }
            @header{ Description }
          @endrow
          @startrow
            @cell{ Return }
            @cell{ Returns the Instance number of the Unison session. }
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
        IntS InstanceNum = SYS.GetInstanceNumber();
        @endcode

        @par See Also

        - GetNumberOfInstances() - Returns number of sotware Instances.
        */
        static IntS GetInstanceNumber();
        /** @} */

        // Sync References
    /** @defgroup SYSTEM_SyncRefs Sync References
    @{
    @ingroup SYSTEM
    This section includes routines for obtaining information about
    a Sync Reference and connecting system board triggers to the Sync Reference.

    The Sync Reference concept provides a portable solution for
    handling of trigger paths. The 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>
             allows the user to define
    Sync Reference setup objects that can be used as entry objects for tests. There
    are two types of Sync References - pattern-controlled and pin-controlled.
            
    All instruments that support triggers can be connected to Sync
    References by name. The corresponding driver obtains from the system
    the information about the physical trigger path, and connects the instrument to
    drive it or receive from it.

    The following tester resources are available in the Package Tool
    for handling system board triggers: SYSTRIGOUT_1..SYSTRIGOUT_8 for output
    triggers and SYSTRIGIN_1..SYSTRIGIN_8 for input triggers. The sync bus line that
    is connected to the trigger is determined at runtime during Sync Reference
    object resolution.
    */
    /**
    @par Synopsis

    - SYS.ConnectSyncRef(Pins, SyncRef);
    - SYS.ConnectSyncRef(Pins, SyncRef, SyncRefSource);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board pins to connect }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ StringS SyncRef }
        @cell{ I }
        @cell{ A Sync reference name }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ SyncRefSourceTypeS SyncRefSource }
        @cell{ I }
        @stackcell2{ #SYNC_REF_SOURCE_CPU, #SYNC_REF_SOURCE_SEQUENCE }
        @stackcell2{ X,X }
        @stackcell2{ X, }
    @stackcell2{ X, }
      @endrow
    @endtable

    @par Description
              
    This statement connects the system board (SSBI or THCTL/SDU) trigger
    signal to drive (using a pin connected to a SYSTRIGOUT resource) 
    the selected Sync Reference or to receive (using a pin connected to
    a SYSTRIGIN resource) from the selected Sync Reference.
              
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ System board SYSTRIGOUT or SYSTRIGIN pins }
      @endrow
      @startrow
        @cell{ SyncRef }
        @cell{ The name of a system- or user-controlled Sync Reference }
      @endrow
      @startrow
        @cell{ SyncRefSource }
        @cell{ SyncRef can be triggered/received by CPU or Sequence.  
                If not specified\, #SYNC_REF_SOURCE_CPU will be used. }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    SYSTRIGIN and SYSTRIGOUT work on Diamondx test systems with DPIN96 in the AdapterBoard object.

    @par Errors
              
    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples

    @code
    SYS.ConnectSyncRef(SysTrigPin, "MySyncRef");
    SYS.GenerateTrigger(SysTrigPin);
    @endcode

    @par See Also
            
    - DisconnectSyncRef() - disconnects a system board from the specified Sync Reference.
    */
    static void ConnectSyncRef(const PinML &Pins, const StringS &SyncRef, const SyncRefSourceTypeS& Source = SYNC_REF_SOURCE_CPU);

    /**
    @par Synopsis

    - SYS.DisconnectSyncRef(Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board pins }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement disconnects the selected system board (SSBI or THCTL/SDU)
    trigger signals from the Sync Reference.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ System board pins to disconnect }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples
    @code
    SYS.ConnectSyncRef(SysTrigPin, "MySyncRef");
    SYS.GenerateTrigger(SysTrigPin);
    SYS.DisconnectSyncRef(SysTrigPin);
    @endcode

    @par See Also

    - ConnectSyncRef() - connects a system board trigger to the specified Sync Reference.
    */
    static void DisconnectSyncRef(const PinML &Pins);

    /**
    @par Synopsis

    - SYS.GenerateTrigger(Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board SYSTRIGOUT pins }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement forces the system board to generate a trigger on
    the specified pins (using a pin connected to a SYSTRIGOUT resource).
    Use SYS.ConnectSyncRef() to specify the SyncReference context.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ System board pins }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples
    @code
    SYS.ConnectSyncRef(SysTrigOutPin, "MySyncRef");
    SYS.GenerateTrigger(SysTrigOutPin);
    @endcode

    @par See Also

    - ConnectSyncRef() - connects a system board trigger to the specified Sync Reference
    */
    static void GenerateTrigger(const PinML &Pins);

    /**
    @par Synopsis

    - Result = SYS.ReadTriggerState(Pins, SimulatedData);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board pins }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ BoolM1D SimulatedData }
        @cell{ I }
        @cell{ Simulated data }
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
      @endrow
      @startrow
        @cell{ BoolM1D Result  }
        @cell{ O }
        @cell{ Trigger status }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement reads the status of a trigger monitor circuit on the
    specified system board pins (using a pin connected to a SYSTRIGIN
    resource). Note that a trigger monitor circuit is latching.
        
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ The input trigger pins (SYSTRIGIN) for a system board. }
      @endrow
      @startrow
        @cell{ SimulatedData }
        @cell{ Simulated result }
      @endrow
      @startrow
        @cell{ Result }
        @cell{ A TRUE value shows that the trigger has occurred for the specified pin. }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples
    @code
    SYS.ClearTrigger(SysTrigIn);
    BoolM1D Result = SYS.ReadTriggerState(SysTrigIn, SimulatedData);
    @endcode

    @par See Also

    - ClearTrigger() - clears trigger detect status for a specified Sync Reference.
    */
    static BoolM1D ReadTriggerState(const PinML &Pins, const BoolM1D &SimulatedData);

    /**
    @par Synopsis

    - SYS.ClearTrigger(Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board pins }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement clears the trigger monitor circuit on the
    specified system board pins (using a pin connected to a SYSTRIGIN
    resource).

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ The input trigger pins (SYSTRIGIN) for a system board. }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples
    @code
    SYS.ClearTrigger(SysTrigIn);
    BoolM1D Result = SYS.ReadTriggerState(SysTrigIn, SimulatedData);
    @endcode

    @par See Also

    - ReadTriggerState() - checks that the trigger has occurred for a specified Sync Reference.
    */
    static void ClearTrigger(const PinML &Pins);

    /**
    @par Synopsis

    - State = SYS.GetTriggerConnectState(Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board trigger pins }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ SyncRefSourceTypeS SyncRefSource }
        @cell{ I }
        @stackcell2{ #SYNC_REF_SOURCE_CPU, #SYNC_REF_SOURCE_SEQUENCE }
        @stackcell2{ X,X }
        @stackcell2{ X,X }
    @stackcell2{ X,X }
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

    This statement returns the connection state of the given system board trigger.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ System board SYSTRIG_OUT or SYSTRIG_IN pins }
      @endrow
      @startrow
        @cell{ SyncRefSource }
        @cell{ SyncRef can be triggered/received by CPU or Sequence.
                If not specified\, #SYNC_REF_SOURCE_CPU will be used. }
      @endrow
      @startrow
         @cell{ Return }
         @startcell
             Connect state:
             - #CONNECT_ON indicates that the specified trigger is connected.
             - #CONNECT_OFF indicates that the specified trigger is not connected.
         @endcell
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors

    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples

    @code
    SYS.ConnectSyncRef(SysTrigPin, "MySyncRef");
    State = SYS.GetTriggerConnectState(SysTrigPin);
    @endcode

    @par See Also

    - <i>ConnectSyncRef()</i> - Connects a system board trigger to the specified Sync Reference.
    */
    static ConnectStateM   GetTriggerConnectState (const PinM&  Pin,  const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);
    /** See @ref GetTriggerConnectState() */
    static ConnectStateM1D GetTriggerConnectState (const PinML& Pins, const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);

    /**
    @par Synopsis

    - SyncRefs = SYS.GetTriggerSyncRef(Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ System board trigger pins }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ SyncRefSourceTypeS SyncRefSource }
        @cell{ I }
        @stackcell2{ #SYNC_REF_SOURCE_CPU, #SYNC_REF_SOURCE_SEQUENCE }
        @stackcell2{ X,X }
        @stackcell2{ X,X }
    @stackcell2{ X,X }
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
         @cell{ StringS1D }
         @cell{ O }
         @cell{ Sync Reference }
         @cell{ X }
         @cell{ X }
     @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the Sync Reference connected to the
    specified system board trigger pin. The return value will be invalid if no
    such connection has been established.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ System board SYSTRIG_OUT or SYSTRIG_IN pins }
      @endrow
      @startrow
        @cell{ SyncRefSource }
        @cell{ SyncRef can be triggered/received by CPU or Sequence.
                If not specified\, #SYNC_REF_SOURCE_CPU will be used. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A string per pin representing a Sync Reference defined in corresponding entry object for the test. }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors

    - #ERR_INVALID_PARAMETER     - An attempt is made to pass a parameter that is not valid.

    @par Examples

    @code
    SYS.ConnectSyncRef(SysTrigPin, "MySyncRef");
    StringS1D SyncRef = SYS.GetTriggerSyncRef(SysTrigPin);
    @endcode

    @par See Also

    - <i>ConnectSyncRef()</i> - Connects a system board trigger to the specified Sync Reference.
    */
    static StringS   GetTriggerSyncRef (const PinM&  Pin,  const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);
    /** See @ref GetTriggerSyncRef() */
    static StringS1D GetTriggerSyncRef (const PinML& Pins, const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);
    /** @} */

    // Calibration and Analog Buses
    /** @defgroup SYSTEM_Buses Calibration Bus and Analog Bus
    @{
    @ingroup SYSTEM
    This section includes the routines for access to the analog bus (of
    X-Series and Diamond<sub>X</sub>) and the calibration bus (of Diamond<sub>X</sub>).

    On the X-Series, the following tester resources are available in the
    Package Tool for handling analog bus connections to the DUT site.
    The calibration bus is brought up to the DUT site via the Analog bus
    for each crate. The format is ABUSC&lt;cage&gt;L&lt;line&gt; as
    shown in the following table.

    @starttable
      @startrow
        @header{ Resource }
        @header{ Cage }
        @header{ Analog Bus Line }
      @endrow
      @startrow
        @stackcell4{ ABUSC1L1, ABUSC1L2, ABUSC1L3, ABUSC1L4 }
        @stackcell4{ 1, 1, 1, 1 }
        @stackcell4{ 1, 2, 3, 4 }
      @endrow
      @startrow
        @stackcell4{ ABUSC2L1, ABUSC2L2, ABUSC2L3, ABUSC2L4 }
        @stackcell4{ 2, 2, 2, 2 }
        @stackcell4{ 1, 2, 3, 4 }
      @endrow
      @startrow
        @stackcell4{ ABUSC3L1, ABUSC3L2, ABUSC3L3, ABUSC3L4 }
        @stackcell4{ 3, 3, 3, 3 }
        @stackcell4{ 1, 2, 3, 4 }
      @endrow
      @startrow
        @stackcell4{ ABUSC4L1, ABUSC4L2, ABUSC4L3, ABUSC4L4 }
        @stackcell4{ 4, 4, 4, 4 }
        @stackcell4{ 1, 2, 3, 4 }
      @endrow
    @endtable

    On Diamond<sub>X</sub>, the following tester resources are available in the Package
    Tool for handling analog bus lines and calibration bus connections. The
    buses can be connected to the DUT site through each SDU board.
    - <b>SDUCAL</b> for each SDU is a DMM path represented by a single
    tester resource since the individual lines cannot be controlled
    independently. The user meter connections are to SDU pins labeled
    SDUCAL_MH and SDUCAL_ML.

    These resources are supported by the Resource and Analog pin
    types in the Adapter Board object.
    */

    /**
    @par Synopsis

    - SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2, RefPins = UTL_VOID);

    @starttable
      @startrow
        @header{ Instruments }
        @stackheader4{ A,B,U,S }
        @stackheader6{ S,D,U,C,A,L }
        @stackheader8{ D,M,M,3,4,5,8,A }
        @stackheader9{ D,M,M,3,4,4,0,1,A }
        @stackheader9{ D,M,M,3,4,4,6,1,A }
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderDPIN96
        @stackheaderGX1
        @stackheaderHCOVI
        @stackheaderQFVI
        @stackheaderFPVIxFPVI
        @stackheaderHCVI
        @stackheaderFXHS
        @stackheaderFXHV
        @stackheaderFX1
        @stackheaderFX2
        @stackheaderHDVI
        @stackheaderHPVIx
        @stackheaderOVI
        @stackheaderPADPS1
        @stackheaderPMVIx
        @stackheaderVI16
        @stackheaderVIS16
        @stackheaderVI1x
        @stackheaderVI100
      @endrow
      @startrow
        @cell{ Diamond<sub>X</sub> }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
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
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DxV }
        @emptycell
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
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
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
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ X-Series }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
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
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @newline
    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheader4{ A,B,U,S }
        @stackheader6{ S,D,U,C,A,L }
        @stackheader8{ D,M,M,3,4,5,8,A }
        @stackheader9{ D,M,M,3,4,4,0,1,A }
        @stackheader9{ D,M,M,3,4,4,6,1,A }
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderDPIN96
        @stackheaderGX1
        @stackheaderHCOVI
        @stackheaderQFVI
        @stackheaderFPVIxFPVI
        @stackheaderHCVI
        @stackheaderFXHS
        @stackheaderFXHV
        @stackheaderFX1
        @stackheaderFX2
        @stackheaderHDVI
        @stackheaderHPVIx
        @stackheaderOVI
        @stackheaderPADPS1
        @stackheaderPMVIx
        @stackheaderVI16
        @stackheaderVIS16
        @stackheaderVI1x
        @stackheaderVI100
      @endrow
      @startrow
        @cell{ PinML Pins1\, Pins2 }
        @cell{ I }
        @cell{ Instrument pins }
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
        @cell{ SYSConnectPathS Path1\, Path2 }
        @cell{ I }
        @stackcell5{ #SYS_PATH_INSTRUMENT, #SYS_PATH_DUT, #SYS_PATH_RIPPLE, #SYS_PATH_LOCAL, #SYS_PATH_INSTRUMENT_REPLACE }
        @stackcell5{  ,X, , , }
        @stackcell5{  ,X, , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X,X, , , }
        @stackcell5{ X,X, , , }
        @stackcell5{ X,X, , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X,X, , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{  , , , ,X}
        @stackcell5{ X,X, ,X, }
        @stackcell5{ X,X, ,X, }
        @stackcell5{ X,X, ,X, }
        @stackcell5{ X,X, ,X, }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, ,X, , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
        @stackcell5{  , , , ,X}
      @endrow
      @startrow
        @cell{ SYSConnectModeS Mode1\, Mode2 }
        @cell{ I }
        @stackcell22{ #SYS_DSP_MODE_SE, #SYS_DSP_MODE_SE_SHORTED, #SYS_DSP_MODE_DIFF, #SYS_DSP_MODE_DIFF_SHORTED, #SYS_DSP_MODE_DIFF_AC, #SYS_DSP_MODE_DIFF_AC_SHORTED, #SYS_DSP_MODE_PSEUDO_DIFF, #SYS_VI_MODE_LOCAL, #SYS_VI_MODE_REMOTE, #SYS_VI_MODE_REMOTE_HIZ, #SYS_VI_MODE_VM, #SYS_VI_MODE_SE, #SYS_VI_MODE_DIFF, #SYS_VI_MODE_DIFF_HIGH, #SYS_VI_MODE_DIFF_CME_HIGH, #SYS_DIGITAL_MODE_SE_SHORTED, #SYS_DMM_MODE_MEASURE_V, #SYS_DMM_MODE_MEASURE_I, #SYS_DMM_MODE_MEASURE_R2W, #SYS_DMM_MODE_MEASURE_R4W, #SYS_MODE_ABUS, #SYS_DIGITAL_MODE_LOCAL }
        @stackcell22{ , , , , , , , , , , , , , , , , , , , ,X, }
        @stackcell22{ , , , , , , , , , , , , , , , , , , , ,X, }
        @stackcell22{ , , , , , , , , , , , , , , , ,X,X,X,X, , }
        @stackcell22{ , , , , , , , , , , , , , , , ,X,X,X,X, , }
        @stackcell22{ , , , , , , , , , , , , , , , ,X,X,X,X, , }
        @stackcell22{X, ,X, , , , , , , , , , , , , , , , , , , }
        @stackcell22{X,X,X,X, , , , , , , , , , , , , , , , , , }
        @stackcell22{X,X,X, , , ,X, , , , , , , , , , , , , , , }
        @stackcell22{X,X,X, , , ,X, , , , , , , , , , , , , , , }
        @stackcell22{X, ,X, , , , , , , , , , , , , , , , , , , }
        @stackcell22{X,X,X,X,X,X, , , , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X,X,X,X, , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , , , , , ,X, , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , ,X, , , , ,X, , , , , ,X}
        @stackcell22{ , , , , , , ,X, , ,X, , , , ,X, , , , , ,X}
        @stackcell22{ , , , , , , ,X, , ,X, , , , ,X, , , , , ,X}
        @stackcell22{ , , , , , , ,X, , ,X, , , , ,X, , , , , ,X}
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X,X,X,X,X,X, , , , , , , , , }
        @stackcell22{ , , , , , , ,X,X,X,X, , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X,X, , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X,X, ,X, , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , ,X, , , , , , , , , , , , , , }
        @stackcell22{ , , , , , , , , , , ,X, ,X,X, , , , , , , }
      @endrow
      @startrow
        @cell{ PinML RefPins }
        @cell{ I }
        @cell{ Reference instrument pins }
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
      @endrow
    @endtable * - Not supported, but no fault will be set.

    @par Description

    This statement is used to establish a path between pins of different
    instruments using internal analog and calibration buses. The numbers of pins
    represented by the two pin arguments must be the same or one of them
    has to be a single pin. In the former case each pin of the first argument
    is connected to the corresponding pin of the other pin argument. The latter
    case is useful when the single pin is shared for all pins of the other
    party (e.g. a shared ripple path on VI boards).@newline
    There is no position dependence for the two connecting parties.
    Multiple such connections can be established at the same time as
    long as there are available system analog and calibration bus resources.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins1\, Pins2 }
        @cell{ Pins or pin groups of the following tester resources in the table above. }
      @endrow
      @startrow
        @cell{ Path1\, Path2 }
        @startcell
          A path to connect to the internal analog or calibration buses.
          Depending on the instrument, there may be up to three paths
          related to an instrument channel.
          - #SYS_PATH_INSTRUMENT connects the instrument.
          - #SYS_PATH_DUT connects the DUT.
          - #SYS_PATH_RIPPLE connects the ripple input of the instrument.
          - #SYS_PATH_LOCAL connects using the digital local bus.
          - #SYS_PATH_INSTRUMENT_REPLACE connects the instrument, which may replace an existing system connection.
        @endcell
      @endrow
      @startrow
        @cell{ Mode1\, Mode2 }
        @startcell
          Indicates the mode of the instrument. The second token indicates which generic interface will handle the connection - DSP, DIGITAL, VI (PPMU included).
          - #SYS_DSP_MODE_SE - the signal appears on one line as single-ended.
          - #SYS_DSP_MODE_SE_SHORTED - the signal appears on two lines as
            single-ended. This allows the other instrument to drive with remote sensing.
          - #SYS_DSP_MODE_DIFF - the signal appears on two lines as differential.
          - #SYS_DSP_MODE_DIFF_SHORTED - the signal appears on four lines
            as differential where the lines are shorted two by two. This allows
            two other instruments to drive with remote sensing.
          - #SYS_DSP_MODE_DIFF_AC - the signal appears on two lines as AC differential.
          - #SYS_DSP_MODE_DIFF_AC_SHORTED - the signal appears on four analog
            lines as AC differential where the lines are shorted two by two.
          - #SYS_DSP_MODE_PSEUDO_DIFF - the signal appears on two lines as differential. The signals of the two lines come from different sources.
          - #SYS_VI_MODE_LOCAL - there is a force signal on one line; the sense is connected internally for the instrument.
          - #SYS_VI_MODE_REMOTE - there are force and sense signals on two lines.
          - #SYS_VI_MODE_REMOTE_HIZ - there are force and sense signals on two lines in HIZ mode.
          - #SYS_VI_MODE_VM - there is a sense signal on one line.
          - #SYS_VI_MODE_SE - the signal appears on one line as single-ended.
          - #SYS_VI_MODE_DIFF - the signal appears on two lines as differential.
          - #SYS_VI_MODE_DIFF_HIGH - the differential signal appears on the two high sense lines of the pin pair instrument pins/RefPins. RefPins is required.
          - #SYS_VI_MODE_DIFF_CME_HIGH - the signal appears on the high sense line of the instrument pins. RefPins is required to be equal to the instrument pins.
            This allows to measure the differential common mode error of the instrument pins.
          - #SYS_DIGITAL_MODE_SE_SHORTED - the signal appears on two analog
            lines as single-ended. This allows the other instrument to drive
            with remote sensing. If a connection
            is made between two or more FX pins which all live on the same pincard,
            there will be no connection to the analog bus, the connection will only
            be made on the local bus on the pincard.
          - #SYS_DMM_MODE_MEASURE_V - measure voltage between two lines.
          - #SYS_DMM_MODE_MEASURE_I - measure current between two lines.
          - #SYS_DMM_MODE_MEASURE_R2W - measure resistance between two lines.
          - #SYS_DMM_MODE_MEASURE_R4W - measure resistance with four lines.
          - #SYS_MODE_ABUS - analog or calibration bus connection to the DUT - it may be
            one or more lines connected at a time, depending on the hardware capability.
          - #SYS_DIGITAL_MODE_LOCAL - Connect a digital pin to the calibration bus.
            - This mode is only applicable to FX digital resources. It will connect the FX digital pin to the local measure bus and connect the local measure bus to the high and low calibration bus lines.
            - In case the FX digital to DUT connection is closed, the DUT site will become connected to the calibration bus.
            - The FX1 PMU will not be connected via this mode as it has independent PPMU hardware. In contrast, FX2, FX-HS, and FX-HV (with integrated PE and PMU hardware) will.
            - Use of a PinML, with more than one pin, will produce a runtime error.
            - Use of a PinM (or a single pin PinML) with more than one site enabled, will connect all hardware resources simultaneously. To connect a single site, the user must iterate over the Active Sites.
            - If the PinM has hardware resources in multiple card cages and the other end of the connection is the DMM, a runtime error will be raised.
            @cond INTERNAL
          - #SYS_TAILOR_MODE_LOCAL - there is a force signal on one line; the sense is connected internally for the instrument. Valid for TAILOR.
          - #SYS_TAILOR_MODE_REMOTE - there are force and sense signals on two lines. Valid for TAILOR.
            @endcond
        @endcell
      @endrow
      @startrow
        @cell{ RefPins }
        @cell{ Reference Pins\, pin groups\, or combinations\, of the applicable tester resources.
               The differential pins is composed of the pin pairs Pins1/RefPins (with single ended Pins2) or Pins2/RefPins (with single ended Pins1).
               The resources for each Pins/RefPins pair must reside on the same hardware instrument. }
      @endrow
    @endtable


    @cond INTERNAL
    SYS_PATH_INSTRUMENT also applies to Tailor
    @endcond

    @note Not all DMM measure modes are supported on all system types, see
          @ref DMM_Enums "DMM Measure Modes".

    @note VIS16, VI1<sub>x</sub>, VI100 and HCVI connections to the DMM only supports measure V.

    @note For VI100 and HCVI, @ref UTL_VI::Initialize() "VI.Initialize()" will not clear the system connection set by this statement.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the AnalogCalBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax, or pass RefPins which does not constitue a valid pin pairs Pins/RefPins.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter that is not valid for the specified pins.
    - #ERR_RESOURCE_UNAVAILABLE - All system analog and calibration bus resources are already in use.

    @par Examples

    @code
        // Connect instruments to the DMM:
        SYS.Connect(  viPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect( viPin, dmmPin );
        SYS.Connect( awgPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect( awgPin, dmmPin );
        SYS.Connect( dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_I,
                     dspPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE_SHORTED );
        SYS.Disconnect( dspPin, dmmPin );

        // Bring the DMM to the DUT - same on X-Series, just different pins:
        SYS.Connect( dutPin, SYS_PATH_DUT       , SYS_MODE_ABUS,
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect( dutPin, dmmPin );

        // Do DC measurements on digital and DSP DUT pins outside of the CPMU and VI syntax:
        SYS.Connect( digPin, SYS_PATH_DUT       , SYS_DIGITAL_MODE_SE_SHORTED,
                      viPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE );
        SYS.Disconnect( digPin, viPin );

        // Connect an AWG to a VI ripple input:
        SYS.Connect( awgPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                      viPin, SYS_PATH_RIPPLE    , SYS_VI_MODE_DIFF );
        SYS.Disconnect( awgPin, viPin );

        // Load one VI with another for self test purposes:
        SYS.Connect( forceVPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                     forceIPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL );
        SYS.Disconnect( forceVPin, forceIPin );
        SYS.Connect(  viPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect( viPin, dmmPin );
        SYS.Connect( awgPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect( awgPin, dmmPin );

        // Bring the DMM to the DUT - same on X-Series, just different pins:
        SYS.Connect( dutPin, SYS_PATH_DUT       , SYS_MODE_ABUS,
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V );
        SYS.Disconnect( dutPin, dmmPin );

        // Do DC measurements on digital and DSP DUT pins outside of the CPMU and VI syntax:
        SYS.Connect( digPin, SYS_PATH_DUT, SYS_DIGITAL_MODE_SE_SHORTED,
                      viPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE );
        SYS.Disconnect( digPin, viPin );
        SYS.Connect( awgPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                      viPin, SYS_PATH_RIPPLE    , SYS_VI_MODE_DIFF );
        SYS.Disconnect( awgPin, viPin );
        SYS.Connect( forceVPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                     forceIPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL );
        SYS.Disconnect( forceVPin, forceIPin );

        // Connect instruments to the DMM with alteration to existing system connection on the VI instrument
        VI.Connect( viPin1+viPin2, VI_TO_DUT, VI_MODE_REMOTE ); // connects viPin1 and viPin2 to DUT
        SYS.Connect( viPin1, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE,
                     dmmPin, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V ); // connects viPin1 to system DMM, viPin1 and viPin2 are still connected to DUT
        SYS.Connect( dmmPin, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V,
                     viPin2, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE ); // connects viPin2 to system DMM, viPin1 is disconnect from DMM
        SYS.Disconnect( viPin2, dmmPin ); // viPin2 is disconnected from DMM, dmmPin is disconnected

        SYS.Connect( viPin1, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,
                     dmmPin, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V,
                     viPin2 ); // connects viPin1 and viPin2 to system DMM, and both of them are still connected to DUT
        SYS.Connect( dmmPin, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V,
                     viPin2, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH,
                     viPin1 ); // connects viPin1 and viPin2 to system DMM, and both of them are still connected to DUT
        SYS.Disconnect( viPin2, dmmPin ); // viPin1 and viPin2 are disconnected from DMM, dmmPin is disconnected

        SYS.Connect( viPin1, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH,
                     dmmPin, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V,
                     viPin1 ); // connects viPin1 to system DMM, viPin1 and viPin2 are still connected to DUT
        SYS.Connect( dmmPin, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V,
                     viPin2, SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH,
                     viPin2 ); // connects viPin2 to system DMM, viPin1 is disconnected from DMM
        SYS.Disconnect( viPin2, dmmPin ); // viPin2 is disconnected from DMM, dmmPin is disconnected
        VI.Disconnect( viPin1 + viPin2 ); // disconnects viPin1 and viPin2 from DUT
    @endcode
    <br>
    @code
        // Connect digital pin to DMM
        PinML digPin = "fxDigPin";
        PinM dmmPin = "dvm";
        // note: assumes that digPin is single site, otherwise ActiveSites should be limited to 1 site.

        DIGITAL.Connect( digPin, DIGITAL_DCL_TO_DUT ); // Connect driver to DUT
        SYS.Connect( digPin, SYS_PATH_DUT       , SYS_DIGITAL_MODE_LOCAL,   // sets up the digital side of the connection
                     dmmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V ); // connects DVM side on SSBA

        // set up the DMM
        DMM.Initialize( dmmPin );    // set up the DMM driver
        DMM.SetMeasureSamples( dmmPin, 10 );   // read 10 times

        // set up the digital pin
        FloatM expected_measure = 4.5V;
        DIGITAL.SetVih( digPin, expected_measure );
        DIGITAL.SetDriveMode( digPin, DIGITAL_DRV_MODE_HIGH );

        // do the reading
        FloatM measure;
        DMM.Measure( dmmPin, 6.0V, 1uV, measure, expected_measure );

        // datalog the reading
        TMResultM testResult = DLOG.Value( digPin, measure, expected_measure - 37mV, expected_measure + 37mV, "V", "Vih" );

        // remove the connection
        SYS.Disconnect( digPin, dmmPin );     // remove the connection on both ends of the cal bus
        DIGITAL.Disconnect( digPin, DIGITAL_ALL_PATHS );    // disconnect driver from DUT
    @endcode

    @par See Also

    - Disconnect() - disconnects instrument pins.
    - DisconnectAll() - disconnects all instrument pins.
    - GetConnectState() - returns instrument pin connections.
    */
    static void Connect(const PinML& Pins1, const SYSConnectPathS& Path1, const SYSConnectModeS& Mode1, const PinML& Pins2, const SYSConnectPathS& Path2, const SYSConnectModeS& Mode2, const PinML& RefPins = UTL_VOID);

    /**
    @par Synopsis

    - SYS.Disconnect(Pins1, Pins2);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV}
      @endrow
      @startrow
        @cell{ PinML Pins1\, Pins2 }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X*}
      @endrow
    @endtable
    X* - VI100 and HCVI only.

    @par Description

    This statement disconnects pins of multiple instruments previously
    connected with the Connect() statement.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins1\, Pins2 }
        @cell{ Pins or pin groups of the following tester resources:
               ABUS\, AWGHR\, AWGHSB\, DCTM\, DCTM<sub>x</sub>\, DIGHR\, DIGHSB\, DMM3458A\, DMM34401A\, DMM34461A\, DPIN96\,
               FPVI<sub>x</sub>\, FPVI\, HCVI\, FX-HS\, FX-HV\, FX1\, FX2\, GX1<sub>x</sub>\, HCOVI\, HDVI\, HPVI<sub>x</sub>\, OVI\,
               PADPS1\, PMVI<sub>x</sub>\, QFVI\, SDUCAL\, SWG\, VI16\, VIS16, VI1<sub>x</sub> and VI100. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the AnalogCalBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples
    @code
    // Connect an AWG to drive the ripple input of a VI:
    SYS.Connect(MyAWGPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                MyVIPin,  SYS_PATH_RIPPLE,     SYS_VI_MODE_DIFF);
    ...
    SYS.Disconnect(MyAWGPin, MyVIPin);
    @endcode

    @par See Also

    - Connect() - connects instruments together.
    - DisconnectAll() - disconnects all instrument pins.
    - GetConnectState() - returns instrument pin connections.
    */
    static void Disconnect(const PinML& Pins1, const PinML& Pins2);

    /**
    @par Synopsis

    - SYS.DisconnectAll();

    @starttable
      @startrow
        @header{ }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
        @cell{ X*}
      @endrow
    @endtable
    X* - VI100 and HCVI only.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the AnalogCalBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @code
    SYS.Connect(MyAWGPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF,
                MyVIPin,  SYS_PATH_RIPPLE,     SYS_VI_MODE_DIFF);
        ...
    SYS.DisconnectAll();
    @endcode

    @par See Also

    - Connect() - connects instruments together.
    - Disconnect() - disconnects instrument pins.
    - GetConnectState() - returns instrument pin connections.
    */
    static void DisconnectAll();

    /**
    @par Synopsis

    - State = SYS.GetConnectState(Pins1);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ PinM or PinML Pin }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X*}
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ ConnectStateM or ConnectStateM1D }
        @cell{ O }
        @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
        @stackcell2{ X,X }
        @stackcell2{ X,X }
        @stackcell2{ X*,X*}
      @endrow
    @endtable
    X* - VI100 and HCVI only.

    @par Description

    This statement returns the connection status for the given analog or cal bus pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Pins or pin groups of the following tester resources:
               ABUS\, AWGHR\, AWGHSB\, DCTM\, DCTM<sub>x</sub>\, DIGHR\, DIGHSB\, DMM3458A\, DMM34401A\, DMM34461A\, DPIN96\,
               FPVI<sub>x</sub>\, FPVI\, HCVI\, FX-HS\, FX-HV\, FX1\, FX2\, GX1<sub>x</sub>\, HCOVI\, HDVI\, HPVI<sub>x</sub>\, OVI\,
               PADPS1\, PMVI<sub>x</sub>\, QFVI\, SDUCAL\, SWG\, VI16\, VIS16, VI1<sub>x</sub> and VI100. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Connection state.
          - #CONNECT_ON - the pin is connected to the DUT site.
          - #CONNECT_OFF - the pin is disconnected from the DUT site.
        @endcell
      @endrow
    @endtable

    @cond INTERNAL
    Also applies to Tailor
    @endcond

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the AnalogCalBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

    @par Examples
    @code
    // Bring the DMM to the DUT - same on X-Series, just different pins:
    SYS.Connect(MyDUTPin, SYS_PATH_DUT,        SYS_MODE_ABUS,
                MyDMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    ConnectStateM1D MyState = SYS.GetConnectState(MyDUTPins);
    if (MyState == CONNECT_ON) {
        ...
    }
    @endcode

    @par See Also

    - Connect() - connects instruments together.
    - Disconnect() - disconnects instruments from the analog and cal bus.
    - DisconnectAll() - disconnects all instruments from the analog and cal bus.
    */
    static ConnectStateM GetConnectState(const PinM &Pin);
    /** See @ref GetConnectState() */
    static ConnectStateM1D GetConnectState(const PinML& Pins);
    /** @} */

    // DUT Bus Access
    /** @defgroup SYSTEM_DUT_Bus DUT Bus
    @{
    @ingroup SYSTEM
    This section includes the routines for access to the DUT site buses.

    To be able to distinguish between the buses originating from different
    cards, the APIs are signal-based and the following tester resources are
    provided for pin maps.
    A version of the API accepts the bus instance instead of the equivalent signal pin.

    The following table shows the supported buses and the associated tester resources.

    @starttable
      @startrow
        @header{ Bus Type }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
        @header{ Description }
      @endrow
      @startrow
        @header{ GPIO }
        @cell{ XIO1..4 }
        @cell{ SDUIO1..40 }
    @emptycell
        @cell{ General purpose 8 bit parallel I/O bus }
      @endrow
      @startrow
        @header{ I2C_SYS }
        @emptycell
        @cell{ X }
    @cell{ X }
        @cell{ System I2C bus to read loadboard ID EEPROMS\, supported by ReadDUTBoardInfo().
               The loadboard ID EEPROM is written to using the dutwrite utility program. }
      @endrow
      @startrow
        @header{ I2C_USER }
        @emptycell
        @cell{ SDUI2C1..40 }
    @cell{ SDUI2C1 }
        @cell{ General purpose serial User I2C bus }
      @endrow
      @startrow
        @header{ GPSPI }
        @emptycell
        @cell{ SDUSPI1..40 }
    @cell{ SDUSPI1 }
        @cell{ General purpose serial User SPI bus }
      @endrow
    @endtable * Not supported yet

    For the XIO on X-series system there is one DUT I/O bus for each of the 4 crates, thus a total of 4 resources.
    XIO1 corresponds to the first cage (LX); XIO1 and XIO2 exist in MX;
    and all exist for the EX configuration.

    For details regarding the GPI2C, please refer to the I2C Specification.
    For details regarding the GPSPI, please refer to the SPI Specification.
    */
    /**
    @par Synopsis

    - SYS.ConfigDUTBus(Pin, ConfigInfo);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin indicating bus resources }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ SYSBusExtendedConfigInfoStruct Config }
        @cell{ I }
        @cell{ Bus configuration data }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SYS.ConfigDUTBus(BusType, BusInstance, ConfigInfo);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ SYSBusTypeS BusType }
        @cell{ I }
        @stackcell2{ #SYS_BUS_I2C, #SYS_BUS_SPI }
        @emptycell
        @stackcell2{ X,X }
    @stackcell2{ X,X }
      @endrow
      @startrow
        @cell{ UnsignedS BusInstance }
        @cell{ I }
        @cell{ An integer bus instance }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ SYSBusExtendedConfigInfoStruct Config }
        @cell{ I }
        @cell{ Bus configuration data }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement configures the specified bus.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ A pin of the SDUI2C type indicating a bus resource. }
      @endrow
      @startrow
        @cell{ BusType }
        @cell{ An alternative way to specify the type of bus to access.
                - #SYS_BUS_I2C - DUT site User I2C bus
                - #SYS_BUS_SPI - DUT site User SPI bus }
      @endrow
      @startrow
        @cell{ BusInstance }
        @cell{ An alternative way to specify the bus instance.
               For the Diamond<sub>X</sub>\, this corresponds to the SDU Slot location (0..39). }
      @endrow
      @startrow
        @cell{ Config }
        @startcell
          A structure with the following fields:
          - FloatS ClockFrequency - Bus clock frequency
            - For SDUI2C on Diamond<sub>X</sub> the supported clock frequencies are 100KHz, 400KHz and 1MHz (see I2C specifications for clock frequencies requirements).
            - For SDUSPI on Diamond<sub>X</sub> the supported clock frequencies are 1562.5KHz and 3125KHz (see SPI specifications for clock frequencies requirements).
          - UnsignedS SlaveID
            - GPI2C: The slave ID of the I2C slave device to talk to. The slaveID supported is 7 bits only, the id should be anything between 0 to 127 (0~0x7F).
          - DUTBusSpiModeS SPIMode
            - GPSPI: The SPI Mode. Valid values are SYS_SPI_CPOL0_CPHA0, SYS_SPI_CPOL0_CPHA1, SYS_SPI_CPOL1_CPHA0, SYS_SPI_CPOL1_CPHA1.
          - UnsignedS AddressLength
            - GPI2C: The number of address bytes to send (0..4) to an I2C device. For GPSPI: the AddressLength is N/A.
              If zero is passed, no address bytes will be sent (see WriteDUTBus() and ReadDUTBus() for details).
          - BoolS SPIEnable
            - GPSPI: Whether to init or disable the SPI port. 1 means init, 0 means disable. Disable when done.
        @endcell
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DUTBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An invalid pin has been passed.
    - #ERR_PARAMETER_OUT_OF_RANGE - An out-of-range configuration parameter has been passed.

    @par Examples

    @code
    // GPI2C
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 1000KHz;
    Config.SlaveID = 5;
    Config.AddressLength = 2;
    SYS.ConfigDUTBus(MyI2CPin, Config);
    UnsignedS1D MyData(2);
    MyData[0] = 0xAAAAAAAA;
    MyData[1] = 0x55555555;
    SYS.WriteDUTBus(MyI2CPin, MyAddress, MyData);
    Config.SlaveID = 3;
    SYS.ConfigDUTBus(MyI2CPin, Config);
    SYS.ConfigDUTBus(SYS_BUS_I2C, 0, Config);
    SYS.WriteDUTBus(MyI2CPin, MyAddress, MyData);
    // GPSPI
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 1562.5KHz;
    Config.SPIMode = SYS_SPI_CPOL0_CPHA0;
    Config.SPIEnable = true;
    SYS.ConfigDUTBus(spiPin, Config);
    UnsignedS cmdRdsr(0x5);
    UnsignedS1D MyData(2);
    UnsignedS holdCS(1), releaseCS(0);
    SYS.WriteDUTBus(spiPin, holdCS, cmdRdsr); // Read status register command
    SYS.ReadDUTBus(spiPin, releaseCS, readData, expectedData);
    Config.SPIEnable = false;
    SYS.ConfigDUTBus(spiPin, Config);

    @endcode

    @par See Also
    - WriteDUTBus() - writes to a DUT bus.
    - ReadDUTBus() - reads from a DUT bus.
    */
    static void ConfigDUTBus(const PinM& Pin, const SYSBusConfigInfoStruct& ConfigInfo);

    /** See @ref ConfigDUTBus() This version is deprecated */
    static void ConfigDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const SYSBusConfigInfoStruct& ConfigInfo);

    static void ConfigDUTBus(const PinM& Pin, const SYSBusExtendedConfigInfoStruct& ConfigInfo);

    /** See @ref ConfigDUTBus() */
    static void ConfigDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const SYSBusExtendedConfigInfoStruct& ConfigInfo);

    /**
    @par Synopsis

    - SYS.WriteDUTBus(Pin, Address, Data);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV}
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin indicating bus resources }
        @cell{ XIO }
        @cell{ SDUIO\, SDUI2C\, SDUSPI }
    @cell{ SDUI2C\, SDUSPI }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM Data }
        @cell{ I }
        @cell{ Data }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SYS.WriteDUTBus(Pin, Address, DataArray);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub>  }
    @header{ DxV  }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin indicating bus resources }
        @emptycell
        @cell{ SDUIO\, SDUI2C\, SDUSPI }
    @cell{ SDUI2C\, SDUSPI }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM1D DataArray }
        @cell{ I }
        @cell{ Multisite array of data words }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SYS.WriteDUTBus (BusType, BusInstance, Address, Data);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ SYSBusTypeS BusType }
        @cell{ I }
        @stackcell3{ #SYS_BUS_PARALLEL, #SYS_BUS_I2C, #SYS_BUS_SPI }
        @cell{ X }
        @stackcell3{ X,X,X }
    @stackcell3{ ,X,X }
      @endrow
      @startrow
        @cell{ UnsignedS BusInstance }
        @cell{ I }
        @cell{ An integer bus instance }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Data }
        @cell{ I }
        @cell{ Data }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SYS.WriteDUTBus (BusType, BusInstance, Address, DataArray);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV}
      @endrow
      @startrow
        @cell{ SYSBusTypeS BusType }
        @cell{ I }
        @stackcell3{ #SYS_BUS_PARALLEL, #SYS_BUS_I2C, #SYS_BUS_SPI }
        @emptycell
        @stackcell3{  ,X,X }
    @stackcell3{  ,X,X }
      @endrow
      @startrow
        @cell{ UnsignedS BusInstance }
        @cell{ I }
        @cell{ An integer bus instance }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS1D DataArray }
        @cell{ I }
        @cell{ array of data }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    These statements write data to parallel I/O, serial I2C or SPI User DUT buses.

    For GPI2C, The write transfer format is as follow:

    If AddressLength = 0 in the ConfigDUTBus and data is an array of 3 bytes:
    @starttable
      @startrow
        @header{ S }
        @cell{ SlaveID }
        @header{ W }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @header{ P }
      @endrow
    @endtable

    If AddressLength = 2 in the ConfigDUTBus and data is 1 byte:
    @starttable
      @startrow
        @header{ S }
        @cell{ SlaveID }
        @header{ W }
        @header{ <i>A</i> }
        @cell{ Address }
        @header{ <i>A</i> }
        @cell{ Address }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @header{ P }
      @endrow
    @endtable

    where:
    - S: Start bit
    - W, R: Write/Read bits
    - <i>A</i>: Acknowledge bit from receiver
    - P: Stop bit

    For details regarding the GPI2C, please refer to the I2C Specification.
    For details regarding the GPSPI, please refer to the SPI Specification.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ A pin of the XIO\, SDUIO\, SDUI2C or SDUSPI type indicating a bus resource. }
      @endrow
      @startrow
        @cell{ BusType }
        @cell{ An alternative way to specify the type of bus to access.
                - #SYS_BUS_PARALLEL - DUT site parallel IO bus
                - #SYS_BUS_I2C - DUT site User I2C bus
                - #SYS_BUS_SPI - DUT site User SPI bus }
      @endrow
      @startrow
        @cell{ BusInstance }
        @cell{ An alternative way to specify the bus instance.
               For the X-series\, this corresponds to the cage number (0\,1\,2\, or 3).
               For the Diamond<sub>X</sub>\, this corresponds to the SDU Slot location (0..39). }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ Right-aligned address. It's ignored if the AddressLength
                has been defined as 0 in the ConfigDUTBus call for I2C. For SPI specifies whether
                to hold the Chip Select active. 1 means hold, 0 means release. }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Right-aligned data. The data word is 8-bit for I2C or SPI. }
      @endrow
      @startrow
        @cell{ DataArray }
        @cell{ Array of right-aligned data. The word is 8-bit for I2C or SPI.
               The amount of data written is figured out from the length of the array. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DUTBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An invalid pin has been passed.
    - #ERR_PARAMETER_OUT_OF_RANGE - An invalid address value has been passed.

    @par Examples
    @code
    // GPIO
    SYS.WriteDUTBus(MyIOPin, MyAddress, MyDataM);
    SYS.WriteDUTBus(SYS_BUS_PARALLEL, 1, MyAddress, MyDataS); // Parallel I/O to bus instance 1. Single Data

    // GPI2C
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 1000KHz;
    Config.SlaveID = 5;
    Config.AddressLength = 2;
    SYS.ConfigDUTBus(MyI2CPin, Config);
    SYS.WriteDUTBus(MyI2CPin, MyAddress, MyDataM);
    SYS.WriteDUTBus(MyI2CPin, MyAddress, MyDataM1D);
    SYS.WriteDUTBus(SYS_BUS_I2C, 1, MyAddress, MyDataS); // User I2C to bus instance 1
    SYS.WriteDUTBus(SYS_BUS_I2C, 1, MyAddress, MyDataS1D); // User I2C to bus instance 1

    // GPSPI
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 1562.5KHz;
    Config.SPIMode = SYS_SPI_CPOL0_CPHA0;
    Config.SPIEnable = true;
    SYS.ConfigDUTBus(spiPin, Config);
    UnsignedS cmdRdsr(0x5);
    UnsignedS1D MyData(2);
    UnsignedS holdCS(1), releaseCS(0);
    SYS.WriteDUTBus(spiPin, holdCS, cmdRdsr); // Read status register command
    SYS.ReadDUTBus(spiPin, releaseCS, readData, expectedData);
    Config.SPIEnable = false;
    SYS.ConfigDUTBus(spiPin, Config);

    @endcode

    @par See Also
    - ReadDUTBus() - reads from a DUT bus.
    - ConfigDUTBus() - configures a DUT bus.
    */
    static void WriteDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedM& Data);
    /** See @ref WriteDUTBus() */
    static void WriteDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedM1D& DataArray);
    /** See @ref WriteDUTBus() */
    static void WriteDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS& Data);
    /** See @ref WriteDUTBus() */
    static void WriteDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS1D& Data);
    /**
    @par Synopsis

    - SYS.ReadDUTBus(Pin, Address, Data, SimulatedData);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin indicating bus resources }
        @cell{ XIO }
        @cell{ SDUIO\, SDUI2C\, SDUSPI }
    @cell{ SDUI2C\, SDUSPI }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM Data }
        @cell{ O }
        @cell{ Data }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM SimulatedData }
        @cell{ I }
        @cell{ Simulated Data }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - DataArray = SYS.ReadDUTBus(Pin, Address, Count, SimulatedData);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV}
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ A pin indicating bus resources }
        @emptycell
        @cell{ SDUIO\, SDUI2C\, SDUSPI }
    @cell{ SDUI2C\, SDUSPI }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Count }
        @cell{ I }
        @cell{ Number of data words to read }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM1D Data }
        @cell{ O }
        @cell{ Multisite array of data words }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM1D SimulatedData }
        @cell{ I }
        @cell{ Simulated Data }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SYS.ReadDUTBus (BusType, BusInstance, Address, Data, SimulatedData);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ SYSBusTypeS BusType }
        @cell{ I }
        @stackcell3{ #SYS_BUS_PARALLEL, #SYS_BUS_I2C, #SYS_BUS_SPI }
        @cell{ X }
        @stackcell3{ X,X,X }
    @stackcell3{ ,X,X }
      @endrow
      @startrow
        @cell{ UnsignedS BusInstance }
        @cell{ I }
        @cell{ An integer bus instance }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Data }
        @cell{ O }
        @cell{ Data }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS SimulatedData }
        @cell{ I }
        @cell{ Simulated Data }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SYS.ReadDUTBus (BusType, BusInstance, Address, Count, DataArr, SimulatedData);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ SYSBusTypeS BusType }
        @cell{ I }
        @stackcell3{ #SYS_BUS_PARALLEL, #SYS_BUS_I2C, #SYS_BUS_SPI }
        @emptycell
        @stackcell3{  X,X,X }
    @stackcell3{  ,X,X }
      @endrow
      @startrow
        @cell{ UnsignedS BusInstance }
        @cell{ I }
        @cell{ An integer bus instance }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ Data address }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Count }
        @cell{ I }
        @cell{ Number of data words to read }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS1D DataArr }
        @cell{ O }
        @cell{ Data Array }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS1D SimulatedData }
        @cell{ I }
        @cell{ Simulated Data Array }
        @emptycell
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    These statements read data from parallel IO or serial I2C User DUT buses.

    For GPI2C, the read transfer format is as follow:

    If AddressLength = 0 in the ConfigDUTBus and data is an array of 3 bytes:
    @starttable
      @startrow
        @header{ S }
        @cell{ SlaveID }
        @header{ R }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @header{ P }
      @endrow
    @endtable

    If AddressLength = 2 in the ConfigDUTBus and data is 1 byte:
    @starttable
      @startrow
        @header{ S }
        @cell{ SlaveID }
        @header{ W }
        @header{ <i>A</i> }
        @cell{ Address }
        @header{ <i>A</i> }
        @cell{ Address }
        @header{ <i>A</i> }
        @header{ S }
        @cell{ SlaveID }
        @header{ R }
        @header{ <i>A</i> }
        @cell{ Data }
        @header{ <i>A</i> }
        @header{ P }
      @endrow
    @endtable

    where:
    - S: Start bit
    - W, R: Write/Read bits
    - <i>A</i>: Acknowledge bit from receiver
    - P: Stop bit

    For details regarding the GPI2C, please refer to the I2C Specification.
    For details regarding the GPSPI, please refer to the SPI Specification.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ A pin of the XIO\, SDUIO\, SDUI2C or SDUSPI type indicating a bus resource. }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ Right-aligned address. It's ignored if the AddressLength
                has been defined as 0 in the ConfigDUTBus call for I2C. For SPI specifies whether
                to hold the Chip Select active. 1 means hold, 0 means release. }
      @endrow
      @startrow
        @cell{ BusType }
        @cell{ An alternative way to specify the type of bus to access.
               - #SYS_BUS_PARALLEL - DUT site parallel IO bus
               - #SYS_BUS_I2C - DUT site User I2C bus
               - #SYS_BUS_SPI - DUT site User SPI bus }
      @endrow
      @startrow
        @cell{ BusInstance }
        @cell{ An alternative way to specify the bus instance..
               For the X-series\, this corresponds to the cage number (0\,1\,2\, or 3).
               For the Diamond<sub>X</sub>\, this corresponds to the SDU Slot location (0..39). }
      @endrow
      @startrow
        @cell{ Count }
        @cell{ The number of data words to read for arrays. }
      @endrow
      @startrow
        @cell{ SimulatedData }
        @cell{ Simulated data }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Right-aligned data or an array. The data word is 8-bit for I2C or SPI. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the DUTBus, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_PIN - An invalid pin has been passed.
    - #ERR_PARAMETER_OUT_OF_RANGE - An invalid address value has been passed.

    @par Examples

    @code
    UnsignedS MyDataS;
    UnsignedM MyDataM;

    // GPIO
    SYS.ReadDUTBus(MyIOPin, MyAddress, MyDataM, SimulatedDataM);
    SYS.ReadDUTBus(SYS_BUS_PARALLEL, 1, MyAddress, MyDataS, SimulatedDataS); // Parallel I/O to bus instance 1

    // GPI2C
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 1000KHz;
    Config.SlaveID = 5;
    Config.AddressLength = 2;
    SYS.ConfigDUTBus(MyI2CPin, Config);
    SYS.ReadDUTBus(MyI2CPin, MyAddress, MyDataM, SimulatedDataM);
    SYS.ConfigDUTBus(SYS_BUS_I2C, 1, Config);
    UnsignedM1D MyDataM1D;
    SYS.ReadDUTBus(MyI2CPin, MyAddress, 10, MyDataM1D, SimulatedDataM1D);
    SYS.ReadDUTBus(SYS_BUS_I2C, 1, MyAddress, MyDataS, SimulatedDataS); // User I2C to bus instance 1
    SYS.ReadDUTBus(SYS_BUS_I2C, 1, MyAddress, 10, MyDataS1D, SimulatedDataS1D); // User I2C to bus instance 1

    // GPSPI
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 1562.5KHz;
    Config.SPIMode = SYS_SPI_CPOL0_CPHA0;
    Config.AddressLength = 1;
    SYS.ConfigDUTBus(spiPin, Config);
    UnsignedS cmdRdsr(0x5);
    UnsignedS1D MyData(2);
    UnsignedS holdCS(1), releaseCS(0);
    SYS.WriteDUTBus(spiPin, holdCS, cmdRdsr); // Read status register command
    SYS.ReadDUTBus(spiPin, releaseCS, readData, expectedData);
    Config.AddressLength = 0;
    SYS.ConfigDUTBus(spiPin, Config);

    @endcode

    @par See Also
    - WriteDUTBus() - writes to a DUT bus.
    - ConfigDUTBus() - configures a DUT bus.
    */
    static void ReadDUTBus(const PinM& Pin, const UnsignedS& Address, UnsignedM &Data, const UnsignedM &SimulatedData);
    /** See @ref ReadDUTBus() */
    static void ReadDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedS& Count, UnsignedM1D &Data, const UnsignedM1D &SimulatedData);

    /** See @ref ReadDUTBus() */
    static void ReadDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData);
    /** See @ref ReadDUTBus() */
    static void ReadDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS& Count, UnsignedS1D& Data, const UnsignedS1D& SimulatedData);
    /** @} */

    // Driver Callback
    /** @defgroup SYSTEM_Command System Shell Command
    @ingroup SYSTEM
    */
    /** @addtogroup SYSTEM_Callback System Callback
    @{
    @ingroup SYSTEM
    These services allow the user to install a custom function (handler) to be
    called upon the end of every instrument statement (e.g. @ref UTL_VI::ForceV() "VI.ForceV()")
    and select BIFs. Within this handler the user will be able to determine the
    program and statement contexts and execute appropriate code. It is possible
    to call instrument statements from a callback handler, but the system will
    ensure that the handler does not get called recursively.
    */
    /**
    @par Synopsis

    - SYS.InstallDriverCallbackHandler(Handler);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ void (*Handler)()  }
        @cell{ I }
        @cell{ A driver callback handler }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This routine allows the user to install a driver callback handler.
    This handler will be called upon the end of every instrument driver
    statement. There can be only one such handler installed at a time.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Handler }
        @cell{ A driver callback function. }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    A driver callback will not be called recursively, i.e. if an instrument
    driver statement is called from such a handler, the handler will not
    be called upon the end of the execution of that statement. 

    @par Errors
    None

    @par Examples
    @code
    void MyCallbackHandler() {
        ...
    }
    ...
    // Install the handler:
    SYS.InstallDriverCallbackHandler(MyCallbackHandler);
    @endcode

    @par See Also

    - UninstallDriverCallbackHandler() - uninstalls the driver callback handler.
    */
    static void InstallDriverCallbackHandler(void(*Handler)());

    /**
    @par Synopsis

    - SYS.UninstallDriverCallbackHandler();

    @starttable
      @startrow
        @header{ }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This routine uninstalls the driver callback handler if previously installed.

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples
    @code
    SYS.UninstallDriverCallbackHandler();
    @endcode

    @par See Also

    - InstallDriverCallbackHandler() - installs a driver callback handler.
    */
    static void UninstallDriverCallbackHandler();
    /** @} */

    // 
    /** @addtogroup SYSTEM_Command
    @{
    */
    /**
    @par Synopsis

    - status = SYS.Command(const StringS &Cmd);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ const StringS& Cmd }
        @cell{ I }
        @cell{ Execute given command }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ Return }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ IntS }
        @cell{ O }
        @cell{ Status from running the command }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    Invokes the workstation shell command processor to execute a command. The
    command is executed similarly to being run from the Operator Tool Xterm.
    - Processes are owned by the session user.
    - The shell working directory is the directory the Launcher was started from.
    - The Unison environment variables are set as from the Launcher.
    - The LD_LIBRARY_PATH and other compile environment settings allow compilation of 
      Application Libraries and patterns.
    - Prints to stdout and stderr appear in the default DataViewer.
    
    Test program execution blocks until the command completes, unless it is backgrounded
    as part of the command string (using &).

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Cmd }
        @startcell
        A string containing the system command to be executed.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Command status number. The function returns the exit code of the 
               command\, unless it was backgrounded\, in which case it returns 
               the status of launching the command. }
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
    SYS.Command("echo \"Hello World!\"");
    SYS.Command("/usr/bin/python sample.py");
    @endcode

    */
    static IntS Command(const StringS &cmd);
    /** @} */
  /** @} */
};

/** @brief Class for @ref SEQUENCER "SEQ.*" driver API calls */
class UTL_SEQUENCER
{
/** @defgroup SEQUENCER Sequencer
@{
@ingroup Drivers

    This section includes routines to control the Diamond<sub>X</sub>, DxV
    and X-Series hardware bus sequencer.

    The sequencer allows recording and playback of a series of instrument 
    commands. The user can use the sequencer to control the instruments without
    host processor intervention, where time critical operations are required. 
    The sequence execution of the commands is deterministic in time, because
    the sequence is not interrupted by workstation activities. 

    Hence sequences are highly recommended when using pulsed power instruments,
    because the sequence can assure the pulse will turn off when requested,
    not when the workstation CPU gets around to it.
    
    Sequences are NOT valid for use with:
    - HDVI
    - FX Digital
    - D96 Digital
    - GX1x Digital (with the exception of the @ref UTL_DIGITAL::SetFlag() "DIGITAL.SetFlag()" and @ref UTL_DIGITAL::SetDriveMode() "DIGITAL.SetDriveMode()" APIs)
    - MP1x Digital
    - VS1K

    @note For RF programs sequences must be recorded after the RF subsystem is already configured.
*/
public:
    // Sequencer
    /**
    @par Synopsis

    - SEQ.BeginRecording(Name);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Sequence Name }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement starts recording a new hardware sequence. All instrument
    statements issued between this statement and EndRecording() statement
    will not execute immediately, but will be recorded inside the sequence.
    Any attempt to execute an instrument statement that does not support
    hardware sequencer (such as FX Digital) will produce a fault.
    
    @note Unless delays have been disabled using @ref UTL_TIME::DisableSystemDelays() "TIME.DisableSystemDelays()" the sequence will record all setup delays
    and include the delay at sequence execution time.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Sequence name }
      @endrow
    @endtable

    @par Context
    This statement cannot be executed while a sequence is already being recorded.

    @par Restrictions

    @par Errors
    - #ERR_INSUFFICIENT_CRITICAL_MEMORY - There is not enough space to record a new sequence. One of the existing sequences needs to be cleared first.
    - #ERR_INVALID_CONTEXT - This syntax is not valid while sequence is already being recorded.

    @note Instruments with SMART Mux should not use connect and disconnect statements in a Sequence. These API statements will cause a runtime error
    on instruments which have the SMART Mux, such as FPVI<sub>x</sub>, FPVI and HPVI<sub>x</sub>. In the case of these instruments, program connect and disconnect statements outside
    the sequence.

    @par Examples
    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(MyPins, 5V);
    VI.Gate(MyPins, VI_GATE_ON);
    SEQ.EndRecording();
    SEQ.Start("MySequence"); 
    @endcode

    @par See Also

    - EndRecording() - finishes sequence recording.
    - Start() - starts sequence execution.
    */
    static void BeginRecording(const StringS& Name);

    /**
    @par Synopsis

    - SEQ.EndRecording();

    @starttable
      @startrow
        @header{ }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement finishes recording of the hardware sequence
    previously started with BeginRecording().
     
    @par Context
    Valid only after BeginRecording() call.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is only valid while a sequence is being recorded.

    @note Instruments with SMART Mux should not use connect and disconnect statements in a Sequence. These API statements will cause a runtime error
    on instruments which have the SMART Mux, such as FPVI<sub>x</sub>, FPVI and HPVI<sub>x</sub>. In the case of these instruments, program connect and disconnect statements outside
    the sequence.

    @par Examples
    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(MyPins, 5V);
    VI.Gate(MyPins, VI_GATE_ON);
    SEQ.EndRecording();
    SEQ.Start("MySequence"); 
    @endcode

    @par See Also

    - BeginRecording() - starts sequence recording.
    - Start() - starts sequence execution.
    */
    static void EndRecording();

    /**
    @par Synopsis

    - SEQ.Delete(Name);
    

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Sequence Name }
        @emptycell
        @emptycell
    @emptycell
      @endrow
    @endtable

    @par Description

    This statement deletes the specified sequence from the sequencer memory. 
    

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Sequence name }
      @endrow
    @endtable

    @par Context
    This statement cannot be executed while a sequence is being recorded.

    @par Restrictions
    This statement is not valid for any test system types at this time.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while sequence is being recorded.

    @par Examples
    @code
    SEQ.Delete("MySequence");
    @endcode

    @par See Also

    - BeginRecording() - starts a sequence definition.
    - EndRecording() - finishes a sequence definition.
    - DeleteAll() - deletes all sequence definitions.
    - Start() - starts sequence execution.
    */
    static void Delete(const StringS& Name);
    /** 
    

    @par Synopsis

    - SEQ.DeleteAll();

    @starttable
      @startrow
        @header{ Argument }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ none }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement deletes all recorded sequences and frees the sequencer memory.

    @par Context
    This statement cannot be executed while a sequence is being recorded.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while sequence is being recorded.

    @par Examples
    @code
    SEQ.DeleteAll();
    @endcode

    @par See Also

    - BeginRecording() - starts a sequence definition.
    - EndRecording() - finishes a sequence definition.
    - Delete() - deletes an named sequence definition.
    - Start() - starts sequence execution.
    */
    static void DeleteAll();
    /**
    @par Synopsis

    - Names = SEQ.GetSequenceNames ();

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @header{ Return }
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
      @endrow
    @endtable

    @par Description
                
    Returns an array of strings that represent all of the defined sequences.
                
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Array of sequence names. }
      @endrow
    @endtable

    @par Errors
    none

    @par Examples
    @code
    StringS1D Names = SEQ.GetSequenceNames();
    @endcode

    @par See Also

    - BeginRecording() - defines a sequence.
    - DeleteAll() - deletes all sequences.
    */
    static StringS1D GetSequenceNames();

    /**
    @par Synopsis

    - SEQ.Start(Name);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Sequence name }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement starts execution of a previously recorded sequence. Note
    that the execution of the sequence is asynchronous with further program
    execution, therefore the user needs to ensure that the sequence has
    finished execution, by issuing either Wait() or Stop(), before further
    hardware access.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ Sequence name }
      @endrow
    @endtable

    @par Context
    This statement cannot be executed while a sequence is being recorded.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while sequence is being
    recorded.
    - #ERR_INVALID_PARAMETER - This specified sequence name doesn't exist.

    @note Instruments with SMART Mux should not use connect and disconnect statements in a Sequence. These API statements will cause a runtime error
    on instruments which have the SMART Mux, such as FPVI<sub>x</sub>, FPVI and HPVI<sub>x</sub>. In the case of these instruments, program connect and disconnect statements outside
    the sequence.

    @par Examples
    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    SEQ.QueueDelay("MyDelay", 1ms);
    VI.ForceV(MyPins, 5V);
    VI.Gate(MyPins, VI_GATE_ON);
    ...
    SEQ.Wait("MyDelay");
    SEQ.EndRecording();
    SEQ.Start("MySequence");
    @endcode

    @par See Also

    - Wait() - waits for the started sequence to complete execution.
    - Stop() - aborts sequence execution.
    */
    static void Start(const StringS& Name);

    /**
    @par Synopsis

    - SEQ.Stop();

    @starttable
      @startrow
        @header{ }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement aborts the currently executing sequence.

    @par Context
    This statement cannot be executed while a sequence is being recorded.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while sequence is being recorded.

    @par Examples
    @code
    SEQ.Start("MySequence");
    if (SEQ.Wait())
        SEQ.Stop();
    @endcode

    @par See Also

    - Start() - starts sequence execution.
    */
    static void Stop();

    /**
    @par Synopsis

    - SEQ.SetTimeout(Time);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ FloatS Time }
        @cell{ I }
        @cell{ Timeout value }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement sets the timeout value for WaitForTrigger() and Wait() statements.

    A maximum value of 120 seconds is valid if waiting for a sequence to complete
    (i.e., timeout = @ref Wait() "SEQ.Wait()"). However, when used with @ref WaitForTrigger() "WaitForTrigger(Pin)"
    within a sequence, the valid maximum value is 1 second on X-Series
    or 0.524287 seconds on Diamond<sub>X</sub>.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Time }
        @cell{ Timeout value in seconds with the default value of 120sec. Note that 0 is not a valid setting. }
      @endrow
    @endtable

    @par Context
    This statement cannot be executed while a sequence is being recorded.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while a sequence is being recorded.
    - #ERR_INVALID_PARAMETER - The specified timeout value is not valid.

    @par Examples
    @code
    SEQ.SetTimeout(50ms);
    SEQ.Start("MySequence"); 
    @endcode

    @par See Also

    - EndRecording() - finishes sequence recording.
    - Start() - starts sequence execution.
    */
    static void SetTimeout(const FloatS& Time);

    /**
    @par Synopsis

    - Timeout = SEQ.GetTimeout();

    @starttable
      @startrow
        @header{ Return value }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ FloatS Timeout }
        @cell{ O }
        @cell{ Timeout value }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the timeout value that was set by SetTimeout() statement. 

    @par Context
    This statement cannot be executed while a sequence is being recorded.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is not valid while a sequence is being recorded.

    @par Examples
    @code
    SEQ.SetTimeout(0.5s);
    FloatS MyTimeout = SEQ.GetTimeout();
    @endcode

    @par See Also

    - SetTimeout() - sets sequence execution timeout.
    */
    static FloatS GetTimeout();

    /**
    @par Synopsis

    - SEQ.QueueDelay(DelayName, Time);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS DelayName }
        @cell{ I }
        @cell{ Name for a queued delay }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
      @startrow
        @cell{ FloatS Time }
        @cell{ I }
        @cell{ Time in seconds }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement is used with Wait(). QueueDelay() allocates and programs a timer
    for the named delay and starts the time in the Sequence. Then the user calls Wait()
    to wait for the timer inside the sequence to complete. 

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ DelayName }
        @cell{ A name for the queued delay. }
      @endrow
      @startrow
        @cell{ Time }
        @cell{ Amount of time in seconds. }
      @endrow
    @endtable

    @par Context
    This statement can only be executed while a sequence is being recorded.

    @par Restrictions
    - A delay period larger than 1.0 sec is invalid.
    - Only one named delay may be run at a time within a sequence. Be sure to complete one  
      QueueDelay()-to-@ref Wait() cycle before beginning another.
    - Avoid calling WaitForTrigger() between the QueueDelay() and the Wait(). This will
     cause the Sequence to time out.    


    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is only valid while a sequence is being recorded.
    - #ERR_PARAMETER_OUT_OF_RANGE - The specified delay value is out of range.
    - #ERR_RESOURCE_UNAVAILABLE - The number of queued delays in a sequence is too big. The X-series sequencer supports 2 timers.

    @par Examples
    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    SEQ.QueueDelay("MyDelay", 0.5sec);
    //...
    SEQ.Wait("MyDelay");
    SEQ.EndRecording();
    @endcode

    @par See Also

    - Wait(const StringS& DelayName) - waits for the specified delay to expire.
    */
    static void QueueDelay(const StringS& DelayName, const FloatS& Time);

    /**
    @par Synopsis

    - Result = SEQ.Wait();

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS Result }
        @cell{ O }
        @cell{ Timeout condition }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement stops further program execution until after the sequence
    finishes execution or a timeout (specified by the SetTimeout() call) occurs.
    This statement returns TRUE in the case of timeout.@newline
    This statement is valid only outside of the sequence recording.

    @note Do not confuse this API with Wait(const StringS& DelayName)
    which inserts a wait into the sequence definition.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Result }
        @cell{ Returns TRUE in the case of timeout }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
              
    - #ERR_INVALID_CONTEXT - This syntax is not valid while sequence is being recorded.

    @par Examples

    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(MyPins, 5V);
    SEQ.QueueDelay("MyDelay", 1ms);
    ...
    SEQ.Wait("MyDelay");
    VI.Disconnect(MyPins);
    SEQ.Wait(5ms);
    SEQ.EndRecording();

    SEQ.Start("MySequence");
    if (SEQ.Wait())
        SEQ.Stop();
    @endcode

    @par See Also

    - Start() - starts sequence execution.
    - Stop() - aborts sequence execution.
    */
    static BoolS Wait();

    /**
    @par Synopsis

    - SEQ.Wait(DelayName);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ StringS DelayName }
        @cell{ I }
        @cell{ A named delay to wait for }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    - SEQ.Wait(Time);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ FloatS Time }
        @cell{ I }
        @cell{ A delay in seconds  }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    These statements are only valid during sequence recording.@newline
    When the sequence is executed, the first statement blocks further sequence
    execution until after the specified named delay expires. 
    A named delay can be queued with the QueueDelay() statement.@newline
    The second statement blocks further sequence execution for a specified
    period of time.@newline
    A wait period larger than 1.0 sec is invalid.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ DelayName }
        @cell{ A named delay to wait for. }
      @endrow
      @startrow
        @cell{ Time }
        @cell{ A delay in seconds. An error will be reported if the value is out of range. }
      @endrow
    @endtable

    @par Context
    These statements are only valid during sequence recording.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is only valid while a sequence is being recorded.
    - #ERR_INVALID_PARAMETER     - The specified named delay has not been previously queued with QueueDelay().
    - #ERR_PARAMETER_OUT_OF_RANGE - The specified time is not within the acceptable range.

    @par Examples
    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(MyPins, 5V);
    SEQ.QueueDelay("MyDelay", 1ms);
    ...
    SEQ.Wait("MyDelay");
    VI.Disconnect(MyPins);
    SEQ.Wait(5ms);
    SEQ.EndRecording();

    SEQ.Start("MySequence");
    if (SEQ.Wait())
        SEQ.Stop();
    @endcode

    @note
    Do not confuse with Wait(), which waits for sequence execution 
    completion after the sequence has been started.
    */
    static void Wait(const StringS& DelayName);
    /** See @ref Wait(const StringS& DelayName) */
    static void Wait(const FloatS& Time);

    /**
    @par Synopsis

    - SEQ.WaitForTrigger(Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-series }
        @header{ Diamond<sub>X</sub> }
    @header{ DxV }
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ System board SYSTRIGIN pin }
        @cell{ X }
        @cell{ X }
    @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement is used within a sequence definition.

    When the sequence is executed on X-Series it halts the sequence 
    execution until a Sync Bus trigger on a line for the first active site 
    specified by the system board pin is received.

    When the sequence is executed on Diamond<sub>X</sub> it halts the sequence 
    execution until an Event Bus trigger on a line for all sites 
    specified by the system board pin is received.

    If the trigger is not received until the time specified by the SetTimeout()
    call, a timeout occurs and the sequence execution is aborted.@newline
    Timeout value set using SetTimeout() larger than 1.0 second on
    X-Series or 0.524287 seconds on Diamond<sub>X</sub> is invalid.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ System board input trigger pin defined in the current program context. }
      @endrow
    @endtable

    @par Context
    This statement can only be executed while a sequence is being recorded.
    
    @note Before executing a trigger sequence, call @ref UTL_SYSTEM::ClearTrigger() "SYS.ClearTrigger()" to insure that any existing
    latched trigger conditions are cleared.

    @par Restrictions

    @par Errors
    - #ERR_INVALID_CONTEXT - This syntax is only valid while sequence is being recorded.
    - #ERR_INVALID_PARAMETER - Specified syncref is not valid.
            
    @par Examples
    @code
    SEQ.BeginRecording("MySequence");
    VI.Connect(MyPins, VI_TO_DUT, VI_MODE_REMOTE);
    SEQ.WaitForTrigger(SyncBusPin);
    VI.Gate(MyPins, VI_GATE_ON);
    SEQ.EndRecording();
    SEQ.Start("MySequence");
    @endcode

    @par See Also

    - SetTimeout() - sets timeout value.
    - Wait(const StringS& DelayName) - inserts a wait into the sequence.
    */
    static void WaitForTrigger(const PinM &Pin);

    //static void ClearTrigger(const StringS& SyncRef);
  /** @} */
};


#define GPIB_EOS_TERMINATE 0x04
#define GPIB_EOS_END 0x08
#define GPIB_EOS_8BIT 0x10
#define GPIB_EOS_DEFAULT 0x14
#define GPIB_EOS_NEWLINE 0x0A

#define GPIB_MAX_ADDRESS 30

/** @brief Class for @ref GPIBAPIs "GPIB.*" driver API calls */
class UTL_GPIB
{
/** @defgroup GPIBAPIs GPIB
@{
@ingroup Drivers
General Purpose Interface Bus commands, normally used for communications with
equipment external to the test system.
        
For instructions which address a specified instrument list, universal 
UNTALK (UNT) and UNLISTEN (UNL) commands are sent before and after the 
command.
 
@note Any trailing carriage returns and/or line feeds are removed from strings returned by the GPIB device.
@par
@note The DxV test system does support GPIB with the use of the NI USB-GPIB adapter.

*/
public:
/// @cond INTERNAL
    UTL_GPIB();
/// @endcond
    // GPIB
    /**
    @par Synopsis

    - GPIB.Initialize(Address, EOSData , EOSChar);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ GPIBModeS EOSData }
        @cell{ I }
        @stackcell5{ GPIB_EOS_TERMINATE = 0x04,
                     GPIB_EOS_END       = 0x08,
                     GPIB_EOS_8BIT      = 0x10,
                     GPIB_EOS_DEFAULT   = 0x14,
                     GPIB_EOS_NEWLINE   = 0x0A }
        @stackcell5{ X,X,X,X,X }
        @stackcell5{ X,X,X,X,X }
        @stackcell5{ X,X,X,X,X }
      @endrow
      @startrow
        @cell{ GPIBEosCharS EOSChar }
        @cell{ I }
        @cell{ End of string termination character }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement is used to initialize a device on the GPIB bus
    by sending an interface clear command (IFC).
    (Notice the default values for EOSData and EOSChar.)

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ EOSData }
        @stackcell2{ End of string mode definition.,
                     Default value = GPIB_EOS_TERMINATE + GPIB_EOS_8BIT }
      @endrow
      @startrow
        @cell{ EOSChar }
        @cell{ End of string termination character\, default value = 0x0A (NEWLINE) }
      @endrow
    @endtable

    The EOS option allows the end-of-string (EOS) mode to be changed or
    disabled. This is a one-time setup which effects all subsequent
    communications with the device addressed.
              
    @starttable
      @startrow
        @header{ EOS Value }
        @header{ Description }
      @endrow
      @startrow
        @cell{ 0x04 }
        @cell{ Terminate read when EOS is detected. If the mode is 
                 0x04\, then ALL reads are terminated when the EOS 
                 character is detected. If the 0x10 bit is also set\, 
                 then it is an 8-bit comparison\, otherwise it is 7-bit. }
      @endrow
      @startrow
        @cell{ 0x08 }
        @cell{ Set EOI with EOS on write function. If the mode is 0x08\,
             the END message is sent automatically on ALL writes with the
             EOS byte when the low 7-bits of that byte match the EOS 
            character. If the 0x10 bit is also set\, then the 
            comparison is 8-bits. }
      @endrow
      @startrow
        @cell{ 0x10 }
        @cell{ Compare all 8 bits of EOS rather than the low 7 bits. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
            
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    GPIB.Initialize (InstrAddr, GPIB_EOS_Default, GPIB_EOS_CHAR_LINEFEED);
    @endcode

    @par See Also

    - GetEosMode() - get the EOS mode
    - GetEosChar() - get the EOS character setting
    */
    static void Initialize(const UnsignedS& Address, const UnsignedS& EOSData, const UnsignedS& EOSChar);

    /**
    @par Synopsis

    - Mode = GPIB.GetEosMode(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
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
      @endrow
      @startrow
        @cell{ UnsignedS Mode }
        @cell{ O }
        @cell{ EOS mode in effect for that address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the EOS mode for the specified address.
    @note The Mode is returned as an UnsignedS and then the user has
    to use the GPIBModeS values to determine what bits are set.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ EOS Mode as an UnsignedS }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to access an address outside the range of valid GPIB addresses.

    @par Examples
    @code
    UnsignedS EosMode = GPIB.GetEosMode(InstrAddr);
    @endcode

    @par See Also

    - Initialize() - sets EOS character and mode
    - GetEosChar() - returns the EOS termination character.
    */
    static UnsignedS GetEosMode(const UnsignedS& Address);

    /**
    @par Synopsis

    - Mode = GPIB.GetEosChar(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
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
      @endrow
      @startrow
        @cell{ UnsignedS Mode }
        @cell{ O }
        @cell{ EOS char in effect for that address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the EOS termination character for the specified address.
    @note The EOS character is returned as an UnsignedS and then the user has to use the 
    GPIBEosCharS values to determine which character it is.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ EOS Char as an UnsignedS }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    UnsignedS EosChar = GPIB.GetEosChar(InstrAddr);
    @endcode

    @par See Also

    - Initialize() - sets EOS character and mode.
    - GetEosMode() - returns the EOS mode.
    */
    static UnsignedS GetEosChar(const UnsignedS& Address);

    /**
    @par Synopsis

    - Present = GPIB.Detect(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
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
      @endrow
      @startrow
        @cell{ BoolS }
        @cell{ O }
        @cell{ True if instrument is present at that address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement is used to detect the presence of a device at the specified address.@newline
    This is the only GPIB statement that will not cause a fault if the device is not present.@newline
    Note that if there is no device present it will timeout before responding.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True is instrument is present at that address }
      @endrow
    @endtable

    @note  If there is no device, a message also appears in the DataViewer, such as:@newline
           "Instrument Driver: GPIB Device Addr 23: Poll Status Register; No Device Listening"
           
    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to access an address outside the range of valid GPIB addresses.

    @par Examples
    @code
    GPIB.Detect(InstrAddr);
    @endcode

    @par See Also
    - Initialize()
    */
    static BoolS Detect(const UnsignedS& Address);

    /**
    @par Synopsis

    - GPIB.SetTimeout(Address, Timeout);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatS Timeout }
        @cell{ I }
        @cell{ Timeout in seconds }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Set the timeout in seconds for the device at the specified address.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Timeout }
        @cell{ Timeout in seconds for this address }
      @endrow
    @endtable

    The default wait is one (1) second. The maximum is 300 seconds (5 minutes).
    The following situations can cause a GPIB time-out:
    - No talker addressed when "listen" is executed.
    - No listener addressed when "talk" is executed.
    - Talker is addressed as talker and listener.
    - Talker addressed, but has no reason to talk.
    - Time-out is set to period shorter than instrument response time.
    - Instrument malfunction.
    - Talker fails to send proper "end of string" character.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    GPIB.SetTimeout(InstrAddr, 5s);
    @endcode

    @par See Also

    - GetTimeout() - get the timeout setting
    */
    static void SetTimeout(const UnsignedS& Address, const FloatS& Timeout);

    /**
    @par Synopsis

    - Timeout = GPIB.GetTimeout(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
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
      @endrow
      @startrow
        @cell{ FloatS Timeout }
        @cell{ O }
        @cell{ Timeout in seconds for this address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Get the timeout in seconds for the device at the specified address.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Timeout in seconds for this address }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to access an address outside the range of valid GPIB addresses.

    @par Examples
    @code
    FloatS TimeoutValue = GPIB.GetTimeout(InstrAddr);
    @endcode

    @par See Also
    - SetTimeout() - set the timeout
     
    */
    static FloatS GetTimeout(const UnsignedS& Address);

    /**
    @par Synopsis

    - GPIB.SetRemoteMode(Mode);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS Mode }
        @cell{ I }
        @cell{ Remote enable mode }
        @cell{ X }
        @cell{ X }
        @cell{ * }
      @endrow
    @endtable

    @par Description

    This statement is used to enable/disable remote
    programming of all GPIB devices. This instruction controls the state
    of the GPIB remote enable line (REN). When on, all instruments on
    the designated GPIB with programmable remote/local capabilities may
    be programmed. The default state for this instruction is off.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Mode }
        @cell{ True to enable remote programming of GPIB devices }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples
    @code
    GPIB.SetRemoteMode(true);
    @endcode

    @par See Also

    - GetRemoteMode()- Get the remote mode setting
    */
    static void SetRemoteMode(const BoolS& Mode);

    /**
    @par Synopsis

    - Mode = GPIB.GetRemoteMode();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ BoolS Mode }
        @cell{ O }
        @cell{ Remote programming mode }
        @cell{ X }
        @cell{ X }
        @cell{ * }
      @endrow
    @endtable

    @par Description

    This statement is used to get the status of the remote programming
    mode for all GPIB devices.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Remote programming mode  }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples
    @code
    BoolS RemoteMode = GPIB.GetRemoteMode();
    @endcode

    @par See Also
  
    - SetRemoteMode() - set Remote mode on or off
    */
    static BoolS GetRemoteMode();

    /**
    @par Synopsis

    - GPIB.Talk(Address, Message);
    - GPIB.Talk(Address, Data);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ StringS Message }
        @cell{ I }
        @cell{ String to send to instrument }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ Unsigned1D Data }
        @cell{ I }
        @cell{ Binary data to send to instrument }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement sends a string message or binary data to an instrument at the specified address.
    The binary data version is for backward compatibility with Cadence.
    The preferred method in Unison is to send a message string.@newline
    The end-of-identity handshake line (EOI) is asserted with the last character of the string.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Message }
        @cell{ String to send to instrument }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Binary data to send to instrument }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    GPIB.Talk(InstrAddr, MsgString);
    GPIB.Talk(InstrAddr, BinaryData);
    @endcode

    @par See Also
       
    - Listen() - receive data in response.
    - ListenInt() - get integer data
    - ListenUnsigned() - get Unsigned data
    - ListenFloat() - get Float data
    */
    static void Talk(const UnsignedS& Address, const StringS& Message);
    /** See @ref Talk() */
    static void Talk(const UnsignedS& Address, const UnsignedS1D& Data);

    /**
    @par Synopsis

    - Message = GPIB.Listen(Address);
    - Message = GPIB.Listen(Address, Bytes);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Bytes }
        @cell{ I }
        @cell{ Number of bytes to listen for }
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
      @endrow
      @startrow
        @cell{ StringS Message }
        @cell{ O }
        @cell{ Message received from specified address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement receives data from the specified address. It receives
    data from the instrument until the specified end-of-identity
    condition is found or a specified number of characters or elements
    is received.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Bytes }
        @cell{ Byte count to listen for. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ String data from instrument }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to access an address outside the range of valid GPIB addresses.

    @par Examples
    @code
    StringS Message = GPIB.Listen(InstrAddr);
    @endcode

    @par See Also

    - Talk() - send data to the receiving instrument
    - ListenInt() - get integer data
    - ListenUnsigned() - get Unsigned data
    - ListenFloat() - get Float data
    */
    static StringS Listen(const UnsignedS& Address);
    /** See @ref Listen() */
    static StringS Listen(const UnsignedS& Address, const UnsignedS& NumBytes);

    /**
    @par Synopsis

    - Message = GPIB.ListenInt(Address);
    - Message = GPIB.ListenInt(Address, LittleEndian);
    - Message = GPIB.ListenInt(Address, Size); 
    - Message = GPIB.ListenInt(Address, Size, LittleEndian);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Size }
        @cell{ I }
        @cell{ Number of elements }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ BoolS LittleEndian }
        @cell{ I }
        @cell{ Instrument is little endian }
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
      @endrow
      @startrow
        @cell{ IntS\, IntS1D Message }
        @cell{ O }
        @cell{ Message received from specified address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement receives data from the specified address.@newline
    If Size is specified, an array of data is received with length that is less than or equal to Size.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Size }
        @cell{ Maximum number of data items to return. }
      @endrow
      @startrow
        @cell{ LittleEndian }
        @cell{ The syntax always assumes that the instrument is sending
                back data in big endian format\, and will automatically 
                convert from big endian to little endian. If an instrument is 
                sending back data in little endian format\, then LittleEndian
                must be set True\, to tell the driver to skip the conversion. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Data from instrument }
      @endrow
    @endtable

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    IntS1D MessageArray = GPIB.ListenInt(InstrAddr);
    MessageArray = GPIB.ListenInt(InstrAddr, UnsignedS(256));
    @endcode

    @par See Also

    - Talk() - send data to the receiving instrument
    - Listen() - get String data
    - ListenUnsigned() - get Unsigned data
    - ListenFloat() - get Float data
    */
    static IntS1D ListenInt(const UnsignedS& Address);
    /** See @ref ListenInt() */
    static IntS1D ListenInt(const UnsignedS& Address, const UnsignedS& Size);
    /** See @ref ListenInt() */
    static IntS1D ListenInt(const UnsignedS& Address, const BoolS LittleEndian);
    /** See @ref ListenInt() */
    static IntS1D ListenInt(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian);

    /**
    @par Synopsis

    - Message = GPIB.ListenUnsigned(Address);
    - Message = GPIB.ListenUnsigned(Address, LittleEndian);
    - Message = GPIB.ListenUnsigned(Address, Size);
    - Message = GPIB.ListenUnsigned(Address, Size, LittleEndian);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Size }
        @cell{ I }
        @cell{ Number of UnsignedS elements }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ BoolS LittleEndian }
        @cell{ I }
        @cell{ Instrument is little endian }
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
      @endrow
      @startrow
        @cell{ UnsignedS\, UnsignedS1D Message }
        @cell{ O }
        @cell{ Message received from specified address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement receives data from the specified address.@newline
    If Size is specified, an array of data is received with length that is less than or equal to Size.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
        @header{ @endrow }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Size }
        @cell{ Maximum number of data items to return. }
      @endrow
      @startrow
        @cell{ LittleEndian }
        @cell{ The syntax always assumes that the instrument is sending
                back data in big endian format\, and will automatically 
                convert from big endian to little endian. If an instrument is 
                sending back data in little endian format\, then LittleEndian
                must be set True\, to tell the driver to skip the conversion. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to access an address outside the range of valid GPIB addresses.

    @par Examples
    @code
    UnsignedS1D MessageUArray = GPIB.ListenUnsigned(InstrAddr);
    MessageUArray = GPIB.ListenUnsigned(InstrAddr, UnsignedS(256));
    @endcode

    @par See Also
      
    - Talk() - send data to the receiving instrument
    - Listen() - get String data
    - ListenInt() - get integer data
    - ListenFloat() - get Float data
    */
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address);
    /** See @ref ListenUnsigned() */
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address, const UnsignedS& Size);
    /** See @ref ListenUnsigned() */
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address, const BoolS LittleEndian);
    /** See @ref ListenUnsigned() */
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian);

    /**
    @par Synopsis

    - Message = GPIB.ListenFloat(Address);
    - Message = GPIB.ListenFloat(Address, LittleEndian);
    - Message = GPIB.ListenFloat(Address, Size);
    - Message = GPIB.ListenFloat(Address, Size, LittleEndian);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Size }
        @cell{ I }
        @cell{ Number of FloatS sized elements }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ BoolS LittleEndian }
        @cell{ I }
        @cell{ Instrument is little endian }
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
      @endrow
      @startrow
        @cell{ FloatS\, FloatS1D Message }
        @cell{ O }
        @cell{ Message received from specified address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement receives data from the specified address.@newline
    If Size is specified, an array of data is received with length that is less than or equal to Size.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Size }
        @cell{ Maximum number of data items to return. }
      @endrow
      @startrow
        @cell{ LittleEndian }
        @cell{ The syntax always assumes that the instrument is sending
                back data in big endian format\, and will automatically 
                convert from big endian to little endian. If an instrument is 
                sending back data in little endian format\, then LittleEndian
                must be set True\, to tell the driver to skip the conversion. }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    FloatS1D MessageFArray = GPIB.ListenFloat(InstrAddr);
    MessageFArray = GPIB.ListenFloat(InstrAddr, UnsignedS(256));
    @endcode

    @par See Also

    - Talk() - send data to the receiving instrument
    - Listen() - get String data
    - ListenInt() - get integer data
    - ListenUnsigned() - get Unsigned data
    */
    static FloatS1D ListenFloat(const UnsignedS& Address);
    /** See @ref ListenFloat() */
    static FloatS1D ListenFloat(const UnsignedS& Address, const UnsignedS& Size);
    /** See @ref ListenFloat() */
    static FloatS1D ListenFloat(const UnsignedS& Address, const BoolS LittleEndian);
    /** See @ref ListenFloat() */
    static FloatS1D ListenFloat(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian);

    /**
    @par Synopsis

    - GPIB.UntalkUnlisten();

    @starttable
      @startrow
        @header{ }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement is used to globally disable all talkers and
    listeners by sending universal UNTALK (UNT) and UNLISTEN (UNL) commands.

    @par Context
    Not context dependent.

    @par Restrictions
    No restrictions apply.

    @par Errors
    None

    @par Examples
    @code
    GPIB.UntalkUnlisten();
    @endcode

    @par See Also
    - Talk()
    - Listen()
    */
    static void UntalkUnlisten();

    /**
    @par Synopsis

    - GPIB.DeviceClear();
    - GPIB.DeviceClear(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement is used to disable talkers and listeners either
    globally or at the specified address.The instrument is addressed to
    listen, and the select device clear (SDCL) command is sent. If no
    instrument is specified, a universal device clear (DCL) command is
    sent. If a particular instrument comes up in an unknown state, this
    instruction sets that instrument to its initial condition before
    testing begins.
 
    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    GPIB.DeviceClear();
    GPIB.DeviceClear(InstrAddr);
    @endcode

    @par See Also
    - UntalkUnlisten()
    */
    static void DeviceClear(const UnsignedS& Address = 0xFF);

    /**
    @par Synopsis

    - GPIB.Trigger(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This routine sends a trigger (GET) command to the device at the
    specified address. This trigger can be used to synchronize
    instruments on the GPIB or to initiate action within an instrument.

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to access an address outside the range of valid GPIB addresses.

    @par Examples
    @code
    GPIB.Trigger(InstrAddr);
    @endcode

    */
    static void Trigger(const UnsignedS& Address);

    /**
    @par Synopsis

    - Status = GPIB.Poll(Address);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @header{ X-Series }
        @header{ Diamond<sub>X</sub> }
        @header{ DxV }
      @endrow
      @startrow
        @cell{ UnsignedS Address }
        @cell{ I }
        @cell{ GPIB instrument address }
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
      @endrow
      @startrow
        @cell{ UnsignedS Status }
        @cell{ O }
        @cell{ Data from devices 8 bit status register }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This function polls the device 8-bit status register. This command
    does not interrupt the processor on the instrument, so it is a quick
    method for determining the status of the instrument.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Address }
        @cell{ GPIB Instrument address }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Status register data }
      @endrow
    @endtable

    @par Context
    In test programs using Instancing, this API can only be used within an OwnershipContext of the GPIB, a SingleExecution context, or a Serialization loop.
    Refer to the @ref UTL_INSTANCE interface for additional details.

    @par Restrictions
    No restrictions apply.

    @par Errors
    - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to access an address outside the range of valid GPIB
    addresses.

    @par Examples
    @code
    UnsignedS Status = GPIB.Poll(InstrAddr);
    @endcode

    @par See Also
    - Detect() - check a device is at the address
    */
    static UnsignedS Poll(const UnsignedS& Address);
  /** @} */
};

extern UTL_SYSTEM SYS;      /**< Instantiated class for @ref SYSTEM "SYS." driver APIs */
extern UTL_SEQUENCER SEQ;   /**< Instantiated class for @ref SEQUENCER "SEQ." driver APIs */
extern UTL_GPIB GPIB;       /**< Instantiated class for @ref GPIBAPIs "GPIB." driver APIs */

} // namespace UTL

