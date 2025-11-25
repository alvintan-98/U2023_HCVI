#ifndef _PHOENIX_THCTL_IMA_FABRIC_H_
#define _PHOENIX_THCTL_IMA_FABRIC_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  THCTL specific register access support section for the ImaEventFabric.
 *   Talks to THC(seg2) registers for the ClkRef50 control.
 *   Talks to EVS(seg1) registers for the Event alignment and logical control.
 *
*/
#include "EvsModule.h"
#include "instrument_generic/testsupport/TestHydrant.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEventFabric.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"

#if __GNUC__ == 4 and __GNUC_MINOR__ < 6 and !defined(constexpr)
#define constexpr
#endif

namespace LTXC
{
	namespace Phoenix {
		class EvsEventHandler;

		namespace EvsCtl_Mirror {
			XDB__REG_STRING_TYPE EVDAT_AVA   = "EVENTS_AVA";  // Evs data available (status/interupt bit)
			XDB__REG_STRING_TYPE EVOPC_EMPTY = "EVOPC_EMPTY"; // Evs event fifo empty. (status bit)
		}

		class ThctlImaFabric : public ImaEventFabric {
		public:
			//-----------------------------------------------------------------
			//-----------------------------------------------------------------
			// ImaFabric::TimeCorrolator:
			// ** Static <singleton> created a dll load time, establishing the
			//  getTimeOfDay start time for the process. All EventTimeMarks are
			//  relative seconds to this.  The system contains two RTC counters.
			//  - evRTC using ClkRef50x2 (10ns), which is programmable to slower speeds.
			//    This clock is used in the HW to time-stamp all recorded events.
			//    It has a 26bit range: 10e-9*2^26 = 671ms.
			//  - dsRTC running at the CPI tick-rate of 500ns (fixed on PCI clock)
			//    This is used in the CPI for DataSequencer and StatusPoller instruction
			//    cycles, allong with time-stamping all CPI dataflow logging items.
			//    It has a 20bit range: 500e-9*2^20 = 524ms.
			//  The TimeCorrorlator corrolates evRtc and dsRtc time stamps back to 
			//  the process start-time reference, and from there back to TimeOfDay
			//  for logging using what ever format desired.
			class TimeCorrolator {
				Cosmos::Mutex _timeMutex; // data is mutexed, for thread-safe access.
				unsigned int _procTodRef; // process TOD reference.
				double _evRtcLsb; // 1/(ClkRefFreq * 2) ~= 10ns
				double _evRtcMax; // 1/(ClkRefFreq * 2) ~= 10ns
				static constexpr const double _dsRtcLsb = 500e-9; // Fixed LSB by Phoenix spec.
				const double _dsRtcMax;	// Calc'd with register mask.
				double _evRtcBase;  // Last calculated evRtcBase(HwCount=0)
				double _dsRtcBase;	// Last calculated dsRtcBase(HwCount=0)
			public:
				TimeCorrolator();
				~TimeCorrolator();
				static TimeCorrolator &Reference();
				void setClkRefFreq(double clkRefFreq); 
				void update(Core::HWContext&, Core::RegisterBus &seg0, Core::RegisterBus &evs);
				double getSysTime();
				void getEvRtcControl(double &rtcLsb, double &rtcMax) const;
				void syncEvRtc(double &rtcBase, double &rtcCur);
				void printTime(std::ostream&, double); // Print a time value to the ostream.
			private: // Disallow copies of any kind.
				TimeCorrolator(const TimeCorrolator&);
				TimeCorrolator &operator=(const TimeCorrolator&);
			};

			//-----------------------------------------------------------
		private:
			Core::RegisterBus &_seg0Bus;
			Core::RegisterBus &_evsBus;
			Core::RegisterBus &_thcBus;
			EvsModule &_evsMod;

			EvsEventHandler *_evHandler;  // Only set on master IMA module.

			Phoenix::CpiEvLinkTable _slotLinks; // Our CPI counterparts. Empty slots are 0.
			const Core::ResourceId *_activeLinks; // Matching resource groups.
			const Core::ResourceId *_activeSlots;
			const Core::ResourceId *_imaPhy; // Ima required rsrc for link alignment.
			bool _linkAlignErr;
            int64_t _systemClkRefTicks;       // number of LSB steps away from 20ns (50MHz)

			// registered mirrored status used in checkStatus interface.
			Core::HwStatus::ItemPtr _iStatusErr;

		protected:
			// Master Ima control interfaces.
			Core::TesterBus::EventHandler &getHandler(); // Create / return the system eventHandler (singleton).

			//----------------------------------------------------
			// program the clock ref on the THC(Seg2) bus.
			double _progClkRef(Core::HWContext&, double, bool *eflg=0);
			double _calcSimRef(double);

			// Perform the nessecary actions, passing thru to the secondary IMA when nessesary.
			bool _syncClocks(Core::HWContext&); // resync needed pll's, data center.
			bool _cycleAlign(Core::HWContext&); // Called after dataCentered.

			// Per Ima setup / check alignment.
			bool _alignCheck(Core::HWContext&, int, int, std::ostream*);

			//--------------------------------------------------
			// Ima ClockSync linkup after clock sync, from link Master.
			bool _imaLinkUp(Core::HWContext&);
			// Per Ima linkup method, Master starts both, then waits both.
			bool _imaLinkSync(Core::HWContext&, int step); //0=start,1=..

			//--------------------------------------------------
			// Ima alignment, needed once per InstrumentConfig setup.
			//  Master alignment entry.
			bool _syncImas(Core::HWContext&); // One time config.
			// Per Ima alignment methods, Master starts both, then waits both.
			bool _imaPllInit (Core::HWContext&, int step); //0=start,1=..
			bool _imaCdrLock (Core::HWContext&, int step); //0=start,1=..
			bool _imaCommaAlg(Core::HWContext&, int step); //0=start,1=..
			bool _imaChanBond(Core::HWContext&, int step); //0=start,1=..
			bool _imaWordAlgn(Core::HWContext&, int step); //0=start,1=..
			bool _imaLinkVerify(Core::HWContext&, int step); //0=finalsetup,1>=check.
                        // Check if external 10Mhz enabled, to be called on the slave module. Throw exception if not enabled.
                        bool _checkExt10Mhz(Core::HWContext &);


		public:
			//--------------------------------------------------
			ThctlImaFabric(const Core::InstrumentInfo&, Core::RegisterBus &seg0, 
						   Core::RegisterBus &evs, Core::RegisterBus &thc, EvsModule&);
			~ThctlImaFabric();

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Reset Fabric DDS. Part of powerOn Reset. Once clk is set it cannot have large impacts 
			//  because some board/fpgas/devices cannot recover without power-on reset which may
			//  need FPGA reloading, which destroys all system persistense.
			void resetDDS(Core::HWContext&);
			void initClkRef(Core::HWContext&); // Read clk ref freq without upsetting output.

			// Config time setup.
			void createRsrcGroups();
			void initialize(Core::HWContext&);  // establish our setup.

			// Reset. Externally called on Master IMA. Master then calls slave.
			void defaultEvsSetup(Core::HWContext&);

			// Called on Master IMA only.
			double validateClkRefFreq(double reqFreq); // Validate / normalize the requested frequency.
			void setClkRefFreq(double freq, int64_t ticks_t, bool forceAlign=false); // Program the established frequency.
			double getClkRefFreq();   // Get the current system clkRef frequency.
		    int64_t getClkRefTicks();   // Get the current system clkRef frequency in terms of # steps away from 20ns.
			bool checkAlignment(Core::HWContext&, Core::ConfigDisplay::Flags f=Core::ConfigDisplay::DispNone);

			enum {RdOnly=0, EvRTC=1, TickRTC=2, RTCboth=3};
			unsigned int resyncRTC(Core::HWContext&, int rtcFlg=EvRTC);

			// For EVS to disable eventLink when doing a reload.
			void disableEventLink(Core::HWContext&);

		private: // Disallow copies of any kind.
			ThctlImaFabric(const ThctlImaFabric&);
			ThctlImaFabric &operator=(const ThctlImaFabric&);
		};
	}
}

/*****************************************************************************/
#endif // _PHOENIX_THCTL_IMA_FABRIC_H_
