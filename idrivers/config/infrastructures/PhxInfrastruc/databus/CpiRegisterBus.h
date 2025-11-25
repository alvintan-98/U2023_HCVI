#pragma once
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  CPI implementation of the Segment RegisterBus.
 *
*/
#include <map>
#include <iostream>
#include "InstrumentPciFabric.h"
#include "testerbus/xdb/RegTypes.h"

namespace LTXC
{
	namespace Phoenix {

		namespace CpiSeg0_Mirror {
			XDB__REG_STRING_TYPE TOUT_STAT  = "SEG0_TOUT_STAT";  // Seg0 had an access timeout.
			XDB__REG_STRING_TYPE INT_WCHDOG = "SEG0_INT_WCHDOG"; // Interupt swarm detected.
			XDB__REG_STRING_TYPE IPIFC_ERR  = "SEG0_IPIFC_ERR";  // PCIe interface detected an error of some kind.
			XDB__REG_STRING_TYPE IPFRM_ERR  = "SEG0_IPFRM_ERR";  // PCIe frame error.
			XDB__REG_STRING_TYPE IPLEN_ERR  = "SEG0_IPLEN_ERR";  // PCIe length error.
			XDB__REG_STRING_TYPE IPPSN_ERR  = "SEG0_IPPSN_ERR";  // PCIe poison bit seen.
			XDB__REG_STRING_TYPE IPTTY_ERR  = "SEG0_IPTTY_ERR";  // PCIe transation type error.
			XDB__REG_STRING_TYPE IPBEN_ERR  = "SEG0_IPBEN_ERR";  // PCIe byte enable-error.
			XDB__REG_STRING_TYPE IPENA_STAT = "SEG0_IPENA_STAT"; // IPP Log enabled.
			XDB__REG_STRING_TYPE IPTRG_STAT = "SEG0_IPTRG_STAT"; // IPP Log triggered.
			XDB__REG_STRING_TYPE OPCMD_ERR  = "SEG0_OPCMD_ERR";  // OPA command error.
			XDB__REG_STRING_TYPE OPARB_ERR  = "SEG0_OPARB_ERR";  // OPA arbitrator error.
			XDB__REG_STRING_TYPE OPLEN_ERR  = "SEG0_OPLEN_ERR";  // OPA length error.
			XDB__REG_STRING_TYPE OPCRD_ERR  = "SEG0_OPCRD_ERR";  // PCIe reviever credit error.
			XDB__REG_STRING_TYPE OPENA_STAT = "SEG0_OPENA_STAT"; // OPA Log enabled.
			XDB__REG_STRING_TYPE OPTRG_STAT = "SEG0_OPTRG_STAT"; // OPA Log triggered.
			XDB__REG_STRING_TYPE EVLNK_ERR  = "SEG0_EVLNK_ERR";  // Event LinkErr detected.
			XDB__REG_STRING_TYPE EVCHK_ERR  = "SEG0_EVCHK_ERR";  // Event CheckErr detected.
			XDB__REG_STRING_TYPE EVADN_STAT = "SEG0_EVADN_STAT"; // Event allDone signal detected.
			XDB__REG_STRING_TYPE EVALC_STAT = "SEG0_EVALC_STAT"; // Event all plls locked.
			XDB__REG_STRING_TYPE EVPLC_STAT = "SEG0_EVPLC_STAT"; // Event internal pll locked.

			XDB__REG_STRING_TYPE DSQ1ST_ERR = "DSEQ1_STIM_ERR";  // DataSeq1 Start Timing Err detected.
			XDB__REG_STRING_TYPE DSQ2ST_ERR = "DSEQ2_STIM_ERR";  // DataSeq2 Start Timing Err detected.
			XDB__REG_STRING_TYPE DSQ1SD_ERR = "DSEQ1_SDLY_ERR";  // DataSeq1 Start Delay Err detected.
			XDB__REG_STRING_TYPE DSQ2SD_ERR = "DSEQ2_SDLY_ERR";  // DataSeq2 Start Delay Err detected.
			XDB__REG_STRING_TYPE DSPLL_ERR  = "DSRAM_PLL_ERR";   // DataSeq Ram Pll lock error.
			XDB__REG_STRING_TYPE DSPLL_STAT = "DSRAM_PLL_STAT";  // DataSeq Ram Pll lock status.
			XDB__REG_STRING_TYPE DSINI_DONE = "DSRAM_INI_DONE";  // DataSeq Ram Init done flag.
		}

		namespace CpiSegX_Mirror {
			XDB__REG_STRING_TYPE SER_ERR  = "SEGX_SER_ERR";  // An error exists on one of the Serial iterfaces.
			XDB__REG_STRING_TYPE SER_BUSY = "SEGX_SER_BUSY"; // One of the Serial iterfaces is busy.
			XDB__REG_STRING_TYPE DMA_ERR  = "SEGX_DMA_ERR";  // DMA has encountered an error.
			XDB__REG_STRING_TYPE DMA_BUSY = "SEGX_DMA_BUSY"; // A DMA operation is in progress.
			XDB__REG_STRING_TYPE STP_ERR  = "SEGX_STP_ERR";  // StatusPoller has error.
			XDB__REG_STRING_TYPE STP_BUSY = "SEGX_STP_BUSY"; // StatusPoller is busy/active.
			XDB__REG_STRING_TYPE SEG_ERR  = "SEGX_SEG_ERR";  // SegBus error.
			XDB__REG_STRING_TYPE SGB_OFF  = "SEGX_SGB_OFF";  // SegBus access error.
			XDB__REG_STRING_TYPE SGB_HLD  = "SEGX_SGB_HLD";  // SegBus is in quiet mode.
			XDB__REG_STRING_TYPE CMQ_G3Q  = "SEGX_CMQ_G3Q";  // SegBus CmdQue is GT 3/4 full.
			XDB__REG_STRING_TYPE CMQ_L1Q  = "SEGX_CMQ_L1Q";  // SegBus CmdQue is LT 1/4 full.
			XDB__REG_STRING_TYPE DSQ_ERR  = "SEGX_DSQ_ERR";  // DataSequencer has error.
			XDB__REG_STRING_TYPE DSQ_BUSY = "SEGX_DSQ_BUSY"; // DataSequencer is busy/active.
			XDB__REG_STRING_TYPE MF_DATA  = "SEGX_MF_DATA";  // MeasFifo has Data.
			XDB__REG_STRING_TYPE DAC_NZ   = "SEGX_DAC_NZ";   // DelayAccum is active.
		}

		class CpiDataSequencer;
		class CpiDataSeqManager;

		class CpiRegBus : public Core::RegisterBus {
			const Core::InstrumentInfo &_iInfo;
			InstrumentPciFabric &_instrPci;
			const int _segId;

			const Core::ResourceId *_rsrcId;

			void *_memMap; // The assigned memMap pointer.

			//-------------------------------------------
			// Instrument type based setup information.
			//  Set by instrument constructor.
			//-----------------------------------------------------------
			// Register info: Table of known registers on the segment.
			const XDB::RegisterTable *_regTbl;
			XDB::RegisterTable *_mergeTbl;

			// Registered- SW emulation registers.
			typedef std::map<unsigned int, Core::SwRegister*> SwRegMap;
			SwRegMap _swRegTable;

			//-----------------------------------------------------------
			// SegBus physical wired state.  (default is activated, only needed to deactivate).
			//  EventLink shares SegBus clock and can only be active if segBus is active.
			bool _segBusActive;   // True if segBus is connected.
			bool _segEventActive; // True if events is connected (segBus must be active).
            bool _segPollAllocated; // True if this segment can operate the statusPoller

			//-----------------------------------------------------------
			// Global type information.
			double _defaultEventTimeout; // Default is 1sec
			unsigned int _activePollerSize;	// Contains poller table end address. 0 == nonActive.
            
			// Our segments assigned mirror status word. 
			// This changes dynamically directly from CPIn memory writes.
			volatile Cosmos::ulong64 *_mirroredStatus;

			//------------------------------------
			// A tree of collected error counters.
			typedef std::map<std::string, Cosmos::AutoInt, 
                             Cosmos::KeyToken::caseLessStrComp> ErrorCounters;
			ErrorCounters _errCounters;

			//-----------------------------------------------------------
			//-----------------------------------------------------------
			// Dataflow tag mechanism:
			class DataFlowTag : public Core::HwStatus::Tag {
				unsigned int _id;
				CpiRegBus &_parent;

				bool canMerge(Cosmos::MicroSecDelay::DelayItem*);

				virtual ~DataFlowTag(); // Only deletable by baseclass destroy method.
			public:
				DataFlowTag(unsigned int id, unsigned int udly, CpiRegBus&);

				unsigned int tagId() const { return _id; }
				int resolveDelay(bool okToSuspend);

			private: // Disallow copies of any kind.
				DataFlowTag(const DataFlowTag&);
				DataFlowTag &operator=(const DataFlowTag&);
			};
			// Called within locked mutex.
			unsigned int _getRecievedTag();
			void _resyncRecievedTag(unsigned int);

        protected:
			//-----------------------------------------------------------
			//  Supported resources and hwMask for the used resources.
			Cosmos::BitMask _baseMsk; 
			unsigned int    _hwMask;

			//-----------------------------------------
        public:
			unsigned int getHwMask() const { return _hwMask; }
			enum { 
				FuncMask = 0x00001FFC, // 32 pages of 64 registers (2048 total).
				AllRsrc  = 0x00FFE000, // All rsrcs - hardwired
				RmskRsrc = 0x00FFC000, // RsrcMask select
				NoopRsrc = 0x00FFA000, // Noop select
				GlblOnly = 0x00006000, // RsrcSelect = Global only  (strap = 0)
				Grp28Cfg = 0x0003E000, // RsrcSelect = Rsrcs 0-28   (strap = 1)
				Grp60Cfg = 0x0007E000, // RsrcSelect = Rsrcs 0-62   (strap = 2)
				Gr124Cfg = 0x000FE000, // RsrcSelect = Rsrcs 0-124  (strap = 3)
				Gr252Cfg = 0x001FE000, // RsrcSelect = Rsrcs 0-252  (strap = 4)
				Gr508Cfg = 0x003FE000, // RsrcSelect = Rsrcs 0-508  (strap = 5)
				G1020Cfg = 0x007FE000, // RsrcSelect = Rsrcs 0-1020 (strap = 6)
				G2044Cfg = 0x00FFE000, // RsrcSelect = Rsrcs 0-2044 (strap = 7)
				RsrcShft = 13          // RsrcCoding shifts to start on bit13.
			};
		protected:
			//-----------------------------------------------------------
			//-----------------------------------------------------------
			// Registered Poller mirror bits.
			//  Used to define and setup the available mirror status bits.
			class MirrorBit : public Core::HwRegisterStatus {
				Cosmos::ulong64 _mBit; // bit mask of the assigned Mirror bit.

				~MirrorBit(); // Only destructable by baseclass destroy method.
			public:
				MirrorBit(CpiRegBus&, const std::string&, Core::HwStatus::BitType, 
						  unsigned int h, unsigned int m, unsigned int x, 
						  bool nz, Cosmos::ulong64 bitN);

				bool isSet() const;
				bool operator==(const Item&) const;

				Cosmos::ulong64 getMirrorMask() const { return _mBit; }
				CpiRegBus   &cpiRegBus() const { return static_cast<CpiRegBus&>(getRegisterBus()); }
				int            getPBit() const; // Poller bit# 0-39, -1 otherwise.

			private:
				MirrorBit(const MirrorBit&);
				MirrorBit &operator=(const MirrorBit&);
			};

			typedef Cosmos::ManagedObjectPointer<MirrorBit> MBitPtr;
			typedef std::map<std::string, MBitPtr, 
				Cosmos::KeyToken::caseLessStrComp> PollerItemMap;
			PollerItemMap _pollerTable;
			
		public:
			class PollerPrioritizer { // Poller prioritizer (optional) defines the 
				const std::string _name; // priority for each register to be polled.
			public: // Priority 0 is always polled, other levels can be disabled.
				PollerPrioritizer(const std::string &n): _name(n) {}	
				const std::string &name() const { return _name; }
				virtual ~PollerPrioritizer() {}
				virtual unsigned int getPriority(unsigned int segAddrToPoll) const = 0;
			private: // Disallow copies of any kind.
				PollerPrioritizer(const PollerPrioritizer&);
				PollerPrioritizer &operator=(const PollerPrioritizer&);
			};
            static unsigned int getPollerSize(const CpiRegBus &p) { return p._activePollerSize; }
            static bool getPollerAllocated(const CpiRegBus &p) { return p._segPollAllocated; }
		protected:
			PollerPrioritizer *_pollerPrioritizer; // Non-zero if poller priority setup is needed.
			// Address is priority, value is CPI-Poller table address STP_CSR setup.
			std::vector<int> _pollerPriTbl; // Empty if priority not needed.

			const Core::HwStatus::Event *_dlyEvent;

			//-----------------------------------------------------------
			unsigned int _recievedTag;
			unsigned int _allocatedTag;
			virtual void resyncMirroredTagId(bool clr=false);

			//-----------------------------------------------------------
			// Dynamic data access mutex, used for dynamic updates including:
			//   _rsrcMsk, DataFlow tag, and simulation register data.
			Cosmos::Mutex _segMutex;

			//-----------------------------------------------------------
			// Data Sequencer Manager
			CpiDataSeqManager *_cpiDataSeqManager;

			std::string getDmaExceptionDetail(unsigned int errCode);

		public:
            Cosmos::Mutex &getSegMutex() { return _segMutex; }
			unsigned int getOverRideMode();
			enum {
			    W64_OverRide   = 0x01,
			    R64_OverRide   = 0x02,
			    WDma_OverRide  = 0x04,
			    RDma_OverRide  = 0x08,
			    SDma_OverRide  = 0x10,
			    ADma_OverRide  = 0x20,
			    Poll_OverRide  = 0x40,
			    IWait_OverRide = 0x80,
			    DSeq_OverRide  = 0x100,
			    RDmaTune32_OverRide = 0x200, // ReadDma Tune to PIO 32bit reads, default is 64bit reads
			    DFA_OverRide  = 0x0400,
			    Known_OvrRides = 0x7ff
			};
			CpiRegBus(const Core::InstrumentInfo &iInfo, int id, 
					  InstrumentPciFabric&, const XDB::RegisterTable &);
			virtual ~CpiRegBus(); // Subclassed by Mirror and Verilog simulators

			InstrumentPciFabric &getInstrPci() const { return _instrPci; }

			bool dmaEnabled(bool rdMode) const;
			const Core::InstrumentInfo &getInstrInfo() const { return _iInfo; }

			std::string getName(bool fullPath=true) const;
			int        getSegId() const { return _segId; }
			int devIoctl(int ioCmd, void *ioArgs);

			int getBaseRsrc() const;
			const Core::ResourceId &getRsrcId() const;

            //---------------------------------------------------------------------------------
            // Resource helper for mapping / folding Sw Resources(bits) to HW SegBus resources.
            //  This method is used in CpiRegBus::setResource method.
            //  This HW is in the SegIP module within the Instrument functional FPGA.
            //  Specialize the class to handle any special mapping done between the SW & HW.
            // Class registers itself to the assocated CpiRegBus via the setWriter method.
            // Class has no internal data, this way it is a static const.
            class SegBusRsrcWriter {
            protected:
                void setAllRsrcCode (CpiRegBus&, Core::Register&);
                void setNoopRsrcCode(CpiRegBus&, Core::Register&);
                void setGrpRsrcCode (CpiRegBus&, Core::Register&);
                void shiftRsrcCode  (CpiRegBus&, Core::Register&, unsigned int);
                void setBaseMask    (CpiRegBus&, const Cosmos::BitMask&);
                void setHwMask      (CpiRegBus&, unsigned);

                unsigned calcRsrcMask(int need);
                unsigned calcRsrcMemP(int idx, bool isWr);

            public:
                SegBusRsrcWriter();
                virtual ~SegBusRsrcWriter();

                // Used at instrument startup to verify PCIe bar size of the bus.
                virtual int getNeededHwRsrcs(const Cosmos::BitMask&); // Default is full mask size.

                // Our worker method. Default uses fullbase mask size.
                virtual void setupBusInfo(CpiRegBus&, const Cosmos::BitMask &bmask);

                // Our worker method. Default uses fullbase mask size.
                //  Use specialization to fold Psuedo resources into FPGA HW mask.
                virtual void setResource(const Core::Resource&, Core::Register&, CpiRegBus&) = 0;

                // For CpiBroadcast, RsrcMem capacity in SegIP module. 0 indicates broadcast not supported for instrument type.
                virtual unsigned int getBroadcastCapacity(CpiRegBus&, Core::Register&); // Default to read SegIP module to see size/supported.
                // With broadcast, the resourceBitMask is always loaded into the RsrcMask register.
                //  setResource can pick zero, single, all rsrcs which is invalid when used across multiple segments with broadcast.
                virtual void setForBroadcast(const Cosmos::BitMask&, Core::Register&, CpiRegBus&) = 0;
                virtual void writeResourceMemIndex(Core::Register&, unsigned idx, bool isWr);

                SegBusRsrcWriter           (const SegBusRsrcWriter&) = delete;
                SegBusRsrcWriter &operator=(const SegBusRsrcWriter&) = delete;

                //---------------------------------------------------------------------------------
                // sets RsrcWriter in CpiRegBus and returns prior RsrcWriter object.
                //  Object is a static const object.
                SegBusRsrcWriter *setWriter(CpiRegBus&); // Returns prior writer or 0 if same.
                static SegBusRsrcWriter &getWriter(CpiRegBus&);
            };
        protected:
            SegBusRsrcWriter *_rsrcWriter; // Always instantiated with default writer.
            //---------------------------------------------------------------------------------
        public:
            // Built-in version uses the HwResourceWriter.
			virtual void setResource(const Core::Resource&, Core::Register&);

			virtual void init(Core::HWContext&);
			virtual void reset(Core::HWContext&);

			virtual void write  (unsigned int hwaddr, unsigned int value);
			virtual void write64(unsigned int hwaddr, Cosmos::ulong64 value);
			virtual unsigned int read(unsigned int hwaddr);
			virtual Cosmos::ulong64 read64(unsigned int hwaddr);

			virtual void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
			virtual void dmaScatter(const Core::ConstDmaScatterArray&);
			virtual void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			//-----------------------------------------------------------
			//-----------------------------------------------------------
			// implemented in CpiDataSeq.cpp
			//-----------------------------------------------------------
			//-----------------------------------------------------------
			class CpiSeqTranslator {
			public:
			    // Translation occurs in the constructor
			    CpiSeqTranslator(CpiRegBus&, CpiDataSeqManager&, CpiDataSequencer&);
			    
			    ~CpiSeqTranslator();

			private:
			    //!< disallow copies of any kind.
			    CpiSeqTranslator(const CpiSeqTranslator&);
			    CpiSeqTranslator &operator=(const CpiSeqTranslator&);
	    
			    // Translate DataSequencer table
			    void translateRegWr(const Core::DmaScatterData &elem);
			    void translateRegRd(const Core::DmaScatterData &elem);
			    void translateXfrRt(const Core::DmaScatterData &elem);
			    void translateSqITm(const Core::DmaScatterData &elem);
			    void translateSqWTm(const Core::DmaScatterData &elem);
			    void translateIndRd(const Core::DmaScatterData &elem, const Core::BufferedAccessData &data);
			    void translateDmaSc(const Core::DmaScatterData &elem, const Core::BufferedAccessData &data);
			    void translateDmaWr(const Core::DmaScatterData &elem, const Core::BufferedAccessData &data);
			    void translateDmaRd(const Core::DmaScatterData &elem, const Core::BufferedAccessData &data);
			    void translateSqWTg(const Core::BufferedAccessData &data);

			    void start();
			    void halt();

			    void waitForStatusResult(const Core::HwStatus::Event &event);
			    void waitForEventFlag   (const Core::HwStatus::Event &event);

			    void loadTimeout(unsigned int uSec);
			    void loadTime(const Cosmos::ulong64 InitTimerLd, unsigned int uSec);

			    void saveMicroCode(const Cosmos::ulong64 ucode, unsigned int expExecTime);
			    void saveMFifoExpect(const Cosmos::ulong64 expect);

			    unsigned int getNumCmds();

			    CpiRegBus &_parent;

			    // For address matching for legal tags
			    std::set<Core::HwStatus::Item*> _statusTags;
			    std::set<Core::HwStatus::Item*> _eventFlags; 

			    // References to storage containers
			    unsigned int                 &_expExecTimeUs;    // knowable exection time in usec
			    std::vector<Cosmos::ulong64> &_ucodeVector;      // Microcodes to be loaded into SDRam
			    std::vector<Cosmos::ulong64> &_mfifoVector;      // Expected MFifo results
			    std::vector<unsigned int>    &_regRdIndexVector; // for AccessTypeRegRd
			    std::vector<int*>            &_indRdAddrVector;  // for AccessTypeIndRd
			    std::vector<int*>            &_dmaRdAddrVector;  // for AccessTypeDmaRd
			};

			// Data sequencer methods
			virtual void createDataSeqManager(CpiRegBus &regBus0);
			virtual Core::DataSequencer* createDataSequencer(); 
			virtual int getDataSeqUid();

			unsigned int getCurrentTagId(); // Returns the current allocated tag value (for debug).
			virtual unsigned int getMirroredTagId(); // Returns the reflected tag value.
			virtual Cosmos::ulong64 getMirroredStatus();
			virtual Core::HwStatus::TagPtr  getTag(unsigned int usDly);

			virtual bool statusItemExists(const std::string&) const;
			virtual Core::HwStatus::ItemPtr getStatusItem(const std::string&);
			virtual void getStatusItems(Cosmos::ArrayOfString&) const;

			virtual void mergeRegTable(const XDB::RegisterTable &);
			virtual void updateRegTable(const XDB::RegisterTable &);
			virtual void setupBusInfo(const Cosmos::BitMask&);
			void assignRsrcId(const Core::ResourceId&);

			bool waitForEvent(Core::HwStatus::EventTbl&, int timeOut);

			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);
			std::string determineRegisterName(unsigned int hwaddr);
			const XDB::RegisterTable &getRegisterTable();

			const Cosmos::BitMask &getBaseMask() const { return _baseMsk; }
			void registerSwRegister(unsigned int addr, Core::SwRegister&);

			//------------------------------------------------------------------
			// setup StatusPoller: false=Disable / true=(re)load & Enable.
			bool setupStatusPoller(bool, Core::Register&, Core::Register &s0, bool extRdy);

			void definePollerPrioritizer(PollerPrioritizer&);

			class PollerPriorityPusher {
				const unsigned int _priorSize; // Prior size (priority) for restore.
				Core::Register &_reg;
				CpiRegBus &_seg;
			public:
				PollerPriorityPusher(Core::Register &reg, CpiRegBus &seg, unsigned int pri);
				virtual ~PollerPriorityPusher();
			private: // Disallow copies of any kind.
				PollerPriorityPusher(const PollerPriorityPusher&);
				PollerPriorityPusher &operator=(const PollerPriorityPusher&);
			};

			//  Register named statusItems (bits) to be polled.
			Core::HwStatus::ItemPtr registerStatusItem(Core::HwRegisterStatus::Pointer);
			Core::HwStatus::ItemPtr registerStatusItem(const std::string&, Core::HwStatus::BitType,
													   unsigned int hwAdd, unsigned int msk, 
													   unsigned int xOr, bool nonZero);
            bool pollerActive() const { return _activePollerSize > 0; }

			void getPollerItemSet(std::set<Core::HwStatus::Item*> &) const;

			//------------------------------------------------------------------
			// For attached modules.
			//  Reset segbus interface to attached FPGA.
			void resetExternalInterface(Core::Register&);
			void accumError(const std::string&);

			bool isSegBusActive()   const { return _segBusActive; }
			bool isSegEventActive() const { return _segEventActive; }
			void setSegBusActive(bool state);
			void setSegEventActive(bool state);

			// Used to construct DmaScatterData table data to match HW needs.
			void formatScatterData(Core::DmaScatterData&, unsigned int hwAddr, unsigned int val);
			void extractScatterData(const Core::DmaScatterData&, unsigned int &hwAddr, unsigned int &val);

			CpiRegBus(const CpiRegBus&) = delete; // Disallow copying of any type.
			CpiRegBus &operator=(const CpiRegBus&) = delete;
		};
	}
}
