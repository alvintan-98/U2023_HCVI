#pragma once


 /****************************************************************************
   Copyright (C) LTX-Credence 2010. All rights reserved.

   Module:
      MicroInstParser.h

   Created:
      10/7/2010

   Purpose:
      Contains the definitions of the micro instruction parser for Generic patterns.

 */

/******************************************************************************

     SourceFile Location: 4gl/class/TIPattern/MicroInstParser.cxx

******************************************************************************/
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif


#else
// The object is to be build for use in shared memoryw



#ifndef WFTHEADER_HXX
#include <WFTHeader.hxx>
#endif

#endif // defined(STAND_ALONE)

#ifndef EV_LOOKUPTABLE_HXX
#include <EV_LookupTable.hxx>
#endif

#if !defined(_STDLIB_H)
#include <stdlib.h>
#endif

#if !defined(TR_TYPEDEFS_H)
#include <tr_typedefs.h>
#endif

#if !defined(EV_ATTR_HXX)
#include <EV_Attr.hxx>
#endif

#ifndef EVX_TYPES_HXX
#include <evxa/EVX_Types.hxx>
#endif


#ifndef SIGNAL_HEADER_HXX
#include <SignalHeader.hxx>
#endif

#ifndef EV_STRING_HXX
#include <EV_String.hxx>
#include "include/VMemString.hxx"
#endif

#include <MicroInstParser.h>
#include "stack"

#define EVi_TYPE1_INSTR_MASK    0x00000FFF
#define EVi_TYPE2_INSTR_MASK    0xFFFFF000
#define INST_BUF_SIZE   128


#define EVi_NOP                  0
#define EVi_OTHER               -1
#define EVi_COUNT_MASK		0x07FFFFFF
#define EVi_INSTR_MASK          0xE0000000
#define EVi_RPT_WITH_OTHER	0x80000000
#define EVi_RPTP_WITH_OTHER	0x20000000
#define EVi_SHD_WITH_OTHER	0x40000000
#define EVi_VRPT_WITH_OTHER     0x60000000
#define EVi_VRPT_ONLY           0xA0000000
#define EVi_RPT_ONLY		0xC0000000
#define EVi_RPTP_ONLY		0xE0000000
#define EVi_SHD_ONLY		0x0
#define EVi_CONST_MASK          0x18000000
#define EVi_DPMPIPELINE         0x08000000
#define EVi_MATCHPIPELINE       0x10000000



struct EVi_RefTable {
	char            *label;
	int              offset;
	InstrType        instr_type;

      EVi_RefTable( void )
         : label( NULL ), offset( 0 ), instr_type( EVi_TYPE1 ) 
            {};
      ~EVi_RefTable( void )
           {
               if( label ) free( label );
            }
};



struct EVi_Instr;
struct EVi_Cond;
struct EVi_Flag;
struct EVi_ArmType;
struct EVi_SPMatchType;
class EV_MicroInstrTranslationData;

    struct LoopRefData {
	LoopRefData(int looploc, int looptype): loopLoc(looploc), loopRefType(looptype) {}
	int loopLoc;
	int loopRefType;
    };

enum LoopErrorType {
    LoopMismatchLoop,
    LoopMissingLoopStart,
    loopNestingError,
    LoopNoError
};

//==================================================================================================================
// MicroInstrParser class
//==================================================================================================================

class MicroInstParser {
public:
	enum FieldCharType {		// This is for APG pattern only. Put here so that it is
		NO_CHAR_TYPE,		// assessible by the PatternLV object. The PatternLV object
		ADDRESS_PRIMARY,	// is using only the range NO_CHAR_TYPE to UNKNOWN.
		ADDRESS_SECONDARY,
		DATA,
		UNKNOWN,
		PRIMARY_AND_SECONDARY = UNKNOWN // This enum is used when loading the micro instrcutions.
	};

	enum State {
		INSTR_STATE,
		COND_STATE,
	        FLAG_SET_STATE,
	        FLAG_RESET_STATE,
		ARM_STATE,
		SPMATCH_STATE,
		PARAM_STATE
	};

	
  //------------------------------------------------------------------------------------
  //------------------------------------------------------------------------------------
  MicroInstParser(int id,
		  boolean generic, 
		  EV_PatternType pattern_type,
		  boolean msdi = FALSE);
public:
  ~MicroInstParser() {}
  
    void LoadMicroInstTables(EV_PatternType pattern_type);


  // parse the micro instruction 
  boolean 	 Parse(const char *cmd_str, boolean inti_triggers = TRUE);
  boolean 	 Parse(const char *cmd_str, int &label_cnt, EVi_RefTable *&ref_tbl, boolean inti_triggers = TRUE);
  boolean 	 ParseAndUpdateMicoStr(char *cmd_str, int &catagory, int &label_cnt, EVi_RefTable *&ref_tbl, boolean inti_triggers = TRUE);
	
  // validate the micro instruction
  boolean 	 Validate(const char *cmd_str, int &catagory, int &label_cnt, EVi_RefTable *&ref_tbl, boolean inti_triggers = TRUE);
  // retrieve the type1 and/or type2 instruction bit pattern just parsed

  unsigned32	 Value() const;
  unsigned32	 Instr() const;
    unsigned32	 Instr3() const { return 0; }
  unsigned32	 Instr4() const;
  // check if TRIGGER microinstruction

  //-------------------------------------------------------------------------------------------------------
  // checks the to see if it is a trigger INIT or SYNC and sets the bits
  // in trigused or syncused.
  //-------------------------------------------------------------------------------------------------------
  void CheckAndSetTrigger(int, int);

  //-------------------------------------------------------------------------------------------------------
  // checks the to see if it is a PinReference START/NEXT/HOLD/ALIGN and sets the bits
  // in startused, nextused, holdused  or alignused.
  //-------------------------------------------------------------------------------------------------------
  void CheckAndSetPinReference(int, int);

  // -----------------------------------------------------------------------------
  // Parses the specified microinsts string and removes Trigger instructions from
  // the string (EVTRIG or EVINIT). The return string is the string without the
  // Trigger/Sync instructions.
  // -----------------------------------------------------------------------------
  const char* RemoveTriggerInsts(const char* microinsts);

  //-------------------------------------------------------------------------------------------------------
  // Return the instruction value (bits) given the type and key.
  //-------------------------------------------------------------------------------------------------------
  int GetInstValue(InstrType, int);

  // -----------------------------------------------------------------------------
  // Parses the specified microinsts string and removes PinReference instructions from
  // the string (START/NEXT/HOLD/ALIGN.INIT). The INIT instruction will only be removed
  // if remove_init is TRUE. The return string is the string without the
  // PinReference instructions.
  // -----------------------------------------------------------------------------
  const char* RemovePinReferenceInsts(const char* microinsts, int remove_init = FALSE);

  // -----------------------------------------------------------------------------
  // Returns the parmeter name for a loop which uses a named parameter.
  // -----------------------------------------------------------------------------
   char* GetParameterName() const;
  
  // ------------------------------------------------------------------------------
  // Returns the Reference Type for micro-instruction
  // ------------------------------------------------------------------------------
  EVi_RefType GetRefType() const;



  //-------------------------------------------------------------------------------------------------------
  // Initialize the trigused and syncused data members before parsing EVTRIG/EVSYNC micro instructions.
  //-------------------------------------------------------------------------------------------------------
  void InitTriggerParse () { trigused.ClearBits(); initused.ClearBits(); }

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the parsed instruction contains a trigger 
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsTrigger() { return trigused.LargestDefined() >= 0; }

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the parsed instruction contains a trigger init
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsTriggerInit() { return initused.LargestDefined() >= 0; }

  // -----------------------------------------------------------------------------
  // Returns a comma seperated list of EVTRIG and EVSYNC instructions used in
  // the vector. For example, "EVTRIG trigref1, EVTRIG trigref2, EVSYNC trigref3". If
  // no EVTRIG or EVSYNC are used NULL will be returned. Note: this is a internal
  // method used by PatternLV when compiling micro-instructions.
  // -----------------------------------------------------------------------------
  const char* GetTriggerSyncInstrs() const;
  
  // -----------------------------------------------------------------------------
  // Returns the Trigger string for the specified trigrefid. (ie., TRIG, SYNC or NULL )
  // -----------------------------------------------------------------------------
  const char* GetTriggerInst(int) const;
  
  
  // -----------------------------------------------------------------------------
  // Returns the Trigger string for all trigger refs. This is the string that
  // will be written to the evo file for the trigger micro instructions. If no
  // triggers are used NULL will be returned.
  // -----------------------------------------------------------------------------
  const char* GetAllTriggerInsts(const PatternLV*) const;
  

  // -----------------------------------------------------------------------------
  // Set or clear the bit for the specified triggerrefid in the trigused
  // data member.
  // -----------------------------------------------------------------------------
  void SetTriggerIdUsed(int refid, boolean set_value) { trigused.SetBit(refid, set_value); }
  
  // -----------------------------------------------------------------------------
  // Set or clear the bit for the specified triggerrefid in the syncused
  // data member.
  // -----------------------------------------------------------------------------
  void SetTriggerInitIdUsed(int refid, boolean set_value) { initused.SetBit(refid, set_value); }
  
  
  //========================================================================================
  // The following methods support the PinReference micro instructions
  //========================================================================================
  
  //-------------------------------------------------------------------------------------------------------
  // Initialize the PinReference data members before parsing START/NEXT/HOLD/ALIGN micro instructions.
  //-------------------------------------------------------------------------------------------------------
    void InitPinReferenceParse () { startused.ClearBits(); nextused.ClearBits(); holdused.ClearBits(); alignused.ClearBits(); }
  
  // -----------------------------------------------------------------------------
  // Returns a comma seperated list of START, NEXT, HOLD, and ALIGN instructions used in
  // the vector. For example, "START dspwave1, START dspwave2, NEXT regsend1". If
  // no PinReference instruction are used NULL will be returned. Note: this is a internal
  // method used by PatternLV when compiling micro-instructions.
  // -----------------------------------------------------------------------------
  const char* GetPinReferenceInstrs() const;
  
  // check if DSP Send Init instruction, if it is
  // the segment will also be returned.
  boolean IsInitInstr(int& segment) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the parsed instruction contains a START 
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsStart() { return startused.LargestDefined() >= 0; }
  
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the parsed instruction contains a NEXT
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsNext() { return nextused.LargestDefined() >= 0; }
  
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the parsed instruction contains a HOLD
  //-------------------------------------------------------------------------------------------------------
  boolean ContainsHold() { return holdused.LargestDefined() >= 0; }
  
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the parsed instruction contains a ALIGN
  //-------------------------------------------------------------------------------------------------------
    boolean ContainsAlign() { return alignused.LargestDefined() >= 0; }
  
  
  boolean ContainsDspSendInst() { int seg; return IsInitInstr(seg) || 
                                               ContainsNext()  || 
                                               ContainsHold(); }
    
  boolean ContainsRegSendInst() { return ContainsStart() ||
      ContainsNext();}
  
  
  // -----------------------------------------------------------------------------
  // Returns the PinReference string for the specified refid. (ie., START, NEXT, HOLD, ALIGN, TRIG, INIT or NULL )
  // -----------------------------------------------------------------------------
  const char* GetPinReferenceInst(int refid) const;
  
  // -----------------------------------------------------------------------------
  // Set or clear the bit for the specified pinreferenceid in the startused
  // data member.
  // -----------------------------------------------------------------------------
  void SetStartIdUsed(int refid, boolean set_value) { startused.SetBit( refid, set_value); }
  
  // ------------------------w-----------------------------------------------------
  // Set or clear the bit for the specified pinreferenceid in the nextused
  // data member.
  // -----------------------------------------------------------------------------
  void SetNextIdUsed(int refid, boolean set_value) { nextused.SetBit(refid, set_value); }
  
  
  // -----------------------------------------------------------------------------
  // Set or clear the bit for the specified pinreferenceid in the holdused
  // data member.
  // -----------------------------------------------------------------------------
  void SetHoldIdUsed(int refid, boolean set_value) { holdused.SetBit(refid, set_value); }
  
  // -----------------------------------------------------------------------------
  // Set or clear the bit for the specified pinreferenceid in the endused
  // data member.
  // -----------------------------------------------------------------------------
  void SetAlignIdUsed(int refid, boolean set_value) { alignused.SetBit(refid, set_value); }
  
  // -----------------------------------------------------------------------------
  // Get the holdused VBitArray for checking the valid dsp send stobe locations 
  // -----------------------------------------------------------------------------
  VBitArray& GetHoldUsed() { return holdused; }
  
  // -----------------------------------------------------------------------------
  // Get the holdused VBitArray for checking the valid dsp send stobe locations 
  // -----------------------------------------------------------------------------
  VBitArray& GetNextUsed() { return nextused; }
  
  // -----------------------------------------------------------------------------
  // Get the startused VBitArray for checking the valid dsp send stobe locations 
  // -----------------------------------------------------------------------------
  VBitArray& GetStartUsed() { return startused; }
  
  // -----------------------------------------------------------------------------
  // Get the endused VBitArray for checking the valid align locations 
  // -----------------------------------------------------------------------------
  VBitArray& GetAlignUsed() { return alignused; }
  
  // -----------------------------------------------------------------------------
  // Get the trigused VBitArray for checking the valid dsp send stobe locations 
  // -----------------------------------------------------------------------------
  VBitArray& GetTrigUsed() { return trigused; }
  
  // -----------------------------------------------------------------------------
  // Get the initused VBitArray for checking the valid dsp send stobe locations 
  // -----------------------------------------------------------------------------
  VBitArray& GetInitUsed() { return initused; }
  
  
  
  // -----------------------------------------------------------------------------
  // Returns a string with all of the "Extra" micro-instructions that were parsed.
  // The "Extra" instructions are micro-instructions which are not displayed to the
  // user as a micro-instrucitons. These instructions currently include the
  // Trigger and PinReference instructions (EVTRIG/EVINIT/START/NEXT/HOLD/ALIGN).
  // -----------------------------------------------------------------------------
  const char* GetExtraInstructions();
  

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the current instruction that was parsed by ParseInstr is the specified
  // instruction. The instr_type parameter is from the ParseInstr method.
  //-------------------------------------------------------------------------------------------------------
  boolean CurrentInstType (InstrType instr_type, int inst_type, InstrType target_value, int target_inst);
  

  // ----------------------------------------------------------------------------- 
  // Returns Maximum value of the rpt counter for this memory type.
  // -----------------------------------------------------------------------------
   int GetMaxRepeat() { return MaxRepeatCount; }
  
  // -----------------------------------------------------------------------------
  // This method check to make sure that each of the start micro instrucitons that
  // are used on this vector are a valid PinReferenceType (start micro-instructions
  // cannot be used with SendRefs, they are only valid for RegSendRef, or CaptureRefs.
  // If there are no errors the status will be 0, if there are errors a non zero
  // value will be returned and the errstring will return the names of the offending
  // PinReferences.
  // -----------------------------------------------------------------------------
  int ValidStartPinRefType(const PatternLV* parentlv, EV_String&errstring);


  // -----------------------------------------------------------------------------
  // Get The ReducedMicro instruction for use with SegmentLookup
  // -----------------------------------------------------------------------------
  unsigned64 GetReducedMicro(int vector_offset, PatternLV* patlv) const;


  // -----------------------------------------------------------------------------
  // Returns the location for the SELECT micro instruction (the
  // parameter following the SELECT).
  // -----------------------------------------------------------------------------
  int GetSelectLocation() const { return select_loc; }


  //----------------------------------------------------------------------------
  // Returns TRUE if the micro instruction is a CJMP, used for determining
  // how to do the split between CPM and DPM.
  //----------------------------------------------------------------------------
  boolean ContainsCJMP() const;


  //----------------------------------------------------------------------------
  // Contains and instruction that cannot be simulated (MatchVector, RPT_CPU,
  // CLoop, CEndLoop, LoopCPU, etc.). Used by PatternLV::GetPatternCount().
  //----------------------------------------------------------------------------
  boolean IsNonDeterministicInstr()  const;

  //----------------------------------------------------------------------------
  // Returns TRUE if the micro-instruction is a pattern execution control
  // instruction. These instructions include any instruction that could change
  // the pattern execution flow. If these instructions are on the last vector
  // of a generic pattern and extra vector needs to be padded on to the pattern.
  //----------------------------------------------------------------------------
  boolean IsInvalidInstLastVector() const;

  boolean ContainsSendPipelineConst()  const { return (Catagory & EVi_DPMPIPELINE); }
  boolean ContainsMatchPipelineConst()  const { return (Catagory & EVi_MATCHPIPELINE); }


  //=====================================================================================================
  // UPDATE Temporary the following methods are defined so diag pattern parser/loader will build they
  // do not belong in this class. They need to be moved in the physical driver TS_MicroInstrObj, and
  // then the diag pattern loader needs to be moved in the physical driver.
  //=======================================================================================================
  void DiagnosticLoad(int32 *, int16 *, int32 *, int16 *,  unsigned8* , int,  int,  int, EVP_ExecutionMode) {}

  void    DiagnosticLoad(int32 *, int16 *, unsigned8*, int, int, int) {}

  boolean IsGeneric() { return Generic; }
  boolean IsMSDI() { return MSDI; }
  unsigned32 GetType1Mask() { return type1_instructions_mask; }

  // methods to used to check for missmatched loops or missing endloop intructions.
  static bool IsLoopRef(int refType);
  static void ClearLoopCheck();
  static LoopErrorType SubmitLoopRef(int loc, int refType);
  static bool LoopCheckEmpty();
  static void PopLoopRef(int& loc, int& refType);
  static std::string GetRefInstr(int refType);
  static bool CheckLoopTypes(int targetType, int& loopAddr);

private:
  
  static VirtVPtrArray           code_tables;   
  static std::stack<LoopRefData> loopCheck;

  int32                         MicroParserId;
  boolean                       Generic;
  boolean                       MSDI;
  EV_LookupTable  		*code_table;
  EVi_Instr			*type1_instructions;
  unsigned32                     type1_instructions_mask;
  EVi_Instr			*type2_instructions;
  unsigned32                     type2_instructions_mask;
  EVi_Instr			*type4_instructions;
  EVi_Cond			*conditions;
  EVi_ArmType                   *arm_types;
  EVi_SPMatchType               *spmatch_types;
  EVi_Flag			*flags;
  
  unsigned32	 		instr;
  int16				instr4;
  
  int8				type4_instr_parsed;	/* declated protected, so as can be accessed from derived class method ProcessCatagory() */

  int			        type1_key_parsed;	/* cached value of last type1 key parsed */
  int			        type4_key_parsed;	/* cached value of last type4 key parsed */
  
  Param		                param_type;
  State		                state;
  unsigned32	                value;
  
  VBitArray                     trigused;  // contains bit fields for each TriggerRefId that is used in a EVTRIG trefname instr
  VBitArray                     initused;  // contains bit fields for each TriggerRefId that is used in a EVSYNC trefname instr
  VBitArray                     startused; // contains bit fields for each PinReferenceId that is used in a START pinreferenceref instr
  VBitArray                     nextused;  // contains bit fields for each PinReferenceId that is used in a NEXT pinreferenceref instr
  VBitArray                     holdused;  // contains bit fields for each PinReferenceId that is used in a HOLD pinreferenceref instr
  VBitArray                     alignused; // contains bit fields for each PinReferenceId that is used in a ALIGN pinreferenceref instr
  
  int                           select_loc; // contains the location parameter for the SELECT micro instruction.
  char*                         m_lasts;    // this pointer is the last found substring pointer in strtok_r 

  unsigned int		        type1_instr_parsed:8;
  unsigned int		        get_repeat_cnt:8;
  unsigned int		        validate_only:8;		
  int                           MaxRepeatCount;
  int                           SendPipeline;
  int                           MatchPipeline;
  int                           Catagory;

  // temporary kludge to make compile translation work
  UTLPatternContent            PatContent;
  
  void     ClearState(int init_triggers, int validate);


  boolean  ParseString(char *cmd_str, int &label_cnt, EVi_RefTable *&ref_tbl, int &catagory, int ri=-1, InstrType rt = EVi_TYPE4);
  boolean  ParseString(const char *cmd_str);
  
  void  ProcessCatagory(int &catagory);
  boolean  ParseInstr(char *, const char *, int &, InstrType &);
  boolean  ProcessType1Instr(const char *cmd, const char *cmd_string, int key);
  boolean  ProcessType2Instr(const char *cmd, const char *cmd_string, int key);
  boolean  ProcessType4Instr(int key);
  boolean  ParseCond(char *cmd);
  boolean  ParseArmType(char *cmd);
  boolean  ParseSPMatchType(char *cmd);
  boolean  ParseFlag(char *, int flag_type = MicroInstParser::FLAG_SET_STATE, char *ret_string=NULL, boolean remove_inst = FALSE);
  boolean  ParseParam(const char *cmd, int& label_cnt, EVi_RefTable *& ref_tbl, int &catagory, InstrType& instr_type, boolean return_label=(boolean)FALSE, char *ret_string=NULL, boolean remove_inst = FALSE);
  
  
  int      GetVx250RepeatCount(int repeat_count, int even_vector);
  
  boolean  SetOrResetFlagValue(char *cmd, unsigned32 value_bits, boolean write_prot, char *ret_string, int flag_type);

};




inline unsigned32 MicroInstParser::Value() const  { return value; }
inline unsigned32 MicroInstParser::Instr() const		{ return instr; }
inline unsigned32 MicroInstParser::Instr4() const 	{ return instr4; }

void	FreeRefTable(EVi_RefTable*& ref_tbl, int& cnt);

  //=====================================================================================================
  // UPDATE Temporary the following methods are defined so diag pattern parser/loader will build they
  // do not belong in this class. They need to be moved in the physical driver TS_MicroInstrObj, and
  // then the diag pattern loader needs to be moved in the physical driver.
  //=======================================================================================================

unsigned32 VX6GetType1Inst (int type1_ins);
unsigned16 VX6GetType1Data (int type1_ins);
unsigned32 EVm_VX6GetType2Inst (int type2_ins);
unsigned32 EVm_VX6GetType3Data (unsigned32 type3_ins);

