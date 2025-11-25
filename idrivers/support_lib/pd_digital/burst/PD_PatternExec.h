#pragma once
// *****************************************************************************
// PD_PatternExec.h
// *****************************************************************************

#include "PinSupport.h"
#include "UTLBurstSupport.h"
#include "testerbus/hwaccess/Register.h"

#define CACHE_BLOCK_SIZE 128 // TODO
typedef std::vector<LTXC::Core::HwStatus::ItemPtr> HwStatusItems;

class PD_PatternExec;
class PD_PatternLV;
class PD_ModiStreamBuffer;

// ------------------------------------------------------------------------------------------------
//                                      Class PD_ParallelSegmentTable
// The PD_ParallelSegmentTable class and its subordinate ParallelPatSegment class will manage, build,
// and store a PVSOT into pattern SDRAM.  An instance of this will be held by each instance of SliceSetup
// within an instance of PD_PatternExec.
// ------------------------------------------------------------------------------------------------

// One instance per PD_PatternExec::BurstSetup::SliceSetup
class PD_ParallelSegmentTable {
public:
    PD_ParallelSegmentTable() : _tablePatMemId(-1), _tableLoadAddr(0), _tableLoadSize(0) {}

    ~PD_ParallelSegmentTable();

    // Add segment table entry.  Max number of entries is 128.  Returns false with no action
    // if table is full.
    bool addSegment(unsigned int startAddr, unsigned int stopAddr, unsigned int repeatCnt,
                    bool histCapture, bool dataCapture, bool ignoreFail, bool lastSegment);

    // load table into pattern DRAM memory (build memory image and load)
    bool loadToDRAM(const  utl_IPinML& pins, const LTXC::Core::Resource &resources, bool loadFromTop); // VMEM_DAT, VMEM_PAGE

    // set table cache load pointers; may throw exception TODO revisit with Tim
    void setCacheLoadPtrs(LTXC::Core::Register &reg) const;  // PVSOT_PRE, PVSOT_LEN

    // dump member data
    void debugDump(FILE *fp, int indent) const;

    void setTablePatMemId(const int tablePatMemId) { _tablePatMemId = tablePatMemId; }
    int getTablePatMemId() { return _tablePatMemId; }

private:
    // no copies or assignments
    PD_ParallelSegmentTable(const PD_ParallelSegmentTable&);            // copy constructor
    PD_ParallelSegmentTable& operator=(const PD_ParallelSegmentTable&); // assignment operator

    // Parallel vector segment table entry.  Containing class can access member data directly.
    class ParallelPatSegment {
    public:

        ParallelPatSegment(unsigned int startAddr, unsigned int stopAddr, unsigned int repeatCnt,
                          bool histCapture, bool dataCapture, bool ignoreFail, bool lastSegment) :
                          _startAddr(startAddr), _stopAddr(stopAddr), _repeatCnt(repeatCnt),
                          _histCapture(histCapture), _dataCapture(dataCapture), _ignoreFail(ignoreFail),
                          _lastSegment(lastSegment) {}

        ~ParallelPatSegment() {}

        unsigned int _startAddr;   // start vector address
        unsigned int _stopAddr;    // stop vector address 
        unsigned int _repeatCnt;   // segment repeat count - no SW support
        bool         _dataCapture; // data capture enabled TODO no plan to support as POR
        bool         _histCapture; // history capture enabled
        bool         _ignoreFail;  // ignore fail enabled
        bool         _lastSegment; // true on last segment
    };

    std::vector<ParallelPatSegment *> _table;
    int _tablePatMemId; // assigned by Pat Mem allocator
    unsigned int _tableLoadAddr; // load address in pattern memory
    unsigned int _tableLoadSize;
};

// ------------------------------------------------------------------------------------------------
//                                      Class PD_JmpJsrTable
// The PD_JmpJsrTable class will manage the setup of Jump and JSR microinstructions within a burst.  
// An instance of this may be held by each instance of SliceSetup within an instance of PD_PatternExec.
// ------------------------------------------------------------------------------------------------

// One instance  of PD_JmpJsrTable per PD_PatternExec::BurstSetup::SliceSetup
// TODO discuss with Tim if jump caches are needed

struct JmpJsrRecord {
    int fromPatLoadAddr;
    int fromSrcOffset;
    int toPatAddr;
    unsigned int subrLen;
    unsigned int opCode;
    JmpJsrRecord(int frAddr, int frOff, int toAddr, unsigned int len, unsigned int opcode)
        : fromPatLoadAddr(frAddr), fromSrcOffset(frOff), toPatAddr(toAddr), subrLen(len), opCode(opcode) {}
};

struct MyPDJmpJsrStruct
{        
    int labelAddr;
    JmpJsrRecord _jmpJsrRec;
    MyPDJmpJsrStruct( int addr, JmpJsrRecord &dat) : labelAddr(addr),  _jmpJsrRec(dat) {}
};

struct less_than_key
{
    inline bool operator() (const MyPDJmpJsrStruct& struct1, const MyPDJmpJsrStruct& struct2)
    {
        return (struct1.labelAddr < struct2.labelAddr);
    }
};


class PD_JmpJsrTable {
public:
    PD_JmpJsrTable();

    ~PD_JmpJsrTable();    

    // clear table
    void clear();

    // Add table entry.  Max number of entries is 36.  Returns false with no action if table full.
    // Add an entry to _jmpToTable and the index used in the _jmpToTable to the _jmpFromData.
    bool add(unsigned int jmpFromPatStartHWAddr, unsigned int jmpFromLabelOffset, unsigned int jmpToAddr, unsigned int subrLen, unsigned int opCode);
    // set cache load pointers; may throw exception
    void setCacheLoadPtrs(LTXC::Core::HWContext &hwc) const;
    void setCacheLoadPtrs(LTXC::Core::Register &reg) const;
    void buildModiStream();
    // Insert jump table index into "jmpFromAddr" parallel vector locations.  There's no need to
    // remember/restore the previous vector index field values since they will be updated as part
    // of setting up for each burst in which they participate.  May throw an exception.
    void setVectorJmpIndexes(LTXC::Core::Register &reg) ;
    
    // return the cache index for the matching addr                                        
    bool getCacheIndex(unsigned int toUserVecAddr, unsigned int subrLen, bool *isShort, unsigned int *index, unsigned int *offset);

    // dump member data
    void debugDump(FILE *fp, int indent) const;
    // info used to program in SEQUENCER
    typedef std::pair<unsigned int /*jmpToCacheAddr*/, unsigned int /*jmpToCacheIndex*/> JmpAddrIndexCachePair;
    typedef std::vector<JmpAddrIndexCachePair> JmpAddrIndexCacheVec;
    // info used to program in VMEM
    class JmpJsrFromData {
    public:
        JmpJsrFromData(unsigned int fromPatStartHWVecAddr, unsigned int userVecOffset, unsigned int cacheIndex, unsigned int opcode, unsigned int offset, bool isShort):
            _jmpFromPatStartHWVecAddr(fromPatStartHWVecAddr), _jmpFromLabelOffset(userVecOffset), _jmpToCacheIndex(cacheIndex), _opCode(opcode), _jmpToCacheOffset(offset), _isShort(isShort) {}
        ~JmpJsrFromData() {}
        unsigned int _jmpFromPatStartHWVecAddr;
        unsigned int _jmpFromLabelOffset;
        unsigned int _jmpToCacheIndex;
        unsigned int _jmpToCacheOffset;
        unsigned int _opCode;
        bool         _isShort;
    };
    typedef std::vector<JmpJsrFromData  *> JmpJsrFromDataVec;
    typedef JmpAddrIndexCacheVec::iterator JmpAddrIndexCacheVecIter;

    // tables of jumpTo addresses, indexed by cache index (0-based)
    JmpAddrIndexCacheVec    _jmpToTable;
    // table of jmpFrom addess.  There may be multiple jumpFrom adress with
    // the same jumpTo target index
    JmpJsrFromDataVec       _jmpFromTable;
private:
    int lastUsedIndex;
    // no copies or assignments
    PD_JmpJsrTable(const PD_JmpJsrTable&);                  // copy constructor
    PD_JmpJsrTable& operator=(const PD_JmpJsrTable&);       // assignment operator
    PD_ModiStreamBuffer       *_modiVld;   
};

// ------------------------------------------------------------------------------------------------
//                                      Class PD_PatternExecMgr
// Singleton class that creates / delivers instances of PD_PatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

class PD_PatternExecMgr {
public:
    ~PD_PatternExecMgr();

    // Return pointer to singleton
    static PD_PatternExecMgr* getInstance();

    // Return a reference to an instance of PD_PatternExec for a burstId; create one if necessary
    PD_PatternExec& getPatternExec(unsigned int burstId);

    // Marks all the pattern execs dirty so ExecPrep with be done again. This is called after
    // an adapterboard change.
    void MarkExecsDirty();

private:
    PD_PatternExecMgr() {};
    static PD_PatternExecMgr* _instance;
    std::map<unsigned int, PD_PatternExec*> _patternExecs; // indexed by burstId
};

// ------------------------------------------------------------------------------------------------
//                                      Class PD_PatternExec
// One instance per uniquely named burst
// ------------------------------------------------------------------------------------------------

class PD_PatternExec {
public:
    PD_PatternExec(unsigned int burstId);

    ~PD_PatternExec();

    // Validate burst constraints
    // Probably empty
    bool Evaluate();

    // Build and load Segment Order Tables to pattern memory
    // Probably empty
    bool Allocate();

    // Create a BurstSetup for this burst (row-selection) if one doesn't exist.  Check the
    // PatternSetup PatternBurst transaction count and rebuild and reload segment order tables
    // and jump tables to DRAM and record their location.  Validate overall burst usage doesn't
    // exceed the maximum size for any table.
    bool ExecPrep();

    // Prepare registers to execute a burst, including address pointers to segment tables and
    // jump tables.  The burst is actually started later by sending a trigger from the global
    // digital driver.  Calls private setupForBurst() and setupForDatalog()
    bool Execute();

    // Write JSRI Label ID(s) to hardware.
    void SetJSRI();

    // Retrieve number of entries in _JmpJsrTable for this slice 
    unsigned int GetJmpJsrTableSizeForSlice(const UTLDigitalSlice &ds) const;

    // return the cache index for the matching addr in this digital slice ds                                          
    bool GetJmpJsrCacheIndex(const UTLDigitalSlice &ds, unsigned int toUserVecAddr, unsigned int subrLen, bool *isShort, unsigned int *index, unsigned int *offset, const std::string &label);

    // Dump member data and subordinate class member data
    void debugDump(FILE *fp, int indent) const;

    UTLBurstExecSupport &GetBurstExecSupport() { return _burstExecSupport; }
    
    // Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object.
    // Returns NULL if parameters are invalid
    static PD_PatternLV* getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport);       
       
    // Debug printout control flags.  They're static so they can be set within the totalview
    // debugger.  They should also be set if an appropriate environment variable is defined.
    static bool _debugPrint;
    static bool _captureAll;
    static bool _singleThread;
    static bool _stopOnFail;
    // Scatter Dma per segmentId
    std::map<int, LTXC::Core::DmaScatterBuffer *> _dmaScatter;
    void MarkDirty();
private:
    // no default constructor
    PD_PatternExec();

    // no copies or assignments
    PD_PatternExec(const PD_PatternExec&);            // copy constructor
    PD_PatternExec& operator=(const PD_PatternExec&); // assignment operator
public:
    // One instance per DigitalSlice per BurstSetup
    class SliceSetup {
    public:
        SliceSetup() :  _useStopOnFail(false), _stopOnFail(false), _collectSize(0), // TODO collectSize, sharedSegment
                        _enableDlog16(false), _checkOverflow(false), _sharedSegment(false),
                        _useIgnoreCount(false), _ignoreCount(0), _useStopOnCount(false), _stopOnCount(0),
                        _KAPStartAddr(0), _KAPNumSeqInstrs(0) {}
        ~SliceSetup() {}

        // Extract runtime modifier setup for a given slice
        bool extractRuntimeSetup(const UTLBurstExecSupport& burstExecSupport, const UTLDigitalSlice& slice);

        // set associated resources (channels, well really board segments)
        void setResources(const LTXC::Core::Resource& segRsrcs)
            { _segResources = segRsrcs; }


        // Load a slice setup to the currently established resources for a single hardware segment (board).
        // This function is thread-safe and can be multi-threaded with one thread per hardware segment.
        bool loadSetup(LTXC::Core::HWContext& hwc, int segmentId);

        // find out if the slice has more sites in one segment then enableDlog16 feature
        void prepareDatalogSetup();
        bool isSharedSegment() { return _sharedSegment; }
        bool isEnableDlog16() { return _enableDlog16; }
        bool needCheckOverflow() { return _checkOverflow; }
        unsigned int getCollectDatalogSize() { return _collectSize; }
        
        void debugDump(FILE *fp, int indent) const;

        bool            _useStopOnFail;
        bool            _stopOnFail;
        int             _collectSize;
        bool            _useIgnoreCount;
        int             _ignoreCount;
        bool            _useStopOnCount;
        int             _stopOnCount;
        unsigned int    _KAPStartAddr;
        unsigned int    _KAPNumSeqInstrs;
        utl_IPinML      _iPinML;

        // for datalog purposes
        bool            _enableDlog16;
        bool            _sharedSegment;
        bool            _checkOverflow;

        // DRAM-based tables
        PD_ParallelSegmentTable    _parallelSegmentTable;

        // non DRAM-based tables
        PD_JmpJsrTable             _jmpJsrTable;
        LTXC::Core::Resource       _segResources; // first tester channel of each segment spanned
    private:
        // no copies or assignments
        SliceSetup(const SliceSetup&);            // copy constructor
        SliceSetup& operator=(const SliceSetup&); // assignment operator
    };
    SliceSetup *getPDSliceSetup(int sliceIdx);
private:
    // One instance per single-row PatternBurst setup and one for the entire PatternBurst setup.
    // A single pattern from the PatternList will require just one of these.
    class BurstSetup {
    public:
        BurstSetup() : _allocateTransactionCount(-1), _execPrepTransactionCount(-1) {}
        ~BurstSetup() { deleteSliceSetups(); }

        // Delete all contained SliceSetups
        void deleteSliceSetups();

        // Get pointer to an existing SliceSetup given an index.  Returns NULL if entry is not found.
        SliceSetup* findSliceSetup(int idx) const;

        // Get pointer to a burstSetup given an index.  Creates an instance of SliceSetup if not found.
        SliceSetup* getSliceSetup(int idx);

        void debugDump(FILE *fp, int indent) const;

        int _allocateTransactionCount;
        int _execPrepTransactionCount;
        // prepare for DSP/RSP SOT setup 
        std::map<unsigned int /*sliceIdx*/, std::vector<unsigned int> /*segment list*/> sliceSegmentIDVectMap;
        std::vector<SliceSetup *> _sliceSetups; // indexed by sliceIdx

    private:
        // no copies or assignments
        BurstSetup(const BurstSetup&);            // copy constructor
        BurstSetup& operator=(const BurstSetup&); // assignment operator
    };
    void getStartStopAddr(const UTLDigitalSlice& digSlice, PD_PatternLV *patLV, int dataRatio, int row, unsigned int &startAddr, unsigned int &stopAddr);

    // Extract jump table targets for a burst.
    // If single row execution is specified, the table will be built for the currently selected row.  
    // Otherwise the jump table built will be for the entire burst.
    bool buildJmpJsrTable(BurstSetup& burst, int fromPatRow, int toPatRow);

    // Extract parallel segment order tables for a burst.  If single row execution is specified,
    // the tables will be built for the currently selected row.  Otherwise the tables will be for the entire burst.
    bool buildSegmentOrderTables(BurstSetup& burst, int fromPatRow, int toPatRow);

    // Load the burst setup parallel segment order tables to pattern memory.
    bool loadSegmentOrderTables(BurstSetup& burst);

    // Returns true, if digSlice is valid for the pattern burst (Note: Valid to use after Evaluate() call).
    bool validDigitalSlice(const UTLDigitalSlice& digSlice) const;

    // Get pointer to an existing burstSetup given an index.  Returns NULL if entry is not found.
    BurstSetup* findBurstSetup(int idx) const;

    // Get pointer to a burstSetup given an index.  Creates an instance of BurstSetup if not found.
    BurstSetup* getBurstSetup(int idx);

    // Setup for the entire burst is at index 0.  Row setups are at index = rowNum + 1.
    // Single-row setups are created on demand if a given row execution is requested.
    std::vector<BurstSetup *>  _burstSetups;

    unsigned int _burstId; // my burstId; used with BurstExecSupport
    int _lastSetupIdx;  // index of last BurstSetup executed; init to -1
    int _maxDataRatio; // TODO may be removed
    UTL::PinML _dspCaptPins; // TODO may be removed
    int _evaluateTransactionCount;
    int _allocateTransactionCount;
    std::vector<UTLDigitalSlice> _digSlices;

    // support objects
    UTLBurstExecSupport _burstExecSupport;
};

// ------------------------------------------------------------------------------------------------
//                                      Class PD_HistoryRam
// ------------------------------------------------------------------------------------------------

class PD_HistoryRam
{
    public:
        PD_HistoryRam() {}
        ~PD_HistoryRam() {}
         #ifdef TO_REMOVE
        int firstReferencePatRow = -1;
        int fromPatRow = -1;
        int toPatRow = -1;
#endif

        void retrieveHistRamCaptureData(const UTL::PinML& slicePins, unsigned int startAddr, unsigned int maxCycles);
        unsigned int getNumHistRamCapturedCycles(UTL::SITE site, std::vector<unsigned int> &cycleVec) const;
        bool getNextHistRamFailCycleData(unsigned int cycleNum, unsigned int& vectorAddr, LTXC::Core::Resource& failingRsrcs);
        void debugDump(FILE *fp, int indent) const;
    private:

        typedef std::map<unsigned int, LTXC::Core::Resource>            FailingResources;  // indexed by cycleNum
        // FailingVectors[cycleNum][mspgNum/* 1 to 8 */ or 0 for PVPG] = vectAddr
        typedef std::map<unsigned int /*cycle*/,int /*vectorAddr */>  FailingVectors;    // indexed by cycleNum

        FailingResources                _failingResourcesByCycle;
        FailingVectors                  _failingVectorsByCycle;
        LTXC::Core::Resource            _myResources;
};

// ------------------------------------------------------------------------------------------------
//                                      Class PD_FailCaptureData
// ------------------------------------------------------------------------------------------------

class PD_FailCaptureData
{
    public:
        PD_FailCaptureData() {};
        ~PD_FailCaptureData() {}
         
        void retrieveFailCaptureData(const UTL::PinML& slicePins, unsigned int startAddr, unsigned int maxCycles);
        unsigned int getNumFailCaptureCycles(UTL::SITE site, std::vector<unsigned int> &cycleVec) const;
        bool getNextFailCaptureCycleData(unsigned int cycleNum, LTXC::Core::Resource& failingRsrcs);
        void debugDump(FILE *fp, int indent) const;

        // get the cycle number of the last fail captured.
        unsigned int getLastFailCycle();

        // return number of fails captured independent of site
        unsigned int getNumFailCycles();

    private:

        typedef std::map<unsigned int, LTXC::Core::Resource>            FailingResources;  // indexed by cycleNum

        FailingResources                _failingResourcesByCycle;
        LTXC::Core::Resource            _myResources;
};
// ------------------------------------------------------------------------------------------------
// Class PD_SiteBool
// ------------------------------------------------------------------------------------------------
class PD_SiteBool
{
private:
    bool m_hwms;                      // indicates whether we are in HWMS or NOT
    bool m_bool;                      // member to use when NOT in HWMS
    LTXC::Cosmos::BitMask m_bitmask;  // member to use when     in HWMS

    friend std::ostream &operator<<(std::ostream&, const PD_SiteBool&);

public:
    PD_SiteBool();
    ~PD_SiteBool();
    PD_SiteBool(const PD_SiteBool&);
    PD_SiteBool& operator=(const PD_SiteBool&);
    PD_SiteBool& operator=(const bool&);

    void SetHWMS(bool);
    bool GetHWMS() const;
    bool IsEqual(const bool&, int siteIndex=0) const;
    bool AnyEqual(const bool&) const;
    bool AllEqual(const bool&) const;
};
