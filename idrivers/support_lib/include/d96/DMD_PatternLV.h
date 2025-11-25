//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: DMD_PatternLV.h
// Created: Aug 21, 1997
// Description:
//

#pragma once

// *****************************************************************************
// DMD_PatternLV.h
// *****************************************************************************


#include "DMD_PatternLVSupport.h"

#include "dev/UTLPatternSupport.h"
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#if !defined(STAND_ALONE)
#include <UTLDigitalSupport.h>
#include "UTLDMDHelpers.h"
#include "CSCRM_ResMap.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "DMD_WFCompiler.h"
#endif // !defined(STAND_ALONE)

#include <vector>

extern const char* UTL_DIGITAL_TYPE;
const unsigned int BLOCK_VECTOR_COUNT = 8192;

// Pattern content type value for D96_PatternLV objects. Value is 4 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int D96_PAT = 4;

class utl_PinML;
class DMD_Pattern;

class DMD_ScanSetup;


enum DMD_PatternLVStatus {
    DMD_StaleVectors  =		0x1,    /* Need servicing on vector loader */
    DMD_StaleUIRefs   =		0x2,	/* Need servicing on uinst loader */
    DMD_StaleUI   =		0x4,	/* Need servicing on uinst loader */
    DMD_StaleWFRefs   =		0x8,	/* Need servicing on WID loader */
    DMD_PatternStale  =		(DMD_StaleVectors | DMD_StaleUI | DMD_StaleUIRefs | DMD_StaleWFRefs),
    DMD_PatternLoaded =		0x200,	/* Pattern is loaded into tester memory */
    DMD_InitialLoad =           0x1000, /* This bit will be set if this is the initial pattern load */
};



struct DMD_PatLabelOffset {
    int label_offset;
    int generic_offset;
};

struct DMD_PatScanChainData {
  DMD_PatScanChainData():
    ChainId(0),
    NumPins(0),
    blockVectorData1(NULL),
    blockVectorData2(NULL),
    ScanPinLoc1(-1),
    ScanPinLoc2(-1) {}


  DMD_PatScanChainData(const DMD_PatScanChainData& other):
    ChainId(other.ChainId),
    NumPins(other.NumPins),
    blockVectorData1(other.blockVectorData1),
    blockVectorData2(other.blockVectorData2),
    ScanPinLoc1(other.ScanPinLoc1),
    ScanPinLoc2(other.ScanPinLoc2) {}

  ~DMD_PatScanChainData() {}

  int ChainId;
  int NumPins;
  short int* blockVectorData1;
  short int* blockVectorData2;
  int ScanPinLoc1;
  int ScanPinLoc2;
};


struct DMDLoopModData {
    DMDLoopModData() { endLoopOffset = 0; opcodeData.clear(); }

    unsigned int endLoopOffset;
    union DPinOpcodeData {
        unsigned int all;
        struct opcodeData_t {
          BITFIELD4(
 	    unsigned int cond : 3,
            unsigned int opcode : 5,
	    unsigned int loop1used: 1,
	    unsigned int spare : 23
	    )
        } opcode;
	void clear() {all = 0; }
    } opcodeData;
};


class DMD_GlobalData
{
   union DPin32Flags {
     unsigned int all;
     struct global_flags{
        BITFIELD12(
         unsigned int Cond : 1,           // TRUE -> if COND micro instruction encountered
         unsigned int CondJump : 1,       // TRUE -> if CJMP micro instruction encountered
         unsigned int CondJumpSubr : 1,   // TRUE -> if CJSR micro instruction encountered
         unsigned int EndLoopCPU:1,     // TRUE -> if ENDLOOP_CPU micro instruction encountered
         unsigned int LoopCPU:1,        // TRUE -> if LOOP_CPU micro instruction encountered
         unsigned int ResetFlag:1,      // TRUE -> if RESET_FLAG micro instruction encountered
         unsigned int SetFlag:1,        // TRUE -> if SET_FLAG micro instruction encountered
         unsigned int Trig:1,           // TRUE -> if TRIG micro instruction encountered
         unsigned int CEndLoop:1,       // TRUE -> if CENDLOOP micro instruction with F1, F2, or F3
         unsigned int SpareBitsB:1,     // Extra
         unsigned int SpareBitsC:2,     // Extra
         unsigned int SpareBitsD:20      // Extra
        )
      } dpin32;
     void Clear() { all = 0; }
   };


public:
    DMD_GlobalData();
    virtual ~DMD_GlobalData();

    // Returns count for vector types seen.
    unsigned int GetNumMatchVectors() {return m_matchVectorCount;}
    unsigned int GetNumStopVectors() {return m_stopVectorCount;}
    //unsigned int GetNumCaptureVectors() {return m_captureVectorCount;}
    unsigned int GetNumCaptureVectors();

    // Keep track of vector location where micro instructions were seen.
    void AddMatchVector(unsigned int location, unsigned int repeat_value);
    void AddStopVector(unsigned int location);
    void AddCaptureVector(unsigned int location);

    // Returns vector info. Returns status will be 0 if data is valid.
    int GetMatchVectorInfo(int index, int& dest_offset, int& match_rpt_value);
    int GetStopVectorInfo(int index, int& dest_offset);
    int GetCaptureVectorInfo(int index, int& dest_offset);
    unsigned int AllDPin96Flags(int& missingFlag) const;

    //Returns the size of a buffer in bytes required to store the whole object
    unsigned int GetBufSize();
    void Serialize(unsigned int *buf, bool bWrite = false);
    void SetBytesRead(unsigned int bytes_loaded) { m_bytes_read = bytes_loaded; }

    void DebugDump(FILE *file, int indent);

    // Flag methods
    void Cond(int val) { m_flags.dpin32.Cond = val; }
    int  Cond() const { return m_flags.dpin32.Cond; }
    void CondJump(int val) { m_flags.dpin32.CondJump = val; }
    int  CondJump() const { return m_flags.dpin32.CondJump; }
    void CondJumpSubr(int val) { m_flags.dpin32.CondJumpSubr = val; }
    int  CondJumpSubr() const { return m_flags.dpin32.CondJumpSubr; }
    void EndLoopCPU(int val) { m_flags.dpin32.EndLoopCPU = val; }
    int  EndLoopCPU() const { return m_flags.dpin32.EndLoopCPU; }
    void LoopCPU(int val) { m_flags.dpin32.LoopCPU = val; }
    int  LoopCPU() const { return m_flags.dpin32.LoopCPU; }
    void ResetFlag(int val) { m_flags.dpin32.ResetFlag = val; }
    int  ResetFlag() const { return m_flags.dpin32.ResetFlag; }
    void SetFlag(int val) { m_flags.dpin32.SetFlag = val; }
    int  SetFlag() const { return m_flags.dpin32.SetFlag; }
    void Trig(int val) { m_flags.dpin32.Trig = val; }
    int  Trig() const { return m_flags.dpin32.Trig ; }
    void CEndLoop(int val) { m_flags.dpin32.CEndLoop = val; }
    int  CEndLoop() const { return m_flags.dpin32.CEndLoop; }
    void GetFlagError(char*& buff);



    void AddLoopData( unsigned int startLocation, DMDLoopModData& endData)
    {
	m_loopData[startLocation] = endData;
    }
    

    std::map<unsigned int, DMDLoopModData> m_loopData;


protected:
    DPin32Flags     m_flags;

private:
    DMD_GlobalData(const DMD_GlobalData& obj);
    DMD_GlobalData& operator = (const DMD_GlobalData& obj);

    //if adding members  - be sure to return the correct size

    int m_missingCaptureData;
    int m_missingFlagData;
    unsigned int m_bytes_read;
    unsigned int m_matchVectorCount; //the number of match vectors
    std::vector<int> m_match_vector_loc;
    std::vector<int> m_match_vector_rpt;
    unsigned int m_stopVectorCount; //the number of stop vectors
    std::vector<int> m_stop_vector_loc;
    unsigned int m_captureVectorCount; //the number of vectors with a capture reference
    std::vector<int> m_capture_vector_loc;

};




class DMD_InstrDataRec
{
public:
    DMD_InstrDataRec();
    DMD_InstrDataRec(unsigned int microInst,
		     unsigned int operand,
		     unsigned int vectorDataIdx,
		     unsigned int wftIdx,
		     unsigned int flag);


    unsigned int GetMicroInstr() {return m_microInstr & 0xFFFF ;}
    void SetMicroInstr(unsigned int microInstr) {m_microInstr = (m_microInstr & 0xFFFF0000)  | ( microInstr & 0xFFFF) ;}
    unsigned int GetCondMicroInstr() {return (m_microInstr >>16) & 0xFFFF;}
    void SetCondMicroInstr(unsigned int condMicroInstr) {m_microInstr = (m_microInstr & 0xFFFF) | (condMicroInstr & 0xFFFF)<< 16;}
    unsigned int GetWFT(){return m_wftRef;}
    void SetWFT(unsigned int wft) { m_wftRef = wft;}
    unsigned int GetVectorId(){return m_srcVecId;}
    void SetVectorId(unsigned int vecId){ m_srcVecId = vecId;}
    unsigned int GetOperand(){return m_operand;}
    void SetOperand(unsigned int operand) {m_operand =  operand;}
    unsigned int GetDCStart(){return m_flags & 0x1;}
    void SetDCStart(unsigned int dcStart){m_flags  = (m_flags & 0xFFFFFFFE) | (dcStart & 0x1);}
    unsigned int GetDCEnd(){return ((m_flags & 0x2) >> 1);}
    void SetDCEnd(unsigned int dcEnd){m_flags = (m_flags & 0xFFFFFFFD) |  (dcEnd & 0x1)<<1;}
    unsigned int GetIgnoreFail(){return ((m_flags & 0x4) >> 2);}
    void SetIgnoreFail(unsigned int ignoreF){m_flags = (m_flags & 0xFFFFFFFB) |  (ignoreF & 0x1)<<2;}
    unsigned int GetFlags() {return m_flags;}   // used internally
    void SetFlags(unsigned int flags) { m_flags = flags;}   // used internally
    void Save(unsigned int *& buf) const;
    void Load(unsigned int *& buf);
    void Clear();


private:
   unsigned int m_microInstr;
   unsigned int m_wftRef;
   unsigned int m_srcVecId;
   unsigned int m_operand;
   unsigned int m_flags;
};


enum  DMD_InstFlags_t {
    DMD_InstNoFlags = 0,
    DMD_InstSendPipeline  = 0x80000000,
    DMD_InstMatchPipeline = 0x40000000

};

class DMD_InstrData
{
public:
    DMD_InstrData(unsigned int size = BLOCK_VECTOR_COUNT);
    virtual ~DMD_InstrData();

    unsigned int GetElemCount() {return m_records.size();}
    void AddElement(const DMD_InstrDataRec& elem) {m_records.push_back(elem);}
    DMD_InstrDataRec& GetLastElement() { return m_records.back();}
    // Destructive call - causes last element to be removed from class.
    int ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int num_instructions = 1);
    void Serialize(unsigned int *buf, bool bWrite = false);
    //getElem
    //Returns the size of a buffer in bytes required to store the whole object
    unsigned int GetBufSize();

    //returns the number of preallocated elements.
    //unsigned int GetSize(){ return m_microInstr.size();}
    DMD_InstrDataRec& operator [] (int vectorIdx);
    void print();
    void RemoveLastElement() { m_records.pop_back(); }



private:
    DMD_InstrData(const DMD_InstrData& obj);
    DMD_InstrData& operator = (const DMD_InstrData& obj);

    //if adding members  - be sure to return the correct size
    //unsigned int m_size;
    unsigned int m_elemCount; //the number of elements in the arrays. ( number of destination instructions)
    std::vector<DMD_InstrDataRec> m_records;

};



class DMDRevNumber : public TSRevNumber {
 public:
    DMDRevNumber();
    ~DMDRevNumber();
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions();

 private:
};


enum {
    DMD_PatternSize,
    DMD_GLobalDataSize,
    DMD_GLobalData,
    DMD_XrefSize,
    DMD_XrefData,
    DMD_RevisionDataSize,
    DMD_RevisionData,
    DMD_LastSectId
};

enum {
    DMD_BlockDataSize,
    DMD_BlockData,
    DMD_LastBlockSecId,
};

const uint64_t DMDOperandMask = 0xFFFFFFFF;
const uint64_t DMDOpcodeMask = 0x1F;
const uint64_t DMDCondShift = 5;
const uint64_t DMDCondMask = 0x7;
const uint64_t DMDDCShift = 8;
const uint64_t DMDDCMask = 0x3;


class DMD_PatternLV {

 public:
    DMD_PatternLV(int patlvid);
    DMD_PatternLV();
    virtual ~DMD_PatternLV();

    //-------------------------------------------------------------------------------------------------------
    // Returns name of the pattern object.
    //-------------------------------------------------------------------------------------------------------
    const char* GetName() const;

/*
    //-------------------------------------------------------------------------------------------------------
    // Display the Corrupt file error message with loading patterns.
    //-------------------------------------------------------------------------------------------------------
    void DisplayCorruptFileError() const;
*/

    //-------------------------------------------------------------------------------------------------------

/*LRS:  UTLPatternLV class is going away.  What do we use for this now?
    //-------------------------------------------------------------------------------------------------------
    // Return the cycle count for this pattern.
    //-------------------------------------------------------------------------------------------------------
    int GetPatternCount() const;

*/

    //-------------------------------------------------------------------------------------------------------
    // Return the number of vectors for this pattern.
    //-------------------------------------------------------------------------------------------------------
    int GetPatternSize() const { return PatternSize; }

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
    void ResetForcePatternReloadFlags(/*EVP_StaleVectors*/);

    //-------------------------------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------------------------------
    // Returns the Id for this Pattern  object.
    //-------------------------------------------------------------------------------------------------------
    int GetPatternLVId() { return PatLVId; }

    //-------------------------------------------------------------------------------------------------------
    // Returns the location of this load variation
    //-------------------------------------------------------------------------------------------------------
    int GetPID() const;

    //-------------------------------------------------------------------------------------------------------
    // Set the PID of the load variation.
    //-------------------------------------------------------------------------------------------------------
    void SetPID (int pid);

    //-------------------------------------------------------------------------------------------------------
    // Returns the physical load address of the patternLV
    //-------------------------------------------------------------------------------------------------------
    unsigned int GetPhysicalAddress() const;

    //-------------------------------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------------------------------
    // Set the physical load address of the patternLV
    //-------------------------------------------------------------------------------------------------------
    void SetPhysicalAddress(unsigned int physical_address);


    //-------------------------------------------------------------------------------------------------------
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

    //-----------------------------------------------------------------------------
    // Add entry in the Xref object.
    //-----------------------------------------------------------------------------
    void AddMainXrefEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index);

    //-------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------
    void InitTranslation();

    //-----------------------------------------------------------------------------
    // Return corresponding source pattern offset for given tester pattern offset
    //-----------------------------------------------------------------------------
    int GetGenericSourceOffset(int dest_offset);

    //-----------------------------------------------------------------------------
    // Return corresponding tester offset(es) for given source offset
    //-----------------------------------------------------------------------------
    int GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset);

    //-----------------------------------------------------------------------------
    // Get the global trans data.
    //-----------------------------------------------------------------------------
    int  GetGlobalData();

    //-----------------------------------------------------------------------------
    //  Fill globalInstrData from stream of ints.
    //-----------------------------------------------------------------------------
    void DeserializeGlobalData(unsigned int *serialized_data, unsigned int data_size);

#if !defined(STAND_ALONE)
    //-----------------------------------------------------------------------------
    //-----------------------------------------------------------------------------
    void NotifySyncRefMapping(int syncrefid, const std::vector<UTL_PatternTrigger>& patternTriggers);

    //-----------------------------------------------------------------------------
    // Check for micro-instructions that are 16M, 32M, or 64M specific.
    //-----------------------------------------------------------------------------
    bool CheckD96MicroInstructions(UTLSrcPatVarSupport &utlSrcPat,
          int signalCount, std::vector<int> &validPins, std::vector<int> &sigIdLookup,
          CSCRM_ResMap* pResMap, UTL_DMDHelpers* dmdHelper);

    //-----------------------------------------------------------------------------
    // Build the data lookup table.
    //-----------------------------------------------------------------------------
    bool BuildDataLookup(int signalCount, UTLSrcPatVarSupport &utlSrcPat,
          const DataLookUpTable &dataLookup, std::vector < std::vector <int> > &DataLU,
          std::vector<int> &validPins, std::vector<int> &sigIdLookup,
          CSCRM_ResMap* pResMap, int firstSignalID, int &largestPinDefined);

    //-----------------------------------------------------------------------------
    // Do all the pin setup that requires filtering for compile type, hardware type,
    // and null pins.
    //-----------------------------------------------------------------------------
    bool SetupPins(UTLDigitalSlice slice, UTLSrcPatVarSupport &utlSrcPat,
                   std::vector<int> &validPins,   std::vector<int> &validScanPins,
                   std::vector<int> &sigIdLookup, std::vector<int> &scanToPatternPins, int &largestPgid);
    static bool SetupPinsForSlotCal(UTL::PinML patPinML, int hwType, int digType,
        std::vector<int> &validPins, std::vector<int> &sigIdLookup, int &largestPgid);

    //-----------------------------------------------------------------------------
    // Build the local vector to gwid lookup table.
    //-----------------------------------------------------------------------------
    bool BuildLVectorIdToGwidLookup(std::vector<unsigned int> &vectorIdToGwidLookup, UTLSrcPatVarSupport &utlSrcPat);

    //-----------------------------------------------------------------------------
    // Load SyncRef micro instructions.
    //-----------------------------------------------------------------------------
    bool LoadSyncRefs();

    //-----------------------------------------------------------------------------
    // Load a slice of the pattern.
    //-----------------------------------------------------------------------------
    bool LoadSlice(UTLDigitalSlice slice, bool complete_load, int hwType);
    static int GetSlotCalVectorData(int blockNum, UTL_SrcBlkType block_type, int pin,
        short int* buffer, int buffer_size, bool compressData, bool completeLoad,
        bool force_seek = true);
    static bool LoadSlotCalSlice(UTL::PinML patPinML, int hwType);  // for DCV use

    //******************************************************************************
    // From here on down are the methods that have come in from the old DMD_Pattern
    //******************************************************************************
    unsigned int GetNumMatchVectors();
    unsigned int GetNumStopVectors();
    // returns match vector info, return status is 0 if data is valid
    int GetMatchVectorInfo(int index, int& dest_offset, int& match_rpt_value);
    int GetStopVectorInfo(int index, int& dest_offset);
	// return number of capture vectors programmed.
	unsigned int GetNumCaptureVectors();
	int GetCaptureVectorInfo(int index, int& dest_offset);
    int GetScanConfigId() const;
    void SetScanConfigId(int id);

    //-------------------------------------------------------------------------
    // Return value is the label offset in terms of the dest pattern, also returns
    // the offset of the label in terms of the generic pattern
    // Currently turned off since the Modify routines are no longer used.
    //-------------------------------------------------------------------------
    //int  GetLabelOffset(const StringS& label_name, int& generic_label_offset);

    // testing ports
    static void testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) );
    static void callbackVldTest( unsigned int *, unsigned int );
    static void EnableMTDMatch() {m_enable_mtd_match = true; }
    
    double GetTimeLoadVecData() { return m_timeLoadVecData; }
    double GetTimeLoadOpCodes() { return m_timeLoadOpCodes; }
    double GetTimeLoadScanData() { return m_timeLoadScanData; }

    //-------------------------------------------------------------------------
    // Returns true if the vector at the specified physical address contains
    // a micro-instruction other than NOP.  Returns false if instruction is NOP
    // or address in not the range of the vectors in this pattern. Also returns
    // the Source Pattern offset and the micro-instruction string if the patMemLoc
    // contains a micro-instruction. If the inst is a stop (STOP_IDLE, STOP_FAIL)
    // stop_inst will be true.
    //-------------------------------------------------------------------------
    bool AddressContainsMicroInstr(unsigned int patMemLoc, bool& stop_instr, int& srcOffset, std::string& microInst);

    bool GetScanLookups(UTLSrcPatVarSupport& utlSrcPat,	
			const DataLookUpTable& dataLookup,
			DMD_ScanSetup*& scanSetup,
			std::vector<std::vector<int16_t>>& scanIdToLCellId,
			std::vector<std::vector<int>>& ScanDataLU,
			std::vector<DMD_PatScanChainData>& ScanChainData,
			std::vector<int>& pgidToScanPinIndex,
			std::vector<int>& scanPinIndexToPatternPinIndex,
			std::vector<int>& validScanPins,
			std::vector<int>& validPins,
			int scanPinCount,
			bool& complete_load,
			int& num_scan_elements,
			int& chainCount,
			int LargestPgid);


    //-------------------------------------------------------------------------
    //  Pattern Verify methods.
    //-------------------------------------------------------------------------

    static bool ReadPatternMemory(int slotNum, 
				  unsigned int loadAddr, 
				  int startVec, 
				  int numVec, 
				  std::vector<int> chansToDump,
				  std::vector< std::vector<unsigned int> >& vecMemData,
				  std::vector<uint64_t>& vecUinstData);
	
    bool ReadScanMemory(int slotNum, 
			unsigned int startVec, 
			unsigned int numVec,
			unsigned int numScanElements,
			unsigned int vecsPerBoard,
			unsigned int numScanBuses,
			std::vector<std::vector<unsigned int>>& scanMemory);
	    


    void CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
				int num_vectors, 
				UTLSrcPatVarSupport &utlSrcPat,  
				std::vector < std::vector <int> > &DataLU,
				std::vector<int> validPins,
				int namespaceId, 
				UTLDigitalSlice slice,
				std::vector< std::vector<unsigned int> >& pgidVecMemData);
    
    void  CreateVerifyExpectData(std::vector< std::vector<unsigned int> >& pgidVecMemData, 
				 std::vector<int> validPins,
				 int slot,
				 std::vector< std::vector<unsigned int> >& channelvecMemData,
				 std::vector<int>& patChannels);
    
    bool VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
			    std::vector<uint64_t>& expecedUinstData,
			    std::map<int,int>& resolvedAddrsMap,
			    std::vector < std::vector <int> > &DataLU,
			    std::vector<int> validPins,
			    int startVec,
			    int numVectors, 
			    UTLSrcPatVarSupport &utlSrcPat,  
			    int namespaceId, 
			    UTLDigitalSlice slice);
    
    
    void DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData);
    
    bool GetReolvedRefs(std::map<int, int>& resolvedAddrsMap);


    bool VerifyPattern(UTLDigitalSlice slice, int hwType);

    static DMD_PatternLV* GetPatternLV(std::string patName, UTLDigitalSlice digSlice);


#endif // !defined(STAND_ALONE)

    void AddLoopData( unsigned int startLocation, DMDLoopModData& endData) { globalInstrData.AddLoopData(startLocation, endData); }

    static bool GetMTDMatchEnableFlag() { return m_enable_mtd_match; }

    DMDLoopModData& GetEndLoopData (int startLoopOffset) { return globalInstrData.m_loopData[startLoopOffset]; }

    unsigned int GetNumJumpDestinations() const;

    // DMD Revision methods.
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


 protected:
    int PatLVId;


    friend class DMD_Translator;
 private:

    bool ReadFileData();
    void Clear();
	

    UTLInstrPatVarSupport             PatLV;
    DMDGenericPatXref*                DMDXref;
    int                               PID;
    DMD_GlobalData                    globalInstrData;
    std::vector<int>                  m_blockBackgroundIds; //the array of  default background vector IDs indexed by blocks
    int                               m_ScanConfigId;     // scan config object
    unsigned int                      physical_addr;
    bool                              m_debugPrint;
    bool                              m_scanDebugPrint;
    bool                              m_printAddrOnly;
    bool                              m_verifyPat;
    std::map<int, std::vector<UTL_PatternTrigger> > SyncRefMapping;
    int                               PatternSize;
    int                               LoaderStatus;
    bool                              modLoadSize;
    DMDRevNumber                      m_revNumber;         // revision numbers of dmd translation
    bool                              m_validData; 

    static bool                       m_enable_mtd_match;

    static void (*testPort)(unsigned int *, unsigned int);

    //-------------------------------------------------------------------------------------------------------
    // Set the number of vectors for this pattern.
    //-------------------------------------------------------------------------------------------------------
    void SetPatternSize(int pattern_size) { PatternSize = pattern_size; }

#if !defined(STAND_ALONE)





    std::map <StringS, DMD_PatLabelOffset> m_LabelToOffset;

    DMD_PatternLV& operator=(const DMD_Pattern&);
    void FinalizeSVB(csc::UINT32* svbBuf,int svbSize, int chainCount);
    void DumpSVS(csc::UINT32* svsBuf, int svsBufSize, int chainCount);

    void FillScanBlockData(int currentBlock,
        int numBlocks,
        int numScanElements,
        int& scan_element,
        csc::UINT32 *& svbBuf,
        csc::UINT32 svbSize,
        int scanPinCount,
        std::vector<int> &scanToPatternPins,
        std::vector<int> &scanPinIndexToPgid,
        std::vector < std::vector <int> >& ScanDataLU,
        DMD_ScanSetup* scanSetup,
        UTLSrcPatVarSupport& utlSrcPat,
        short int **blockVectorData,
        std::vector<DMD_PatScanChainData>& ScanChainData);

    double m_timeLoadVecData;
    double m_timeLoadOpCodes;
    double m_timeLoadScanData;

#endif // !defined(STAND_ALONE)
};



class DMD_PatternLVManager{
   public:
        ~DMD_PatternLVManager();

        // returns singleton instance
        static DMD_PatternLVManager * Instance();

        // get PatternLV instance for plvid, or create one if necessary. 
	// Note: if there are no DMD pins used by this pattern on the tester
	// the method will return NULL.
        DMD_PatternLV * GetPatternLV(int plvid);

	// Returns the DMD_PatternLV object for the patlvid, if one
	// does not exist it is created even if there are no DMD filtered
	// pins (the tester contains DMD baoards to the DMD Translation).
        DMD_PatternLV * GetPatternLVForTranslation(int plvid);
        



    // sbadalya 157757 05-26-2015
    // remove the patternlv object from the manager and destruct
    // the DMD_PatternLV object.
    void DeletePatternLV(unsigned int patlvid);

   private:
	DMD_PatternLVManager();

        static DMD_PatternLVManager * m_instance;
        std::vector<DMD_PatternLV*>  m_patlvidArray; // Indexed by PatternLVID
	std::vector<DMD_PatternLV*>  m_pidArray;     // Indexed by PID
};

