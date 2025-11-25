
// ***************************************************************************** 
// XS_GenericToSpit.cpp
// ***************************************************************************** 


// Author: Gary Tellgren
// Module: XS_GenericToSplit.cpp
// Created: Oct 1, 2010
// Description:
//
// Change Log:
//   GLT 10/01/2010 - Moved Generic to Split translator into the physical driver.
//
#include "UnisonDriver.h"
#include "XS_GenericToSplit.h"
#include <tester_config.h>
#include <MicroInstParser.h>
#include "XS_MicroInstDef.h"
 

#include <vector>
#include <stack>
#include <algorithm>

extern const int VX6_RPT_DPMPIPELINE;
extern const int VX6_RPT_MATCHPIPELINE;

using namespace std;

#define PatternLVArray std::vector<UTLPatternLV*>  
//#define PatternXSLVArray std::vector<XS_PatternLV*>  

const unsigned8 DRIVER_ON  = 1;
const unsigned8 DRIVER_OFF = 0;
int vectors_added         = 0; 
const int MAX_KAP_VECTORS = 64;
const int DPM_BACKGROUND_VECTOR_RPT_COUNT = 0x800; // this magic rpt count signifies a background vector

// uncomment this out to enable debug_printf
// #define debug_printfs

enum XSTransError {
    XSTransErrorMicroInstNotFirstVecOfGroup,
    XSTransErrorPostInstNoMicro,
    XSTransErrorPreInstNoMicro,
    XSTransErrorInvalidMicroInstFirstVec,
    XSTransErrorInvalidMicroInstLastVec,
    XSTransErrorLoopMismatch,
    XSTransErrorInvalidMicroInst,
    XSTransErrorExceeededKapVectors,
    XSTransErrorAddLabelInKAP,
    XSTransErrorUnsupportedDataRatio,
    XSTransErrorInvalidRptInstr,
    XSTransError_ExceeededCpmVectors,
    XSTransError_DspSendSelectCycles
    
};



//===================================================================================================
// This class is contains the data that is created when a normal mode Micro Instrunction
// is translated into a Xn mode micro instruction. It stores upto 3 micro instructions 
// (1 micro-instruction for vector pair, that the source instruction is translated to).
//===================================================================================================

//------------------------------------------------------------------------------------
// Default Constructor
//------------------------------------------------------------------------------------
XS_MicroInstrTranslationData::
XS_MicroInstrTranslationData()
    
{
  ClearTranslatedMicros();
  ClearPrevMicroInstr();
}
  
//------------------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------------------
XS_MicroInstrTranslationData::
~XS_MicroInstrTranslationData()
    
{
}
    
    
//------------------------------------------------------------------------------------
// Sets all DestinationInstrs to NOP.
//------------------------------------------------------------------------------------
void XS_MicroInstrTranslationData::
ClearTranslatedMicros()

{
    std::vector<XSPatternMicroInstrData>::iterator iter;
    for (iter = DestinationInstr.begin(); iter != DestinationInstr.end();  iter++)
     iter->Clear();
    DestinationInstr.resize(0);

    std::vector<std::string>::iterator labelIter;
    for (labelIter = DestLabel.begin(); labelIter != DestLabel.end();  labelIter++)
	labelIter->clear();
    DestLabel.resize(0);

}

//------------------------------------------------------------------------------------
// Clears the contents of the PrevTransMicro data member. If the memory was created
// it will be deleted then set to NULL.
//------------------------------------------------------------------------------------
void XS_MicroInstrTranslationData::
ClearPrevMicroInstr()
{
    PrevTransMicro.Clear();
}

//------------------------------------------------------------------------------------
// Sets the DestinationInstr at specified specifed index to the value in micro. If
    // create_memory is true, new memory will be allocated and strcpy will be done to 
// copy mico to it (the appropriate InstrFlag will be set to designate that this memory
// needs to be deleted).
//------------------------------------------------------------------------------------
void XS_MicroInstrTranslationData::
SetMicroInstr(int index, XSPatternMicroInstrData micro)
    
{
    if (index >= DestinationInstr.size())
	DestinationInstr.resize(index+1);
    DestinationInstr[index] = micro;
    
    // add an empty label so SetLabel is only required if the instr has a label
    std::string emptyLabel;
    SetLabel(index, emptyLabel);
}

//------------------------------------------------------------------------------------
// Returns a pointer to the micro instruction for the specified index.
//------------------------------------------------------------------------------------
XSPatternMicroInstrData XS_MicroInstrTranslationData::
GetMicroInstr(int index) const
    
{
    if (index < 0 || index >= DestinationInstr.size())
	UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "PatternTranslate internal error: GetMicroInstr index out of range");
    
  return DestinationInstr[index];
}

//------------------------------------------------------------------------------------
// Sets the DestinationLabel at specified specifed index to the value in label. If
//------------------------------------------------------------------------------------
void XS_MicroInstrTranslationData::
SetLabel(int index, std::string label)
{
    if (index >= DestLabel.size())
	DestLabel.resize(index+1);
    DestLabel[index] = label;
}

//------------------------------------------------------------------------------------
// Returns a pointer to the label at the specified index.
//------------------------------------------------------------------------------------
std::string XS_MicroInstrTranslationData::
GetLabel(int index) const
{
    return DestLabel[index];
}

    
    //------------------------------------------------------------------------------------
// Returns a pointer to the previously translated micro instruction. This will be NULL
// if the destination vector is an even vector, if the current destination vector is
// odd, it will contain a pointer to the micro-instruction that was translated for the
// even vector.
//------------------------------------------------------------------------------------
XSPatternMicroInstrData XS_MicroInstrTranslationData::
GetPrevTransMicroInstr() const
    
{
  return PrevTransMicro;
}

//------------------------------------------------------------------------------------
    // Sets the PrevTransMicro to value in micro. If create_memory is true, new memory will 
// be allocated and strcpy will be done to copy mico to it (the appropriate InstrFlag 
// will be set to designate that this memory needs to be deleted).
//------------------------------------------------------------------------------------
void XS_MicroInstrTranslationData::
SetPrevTransMicro(XSPatternMicroInstrData micro)
    
{
    PrevTransMicro = micro;
}
    
    

bool  IsFlowControlInstr(const UTLPatternMicroInstrData& microInst)

{
    bool flow_control_instr = FALSE;
    unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
    if (((type1 >= UTL_GENERIC_JUMP_SUB) && (type1 <= UTL_GENERIC_COND_JUMP)) ||
	(type1 == UTL_GENERIC_JUMP_SUB_INDIRECT) ||
	(type1 == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
	(type1 == UTL_GENERIC_RET_SUB) ||
	(type1 == UTL_GENERIC_COND_RET_SUB) ||
	(type1 == UTL_GENERIC_STOP_KEEP_ALIVE) ||
	(type1 == UTL_GENERIC_STOP_IDLE))
	flow_control_instr = TRUE;

  return flow_control_instr;
}

bool ContainsCJMP(const UTLPatternMicroInstrData& microInst) 
{
    bool cjmpused = FALSE;
    unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);

    if ((type1 == UTL_GENERIC_COND_JUMP) ||
        (type1 == UTL_GENERIC_COND_JUMP_SUB) ||
        (type1 == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
        (type1 >= UTL_GENERIC_END_LOOPA && type1 <= UTL_GENERIC_END_LOOPD) ||
        (type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
        (type1 >= UTL_GENERIC_END_LOOPE && type1 <= UTL_GENERIC_END_LOOPH) ||
        (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH) ||
        (type1 == UTL_GENERIC_REPEAT_CPU) ||
        (type1 == UTL_GENERIC_END_LOOP_CPU))
        cjmpused = TRUE;

    return cjmpused;
}



bool ContainsEndLoop(const UTLPatternMicroInstrData& microInst) 
{
    bool contains_endloop = false;
    unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
    if ( (type1 >= UTL_GENERIC_END_LOOPA && type1 <= UTL_GENERIC_END_LOOPD) ||
         (type1 >= UTL_GENERIC_END_LOOPE && type1 <= UTL_GENERIC_END_LOOPH) ||
         type1 == UTL_GENERIC_END_LOOP_CPU )
        contains_endloop = true;
    return contains_endloop;
}

bool ContainsCEndLoop(const UTLPatternMicroInstrData& microInst)
{
    bool contains_cendloop = false;
    unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
    if ((type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
        (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH))
        contains_cendloop = true;
    return contains_cendloop;
}

bool ContainsLoop(const UTLPatternMicroInstrData& microInst)
{
    bool contains_loop = false;
    unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
    if (((type1 >= UTL_GENERIC_START_LOOPA) && (type1 <= UTL_GENERIC_START_LOOPD)) || (type1 == UTL_GENERIC_START_LOOP_CPU))
	contains_loop = true;
    return contains_loop;
}

bool ContainsCLoop(const UTLPatternMicroInstrData& microInst)
{
    bool contains_cloop = false;
    unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
    if ((type1 >= UTL_GENERIC_START_CLOOPA && type1 <= UTL_GENERIC_START_CLOOPD) ||
        (type1 >= UTL_GENERIC_START_CLOOPE && type1 <= UTL_GENERIC_START_CLOOPH))
        contains_cloop = true;
    return contains_cloop;
}

bool IsGenericExecControl(const UTLPatternMicroInstrData& microInst)
{
  bool exec_control_instr = FALSE;
  unsigned32 type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
  if ((type1 == UTL_GENERIC_JUMP) ||
      (type1 == UTL_GENERIC_COND_JUMP) ||
      (type1 == UTL_GENERIC_RET_SUB) ||
      (type1 == UTL_GENERIC_COND_RET_SUB) ||
      (type1 >= UTL_GENERIC_END_LOOPA && type1 <= UTL_GENERIC_END_LOOPD) ||
      (type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
      (type1 >= UTL_GENERIC_END_LOOPE && type1 <= UTL_GENERIC_END_LOOPH) ||
      (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH))
      exec_control_instr = TRUE;
  return exec_control_instr;
}

bool IsInvalidInstLastVector(int type1) 
{
    bool invalid = false;
    if  ((type1 == UTL_GENERIC_JUMP) ||
      (type1 == UTL_GENERIC_JUMP_SUB) ||
      (type1 == UTL_GENERIC_JUMP_SUB_INDIRECT) ||
      (type1 == UTL_GENERIC_COND_JUMP) ||
      (type1 == UTL_GENERIC_COND_JUMP_SUB) ||
      (type1 == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
      (type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
      (type1 >= UTL_GENERIC_END_LOOPE && type1 <= UTL_GENERIC_END_LOOPH) ||
      (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH) ||
      (type1 == UTL_GENERIC_END_LOOP_CPU) ||
      (type1 == UTL_GENERIC_COND_RET_SUB) ||
      (((type1 >= UTL_GENERIC_START_LOOPA) && (type1 <= UTL_GENERIC_START_LOOPD)) || (type1 == UTL_GENERIC_START_LOOP_CPU)) ||
      ((type1 >= UTL_GENERIC_START_CLOOPA && type1 <= UTL_GENERIC_START_CLOOPD) || (type1 >= UTL_GENERIC_START_CLOOPE && type1 <= UTL_GENERIC_START_CLOOPH))      
	  )
	invalid = true;
    return invalid;
}

  
//===================================================================================================
// XS_SplitPatMicroInsts - used to split the pattern into cpm/dpm micro-instructions and
//                         source pattern offsets. This is the first stage in the translation
//                         for XSeries patterns and will be done for each domain regaurdless of
//                         the number of slices in the domain.                                         
//===================================================================================================


XS_SplitPatMicroInsts::
XS_SplitPatMicroInsts(const UTLSrcPatVarSupport& srcPat):
  SourcePat(srcPat),
  NumDestLVs(0),
  VectorTypes(),
  MaximumCpmRptCount(65535),
  MaximumDpmRptCount(2047),
  MaximumDpmOSRptCount(2046),
  DpmFillPipeline(64),
  GenericExpAddr(0),          // address in GenericExpanded pattern (Rpt expanded for LDA)
  CpmSplitAddr(0),
  CpmExpAddr(0),
  CpmExpStartAddr(0),
  CpmLabelIndex(-1),
  NumSourceVecs(0),
  CurrentDpmCount(0),
  PrevVecType(EVP_GenericCpmVec),
  DpmExpAddr(0),         // address in final DPM pattern, include rpt expansion
  DpmSplitAddr(0),       // address in split DPM pattern without rpt expansion (used for Xref)
  DpmLabelIndex(-1),
  DpmLabelNum(0),
  AddDpmLabel(FALSE),
  ContainsKA(FALSE),
  ExpSourceTranslatedMicros(),
  CpmVirtRptTranslatedMicros(),
  DpmVirtRptTranslatedMicros(),
  TranslatedInstNum(0),
  CurrentLoopLabelNum(6,0),
  NextLoopLabelNum(6,0),
  DPMPatternCount(0),
  CpmRptSubNum(0),
  selectLoc(-1),
  PreviousLoopType(-1)
{
  PrepareForSplit();
}

XS_SplitPatMicroInsts::
~XS_SplitPatMicroInsts()
{
}

unsigned int* XS_SplitPatMicroInsts::
CreateMicroInstList(int& num_vecs, int& status)
{

  num_vecs = 0;
  unsigned int* translated_ids = NULL;
  num_vecs = SourcePat.GetPatternSize();

  SrcMicroInstrIds.resize(num_vecs+1);
  int* src_micro_inst_ids = SrcMicroInstrIds.data();

  translated_ids = new unsigned32[num_vecs*2];
  // default all vectors to nop

  try {

  for (int vindex = 0; vindex < num_vecs*2; vindex++) translated_ids[vindex] = EVP_SplitNop;
  
  int trans_index = 0;
  int num_blocks =  SourcePat.GetNumBlocks();
  int loc_index = 0;
  int next_vec_flag  = 0;
  bool prev_vec_had_data = false;
  UTLPatternMicroInstrData prev_inst;
  std::stack<int> startLoopTypes;
  std::stack<int> startCLoopTypes;

  int start_loop  = -1;
  int end_loop = -1;
  int start_cloop  = -1;
  int end_cloop = -1;
  char msg[256];

  //  New method for this for loop required 
  for (int block_index = 0; block_index < num_blocks; block_index++) {
      int num_vecs_in_block = SourcePat.GetBlockSize(block_index);
      // Get list of micro instruction ids
      std::vector<int> microids = SourcePat.GetMicroInstrIds(block_index, true);
      std::vector<int> label_usage(num_vecs_in_block, 0);
      
      for (int vec_index = 0; vec_index < num_vecs_in_block; vec_index++, loc_index++)   {
	  bool contains_loop =false;
	  int microid = microids[vec_index];
	  src_micro_inst_ids[loc_index] = microid;
	  UTLPatternMicroInstrData micro_data =  SourcePat.GetMicroInstrData(microid);
	  const char* label = SourcePat.GetLabel(loc_index);
	  if (label != NULL)
	      label_usage[vec_index] = 1;

	  
	  if (micro_data.IsNOP())   {
	      // NOP
	      translated_ids[trans_index] = EVP_SplitNop;
	      if (label_usage[vec_index] != 0)
		  translated_ids[trans_index] |= EVP_SplitContainsLabel;
	      translated_ids[trans_index] |= next_vec_flag;
	      trans_index++;
	      prev_vec_had_data = false;
	  }
	  else if (micro_data.IsRptOnly())  {
	      // normal RPT or RPT constant (pipeline) instruction
	      translated_ids[trans_index] = EVP_SplitRpt;
	      
	      if (next_vec_flag == EVP_SplitPostLoop) {
		  // error the vector after the CLoop can not have any micro-instructions
		  std::string FileName;
		  int src_line_number = 0;
		  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
		  Generic_ToSplitXn::SetErrorInfo(src_line_number, prev_inst.GetInstStr().c_str(), XSTransErrorPostInstNoMicro, src_line_number);
		  status = -1;
	      }
	      translated_ids[trans_index] |= next_vec_flag;
	      
	      if (block_index +1 == num_blocks && vec_index  == num_vecs_in_block)
		  translated_ids[trans_index] |= EVP_SplitRptLastVec;
	      
	      if (label_usage[vec_index] != 0)
		  translated_ids[trans_index] |= EVP_SplitContainsLabel;
	      
	      trans_index++;

              if (micro_data.ContainsSendPipeline()) 
                  translated_ids[trans_index++] = VX6_RPT_DPMPIPELINE;
              else if (micro_data.ContainsMatchPipeline()) 
                  translated_ids[trans_index++] = VX6_RPT_MATCHPIPELINE;
              else
                  translated_ids[trans_index++] = micro_data.GetOperand();
	      prev_vec_had_data = true;
	  }
	  else  {
	      // micro instruction is either CPM instr or VRpt
	      // Get the micro instruction string, parse the instruction
	      // to determine the type.
	      int inst = (micro_data.GetInstr() &  UTL_GENERIC_TYPE1_MASK);
	      
	      if (micro_data.IsRptWithOther() == false) {

		  if (next_vec_flag == EVP_SplitPostLoop) {
		      // error the vector after the CLoop can not have any micro-instructions
		      std::string FileName;
		      int src_line_number = 0;
		      SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
		      Generic_ToSplitXn::SetErrorInfo(src_line_number, prev_inst.GetInstStr().c_str(), XSTransErrorPostInstNoMicro, src_line_number);
		      prev_inst = micro_data;
		      status = -1;
		  }
		  
		  // micro instruction is a CPM instruction, now figure out which time of instruction
		  //boolean flow_control_instr = MicroInstParserArray[Pattern_type.GetPatternContent()]->IsFlowControlInstr();
		  boolean flow_control_instr = IsFlowControlInstr(micro_data);
		  boolean iscjmp = ContainsCJMP(micro_data);
		  if (flow_control_instr && iscjmp == false) {
		      boolean kainst = ((micro_data.GetInstr() &  UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_STOP_KEEP_ALIVE);
		      if (kainst)
			  translated_ids[trans_index] = EVP_SplitKAInstr | next_vec_flag;
		      else
			  translated_ids[trans_index] = EVP_SplitFlowControl | next_vec_flag;
		      next_vec_flag = 0;
		  }
		  else {
		      int trans_index_offset = (prev_vec_had_data) ? 2 : 1;
		      if (iscjmp) {
			  translated_ids[trans_index] = EVP_SplitCjmp | next_vec_flag;
			  next_vec_flag = 0;
			  if (ContainsEndLoop(micro_data)) {

			      if (inst == UTL_GENERIC_END_LOOPE || inst == UTL_GENERIC_END_LOOPF || inst == UTL_GENERIC_END_LOOPG || inst == UTL_GENERIC_END_LOOPH) {
				  // check for valid loop  (X-Series only supports LoopA, LoopB, LoopC and LoopD)
				  
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  sprintf (msg, "%s is not supported on X-Series.", micro);
				  Generic_ToSplitXn::SetErrorInfo(src_line_number, msg, XSTransErrorInvalidMicroInst, src_line_number);
				  status = -1;
				  continue;
			      }


			      end_loop = (inst != UTL_GENERIC_END_LOOP_CPU) ? inst-UTL_GENERIC_END_LOOPA : 0;
			      start_loop = -1;
			      if (startLoopTypes.empty() == false) {
				  start_loop = startLoopTypes.top();
				  startLoopTypes.pop();
			      }

			      if (start_loop != end_loop) {
				  // mismatch start and endloop
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorLoopMismatch, src_line_number);
				  status = -1;
			      }
			      
			      // verify the vector before the ENDLOOP is a NOP or PinRef Inst or is a LOOP this is required for tranlsating the EndLoop instruction
			      if ((trans_index >= trans_index_offset) && (((translated_ids[trans_index - trans_index_offset] & EVP_SplitInstMask ) == EVP_SplitNop) ||
									  ((translated_ids[trans_index - trans_index_offset] & EVP_SplitInstMask ) == EVP_SplitPinRefInst) ||
									  (((translated_ids[trans_index - trans_index_offset] & EVP_SplitInstMask ) == EVP_SplitCpmOther) && (translated_ids[trans_index-trans_index_offset] & EVP_SplitLoop) == EVP_SplitLoop)))	 {
				  translated_ids[trans_index - trans_index_offset] |= EVP_SplitPreEndLoop;
				  translated_ids[trans_index] |= EVP_SplitEndLoop;
			      }
			      else {
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  
				  if (trans_index < trans_index_offset) {
				      // instruction ENDLOOP can be on the first vector of the pattern.
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorInvalidMicroInstFirstVec, src_line_number);
				  }
				  else {
				      // instruction Before ENDLOOP can not have any micro-instructions 
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorPreInstNoMicro, src_line_number);
				  }
				  status = -1;
			      }
			      
			      prev_inst.Clear();
			  }
			  if (ContainsCEndLoop(micro_data)) {
			      end_cloop = inst-UTL_GENERIC_END_CLOOPA;
			      start_cloop = -1;
			      if (startCLoopTypes.empty() == false) {
				  start_cloop = startCLoopTypes.top();
				  startCLoopTypes.pop();
			      }

			      if (inst == UTL_GENERIC_END_CLOOPE || inst == UTL_GENERIC_END_CLOOPF || inst == UTL_GENERIC_END_CLOOPG || inst == UTL_GENERIC_END_CLOOPH) {
				  // check for valid loop  (X-Series only supports CLoopA, CLoopB, CLoopC and CLoopD)
				  
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  sprintf (msg, "%s is not supported on X-Series.", micro);
				  Generic_ToSplitXn::SetErrorInfo(src_line_number, msg, XSTransErrorInvalidMicroInst, src_line_number);
				  status = -1;
				  continue;
			      }

			      if (start_cloop != end_cloop) {
				  // mismatch start and endloop
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorLoopMismatch, src_line_number);
				  status = -1;
			      }


			      // verify the vector before the CENDLOOP is a NOP or is a LOOP this is required for tranlsating the EndLoop instruction
			      if (trans_index >= trans_index_offset && (translated_ids[trans_index - trans_index_offset] & EVP_SplitInstMask ) == EVP_SplitNop) {
				  // check to make sure this vector is not a post Loop also, the CLoop needs a minimum of 2 blank vectors
				  if((translated_ids[trans_index - trans_index_offset] & EVP_SplitPostLoop ) == EVP_SplitPostLoop) {
				      std::string FileName;
				      int src_line_number = 0;
				      SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				      std::string microStr = micro_data.GetInstStr();
				      const char* micro = microStr.c_str();
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorPreInstNoMicro, src_line_number);
				      status = -1;
				  }
				  else {
				      translated_ids[trans_index - trans_index_offset] |= EVP_SplitPreEndLoop;
				      translated_ids[trans_index] |= EVP_SplitEndLoop;
				  }
			      }
			      else {
				  // instruction Before CENDLOOP can not have any micro-instructions 
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  if (trans_index < trans_index_offset) {
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorInvalidMicroInstFirstVec, src_line_number);
				  }
				  else {
				       Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorPreInstNoMicro, src_line_number);
				  }
				  status = -1;
			      }
			      next_vec_flag = EVP_SplitPostEndLoop | EVP_SplitContainsLabel;
			      prev_inst = micro_data;
			      contains_loop = true;
			  }
			  if ((micro_data.GetInstr() & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_REPEAT_CPU) {
			      translated_ids[trans_index] |= EVP_SplitRptCpu;
			  } 
		      }
		      else {
			  if (micro_data.GetInstr() == 0 && micro_data.GetPinReferenceInstrs() != 0)
			      translated_ids[trans_index] = EVP_SplitPinRefInst | next_vec_flag;
			  else
			      translated_ids[trans_index] = EVP_SplitCpmOther | next_vec_flag;
			  next_vec_flag = 0;
			  if (ContainsLoop(micro_data)) {
			      start_loop = (inst != UTL_GENERIC_START_LOOP_CPU) ? inst-UTL_GENERIC_START_LOOPA : 0;
			      startLoopTypes.push(start_loop);

			      if (inst == UTL_GENERIC_START_LOOPE || inst == UTL_GENERIC_START_LOOPF || inst == UTL_GENERIC_START_LOOPG || inst == UTL_GENERIC_START_LOOPH) {
				  // check for valid loop  (X-Series only supports LoopA, LoopB, LoopC and LoopD)
				  
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  sprintf (msg, "%s is not supported on X-Series.", micro);
				  Generic_ToSplitXn::SetErrorInfo(src_line_number, msg, XSTransErrorInvalidMicroInst, src_line_number);
				  status = -1;
				  continue;
			      }

			      // verify the vector before the LOOP is a NOP this is required for tranlsating the Loop instruction
			      if (trans_index >= trans_index_offset && (translated_ids[trans_index - trans_index_offset] & EVP_SplitInstMask ) == EVP_SplitNop) {
				  translated_ids[trans_index - trans_index_offset] |= EVP_SplitPreLoop;
				  translated_ids[trans_index] |= (EVP_SplitLoop | EVP_SplitContainsLabel);
			      }
			      else {
				  // instruction at vector before LOOP can not have any micro-instructions 
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  if (trans_index < trans_index_offset) {
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorInvalidMicroInstFirstVec, src_line_number);
				  }
				  else {
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorPreInstNoMicro, src_line_number);
				  }
				  status = -1;
			      }
			      prev_inst.Clear();
			  }
			  if (ContainsCLoop(micro_data)) {
			      start_cloop = inst-UTL_GENERIC_START_CLOOPA;
			      startCLoopTypes.push(start_cloop);

			      if (inst == UTL_GENERIC_START_CLOOPE || inst == UTL_GENERIC_START_CLOOPF || inst == UTL_GENERIC_START_CLOOPG || inst == UTL_GENERIC_START_CLOOPH) {
				  // check for valid loop  (X-Series only supports LoopA, LoopB, LoopC and LoopD)
				  
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  sprintf (msg, "%s is not supported on X-Series.", micro);
				  Generic_ToSplitXn::SetErrorInfo(src_line_number, msg, XSTransErrorInvalidMicroInst, src_line_number);
				  status = -1;
				  continue;
			      }

			      
			      // verify the vector before the LOOP is a NOP this is required for tranlsating the Loop instruction
			      if (trans_index >= trans_index_offset && (translated_ids[trans_index - trans_index_offset] & EVP_SplitInstMask ) == EVP_SplitNop) {
				  translated_ids[trans_index - trans_index_offset] |= EVP_SplitPreLoop;
				  translated_ids[trans_index] |= (EVP_SplitLoop | EVP_SplitContainsLabel);
			      }
			      else {
				  // instruction at vector before CLOOP can not have any micro-instructions 
				  std::string FileName;
				  int src_line_number = 0;
				  SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
				  std::string microStr = micro_data.GetInstStr();
				  const char* micro = microStr.c_str();
				  if (trans_index < trans_index_offset) {
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorInvalidMicroInstFirstVec, src_line_number);
				  }
				  else {
				      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro, XSTransErrorPreInstNoMicro, src_line_number);
				  }
				  status = -1;
			      }
			      next_vec_flag = EVP_SplitPostLoop;
			      prev_inst = micro_data;
			      contains_loop = true;
			  }
		      }
		  }
		  
		  boolean expand_last_vec = FALSE;
		  if (block_index +1 == num_blocks && vec_index+1  == num_vecs_in_block)  {
		      // this is the last vector of the pattern.
		      expand_last_vec = IsGenericExecControl(micro_data);
		      if (expand_last_vec)
			  translated_ids[trans_index] |= EVP_SplitAddPadVec;
		      
		      boolean invalid_last_instr = IsInvalidInstLastVector(inst);
		      if (invalid_last_instr)	
			  //if (invalid_last_instr)
			  translated_ids[trans_index] |= EVP_SplitInvalidLastInst;
		  }
		  
		  // Check to see if the vector contains a label
		  if (label_usage[vec_index] != 0)
		      translated_ids[trans_index] |= EVP_SplitContainsLabel;
		  
		  trans_index++;
		  prev_vec_had_data = false;
	      }
	      else  {
		  
		  // contains rpt with other
		  
		  if (next_vec_flag == EVP_SplitPostLoop) {
		      // error the vector after the CLoop can not have any micro-instructions
		      std::string FileName;
		      int src_line_number = 0;
		      SourcePat.GetFileAndLine(vec_index, FileName, src_line_number);
		      Generic_ToSplitXn::SetErrorInfo(src_line_number, prev_inst.GetInstStr().c_str(), XSTransErrorPostInstNoMicro, src_line_number);
		      status = -1;
		  }
		  
		  // VirtualRpt with other
		  translated_ids[trans_index] = EVP_SplitRptwithOther;
		  if (block_index +1 == num_blocks && vec_index+1  == num_vecs_in_block)
		      translated_ids[trans_index] |= EVP_SplitRptLastVec;
		  
		  if (label_usage[vec_index] != 0)
		      translated_ids[trans_index] |= EVP_SplitContainsLabel;
		  
		  
		  translated_ids[trans_index] |= next_vec_flag;
		  trans_index++;
		  
		  translated_ids[trans_index++] = (micro_data.GetOperand() & EVi_COUNT_MASK);
		  prev_vec_had_data = true;
	      }
	  }
	  
	  if (contains_loop == false) {
	      next_vec_flag = 0;
	      prev_inst.Clear();
	  }
      }
  }
  }
  catch (std::exception &e) {
      delete [] translated_ids;
      throw;
  }


 //process_error:
  
  return translated_ids;
}


// const int EV_MAX_CPM_SIZE = 4096;
const int EV_MIN_DPM_VECTORS = 16;
const int EV_CPM_CALL_DPM_FLAG = 0x80000000;


bool XS_SplitPatMicroInsts::
ContainsCpmMicroInstr() const
{
    return SourcePat.ContainsNonRptInstructions();
}

// ------------------------------------------------------------------------------
// Converts the micro-instruction list flags into VectorType flags. Used by
// ConvertVectorTypes method.
// ------------------------------------------------------------------------------
int XS_SplitPatMicroInsts::
ConvertMicroInstFlag(int micro_inst_flag) const
{
    int vector_type_flag = 0;
    if (micro_inst_flag == 0)  return 0;

    if (micro_inst_flag & EVP_SplitPreLoop)
	vector_type_flag |= EVP_GenericPreLoop;

    if (micro_inst_flag & EVP_SplitLoop)
	vector_type_flag = EVP_GenericLoop;

    if (micro_inst_flag & EVP_SplitPostLoop)
	vector_type_flag |= EVP_GenericPostCLoop;

    if (micro_inst_flag & EVP_SplitPreEndLoop)
	vector_type_flag |= EVP_GenericPreEndLoop;

    if (micro_inst_flag & EVP_SplitEndLoop)
	vector_type_flag |= EVP_GenericEndLoop;

    if (micro_inst_flag & EVP_SplitPostEndLoop)
	vector_type_flag |= EVP_GenericPostCEndLoop;

    if (micro_inst_flag & EVP_SplitRptCpu)
	vector_type_flag |= EVP_GenericRptCpu;

    return vector_type_flag;
}


// ------------------------------------------------------------------------------
// This method creates and fills in the VectorTypes array which contains the
// destination vector type per source vector. This array is used by the Translate
// SourceVector method to determine how to split the pattern. The return value is
// the Destination pattern type (CpmOnly, Mixed, or Error). The error will happen
// if the CPM pattern is larger than the maximum CPM pattern size.
// ------------------------------------------------------------------------------
EVP_GenericDestPatType XS_SplitPatMicroInsts::
CreateVectorTypes(unsigned32* microlist, 
		  int num_vecs,
		  bool force_cpm)
{

  EVP_GenericDestPatType dest_pat_type = EVP_GenericCPMOnly;

  enum state_type {
    StateFindLdaLoc,
    StateFillPipeline,
    StateCheckMinDpmVecs,
    StateSwitchToDpm
  };
  
  int lda_index = -1;
  int state = StateFindLdaLoc;
  int pipeline_count = 0;
  int num_dpm_vecs = 0;
  int total_dpm_vecs = 0;
  
  int vec_index = 0;
  int index = 0;
  int status = 0;
  boolean containska = FALSE;

    VectorTypes.resize(num_vecs+1);
    int* vector_types = VectorTypes.data();

    while (vec_index < num_vecs)   {
	EVP_SplitMicroType microcode_type = (EVP_SplitMicroType)(microlist[index]& EVP_SplitInstMask);
	int LoopMicroInstFlags = microlist[index]&EVP_SplitLoopFlagMask;
	if ((microlist[index]& EVP_SplitContainsLabel) != 0 && force_cpm == FALSE) {
	  // this vector contains a label and needs to be in CPM memory.
	  // Need to add LDA to switch back to DPM
	  state = StateFindLdaLoc;

	  // LDA Location did not work, go back and change all locations between
	  // the LDA location and the current location to CPM.
	    if (lda_index >= 0 && state != StateSwitchToDpm)   {
	      for (int lindex = lda_index; lindex < vec_index; lindex++) {
                if ((vector_types[lindex] & EVP_GenericDpmVec) == EVP_GenericDpmVec)
	           total_dpm_vecs--;
		vector_types[lindex] = (vector_types[lindex] & EVP_GenericFlagMask) | EVP_GenericCpmVec;
	      }
	    }

	  lda_index = -1;
	  pipeline_count = 0;
	  num_dpm_vecs = 0;
	}

      switch (microcode_type) {
	
      case EVP_SplitNop:
	case EVP_SplitRpt: {
	  switch (state) {
	  case StateFindLdaLoc:
	    // have a location for the LDA
	    lda_index = vec_index;
	    if (force_cpm)
	      vector_types[vec_index] = EVP_GenericCpmVec;
		else    {
		    // vector type is CPM for all flags except EVP_SplitPostEndLoop
		    if (LoopMicroInstFlags != 0 & ((LoopMicroInstFlags & EVP_SplitPostEndLoop) == 0)) {
			vector_types[vec_index] = EVP_GenericCpmVec;
			state = StateFindLdaLoc;
		    }
		    else {
		vector_types[vec_index] = EVP_GenericCpmLDAVec;
		state = StateFillPipeline;
	      }
		}
		
		if (microcode_type == EVP_SplitRpt)   {
		if ((microlist[index] & EVP_SplitRptLastVec) == EVP_SplitRptLastVec)
		  vector_types[vec_index] |= EVP_GenericExpLastRpt;

		index++;
		int rpt_count = microlist[index];
		pipeline_count += rpt_count -1;
		vector_types[vec_index] |= EVP_GenericRptVector;
	      }

		// add flags required for translating loop instructions.
		vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);
		vec_index++;
		break;
		
	    case StateFillPipeline:
		vector_types[vec_index] = EVP_GenericCpmVec;
		
		if (microcode_type == EVP_SplitRpt)    {
		if ((microlist[index] & EVP_SplitRptLastVec) == EVP_SplitRptLastVec)
		  vector_types[vec_index] |= EVP_GenericExpLastRpt;

		index++;
		int rpt_count = microlist[index];
		pipeline_count += rpt_count;
		vector_types[vec_index] |= EVP_GenericRptVector;
	      }
	    else
	      pipeline_count++;
	    
		// add flags required for translating loop instructions.
		vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);
		vec_index++;
		break;
		
	    case StateCheckMinDpmVecs:
	    case StateSwitchToDpm:
		
		// vector type is CPM for all flags except EVP_SplitPostEndLoop
		if (LoopMicroInstFlags != 0 && ((LoopMicroInstFlags & EVP_SplitPostEndLoop) == 0)) {
		    vector_types[vec_index] = EVP_GenericCpmVec;
		}
                // if repeat count exceeds maximum DPM repeat count, switch to CPM
		else {
	    num_dpm_vecs++;
	    total_dpm_vecs++;
	    vector_types[vec_index] = EVP_GenericDpmVec;

		    if (microcode_type == EVP_SplitRpt)   {
		if ((microlist[index] & EVP_SplitRptLastVec) == EVP_SplitRptLastVec)
		  vector_types[vec_index] |= EVP_GenericExpLastRpt;

		index++;
		vector_types[vec_index] |= EVP_GenericRptVector;
	      }
		}
		
		    
		// add flags required for translating loop instructions.
		vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);
		vec_index++;
	    break;
	  }
	}
	break;
	

      case EVP_SplitRptwithOther:
	// This vector is a CPM vector
	    vector_types[vec_index] = EVP_GenericCpmVec | EVP_GenericRptVector;
	if ((microlist[index] & EVP_SplitRptLastVec) == EVP_SplitRptLastVec)
	  vector_types[vec_index] |= EVP_GenericExpLastRpt;
	    
	    vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);
	    
	    
	    vec_index++;

	switch (state) {
	case StateFindLdaLoc: 
	case StateSwitchToDpm:
	  // increment the index to move beyond the rpt count value;
	  index++;

	  
	  break;
	    case StateFillPipeline: {
	    index++;
	    int rpt_count = microlist[index];
	    pipeline_count += rpt_count;
	  }
	  break;
	    case StateCheckMinDpmVecs:	{
	    // this is a cpm micro instruction so this vector will be in CPM don't
	    // increment num_dpm_ves, when a dpm vector is found we will switch using
	    // patselect. we can switch back and forth between CPM and DPM with pat select
	    // until a label or flow control instruction is found. Increment the index
	    // to move beyond the rpt count value.
	    index++;
	  }
	  break;
	}

	    
	    break;
	    
	case EVP_SplitCjmp:   {
	switch (state) 
	  {
	  case StateFindLdaLoc:
	  case StateFillPipeline:
	  case StateCheckMinDpmVecs:

	    state = StateFindLdaLoc;
	    
	    // LDA Location did not work, go back and change all locations between
	    // the LDA location and the current location to CPM.
		    if (lda_index >= 0 && state != StateSwitchToDpm && force_cpm == FALSE) {
			for (int lindex = lda_index; lindex < vec_index; lindex++) {
			    if ((vector_types[lindex] & EVP_GenericDpmVec) == EVP_GenericDpmVec)
				total_dpm_vecs--;
			    vector_types[lindex] = (vector_types[lindex] & EVP_GenericFlagMask) | EVP_GenericCpmVec;
			}
	      }
	    
	    lda_index = -1;

	    pipeline_count = 0;
	    break;
	    
	  }

	vector_types[vec_index] = EVP_GenericCpmVec;
	if ((microlist[index] & EVP_SplitInvalidLastInst) == EVP_SplitInvalidLastInst)
	  vector_types[vec_index] = EVP_GenericInvalidLastInst;
	    vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);

	vec_index++;
	}
	break;


      case EVP_SplitFlowControl:
	case EVP_SplitKAInstr:    {
	    state = StateFindLdaLoc;
	    
	    // LDA Location did not work, go back and change all locations between
	    // the LDA location and the current location to CPM.
	    if (lda_index >= 0 && state != StateSwitchToDpm && force_cpm == FALSE) {
		for (int lindex = lda_index; lindex < vec_index; lindex++) {
                    if ((vector_types[lindex] & EVP_GenericDpmVec) == EVP_GenericDpmVec)
                        total_dpm_vecs--;
		    vector_types[lindex] = (vector_types[lindex] & EVP_GenericFlagMask) | EVP_GenericCpmVec;
                }
	  }

	lda_index = -1;
	pipeline_count = 0;
	num_dpm_vecs = 0;
	int vtype = EVP_GenericCpmVec;
	
	    if (microcode_type == EVP_SplitKAInstr)  {
	    vtype |= EVP_GenericKAVec;
	    containska = TRUE;
	  }
	    else {
	    if ((microlist[index] & EVP_SplitAddPadVec) == EVP_SplitAddPadVec)
	      vtype |= EVP_PadVecNeeded;
	  }

	vector_types[vec_index] = vtype;
	if ((microlist[index] & EVP_SplitInvalidLastInst) == EVP_SplitInvalidLastInst)
	  vector_types[vec_index] = EVP_GenericInvalidLastInst;
        vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);
	
        vec_index++;
        }
	    break;
	

      case EVP_SplitPinRefInst:
      case EVP_SplitCpmOther:
	vector_types[vec_index] = EVP_GenericCpmVec;

	if ((microlist[index] & EVP_SplitInvalidLastInst) == EVP_SplitInvalidLastInst)
	  vector_types[vec_index] = EVP_GenericInvalidLastInst;
	    vector_types[vec_index] |= ConvertMicroInstFlag(LoopMicroInstFlags);


	vec_index++;

	switch (state) {
	case StateFindLdaLoc: 
	  // cpm instruction, look at the next vector for possible LDA location
	  break;

	case StateFillPipeline:
	  pipeline_count += 1;
	  break;

	case StateCheckMinDpmVecs:
	case StateSwitchToDpm:
	  // cpm instruction, look at the next vector for possible DPM vector
	  break;
	}


	break;
      }


	if (state == StateCheckMinDpmVecs && num_dpm_vecs >= EVP_MinDpmVecsForSwitch ) {
	// switch between CPM and DPM with pat select until flow control vector or
	// label found
	  state = StateSwitchToDpm;
	  // the dpm swich is OK, make sure the lda location does not get removed.
	  lda_index = -1;
	}

	if (state == StateFillPipeline && pipeline_count >= DpmFillPipeline)   {
	  state = StateCheckMinDpmVecs;
	  num_dpm_vecs = 0;
	}

      index++;
    }


  // LDA Location did not work, go back and change all locations between
  // the LDA location and the current location to CPM.
    if (lda_index >= 0 && state != StateSwitchToDpm && force_cpm == FALSE) {
	for (int lindex = lda_index; lindex < vec_index; lindex++)
	{
            if ((vector_types[lindex] & EVP_GenericDpmVec) == EVP_GenericDpmVec)
		total_dpm_vecs--;
	    vector_types[lindex] = (vector_types[lindex] & EVP_GenericFlagMask) | EVP_GenericCpmVec;
        }
	if (total_dpm_vecs < EVP_MinDpmVecsForSwitch)
	    total_dpm_vecs = 0;
    }
    
    
    if (total_dpm_vecs < 1)  {
	if (num_vecs <= EV_MAX_CPM_SIZE)  {
	  if (containska)
	    // need to be mix so the translate will look at the vector types.
		dest_pat_type = EVP_GenericCPMOnlyWithKA;
	  else
	    dest_pat_type = EVP_GenericCPMOnly;
	}
	else {
	    Generic_ToSplitXn::SetErrorInfo(0, NULL, XSTransError_ExceeededCpmVectors, num_vecs);
	    dest_pat_type = EVP_GenericError;
	}
    }
  else
    {
      dest_pat_type = EVP_GenericMixed;

      // force the last vector/vector group in the pattern to cpm
	    if ((vector_types[num_vecs -1] & EVP_GenericInvalidLastInst) == 0)
		vector_types[num_vecs -1] = (vector_types[num_vecs -1] & EVP_GenericFlagMask) | EVP_GenericCpmVec;
    }

  if (status != 0)
    dest_pat_type = EVP_GenericError;
  return dest_pat_type;
}



// ------------------------------------------------------------------------------
// This method examines the source pattern micro instructions to determine how to
// split the pattern between CPM and DPM. It fills in the VectorTypes array, which
// tells the TranslateSourceVector method how to split the pattern, and it sets the 
// DestPatType data member. 
// ------------------------------------------------------------------------------
void XS_SplitPatMicroInsts::
PrepareForSplit()
{
  UTLSrcPatVarCacheObj enableSrcVarCache(&SourcePat);

  DestPatType = EVP_GenericNoPat;
  int num_source_vectors = SourcePat.GetPatternSize();

  // create an array which contains all the and enum for each time of micro
  // code that the split needs to know about. Translate the micro instructions
  // into the generic_micro_code enum and or a bit on to this code if the
  // vector contains a label.
  if (ContainsCpmMicroInstr() || SourcePat.ContainsLabels())   {
      if (SourcePat.GetPatternType().GetPatternContent() == UTL_KAP_PAT)
      {   // Labels and microinstructions are illegal in a KAP pattern
          DestPatType = EVP_GenericError;
          Generic_ToSplitXn::SetErrorInfo(0, NULL, XSTransErrorAddLabelInKAP);
      }
      else if (SourcePat.GetPatternType().GetPatternContent() == UTL_SCAN_PAT)
      {   // Labels and microinstructions are illegal in a scan pattern
          DestPatType = EVP_GenericError;
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "FX Translation, Scan pattern cannot have labels or non-RPT microinstructions."); 
      }
      else
    {
      // need to create a CPM and DPM pattern to do this we first need a list
      // of the micro-instructions per Gerneric pattern vector
      DestPatType = EVP_GenericMixed;
      int status = 0;
      int num_pat_vecs = 0;
      // num_pat_vecs can include KAP vectors also, so we are ignoring this number and
      // using num_source_vectors to create the VectorTypes.

      boolean force_cpm = FALSE;
          unsigned int* microlist = CreateMicroInstList(num_pat_vecs, status);
      if (status != 0)
	DestPatType = EVP_GenericError;
          else  {
              if (microlist != NULL) { 
                  if (SourcePat.GetNumPinReferences(UTL_PAT_REF_DSPSend) > 0)
		force_cpm = TRUE;
	      DestPatType = CreateVectorTypes(microlist, num_source_vectors, force_cpm);
	    }
	  else
	    DestPatType = EVP_GenericCPMOnly;
	}
      
      delete[] microlist;
    }
  }
  else  {

      // Get the micro-instructions from the source pattern object.
      SrcMicroInstrIds.resize(num_source_vectors+2);
      int* src_micro_inst_ids = SrcMicroInstrIds.data();
  
      int vec_index = 0;
      int num_blocks =  SourcePat.GetNumBlocks();

      for (int block_index = 0; block_index < num_blocks; block_index++) {
	  // Get list of micro instruction ids
	  std::vector<int> microids = SourcePat.GetMicroInstrIds(block_index, true);
	  std::vector<int>::iterator microid_it;
	  for (microid_it = microids.begin(); microid_it != microids.end(); microid_it++)
	      src_micro_inst_ids[vec_index++] = *microid_it;
      }

      // check to make sure the DPM pattern contains at least the minimum number of
      // vectors, if not put it into CPM.
      if (num_source_vectors < EV_MIN_DPM_VECTORS &&  SourcePat.GetPatternType().GetPatternContent() != UTL_KAP_PAT &&
          SourcePat.GetPatternType().GetPatternContent() != UTL_SCAN_PAT) {

	  VectorTypes.resize(num_source_vectors+2);
	  std::fill(VectorTypes.begin(), VectorTypes.end(), EVP_GenericCpmVec);
	  DestPatType = EVP_GenericCPMOnly;
      }
      else
	DestPatType = EVP_GenericDPMOnly;
    }
}


void XS_SplitPatMicroInsts::
InitGenericXref()
{
}

void XS_SplitPatMicroInsts::
SetGenericXrefNumDpmVecs(int dpm_vec_offset)
{
    XSXref.SetNumDpmVectors(dpm_vec_offset);
}

void XS_SplitPatMicroInsts::
AddGenericExpEntry (int generic_addr, int new_end)
{
    XSXref.AddGenericExpEntry (generic_addr, new_end);
}

void XS_SplitPatMicroInsts::
AddGenericCpmVRptEntry(int cpm_addr, int new_end)
{
    XSXref.AddCpmVRptEntry(cpm_addr, new_end);
}

void XS_SplitPatMicroInsts::
AddGenericCpmDpmEntry(int generic_addr, int dpm_end, int cpm_end)
{
    XSXref.AddGenericCpmDpmEntry(generic_addr, dpm_end, cpm_end);
}

void XS_SplitPatMicroInsts::
AddGenericDpmVRptEntry(int dpm_addr, int new_end)
{
    XSXref.AddDpmVRptEntry(dpm_addr, new_end);
}

void XS_SplitPatMicroInsts::
SerializeXref(IntVector& data)
{
    XSXref.Serialize(data);
}

int  XS_SplitPatMicroInsts::
GetNumXrefElements() const
{
    return XSXref.GetNumElements();
}


int XS_SplitPatMicroInsts::
AddCpmVector(int src_vec, const XSPatternMicroInstrData& micro, const std::string& labelName)
{
  int status = 0;

#if defined (debug_printfs)
      printf ("CPM %d	", CpmExpAddr);
#endif //  defined (debug_printfs)

  XS_MicroInstTable* micro_table = XS_MicroInstDataManager::Instance()->GetMicroInstTable(SourcePat.GetID());
  if (micro_table != NULL) {

      XSmicro_instr_id microid;
      int instr = micro.GetInstr();
      bool inst_type_other = false;
      if (micro.IsNOP() || ((instr == EVi_VX6_RPT && micro.GetValue() <= 65535) && micro.GetType3Instrs()==0 && micro.GetType4Instrs() ==0)) {
	  if (micro.IsNOP()) {
	      // the instruction is a rpt or nop, encode the value into the microid
	      microid.id.inst_id	= XS_MICRO_ID_NOP; // default the instruction to NOP
	      microid.id.is_const = 1;    /* default to 1 for non other instructions (even if they are not const) */
	      microid.id.repeat_count	= 0;
	  }
	  else {
	      microid.id.inst_id	= XS_MICRO_ID_RPT; // rpt instruction
	      microid.id.is_const = 0;    /* default to 1 for non other instructions (even if they are not const) */
	      microid.id.repeat_count	= micro.GetValue();
	  }
      }
      else
	  inst_type_other = true;


      // check for error using next DSP without enough cycles between select and next.
      if ((micro.GetType4Instrs() & EVi_VX6_NEXT) == EVi_VX6_NEXT) {
	  VBitArray& transNexUsed = ((XSPatternMicroInstrData&)micro).GetNextUsed();
	  VBitIterator NextIter(transNexUsed);
	  while (NextIter.Next()) {
	      std::set<int>::iterator DspRefIdSetIter;
	      int vecRefId = NextIter.GetBitNumber();
	      DspRefIdSetIter = DspRefIdSet.find(vecRefId);
	      if (DspRefIdSetIter != DspRefIdSet.end()) {
		  // this is a dsp pin reference check to make sure enough cycles have happened
		  // since the select statement.
		  
		  int domainId = SourcePat.GetDomainId();
		  // only the domainId part of the slice is used for CheckCyclesBetweenVecs
		  UTLDigitalSlice slice(domainId, 1);
		  UTLPatternSupport pat = SourcePat.GetParent();
		  if (pat.CheckCyclesBetweenVecs(slice, selectLoc+1, _sourceAddr, 64, false) <= 0) {
		      
		      std::string FileName;
		      int src_line_number = 0;
		      SourcePat.GetFileAndLine(_sourceAddr, FileName, src_line_number);
		      
		      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro.GetInstStr().c_str(), XSTransError_DspSendSelectCycles, _sourceAddr);
		      status = -1;
		  }
	      }
	  }
      }
      

      if (inst_type_other) {
	  int micro_table_id = micro_table->SubmitMicroInst(micro);
	  // instruction is stored in the micro inst table object.
	  microid.id.inst_id	= micro_table_id;
	  microid.id.is_const = 0;    
	  microid.id.repeat_count	= 0;
      }

      cpm_micro_ids.push_back(microid.data);
      cpm_src_offsets.push_back(src_vec);
      if (labelName.empty() == false)
	  cpm_labels.AddLabel(labelName, CpmExpAddr);

  }      
#if defined (debug_printfs)
      printf ("CPM Vector Data, Micro  = %s \n", translated_micro);
#endif // defined (debug_printfs)
      
  CpmExpAddr++; // increment to point to next address in the destination pattern
  return status;
}

int XS_SplitPatMicroInsts::
AddDpmVector(const XSPatternMicroInstrData& micro)
{
  int status = 0;

#if defined (debug_printfs)
      printf ("DPM %d	", DpmExpAddr);
#endif // defined (debug_printfs)
      
  if (AddDpmLabel) {
	  // This is the first vector in the DPM pattern add a label to the vector so the
	  // CPM pattern can load this DPM pattern by using LDA
	  
	  char label_name[1024];
      std::string patname_str =  SourcePat.GetName().c_str();
      const char* patname = patname_str.c_str();
      sprintf (label_name, "%s_dpm%d", patname, DpmLabelNum);
      std::string labelname = label_name;
      dpm_labels.AddLabel(label_name, DpmExpAddr);
	  
#if defined (debug_printfs)
	  printf ("Dpm Label = %s$ ", label_name);
#endif // defined (debug_printfs)

	  AddDpmLabel = FALSE;
	  DpmLabelNum++;
	}
      

  XSmicro_instr_id microid;
  if (micro.IsNOP()) {
      // the instruction is a rpt or nop, encode the value into the microid
      microid.id.inst_id	= XS_MICRO_ID_NOP; // default the instruction to NOP
      microid.id.is_const = 1;    /* default to 1 for non other instructions (even if they are not const) */
      microid.id.repeat_count	= 0;
      DPMPatternCount++;
  }
  else {
      microid.id.inst_id	= XS_MICRO_ID_RPT; // rpt instruction
      microid.id.is_const = 0;    /* default to 1 for non other instructions (even if they are not const) */
      microid.id.repeat_count	= micro.GetValue();
      DPMPatternCount += (micro.GetValue() == DPM_BACKGROUND_VECTOR_RPT_COUNT) ? 1 : micro.GetValue();
  }

  dpm_micro_ids.push_back(microid.data);
  dpm_src_offsets.push_back(_sourceAddr);
  
#if defined (debug_printfs)
      printf ("Dpm Vector Data, Micro  = %s \n", translated_micro);
#endif // defined (debug_printfs)

      DpmExpAddr++; // increment to point to next address in the destination pattern


  return status;
}

int XS_SplitPatMicroInsts::
AddCpmCallingDpmVector (int source_addr)
{
  int status = 0;
  
  // Need to add a CPM Vector to execute the DPM vectors that were before this vector.
  XSPatternMicroInstrData rpt_sdp_inst;
  rpt_sdp_inst.SetInstr(EVi_VX6_RPT);rpt_sdp_inst.SetType3Instrs(EVi_VX6_SDP); rpt_sdp_inst.SetType4Instrs(EVi_VX6_SWCDPM); rpt_sdp_inst.SetValue(CurrentDpmCount);	

  std::string patname_str =  SourcePat.GetName().c_str();
  const char* patname = patname_str.c_str();
  int num_trans_cpm_vectors = 0;
  int orig_cpm_rpt_count = 0;
  status =  TranslateVRpt(MaximumCpmRptCount, rpt_sdp_inst, CpmVirtRptTranslatedMicros, num_trans_cpm_vectors, orig_cpm_rpt_count,true, patname); 
  
  // add one or more vectors for CPM which select the DPM vectors
  int vrpt_index = 0;
  for (vrpt_index = 0; vrpt_index < num_trans_cpm_vectors; vrpt_index++) {
      XSPatternMicroInstrData translated_micro = CpmVirtRptTranslatedMicros.GetMicroInstr(vrpt_index);
      std::string labelName = CpmVirtRptTranslatedMicros.GetLabel(vrpt_index);

#if defined (debug_printfs)
      printf ("CPM calling DPM, Micro  = %s \n", translated_micro.GetInstStr().c_str());
#endif // defined (debug_printfs)

      status = AddCpmVector(source_addr | EV_CPM_CALL_DPM_FLAG, translated_micro, labelName);
    }

  if (num_trans_cpm_vectors > 1)
    {
      // update XRef for CpmExp xref using CpmSplitAddr and CpmExpAddr-1
	  AddGenericCpmVRptEntry(CpmSplitAddr, CpmExpAddr-1);

#if defined (debug_printfs)
            printf ("XREF  CpmExp Orig = %d, New = %d \n", CpmSplitAddr, CpmExpAddr-1);
#endif // defined (debug_printfs)
    }


  CurrentDpmCount = 0;
  return status ;
}

void copyReferenceIdBits (const std::set<int>& srcIds, VBitArray& destIds)
{
    std::set<int>::const_iterator sIter;
    for (sIter = srcIds.begin(); sIter != srcIds.end(); sIter++) {
	int id = *sIter;
	destIds.SetBit(id, 1);
    }
}

int XS_SplitPatMicroInsts::
GetReferenceData (const UTLPatternMicroInstrData& source_micro, 
		      XSPatternMicroInstrData& translated_micro)
{
    int translated_type4 = 0;
    int type4 = source_micro.GetPinReferenceInstrs();
    if (type4 != 0) {
	if ((type4 & UTL_GENERIC_TRIG) == UTL_GENERIC_TRIG) {
	    translated_type4 |= EVi_VX6_EVTRIG;
	    VBitArray& transTrigUsed = translated_micro.GetTrigUsed();
	    copyReferenceIdBits(source_micro.GetTrigUsed(), transTrigUsed);
	}
	if ((type4 & UTL_GENERIC_RESYNC) == UTL_GENERIC_RESYNC) { 
	    translated_type4 |= EVi_VX6_EVINIT;
	    VBitArray& transInitUsed = translated_micro.GetInitUsed();
	    copyReferenceIdBits(source_micro.GetResyncUsed(), transInitUsed);
	}
	if ((type4 & UTL_GENERIC_START) == UTL_GENERIC_START) {
	    translated_type4 |= EVi_VX6_START;
	    VBitArray& transStartUsed = translated_micro.GetStartUsed();
	    copyReferenceIdBits(source_micro.GetStartUsed(), transStartUsed);
	}
	if ((type4 & UTL_GENERIC_NEXT) == UTL_GENERIC_NEXT) {
	    translated_type4 |= EVi_VX6_NEXT;
	    VBitArray& transNexUsed = translated_micro.GetNextUsed();
	    copyReferenceIdBits(source_micro.GetNextUsed(), transNexUsed);
	    
	}
	if ((type4 & UTL_GENERIC_HOLD) == UTL_GENERIC_HOLD) { 
	    translated_type4 |= EVi_VX6_HOLD;
	    VBitArray& transHoldUsed = translated_micro.GetHoldUsed();
	    copyReferenceIdBits(source_micro.GetHoldUsed(), transHoldUsed);
	}
    }
    return translated_type4;
}



XSPatternMicroInstrData XS_SplitPatMicroInsts::
TranslateGenericInstrToTS(const UTLPatternMicroInstrData& source_micro, bool cpm_inst)
{
    XSPatternMicroInstrData translated_micro;
    if (source_micro.IsNOP() == false) {
	int instr = source_micro.GetInstr();
	int type1 = (instr & UTL_GENERIC_TYPE1_MASK);
	int type2 = (instr & UTL_GENERIC_TYPE2_MASK);
	int translated_type1 = 0;
	int translated_type2 = 0;
	int translated_type3 = 0;
	int translated_type4 = 0;
	int value = source_micro.GetOperand();
	if (source_micro.ContainsSendPipeline()) {
	    value = VX6_RPT_DPMPIPELINE;
	}
	else if (source_micro.ContainsMatchPipeline()) {
	    value = VX6_RPT_MATCHPIPELINE;
	}

	if (instr != 0) {
	    if (type1 != 0) {
		switch (type1) {
		case UTL_GENERIC_COND: translated_type1 = EVi_VX6_CPM_COND; break;
		case UTL_GENERIC_JUMP_SUB: translated_type1 = EVi_VX6_CPM_JSR; break;
		case UTL_GENERIC_COND_JUMP_SUB: translated_type1 = EVi_VX6_CPM_CJSR; break;
		case UTL_GENERIC_JUMP: translated_type1 = EVi_VX6_CPM_JMP; break;
		case UTL_GENERIC_COND_JUMP: translated_type1 = EVi_VX6_CPM_CJMP; break;
		case UTL_GENERIC_RET_SUB: translated_type1 = EVi_VX6_CPM_RET; break;
		case UTL_GENERIC_REPEAT: translated_type1 = EVi_VX6_RPT; break;
		case UTL_GENERIC_STOP_IDLE: translated_type1 = EVi_VX6_CPM_STOP; break;
		case UTL_GENERIC_STOP_FAIL: translated_type1 = EVi_VX6_CPM_STOPFAIL; break;
		case UTL_GENERIC_COND_RET_SUB: translated_type1 = EVi_VX6_CPM_CRET; break;
		case UTL_GENERIC_JUMP_SUB_INDIRECT: translated_type1 = EVi_VX6_CPM_JSRI; break;
		case UTL_GENERIC_COND_JUMP_SUB_INDIRECT: translated_type1 = EVi_VX6_CPM_CJSRI; break;
		case UTL_GENERIC_LOAD_COUNTERA: translated_type1 = EVi_VX6_CPM_LC1; break;
		case UTL_GENERIC_LOAD_COUNTERB: translated_type1 = EVi_VX6_CPM_LC2; break;
		case UTL_GENERIC_LOAD_COUNTERC: translated_type1 = EVi_VX6_CPM_LC3; break;
		case UTL_GENERIC_LOAD_COUNTERD: translated_type1 = EVi_VX6_CPM_LC4; break;
		case UTL_GENERIC_STOP_KEEP_ALIVE: translated_type1 = EVi_VX6_CPM_KA; break;
		case UTL_GENERIC_SELECT: 
		    translated_type3 |= EVi_VX6_SELECT; 
		    selectLoc = _sourceAddr;
		    break;
		default: translated_type1 = 0;
		}
	    }
	    if (type2 != 0) {
		if ((type2 & UTL_GENERIC_DCA) == UTL_GENERIC_DCA) translated_type2 |= EVi_VX6_DC1;
		if ((type2 & UTL_GENERIC_DCB) == UTL_GENERIC_DCB) translated_type2 |= EVi_VX6_DC2;
		if ((type2 & UTL_GENERIC_DCC) == UTL_GENERIC_DCC) translated_type2 |= EVi_VX6_DC3;
		if ((type2 & UTL_GENERIC_DCD) == UTL_GENERIC_DCD) translated_type2 |= EVi_VX6_DC4;
		if ((type2 & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED) {
		    translated_type2 |= EVi_VX6_FAIL_ENABLED;
		    value |= 0x200;
		}
		if (((type2 & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED) ||
                    ((type2 & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF)) {
		    translated_type2 = EVi_VX6_FAIL_DISABLED;
		    value |= 0x300;
		}
		if ((type2 & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE) { 
		    translated_type2 |= EVi_VX6_TEST_COUNT_ENABLE;
		    value |= 0x20;
		}
		if ((type2 & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE) {
		    translated_type2 |= EVi_VX6_TEST_COUNT_DISABLE;
		    value |= 0x30;
		}
		if (((type2 & UTL_GENERIC_FLAG) == UTL_GENERIC_FLAG) || ((type2 & UTL_GENERIC_RESET_FLAG) == UTL_GENERIC_RESET_FLAG))  translated_type2 = EVi_VX6_FLAG;
	    }
	}

	translated_type4 = GetReferenceData(source_micro, translated_micro);
	translated_micro.SetInstr(translated_type1 | translated_type2);
	translated_micro.SetType3Instrs(translated_type3);
	translated_micro.SetType4Instrs(translated_type4);
	translated_micro.SetValue(value);
	const char* labelNanme = ((UTLPatternMicroInstrData&)source_micro).GetLabelName();
	if (labelNanme != NULL && labelNanme[0] != '\0') 
	    translated_micro.SetLabelName(labelNanme);
    }
    return translated_micro;
}




// Translate tester specify micro instructions which contain rpt or rpt with other
// into the required number of rpt vectors.
int XS_SplitPatMicroInsts::
TranslateVRpt(int max_rpt_count, 
	      const XSPatternMicroInstrData& source_micro, 
	      XS_MicroInstrTranslationData& translated_micro_insts,
	      int& num_dest_vectors, 
	      int& rpt_count,  
	      bool cpm_instr,
	      const char* pattern_name)
{
    rpt_count = 1;
    int refoffset = 0;
    num_dest_vectors = 1;
    int instr = source_micro.GetInstr();
    // check for rpt instruction type , the inst will be the CPM_Rpt, if dpm the inst
    // will be generic rpt.
    if ((instr & EVi_VX6_CPM_TYPE1_MASK) == EVi_VX6_RPT)
	rpt_count = source_micro.GetValue();

    unsigned int mask = ~EVi_VX6_RPT;
    int orig_inst_without_rpt = source_micro.GetInstr() & mask;
    int RPT_Instr =  EVi_VX6_RPT;

    if (rpt_count <= max_rpt_count) {
	// no expansion needed make sure the instr is the CPM/DPM version
	XSPatternMicroInstrData trans_source_micro = source_micro;
	if (rpt_count > 1)
	    trans_source_micro.SetInstr(RPT_Instr | orig_inst_without_rpt);
	translated_micro_insts.SetMicroInstr(0, trans_source_micro); 
    }
    else {

	XSPatternMicroInstrData new_inst;
	XSPatternMicroInstrData micro_instr_without_rpt = source_micro;

	// Code to remove RPT or RPTP micro-instruction here.
	micro_instr_without_rpt.SetInstr(orig_inst_without_rpt);
	new_inst = micro_instr_without_rpt;

	if (cpm_instr && rpt_count > max_rpt_count * 9) {
	    // tranlsate the rpt count into a subroutine to do the virtual rpt.  This subroutine takes
	    // 9 extra vectors to create

	    if (micro_instr_without_rpt.GetInstr() != 0) {
		// error virtual rpt with type 2 instruction (dc1, dc2, dc3, dc4) can not use subroutine to do rpt
		num_dest_vectors = 0;
		return -1;
	    }

	    char label_name[1024];
	    std::string subNameLabel;
	    std::string jmpOverSubLabel;
	    std::string rptLoopStart;

	    // Add <JSR CpmRptSubName>
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_CPM_JSR); new_inst.SetValue(0);

	    sprintf(label_name, "%s_CpmRptSubName%d", pattern_name, CpmRptSubNum);
	    subNameLabel = label_name;
	    new_inst.SetLabelName(label_name);
	    translated_micro_insts.SetMicroInstr(0, new_inst);
	    XSMicroRefs.AddRef(CpmExpAddr+refoffset, XS_RefIntenalLabel, subNameLabel);

	    // Add < Jmp CpmRptJmpOverSub >
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_CPM_JMP); new_inst.SetValue(0);
	    sprintf(label_name, "%s_CpmRptJmpOverSub%d", pattern_name, CpmRptSubNum);
	    jmpOverSubLabel = label_name;
	    new_inst.SetLabelName(label_name);
	    translated_micro_insts.SetMicroInstr(1, new_inst);
	    XSMicroRefs.AddRef(CpmExpAddr+1+refoffset, XS_RefIntenalLabel, jmpOverSubLabel);
	    
	    // Add $CpmRptSubName  <LC1 loopCount>
	    int loopCount = (rpt_count-6)/max_rpt_count;
	    // set the LC1 value to the number of loops -1
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_CPM_LC1); new_inst.SetValue(loopCount-1);	
	    translated_micro_insts.SetMicroInstr(2, new_inst);      // <LC value>
	    translated_micro_insts.SetLabel(2, subNameLabel);

	    // Add <Cond NZC1>
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_CPM_COND); new_inst.SetValue(EVi_VX6_COND_NZC1);	
	    translated_micro_insts.SetMicroInstr(3, new_inst);      // <Cond NZC1>

	    // Add $CpmRptLoopStart < RPT 65534 >
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_RPT); new_inst.SetValue(max_rpt_count-1);
	    sprintf(label_name, "%s_CpmRptLoopStart%d", pattern_name, CpmRptSubNum);
	    rptLoopStart = label_name;
	    translated_micro_insts.SetMicroInstr(4, new_inst);
	    translated_micro_insts.SetLabel(4, rptLoopStart);

	    // Add  < CJMP CpmRptLoopStart, DC1 >
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_CPM_CJMP | EVi_VX6_DC1); new_inst.SetValue(0);
 	    new_inst.SetLabelName(rptLoopStart.c_str());
	    translated_micro_insts.SetMicroInstr(5, new_inst);
	    XSMicroRefs.AddRef(CpmExpAddr+5+refoffset, XS_RefIntenalLabel, rptLoopStart);

	    int offset = 0;

	    // Add < RPT remainingCount >
	    int remainingCount = rpt_count - (loopCount*max_rpt_count +6);
	    if (remainingCount > 0) {
		new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_RPT); new_inst.SetValue(remainingCount);
		offset = 1;
		translated_micro_insts.SetMicroInstr(5+offset, new_inst);
	    }

	    // Add <RET>
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_CPM_RET); new_inst.SetValue(0);
	    translated_micro_insts.SetMicroInstr(6+offset, new_inst);      // <RET>

	    // Add $CpmRptJmpOverSub <NOP>
	    new_inst = micro_instr_without_rpt; new_inst.SetInstr(EVi_VX6_NOP); new_inst.SetValue(0);
	    translated_micro_insts.SetMicroInstr(7+offset, new_inst);      // <NOP>
	    translated_micro_insts.SetLabel(7+offset, jmpOverSubLabel);

	    // prepare for the next VRPT subroutine.
	    CpmRptSubNum++;
	    num_dest_vectors = 8+offset;

	}
	else {
	    
	    // split the repeat into a mulitpe Rpt with the max rpt count
	    int repeat_count_remaining = rpt_count;
	    int num_loops = rpt_count / max_rpt_count;
	    int loopi = 0;
	    for (loopi = 0; loopi < num_loops; loopi++) {
		new_inst.SetInstr(RPT_Instr | orig_inst_without_rpt); new_inst.SetValue(max_rpt_count);	
		translated_micro_insts.SetMicroInstr(loopi, new_inst);
		repeat_count_remaining -= max_rpt_count;
	    }
	    num_dest_vectors = num_loops;
	    
	    // add one more micro instruction for the remaining counts
	    if (repeat_count_remaining > 0) {
		if (repeat_count_remaining == 1) {
		    translated_micro_insts.SetMicroInstr(loopi, micro_instr_without_rpt);
		    num_dest_vectors = loopi +1;
		}
		else {
		    
		    new_inst.SetInstr(RPT_Instr | orig_inst_without_rpt); new_inst.SetValue(repeat_count_remaining);	
		    translated_micro_insts.SetMicroInstr(loopi, new_inst);
		    num_dest_vectors++;
		}
	    }
	}
    }

    return 0;
}



int XS_SplitPatMicroInsts::
TranslateGenericMicroInst(int translation_mode, 
			  int max_rpt_count, 
			  const UTLPatternMicroInstrData& source_micro, 
			  XS_MicroInstrTranslationData& translated_micro_insts,
			  int& num_dest_vectors, 
			  int& rpt_count,  
			  int trans_sub_mode, 
			  bool cpmCallingDpm,
			  const char* pattern_name)
{
  num_dest_vectors = 1;
  rpt_count = 0;
  int status = 0;
  XSPatternMicroInstrData nop_inst;
  XSPatternMicroInstrData new_inst;
  int refoffset = (cpmCallingDpm) ? 1 : 0;

  if ( source_micro.IsRptOnly() || source_micro.IsRptWithOther()) {
      if (source_micro.ContainsSendPipeline()) 
          rpt_count = VX6_RPT_DPMPIPELINE;
      else if (source_micro.ContainsMatchPipeline()) 
          rpt_count = VX6_RPT_MATCHPIPELINE;
      else
          rpt_count = source_micro.GetOperand();
  }


  if (source_micro.IsNOP() || rpt_count == 1) {

      XSPatternMicroInstrData  lda_inst;
      if (translation_mode == EVP_GENERIC_TRANS_ExpandAddVecs)
	  {
	      // the LDA instruction is stored in PrevMicroInstr, this is so the translator can
	      // create the LDA with the correct pattern name.
	      lda_inst = translated_micro_insts.GetPrevTransMicroInstr();
	  }
      
      // sets either LDA or NOP
      translated_micro_insts.SetMicroInstr(0, lda_inst); 
      return 0;
  }

  int type4 = source_micro.GetPinReferenceInstrs();

  if ((rpt_count <= 1 || source_micro.IsCategoryOther()) ||
      (translation_mode == EVP_GENERIC_TRANS_ExpandAddVecs && !source_micro.IsRptOnly())) {

      if (translation_mode == EVP_GENERIC_TRANS_ExpandAddVecs) {
	  if (trans_sub_mode == EVP_TransPadLstVec) {
	      XSPatternMicroInstrData trans_source_micro = TranslateGenericInstrToTS(source_micro, true);
 	      translated_micro_insts.SetMicroInstr(0, trans_source_micro); 
	      translated_micro_insts.SetMicroInstr(1, nop_inst); 
	      num_dest_vectors = 2;
	  }
	  else if (trans_sub_mode == EVP_TransRptCPU && ((source_micro.GetInstr() & UTL_GENERIC_REPEAT_CPU) == UTL_GENERIC_REPEAT_CPU)) {
	      new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_FLAG); new_inst.SetValue((EVi_VX6_FLAG_CONT | (EVi_VX6_FLAG_CONT << 1)));
	      translated_micro_insts.SetMicroInstr(0, new_inst);        // <SetFlag Cont>
	      new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_COND); new_inst.SetValue(EVi_VX6_COND_CONT);
	      translated_micro_insts.SetMicroInstr(1, new_inst);        //  <Cond Cont>
	      new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_CJMP); new_inst.SetLabelName(".");
	      translated_micro_insts.SetMicroInstr(2, new_inst);        // <Cjmp .>
	      std::string refname = ".";
	      XSMicroRefs.AddRef(CpmExpAddr+2+refoffset, XS_RefIntenalLabel, refname);
	      num_dest_vectors = 3;
	  }
      }
      else {
	  if (translation_mode == EVP_GENERIC_TRANS_PreLoop) {
	      // translate the instruction into an LCn and Nop for Loop, and LCn, Cond, Cjmp for CLoop
	      int instr = (source_micro.GetInstr() & UTL_GENERIC_TYPE1_MASK);
	      int value = source_micro.GetOperand();
	      if (value > MaximumCpmRptCount) {
		  std::string FileName;
		  int src_line_number = 0;
		  std::string microstr = source_micro.GetInstStr().c_str();
		  const char* micro = microstr.c_str();
		  SourcePat.GetFileAndLine(_sourceAddr, FileName, src_line_number);
		  
		  char msg[256];
		  sprintf (msg, "%s, Maximum Loop count is %d", micro, MaximumCpmRptCount);
			      
		  Generic_ToSplitXn::SetErrorInfo(src_line_number, msg, XSTransErrorInvalidMicroInst, src_line_number);
		  status = -1;
		  num_dest_vectors = 0;
	      }
 


	      int cloop = false;
	      if (instr == UTL_GENERIC_START_LOOP_CPU) {
		  new_inst.Clear(); 
		  new_inst.SetInstr(EVi_VX6_CPM_FLAG); new_inst.SetValue((EVi_VX6_FLAG_CONT | (EVi_VX6_FLAG_CONT << 1)));
		  translated_micro_insts.SetMicroInstr(0, new_inst); // <SetFlag (CONT)>
		  new_inst.Clear(); 
		  if (type4 != 0) {
		      int translated_type4 = GetReferenceData(source_micro, new_inst);
		      new_inst.SetType4Instrs(translated_type4);
		  }
		  translated_micro_insts.SetMicroInstr(1, new_inst); 
		  num_dest_vectors = 1;
	      }
	      else {
		  int LC_inst = 0;
		  int CondType = 0;
		  int DC_inst = 0;
		  switch (instr) {
		  case UTL_GENERIC_START_LOOPA: 
		      LC_inst = EVi_VX6_CPM_LC1;
		      DC_inst = EVi_VX6_DC1;
		      break;
		  case UTL_GENERIC_START_LOOPB: 
		      LC_inst = EVi_VX6_CPM_LC2;
		      DC_inst = EVi_VX6_DC2;
		      break;
		  case UTL_GENERIC_START_LOOPC: 
		      LC_inst = EVi_VX6_CPM_LC3;
		      DC_inst = EVi_VX6_DC3;
		      break;
		  case UTL_GENERIC_START_LOOPD: 
		      LC_inst = EVi_VX6_CPM_LC4;
		      DC_inst = EVi_VX6_DC4;
		      break;
		  case UTL_GENERIC_START_CLOOPA: 
		      LC_inst = EVi_VX6_CPM_LC1;
		      CondType = EVi_VX6_COND_NOT_NZC1;
		      DC_inst = EVi_VX6_DC1;
		      cloop = true;
		      break;
		  case UTL_GENERIC_START_CLOOPB: 
		      LC_inst = EVi_VX6_CPM_LC2;
		      CondType = EVi_VX6_COND_NOT_NZC2;
		      DC_inst = EVi_VX6_DC2;
		      cloop = true;
		      break;
		  case UTL_GENERIC_START_CLOOPC: 
		      LC_inst = EVi_VX6_CPM_LC3;
		      CondType = EVi_VX6_COND_NOT_NZC3;
		      DC_inst = EVi_VX6_DC3;
		      cloop = true;
		      break;
		  case UTL_GENERIC_START_CLOOPD: 
		      LC_inst = EVi_VX6_CPM_LC4;
		      CondType = EVi_VX6_COND_NOT_NZC4;
		      DC_inst = EVi_VX6_DC4;
		      cloop = true;
		      break;
		  default:
		      status = -1;
		      break;
		  }

		      char label_name[1024];
		      int offset = 1;
		      if (cloop)
			  offset = 0;
		      
		      if (cloop && value == 0) {
			  new_inst.Clear();
			  translated_micro_insts.SetMicroInstr(0, new_inst);      // <nop>
			  translated_micro_insts.SetMicroInstr(1, new_inst);      // <nop>
			  translated_micro_insts.SetMicroInstr(2, new_inst);      // <nop>
		      }
		      else 
			  {
			  new_inst.Clear(); new_inst.SetInstr(LC_inst); new_inst.SetValue(value-offset);	
			  translated_micro_insts.SetMicroInstr(0, new_inst);      // <LC value>
			  if (cloop) {	
			      new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_COND); new_inst.SetValue(CondType);	
			      translated_micro_insts.SetMicroInstr(1, new_inst);  // <Cond NZC%s>
			      new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_CJMP | DC_inst);
			      sprintf(label_name, "%s_LoopTimeoutC%d_%d", pattern_name, PreviousLoopType, trans_sub_mode);
			      new_inst.SetLabelName(label_name);
			      translated_micro_insts.SetMicroInstr(2, new_inst);  // < C%s --, CJMP LoopTimeout>
			      std::string refname = label_name;
			      
			      XSMicroRefs.AddRef(CpmExpAddr+2+refoffset, XS_RefIntenalLabel, refname);
			      
			  }
			  else {
			      new_inst.Clear(); 
			      if (type4 != 0) {
				  int translated_type4 = GetReferenceData(source_micro, new_inst);
				  new_inst.SetType4Instrs(translated_type4);
			      }
			      translated_micro_insts.SetMicroInstr(1, new_inst); 
			  }
		      }
		      num_dest_vectors = 1;
		      //		  }
	      }
	  }
	  else if (translation_mode == EVP_GENERIC_TRANS_PreEndLoop) {
	      // translate the instruction into an Cond and CJMP
	      int instr = (source_micro.GetInstr() & UTL_GENERIC_TYPE1_MASK);
	      int value = source_micro.GetOperand();
	      int condition = 0;
	      if (instr == UTL_GENERIC_END_LOOP_CPU) {
		  char label_name[1024];
		  new_inst = translated_micro_insts.GetMicroInstr(0);
		  new_inst.SetInstr(EVi_VX6_CPM_COND); new_inst.SetValue(EVi_VX6_COND_CONT);
		  translated_micro_insts.SetMicroInstr(0, new_inst);  //  <Cond Cont>

		  new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_CJMP);
		  if (type4 != 0) {
		      // get the reference info from the source instruction
		      int translated_type4 = GetReferenceData(source_micro, new_inst);
		      new_inst.SetType4Instrs(translated_type4);
		  }

		  sprintf(label_name, "%s_LoopC%d_%d", pattern_name, PreviousLoopType, trans_sub_mode);
		  new_inst.SetLabelName(label_name);
		  translated_micro_insts.SetMicroInstr(1, new_inst);  // < CJMP %s_Loop%d>
		  std::string refname = label_name;
		  XSMicroRefs.AddRef(CpmExpAddr+1 +refoffset, XS_RefIntenalLabel, refname);
		  num_dest_vectors = 1;
	      }
	      else {
		  
		  int CondType = 0;
		  int DC_inst = 0;
		  switch (instr) {
		  case UTL_GENERIC_END_LOOPA: 
		      CondType = EVi_VX6_COND_NZC1;
		      DC_inst = EVi_VX6_DC1;
		      break;
		  case UTL_GENERIC_END_LOOPB: 
		      CondType = EVi_VX6_COND_NZC2;
		      DC_inst = EVi_VX6_DC2;
		      break;
		  case UTL_GENERIC_END_LOOPC: 
		      CondType = EVi_VX6_COND_NZC3;
		      DC_inst = EVi_VX6_DC3;
		      break;
		  case UTL_GENERIC_END_LOOPD: 
		      CondType = EVi_VX6_COND_NZC4;
		      DC_inst = EVi_VX6_DC4;
		      break;
			  
		  case UTL_GENERIC_END_CLOOPA: 
		  case UTL_GENERIC_END_CLOOPB: 
		  case UTL_GENERIC_END_CLOOPC: 
		  case UTL_GENERIC_END_CLOOPD: 
		      condition = value;
		      break;
		  default:
		      status = -1;
		      break;
		  }
		      char label_name[1024];
		      if (instr == UTL_GENERIC_END_LOOPA || instr == UTL_GENERIC_END_LOOPB ||
			  instr == UTL_GENERIC_END_LOOPC || instr == UTL_GENERIC_END_LOOPD) {

			  new_inst = translated_micro_insts.GetMicroInstr(0);
			  new_inst.SetInstr(EVi_VX6_CPM_COND); new_inst.SetValue(CondType);	
			  translated_micro_insts.SetMicroInstr(0, new_inst); // <Cond NZC%c>;
			      
			  new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_CJMP | DC_inst);
			  sprintf(label_name, "%s_LoopC%d_%d", pattern_name, PreviousLoopType, trans_sub_mode);
			  new_inst.SetLabelName(label_name);
			  if (type4 != 0) {
			      // get the reference info from the source instruction
			      int translated_type4 = GetReferenceData(source_micro, new_inst);
			      new_inst.SetType4Instrs(translated_type4);
			  }
			  translated_micro_insts.SetMicroInstr(1, new_inst);  // < C%s --, CJMP Loop%d>
			  std::string refname = label_name;
			  XSMicroRefs.AddRef(CpmExpAddr+1+refoffset, XS_RefIntenalLabel, refname);
		      }
		      else {
			  int CondType = 0;
			  switch (condition) {
			  case UTL_COND_F1:
			      CondType = EVi_VX6_COND_F1;
			      break;
			  case UTL_COND_F2:
			      CondType = EVi_VX6_COND_F2;
			      break;
			  case UTL_COND_F3:
			      CondType = EVi_VX6_COND_F3;
			      break;
			  case UTL_COND_NOT_F1:
			      CondType = EVi_VX6_COND_NOT_F1;
			      break;
			  case UTL_COND_NOT_F2:
			      CondType = EVi_VX6_COND_NOT_F2;
			      break;
			  case UTL_COND_NOT_F3:
			      CondType = EVi_VX6_COND_NOT_F3;
			      break;
			  case UTL_COND_SEQF:
			      CondType = EVi_VX6_COND_SEQF;
			      break;			  
			  case UTL_COND_NOT_SEQF:
			      CondType = EVi_VX6_COND_NOT_SEQF;
			      break;		

			  case UTL_COND_NZCA:
			      CondType = EVi_VX6_COND_NZC1;
			      break;
			  case UTL_COND_NZCB:
			      CondType = EVi_VX6_COND_NZC2;
			      break;
			  case UTL_COND_NZCC:
			      CondType = EVi_VX6_COND_NZC3;
			      break;
			  case UTL_COND_NZCD:
			      CondType = EVi_VX6_COND_NZC4;
			      break;
			  }
			  new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_COND); new_inst.SetValue(CondType);	
			  translated_micro_insts.SetMicroInstr(0, new_inst);   // < Cond CondType>

			  new_inst.Clear(); new_inst.SetInstr(EVi_VX6_CPM_CJMP);
			  sprintf(label_name, "%s_LoopC%d_%d", pattern_name, PreviousLoopType, trans_sub_mode);
			  new_inst.SetLabelName(label_name);
			  translated_micro_insts.SetMicroInstr(1, new_inst);  // < CJMP Loop%d>
			  std::string refname = label_name;
			  XSMicroRefs.AddRef(CpmExpAddr+1+refoffset, XS_RefIntenalLabel, refname);
		      }
		      //		      }
		      num_dest_vectors = 1;
		  }
	      }
	      else {
		  XSPatternMicroInstrData trans_source_micro = TranslateGenericInstrToTS(source_micro, true);
		  translated_micro_insts.SetMicroInstr(0, trans_source_micro); 
	      }
	  }

      return status;
    }

  int RPT_Instr = EVi_VX6_RPT;
  if (translation_mode == EVP_GENERIC_TRANS_ExpandAddVecs) {
      
      // the LDA instruction is stored in PrevMicroInstr, this is so the translator can
      // create the LDA with the correct pattern name.
      XSPatternMicroInstrData  lda_inst = translated_micro_insts.GetPrevTransMicroInstr();

      int order[2] = { 0, 1 };
      if (trans_sub_mode == EVP_TransExpLastRpt)
	{ order[0] = 1; order[1] = 0; }
      
      if (rpt_count == 2) {
	  translated_micro_insts.SetMicroInstr(order[0], lda_inst); 
	  translated_micro_insts.SetMicroInstr(order[1], nop_inst); 
	  num_dest_vectors = 2;
	  // split the repeat into a LDA and a NOP
      }
      else { 
	  // split the repeat into a LDA/NOP and a Rpt
	  translated_micro_insts.SetMicroInstr(order[0], lda_inst);  // < LDA label, or NOP>


	  new_inst.Clear(); new_inst.SetInstr(RPT_Instr); new_inst.SetValue(rpt_count -1);	
	  translated_micro_insts.SetMicroInstr(order[1], new_inst);  //  <rpt rpt_count -1>
	  num_dest_vectors = 2; 
      }
  }
  
  
  return status;
}


int XS_SplitPatMicroInsts::
TranslateSourceVectorData(int source_addr, const UTLPatternMicroInstrData& micro)
{  
  int status = 0;
  int num_exp_vectors = 0;
  int orig_rpt_count = 0;
  CpmExpStartAddr = -1;
  XSPatternMicroInstrData trans_micro;
  XSPatternMicroInstrData nop_micro;

  std::string patname_str =  SourcePat.GetName().c_str();
  const char* patname = patname_str.c_str();
      
      int vector_type = 0;
  if (DestPatType == EVP_GenericMixed) {
      vector_type = VectorTypes[source_addr] & EVP_GenericPatTypeVecMask;
      
  }

  bool addCpmCallingDpm = false;
  if ((vector_type == EVP_GenericCpmVec || vector_type == EVP_GenericCpmLDAVec) && PrevVecType == EVP_GenericDpmVec)
      addCpmCallingDpm = true;
      

  int vector_memory_type = vector_type & EVP_GenericPatTypeVecMask;
  if (DestPatType != EVP_GenericMixed)
      vector_memory_type = (DestPatType == EVP_GenericCPMOnly || DestPatType == EVP_GenericCPMOnlyWithKA) ? EVP_GenericCpmVec : EVP_GenericDpmVec;

  if ((DestPatType != EVP_GenericDPMOnly) && (VectorTypes[source_addr] & EVP_GenericPostCEndLoop) == EVP_GenericPostCEndLoop) {
      // create the label to the timeout jump for CLoops
      char timeout_label[1024];
      sprintf (timeout_label, "%s_LoopTimeoutC%d_%d", patname, PreviousLoopType, CurrentLoopLabelNum[PreviousLoopType]); 
      // create timeout label for the CLoop
      std::string labelname = timeout_label;
      cpm_labels.AddLabel(labelname, CpmExpAddr);
  }

  if (DestPatType == EVP_GenericMixed && ((vector_type & EVP_GenericCpmLDAVec) != 0)) {
	  // source vector needs an LDA to load the DPM pattern
      char label_name[1024];
      sprintf (label_name, "%s_dpm%d", patname, DpmLabelNum); 
      XSPatternMicroInstrData lda_inst;
      lda_inst.SetType3Instrs(EVi_VX6_LDA);
      lda_inst.SetLabelName(label_name);
      std::string refname = label_name;\

      int refoffset = (addCpmCallingDpm) ? 1 : 0;
      XSMicroRefs.AddRef(CpmExpAddr+refoffset, XS_RefExternalLabel, refname);
      ExpSourceTranslatedMicros.SetPrevTransMicro(lda_inst);
	  
	  // this vector which has an LDA that needs to be turned into an LDA and rpt.
      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_ExpandAddVecs, 0, micro, ExpSourceTranslatedMicros, 
					 num_exp_vectors, orig_rpt_count, EVP_TransSplitLDA, addCpmCallingDpm, patname); 

	  AddDpmLabel = TRUE;

  }
  else {
      if (DestPatType != EVP_GenericDPMOnly) {
	  switch (VectorTypes[source_addr] & (EVP_GenericFlagMask - EVP_GenericPostCEndLoop)) {
	  case EVP_GenericKAVec:{
	      // STOP_KA is translated into a STOP_IDLE
	      XSPatternMicroInstrData ts_micro;
	      ts_micro.SetInstr(EVi_VX6_CPM_STOP);
	      ExpSourceTranslatedMicros.SetMicroInstr(0, ts_micro);
	      ContainsKA = TRUE;
	      num_exp_vectors = 1;
	    }
	      break;
	  case EVP_GenericExpLastRpt: {
	      // expand the repeat into two vectors, one with repeat count -1 and one with repeat count
	      // to fill the pipeline.
	      trans_micro.SetInstr(EVi_VX6_RPT); trans_micro.SetValue(64);
	      ExpSourceTranslatedMicros.SetPrevTransMicro(trans_micro);
	      
	      
	      // this vector which has an RPT that needs to be turned into an rpt (count-1) and rpt DpmPipeline
	      //SourcePat->TranslateMicroInstr(EVP_GENERIC_TRANS_ExpandAddVecs, 0, vector_group_micro, ExpSourceTranslatedMicros, num_exp_vectors, orig_rpt_count, EVP_TransExpLastRpt, ExecMode, 1);
	      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_ExpandAddVecs, 0, micro, ExpSourceTranslatedMicros, 
						 num_exp_vectors, orig_rpt_count, EVP_TransExpLastRpt, false, patname); 
	    }
	      break;
	  case EVP_PadVecNeeded: {
	      // expand into two vectors, one with the RET/JMP and one with a NOP
	      ExpSourceTranslatedMicros.SetPrevTransMicro(nop_micro);
	      
	      // this vector which has an RPT that needs to be turned into an rpt (count-1) and rpt DpmPipeline
	      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_ExpandAddVecs, 0, micro, ExpSourceTranslatedMicros, 
						 num_exp_vectors, orig_rpt_count, EVP_TransPadLstVec, false, patname); 
	  }
	      break;
	  case EVP_GenericInvalidLastInst: 
	  case EVP_GenericInvalidLastInst | EVP_GenericPreLoop: 
	  case EVP_GenericInvalidLastInst | EVP_GenericLoop: 
	  case EVP_GenericInvalidLastInst | EVP_GenericPostCLoop: 
	  case EVP_GenericInvalidLastInst | EVP_GenericPreEndLoop: 
	  case EVP_GenericInvalidLastInst | EVP_GenericEndLoop: 
	  case EVP_GenericInvalidLastInst | EVP_GenericRptCpu: 
	      {
	      std::string FileName;
	      int src_line_number =0;
	      SourcePat.GetFileAndLine(source_addr, FileName, src_line_number);
	      Generic_ToSplitXn::SetErrorInfo(src_line_number, micro.GetInstStr().c_str(), XSTransErrorInvalidMicroInstLastVec, source_addr);
	      status = -1;
	      }
	      break;
	      
               
	  case EVP_GenericPreLoop: {
	      // look ahead to get the micro-instruction for the Loop vector and translate this instruction. The
	      // translation will create micro-instruction for the next 2 or 3 vectors (2 vectors for Loop [LCn, ,NOP] and
	      // 3 vectors for CLoop [LCn, Cond NZCn, DCn, CJmp Pat_LoopTimeoutn]
	      int loop_instid = SrcMicroInstrIds[_sourceAddr+1];
	      UTLPatternMicroInstrData  loop_inst =  SourcePat.GetMicroInstrData(loop_instid);
	      int instr = (loop_inst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
              if (instr >= UTL_GENERIC_START_LOOPA && instr <= UTL_GENERIC_START_LOOPD) 
                  PreviousLoopType = (instr - UTL_GENERIC_START_LOOPA)+1;
              else if ((instr  >= UTL_GENERIC_START_CLOOPA) && (instr<= UTL_GENERIC_START_CLOOPD))
                  PreviousLoopType = (instr - UTL_GENERIC_START_CLOOPA) +1;
              else 
                  PreviousLoopType = 5;  // CPULoop
              NextLoopLabelNum[PreviousLoopType] +=1;
	      CurrentLoopLabelNum[PreviousLoopType] = NextLoopLabelNum[PreviousLoopType];

	      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_PreLoop, 0, loop_inst, ExpSourceTranslatedMicros, 
						 num_exp_vectors, orig_rpt_count, CurrentLoopLabelNum[PreviousLoopType], addCpmCallingDpm, patname); 
	      }
	      break;
	  case EVP_GenericLoop: {

	      int instr = (micro.GetInstr() & UTL_GENERIC_TYPE1_MASK);
              if (instr >= UTL_GENERIC_START_LOOPA && instr <= UTL_GENERIC_START_LOOPD) 
                  PreviousLoopType = (instr - UTL_GENERIC_START_LOOPA)+1;
              else if ((instr  >= UTL_GENERIC_START_CLOOPA) && (instr<= UTL_GENERIC_START_CLOOPD))
                  PreviousLoopType = (instr - UTL_GENERIC_START_CLOOPA) +1;
              else 
                  PreviousLoopType = 5;  // CPULoop
              

	      // Add a label to the vector at the start of the loop
	      char loop_label[1024];
	      sprintf (loop_label, "%s_LoopC%d_%d", patname, PreviousLoopType, CurrentLoopLabelNum[PreviousLoopType]); 
	      // create label for the start of the loop 
	      std::string labelname = loop_label;
	      cpm_labels.AddLabel(labelname, CpmExpAddr);
	      num_exp_vectors  =1;
              }
	      break;
	  case EVP_GenericPostCLoop: {
	      // make the translator get the instruction from the ExpSourceTranslatedMicros object.
	      num_exp_vectors  =1;
	      }
	      break;
	  case EVP_GenericPreEndLoop: {
	      // look ahead to get the micro-instruction for the EndLoop vector and translate this instruction. This
	      // EndLoop will translate info  2 instructions [cond flag, cjmp pat_loopn];

	      // copy the PinReference instr for this vector
	      XSPatternMicroInstrData ts_micro = TranslateGenericInstrToTS(micro, vector_memory_type  == EVP_GenericCpmVec);
	      ExpSourceTranslatedMicros.SetMicroInstr(0, ts_micro);
	      
	      // Get the condition
	      int endloop_instid = SrcMicroInstrIds[_sourceAddr+1];
	      UTLPatternMicroInstrData  endloop_inst =  SourcePat.GetMicroInstrData(endloop_instid);
	      int instr = (endloop_inst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
              if (instr >= UTL_GENERIC_END_LOOPA && instr <= UTL_GENERIC_END_LOOPD) 
                  PreviousLoopType = (instr - UTL_GENERIC_END_LOOPA)+1;
              else if ((instr  >= UTL_GENERIC_END_CLOOPA) && (instr<= UTL_GENERIC_END_CLOOPD))
                  PreviousLoopType = (instr - UTL_GENERIC_END_CLOOPA) +1;
              else 
                  PreviousLoopType = 5;  // CPULoop

	      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_PreEndLoop, 0, endloop_inst, ExpSourceTranslatedMicros, 
						 num_exp_vectors, orig_rpt_count, CurrentLoopLabelNum[PreviousLoopType], addCpmCallingDpm, patname); 
	      
	      }
	      break;
	  case EVP_GenericEndLoop: {
	      num_exp_vectors  =1;
	      }
	      break;

	  case EVP_GenericRptCpu: {
	      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_ExpandAddVecs, 0, micro, ExpSourceTranslatedMicros, 
						 num_exp_vectors, orig_rpt_count, EVP_TransRptCPU, addCpmCallingDpm, patname); 
	      
	      }
	      break;

	  default:
	      // Source Vector micro instruction does not need to be split for LDA
	      XSPatternMicroInstrData ts_micro = TranslateGenericInstrToTS(micro, vector_memory_type  == EVP_GenericCpmVec);
	      ExpSourceTranslatedMicros.SetMicroInstr(0, ts_micro);
	      num_exp_vectors = 1;	    
	      break;

	  }
	     
	  // check for condition of loop and preEndLoop, this happens on 2 vector loops.
	  if ((DestPatType != EVP_GenericDPMOnly) && 
                   (VectorTypes[source_addr] & EVP_GenericPreEndLoop) && 
		   (VectorTypes[source_addr] & EVP_GenericLoop)) {
	      // This is a 2 vector loop, need to create the label and the cond instr.

	      // Add a label to the vector at the start of the loop
	      char loop_label[1024];
	      sprintf (loop_label, "%s_LoopC%d_%d", patname, PreviousLoopType, CurrentLoopLabelNum[PreviousLoopType]); 
	      // create label for the start of the loop 
	      std::string labelname = loop_label;
	      cpm_labels.AddLabel(labelname, CpmExpAddr);

	      // PreLoop add LC inst at TransMicro[0], and Loop inst at TransMicro[1], Get the loop inst
	      // and save it.
	      XSPatternMicroInstrData LoopInst = ExpSourceTranslatedMicros.GetMicroInstr(1);

	      ExpSourceTranslatedMicros.ClearTranslatedMicros();
	      TranslatedInstNum = 0;

	      // make TransMicro[0] contains the loop micro (PinReference instrs)
	      ExpSourceTranslatedMicros.SetMicroInstr(0, LoopInst);

	      // look ahead to get the micro-instruction for the EndLoop vector and translate this instruction. This
	      // EndLoop will translate info  2 instructions [cond flag, cjmp pat_loopn];
	      int endloop_instid = SrcMicroInstrIds[_sourceAddr+1];
	      UTLPatternMicroInstrData  endloop_inst =  SourcePat.GetMicroInstrData(endloop_instid);
	      status = TranslateGenericMicroInst(EVP_GENERIC_TRANS_PreEndLoop, 0, endloop_inst, ExpSourceTranslatedMicros, 
						 num_exp_vectors, orig_rpt_count, CurrentLoopLabelNum[PreviousLoopType], addCpmCallingDpm, patname); 
	  }
      }
      else {
	  // DPM Pattern micro-instruction
	  XSPatternMicroInstrData ts_micro = TranslateGenericInstrToTS(micro, vector_memory_type  == EVP_GenericCpmVec);
	  ExpSourceTranslatedMicros.SetMicroInstr(0, ts_micro);
	  num_exp_vectors = 1;	    
      }
  }      
      
      // Add a vector for each of the expanded vector that is required
      
  
  for (int index= 0; index < num_exp_vectors && status == 0; index++) {
	  // do virtual repeat expansion if required
	  
	  GenericExpAddr++;
      XSPatternMicroInstrData transmicro = ExpSourceTranslatedMicros.GetMicroInstr(index+TranslatedInstNum);
      if (vector_memory_type == EVP_GenericCpmVec || vector_memory_type == EVP_GenericCpmLDAVec) {
	      int num_trans_cpm_vectors = 0;
	      int orig_cpm_rpt_count = 0;
	      int added_cpm_call_dpm = FALSE;
	  if (DestPatType == EVP_GenericMixed && PrevVecType == EVP_GenericDpmVec) {
	      status = AddCpmCallingDpmVector(_sourceAddr);
		  CpmSplitAddr++;
		  CpmExpStartAddr = CpmExpAddr;
		  added_cpm_call_dpm = TRUE;
		}


	  if (status == 0) {
		  // Translate the current cpm micro instruction to see if it needs to be processed
		  // because of virtual repeat counts.
	      status = TranslateVRpt(MaximumCpmRptCount, transmicro, CpmVirtRptTranslatedMicros, num_trans_cpm_vectors, orig_cpm_rpt_count, true, patname);
	      if (status != 0) {
		  std::string microStr = micro.GetInstStr();
		  Generic_ToSplitXn::SetErrorInfo(_sourceAddr, microStr.c_str(), XSTransErrorInvalidRptInstr);
	      }
	      
	      for (int vrpt_index = 0; vrpt_index < num_trans_cpm_vectors; vrpt_index++) {
		  XSPatternMicroInstrData translated_micro = CpmVirtRptTranslatedMicros.GetMicroInstr(vrpt_index);
		  std::string labelName = CpmVirtRptTranslatedMicros.GetLabel(vrpt_index);
		      if (added_cpm_call_dpm && vrpt_index == 0)
			{
			  // add SWCCPM to first vector after adding CPM Calling DPM vector
			  int type4 = (translated_micro.GetType4Instrs() | EVi_VX6_SWCCPM);
			  translated_micro.SetType4Instrs(type4);
		      }
		  status = AddCpmVector(_sourceAddr, translated_micro, labelName);
	      }
	      
	      CpmSplitAddr++;
	      
	      if (num_trans_cpm_vectors > 1) {
		      // update XRef for CpmExp xref using CpmSplitAddr-1 and CpmExpAddr-1
		  AddGenericCpmVRptEntry(CpmSplitAddr-1, CpmExpAddr-1);
		  
#if defined (debug_printfs)
		  printf ("XREF  CpmExp Orig = %d, New = %d \n", CpmSplitAddr-1, CpmExpAddr-1);
#endif // defined (debug_printfs)
		    }
		  
		}
	      PrevVecType = EVP_GenericCpmVec;
	    }
      else {
	      int num_trans_dpm_vectors = 0;
	      DpmSplitAddr++;
	  if (PrevVecType != EVP_GenericDpmVec) {
		  // add Xref in SourceToCpmDpmXref, using GenericExpAddr-1, DpmSplitAddr-1, CpmSplitAddr
	      AddGenericCpmDpmEntry(GenericExpAddr-1, DpmSplitAddr-1, CpmSplitAddr);

#if defined (debug_printfs)
		    printf ("XREF  SourceToCpmDpmXref Orig = %d, Dpm = %d, Cpm = %d \n", GenericExpAddr-1,		  		  DpmSplitAddr-1, CpmSplitAddr);
#endif // defined (debug_printfs)
		}
	      
	      // The vector is a DPM vector, translate the rpt count if necessary (this is to process virtual rpts).
	  XSPatternMicroInstrData ts_micro = TranslateGenericInstrToTS(micro, vector_memory_type  == EVP_GenericCpmVec);
          //
          // If this is a background vector, just set the magic background vector RPT value
          if (background_vector_offsets.count(source_addr))
          {
              // add background vector flag
              ts_micro.SetInstr(EVi_VX6_RPT);
              ts_micro.SetValue(DPM_BACKGROUND_VECTOR_RPT_COUNT); // magic value that represents background vector
              status = AddDpmVector(ts_micro);
          }
          else // process RPT microinstructions
          {
              // Select max RPT count based on whether this is a scan pattern.
              int maxRptCount = (background_vector_offsets.empty()) ? MaximumDpmRptCount : MaximumDpmOSRptCount;

              // if pattern is a KAP and the first vector of the pattern, then split the RPT into a single vector
              // with no RPT and one or more vectors with RPT-1
              if ((SourcePat.GetPatternType().GetPatternContent() == UTL_KAP_PAT) && (source_addr == 0) && (ts_micro.GetInstr() & EVi_VX6_RPT))
              {
                  XSPatternMicroInstrData new_micro = ts_micro;
                  new_micro.SetInstr(ts_micro.GetInstr() & ~EVi_VX6_RPT);
                  status = AddDpmVector(new_micro);
                  CurrentDpmCount++;
                  ts_micro.SetValue(ts_micro.GetValue()-1);
              }
              status = TranslateVRpt(maxRptCount, ts_micro, DpmVirtRptTranslatedMicros, num_trans_dpm_vectors, orig_rpt_count, false, patname); 
              
              for (int vrpt_index= 0; vrpt_index < num_trans_dpm_vectors && status == 0; vrpt_index++) {
		  // add vectors to the DPM destination pattern.
                  XSPatternMicroInstrData translated_micro = DpmVirtRptTranslatedMicros.GetMicroInstr(vrpt_index);
                  status = AddDpmVector(translated_micro);
              }
          }
	  
	  if (num_trans_dpm_vectors > 1) {
		  // update XRef for DpmExp xref using DpmSplitAddr-1 and DpmExpAddr-1
	      AddGenericDpmVRptEntry(DpmSplitAddr-1, DpmExpAddr-1);
	      
#if defined (debug_printfs)
	      printf ("XREF  DpmExp Orig = %d, New = %d \n", DpmSplitAddr-1, DpmExpAddr -1);
#endif // defined (debug_printfs)
		}
	      
	      // add counts for the CPM rpt vector to execute the Dpm vectors
	      CurrentDpmCount += orig_rpt_count;
	      PrevVecType = EVP_GenericDpmVec;
	    }
	}

  // if we are expanding a source vector into multiple destination vectors Clear the contents of the MicroInstructionData
  // 
  if (num_exp_vectors == ExpSourceTranslatedMicros.GetNumDestInstrs()) {
      // remove translated instructions if num_dest is the same as the NumDestInstrs in the object. This is the
      // case when 1 source vector is translated into multiple destination vectors. If num_dest == 1 and 
      // NumDestInstrs > 1, one source instruction is being translated into multiple desitination instructions
      // Subsiquent source vectors will need to get their micro-instructions from the ExpSourceTranslatedMicros
      // object.
      ExpSourceTranslatedMicros.ClearTranslatedMicros();
  }
  
  
  
  if (num_exp_vectors > 1) {
	  // Update GenericExpXref in sourcelv object
      AddGenericExpEntry(source_addr, GenericExpAddr-1);
      
#if defined (debug_printfs)
      printf ("XREF  GenericExp Orig = %d, New = %d \n", source_addr, GenericExpAddr-1);
#endif // defined (debug_printfs)

	}


      // if this is the last vector and it was DPM and this is a mixed pattern, we need to add a CPM
      // calling DPM vector to execute the previous DPM vectors.

  if (status == 0 && _sourceAddr == NumSourceVecs -1 && DestPatType == EVP_GenericMixed && PrevVecType == EVP_GenericDpmVec) {
      status = AddCpmCallingDpmVector(_sourceAddr);
	  CpmSplitAddr ++;
	  // update XRef for Translated patternlv if required
	}

  // prepare for the next group of vectors.
  int num_dest_instrs = ExpSourceTranslatedMicros.GetNumDestInstrs();

  if (num_dest_instrs > 0 && num_exp_vectors != num_dest_instrs)
      TranslatedInstNum++;

  if (TranslatedInstNum == num_dest_instrs) {
      // we are done using the Translated instructions that were saved.from translating
      // a previous source vectors micro-instruction.
      ExpSourceTranslatedMicros.ClearTranslatedMicros();
      TranslatedInstNum = 0;
  }
  
  return status;
}


int XS_SplitPatMicroInsts::
TranslateSourceVector(int source_loc)
{
  int status = 0;

  // the micro_inst parameter is used for partial translation for the first vector
  // of the translation, this allows the first source vector to start at the beginning
  // of the group.
  int micro_instid = SrcMicroInstrIds[_sourceAddr];
  UTLPatternMicroInstrData micro_ins = SourcePat.GetMicroInstrData(micro_instid);

  status = TranslateSourceVectorData(_sourceAddr, micro_ins);
  return status;
}

int XS_SplitPatMicroInsts::
SplitPattern()
{

    UTLSrcPatVarCacheObj enableSrcVarCache(&SourcePat);

    int status = 0;
    if (DestPatType != EVP_GenericError) {

      // create the Generic address cross reference object
	InitGenericXref();  

      // source pattern is a generic pattern
	NumSourceVecs = SourcePat.GetPatternSize();

      int start_dest_addr = 0;
	
        // Get the list of vector offsets for the background vectors
        if (DestPatType == EVP_GenericDPMOnly)
        {
            background_vector_offsets.clear();
            const std::vector<pair<int,int> > &scanVectorList = SourcePat.GetScanVectorList();
            if (!scanVectorList.empty())
            {
                for (std::vector<pair<int,int> >::const_iterator scanVectorListIter = scanVectorList.begin(); 
                      scanVectorListIter != scanVectorList.end(); scanVectorListIter++)
                    background_vector_offsets.insert(scanVectorListIter->first);
            }
        }


	// build DspRefIdSet so we can tell which vectors contain dsp send
	int numDspSendRefs =  SourcePat.GetNumPinReferences(UTL_PAT_REF_DSPSend);
	for ( int i = 0; i < numDspSendRefs; i++ ) {
	    int refid = SourcePat.GetPinReferenceId(UTL_PAT_REF_DSPSend, i);
	    DspRefIdSet.insert(refid);
	}
	  
      // Translate the Generic pattern
	for (_sourceAddr = 0; _sourceAddr < NumSourceVecs; _sourceAddr++) {
	  start_dest_addr = CpmExpAddr;
	  
	  // translate the source vector data
	  status |= TranslateSourceVector(_sourceAddr);
	    //	    if (status < 0) goto process_error;
	}
	
        // STOP_KA microinstructions will be translated into a jump to the
        // end of the pattern. This is the label they will be jumping to.
	if (ContainsKA) {
            char jmp_label[256];
            sprintf (jmp_label, "%s__KAP", SourcePat.GetName().c_str()); 
            cpm_labels.AddLabel (jmp_label, CpmExpAddr);
	    XSPatternMicroInstrData nop_inst;
	    std::string labelName;
	    status |= AddCpmVector(_sourceAddr-1, nop_inst, labelName);
	}

      // finish up the CPM pattern
      int cpm_status = 0;
	if (CpmExpAddr > 0) {
	    //	  cpm_status = cpmPatLV->CheckPatternSizeLimits();
	}
      
      // finish up the DPM pattern
      if (DpmExpAddr > 0) 
      if (cpm_status != 0)
         status = -1;

	if (status == 0) {
	  // tell the xref the number of DPM vectors in the pattern before vrpt expansion
	    SetGenericXrefNumDpmVecs(DpmSplitAddr);
	}
    }
    else
	status = -1;
    
return status;
}



//=====================================================================================================
//=====================================================================================================

  // ------------------------------------------------------------------------------
  // Constructor to for object used to convert a src into a Xn pattern.
  // ------------------------------------------------------------------------------
Generic_ToSplitXn::
Generic_ToSplitXn(int transid, 
		  UTLSrcPatVarSupport source_lv, 
		  std::vector<UTLInstrPatVarSupport> dest_lvs,
		  const XS_SplitPatMicroInsts* split_data):
    UTLBaseTranslator(transid),
    PatternWorkSpace(NULL),
    LargestPgid(0),
    DataRatio(0),
    SourcePat(source_lv),
    DestLVs(dest_lvs),
    SplitData((XS_SplitPatMicroInsts*)split_data),
    GenericPatDpmIndex(-1),
    GenericPatCpmIndex(-1)
{
    int index = 0;
    std::vector<UTLInstrPatVarSupport>::iterator lv_it;
    for (index = 0, lv_it = DestLVs.begin(); lv_it != DestLVs.end(); lv_it++, index++) {
	UTLInstrPatVarSupport lv = *lv_it;
	UTLPatternType pattype = lv.GetPatternType();
        int pattern_content = pattype.GetPatternContent();
	DataRatio = pattype.GetDataRatio();
        if (pattern_content == XS_CPM_PAT) {
	    GenericPatCpmIndex = index;
        } 
        if (pattern_content == XS_DPM_PAT || pattern_content == UTL_KAP_PAT || 
            pattern_content == UTL_SCAN_PAT) {
	    GenericPatDpmIndex = index;
        }
    }
}

// ------------------------------------------------------------------------------
//  Destructor
// ------------------------------------------------------------------------------
Generic_ToSplitXn::
~Generic_ToSplitXn()
    
{
}




#if !defined(STAND_ALONE)
#include "thread_exception.hxx"
#endif // !defined(STAND_ALONE)

extern bool LtxUseExceptionsInUnitTest;


void Generic_ToSplitXn::
SetErrorInfo(int src_line_number, const char* dataStr, int error_type, int error_loc)
{
    char message[1024];
    switch(error_type) {
    case XSTransErrorMicroInstNotFirstVecOfGroup:
	sprintf(message, "FX Translation, Line %d: Cannot add micro-instruction '%s', micro-instructions can only be used on the first vector of a VectorGroup. Move micro-instructions to line %d", 
		src_line_number, dataStr, error_loc);
	break;
    case XSTransErrorPostInstNoMicro:
	sprintf(message, "FX Translation, Line %d: The vector after the '%s' instruction cannot have any micro-instructions", src_line_number, dataStr);
	break;
    case XSTransErrorPreInstNoMicro:
	sprintf(message, "FX Translation, Line %d: The vector before the '%s' instruction cannot have any micro-instructions", src_line_number, dataStr);
	break;

    case XSTransErrorInvalidMicroInstFirstVec:
	sprintf(message, "FX Translation, Line %d: Invalid micro-instruction, the micro-instruction '%s' cannot be used on the first vector of the pattern.", src_line_number, dataStr);
	break;

    case XSTransErrorInvalidMicroInstLastVec:
	sprintf(message, "FX Translation, Line %d: Invalid micro-instruction, the micro-instruction '%s' cannot be used on the last vector of the pattern.", src_line_number, dataStr);
	break;

    case XSTransErrorLoopMismatch:
	sprintf(message, "FX Translation, Line %d: Invalid micro-instruction, the micro-instruction '%s' is mismatched with the start of the loop.", src_line_number, dataStr);
	break;

    case XSTransErrorInvalidMicroInst:
	sprintf(message, "FX Translation, Line %d: Invalid micro-instruction, '%s' ", src_line_number, dataStr);
	break;

    case XSTransErrorExceeededKapVectors:
	sprintf(message, "FX Translation, Kap pattern  has more than 64 vectors");
	break;

    case XSTransErrorAddLabelInKAP:
        sprintf(message, "FX Translation, Kap pattern cannot have labels or non-RPT microinstructions.");
        break;

     case XSTransErrorUnsupportedDataRatio:
	sprintf(message, "FX Translation, Unsupported DataRatio, only DataRatio 1 and 2 are currently supported");
	break;

    case XSTransErrorInvalidRptInstr:
	sprintf(message, "FX Translation, Line %d: Unsupported RPT instruction, RPT with values > %d cannot be combined with other instructions '%s'.", src_line_number, 9*65535, dataStr);
	break;

    case XSTransError_ExceeededCpmVectors:
	sprintf(message, "FX Translation, Pattern contains %d CPM vectors. The maximum number of CPM vectors is 4096.", error_loc);
	break;

    case XSTransError_DspSendSelectCycles:
	sprintf(message,"FX Translation, Line %d, DSP Send requires an SELECT at least %d cycles before DSP Send micro instruction '%s'.", src_line_number, 64, dataStr);
	break;
    }
 

    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, message); 
#if !defined(STAND_ALONE)
    if (LtxSoftwareUnitTest && LtxUseExceptionsInUnitTest)
        throw LTXC::Exception::ResetExecution();
#endif // !defined(STAND_ALONE)
}



// ------------------------------------------------------------------------------
// Add a Cpm Calling DPM vector to the dest_lv at the specified address, using
// the specified micro-instruction
// ------------------------------------------------------------------------------
void Generic_ToSplitXn::
AddCpmCallingDpmVec(UTLInstrPatVarSupport& dest_lv, 
		    int& dest_addr,  
		    int dest_microid,
		    int dest_vectorid)
{

    bool status = true;
    status = PatternWorkSpace->SetMicroInstrId(dest_addr, dest_microid);
    int daddr = dest_addr;

    std::vector<int>::iterator pin_it;
    for (pin_it = DestPinList.begin(); pin_it != DestPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
	daddr = dest_addr;
	for (int dr_index = 0; dr_index < DataRatio; dr_index++) {
	    status = PatternWorkSpace->SetCellId(daddr, pin_pgid, EVP_GenericSelectDPM);
	    if (pin_it == DestPinList.begin())
		// write the vectorid only once per dest vector
		status = PatternWorkSpace->SetVectorId(daddr, dest_vectorid);
	    daddr++;
	}

    }
}



// ------------------------------------------------------------------------------
// Translate the source vector at the specified offset into the required destination
// vector. The return value is the status. Status of 0 is good, non-zero is an error.
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
TranslateSourceVector(UTLInstrPatVarSupport& dest_lv, 
		      int src_offset, 
		      int& dest_addr, 
		      int dest_microid,
		      std::vector<std::vector< short int> >& src_vec_data,
		      int dest_vecid)

{
    // for incremental, this needs to deal with dest_microid not being there.

    bool status = true;
    if (dest_microid != -1) // desc_microid will be -1 for a partial translation
        status = PatternWorkSpace->SetMicroInstrId(dest_addr, dest_microid);

    int daddr = dest_addr;

    std::vector<int>::iterator pin_it;
    for (pin_it = DestPinList.begin(); pin_it != DestPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
	int cellid = 0;
	daddr = dest_addr;
	for (int dr_index = 0; dr_index < DataRatio; dr_index++) {
	    cellid = src_vec_data[pin_pgid][src_offset + dr_index];
	    status = PatternWorkSpace->SetCellId(daddr, pin_pgid, cellid);
	    if (pin_it == DestPinList.begin())
		// write the vectorid only once per dest vector
		status = PatternWorkSpace->SetVectorId(daddr, dest_vecid);
	    daddr++;
	}
    }
    return 0;
}


// ------------------------------------------------------------------------------
// Read the source patterns block data for the specified block. Returns
// the block size
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
GetVecBlockData(int block, 
		int data_ratio,
		std::vector<std::vector< short int> >& vec_data)
{

    int block_size = 0;
    std::vector<int>::iterator pin_it;
    for (pin_it = DestPinList.begin(); pin_it != DestPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
	short int* buffer = &vec_data[pin_pgid][0];
	int buffer_size = vec_data[pin_pgid].size();
	int vblock_size =  SourcePat.GetVectorData(block, UTL_NormalBlk, pin_pgid, buffer, buffer_size, false, true);
	if (vblock_size < 0) return -1;
	if (block_size == 0)
	    block_size = vblock_size;
	else if (vblock_size != block_size)
	    return -1;
    }
    return block_size;
}

// ------------------------------------------------------------------------------
// Translate the data created from the XS_SplitPatMicroInsts class into the
// destination pattern.
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
TranslatePattern(UTLInstrPatVarSupport& dest_lv, 
		 std::vector<int>& micro_ids,
		 std::vector<int>& src_offsets)
{
    UTLDigitalSlice slice(0, DataRatio);
    UTLInstrVarCacheObj enableInsrVarCache(&dest_lv);

    int status = UTL_PatternTranslationOK;
    UTLPatternType pattype = dest_lv.GetPatternType();
    DataRatio = pattype.GetDataRatio();
    int contentType = pattype.GetPatternContent(); // XS_CPM_PAT or XS_DPM_PAT
    int dest_block_size = UTLPatternSupport::GetVectorBlockSize();
    int max_block_size = UTLPatternSupport::GetVectorBlockSize() * DataRatio;

    if (DataRatio > 2) { 
	Generic_ToSplitXn::SetErrorInfo(0, NULL, XSTransErrorUnsupportedDataRatio);
	return UTL_PatternTranslationError;
    }

    XS_PatternLV* xs_dest_lv = XS_PatternLVManager::Instance()->GetPatternLV(dest_lv.GetID());
    if (xs_dest_lv == NULL) return UTL_PatternTranslationError;

    //
    // Check for incremental translation
    UTL_TranslationType type = dest_lv.GetTranslationType();
    int incremental_dest_start = -1;
    std::vector<int> incremental_src_offsets;

#if !defined(STAND_ALONE)
    int incremental_dest_end = -1;
    if (type != LV_CompleteTranslation) 
    {
        // Map the source vector address to the destLV vector address(es), also make sure that the
        // destLV address is for this pattern.
        int translationVec = dest_lv.GetTranslationVec();
        if (xs_dest_lv->GetGenericDestAddress(translationVec, incremental_dest_start, incremental_dest_end) != contentType)
            return UTL_PatternTranslationOK;        // translationVec is in the other pattern
 
        incremental_dest_start *= DataRatio;
        incremental_dest_end *= DataRatio;
        // one src vector may resolve to multiple destLV vectors. When that happens, we push the same
        // source vector address into the src_offsets vector multiple times. The same source vector will
        // be translated into multiple destination addresses and it magically works out.
        for (int ii = incremental_dest_start; ii <= incremental_dest_end; ii++)
            incremental_src_offsets.push_back(translationVec);
    }
#endif

    // resize the vec_data arrays  (pins, pin data is stored with the pgid as the index)
    std::vector<std::vector< short int> > src_vec_data;
    if (LargestPgid >= src_vec_data.size())
	src_vec_data.resize(LargestPgid+1);
    
    // resize the pin block sizes for all the pins used the dest patternlv
    std::vector<int>::iterator pin_it;
    for (pin_it = DestPinList.begin(); pin_it != DestPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
	if (max_block_size >= src_vec_data[pin_pgid].size())
	    src_vec_data[pin_pgid].resize(max_block_size+1);
    }

    PatternWorkSpace = xs_dest_lv->GetWSPtr();
    if ((PatternWorkSpace != NULL) && (type == LV_CompleteTranslation)) {
        xs_dest_lv->CloseSession();
        PatternWorkSpace = NULL;
    }
    if (PatternWorkSpace == NULL) {
	    // Open session in random access mode for partial translation
        xs_dest_lv->OpenSession((type != LV_CompleteTranslation) ? XSPatWS::XS_WS_RND : XSPatWS::XS_WS_SEQ);
        PatternWorkSpace = xs_dest_lv->GetWSPtr();
    }
    if (PatternWorkSpace == NULL) return UTL_PatternTranslationError;


    std::vector<int> src_vectorids;
    src_vectorids.resize(UTLPatternSupport::GetVectorBlockSize());

    // do the translation, loop through the vectors in the dest pattern and
    // get the source vector data, then translate it into the required destintation
    // pattern data and write to the dest workspace.

    // Currently the dest_addr and inst_index are the same because this is one vector per instruction.
    // When evXn is implemented there could be 2/4/or 8 vectors per instruction.  Thus the src_offsets
    // and micro_ids will contain less entries that the translated pattern (each src micro location
    // will be exmpanded into multiple dest vector.
    int dest_addr  = (type != LV_CompleteTranslation) ? incremental_dest_start : 0;
    int inst_index = 0;

    int current_vector_data_block = -1;
    int vector_data_block_start = -1;
    int current_vector_id_block = -1;
    int vector_id_block_start = -1;
    int bg_vectorid = -1;
    std::vector<int>::iterator  vec_it;
    std::vector<int>::iterator begin_it = (type != LV_CompleteTranslation) ? incremental_src_offsets.begin() : src_offsets.begin();
    std::vector<int>::iterator end_it = (type != LV_CompleteTranslation) ? incremental_src_offsets.end() : src_offsets.end();
    
    for (vec_it = begin_it; vec_it != end_it && status == UTL_PatternTranslationOK; vec_it++, inst_index++) {
	int src_vec = (*vec_it & ~EV_CPM_CALL_DPM_FLAG);
        // in data ratio > 1 patterns, the vector ids may be coming from a different block
        // than the vector data, so track them separately.
        int vector_data_block = (DataRatio == 1) ? SrcAddrToSrcBlock[src_vec] : SrcAddrToSrcDataRatioBlock[src_vec];
        int vector_id_block = SrcAddrToSrcBlock[src_vec];
        if (vector_data_block >= 0 && vector_data_block != current_vector_data_block)
        {
            int vec_block_size = GetVecBlockData(vector_data_block, DataRatio, src_vec_data);
            if (vec_block_size <=0) {
                status = UTL_PatternTranslationError;
                break;
            }
            vector_data_block_start = (DataRatio > 1) ? 
                SourcePat.GetDigitalSliceBlockStartOffset(slice, vector_data_block) : 
                SourcePat.GetBlockStartOffset(vector_data_block);
            current_vector_data_block = vector_data_block;
        }

        if (vector_id_block >= 0 && vector_id_block != current_vector_id_block)
        {
            // read the source data from the new block
            src_vectorids = SourcePat.GetVectorIds(vector_id_block, true);
            if (src_vectorids.empty()) {
                status = UTL_PatternTranslationError;
                break;
            }
            vector_id_block_start = SourcePat.GetBlockStartOffset(vector_id_block);
            current_vector_id_block = vector_id_block;
        }

        int vector_data_offset = src_vec * DataRatio - vector_data_block_start;
        int vector_id_offset = src_vec - vector_id_block_start;
	int dest_microid = (type != LV_CompleteTranslation) ? -1 : micro_ids[inst_index];
        int dest_vectorid = src_vectorids[vector_id_offset];

        if ((contentType == XS_CPM_PAT) && ((*vec_it & EV_CPM_CALL_DPM_FLAG) == 0)) {
		// On CPM patterns we want to look for the CPM background vector (CPM calling DPM) and capture the vector id
		// from the first vector of the DPM block since the XRef lookup will identify that vector for this CPM location.
            std::vector<int>::iterator next_it = vec_it;
            ++next_it;
            if ((next_it != end_it) && ((*(next_it) & EV_CPM_CALL_DPM_FLAG) == EV_CPM_CALL_DPM_FLAG)) {	// next vector contains the return from DPM
                int bg_src_vec = src_vec + 1;			// we want first vector of the DPM block
                int vector_id_block = (bg_src_vec < SrcAddrToSrcBlock.size()) ? SrcAddrToSrcBlock[bg_src_vec] : current_vector_id_block;
                if (vector_id_block >= 0 && vector_id_block != current_vector_id_block) {
                    src_vectorids = SourcePat.GetVectorIds(vector_id_block, true);
                    if (src_vectorids.empty()) {
                        status = UTL_PatternTranslationError;
                        break;
                    }
                    vector_id_block_start = SourcePat.GetBlockStartOffset(vector_id_block);
                    current_vector_id_block = vector_id_block;
                }
                if ((bg_src_vec - vector_id_block_start) < src_vectorids.size())
                    bg_vectorid = src_vectorids[bg_src_vec - vector_id_block_start];
            }
        }

	if ((*vec_it & EV_CPM_CALL_DPM_FLAG) == EV_CPM_CALL_DPM_FLAG) {
	    AddCpmCallingDpmVec(dest_lv, dest_addr, dest_microid, bg_vectorid >= 0 ? bg_vectorid : dest_vectorid);
	}
	else
	    status |=  TranslateSourceVector(dest_lv, vector_data_offset, dest_addr, dest_microid, src_vec_data, dest_vectorid);

        dest_addr += DataRatio;

        if (status == UTL_PatternTranslationOK && ((dest_addr % dest_block_size) == 0) || type == LV_PatternVecData) {
	    PatternWorkSpace->WriteBlockData((type == LV_CompleteTranslation)); // false on incremental
            if (type == LV_CompleteTranslation)
                PatternWorkSpace->AddBlock(); // don't do on incremental
	}
    }

    if (status != UTL_PatternTranslationOK)  
	return UTL_PatternTranslationError;

#if !defined(STAND_ALONE)
    // Update loader status
    switch (type)
    {
    case LV_PatternVecData: xs_dest_lv->SetLoaderStatus(XS_StaleVectors); break;
    case LV_WFTidChange:    xs_dest_lv->SetLoaderStatus((XS_StaleVectors | XS_StaleWFRefs)); break;
    default:                
	xs_dest_lv->ResetLoaderStatus(XS_PatternLoaded);
	xs_dest_lv->SetLoaderStatus(XS_InitialLoad | XS_PatternStale);
	break;
    }
#endif
    // SKIP THE REST FOR INCREMENTAL
    if (type != LV_CompleteTranslation || SplitData == NULL)
        return UTL_PatternTranslationOK;

    bool statusa = dest_lv.AllocTSData((int)XS_PATTERN_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
    if (statusa == false) return UTL_PatternTranslationError;

    statusa = dest_lv.SetTSData((int)XS_PATTERN_SIZE, &dest_addr, sizeof(int));
    if (statusa  == false) return UTL_PatternTranslationError;
    xs_dest_lv->AddSectionUsed(XS_PATTERN_SIZE);


    if (pattype.GetPatternContent() == XS_CPM_PAT) {
	// write the micro-instruction table to the file.
	XS_MicroInstTable* micro_table = XS_MicroInstDataManager::Instance()->GetMicroInstTable(SourcePat.GetID());
	vector<int> micro_table_data;
	micro_table->Serialize(micro_table_data);
	int* micro_data = &micro_table_data[0];
	int num_bytes = micro_table_data.size() * sizeof(int);
	bool statusb = dest_lv.AllocTSData((int)XS_MICRO_TABLE_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (statusb == false) return UTL_PatternTranslationError;
	 
	statusb = dest_lv.SetTSData((int)XS_MICRO_TABLE_DATA_SIZE, &num_bytes, sizeof(int));
	if (statusb  == false) return UTL_PatternTranslationError;
        if (micro_table->GetNumMicroInstrs() > 0)
            xs_dest_lv->AddSectionUsed(XS_MICRO_TABLE_DATA_SIZE);

	if (num_bytes > 0) {
	    statusb = dest_lv.AllocTSData((int)XS_MICRO_TABLE_DATA, num_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	    if (statusb  == false) return UTL_PatternTranslationError;
	    
	    statusb = dest_lv.SetTSData((int)XS_MICRO_TABLE_DATA, micro_data, num_bytes);
	    if (statusb  == false) return UTL_PatternTranslationError;

            if (micro_table->GetNumMicroInstrs() > 0)
                xs_dest_lv->AddSectionUsed(XS_MICRO_TABLE_DATA);

	    micro_table->Clear();
	}

	XS_TSLabelTable& cpm_labels = SplitData->GetCpmLabels();
	vector<int> label_table_data;
	cpm_labels.Serialize(label_table_data);

	int* label_data = &label_table_data[0];
	num_bytes = label_table_data.size() * sizeof(int);
	bool statusc = dest_lv.AllocTSData((int)XS_LABEL_TABLE_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (statusc == false) return UTL_PatternTranslationError;
	 
	statusb = dest_lv.SetTSData((int)XS_LABEL_TABLE_DATA_SIZE, &num_bytes, sizeof(int));
	if (statusb  == false) return UTL_PatternTranslationError;
        if (cpm_labels.GetNumLabels() > 0)
            xs_dest_lv->AddSectionUsed(XS_LABEL_TABLE_DATA_SIZE);

	if (num_bytes > 0) {
	    statusb = dest_lv.AllocTSData((int)XS_LABEL_TABLE_DATA, num_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	    if (statusb  == false) return UTL_PatternTranslationError;
	    
	    statusb = dest_lv.SetTSData((int)XS_LABEL_TABLE_DATA, label_data, num_bytes);
	    if (statusb  == false) return UTL_PatternTranslationError;
            if (cpm_labels.GetNumLabels() > 0)
                xs_dest_lv->AddSectionUsed(XS_LABEL_TABLE_DATA);

	    cpm_labels.Clear();
	}

	XS_TSMicroRefTable& micro_refs = SplitData->GetMicroInstRefs();
	vector<int> micro_refs_data;
	micro_refs.Serialize(micro_refs_data);

	int* microrefs_data = &micro_refs_data[0];
	num_bytes = micro_refs_data.size() * sizeof(int);
	bool statusd = dest_lv.AllocTSData((int)XS_MICRO_INST_REF_TABLE_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (statusc == false) return UTL_PatternTranslationError;
	 
	statusd = dest_lv.SetTSData((int)XS_MICRO_INST_REF_TABLE_DATA_SIZE, &num_bytes, sizeof(int));
	if (statusd  == false) return UTL_PatternTranslationError;
        if (micro_refs.GetNumReferences() > 0)
            xs_dest_lv->AddSectionUsed(XS_MICRO_INST_REF_TABLE_DATA_SIZE);

	if (num_bytes > 0) {
	    statusd = dest_lv.AllocTSData((int)XS_MICRO_INST_REF_TABLE_DATA, num_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	    if (statusd  == false) return UTL_PatternTranslationError;
	    
	    statusd = dest_lv.SetTSData((int)XS_MICRO_INST_REF_TABLE_DATA, microrefs_data, num_bytes);
	    if (statusd  == false) return UTL_PatternTranslationError;
            if (micro_refs.GetNumReferences() > 0)
                xs_dest_lv->AddSectionUsed(XS_MICRO_INST_REF_TABLE_DATA);

	    micro_refs.Clear();
	}


    }
    else {
	
	unsigned int dpm_count = SplitData->GetDPMPatternCount();
	
	bool statusa = dest_lv.AllocTSData((int)XS_DPM_PATTERN_COUNT, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (statusa == false) return UTL_PatternTranslationError;
	
	statusa = dest_lv.SetTSData((int)XS_DPM_PATTERN_COUNT, &dpm_count, sizeof(int));
	if (statusa  == false) return UTL_PatternTranslationError;
        xs_dest_lv->AddSectionUsed(XS_DPM_PATTERN_COUNT);


	XS_TSLabelTable& dpm_labels = SplitData->GetDpmLabels();
	vector<int> label_table_data;
	dpm_labels.Serialize(label_table_data);

	int* label_data = &label_table_data[0];
	int num_bytes = label_table_data.size() * sizeof(int);
	bool statusc = dest_lv.AllocTSData((int)XS_LABEL_TABLE_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (statusc == false) return UTL_PatternTranslationError;
	 
	statusc = dest_lv.SetTSData((int)XS_LABEL_TABLE_DATA_SIZE, &num_bytes, sizeof(int));
	if (statusc  == false) return UTL_PatternTranslationError;
        if (dpm_labels.GetNumLabels() > 0)
            xs_dest_lv->AddSectionUsed(XS_LABEL_TABLE_DATA_SIZE);

	if (num_bytes > 0) {
	    statusc = dest_lv.AllocTSData((int)XS_LABEL_TABLE_DATA, num_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	    if (statusc  == false) return UTL_PatternTranslationError;
	    
	    statusc = dest_lv.SetTSData((int)XS_LABEL_TABLE_DATA, label_data, num_bytes);
	    if (statusc  == false) return UTL_PatternTranslationError;
            if (dpm_labels.GetNumLabels() > 0)
                xs_dest_lv->AddSectionUsed(XS_LABEL_TABLE_DATA);
        
	    dpm_labels.Clear();
	}

    }

    // write the XRef Data
    IntVector XrefData;
    SplitData->SerializeXref(XrefData);
    int* xref_data = &XrefData[0];
    int num_bytes = XrefData.size() * sizeof(int);
    int statusb = dest_lv.AllocTSData((int)XS_XREF_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
    if (statusb == false) return UTL_PatternTranslationError;

    statusb = dest_lv.SetTSData((int)XS_XREF_DATA_SIZE, &num_bytes, sizeof(int));
    if (statusb  == false) return UTL_PatternTranslationError;
    if (SplitData->GetNumXrefElements() > 0)
        xs_dest_lv->AddSectionUsed(XS_XREF_DATA_SIZE);

    if (num_bytes > 0) {
	statusb = dest_lv.AllocTSData((int)XS_XREF_DATA, num_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	if (statusb  == false) return UTL_PatternTranslationError;
	    
	statusb = dest_lv.SetTSData((int)XS_XREF_DATA, xref_data, num_bytes);
	if (statusb  == false) return UTL_PatternTranslationError;
        if (SplitData->GetNumXrefElements() > 0)
            xs_dest_lv->AddSectionUsed(XS_XREF_DATA);
    }
    



    if (status == UTL_PatternTranslationOK) {
	bool tstatus = xs_dest_lv->CloseSession();
	if (tstatus == false)
	    status = UTL_PatternTranslationError;
        else
            xs_dest_lv -> RemapPattern();
    }
    else
	// workspace is normally destructed in CloseInstrVarFile
	delete PatternWorkSpace;
    
    PatternWorkSpace = NULL;
    return status;
}

//
// These types of incremental changes are not eligible for a partial
// translation.
bool Generic_ToSplitXn::XS_RequiresCompleteTranslation(UTL_TranslationType type)
{
    return (
            type == LV_CompleteTranslation ||
            type == LV_MicroInstrRpt ||
            type == LV_MicroInstrOther ||
//            type == LV_PatternVecData ||
            type == LV_LabelDelete ||
            type == LV_LabelAdd ||
//            type == LV_WFTidChange ||
            type == LV_InsertVector ||
            type == LV_DeleteVector ||
            type == LV_ShiftPinData ||
            type == LV_DspRefChange
//            type == LV_NoTranslation
            ); 
}

// ------------------------------------------------------------------------------
// This method performs a complete translation of the source Generic
// UTLPatternLV into Cpm/Dpm patternLVs.
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
Translate()

{
    UTLSrcPatVarCacheObj enableSrcVarCache(&SourcePat);

    int status =  UTL_PatternTranslationOK;
    std::vector<int> cpm_micro_ids;
    std::vector<int> cpm_src_offsets;
    std::vector<int> dpm_micro_ids;
    std::vector<int> dpm_src_offsets;
    EVP_GenericDestPatType DestPatType;
    if (SplitData)
    {
        cpm_micro_ids = SplitData->GetCpmMicroIds();
        cpm_src_offsets = SplitData->GetCpmSrcOffsets();
        dpm_micro_ids = SplitData->GetDpmMicroIds();
        dpm_src_offsets = SplitData->GetDpmSrcOffsets();
        DestPatType = SplitData->GetDestPatType();
    }
    UTL_TranslationType type = SourcePat.GetTranslationType();
    if (GenericPatCpmIndex >= 0)
        type = DestLVs[GenericPatCpmIndex].GetTranslationType();
    else if (GenericPatDpmIndex >= 0)
        type = DestLVs[GenericPatDpmIndex].GetTranslationType();

#if !defined(STAND_ALONE)
    //
    // If this is an iterative change that requires a complete retranslation, do nothing.
    // Set flags that will force a complete retranslation later on. This prevents multiple
    // iterative changes from causing multiple complete retranslations.
    if (type != LV_CompleteTranslation && XS_RequiresCompleteTranslation(type))
    {
        if (GenericPatCpmIndex >= 0)
            DestLVs[GenericPatCpmIndex].ForceRetranslation();
        if (GenericPatDpmIndex >= 0)
            DestLVs[GenericPatDpmIndex].ForceRetranslation();
        return (UTL_PatternTranslationRequired);
    }
    else if (type == LV_NoTranslation) {
      // nothing to do for this digital type
      return UTL_PatternTranslationOK;
    }

#endif // !defined(STAND_ALONE)

    // Need to get rid of unused patternlv before translation so that when we write out a block
    // in the middle of translation we get the correct instance (pertains to block flushing and
    // call to InitPatternFlexFile where we do the flex file write). A DPM only patternlv needs
    // to be instance 0 when we flush it to disk in the middle of translation.
//    if (type == LV_CompleteTranslation)
    {
        UTLInstrPatVarSupport invalid_lv;
        if (DestPatType == EVP_GenericDPMOnly)
        {
            // cpm pattern is not going to be used
            if (GenericPatCpmIndex != -1)   // check to see if the empty dest lv was created
            {
                // Did a partial translation on the CPM cause a transition from CPM/DPM to DPM only?  If
                // so then flag it before we remove the CPM pattern.
                UTLInstrPatVarSupport cpmPatLV = DestLVs[GenericPatCpmIndex];
                cpmPatLV.SetPatternNotUsed();
                DestLVs[GenericPatCpmIndex] = invalid_lv;
                GenericPatCpmIndex = -1;
            }
        }
        else if (DestPatType == EVP_GenericCPMOnly || DestPatType == EVP_GenericCPMOnlyWithKA)
        {
            // dpm pattern is not going to be used
            if (GenericPatDpmIndex != -1)
            {
                // Did a partial translation on the DPM cause a transition from CPM/DPM to CPM only?  If
                // so then flag it before we remove the CPM pattern.
                UTLInstrPatVarSupport dpmPatLV = DestLVs[GenericPatDpmIndex];
                dpmPatLV.SetPatternNotUsed();
                DestLVs[GenericPatDpmIndex] = invalid_lv;
                GenericPatDpmIndex = -1;
            }
        }

    }
    // create source_addr to source block lookup.
    if (type == LV_CompleteTranslation || SrcAddrToSrcBlock.size() == 0)
    {
        int num_vecs = SourcePat.GetPatternSize();
        SrcAddrToSrcBlock.resize(num_vecs);
        int num_blocks = SourcePat.GetNumBlocks();
        int source_addr = 0;
        for (int block = 0; block < num_blocks; block++)
        {
            int block_size = SourcePat.GetBlockSize(block);
            for (int offset = 0; offset < block_size; offset++)
                SrcAddrToSrcBlock[source_addr++] = block;
        }
    }

    if (type == LV_CompleteTranslation || SrcAddrToSrcDataRatioBlock.size() == 0)
    {
        if (DataRatio > 1)
        {
            // creat source_addr to data ratio block lookup.
            int num_vecs = SourcePat.GetPatternSize();
            SrcAddrToSrcDataRatioBlock.resize(num_vecs * DataRatio);
            UTLDigitalSlice slice(1, DataRatio);
            int num_blocks = SourcePat.GetNumDigitalSliceBlocks(slice);
            int source_addr = 0;
            for (int block = 0; block < num_blocks; block++)
            {
                int block_size = SourcePat.GetDigitalSliceBlockSize(slice, block);
                for (int offset = 0; offset < block_size; offset += DataRatio)
                    SrcAddrToSrcDataRatioBlock[source_addr++] = block;
            }
        }
    }

    // Translate the CPM pattern
    int num_cpm_vecs = cpm_src_offsets.size();
    bool created_pin_list = false;
    if (num_cpm_vecs > 0)
    {
        if (GenericPatCpmIndex < 0)
        {
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "PatternTranslate internal error: cpm vectors found but there was no CPM PatternLV");
            return UTL_PatternTranslationError;
        }

        DestPinList = DestLVs[GenericPatCpmIndex].GetPinList();
        LargestPgid = *std::max_element(DestPinList.begin(), DestPinList.end());
        status = TranslatePattern(DestLVs[GenericPatCpmIndex], cpm_micro_ids, cpm_src_offsets);
        if (status != UTL_PatternTranslationOK) {
            // CPM translation failed
            UTLInstrPatVarSupport invalid_lv;
            UTLInstrPatVarSupport cpmPatLV = DestLVs[GenericPatCpmIndex];
            cpmPatLV.SetPatternNotUsed();
            DestLVs[GenericPatCpmIndex] = invalid_lv;
            GenericPatCpmIndex = -1;
            
            // skipping DPM translation
            UTLInstrPatVarSupport dpmPatLV = DestLVs[GenericPatDpmIndex];
            dpmPatLV.SetPatternNotUsed();
            DestLVs[GenericPatDpmIndex] = invalid_lv;
            GenericPatDpmIndex = -1;

            return (UTL_PatternTranslationError);
        }
    }

    // Translate the DPM pattern
    int num_dpm_vecs = dpm_src_offsets.size();
    if (num_dpm_vecs > 0)
    {
        if (GenericPatDpmIndex < 0)
        {
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "PatternTranslate internal error: dpm vectors found but there was no DPM PatternLV");
            return UTL_PatternTranslationError;
        }
        if (created_pin_list == false)
        {
            DestPinList = DestLVs[GenericPatDpmIndex].GetPinList();
            LargestPgid = *std::max_element(DestPinList.begin(), DestPinList.end());
        }
        status = TranslatePattern(DestLVs[GenericPatDpmIndex], dpm_micro_ids, dpm_src_offsets);
        if (status != UTL_PatternTranslationOK) {
            // DPM translation failed
            UTLInstrPatVarSupport invalid_lv;
            UTLInstrPatVarSupport dpmPatLV = DestLVs[GenericPatDpmIndex];
            dpmPatLV.SetPatternNotUsed();
            DestLVs[GenericPatDpmIndex] = invalid_lv;
            GenericPatDpmIndex = -1;

            return (UTL_PatternTranslationError);
        }

        // check for errors if the pattern is a KAP pattern.
        if (SourcePat.GetPatternType().GetPatternContent() == UTL_KAP_PAT)
        {
            // check for the maximum number of KAP vectors
            if (num_dpm_vecs > MAX_KAP_VECTORS)
            {
                Generic_ToSplitXn::SetErrorInfo(0, NULL, XSTransErrorExceeededKapVectors);
                status = UTL_PatternTranslationError;
            }
            // check for maximum wftrefs

            // check for label
            if (SourcePat.ContainsNonRptInstructions() || SourcePat.ContainsLabels())
            {
                Generic_ToSplitXn::SetErrorInfo(0, NULL, XSTransErrorAddLabelInKAP);
                status = UTL_PatternTranslationError;
            }
        }
        // check for errors if the pattern is a scan pattern.
        if (SourcePat.GetPatternType().GetPatternContent() == UTL_SCAN_PAT)
        {
            // check for label (checked at the generic level?)
            if (SourcePat.ContainsNonRptInstructions() || SourcePat.ContainsLabels())
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "FX Translation, Scan patterns cannot have labels or non-RPT microinstructions.");
                status = UTL_PatternTranslationError;
            }
            // check for data ratio 2 (checked at the generic level?)
            if (DataRatio > 1)
            {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "FX Translation, Scan patterns support only data ratio 1.");
                status = UTL_PatternTranslationError;
            }
        }
    }

    return (status);
}

  
#if !defined(STAND_ALONE)
// ------------------------------------------------------------------------------
// Do a partial translation for the specified vector
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
Translate(UTL_TranslationType type, int loc)
    
{
    return 0;
}
  
#endif

// ------------------------------------------------------------------------------90
// Translates a user vector (source vector) at compile time.
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
TranslateUserVector (short* vector_data, 
		     int num_pins,
		     const char* micro_instr, 
		     int& vector_id)
    
{
    return 0;
}
    
// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------
int Generic_ToSplitXn::
AddTranslatedLabel(int source_offset, const char* label_name)
    
{
    return 0;
}
  
   

// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// ------------------------------------------------------------------------------
void Generic_ToSplitXn::
ParallelTranslationCompete()
    
{
#if defined(STAND_ALONE)

    if (SplitData != NULL) {
	std::vector<int>& cpm_offsets =  SplitData->GetCpmSrcOffsets();
	std::vector<int>& dpm_offsets = SplitData->GetDpmSrcOffsets();
	int num_cpm_vecs = cpm_offsets.size();
	int num_dpm_vecs = dpm_offsets.size();
	
        if (num_cpm_vecs > 0 && GenericPatCpmIndex != -1)
        {
            UTLInstrPatVarSupport utl_pat1 = DestLVs[GenericPatCpmIndex];
            if (utl_pat1.Valid())
            {
                UTLPatternType pattype = utl_pat1.GetPatternType();
                int data_ratio = pattype.GetDataRatio();
		int content = pattype.GetPatternContent();
		if (content != UTL_KAP_PAT && content != UTL_LOGIC_PAT && content != UTL_SCAN_PAT && content != UTL_USEQ_PAT)
		    // content is CPM content
		    printf("        PatternType = FX CPM Pattern, DataRatio = %d, NumVecs = %d\n",  data_ratio, num_cpm_vecs);
		else
		    printf("        PatternType = FX %s Pattern, DataRatio = %d, NumVecs = %d\n",  EV_NS(pattype.GetName()), data_ratio, num_cpm_vecs);
		    
                XS_PatternLVManager::Instance()->DeletePatternLV(utl_pat1.GetID());
            }
        }
	if (num_dpm_vecs > 0 && GenericPatDpmIndex != -1) {
            UTLInstrPatVarSupport utl_pat1 = DestLVs[GenericPatDpmIndex];
            if (utl_pat1.Valid())
            {
                UTLPatternType pattype = utl_pat1.GetPatternType();
                int data_ratio = pattype.GetDataRatio();
		int content = pattype.GetPatternContent();
		if (content != UTL_KAP_PAT && content != UTL_LOGIC_PAT && content != UTL_SCAN_PAT && content != UTL_USEQ_PAT)
		    // content is DPM content
		    printf("        PatternType = FX DPM Pattern, DataRatio = %d, NumVecs = %d\n", data_ratio, num_dpm_vecs);
		else
		    printf("        PatternType = FX %s Pattern, DataRatio = %d, NumVecs = %d\n",  EV_NS(pattype.GetName()), data_ratio, num_dpm_vecs);
                XS_PatternLVManager::Instance()->DeletePatternLV(utl_pat1.GetID());
            }
	}
    }    
#endif // defined(STAND_ALONE)
	    
}





