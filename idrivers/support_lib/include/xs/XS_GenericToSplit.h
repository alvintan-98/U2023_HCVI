#ifndef XS_GENERIC_TO_SPLIT_H
#define XS_GENERIC_TO_SPLIT_H

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: XS_GenericToSplit.h
// Created: Oct 1, 2010
// Description:
//
// Change Log:
//   GLT 10/01/2010 - Moved GenericToSplit translator into the physical driver.
//
// ***************************************************************************** 
// XS_GenericToSplit.h - The XSeries translator class.
// ***************************************************************************** 

#pragma once

#include <XS_Pattern.h>
#include <vector>
#include <bitset>
#include <string>

typedef short int16;
typedef unsigned int unsigned32;





#define EVP_MinDpmVecsForSwitch 2

enum EVP_GenericDestPatType {
    EVP_GenericCPMOnly,
    EVP_GenericCPMOnlyWithKA,
    EVP_GenericDPMOnly,
    EVP_GenericMixed,
    EVP_GenericNoPat,
    EVP_GenericError
};


#define EVP_TransSplitLDA   0
#define EVP_TransExpLastRpt 1
#define EVP_TransPadLstVec  2

// The following are the vector types for the VectorTypes
// array. 


#define  EVP_GenericCpmVec           0x00001
#define  EVP_GenericDpmVec           0x00002
#define  EVP_GenericCpmLDAVec        0x00004
#define  EVP_GenericInvalidLastInst  0x00008
#define  EVP_GenericExpLastRpt       0x00010
#define  EVP_GenericRptVector        0x00100
#define  EVP_GenericRelOffset        0x00200
#define  EVP_GenericKAVec            0x00400
#define  EVP_PadVecNeeded            0x00800
#define  EVP_GenericPreLoop          0x01000
#define  EVP_GenericLoop             0x02000
#define  EVP_GenericPostCLoop        0x04000
#define  EVP_GenericPreEndLoop       0x08000
#define  EVP_GenericEndLoop          0x10000
#define  EVP_GenericPostCEndLoop     0x20000
#define  EVP_GenericRptCpu           0x40000
#define  EVP_GenericFlagMask         0x7FF18

#define  EVP_GenericPatTypeVecMask   0x0F


// This enum is used for generic pattern translatiosn
enum EVP_SplitMicroType {
  EVP_SplitRpt = 0,
  EVP_SplitRptwithOther = 1,
  EVP_SplitFlowControl = 2,
  EVP_SplitKAInstr = 3,
  EVP_SplitCpmOther = 4,
  EVP_SplitNop = 5,
  EVP_SplitCjmp = 6,
  EVP_SplitPinRefInst = 7,
  EVP_SplitInstMask          = 0x00000007,
  EVP_SplitRptCpu            = 0x00100000,
  EVP_SplitPreLoop           = 0x00200000,
  EVP_SplitLoop              = 0x00400000,
  EVP_SplitPostLoop          = 0x00800000,
  EVP_SplitPreEndLoop        = 0x01000000,
  EVP_SplitEndLoop           = 0x02000000,
  EVP_SplitPostEndLoop       = 0x04000000,
  EVP_SplitLoopFlagMask      = 0x07F00000,
  EVP_SplitInvalidLastInst   = 0x08000000,
  EVP_SplitRptLastVec        = 0x10000000,
  EVP_SplitAddPadVec         = 0x20000000,
  EVP_SplitContainsRelOffset = 0x40000000,
  EVP_SplitContainsLabel     = 0x80000000

};



//----------------------------------------------------------------------------------------
// This class is contains the data that is created when a normal mode Micro Instrunction
// is translated into a Xn mode micro instruction. It stores upto 3 micro instructions 
// (1 micro-instruction for vector pair, that the source instruction is translated to).
//----------------------------------------------------------------------------------------
class XS_MicroInstrTranslationData {
 public:
    
    //------------------------------------------------------------------------------------
    // Default Constructor
    //------------------------------------------------------------------------------------
    XS_MicroInstrTranslationData();
    
    //------------------------------------------------------------------------------------
    // Destructor
    //------------------------------------------------------------------------------------
    ~XS_MicroInstrTranslationData();
    
    
    //------------------------------------------------------------------------------------
    // Sets all DestinationInstrs to NULL, delete memory first if required (looks at the
    // InstrFlags to see if the memory was created or not, if created, deletes memory, then
    // sets to NULL.
    //------------------------------------------------------------------------------------
    void ClearTranslatedMicros();
    
    //------------------------------------------------------------------------------------
    // Clears the contents of the PrevTransMicro data member. If the memory was created
    // it will be deleted then set to NULL.
    //------------------------------------------------------------------------------------
    void ClearPrevMicroInstr();
    
    //------------------------------------------------------------------------------------
    // Sets the DestinationInstr at specified specifed index to the value in micro. If
    // create_memory is true, new memory will be allocated and strcpy will be done to 
    // copy mico to it (the appropriate InstrFlag will be set to designate that this memory
    // needs to be deleted).
    //------------------------------------------------------------------------------------
    void SetMicroInstr(int index, XSPatternMicroInstrData);
    
    //------------------------------------------------------------------------------------
    // Returns a pointer to the micro instruction for the specified index.
    //------------------------------------------------------------------------------------
    XSPatternMicroInstrData GetMicroInstr(int index) const;

    //------------------------------------------------------------------------------------
    // Sets the DestinationLabel at specified specifed index to the value in label. If
    //------------------------------------------------------------------------------------
    void SetLabel(int index, std::string label);

    //------------------------------------------------------------------------------------
    // Returns a pointer to the label at the specified index.
    //------------------------------------------------------------------------------------
    std::string GetLabel(int index) const;
    

    //------------------------------------------------------------------------------------
    // Returns the number destination instructions stored in the object
    //------------------------------------------------------------------------------------
    int GetNumDestInstrs() { return DestinationInstr.size(); }
    
    //------------------------------------------------------------------------------------
    // Returns a pointer to the previously translated micro instruction. This will be NULL
    // if the destination vector is an even vector, if the current destination vector is
    // odd, it will contain a pointer to the micro-instruction that was translated for the
    // even vector.
    //------------------------------------------------------------------------------------
    XSPatternMicroInstrData GetPrevTransMicroInstr() const;
    
    //------------------------------------------------------------------------------------
    // Sets the PrevTransMicro to value in micro. If create_memory is true, new memory will 
    // be allocated and strcpy will be done to copy mico to it (the appropriate InstrFlag 
    // will be set to designate that this memory needs to be deleted).
    //------------------------------------------------------------------------------------
    void SetPrevTransMicro(XSPatternMicroInstrData micro);
    
    
    
 private:
    std::vector<XSPatternMicroInstrData> DestinationInstr;
    std::vector<std::string> DestLabel;
    XSPatternMicroInstrData PrevTransMicro;
};




#define EVP_GenericPatCpmIndex 0
#define EVP_GenericPatDpmIndex 1

//====================================================================================
//  EVP_VectorGroup - This class is used to convert normal mode pattern data into
//  MultiState/MuxMode pattern data. When a MultiState/MuxMode pattern is compiled
//  the vector string is first compiled in to cellids, labelids, micro-instruction ids
//  This data will be stored in the EVP_VectorGroup object for all the
//  vectors in the group. The size of the group is set based on the type of translation
//  it is to perform. This is done by the inherited VetorGroup classes.
//  When all the vectors in the group have been compiled, the data will be converted 
//  to one vector, whichd will be written to the pattern workspace.
//====================================================================================

#define EVP_VGVectorConverted  0x1
#define EVP_VGConvertedFalse 0


enum TranslationState {
   LV_TranslationNeeded,
   LV_TranslationInProgress,
   LV_TranslationDone
};


#if defined(HFM_SUPPORT)
// **************************************************************************************
// **************************************************************************************

// ==============================================================================
// Contains groups of vector data required to Split Generic PatternMode patterns
// into Cpm/Dpm patterns. When PatternMode pattern is translated its vector group
// data is stored in this object until the group is full. Then the group is translated
// (split into Cpm/Dpm vectors each "vector" will contain this VectorGroup of
// vectors.
// ==============================================================================
class GenericVectorGroup {
  
 public:
  // ------------------------------------------------------------------------------
  // Constructor for the GenercVectorGroup object
  // ------------------------------------------------------------------------------
  GenericVectorGroup(int num_pins, int vector_group_size);

  // ------------------------------------------------------------------------------
  // Destructor
  // ------------------------------------------------------------------------------
  ~GenericVectorGroup();

  // ------------------------------------------------------------------------------
  // Add information to the GenercVectorGroup
  // ------------------------------------------------------------------------------
  int AddVectorData (int loc, int16* vec_data, int vector_id, const char* micro, UTLPatternLV* destpat);

  // ------------------------------------------------------------------------------
  // Set the MicroInstruction in the GenercVectorGroup
  // ------------------------------------------------------------------------------
  void SetMicroInstr(const char* micro);

  // ------------------------------------------------------------------------------
  // Returns TRUE if the vector group is full
  // ------------------------------------------------------------------------------
  boolean VectorGroupFull() { return VectorGroupIndex == VectorGroupSize-1; }

  // ------------------------------------------------------------------------------
  // Returns the vector data for the specified index. If the index is 0, micro_inst
  // will be MicroInstr, otherwise it will be NULL (or "NOP").
  // ------------------------------------------------------------------------------
  int16* GetVectorData(int index, int& vectorid, char*& micro_inst);

  // ------------------------------------------------------------------------------
  // ------------------------------------------------------------------------------
  const char* GetMicroInstr() { return MicroInstr; }

  // ------------------------------------------------------------------------------
  // Prepare the vector group to be used for the next group of data.
  // ------------------------------------------------------------------------------
  void Clear();

  // ------------------------------------------------------------------------------
  // Returns the source vector location for the first vector in the group.
  // ------------------------------------------------------------------------------
  int GetVectorGroupStartLoc() { return GroupStartVectorLoc; }


 private:
  int            VectorGroupSize;
  int            VectorGroupIndex;
  int            NumPins;

  int            GroupStartVectorLoc;   // storage for vector location of the first vector in the group
  char*          MicroInstr;            // storage for MicroInstruction for the group
  VInt16_2dArray VectorData;            // storage for VectorData if VectorGroupSize is greater than 1
  VIntArray      VectorIds;             // storage for the VectorIds if VectorGroupSize is greater than 1

  int16*         VectorDataSingleVec;  // storage for vector data if VectorGroupSize == 1
  int            VectorIdSingleVec;    // storage for vectorid if VectorGroupSize == 1
};



#endif // HFM_SUPPORT


class XS_SplitPatMicroInsts {
 public:
    XS_SplitPatMicroInsts(const UTLSrcPatVarSupport& srcPat);
    ~XS_SplitPatMicroInsts();

    int SplitPattern();
    void PrepareForSplit();
    bool ContainsCpmMicroInstr() const;
    unsigned int* CreateMicroInstList(int& num_vecs, int& status);
    int ConvertMicroInstFlag(int micro_inst_flag) const;

    // Translate Generic Micro instructions into one or more tester specific
    // instructions.
    int TranslateGenericMicroInst(int translation_mode, 
				  int max_rpt_count, 
				  const UTLPatternMicroInstrData& source_micro, 
				  XS_MicroInstrTranslationData& translated_micro_insts,
				  int& num_dest_vectors, 
				  int& rpt_count,  
				  int trans_sub_mode, 
				  bool cpmCallingDpm,
				  const char* pattern_name);

    // Translate tester specify micro instructions which contain rpt or rpt with other
    // into the required number of rpt vectors.
    int TranslateVRpt(int max_rpt_count, 
		      const XSPatternMicroInstrData& source_micro, 
		      XS_MicroInstrTranslationData& translated_micro_insts,
		      int& num_dest_vectors, 
		      int& rpt_count,  
		      bool cpm_instr,
		      const char* pattern_name);

    
    int TranslateSourceVectorData(int source_addr,
				  const UTLPatternMicroInstrData& micro);

    int TranslateSourceVector(int source_loc);
    int AddCpmVector(int src_vec, const XSPatternMicroInstrData& micro, const std::string& labelName);
    int AddDpmVector(const XSPatternMicroInstrData& micro);
    int AddCpmCallingDpmVector (int source_addr);

    EVP_GenericDestPatType CreateVectorTypes(unsigned32* microlist, 
					     int num_vecs, bool force_cpm);


    void InitGenericXref();
    void SetGenericXrefNumDpmVecs(int dpm_vec_offset);
    void AddGenericExpEntry (int generic_addr, int new_end);
    void AddGenericCpmDpmEntry (int generic_addr, int dpm_end, int cpm_end);
    void AddGenericCpmVRptEntry (int cpm_addr, int new_end);
    void AddGenericDpmVRptEntry (int dpm_addr, int new_end);
    void SerializeXref(IntVector& data);
    int  GetNumXrefElements() const;
    int GetReferenceData (const UTLPatternMicroInstrData& source_micro, XSPatternMicroInstrData& translated_micro);

    std::vector<int>& GetCpmMicroIds()   { return cpm_micro_ids; }
    std::vector<int>& GetCpmSrcOffsets() { return cpm_src_offsets; }
    std::vector<int>& GetDpmMicroIds()   { return dpm_micro_ids; }
    std::vector<int>& GetDpmSrcOffsets() { return dpm_src_offsets; }
    XS_TSLabelTable& GetCpmLabels()      { return cpm_labels; }
    XS_TSLabelTable& GetDpmLabels()      { return dpm_labels; }
    XS_TSMicroRefTable& GetMicroInstRefs() { return  XSMicroRefs; }
    
    int GetDestAddr (int generic_addr, bool& cpm_address, int& dest_start, int& dest_end);

    EVP_GenericDestPatType GetDestPatType() { return DestPatType; }
    unsigned int GetDPMPatternCount() { return DPMPatternCount; }
 private:

    // convert generic instr values to Cpm/Dpm instruction values. Converts instr, instr3, and instr4
    // values, copies TRIG, INIT, HOLD, NEXT, START data. Used by TranslateGenericMicroInst
    XSPatternMicroInstrData TranslateGenericInstrToTS(const UTLPatternMicroInstrData& source_micro, bool cpm_inst);

    std::vector<int> cpm_micro_ids;
    std::vector<int> cpm_src_offsets;
    std::vector<int> dpm_micro_ids;
    std::vector<int> dpm_src_offsets;
    std::set<int> background_vector_offsets;
    XS_TSLabelTable  cpm_labels;
    XS_TSLabelTable  dpm_labels;

    UTLSrcPatVarSupport  SourcePat;
    int                  NumDestLVs;
    EVP_GenericDestPatType DestPatType;

    //    VIntArray VectorTypes;    // array contains vector type information for all source vectors
    //    VIntArray SrcMicroInstrIds; // array contains source  vector micro-instr ids for all source vectors

    std::vector<int> VectorTypes;    // array contains vector type information for all source vectors
    std::vector<int>  SrcMicroInstrIds; // array contains source  vector micro-instr ids for all source vectors


    int MaximumCpmRptCount;
    int MaximumDpmRptCount;
    int MaximumDpmOSRptCount;
    int DpmFillPipeline;
 
    int GenericExpAddr;       // address in generic expanded pattern, pattern after expanding rpts to create LDA vectors.
    int CpmSplitAddr;         // cpm address in split cpm pattern before virtual rpt expansion
    int CpmExpAddr;           // cpm address in final cpm pattern (pattern after ldaexpand and vtlrpt/
    int CpmExpStartAddr;      // cpm address at the after CpmCallingDpm vector is added but before new vector is processed.

    int CpmLabelIndex;        // if the Cpm Vector contains a label, this index will point to so its contents can be updated
    int NumSourceVecs;        // number of source vectors in the Generic part of the pattern (does not include KAP vectors).

    int CurrentDpmCount;  // repeat count for cpm pat needed to execute dpm vectors
    int PrevVecType;      // memory type of the previous vector.

    int DpmExpAddr;       // dpm address in Final DPM pattern, this is after split and Virtual Repeat expansion
    int DpmSplitAddr;     // dpm address split dpm pattern before virtual rpt expansion
    int DpmLabelIndex;    // if the Dpm Vector contains a label, this index will point to so its contents can be updated
    int DpmLabelNum;      // number which increments for each DPM label added to the pattern.
    int AddDpmLabel;      // TRUE if we need to add a new label to the DPM pattern.
    int ContainsKA;       // TRUE if the pattern contains a KA instruction, this tells the translator to 
                       
    int TranslatedInstNum;
    std::vector<int> CurrentLoopLabelNum;  // loop number per counter
    std::vector<int> NextLoopLabelNum;     // next loop number per counter
    unsigned int DPMPatternCount;   // Total pattern count for DPM patterns (rpt +nop)

    XS_MicroInstrTranslationData ExpSourceTranslatedMicros;  // Translated micros for Expanding rpt to add LDA
    XS_MicroInstrTranslationData CpmVirtRptTranslatedMicros; // TranslateMicros to do Cpm VirtualRpt expansion.
    XS_MicroInstrTranslationData DpmVirtRptTranslatedMicros; // TranslateMicros to do Dpm VirtualRpt expansion.

    int                 _sourceAddr;          // address of the vector in the source load variation
    XSGenericPatXref    XSXref;
    XS_TSMicroRefTable  XSMicroRefs;
    int                 CpmRptSubNum;         // number of current rpt subroutine

    int                 selectLoc;
    std::set<int>       DspRefIdSet;
    int                 PreviousLoopType;
   

};


class Generic_ToSplitXn :public UTLBaseTranslator {
public:

  // ------------------------------------------------------------------------------
  // Constructor to for object used to convert a src into a Xn pattern.
  // ------------------------------------------------------------------------------
    Generic_ToSplitXn(int transid, 
		      UTLSrcPatVarSupport source_lv, 
		      std::vector<UTLInstrPatVarSupport> dest_lv,
		      const XS_SplitPatMicroInsts* split_data);
     
  // ------------------------------------------------------------------------------
  //  Destructor
  // ------------------------------------------------------------------------------
  ~Generic_ToSplitXn();

  static void SetErrorInfo(int src_line_number, const char* dataStr, int error_type, int error_loc = -1);


  // ------------------------------------------------------------------------------
  // This method performs a complete translation of the source Generic 
  // UTLPatternLV into Cpm/Dpm patternLVs.
  // ------------------------------------------------------------------------------
  virtual int Translate();

  
#if !defined(STAND_ALONE)
  // ------------------------------------------------------------------------------
  // Do a partial translation for the specified vector
  // ------------------------------------------------------------------------------
  virtual int Translate(UTL_TranslationType type, int loc);
  
#endif

  // ------------------------------------------------------------------------------90
  // Translates a user vector (source vector) at compile time.
  // ------------------------------------------------------------------------------
  virtual int TranslateUserVector (short* vector_data, 
				   int num_pins, 
				   const char* micro_instr, 
				   int& vector_id);
  
  // ------------------------------------------------------------------------------
  // ------------------------------------------------------------------------------
  virtual int AddTranslatedLabel(int source_offset, const char* label_name);
  

  
  // ------------------------------------------------------------------------------
  // Finish up translation, add extra vector if needed to make an even number of
  // vectors, cleanup objects, write the last block of the file.
  // ------------------------------------------------------------------------------
  virtual void ParallelTranslationCompete();

  static bool XS_RequiresCompleteTranslation(UTL_TranslationType type);
  
  
 private:



  // ------------------------------------------------------------------------------
  // Add a Cpm Calling DPM vector to the dest_lv at the specified address, using
  // the specified micro-instruction
  // ------------------------------------------------------------------------------
  void AddCpmCallingDpmVec(UTLInstrPatVarSupport& dest_lv,
			   int& dest_addr, 
			   int dest_microid,
			   int dest_vectorid);
  
  
  // ------------------------------------------------------------------------------
  // Translate the source vector at the specified offset into the required destination
  // vector. The return value is the status. Status of 0 is good, non-zero is an error.
  // ------------------------------------------------------------------------------
  int TranslateSourceVector(UTLInstrPatVarSupport& dest_lv, 
			    int src_offset, 
			    int& dest_addr, 
			    int dest_microid,
			    std::vector<std::vector< short int> >& src_vec_data,
			    int dest_vecid);
      

  // ------------------------------------------------------------------------------
  // Read the source patterns block data for the specified block. Returns
  // the block size
  // ------------------------------------------------------------------------------
  int GetVecBlockData(int block,
		      int data_ratio,
		      std::vector<std::vector< short int> >& vec_data);
  
  // ------------------------------------------------------------------------------
  // Translate the data created from the XS_SplitPatMicroInsts class into the
  // destination pattern.
  // ------------------------------------------------------------------------------
  int TranslatePattern(UTLInstrPatVarSupport& dest_lv, 
		       std::vector<int>& micro_ids,
		       std::vector<int>& src_offsets);
    
    XSPatWS::XS_PatternWorkSpace*       PatternWorkSpace;
    std::vector<int>                    SrcAddrToSrcBlock;
    std::vector<int>                    SrcAddrToSrcDataRatioBlock;
    std::vector<int>                    DestPinList;
    int                                 LargestPgid;
    int                                 DataRatio;
    UTLSrcPatVarSupport                 SourcePat;
    std::vector<UTLInstrPatVarSupport>  DestLVs;
    XS_SplitPatMicroInsts*              SplitData;  
    int                                 GenericPatCpmIndex;  // No longer hardcoded to 0
    int                                 GenericPatDpmIndex;  // No longer hardcoded to 1
  
};

#endif
    



