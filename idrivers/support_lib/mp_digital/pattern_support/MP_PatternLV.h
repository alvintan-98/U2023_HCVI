//
// Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
// Module: MP_PatternLV.h
// Created: Jan 21, 2013
// Description:
//

#pragma once

// *****************************************************************************
// MP_PatternLV.h
// *****************************************************************************

#include "support_lib/mp_digital/pattern_support/MP_Opcode.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_ResourceAllocator.h"
#include <vector>
#include "TS_PatternSupport.h"

class MP_Pattern;

using namespace MP_OPCODE;

#define MP_BLOCK_VECTOR_COUNT	8192
#define MP_RPTI_LOOKUP_LEN	1024
#define MP_MAX_32_BIT_VALUE     0xFFFFFFFF  // creates an infinite loop
#define MP_MAX_REPEAT_VALUE     1048574  // largest RPT operand supported in HW = 1048576 - 2 = 0xFFFFE
#define MP_MAX_REPEATI_VALUE    0x7FFFFFFF  // largest RPTI operand supported in HW 2^31-1 = 2147483647 (limited by software)
#define MAX_SIGNAL_ID_SIZE      4096

#define MP_MAX_KAP_VECTORS      256

#define PARALLEL_GWID_TABLE_ENTRIES 4096
#define SCAN_GWID_TABLE_ENTRIES 256

// Pattern content type value for MP_PatternLV objects. Value is 4 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int MP_PAT = 4;


#ifndef UNIT_TEST
enum UNAM_DIR {  
    UNAM_DIR_UNDEF,
    UNAM_DIR_INPUT,
    UNAM_DIR_OUTPUT,
    UNAM_DIR_MASK,
    UNAM_DIR_BOTH,
    UNAM_DIR_LAST
};
#endif


enum MP_PatternLVStatus {
    MP_StaleVectors  =		0x1,    /* Need servicing on vector loader */
    MP_StaleUIRefs   =		0x2,	/* Need servicing on uinst loader */
    MP_StaleUI   =		0x4,	/* Need servicing on uinst loader */
    MP_StaleWFRefs   =		0x8,	/* Need servicing on WID loader */
    MP_PatternStale  =		(MP_StaleVectors | MP_StaleUI | MP_StaleUIRefs | MP_StaleWFRefs),
    MP_PatternLoaded =		0x200,	/* Pattern is loaded into tester memory */
    MP_InitialLoad =            0x1000, /* This bit will be set if this is the initial pattern load */
};


struct MP_PatLabelOffset {
    int label_offset;
    int generic_offset;
};

struct MP_PatScanChainData {
    MP_PatScanChainData():
        chainId(0),
        numPins(0),
        blockVectorData1(NULL),
        blockVectorData2(NULL),
        scanPinLoc1(-1),
        scanPinLoc2(-1) {}


    MP_PatScanChainData(const MP_PatScanChainData& other):
        chainId(other.chainId),
        numPins(other.numPins),
        blockVectorData1(other.blockVectorData1),
        blockVectorData2(other.blockVectorData2),
        scanPinLoc1(other.scanPinLoc1),
        scanPinLoc2(other.scanPinLoc2) {}

    ~MP_PatScanChainData() {}

    int chainId;
    int numPins;
    short int* blockVectorData1;
    short int* blockVectorData2;
    int scanPinLoc1;
    int scanPinLoc2;
};


enum MP_WSComponetType {
     MP_WS_VECID,
     MP_WS_MICROID,
     MP_WS_INDIRECT,
     MP_WS_PIN_DATA
 };

// define the order of each group of data stored in TS Blocks
enum MP_WSGlobalType {
   MP_BLOCK_DATA_SIZE,
   MP_BLOCK_DATA,
   MP_LAST_BLOCK_SECTION,
   MP_PATTERN_SIZE = 0,
   MP_GLOBAL_DATA_SIZE,
   MP_GLOBAL_DATA,
   MP_UNUSED1,
   MP_UNUSED2,
   MP_UNUSED3,
   MP_UNUSED4,
   MP_INDIRECT_DATA_SIZE,
   MP_INDIRECT_DATA,
   MP_ALIGN_REF_USAGE_DATA_SIZE,
   MP_ALIGN_REF_USAGE_DATA,
   MP_REVISION_DATA_SIZE,
   MP_REVISION_DATA,
   MP_LAST_DATA_SECTION,
};


class MPRevNumber : public TSRevNumber {
 public:
    MPRevNumber();
    ~MPRevNumber();
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions();

 private:
};


class MP_ScanSetup;

typedef std::map<std::string, std::vector<int> > AlignMap;
typedef std::pair<std::string, std::vector<int> > AlignPair;

class MP_AlignRefUsage
{
    public:
        MP_AlignRefUsage();
        ~MP_AlignRefUsage();
        AlignMap &GetAlignRefLocations();
        void AddAlignRefLoc(const char *alignRefName, int vectorOffset);
        void Serialize(std::vector<int>& outData);
        void Deserialize(std::vector<int>& serializedData);
        void DebugDump(FILE* file, int indent);

    private:
        AlignMap  alignRefLocations;
};

enum MPSPMatchMode_t {
    MP_SPMatchNone,
    MP_SPMatchCMP,
    MP_SPMatchCMP_DRV
};

class MP_GlobalData
{
    private:
        union  MP_Flags // TODO: replace union with class
        {
            unsigned int all;
            // global flags will be saved in TSBlockData at the end of vector translation
            struct GlobalFlags {
                unsigned int Cond           : 1;    // TRUE -> if COND micro instruction encountered
                unsigned int SetFlag        : 1;    // TRUE -> if SET_FLAG micro instruction encountered
                unsigned int ResetFlag      : 1;    // TRUE -> if CLR_FLAG micro instruction encountered
                unsigned int Jump           : 1;    // TRUE -> if Jump micro instruction encountered
                unsigned int CondJump       : 1;    // TRUE -> if Cond Jump micro instruction encountered
                unsigned int JumpKA         : 1;    // TRUE -> if Jump KA micro instruction encountered
                unsigned int EndLoopCPU     : 1;   	// TRUE -> if ENDLOOP_CPU micro instruction encountered
                unsigned int CEndLoop       : 1;    // TRUE -> if Cond End loop micro instruction encountered
                unsigned int ScopeTrig      : 1;    // TRUE -> if Scope trigger micro instruction encountered
		unsigned int SPMatchMode    : 2;    // SPMatchMode
                unsigned int SpareBits      : 21;  	// Extra
            } MP;

            void Clear() { all = 0; }
        };

        enum {
            COND_BIT_LOC,
            SET_FLAG_BIT_LOC,
            RESET_FLAG_BIT_LOC,
            COND_JUMP_BIT_LOC,
            JUMP_KA_BIT_LOC,
            COND_END_LOOP_BIT_LOC,
            SCOPE_TRIG__BIT_LOC,
            MAX_BIT_LOC
        } BIT_FIELD_LOC;

   protected:
        MP_Flags	flags;

    public:
        MP_GlobalData();
        virtual ~MP_GlobalData();

        // Returns count for vector types seen.
        unsigned int GetNumMatchVectors() { return matchVectorCount; }
        unsigned int GetNumStopFailVectors() { return stopFailVectorCount; }
        unsigned int GetNumCaptureVectors() { return captureVectorCount; }

        // Keep track of vector location where micro instructions were seen.
        void AddMatchVector(unsigned int location, unsigned int repeatValue);
        void AddStopVector(unsigned int location);
        void AddStopFailVector(unsigned int location);
        void AddStopKAVector(unsigned int location);
        void AddCaptureVector(unsigned int location);
        void AddLoopStartEnd( unsigned int startLocation, unsigned int endLocation )
        {
           loopStartMap.insert(std::pair<unsigned int, unsigned int>(startLocation, endLocation ) );
        }


	void SetSPMatchMode(MPSPMatchMode_t spmatch_mode) { flags.MP.SPMatchMode = spmatch_mode; }
	MPSPMatchMode_t GetSPMatchMode() const { return (MPSPMatchMode_t)flags.MP.SPMatchMode; }


        //Returns the size of a buffer in bytes required to store the whole object
        unsigned int GetBufSize();
        void Serialize(unsigned int *buf, bool bWrite = false);
        void SetBytesRead(unsigned int bytesLoaded) { bytesRead = bytesLoaded; }

	void clear();
        void print();

        // Flag methods
        void Cond(int val) { flags.MP.Cond = val; }
        int  Cond() const  { return flags.MP.Cond; }
        void SetFlag(int val) { flags.MP.SetFlag = val; }
        int  SetFlag() const { return flags.MP.SetFlag; }
        void ResetFlag(int val) { flags.MP.ResetFlag = val; }
        int  ResetFlag() const { return flags.MP.ResetFlag; }
        void Jump(int val) { flags.MP.Jump = val; }
        int  Jump() const { return flags.MP.Jump; }
        void CondJump(int val) { flags.MP.CondJump = val; }
        int  CondJump() const { return flags.MP.CondJump; }
        void JumpKA(int val) { flags.MP.JumpKA = val; }
        int  JumpKA() const { return flags.MP.JumpKA; }
        void EndLoopCPU(int val) { flags.MP.EndLoopCPU = val; }
        int  EndLoopCPU() const { return flags.MP.EndLoopCPU; }
        void CEndLoop(int val) { flags.MP.CEndLoop = val; }
        int  CEndLoop() const { return flags.MP.CEndLoop; }
        void ScopeTrig(int val) { flags.MP.ScopeTrig = val; }
        int  ScopeTrig() const { return flags.MP.ScopeTrig; }

        void DebugDump(FILE* file, int indent);

        std::map<unsigned int, unsigned int> loopStartMap;

    private:
        MP_GlobalData(const MP_GlobalData& obj);
        MP_GlobalData& operator = (const MP_GlobalData& obj);

        //if adding members  - be sure to return the correct size

        int missingCaptureData;
        int missingFlagData;
        unsigned int bytesRead;

        unsigned int stopVectorCount; //the number of stop vectors
        std::vector<int> stopVectorLoc;

        unsigned int captureVectorCount; //the number of vectors with a capture reference
        std::vector<int> captureVectorLoc;

        unsigned int stopFailVectorCount; //the number of stop fail vectors
        std::vector<int> stopFailVectorLoc;

        unsigned int stopKAVectorCount; //the number of stop_KA vectors
        std::vector<int> stopKAVectorLoc;

        unsigned int matchVectorCount; //the number of match vectors
        std::vector<int> matchVectorLoc;

        std::vector<int> matchVectorRpt;
};

class MP_RptIUsage
{
    public:
       MP_RptIUsage();
       MP_RptIUsage(std::map<unsigned int, std::vector<int> > rptiTable);
      ~MP_RptIUsage();
       bool AddRptIEntry (unsigned int rptValue, int vectorOffset, unsigned int *entryIndex);
       bool RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr);
       unsigned int GetRptIEntry(unsigned int entryIndex) { return repeats[entryIndex]; }
       void SerializeRptI(std::vector<unsigned int>& outData);
       void DeserializeRptI(std::vector<unsigned int> & serializedData);
       void DebugDump(FILE* file, int inddent); 
       void GetRptIUsage(std::map<unsigned int, std::vector<int>  >&table);
       const std::map<unsigned int, std::vector<int> > &GetRptIUsage() const;
       void ClearRptIUsage();
       unsigned int GetNumOfRptIUsage();

    public:
       std::map<unsigned int, std::vector<int> > rptILocations;
       std::vector<unsigned int> repeats;

};

enum  MP_InstFlags_t {
    MPInstNoFlags = 0,
    MPInstMatchPipeline = 0x00000001,
};

class MP_InstrDataRec
{
    public:
        MP_InstrDataRec();
        MP_InstrDataRec(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx);
        ~MP_InstrDataRec();
        MP_InstrDataRec(uint32_t microInstr, unsigned int srcVecId);

        void SetVectorId(unsigned int vecId);

        unsigned int GetMicroInstr() { return microInstr & 0xFFFF ; }

        bool GetOperand(unsigned int *pValue);
        bool SetOperand(unsigned int value);

        bool GetOpcode(unsigned int *pValue);
        bool SetOpcode(unsigned int value);

        bool GetCondition(unsigned int *pValue);
        bool SetCondition(unsigned int value);

        bool GetDataCaptureCtrl(unsigned int *pValue);
        bool SetDataCaptureCtrl(unsigned int value);

        bool GetFailCaptureCtrl(unsigned int *pValue);
        bool SetFailCaptureCtrl(unsigned int value);

	bool ContainsMatchPipeline();
	void SetContainsMatchPipelineFlag(bool value);

        void Save(unsigned int *& buf) const;
        void Load(unsigned int *& buf);
        void Clear();


        // used internally
        //void GetFlag(unsigned int *pDspCtrl, unsigned int *pRspCtrl, unsigned int *pFailCnt, unsigned int *pScopeTrig, unsigned int *pTsuArm, unsigned int *pFreqMeasTrig, unsigned int *pDataCaptureCtrl, unsigned int *pHistCaptureCtrl);
        //void SetFlag(unsigned int dspCtrl, unsigned int rspCtrl, unsigned int failCnt, unsigned int scopeTrig, unsigned int tsuArm, unsigned int freqMeasTrig, unsigned int dataCaptureCtrl, unsigned int histCaptureCtrl);

    private:
        uint32_t microInstr;
        unsigned int srcVecId;
	MP_InstFlags_t instrFlags;

        bool GetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int * pValue);
        bool SetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int value);
        uint32_t SetBit(uint32_t val, unsigned int bitIndex) { uint32_t one = 1; return val |= (one << bitIndex); }
        bool BitIsSet(uint32_t val, unsigned int bitIndex) { uint32_t one = 1; return val & (one << bitIndex); }
        uint32_t ClearBit(uint32_t val, unsigned int bitIndex) { uint32_t one = 1; return val &= ~(one << bitIndex); }
        uint32_t ToggleBit(uint32_t val, unsigned int bitIndex) { uint32_t one = 1; return val ^= (one << bitIndex); }

};

class MP_InstrData
{
    public:
        MP_InstrData(unsigned int size = MP_BLOCK_VECTOR_COUNT);
        virtual ~MP_InstrData();

        unsigned int GetElemCount() { return records.size(); }
        void AddElement(const MP_InstrDataRec& elem) { records.push_back(elem); }
        MP_InstrDataRec& GetLastElement() { return records.back(); }
        // Destructive call - causes last element to be removed from class.
        bool ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int numInstructions = 1);
        void Serialize(unsigned int *buf, bool bWrite = false);
        //getElem
        //Returns the size of a buffer in bytes required to store the whole object
        unsigned int GetBufSize();
	void RemoveLastElement() { records.pop_back(); }

        //returns the number of preallocated elements.
        //unsigned int GetSize(){ return microInstr.size();}
        MP_InstrDataRec& operator [] (int vectorIdx);
        void Print();

    private:
        MP_InstrData(const MP_InstrData& obj);
        MP_InstrData& operator = (const MP_InstrData& obj);

        //if adding members  - be sure to return the correct size
        //unsigned int size;
        std::vector<MP_InstrDataRec> records;
        unsigned int elemCount; //the number of elements in the arrays. ( number of destination instructions)
};


typedef std::vector<int> IOSMapEntry;
typedef std::vector<IOSMapEntry> IOSMapTable;

class MP_PatternLV
{

    // Currently here to compile until WFCompiler is ready. 
    typedef std::vector < LTXC::MP::MP_DataLookUp > DataLookUpTable; 


   public:
        MP_PatternLV(int patlvid);

        virtual ~MP_PatternLV();

        //-------------------------------------------------------------------------------------------------------
        // Returns name of the pattern object.
        //-------------------------------------------------------------------------------------------------------
        const char* GetName() const;


        //-------------------------------------------------------------------------------------------------------
        // Return the number of uncompressed vectors for this pattern.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternSize() const { return patternSize; }

        //-------------------------------------------------------------------------------------------------------
        // Return the number of uncompressed vectors for this pattern.
        //-------------------------------------------------------------------------------------------------------
        void SetPatternSize(int patsize) { patternSize = patsize; }

        //-------------------------------------------------------------------------------------------------------
        // TODO:  Move support down from Envision layer.
        // Sets status bits for Pattern Loading.
        //-------------------------------------------------------------------------------------------------------
        void SetLoaderStatus(int bits);

        //-------------------------------------------------------------------------------------------------------
        // TODO:  Move support down from Envision layer.
        // Reset status bits for Pattern Loading.
        //-------------------------------------------------------------------------------------------------------
        void ResetLoaderStatus(int bits);

        //-------------------------------------------------------------------------------------------------------
        // TODO:  Move support down from Envision layer.
        // Reset status bits for Pattern Loading.
        //-------------------------------------------------------------------------------------------------------
        void MarkPatternForReload();

	//-------------------------------------------------------------------------------------------------------
	// Reloads the contents of the object from the upf file.
        //-------------------------------------------------------------------------------------------------------
	void RemapPattern();



        //-------------------------------------------------------------------------------------------------------
        // TODO:  Move support down from Envision layer.
        // Set vectors stale.
        //-------------------------------------------------------------------------------------------------------
        void ResetForcePatternReloadFlags(/*MP_StaleVectors*/);


        //-------------------------------------------------------------------------------------------------------
        // Returns the Id for this Pattern  object.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternLVId() { return patLVId; }

        //-------------------------------------------------------------------------------------------------------
        // Returns the parallel pattern ID of this load variation
        //-------------------------------------------------------------------------------------------------------
        int GetParallelPID() const;

        //-------------------------------------------------------------------------------------------------------
        // Returns the scan pattern ID of this load variation
        //-------------------------------------------------------------------------------------------------------
        int GetScanPID() const;

        //-------------------------------------------------------------------------------------------------------
        // Set the parallel pattern ID of the load variation.
        //-------------------------------------------------------------------------------------------------------
        void SetParallelPID (int pid);

        //-------------------------------------------------------------------------------------------------------
        // Set the scan pattern ID of the load variation.
        //-------------------------------------------------------------------------------------------------------
        void SetScanPID (int pid);

        //-------------------------------------------------------------------------------------------------------
        // Returns the physical load address of the parallel pattern for the load variation
        //-------------------------------------------------------------------------------------------------------
        unsigned int GetParallelPhysicalAddress() const;

        //-------------------------------------------------------------------------------------------------------
        // Set the physical load address of the parallel pattern for the load variation
        //-------------------------------------------------------------------------------------------------------
        void SetParallelPhysicalAddress(unsigned int physical_address);


        //-------------------------------------------------------------------------------------------------------
        // Set the physical load address of the scan pattern for the load variation
        //-------------------------------------------------------------------------------------------------------
        void SetScanPhysicalAddress(unsigned int physical_address);

        //-------------------------------------------------------------------------------------------------------
        // Dump contents of the object.
        //-------------------------------------------------------------------------------------------------------
        void DebugDump(FILE* file, int indent);


        //-----------------------------------------------------------------------------
        //  Create GlobalData data for stream of ints.
        //-----------------------------------------------------------------------------
        void DeserializeGlobalData(const std::vector<unsigned int>& data);

        //-----------------------------------------------------------------------------
        // Add entry in the Xref object.
        //-----------------------------------------------------------------------------
        void AddMainXrefEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index);

        //-----------------------------------------------------------------------------
        //-----------------------------------------------------------------------------
        void NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& resouces);

        //-------------------------------------------------------------------------------------------------------
        // Convert the AlignRefUsage Data into a stream of ints.
        //-------------------------------------------------------------------------------------------------------
        void SerializeAlignRefUsageData(std::vector<int>& data);

 
        //-----------------------------------------------------------------------------
        // Add location to the AlignRefUsage data.
        //-----------------------------------------------------------------------------
        void AddAlignRefLoc(const char*, int vector_offset);

        //-----------------------------------------------------------------------------
        // returns number of AlignRef locations
        //-----------------------------------------------------------------------------
        int GetNumAlignRefUsageLocs() const;


        //-----------------------------------------------------------------------------
        //void NotifyAlignRefMapping(int alignRefId, const std::vector<int>& resouces);
        //-----------------------------------------------------------------------------



        //-------------------------------------------------------------------------------------------------------
        // Repeat Indirect Table methods
        //-------------------------------------------------------------------------------------------------------
        bool AddRptIEntry(unsigned int rptvalue, int vectorOffset, unsigned int *entryIndex);
        unsigned int GetRptIEntry(unsigned int operand, const std::map<unsigned int, int> &globalRptIAddr);
        unsigned int GetRptIByIndex(unsigned int entryIndex);
        bool RemoveRptIEntry(unsigned int rptValue, unsigned int vecAddr);
        void SerializeRptIUsageData(std::vector<unsigned int>& data);
        unsigned int GetNumRptIUsage() { return (rptIUsage) ? rptIUsage->GetNumOfRptIUsage() : 0; }
        int GetRptIUsageData();
        // void GetRptILookupTable(std::map<unsigned int, std::vector<int> >& rptiTable);
        const std::map<unsigned int, std::vector<int> > &GetRptILookupTable() const;

        void InitTranslation();
                                                                       

        //-----------------------------------------------------------------------------
        // Return corresponding source pattern offset for given tester pattern offset
        //-----------------------------------------------------------------------------
        int GetGenericSourceOffset(int dest_offset, const UTLDigitalSlice &slice);

        //-----------------------------------------------------------------------------
        // Return corresponding tester offset(es) for given source offset
        //-----------------------------------------------------------------------------
        int GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset);

        //-----------------------------------------------------------------------------
        // Get the global trans data.
        //-----------------------------------------------------------------------------
        int GetGlobalData();

	MPSPMatchMode_t GetSPMatchMode() const { return globalData.GetSPMatchMode(); }

#if !defined(STAND_ALONE)
        //-----------------------------------------------------------------------------
        // Build the Parallel GWID lookup table.
        // 4kx1 in size; uses lcellid to reference 1 bit of pattern data contained in table.
        // Used by pattern HW decompress.
        //-----------------------------------------------------------------------------
        bool BuildParallelGWIDTable(int signalCount, UTLSrcPatVarSupport &utlSrcPat,
            const DataLookUpTable &dataLookup, std::vector<int> &validPins);

        //-----------------------------------------------------------------------------
        // Build the Scan GWID lookup table.
        // 256x8 in size; uses 8 bits of lcellid to reference pattern data contained in table.
        // Each entry contains 4 scan shifts represented by 2 bits each put together in an 8bit word.
        // Used by pattern HW decompress.
        //-----------------------------------------------------------------------------
        bool BuildScanGWIDTable(int scanPinCount, UTLSrcPatVarSupport &utlSrcPat,
           DataLookUpTable &dataLookup, std::vector<int> &validScanPins,
           std::vector<int> &pgidToScanPinIndex, std::vector<int> &scanToPatternPins);

        //-----------------------------------------------------------------------------
        // Load the compressed scan data.
        //-----------------------------------------------------------------------------
        bool LoadScanData(UTLDigitalSlice slice, 
			  UTLSrcPatVarSupport &utlSrcPat,
			  std::vector<int> &validScanPins, 
			  std::map<int,int> &pgidToScanIdLookup, 
			  LTXC::Core::Resource &scanRsrcs, bool completeLoad,
			  std::map<int, bool>& loadResouce);

        //-----------------------------------------------------------------------------
        // Do all the pin setup that requires filtering for compile type, hardware type,
        // and null pins.
        //-----------------------------------------------------------------------------
        bool SetupPins(int hwType, 
		       int digType, 
		       UTLSrcPatVarSupport &utlSrcPat,
		       std::vector<int> &validPins, 
		       std::vector<int> &validScanPins,
		       std::vector<int> &sigIdLookup, 
		       std::vector<int> &scanToPatternPins,
		       int &largestPgid, 
		       LTXC::Core::Resource &patRsrcs, 
		       LTXC::Core::Resource &scanRsrcs,
		       const std::vector<int> &pgidToSigIdLookUp, 
		       int mode,
		       std::map<int, bool>& loadResouce);


        //-----------------------------------------------------------------------------
        // Load AlignRef micro instructions.
        //-----------------------------------------------------------------------------
        bool LoadAlignRefs(UTLDigitalSlice slice, bool completeLoad, int hwType, UTLPatternSupport utlPat);

        //-----------------------------------------------------------------------------
        // Load SyncRef micro instructions.
        //-----------------------------------------------------------------------------
        bool LoadSyncRefs(UTLDigitalSlice slice, int hwType);

        //-----------------------------------------------------------------------------
        // Load a slice of the pattern.
        //-----------------------------------------------------------------------------
        bool LoadSlice(UTLDigitalSlice slice, bool completeLoad, int hwType);

        //******************************************:************************************
        // From here on down are the methods that have come in from the old MP_Pattern
        //******************************************************************************
        unsigned int GetNumStopVectors();
        int GetStopFailVectorInfo(UTLDigitalSlice slice, int index, int& dest_offset);
        int GetScanConfigId() const;
        void SetScanConfigId(int id);

        //-------------------------------------------------------------------------
        // Return value is the label offset in terms of the dest pattern, also returns
        // the offset of the label in terms of the generic pattern
        // Currently turned off since the Modify routines are no longer used.
        //-------------------------------------------------------------------------
        //int  GetLabelOffset(const StringS& label_name, int& generic_label_offset);

        //-----------------------------------------------------------------------------
        // update the repeat count in hardware
        //-----------------------------------------------------------------------------
        void UpdateRepeatCount(UTLDigitalSlice slice, unsigned int vecAddr, bool requiresRPTI, unsigned int count, int hwType,int namespaceId );

        //-----------------------------------------------------------------------------
        // update the loop count in hardware
        //-----------------------------------------------------------------------------
        void UpdateLoopCount( unsigned int vecAddr, unsigned int lowerCntBits, unsigned int upperCntBits, int hwType );


	static MP_PatternLV* GetPatternLV(std::string patName, UTLDigitalSlice digSlice);
	static void DumpPatternMemory(FILE *fp, 
				      unsigned int slotNum, 
				      unsigned int segNum, 
				      unsigned int loadAddr, 
				      unsigned int startVec, 
				      unsigned int numVec, 
				      std::vector<unsigned int > chansToDump);

	static void ReadPatternMemory(int slotNum, 
				      unsigned int segNum, 
				      unsigned int loadAddr, 
				      unsigned int startVec, 
				      unsigned int numVec, 
				      std::vector<unsigned int > chansToDump,
				      std::vector< std::vector<int> >& vecMemData,
				      std::vector<int>& vecIosData);


	static void ReadPatternUinst(int slotNum, 
				      unsigned int segNum, 
				      unsigned int loadAddr, 
				      unsigned int startVec, 
				      unsigned int numVec, 
				      std::vector<unsigned int>& vecUinstData);

    static void SetOpcodeOperand(bool setOpcodeOperand) { m_setOpcodeOperand = setOpcodeOperand; }

	void CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
				    int num_vectors, 
				    UTLSrcPatVarSupport &utlSrcPat,  
				    int namespaceId, 
				    UTLDigitalSlice slice,
				    std::vector< std::vector<int> >& pgidVecMemData);

	void  CreateVerifyExpectData(std::vector< std::vector<int> >& pgidVecMemData, 
				      int slot,
				      int segment,
				      int hwType,
				      std::vector< std::vector<int> >& channelvecMemData);

	bool VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
				std::vector<int>& expectedIosData,
				int startVec,
				int numVectors, 
				UTLSrcPatVarSupport &utlSrcPat,  
				int namespaceId, 
				int hwType,
				UTLDigitalSlice slice);
    

	bool GetReolvedRefs(std::map<int, int>& resolvedAddrsMap);
	bool VerifyUinstBlock(	std::vector<unsigned int>& expecedUinstData,
				std::map<int, int>& resolvedAddrsMap,
				UTLSrcPatVarSupport &utlSrcPat,  
				int hwtype,
				int startVec,
				int numVectors);

	bool VerifyPattern(UTLDigitalSlice slice, int hwType);

    bool InvalidLastVector(int stopVec, int numVecsToCheck, UTLPatternMicroInstrData& InvalidInst, unsigned& invaldVecOffset);

	double GetTimeLoadVecData() { return m_timeLoadVecData; }
	double GetTimeLoadOpCodes() { return m_timeLoadOpCodes; }
	double GetTimeLoadScanData() { return m_timeLoadScanData; }

#endif // !defined(STAND_ALONE)


        // JUMP Indirect Target Cache Lookup Table:
        bool AddJumpTargetCacheLookupEntry(unsigned int labelLoc, int &pCacheNum);
        void ClearJumpTargetCacheLookup();
        unsigned int GetNumJumpDestinations();

       // MP Rev Number support
        void  AddSectionUsed(int sectid) { revNumber.AddSectionUsed(sectid); }
        void  AddBlockSectionUsed(int sectid) {revNumber.AddBlockSectionUsed(sectid); }
        void SetRevNumberFromContents() { revNumber.SetRevNumberFromContents(); }
        int  GetFileRevisionNumber() { return revNumber.GetFilePatRevsion(); }
        void SerializeRevNumberData(std::vector<unsigned int>& outData) { revNumber.Serialize(outData); }
        void SetupRevisionDataForWrite(int revNumber);
        void SetupRevisionDataForRead(int revNumber);
        int  GetBlockSectionRev(int sectid) { return revNumber.GetFileBlockSectionRevision(sectid); }
        int  GetSectionRev(int sectid) { return revNumber.GetFileSectionRevision(sectid); }
        bool ContainsValidData() { return validData; }


       // testing ports
       static void testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) );
       static void callbackVldTest( unsigned int *, unsigned int );
       static void EnableMTDMatch() { m_enable_mtd_match = true; }
       static bool GetMTDMatchEnableFlag() { return m_enable_mtd_match; }

       static void Configure();

       static bool m_debugPrint;
       static bool m_scanDebugPrint;
       static bool m_printAddrOnly;
       static bool m_debugDump;
       static bool m_debugDumpVld;
       static bool m_enable_mtd_match;
       static bool m_verifyPat;
       static bool m_setOpcodeOperand;
       static bool m_singleThreadPatLoad;

    protected:
        int patLVId;
    private:

        UTLInstrPatVarSupport   patLV;
        MP_AlignRefUsage*       alignRefUsage;
        int                     parallelPid;
        int                     scanPid;
        MP_GlobalData           globalData;
        MP_RptIUsage*           rptIUsage;
        // MP_GenericPatXref*      patXRef;
        std::vector<unsigned int>        blockBackgroundIds;   // the array of  default background vector IDs indexed by blocks
        int                     scanConfigId;         // scan config object
        unsigned int            parallelPhysicalAddr;
        unsigned int            scanPhysicalAddr;
        int                     patternSize;
        int                     loaderStatus;
        bool                    modLoadSize;
        MPRevNumber             revNumber;         // revision numbers of gx translation
        bool                    validData;         // set to false if construtor or remap fails and read contains invalid data.


        std::map<unsigned int, int> labelJumpTargetCacheLookup; // label vector address to jump target cache mapping
        std::map<int, std::vector<UTL_PatternTrigger> >  syncRefMapping;
        std::map<const char*, std::vector<int> >  alignRefMapping;
        

	//-------------------------------------------------------------------------------------------------------
	//-------------------------------------------------------------------------------------------------------
	bool ReadFileData();

	//-------------------------------------------------------------------------------------------------------
	//-------------------------------------------------------------------------------------------------------
	void Clear();


#if !defined(STAND_ALONE)
        MP_PatternLV& operator=(const MP_Pattern&);
        //void FinalizeSVB(unsigned int* svbBuf,int svbSize, int chainCount);
        //void DumpSVB(unsigned int* svsBuf, int svsBufSize, int chainCount);

        void FillScanBlockData(int currentBlock,
			       int numBlocks,
			       int& scan_element,
			       unsigned int *& svsBuf,
			       unsigned int svsSize,
			       int scanPinCount,
			       std::vector<int> &scanToPatternPins,
			       std::vector<int> &scanPinIndexToPgid,
			       std::vector < std::vector <int> >& ScanDataLU,
			       MP_ScanSetup* scanSetup,
			       UTLSrcPatVarSupport& utlSrcPat,
			       short int **blockVectorData,
			       std::vector<MP_PatScanChainData>& ScanChainData);

        bool GlobalMappingModified(const LTXC::MP::NSResourceAllocatorSlice* pResAllocSlice);
        void UpdateGlobalMapping(UTLDigitalSlice slice, const LTXC::MP::NSResourceAllocatorSlice* pResAllocSlice, UTLSrcPatVarSupport utlSrcPat);

	bool m_dmaUsed;
	double m_timeLoadVecData;
	double m_timeLoadOpCodes;
	double m_timeLoadScanData;
        std::map<unsigned int, int> m_dirIdMapping;
        unsigned int m_PatternLoadTransactionCount;

#endif // !defined(STAND_ALONE)
            static void (*testPort)( unsigned int * vldStream, unsigned int len );
        static int m_NumWordsPer32;		// number of words per 32 vectors - varies by OperationMode
	static int chansPerChunk;
	static int ios_offset;


};

class MP_PatternLVManager {
    public:
#if defined(STAND_ALONE)
        ~MP_PatternLVManager();
#endif // (STAND_ALONE)

        // returns singleton instance
        static MP_PatternLVManager * Instance();

        // get PatternLV instance for plvid, or create one if necessary
        MP_PatternLV * GetPatternLV(int plvid);

	// Returns the MP_PatternLV object for the patlvid, if one
	// does not exist it is created even if there are no MP filtered
	// pins (the tester contains MP baoards to the MP Translation).
        MP_PatternLV * GetPatternLVForTranslation(int plvid);

        // Store MP_PatternLV indexed by pid
        void SetParallelPatternPid(int pid, MP_PatternLV* MP_plv);

        // Clear MP_PatternLV indexed by pid
        void ResetParallelPatternPid(int pid);

        // get pointer to MP_PatternLV instance indexed by pid
        MP_PatternLV* GetParallelPatternPid(int pid);

        // Store MP_PatternLV indexed by pid
        void SetScanPatternPid(int pid, MP_PatternLV* MP_plv);

        // Clear MP_PatternLV indexed by pid
        void ResetScanPatternPid(int pid);

        // get pointer to MP_PatternLV instance indexed by pid
        MP_PatternLV* GetScanPatternPid(int pid);
        void EnableSegmentLoading();
        bool IsSegmentToBeLoaded( int slot );
        void DisableSegmentLoading( int slot );

        // sbadalya 157757 05-26-2015
        // remove the patternlv object from the manager and destruct
        // the MP_PatternLV object.
        void DeletePatternLV(unsigned int patlvid);

    private:
#if !defined(STAND_ALONE)
        ~MP_PatternLVManager();
#endif

        MP_PatternLVManager();
        std::vector<bool> loadedSlots;

        static MP_PatternLVManager * pInstance;
        std::vector<MP_PatternLV*>  patlvidArray; // Indexed by PatternLVID
        std::vector<MP_PatternLV*>  parallelPidArray;     // Indexed by PID
        std::vector<MP_PatternLV*>  scanPidArray;     // Indexed by PID
        std::vector<std::set<int> > loadedSegmentsByType;
};



