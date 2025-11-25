#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

// @cond INTERNAL

/*
 * dev/UTLSysSupport.h
 * Structure definitions in /vobs/idrivers/include/dev/dev/UTLSysSupport.h
 * This file is meant to contain common definitions between the generic
 * and phisical drivers, such as the structures passed down via
 * properties. This file is separate from the SYSTEM.h to reduce the
 * compile time for the user.
 * The file has to be included from the
 * /vobs/idrivers/include/dev/UnisonDriver.h header file.
 */

#pragma once

#include "UTLPropertyManager.h"
const  char *const SYSTEM_NAME     = "system";
const  char *const SYSTEM_GDT_NAME = "SYSTEM";

extern int          SaveEosMode[GPIB_MAX_ADDRESS+1];
extern unsigned int SaveEosChar[GPIB_MAX_ADDRESS+1];
extern unsigned int SavePoll[GPIB_MAX_ADDRESS+1];
extern double       SaveTimeout[GPIB_MAX_ADDRESS+1];
extern int          SaveRemoteEnable;
extern std::string  SaveListen[GPIB_MAX_ADDRESS+1];
extern std::string  SaveTalk[GPIB_MAX_ADDRESS+1];
extern unsigned int SaveAddr;
extern UTL_PROPERTY_MANAGER *SystemPropertyManager;

namespace UTL
{
// Enums to identify properties for SYSTEM
// For backwards compatability add new enums to the end of the list!
enum SYSTEM_PR
{
	SYSTEM_PR_INVALID = -1,
	SYSTEM_PR_CONNECT_STATE,
	SYSTEM_PR_ADAPTERBOARD,
	SYSTEM_PR_SITE_CHANGE,
	SYSTEM_PR_POWER,
	SYSTEM_PR_HEAD_POWER,
	SYSTEM_PR_DB_POWER,
	SYSTEM_PR_DB_PRESENT,
	SYSTEM_PR_DB_IDPROM,
	SYSTEM_PR_DB_PREFIX,
	SYSTEM_PR_DB_PART_NUMBER,
	SYSTEM_PR_DB_VARIATION,
	SYSTEM_PR_DB_REVISION,
	SYSTEM_PR_DB_SERIAL_NUMBER,
	SYSTEM_PR_DB_DATE,
	SYSTEM_PR_HEAD_TYPE,
	SYSTEM_PR_ABUS_TO_DUT,
	SYSTEM_PR_ABUS_TO_SYSTEM,
	SYSTEM_PR_ABUS_TO_CAL_LF,
	SYSTEM_PR_ABUS_TO_CAL_LS,
	SYSTEM_PR_ABUS_TO_CAL_HF,
	SYSTEM_PR_ABUS_TO_CAL_HS,
	SYSTEM_PR_CONNECT_PIN_SETUP,
	SYSTEM_PR_CONFIG_BUS_SETUP,
	SYSTEM_PR_BUS_IO_SETUP,
	SYSTEM_PR_BUS_READ_DATA,
	SYSTEM_PR_SEQ_SETUP,
	SYSTEM_PR_SEQ_TIMEOUT,
	SYSTEM_PR_SEQ_DELAY_SETUP,
	SYSTEM_PR_SEQ_WAIT,
	SYSTEM_PR_SEQ_TRIGGER_SETUP,
	SYSTEM_PR_SEQ_NAMES,
	SYSTEM_PR_SEQ_MEM_SIZE,
	SYSTEM_PR_SYNC_SETUP,
	SYSTEM_PR_SYNC_TRIGGER,
	SYSTEM_PR_SYNC_READ_TRIGGER,
	SYSTEM_PR_SYNC_CLEAR_TRIGGER,
	SYSTEM_PR_SYNC_MODEL_TASK,              // SyncReference model interface task
	SYSTEM_PR_PIN_FILTER,
	SYSTEM_PR_MASTER_CLOCK,
	SYSTEM_PR_MASTER_TICKS,
	SYSTEM_PR_DMM_CONNECT_STATE,
	SYSTEM_PR_ABUS_CONNECT_QUERY,
	SYSTEM_PR_ABUS_CONNECT_SETUP,
	SYSTEM_PR_FLASH_HEADER,
    SYSTEM_PR_BOARD_TEMP,
    SYSTEM_PR_MCL_EXEC,
	SYSTEM_PR_DCV_REGISTER_ACCESS,
	SYSTEM_PR_BUS_NO_PIN_IO_SETUP,
	SYSTEM_PR_BUS_NO_PIN_READ_DATA,
	SYSTEM_PR_DCV_DMD_TASK,      //Legacy Diamond check/cal/verify
	SYSTEM_PR_DCV_XS_MS_TASK,    //Legacy Testscape check/cal/verify
	SYSTEM_PR_DCV_XS_DIG_TASK,   //Legacy X-series digital check/cal/verify
	SYSTEM_PR_DCV_HSIO_TASK,
	SYSTEM_PR_DCV_FAN_SPEED,
	SYSTEM_PR_DCV_FAN_SERVO,
	SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT,
	SYSTEM_PR_DCV_TEMP_SENSOR,
	SYSTEM_PR_DCV_RELAY_CONTROL,
	SYSTEM_PR_DCV_EXEC_TEST,
	SYSTEM_PR_DCV_EVENT_BUS_CHECK,
	SYSTEM_PR_DCV_REF_RESISTOR,
	SYSTEM_PR_DCV_DC_INIT,
	SYSTEM_PR_DCV_DC_CONTROL,
	SYSTEM_PR_DCV_INSTRUMENT_INFO,
	SYSTEM_PR_DCV_NOMINAL_CAL_FACTOR,
	SYSTEM_PR_DCV_VMEASURE,
	SYSTEM_PR_DCV_IS_CALIBRATED,
	SYSTEM_PR_DCV_STATUS_ITEM,
	SYSTEM_PR_DCV_MEASURE_SETUP,
	SYSTEM_PR_DCV_READ_MEASURED,
	SYSTEM_PR_DCV_CAL_OBJECT,
	SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP,
	SYSTEM_PR_DB_READ_EEPROM,
	SYSTEM_PR_DB_EEPROM_SETUP,
	SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE,
	SYSTEM_PR_DCV_LOAD_CAL,
	SYSTEM_PR_TRIGGER_STATUS_CPU,
	SYSTEM_PR_TRIGGER_STATUS_SEQUENCE,
	SYSTEM_PR_TRIGGER_SYNCREF_CPU,
	SYSTEM_PR_TRIGGER_SYNCREF_SEQUENCE
};

} // namespace UTL


//enum SYNC_REF_END_INFO_TASK
//{
//	SYNC_REF_END_INFO_DEF_TASK
//};

//Task list for SYSTEM_CONNECT_PIN_SETUP structure
enum SYSTEM_CONNECT_PIN_SETUP_TASK
{
	SYSTEM_CONNECT_PIN_TASK,
	SYSTEM_DISCONNECT_PIN_TASK,
        SYSTEM_DISCONNECT_ALL_TASK,
        SYSTEM_CONNECT_CPMU_PIN_TASK,
	SYSTEM_DISCONNECT_CPMU_PIN_TASK
};

struct SYSTEM_CONNECT_PIN_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_CONNECT_PIN_SETUP_TASK Task;
    const PinML &Pins1, &Pins2;
    const SYSConnectPathS &Path1, &Path2;
    const SYSConnectModeS &Mode1, &Mode2;
    const PinML &RefPins;

    SYSTEM_CONNECT_PIN_SETUP_STRUCT(SYSTEM_CONNECT_PIN_SETUP_TASK task,
    		const PinML &pins1, const PinML &pins2,
	        const SYSConnectPathS &path1, const SYSConnectPathS &path2,
	        const SYSConnectModeS &mode1, const SYSConnectModeS &mode2) :
		Task(task), Pins1(pins1), Pins2(pins2), Path1(path1), Path2(path2), Mode1(mode1), Mode2(mode2), RefPins(UTL_VOID) {}
    SYSTEM_CONNECT_PIN_SETUP_STRUCT(SYSTEM_CONNECT_PIN_SETUP_TASK task,
    		const PinML &pins1, const PinML &pins2) :
    	Task(task), Pins1(pins1), Pins2(pins2), Path1(UTL_VOID), Path2(UTL_VOID), Mode1(UTL_VOID), Mode2(UTL_VOID), RefPins(UTL_VOID) {}
    SYSTEM_CONNECT_PIN_SETUP_STRUCT(SYSTEM_CONNECT_PIN_SETUP_TASK task,
            const PinML &pins1, const PinML &pins2,
	        const SYSConnectPathS &path1, const SYSConnectPathS &path2,
            const SYSConnectModeS &mode1, const SYSConnectModeS &mode2,
            const PinML& refPins) :
		Task(task), Pins1(pins1), Pins2(pins2), Path1(path1), Path2(path2), Mode1(mode1), Mode2(mode2), RefPins(refPins) {}
};

enum ClearInstrumentPtrPinType
{
    DigitalPinType = 1,
    ViPinType      = 2,
    DspPinType     = 4
};

struct SYSTEM_LOAD_DIAMOND_RESOURCE_STRUCT: public UTL_GENERIC_STRUCT
{
    const PinML &Pins;
    int PinTypes;

    SYSTEM_LOAD_DIAMOND_RESOURCE_STRUCT(const PinML &pins, int pinTypes) : 
       Pins(pins), PinTypes(pinTypes) {}
};

struct SYSTEM_LOAD_CAL_STRUCT: public UTL_GENERIC_STRUCT
{
    const PinML &Pins;
    int PinTypes;

    SYSTEM_LOAD_CAL_STRUCT(const PinML &pins, int pinTypes) : 
       Pins(pins), PinTypes(pinTypes) {}
};

struct UTL_ABUS_CONNECT_QUERY_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSConnectPathS& Path; // DUT, INSTRUMENT, RIPPLE
    SYSConnectModeS& Mode; // SE, DIFF, LOCAL, REMOTE, etc.
    UnsignedM2D&  ConnectionPoints; // Line usage for each pin and
                                    // connection
    UnsignedM1D&  ConnectionNum;    // Size for ConnectionPoints 
    UnsignedM2D&  ConnectionID;     // ID for each connection
    const PinML&  RefPins;

    UTL_ABUS_CONNECT_QUERY_STRUCT (SYSConnectPathS& path,
                                   SYSConnectModeS& mode,
                                   UnsignedM2D&  connection_points,
                                   UnsignedM1D&  connection_num, 
                                   UnsignedM2D&  connection_id,
                                   const PinML&  ref_pins) :
        Path(path), Mode(mode), ConnectionPoints(connection_points),
        ConnectionNum(connection_num), ConnectionID(connection_id),
        RefPins(ref_pins) {}    

    UTL_ABUS_CONNECT_QUERY_STRUCT (SYSConnectPathS& path,
                                   SYSConnectModeS& mode,
                                   UnsignedM2D&  connection_points,
                                   UnsignedM1D&  connection_num, 
                                   UnsignedM2D&  connection_id) :
        Path(path), Mode(mode), ConnectionPoints(connection_points),
        ConnectionNum(connection_num), ConnectionID(connection_id),
        RefPins(UTL_VOID) {}


    UTL_ABUS_CONNECT_QUERY_STRUCT (SYSConnectPathS& path,
                                   SYSConnectModeS& mode) :
        Path(path), Mode(mode), ConnectionPoints(UTL_VOID), ConnectionNum(UTL_VOID),
        ConnectionID(UTL_VOID), RefPins(UTL_VOID) {}

    UTL_ABUS_CONNECT_QUERY_STRUCT () :
        Path(UTL_VOID), Mode(UTL_VOID), ConnectionPoints(UTL_VOID), ConnectionNum(UTL_VOID),
        ConnectionID(UTL_VOID), RefPins(UTL_VOID) {}

    void SetPathAndMode(const SYSConnectPathS& path, const SYSConnectModeS& mode)
        {
        Path = path;
        Mode = mode;
        }

}; 

//Task list for UTL_ABUS_CONNECT_SETUP_STRUCT structure
enum UTL_ABUS_CONNECT_SETUP_TASK
{
	UTL_ABUS_CONNECT_TASK,
	UTL_ABUS_CONNECT_LOCAL_TASK,
	UTL_ABUS_DISCONNECT_TASK,
	UTL_ABUS_DISCONNECT_LOCAL_TASK
};

struct UTL_ABUS_CONNECT_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    UTL_ABUS_CONNECT_SETUP_TASK Task;     // Task to execute 
    SYSConnectPathS& Path; 	          // DUT, INSTRUMENT, RIPPLE
    SYSConnectModeS& Mode;     	          // SE, DIFF, LOCAL, REMOTE, etc.
    UnsignedM1D&     ConnectionID;        // ID for the connection
    UnsignedM1D&     ConnectionPoints;    // Lines involved in the connection.
    int              Slot;                // Used for DVM connections, set to slot of connecting instr.   
    const PinML&     Pins2;
    const PinML&     RefPins;

    
    UTL_ABUS_CONNECT_SETUP_STRUCT (UTL_ABUS_CONNECT_SETUP_TASK task,
                                   SYSConnectPathS& path,
                                   SYSConnectModeS& mode,
                                   UnsignedM1D& connection_id,
                                   UnsignedM1D& connection_points,
								   int          slot,
								   const PinML& pins2):
        Task(task), Path(path), Mode(mode), ConnectionID(connection_id),
        ConnectionPoints(connection_points), Slot(slot), Pins2(pins2), RefPins(UTL_VOID) {}

    UTL_ABUS_CONNECT_SETUP_STRUCT (UTL_ABUS_CONNECT_SETUP_TASK task,
                                   SYSConnectPathS& path,
                                   SYSConnectModeS& mode,
                                   UnsignedM1D& connection_id,
                                   UnsignedM1D& connection_points):
        Task(task), Path(path), Mode(mode), ConnectionID(connection_id),
        ConnectionPoints(connection_points), Slot(-1), Pins2(UTL_VOID), RefPins(UTL_VOID) {}
		
    UTL_ABUS_CONNECT_SETUP_STRUCT (UTL_ABUS_CONNECT_SETUP_TASK task,
                                   SYSConnectPathS& path,
                                   SYSConnectModeS& mode,
                                   UnsignedM1D& connection_id,
                                   UnsignedM1D& connection_points,
								   const PinML& pins2):
        Task(task), Path(path), Mode(mode), ConnectionID(connection_id),
        ConnectionPoints(connection_points), Pins2(pins2), Slot(-1), RefPins(UTL_VOID) {}

    //assign the ref pins
    UTL_ABUS_CONNECT_SETUP_STRUCT (UTL_ABUS_CONNECT_SETUP_TASK task,
                                   SYSConnectPathS& path,
                                   SYSConnectModeS& mode,
                                   UnsignedM1D& connection_id,
                                   UnsignedM1D& connection_points,
								   const PinML& pins2,
                                   const PinML& refPins):
        Task(task), Path(path), Mode(mode), ConnectionID(connection_id),
        ConnectionPoints(connection_points), Pins2(pins2), Slot(-1), RefPins(refPins) {}

}; 

//Task list for SYSTEM_DUT_BOARD_DATA structure
enum SYSTEM_DUT_BOARD_DATA_TASK
{
	SYSTEM_DUT_WRITE_TASK,
	SYSTEM_DUT_READ_TASK
};

struct SYSTEM_DUT_BOARD_DATA_STRUCT: public UTL_GENERIC_STRUCT
{
	SYSTEM_DUT_BOARD_DATA_TASK Task;
	const DUTBoardIDPromS& IDProm;
	const UnsignedS& Address;
	const UnsignedS& Count; // for read only
	const UnsignedS1D& Data;

	SYSTEM_DUT_BOARD_DATA_STRUCT(SYSTEM_DUT_BOARD_DATA_TASK task, const DUTBoardIDPromS& idProm, const UnsignedS& addr, const UnsignedS& cnt) :
		Task(task), IDProm(idProm), Address(addr), Count(cnt), Data(UTL_VOID) {}

	SYSTEM_DUT_BOARD_DATA_STRUCT(SYSTEM_DUT_BOARD_DATA_TASK task, const DUTBoardIDPromS& idProm, const UnsignedS& addr, const UnsignedS1D& data) :
		Task(task), IDProm(idProm), Address(addr), Count(UTL_VOID), Data(data) {}
};

//Task list for SYSTEM_CONFIG_BUS_SETUP_STRUCT structure
enum SYSTEM_CONFIG_BUS_SETUP_TASK
{
	SYSTEM_CONFIG_BUS_TASK
};

struct SYSTEM_CONFIG_BUS_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
	SYSTEM_CONFIG_BUS_SETUP_TASK Task;
	const FloatS &ClockFrequency; // Bus clock frequency
	const UnsignedS &SlaveID; // I2C device ID
	const UnsignedS &AddressLength; // I2C address length in bytes
	const DUTBusSpiModeS &SPIMode; // SPI Mode
	const BoolS &SPIEnable; // SPI output enable
	SYSTEM_CONFIG_BUS_SETUP_STRUCT(SYSTEM_CONFIG_BUS_SETUP_TASK task,
			const FloatS &clockFrequency, const UnsignedS &slaveID,
				       const UnsignedS &addressLength,
				       const DUTBusSpiModeS &spiMode,
				       const BoolS &spiEnable) :
		Task(task), ClockFrequency(clockFrequency), SlaveID(slaveID),
			  AddressLength(addressLength), SPIMode(spiMode), SPIEnable(spiEnable) {}
	SYSTEM_CONFIG_BUS_SETUP_STRUCT(const FloatS &clockFrequency, const UnsignedS &slaveID,
                                       const UnsignedS &addressLength, const DUTBusSpiModeS &spiMode,
				       const BoolS &spiEnable) :
		Task(SYSTEM_CONFIG_BUS_TASK), ClockFrequency(clockFrequency),
		  SlaveID(slaveID), AddressLength(addressLength),
		  SPIMode(spiMode), SPIEnable(spiEnable) {}
};

struct SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
	SYSTEM_CONFIG_BUS_SETUP_TASK Task;
	const SYSBusTypeS &BusType;    // bus Type, ie: I2c, Parallel..
	const UnsignedS   &BusInstance; // based 0 instance.
	const FloatS &ClockFrequency; // Bus clock frequency
	const UnsignedS &SlaveID; // I2C device ID
	const UnsignedS &AddressLength; // I2C address length in bytes
	const DUTBusSpiModeS &SPIMode; // SPI Mode
	const BoolS &SPIEnable; // SPI output enable

	SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT(SYSTEM_CONFIG_BUS_SETUP_TASK task,
			const SYSBusTypeS& busType, const UnsignedS& busInstance, 
			const FloatS &clockFrequency, const UnsignedS &slaveID,
					      const UnsignedS &addressLength,
					      const DUTBusSpiModeS &spiMode,
					      const BoolS &spiEnable) :
		Task(task), BusType(busType), BusInstance(busInstance), ClockFrequency(clockFrequency), SlaveID(slaveID),
		  AddressLength(addressLength), SPIMode(spiMode), SPIEnable(spiEnable) {}
	SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT(const SYSBusTypeS& busType, 
			const UnsignedS& busInstance, const FloatS &clockFrequency,
					      const UnsignedS &slaveID, const UnsignedS &addressLength,
					      const DUTBusSpiModeS &spiMode,
					      const BoolS &spiEnable) :
		Task(SYSTEM_CONFIG_BUS_TASK), BusType(busType), BusInstance(busInstance), ClockFrequency(clockFrequency),
		  SlaveID(slaveID), AddressLength(addressLength), SPIMode(spiMode), SPIEnable(spiEnable) {}
};

//Task list for SYSTEM_BUS_IO_SETUP structure
enum SYSTEM_BUS_IO_SETUP_TASK
{
	SYSTEM_BUS_WRITE_WORD_TASK,
	SYSTEM_BUS_WRITE_ARRAY_TASK,
	SYSTEM_BUS_READ_WORD_TASK,
	SYSTEM_BUS_READ_ARRAY_TASK
};

struct SYSTEM_BUS_IO_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_BUS_IO_SETUP_TASK Task;
    const UnsignedS   &Address;
    const UnsignedM1D &Data;
    const UnsignedS   &Count;           // for read only
          UnsignedM1D &ReadData;

    SYSTEM_BUS_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task) :
        Task(task), Address(UTL_VOID), Data(UTL_VOID), ReadData(UTL_VOID), Count(UTL_VOID) {}
    SYSTEM_BUS_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const UnsignedS &address,
	        const UnsignedM1D &data) :
        Task(task), Address(address),  Data(data),     ReadData(UTL_VOID), Count(UTL_VOID) {}
    SYSTEM_BUS_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const UnsignedS &address,
	        const UnsignedM1D &data, const UnsignedS &count) :
        Task(task), Address(address),  Data(data),     ReadData(UTL_VOID), Count(count) {}
    SYSTEM_BUS_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const UnsignedS &address, UnsignedM1D &data) :
        Task(task), Address(address),  Data(UTL_VOID), ReadData(data),     Count(UTL_VOID) {}
    SYSTEM_BUS_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const UnsignedS &address, UnsignedM1D &data, const UnsignedS &count) :
        Task(task), Address(address),  Data(UTL_VOID), ReadData(data),     Count(count) {}
};


struct SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_BUS_IO_SETUP_TASK Task;
    const SYSBusTypeS &BusType;
    const UnsignedS   &BusInstance;
    const UnsignedS   &Address;
    const UnsignedS1D   &Data;
    const UnsignedS   &Count;           // for read only
          UnsignedS1D &ReadData;

  SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const SYSBusTypeS& busType, const UnsignedS& busInstance, const UnsignedS &address, UnsignedS1D& readDataArr, const UnsignedS& count) :
    Task(task), BusType(busType), BusInstance(busInstance), Address(address), Data(UTL_VOID), ReadData(readDataArr), Count(count) {}
  SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const SYSBusTypeS& busType, const UnsignedS& busInstance, const UnsignedS &address, const UnsignedS1D& data) :
        Task(task), BusType(busType), BusInstance(busInstance), Address(address), Data(data), ReadData(UTL_VOID), Count(UTL_VOID) {}
  SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT(SYSTEM_BUS_IO_SETUP_TASK task, const SYSBusTypeS& busType, const UnsignedS& busInstance, const UnsignedS &address, const UnsignedS1D& data, const UnsignedS& count) :
        Task(task), BusType(busType), BusInstance(busInstance), Address(address), Data(data), ReadData(UTL_VOID), Count(count) {}

};

//Task list for SYSTEM_SEQ_SETUP structure
enum SYSTEM_SEQ_SETUP_TASK
{
	SYSTEM_SEQ_BEGIN_RECORDING_TASK,
	SYSTEM_SEQ_END_RECORDING_TASK,
	SYSTEM_SEQ_DELETE_TASK,
	SYSTEM_SEQ_DELETE_ALL_TASK,
	SYSTEM_SEQ_START_TASK,
	SYSTEM_SEQ_STOP_TASK
};

struct SYSTEM_SEQ_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_SEQ_SETUP_TASK Task;
    const StringS &Name;

    SYSTEM_SEQ_SETUP_STRUCT(SYSTEM_SEQ_SETUP_TASK task, const StringS &name) :
		Task(task), Name(name) {}
};

//Task list for SYSTEM_SEQ_DELAY_SETUP structure
enum SYSTEM_SEQ_DELAY_SETUP_TASK
{
	SYSTEM_SEQ_QUEUE_DELAY_TASK,
	SYSTEM_SEQ_WAIT_QUEUED_DELAY_TASK,
	SYSTEM_SEQ_WAIT_DELAY_TASK
};

struct SYSTEM_SEQ_DELAY_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_SEQ_DELAY_SETUP_TASK Task;
    const StringS &DelayName;
    const FloatS &Time;

    SYSTEM_SEQ_DELAY_SETUP_STRUCT(SYSTEM_SEQ_DELAY_SETUP_TASK task, const StringS &delayName,
	        const FloatS &time) :
		Task(task), DelayName(delayName), Time(time) {}
};

//Task list for SYSTEM_SEQ_TRIGGER_SETUP structure
enum SYSTEM_SEQ_TRIGGER_SETUP_TASK
{
	SYSTEM_SEQ_WAIT_TRIGGER_TASK,
	SYSTEM_SEQ_CLEAR_TRIGGER_TASK
};

struct SYSTEM_SEQ_TRIGGER_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_SEQ_TRIGGER_SETUP_TASK Task;
    const StringS &SyncRef;

    SYSTEM_SEQ_TRIGGER_SETUP_STRUCT(SYSTEM_SEQ_TRIGGER_SETUP_TASK task, const StringS &syncRef) :
		Task(task), SyncRef(syncRef) {}
};

//typedef StructS<BOARD_INFO_STRUCT> BoardInfoStruct;
//typedef StructS<SYNC_REF_END_INFO_STRUCT> SyncRefEndInfoStruct;
//typedef StructS1D<SYNC_REF_END_INFO_STRUCT> SyncRefEndInfoStruct1D;
//typedef StructS<SYSTEM_BUS_CONFIG_INFO_STRUCT> SYSBusConfigInfoStruct;

//Task list for SYSTEM_SYNC_SETUP structure
enum SYSTEM_SYNC_SETUP_TASK
{
	SYSTEM_SYNC_CONNECT_TASK,
	SYSTEM_SYNC_DISCONNECT_TASK
};

struct SYSTEM_SYNC_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_SYNC_SETUP_TASK Task;
    const StringS& Name;
    const IntM1D& SyncRefLine;
    const SyncRefSourceTypeS SyncRefSource;

    SYSTEM_SYNC_SETUP_STRUCT(SYSTEM_SYNC_SETUP_TASK task) :
        Task(task), Name(UTL_VOID), SyncRefLine(UTL_VOID), SyncRefSource(UTL_VOID) {}
    SYSTEM_SYNC_SETUP_STRUCT(SYSTEM_SYNC_SETUP_TASK task, const StringS& name, const IntM1D& line, 
			     const SyncRefSourceTypeS& syncRefSource) :
        Task(task), Name(name), SyncRefLine(line), SyncRefSource(syncRefSource) {}
};



enum SYSTEM_FLASH_HEADER_TASK_ENUM
{
	SYSTEM_FLASH_SERIAL_NUMBER_TASK,
	SYSTEM_FLASH_PART_NUMBER_TASK,
	SYSTEM_FLASH_BOARD_VERSION_TASK,
	SYSTEM_FLASH_BOARD_REVISION_TASK
};

struct SYSTEM_FLASH_HEADER_STRUCT: public UTL_GENERIC_STRUCT
{
	SYSTEM_FLASH_HEADER_TASK_ENUM Task;
	const UnsignedS&              Slot;
  const UnsignedS&              Address;
	StringS&                      Value;

	SYSTEM_FLASH_HEADER_STRUCT(SYSTEM_FLASH_HEADER_TASK_ENUM task, const UnsignedS &slot, const UnsignedS &address, StringS& value) :
		Task(task), Slot(slot), Address(address), Value(value) {}
};

// **************************************************************
// Structure and enums to support EVO_SyncReference Model Interface

enum UTL_SR_TASK
{
    UTL_SR_BEGIN, 
    UTL_SR_SYNCREF_EXECPREP = UTL_SR_BEGIN,
    UTL_SR_SYNCREF_EXECUTE,

    UTL_SR_GET_SRC_LINES,
    UTL_SR_GET_DEST_LINES,
    UTL_SR_GET_BKP_LINES,
    UTL_SR_GET_PATTERN_TRIGGER,
    UTL_SR_GET_GDT_LINES,
    UTL_SR_GET_PAT_TRIG_GDT_LINE,

    UTL_SR_SUBMIT_THREAD,
    UTL_SR_UNSUBMIT_THREAD,
    UTL_SR_CHANGE_THREAD,
    UTL_SR_CONNECT_PAT,
    UTL_SR_DISCONNECT_PAT,
    UTL_SR_GLOBAL_RESOLVE,
    UTL_SR_LINE_ALLOC_REPORT,
    UTL_SR_PAT_TRIG_REPORT,

    UTL_SR_REPORT_RF_TRIGGGER_PINS,
    UTL_SR_RESOLVE_RF_TRIGGGERS,
    UTL_SR_REPORT_DELETED_RF_SETUP,

    UTL_SR_INVALID                      // always last
};

struct UTL_SR_TASK_STRUCT : public UTL_GENERIC_STRUCT {

    int                 Task;
    int                 Result;
    int                 ObjId1;
    int                 ObjId2;
    int                 Value;
    const StringS&	SyncName;
    const PinML&	Pins;
    IntM&               Line;
    IntM1D&		Lines;
    IntM1D&             Crates;
    const PinML&        SubstitutePins;
    bool                IsSource;
    int                 ContextID;
    int                 TransactionCount;
    UTL::SITE           Site;
    const StringS&      OnStartSubFlowName;

    utl_HWAttr          HwTypes;
    std::vector<int>    SlotId;
    std::vector<int>    SegmentId;
    std::vector<int>    InstanceId;
    std::vector<int>    SyncLinesVal;
    std::vector<std::string> SyncRefs;

    UTL_SR_TASK_STRUCT(int task, int id1 = -1, int id2 = -1, int value = -1) :
        Task(task), Result(true), ObjId1(id1), ObjId2(id2), Value(value), SyncName(UTL_VOID), Pins(UTL_VOID), Line(UTL_VOID), Lines(UTL_VOID), Crates(UTL_VOID),
        SubstitutePins(UTL_VOID), IsSource(false), ContextID(-1), TransactionCount(0), OnStartSubFlowName(UTL_VOID) {}

    UTL_SR_TASK_STRUCT(int task, const StringS& syncName, IntM& line) :
        Task(task), Result(true), ObjId1(-1), ObjId2(-1), Value(-1), SyncName(syncName), Pins(UTL_VOID), Line(line), Lines(UTL_VOID), Crates(UTL_VOID),
        SubstitutePins(UTL_VOID), IsSource(false), ContextID(-1), TransactionCount(0), OnStartSubFlowName(UTL_VOID){}

    UTL_SR_TASK_STRUCT(int task, const StringS& syncName, const PinML& pins, IntM1D& lines) :
        Task(task), Result(true), ObjId1(-1), ObjId2(-1), Value(-1), SyncName(syncName), Pins(pins), Line(UTL_VOID), Lines(lines), Crates(UTL_VOID),
        SubstitutePins(UTL_VOID), IsSource(false), ContextID(-1), TransactionCount(0), OnStartSubFlowName(UTL_VOID) {}

    UTL_SR_TASK_STRUCT(int task, const StringS& syncName, const PinML& pins, IntM1D& crates, IntM1D& lines) :
        Task(task), Result(true), ObjId1(-1), ObjId2(-1), Value(-1), SyncName(syncName), Pins(pins), Line(UTL_VOID), Lines(lines), Crates(crates),
        SubstitutePins(UTL_VOID), IsSource(false), ContextID(-1), TransactionCount(0), OnStartSubFlowName(UTL_VOID) {}

    UTL_SR_TASK_STRUCT(int task, utl_HWAttr hwTypes) :
        Task(task), Result(true), ObjId1(-1), ObjId2(-1), Value(-1), SyncName(UTL_VOID), Pins(UTL_VOID), Line(UTL_VOID), Lines(UTL_VOID), Crates(UTL_VOID),
        SubstitutePins(UTL_VOID), IsSource(false), ContextID(-1), TransactionCount(0), OnStartSubFlowName(UTL_VOID), HwTypes(hwTypes) {}

    UTL_SR_TASK_STRUCT(int task, const StringS& syncName, const PinML& pins, const PinML& substitutePins, bool isSource, int contextID, int transactionCount) :
        Task(task), Result(true), ObjId1(-1), ObjId2(-1), Value(-1), SyncName(syncName), Pins(pins), Line(UTL_VOID), Lines(UTL_VOID), Crates(UTL_VOID),
        SubstitutePins(substitutePins), IsSource(isSource), ContextID(contextID), TransactionCount(transactionCount), OnStartSubFlowName(UTL_VOID) {}

    UTL_SR_TASK_STRUCT(int task, const StringS& onStartSubFlowName) :
        Task(task), Result(true), ObjId1(-1), ObjId2(-1), Value(-1), SyncName(UTL_VOID), Pins(UTL_VOID), Line(UTL_VOID), Lines(UTL_VOID), Crates(UTL_VOID),
        SubstitutePins(UTL_VOID), IsSource(false), ContextID(-1), TransactionCount(0), OnStartSubFlowName(onStartSubFlowName) {}

};

enum SYSTEM_BOARD_TEMP_TASK_ENUM
{
  SYSTEM_BOARD_TEMP_TASK
};

struct SYSTEM_BOARD_TEMP_STRUCT: public UTL_GENERIC_STRUCT
{
	SYSTEM_BOARD_TEMP_TASK_ENUM Task;
	const UnsignedS&            Slot;
  const UnsignedS&            Device;
  const UnsignedS&            Offset;
	FloatS&                     Temperature;

	SYSTEM_BOARD_TEMP_STRUCT(SYSTEM_BOARD_TEMP_TASK_ENUM task, const UnsignedS &slot, const UnsignedS &device, const UnsignedS &offset, FloatS &temperature) :
		Task(task), Slot(slot), Device(device), Offset(offset), Temperature(temperature) {}
};



//-------------------------------------------------------------------------------------------------
// SYSTEM_DCV_REGISTER_ACCESS_STRUCT (SYSTEM_PR_DCV_REGISTER_ACCESS)
//-------------------------------------------------------------------------------------------------

enum SYSTEM_DCV_REGISTER_ACCESS_ACTION
{
   SYSTEM_DCV_REG_ACCESS_READ,
   SYSTEM_DCV_REG_ACCESS_WRITE
};

struct SYSTEM_DCV_REGISTER_ACCESS_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   SYSTEM_DCV_REGISTER_ACCESS_ACTION m_action;
   const char   *m_registerName;
   const unsigned int  m_registerAddress;
   const unsigned int  m_slot;
   const unsigned int  m_segment;
   const PinM&         m_pin;     // for future use
   const unsigned int  m_format;  // for future use
   unsigned int  m_data;          // this can be read or write data

public:
   // Constructor for slot-only Read/Write API
   SYSTEM_DCV_REGISTER_ACCESS_STRUCT(SYSTEM_DCV_REGISTER_ACCESS_ACTION action,
      const char   *regName,
      const unsigned int  slot,
      const unsigned int  segment,
      unsigned int  data) :
      m_action(action),
      m_registerName(regName), m_registerAddress(0),
      m_slot(slot), m_segment(segment), m_data(data),
      m_pin(UTL_VOID), m_format(0)
      {}

   // Constructor for slot-only Read/Write API with register address specified
   // as unsigned int.
   SYSTEM_DCV_REGISTER_ACCESS_STRUCT(SYSTEM_DCV_REGISTER_ACCESS_ACTION action,
      const unsigned int  regAddr,
      const unsigned int  slot,
      const unsigned int  segment,
      unsigned int  data) :
      m_action(action),
      m_registerName(""), m_registerAddress(regAddr),
      m_slot(slot), m_segment(segment), m_data(data),
      m_pin(UTL_VOID), m_format(0)
      {}

   // Constructor for slot and pin Read/Write API
   SYSTEM_DCV_REGISTER_ACCESS_STRUCT(SYSTEM_DCV_REGISTER_ACCESS_ACTION action,
      const char   *regName,
      const unsigned int  slot,
      const unsigned int  segment,
      const PinM&   pin,
      const unsigned int format,
      unsigned int  data) :
      m_action(action),
      m_registerName(regName), m_registerAddress(0),
      m_slot(slot), m_segment(segment), m_data(data),
      m_pin(UTL_VOID), m_format(0)
      {}

   unsigned int getData(void) const           { return m_data; }
   void setData(unsigned int dat)             { m_data = dat; }
   const unsigned int getSlot(void) const     { return m_slot; }
   const unsigned int getSegment(void) const  { return m_segment; }
   const char *getRegName(void) const         { return m_registerName; }
   const unsigned int getRegAddr(void) const  { return m_registerAddress; }
   const SYSTEM_DCV_REGISTER_ACCESS_ACTION getAction(void) const  { return m_action; }
};

struct SYSTEM_DCV_STATUS_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const char   *m_statusItem;
   const unsigned int  m_slot;
   const unsigned int  m_segment;
   bool m_data;          // this can be read or write data

public:
   SYSTEM_DCV_STATUS_STRUCT(
        const char   *item
      , const unsigned int  slot
      , const unsigned int  segment
      , bool data) :
        m_statusItem(item)
      , m_slot(slot)
      , m_segment(segment)
      , m_data(data)
      {}

   bool getStatus(void) const                   { return m_data; }
   void setStatus(bool dat)                     { m_data = dat; }
   const unsigned int getSlot(void) const       { return m_slot; }
   const unsigned int getSegment(void) const    { return m_segment; }
   const char *getItemName(void) const          { return m_statusItem; }
};  // SYSTEM_DCV_STATUS_STRUCT



// Diag related enums and classes start here.

enum SYSTEM_DCV_TASK_ACTION
{
	SYSTEM_DCV_TASK_INIT,
	SYSTEM_DCV_TASK_EXECUTE,
	SYSTEM_DCV_TASK_CLEANUP,
	SYSTEM_DCV_TASK_LOAD_LIBRARY,
	SYSTEM_DCV_TASK_UNLOAD_LIBRARY
};

struct SYSTEM_DCV_DMD_TASK_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_DCV_TASK_ACTION Action;
    const char *TaskName;
    const char *LibName;

    SYSTEM_DCV_DMD_TASK_STRUCT(SYSTEM_DCV_TASK_ACTION action,
                               const char *taskName,
                               const char *libName) :
       Action(action), TaskName(taskName), LibName(libName) {}
};

struct SYSTEM_DCV_XS_TASK_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_DCV_TASK_ACTION Action;
    const char *TaskInitName;     //Init function to be run before each task
    const char *TaskExecName;     //Task to be run 
    const char *TaskCleanupName;  //Cleanup function to be run after each task
    const char *LibName;          //Library where above functions all live

    SYSTEM_DCV_XS_TASK_STRUCT(SYSTEM_DCV_TASK_ACTION action,
                              const char *initName,
                              const char *execName,
                              const char *cleanupName,
                              const char *libName) :
       Action(action),
       TaskInitName(initName),
       TaskExecName(execName),
       TaskCleanupName(cleanupName),
       LibName(libName)
       {}
};

struct SYSTEM_DCV_HSIO_TASK_STRUCT: public UTL_GENERIC_STRUCT
{
    SYSTEM_DCV_TASK_ACTION Action;
    const char *TaskName;
    const char *LibName;

    SYSTEM_DCV_HSIO_TASK_STRUCT(SYSTEM_DCV_TASK_ACTION action,
                                const char *taskName,
                                const char *libName) :
       Action(action), TaskName(taskName), LibName(libName) {}
};

enum SYSTEM_DCV_EVENT_BUS_ACTION
{
   SYSTEM_DCV_EVENT_BUS_RX_CHECK,              // Set RX checker mode
   SYSTEM_DCV_EVENT_BUS_TX_SOURCE,             // Set TX checker source
   SYSTEM_DCV_EVENT_BUS_SET_PRBS_GEN,          // Enable / disable PRBS generator
   SYSTEM_DCV_EVENT_BUS_GET_CHECKER_STATUS,
   SYSTEM_DCV_EVENT_BUS_CLEAR_CHECKER_STATUS,
   SYSTEM_DCV_EVENT_BUS_IMA_RX_PRBS,           // Enable / disable receive PRBS
   SYSTEM_DCV_EVENT_BUS_IMA_TX_PRBS,           // Enable / disable transmit PRBS
   SYSTEM_DCV_EVENT_BUS_GET_IMA_CHECKER_STATUS,    // get inter-IMA check status
   SYSTEM_DCV_EVENT_BUS_CLEAR_IMA_CHECKER_STATUS,
   SYSTEM_DCV_EVENT_BUS_IMA_RESET_PRBS,			// Reset PRBS
};

// Not all modes are supported by all instruments.  For example, Phoenix THCTL
// does not support measure current.
enum SYSTEM_DCV_FORCE_MEASURE_MODE
{
   // Actions intended for low-level control of DC resources:
   SYSTEM_DCV_FORCE_VSRC_DAC,
   SYSTEM_DCV_FORCE_VSRC_INTERNAL_CONFIG,
   SYSTEM_DCV_FORCE_VSRC_RANGE,
   SYSTEM_DCV_FORCE_VSRC_POLARITY,
   SYSTEM_DCV_FORCE_VSRC_SET_RELAYS,
   SYSTEM_DCV_FORCE_ISRC_DAC,
   SYSTEM_DCV_FORCE_ISRC_INTERNAL_CONFIG,
   SYSTEM_DCV_FORCE_ISRC_SET_RELAYS,
   SYSTEM_DCV_VMEASURE_SET_RELAYS,
   // Actions intended for higher-level (single operation) control of DC
   // resources:
   SYSTEM_DCV_FORCE_VOLTAGE,
   SYSTEM_DCV_FORCE_CURRENT,
   SYSTEM_DCV_MEASURE_VOLTAGE,
   SYSTEM_DCV_MEASURE_CURRENT,
};

// This struct is shared by several fan-related properties.
struct SYSTEM_DCV_FAN_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   double m_speed; // units = duty cycle for write, RPM for read
   double m_low_speed_limit;
   bool   m_servo_enable;

public:
   SYSTEM_DCV_FAN_STRUCT(
      const unsigned int  slot,
      const double        speed,
      const bool          servo_enable) :
         m_slot(slot),
         m_speed(speed),
         m_low_speed_limit(0.0),
         m_servo_enable(servo_enable)
      {}

   const unsigned int getSlot(void) const     { return m_slot; }
   double getSpeed(void) const                { return m_speed; }   // get returns speed in RPM
   void setSpeed(const double s)              { m_speed = s; }      // set expects speed in % duty cycle (0 <= s <= 1.0)
   double getLowLimit(void) const             { return m_low_speed_limit; }   // returns low limit in RPM
   void   setLowLimit(double lim)             { m_low_speed_limit = lim; }    // sets low limit in RPM
   bool   getEnableFlag(void) const           { return m_servo_enable; }
};

struct SYSTEM_DCV_TEMPERATURE_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   const unsigned int  m_sensor;
   double m_data;

public:
   SYSTEM_DCV_TEMPERATURE_STRUCT(
      const unsigned int  slot,
      const unsigned int  sensor,
      double  data) :
      m_slot(slot), m_sensor(sensor), m_data(data)
      {}

   double getData(void) const                 { return m_data; }
   void setData(double       dat)             { m_data = dat; }
   const unsigned int getSlot(void) const     { return m_slot; }
   const unsigned int getSensor(void) const   { return m_sensor; }
};

struct SYSTEM_DCV_RELAY_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   const std::string   m_relayName;
   bool                m_relayState;  // true==closed, false==open

public:
   // Constructor
   SYSTEM_DCV_RELAY_STRUCT(
      const unsigned int  slot,
      const std::string   relayName,
      bool  state) :
      m_slot(slot), m_relayName(relayName), m_relayState(state)
      {}

   bool getState(void) const                 { return m_relayState; }
   void setState(bool     state)             { m_relayState = state; }
   const unsigned int getSlot(void) const    { return m_slot; }
   const std::string& getName(void) const    { return m_relayName; }
};

struct SYSTEM_DCV_EXEC_TEST_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   const std::string   m_instrumentName;
   const std::string   m_testName;
   int                 m_status;  // test return status; should really be UDS::DiagStatus

public:
   // Constructor
   SYSTEM_DCV_EXEC_TEST_STRUCT(
      const unsigned int  slot,
      const std::string   instrumentName,
      const std::string   testName,
      int  status) :
      m_slot(slot), m_testName(testName), m_status(status)
      {}

   bool getStatus(void) const                  { return m_status; }
   void setStatus(int     status)              { m_status = status; }
   const unsigned int getSlot(void) const      { return m_slot; }
   const std::string& getTestName(void) const  { return m_testName; }
   const std::string& getInstrumentName(void) const  { return m_instrumentName; }
};

struct SYSTEM_DCV_EVENT_CHECK_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   const SYSTEM_DCV_EVENT_BUS_ACTION  m_action;
   const SYSDiagRxCheckerModeS   m_rxCheckerMode;
   const bool                    m_stopOnError;
   const SYSDiagEvswSrcS         m_evswSource;
   const SYSDiagPrbsStartStopS   m_prbsStartStop;
   const bool                    m_forceError;
   const SYSDiagPrbsReceiveS     m_prbsReceiveEnable;
   const SYSDiagPrbsTransmitS    m_prbsTransmitEnable;
   bool                          m_status;
   const bool                    m_central;
   std::string                   m_resourceName;
   const unsigned int            m_resourceNum;

public:
   // Constructor
   SYSTEM_DCV_EVENT_CHECK_STRUCT(
      const unsigned int                 slot,
      const SYSTEM_DCV_EVENT_BUS_ACTION  action,
      const SYSDiagRxCheckerModeS        rxCheckerMode,
      const bool                         stopOnError,
      const SYSDiagEvswSrcS              evswSource,
      const SYSDiagPrbsStartStopS        prbsStartStop,
      const bool                         forceError,
      const SYSDiagPrbsReceiveS          prbsReceiveEnable,
      const SYSDiagPrbsTransmitS         prbsTransmitEnable,
      bool                               status,
      const bool                         central,
      std::string                        resourceName,
      const unsigned int                 resourceNum
      ) :
      m_slot(slot), m_action(action),
      m_rxCheckerMode(rxCheckerMode),
      m_stopOnError(stopOnError),
      m_evswSource(evswSource),
      m_prbsStartStop(prbsStartStop),
      m_forceError(forceError),
      m_prbsReceiveEnable(prbsReceiveEnable),
      m_prbsTransmitEnable(prbsTransmitEnable),
      m_status(status),
      m_central(central),
      m_resourceName(resourceName),
      m_resourceNum(resourceNum)
      {}

   const unsigned int getSlot(void) const                       { return m_slot; }
   const SYSTEM_DCV_EVENT_BUS_ACTION getAction(void) const      { return m_action; }
   const SYSDiagRxCheckerModeS  getRxCheckerMode(void) const    { return m_rxCheckerMode; }
   const SYSDiagEvswSrcS        getEvswSource() const           { return m_evswSource; }
   const SYSDiagPrbsStartStopS  getPrbsStartStopSelect() const  { return m_prbsStartStop; }
   const SYSDiagPrbsReceiveS    getPrbsReceiveEnable() const    { return m_prbsReceiveEnable; }
   const SYSDiagPrbsTransmitS   getPrbsTransmitEnable()  const  { return m_prbsTransmitEnable; }
   const bool                   getStopOnError() const          { return m_stopOnError; }
   const bool                   getForceError() const           { return m_forceError; }
   const bool                   getStatus(void) const           { return m_status; }
   void setStatus(int  status)                                  { m_status = status; }
   const bool                   getCentral(void) const          { return m_central; }
   const std::string            getResourceName(void) const     { return m_resourceName; }
   const unsigned int           getResourceNum(void) const      { return m_resourceNum; }
};

struct SYSTEM_DCV_REF_RESISTOR_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int         m_slot;
   const SYSDiagRefResistorS  m_resistor;

public:
   // Constructor
   SYSTEM_DCV_REF_RESISTOR_STRUCT(
      const unsigned int                 slot,
      const SYSDiagRefResistorS          resistor
      ) :
      m_slot(slot), m_resistor(resistor)
      {}

   const unsigned int           getSlot(void) const      { return m_slot; }
   const SYSDiagRefResistorS    getResistor(void) const  { return m_resistor; }
};

struct SYSTEM_DCV_DC_INIT_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int         m_slot;

public:
   // Constructor
   SYSTEM_DCV_DC_INIT_STRUCT(
      const unsigned int                 slot
      ) :
      m_slot(slot)
      {}

   const unsigned int           getSlot(void) const      { return m_slot; }
};

struct SYSTEM_DCV_DC_CONTROL_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   // The member data are specified in the same order here as used in the DCV
   // generic PMU API, just so I can keep things straight in my own mind.  BW.
   const unsigned int  m_slot;
   SYSTEM_DCV_FORCE_MEASURE_MODE  m_force_meas_mode;
   const double        m_voltage;
   const double        m_vrange;
   const double        m_current;
   const double        m_irange;
   const bool          m_relay_state;  // true=closed, false=open

public:
   // Constructor
   SYSTEM_DCV_DC_CONTROL_STRUCT(
      const unsigned int  slot,
      SYSTEM_DCV_FORCE_MEASURE_MODE  mode,
      const double        voltage,
      const double        vrange,
      const double        current,
      const double        irange,
      const bool          relay_state
      ) :
      m_slot(slot),
      m_force_meas_mode(mode),
      m_voltage(voltage),
      m_vrange(vrange), 
      m_current(current),
      m_irange(irange),
      m_relay_state(relay_state)
      {}

   const unsigned int  getSlot(void) const         { return m_slot; }
   const SYSTEM_DCV_FORCE_MEASURE_MODE  getMode(void)  { return m_force_meas_mode; }
   const double        getVoltage(void) const      { return m_voltage; }
   const double        getVrange(void) const       { return m_vrange; }
   const double        getCurrent(void) const      { return m_current; }
   const double        getIrange(void) const       { return m_irange; }
   const bool          getRelayState(void) const   { return m_relay_state; }
};

struct SYSTEM_DCV_INSTRUMENT_INFO_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   // The member data are specified in the same order here as used in the DCV
   // generic PMU API, just so I can keep things straight in my own mind.  BW.
   const unsigned int  m_slot;
   std::string         m_instrumentName;
   std::string         m_partNumber;
   std::string         m_serialNumber;

public:
   // Constructor
   SYSTEM_DCV_INSTRUMENT_INFO_STRUCT(
      const unsigned int  slot,
      std::string         name,
      std::string         partNum,
      std::string         serialNum
      ) :
      m_slot(slot),
      m_instrumentName(name),
      m_partNumber(partNum),
      m_serialNumber(serialNum)
      {}

   const unsigned int  getSlot(void) const     { return m_slot; }
   const std::string   getName(void) const     { return m_instrumentName; }
   const std::string   getPartNum(void) const  { return m_partNumber; }
   const std::string   getSerialNum(void) const { return m_serialNumber; }
   void  setName(const std::string name)       { m_instrumentName = name; }
   void  setPartNum(const std::string PN)      { m_partNumber = PN; }
   void  setSerialNum(const std::string SN)    { m_serialNumber = SN; }
};

struct SYSTEM_DCV_NOMINAL_CAL_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   bool                m_use_nominal_cal_values;

public:
   // Constructor
   SYSTEM_DCV_NOMINAL_CAL_STRUCT(
      const unsigned int  slot,
      bool                nom
      ) :
      m_slot(slot),
      m_use_nominal_cal_values(nom)
      {}

   const unsigned int  getSlot(void) const     { return m_slot; }
   const bool          getNominal(void) const  { return m_use_nominal_cal_values; }
   void                setNominal(bool nom)    { m_use_nominal_cal_values = nom; }
};

struct SYSTEM_DCV_IS_CALIBRATED_STRUCT : public UTL_GENERIC_STRUCT
{
private:
   const unsigned int  m_slot;
   bool                m_is_calibrated;

public:
   // Constructor
   SYSTEM_DCV_IS_CALIBRATED_STRUCT(
      const unsigned int  slot,
      bool                calibrated
      ) :
      m_slot(slot),
      m_is_calibrated(calibrated)
      {}

   const unsigned int  getSlot(void) const             { return m_slot; }
   const bool          getCalibrated(void) const       { return m_is_calibrated; }
   void                setCalibrated(bool calibrated)  { m_is_calibrated = calibrated; }
};

struct SYSTEM_DCV_CAL_OBJECT_STRUCT : public UTL_GENERIC_STRUCT
{
public:
   const unsigned int   m_slot;
   bool                 m_is_calibration;
	 void               * m_cal_object;

   // Constructor
   SYSTEM_DCV_CAL_OBJECT_STRUCT(
      const unsigned int  slot,
      bool                isCalibration
      ) :
      m_slot(slot),
      m_is_calibration(isCalibration),
      m_cal_object(0)
      {}

};

struct SYSTEM_DCV_VMEASURE_STRUCT : public UTL_GENERIC_STRUCT
{
public:
   const unsigned int  m_slot;
   const unsigned int  m_instance;
   const unsigned int  m_num_samples;
   const bool          m_must_use_hw;
   const double        m_sample_period;
   double              m_vmeas;
   std::vector<double> m_vmeas_samples;

public:
   // Constructor
   SYSTEM_DCV_VMEASURE_STRUCT(
      const unsigned int  slot,
      const unsigned int  instance,
      const unsigned int  num_samples,
      const bool          must_use_hw,
      const double        sample_period,
      double              vmeas
      ) :
        m_slot(slot)
      , m_instance(instance)
      , m_num_samples(num_samples)
      , m_must_use_hw(must_use_hw)
      , m_sample_period(sample_period)
      , m_vmeas(vmeas)
      {}

   const unsigned int  getSlot(void) const     { return m_slot; }
   const double        getVmeas(void) const    { return m_vmeas; }
   void                setVmeas(double v)      { m_vmeas = v; }
};


//-------------------------------------------------------------------------------------------------
// SYSTEM_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------
//
class SYSTEM_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
	public:

		SYSTEM_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT(SYSTEM_GDT_NAME, hw_type)
		{}

		~SYSTEM_GDT_Instrument()
		{}

		int	 OnLoad( void )
		{
			return 0;
		}
		int	 OnUnload( void )
		{
			return 0;
		}

		int	 Initialize 	 (void);
		void GetProperties   (const PinML& pins);
		void CheckProperties (const PinM&  pin);
		void ApplyProperties (const PinM&  pin);
		void DoOperation 	 (const PinML& pins, int operation);

		virtual	void InitializeSpecific(void);
};

static const char *I2C_GDT_NAME = "I2C";
//-------------------------------------------------------------------------------------------------
// SYSTEM_I2C_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------
//
class SYSTEM_I2C_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
public:

	SYSTEM_I2C_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT(I2C_GDT_NAME, hw_type)
	{}
	~SYSTEM_I2C_GDT_Instrument()
	{}

	int OnLoad(void)
	{
		return 0;
	}
	int OnUnload(void)
	{
		return 0;
	}

	int Initialize(void);
	void GetProperties(const PinML& pins);
	void CheckProperties(const PinM& pin);
	void ApplyProperties(const PinM& pin);
	void DoOperation(const PinML& pins, int operation);

	virtual void InitializeSpecific(void);
};


static const char *SPI_GDT_NAME = "SPI";
//-------------------------------------------------------------------------------------------------
// SYSTEM_SPI_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------
//
class SYSTEM_SPI_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
public:

	SYSTEM_SPI_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT(SPI_GDT_NAME, hw_type)
	{}
	~SYSTEM_SPI_GDT_Instrument()
	{}

	int OnLoad(void)
	{
		return 0;
	}
	int OnUnload(void)
	{
		return 0;
	}

	int Initialize(void);
	void GetProperties(const PinML& pins);
	void CheckProperties(const PinM& pin);
	void ApplyProperties(const PinM& pin);
	void DoOperation(const PinML& pins, int operation);

	virtual void InitializeSpecific(void);
};

//	Define the GDT property, operation, and panel IDs here. We are using the term "panel" instead of the old term "link".
//	Note that the names should NOT be instrument specific (e.g.  // VI_GDT_PR_VFORCE), because we are looking for reusing
//	this code for multiple instruments with small modifications.
//
enum SYSTEM_GDT_PR
{
	SYSTEM_GDT_PR_VFORCE,
	SYSTEM_GDT_PR_VFORCE_RANGE,
	SYSTEM_GDT_PR_CONNECT_PATH,
	SYSTEM_GDT_PR_CONNECT_MODE
};

enum SYSTEM_GDT_OP
{
	SYSTEM_GDT_OP_MEASURE,
	SYSTEM_GDT_OP_INITIALIZE
};

enum SYSTEM_GDT_PANEL
{
	SYSTEM_GDT_PANEL_DIBUP5V,
	SYSTEM_GDT_PANEL_DIBUN5V,
	SYSTEM_GDT_PANEL_DIBUR5V,
	SYSTEM_GDT_PANEL_DIBUP12V,
	SYSTEM_GDT_PANEL_DIBUP24V,
	SYSTEM_GDT_PANEL_I2C,
	SYSTEM_GDT_PANEL_DMM,
	SYSTEM_GDT_PANEL_SECONDARY
};

enum SYSTEM_GDT_GRAPHIC_TAG
{
	SYSTEM_GDT_TAG_TEXT1,
	SYSTEM_GDT_TAG_BOX1,
	SYSTEM_GDT_TAG_LINE1
};

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Enums
//
// Define the GDT property, operation, and panel IDs here. We are
// using the term "panel" instead of the old term "link". Note that
// the names should NOT be instrument specific (e.g.
// HCOVI_GDT_PR_VFORCE), because we are looking for reusing this code
// for multiple instruments with small modifications.
//
enum SYS_GDT_PR
{
	//	general GDT properties
	//
	SYS_GDT_PR_POWER,

	SYS_GDT_PR_CONNECT_STATE,

	// EEPROM GDT properties
	SYS_GDT_PR_ADAPTERBOARD,
	SYS_GDT_PR_SITE_CHANGE,
	SYS_GDT_PR_HEAD_POWER,
	SYS_GDT_PR_DB_POWER,
	SYS_GDT_PR_DB_PRESENT,
	SYS_GDT_PR_DB_IDPROM,
	SYS_GDT_PR_DB_PREFIX,
	SYS_GDT_PR_DB_PART_NUMBER,
	SYS_GDT_PR_DB_VARIATION,
	SYS_GDT_PR_DB_REVISION,
	SYS_GDT_PR_DB_SERIAL_NUMBER,
	SYS_GDT_PR_DB_DATE,
	SYS_GDT_PR_HEAD_TYPE,
	SYS_GDT_PR_ABUS_TO_DUT,
	SYS_GDT_PR_ABUS_TO_SYSTEM,
	SYS_GDT_PR_ABUS_TO_CAL_LF,
	SYS_GDT_PR_ABUS_TO_CAL_LS,
	SYS_GDT_PR_ABUS_TO_CAL_HF,
	SYS_GDT_PR_ABUS_TO_CAL_HS,
	SYS_GDT_PR_CONNECT_PIN_SETUP,
	SYS_GDT_PR_CONFIG_BUS_SETUP,
	SYS_GDT_PR_BUS_IO_SETUP,
	SYS_GDT_PR_BUS_READ_DATA,
	SYS_GDT_PR_SEQ_SETUP,
	SYS_GDT_PR_SEQ_TIMEOUT,
	SYS_GDT_PR_SEQ_DELAY_SETUP,
	SYS_GDT_PR_SEQ_WAIT,
	SYS_GDT_PR_SEQ_TRIGGER_SETUP,
	SYS_GDT_PR_SYNC_SETUP,
	SYS_GDT_PR_SYNC_TRIGGER,
	SYS_GDT_PR_SYNC_READ_TRIGGER,
	SYS_GDT_PR_SYNC_CLEAR_TRIGGER,


	//	how many GDT properties are there
	//
	SYS_GDT_PR_NUMBER
};

// I2C GDT properties
enum I2C_GDT_PR
{
	SYS_GDT_PR_I2C_FREQUENCY,
	SYS_GDT_PR_I2C_SLAVE_ID,
	SYS_GDT_PR_I2C_ADDRESS_LENGTH,
	SYS_GDT_PR_I2C_ADDRESS,
	SYS_GDT_PR_I2C_DATA,

	//	how many GDT properties are there
	//
	I2C_GDT_PR_NUMBER
};

// SPI GDT properties
enum SPI_GDT_PR
{
	SYS_GDT_PR_SPI_FREQUENCY,
	SYS_GDT_PR_SPI_MODE,
	SYS_GDT_PR_SPI_OUTPUT_ENABLE,
	SYS_GDT_PR_SPI_CS_HOLD,
	SYS_GDT_PR_SPI_DATA,
	SYS_GDT_PR_SPI_BYTES,

	//	how many GDT properties are there
	//
	SPI_GDT_PR_NUMBER
};

enum SYS_GDT_OP
{
	//	general GDT operations
	//
	SYS_GDT_OP_POWER_ENABLE,
	SYS_GDT_OP_POWER_DISABLE,

	SYS_GDT_OP_ABUS_TO_DUT,
	SYS_GDT_OP_ABUS_TO_SYSTEM,
	SYS_GDT_OP_ABUS_TO_CAL_LF,
	SYS_GDT_OP_ABUS_TO_CAL_LS,
	SYS_GDT_OP_ABUS_TO_CAL_HF,
	SYS_GDT_OP_ABUS_TO_CAL_HS,
	SYS_GDT_OP_CONNECT_PIN_SETUP,
	SYS_GDT_OP_CONFIG_BUS_SETUP,
	SYS_GDT_OP_BUS_IO_SETUP,
	SYS_GDT_OP_BUS_READ_DATA,
	SYS_GDT_OP_SEQ_SETUP,
	SYS_GDT_OP_SEQ_TIMEOUT,
	SYS_GDT_OP_SEQ_DELAY_SETUP,
	SYS_GDT_OP_SEQ_WAIT,
	SYS_GDT_OP_SEQ_TRIGGER_SETUP,
	SYS_GDT_OP_SYNC_SETUP,
	SYS_GDT_OP_SYNC_TRIGGER,
	SYS_GDT_OP_SYNC_READ_TRIGGER,
	SYS_GDT_OP_SYNC_CLEAR_TRIGGER,

	//	how many GDT operations are there
	//
	SYS_GDT_OP_NUMBER
};

// I2C GDT operations
enum I2C_GDT_OP
{
	SYS_GDT_OP_I2C_WRITE,
	SYS_GDT_OP_I2C_READ,

	//	how many GDT operations are there
	//
	I2C_GDT_OP_NUMBER
};

// SPI GDT operations
enum SPI_GDT_OP
{
	SYS_GDT_OP_SPI_WRITE,
	SYS_GDT_OP_SPI_READ,
	SYS_GDT_OP_SPI_CONFIG_APPLY,

	//	how many GDT operations are there
	//
	SPI_GDT_OP_NUMBER
};

// Panels
enum SYS_GDT_PANEL
{
	SYS_GDT_PANEL,
	SYS_GDT_PANEL_SECONDARY
};

enum IO_GDT_PANEL
{
	IO_GDT_PANEL,
	IO_GDT_PANEL_SECONDARY
};

enum I2C_GDT_PANEL
{
	I2C_GDT_PANEL,
	I2C_GDT_PANEL_SECONDARY
};

enum SPI_GDT_PANEL
{
	SPI_GDT_PANEL,
	SPI_GDT_PANEL_SECONDARY
};
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
//    GPIB GDT Support structs
//
//
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
const  char *const GPIB_NAME       =   "gpib";
const  char *const GPIB_GDT_NAME   =   "GPIB";

enum GPIB_GDT_PANEL
    {
    GPIB_GDT_PANEL_MAIN,
    GPIB_GDT_PANEL_SECONDARY
    };

enum GPIB_GDT_PR
    {
    //	general GDT properties
    GPIB_GDT_PR_ADDR,
    GPIB_GDT_PR_TIMEOUT,
    GPIB_GDT_PR_POLL_RESULT,
    GPIB_GDT_PR_SEND_MESSAGE,
    GPIB_GDT_PR_RECV_MESSAGE,
    GPIB_GDT_PR_EOS_MODE,
    GPIB_GDT_PR_EOS_CHAR,
    GPIB_GDT_PR_REMOTE_MODE,
    GPIB_GDT_PR_SQR,
    
    GPIB_GDT_PR_NUMBER
    };

enum GPIB_GDT_OP
    {
    //	general GDT operations
    GPIB_GDT_OP_TALK,
    GPIB_GDT_OP_LISTEN,
    GPIB_GDT_OP_POLL,
    GPIB_GDT_OP_DEVICE_CLEAR,
    GPIB_GDT_OP_CLEAR_ALL,
    GPIB_GDT_OP_TRIGGER,
    GPIB_GDT_OP_INITIALIZE,
    GPIB_GDT_OP_UNTALK_UNLISTEN,
    
    //	how many GDT operations are there
    GPIB_GDT_OP_NUMBER
    };


class UTL_GPIB_GDT_Instrument : public UTL_GDT_INSTRUMENT
    {
public:
    UTL_GPIB_GDT_Instrument( int hw_type ) : UTL_GDT_INSTRUMENT ( GPIB_GDT_NAME, hw_type ) { }
        
        ~UTL_GPIB_GDT_Instrument(){ }
        int         OnLoad( void )        { return 0;        }
        int         OnUnload( void )        { return 0;        }
        int         Initialize                ( void );
        
        void        GetProperties        ( const PinML& pins );
        void        CheckProperties        ( const PinM&  pin );
        void        ApplyProperties        ( const PinM&  pin );
        void        DoOperation                ( const PinML& pins, int operation );
        
        virtual void InitializeSpecific( void );
};

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
//    Pinless SYSTEM GDT Support structs and Enums
//
//
////////////////////////////////////////////////////////////////////////////////

static const char *PINLESS_SYSTEM_GDT_NAME = "SYSTEM_PINLESS";
        
struct GDTSyncRefPinInfo
{
    bool pattern; //pattern = true, pin = false
    
    PintypeTypeS1D pintype;
    std::string strPinType;
    std::string strPinName;
    std::string strTriggerType;
    
    bool globalFlag;
    
    std::vector<int> site;
    std::vector<int> crate;
    std::vector<int> line;
};

struct SRRow //SyncRefRow
{
    std::string Name;
    
    bool valid;
    
    std::vector<GDTSyncRefPinInfo*> listSrc; //should be only one element
    std::vector<GDTSyncRefPinInfo*> listDst;
};

struct SyncRefTableInfo
{
    std::string Name;
    
    std::vector<SRRow*> listRows;
    
    int numGdtTableRows;
    int numGdtTableColumns;
};

class SYSTEM_GDT_Pinless_Instrument : public UTL_GDT_INSTRUMENT
{
public:
    SYSTEM_GDT_Pinless_Instrument(int hw_type) : UTL_GDT_INSTRUMENT(PINLESS_SYSTEM_GDT_NAME, hw_type) {}

    ~SYSTEM_GDT_Pinless_Instrument() {}

    int	 OnLoad( void )    {return 0;}
    int	 OnUnload( void )  {return 0;}

    int	 Initialize 	 (void);
    void GetProperties   (const PinML& pins);
    void CheckProperties (const PinM&  pin);
    void ApplyProperties (const PinM&  pin);
    void DoOperation 	 (const PinML& pins, int operation);
    
    void SetCellBgColor(EVD_GDTProperty* prop, int row, int col, int color);
    bool GetGDTSyncRefPinInfo(GDTSyncRefPinInfo* sri, const StringS syncref, PinM pin, bool source = true);
    void PrintSyncRefTableInfo();
    void ClearSyncRefTableInfo();
    void processSyncRefTableInfo();

    virtual	void InitializeSpecific(void);
    
    SyncRefTableInfo SRTable;
};

enum SYS_GDT_PINLESS_PR
{
    SYS_GDT_PR_DUTBUS_IO_BUS,
    SYS_GDT_PR_DUTBUS_IO_ADDRESS,
    SYS_GDT_PR_DUTBUS_IO_DATA,   
    SYS_GDT_PR_DUTBUS_IO_RESULT,
    SYS_GDT_PR_SEQ_NAMES_AND_ABUS_CONNECT_STATUS,
    SYS_GDT_PR_SYNCREF_STATUS,

    SYS_GDT_PINLESS_PR_NUMBER
};


enum SYS_GDT_PINLESS_OP
{
    SYS_GDT_OP_DUTBUS_IO_WRITE,
    SYS_GDT_OP_DUTBUS_IO_READ,

    SYS_GDT_PINLESS_OP_NUMBER
};




////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
//    SYSTEM DUTBUS IO GDT Support structs and Enums
//
//
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

static const char *DUTBUS_IO_GDT_NAME = "DUTBUS_IO";
class SYSTEM_DUTBUS_IO_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
public:

    SYSTEM_DUTBUS_IO_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT(DUTBUS_IO_GDT_NAME, hw_type){}
    ~SYSTEM_DUTBUS_IO_GDT_Instrument() {}

    int OnLoad(void)    { return 0; }
    int OnUnload(void)  { return 0; }

    int Initialize(void);
    void GetProperties  (const PinML& pins);
    void CheckProperties(const PinM&  pin);
    void ApplyProperties(const PinM&  pin);
    void DoOperation    (const PinML& pins, int operation);

    virtual void InitializeSpecific(void);
};

// DUTBUS_IO GDT properties
enum DUTBUS_IO_GDT_PR
{
    SYS_GDT_PR_PARALLEL_ADDRESS,
    SYS_GDT_PR_PARALLEL_DATA,
    SYS_GDT_PR_PARALLEL_RESULT,

    SYS_GDT_PR_PARALLEL_NUMBER
};

// DUTBUS_IO GDT operations
enum DUTBUS_IO_GDT_OP
{
    SYS_GDT_OP_PARALLEL_WRITE,
    SYS_GDT_OP_PARALLEL_READ,

    SYS_GDT_OP_PARALLEL_NUMBER
};

// @endcond
