#ifndef _CORE_TESTERBUS_BUSMANAGER_H_
#define _CORE_TESTERBUS_BUSMANAGER_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Top level BusManagement interface for the system.
 *  Responsible to collect the Tester related PCI bar spaces.
 *                             Tester instruments.
 *                 manage threadContexts
 *                 provide debug hooks for system analysis.
 *                 initiate system recongintion process.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "TesterItf.h"

#include "cosmlib/string_util/PooledString.h"
#include "cosmlib/token/TokenCodeSet.h"

#include "testerbus/instrument/InstrumentConfig.h"
#include <vector>

namespace LTXC
{
	namespace Core {
		class RegisterBus;
		class EventFolder;

		namespace TesterBus {
			class RegShadowFactory;
			class EventHandler;
			class ThreadInfo;
			class InstrConfigurator;

			class BusManager : public TesterItf {
			public:
				static BusManager &getInstance();

				//-------------------------------------------------
				bool isSimMode() const { return _simMode; }
				
				void busDetect(const std::string &s=""); // 1st plugs-in configurators and determine simMode.
				//-------------------------------------------------
				void probeBus(Core::InstrumentIDMap const &simInstrIDs); // 2nd Probe the configurators
				void configBus(Core::InstrumentConfig::ConfigMode, Core::InstrumentIDMap const &simInstrIDs); // 3rd Instantiate Instruments.
				void initBus(); // 4th Initialize instrument communication.

				void setMasterClockFreq(double freq, int64_t ticks);
				double getMasterClockFreq() const;
				int64_t getMasterClockTicks() const;

				void powerOnReset();

				//-------------------------------------------------
				// Check for interface errors across all instruments.
				bool checkAndClearStatus(ErrorStatus &errStat, const std::string &name);

				//-------------------------------------------------
				// Interactive control interfaces.
				const std::string &getSystemConfiguratorName() const;
				const std::string &getSystemTypeName() const;
				const std::string &getSystemId() const;
				const std::string &getTesterName();
				void setTesterName(const std::string&);

				// Debug-analysis info: ThreadId/HwCount of activity.
				typedef std::map<unsigned int, unsigned int> ThreadActivityMap;
				void getHwActivity(ThreadActivityMap&);

				ProcessingMode getProcessingMode() const { return _processingMode; }
				bool             isThreadEnabled() const { return _processingMode != ThreadDisabled; }
				static const Cosmos::TokenCodeSet &getProcessingModeTCodes();
				void setProcessingMode(ProcessingMode mode);

				void installRegShadow(RegShadowFactory *shadow);

				void initSiteMapping(const Cosmos::BitMask &allSites,
									 const Cosmos::BitMask &allPins);

				ThreadInfo &setCurrThreadSiteMask(const Cosmos::BitMask &siteMask,
												  const Cosmos::BitMask &rsrcList);

				static const Cosmos::TokenCodeSet &getDebugFlagTCodes();
				void setDebugFlags(unsigned int);
				unsigned int getDebugFlags() const;

				ThreadInfo &getThreadInfo(ThreadTag::Codes, int);
				void accumThreadEventFolder(ThreadInfo&, const EventFolder&, bool add);

				RegisterBus  &registerBus(RegisterBus*);
				void deleteTracer(RegisterBus &parent, RegisterBus *tracer);
				EventHandler &getEventHandler();

				UserSystemTranslator const &getUserSystemTranslator(std::string const &configuratorName) const;

				bool isLoggingAllowed() const;
				void enableTracing(int eMsk);
				void disableTracing(int eMsk);
				int  isTracingOn(int eMsk) const;

				void displayConfig(std::ostream &str, 
								   ConfigDisplay::Flags flags = ConfigDisplay::Normal,
								   const std::string &offs = "");

				static const Cosmos::TokenCodeSet &getTBusStateTCodes();
				unsigned int waitForTBusChange(unsigned int currVal, int usTimeout);
				unsigned int getTBusState();
				void setTBusState(unsigned int);
				void clrTBusState(unsigned int);

				typedef std::set<InstrConfigurator*> ActiveConfigs;
                const ActiveConfigs &getActiveConfigurators() const { return _configurators; }

			private:
				BusManager();
				~BusManager();

				bool _simMode;

				ActiveConfigs _configurators;

				typedef std::map <pthread_t, ThreadInfo *> ThreadInfoMap;
				ThreadInfoMap   _threadInfoMap;

				std::string _simList; // List of InstrConfigurators to enable in SimMode.

				std::string testerName;

				Cosmos::BitMask _allSites;
				Cosmos::BitMask _allSystemPins;

				ProcessingMode  _processingMode;
				InstrConfigurator *_systemConfigurator;

				//---------------------------------------------------------------
				ErrorStatus  _currBusStatus;
				unsigned int _tbusState; // From TesterItf::enum TesterBusStatus.

				//---------------------------------------------------------------
				// Tracer support for the TesterBus interface.
				RegShadowFactory *_regShadow;
				bool _traceActivated;	// For the Bus, tracing can only be activated at startup time.
				bool _priorLogState;
				EventHandler *_eventHandler; // Possibly traced event handler.

				//---------------------------------------------------------------

				void _buildSiteRsrcMask(const Cosmos::BitMask &siteMask, Cosmos::BitMask &rsrcMsk);
				bool _isConfiguratorEnabled(const Cosmos::PooledString&);
				
				//---------------------------------------------------------------
				class LoadConfigurators { // Internal helper class.
				public:
					LoadConfigurators(BusManager&, const std::string&);
					~LoadConfigurators() {}
				private: // Disallow copies of any kind.
					LoadConfigurators(const LoadConfigurators&);
					LoadConfigurators &operator=(const LoadConfigurators&);
				};

				//---------------------------------------------------------------
				// Disallow copying of any type.
				BusManager(const BusManager &);
				BusManager &operator=(const BusManager &);
			};
		}
	}
}
#endif // _CORE_TESTERBUS_BUSMANAGER_H_
