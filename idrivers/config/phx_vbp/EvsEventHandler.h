#pragma once
/*************************************************************************\
* (c) Copyright 2002-2023, Cohu Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/
/*! @file
 *
 *  Phoenix DxV EVS implementation of the TesterBus::EventHandler interface.
 *   This object provides the system level control for the Phoenix EventSwitch
 *   This is a singleton object, handling a single IMA / dual SIMA configuration.
 *
 *   From a conceptual standpoint, the system support N-events.
 *    For the EVS, Events come in 3 types based on capability needs.
 *      2  fail bits per slot (running at 100MHz rate).
 *      64 wires (running at 33MHz rate).
 *         each wire is an individual event to / from the instrument(s)
 *      12 bit cpu flag (running at 11MHz rate).
 *         Cpu flag is then divided as 256 items of (Sync/Start/Resume/Stop/Done).
 *         (Sync/Start/Resume/Stop are From CPU to instrument
 *         (Done is sourced by the instrument and to return to the grouped set).
 *
 *     This numbering is encoded into an system level Event# as:
 *       bits 11-8 = Opcode:  0=Event, 1=Sync, 2=Start, 3=Resume, 4=Stop, 5=Done.
 *       bits  0-7 = value:   if event, bit7 = 1,
 *       event# 0 ==> Noop
 *
*/
#include "testerbus/eventbus/EventHandler.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"

namespace LTXC
{
	namespace Phoenix {

		class EvsEventHandler : public Core::TesterBus::EventHandler {
		public:
			typedef union {
				Cosmos::ulong64 w;
				unsigned int t[2];
			} EvSplitter;
			enum { EvsOVFEvent = 0x1f00 };
			class EvsLogEvent {
				friend std::ostream &operator<<(std::ostream&, const EvsLogEvent&);
				unsigned int _cpuOp;
				Cosmos::ulong64 _eSet;
				Cosmos::ulong64 _eClr;
				double       _time;
			public:
				~EvsLogEvent();
				EvsLogEvent();
				EvsLogEvent(unsigned int op, Cosmos::ulong64 e0, Cosmos::ulong64 e1, double);
				EvsLogEvent(const EvsLogEvent&);
				EvsLogEvent &operator=(const EvsLogEvent&);

				bool          hasContent() const;
				unsigned int    getCpuOp() const { return _cpuOp; }
				Cosmos::ulong64 getEvSet() const { return _eSet; }
				Cosmos::ulong64 getEvClr() const { return _eClr; }
				double           getTime() const { return _time; }

				static const char *getCpuOpName(unsigned int);
			};

		private:
			//-----------------------------------------------------------------
			class EvLogReader;
			class EvsControl {
				// Access to the Event BitMask allocation tables, and the EventMsg
				//  maps is locked by this Critical section, to assure proper 
				//  access & usage in a thread-safe manner.
				Cosmos::Mutex _cntrMutex;

				//------------------------------------------------------------------
				// Event allocation tables                       EventNum coding
				//   (packed space for simple < checking)        EventNum 0 == noop
				Cosmos::BitMask _eventLines;  // EventLines [ 64] = [  64- 127]
				Cosmos::BitMask _pollCodes;	  // CpuPollCodes[128]= [ 128- 255]
				Cosmos::BitMask _syncCodes;   // SyncCodes  [256] = [ 256- 511]
				Cosmos::BitMask _startCodes;  // StartCodes [256] = [ 512- 767]
				Cosmos::BitMask _resumeCodes; // ResumeCodes[256] = [ 768-1023]
				Cosmos::BitMask _stopCodes;	  // StopCodes  [256] = [1024-1279] ** Stop=Kill sequencer
				Cosmos::BitMask _doneCodes;	  // DoneCodes  [256] = [1280-1535]
				Cosmos::BitMask _cgenCodes;	  // CpuGenCodes[512] = [1536-2047] Arbitrary position
				Cosmos::BitMask _frameCodes;	  // FrameCodes [ 64] = [2048-2111]

				//  Allocated EventMsg maps, matching the allocated Event BitMasks.
				//   These maps are used by the interrupt service thread to direct the
				//    HW Event to the approproate EventMsg, via the EventMsg AsyncFifo,
				//    providing a robust / threadsafe delivery mechanism.
				typedef std::map <unsigned short, Core::EventMessage *> EventMap;
				EventMap _eventMap;

				typedef std::set<Core::EventFolder*> ActiveFolders;
				ActiveFolders _activeFolders;
                
				//------------------------------------------
				unsigned int _recievedEvTag;  // Used to syncronize SW with HW Event state
				unsigned int _allocatedEvTag;
				Cosmos::Mutex::WakeupCondition _tagWake;

				//-------------------------------------------------
				// Debug assist fifo's, not part of the cntrMutex;
				//  Async fifo is thread-safe internally.
				Cosmos::AsyncFifo <1024, EvsLogEvent> _errorFifo;
				Cosmos::AsyncFifo <4096, EvsLogEvent> _debugFifo;
				//-------------------------------------------------

			public:
				EvsControl();
				~EvsControl();
				//---------------------------------------------------------
				void init();
				int assignId(ImaEvent&);
				void stuffMSyncId(ImaEvent&);
				void releaseId(ImaEvent&);
				void displayConfig(std::ostream&, const EvLogReader&);

				//-------------------------------------------------
				// Folder registration maintained for display config capability.
				void registerFolder(Core::EventFolder&);
				void releaseFolder (Core::EventFolder&);

				//-------------------------------------------------
				// Independent access to debug/error fifos.
				void recordEvent(const EvsLogEvent&);
				void recordError(const EvsLogEvent&);
				bool recordMessage(int eventNum, bool, double);
				bool recordOpEvent(int eventNum, double);
				int dumpDebugFifo(std::ostream&);
				int dumpErrorFifo(std::ostream&);

				unsigned int getEventFlowTagId();
				void waitForEventTagId(Core::HWContext&, unsigned int);

			private: // Disallow copies of any kind.
				EvsControl(const EvsControl&);
				EvsControl &operator=(const EvsControl&);
			};

			//---------------------------------------------------------
			//---------------------------------------------------------
			// Evs EvLog processing thread and EvsLog reader thread.
			//  Two threads are used to facilitate quicker responce time 
			//  and to also make simulation easier.  The Processor thread
			//  exists in all environments.  In simMode the evReader is 
			//  not used.  The evsHandler provides a round-robin buffer
			class EvLogFifo;
			class EvLogBuffer { // Wrap ArrayOfInt with Fifo management.
				EvLogFifo           *_evFifo;
				Cosmos::AtomicCounter _inUse;
				Cosmos::ArrayOfInt   _buffer;
				Cosmos::BitMask      _polled;
				bool                 _dValid;
				// _evBase + _evCur == Evs RTC time reference for buffer data.
				//  _evBase is the reference to the test-program time reference
				//          based on an EvsRTC counter value of 0. 
				//  _evCur  is the fractional time the time-reference was made. 
				double _evBase;
				double _evCur;
			public:
				// Allow to be used in a ManagedPointer.
				unsigned int getRefCount() { return _inUse.get(); }
				void incRefCount();
				void destroy(); // When destroyed, data invalid, bitMask=0.
				//-------------------------------------
				EvLogBuffer();
				~EvLogBuffer();
				void init(EvLogFifo&,int size);
				void setValid(bool);
				void syncEvRtc();
				double     getPolledTime() const { return _evBase+_evCur; }
				double        getRtcBase() const { return _evBase; }
				double         getRtcCur() const { return _evCur; }
				bool             isValid() const { return _dValid; }
				Cosmos::ArrayOfInt  &getBuffer() { return _buffer; }
				Cosmos::BitMask &getPolledMask() { return _polled; }
			private: // Disallow copies of any kind.
				EvLogBuffer(const EvLogBuffer&);
				EvLogBuffer &operator=(const EvLogBuffer&);
			};
			//---------------------------------------------------------
			// Managed object buffer / fifo support.
			typedef Cosmos::ManagedObjectPointer<EvLogBuffer> EvLogBufPtr;
			enum { numEvLogBufs=3, evFifoSize = numEvLogBufs+1 }; // Must assure fifo is GT numBufs.
			class EvLogFifo { // Wrap the free/ready fifo's with managed object support.
				Cosmos::AsyncFifo<evFifoSize, EvLogBuffer*> _freeFifo;
				Cosmos::AsyncFifo<evFifoSize, EvLogBuffer*> _readyFifo;
				friend class EvLogBuffer;
				void pushFree(EvLogBuffer*); // Used by EvLogBuffer only.
			public:
				EvLogFifo();
				~EvLogFifo();
				EvLogBufPtr popFree(); //  Waits until buffer is available.
				void pushReady(const EvLogBufPtr&);
				EvLogBufPtr popReady(); //  Waits until buffer is available.
			private: // Disallow copies of any kind.
				EvLogFifo(const EvLogFifo&);
				EvLogFifo &operator=(const EvLogFifo&);
			};
			//---------------------------------------------------------
			// Reads Evs:EvLog into buffer and sends to EvsThread.
			//  In real mode can be disabled when needed for diags.
			//  Does not run in sim Mode.
			class EvLogReader : public Cosmos::BasicThread {
				typedef std::set<Core::EventMessage::Action*> PolledActions;
				PolledActions _pollList;
				EvLogFifo &_evFifo;
				Core::RegisterBus &_evsBus;
				Core::HwStatus::ItemPtr _dataAva;

				//-----------------------------------------------
				// Runtime exception log.
				Cosmos::BaseException *_waitForExc;
				Cosmos::BaseException *_dmaReadExc;
				bool _waitForUnk;
				bool _dmaReadUnk;

				//-----------------------------------------------
				// Activation control to allow diags to turn off.
				Cosmos::MutexCondition _evLogAccess;
				bool _readerActive;
				union {
					Cosmos::ulong64 whole;
					unsigned int i[2];
				} _evFilterMsk;
				//-----------------------------------------------
				void Exec(); // Thread control method that reads the Evs Fifo.
			public:
				EvLogReader(Core::RegisterBus&, EvLogFifo&);
				~EvLogReader();
				void activateReader(bool onOff);
				bool isActive() const { return _readerActive; }
				void clear(Core::HWContext&); // Clear careMask and empty poller table.
				void setEvFilter(Core::HWContext&, Cosmos::ulong64 careMsk, bool onFlg); // Set events to filter.
				Cosmos::ulong64 toBeRecorded() const;
				void updatePoller(const Core::EventMessage::ActionList&, bool addNRem);
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus &estat);
			private: // Disallow copies of any kind.
				EvLogReader(const EvLogReader&);
				EvLogReader &operator=(const EvLogReader&);
			};
			//---------------------------------------------------------
			// Processes the EVS EvLog buffers.  This runs continually 
			//  in the background once the EvsHandler is created.
			class EvsThread : public Cosmos::BasicThread {
				EvsControl &_evsControl;
				EvsEventHandler *_evsHandler;
				EvLogFifo  &_evFifo; // For buffers ready to process.
				void Exec(); // Thread control method that processes the available EvLogBuffers
			public:
				EvsThread(EvsControl&, EvLogFifo&);
				~EvsThread();
				void setHandler(EvsEventHandler&);
			private: // Disallow copies of any kind.
				EvsThread(const EvsThread&);
				EvsThread &operator=(const EvsThread&);
			};

			//---------------------------------------------------------
			//---------------------------------------------------------
			// The EvsEventHandler given to the TesterBus::BusManager
			//  for the overall access and control of the Ima EventFabric.

			Core::RegisterBus &_evsBus;
			Cosmos::Mutex    &_hwMutex; // Evs mutex, passed in from fabric.

			EvsControl _evsControl;
			//------------------------------------------
			// Evs EvLog read and process threads with roundRobin buffer table.
			EvLogBuffer _evLogBuffers[numEvLogBufs];
			EvLogFifo   _evLogFifo;
			EvLogReader _evLogReader;
			EvsThread   _evsThread;
			//------------------------------------------

			Core::HwStatus::ItemPtr _opcEmpty;
			CpiEvLinkTable _activeLinks; // Filled in with valid links.

			SystemCapabilities _sysCaps; // Accumulated capabilities of the system.

			class EvHelper : public ImaEvent::Assistant {
				EvsEventHandler *_par;
			public:
				EvHelper();
				~EvHelper();
				void setHandler(EvsEventHandler&);
				int getSlotNum(int lnkId) const;
				unsigned int getDoneState(int imaId, int doneId) const;
			private: // Disallow copies of any kind.
				EvHelper(const EvHelper&);
				EvHelper &operator=(const EvHelper&);
			};
			EvHelper _evHelper;

			// Clear registration of all folder events. Can run in an exception.
			void _clearRegistration(Core::HWContext&, Core::EventFolder&);

		public:
			EvsEventHandler(Core::RegisterBus&, Cosmos::Mutex&, 
			                const CpiEvLinkTable &master, const CpiEvLinkTable &slave);
			~EvsEventHandler();

			EvLogReader &getReader();

			//---------------------------------------------------------
			const SystemCapabilities &getSystemCapabilities() const { return _sysCaps; }

			void markOverFlowErr();
			void initHw(Core::HWContext&);

			Core::EventMessage *createMessage(Core::EventFolder&, const Cosmos::PooledString&);
			void allocateEvents(Core::EventFolder&);

			void registerEvents (Core::HWContext&, Core::EventFolder&);
			void clearHistory   (Core::HWContext&, Core::EventFolder&);
			void generateEvent  (Core::HWContext&, Core::EventMessage &sMsg);
			void syncronizeState(Core::HWContext&);
			bool hasEventOccured(Core::HWContext&, const Core::EventMessage &sMsg, bool);
			void releaseEvents  (Core::HWContext&, Core::EventFolder&);

			void setCurrentTime (Core::EventTimeMark &tMark);
			void displayConfig(std::ostream&);
			void displayEvents(std::ostream&);
			void displayErrors(std::ostream&);

			void shutdown(); // Performed at process shutdown / dll exit time.

			// Check runtime error capture.
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &estat);

		private: // Disallow copying of any type.
			EvsEventHandler(const EvsEventHandler&);
			EvsEventHandler &operator=(const EvsEventHandler&);
		};
	}
}
