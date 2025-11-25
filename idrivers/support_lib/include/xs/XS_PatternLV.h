// 
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_PatternLV.h
// Created: Aug 21, 1997
// Description:
//


#pragma once


#include <vector>
#include <map>
#include <set>
#include <XS_Pattern.h>
#include "include/dev/UTL_BaseWrapper.h"
#include "include/tr_typedefs.h"
#include "include/dev/UTLPatternSupport.h"
#include "include/dev/UTLCommonPatTypes.h"
#include "include/dev/PinSupport.h"

struct  UTL_ModCounterStruct;
#include "XS_PatternWorkSpace.h"


// Pattern content type value for DPM XS_PatternLV objects. Value is 0 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int XS_DPM_PAT = 0;

// Pattern content type value for CPM XS_PatternLV objects. Value is 0 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int XS_CPM_PAT = 1;
#define EVP_GenericSelectDPM 4095

enum XS_PatternLVStatus {
    XS_Synced  =		0x0,	/* no reloading needed */
    XS_StaleVectors  =		0x1,    /* Need servicing on vector loader */
    XS_StaleUIRefs   =		0x2,	/* Need servicing on uinst loader */
    XS_StaleUI   =		0x4,	/* Need servicing on uinst loader */
    XS_StaleWFRefs   =		0x8,	/* Need servicing on WID loader */
    XS_StaleWSVectors  =	0x10,	/* Need servicing on vector loader */
    XS_PatternStale  =		(XS_StaleVectors | XS_StaleUI | XS_StaleUIRefs | XS_StaleWFRefs),
    XS_PatternLoaded =		0x200,	/* Pattern is loaded into tester memory */
    XS_DiagLocationSet = 	0x4000,	/* Diagnostic support has set the physical address */
    XS_InitialLoad =            0x1000, /* This bit will be set if this is the initial pattern load */
    XS_StaleTriggers =          0x20000, /* Need to resolve triggers/actions */
    XS_ReloadEntirePin =        0x80000,  /* Force the whole pin to be reloaded, even if the block is not dirty */
};



enum XS_ExecutionMode {
    XS_ExecuteSource = 0,
    XS_ExecuteNormal = 1,
    XS_ExecuteDVM  = 2,
    XS_ExecuteDVM2 = 4,
    XS_ExecuteDVM3 = 6,
    XS_ExecuteDVM4  = 8,
    XS_Execute_evX2 = 2,
    XS_Execute_evX4 = 4,
    XS_Execute_evX6 = 6,
    XS_Execute_evX8 = 8,
    XS_END_EXECUTE_MODE =9
};

#define EPF_BLOCK_MULT 8
#define MAX_X2_EXPANSION 4

extern const char* UTL_DIGITAL_TYPE;

enum XSGlobalType {
    XS_PATTERN_SIZE,
    XS_DPM_PATTERN_COUNT,
    XS_BLOCK_DATA_SIZE,
    XS_BLOCK_DATA,
    XS_MICRO_TABLE_DATA_SIZE,
    XS_MICRO_TABLE_DATA,
    XS_XREF_DATA_SIZE,
    XS_XREF_DATA,
    XS_LABEL_TABLE_DATA_SIZE,
    XS_LABEL_TABLE_DATA,
    XS_MICRO_INST_REF_TABLE_DATA_SIZE,
    XS_MICRO_INST_REF_TABLE_DATA,
    XS_REVISION_DATA_SIZE,
    XS_REVISION_DATA,
    XS_LAST_DATA_SECTION
};

enum XSStopType {
    XS_STOP_IDLE_TYPE,
    XS_STOP_KA_TYPE,
    XS_STOP_FAIL_TYPE,
    XS_STOP_NONE
};

class XSRevNumber : public TSRevNumber {
 public:
    XSRevNumber();
    ~XSRevNumber();
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions();

 private:
};





class XS_TimeSetLookup;
class XS_TSLabelTable;
class XS_TSMicroRefTable;
class XSPatternMicroInstrData;

struct XSDspSelectInfo {
    int selectLoc;
    int selectValue;
    public:
    XSDspSelectInfo(int loc, int value): selectLoc(loc), selectValue(value) { }
};

struct ScanShiftData
{
    int testerChannel;
    uint32_t pscan0c[4];
    uint32_t pscan2c[4];
    uint32_t pscandLower[4];
    uint32_t pscandUpper[4];
    map<int,int> scanShiftLookup;
    int scanPatgenUsage;
    bool legacyOverlap32ChMode;
    ScanShiftData() : testerChannel(-1), scanPatgenUsage(0), pscan0c(), pscan2c(), pscandLower(), pscandUpper(), legacyOverlap32ChMode(false) {}
    std::ostream &dump(std::ostream &out) const;
    bool operator== (const struct ScanShiftData& other) const { 
        return (other.testerChannel == testerChannel && other.scanPatgenUsage == scanPatgenUsage); }
};

ostream &operator<< (std::ostream& out, const ScanShiftData &scanShiftData);

typedef std::map<int, ScanShiftData> ScanConfiguration;
enum XS_ScanHardwareMode {
  XS_NoLoadReq,
  XS_LegacyScanMode,
  XS_SeaOfScanMode
};


#define XS_MICRO_ID_NOP        0x7FFF
#define XS_MICRO_ID_SHD        0x7FFE
#define XS_MICRO_ID_RPT        0x7FFD
#define XS_MICRO_ID_RPTP       0x7FFC
#define XS_MICRO_ID_RPT_DPM    0x7FFB
#define XS_MICRO_ID_RPT_MATCH  0x7FFA
#define XS_MICRO_ID_RPTP_DPM   0x7FF9
#define XS_MICRO_ID_RPTP_MATCH 0x7FF8
#define XS_MICRO_ID_LAST       0x7FF8


union XSmicro_instr_id {
  int data;
  struct id_data{
      unsigned int repeat_count:16;
      unsigned inst_id:15;
      unsigned is_const:1;     // flag for indicating a constant RPT was specified
			       // flag is also set for non "other" instructions above to preserve compatibility

  } id;
};


class XS_PatternLV {

 public:
    XS_PatternLV(int patlvid);
    XS_PatternLV();
    virtual ~XS_PatternLV();

    //-------------------------------------------------------------------------------------------------------
    // Returns name of the pattern object.
    //-------------------------------------------------------------------------------------------------------
    const char* GetName() const;


    //-------------------------------------------------------------------------------------------------------
    // Return the pattern type for this pattern.
    //-------------------------------------------------------------------------------------------------------
    UTLPatternType GetPatternType() const;
    bool IsCpmPatternType() const;
    bool IsDpmPatternType() const;
    bool IsKapPatternType() const;
    bool IsScanPatternType() const;


    //-------------------------------------------------------------------------------------------------------
    // Return the pattern content for this pattern.
    //-------------------------------------------------------------------------------------------------------
    UTLPatternContent GetPatternContent() const;

    int GetDataRatio() const;
    int GetDigitalSlice() const; // get digital slice in int form

    UTLPatternSupport GetPatternSupport() { return PatLV.GetParent(); }
    UTLSrcPatVarSupport GetSourcePatLV() { return PatLV.GetSourcePatLV(); }


    //-------------------------------------------------------------------------------------------------------
    // Return the cycle count for this pattern.
    //-------------------------------------------------------------------------------------------------------
    int GetPatternCount() const;


    //-------------------------------------------------------------------------------------------------------
    // Return the Id for this Pattern object.
    //-------------------------------------------------------------------------------------------------------
    int GetPatternLVId() { return PatLV.GetID(); }


    //-------------------------------------------------------------------------------------------------------
    // Returns the max repeat count for the pattern.
    //-------------------------------------------------------------------------------------------------------
    int GetTSLabelLocation(std::string labelname);


    //-------------------------------------------------------------------------------------------------------
    // Dump contents of the object.
    //-------------------------------------------------------------------------------------------------------
    void DebugDump(FILE* file, int indent) const;


    const XSPatternMicroInstrData* GetMicroInstData(XSmicro_instr_id uid) const;
    const XSPatternMicroInstrData* GetMicroInst(int vector_offset) const;

     //-------------------------------------------------------------------------------------------------------
    // Returns TRUE if the pattern contains any dsp micro instructions. This is used to 
    // determine how to split generic patterns. If the pattern does  contain dsp send
    // instructions it will be translated into a CPM only pattern.
    //-------------------------------------------------------------------------------------------------------
    bool ContainsDspSendMicroInstr() const;

    //-------------------------------------------------------------------------------------------------------
    // Create the PatternWorkSpace object, and open it in the specified mode.
    //-------------------------------------------------------------------------------------------------------
    void OpenSession(XSPatWS::XS_PatternWorkSpaceMode mode);

    //-------------------------------------------------------------------------------------------------------
    // Return a pointer to the PatternWorkSpace object.
    //-------------------------------------------------------------------------------------------------------
    XSPatWS::XS_PatternWorkSpace* GetWSPtr();

    //-------------------------------------------------------------------------------------------------------
    // CloseSession, Complete the session, if changes were made SessionComplete method will be called
    // on the workspace which will flush the changes.  The return status will be true on success and
    // false if there was a problem.
    //-------------------------------------------------------------------------------------------------------
    bool CloseSession();
    
  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    int GetWFRefBlockData(int block, int *Buff, int BuffSize) const;

    //-------------------------------------------------------------------------------------------------------
    // Return the number of vectors for this pattern.
    //-------------------------------------------------------------------------------------------------------
    int GetPatternFileSize() const { return PatternSize; }

    //-------------------------------------------------------------------------------------------------------
    // Reloads the contents of the object from the upf file.
    //-------------------------------------------------------------------------------------------------------
    void RemapPattern();


#if !defined(STAND_ALONE)

    //-------------------------------------------------------------------------------------------------------
    // Return the number of vectors for this pattern as loaded, with keep alive expansion and scan data expansion
    //-------------------------------------------------------------------------------------------------------
    int GetPatternSize() const;

    //-------------------------------------------------------------------------------------------------------
    // Returns list of pattern pins used by this patternlv object at the specified vector.
    // This returns the Pgid which represents pin order of the specified vector.
    //-------------------------------------------------------------------------------------------------------
    UTL::PinML GetPatternPins(int vec_offset = -1);

    //-------------------------------------------------------------------------------------------------------
    // Parses the current Pattern to see if there exist any LCn or LCRn micro-instructions
    //-------------------------------------------------------------------------------------------------------
    void CheckForLCn_LCRn_MicroInstr(bool &lHasLC_MicroInstr, bool &lHasLCR_MicroInstr);

    //-------------------------------------------------------------------------------------------------------
    // Returns list of stop instructions - indexed by generic vector offset, contains type (IDLE, KA, FAIL) 
    // and CPM vector offset.
    //-------------------------------------------------------------------------------------------------------
    const std::map<int, std::pair<XSStopType, int> > &GetStopInstructions() const;

    //-------------------------------------------------------------------------------------------------------
    // Will fill in STOP_IDLE, STOP_FAIL, and STOP_KA locations within the labels and refernce patterns if
    // called. The locations will be set only if there is no ambiguity. If there is more than one possible
    // stop of each type, that type will be set to 0 on the stop_pid and -1 on the stop_loc. The stop_pid
    // and stop_loc should be initialized to be XS_STOP_NONE size and -2 value so this routine can be
    // called one multiple patterns. This routine is used by the burst in support of datalog.
    //-------------------------------------------------------------------------------------------------------
    void FindStops(const UTLDigitalSlice &slice, const UTLPatLabelSupport &entry, const UTLPatLabelSupport &exit, 
                   const std::set<XS_PatternLV *> &ref_pats, std::vector<int> &stop_pid, std::vector<int> &stop_loc) const;

    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    bool LoadPattern(UTL::SITE site,
		     bool composite_pattern,
		     int physical_addr_offset);
    
    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    void GetStopKAVectorList();
    void CollectStopInstructions();
    bool LoadMicroInst (int physical_addr_offset = 0);


    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    bool LoadUIRefs () const;

    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    virtual bool LoadWFRefs () const;

    

    //-------------------------------------------------------------------------------------------------------
    // Sets status bits for PatternLoading.
    //-------------------------------------------------------------------------------------------------------
    void SetLoaderStatus (int bits);

    //-------------------------------------------------------------------------------------------------------
    // Reset status bits for PatternLoading.
    //-------------------------------------------------------------------------------------------------------
    void ResetLoaderStatus (int bits) const;
    
    //-------------------------------------------------------------------------------------------------------
    // Get Status Loader Bits
    //------------------------------------------------------------------------------------------------------- 
    XS_PatternLVStatus GetLoaderStatus () const;
    

    //-------------------------------------------------------------------------------------------------------
    // Sets this patterns FromPattern, the pattern that was executed before this one.
    //-------------------------------------------------------------------------------------------------------
    void SetFromPattern (XS_PatternLV *pat) { FromPat  = pat; }
    
    //-------------------------------------------------------------------------------------------------------
    // Initializes this patterns FromPattern to NULL;
    //-------------------------------------------------------------------------------------------------------
    void SetFromPattern () { FromPat = NULL; }
    
    //-------------------------------------------------------------------------------------------------------
    // Return pointer to this Patterns FromPattern.
    //-------------------------------------------------------------------------------------------------------
    XS_PatternLV *GetFromPattern () const { return FromPat; }
    
    //-------------------------------------------------------------------------------------------------------
    // Sets this patterns ToPattern, the pattern that follows this pattern in execution.
    //-------------------------------------------------------------------------------------------------------
    void SetToPattern (XS_PatternLV *pat) { ToPat = pat; }
    
    //-------------------------------------------------------------------------------------------------------
    // Initializes this patterns ToPattern to NULL.
    //-------------------------------------------------------------------------------------------------------
    void SetToPattern () { ToPat = NULL; }
    
    //-------------------------------------------------------------------------------------------------------
    // Returns a pointer to this patterns ToPattern
    //-------------------------------------------------------------------------------------------------------
    XS_PatternLV *GetToPattern () const { return ToPat; }
    
    //-------------------------------------------------------------------------------------------------------
    // Returns this patterns Pmid (pattern memory id)
    //-------------------------------------------------------------------------------------------------------
    int GetPmid () const { return Pmid; }
    
    //-------------------------------------------------------------------------------------------------------
    // Set the Pmid for this pattern, this is called by PSeq_loader.
    //-------------------------------------------------------------------------------------------------------
    void SetPmid (int pmid);
    
    //-------------------------------------------------------------------------------------------------------
    // Returns the offset, number of vectors into the PatternMemory were this pattern is located.
    //-------------------------------------------------------------------------------------------------------
    int GetPmidOffset () const { return PmidOffset; }
    
    //-------------------------------------------------------------------------------------------------------
    // Sets the offset, number of vectors into the PatternMemory were this pattern is located.
    //-------------------------------------------------------------------------------------------------------
    void SetPmidOffset (int offset) { PmidOffset = offset; }
    
    //-------------------------------------------------------------------------------------------------------
    // Returns the location of this load variation 
    //-------------------------------------------------------------------------------------------------------
    int GetPID() const;

    //-------------------------------------------------------------------------------------------------------
    // Set the name of the load variation
    //-------------------------------------------------------------------------------------------------------
    void SetPID (int loc);

    //-------------------------------------------------------------------------------------------------------
    // Returns the physical load address of the patternLV
    //-------------------------------------------------------------------------------------------------------
    int GetPhysicalAddr () const;

    //-------------------------------------------------------------------------------------------------------
    // Returns the physical load address of the patternLV given the pid
    //-------------------------------------------------------------------------------------------------------
    int GetPhysicalAddrPID (int pid) const;


    //-------------------------------------------------------------------------------------------------------
    // Set the physical load address of the patternLV
    //-------------------------------------------------------------------------------------------------------
    void SetPhysicalAddr (int address);

    //-------------------------------------------------------------------------------------------------------
    // Set the physical load address of the patternLV
    //-------------------------------------------------------------------------------------------------------
    void SetPhysicalAddrPID (int address, int pid);

    // --------------------------------------------------------------------------
    // Returns the multiplier for KAP pattern based on hardware restrictions.
    // --------------------------------------------------------------------------
    int  GetKapMultiplier (int min_kap_counts, int rpt_pipeline) const;

    //-------------------------------------------------------------------------------------------------------
    // Returns the multiplier to get the new number of KAP vectors from the
    // given Pat.  Stuffs new_num_vecs with the new number of vectors to be 
    // loaded in the tester.
    //-------------------------------------------------------------------------------------------------------
    int FluffKapNumVectors (int &new_num_vecs) const;

    // --------------------------------------------------------------------------
    // Returns the multiplier for KAP pattern based on hardware restrictions.
    // --------------------------------------------------------------------------
    int GetKapMultiplier () const;
    
    //-------------------------------------------------------------------------------------------------------
    // Load the vector(s) added to mixed signal patterns with KA microinstructions 
    // with data from the first vector(s) of the current KA pattern.
    //-------------------------------------------------------------------------------------------------------
    bool LoadMsdiKATransitionVector (XS_PatternLV* kap_pat);

    //-------------------------------------------------------------------------------------------------------
    // Returns true if the pattern contains any STOP_KA microinstructions
    //-------------------------------------------------------------------------------------------------------
    bool HasStopKA() const;

    //-------------------------------------------------------------------------------------------------------
    // Sets / Gets the Keep Alive pattern currently associated with this pattern, if any
    //-------------------------------------------------------------------------------------------------------
    void SetCurrentKeepAlivePattern(const XS_PatternLV* kap_pattern);
    bool KeepAliveHasChanged(const XS_PatternLV* kap_pattern) const;

    //-------------------------------------------------------------------------------------------------------
    // Notification callback for SyncRef mapping from TrigRefId to PhysicalId
    // The groupid parameter is used to specify which entries are valid. The only
    // entries valid will be the ones whoose global sync refid uses the specified
    // cpgid. This method is only for MSDI patterns.
    //-------------------------------------------------------------------------------------------------------
    void NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& resources);

    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    const std::map<int, std::vector<UTL_PatternTrigger> >& GetSyncRefMapping() { return SyncRefMapping; }

    //-------------------------------------------------------------------------------------------------------
    // Convert the gen_patlv_offset from the generic pattern (this object) into the tester specific
    // pid and physical address. Return true on success.
    //-------------------------------------------------------------------------------------------------------
     bool ConvertGenericOffset(int gen_patlv_offset, int& physical_pid, int& physical_addr);


     bool CheckForcePatternReloadFlag (XS_PatternLVStatus) const;
     void ResetForcePatternReloadFlags (XS_PatternLVStatus) const;

    //-------------------------------------------------------------------------------------------------------
    // Returns a pointer to the TimeSetLookup object for the current context
    //-------------------------------------------------------------------------------------------------------
     XS_TimeSetLookup* GetTimeSetLookup() const;
     
    //-------------------------------------------------------------------------------------------------------
    // Returns a vector of the local cellid data from the Generic Pattern object for the specified
    // source_vec.  The block that is return will contain the source_vec. The block_start_vec
    // and the block_size is also returned. 
    //-------------------------------------------------------------------------------------------------------
    vector<int16> GetGenericPinBlock(int source_vec, int pin, int& block_start_vec, int& block_size);
 
    //-------------------------------------------------------------------------------------------------------
    // Resolve the tester specific labels (labels added by the translator for loops and for splitting
    // between CPM and DPM memory.
    //-------------------------------------------------------------------------------------------------------
    bool ResolveTSLabels(XS_PatternLV* dpm_pat);

    //-------------------------------------------------------------------------------------------------------
    // Load the pattern contents that are dirty
    //-------------------------------------------------------------------------------------------------------
    bool Load(UTL::SITE site, bool complete_load);

    //-----------------------------------------------------------------------------
    // Return whether the dest address is for CPM or DPM
    //-----------------------------------------------------------------------------
    int GetGenericDestAddress(int src_offset, int& destBeginAddr, int& destEndAddr) const;
    int GetGenericOrigAddress(int src_offset, int& orig_start_addr, int& orig_end_addr);
    int GetDestLoadAddress(int destAddress, int& loadBeginAddr, int& loadEndAddr) const;
    int GetBackgroundVectorAddress (int loadAddress);

    const XS_TSMicroRefTable* GetXSMicroRefs() { return XSMicroRefs; }

    //-----------------------------------------------------------------------------
    // Return info on locations in the pattern that contained Select statements. The
    // return vector contains the offset in the patternLV, and the select number. The
    // pid of the pattern object is also returned.
    //-----------------------------------------------------------------------------
    std::vector<XSDspSelectInfo> GetSelectInfo(int& cpmpid, int& dspPinsPgid);

    //-----------------------------------------------------------------------------
    // Adds information for the select statement, the offset and the value.
    //-----------------------------------------------------------------------------
    void AddSelectInfo(int offset, int selectValue);

    //-----------------------------------------------------------------------------
    // Clears the selectInfo data (clear at begining of micro code load).
    //-----------------------------------------------------------------------------
    void ClearSelectInfo();

    //-----------------------------------------------------------------------------
    // For scan patterns this returns the number of pins used in the serial shift.
    //-----------------------------------------------------------------------------
    int GetGlobalScanPinShift() const    { return GlobalMinShiftCount; }

    static int GetPidAddr(int pid);

    //-----------------------------------------------------------------------------
    // update the loop/RPT count in hardware
    //-----------------------------------------------------------------------------
    bool UpdateCounter( UTL_ModCounterStruct const &inData, UTLDigitalSlice &slice, std::vector<int> &sites, unsigned int count, bool isRepeat);

    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    bool VerifyPattern(UTLDigitalSlice slice, int hwType);

#endif // !defined(STAND_ALONE)


    void  AddSectionUsed(int sectid) { revNumber.AddSectionUsed(sectid); }
    void  AddBlockSectionUsed(int sectid) { revNumber.AddBlockSectionUsed(sectid); }
    void SetRevNumberFromContents() { revNumber.SetRevNumberFromContents(); }
    int  GetFileRevisionNumber() { return revNumber.GetFilePatRevsion(); }
    void SerializeRevNumberData(std::vector<unsigned int>& outData) { revNumber.Serialize(outData); }
    void SetupRevisionDataForWrite(int revNumber);
    void SetupRevisionDataForRead(int revNumber);
    int  GetBlockSectionRev(int sectid) { return revNumber.GetFileBlockSectionRevision(sectid); }
    int  GetSectionRev(int sectid) { return revNumber.GetFileSectionRevision(sectid); }
    bool ContainsValidData() { return validData; }
    

    static int GetTesterChannelForSlot(int slot);

    std::vector<int> ReadDpmScanData(int startAddr, int endAddr, std::vector<int> testerChannel);

private:

    bool ReadFileData();
    void Clear();

    bool UpdateSingleCounter(UTLDigitalSlice &slice, int site, unsigned int modify_addr, unsigned int count, bool isRepeat, bool isLoop);


  //================================================================================================
  //  VectorData  load methods
  //================================================================================================

#if !defined(STAND_ALONE)


  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    bool LoadPatternVecs(UTL::SITE  site, 
			 int physical_addr_offset,
			 int Offset, 
			 int block, 
			 int& num_hw_vectors_loaded,
			 bool need_hw_comp_init,
			 bool complete_load = false) const;

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    bool LoadPatternPin(UTL::SITE  site,
			int pin,
			int physical_addr_offset,
			int Offset, 
			int block, 
			int& num_hw_vectors_loaded,
			bool complete_load = false) const;



  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    bool LoadCompletePattern(UTL::SITE site,
			     int physical_addr_offset,
			     bool composite_pattern);
    

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    bool LoadDirtyPins(UTL::SITE site,
		       int physical_addr_offset,
		       bool composite_pattern);

    
  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    int LoadMicroInstBlock(int LoadOffset, 
                           int ExpVecOffset,
			   int block,
                           int& NumExpVecsInBlock) ;
    

    void  LoadCpm(map<int, vector<int16> >& vecData, int offset, int vectorOffset, const UTLSrcPatVarSupport &src_patlv) const;
    void  LoadDpm(map<int, vector<int16> >& vecData, int offset = 0, int vectorOffset = 0, bool useLoadXRef = true) const;
    void  LoadDpmScanData(map<int, vector<int16> >& vecData, int offset) const;

    //-------------------------------------------------------------------------------------------------------
    // Returns true if the specified micro instruction is used in the pattern. This method
    // looks at all the instructions in the MicroInstTable and checks for the specified
    // instruction type. The type paramater is 1, 2, 3, 4, and the value is the instruction
    // bit values ie., EVi_VX6_CPM_JSRI.
    //-------------------------------------------------------------------------------------------------------
    bool ContainsMicroInstr(int type, int type_value) const;

    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    bool RunningOnHW();

    //
    // Build the data structures which contain the scan configuration for this pattern
    int GenerateScanShiftData(int boardSlot,
                      const std::set<int> &scanPinsForSlot,
                      XS_ScanHardwareMode shift_mode,
                      ScanShiftData& scanShiftData,
                      int& max_pins_per_card) const;
    void LoadInitialDpmosVec() const;
    void LoadScanData(int pin = -1) const;
    void InsertScanDataMicroinstructions(const std::vector<XSmicro_instr_id>& microids, int Offset, std::vector<XSmicro_instr_id>& microidsWithScan);
    void BuildScanLoadXref();

public:
    //-------------------------------------------------------------------------------------------------------
    // Returns filtered list of pins in terms of the pgids for this pattern (XS digital pins only, no NULL pins)
    //-------------------------------------------------------------------------------------------------------
    const std::vector<int>& GetPinPgidList() const;
    //-------------------------------------------------------------------------------------------------------
    // Returns filtered list of pins in terms of the pgids for the specified PinML 
    // (XS digital pins only, no NULL pins)
    //-------------------------------------------------------------------------------------------------------
    std::vector<int> GetFilteredPgidPins( const UTL::PinML& pinml_pins);

    void ScanSetup();
    void LoadScanSetup() const;
    std::vector<int> GetScanShiftOrder (int boardSlot, int boardChannel) const;
    std::vector<int> GetScanShiftOrder (UTL::PinM pin, UTL::SITE site) const;
    bool HasScanConfiguration() const { return (!SlotToScanShiftDataMap.empty()); }
    bool HasCompatibleScanConfiguration(const XS_PatternLV *otherPatlv) const;
    const ScanConfiguration &GetScanConfiguration() const { return SlotToScanShiftDataMap;}
    UTL::PinML GetScanPins() const { return PatLV.GetSourcePatLV().GetScanPins(); }

    // Given a physical DPM address that falls within a scan chain, return the index
    // of the scan chain within the pattern and the offset into the scan chain at the 
    // start of the vector. Returns false is the address does not fall within a scan
    // chain in this pattern.
    bool GetScanBit(int physicalAddress, int& scanChain, int& scanChainOffset, int &scanCycleCount) const;

    const uint64_t GetTCValue() const { return (m_TC); }

    unsigned int  GetPatternLoadCount() const { return m_PatternLoadCount; }
    unsigned int  GetPatternDataTransactionCount() const { return m_PatternDataTransactionCount; }

private:
#endif // !defined(STAND_ALONE)

    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    void InitTranslation();

    //-----------------------------------------------------------------------------
    // Return corresponding source pattern offset for given tester pattern offset
    //-----------------------------------------------------------------------------
    int GetGenericSourceAddress(int dest_offset);
 protected:


 protected:
    int PatLVId;
    UTLInstrPatVarSupport    PatLV;
    XSPatWS::XS_PatternWorkSpace*     PatternWorkSpace;


 private: 

    uint64_t                          m_TC;
    XS_PatternLV*                     FromPat;
    XS_PatternLV*                     ToPat;
    int32_t                           Pmid;
    int32_t                           PmidOffset;
    VInt2dArray*                      ResolvedSyncRefs;   // mapping between GlobalSyncRefId and physical id.
    int32                             Pid; 
    XSGenericPatXref*                 XSXref;
    XS_TSMicroRefTable*               XSMicroRefs;
    XS_TSLabelTable*                  XSLabelTable;
    std::vector<int>                  pinlist;            // list of pins to be loaded (filtered)
    std::vector<int>                  signalHeaderPinlist;// list of pins in the pattern file
    int32                             PhysicalAddr;
    int                               LoaderStatus;
    std::map<int, std::vector<UTL_PatternTrigger> >  SyncRefMapping;
    int                               PatternSize;
    int                               PatternCount;    // DPM pattern count, cpm patterns will be 0.
    vector<int>                       StopKAVectors;   // vector of vector numbers containing STOP_KA instructions
    const XS_PatternLV*               CurrentKeepAlivePattern; // currently associated keep alive pattern, if any
    const XS_PatternLV*               TransitionVecKapPattern; // KAP patttern used to create transition vector (for using STOP_KA)
    std::vector<XSDspSelectInfo>      DspSelectInfo;
    std::map<int, std::set<int> >     SlotToScanPinsSetMap;    // map from board slot to a set of board channels which have scan data
    ScanConfiguration                 SlotToScanShiftDataMap;  // map from board slot to the scan shift configuration
    std::map<int,int>                 TesterChannelToPgidMap;  // tester channel pgid lookup for scan pins
    std::map<int, std::pair<XSStopType, int> > StopLocations;  // map from CPM location to type and generic location of Stop instructions
    XSRevNumber                       revNumber;               // revision numbers of gx translation
    bool                              validData;               // set to false if construtor or remap fails and read contains invalid data.


    // lookup struct to help us reverse engineer datalog info
    struct ScanVectorInfo
    {   // this is information relevant to a loaded scan vector (i.e. a scan chain broken into loaded vectors)
        int m_scanChain;      // scan chain index to which the scan vector belongs
        int m_scanOffset;     // offset into the scan chain at the start of this scan vector
        int m_scanStartCycle; // cycle count in the pattern execution at the start of this scan vector
        ScanVectorInfo (int scanChain, int scanOffset, int scanStartCycle) : 
            m_scanChain(scanChain), m_scanOffset(scanOffset), m_scanStartCycle(scanStartCycle) {}
    private:
        ScanVectorInfo () {}
    };
    std::map<int, ScanVectorInfo > LoadOffsetToScanVectorInfoMap; // map from the load offset of a vector to scan VectorInfo
    int                               GlobalMinShiftCount;     // the minimum shift count across all boards
    TSPatternAddrXref                 LoadXref;
    typedef std::map<std::pair<unsigned int /*site*/, unsigned int /*addr*/>,int /*loop/RptCount */>  CountMapType;   

    CountMapType m_LoopMap;
    CountMapType m_RptMap; 
    unsigned int m_PatternLoadCount;
    unsigned int m_PatternDataTransactionCount;

    std::map<int, std::map<int, std::map<int, unsigned char>>> m_ltsaMapping;
    std::map<int, unsigned8> m_periodLtsaMapping;


    void UpdateGlobalMapping(XS_TimeSetLookup* timeset_lookup, UTLSrcPatVarSupport& utlSrcPat, std::vector<int>& validPins);
    bool GlobalMappingModified(XS_TimeSetLookup* timeset_lookup);
};


class XS_NormPatternLV : public XS_PatternLV {

 public:
    XS_NormPatternLV(int patlvid);
    XS_NormPatternLV();
    virtual ~XS_NormPatternLV();

#if !defined(STAND_ALONE)

    //================================================================================================
    //  Period Timset load methods
    //================================================================================================

    virtual bool LoadWFRefs () const;
    
 protected:
    
    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    void TranslateAndLoadWFRefs(const vector<int> &buff, const vector<unsigned8> &GlobalTS, int Offset, int mem_type, bool useLoadXRef) const;
    
    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    int LoadWFRefData(int block, int Offset, int mem_type, const std::vector<unsigned8> &GlobalTS) const;
     

#endif // !defined(STAND_ALONE)
    

    

 private:
};



class XSPatLookupId {
 public:
    XSPatLookupId(UTLPatternSupport tipat,  int pcontent,  UTLDigitalSlice pslice) 
        {
            _slice = pslice;
            _tipatid = (int)tipat;
            _content = pcontent;
        } 

    XSPatLookupId(int64 dataValue) {data = dataValue; }

        ~XSPatLookupId() {}

        boolean operator<(const XSPatLookupId &other) const { return (data < other.data); }
        boolean operator==(const XSPatLookupId &other) const { return (data == other.data); }
        operator int64() const { return data; }

 private:

   union {
       struct {
           unsigned int _slice;
           unsigned int _tipatid:30;
           unsigned int _content:2;
       };
       int64 data;
   };
};


class XS_PatternLVManager{
   public:
        ~XS_PatternLVManager();

        // returns singleton instance
        static XS_PatternLVManager * Instance(); 

        // get PatternLV instance for plvid, or create one if necessary
        XS_PatternLV * GetPatternLV(int plvid);
        // get PatternLV that matches these criteria. Slice is optional. If slice is not specified
        // and there is more than one, this function returns the first one in the list.
        XS_PatternLV * GetPatternLV(const char* name, int patContent, UTLDigitalSlice slice);
        // get PatternLV that matches these criteria. Slice is optional. If slice is not specified
        // and there is more than one, this function returns the first one in the list.
        XS_PatternLV * GetPatternLV(UTLPatternSupport patSupport, int patContent, UTLDigitalSlice slice);

#if !defined(STAND_ALONE)

	// Store XS_PatternLV indexed by pid
	void SetPatternPid(int pid, XS_PatternLV* xs_plv);

	// get pointer to XS_PatternLV instance indexed by pid
	XS_PatternLV* GetPatternPid(int pid);
#endif // !defined(STAND_ALONE)
    // sbadalya 157757 05-26-2015
	// remove the patternlv object from the manager and destruct
	// the XS_PatternLV object.
	void DeletePatternLV(unsigned int patlvid);

        const ScanConfiguration& GetLoadedScanConfiguration() const;
        void ClearLoadedScanConfiguration();
        void SetLoadedScanConfiguration(const ScanConfiguration& scanConfiguration);


   private:
        XS_PatternLVManager();
        static XS_PatternLVManager * m_instance;
        std::vector<XS_PatternLV*>  m_patlvidArray; // Indexed by PatternLVID
	std::vector<XS_PatternLV*>  m_pidArray;     // Indexed by PID
        ScanConfiguration m_loadedScanConfiguration;
        std::map<XSPatLookupId, XS_PatternLV*> m_patLookup;
        std::map<int, int64> m_LookupIdToPatlvId;
};


//======================================================================================================


class XS_TSLabelTable {
 public:
    XS_TSLabelTable();
    ~XS_TSLabelTable();
    
    void AddLabel(const std::string label_name, int label_offset);
    int  GetLabelLoc(const std::string label_name);
    void DebugDump(FILE* file, int indent);
    void Serialize(std::vector<int>& out_data) const;
    void Deserialize(std::vector<int>& serialized_data);
    void Clear();
    int  GetNumLabels() { return label_lookup.size(); }
 private:
    
    std::map <std::string, int>  label_lookup;
};

//======================================================================================================

enum XS_MicroInstRefType {
    XS_RefIntenalLabel,
    XS_RefExternalLabel,
};

class XS_PatternLV;

class XS_TSMicroRefTable {
 public:
    XS_TSMicroRefTable();
    ~XS_TSMicroRefTable();

    bool AddRef(int offset, XS_MicroInstRefType type, const std::string refname);
    bool ResolveRefs(XS_PatternLV* cpm_pat, XS_PatternLV* dpm_pat);
    int GetNumReferences() const;
    XS_PatternLV* GetReferenceInfo(int ref_index, int& ref_offset, int& resolved_offset) const;
    void DebugDump(FILE* file, int indent) const;
    void Serialize(std::vector<int>& out_data) const;
    void Deserialize(std::vector<int>& serialized_data);
    void Clear();


 private:

    bool refs_resolved;
    std::vector<int>                 ref_location;
    std::vector<int>                 resolved_addr;
    std::vector<XS_MicroInstRefType> ref_type;
    std::vector<std::string>         ref_label;
    std::vector<XS_PatternLV*>       resolved_pat;
};


//======================================================================================================


// ---------------------------------------------------------------------------
// UTLPatternMicroInstrData class - Class for source pattern micro-instruction data 
// model support.
// ---------------------------------------------------------------------------
class XSPatternMicroInstrData {
public:
    XSPatternMicroInstrData();	
    ~XSPatternMicroInstrData();	
    void Clear();

    XSPatternMicroInstrData& operator=(const XSPatternMicroInstrData& ot);
    bool operator==(const XSPatternMicroInstrData& ot) const;
    bool operator< (const XSPatternMicroInstrData& ot) const;

    unsigned int GetInstr() const; 
    unsigned int GetType3Instrs() const;
    unsigned int GetType4Instrs() const;
    unsigned int GetValue() const;

    void SetInstr(int type1);
    void SetType3Instrs(int type3);
    void SetType4Instrs(int type4);
    void SetTrigUsed(const VBitArray &val);
    void SetInitUsed(const VBitArray &val);
    void SetStartUsed(const VBitArray &val);
    void SetNextUsed(const VBitArray &val);
    void SetHoldUsed(const VBitArray &val);
    void SetStartUsedB(const VBitArray &val);
    void SetNextUsedB(const VBitArray &val);
    void SetHoldUsedB(const VBitArray &val);
    void SetValue(unsigned int value);
    void SetLabelName(const char*);

    std::string GetInstStr() const;

    bool IsNOP() const;
    bool IsRptWithOther() const;
    bool ContainsLC() const;
    bool ContainsLCR() const;
    
    VBitArray& GetNextUsed();
    VBitArray& GetHoldUsed();
    VBitArray& GetStartUsed();
    VBitArray& GetTrigUsed();
    VBitArray& GetInitUsed();
    

    bool ContainsSyncTrigger() const { return trigused.LargestDefined() >= 0; }
    bool ContainsSyncInit() const    { return initused.LargestDefined() >= 0; }
    bool ContainsStart() const       { return startused.LargestDefined() >= 0; }
    bool ContainsNext() const        { return nextused.LargestDefined() >= 0; }
    bool ContainsHold() const        { return holdused.LargestDefined() >= 0; }
  
    const char* GetLabelName() const { return labelname.c_str(); }
    int GetLabelOffset() const       { return labeloffset; }

    void Serialize(std::vector<int>& outdata) const;
    void Deserialize(std::vector<int>& data, int& start_index);
    void DebugDump(FILE* file, int indent) const;
    
 private:
    
    friend class UTLSrcPatVarSupport;
    
    unsigned int	 	  instr;
    unsigned int	 	  instr3;
    unsigned short		  instr4;
    unsigned int	          value;
    
    VBitArray                     trigused;  // contains bit fields for each TriggerRefId that is used in a EVTRIG trefname instr
    VBitArray                     initused;  // contains bit fields for each TriggerRefId that is used in a EVSYNC trefname instr
    VBitArray                     startused; // contains bit fields for each DspControlId that is used in a START dspcontrolref instr
    VBitArray                     nextused;  // contains bit fields for each DspControlId that is used in a NEXT dspcontrolref instr
    VBitArray                     holdused;  // contains bit fields for each DspControlId that is used in a HOLD dspcontrolref instr
    std::string                   labelname;
    int                           labeloffset;
    
};

//======================================================================================================

class XS_MicroInstTable {
 public:
    
    XS_MicroInstTable();
    ~XS_MicroInstTable();
    
    void Clear();
    int GetNumMicroInstrs() const;
    const XSPatternMicroInstrData* GetMicroInstData(int microid) const;
    int SubmitMicroInst(const XSPatternMicroInstrData& micro_instr);
    void DebugDump(FILE* file, int indent) const;
    void Serialize(std::vector<int>& out_data) const;
    void Deserialize(std::vector<int>& serialized_data);
    
 private:
    std::map<XSPatternMicroInstrData, int> MicoInstrsLookup;
    std::vector<XSPatternMicroInstrData*> MicroIdData;
};


class XS_MicroInstDataManager{
 public:
    ~XS_MicroInstDataManager();
    
    // returns singleton instance
    static XS_MicroInstDataManager * Instance(); 
    
    // get PatternExec instance for pId, or create one if necessary
    XS_MicroInstTable* GetMicroInstTable(int patlvid);
    
 private:
    XS_MicroInstDataManager();
    
    static XS_MicroInstDataManager * m_instance;
    std::map<int, XS_MicroInstTable*>  MicroInstTables;
};

//======================================================================================================

