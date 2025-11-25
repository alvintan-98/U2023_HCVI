#pragma once
/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  BaseClass for Instrument Bus / StatusMonitor interface.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "InstrumentModule.h"
#include "SensorMgr.h"
#include "testerbus/eventbus/EventLink.h"
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/token/Token.h"
#include "cosmlib/string_util/PooledString.h"

namespace LTXC
{
	namespace Core {
		class ErrorStatus;
		class I2C_Bus;
		class SPI_Bus;
		class JTagPort;
		class USB_Port;

		class InstrumentBusSM : public InstrumentModule {
		public:
			InstrumentBusSM(const InstrumentInfo &iInfo, const std::string &busName);
			virtual ~InstrumentBusSM();

			//---------------------------------------------------------------
			//  All public methods operate on an individual/per-slot/instance.
			//---------------------------------------------------------------
			virtual bool isAlive(HWContext&, std::ostream *str=0) const =0;

			void displayConfig(HWContext&, std::ostream&, ConfigDisplay::Flags,
							   const std::string &offs) const;

			// Returns the registerBus assigned to this resourceNum, used to fill in ResourceItems.
			virtual RegisterBus &getAssignedRegBus(int sysRsrcNum) =0;

			// Internal instrument busses, available for analysis/debug.
			virtual I2C_Bus          *findI2cBus(const std::string &s="") const;
			virtual JTagPort       *findJTagPort(const std::string &s="") const;
			virtual RegisterBus *findRegisterBus(const std::string &s="") const;
			virtual USB_Port        *findUsbPort(const std::string &s="") const;

			// Get versions, issue exception if given type not found.
			I2C_Bus          &getI2cBus(const std::string&) const;
			JTagPort       &getJTagPort(const std::string&) const;
			RegisterBus &getRegisterBus(const std::string&) const;
			USB_Port        &getUsbPort(const std::string&) const;

			typedef std::vector<RegisterBus*> RegBusTable;
			typedef std::vector<I2C_Bus*>  I2cBusTable;
			typedef std::vector<JTagPort*> JTagPortTable;
			typedef std::vector<USB_Port*> UsbPortTable;
			virtual const RegBusTable    &getRegBuses() const { return _regBuses; }
			virtual const I2cBusTable    &getI2cBuses() const { return _i2cBuses; }
			virtual const JTagPortTable &getJTagPorts() const { return _jtagPorts; }
			virtual const UsbPortTable   &getUsbPorts() const { return _usbPorts; }

			// Allow other instrument modules to register any bus's they provide.
			void registerI2cBus  (I2C_Bus&);
			void registerJTagPort(JTagPort&);
			void registerRegBus  (RegisterBus&);
			void registerUsbPort (USB_Port&);

			// Allow access to SensorMgr and optional overwrite of default SensorMgr
			void setSensorMgr(SensorMgr *sensorMgr); // takes ownership of ptr
			SensorMgr &getSensorMgr() const { return *_sensorMgr; }

			//-------------------------------------------------------------------------
			// SpiBus access. Provides raw access to the spi-bus.
			// **USER BEWARE** Raw access bypasses the typical device wrappers provided
			//  by the instrument driver which may include data integrity support.
			//  This is intended for instrument debug support, not normal usage.
			typedef std::vector<SPI_Bus*> SpiRawAccessTable;
			virtual const SpiRawAccessTable &getSpiDebugAccess() const { return _spiDebugTbl; }

			// Allow any instrument module to register other spi buses for debug access.
			void registerSpiBusForDebugAccess(SPI_Bus&);

			//-------------------------------------------------------------------------
			// PowerOnReset requires hwConfig(update) and system initialize to follow.
			virtual void powerOnReset(HWContext&) { }

			//---------------------------------------------------
			// Instrument power control, if available.
			virtual bool powerOn  (HWContext&) { return false; }
			virtual bool powerDown(HWContext&) { return false; }

			virtual bool isPowerOn(HWContext&) const;
			virtual std::string getPowerStatus(HWContext&) const;

			virtual bool checkAndClearStatus(TesterBus::ErrorStatus&) =0;
			void proValidateState(HWContext&, SystemState state);
			void validateWarmOnState(HWContext&);

			// Default for validation of FPGA's for an instrument is revision match Exact.
			virtual Fpga::MatchType getFpgaMatchType(const Fpga *f=0) const { return Fpga::MatchEQ; }

			//-----------------------------------------------------------------
			// All instruments need to have an event link for proper operation.
			virtual EventLink &getEventLink() =0;

			//--------------------------------------------------------------
			// Instrument BusSM initialization. Called per instance by InstrConfigurator.
			//  Resources are not setup yet for config/init to depend on.
			virtual void busConfig(ConfigMode cmode) { }  // TesterBusIf().configBus(configMode);
			virtual void busInit () =0;	                              // TesterBusIf().initBus();
			virtual void enableMultiSite(int numSites) {}             // BusManager.setupSiteMapping();
			virtual void setupSiteMapping(int numSites, const Cosmos::BitMask &allSites) {}
			//------------------------------------------------------------------

		protected:
			virtual void print(std::ostream &str) const;

			//-----------------------------------------------------------------------------
			// **** All routines Except as noted called on a per Instance basis.
			//------------------------------------------------------------------
			// Instrument probe for Hw configuration sub-units::
			//  Allows higher level instruments/areas to probe
			//  in subAreas for relavent objects to instanciate.

			// BusInterface configuration::
			//  hwProbe,     mark object as Instaciated to clear out prior configErr flags.
			//  configInit,  before any config, verify Power is ok.
			//  configFinal, after Fpga loading.
			//   default method, used for most slots, 
			virtual void hwProbe (HWContext&);
			virtual void configInitialize(HWContext&, ConfigMode cmode);
			virtual void configFinalize  (HWContext&, ConfigMode cmode);

			//--------------------------------------------------------------
			RegBusTable   _regBuses;
			I2cBusTable   _i2cBuses;
			JTagPortTable _jtagPorts;
			SpiRawAccessTable _spiDebugTbl; // only intended for debug support.
			UsbPortTable  _usbPorts;

			SensorMgrUptr _sensorMgr;

		private: // Disallow copies of any kind.
			InstrumentBusSM(const InstrumentBusSM&);
			InstrumentBusSM &operator=(const InstrumentBusSM&);
		};
	}
}

