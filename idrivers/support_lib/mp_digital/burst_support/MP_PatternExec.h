#pragma once

#include <stdio.h>
#include <vector>
#include <map>
#include "PinSupport.h"
#include "UTLPatternSupport.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "UTLBurstSupport.h"
#include "include/user/UnisonObjects.h"
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/hwaccess/Register.h"
#include "cosmlib/string_util/PooledString.h"

class MP_PatternExec;
class MP_PatternLV;

// FIXME remove this after it is added to WFCompilerSupport
enum MP_WFCellType { MP_OUTPUTCELL, MP_MASKCELL, MP_INPUTCELL, MP_BIDIRECTCELL, MP_UNDEFINED };

// ------------------------------------------------------------------------------------------------
//                                      Class MP_ParallelSegmentTable
// ------------------------------------------------------------------------------------------------

// One instance per MP_PatternExec::BurstSetup::SliceSetup
class MP_ParallelSegmentTable {
public:
    MP_ParallelSegmentTable() : _tablePatMemId(-1), _tableLoadAddr(0), _tableNumEntries(0) {}

    ~MP_ParallelSegmentTable();

    // Add segment table entry.  Max number of entries is 128.  Returns false with no action
    // if table is full.
    bool addSegment(unsigned int startPageAddr, unsigned int startPageOffset,
                    unsigned int stopPageAddr, unsigned int stopPageOffset,
                    unsigned int jumpCacheOffset, unsigned int repeatCnt,
                    bool ignoreFail, bool subRate, bool lastSegment);

    // load table into pattern DRAM memory (build memory image and load)
    bool loadToDRAM(const std::vector<unsigned int>& boardIds, const LTXC::Core::Resource& resources, bool loadFromTop);

    // set table cache load pointers; may throw exception
    void setCacheLoadPtrs(LTXC::Core::Register& reg) const;

    // dump member data
    void debugDump(FILE *fp, int indent) const;

private:
    // no copies or assignments
    MP_ParallelSegmentTable(const MP_ParallelSegmentTable&);                  // copy constructor
    MP_ParallelSegmentTable& operator=(const MP_ParallelSegmentTable&);       // assignment operator

    // Parallel vector segment table entry.  Containing class can access member data directly.
    class ParallelPatSegment {
    public:

        ParallelPatSegment(unsigned int startPageAddr, unsigned int startPageOffset,
                           unsigned int stopPageAddr, unsigned int stopPageOffset,
                           unsigned int jumpCacheOffset, unsigned int repeatCnt,
                           bool ignoreFail, bool subRate, bool lastSegment) :
                               _startPageAddr(startPageAddr), _startPageOffset(startPageOffset),
                               _stopPageAddr(stopPageAddr), _stopPageOffset(stopPageOffset),
                               _jumpCacheOffset(jumpCacheOffset), _repeatCnt(repeatCnt),
                               _ignoreFail(ignoreFail), _subRate(subRate), _lastSegment(lastSegment) {}

        ~ParallelPatSegment() {}

        unsigned int    _startPageAddr;     // segment start page address
        unsigned int    _startPageOffset;   // segment start page offset
        unsigned int    _stopPageAddr;      // segment stop page address
        unsigned int    _stopPageOffset;    // segment stop page offset
        unsigned int    _jumpCacheOffset;   // segment jump cache offset
        unsigned int    _repeatCnt;         // segment repeat count - no SW support
        bool            _ignoreFail;        // ignore fail enabled
        bool            _subRate;           // replication / decimation enabled
        bool            _lastSegment;       // true on last segment
    };

    std::vector<ParallelPatSegment *>   _table;
    int                                 _tablePatMemId;         // assigned by Pat Mem allocator
    unsigned int                        _tableLoadAddr;         // load address in pattern memory
    unsigned int                        _tableNumEntries;
};

// ------------------------------------------------------------------------------------------------
//                                      Class MP_ScanSegmentTable
// ------------------------------------------------------------------------------------------------

// One instance per MP_PatternExec::BurstSetup::SliceSetup
class MP_ScanSegmentTable {
public:
    MP_ScanSegmentTable() : _tablePatMemId(-1), _tableLoadAddr(0), _tableNumEntries(0), _tableNch(0) {}

    ~MP_ScanSegmentTable();

    // Add segment table entry.  Max number of entries is 128.  Returns false with no action
    // if table is full.
    bool addSegment(unsigned int startAddr, unsigned int maxNumScanPins,
                    unsigned int totalChainLength, bool lastSegment);

    // load table into pattern DRAM memory (build memory image and load)
    bool loadToDRAM(const std::vector<unsigned int>& boardIds, const LTXC::Core::Resource& resources, bool loadFromTop);

    // set table cache load pointers; may throw exception
    void setCacheLoadPtrs(LTXC::Core::Register& reg) const;

    // dump member data
    void debugDump(FILE *fp, int indent) const;

private:
    // no copies or assignments
    MP_ScanSegmentTable(const MP_ScanSegmentTable&);                  // copy constructor
    MP_ScanSegmentTable& operator=(const MP_ScanSegmentTable&);       // assignment operator

    // Scan segment table entry.  Containing class can access member data directly.
    class ScanPatSegment {
    public:

        ScanPatSegment(unsigned int startAddr, unsigned int maxNumScanPins,
                       unsigned int totalChainLength, bool lastSegment) :
                           _startAddr(startAddr), _maxNumScanPins(maxNumScanPins),
                           _totalChainLength(totalChainLength), _lastSegment(lastSegment) {}

        ~ScanPatSegment() {}

        unsigned int    _startAddr;         // segment start address
        unsigned int    _maxNumScanPins;    // max number of scan pins bumped up to 1,2,4,8,16,32, or 64
        unsigned int    _totalChainLength;  // total chain length
        bool            _lastSegment;       // true on last segment
    };

    std::vector<ScanPatSegment *>       _table;
    int                                 _tablePatMemId;         // assigned by Pat Mem allocator
    unsigned int                        _tableLoadAddr;         // load address in pattern memory
    unsigned int                        _tableNumEntries;
    unsigned int                        _tableNch;
};

// ------------------------------------------------------------------------------------------------
//                                      Class MP_JmpTable
// ------------------------------------------------------------------------------------------------

// One instance per MP_PatternExec::BurstSetup::SliceSetup
class MP_JmpTable {
public:
    MP_JmpTable() {}

    ~MP_JmpTable() {}

    // Add table entry.  Max number of entries is 12.  Returns false with no action if table full.
    bool add(unsigned int jmpFromAddr, unsigned int jmpToPageAddr, unsigned int jmpToPageOffset);

    // set cache load pointers; may throw exception
    void setCacheLoadPtrs(LTXC::Core::Register& reg) const;

    // Insert jump table index into "jmpFromAddr" parallel vector locations.  There's no need to
    // remember/restore the previous vector index field values since they will be updated as part
    // of setting up for each burst in which they participate.  May throw an exception.
    void setVectorJmpIndexes(LTXC::Core::Register& reg) const;

    unsigned int getSize() const;

    // dump member data
    void debugDump(FILE *fp, int indent) const;

private:
    // no copies or assignments
    MP_JmpTable(const MP_JmpTable&);                  // copy constructor
    MP_JmpTable& operator=(const MP_JmpTable&);       // assignment operator

    typedef std::pair<unsigned int /* jmpToPageAddr */, unsigned int /* jmpToPageOffset */>     JmpToAddrOffset;
    typedef std::vector<unsigned int /* jmpFromAddr */>                                         JmpFromAddrList;
    typedef std::map<JmpToAddrOffset, JmpFromAddrList>                                          JmpTargetToSrcMap;

    JmpTargetToSrcMap           _jmpTargetToSrcMap;
};

// ------------------------------------------------------------------------------------------------
//                                      Class MP_PatternExecMgr
// ------------------------------------------------------------------------------------------------

// Singleton class that creates / delivers instances of MP_PatternExec for a given burstId
class MP_PatternExecMgr {
public:
    ~MP_PatternExecMgr();       // keep public so unit tests can exercise destructors on exit

    // Return pointer to singleton
    static MP_PatternExecMgr* getInstance();

    // Return a reference to an instance of MP_PatternExec for a burstId; create one if necessary
    MP_PatternExec& getPatternExec(unsigned int burstId);

private:
    MP_PatternExecMgr() {}

    static MP_PatternExecMgr* _instance;

    std::map<unsigned int, MP_PatternExec*>          _patternExecs;          // indexed by burstId
};

// ------------------------------------------------------------------------------------------------
//                                      Class MP_PatternExec
// ------------------------------------------------------------------------------------------------

// One instance per uniquely named burst
class MP_PatternExec {
public:
    MP_PatternExec(unsigned int burstId);

    ~MP_PatternExec();

    // Validate burst constraints
    bool Evaluate();

    // Nothing to do.  Segment order table memory is allocated just before loading it in ExecPrep().
    bool Allocate();

    // Create a BurstSetup for this burst (or single row execution) if the PatternBurst transaction count
    // has changed since the last time this method was called on the selected BurstSetup object.  Also
    // rebuilds and reloads segment order tables to pattern memory.  Validates that overall burst usage
    // doesn't exceed the maximum size for any table.
    bool ExecPrep();

    // Prepare registers to execute a burst, including address pointers to segment tables and loading of
    // jump tables.  The burst is actually started later by sending a trigger from the global digital driver.
    bool Execute();

    // Dump member data and subordinate class member data
    void debugDump(FILE *fp, int indent) const;

    int getMaxDataRatio() const         { return _maxDataRatio; }

    // Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object.
    // Returns NULL if parameters are invalid
    static MP_PatternLV* getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport);

    unsigned int GetJmpTableSizeForSlice(const UTLDigitalSlice& slice);

    // Access to OperationMode variables
    static unsigned int getSOTAddrModulo();

    // Debug printout control flags.  They're static so they can be set within the totalview
    // debugger.  They should also be set if an appropriate environment variable is defined.
    static bool         _debugPrint;
    static bool         _firstTime;

    // Will figure out the pattern memory variables based on OperationMode
    static void Configure();
private:
    // no default constructor
    MP_PatternExec();

    // no copies or assignments
    MP_PatternExec(const MP_PatternExec&);                  // copy constructor
    MP_PatternExec& operator=(const MP_PatternExec&);       // assignment operator

    // One instance per DigitalSlice per BurstSetup
    class SliceSetup {
    public:
        SliceSetup(MP_PatternExec& patternExec) :
            _useDatalog(false), _collectSize(0),
            _useIgnoreCount(false), _ignoreCount(0), _useStopOnCount(false), _stopOnCount(0),
            _KAPStartAddr(0), _KAPNumSeqInstr(0), _patternExec(patternExec) {}
        ~SliceSetup() {}

        // Extract runtime modifier setup for a given slice
        bool extractRuntimeSetup(const UTLBurstExecSupport& burstExecSupport, const UTLDigitalSlice& slice);

        // set associated resources (channels)
        void setResources(const LTXC::Core::Resource& rsrcs, const LTXC::Core::Resource& segRsrcs)
                { _resources = rsrcs; _segResources = segRsrcs; }

        // Load a slice setup to the currently established resources for a single hardware segment (board).
        // This function is thread-safe and can be multi-threaded with one thread per hardware segment.
        bool loadSetup(LTXC::Core::Register &reg) const;

        // Setup registers that apply to datalogging (data capture).  This will only be called if
        // datalogging is enabled by the user.  Datalog settings will depend upon the burst
        // modifieries, but not the BurstSetup.
        bool setupDatalogging(LTXC::Core::Register &reg) const;

        void debugDump(FILE *fp, int indent) const;

        bool            _useDatalog;
        int             _collectSize;
        bool            _useIgnoreCount;
        int             _ignoreCount;
        bool            _useStopOnCount;
        int             _stopOnCount;
        unsigned int    _KAPStartAddr;
        unsigned int    _KAPNumSeqInstr;

        std::vector<unsigned int>  _boardIds;

        // DRAM-based tables
        MP_ParallelSegmentTable    _parallelSegmentTable;
        MP_ScanSegmentTable        _scanSegmentTable;

        // non DRAM-based tables
        MP_JmpTable                _jmpTable;

        LTXC::Core::Resource       _resources;                  // associated tester channels
        LTXC::Core::Resource       _segResources;               // first tester channel of each segment spanned

    private:
        SliceSetup();                                   // no default constructor

        // no copies or assignments
        SliceSetup(const SliceSetup&);                  // copy constructor
        SliceSetup& operator=(const SliceSetup&);       // assignment operator

        MP_PatternExec&            _patternExec;        // parent PatternExec
    };

    // One instance per single-row PatternBurst setup and one for the entire PatternBurst setup.
    // A single pattern from the PatternList will require just one of these.
    class BurstSetup {
    public:
        BurstSetup(MP_PatternExec& patternExec) :
            _allocateTransactionCount(-1), _execPrepTransactionCount(-1), _patternExec(patternExec) {}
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

        std::vector<SliceSetup *>       _sliceSetups;   // indexed by sliceIdx

    private:
        BurstSetup();                                   // no default constructor

        // no copies or assignments
        BurstSetup(const BurstSetup&);                  // copy constructor
        BurstSetup& operator=(const BurstSetup&);       // assignment operator

        MP_PatternExec&            _patternExec;        // parent PatternExec
    };

    // Get pointer to an existing burstSetup given an index.  Returns NULL if entry is not found.
    BurstSetup* findBurstSetup(int idx) const;

    // Get pointer to a burstSetup given an index.  Creates an instance of BurstSetup if not found.
    BurstSetup* getBurstSetup(int idx);

    // Returns true if this burst has DSP control references of a given type: DSP Send,
    // DSP Capture, Register Send
    bool hasDspControlRefs(UTL_ReferenceType type) const;

    // Extract jump table targets for a burst.  If single row execution is specified, the table will be
    // built for the currently selected row.  Otherwise the jump table built will be for the entire burst.
    bool buildJumpTable(BurstSetup& burst, int fromPatRow, int toPatRow);

    // Extract parallel and scan segment order tables for a burst.  If single row execution is specified,
    // the tables will be built for the currently selected row.  Otherwise the tables will be for the entire burst.
    bool buildSegmentOrderTables(BurstSetup& burst, int fromPatRow, int toPatRow);

    // Load the burst setup parallel and scan segment order tables to pattern memory.
    bool loadSegmentOrderTables(BurstSetup& burst);

    // Returns true, if digSlice is valid for the pattern burst (Note: Valid to use after Evaluate() call).
    bool validDigitalSlice(const UTLDigitalSlice& digSlice) const;

    // Setup for the entire burst is at index 0.  Row setups are at index = rowNum + 1.
    // Single-row setups are created on demand if a given row execution is requested.
    std::vector<BurstSetup *>   _burstSetups;

    unsigned int                _burstId;       // my burstId; used with BurstExecSupport
    int                         _lastSetupIdx;  // index of last BurstSetup executed; init to -1
    int                         _scanSetupId;
    bool                        _useSPMatch;
    bool                        _spMatchCmpDrv;
    int                         _maxDataRatio;
    int                         _evaluateTransactionCount;
    int                         _allocateTransactionCount;
    std::vector<UTLDigitalSlice> _digSlices;

    // The following variables change per OperationMode. Since currently the OperationMode is constant
    // for the complete test program these can be defined statically. If that changes, these will have
    // to become members of each instance and sized accordingly (see Configure method).
    static unsigned int SOTLoadAddrModulo;
    static int chunkSize;
    static int cachePageSize;

    // support objects
    UTLBurstExecSupport          _burstExecSupport;
};


class MP_ScanSetup;
// ------------------------------------------------------------------------------------------------
//                                      Class MP_ScanSetupList
// ------------------------------------------------------------------------------------------------
class MP_ScanSetupList {
public:
    MP_ScanSetupList(bool deleteObjs):delObjs(deleteObjs) {}
    ~MP_ScanSetupList();
    
    std::vector<MP_ScanSetup *>& getSetups() { return setups; }
private:
    std::vector<MP_ScanSetup *> setups;
    bool delObjs;
};



// ------------------------------------------------------------------------------------------------
//                                      Class MP_ScanSetup
// ------------------------------------------------------------------------------------------------

// Builds and loads the Scan configuration map to hardware.
// An instance of this class is shared by all slices in a burst.
class MP_ScanSetup {
public:
    MP_ScanSetup(const UTLDigitalSlice &digitalSlice, const utl_IPinML& scanPins, int ldrId);
    ~MP_ScanSetup();

    // Adds a new MP_ScanSetup to the list of those managed and returns its setupId.  Called by the
    // MP_BurstLoader to register a scan setup.  If an existing ScanSetup with the same scan pins is
    // already being managed, the function returns the setupId of the existing setup.  The intent is
    // that there be an instance of MP_ScanSetup for a pattern burst, not for each slice within a burst.
    // The fact that a single Tornado instrument may be the target of up to two slices forces us to
    // allocate per-instrument ScanBus resources for the entire burst, not just one slice at a time.
    // Allocating each slice separately would result in both slices sharing the same scanBuses, which
    // would be incompatible.  So the scanPins passed should those for the entire burst, not just a slice.
    static int submitScanSetup(const UTLDigitalSlice &digitalSlice, const utl_IPinML& scanPins, int ldrId);

    // retrieves the instance for a scan setupId
    static MP_ScanSetup* getScanSetup(unsigned int setupId);

    // Returns the number of scan pins required for all boards based on the board that has the most
    // scan pins used. This value will be  1, 2, 4, 8, 16, 32 or 64, which ever number is the best
    // fit (for example, if max pins is 6, the value will be 8, if max pins is 20, the number will
    // be 32, etc.
    unsigned int getMaxNumScanPins();


    // Assigns a scan bus and scan packet ID for each scan channel passed via submitScanSetup(pins).
    bool Resolve();

    // Clears the existing hardware scan config, assigns (resolves) the scan config for the scan
    // setup, and loads the new scan config into hardware.  Does nothing if the config has not
    // changed since last programmed.
    bool Execute();

    // Unique pgid to scanId assignments.   Use pgid to lookup Scan Id.
    const std::map<int,int> &getPgidToScanIdLookup() { return _pgidToScanIdLookup; }

    const std::map<int, MP_WFCellType>& getScanPinTypeLookup() { return _scanPgidToPinType; }

    void debugDump(FILE *fp, int indent) const;

private:
    // no default constructor
    MP_ScanSetup();

    // no copies or assignments
    MP_ScanSetup(const MP_ScanSetup&);                  // copy constructor
    MP_ScanSetup& operator=(const MP_ScanSetup&);       // assignment operator

    void clearChannelConfig();
    MP_ScanSetup* getActiveScanSetup() const;
    void setActiveScanSetup(MP_ScanSetup* activeScanSetup);

    struct MP_ScanChannelSetup {
        MP_ScanChannelSetup(const LTXC::Core::Resource& rsrc, unsigned int scanId, unsigned int scanBus, bool scanOut) :
            _rsrc(rsrc), _scanId(scanId), _scanBus(scanBus), _scanOut(scanOut) {}

        LTXC::Core::Resource            _rsrc;
        unsigned int                    _scanId;
        unsigned int                    _scanBus;
        bool                            _scanOut;
    };

    bool                                        _dirty;                 // if true, needs Resolve
    int                                         _maxNumScanPins;       // max num of scan pins used by SCAN_CFG bumped up to 1,2,4,8,16,32,or 64
    utl_IPinML                                  _scanPins;
    std::vector<MP_ScanChannelSetup *>          _channelConfig;         // assigned scanId/scanBus/channel mapping
    std::map<unsigned int, unsigned int>        _numScanBuses;          // indexed by boardId
    static MP_ScanSetupList                     _scanSetups;            // indexed by setupId
    static MP_ScanSetupList                     _activeScanSetup;       // indexed by the active section
    std::map<int, int>                          _pgidToScanIdLookup;    // indexed by pgid to get unique scan id
    std::map<int, MP_WFCellType>                _scanPgidToPinType;     // indexed by pgid to get direction 
};

// ------------------------------------------------------------------------------------------------
//                                      Class MP_FailCaptureData
// ------------------------------------------------------------------------------------------------

class MP_FailCaptureData
{
    public:

        MP_FailCaptureData() {}
        ~MP_FailCaptureData() {}
         
        // Read fail capture data from hardware capture memory startAddr into local structures, up to maxCycles or the
        // number captured, whichever is greater.  During retrieval, merge cycles across boards in slicePins.
        // Supports a mix of fail capture and data capture in capture memory, and will return only those entries
        // marked "fail capture".
        void retrieveCaptureData(const UTL::PinML& slicePins, unsigned int startAddr, unsigned int maxCycles);

        // Get the number of failing cycles stored in the local structures.  This will be the minimum of maxCycles
        // from the above function or the number of failing cycles actually captured.
        unsigned int getNumCapturedCycles(UTL::SITE site, std::vector<unsigned int> &cycleVec) const;

        // Get data for the next failing cycle from the local structures.
        bool getNextFailCycleData(unsigned int cycleNum, unsigned int& vectorAddr, LTXC::Core::Resource& failingRsrcs);

        void debugDump(FILE *fp, int indent) const;

    private:

        typedef std::map<unsigned int, LTXC::Core::Resource>            FailingResources;  // indexed by cycleNum
        typedef std::map<unsigned int, unsigned int /*vectorAddr */>    FailingVectors;    // indexed by cycleNum

        FailingResources                _failingResourcesByCycle;
        FailingVectors                  _failingVectorsByCycle;
        LTXC::Core::Resource            _myResources;
};
