/*************************************************************************\
 * (c) Copyright 2002-2013, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "dev/UTL_ModelSupport.h"
#include "UnisonDriver.h"
#include <vector>
#include <set>
#include <map>

namespace LTXC {
    namespace MP {

        typedef std::set<unsigned int> MP_DIRIDSet;
        typedef std::set<unsigned int> MP_WFCIDSet;
        typedef std::map<unsigned int, MP_WFCIDSet> MP_DIRIDToWFCIDsMap;
        typedef std::map<unsigned int, int> MP_DIRIDToHWAddrMap;

        // mapped by GCellId (full)
        typedef std::map<unsigned int, unsigned char> MP_DataLookUp;

        enum DirIdStatus {
            DirIdVirgin   = 0x0,
            DirIdDirty    = 0x1,  // Id is updated, needs to be resolved
            DirIdDelete   = 0x2   // Id is no longer used 
        };

        enum OperationMode {
            Mode800Mbit,		// all 7 ports supported, 800Mbit max
            Mode1066Mbit		// first 4 ports supported , 1066Mbit max
        };

        enum HwCacheType { DefaultCache, IOSMapCache, RepeatICache, NumHwCache };
        class HwCache {
        private:
            HwCacheType Type;
            unsigned int NamespaceId;
            int LoadedCount;

        public:
            HwCache() {
                Type = DefaultCache;
                NamespaceId = 0;
                LoadedCount = 0;
            }
            HwCache(HwCacheType type, unsigned int id, int count) {
                Type = type;
                NamespaceId = id;
                LoadedCount = count;
            }
            ~HwCache();

            const HwCacheType GetType() { return Type; }
            const unsigned int GetNamespaceId() { return NamespaceId; }
            const int GetLoadedCount () { return LoadedCount; }
        };

        class NSResourceAllocatorSlice;     // forward declaration

        // ***************************************************************************** 
        // Resource Allocator support class for Repeat Indirect (RPTI) functionality.
        
        class RA_RPTI {
        public:
            RA_RPTI(const NSResourceAllocatorSlice &parent);
            ~RA_RPTI();
            
            // Submit repeat values for a Pattern
            void Submit(const std::map<unsigned int, std::vector<int> > &repeats);
            // Modify an existing repeat - return real location or -1 if location
            // is not used. Use a repeat value of zero in repeat to unsubmit. Use
            // a repeat of zero in orig_repeat to identify new vector.
            int Modify(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat);

            // Prepare to Execute, get all software structures up to date
            bool ExecPrep();
            // Execute each section, load as needed into the hardware
            bool Execute(int wfcomp);

            // Access for real RPTI indexes
            const std::map<unsigned int, int> &GetAssignments() const;

            void DebugDump(FILE *fout, int indent) const;
        private:
//            struct RPTIInfo {
//                unsigned int Repeat;
//                int Usage;
//                int Location;
//
//                RPTIInfo() : Repeat(0), Usage(0), Location(-1) { }
//            };
            // Pointer to my parent
            const NSResourceAllocatorSlice *Parent;
            // Repeat usage - indexed by repeat value, contains overall usage
            std::map<unsigned int, unsigned int> Usage;
            // New Repeat usage - indexed by repeat value, contains overall usage
            std::map<unsigned int, unsigned int> NewUsage;
            // Lookup for Patterns, indexed by repeat value, contains physical assignment
            std::map<unsigned int, int> Assignments;
            // Hardware information to be loaded into the tester - indexed by
            // assigned location. Contains zero if available
            std::vector<unsigned int> Repeats;
            // Dirty flag
            bool IsDirty;
            
            bool SetRepeat(unsigned int PatId, int loc, unsigned int repeat);
            
            RA_RPTI();					// Disable
            RA_RPTI(const RA_RPTI &);			// Disable
            RA_RPTI &operator=(const RA_RPTI &);	// Disable
        };

        class NSResourceAllocator;     // forward declaration

        struct DirIdReqData {
            DirIdStatus Status;
            std::vector<unsigned int> WFCIndexes;

            DirIdStatus GetStatus() const;
            void SetStatus(int bits);
            void ResetStatus(int bits);
        };

        // forward definition
        enum LSDirection {
            LSDrivePat,		// PMDRV_PATTERN 
            LSDriveOn,		// PMDRV_LOW, PMDRV_HIGH, PMDRV_ON
            LSDriveOff,		// PMDRV_OFF
            LSUnkown
        };
        // -----------------------------------------------------------------------------
        // Resource Allocator support class for IOSet memory
        // -----------------------------------------------------------------------------
        class RA_IOSet {
        public:
            RA_IOSet(NSResourceAllocatorSlice &parent, bool is_ka);
            ~RA_IOSet();
            
            // House keeping methods for when WFCompilers are added/removed
            void AddWFCompiler(int wfc_id);
            void RemoveWFCompiler(int wfc_id);

            // Submit DirID (used to create IOSet data) from the pattern IOSet requirements
            void Submit(unsigned int wfcomp_id, unsigned int dir_id);

            // Unsubmit DirID from the pattern IOSet requirement
            void Unsubmit(unsigned int wfcomp_id, unsigned int dir_id);

	    // Returns the DirIDs from what has been submitted
	    void GetDirIds (unsigned int wfcId, std::set<unsigned int>& dir_ids) const;

            // ExecPrep will resolve the DirId requirements and provide physical hardware 
            // addresses for each. ExecPrep will compress the usages should the number of
            // requirements exceed the hardware's IOSet mememory.
            bool ExecPrep();

            // Build will build up the load data needed for Execute
            bool Build();

            // Execute each section, load as needed into the hardware
            bool Execute(int wfcomp_id);

            // Debug Dump for this object
            void DebugDump(FILE *fout, int indent) const;

            // Get the hardware data out for testing
            const std::map<int, std::vector<unsigned int> > &GetDirectionHW(int wfcomp_id, int slot);
        private:
            // Pointer to my parent
            NSResourceAllocatorSlice *Parent;

            // IsKA is true for the Keep Alive DirIds; false otherwise
            bool IsKA;

            // lookup from WFCompiler Id to my own local index
            // Index    = PWT WFCompiler Id
            // Contents = Local WFCompiler index (used by DirIdReqs)
            std::vector<int> WFCIdToIndex;

            // lookup from WFCompiler Index to WFCompiler ID
            // Index    = Local WFCompiler index (used by DirIdReqs)
            // Content  = PWT WFCompiler Id
            std::vector<int> WFCIndexToId;

            // map containing DirId requirement for each of the WFCompilers
            // Key      = DirId
            // Contents = vector of integers; each bit of the integer represents a WFCompiler
            //std::map<int, std::vector<int> > DirIdReqs;
            std::map<unsigned int, DirIdReqData> DirIdReqs;

            // the number of unique WFCompilers that have been submitted DirId data to this structure
            int NumWFCompilers;

            // 2d array of hardware addresses and DirId per WFCompiler
            // First index  = Hardware Address
            // Second index = WFCompiler Index
            // Content      = DirId
            std::vector<std::vector<int> > HWAddrDirIdUsage;

            // map containing DirId to hardware address lookup
            // Key      = DirId
            // Contents = hardware address
            std::map<unsigned int, int> DirIdHWAddr;

            // set of available hardware addresses
            // this list is initialized with 0-255
            std::set<int> AvailHWAddrs;

            // This array contains all the data loaded into the IOS_MAP_DAT0 IOSet memory.
            // There is unique data per WFCompiler because compression can be done by
            // mutual exclusive use per WFCompiler.
            // indexed by wfc_index, map of slot to map of hw address to 3 words of memory data
            std::vector<std::map<int, std::map<int, std::vector<unsigned int> > > > HWData;

            // This array contains the resolved direction information for each pgid for each DirId
            // in the RA_IOSet.
            // indexed by hardware address to map from slot/port combination to direction
            std::map<unsigned int, std::map<int, int> > DirData;

            // method to transfer the DirId requirements to physical HW addresses
            void AssignReqToHWAddr(std::map<unsigned int, DirIdReqData>::const_iterator it, std::vector<int> &WFCUsages);

            // method to clear all resolved data to an unresolved state
            // it also marks all requirements as unresolved (dirty).
            void RemoveWFCompiler();

            // method to clear all resolved data to an unresolved state
            // it also marks all requirements as unresolved (dirty).
            void InitResolveData();

            // This method is used to assign hardware addresses for each of the DirId requirements. It 
            // operates on temporary data for incremental purposes. It uses virtual-hardware-address
            // assignments, the caller of this method determines whether the resolved data fits in hw.
            bool Resolve(std::vector<std::vector<int> > &Temp_HWAddrDirIdUsage);

            // This method will validate the IOS usage and build up direction data per DUT pin
            bool Validate();

            RA_IOSet();                                   // Disable
            RA_IOSet(const RA_IOSet &);                   // Disable
            RA_IOSet &operator=(const RA_IOSet &);        // Disable
        };


        // ***************************************************************************** 
        // MP ResourceAllocatorSlice is created and accessed for each digital slice in
        // the pattern namespace; and is allocated based on inputs from its wfcompiler.
        class NSResourceAllocatorSlice {
        private:
            // disallow default & copy constructors
            NSResourceAllocatorSlice ();
            NSResourceAllocatorSlice (const NSResourceAllocatorSlice &);
            NSResourceAllocatorSlice &operator= (const NSResourceAllocatorSlice &);

            // Back pointer to parent
            const NSResourceAllocator *Parent;
            // slice information
            int SliceIndex;  
            UTLDigitalSlice Slice;
            PinML SlicePinML;
            std::vector<bool> SlicePins;            
            // Repeat Indirect info
            RA_RPTI RepeatI;
            // IOSet requirements and allocation for non keep-alive patterns
            RA_IOSet IOSets;
            // IOSet requirements and allocation for keep-alive patterns
            RA_IOSet IOSetsKA;
            // Indexed by PGID
            std::vector<MP_DataLookUp> PinDataLookUp;
            std::map<unsigned int, int> GlobalDirIdToIOSTableEntry;
            unsigned int   PatternDataTransactionCount;

            // sort predicate
            struct myResourceAllocatorSort {
                bool operator()(const MP_DIRIDToWFCIDsMap::iterator &itr1, const MP_DIRIDToWFCIDsMap::iterator &itr2) {
                    return (itr1->second.size() > itr2->second.size());
                }
            };
            // internal routines
            bool IsValidPin(int pin) const;

            bool ResolveRPTI();

        public:
            NSResourceAllocatorSlice (const NSResourceAllocator &parent, int index, const UTLDigitalSlice &slice);
            ~NSResourceAllocatorSlice ();

            // Get my parent
            const NSResourceAllocator *GetParent() const;
            const UTL::StringS GetParentName() const;
            const UTLDigitalSlice &GetSlice() const;
            const PinML &GetPins() const;
//            const WFCompilerData * GetWFCompilerDataPtr (unsigned int id) const;

            // return information for Pattern Load driver
            const MP_DataLookUp &GetPatternData(int pin) const;
            // HW addresses indexed by DirectionId
            const MP_DIRIDToHWAddrMap &GetHWAddr() const;

            // RPTI addresses indexed by Pattern local index
            const std::map<unsigned int, int> &GetRPTIAddr() const;
            // Incremental Pattern edit service, use zero to clear a value
            int ModifyRPTI(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat);

            // House keeping methods for when WFCompilers are added/removed
            void AddWFCompiler(int wfc_id);
            void RemoveWFCompiler(int wfc_id);
            
            void Submit (unsigned int wfcId, unsigned int dirId);
            void Unsubmit (unsigned int wfcId, unsigned int dirId);
	    void GetDirIds (unsigned int wfcId, std::set<unsigned int>& dir_ids) const;
            // set pattern data
            void SetPatternData (int pin, unsigned int gcellId, unsigned char data);

            // Process all data
            bool ExecPrep ();
            // Load to HW
            bool Execute (int wfcId);
            // Dump debug info.
            void DebugDump(FILE *fout, int indent) const;

            // Get the hardware data out for testing
            void GetIOSHWInfo(int wfcId, int slot, std::map<int, std::vector<unsigned int> > &info);

            // For pattern loader support
            const int GetIOSMapEntryIndex(unsigned int globalDirId) const;
            // Get my Namespace object
            UTLPatternNamespaceSupport GetNamespace() const;

            friend class RA_IOSet;

            unsigned int GetPatternDataTransactionCount() const { return PatternDataTransactionCount; }
            void    IncPatternDataTransactionCount() const { 
                NSResourceAllocatorSlice* nonConstThis = (NSResourceAllocatorSlice*)this; 
                nonConstThis->PatternDataTransactionCount++; 
            }
        };

        typedef std::vector<NSResourceAllocatorSlice *> NSResourceAllocatorSliceArray;

        #define NUM_WORDS_PER_IOSET 3
        #define WORD_SIZE 32
        #define IOS_KAP_MAP_SIZE 512

        class WFCompiler;

        // ***************************************************************************** 
        // The MP Resource Allocator is created and accessed per pattern namespace id.
        // The allocator manage list of wfcompilers and their associated digital slices.
        class NSResourceAllocator {
        private:
            // disallow default & copy constructors
            NSResourceAllocator ();
            NSResourceAllocator (const NSResourceAllocator &);
            NSResourceAllocator &operator= (const NSResourceAllocator &);

            // Id of UTLPatternNamespaceSupport
            unsigned int Id;
            // Array of Slice classes
            NSResourceAllocatorSliceArray RASlices;
            // Array of Waveform Compiler objects
            std::vector <const WFCompiler *> WFCompilers;
            // This array contains resolved pgid numbers for LSInput, LSOutput, and LSBidirect pin usage for each WFCompiler.
            // indexed by wfcomp_id, map to array by LSDirection and contains pgid numbers
            std::map<int, std::vector<std::set<int> > > PinDirections;
        public:
            NSResourceAllocator (unsigned int id);
            ~NSResourceAllocator ();
            
            // Get a Slice based off UTLDigitalSlice   - will allocate as needed
            NSResourceAllocatorSlice *GetSlice(const UTLDigitalSlice &slice);
            
            // Get the number of Slices in this class
            int GetNumSlices() const;

            // Get a Slice based off slice index - will allocate as needed
            NSResourceAllocatorSlice *GetSlice(int slice_index);
            // const version for making queries
            const NSResourceAllocatorSlice *GetSlice(int slice_index) const;

            // wfc submits
            void SubmitWFCompiler(const WFCompiler &wfc);
            // wfc unsubmits
            void UnsubmitWFCompiler(unsigned int wfcId);
            // Number of wfc submitted
            int GetNumWFCompilers() const;
            // get wfc by id
            const WFCompiler *GetWFCompiler(int wfcId) const;

            // Submit low speed overall setting so it can be used to filter out IOS conflicts
            void SubmitLS(unsigned int wfcomp_id, int pgid, const LSDirection direction);
            // Clear all low speed direction information for WFCompiler before submitting
            void UnsubmitLS(unsigned int wfcId);
            // Get the information for my WFCompiler
            const std::vector<std::set<int> > &GetLSInfo(int wfcId) const;

            // Process all data
            bool ExecPrep ();
            // Load to HW
            bool Execute (int wfcId);

            // Get the Pattern Namespace class instance
            UTLPatternNamespaceSupport GetNamespace() const;

            // Dump debug info.
            void DebugDump(FILE *fout, int indent) const;
        };

        typedef std::vector<NSResourceAllocator *> NSResourceAllocatorArray;

        struct TxSearchPhaseResult {
            int          ui_delay;            // UI_SEL   field of PE_FIFO_DLY_TST
            int          phase_delay;         // PHASE    field of PE_FIFO_DLY_TST
            int          rise_fall_state;     // EDGE_F/R field of PE_FIFO_DLY_TST
            unsigned int actual_phase_delay;  // ACT      field of PE_TX_PHASE
        };

        // ***************************************************************************** 
        // The MP Resource Allocator Manager will be accessed via a singleton interface.
        // Its sole service is to create & provide per namespace resource allocators
        class RsrcAllocManager {
        private:

            // Stored state contents struct
            struct SSContents {
                int Param;
                LTXC::Core::Resource Res;
                UTL::FloatM Value;
                SSContents(int param, const LTXC::Core::Resource &res, const UTL::FloatM &value);
            };

            // disallow copy constructors
            RsrcAllocManager (const RsrcAllocManager &);
            RsrcAllocManager &operator= (const RsrcAllocManager &);

            // Array of ResAllocators indexed by GetID() of UTLPatternNamespaceSupport
            NSResourceAllocatorArray RsrcAllocs;

            // wfc pins
            std::vector <int> PgidToSignalIdVector;
            int SignalCount;
            std::vector <int> RemovedIds;

            // Master Clock values
            static long double PeriodLSB;                               // LSB of the Period - value 4.8828125ps (@ 50MHz clock)
            static long double HalfPeriodLSB;                           // Half of LSB of the Period resolution - value ~2.44pS (@ 50MHz clock)
            static long double PeriodMulti;                             // 1 over the LSB so FPU can use multiplication

            static long double MarkerLSB;                               // LSB of Markers - value of 1.220703125ps (@ 50MHz clock)
            static long double HalfMarkerLSB;                           // Half of LSB of the Marker resolution - value ~0.61ps (@ 50MHz clock)
            static long double MarkerMulti;                             // 1 over the LSB so FPU can use multiplication

            static long double MinPeriod;                               // Minimum period - value around 937.5ps
            static long double MaxPeriod;                               // Maximum period - value around 1.875ns
            static long double MinMarker;                               // Minimum marker - value 0.0ps
            static long double MaxMarker;                               // Maximum period - value around 10.0ns
            static long double HalfMasterClock;                         // Half of the master clock value - value around 10ns

            // Stored State containers
            static int CurrentSSId;					// if >= 0 then we are currently recording StoredStates
            static std::vector<int> SSId2Index;				// indexed by StoredState ID, contains local index
            static std::vector<int> SSIdStack;				// Available localids that were deleted
            static std::vector<std::vector<SSContents> > SSContent;	// Content for StoredStates

            // Period handler Cache
            struct PerBoardPeriodInfo {
                int SequencerPeriod;					// Binary period value for my last setup (between 0 and 192 inclusive)
                int PrevSequencerPeriod;				// Binary period value for my last setup (between 0 and 192 inclusive)
                int DecimationRate;					// Decimation value for my last setup
                bool PeriodChanged;					// Flag that gets set when a new SequencerPeriod is written
                bool ActiveBoard;				        // True indicates that this board was part of the setup and participated in the MSync event

                PerBoardPeriodInfo();					// Constructor so std::map insert does the right thing
            };
            // Moon Align Struct
            struct MoonAlignData {
                int Ref50MoonCount;					// Ref50 moon counter value
                int SeqMoonCount;					// Sequence Period moon counter value
		int64_t FTW;						// FTW value for this board
                int AlignStage;						// Which alignment stage starting at zero
                int Delta;						// Delta and polarity of step value for this stage
                int CurrentValue;					// Current value in alignment
                int PreviousValue;					// Previous alignment value
                int SimTarget;						// Target value in simulate mode
                int StageSteps;						// Timeout counter for runaway Fine algorithm
                Core::Resource Res;					// Resource for my segment

                MoonAlignData();					// Constructor so std::vector resize does the right thing
            };
            // Pipe Align Struct
            struct TxRxPipeAlignData {
                Core::Resource TxRxRes;                                 // Resources used for TxRx Pipe Alignment
                Core::Resource AllRes;                                  // Resources for my segment  (combination of TxRxRes and UserRes(from PatternSetup))

                // per board registers to save and restore
                unsigned int repdec_rate_val;                           // User replication / decimation rate
                unsigned int seg_order_ptr_val;                         // User pattern exec segment order table
                unsigned int seg_order_len_val;                         // User pattern exec segment order table
                unsigned int cgen_data_len_val;                         // System/user programmed data capture length
                unsigned int cgen_input_filt_csr_val;                   // System/user programmed data capture config
                unsigned int fcc_csr_val;                               // User Trig, StopOnCount and IgnoreFailCount enable values
                // per port registers to save and restore
                std::map <int, unsigned int> tx_t0_offset_pe_vals;      // User drive timing (2 per port)
                // per pin registers to save and restore
                std::map <int, unsigned int> pe_ch_da_path_ctl_vals;    // User driver data path selections
                std::map <int, unsigned int> pe_ch_cmp_path_ctl_vals;   // User compare path selections
                std::map <int, unsigned int> pin_state_vals;            // User pin fail enable settings
                std::map <int, unsigned int> pe_drv_ctl_vals;           // User connect state (see SPR 156316)
                // baseline data for determining 4UI slip correction
                std::map <int, unsigned int> tx_4ui_state_vals;         // Holds the result value from PE_FIFO_DLY_TST::EDGE_F and EDGE_R
                std::map <int, unsigned int> tx_4ui_delay_vals;         // Holds the delay result value
                std::map <int, unsigned int> tx_4ui_phase_vals;         // Holds the result value from PE_TX_PHASE

                std::map <int, int> rx_shift_flag;                      // Maps key is tester bus resource and flag indicating a UI shift (and direction)
                std::map <int, int> rx_clock_wrap;
                std::map <int, int> rx_search_start_offset;             // Map key is tester bus resource and offset
                std::map <int, unsigned> one_ui_shift_flag;

                TxRxPipeAlignData();                                    // Constructor so std::vector resize does the right thing
                void DumpCache() const;                                 // Used for debug purposes; it dumps the content of the structure
                void DumpRegs() const;                                  // Used for debug purposes; it reads and displays the content of FW registers involved with pipe alignment
            };
            static std::map<int, PerBoardPeriodInfo> LastBoardPeriod;   // Cache of last setting so we can quickly check for change, indexed by segment Uid
            static long double LastMasterClock;                         // The MasterClock for my last setup
            static int LastRef50MoonCnt;                                // The REF50 (Master Clock) moon counter value for my last setup
            static std::vector<MoonAlignData> MoonAlignDataArr;         // Per board setup for next alignment
            static int CurrentMoonPeriod;                               // Moon period common to all boards
            static Core::Resource TxRxResources;                        // Cached resources used by the PipeAlignment routines
            static std::vector<TxRxPipeAlignData> TxRxPipeAlignDataArr; // Per board resources and save and restore information used by RxPipeAlignment & TxPipeAlignment routines
            static int RxPipeAlignPatPid;                               // PatternId used for the RxPipeAlignment pattern
            static int TxPipeAlignPatPid;                               // PatternId used for the TxPipeAlignment pattern
            static int RxPipeAlignSOTPid;                               // PatternId used for the RxPipeAlignment segment-order-table
            static int TxPipeAlignSOTPid;                               // PatternId used for the TxPipeAlignment segment-order-table
            static bool TxMarkerChangeFlag;                             // Indicates a change in the Tx user timing
            static bool RxMarkerChangeFlag;                             // Indicates a change in the Rx user timing
            static std::map<int, Core::Resource> ResourceByUid;         // Indexed by segment Uid, contains all digital resources for the segment
            static OperationMode OperMode;				// 1066Mbit mode or 800Mbit mode

            static void SetupMsync(std::vector<MoonAlignData> &data, bool ready_msync = false);
            static void SetupCoarseAlign(int moon_period, std::vector<MoonAlignData> &data);
            static void FinishCoarseAlign(std::vector<MoonAlignData> &data);
            static void FineAlign(int moon_period, std::vector<MoonAlignData> &data);
            static void CleanupAlign(std::vector<MoonAlignData> &data);
            static void TxRxPipeAlignLoadPattern();
            static void TxRxPipeAlignRunPattern(unsigned int sot_load_addr);
            static void TxRxPipeAlignmentLogDump(bool align_rx, int board_index, int exec_counter, bool done, bool two_ui_slip_mode = false);
            static void TxRxPipeAlignmentUserBackup();                         // Backup the user setting
            static void TxRxPipeAlignmentUserRestore(bool exception = false);  // Restore the user setting

            static void RxPipeAlignmentSetup();
            static void RxPipeAlignmentSetTxT0Offset();
            static void RxPipeAlignmentSearch(bool TwoUISlipMode);
            static void RxPipeAlignmentRestoreSetup();

            static void TxPipeAlignmentSetup();
            static void TxPipeAlignmentSetTxT0Offset();
            static void TxPipeAlignmentSearch();
            static void TxPipeAlignmentRestore(bool restore_due_to_exception = false);
            static void TxRxInitialize(const Core::Resource &res, bool &newPort);

            static void TxRxPipeAlignment();
            // methods used to detect and correct the 4UI slip
            static void TxSearchPhaseDelay(Core::HWContext &hwc, std::map<int, TxSearchPhaseResult> &SearcResults);
            static void TxEstablishBaselinePhaseSettings();
            static void TxCorrect4UISlip(bool save_restore_hold_mode = true);   // Method to correct 4UI transmit slip
            static void RxCorrect2UISlip();                                     // Method to correct 2UI receive slip

        public:
            RsrcAllocManager ();
            ~RsrcAllocManager ();

            // singleton access
            static RsrcAllocManager * Instance ();
            // return the number of ResourceAllocators
            int GetNumResourceAllocators() const; 
            // remove a resource allocator by id
            void RemoveResourceAllocator(unsigned int id);
            // create as needed. Id is Pattern Namespace id.
            NSResourceAllocator * GetResourceAllocator (unsigned int id, bool create = false);

            // external services
            void UpdatePgidToSignalId();
            const std::vector<int> &GetPgidToSignalIdVector() const;
            // Resolution based on Master Clock
            static long double GetPeriodLSB()           { return PeriodLSB; }
            static long double GetHalfPeriodLSB()       { return HalfPeriodLSB; }
            static long double GetPeriodMulti()         { return PeriodMulti; }

            static long double GetMarkerLSB()           { return MarkerLSB; }
            static long double GetHalfMarkerLSB()       { return HalfMarkerLSB; }
            static long double GetMarkerMulti()         { return MarkerMulti; }

            static long double GetMinPeriod()           { return MinPeriod; }
            static long double GetMaxPeriod()           { return MaxPeriod; }
            static long double GetMinMarker()           { return MinMarker; }
            static long double GetMaxMarker()           { return MaxMarker; }
            static void UpdateMasterClock(const long double &ratio);
            // Execution callback for executing timing on GX
            static void ExecMPTiming(int param, const utl_IPinML &pins, const UTL::FloatM &value);
            // Stored State event handler
            static bool ProcessSSEvent(int task, unsigned int ssid);
            // Period handlers
            static void ExecOverallPeriod (const Core::Resource &res, const UTL::FloatM &value);
            static void ExecPeriod        (const Core::Resource &res, const UTL::FloatM &value);
            static void ExecMarkerTiming  (Core::Register &reg, const Core::Resource &res, unsigned int marker_reg, const FloatM &value);
            static void ExecMarkerPhase   (Core::Register &reg, const Core::Resource &res, const FloatM &value);
            static void ExecMoonAlign     (Core::HWContext &hwc, Core::Register &reg, const Core::Resource &res, const UTL::FloatM &value);
                // Entry into Moon alignment stages
            static int DoAlignment(int stage, int moon_period);
                // Method to notify a change in Tx timing
            static void SetTxMarkerChangeFlag();
                // Method to notify a change in Rx timing
            static void SetRxMarkerChangeFlag();
                // Method to trigger the UI correct code; callers have to call the SetTx/RxMarkerChangeFlag methods first
            static void CorrectUISlip();
                // Get resource from segment Uid
            static const Core::Resource &GetResourceForUid(int uid);
		// Get the operation mode for this program
            static OperationMode GetOperationMode();
		// Mode sensitive period parameter check
            static bool ValidPeriodForMode(const UTL::FloatM &per, bool show_error = true);
		// Write operation mode to hardware
            static void ProgramOperationMode();
                // Get period information for board - will return 0.0 if uid is not registered
            static double GetPeriodValue(int uid);
        };
    } // MP namespace
} // LTXC namespace
