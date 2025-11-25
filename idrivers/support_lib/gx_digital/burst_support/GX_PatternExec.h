#pragma once

#include <stdio.h>
#include <vector>
#include <map>
#include <utility>     
#include "PinSupport.h"
#include "UTLBurstSupport.h"
#include "testerbus/hwaccess/Register.h"

enum GX_SegmentType
{
    SCAN_SEGMENT,
    DSPL_SEGMENT,    
    DSPM_SEGMENT,
    DSPAR_SEGMENT,     
    MSPG_SEGMENT,  
};

//#define MAX_JMP_TABLE_SIZE      32   // total 36 target caches from block 28 through 63 but for safety 32 cache will be allowed
#define CACHE_BLOCK_SIZE       128
typedef std::vector<LTXC::Core::HwStatus::ItemPtr> HwStatusItems;

class GX_PatternExec;
class GX_PatternLV;
class ModiStreamBuffer;

// ------------------------------------------------------------------------------------------------
//                                      Class GX_ParallelSegmentTable
// The GX_ParallelSegmentTable class and its subordinate ParallelPatSegment class will manage, build,
// and store a PVSOT into pattern SDRAM.  An instance of this will be held by each instance of SliceSetup
// within an instance of GX_PatternExec.
// ------------------------------------------------------------------------------------------------

// One instance per GX_PatternExec::BurstSetup::SliceSetup
class GX_ParallelSegmentTable {
public:
    GX_ParallelSegmentTable() : _tablePatMemId(-1), _tableLoadAddr(0), _tableLoadSize(0) {}

    ~GX_ParallelSegmentTable();

    // Add segment table entry.  Max number of entries is 128.  Returns false with no action
    // if table is full.
    bool addSegment(unsigned int startAddr, unsigned int stopAddr, unsigned int repeatCnt,
                      bool histCapture, bool dataCapture, bool ignoreFail, bool lastSegment);

    // load table into pattern DRAM memory (build memory image and load)
    bool loadToDRAM(const  utl_IPinML& pins, const LTXC::Core::Resource &resources, bool loadFromTop);   // VMEM_DAT, VMEM_PAGE

    // set table cache load pointers; may throw exception
    void setCacheLoadPtrs(LTXC::Core::HWContext &hwc) const;   // PVSOT_PRE, PVSOT_LEN
    void setCacheLoadPtrs(LTXC::Core::Register &reg) const;    // PVSOT_PRE, PVSOT_LEN

    // dump member data
    void debugDump(FILE *fp, int indent) const;

    void setTablePatMemId( const int tablePatMemId) { _tablePatMemId = tablePatMemId; }
    int getTablePatMemId() { return _tablePatMemId; }

private:
    // no copies or assignments
    GX_ParallelSegmentTable(const GX_ParallelSegmentTable&);                  // copy constructor
    GX_ParallelSegmentTable& operator=(const GX_ParallelSegmentTable&);       // assignment operator

    // Parallel vector segment table entry.  Containing class can access member data directly.
    class ParallelPatSegment {
    public:

        ParallelPatSegment(unsigned int startAddr, unsigned int stopAddr, unsigned int repeatCnt,
                          bool histCapture, bool dataCapture, bool ignoreFail, bool lastSegment) :
                          _startAddr(startAddr), _stopAddr(stopAddr), _repeatCnt(repeatCnt),
                          _histCapture(histCapture), _dataCapture(dataCapture), _ignoreFail(ignoreFail),
                          _lastSegment(lastSegment) {}

        ~ParallelPatSegment() {}

        unsigned int    _startAddr;         // start vector address
        unsigned int    _stopAddr;          // stop vector address 
        unsigned int    _repeatCnt;         // segment repeat count - no SW support
        bool            _dataCapture;       // data capture enabled
        bool            _histCapture;       // history capture enabled
        bool            _ignoreFail;        // ignore fail enabled
        bool            _lastSegment;       // true on last segment
    };

    std::vector<ParallelPatSegment *>   _table;
    int                                 _tablePatMemId;         // assigned by Pat Mem allocator
    unsigned int                        _tableLoadAddr;         // load address in pattern memory
    unsigned int                        _tableLoadSize;
};

// ------------------------------------------------------------------------------------------------
//                                      Class GX_DspScanSegmentTable
// The GX_DspScanSegmentTable class and its subordinate DspScanPatSegment class will manage, build, 
// and store a DSPSOT into pattern SDRAM.  An instance of this may be held by each instance of 
// SliceSetup within an instance of GX_PatternExec.
// ------------------------------------------------------------------------------------------------

// One instance per GX_PatternExec::BurstSetup::SliceSetup
class GX_DspScanSegmentTable {
public:
    GX_DspScanSegmentTable() : _tablePatMemId(-1), _tableLoadAddr(0), _tableLoadSize(0) {}

    ~GX_DspScanSegmentTable();

    // Add segment table entry.  Max number of entries is 128.  Returns false with no action
    // if table is full.
    bool addSegment(GX_SegmentType segmentType, unsigned int startAddr, 
                    unsigned int numChannels, unsigned int patternOrLoopLength, 
                    unsigned int loopCnt, bool lastSegment);

    // load table into pattern DRAM memory (build memory image and load)
    bool loadToDRAM(const utl_IPinML& pins, const LTXC::Core::Resource &resource, bool loadFromTop);

    // set table cache load pointers; may throw exception
    void setCacheLoadPtrs(LTXC::Core::HWContext &hwc) const;
    void setCacheLoadPtrs(LTXC::Core::Register &reg) const;

    void setTablePatMemId( const int tablePatMemId) { _tablePatMemId = tablePatMemId; }
    int getTablePatMemId() { return _tablePatMemId; }

    // dump member data
    void debugDump(FILE *fp, int indent) const;

private:
    // no copies or assignments
    GX_DspScanSegmentTable(const GX_DspScanSegmentTable&);                  // copy constructor
    GX_DspScanSegmentTable& operator=(const GX_DspScanSegmentTable&);       // assignment operator

    // DSP/Scan segment table entry.  Containing class can access member data directly.
    class DspScanPatSegment {
    public:
        DspScanPatSegment(GX_SegmentType segType, unsigned int startAddr, unsigned int loopOrPatternLength,
                           unsigned int loopCount, unsigned int numChannels, bool lastSegment) :
                           _segmentType(segType), _startAddr(startAddr), _loopOrPatternLength(loopOrPatternLength), 
                           _loopCount(loopCount), _numChannels(numChannels), _lastSegment(lastSegment) {}

        ~DspScanPatSegment() {}
        GX_SegmentType   _segmentType;           // Scan, Dsp Send or MSDSP
        unsigned int     _startAddr;             // vector start address
        unsigned int     _loopOrPatternLength;   // number of scan vectors in segment or
                                                 // length of dsp pattern before looping back to startAddr
        unsigned int     _loopCount;             // number of times to loop for DSP, MSDSO, for scan it is 0
        unsigned int     _numChannels;           // number segment channels
        bool             _lastSegment;           // true on last segment
    };

    std::vector<DspScanPatSegment *>    _table;
    int                                 _tablePatMemId;         // assigned by Pat Mem allocator
    unsigned int                        _tableLoadAddr;         // load address in pattern memory
    unsigned int                        _tableLoadSize;
};

// ------------------------------------------------------------------------------------------------
//                                      Class GX_JmpJsrTable
// The GX_JmpJsrTable class will manage the setup of Jump and JSR microinstructions within a burst.  
// An instance of this may be held by each instance of SliceSetup within an instance of GX_PatternExec.
// ------------------------------------------------------------------------------------------------

// One instance  of GX_JmpJsrTable per GX_PatternExec::BurstSetup::SliceSetup

struct JmpJsrRecord {
    int fromPatLoadAddr;
    int fromSrcOffset;
    int toPatAddr;
    unsigned int subrLen;
    unsigned int opCode;
    JmpJsrRecord(int frAddr, int frOff, int toAddr, unsigned int len, unsigned int opcode)
        : fromPatLoadAddr(frAddr), fromSrcOffset(frOff), toPatAddr(toAddr), subrLen(len), opCode(opcode) {}
};

struct MyJmpJsrStruct
{        
    int labelAddr;
    JmpJsrRecord _jmpJsrRec;
    MyJmpJsrStruct( int addr, JmpJsrRecord &dat) : labelAddr(addr),  _jmpJsrRec(dat) {}
};

struct less_than_key
{
    inline bool operator() (const MyJmpJsrStruct& struct1, const MyJmpJsrStruct& struct2)
    {
        return (struct1.labelAddr < struct2.labelAddr);
    }
};


class GX_JmpJsrTable {
public:
    GX_JmpJsrTable();

    ~GX_JmpJsrTable();    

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
    void setVectorJmpIndexes(LTXC::Core::HWContext &hwc) ;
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
    GX_JmpJsrTable(const GX_JmpJsrTable&);                  // copy constructor
    GX_JmpJsrTable& operator=(const GX_JmpJsrTable&);       // assignment operator
    ModiStreamBuffer       *_modiVld;   
};


// ------------------------------------------------------------------------------------------------
//                                      Class GX_PatternExecMgr
// Singleton class that creates / delivers instances of GX_PatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

class GX_PatternExecMgr {
public:
    ~GX_PatternExecMgr();

    // Return pointer to singleton
    static GX_PatternExecMgr* getInstance();

    // Return a reference to an instance of GX_PatternExec for a burstId; create one if necessary
    GX_PatternExec& getPatternExec(unsigned int burstId);

    void updateNeedScanReloaded(bool flag )   { _needScanReloaded = flag; }
    bool needScanReloaded()                   { return _needScanReloaded; }  
private:
    GX_PatternExecMgr() : _needScanReloaded(false) {};
    static GX_PatternExecMgr* _instance;
    std::map<unsigned int, GX_PatternExec*>          _patternExecs;          // indexed by burstId
    bool _needScanReloaded;
};

// ------------------------------------------------------------------------------------------------
//                                      Class GX_PatternExec
// One instance per uniquely named burst
// ------------------------------------------------------------------------------------------------

class GX_PatternExec {
public:
    GX_PatternExec(unsigned int burstId);

    ~GX_PatternExec();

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
    bool hasMSPG()  { return _hasMSPG; }
    bool hasScan()  { return (_scanConfigId != -1); }
    
    // Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object.
    // Returns NULL if parameters are invalid
    static GX_PatternLV* getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport);       
       
    // Debug printout control flags.  They're static so they can be set within the totalview
    // debugger.  They should also be set if an appropriate environment variable is defined.
    static bool         _debugPrint;
    static bool         _captureAll;
    static bool         _singleThread;
    static bool         _stopOnFail;
    // Scatter Dma per segmentId
    std::map<int, LTXC::Core::DmaScatterBuffer *> _dmaScatter;
private:
    // no default constructor
    GX_PatternExec();

    // no copies or assignments
    GX_PatternExec(const GX_PatternExec&);                  // copy constructor
    GX_PatternExec& operator=(const GX_PatternExec&);       // assignment operator
public:
    // One instance per DigitalSlice per BurstSetup
    class SliceSetup {
    public:
        SliceSetup() :  _useStopOnFail(false), _stopOnFail(false), _collectSize(0),
                        _enableDlog16(false), _checkOverflow(false), _sharedSegment(false),
                        _useIgnoreCount(false), _ignoreCount(0), _useStopOnCount(false), _stopOnCount(0),
                        _KAPStartAddr(0), _KAPNumSeqInstrs(0), _MSPGStartAddr(0), _MSPGPatternLength(0) {}
        ~SliceSetup() {}

        // Extract runtime modifier setup for a given slice
        bool extractRuntimeSetup(const UTLBurstExecSupport& burstExecSupport, const UTLDigitalSlice& slice);

        // set associated resources (channels, well really board segments)
        void setResources(const LTXC::Core::Resource& segRsrcs)
            { _segResources = segRsrcs; }


        // Load a slice setup to the currently established resources for a single hardware segment (board).
        // This function is thread-safe and can be multi-threaded with one thread per hardware segment.
        bool loadSetup(LTXC::Core::HWContext& hwc, int segmentId, int scanConfigId);

        // find out if the slice has more sites in one segment then enableDlog16 feature
        void prepareDatalogSetup();
        bool isSharedSegment() { return _sharedSegment; }
        bool isEnableDlog16() { return _enableDlog16; }
        bool needCheckOverflow() { return _checkOverflow; }
        unsigned int getCollectDatalogSize()    { return _collectSize; }
        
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
        unsigned int    _MSPGStartAddr;
        unsigned int    _MSPGPatternLength;
        utl_IPinML      _iPinML;

        // for datalog purposes
        bool            _enableDlog16;
        bool            _sharedSegment;
        bool            _checkOverflow;

        // DRAM-based tables
        GX_ParallelSegmentTable    _parallelSegmentTable;
        GX_DspScanSegmentTable     _dspScanSegmentTable;
        // DN TODO: GX_RegSendSegmentTable     _regSendSegmentTable;

        // non DRAM-based tables
        GX_JmpJsrTable             _jmpJsrTable;
        LTXC::Core::Resource       _segResources;               // first tester channel of each segment spanned
    private:
        // no copies or assignments
        SliceSetup(const SliceSetup&);                  // copy constructor
        SliceSetup& operator=(const SliceSetup&);       // assignment operator
    };
    SliceSetup *getGXSliceSetup(int sliceIdx);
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

        int                         _allocateTransactionCount;
        int                         _execPrepTransactionCount;
        // prepare for DSP/RSP SOT setup 
        std::map<unsigned int /*sliceIdx*/, std::vector<unsigned int> /*segment list*/> sliceSegmentIDVectMap;
        std::vector<SliceSetup *>   _sliceSetups;   // indexed by sliceIdx

    private:
        // no copies or assignments
        BurstSetup(const BurstSetup&);                  // copy constructor
        BurstSetup& operator=(const BurstSetup&);       // assignment operator
    };
    void getStartStopAddr(const UTLDigitalSlice& digSlice, GX_PatternLV *patLV, int dataRatio, int row, unsigned int &startAddr, unsigned int &stopAddr);

    // Extract jump table targets for a burst; also while in the loop check for MSPG pattern data too.
    // If single row execution is specified, the table will be built for the currently selected row.  
    // Otherwise the jump table built will be for the entire burst.
    // Also validate MSPG and build MSPG info:
    //  1. No MSPG pattern existed in Pattern Burst, or marked as execution as Start or End pattern
    //  2. MSPG pattern can only run indirect
    //  3. Length of MSPG pattern has to be < 1K
    //  4. only one indirect MSPG pattern can be used per pattern burst
    bool buildJmpJsrTableAndMspgDat(BurstSetup& burst, int fromPatRow, int toPatRow);

    // Extract parallel and scan segment order tables for a burst.  If single row execution is specified,
    // the tables will be built for the currently selected row.  Otherwise the tables will be for the entire burst.
    bool buildSegmentOrderTables(BurstSetup& burst, int fromPatRow, int toPatRow);

    // Load the burst setup parallel and scan segment order tables to pattern memory.
    bool loadSegmentOrderTables(BurstSetup& burst);

    // Load the Dsp/Rsp SOT and DSPSOT_PTR, DSPSOT_LEN and RSPSOT_PTR and RSPSOT_LEN to hw
    bool loadDspRspSegmentOrderTables(BurstSetup& burst, int scanConfigId);

    // Returns true, if digSlice is valid for the pattern burst (Note: Valid to use after Evaluate() call).
    bool validDigitalSlice(const UTLDigitalSlice& digSlice) const;

    // Get pointer to an existing burstSetup given an index.  Returns NULL if entry is not found.
    BurstSetup* findBurstSetup(int idx) const;

    // Get pointer to a burstSetup given an index.  Creates an instance of BurstSetup if not found.
    BurstSetup* getBurstSetup(int idx);

    // Returns true if this burst has DSP control references of a given type: DSP Send,
    // DSP Capture, Register Send
    bool hasDspControlRefs(UTL_ReferenceType type) const;

    // Setup for the entire burst is at index 0.  Row setups are at index = rowNum + 1.
    // Single-row setups are created on demand if a given row execution is requested.
    std::vector<BurstSetup *>   _burstSetups;

    unsigned int                _burstId;       // my burstId; used with BurstExecSupport
    int                         _lastSetupIdx;  // index of last BurstSetup executed; init to -1
    int                         _scanConfigId;
    int                         _maxDataRatio;
    bool                        _hasDspCaptureRefs;
    bool                        _hasDspSendRefs;
    bool                        _hasRegSendRefs;  
    bool                        _hasMSPG;
    UTL::PinML                  _dspCaptPins;
    int                         _evaluateTransactionCount;
    int                         _allocateTransactionCount;
    std::vector<UTLDigitalSlice> _digSlices;

    // support objects
    GX_PatternLV *               _scanPatLVForScanConfigId;  // save to later display pattern name
    UTLBurstExecSupport          _burstExecSupport;
};

// ------------------------------------------------------------------------------------------------
//                                      Class GX_ScanSetup
// ------------------------------------------------------------------------------------------------

// Builds and loads the Scan configuration map to hardware
class GX_ScanSetup {
public:
    GX_ScanSetup(const UTL::PinML& scanPins);
    ~GX_ScanSetup();

    // Adds a new GX_ScanSetup to the list of those managed and returns its setupId.
    // Called by the GX_BurstLoader to register a scan setup. If an existing ScanSetup
    // with the same scan pins is already being managed, the function returns the setupId
    // of the existing setup.
    static int submitScanSetup(const UTL::PinML& scanPins);
    static void clearScanSetups();

    // retrieves the GX_ScanSetup instance for a scan setupId
    static GX_ScanSetup* getScanSetup(unsigned int setupId);

    // Assigns a scan bus, scan chain, and scan bit for each scan pin.
    bool Resolve();

    // Clears the existing hardware scan config, assigns (resolves) the scan config for the scan
    // setup, and loads the new scan config into hardware.  Does nothing if the config has not
    // changed since last programmed.
    bool Execute();  // use by pattern loader
    bool Execute(LTXC::Core::HWContext& hwc, int segmentId); // used by pattern loadsetup

    const std::map<unsigned int, std::vector<unsigned int > > &getSegChanOffsetMap() const;
    unsigned int getDspcModeAssignment() const;
    unsigned int getMaxNumScanBusCount() const;
    unsigned int getDspgCount() const;
    unsigned int getDspcCount() const;
    void debugDump(FILE *fp, int indent) const;
    static std::vector<GX_ScanSetup *>          _activeScanSetup;       // indexed by the active section

private:
    GX_ScanSetup();                                     // No default constructor
    GX_ScanSetup(const GX_ScanSetup&);                  // No copy constructor
    GX_ScanSetup& operator=(const GX_ScanSetup&);       // No assignment operator

    void clearChannelConfig();
    void setActiveScanSetup(GX_ScanSetup* activeScanSetup);
   
    void getDspgChanAssignment(unsigned int scanBus, unsigned int *dspg, unsigned int *dspc, unsigned int *dspgCount, unsigned int *dspcMode) const;

    struct GX_ScanChannelSetup {
        GX_ScanChannelSetup(const LTXC::Core::Resource& rsrc, unsigned int scanId, unsigned int segId, unsigned int scanBus) :
            _rsrc(rsrc), _scanId(scanId), _segId(segId), _scanBus(scanBus) {}

        LTXC::Core::Resource            _rsrc;
        unsigned int                    _scanId;
        unsigned int                    _segId;
        unsigned int                    _scanBus;
    };

    struct SegmentDSPConfig {
        SegmentDSPConfig(unsigned int dspgCount, unsigned int dspcMode) : dspgCount(dspgCount), dspcMode(dspcMode) {}
        unsigned int dspgCount;
        unsigned int dspcMode;
    };

    bool                                        _dirty;                 // if true, needs Resolve
    UTL::PinML                                  _scanPins;
    std::vector<GX_ScanChannelSetup *>          _channelConfig;         // assigned scanId/scanBus/channel mapping
    std::map<unsigned int, std::vector<unsigned int > > _uniquePgidMap; // indexed by boardId. This map can be used to get
                                                                        // sequence of scan ID whose scan data
                                                                        // is stored in the pattern memory. The Scan Id (same as pgid)
                                                                        // order is used as offset into memory from the
                                                                        // first stored scan channel in scan vector page.
    unsigned int _maxNumScanBusCount;          // largest DSPC channel count across all segments

};


// ------------------------------------------------------------------------------------------------
//                                      Class GX_HistRamCaptureData
// ------------------------------------------------------------------------------------------------

class GX_HistRamCaptureData
{
    public:
        GX_HistRamCaptureData(bool hasMSPG, bool hasScan) : _hasMSPG(hasMSPG), _hasScan(hasScan) { }
        ~GX_HistRamCaptureData() {}
         
        void retrieveHistRamCaptureData(const UTL::PinML& slicePins, unsigned int startAddr, unsigned int maxCycles);
        unsigned int getNumHistRamCapturedCycles(UTL::SITE site, std::vector<unsigned int> &cycleVec) const;
        bool getNextHistRamFailCycleData(unsigned int cycleNum,  int mspg, bool &isMspgSource, unsigned int &scanCount, unsigned int& vectorAddr, LTXC::Core::Resource& failingRsrcs);
        void debugDump(FILE *fp, int indent) const;
    private:

        typedef std::map<unsigned int, LTXC::Core::Resource>            FailingResources;  // indexed by cycleNum
        // FailingVectors[cycleNum][mspgNum/* 1 to 8 */ or 0 for PVPG] = vectAddr
        typedef std::map<std::pair<unsigned int /*cycle*/, int /*mspg or dspg*/>,int /*vectorAddr */>  FailingVectors;    // indexed by cycleNum, mspgNum or dspgNum

        typedef std::map<unsigned int, bool>                             FailingMspg;      // index by cycleNum
        typedef std::map<unsigned int, unsigned int>                     FailingScan;      // index by cycleNum
        FailingResources                _failingResourcesByCycle;
        FailingVectors                  _failingVectorsByCycle;
        FailingVectors                  _failingScanCountByCycle;
        FailingMspg                     _isFailingMspgByCycle;
        LTXC::Core::Resource            _myResources;
        bool                            _hasMSPG;
        bool                            _hasScan;
};


// ------------------------------------------------------------------------------------------------
//                                      Class GX_FailCaptureData
// ------------------------------------------------------------------------------------------------

class GX_FailCaptureData
{
    public:
        GX_FailCaptureData() {};
        ~GX_FailCaptureData() {}
         
        void retrieveFailCaptureData(const UTL::PinML& slicePins, unsigned int startAddr, unsigned int maxCycles);
        unsigned int getNumFailCaptureCycles(UTL::SITE site, std::vector<unsigned int> &cycleVec) const;
        bool getNextFailCaptureCycleData(unsigned int cycleNum, LTXC::Core::Resource& failingRsrcs);
        void debugDump(FILE *fp, int indent) const;

    private:

        typedef std::map<unsigned int, LTXC::Core::Resource>            FailingResources;  // indexed by cycleNum

        FailingResources                _failingResourcesByCycle;
        LTXC::Core::Resource            _myResources;
};

// ------------------------------------------------------------------------------------------------
// Class GX_SiteBool
// ------------------------------------------------------------------------------------------------
class GX_SiteBool
{
private:
    bool m_hwms;                      // indicates whether we are in HWMS or NOT
    bool m_bool;                      // member to use when NOT in HWMS
    LTXC::Cosmos::BitMask m_bitmask;  // member to use when     in HWMS

    friend std::ostream &operator<<(std::ostream&, const GX_SiteBool&);

public:
    GX_SiteBool();
    ~GX_SiteBool();
    GX_SiteBool(const GX_SiteBool&);
    GX_SiteBool& operator=(const GX_SiteBool&);
    GX_SiteBool& operator=(const bool&);

    void SetHWMS(bool);
    bool GetHWMS() const;
    bool IsEqual(const bool&, int siteIndex=0) const;
    bool AnyEqual(const bool&) const;
    bool AllEqual(const bool&) const;
};

// ---------------------------------------------------------------------------
