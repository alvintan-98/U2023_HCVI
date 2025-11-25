//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// system_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <map>

#ifndef UNISON_H
//	Note : same sentinel as Unison.h, so only one or the other gets used
#include "UnisonDiagnosticDrivers.h"
#endif

#ifndef SYSTEM_DIAG_H
#endif

#ifndef UNISON_DRIVER_DIAG_H
#include "UnisonDriverDiag.h"
#endif


// lc-comp/core/testerbus
//
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/TesterBusIf.h"


#define DEBUG_PRINT 1
#undef  DEBUG_PRINT

using namespace UTL;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object
UTL_SYSTEMDIAG SYSTEMDIAG;

// property manager pointer
extern UTL_PROPERTY_MANAGER* SystemPropertyManager;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class UTL_SYSTEMDIAG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_SYSTEMDIAG::ReadSerialNumber()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the board serial number
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_SYSTEMDIAG::ReadSerialNumber(const UnsignedS& Slot, const UnsignedS& Address)
{
	std::string serialNum("");
	LTXC::Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();

	LTXC::Core::TesterBus::InstrumentTable&instTable =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
	if ( (int)Address <=  1 )
	{
		LTXC::Core::InstrumentId const &instID =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->getId();
		serialNum = instID.serialNum();
	}
	else
	{
		LTXC::Core::Instrument::InstrModList const &modList =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->listModules(false);
		int	mod  = Address - 0x10;
		int	size = modList.size();
		if ( (size > 0) && (mod  < size) ) 
		{
			LTXC::Core::InstrumentId const &modID( modList[ mod  ]->getId() );
			serialNum = modID.serialNum();
		}
	}

	StringS serial_number(serialNum.c_str());
	return serial_number;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_SYSTEMDIAG::ReadPartNumber()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the legacy Xseries part number (first 2 fields of Id.partNum) e.g. 974-1234
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_SYSTEMDIAG::ReadPartNumber(const UnsignedS& Slot, const UnsignedS& Address)
{
	std::string PartNum("");
	LTXC::Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();

	LTXC::Core::TesterBus::InstrumentTable &instTable = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
	if ( (int)Address <= 1 )
	{
		LTXC::Core::InstrumentId const &instID =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->getId();
		PartNum = instID.partNum();
	}
	else
	{
		LTXC::Core::Instrument::InstrModList const &modList =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->listModules(false);
		int mod  = Address - 0x10;
		int size = modList.size();
		if ( (size > 0) && (mod  < size) ) 
		{
			LTXC::Core::InstrumentId const &modID( modList[ mod  ]->getId() );
			PartNum = modID.partNum();

		}
	}

	// Discard from the second dash
	size_t firstDash = PartNum.find("-", 0);
	if (firstDash != std::string::npos) {
		size_t secondDash = PartNum.find("-", firstDash+1);
		if (secondDash != std::string::npos) {
			PartNum = PartNum.substr(0, secondDash);
		}
	}

	return PartNum.c_str();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_SYSTEMDIAG::ReadBoardVersion()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the legacy Xseries board Version (01 in the examples below)
// Depending on how the PHX eeprom was programmed,
// this will either be the 3rd (dash-separated) field of the InstrumentID partNum,
// or the InstrumentID variation field
//
//  InstrumentID's can be in any of 3 formats:
//  PartNum     Var  Rev
//  ----------- ---  -----------
//  974-1234-01  AA  ""
//  974-1234     01  AA
//  974-1234-01  01  AA
//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_SYSTEMDIAG::ReadBoardVersion(const UnsignedS& Slot, const UnsignedS& Address)
{
	std::string PartNum("");
	std::string variation("");
	LTXC::Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();

	LTXC::Core::TesterBus::InstrumentTable &instTable =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
	if ( (int)Address <= 1 )
	{
		LTXC::Core::InstrumentId const &instID =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->getId();
		PartNum = instID.partNum();
		variation = instID.variationId();
	}
	else
	{
		LTXC::Core::Instrument::InstrModList const &modList =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->listModules(false);
		int mod  = Address - 0x10;
		int size = modList.size();
		if ( (size > 0) && (mod  < size) ) 
		{
			LTXC::Core::InstrumentId const &modID( modList[ mod  ]->getId() );
			PartNum = modID.partNum();
			variation = modID.variationId();
		}
	}

	std::string Version("");
	// Get the 3rd field (everything aftrr the second dash)
	size_t firstDash = PartNum.find("-", 0);
	if (firstDash != std::string::npos) {
		size_t secondDash = PartNum.find("-", firstDash+1);
		if (secondDash != std::string::npos) {
			Version = PartNum.substr(secondDash+1);
		}
	}

	if (Version.empty())
	{
		Version = variation;
	}

	return Version.c_str();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_SYSTEMDIAG::ReadBoardRevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the legacy Xseries board revision (AA in the examples below)
// Depending on how the eeprom was programmed,
// this may have been entered as the Variation or the Revision
//  InstrumentID's can be in any of 3 formats:
//  PartNum     Var  Rev
//  ----------- ---  -----------
//  974-1234-01  AA  ""
//  974-1234     01  AA
//  974-1234-01  01  AA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_SYSTEMDIAG::ReadBoardRevision(const UnsignedS& Slot, const UnsignedS& Address)
{
	std::string variation("");
	std::string brdRevision("");
	LTXC::Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();

	LTXC::Core::TesterBus::InstrumentTable	&instTable =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable();
	if ( (int)Address <= 1 )
	{
		LTXC::Core::InstrumentId const &instID =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->getId();
		variation = instID.variationId();
		brdRevision = instID.revisionId();
	}
	else
	{
		LTXC::Core::Instrument::InstrModList const &modList =LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument( (int)Slot )->listModules(false);
		int	mod  = Address - 0x10;
		int	size = modList.size();
		if ( (size > 0) && (mod  < size) ) 
		{
			LTXC::Core::InstrumentId const &modID( modList[ mod  ]->getId() );
			variation = modID.variationId();
			brdRevision = modID.revisionId();
		}
	}

	if (brdRevision.empty())
	{
		brdRevision = variation;
	}

	return brdRevision.c_str();
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_SYSTEMDIAG::ReadTemperature()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the board temperature
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_SYSTEMDIAG::ReadTemperature(const UnsignedS& Slot, const UnsignedS& Device, const UnsignedS& Offset)
{
  FloatS temperature;
  SystemPropertyManager->WriteProperty(SYSTEM_PR_BOARD_TEMP, SYSTEM_BOARD_TEMP_STRUCT (SYSTEM_BOARD_TEMP_TASK, Slot, Device, Offset, temperature));
  return temperature;
}


// Here are the generic driver APIs for each function that a task might need:
// init, execute, and cleanup.
// The first call to either InitDcvTask or CallDcvTask for a given 'libName'
// will cause the physical driver to open that shared library, and instantiate
// all the wrapper classes.
// TODO:  There is currently no event (that I'm aware of) that signals the
// driver when it's okay to close the shared library.

//InitDcvTask
//This funcion causes the function specified by taskExecName
//to be executed down at the physical driver level.  It is
//intended to set up the hardware prior to executing a task.
void UTL_SYSTEMDIAG::InitDcvTask(const char *taskExecName,
                                 const char *libName,
                                 dcv_LegacyHWType hwType)
{
   IDRIVER_TRACE();

   if (hwType == dcv_Legacy_DMD)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_DMD_TASK,
         SYSTEM_DCV_DMD_TASK_STRUCT(
            SYSTEM_DCV_TASK_INIT,
            taskExecName,
            libName)
         );
   else if (hwType == dcv_Legacy_XS_MS)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_XS_MS_TASK,
         SYSTEM_DCV_XS_TASK_STRUCT(
            SYSTEM_DCV_TASK_INIT,
            NULL,
            taskExecName,
            NULL,
            libName)
         );
}

//This version of InitDcvTask is currently only used for X-Series legacy
//instruments.  It calls a function in the physical driver layer that
//opens the library (spcified by libName) and uses the three task
//names that are passed (taskInitName, taskExecName, taskCleanupName)
//to point to functions in the library.  It is to be called from the
//InitParams function in the instance of the UDSTask class, therefore it
//is called only once during the first program execution.
//NOTE: The taskExecName is really only a placeholder and could be removed.
void UTL_SYSTEMDIAG::InitDcvTask(
   const char *taskInitName,     //Init function to be run before each task.
   const char *taskExecName,     //The task to be executed.
   const char *taskCleanupName,  //Cleanup function to be run after each task.
   const char *libName,          //Name of library that contains the above functions.
   dcv_LegacyHWType hwType)      //Hardware type that these functions are valid for.
{
   IDRIVER_TRACE();

   if (hwType == dcv_Legacy_XS_MS)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_XS_MS_TASK,
         SYSTEM_DCV_XS_TASK_STRUCT(
            SYSTEM_DCV_TASK_INIT,
            taskInitName,
            taskExecName,
            taskCleanupName,
            libName)
         );
}

//CallDcvTask
//This function causes the task specified by taskExecName
//to be executed down at the physical driver level.
void UTL_SYSTEMDIAG::CallDcvTask(const char *taskExecName,
                                 const char *libName,
                                 dcv_LegacyHWType hwType,
                                 const PinML& Pins)
{
   IDRIVER_TRACE();

   SetHwType(hwType);

   if (hwType == dcv_Legacy_DMD)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_DMD_TASK, /*Pins,*/
         SYSTEM_DCV_DMD_TASK_STRUCT(
            SYSTEM_DCV_TASK_EXECUTE,
            taskExecName,
            libName)
         );
   else if (hwType == dcv_Legacy_XS_MS)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_XS_MS_TASK, /*Pins,*/
         SYSTEM_DCV_XS_TASK_STRUCT(
            SYSTEM_DCV_TASK_EXECUTE,
            NULL,
            taskExecName,
            NULL,
            libName)
         );
   else if (hwType == dcv_Legacy_HSIO)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_HSIO_TASK, /*Pins,*/
         SYSTEM_DCV_HSIO_TASK_STRUCT(
            SYSTEM_DCV_TASK_EXECUTE,
            taskExecName,
            libName)
         );
}

//CleanupDcvTask
//This funcion causes the function specified by taskExecName
//to be executed down at the physical driver level.  It is
//intended to clear any hardware setups after a task is run.
void UTL_SYSTEMDIAG::CleanupDcvTask(const char *taskExecName,
                                    const char *libName,
                                    dcv_LegacyHWType hwType,
                                    const PinML& Pins)
{
   IDRIVER_TRACE();

   if (hwType == dcv_Legacy_DMD)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_DMD_TASK, /*Pins,*/
         SYSTEM_DCV_DMD_TASK_STRUCT(
            SYSTEM_DCV_TASK_CLEANUP,
            taskExecName,
            libName)
         );
   else if (hwType == dcv_Legacy_XS_MS)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_XS_MS_TASK, /*Pins,*/
         SYSTEM_DCV_XS_TASK_STRUCT(
            SYSTEM_DCV_TASK_CLEANUP,
            NULL,
            taskExecName,
            NULL,
            libName)
         );
   else if (hwType == dcv_Legacy_HSIO)
      SystemPropertyManager->WriteProperty(
         SYSTEM_PR_DCV_HSIO_TASK, /*Pins,*/
         SYSTEM_DCV_HSIO_TASK_STRUCT(
            SYSTEM_DCV_TASK_CLEANUP,
            taskExecName,
            libName)
         );

}

void UTL_SYSTEMDIAG::LoadDiamondResource(const PinML &Pins, int PinTypes)
{
	IDRIVER_TRACE();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_LOAD_DIAMOND_RESOURCE,
          SYSTEM_LOAD_DIAMOND_RESOURCE_STRUCT(Pins, PinTypes));
}

void UTL_SYSTEMDIAG::LoadCal(const PinML &Pins, int PinTypes)
{
	IDRIVER_TRACE();
	SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_LOAD_CAL,
          SYSTEM_LOAD_CAL_STRUCT(Pins, PinTypes));
}

void UTL_SYSTEMDIAG::GetConstraints(SYSTEM_DIAG_CONSTR constraint,
      FloatS &min, FloatS &max)
{
    IDRIVER_TRACE();
    SystemPropertyManager->GetPropertyConstraints (constraint, min, max);

}

// SPR 133469:  Moved ReadRegister and WriteRegister to a separate source
// file, to facilitate merging source code between ClearCase branches.

// ===========================================================
// ===========================================================

// THCTL Fan functions
// Instrument slots:  0 - 19
// SDU in slot 0, by convention
// THCTL slot = 20
// Slots 21 - 30 reserved
// Slot 31 = tester / backplane
// Repeat for Second IMA (slots 32 - 63)

// There is no "Pins" input at this time.  We will need to designate THCTL by
// Slot, Pin or other resource in the future, since an IMA config can have two
// THCTL.
FloatS UTL_SYSTEMDIAG::GetFanSpeed(IntS slot, FloatS simValue)
{
	IDRIVER_TRACE();
   if ( TesterSimulated() )
   {
      return simValue;
   }

   SYSTEM_DCV_FAN_STRUCT  fanStruct(slot, 0.0, false);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_FAN_SPEED,
      fanStruct);

	FloatS   speed;
   // Note:  speed values < 0 indicate an error condition.
   speed = FloatS(fanStruct.getSpeed());
   speed.SetUnits("RPM");

   return speed;
}

void UTL_SYSTEMDIAG::SetFanSpeed(IntS slot, FloatS speed)
{
   SYSTEM_DCV_FAN_STRUCT  fanStruct(slot, speed, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_FAN_SPEED,
      fanStruct);
}

void UTL_SYSTEMDIAG::FanServoEnable(IntS slot, BoolS flag)
{

   SYSTEM_DCV_FAN_STRUCT  fanStruct(slot, 0.0, flag);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_FAN_SERVO,
      fanStruct);
}

FloatS UTL_SYSTEMDIAG::GetFanSpeedLowLimit(IntS slot, FloatS simValue)
{
	IDRIVER_TRACE();
   if ( TesterSimulated() )
   {
      return simValue;
   }

   SYSTEM_DCV_FAN_STRUCT  fanStruct(slot, 0.0, false);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_FAN_SPEED_LOW_LIMIT,
      fanStruct);
	FloatS   limit;
   limit = fanStruct.getLowLimit();
   limit.SetUnits("%");

   return limit;
}


// SDU / THCTL shared functions
FloatS UTL_SYSTEMDIAG::GetTempSensor(UnsignedS slot, UnsignedS sensor, FloatS simValue)
{
	IDRIVER_TRACE();
   if ( TesterSimulated() )
   {
      return simValue;
   }

	double   value;

   SYSTEM_DCV_TEMPERATURE_STRUCT  temperatureStruct(
         slot, sensor, value);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_TEMP_SENSOR,
      temperatureStruct);

   FloatS retval(temperatureStruct.getData());
   retval.SetUnits("C");  // degrees Celsius
   return (retval);
}

void UTL_SYSTEMDIAG::SetRelay(UnsignedS slot, StringS relayName, BoolS state)
{
	IDRIVER_TRACE();


   SYSTEM_DCV_RELAY_STRUCT  relayStruct(
         slot, static_cast<std::string>(relayName), state);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_RELAY_CONTROL,
      relayStruct);

}

// Generic driver modules cannot #include UDSTask.h, so this driver
// function returns status as an integer, rather than UDS::DiagStatus.
IntS UTL_SYSTEMDIAG::ExecTest(StringS instrumentName,
      StringS testName, UnsignedS slot, IntS simStatus)
{
	IDRIVER_TRACE();


   int status = 0;   // 0 == UDS::INCOMPLETE
   SYSTEM_DCV_EXEC_TEST_STRUCT  testStruct(
         slot,
         static_cast<std::string>(instrumentName),
         static_cast<std::string>(testName),
         status);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EXEC_TEST,
      testStruct);

   status = testStruct.getStatus();
   return status;
}


// Here are the Event bus related driver functions.
// While they do appear in the system generic driver, because of there rather
// specific nature, they are effectively Phoenix-only drivers.  Several of
// them apply to any Phoenix instrument.  Inter-IMA event bus driver functions
// are applicable to THCTL only.

// Register SRX_CSR, bits D8:9, D10
// Enable or disable "checker" modes for event bus receiver.
//      slot:         THCTL slot number
//      checkerMode:  none, CRC, or PRBS
//      stopOnFail:   stop on error, when error counter reaches
//                    srx_soc values freeze the error checker registers
//      targetSlot:    which event slot link to control
//      central:
//                    true  == command applies to the central EVSW FPGA
//                    false == command applies to the per-slot CPI FPGA
void UTL_SYSTEMDIAG::SetEventBusRxChecker(IntS slot,
      SYSDiagRxCheckerModeS checkerMode,
      BoolS stopOnFail, BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_RX_CHECK,
         checkerMode,
         stopOnFail,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "EVSIMA",
         0);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

// Register STX_CSR, bits D0:1
//      slot:         THCTL slot number
//      sourceSelect:  NORMAL, ALIGNMENT_DATA, PRBS, or FORCE_FDAT
//      slotLink:      which event slot link to control (valid range 0 - 20)
//      central:
//                     true  == command applies to the central EVSW FPGA
//                     false == command applies to the per-slot CPI FPGA
// 
void UTL_SYSTEMDIAG::SetEventBusTxSource(IntS slot,
      SYSDiagEvswSrcS sourceSelect, IntS slotLink, BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_TX_SOURCE,
         RX_UNSPECIFIED,
         false,
         sourceSelect,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "EVSIMA",
         slotLink);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

//      slot:         THCTL slot number
//      central:
//                    true  == command applies to the central EVSW FPGA
//                    false == command applies to the per-slot CPI FPGA
//   Return value:
//                    true   == no failures found
//                    false  == event bus check failure
BoolS UTL_SYSTEMDIAG::GetEventBusCheckerStatus(IntS slot, BoolS central, BoolS simValue)
{
	IDRIVER_TRACE();
   if ( TesterSimulated() )
   {
      return simValue;
   }

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_GET_CHECKER_STATUS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "N/A",
         0);

   // Note that a "get" is still implemented via WriteProperty.  What matters
   // is the action member in the struct.
   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);

   BoolS retval = ! eventStruct.getStatus();
   return retval;
}

// Clear the RC bit that was read by GetEventBusCheckerStatus().
//      slot:         instrument slot number
//      central:
//                    true  == command applies to the central EVSW FPGA
//                    false == command applies to the per-slot CPI FPGA
void  UTL_SYSTEMDIAG::ClearEventBusCheckerStatus(IntS slot, BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_CLEAR_CHECKER_STATUS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "N/A",
         0);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

// register 54, bit field START (D0), FRC_ERR (D2)
//      slot:         THCTL slot number
//      startStop:    start or stop the Pseudo-random bitstream generator
//      forceError:   force the PRBS to output a bit error
//      central:
//                    true  == command applies to the central EVSW FPGA
//                    false == command applies to the per-slot CPI FPGA
void UTL_SYSTEMDIAG::SetPrbsGenerator(IntS slot, SYSDiagPrbsStartStopS startStop,
      BoolS forceError, BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_SET_PRBS_GEN,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         startStop,
         forceError,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "N/A",
         0);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

// register 62, bits 17-18 (PRBS)
//      slot:         THCTL slot number
//      startStop:    enable (or disable) the IMA link to receive (2^7)-1
//                    PRBS data bits.
//     serialLink:    0 - 1  (serial link select)
//
// The function is not only enable or disable the PRBS receiving, but also 
// clean up the error bit
void UTL_SYSTEMDIAG::SetImaEventBusRxPrbs(IntS slot,
      SYSDiagPrbsReceiveS enable, IntS serialLink, BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_IMA_RX_PRBS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         enable,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "EVSIMA",
         serialLink);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

// register 62, bit 25 (RST)
//      slot:         THCTL slot number
//     serialLink:    0 - 1  (serial link select)
void UTL_SYSTEMDIAG::SetImaEventBusResetPrbs(IntS slot,
      			IntS serialLink, BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_IMA_RESET_PRBS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "EVSIMA",
         serialLink);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

// register 62, bit 20 (PRBS_ERR)
//      slot:         THCTL slot number
//      startStop:    Read inter-IMA PRBS error status.
//     serialLink:    0 - 1  (serial link select)
BoolS UTL_SYSTEMDIAG::GetImaEventBusCheckerStatus(IntS slot,
      IntS serialLink,
      BoolS simValue,
	  BoolS central)
{
	IDRIVER_TRACE();
   if ( TesterSimulated() )
   {
      return simValue;
   }

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_GET_IMA_CHECKER_STATUS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "EVSIMA",
         serialLink);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
   bool status = eventStruct.getStatus();
   return status;
}

// Clear the RC bit that was read by GetImaEventBusCheckerStatus().
//     serialLink:    0 - 1  (serial link select)
//
// The function cleans up the error status and stops the PRBS string receiving.
void  UTL_SYSTEMDIAG::ClearImaEventBusCheckerStatus(IntS slot, IntS serialLink,
							BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_CLEAR_IMA_CHECKER_STATUS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         PRBS_TRANSMIT_UNSPECIFIED,
         false,
         central,
         "EVSIMA",
         serialLink);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}

// register 60, bits 0-1 (PRBS)
//      slot:         THCTL slot number
//      startStop:    Start / stop inter-IMA PRBS data transmit.
//     serialLink:    0 - 1  (serial link select)
void  UTL_SYSTEMDIAG::SetImaEventBusTxPrbs(IntS slot,
      SYSDiagPrbsTransmitS code,
      IntS serialLink,
	  BoolS central)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_EVENT_CHECK_STRUCT eventStruct(
         slot, SYSTEM_DCV_EVENT_BUS_IMA_TX_PRBS,
         RX_UNSPECIFIED,
         false,
         EVSW_UNSPECIFIED,
         PRBS_UNSPECIFIED,
         false,
         PRBS_RECEIVE_UNSPECIFIED,
         code,
         false,
         central,
         "EVSIMA",
         serialLink);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_EVENT_BUS_CHECK,
      eventStruct);
}


//
// DC Cal related functions
//

void UTL_SYSTEMDIAG::SetReferenceResistorMux(IntS slot, SYSDiagRefResistorS resistor)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_REF_RESISTOR_STRUCT  resistorStruct(
         slot, resistor);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_REF_RESISTOR,
      resistorStruct);
}

void UTL_SYSTEMDIAG::InitDCSubSystem(IntS slot)
{
	IDRIVER_TRACE();

   // A struct is overkill here, but I kept getting property value mismatch
   // errors at program load time, when using IntS as the data type.
   SYSTEM_DCV_DC_INIT_STRUCT  initStruct(slot);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_INIT,
      initStruct);

}

// The intent of this function is to program the force DAC(s) (and
// clamp(s), if present) but not to close any relays or switches.  This
// low-level control is needed by the relay test.
void UTL_SYSTEMDIAG::ForceVoltageDAC(IntS slot, FloatS voltage, FloatS vrange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_DAC,
      voltage, vrange,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Set FPGA configuration and internal switches needed to force voltage.
// This is a low-level control of the voltage source, intended for use by
// checkers and the DCV generic PMU.
void UTL_SYSTEMDIAG::SetVoltageForceConfig(IntS slot, FloatS voltage, FloatS vrange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_INTERNAL_CONFIG,
      voltage, vrange,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Close the relays & switches needed to connect Vforce to the cal bus.
// This is a low-level control of the voltage source, intended for use by
// checkers and the DCV generic PMU.
void UTL_SYSTEMDIAG::SetVoltageForceRelays(IntS slot, BoolS relayState)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_SET_RELAYS,
      0.0, 0.0,
      0.0, 0.0, relayState);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Set the central PMU voltage range.
// For THCTL, vrange value should be either +16.0 or -16.0.
void UTL_SYSTEMDIAG::SetVoltageRange(IntS slot, FloatS vrange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_RANGE,
      0.0, vrange,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Set the central PMU voltage output polarity.
// Values > 0 indicate positive polarity, and values < 0 indicate negative
// polarity.
void UTL_SYSTEMDIAG::SetVoltagePolarity(IntS slot, FloatS polarity)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_VSRC_POLARITY,
      polarity, 0.0,
      0.0, 0.0, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}


// The intent of this function is to program the force DAC(s) (and
// clamp(s), if present) but not to close any relays or switches.  This
// low-level control is needed by the relay test.
void UTL_SYSTEMDIAG::ForceCurrentDAC(IntS slot, FloatS current, FloatS irange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_ISRC_DAC,
      0.0, 0.0,
      current, irange, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

void UTL_SYSTEMDIAG::SetCurrentForceConfig(IntS slot,
   FloatS current, FloatS irange)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_ISRC_INTERNAL_CONFIG,
      0.0, 0.0,
      current, irange, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Open or close the switches needed for connecting the current source to the
// cal bus.
void UTL_SYSTEMDIAG::SetCurrentForceRelays(IntS slot, BoolS relayState)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_FORCE_ISRC_SET_RELAYS,
      0.0, 0.0,
      0.0, 0.0, relayState);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Open or close the switches needed for connecting the diag voltmeter to the
// cal bus.
void UTL_SYSTEMDIAG::SetVoltageMeasureRelays(IntS slot, BoolS relayState)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_DC_CONTROL_STRUCT dc_control(slot,
      SYSTEM_DCV_VMEASURE_SET_RELAYS,
      0.0, 0.0,
      0.0, 0.0, relayState);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_DC_CONTROL,
      dc_control);
}

// Make a voltage measurement (for Phoenix, use the THCTL central Vmeas
// resource).
FloatS UTL_SYSTEMDIAG::MeasureVoltage(IntS slot, FloatS simValue)
{
	IDRIVER_TRACE();
   if ( TesterSimulated() )
   {
      return simValue;
   }

   SYSTEM_DCV_VMEASURE_STRUCT  vmeas_struct(
			slot,
      0,       // instance
      1,       // num_samples
      false,   // must_use_hw
      0.0,     // sample period
      0.0);    // vmeas return value

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_VMEASURE,
      vmeas_struct);

   // Assign vmeas as a separate statement, because totalview cannot display
   // the contents of a FloatS.
   double vmeas = vmeas_struct.getVmeas();
   return(FloatS(vmeas));
}

// This API supports multiple sampling with the data sequencer.  It is
// intended to be called while recording a sequence, while ReadMeasured()
// should be called after the sequence has finished executing.
// slot        :  instrument slot (or PMU slot)
// channel     :  PMU channel (always 1 for THCTL)
// instance    :  specifies which measure setup, when doing multiple measurements
//                (not used at this time).
// num_samples :  how many samples to take (limited to MAX_SAMPLES for THCTL / CPId)
// sample_period : sampling period (min period = 500 nsec for THCTL / CPId)
// must_use_hw   : cause MeasureSetup to return false if hardware-assisted
//                 real-time sampling is not available.
void UTL_SYSTEMDIAG::MeasureSetup(IntS slot, IntS instance,
				 IntS num_samples, FloatS sample_period, BoolS must_use_hw)
{
	IDRIVER_TRACE();
	if ( TesterSimulated() )
	{
		return;
	}

	SYSTEM_DCV_VMEASURE_STRUCT  vmeas_struct(
	  slot,
		instance,
		num_samples,
		must_use_hw,
		sample_period,
		0.0);     // vmeas return value

	SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_MEASURE_SETUP,
		vmeas_struct);

	return;
}

// This diag API supports multiple sampling with the data sequencer.
// It is intended to be called _after_ MeasureSetup().
// The result array will be cleared before it is stuffed with data.
// sim_value     : an array of results to be returned in simulation.  If
//                 sim_value == UTL_VOID, then the caller requires real-time
//                 sampling in hardware.
// For further comments, see MeasureSetup().
void UTL_SYSTEMDIAG::ReadMeasured(IntS slot, IntS instance,
				 IntS num_samples, FloatS1D &result, FloatS1D sim_value)
{
	IDRIVER_TRACE();
	if ( TesterSimulated() && (sim_value != UTL_VOID))
	{
		// In sim, results array will contain whatever the caller put in it.
		for (unsigned int i=0; i < num_samples; i++) {
			result[i] = sim_value[i];
		}
		return;
	}

	SYSTEM_DCV_VMEASURE_STRUCT  vmeas_struct(
	  slot,
		instance,
		num_samples,
		false,   // must_use_hw
		0.0,     // sample period
		0.0);    // vmeas return value

	SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_READ_MEASURED,
		vmeas_struct);

	// Stuff results into FloatS1D array.
	for (int i=0; i < vmeas_struct.m_vmeas_samples.size(); i++) {
		result[i] = vmeas_struct.m_vmeas_samples[i];
	}

	return;
}


StringS UTL_SYSTEMDIAG::GetInstrumentNameForSlot(IntS slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_INSTRUMENT_INFO_STRUCT instrumentInfo(slot, "", "", "");

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_INSTRUMENT_INFO,
       instrumentInfo);

   std::string name = instrumentInfo.getName();
   return StringS(name.c_str());
}

StringS UTL_SYSTEMDIAG::GetInstrumentPartNumber(IntS slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_INSTRUMENT_INFO_STRUCT instrumentInfo(slot, "", "", "");

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_INSTRUMENT_INFO,
       instrumentInfo);

   std::string partNum = instrumentInfo.getPartNum();
   return StringS(partNum.c_str());
}

StringS UTL_SYSTEMDIAG::GetInstrumentSerialNumber(IntS slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_INSTRUMENT_INFO_STRUCT instrumentInfo(slot, "", "", "");

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_INSTRUMENT_INFO,
       instrumentInfo);

   std::string serialNum = instrumentInfo.getSerialNum();
   return StringS(serialNum.c_str());
}



// This tells the driver to use nominal cal values for all operations in the
// specified slot, until further notice.
void UTL_SYSTEMDIAG::UseNominalCalValues(int slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_NOMINAL_CAL_STRUCT  nominalCal(slot, true);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_NOMINAL_CAL_FACTOR, 
      nominalCal);
}

// This tells the driver to use actual cal values (from the cal file) for all
// operations in the specified slot, until further notice.
void UTL_SYSTEMDIAG::UseActualCalValues(int slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_NOMINAL_CAL_STRUCT  nominalCal(slot, false);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_NOMINAL_CAL_FACTOR, 
      nominalCal);
}

BoolS UTL_SYSTEMDIAG::GetNominalCalValueMode(int slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_NOMINAL_CAL_STRUCT  nominalCal(slot, false);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_NOMINAL_CAL_FACTOR, 
      nominalCal);

   return( nominalCal.getNominal() );
}

BoolS UTL_SYSTEMDIAG::IsCalibrated(int slot)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_IS_CALIBRATED_STRUCT  value(slot, false);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_IS_CALIBRATED, 
      value);

   return( value.getCalibrated() );
}

// Returns a pointer to the calibration data object for the specified slot.
// 'isCalibration' indicates if a calibration task (program) is running, as
// opposed to checker, or verify.  If cal is running, it is okay for there to
// be no previous existing cal file.
void * UTL_SYSTEMDIAG::GetCalObject(IntS slot, BoolS isCalibration)
{
	IDRIVER_TRACE();

   SYSTEM_DCV_CAL_OBJECT_STRUCT  value(slot, isCalibration);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_CAL_OBJECT, 
      value);

   return( value.m_cal_object );
}

void UTL_SYSTEMDIAG::SetHwType(dcv_LegacyHWType hwType)
{
   curHwType = hwType;
}

UTL_SYSTEMDIAG::dcv_LegacyHWType UTL_SYSTEMDIAG::GetHwType()
{
   return (curHwType);
}

//Initialization of static class member
UTL_SYSTEMDIAG::dcv_LegacyHWType UTL_SYSTEMDIAG::curHwType = UTL_SYSTEMDIAG::dcv_Legacy_DMD;


// Generic function to check CSR status bits for any instrument.  Status item
// names must be defined in the physical driver.  For example, THC::DC_BSY for
// system_phx.
BoolS UTL_SYSTEMDIAG::CheckStatus(StringS statusItem,
    IntS slot, IntS segment, BoolS sim)
{
   IDRIVER_TRACE();

   if ( TesterSimulated() )
   {
      return sim;
   }

   BoolS value;
   SYSTEM_DCV_STATUS_STRUCT  statusStruct(
         statusItem, slot, segment, value);

   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_STATUS_ITEM,
      statusStruct);

   value = statusStruct.getStatus();

   return value;
}

BoolS UTL_SYSTEMDIAG::IsSimulationMode()
{

   return (TesterSimulated());

}
