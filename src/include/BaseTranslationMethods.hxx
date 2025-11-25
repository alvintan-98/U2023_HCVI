//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: BaseTranslationMethods.hxx
// Created: Aug 29, 1994
// Description:
//
// Change Log:
//   GLT 04/02/96 - rename TranslationMethod.hxx to BaseTranslationMethods.hxx and
//                  and removed EFM translation classes from this file. They will now
//                  be in EFMTranslationMethods.hxx. Also some of the data types and
//                  methods were moved from BaseToEFM to BaseTranslation.
//
// $Log$
//
//

#ifndef BASE_TRANSLATION_METHODS_HXX
#define BASE_TRANSLATION_METHODS_HXX

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#else
// The object is to be build for use in shared memoryw


#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#endif // defined(STAND_ALONE)

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif


#define EVP_GenericSelectDPM 4095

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

enum EVP_TransGroupType {
  EVP_MuxTranslation,
  EVP_XnTranslatio,
  EVP_DVMTranslation,
  EVP_NoTranslation
};

class EVP_VectorGroup {

public:
  
  // --------------------------------------------------------------
  // Construct an empty VectorGroup object.
  // --------------------------------------------------------------
  EVP_VectorGroup ();
  

  // --------------------------------------------------------------
  // Destructor, remove the memory created
  // --------------------------------------------------------------
  virtual ~EVP_VectorGroup ();

  // --------------------------------------------------------------
  // Sets the LargestUserPgid data member.
  // --------------------------------------------------------------
  void SetNumPins(int num_pins) { NumPins = num_pins; }

  // --------------------------------------------------------------
  // PreSize the internal arrays
  // --------------------------------------------------------------
  void PreSizeArrays(int num_pins, int num_vecs);
  
  // --------------------------------------------------------------
  // Create the memory for the VectorGroup object and intialize data
  // members.
  // --------------------------------------------------------------
  virtual void Initialize (EVP_ExecutionMode exec_mode, PatternLV* patlv) = 0;
  
  // --------------------------------------------------------------
  // Add vector information to the group. The cellids are the normal
  // mode pattern cellids, they will be converted to MultiState/MuxMode
  // cellids by this object when all the vectors in the group have
  // been added to the object.
  // --------------------------------------------------------------
  void AddVector(int source_offset, int16* cellids, int vectorid,
		 int16* orig_cellids, int orig_vectorid);


  // --------------------------------------------------------------
  // Add the micro-instruction for the vector group. This method
  // checks to make sure this is the first vector of the group, if
  // it is not an error message is displayed and the return value
  // is set to a non zero value (invalid status).
  // --------------------------------------------------------------
  int SetMicroInst(int source_offset, 	
		   PatternErrorObject* errorptr, 
		   const char* microinst,  
		   int micro_instid);

  // --------------------------------------------------------------
  // Tells the object there is no more data for this vector.
  // --------------------------------------------------------------
  void EndVectorData();

  // --------------------------------------------------------------
  // Clears previous VectorGroups data from the object in preparation
  // for the next vector group to compile.
  // --------------------------------------------------------------
  void Clear (int test_convert_multicell = FALSE);

  // --------------------------------------------------------------
  // Returns the Converted VectorID for the vector group
  // --------------------------------------------------------------
  int  GetConvertedVectorId() { return ConvertedVectorId; }
  
  // --------------------------------------------------------------
  // Returns the vector number for the converted vector in the Mux/MultiState
  // pattern. The InternalVectorOffset is the vector number in the source pattern.
  // For example, if we are on a group starting at source vector 8 and there are
  // 4 vectors in the group, the converted vector will be vector 2.
  // --------------------------------------------------------------
  int GetConvertedVectorNum() { return (FirstVectorOffset / NumVectorsInGroup); }
  
  // --------------------------------------------------------------
  // Returns the vector offset in the users pattern, for the first 
  // vector in the group.
  // --------------------------------------------------------------
  int GetFirstVectorOffset() { return FirstVectorOffset; }

  // --------------------------------------------------------------
  // Returns TRUE if all the vectors in the group have been filled.
  // --------------------------------------------------------------
  int GroupFull() { return (InternalVectorOffset==NumVectorsInGroup); }

  // --------------------------------------------------------------
  // Returns TRUE if all some of 1 or more vectors in the group are
  // full, but the whole group is not full.
  // --------------------------------------------------------------
  int PartialGroup() { return (InternalVectorOffset >0 && InternalVectorOffset < NumVectorsInGroup); }

  // --------------------------------------------------------------
  // Converts the contents of the VectorGroup in to a single MultiState/Mux
  // mode vector. The return value is the status, 0 is good, non zero means
  // an error, this method display the error message.
  // --------------------------------------------------------------
  virtual int ConvertVectorGroup(EVP_TransGroupType next_translation_type) = 0;

  // --------------------------------------------------------------
  // Returns the converted Cellids of the MultiState/Mux mode vector.
  // --------------------------------------------------------------
  int16* GetConvertedVector(int& num_pins);

  // --------------------------------------------------------------
  // Returns the converted OriginalCellIds if they are needed for
  // the next stage of the translation.
  // --------------------------------------------------------------
  virtual int16* GetConvertedOrigVector() const;

  // --------------------------------------------------------------
  // Returns the converted Original VectorIds if it is needed for
  // the next stage of the translation.
  // --------------------------------------------------------------
  virtual int GetConvertedOrigVectorId() const;

  // --------------------------------------------------------------
  // Returns the number of vectors in the VectorGroup. This number is
  // based on the PatternMode and number of states.
  // --------------------------------------------------------------
  int  GetNumVectorsInGroup() const { return NumVectorsInGroup; }

  // --------------------------------------------------------------
  // Returns the number of pins in the source pattern.
  // --------------------------------------------------------------
  int  GetUserNumPins() const { return NumPins; }

  // --------------------------------------------------------------
  // Returns the VectorId for the specfied vector index.
  // --------------------------------------------------------------
  int GetVectorId(int index) const;
  
  // --------------------------------------------------------------
  // Returns the SourceCellId for the specified index (this is used
  // for DVM translations, in DVM the vector group simply stores the
  // source vectors data until the group is full, then it outputs the
  // same cellids).
  // --------------------------------------------------------------
  int16* GetSourceCellIds(int index, int& num_pins);

  // --------------------------------------------------------------
  // Returns the OriginalCellId (before the user vector was edited)
  // for the specified index (this is used for partial translations
  // so the usage counts for the PatRefReqTable can be updated.)
  // --------------------------------------------------------------
  int16* GetOrigCellIds(int index) const;

  // --------------------------------------------------------------
  // Returns the Original VectorId (before the user vector was edited).
  // --------------------------------------------------------------
  int GetOrigVectorId(int index) const;

  // --------------------------------------------------------------
  // Returns the Micro-instruction id for the vector group
  // --------------------------------------------------------------
  int GetMicroInst() const;

  // --------------------------------------------------------------
  // Returns the SourceAddr for the vector at the specified index.
  // --------------------------------------------------------------
  int GetSourceAddr(int index) const;


protected:
  

  VInt16_2dArray    NormalCellids;
  VIntArray         SourceAddrs;
  VIntArray         VectorIds;
  int               MicroInstId;
  int               NumPins;
  EVP_ExecutionMode ExecMode;
  VInt16Array       ConvertedCellIds;
  int               ConvertedVectorId;
  int               FirstVectorOffset;
  int               InternalVectorOffset;
  int               NumVectorsInGroup;
  int               DataConverted;
  PatternLV*        DestLV;
};



// **************************************************************************************
// The BaseTranslation class is abstract base class, that is used to define the basic
// methods, and data,  of any Pattern Translator.
// **************************************************************************************

class BaseTranslation {
  public:
	// ------------------------------------------------------------------------------
	// ------------------------------------------------------------------------------
    BaseTranslation(PatternLV* dest_lv);
	// ------------------------------------------------------------------------------
	// ------------------------------------------------------------------------------
    virtual ~BaseTranslation();
    
	// ------------------------------------------------------------------------------
	// ------------------------------------------------------------------------------
    static void DisplayError(PatternLV* errorlv, const char* message);
    
	// ------------------------------------------------------------------------------
	// ------------------------------------------------------------------------------
    int CheckError(int status, PatternLV* errorlv, const char* message) const;
    
    // ------------------------------------------------------------------------------
    // Do a Full translation
    // ------------------------------------------------------------------------------
    virtual int Translate() = 0;
    
#if !defined(STAND_ALONE)
    // ------------------------------------------------------------------------------
    // Do a partial translation for the specified vector
    // ------------------------------------------------------------------------------
    virtual int Translate(UTL_TranslationType type, int loc) = 0;

    // ------------------------------------------------------------------------------
    // Force a complete retranslation to be done at the next execution.
    // ------------------------------------------------------------------------------
    static void ForceCompleteRetranslation( PatternLV* dest_pat);

#endif

  // ------------------------------------------------------------------------------
  // Translates a user vector (source vector) at compile time.
  // ------------------------------------------------------------------------------
  virtual int TranslateUserVector (int16* vector_data, 
				   int num_pins, 
				   const char* micro_instr, 
				   EVP_VectorID& vector_id) = 0;

  // ------------------------------------------------------------------------------
  // ------------------------------------------------------------------------------
  virtual int AddTranslatedLabel(int source_offset, const char* label_name) = 0;

  // ------------------------------------------------------------------------------
  // Translates a user label (source label) at compile time. Sets the LabelIndex
  // data member for the DestLV label, and returns the status.
  // ------------------------------------------------------------------------------
  int AddTranslatedLabelI (PatternLV* destlv, int dest_addr, const char* label_name);


  // ------------------------------------------------------------------------------
  // Finish up translation, add extra vector if needed to make an even number of
  // vectors, cleanup objects, write the last block of the file.
  // ------------------------------------------------------------------------------
  virtual void ParallelTranslationCompete() = 0;


  // ------------------------------------------------------------------------------
  // Returns the ExecMode of the destination patternlv for this translation.
  // ------------------------------------------------------------------------------
  EVP_ExecutionMode GetDestExecMode() { return ExecMode; }
    
  protected:

    // ------------------------------------------------------------------------------
    // Adds the labels at the SourceAddr to the DestLV at the DestAddr
    // ------------------------------------------------------------------------------
    int AddDestLabels(PatternLV* sourcelv, PatternLV* destlv, int dest_addr, int& label_index);
    
#if !defined(STAND_ALONE)
    // ------------------------------------------------------------------------------
    // Adds the MicroInstruction from the SourceAddr to the DestLV at the DestAddr 
    // ------------------------------------------------------------------------------
    int AddDestMicroInst(PatternLV* sourcelv, PatternLV* destlv, int partial_translation = FALSE);



#endif // !defined(STAND_ALONE)


    
  EVP_ExecutionMode ExecMode;             // ExecMode of the translated pattern
  int               SourceAddr;           // address of the vector in the source load variation
  int               LabelIndex;           // index of the label on this vector.
  
  int               vectors_added;        // temp storage, used to keep the number of vectors that have been added so far by expansion
  int               partial_translation;  // temp storage, true if partial translation
  
  
  
};

inline int BaseTranslation::
CheckError(int status, PatternLV* errorlv, const char* message) const
{ if (status != 0) DisplayError(errorlv, message); return status; }


#define EVP_MinDpmVecsForSwich 2

enum EVP_GenericDestPatType {
    EVP_GenericCPMOnly,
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


#define  EVP_GenericCpmVec           0x01
#define  EVP_GenericDpmVec           0x02
#define  EVP_GenericCpmLDAVec        0x04
#define  EVP_GenericInvalidLastInst  0x08
#define  EVP_GenericExpLastRpt       0x10
#define  EVP_GenericRptVector        0x100
#define  EVP_GenericRelOffset        0x200
#define  EVP_GenericKAVec            0x400
#define  EVP_PadVecNeeded            0x800
#define  EVP_GenericFlagMask         0xF10
#define  EVP_GenericPatTypeVecMask   0x0F



#define EVP_GenericPatCpmIndex 0
#define EVP_GenericPatDpmIndex 1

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
  int AddVectorData (int loc, int16* vec_data, int vector_id, const char* micro, PatternLV* destpat);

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


// This class is contains the data that is created when a normal mode Micro Instrunction
// is translated into a X2 mode micro instruction. It stores upto 3 micro instructions 
// (1 micro-instruction for vector pair, that the source instruction is translated to).
//----------------------------------------------------------------------------------------
class EV_MicroInstrTranslationData {
public:

  //------------------------------------------------------------------------------------
  // Default Constructor
  //------------------------------------------------------------------------------------
  EV_MicroInstrTranslationData();

  //------------------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------------------
  ~EV_MicroInstrTranslationData();
  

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
  // create_memory is TRUE, new memory will be allocated and strcpy will be done to 
  // copy mico to it (the appropriate InstrFlag will be set to designate that this memory
  // needs to be deleted).
  //------------------------------------------------------------------------------------
  void SetMicroInstr(int index, const char* micro, int create_memory = FALSE);

  //------------------------------------------------------------------------------------
  // Returns a pointer to the micro instruction for the specified index.
  //------------------------------------------------------------------------------------
  const char* GetMicroInstr(int index) const;

  //------------------------------------------------------------------------------------
  // Returns a pointer to the previously translated micro instruction. This will be NULL
  // if the destination vector is an even vector, if the current destination vector is
  // odd, it will contain a pointer to the micro-instruction that was translated for the
  // even vector.
  //------------------------------------------------------------------------------------
  const char* GetPrevTransMicroInstr() const;

  //------------------------------------------------------------------------------------
  // Sets the PrevTransMicro to value in micro. If create_memory is TRUE, new memory will 
  // be allocated and strcpy will be done to copy mico to it (the appropriate InstrFlag 
  // will be set to designate that this memory needs to be deleted).
  //------------------------------------------------------------------------------------
  void SetPrevTransMicro(const char* micro, int create_memory = FALSE);

  //------------------------------------------------------------------------------------
  // Returns NonZero value if the contents of the TranslatedMicro instruction at the specified
  // index was created by a new. Returns false if the contents was not created.
  //------------------------------------------------------------------------------------
  int TransMicroMemoryCreated(int index);

  //------------------------------------------------------------------------------------
  // Returns NonZero value if the contents of the Previous Translated Micro instruction
  // was created by a new. Returns false if the contents was not created.
  //------------------------------------------------------------------------------------
  int PrevTransMicroMemoryCreated();


private:
  CharPtrArray DestinationInstr;
  char* PrevTransMicro;
  boolean    PrevMicroCreated;

  VBitArray  InstrFlags;   // These are 1 bit flags that if set are used to say that the contents of
                           // the DestinationInstr array corresponding to this bit was created by a new
                           // and thus a delete is required to prevent a memory leak when clearing the Instr.
                           // Bit 0 - index 0, bit 1 -> index 1, bit 2 -> index 2  ...
};

#define EVP_GENERIC_TRANS_VirtualRptSplit 1
#define EVP_GENERIC_TRANS_ExpandAddVecs 2
 
// ==============================================================================
// TranslationMethod to convert generic pattern into Cpm/Dpm patterns.
// ==============================================================================
class GenericTo_Split : public BaseTranslation {
public:

  // ------------------------------------------------------------------------------
  // Constructor to for object used to convert a VX4_PatternLV into a DPM VX4_X2_PatternLV
  // ------------------------------------------------------------------------------
  GenericTo_Split(PatternLV* source_lv, PatternLVArray* dest_lv);
     
  // ------------------------------------------------------------------------------
  //  Destructor
  // ------------------------------------------------------------------------------
  ~GenericTo_Split();
    
  // ------------------------------------------------------------------------------
  // This method performs a complete translation of the source Generic 
  // PatternLV into Cpm/Dpm patternLVs.
  // ------------------------------------------------------------------------------
  int Translate();
    
  // ------------------------------------------------------------------------------
  // This method translates the a single source vector into one or more destination
  // vectors. To use the method the SourceAddr, DestAddr and EffDestAddr, data members
  // must be set to their respective values, the compressed_addr is
  // returned along with the completion status. NOTE: This method is called by the
  // PatternLV::TranslateUserVector method which is used by the STAND_ALONE pattern
  // compiler.
  // ------------------------------------------------------------------------------
  virtual int  TranslateSourceVectorData(int source_addr,
					 const char* micro,
					 int num_pins, 
					 int16* cellids, 
					 EVP_VectorID& vectorid,
					 int16* orig_cellids,
					 int orig_vectorid);


  // ------------------------------------------------------------------------------
  // Returns TRUE if the source patternlv has one or more labels
  // at the specified location. If the source pattern does have
  // a label, the source_offset is checked to see if it is a valid
  // location for a  PatternMode pattern. If the pattern is a 
  // PatternMode pattern and the label location is not valid the
  // valid_location parameter will be set to FALSE and an error 
  // message will be displayed. Otherwise valid_location will be
  // TRUE.
  // ------------------------------------------------------------------------------
  int SourcePatternHasLabel (int source_offset,  int& valid_location);


#if !defined(STAND_ALONE)    
  // ------------------------------------------------------------------------------
  // This method performs a partial translation. of the source PatternLV into
  // a Cpm/Dpm pattern objects. The type specifies the component to translate,
  // and loc specifies the location in the source pattern that is to be translated.
  // ------------------------------------------------------------------------------
  int Translate(UTL_TranslationType type, int loc);


  // ------------------------------------------------------------------------------
  // Translates the Micro-instruction at the specified source location, to the 
  // destination pattern. dest_start is the start location in the destination pattern
  // for this instruction and dest end is the end location of this vector (because
  // of repeat expansion one source vector can expand to 1 or more destination
  // vectors.
  // ------------------------------------------------------------------------------
  int TranslateMicroInstruction( int source_loc, int , int , UTL_TranslationType );

#endif //!defined(STAND_ALONE)    


  // ------------------------------------------------------------------------------
  // Translates a user vector (source vector) at compile time. (Note the first 
  // two parameters are not used by the Vx4, but are used by the DNT version)
  // The arguments are there as place holders, the calling method pass all the
  // the arguments.
  // ------------------------------------------------------------------------------
  int TranslateUserVector (int16*,  int,
			   const char* micro_instr, 
			   EVP_VectorID& vector_id);

  // ------------------------------------------------------------------------------
  // Finish up translation, add extra vector if needed to make an even number of
  // vectors, cleanup objects, write the last block of the file.
  // ------------------------------------------------------------------------------
  virtual void ParallelTranslationCompete();


  // ------------------------------------------------------------------------------
  // This method updates the label counts and addresses after the vector has been
  // translated. This is needed because of the repeat expansion, the value of the
  // repeat count writen the the destination pattern is 1/2 the actual number of
  // times the vector will be executed on the hardware. Thus this methods updates
  // the PatternCount in the VX4_X2 Pattern labels to account for the execution count.
  // ------------------------------------------------------------------------------
  virtual  int UpdateLabel(int label_index, int start_address, int end_address);


 protected:

  // ------------------------------------------------------------------------------
  // ------------------------------------------------------------------------------
  virtual int AddTranslatedLabel(int source_offset, const char* label_name) ;


  // ------------------------------------------------------------------------------
  // This method translates the a single source vector into one or more destination
  // vectors. To use the method the SourceAddr, DestAddr and XrefTransAddr, data members
  // must be set to their respective values. The source_loc parameter conains the
  // location in the src pattern that was modified. The mirco-instruction is used
  // if the source vector start in the middle of a group where the first vector in 
  // the group is from the end of a rpt. This micro-inst is a partial rpt to complete
  // the previous vector. For example, if the source vector being translated is
  // vector 100 and its phase is 2, and the group starts at src 99, the micro-inst
  // will be set to rpt 2 so phase 0 and 1 are from 99, and phase 2 is 100.
  // ------------------------------------------------------------------------------
  int TranslateSourceVector(int source_loc, const char* micro_inst = NULL);


 private:

  // ------------------------------------------------------------------------------
  // If the pattern is a PatternMode pattern we have to split the pattern in groups
  // of vectors. This method is used by CreateVectorTypes to set the vector_type for
  // the rest of the vectors in the group. The first vectors type is set in 
  // CreateVectorTypes. The Return status will be zero if the vector group was filled
  // successfully, it will be non zero, if the vector group contains micro-instructions
  // in the middle of the group.
  // ------------------------------------------------------------------------------
  int FillVectorGroup(unsigned32* micro_list, 
		      int& micro_index,
		      int* vector_types, 
		      int& vec_index,
		      int num_vectors, 
		      int vtype);

  // ------------------------------------------------------------------------------
  // This method creates and fills in the VectorTypes array which contains the
  // destination vector type per source vector. This array is used by the Translate
  // SourceVector method to determine how to split the pattern. The return value is
  // the Destination pattern type (CpmOnly, Mixed, or Error). The error will happen
  // if the CPM pattern is larger than the maximum CPM pattern size.
  // ------------------------------------------------------------------------------
  EVP_GenericDestPatType CreateVectorTypes(unsigned32* microlist, 
					   int num_vecs, boolean force_cpm);

  // ------------------------------------------------------------------------------
  // This method examines the source pattern micro instructions to determine how to
  // split the pattern between CPM and DPM. It fills in the VectorTypes array which
  // tells the TranslateSourceVector method how to split the pattern. 
  // ------------------------------------------------------------------------------
  void PrepareForSplit();

  // ------------------------------------------------------------------------------
  // Add CpmVector, a vector to the CPM pattern. This sets the micro instruction
  // cellids and vectorid for the destination CPM pattern. The CpmDestAddr is
  // also updated. The return status will be zero if there are no errors, and 
  // non-zero if there are errors.
  // ------------------------------------------------------------------------------
  int AddCpmVector(GenericVectorGroup* vector_group);


  // ------------------------------------------------------------------------------
  // Add CpmVector, a vector to the DPM pattern. This sets the micro instruction
  // cellids and vectorid for the destination DPM pattern. The DpmDestAddr is
  // also updated. The return status will be zero if there are no errors, and 
  // non-zero if there are errors.
  // ------------------------------------------------------------------------------
  int AddDpmVector(GenericVectorGroup* vector_group);

  // ------------------------------------------------------------------------------
  // Add a vector to the CPM pattern to execute the DPM vectors. This method
  // adds vectors to CPM for the CurrentDpmCount and updates the CpmDestAddr.
  // The return status is 0 if there are no errors and non-zero if there were
  // errors.
  // ------------------------------------------------------------------------------
  int AddCpmCallingDpmVector (int num_pins, EVP_VectorID vectorid);

  // ------------------------------------------------------------------------------
  // Fills the SourceVecData and SourceVectorId data members with data from
  // the specified vector. 
  // ------------------------------------------------------------------------------
  int GetSourceVectorData(int source_vec, int& num_pins, int16*& cellids, EVP_VectorID& vectorid);

  PatternLVArray*        DestLVList;
  PatternLV*             SourcePat;
  int                    NumDestLVs;
  PatternLV**            DestLVs;
  EVP_GenericDestPatType DestPatType;
  WSVectorDataStorage*   WSPtr;
  boolean                PartialTranslation;

#if defined(STAND_ALONE) 
  int16*                 SourceVecData;   // vector data from the last source vector
#else
  VInt16Array            SourceVecData;   // vector data for the current source vector
#endif // defined(STAND_ALONE)

  VIntArray VectorTypes;   // array contains vector type information for all source vectors
  int VectorsPerGroup;     // number of user vectors per group, this will be 1 unless the pattern is an evXn pattern

  int MaximumCpmRptCount;
  int MaximumDpmRptCount;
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
  int AddPadVector;     // TRUE add pad vector for generic patterns which have a exec control inst on the last vector.
  int GenericPatDpmIndex; 
  int GenericPatCpmIndex; 
                       

  GenericVectorGroup* GenVectorGroup; // used to split evXn patterns
  
  EV_MicroInstrTranslationData ExpSourceTranslatedMicros;  // Translated micros for Expanding rpt to add LDA
  EV_MicroInstrTranslationData CpmVirtRptTranslatedMicros; // TranslateMicros to do Cpm VirtualRpt expansion.
  EV_MicroInstrTranslationData DpmVirtRptTranslatedMicros; // TranslateMicros to do Dpm VirtualRpt expansion.


};

//----------------------------------------------------------------------------------------

#endif










