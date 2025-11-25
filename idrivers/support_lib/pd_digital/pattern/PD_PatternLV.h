//
// Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
// Module: PD_PatternLV.h
// Created: Jan 21, 2013
// Description:
//

#pragma once

// *****************************************************************************
// PD_PatternLV.h
// *****************************************************************************

#include <UnisonDriver.h>
#include "PD_Opcode.h"
#include "TS_PatternSupport.h"

#include <vector>

#if !defined(STAND_ALONE)
#include "PD_WFCompiler.h"
#include "PD_PatHwAccess.h"

class MyJmpJsrStruct {
};

#endif // !defined(STAND_ALONE)

class PD_Pattern;


enum PD_PatternLVStatus {
    PD_StaleVectors  =		0x1,    /* Need servicing on vector loader */
    PD_StaleUIRefs   =		0x2,	/* Need servicing on uinst loader */
    PD_StaleUI   =		0x4,	/* Need servicing on uinst loader */
    PD_StaleWFRefs   =		0x8,	/* Need servicing on WID loader */
    PD_PatternStale  =		(PD_StaleVectors | PD_StaleUI | PD_StaleUIRefs | PD_StaleWFRefs),
    PD_PatternLoaded =		0x200,	/* Pattern is loaded into tester memory */
    PD_InitialLoad =            0x1000, /* This bit will be set if this is the initial pattern load */
};


// Pattern content type value for PD_PatternLV objects. Value is 4 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int PD_PAT = 4;

#define MAX_PD_PATTERN_SIZE      4000000
#define PD_BLOCK_VECTOR_COUNT    8192
#define PD_RPTI_LOOKUP_LEN        1000
#define PD_MAX_20_BIT_VALUE        0xFFFFF
#define PD_MAX_31_BIT_VALUE        0x7FFFFFFF

#define PD_MAX_KAP_VECTORS        256

#define MAX_UINT_64_BIT_VALUE    0xFFFFFFFFFFFFFFFFULL
#define MAX_UINT_32_BIT_VALUE    0xFFFFFFFF

#define ENDIAN_BIT_FIELD(a,b,c,d,e,f,g,h,i,j,k,l,m)     m; l; k; j; i; h; g; f; e; d; c; b; a;

const unsigned int PD_PatternMemLoadOffset = 0x1000000;

//#define DEBUG_PD_PATTERNLV 1



enum PD_WSComponetType {
    PD_WS_VECID,
    PD_WS_MICROID,
    PD_WS_PIN_DATA,
    PD_LAST_BLOCK_SECTION
 };

// define the order of each group of data stored in TS Blocks
enum PD_WSGlobalType {
    PD_WS_PATTERN_SIZE = 0,
    PD_WS_GLOBAL_DATA_SIZE,
    PD_WS_GLOBAL_DATA,
    PD_WS_RPT_INDIRECT_DATA_SIZE,
    PD_WS_RPT_INDIRECT_DATA,
    PD_REVISION_DATA_SIZE,
    PD_REVISION_DATA,
    PD_PD3X_XREF_SIZE,
    PD_PD3X_XREF_DATA,
    PD_WS_RET_DATA_SIZE = 11,
    PD_WS_RET_DATA,
    PD_WS_BLOCK_DATA_SIZE,
    PD_WS_BLOCK_DATA,
    PD_LAST_DATA_SECTION
};



// TODO: remove it once it is provided in Stinger
class PD_ResMap
{

};

class PDRevNumber : public TSRevNumber {
 public:
    PDRevNumber();
    ~PDRevNumber();
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions();

 private:
};

class PD_RPTiUsage
{
    public:
        PD_RPTiUsage();
        PD_RPTiUsage(std::map<unsigned int, std::vector<PD_RPTiVecInfo> > rptiTable, std::vector<unsigned int> rptiTableOrderMap);
        ~PD_RPTiUsage();
        void Serialize(std::vector<unsigned int>& outData);
        void Deserialize(std::vector<unsigned int>& serializedData);
        void DebugDump(FILE* file, int indent);

        const std::map<unsigned int, std::vector<PD_RPTiVecInfo> > &GetRPTiUsage() const;
        const std::vector<unsigned int> &GetRPTiUsageRepeats() const;
        unsigned int GetRPTiUsageDataSizeInByte();        // byte size of serialized data
        void ClearRPTiUsage();
        unsigned int GetNumOfRPTiUsage();
	unsigned int GetRptIEntry(unsigned int entryIndex) { return m_repeats[entryIndex]; }
        bool AddRptIEntry(unsigned int rptValue, int vectorOffset, unsigned int *entryIndex);
        bool RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr);

    private:
        std::map<unsigned int, std::vector<PD_RPTiVecInfo> >  m_rptILocations;
        std::vector<unsigned int> m_repeats;
};


// This class contains information for all the subroutines that are contained in this
// PD_PatternLV object. The data includes the labelName, and Subroutine length.
class PD_ResolvedSubrData 
{
    public:

        struct SubrDataStruct {
	    unsigned int _labelOffset;
	    unsigned int _SubrLength;
        };


      PD_ResolvedSubrData();
      ~PD_ResolvedSubrData();

      void DebugDump(FILE* file, int indent);

      // Add a subrotine to the list if it does not already exist for the specified offset.
      void RegisterSubr(const std::string& labelName, PD_ResolvedSubrData::SubrDataStruct& subData);
      const SubrDataStruct* GetSubrData(std::string labelName);

      const std::map<std::string, SubrDataStruct>& GetSubDataTable() const { return m_subrLookup; }

    private:
      std::map<std::string, SubrDataStruct > m_subrLookup;

};


class PD_InstrDataRec
{
    public:
        PD_InstrDataRec();
        ~PD_InstrDataRec();
        PD_InstrDataRec(uint64_t microInstr, unsigned int srcVecId);

        uint64_t GetInstr();

        void SetSrcOffset(unsigned int vecId);
        unsigned int GetSrcOffset() { return m_srcVecId; }

        bool GetTimeSet(unsigned int *pValue);
        bool SetTimeSet(unsigned int value);

        bool GetFailCounter(unsigned int *pValue);

        bool GetScopeTrigger(unsigned int *pValue);

        bool GetTsuArm(unsigned int *pValue);

        bool GetFreqMeasTrigger(unsigned int *pValue);

        bool GetOperand(unsigned int *pValue);
        bool SetOperand(unsigned int value);

        bool GetOpcode(unsigned int *pValue);
        bool SetOpcode(unsigned int value);

        bool GetCondition(unsigned int *pValue);
        bool SetCondition(unsigned int value);

        bool GetHistoryCaptureControl(unsigned int *pValue);
	
	bool ContainsMatchPipeline();
	void SetContainsMatchPipelineFlag(bool value);


        void Save(unsigned int * buf) const;
        void Load(unsigned int * buf);
        void Clear();
	//	unsigned int GetFlags() {return m_flags;}   // used internally
	//	void SetFlags(unsigned int flags) { m_flags = flags;}   // used internally

    private:
        uint64_t m_microInstr;
        unsigned int m_srcVecId;
	//	unsigned int m_flags;

        bool GetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int * pValue);
        bool SetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int value);
        uint64_t SetBit(uint64_t val, unsigned int bitIndex) { uint64_t one = 1; return val |= (one << bitIndex); }
        bool BitIsSet(uint64_t val, unsigned int bitIndex) { uint64_t one = 1; return val & (one << bitIndex); }
        uint64_t ClearBit(uint64_t val, unsigned int bitIndex) { uint64_t one = 1; return val &= ~(one << bitIndex); }
        uint64_t ToggleBit(uint64_t val, unsigned int bitIndex) { uint64_t one = 1; return val ^= (one << bitIndex); }

};

class PD_InstrData
{
    public:
        PD_InstrData(unsigned int size = PD_BLOCK_VECTOR_COUNT);
        virtual ~PD_InstrData();

        unsigned int GetElemCount() { return m_records.size(); }
        //void AddElement(uint64_t microInst, unsigned int srcVecId);
        void AddElement(const PD_InstrDataRec& elem) { m_records.push_back(elem); }
	void RemoveLastElement() { m_records.pop_back(); }
        PD_InstrDataRec& GetLastElement() { return m_records.back(); }
        // Destructive call - causes last element to be removed from class.
        bool ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int numInstructions = 1);
	bool ModifyJsrInstrToJsrM(int offset);
        void Serialize(unsigned int *buf, bool bWrite = false);
        //getElem
        //Returns the size of a buffer in bytes required to store the whole object
        unsigned int GetBufSize();

        void Print();

        void DebugDump(FILE* file, int indent);

	PD_InstrDataRec& operator[] (int index) { return m_records[index]; }
    private:
        PD_InstrData(const PD_InstrData& obj);
        PD_InstrData& operator = (const PD_InstrData& obj);

        std::vector<PD_InstrDataRec> m_records;
};


struct PD_ModLoopData {
    unsigned int endLoopOffset;
    unsigned int condition;
};

class PD_GlobalData
{
    private:
        union  PD_Flags // TODO: replace union with class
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
                unsigned int EndLoopCPU     : 1;       // TRUE -> if ENDLOOP_CPU micro instruction encountered
                unsigned int CEndLoop       : 1;    // TRUE -> if Cond End loop micro instruction encountered
                unsigned int JSR            : 1;    // TRUE -> if Jump subroutine micro instruction encountered
                unsigned int CJSR           : 1;    // TRUE -> if Cond Jump subroutine micro instruction encountered
                unsigned int CJSRIndir      : 1;    // TRUE -> if Cond Jump Subroutine Indirect micro instruction encountered
                unsigned int ScopeTrig      : 1;    // TRUE -> if Scope trigger micro instruction encountered
                unsigned int FreqMeasTrig   : 1;    // TRUE -> if Freq Meas Trigger micro instruction encountered
                unsigned int TsuArm         : 1;    // TRUE -> if TSU ARM micro instruction encountered
                unsigned int SpareBits      : 17;      // Extra
            } PD;

            void Clear() { all = 0; }
        };
        enum {
            COND_BIT_LOC,
            SET_FLAG_BIT_LOC,
            RESET_FLAG_BIT_LOC,
            COND_JUMP_BIT_LOC,
            JUMP_KA_BIT_LOC,
            COND_END_LOOP_BIT_LOC,
            COND_JSR_BIT_LOC,
            COND_JUMP_SUBR_INDIR_BIT_LOC,
            SCOPE_TRIG__BIT_LOC,
            FREQ_MEAS_TRIG_BIT_LOC,
            TSU_ARM_BIT_LOC,
            MAX_BIT_LOC
        } BIT_FIELD_LOC;

    protected:
        PD_Flags    m_flags;

    public:
        PD_GlobalData();
        virtual ~PD_GlobalData();

        // Returns count for vector types seen.
        unsigned int GetNumMatchVectors() { return m_matchVectorCount; }
        unsigned int GetNumStopVectors() { return m_stopVectorCount; }
        unsigned int GetNumStopFailVectors() { return m_stopFailVectorCount; }
        unsigned int GetNumCaptureVectors() { return m_captureVectorCount; }

        // Keep track of vector location where micro instructions were seen.
        void AddStopVector(unsigned int location);
        void AddStopFailVector(unsigned int location);
        void AddLoopStartEnd( unsigned int startLocation, PD_ModLoopData  endData)
        {
            m_loopStartMap.insert(std::pair<unsigned int, PD_ModLoopData>(startLocation, endData ));
        }

        //Returns the size of a buffer in bytes required to store the whole object
        unsigned int GetBufSize();
        void Serialize(unsigned int *buf, bool bWrite = false);
        void SetBytesRead(unsigned int bytesLoaded) { m_bytesRead = bytesLoaded; }

        void print();

        // Flag methods
        void Cond(int val) { m_flags.PD.Cond = val; }
        int  Cond() const  { return m_flags.PD.Cond; }
        void SetFlag(int val) { m_flags.PD.SetFlag = val; }
        int  SetFlag() const { return m_flags.PD.SetFlag; }
        void ResetFlag(int val) { m_flags.PD.ResetFlag = val; }
        int  ResetFlag() const { return m_flags.PD.ResetFlag; }
        void Jump(int val) { m_flags.PD.Jump = val; }
        int  Jump() const { return m_flags.PD.Jump; }
        void CondJump(int val) { m_flags.PD.CondJump = val; }
        int  CondJump() const { return m_flags.PD.CondJump; }
        void JumpKA(int val) { m_flags.PD.JumpKA = val; }
        int  JumpKA() const { return m_flags.PD.JumpKA; }
        void EndLoopCPU(int val) { m_flags.PD.EndLoopCPU = val; }
        int  EndLoopCPU() const { return m_flags.PD.EndLoopCPU; }
        void JSR(int val) { m_flags.PD.JSR = val; }
        int  JSR() const { return m_flags.PD.JSR; }
        void CEndLoop(int val) { m_flags.PD.CEndLoop = val; }
        int  CEndLoop() const { return m_flags.PD.CEndLoop; }
        void CJSR(int val) { m_flags.PD.CJSR = val; }
        int  CJSR() const { return m_flags.PD.CJSR; }
        void CJSRIndir(int val) { m_flags.PD.CJSRIndir = val; }
        int  CJSRIndir() const { return m_flags.PD.CJSRIndir ; }
        void ScopeTrig(int val) { m_flags.PD.ScopeTrig = val; }
        int  ScopeTrig() const { return m_flags.PD.ScopeTrig; }
        void FreqMeasTrig(int val) { m_flags.PD.FreqMeasTrig = val; }
        int  FreqMeasTrig() const { return m_flags.PD.FreqMeasTrig; }
        void TsuArm(int val) { m_flags.PD.TsuArm = val; }
        int  TsuArm() const { return m_flags.PD.TsuArm; }

        void DebugDump(FILE* file, int indent);
        std::map<unsigned int, PD_ModLoopData> m_loopStartMap;    // loop start-end map

    private:
        PD_GlobalData(const PD_GlobalData& obj);
        PD_GlobalData& operator = (const PD_GlobalData& obj);

        int m_missingCaptureData;
        int m_missingFlagData;
        unsigned int m_bytesRead;

        unsigned int m_stopVectorCount; //the number of stop vectors
        std::vector<int> m_stopVectorLoc;
        unsigned int m_captureVectorCount; //the number of vectors with a capture reference
        std::vector<int> m_captureVectorLoc;

        unsigned int m_stopFailVectorCount; //the number of stop fail vectors
        std::vector<int> m_stopFailVectorLoc;

        unsigned int m_matchVectorCount; //the number of match vectors
        std::vector<int> m_matchVectorLoc;
        std::vector<int> m_matchVectorRpt;
};


struct PDBlockData {
    PDBlockData(): offset(0), size(0) {}
    PDBlockData(int boffset, int bsize): offset(boffset), size(bsize) {}
    int offset;
    int size;
};

class PD_ucVld;
class PD_PatternLV
{

    typedef std::vector<std::vector<unsigned char> > DataLookUpTable;  // TODO: remove it once it is provided in Stinger

    public:
        PD_PatternLV(int patlvid);

        virtual ~PD_PatternLV();

        //-------------------------------------------------------------------------------------------------------
        // Returns name of the pattern object.
        //-------------------------------------------------------------------------------------------------------
        const std::string GetName() const;

        //-------------------------------------------------------------------------------------------------------
        // Return the pattern type for this pattern.
        //-------------------------------------------------------------------------------------------------------
        UTLPatternType GetPatternType() const;

        //-------------------------------------------------------------------------------------------------------
        // Return the number of vectors for this pattern.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternSize() const { return m_patternSize; }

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
        // Get Status Loader Bits
        //-------------------------------------------------------------------------------------------------------
        //EVP_PatternLVStatus GetLoaderStatus();

        //-------------------------------------------------------------------------------------------------------
        // TODO:  Move support down from Envision layer.
        // Set vectors stale.
        //-------------------------------------------------------------------------------------------------------
        void ResetForcePatternReloadFlags();

        //-------------------------------------------------------------------------------------------------------
        // Returns the Parent object of this PatternLV.
        //-------------------------------------------------------------------------------------------------------
        PD_Pattern* GetParent();

        //-------------------------------------------------------------------------------------------------------
        // Returns the Id for this Pattern  object.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternLVId() { return m_patLVId; }

        //-------------------------------------------------------------------------------------------------------
        // Returns the parallel pattern ID of this load variation
        //-------------------------------------------------------------------------------------------------------
        int GetParallelPID() const;

        //-------------------------------------------------------------------------------------------------------
        // Set the parallel pattern ID of the load variation.
        //-------------------------------------------------------------------------------------------------------
        void SetParallelPID (int pid);


        //-------------------------------------------------------------------------------------------------------
        // Returns the parallel physical load address of the patternLV
        //-------------------------------------------------------------------------------------------------------
        unsigned int GetParallelPhysicalAddress() const;

        //-------------------------------------------------------------------------------------------------------
        // Returns the parallel physical load address of the patternLV given the PID.
        //-------------------------------------------------------------------------------------------------------
        //unsigned int GetPhysicalAddrPID(int pid) const;

        //-------------------------------------------------------------------------------------------------------
        // Set the parallel physical load address of the patternLV
        //-------------------------------------------------------------------------------------------------------
        void SetParallelPhysicalAddress(unsigned int physical_address);

        //-------------------------------------------------------------------------------------------------------
        // Set the physical load address of the patternLV
        //-------------------------------------------------------------------------------------------------------
        void SetPhysicalAddrPID(unsigned int physical_address, int pid);

        //-------------------------------------------------------------------------------------------------------
        // Dump contents of the object.
        //-------------------------------------------------------------------------------------------------------
        void DebugDump(FILE* file, int indent);

	

        //-------------------------------------------------------------------------------------------------------
        // Convert the Xref Data into a stream of ints.
        //-------------------------------------------------------------------------------------------------------
        void SerializeXrefData(std::vector<int>& data) const;

        //-----------------------------------------------------------------------------
        //  Calculate the size (in ints) of the buffer needed to store the serialized this object.
        //-----------------------------------------------------------------------------
        unsigned int GetXrefSerializedSize(void) const;

	//-----------------------------------------------------------------------------
	// Return corresponding tester offset(es) for given source offset
	//-----------------------------------------------------------------------------
	int GetPD3xOffset(int srcOffset, int& destBeginOffset, int& destEndOffset);

        //-----------------------------------------------------------------------------
        // Return corresponding tester offset(es) for given source offset
        //-----------------------------------------------------------------------------
        int GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset);

	//-----------------------------------------------------------------------------
	// Return srcOffset(s) corresponding to tester offset
	//-----------------------------------------------------------------------------
        int GetSrcOffset(int pd3xOffset, int& srcBeginOffset, int& srcEndOffset);


        //-----------------------------------------------------------------------------
        //-----------------------------------------------------------------------------
        void NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& patternTriggers);

        //-------------------------------------------------------------------------------------------------------
        // returns a pointer to the ResolvedSyncRefs array. This array mapps GlobalSyncRefIds
        // to physical ids. It is filled in by a call from the GlobalSyncRefResolver. This method
        //-------------------------------------------------------------------------------------------------------
        //const std::vector<UTL_PatternTrigger>& GetResolvedSyncRefs(int syncRefId);

        //-------------------------------------------------------------------------------------------------------
        //-------------------------------------------------------------------------------------------------------
        const std::map<int, std::vector<UTL_PatternTrigger> > & GetSyncRefMapping() const { return m_syncRefMapping; }

        void InitTranslation();

        unsigned int GetNumJumpCacheDestinations(const UTLDigitalSlice &ds, unsigned int &unresolvedJumpCachesNum);

	

        //-----------------------------------------------------------------------------
        // Get the global trans data.
        //-----------------------------------------------------------------------------
        int GetGlobalData();

        //-----------------------------------------------------------------------------
        //-----------------------------------------------------------------------------
        static bool IsInvalidInstLastVector(const UTLPatternMicroInstrData& microInst);


#if !defined(STAND_ALONE)
        //-----------------------------------------------------------------------------
        // Check for micro-instructions that are 16M, 32M, or 64M specific.
        //-----------------------------------------------------------------------------
        bool CheckD192MicroInstructions(UTLSrcPatVarSupport &utlSrcPat,
                                        int signalCount, std::vector<int> &validPins, std::vector<int> &sigIdLookup,
                                        PD_ResMap* pResMap);

        //-------------------------------------------------------------------------------------------------------
        // Build the pin data lookup table.  This lookup is used in determining the vector data per signal.
        //-------------------------------------------------------------------------------------------------------
        void BuildPinDataLookup(int signalCount,
                                UTLSrcPatVarSupport &utlSrcPat,
                                const PD::ResAllocatorSlice *pResAllocSlice,
                                std::vector<std::vector<unsigned char > > &DataLU,
                                std::vector<int> &validPins);

        //-----------------------------------------------------------------------------
        // Do all the pin setup that requires filtering for compile type, hardware type,
        // and null pins.
        //-----------------------------------------------------------------------------
        bool SetupPins(UTLDigitalSlice slice, UTLSrcPatVarSupport &utlSrcPat,
		       std::vector<int> &validPins, std::vector<int> &sigIdLookup,
		       std::vector<int> &sigIdxToChannel, int &largestPgid, std::vector<int> &sigIdxToSlot,
		       std::set<int> slotList, LTXC::Core::Resource &patRsrcs, 
		       const std::vector<int> & pgidToSigIdLookup, std::vector<std::vector<bool>> & segIdxToSigIdxTable);

        //-----------------------------------------------------------------------------
        // Build the local vector to gwid lookup table.
        //-----------------------------------------------------------------------------
        bool BuildLVectorIdToGwidLookup(std::vector<unsigned int> &vectorIdToGwidLookup, UTLSrcPatVarSupport &utlSrcPat);

        //-----------------------------------------------------------------------------
        // Read in label information from pattern memory
        //-----------------------------------------------------------------------------
        void FillLabel();

        //-----------------------------------------------------------------------------
        // Load a slice of the pattern.
        //-----------------------------------------------------------------------------
        bool LoadSlice(UTLDigitalSlice slice, bool completeLoad);

        // Load SyncRef micro instructions
        bool LoadSyncRefs();


        //-----------------------------------------------------------------------------
        // update the repeat count in hardware
        //-----------------------------------------------------------------------------
        void UpdateRepeatCount(UTLDigitalSlice slice,
			       unsigned int vecAddr, 
			       const std::vector<unsigned int>& siteValues);


        //-----------------------------------------------------------------------------
        // update the loop count in hardware
        //-----------------------------------------------------------------------------
        void UpdateLoopCount(UTLDigitalSlice slice,
			     unsigned int vecAddr, 
			     const std::vector<unsigned int>& siteValues);


	//--------------------------------------------------------------------------------------------------------
	// Process the JSR Reference entry in the pattern which contained the JSR. This consists of determining
	// the Length and type of the subroutine,  Returns the subLength and a status.
	// The return status will be true if the JSR reference was processed correctly and false otherwise. This
	// method is called by PD_PatternExec::buildJmpJsrTableAndMspgDat.
	//--------------------------------------------------------------------------------------------------------
	bool SubmitJsrRef(const std::string& labelName, int from_offset, PD_PatternLV* ToPat, int toOffset, unsigned int& subLength);

	//--------------------------------------------------------------------------------------------------------
	// Get the length of the subroutine which starts at the specified label/offset.This method is only valid
	// after the label resolving has been done for subroutines. It is not valid at translation time.
	//--------------------------------------------------------------------------------------------------------
	bool GetSubrLength(const std::string& labelName, int toOffset, unsigned int& subLength) const;

	//--------------------------------------------------------------------------------------------------------
	// Returns a pointer to the  PD_ResolvedSubrData::SubrDataStruct for the subroutine which starts at
	// the specified offset and with the specified labelName if it already exists in the subrLookupTable.
	// If it does not exist, the length and type will be determined and a new record will be added to
	// the subrLookupTable. Returns the pointer to the struct and a bool that will be true if a new
	// record was added.
	//--------------------------------------------------------------------------------------------------------
	const PD_ResolvedSubrData::SubrDataStruct* SubmitSubrData(int offset, std::string labelName);

	//--------------------------------------------------------------------------------------------------------
	// Returns a pointer to the SubrLookupTable for unit tests and DebugDumps.
	//--------------------------------------------------------------------------------------------------------
        PD_ResolvedSubrData * GetSubrLookupTablePointer() { return m_subrData; }

        bool IsKapPattern() const;

	//--------------------------------------------------------------------------------------------------------
	// Returns true is vectors between startOffset and stopOffset contain at least minCycles.
	//--------------------------------------------------------------------------------------------------------
	bool ValidateCycleCounts(UTLDigitalSlice slice, 
				 unsigned int startMemLoc, 
				 unsigned int stopMemLoc, 
				 int minCycles,
				 bool& endedByStop);

	// The following are support methods for HUTs

	unsigned int GetLoadAddr() { return m_parallelPhysicalAddr; }

	static PD_PatternLV* GetPatternLV(std::string patName, UTLDigitalSlice digSlice);
	static void ClearMemory(unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec);
	static void DumpPatternMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec, std::vector<unsigned int > chansToDump, bool dumpVecLocations = true);
	static void ClearPatternMemory(PinML pins, unsigned int startVec, unsigned int numLocs, std::set<int>& slotList, std::map<int, std::vector<unsigned int> >& segChanToDumpMap);

	static void ReadPatternMemory(int slotNum, 
				      int slotSeg,
				      unsigned int loadAddr, 
				      int startVec, 
				      int numVec, 
				      std::vector<int> chansToDump,
				      std::vector< std::vector<unsigned int> >& vecMemData,
				      std::vector<uint64_t>& vecUinstData);
	

	static void ReadPatternUinst(int slotNum, 
				      unsigned int segNum, 
				      unsigned int loadAddr, 
				      unsigned int startVec, 
				      unsigned int numVec, 
				      std::vector<uint64_t>& vecUinstData);


	
	double GetTimeLoadVecData() const { return m_timeLoadVecData; }
	double GetTimeLoadOpCodes() const { return m_timeLoadOpCodes; }

	// returns True if the vectors from the address given, and upto numVecsToCheck before
	// contain micro-instructions that are invalid on the last vector of the pattern (pass
	// in numVecsToCheck =2 to check the vector at address and address -1.
	bool InvalidLastVector(unsigned int address, int numVecsToCheck, UTLPatternMicroInstrData& InvalidInst, unsigned int& invaldVecOffset);


	void CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
				    int num_vectors, 
				    UTLSrcPatVarSupport &utlSrcPat,  
				    int namespaceId, 
				    UTLDigitalSlice slice,
				    std::vector< std::vector<unsigned int> >& pgidVecMemData);
	
	void  CreateVerifyExpectData(std::vector< std::vector<unsigned int> >& pgidVecMemData, 
				     int slot,
				     std::vector< std::vector<unsigned int> >& channelvecMemData,
				     std::vector<int>& patChannels);
	
	bool VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
				std::vector<uint64_t>& expecedUinstData,
				std::map<int,int>& resolvedAddrsMap,
                                std::map<int,int>& segIdMap,
				int startVec,
				int numVectors, 
				UTLSrcPatVarSupport &utlSrcPat,  
				int namespaceId, 
				UTLDigitalSlice slice,
                                bool displayVerifyErrors,
                                bool loadPattern);
	
	    
	void DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData);
	bool GetReolvedRefs(std::map<int, int>& resolvedAddrsMap);
	bool VerifyPattern(UTLDigitalSlice slice, bool displayErrors = true, bool loadPattern = false);
 
#endif // !defined(STAND_ALONE)

        // return number of bytes for the entire RPTi lookup table
        unsigned int GetSizeOfRPTiLookup();
        // Clear RPTi lookup table
        void ClearRPTiLookup();
        bool AddRptIEntry(unsigned int rptvalue, int vectorOffset, unsigned int *entryIndex);
        bool RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr);
        const std::map<unsigned int, std::vector<PD_RPTiVecInfo> > &GetRPTiLookupTable() const;
        const std::vector<unsigned int> &GetRPTiLookupTableRepeats() const;
        unsigned int GetRptIByIndex(unsigned int entryIndex);

	static unsigned int getNumActiveSites();

    //#ifdef DEBUG_PD_PATTERNLV
        // return number of 32-bit repeat counts in RPTi lookup table
        unsigned int GetNumOfRPTiUsage();
    //#endif
        PD_RPTiUsage * GetRPTiLookupTablePointer() { return m_rptiUsage; }


        void SetParPid(int pid) { m_parPId = pid; }
        int GetParPId() { return m_parPId; }

        void DumpOpc(UTLDigitalSlice &slice, FILE* file, int indent);

        void SetDataRatio(unsigned int ratio) { m_dataRatio = ratio; }

	//-----------------------------------------------------------------------------
	//  Fill globalData from stream of ints.
	//-----------------------------------------------------------------------------
	void DeserializeGlobalData(unsigned int *serialized_data, unsigned int data_size);

        void  AddSectionUsed(int sectid) { m_revNumber.AddSectionUsed(sectid); }
        void  AddBlockSectionUsed(int sectid) { m_revNumber.AddBlockSectionUsed(sectid); }
        void SetRevNumberFromContents() { m_revNumber.SetRevNumberFromContents(); }
        int  GetFileRevisionNumber() { return m_revNumber.GetFilePatRevsion(); }
        void SerializeRevNumberData(std::vector<unsigned int>& outData) { m_revNumber.Serialize(outData); }
        void SetupRevisionDataForWrite(int revNumber);
        void SetupRevisionDataForRead(int revNumber);
        int  GetBlockSectionRev(int sectid) { return m_revNumber.GetFileBlockSectionRevision(sectid); }
        int  GetSectionRev(int sectid) { return m_revNumber.GetFileSectionRevision(sectid); }
        bool ContainsValidData() { return m_validData; }

        // testing ports
        static void testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) );
        static void callbackVldTest( unsigned int *, unsigned int );

        enum PD_DiagSetupFlags {
            PD_DIAG_FLAG_VIRGIN   = 0x00,
            PD_DIAG_FLAG_LOAD_OPC = 0x01
        };

        static unsigned int GetDiagSetupFlags();
        static void SetDiagSetupFlags(unsigned int flags);
	static void EnableMTDMatch() { m_enable_mtd_match = true; }
	static bool GetMTDMatchEnableFlag() { return m_enable_mtd_match; }


        static bool                 m_debugPrint;
        static bool                 m_printAddrOnly;
        static bool                 m_debugRptLoopCount;
        static bool                 m_debugDumpVld;
	static bool                 m_dumpLoadTimes;
	static bool                 m_enable_mtd_match;
	static bool                 m_singleThreadPatLoad;
	static bool                 m_verifyPat;

    protected:
        int m_patLVId;

	friend class PD_Translator;
    private:
        UTLInstrPatVarSupport    m_patLV;
        PD_GlobalData            m_globalData;
        std::vector<unsigned int>   m_blockBackgroundIds;   // the array of  default background vector IDs indexed by blocks
        unsigned int                m_parallelPhysicalAddr;
        int                         m_loaderStatus;
        unsigned int                m_dataRatio;

        std::map<int, std::vector<UTL_PatternTrigger> >    m_syncRefMapping;
        int                            m_patternSize;
        PD_RPTiUsage*                  m_rptiUsage;         // support up to 1K 32-bit indirect repeat counts.
        PD_ResolvedSubrData*           m_subrData;          // contains subrotine  lookup table
        TSPatternAddrXref*             m_genericToPD3xXref; // Xref lookup between generci pat and PD3x pattern
        std::map<int, int>             m_pd2xToGenericMap;  // Map from pd2x vector to generic pattern
        std::vector<unsigned int>     m_retVecLocData;
        std::vector<unsigned int > m_rptCpuAddressList;        // vector address list for RPT_CPU micro instruction used to check restriction
	std::vector<unsigned int> m_modify_to_mjsr;            // list of source vectors that need to be changed from JSR to MJSR
        PDRevNumber                 m_revNumber;         // revision numbers of pd translation
        bool                        m_validData;         // set to false if construtor or remap fails and read contains invalid data.
        std::vector<PDBlockData>    blockData;           // workspace block info (tmp ??)

	bool ReadFileData();
	void Clear();


#if !defined(STAND_ALONE)
        bool m_dmaUsed;
	unsigned int numActiveSites;

        PD_PatternLV& operator=(const PD_Pattern&);


        bool ApplyGlobalInfoToBlockInstruction(UTLDigitalSlice slice,
					       PD_InstrData& instrData,
					       int blockNum,
					       unsigned int blockSize,
					       std::vector<unsigned int> &vectorIdToGwidLookup,
					       unsigned int startVecId,
					       bool completeLoad);
        bool BuildParallelGwidTable(std::vector<int> &validPins, PD::ResAllocatorSlice *pResAllocSlice, UTLSrcPatVarSupport utlSrcPat);


        bool LoadOpcBlocks(UTLDigitalSlice slice,
                            std::vector<unsigned int> &vectorIdToGwidLookup,
                            unsigned int startAddr,
                            LTXC::Core::Resource &patRsrcs);

        bool LoadOpc(PD_InstrData& instrData, UTLDigitalSlice slice,
                    std::vector<unsigned int> &vectorIdToGwidLookup,
                    int currentBlock,
                    unsigned int startAddr,
                    LTXC::Core::Resource &patRsrcs,
                    bool completeLoad);


        PD::ResAllocatorSlice * GetResAllocatorSlice(UTLDigitalSlice slice);

	double m_timeLoadVecData;
	double m_timeLoadOpCodes;

	bool CreateSegIdToValueLookup(UTLDigitalSlice slice,
				      const std::vector<unsigned int>& siteValues,
				      std::map <unsigned int, int>& segidToValue,
				      const char* methodName);

	void ModifyRptInst (PD_ucVld& modiVld,
			    UTLDigitalSlice slice,
			    unsigned int startAddr,	       
			    unsigned int vecAddr, 
			    unsigned int value,
			    unsigned int origOpCode,
			    unsigned int origOperand,
			    LTXC::Core::Register &reg,
			    PD_PatMemHwAccess& pMemAcc);

        bool GlobalMappingModified(PD::ResAllocatorSlice* pResAllocSlice);
        void UpdateGlobalMapping(PD::ResAllocatorSlice* pResAllocSlice, UTLSrcPatVarSupport utlSrcPat);
        bool ValidatePins();
        bool ValidatePinReferences();


 #endif // !defined(STAND_ALONE)

	//-------------------------------------------------------------------------------------------------------
	// Set the number of vectors for this pattern.
	//-------------------------------------------------------------------------------------------------------
	void SetPatternSize(int pattern_size) { m_patternSize = pattern_size; }



	//-------------------------------------------------------------------------------------------------------
        // Add entry to map between PD2x data and Generic pattern location.
	//-------------------------------------------------------------------------------------------------------
        void SubmitPd2xVectorAddr(int pd2xOffset, int genericOffset);

        //-------------------------------------------------------------------------------------------------------
        // Add entry to the Generic to PD3x Xref object
        //-------------------------------------------------------------------------------------------------------
        void AddPd3xXrefEntry(int srcVecEnd, int compressedAddr, int expEndAddr);

 


        static void (*testPort)( unsigned int * vldStream, unsigned int len );

        int m_parPId;        // parallel pid
        bool modLoadSize;     // load size is changed for PatAllocator unit test
	std::map<unsigned int, std::set<unsigned int> > m_siteToSegId;
        static unsigned int DiagSetupFlags;
        int64_t m_PatternLoadTransactionCount;
        std::map<int, int> m_periodTSMapping;
        std::map<int, std::map<int, int>> m_LTSAMapping;

};

class PD_PatternLVManager {
    public:
        ~PD_PatternLVManager();

        // returns singleton instance
        static PD_PatternLVManager * Instance();


        // get PatternLV instance for plvid, or create one if necessary. 
	// Note: if there are no PD pins used by this pattern on the tester
	// the method will return NULL.
        PD_PatternLV * GetPatternLV(const UTLInstrPatVarSupport& instVar);

	// Returns the PD_PatternLV object for the patlvid, if one
	// does not exist it is created even if there are no PD filtered
	// pins (the tester contains PD baoards to the PD Translation).
        PD_PatternLV * GetPatternLVForTranslation(const UTLInstrPatVarSupport& instVar);


        // Store PD_PatternLV indexed by pid
        void SetPatternPid(int pid, PD_PatternLV* pd_plv);

        // Clear PD_PatternLV indexed by pid
        void ResetPatternPid(int pid);

        // get pointer to DMDS_PatternLV instance indexed by pid
        PD_PatternLV* GetPatternPid(int pid);

        void SetParallelPatternPid(int pid, PD_PatternLV* PD_plv);
        void ResetParallelPatternPid(int pid);
        //PD_PatternLV *GetParallelPatternPid(int pid);
        PD_PatternLV *GetParallelPatternPid(int pid);
        void EnableSegmentLoading();
        bool IsSegmentToBeLoaded( int slot );
        void DisableSegmentLoading( int slot );

        // remove the patternlv object from the manager and destruct
        // the PD_PatternLV object.
        void DeletePatternLV(unsigned int patlvid);

    private:
        PD_PatternLVManager();
        std::vector<bool> m_loadedSlots;

        static PD_PatternLVManager * m_pInstance;
        std::vector<PD_PatternLV*>  m_patlvidArray;    // Indexed by PatternLVID, 
        std::vector<PD_PatternLV*>  m_parallelPidArray;        // Indexed by PID
};

#if !defined(STAND_ALONE)
#define DUMP_VLD 0

#if DUMP_VLD
#include <fstream>
#include <iostream>
#endif

//******************************************************************************************
//  class PD_ucVld -- uncompressed VectorLoadData for loading OPC and uncompressed data
//      representing the compressed pattern loading image for debugging purpose
//******************************************************************************************
class PD_ucVld
{
public:
    PD_ucVld(PD_PD3PAT::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc);
   ~PD_ucVld();
   void addData( unsigned int data );
  // void addData( unsigned char data );
   //void addData( unsigned int, unsigned int, unsigned int );    // MPT
   void addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue );
   void endData();
   int load();
   unsigned int getDataCount() { return totalCount; }

   void dumpUnCompVld(short* dtaPtr, int pgid, int sigIdx, const char* name, UTLSrcPatVarSupport &utlSrcPat, int namespaceId, UTLDigitalSlice slice);
   //void dumpUnCompVld(short* dtaPtr, int count, int pgid, int sigIdx, const char* name);
   void dumpCmprsdVld( unsigned char* dtaPtr, int count );
   void dumpVldBlock();

private:
   void dumpHeader();
   void dumpHexWord( const unsigned int word );

private:
   unsigned int header;
   unsigned int data[PD_PD3PAT::OPC_LOAD_ENUM::NUM_WORD_MODI_OPC_DATA_BUF];
   unsigned int footer;
   unsigned int crc32;
   unsigned int *dptr;
   unsigned int totalCount;
   bool dmaUsed;
   unsigned int startAddr;
   LTXC::Core::Resource patRsrc;

   static std::ofstream* vldStream;
};
#endif // STAND_ALONE






