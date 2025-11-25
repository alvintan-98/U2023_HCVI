#pragma once

#include <stdio.h>
#include <vector>
#include <map>
#include <utility>     
#include "PinSupport.h"
#include "UTLBurstSupport.h"
#include "testerbus/hwaccess/Register.h"

#define CACHE_BLOCK_SIZE       128
typedef std::vector<LTXC::Core::HwStatus::ItemPtr> HwStatusItems;

class HSI_PatternExec;
class HSI_PatternLV;


// ------------------------------------------------------------------------------------------------
//                                      Class HSI_PatternExecMgr
// Singleton class that creates / delivers instances of HSI_PatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

class HSI_PatternExecMgr {
public:
    ~HSI_PatternExecMgr();

    // Return pointer to singleton
    static HSI_PatternExecMgr* getInstance();

    // Return a reference to an instance of HSI_PatternExec for a burstId; create one if necessary
    HSI_PatternExec& getPatternExec(unsigned int burstId);

private:
    static HSI_PatternExecMgr* _instance;
    std::map<unsigned int, HSI_PatternExec*>          _patternExecs;          // indexed by burstId
};

// ------------------------------------------------------------------------------------------------
//                                      Class HSI_PatternExec
// One instance per uniquely named burst
// ------------------------------------------------------------------------------------------------

class HSI_PatternExec {
public:
    HSI_PatternExec(unsigned int burstId);

    ~HSI_PatternExec();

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

    // Dump member data and subordinate class member data
    void debugDump(FILE *fp, int indent) const;

    UTLBurstExecSupport &GetBurstExecSupport() { return _burstExecSupport; }
    
    // Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object.
    // Returns NULL if parameters are invalid
    static HSI_PatternLV* getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport);       

    // Return the burst count for the slice which uses the specified pins.
    unsigned int GetBurstCount(utl_IPinML pins);

    // Return the last pattern in the for the slice which uses the specified pins.
    unsigned int GetBurstLastVecOffset(utl_IPinML pins, std::string& patName);

       
    // Debug printout control flags.  They're static so they can be set within the totalview
    // debugger.  They should also be set if an appropriate environment variable is defined.
    static bool         _debugPrint;
    static bool         _captureAll;
    static bool         _singleThread;
    static bool         _stopOnFail;
private:
    // no default constructor
    HSI_PatternExec();

    // no copies or assignments
    HSI_PatternExec(const HSI_PatternExec&);                  // copy constructor
    HSI_PatternExec& operator=(const HSI_PatternExec&);       // assignment operator
public:
    // One instance per DigitalSlice per BurstSetup
    class SliceData {
    public:
        SliceData() : _burstCount(0) {}
            SliceData(unsigned int count, 
                      utl_IPinML pins, 
                      unsigned int lastVec, 
                      std::string lastPat) : _burstCount(count), _ipins(pins), _lastBurstVecOffset(lastVec), _lastBurstPat(lastPat)  { }
        ~SliceData() {}

        unsigned int    _burstCount;
        utl_IPinML      _ipins;
        unsigned int    _lastBurstVecOffset;
        std::string     _lastBurstPat;
        
        utl_IPinML GetPins() { return _ipins; }
        unsigned int GetCount() { return _burstCount; }
        unsigned int GetLastVecOffset() { return _lastBurstVecOffset; }
        std::string GetLastPattern() { return _lastBurstPat; }

    };
private:
    // One instance per single-row PatternBurst setup and one for the entire PatternBurst setup.
    // A single pattern from the PatternList will require just one of these.
    class BurstSetup {
    public:
        BurstSetup() : _allocateTransactionCount(-1), _execPrepTransactionCount(-1) {}
        ~BurstSetup() { }

        // Get pointer to an existing SliceSetup given an index.  Returns NULL if entry is not found.
        unsigned int  GetSliceCount(utl_IPinML pins) const;

        void debugDump(FILE *fp, int indent) const;

        int                         _allocateTransactionCount;
        int                         _execPrepTransactionCount;
        // prepare for DSP/RSP SOT setup 

    private:
        // no copies or assignments
        BurstSetup(const BurstSetup&);                  // copy constructor
        BurstSetup& operator=(const BurstSetup&);       // assignment operator
    };
    // Returns true, if digSlice is valid for the pattern burst (Note: Valid to use after Evaluate() call).
    bool validDigitalSlice(const UTLDigitalSlice& digSlice) const;

    // Get pointer to an existing burstSetup given an index.  Returns NULL if entry is not found.
    BurstSetup* findBurstSetup(int idx) const;

    // Get pointer to a burstSetup given an index.  Creates an instance of BurstSetup if not found.
    BurstSetup* getBurstSetup(int idx);

    // Setup for the entire burst is at index 0.  Row setups are at index = rowNum + 1.
    // Single-row setups are created on demand if a given row execution is requested.
    std::vector<BurstSetup *>   _burstSetups;

    unsigned int                _burstId;       // my burstId; used with BurstExecSupport
    int                         _lastSetupIdx;  // index of last BurstSetup executed; init to -1
    int                         _maxDataRatio;
    int                         _evaluateTransactionCount;
    int                         _allocateTransactionCount;
    std::vector<UTLDigitalSlice> _digSlices;

    // support objects
    UTLBurstExecSupport          _burstExecSupport;
    int                          _activeKap;
    std::map<UTLDigitalSlice, SliceData>   _sliceDataMap;   // indexed by UTLDigitalSlice


};



// ------------------------------------------------------------------------------------------------
// Class HSI_SiteBool
// ------------------------------------------------------------------------------------------------
class HSI_SiteBool
{
private:
    bool m_hwms;                      // indicates whether we are in HWMS or NOT
    bool m_bool;                      // member to use when NOT in HWMS
    LTXC::Cosmos::BitMask m_bitmask;  // member to use when     in HWMS

    friend std::ostream &operator<<(std::ostream&, const HSI_SiteBool&);

public:
    HSI_SiteBool();
    ~HSI_SiteBool();
    HSI_SiteBool(const HSI_SiteBool&);
    HSI_SiteBool& operator=(const HSI_SiteBool&);
    HSI_SiteBool& operator=(const bool&);

    void SetHWMS(bool);
    bool GetHWMS() const;
    bool IsEqual(const bool&, int siteIndex=0) const;
    bool AnyEqual(const bool&) const;
    bool AllEqual(const bool&) const;
};

// ---------------------------------------------------------------------------
