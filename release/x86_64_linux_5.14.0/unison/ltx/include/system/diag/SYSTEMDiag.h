#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYSTEMDiag.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UnisonApplicationDrivers.h"
#include "typeinfo"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CLASS UTL_SYSTEMDIAG
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_SYSTEMDIAG : public UTL_SYSTEM
	{
	public:


		enum SYSTEM_DIAG_CONSTR {
		  SYSDIAG_CONSTR_FAN_SPEED,
		};

		enum dcv_LegacyHWType
		{
		  dcv_Legacy_DMD,
		  dcv_Legacy_XS_MS,   //X-Series mixed-signal, i.e. Testscape
		  dcv_Legacy_XS_DIG,  //X-Series digital
		  dcv_Legacy_HSIO     //HSIO
		};

		enum ClearInstrumentPtrPinType
		{
		  DigitalPinType = 1,
		  ViPinType      = 2,
		  DspPinType     = 4
		};

		// constructor
		UTL_SYSTEMDIAG()
		{
		}

	        ~UTL_SYSTEMDIAG()
	        {
	        }

		// returns the board serial number
		static StringS ReadSerialNumber(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);

		// returns the board part number
		static StringS ReadPartNumber(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);

		// returns the board version
		static StringS ReadBoardVersion(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);

		// returns the board revision
		static StringS ReadBoardRevision(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);

		// returns the board temperature
		static FloatS ReadTemperature(const UnsignedS& Slot, const UnsignedS& Device = 1, const UnsignedS& Offset = 1);





   // Generic Read/Write Functions -- could apply to any X instrument.
   // 
   // There is a 'slot' overload for use with registers that are one per
   // board.  There's a slot and pin overload for use with registers that
   // occur more than once per board.  The format code indicates how many
   // times the register occurs (e.g. Format 16 = register occurs once for
   // every 16 digital channels).
   //static UnsignedS ReadRegister(StringS regName, IntS slot,
         //IntS segment, UnsignedS sim = 0);
   static UnsignedS ReadRegister(UnsignedS regAddr, IntS slot,
         IntS segment, UnsignedS sim = 0);
   static UnsignedS ReadRegister(UnsignedS regAddr, IntS slot,
         IntS segment, PinM& pin, IntS format, UnsignedS sim = 0);
   //static void WriteRegister(StringS regName, IntS slot,
         //IntS segment, UnsignedS data);
   static void WriteRegister(UnsignedS regAddr, IntS slot,
         IntS segment, UnsignedS data);
   static void WriteRegister(UnsignedS regAddr, IntS slot,
         IntS segment, PinM& pin, IntS format, UnsignedS data);

   // Generic function to check CSR status bits for any instrument.
   static BoolS CheckStatus(StringS statusItem, IntS slot,
         IntS segment, BoolS sim = false);

   // Legacy Diags Dispatcher functions
   static void InitDcvTask(const char *taskName,
                           const char *libName,
                           dcv_LegacyHWType hwType);

   static void InitDcvTask(const char *taskInitName,
                           const char *taskExecName,
                           const char *taskCleanupName,
                           const char *libName,
                           dcv_LegacyHWType hwType);

   static void CallDcvTask(const char *taskName, const char *libName,
                           dcv_LegacyHWType hwType, const PinML& Pins);

   static void CleanupDcvTask(const char *taskName, const char *libName,
                              dcv_LegacyHWType hwType, const PinML& Pins);

   static void LoadDiamondResource(const PinML& Pins, int PinTypes);

   static void LoadCal(const PinML& Pins, int PinTypes);

   static StringS GetInstrumentNameForSlot(IntS slot);
   static StringS GetInstrumentPartNumber(IntS slot);
   static StringS GetInstrumentSerialNumber(IntS slot);

   // SDU / THCTL shared functions
   static FloatS GetTempSensor(UnsignedS slot, UnsignedS sensor, FloatS sim=0.0);
   static void SetRelay(UnsignedS slot, StringS relayName, BoolS state);
   static IntS ExecTest(StringS instrumentName, StringS testName, UnsignedS slot, IntS simStatus);

   // THCTL Fan functions
   // 'static' member functions are slightly faster, but they do preclude the
   // use of class member data.
   static FloatS GetFanSpeed(IntS slot, FloatS sim = 2000.0);
   static void SetFanSpeed(IntS slot, FloatS speed);   // 0 <= speed <= 1.0
   static void FanServoEnable(IntS slot, BoolS flag);
   static FloatS GetFanSpeedLowLimit(IntS slot, FloatS sim = 0.0);

   // Event Bus functions
   // The "central" parameter works as follows:
   //     true  == command applies to the central EVSW FPGA
   //     false == command applies to the per-slot CPI FPGA
   static void SetEventBusRxChecker(IntS slot,
         SYSDiagRxCheckerModeS checkerMode, BoolS stopOnFail, BoolS central);
   static void SetEventBusTxSource(IntS slot,
         SYSDiagEvswSrcS sourceSelect, IntS slotLink, BoolS central);
   // No default parameters here:  there's too much danger of the caller confusing two
   // boolean arguments.
   static BoolS GetEventBusCheckerStatus(IntS slot, BoolS central, BoolS sim );
   static void  ClearEventBusCheckerStatus(IntS slot, BoolS central);
   static void SetPrbsGenerator(IntS slot, SYSDiagPrbsStartStopS startStop, BoolS ForceError, BoolS central);
   static void SetImaEventBusRxPrbs(IntS slot, SYSDiagPrbsReceiveS enable, IntS serialLink, BoolS central);
   static void SetImaEventBusResetPrbs(IntS slot, IntS serialLink, BoolS central);
   static BoolS GetImaEventBusCheckerStatus(IntS slot, IntS serialLink, BoolS sim, BoolS central);
   static void  ClearImaEventBusCheckerStatus(IntS slot, IntS serialLink, BoolS central);
   static void  SetImaEventBusTxPrbs(IntS slot, SYSDiagPrbsTransmitS code, IntS serialLink, BoolS central);

   // DC resource common functions
   static void InitDCSubSystem(IntS slot);
   // DC resource Voltage-related functions
   static void ForceVoltageDAC(IntS slot, FloatS voltage, FloatS vrange);
   static void SetVoltageForceConfig(IntS slot, FloatS voltage, FloatS vrange);
   static void SetVoltageForceRelays(IntS slot, BoolS relayState);
   static void SetVoltageRange(IntS slot, FloatS vrange);
   static void SetVoltagePolarity(IntS slot, FloatS polarity);
   // DC resource Current-related functions
   static void ForceCurrentDAC(IntS slot, FloatS current, FloatS irange);
   static void SetCurrentForceConfig(IntS slot, FloatS current, FloatS irange);
   static void SetReferenceResistorMux(IntS slot, SYSDiagRefResistorS resistor);
   static void SetCurrentForceRelays(IntS slot, BoolS relayState);
   // DC resource Measure Voltage functions
   static void SetVoltageMeasureRelays(IntS slot, BoolS relayState);
   static FloatS MeasureVoltage(IntS slot, FloatS sim = 0.0);
   // The following 2 API's are for taking measurements with multiple samples.
   static void MeasureSetup(IntS slot, IntS instance,
             IntS num_samples, FloatS sample_period, BoolS must_use_hw);
   static void ReadMeasured(IntS thctl_slot, IntS instance,
             IntS num_samples, FloatS1D &result, FloatS1D sim_value);

   // Calibration-related functions
   static void UseNominalCalValues(int slot);
   static void UseActualCalValues(int slot);
   static BoolS GetNominalCalValueMode(int slot);
   static BoolS IsCalibrated(int slot);
   static void *GetCalObject(IntS slot, BoolS isCalibration);

   static void GetConstraints(SYSTEM_DIAG_CONSTR property, FloatS &min, FloatS &max);

   static void SetHwType(dcv_LegacyHWType hwType);
   static dcv_LegacyHWType GetHwType();
   static BoolS IsSimulationMode();

    private:
   static dcv_LegacyHWType curHwType;

    };  // class UTL_SYSTEMDIAG 




   extern UTL_SYSTEMDIAG SYSTEMDIAG;

}   // namespace UTL

