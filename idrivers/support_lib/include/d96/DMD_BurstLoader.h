#ifndef DMD_BURST_LOADER_H
#define DMD_BURST_LOADER_H
// ***************************************************************************** 
// DMD_BurstLoader.h
// PatternBurst pattern load executive and pattern allocator
// ***************************************************************************** 

#include <dev/UTL_ModelSupport.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <DMD_PatternLV.h>
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/common/XMLSerializer.h"
#include "include/dev/UnisonDriver.h"
#include "include/user/UnisonInclude.h"
#include "system/include/CException.h"
#include "include/dev/UTLCommonDigitalSupport.h"
#include "include/user/UnisonVars.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "system/include/common/CSCInstrumentTypes.h"
#include "include/dev/PinSupport.h"

enum DMD_PATTERN_TYPE {
     DMD_VMC_PATTERN,		// standard VMC based pattern
     DMD_SCAN_PATTERN,		// VMC based scan pattern
     DMD_OMNI_PATTERN		// OMNI based pattern
};

class DMD_PatternAllocator {
    public:
				// get singleton instance
	static DMD_PatternAllocator *Instance();
				// Get allocated address based off pattern id
	static unsigned int GetVMCAddr(int pid);
	static unsigned int GetScanAddr(int pid);
				// allocate memory given size and pattern id (pid), options for modulo address and location (top / bottom) in memory.
				// optionally the memory can be allocated within a previously allocated pattern array (pmid).
        bool AllocPattern(unsigned int size, int pid, DMD_PATTERN_TYPE type, int pmid = 0);
				// allocate an array of patterns in a contiguous block (pmid)
        bool AllocPatternBlock(unsigned int size, int pmid, DMD_PATTERN_TYPE type);
				// deallocate a previously allocated pattern id (pid)
        bool DeallocPattern(int pid);
        bool DeallocPattern(int pid, DMD_PATTERN_TYPE type);
				// deallocate a previously allocated array of patterns (pmid)
        bool DeallocPatternBlock(int pmid);
				// get information from specified pattern id (pid)
        bool GetPatternInfo(int pid, unsigned int &loc, unsigned int &len, DMD_PATTERN_TYPE type = DMD_VMC_PATTERN) const;
				// get information from specified pattern array id (pmid)
        bool GetPatternBlockInfo(int pmid, unsigned int &loc, unsigned int &len, DMD_PATTERN_TYPE type = DMD_VMC_PATTERN) const;
				// find a pattern id given physical location along with offset into pattern
        int FindPid(unsigned int loc, unsigned int &offset) const;
				// get overall size of pattern memory
        unsigned int GetSize() const;
				// get total number of free vectors
        unsigned int GetFreeSize() const;
				// get largest contiguous block of vectors
        unsigned int GetLargestContigBlock() const;
				// configure with board types
    	void Config(int nboards32M, int nboards64M, int nboards_128M);
				// set memory size directly, added for unit testing
	void Config(int size);

	int  GetMemKeysRequired() { return MemKeysRequired; }
	unsigned int GetPatternVecsUsed();

				// DSM pid services
	void DebugDump(FILE* fp, int indent) const;
	bool CheckLicenseUsage();
	static int AllocateDSMPid();
	static void DeallocateDSMPid(int pid);
	friend class DMD_BurstLoader;
    private:
	DMD_PatternAllocator();
	DMD_PatternAllocator(const DMD_PatternAllocator &);
	~DMD_PatternAllocator();
	DMD_PatternAllocator &operator = (const DMD_PatternAllocator &);
	static int GetNumBoards(const PinML &pins);

	static std::set<unsigned int> BoardUsage;		// vector contans boards used by the program
	int MemKeysRequired;

	int Flags;
	unsigned int HardwareUsage;				// value from digital driver
};

// ***************************************************************************** 
//DMD_ScanConfig class contains all the data required to setup and load Scan data on DPIN
//for one pattern
class DMD_ScanConfig {
    public: 
        DMD_ScanConfig(unsigned int id = UTLBaseWrapper::InvalidID);
        ~DMD_ScanConfig();
        unsigned int GetID() const;
        
        
    private: 
        unsigned int ID;
        
       
};

// ***************************************************************************** 
class DMD_BurstLoader {
    public:
    DMD_BurstLoader(unsigned int id = UTLBaseWrapper::InvalidID);
    DMD_BurstLoader(const DMD_BurstLoader &);
    ~DMD_BurstLoader();

    DMD_BurstLoader &operator = (const DMD_BurstLoader &);
    unsigned int GetID() const;
    void ExecuteEvent(int event, unsigned int ID = -1);

    void SetScanPgidToPinTypeDitryFlag(bool flag) { _scanPgidToPinTypeDirty = flag; }
    void DebugDump(FILE* fp, int indent) const;

    private:
    unsigned int ID;
    bool    _scanPgidToPinTypeDirty;
    std::map<int, DMD_WFCellType> _scanPgidToPinType;
    int _numBoardsUsed;

    void ConfigureBurst();
    void AllocateBurst();
    void AllocatePattern(DMD_PatternLV *patLV, UTLBurstLoaderSupport &Ldr, UTLSrcPatVarSupport &pat);
    bool ProcessContigBlock(UTLPatternSupport &pat);

    void SubmitPatternInfo() const;
    static void SubmitPatternTypeSummary(unsigned int patSetupId);
    static void SubmitPatternResourceSummary(unsigned int patSetupId);
    void SubmitPatternBurstTypeSummary() const;
    void SubmitPatternBurstResourceSummary(unsigned int patExecId) const;
    void SubmitPatternFreeInfo() const;
};



//===================================================================================
// DMD_ScanSupport
// Support class for Scan Pattern load on DMD/DMDx. Contains cached pin direction
// map per loaderid.
//===================================================================================
class DMD_ScanSupport {
 public:
    DMD_ScanSupport(int ldrid);
    ~DMD_ScanSupport();
    void SetScanPgidToPinTypeDitryFlag(bool flag) { _scanPgidToPinTypeDirty = flag; }
    std::map<int, DMD_WFCellType> & GetScanPinTypeLookup();
    
 private:
    unsigned int ID;
    bool    _scanPgidToPinTypeDirty;
    std::map<int, DMD_WFCellType> _scanPgidToPinType;
    
};


//===================================================================================
// DMD_ScanSupportManager
// Manager to get the DMD_ScanSupport class based on the LoaderId of the DMD_BurstLoader.
//===================================================================================
class DMD_ScanSupportManager{
   public:
        ~DMD_ScanSupportManager();

        // returns singleton instance
        static DMD_ScanSupportManager* Instance();

        // get DMD_ScanSupport instance for plvid, or create one if necessary
        DMD_ScanSupport * GetDMDScanSuppot(int id);

   private:
	DMD_ScanSupportManager();

        static DMD_ScanSupportManager * m_instance;
        std::vector<DMD_ScanSupport*>  m_Array; // Indexed by loaderid
};

//=======================================================
//   UTLPatBlock and UTLPatAllocator
//
//=======================================================

#if !defined(PHASE_EV_LIB)

struct UTLPatAllocStruct {
    int RecType; // user defined record type with -1 and -2 reserved - all positive belongs to user
    int Id; // Either Pid or Pmid depending upon usage
    unsigned int Loc; // location in memory
    unsigned int Length; // length in vectors

    void DebugDump(FILE* fp, int indent) const;
};



class UTLPatBlock {
public:
    UTLPatBlock();
    UTLPatBlock(const UTLPatBlock &);
    ~UTLPatBlock();

    UTLPatBlock & operator =(const UTLPatBlock &);
    bool Config(unsigned int nvecs); // Establishes the size of the memory
    void Reset(); // clears the list
    int AllocBlock(unsigned int size, int pid, int type, int modulo = 1, bool from_end = false);
    bool DeallocBlock(int pid);
    const UTLPatAllocStruct *FindBlock(int pid) const;
    const UTLPatAllocStruct *FindBlockByLoc(unsigned int loc) const;
    unsigned int GetSize() const;
    unsigned int GetFreeSize() const;
    unsigned int GetLargestContigBlock() const;
    int GetNumBlocks() const;
    const UTLPatAllocStruct *GetBlock(int index) const;
    void DebugDump(FILE* fp, int indent) const;
private:
    std::vector<UTLPatAllocStruct> Blocks;
    std::map<int, int> PidLookup;
    unsigned int NumVecs;

    void Resync();
};

class UTLPatAllocator {
public:
    UTLPatAllocator();
    UTLPatAllocator(const UTLPatAllocator &);
    ~UTLPatAllocator();

    UTLPatAllocator &operator =(const UTLPatAllocator &);
    void Config(unsigned int nvecs); // Establishes the size of the memory
    void Reset(); // clears the list
    bool AllocPid(unsigned int size, int pid, int type,  int modulo = 1, bool from_end = false, int pmid = 0);
    bool AllocPmid(unsigned int size, int pmid, int modulo = 1, bool from_end = false);
    bool DeallocPid(int pid);
    bool DeallocPmid(int pmid);
    bool GetPidInfo(int pid, unsigned int &loc, unsigned int &len) const;
    bool GetPmidInfo(int pmid, unsigned int &loc, unsigned int &len) const;
    int FindPid(unsigned int loc, unsigned int &offset) const;
    unsigned int GetSize() const;
    unsigned int GetFreeSize() const;
    unsigned int GetLargestContigBlock() const;
    int GetNumBlocks() const;
    const UTLPatAllocStruct *GetBlock(int index) const;
    void DebugDump(FILE* fp, int indent) const;
    unsigned int GetPatternVecsUsed();
private:
    UTLPatBlock Mem;
    std::vector<UTLPatBlock> Groups;
    std::map<int, int> GroupLookup;
    bool UsedVecsDirty;
    unsigned int UsedPatternVecs;
};

#endif 		// #if !defined(PHASE_EV_LIB)

#endif 		// DMD_BURST_LOADER_H

