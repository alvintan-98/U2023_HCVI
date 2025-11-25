//
// Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
// Module: GX_PatternLV.h
// Created: Jan 21, 2013
// Description:
//

#pragma once

// *****************************************************************************
// GX_PatternLV.h
// *****************************************************************************

#include <UnisonDriver.h>
#include "GX_Opcode.h"
#include "TS_PatternSupport.h"

#include <vector>

#if !defined(STAND_ALONE)
    #include "GX_WFCompiler.h"
    #include "GX_PatHwAccess.h"
#endif // !defined(STAND_ALONE)

class GX_Pattern;
class GX_ScanSetup;


enum GX_PatternLVStatus {
    GX_StaleVectors  =		0x1,    /* Need servicing on vector loader */
    GX_StaleUIRefs   =		0x2,	/* Need servicing on uinst loader */
    GX_StaleUI   =		0x4,	/* Need servicing on uinst loader */
    GX_StaleWFRefs   =		0x8,	/* Need servicing on WID loader */
    GX_PatternStale  =		(GX_StaleVectors | GX_StaleUI | GX_StaleUIRefs | GX_StaleWFRefs),
    GX_PatternLoaded =		0x200,	/* Pattern is loaded into tester memory */
    GX_InitialLoad =            0x1000, /* This bit will be set if this is the initial pattern load */
};


// Pattern content type value for GX_PatternLV objects. Value is 4 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int GX_PAT = 4;


#define GX_BLOCK_VECTOR_COUNT    8192
#define GX_RPTI_LOOKUP_LEN        1000
#define GX_MAX_20_BIT_VALUE        0xFFFFF
#define GX_MAX_31_BIT_VALUE        0x7FFFFFFF

#define GX_MAX_KAP_VECTORS        256
#define GX_MAX_SEND_REF_WAVEFORM  128  /* 7 bits */

#define MAX_UINT_64_BIT_VALUE    0xFFFFFFFFFFFFFFFFULL
#define MAX_UINT_32_BIT_VALUE    0xFFFFFFFF

#define ENDIAN_BIT_FIELD(a,b,c,d,e,f,g,h,i,j,k,l,m)     m; l; k; j; i; h; g; f; e; d; c; b; a;
#define GX_MSPG_MATCH_PIPELINE 95

//#define DEBUG_GX_PATTERNLV 1


struct GX_PatScanChainData {
    GX_PatScanChainData():
        m_chainId(0),
        m_numPins(0),
        m_blockVectorData1(NULL),
        m_blockVectorData2(NULL),
        m_scanPinLoc1(-1),
        m_scanPinLoc2(-1) {}

    GX_PatScanChainData(const GX_PatScanChainData& other):
        m_chainId(other.m_chainId),
        m_numPins(other.m_numPins),
        m_blockVectorData1(other.m_blockVectorData1),
        m_blockVectorData2(other.m_blockVectorData2),
        m_scanPinLoc1(other.m_scanPinLoc1),
        m_scanPinLoc2(other.m_scanPinLoc2) {}

    ~GX_PatScanChainData() {}

    int m_chainId;
    int m_numPins;
    short int* m_blockVectorData1;
    short int* m_blockVectorData2;
    int m_scanPinLoc1;
    int m_scanPinLoc2;
};

enum GX_WSComponetType {
    GX_WS_VECID,
    GX_WS_MICROID,
    GX_WS_INDIRECT,
    GX_WS_PIN_DATA
 };

// define the order of each group of data stored in TS Blocks
enum GX_WSGlobalType {
    GX_WS_BLOCK_DATA_SIZE,
    GX_WS_BLOCK_DATA,
    GX_LAST_BLOCK_SECTION,
    GX_WS_PATTERN_SIZE = 0,
    GX_WS_GLOBAL_DATA_SIZE,
    GX_WS_GLOBAL_DATA,
    GX_WS_RPT_INDIRECT_DATA_SIZE,
    GX_WS_RPT_INDIRECT_DATA,
    GX_REVISION_DATA_SIZE,
    GX_REVISION_DATA,
    // unused section number
    GX_UNUSED1,
    GX_UNUSED2,
    GX_UNUSED3,
    GX_UNUSED4,
    GX_WS_RET_DATA_SIZE = 11,
    GX_WS_RET_DATA,
    GX_LAST_DATA_SECTION,
};

// TODO: remove it once it is provided in Stinger
class GX_ResMap
{

};

class GXRevNumber : public TSRevNumber {
 public:
    GXRevNumber();
    ~GXRevNumber();
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions();

 private:
};

class GX_RPTiUsage
{
    public:
        GX_RPTiUsage();
        GX_RPTiUsage(std::map<unsigned int, std::vector<GX_RPTiVecInfo> > rptiTable, std::vector<unsigned int> rptiTableOrderMap);
        ~GX_RPTiUsage();
        void Serialize(std::vector<unsigned int>& outData);
        void Deserialize(std::vector<unsigned int>& serializedData);
        void DebugDump(FILE* file, int indent);

        const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &GetRPTiUsage() const;
        const std::vector<unsigned int> &GetRPTiUsageRepeats() const;
        unsigned int GetRPTiUsageDataSizeInByte();        // byte size of serialized data
        void ClearRPTiUsage();
        unsigned int GetNumOfRPTiUsage();
	unsigned int GetRptIEntry(unsigned int entryIndex) { return m_repeats[entryIndex]; }
        bool AddRptIEntry(unsigned int rptValue, int vectorOffset, unsigned int *entryIndex);
        bool RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr);

    private:
        std::map<unsigned int, std::vector<GX_RPTiVecInfo> >  m_rptILocations;
        std::vector<unsigned int> m_repeats;
};


// This class contains information for all the subroutines that are contained in this
// GX_PatternLV object. The data includes the labelName, subroutine type (JRS or MSPG),
// and Subroutine length.
class GX_ResolvedSubrData 
{
    public:

	enum GXSubrType {
	    GX_JSR,
	    GX_MSPG,
	    GX_UNKNOWN_SUBR,
	};

        struct SubrDataStruct {
	    unsigned int _labelOffset;
	    unsigned int _SubrLength;
            GXSubrType   _SubrType;
        };


      GX_ResolvedSubrData();
      ~GX_ResolvedSubrData();

      void DebugDump(FILE* file, int indent);

      // Add a subrotine to the list if it does not already exist for the specified offset.
      void RegisterSubr(const std::string& labelName, GX_ResolvedSubrData::SubrDataStruct& subData);
      const SubrDataStruct* GetSubrData(std::string labelName);

      const std::map<std::string, SubrDataStruct>& GetSubDataTable() const { return m_subrLookup; }

    private:
      std::map<std::string, SubrDataStruct > m_subrLookup;

};


class GX_InstrDataRec
{
    public:
        GX_InstrDataRec();
        ~GX_InstrDataRec();
        GX_InstrDataRec(uint64_t microInstr, unsigned int srcVecId);

        uint64_t GetInstr();

        void SetVectorId(unsigned int vecId);
        unsigned int GetVectorId() { return m_srcVecId; }

        bool GetTimeSet(unsigned int *pValue);
        bool SetTimeSet(unsigned int value);

        bool GetPatSrcSel(unsigned int *pValue);
        bool SetPatSrcSel(unsigned int value);

        bool GetDspControl(unsigned int *pValue);
        bool SetDspControl(unsigned int value);

        bool GetRspControl(unsigned int *pValue);
        bool SetRspControl(unsigned int value);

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

        bool GetDataCaptureControl(unsigned int *pValue);
        bool SetDataCaptureControl(unsigned int value);

        bool GetHistoryCaptureControl(unsigned int *pValue);
	
	bool ContainsSendPipeline();
	bool ContainsMatchPipeline();
	void SetContainsSendPipelineFlag(bool value);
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

class GX_InstrData
{
    public:
        GX_InstrData(unsigned int size = GX_BLOCK_VECTOR_COUNT);
        virtual ~GX_InstrData();

        unsigned int GetElemCount() { return m_records.size(); }
        //void AddElement(uint64_t microInst, unsigned int srcVecId);
        void AddElement(const GX_InstrDataRec& elem) { m_records.push_back(elem); }
	void RemoveLastElement() { m_records.pop_back(); }
        GX_InstrDataRec& GetLastElement() { return m_records.back(); }
        // Destructive call - causes last element to be removed from class.
        bool ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int numInstructions = 1);
	bool ModifyJsrInstrToJsrM(int offset);
        void Serialize(unsigned int *buf, bool bWrite = false);
        //getElem
        //Returns the size of a buffer in bytes required to store the whole object
        unsigned int GetBufSize();

        void Print();

        void DebugDump(FILE* file, int indent);

	GX_InstrDataRec& operator[] (int index) { return m_records[index]; }
    private:
        GX_InstrData(const GX_InstrData& obj);
        GX_InstrData& operator = (const GX_InstrData& obj);

        std::vector<GX_InstrDataRec> m_records;
};


struct GX_ModLoopData {
    unsigned int endLoopOffset;
    unsigned int condition;
};

class GX_GlobalData
{
    private:
        union  GX_Flags // TODO: replace union with class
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
                unsigned int CJSRMspg       : 1;    // TRUE -> if Cond Jump Subroutine MSPG micro instruction encountered
                unsigned int ScopeTrig      : 1;    // TRUE -> if Scope trigger micro instruction encountered
                unsigned int FreqMeasTrig   : 1;    // TRUE -> if Freq Meas Trigger micro instruction encountered
                unsigned int TsuArm         : 1;    // TRUE -> if TSU ARM micro instruction encountered
                unsigned int SpareBits      : 17;      // Extra
            } GX;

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
            COND_JUMP_SUBR_MSPG_BIT_LOC,
            SCOPE_TRIG__BIT_LOC,
            FREQ_MEAS_TRIG_BIT_LOC,
            TSU_ARM_BIT_LOC,
            MAX_BIT_LOC
        } BIT_FIELD_LOC;

    protected:
        GX_Flags    m_flags;

    public:
        GX_GlobalData();
        virtual ~GX_GlobalData();

        // Returns count for vector types seen.
        unsigned int GetNumMatchVectors() { return m_matchVectorCount; }
        unsigned int GetNumStopVectors() { return m_stopVectorCount; }
        unsigned int GetNumStopFailVectors() { return m_stopFailVectorCount; }
        unsigned int GetNumCaptureVectors() { return m_captureVectorCount; }

        // Keep track of vector location where micro instructions were seen.
        void AddStopVector(unsigned int location);
        void AddStopFailVector(unsigned int location);
        void AddLoopStartEnd( unsigned int startLocation, GX_ModLoopData  endData)
        {
            m_loopStartMap.insert(std::pair<unsigned int, GX_ModLoopData>(startLocation, endData ));
        }

        //Returns the size of a buffer in bytes required to store the whole object
        unsigned int GetBufSize();
        void Serialize(unsigned int *buf, bool bWrite = false);
        void SetBytesRead(unsigned int bytesLoaded) { m_bytesRead = bytesLoaded; }

        void print();

        // Flag methods
        void Cond(int val) { m_flags.GX.Cond = val; }
        int  Cond() const  { return m_flags.GX.Cond; }
        void SetFlag(int val) { m_flags.GX.SetFlag = val; }
        int  SetFlag() const { return m_flags.GX.SetFlag; }
        void ResetFlag(int val) { m_flags.GX.ResetFlag = val; }
        int  ResetFlag() const { return m_flags.GX.ResetFlag; }
        void Jump(int val) { m_flags.GX.Jump = val; }
        int  Jump() const { return m_flags.GX.Jump; }
        void CondJump(int val) { m_flags.GX.CondJump = val; }
        int  CondJump() const { return m_flags.GX.CondJump; }
        void JumpKA(int val) { m_flags.GX.JumpKA = val; }
        int  JumpKA() const { return m_flags.GX.JumpKA; }
        void EndLoopCPU(int val) { m_flags.GX.EndLoopCPU = val; }
        int  EndLoopCPU() const { return m_flags.GX.EndLoopCPU; }
        void JSR(int val) { m_flags.GX.JSR = val; }
        int  JSR() const { return m_flags.GX.JSR; }
        void CEndLoop(int val) { m_flags.GX.CEndLoop = val; }
        int  CEndLoop() const { return m_flags.GX.CEndLoop; }
        void CJSR(int val) { m_flags.GX.CJSR = val; }
        int  CJSR() const { return m_flags.GX.CJSR; }
        void CJSRIndir(int val) { m_flags.GX.CJSRIndir = val; }
        int  CJSRIndir() const { return m_flags.GX.CJSRIndir ; }
        void CJSRMspg(int val) { m_flags.GX.CJSRMspg = val; }
        int  CJSRMspg() const { return m_flags.GX.CJSRMspg; }
        void ScopeTrig(int val) { m_flags.GX.ScopeTrig = val; }
        int  ScopeTrig() const { return m_flags.GX.ScopeTrig; }
        void FreqMeasTrig(int val) { m_flags.GX.FreqMeasTrig = val; }
        int  FreqMeasTrig() const { return m_flags.GX.FreqMeasTrig; }
        void TsuArm(int val) { m_flags.GX.TsuArm = val; }
        int  TsuArm() const { return m_flags.GX.TsuArm; }

        void DebugDump(FILE* file, int indent);
        std::map<unsigned int, GX_ModLoopData> m_loopStartMap;    // loop start-end map

    private:
        GX_GlobalData(const GX_GlobalData& obj);
        GX_GlobalData& operator = (const GX_GlobalData& obj);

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

struct GXScanVecData {
    GXScanVecData():ScanRegister(0), StartScanBit(0) {}
    GXScanVecData(int scanReg, int scanBit): ScanRegister(scanReg), StartScanBit(scanBit) {}
    GXScanVecData& operator=(const GXScanVecData& ot) {ScanRegister = ot.ScanRegister; StartScanBit = ot.StartScanBit; return *this; }

    int ScanRegister;
    int StartScanBit;
};


class GX_ucVld;
class GX_PatternLV
{

    typedef std::vector<std::vector<unsigned char> > DataLookUpTable;  // TODO: remove it once it is provided in Stinger

    public:
        GX_PatternLV(int patlvid);

        virtual ~GX_PatternLV();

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
        GX_Pattern* GetParent();

        //-------------------------------------------------------------------------------------------------------
        // Returns the Id for this Pattern  object.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternLVId() { return m_patLVId; }

        //-------------------------------------------------------------------------------------------------------
        // Returns the parallel pattern ID of this load variation
        //-------------------------------------------------------------------------------------------------------
        int GetParallelPID() const;

        //-------------------------------------------------------------------------------------------------------
        // Returns the scan pattern ID of this load variation
        //-------------------------------------------------------------------------------------------------------
        //int GetScanPID() const;

        //-------------------------------------------------------------------------------------------------------
        // Set the parallel pattern ID of the load variation.
        //-------------------------------------------------------------------------------------------------------
        void SetParallelPID (int pid);

        //-------------------------------------------------------------------------------------------------------
        // Set the scan pattern ID of the load variation.
        //-------------------------------------------------------------------------------------------------------
        void SetScanPID (int pid);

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
        // Returns the scan physical load address of the patternLV
        //-------------------------------------------------------------------------------------------------------
        unsigned int GetScanPhysicalAddress() const;

        //-------------------------------------------------------------------------------------------------------
        // Set the scan physical load address of the patternLV
        //-------------------------------------------------------------------------------------------------------
        void SetScanPhysicalAddress(unsigned int physicalAddress);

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
        //  Create Xref data for stream of ints.
        //-----------------------------------------------------------------------------
        unsigned int DeserializeXref(const std::vector<int>& data);

        //-----------------------------------------------------------------------------
        // Add entry in the Xref object.
        //-----------------------------------------------------------------------------
        void AddMainXrefEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index);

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
	// Return corresponding tester offset(es) for given source offset
	//-----------------------------------------------------------------------------
	int GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset);

        //-----------------------------------------------------------------------------
        // Get the global trans data.
        //-----------------------------------------------------------------------------
        int GetGlobalData();

#if !defined(STAND_ALONE)
        //-----------------------------------------------------------------------------
        // Check for micro-instructions that are 16M, 32M, or 64M specific.
        //-----------------------------------------------------------------------------
        bool CheckD192MicroInstructions(UTLSrcPatVarSupport &utlSrcPat,
                                        int signalCount, std::vector<int> &validPins, std::vector<int> &sigIdLookup,
                                        GX_ResMap* pResMap);

        //-------------------------------------------------------------------------------------------------------
        // Build the pin data lookup table.  This lookup is used in determining the vector data per signal.
        //-------------------------------------------------------------------------------------------------------
        void BuildPinDataLookup(int signalCount,
                                UTLSrcPatVarSupport &utlSrcPat,
                                const GX::ResAllocatorSlice *pResAllocSlice,
                                std::vector<std::vector<unsigned char > > &DataLU,
                                std::vector<int> &validPins);

        //-----------------------------------------------------------------------------
	// returns num of scan pins and the list of scan pins for this patternlv object.
	// also returns a PinML with the scanPins.
        //-----------------------------------------------------------------------------
	int GetValidScanPins(UTLSrcPatVarSupport &utlSrcPat, std::vector<int>& validScanPins, UTL::PinML& scanPins, int& largestPgid);

        //-----------------------------------------------------------------------------
        // Do all the pin setup that requires filtering for compile type, hardware type,
        // and null pins.
        //-----------------------------------------------------------------------------
        bool SetupPins(UTLDigitalSlice slice, UTLSrcPatVarSupport &utlSrcPat,
		       std::vector<int> &validPins, std::vector<int> &validScanPins, std::vector<int> &sigIdLookup,
		       std::vector<int> &sigIdxToChannel, int &largestPgid, std::vector<int> &sigIdxToSlot,
		       std::set<int> slotList, LTXC::Core::Resource &patRsrcs, LTXC::Core::Resource &scanRsrcs,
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

        //******************************************:************************************
        // From here on down are the methods that have come in from the old GX_Pattern
        //******************************************************************************
        int GetScanConfigId() const;
        void SetScanConfigId(int id);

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
	// the Length and type of the subroutine, and if the Subroutine is a MSPG subr update the micro-instruction
	// where the JSR was found and change it to a CondJSRM instruction. Returns the subLength and a status.
	// The return status will be true if the JSR reference was processed correctly and false otherwise. This
	// method is called by GX_PatternExec::buildJmpJsrTableAndMspgDat.
	//--------------------------------------------------------------------------------------------------------
	bool SubmitJsrRef(const std::string& labelName, int from_offset, GX_PatternLV* ToPat, int toOffset, unsigned int& subLength);

	//--------------------------------------------------------------------------------------------------------
	// Get the length of the subroutine which starts at the specified label/offset.This method is only valid
	// after the label resolving has been done for subroutines. It is not valid at translation time.
	//--------------------------------------------------------------------------------------------------------
	bool GetSubrLength(const std::string& labelName, int toOffset, unsigned int& subLength) const;

	//--------------------------------------------------------------------------------------------------------
	// Returns a pointer to the  GX_ResolvedSubrData::SubrDataStruct for the subroutine which starts at
	// the specified offset and with the specified labelName if it already exists in the subrLookupTable.
	// If it does not exist, the length and type will be determined and a new record will be added to
	// the subrLookupTable. Returns the pointer to the struct and a bool that will be true if a new
	// record was added.
	//--------------------------------------------------------------------------------------------------------
	const GX_ResolvedSubrData::SubrDataStruct* SubmitSubrData(int offset, std::string labelName);

	//--------------------------------------------------------------------------------------------------------
	// Returns a pointer to the SubrLookupTable for unit tests and DebugDumps.
	//--------------------------------------------------------------------------------------------------------
        GX_ResolvedSubrData * GetSubrLookupTablePointer() { return m_subrData; }

        bool IsMspgPattern() const { return (m_globalData.CJSRMspg() > 0) ? true : false; }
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
	unsigned int GetScanLoadAddr() { return m_scanPhysicalAddr; }

	static GX_PatternLV* GetPatternLV(std::string patName, UTLDigitalSlice digSlice);
	static void ClearMemory(unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec);
	static void DumpPatternMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec, std::vector<unsigned int > chansToDump, bool dumpVecLocations = true);
	static void DumpDspMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec);
	static void ClearPatternMemory(PinML pins, unsigned int startVec, unsigned int numLocs, std::set<int>& slotList, std::map<int, std::vector<unsigned int> >& segChanToDumpMap);

	static void ReadPatternMemory(int slotNum, 
				      int slotSeg,
				      unsigned int loadAddr, 
				      int startVec, 
				      int numVec, 
				      std::vector<int> chansToDump,
				      std::vector< std::vector<unsigned int> >& vecMemData,
				      std::vector<uint64_t>& vecUinstData);
	
	void ReadDspMemory(int slotNum, 
			   int segNum, 
			   unsigned int startVec, 
			   unsigned int numVec,
			   std::vector<unsigned int>& dspMemory);
	    

	static void ReadPatternUinst(int slotNum, 
				      unsigned int segNum, 
				      unsigned int loadAddr, 
				      unsigned int startVec, 
				      unsigned int numVec, 
				      std::vector<uint64_t>& vecUinstData);


        unsigned int GetNumPVPGVectorsForScanChainVectors(unsigned int blockSize) const;
	
	double GetTimeLoadVecData() const { return m_timeLoadVecData; }
	double GetTimeLoadOpCodes() const { return m_timeLoadOpCodes; }
	double GetTimeLoadScanData() const { return m_timeLoadScanData; }

	// returns True if the vectors from the address given, and upto numVecsToCheck before
	// contain micro-instructions that are invalid on the last vector of the pattern (pass
	// in numVecsToCheck =2 to check the vector at address and address -1.
	bool InvalidLastVector(unsigned int address, int numVecsToCheck, UTLPatternMicroInstrData& InvalidInst, unsigned int& invaldVecOffset);

	int GetNumUSeqPins() const;
	UTL::StringS GetUSeqPinName(int useqPinIndex) const;
	UTL::PinML GetUSeqPins(int useqPinIndex) const;

	// Returns true if the address sepcified is in a scan chain and returns the scan Register number for that
	// scan chain and the bit number in the scan chain.  If the address is not part of a scan chain false is
	// returned and the scanRegNum and ScanVecBitNumber will be -1.
	bool GetScanDatalogInfo(unsigned int address, unsigned int scanbit, int& scanRegNum, int& ScanVecBitNumber);

	// Get the vector data for a pgid from the src pattern that correspond to the
	// specified destination blockNum. 
	void GetSrcVecData(UTLDigitalSlice slice, 
			   int blockNum,
			   int blockOffset,
			   int blockSize,
			   int pgid,
			   int bufferSize,
			   UTLSrcPatVarSupport utlSrcPat,
			   std::vector<short> &uncompDataBuffer);
	    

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
				UTLDigitalSlice slice);
	
	void GetScanGwidLookup(GX::ResAllocatorSlice *pResAllocSlice,
			       std::vector<unsigned int>& scanGwids,
			       UTLSrcPatVarSupport &utlSrcPat, 
			       std::vector<int>& validScanPins);
	    

	unsigned char TranslateScanData(int scanPin, 
				       unsigned int scanGwid,
				       std::map<unsigned short, unsigned char>& scanCellLookup,
				       unsigned short localScanData);
	    
	void DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData);
	    
	bool VerifyScanBlock(int blockNum, 
			     unsigned int startVec, 
			     UTLSrcPatVarSupport &utlSrcPat, 
			     std::vector<int>& validScanPins,
			     std::vector<unsigned int>& scanGwids,
			     std::vector<std::map<unsigned short, unsigned char>>& scanCellLookup,
			     std::map<unsigned int, std::vector<unsigned int > >& segSSPinsToValidScanPins);

	bool GetReolvedRefs(std::map<int, int>& resolvedAddrsMap);

	bool VerifyPattern(UTLDigitalSlice slice);

#endif // !defined(STAND_ALONE)

        // return number of bytes for the entire RPTi lookup table
        unsigned int GetSizeOfRPTiLookup();
        // Clear RPTi lookup table
        void ClearRPTiLookup();
        bool AddRptIEntry(unsigned int rptvalue, int vectorOffset, unsigned int *entryIndex);
        bool RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr);
        const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &GetRPTiLookupTable() const;
        const std::vector<unsigned int> &GetRPTiLookupTableRepeats() const;
        unsigned int GetRptIByIndex(unsigned int entryIndex);

	static unsigned int getNumActiveSites();

    //#ifdef DEBUG_GX_PATTERNLV
        // return number of 32-bit repeat counts in RPTi lookup table
        unsigned int GetNumOfRPTiUsage();
    //#endif
        GX_RPTiUsage * GetRPTiLookupTablePointer() { return m_rptiUsage; }


        void SetParPid(int pid) { m_parPId = pid; }
        int GetParPId() { return m_parPId; }
        void SetScanPid(int pid) { m_scanPId = pid; }
        int GetScanPId() { return m_scanPId; }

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

        enum GX_DiagSetupFlags {
            GX_DIAG_FLAG_VIRGIN   = 0x00,
            GX_DIAG_FLAG_LOAD_OPC = 0x01
        };

        static unsigned int GetDiagSetupFlags();
        static void SetDiagSetupFlags(unsigned int flags);
	static void EnableMTDMatch() { m_enable_mtd_match = true; }
	static bool GetMTDMatchEnableFlag() { return m_enable_mtd_match; }

        static unsigned int SCAN_GWID_TABLE[GX_STGPAT::GWID_DAT_ENUM::NUM_SCAN_GWID_LOAD_ADDR];

        static bool                 m_debugPrint;
        static bool                 m_scanDebugPrint;
        static bool                 m_printAddrOnly;
        static bool                 m_debugRptLoopCount;
        static bool                 m_debugDumpVld;
	static bool                 m_dumpLoadTimes;
	static bool                 m_enable_mtd_match;
	static bool                 m_singleThreadPatLoad;
	static bool                 m_verifyPat;

    protected:
        int m_patLVId;

	friend class GX_Translator;
    private:
        UTLInstrPatVarSupport    m_patLV;
        GX_GlobalData            m_globalData;
        std::vector<unsigned int>   m_blockBackgroundIds;   // the array of  default background vector IDs indexed by blocks
        int                         m_scanConfigId;         // scan config object
        unsigned int                m_parallelPhysicalAddr;
        unsigned int                m_scanPhysicalAddr;
        int                         m_loaderStatus;
        unsigned int                m_dataRatio;

        std::map<int, std::vector<UTL_PatternTrigger> >    m_syncRefMapping;
        int                            m_patternSize;
        GX_RPTiUsage*                m_rptiUsage;    // support up to 1K 32-bit indirect repeat counts.
        GX_ResolvedSubrData*                 m_subrData;    // contains subrotine  lookup table
        std::vector<unsigned int>     m_retVecLocData;
        std::vector<unsigned int > m_rptCpuAddressList;        // vector address list for RPT_CPU micro instruction used to check restriction
	std::vector<unsigned int> m_modify_to_mjsr;            // list of source vectors that need to be changed from JSR to MJSR
        GXRevNumber                 m_revNumber;         // revision numbers of gx translation
        bool                        m_validData;         // set to false if construtor or remap fails and read contains invalid data.

	bool ReadFileData();
	void Clear();


#if !defined(STAND_ALONE)
        bool m_dmaUsed;
	unsigned int numActiveSites;

        GX_PatternLV& operator=(const GX_Pattern&);

        //-----------------------------------------------------------------------------
	// Get the lvectorIds and pSelIds from the src pattern that correspond to the
	// specified destination blockNum.
        //-----------------------------------------------------------------------------
	void GetSrcIds(UTLDigitalSlice slice,
		       int blockNum,
		       int blockOffset,
		       int blockSize,
		       UTLSrcPatVarSupport utlSrcPat,
		       bool completeLoad,
		       std::vector<int>& lvectorIds,
		       std::vector<unsigned int>& pSelIds);
	    

        bool ApplyGlobalInfoToBlockInstruction(UTLDigitalSlice slice,
					       GX_InstrData& instrData,
					       int blockNum,
					       int blockOffset,
					       unsigned int blockSize,
					       std::vector<unsigned int> &vectorIdToGwidLookup,
					       unsigned int startVecId,
					       bool completeLoad);
        bool BuildParallelGwidTable(std::vector<int> &validPins, GX::ResAllocatorSlice *pResAllocSlice, UTLSrcPatVarSupport utlSrcPat);

        bool BuildScanGwidTable(int scanPinCount,
                                LTXC::Core::Resource scanRsrc,
                                GX::ResAllocatorSlice *pResAllocSlice,
                                UTLSrcPatVarSupport &utlSrcPat,
                                std::vector<int> &validScanPins);

        bool LoadOpcBlocks(UTLDigitalSlice slice,
                            std::vector<unsigned int> &vectorIdToGwidLookup,
                            unsigned int startAddr,
                            LTXC::Core::Resource &patRsrcs);

        bool LoadOpc(GX_InstrData& instrData, UTLDigitalSlice slice,
                    std::vector<unsigned int> &vectorIdToGwidLookup,
                    int currentBlock,
		    int blockOffset,
                    unsigned int startAddr,
                    LTXC::Core::Resource &patRsrcs,
                    bool completeLoad);

	void CreateScanSetupToValidScanPinsLookup(LTXC::Core::Resource &scanRsrcs,
						  std::map<unsigned int, std::vector<unsigned int > >& segScanSetupPins,
						  const std::vector<int>& validScanPins,  
						  std::map<unsigned int, std::vector<unsigned int > >& segSSPinsToValidScanPins);
	    
    

        //-----------------------------------------------------------------------------
        // Load the compressed scan data.
        //-----------------------------------------------------------------------------
        bool LoadScanData(UTLDigitalSlice slice,
			  int scanPinCount,
			  UTLSrcPatVarSupport &utlSrcPat,
			  std::vector<int> &validScanPins,
			  const std::vector<int> & pgidToSigIdLookup,
			  const std::vector<std::vector<bool>> & segIdxToSigIdxTable,
			  LTXC::Core::Resource &scanRsrcs,
			  bool completeLoad);


        GX::ResAllocatorSlice * GetResAllocatorSlice(UTLDigitalSlice slice);

	double m_timeLoadVecData;
	double m_timeLoadOpCodes;
	double m_timeLoadScanData;

	bool CreateSegIdToValueLookup(UTLDigitalSlice slice,
				      const std::vector<unsigned int>& siteValues,
				      std::map <unsigned int, int>& segidToValue,
				      const char* methodName);

	void ModifyRptInst (GX_ucVld& modiVld,
			    UTLDigitalSlice slice,
			    unsigned int startAddr,	       
			    unsigned int vecAddr, 
			    unsigned int value,
			    unsigned int origOpCode,
			    unsigned int origOperand,
			    LTXC::Core::Register &reg,
			    GX_PatMemHwAccess& pMemAcc);

        bool GlobalMappingModified(GX::ResAllocatorSlice* pResAllocSlice);
        void UpdateGlobalMapping(GX::ResAllocatorSlice* pResAllocSlice, UTLSrcPatVarSupport utlSrcPat);

 #endif // !defined(STAND_ALONE)

	//-------------------------------------------------------------------------------------------------------
	// Set the number of vectors for this pattern.
	//-------------------------------------------------------------------------------------------------------
	void SetPatternSize(int pattern_size) { m_patternSize = pattern_size; }





        static void (*testPort)( unsigned int * vldStream, unsigned int len );

        int m_parPId;        // parallel pid
        int m_scanPId;        // scan pid
        bool modLoadSize;     // load size is changed for PatAllocator unit test
	std::map<unsigned int, std::set<unsigned int> > m_siteToSegId;
	std::map<unsigned int, GXScanVecData> addrToScanData;
        static unsigned int DiagSetupFlags;
        int64_t m_PatternLoadTransactionCount;
        std::map<int, int> m_periodTSMapping;
        std::map<int, int> m_patSelectMapping;
        std::map<int, std::map<int, int>> m_LTSAMapping;

};

class GX_PatternLVManager {
    public:
        ~GX_PatternLVManager();

        // returns singleton instance
        static GX_PatternLVManager * Instance();


        // get PatternLV instance for plvid, or create one if necessary. 
	// Note: if there are no GX pins used by this pattern on the tester
	// the method will return NULL.
        GX_PatternLV * GetPatternLV(const UTLInstrPatVarSupport& instVar);

	// Returns the GX_PatternLV object for the patlvid, if one
	// does not exist it is created even if there are no GX filtered
	// pins (the tester contains GX baoards to the GX Translation).
        GX_PatternLV * GetPatternLVForTranslation(const UTLInstrPatVarSupport& instVar);


        // Store GX_PatternLV indexed by pid
        void SetPatternPid(int pid, GX_PatternLV* gx_plv);

        // Clear GX_PatternLV indexed by pid
        void ResetPatternPid(int pid);

        // get pointer to DMDS_PatternLV instance indexed by pid
        GX_PatternLV* GetPatternPid(int pid);

        void SetParallelPatternPid(int pid, GX_PatternLV* GX_plv);
        void ResetParallelPatternPid(int pid);
        //GX_PatternLV *GetParallelPatternPid(int pid);
        void SetScanPatternPid(int pid, GX_PatternLV* GX_plv);
        void ResetScanPatternPid(int pid);
        //GX_PatternLV *GetScanPatternPid(int pid);
		GX_PatternLV *GetParallelPatternPid(int pid);
		GX_PatternLV *GetScanPatternPid(int pid);
        void EnableSegmentLoading();
        bool IsSegmentToBeLoaded( int slot );
        void DisableSegmentLoading( int slot );

        // sbadalya 157757 05-26-2015
        // remove the patternlv object from the manager and destruct
        // the GX_PatternLV object.
        void DeletePatternLV(unsigned int patlvid);

    private:
        GX_PatternLVManager();
        std::vector<bool> m_loadedSlots;

        static GX_PatternLVManager * m_pInstance;
        std::vector<GX_PatternLV*>  m_patlvidArray;    // Indexed by PatternLVID, using separate parallel and scan LVId.
        std::vector<GX_PatternLV*>  m_parallelPidArray;        // Indexed by PID
        std::vector<GX_PatternLV*>  m_scanPidArray;     // Indexed by PID
};

#if !defined(STAND_ALONE)
#define DUMP_VLD 0

#if DUMP_VLD
#include <fstream>
#include <iostream>
#endif

//******************************************************************************************
//  class GX_ucVld -- uncompressed VectorLoadData for loading OPC and uncompressed data
//      representing the compressed pattern loading image for debugging purpose
//******************************************************************************************
class GX_ucVld
{
public:
    GX_ucVld(GX_STGPAT::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc);
   ~GX_ucVld();
   void addData( unsigned int data );
  // void addData( unsigned char data );
   //void addData( unsigned int, unsigned int, unsigned int );    // MPT
   void addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue );
   void endData();
   int load();
   unsigned int getDataCount() { return totalCount; }

   void dumpUnCompVld(short* dtaPtr, int pgid, int sigIdx, const char* name, UTLSrcPatVarSupport &utlSrcPat, int namespaceId, UTLDigitalSlice slice, bool isScan = false);
   //void dumpUnCompVld(short* dtaPtr, int count, int pgid, int sigIdx, const char* name);
   void dumpCmprsdVld( unsigned char* dtaPtr, int count );
   void dumpVldBlock();

private:
   void dumpHeader();
   void dumpHexWord( const unsigned int word );

private:
   unsigned int header;
   unsigned int data[GX_STGPAT::OPC_LOAD_ENUM::NUM_WORD_MODI_OPC_DATA_BUF];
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






