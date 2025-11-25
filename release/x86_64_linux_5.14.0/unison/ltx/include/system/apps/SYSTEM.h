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



enum SYS_CONNECT_PATH
{
    SYS_PATH_INSTRUMENT,         // Connects the instrument
    SYS_PATH_DUT,                // Connects the DUT
    SYS_PATH_RIPPLE,             // Connect the ripple input of the instrument.
    SYS_PATH_LOCAL,              // Connect using digital local bus
    SYS_PATH_INSTRUMENT_REPLACE, // Connects the instrument with possible replacement of existing connection.
    SYS_PATH_LAST
};

#define SYS_LAST_CONNECT_PATH = SYS_PATH_LOCAL

enum SYS_CONNECT_MODE
{
    SYS_DSP_MODE_SE,              // Single-ended
    SYS_DSP_MODE_SE_SHORTED,      // Single-ended on two analog bus lines
    SYS_DSP_MODE_DIFF,            // Differential
    SYS_DSP_MODE_DIFF_SHORTED,    // Differential on four lines
    SYS_DSP_MODE_DIFF_AC,         // AC differential
    SYS_DSP_MODE_DIFF_AC_SHORTED, // AC differential on four lines
    SYS_DSP_MODE_PSEUDO_DIFF,     // Pseudo-differential
    SYS_VI_MODE_LOCAL,            // Local
    SYS_VI_MODE_REMOTE,           // Remote
    SYS_VI_MODE_REMOTE_HIZ,       // Remote with high impedance
    SYS_VI_MODE_VM,               // Voltmeter
    SYS_VI_MODE_SE,               // Single-ended for VIs
    SYS_VI_MODE_DIFF,             // Differential for VIs
    SYS_DIGITAL_MODE_SE_SHORTED,  // Digital on two analog bus lines
    SYS_DMM_MODE_MEASURE_V,       // Measure voltage
    SYS_DMM_MODE_MEASURE_I,       // Measure current
    SYS_DMM_MODE_MEASURE_R2W,     // Measure resistance, 2-wire
    SYS_DMM_MODE_MEASURE_R4W,     // Measure resistance, 4-wire
    SYS_MODE_ABUS,                // Analog or cal bus lines
    SYS_DIGITAL_MODE_LOCAL,       // Connect digital to calibration bus
    SYS_TAILOR_MODE_LOCAL,        // Local
    SYS_TAILOR_MODE_REMOTE,       // Remote
    SYS_VI_MODE_DIFF_HIGH,        // Differential 2 high sense lines for VIs
    SYS_VI_MODE_DIFF_CME_HIGH,    // Differential common mode error on the high sense line for VIs
    //SYS_VI_MODE_DIFF_LOW,         // Removed due to SPR192983. Differential 2 low sense lines for VIs
    //SYS_VI_MODE_DIFF_CME_LOW,     // Removed due to SPR192983. Differential common mode error on the low sense line for VIs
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
  SYS_BUS_PARALLEL,  // X-Series & Diamondx DUT Bus. Required Param: Address.
  SYS_BUS_I2C,       // Diamondx & DxV User I2C Bus. Required Param: ClockFrequency, SlaveID, AddressLength. ("SPIMode" and "SPIEnable" are N/A)
  SYS_BUS_SPI        // Diamondx & DxV User SPI Bus. Required Param: ClockFrequency, SPIMode, SPIEnable. ("AddressLength" and "SlaveID" are N/A)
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
    DUT_BOARD_MAIN, // MAIN on X-Series,   I2c 0 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX1, // AUX  on X-Series,   I2c 1 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX2, // unused on X-Series, I2c 2 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX3, // unused on X-Series, I2c 3 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX4, // unused on X-Series, I2c 4 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX5, // unused on X-Series, I2c 5 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX6, // unused on X-Series, I2c 6 on Diamond<sub>X</sub>/DxV
    DUT_BOARD_AUX7  // unused on X-Series, I2c 7 on Diamond<sub>X</sub>/DxV
};

enum TESTER_CRATE
{
    RACK_CRATE,
    TESTHEAD_CRATE
};

enum SYNC_REF_SOURCE_TYPE
{
    SYNC_REF_SOURCE_CPU,              // trigger is source is CPU
    SYNC_REF_SOURCE_SEQUENCE          // trigger is source is sequence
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

// Diag-specific enums
#if 1
typedef EnumS<SYSTEM_DIAG_EVSW_RX_CHECKER_MODE> SYSDiagRxCheckerModeS;
typedef EnumS<SYSTEM_DIAG_EVSW_SRC> SYSDiagEvswSrcS;
typedef EnumS<SYSTEM_DIAG_PRBS_START_STOP> SYSDiagPrbsStartStopS;
typedef EnumS<SYSTEM_DIAG_PRBS_RECEIVE> SYSDiagPrbsReceiveS;
typedef EnumS<SYSTEM_DIAG_PRBS_TRANSMIT> SYSDiagPrbsTransmitS;
typedef EnumS<SYSTEM_DIAG_REF_RESISTOR> SYSDiagRefResistorS;
#endif


struct BoardInfoStruct
{
    UnsignedS Prefix;       // 3-digit part number prefix
    UnsignedS PartNumber;   // 4-digit part number
    UnsignedS Variation;    // the board variation
    StringS Revision;       // the board revision
    StringS SerialNumber;   // the board serial number
    StringS Date;           // the date the board EEPROM was last programmed
    StringS PartName;       // the board name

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

struct SYSBusConfigInfoStruct
{
    FloatS    ClockFrequency;   /* Bus clock frequency. */
    UnsignedS SlaveID;          /* GPI2C: The slave ID of the I2C slave device to talk to. For GPSPI: The SlaveID is N/A.  */
    UnsignedS AddressLength;    /* GPI2C: The number of address bytes to send (0..4) to an I2C device. For GPSPI: The AddressLength is N/A.*/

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

struct SYSBusExtendedConfigInfoStruct
{
    FloatS    ClockFrequency;/* Bus clock frequency. */
    UnsignedS SlaveID; /* GPI2C: The slave ID of the I2C slave device to talk to. For GPSPI: The SlaveID is N/A. */
    UnsignedS AddressLength; /* GPI2C: The number of address bytes to send (0..4) . For GPSPI: The AddressLength is N/A.*/
    DUTBusSpiModeS SPIMode; /* GPSPI: The SPI Mode.*/
    BoolS SPIEnable;   /* GPSPI: Whether to init or disable the SPI port.*/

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


//typedef Struct<BOARD_INFO_STRUCT> BoardInfoStruct;
//typedef Struct<SYSTEM_BUS_CONFIG_INFO_STRUCT> SYSBusConfigInfoStruct;

//  methods only; no data
class UTL_SYSTEM
{
public:

    // API
    //

    // DUT Power Control

    static void EnableDUTPower(const PinML& Pins);


    static void DisableDUTPower(const PinML& Pins);


    static SYSPowerStateM1D ReadDUTPowerStatus(const PinML& Pins);


    // System Information


    static BoolS TesterSimulated();


    static BoolS TestHeadPowered();


    static BoolS DUTBoardPresent();


    static BoolS DUTBoardPowered();


    static BoardInfoStruct ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm);


    static void ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData);
    static void ReadDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS& Count, UnsignedS1D& Data, const UnsignedS1D& SimulatedData);


    static void WriteDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS& Data);
    static void WriteDUTBoardInfo(const DUTBoardIDPromS& IDProm, const UnsignedS& Address, const UnsignedS1D& Data);


    static BoardInfoStruct TesterBoardInfo(const TesterCrateS& Crate, const IntS& Slot, BoolS& SlotValid);


    static StringS1D GetHardwareType( const IntS& Slot, BoolS& SlotValid);


    static StringS GetTesterName();


    static StringS GetTesterOS();


    static StringS GetTesterBuildNumber();


    static StringS GetTestHeadType();


    static StringS GetProgramFileName();


    static StringS GetProgramPath();



    static ObjectSL GetProgramContext();


    static StringS GetStatementName();




    static IntM GetSoftwareBin();

// @cond DoNotProcess

    static BoolS ModuleIMAMode();
// @endcond

// @cond DoNotProcess

    static BoolS IMAHost();
// @endcond

// @cond DoNotProcess

    static IntS GetNumberOfIMAModules();
// @endcond

// @cond DoNotProcess

    static IntS GetIMAModuleNumber();
// @endcond


        static IntS GetNumberOfInstances();


        static IntS GetInstanceNumber();

        // Sync References


    static void ConnectSyncRef(const PinML &Pins, const StringS &SyncRef, const SyncRefSourceTypeS& Source = SYNC_REF_SOURCE_CPU);


    static void DisconnectSyncRef(const PinML &Pins);


    static void GenerateTrigger(const PinML &Pins);


    static BoolM1D ReadTriggerState(const PinML &Pins, const BoolM1D &SimulatedData);


    static void ClearTrigger(const PinML &Pins);


    static ConnectStateM   GetTriggerConnectState (const PinM&  Pin,  const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);
    static ConnectStateM1D GetTriggerConnectState (const PinML& Pins, const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);


    static StringS   GetTriggerSyncRef (const PinM&  Pin,  const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);
    static StringS1D GetTriggerSyncRef (const PinML& Pins, const SyncRefSourceTypeS& SysTrigType = SYNC_REF_SOURCE_CPU);

    // Calibration and Analog Buses



    static void Connect(const PinML& Pins1, const SYSConnectPathS& Path1, const SYSConnectModeS& Mode1, const PinML& Pins2, const SYSConnectPathS& Path2, const SYSConnectModeS& Mode2, const PinML& RefPins = UTL_VOID);


    static void Disconnect(const PinML& Pins1, const PinML& Pins2);


    static void DisconnectAll();


    static ConnectStateM GetConnectState(const PinM &Pin);
    static ConnectStateM1D GetConnectState(const PinML& Pins);

    // DUT Bus Access


    static void ConfigDUTBus(const PinM& Pin, const SYSBusConfigInfoStruct& ConfigInfo);

    static void ConfigDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const SYSBusConfigInfoStruct& ConfigInfo);

    static void ConfigDUTBus(const PinM& Pin, const SYSBusExtendedConfigInfoStruct& ConfigInfo);

    static void ConfigDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const SYSBusExtendedConfigInfoStruct& ConfigInfo);


    static void WriteDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedM& Data);
    static void WriteDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedM1D& DataArray);
    static void WriteDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS& Data);
    static void WriteDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS1D& Data);

    static void ReadDUTBus(const PinM& Pin, const UnsignedS& Address, UnsignedM &Data, const UnsignedM &SimulatedData);
    static void ReadDUTBus(const PinM& Pin, const UnsignedS& Address, const UnsignedS& Count, UnsignedM1D &Data, const UnsignedM1D &SimulatedData);

    static void ReadDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, UnsignedS& Data, const UnsignedS& SimulatedData);
    static void ReadDUTBus(const SYSBusTypeS& BusType, const UnsignedS& BusInstance, const UnsignedS& Address, const UnsignedS& Count, UnsignedS1D& Data, const UnsignedS1D& SimulatedData);

    // Driver Callback



    static void InstallDriverCallbackHandler(void(*Handler)());


    static void UninstallDriverCallbackHandler();

    // 


    static IntS Command(const StringS &cmd);
};

class UTL_SEQUENCER
{

public:
    // Sequencer

    static void BeginRecording(const StringS& Name);


    static void EndRecording();


    static void Delete(const StringS& Name);

    static void DeleteAll();

    static StringS1D GetSequenceNames();


    static void Start(const StringS& Name);


    static void Stop();


    static void SetTimeout(const FloatS& Time);


    static FloatS GetTimeout();


    static void QueueDelay(const StringS& DelayName, const FloatS& Time);


    static BoolS Wait();


    static void Wait(const StringS& DelayName);
    static void Wait(const FloatS& Time);


    static void WaitForTrigger(const PinM &Pin);

    //static void ClearTrigger(const StringS& SyncRef);
};


#define GPIB_EOS_TERMINATE 0x04
#define GPIB_EOS_END 0x08
#define GPIB_EOS_8BIT 0x10
#define GPIB_EOS_DEFAULT 0x14
#define GPIB_EOS_NEWLINE 0x0A

#define GPIB_MAX_ADDRESS 30

class UTL_GPIB
{

public:
// @cond INTERNAL
    UTL_GPIB();
// @endcond
    // GPIB

    static void Initialize(const UnsignedS& Address, const UnsignedS& EOSData, const UnsignedS& EOSChar);


    static UnsignedS GetEosMode(const UnsignedS& Address);


    static UnsignedS GetEosChar(const UnsignedS& Address);


    static BoolS Detect(const UnsignedS& Address);


    static void SetTimeout(const UnsignedS& Address, const FloatS& Timeout);


    static FloatS GetTimeout(const UnsignedS& Address);


    static void SetRemoteMode(const BoolS& Mode);


    static BoolS GetRemoteMode();


    static void Talk(const UnsignedS& Address, const StringS& Message);
    static void Talk(const UnsignedS& Address, const UnsignedS1D& Data);


    static StringS Listen(const UnsignedS& Address);
    static StringS Listen(const UnsignedS& Address, const UnsignedS& NumBytes);


    static IntS1D ListenInt(const UnsignedS& Address);
    static IntS1D ListenInt(const UnsignedS& Address, const UnsignedS& Size);
    static IntS1D ListenInt(const UnsignedS& Address, const BoolS LittleEndian);
    static IntS1D ListenInt(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian);


    static UnsignedS1D ListenUnsigned(const UnsignedS& Address);
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address, const UnsignedS& Size);
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address, const BoolS LittleEndian);
    static UnsignedS1D ListenUnsigned(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian);


    static FloatS1D ListenFloat(const UnsignedS& Address);
    static FloatS1D ListenFloat(const UnsignedS& Address, const UnsignedS& Size);
    static FloatS1D ListenFloat(const UnsignedS& Address, const BoolS LittleEndian);
    static FloatS1D ListenFloat(const UnsignedS& Address, const UnsignedS& Size, const BoolS LittleEndian);


    static void UntalkUnlisten();


    static void DeviceClear(const UnsignedS& Address = 0xFF);


    static void Trigger(const UnsignedS& Address);


    static UnsignedS Poll(const UnsignedS& Address);
};

extern UTL_SYSTEM SYS;      /* Instantiated class for "SYS." driver APIs */
extern UTL_SEQUENCER SEQ;   /* Instantiated class for "SEQ." driver APIs */
extern UTL_GPIB GPIB;       /* Instantiated class for "GPIB." driver APIs */

} // namespace UTL

