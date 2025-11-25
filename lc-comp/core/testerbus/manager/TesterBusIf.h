/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 *  Top level interface for access to TesterBus control iterfaces.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "TesterItf.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/instrument/InstrumentConfig.h"
#include <list>
#include <ostream>

namespace LTXC
{
	namespace Core {
		class RegisterBus;

		class TesterBusIf : public TesterBus::TesterItf {
		public:
			TesterBusIf() {}
			~TesterBusIf() {}

			//-------------------------------------------------------
			// Thread processing mode control access.
			void setProcessingMode(TesterBus::ProcessingMode mode);

			//-------------------------------------------------------
			// Variable frequency control 
			double getMasterClockFreq() const;
			int64_t getMasterClockTicks() const;
			void   setMasterClockFreq(double freq, int64_t ticks);

			// User to/from System Translator for slots...
			TesterBus::UserSystemTranslator const &getUserSystemTranslator(std::string const &configuratorName = "") const;
			const std::string &getSystemConfiguratorName() const;
			const std::string &getSystemTypeName() const;
			const std::string &getSystemId() const;
			const std::string &getTesterName() const;
			void setTesterName(std::string const &name);

			//-------------------------------------------------------
			// ******************************************************
			// TesterBus startup interface
			void busDetect(const std::string &simList=""); // 1st plugs-in configurators and determine's simMode.
			//  Used for startup initialization, a do nothing once executed for the process.

			//-------------------------------------------------------
			typedef std::map<int, Core::InstrumentId> InstrumentIDMap;
			void probeBus(InstrumentIDMap const &simInstrIDs = InstrumentIDMap()); // 2nd Probe the configurator, detecting the PCI configuration. In sim, simInstrIDs specifies list of instruments to configurey
			void configBus(InstrumentConfig::ConfigMode, InstrumentIDMap const &simInstrIDs = InstrumentIDMap()); // 3rd Instantiate Instruments.
			void initBus(); // 4th Initialize instrument communication.
			// 5th Each installed instrument needs to be probed / configed.
			// 6th Initialize the resource manager.

			//----------------------------------------------------------------------------------------------
			// Performs a system/hw powerOn reset.  Should be followed by CAP.Config.Reset=SystemInitialize.
			void powerOnReset();

			//-------------------------------------------------------
			// Checks system for system communication errors since last call.
			//  NOTE:: Due to the destructive nature of reading the status, ie Rd/Clr, 
			//   the system keeps a copy of the results, timeStamp'd when read.
			// Returns false if no errors were detected.
			// NOTE:: It is expected that this mechanism is called after each
			//  user-High-level major activity, such as test-execution 
			//  (each test&|testContext / pattern load (each pattern).
			// Activity name is added to ErrLog file when errors occur.
			bool checkAndClearStatus(TesterBus::ErrorStatus &errStat, const std::string &name);
			// ******************************************************
			//-------------------------------------------------------

			//-------------------------------------------------------
			// Configuration display
			void displayConfig(std::ostream &str, 
							   ConfigDisplay::Flags flags = ConfigDisplay::Normal,
							   const std::string &offs = "") const;

			// Prints the list of available syncs since the last time called.
			void displayEvents(std::ostream &str) const;
			void displayEventConfig(std::ostream &str,
									ConfigDisplay::Flags flags = ConfigDisplay::Normal,
									const std::string &offs = "") const;

		private: // Disallow copies of any kind.
			TesterBusIf(const TesterBusIf&);
			TesterBusIf &operator=(const TesterBusIf&);
		};
	}
}
