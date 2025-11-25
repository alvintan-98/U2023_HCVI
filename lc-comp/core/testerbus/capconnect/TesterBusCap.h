#ifndef _CORE_TESTERBUS_CAP_TESTERBUS_H_
#define _CORE_TESTERBUS_CAP_TESTERBUS_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    TesterBus.
 *
*/
#include "testerbus/itacap/ItaContext.h"
#include "cap/worker/driver/CapFactory.h"
#include <fstream>

namespace LTXC
{
	namespace Core {
		namespace TesterBus { namespace Cap {

			class TBusHwcCmds : public Cosmos::CommonCapFactory {
				void setRsrA(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void setRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getRsrc(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void setDelay (const Cosmos::Token&, double, Cosmos::CapContext&, bool);
				void getDelay (const Cosmos::Token&, double&, Cosmos::CapContext&);
				void waitDelay(const Cosmos::Token&, double, Cosmos::CapContext&, bool);
				void dlyDone (const Cosmos::Token&, bool &, Cosmos::CapContext&);
				void dlyWait (const Cosmos::Token&, Cosmos::CapContext&);

			public:
				TBusHwcCmds();
				~TBusHwcCmds();

				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				TBusHwcCmds *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }

			private: // Disallow any copies.
				TBusHwcCmds(const TBusHwcCmds&);
				TBusHwcCmds &operator=(const TBusHwcCmds&);
			};

			//-----------------------------------------------------------------------
			class ErrorStatusCap : public Cosmos::CapDriver {
				ErrorStatus _stat;
				int _slot;

				//------------------------------------------------
				~ErrorStatusCap(); // Only deletable by baseClass destroy method.

				ErrorStatusCap(const ErrorStatus&);
				//------------------------------------------------

				void getReadTime(const Cosmos::Token&, double&, Cosmos::CapContext&);
				void getDuration(const Cosmos::Token&, double&, Cosmos::CapContext&);
				void getAccCode(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getHasErr(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void getHasSysErr(const Cosmos::Token&, bool&, Cosmos::CapContext&);

				void getErrSlots(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void setSlotId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);

				void getErrs(const Cosmos::Token&, Cosmos::ArrayOfBool&,int,int, Cosmos::CapContext&);
				void getErrs(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void getErrs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getErr(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void getErr(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getErr(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					ErrorStatusCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const ErrorStatus&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				ErrorStatusCap(const ErrorStatusCap&);
				ErrorStatusCap &operator=(const ErrorStatusCap&);
			};
			//-----------------------------------------------------------------------
		}}

		class TesterBusCap : public Cosmos::CapDriver, private TesterBus::TesterItf {

			ItaContext _itaRoot; // ItaContext mapping the capContext to the HWContext.

			// Context name used as needed for logging. (IE. errorstat logging)
			std::string _ctxName;

			std::string _tbusSelectBit; // Selection Name used for interactive checks.
			unsigned int _usTStateWaitTout;
			unsigned int _lastTbusState;
			unsigned int _getTBusState();
            int64_t _svMclkTick;
    
			std::ostream *_ostr;
			std::string   _logName;
			std::ofstream _logFile;

			//------------------------------------------------
			~TesterBusCap(); // Only deletable by baseclass destroy method.

			TesterBusCap(Cosmos::CapContext&);
			//------------------------------------------------

			void _stuffCapContext(Cosmos::CapContext&);

			bool supportsGlobalDelay() { return true; }
			void updateGlobalDelay();

			//------------------------------------------------
			// Our registered callbacks.
			const Cosmos::CapRoute::Node *checkErrStat (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

			void displayTbusConfig (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void displaySlotTbl    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void displayRsrcSetup  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void dispErrStat       (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void getTbusConfig     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getSlotTable      (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getRsrcSetup      (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getErrStat        (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void bGetErrStat       (const Cosmos::Token&, bool&, Cosmos::CapContext&);

			void setContextName    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void getContextName    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			void setLogFile        (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void setTBusDbgFlags   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void processingMode    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void getSystemConfiguratorName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getSysType        (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getSysId          (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getTesterName     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getTesterDir      (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getCalibrationDir (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			void getLogFile        (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getTBusDbgFlags   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getProcessingMode (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			void traceEnable       (const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
			void multiSiteEnable   (const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
			void evsDebugLevel     (const Cosmos::Token&, int, Cosmos::CapContext&, bool);

			void getSimMode        (const Cosmos::Token&, bool&, Cosmos::CapContext&);

			void getTraceMode      (const Cosmos::Token&, bool&, Cosmos::CapContext&);
			void getMultiSiteEnable(const Cosmos::Token&, bool&, Cosmos::CapContext&);
			void getEvsDebugLevel  (const Cosmos::Token&, int&, Cosmos::CapContext&);

			void getSysTimeStamp   (const Cosmos::Token&, double&, Cosmos::CapContext&);
			void getCpuTimeStamp   (const Cosmos::Token&, double&, Cosmos::CapContext&);
			void getThreadUsageCnt (const Cosmos::Token&, int&, Cosmos::CapContext&);

			void setTStatBitSelect (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void getTStatBitSelect (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void setTBusFlagState  (const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
			void getTBusFlagState  (const Cosmos::Token&, bool&, Cosmos::CapContext&);
			void getTBusStateFlags (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getTBusStateCode  (const Cosmos::Token&, int&, Cosmos::CapContext&);
			void waitTStatChange   (const Cosmos::Token&, bool&, Cosmos::CapContext&);
			void setTStatWTout     (const Cosmos::Token&, double, Cosmos::CapContext&, bool);
			void getTStatWTout     (const Cosmos::Token&, double&, Cosmos::CapContext&);

			void displayEvsSetup   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void displayEvsErrs    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void displayEvsHistory (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void displayThreadHist (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void getEvsSetup       (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getEvsErrors      (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getEvsHistory     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getThreadHist     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			void setSysMasterClock (const Cosmos::Token&, double, Cosmos::CapContext&, bool);
			void getSysMasterClock (const Cosmos::Token&, double&, Cosmos::CapContext&);

			void setSysMasterTicks (const Cosmos::Token&, long long, Cosmos::CapContext&, bool);
			void getSysMasterTicks (const Cosmos::Token&, long long&, Cosmos::CapContext&);

			//void setTagFile             (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			//void getTagFile             (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			//void tagTimeEnable          (const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
			//void getTagMode             (const Cosmos::Token&, bool&, Cosmos::CapContext&);
			//void setTagDepth            (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
			//void getTagDepth            (const Cosmos::Token&, int&, Cosmos::CapContext&);
			//void doTagDump              (const Cosmos::Token&, int, Cosmos::CapContext&, bool);

			//void getTpUsageCount        (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
			//void getAllSiteUsageCount   (const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int,int, Cosmos::CapContext&);
			//void getAllThreadeUsageCount(const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int,int, Cosmos::CapContext&);

		public:
			//----------------------------------------------------
			// All access is thru registered cap interface which is
			//  managed by our Factory which is only object with access.
            class Factory : public Cosmos::CapFactory {
            public:
                Factory();
                ~Factory();

                TesterBusCap *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
                const Cosmos::CapImpl::DriverDesc &getDescription() const;
				static TesterBusCap *find(Cosmos::CapContext&);
				static TesterBusCap &getTesterBusCap(Cosmos::CapContext&);

				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);

            private: // Disallow copies of any kind.
                Factory(const Factory&);
                Factory &operator=(const Factory&);
            };

			HWContext              &getHWC() { return _itaRoot.getHWContext(); }
			ItaContext      &getItaContext() { return _itaRoot; }
			std::ostream &getDisplayStream() { return *_ostr; }

			// Fast access methods
			static std::ostream &getDisplayStream(Cosmos::CapContext&);
			static ItaContext &getItaContext(Cosmos::CapContext&);
			static HWContext &getHWC(Cosmos::CapContext&);
			static HWContext &getHWC(Cosmos::CapContext&, const Resource&);
			static HWContext &getHWC(Cosmos::CapContext&, const ResourceId&);

		private: // Disallow copies of any kind.
			TesterBusCap(const TesterBusCap&);
			TesterBusCap &operator=(const TesterBusCap&);
		};
    }
}
#endif //_CORE_TESTERBUS_CAP_TESTERBUS_H_
