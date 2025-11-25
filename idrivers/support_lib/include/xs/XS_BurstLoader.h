#pragma once
// ***************************************************************************** 
// XS_BurstLoader.h
// PatternBurst pattern load executive for DMSD / MSDI X-Series digital.
// ***************************************************************************** 

#ifndef XS_PATTERNLV_H
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#endif

// ---------------------------------------------------------------------------

// Forward declarations
class XS_BurstLoader;
class XS_BurstLoaderManager;

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class XS_BurstLoaderManager
// ---------------------------------------------------------------------------
class XS_BurstLoaderManager {
public:
    // Destructor of XS_BurstLoaderManager object
    ~XS_BurstLoaderManager (void);

    // Returns singleton instance of XS_BurstLoaderManager object
    static XS_BurstLoaderManager *Instance (void); 

    // Get XS_BurstLoader instance for given id (if found), or create one (if not found)
    XS_BurstLoader *GetBurstLoader (unsigned int id);

private:
    XS_BurstLoaderManager (void);  // Constructor, private so no one could create instance of it directly
    XS_BurstLoaderManager (const XS_BurstLoaderManager &other);  // Copy constructor (not implemented)
    XS_BurstLoaderManager &operator= (const XS_BurstLoaderManager &other);  // Copy constructor (not implemented)

    static XS_BurstLoaderManager *m_instance;
    std::vector<XS_BurstLoader *> m_burstLoaderArray;
}; // class XS_BurstLoaderManager

// ---------------------------------------------------------------------------

// Bit-field enumeration for various stages of Loader
// It also contains status bits for various features supported by the Loader
// It also contains error status for the Loader
enum XS_BurstLoader_status_t {
    XS_DBL_VIRGIN                = 0x0000,
    // Status flag for various stage preparations
    XS_DBL_NEEDS_VALIDATION      = 0x0001,
    XS_DBL_NEEDS_ALLOCATION      = 0x0002,
    XS_DBL_NEEDS_LOAD            = 0x0004,
    XS_DBL_NEEDS_STAGE_MASK      = (XS_DBL_NEEDS_VALIDATION | XS_DBL_NEEDS_ALLOCATION | XS_DBL_NEEDS_LOAD),
    // Status flag for the various features
    XS_DBL_CONTAINS_DSP_SEND     = 0x0100,
    XS_DBL_CONTAINS_LC_MICRO     = 0x0200,
    XS_DBL_CONTAINS_LCR_MICRO    = 0x0400,
    XS_DBL_CONTAINS_FEATURE_MASK = (XS_DBL_CONTAINS_DSP_SEND | XS_DBL_CONTAINS_LC_MICRO | XS_DBL_CONTAINS_LCR_MICRO),
    // Status flag for the error condition
    XS_DBL_HAS_ERROR             = 0x1000
}; // enum XS_BurstLoader_status_t

// ---------------------------------------------------------------------------
// Class XS_BurstLoader
// ---------------------------------------------------------------------------
class XS_BurstLoader {
public:
    XS_BurstLoader (unsigned int id);
    XS_BurstLoader (const XS_BurstLoader &other);
    ~XS_BurstLoader (void);

    XS_BurstLoader &operator= (const XS_BurstLoader &other);
    unsigned int GetID (void) const;
    void PrepareForBurstExecution(XS_PatternLV* kap_pat = NULL);
    bool ExecuteEvent (int event, int pattern);

    bool HasLC_MicroInstr (void) const;
    bool HasLCR_MicroInstr (void) const;
    bool ContainsDspSend (void) const;
    int GetNumPatterns () const;
    int GetTSPatternLVId (int index) const;

    bool LoadDspSendLLA (void);

private:
    unsigned int ID;  // LoaderId
    std::vector<pair<int,int> > XS_PatternLVIdArray; // vector of patternlvid / domain id pairs
    std::map<XS_PatternLV*,uint64_t> patternLVToTCMap; // map from the XS_PatternLV to the last transaction counter seen for that patternlv
    XS_BurstLoader_status_t LoaderStatus;

    void StartOfPatternLoad(bool firstPatternLoadFlag);
    void EndOfPatternLoad();
    void UpdateCPMPhysicalAddr();
    void UpdateStatus ();
    void SetLoaderStatus (XS_BurstLoader_status_t status_bits);
    void ResetLoaderStatus (XS_BurstLoader_status_t status_bits);
    bool HasStatusBits (XS_BurstLoader_status_t status_bits) const;
    bool NeedsContigLoading(int pattern);
    void Evaluate (void);
    void AllocateBurst (void);
    void LoadAllPatternParts (void);
    bool LoadSinglePattern (XS_PatternLV *pat);
    bool LoadSingleUI (XS_PatternLV *pat);
    bool LoadSingleReference (XS_PatternLV *pat);
    bool LoadSingleWID (XS_PatternLV *pat);
    void ForcePatternLoad (void);
    void DebugDump (FILE *fout = stdout, int indent = 4) const;
    void SubmitPatternInfo() const;
    static void SubmitPatternTypeSummary(unsigned int patSetupId);
    static void SubmitPatternResourceSummary(unsigned int patSetupId);
    void SubmitPatternBurstTypeSummary() const;
    void SubmitPatternBurstResourceSummary() const;
    void SubmitPatternFreeInfo() const;
}; // class XS_BurstLoader

// ---------------------------------------------------------------------------
