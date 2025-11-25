
// ***************************************************************************** 
// DMD_Translator.cpp
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "DMD_Translator.h"
#include "CSCDPIN96PVB.h" //from $DMD/include/services/

#include <vector>
#include <algorithm>    // std::sort

#define MAX_LOOP_SIZE    2147483647UL
#define MAX_SIZE         2147483647UL
#define MAX_MATCH_COUNT  65535UL

enum {
   ERR_NONE,
   ERR_COND,
   ERR_SET_RESET_FLAG,
   ERR_DSP_SEND,
   ERR_DSP_SEND_CYCLE,
   ERR_CAPTURE,
   ERR_DSP_INIT,
   ERR_LOOP_NEST,
   ERR_MISSING_INIT,
   ERR_UNSUPPORTED_INST,
   ERR_OVERLAPPING_LOOPS,
   ERR_LOOP_COUNT,
   ERR_CLOOP_COUNT,
   ERR_MATCH_COUNT,
   ERR_REPEAT,
   ERR_PREVIOUS_LOOPEND,
   ERR_PREVIOUS_COND_JUMP,
   ERR_PREVIOUS_JUMP,
   ERR_LOOPA_DUPLICATE,
   ERR_LOOPB_DUPLICATE,
   ERR_LOOPA_VECTOR_COUNT,
   ERR_LOOPB_VECTOR_COUNT,
   ERR_END_LOOPA,
   ERR_END_LOOPB,
   ERR_FLOG_CAPTURE,
   ERR_FLOG_DSP_SEND,
   ERR_FIRST_VECTOR,
   ERR_PREVIOUS_LOOPCPU,
   ERR_END_LOOP_CPU,
   ERR_END_LOOP_CPU_VECTOR_COUNT,
   ERR_NO_BEGIN_LOOP_CPU,
   ERR_PREVIOUS_MATCHVECTOR,
   ERR_POST_MATCHVECTOR,
   ERR_POST_REPEAT_CPU,
   ERR_MATCHVECTOR_FIRSTORLAST,
   ERR_PREVIOUS_EVAL,
   ERR_JUMP_IN_LOOP,
   ERR_CAPTURE_REFS,
   ERR_FIRST_VECTOR_LOOPCPU,
   ERR_MINIMUM_LOOP_VECTORS,
   ERR_NESTED_END_LOOP_SPACING,
   ERR_MICRO_TYPE1_CONFLICT,
   ERR_MICRO_TYPE2_CONFLICT,
   ERR_PREVIOUS_2_LOOPEND,
   ERR_PREVIOUS_NOT_EVAL,
   ERR_KAP_NOT_SUPPORTED,
   ERR_SYNCREF_ONLY,
   ERR_RPTCPU_PREV_STOP,
   ERR_INVALID_MTD_INSTR,
   WRN_MTD_CJMP,
   ERR_REGSEND_REF_NOT_SUPPORTED,
   ERR_ALIGN_REF_NOT_SUPPORTED,
   ERR_PREVIOUS_RPTCPU,
   ERR_INVALID_SELECT_VALUE,     //hnalband: SPR153687
   ERR_INVAILD_NEXT_SEND_USAGE,
   ERR_PREV_NOP,
   ERR_2PREV_NOP,
   ERR_3PREV_NOP,
   ERR_LABEL_ON_INST,
   ERR_END_LOOP_MISMATCH,
   ERR_EXCEED_MAX_NESTED_LOOP,
   ERR_DATIO_NOT_SUPPORTED,
   ERR_SCAN_NO_LABELS,

};


// ***************************************************************************************
//     DMD_TranslatorManager class
// ***************************************************************************************

DMD_TranslatorManager* DMD_TranslatorManager::m_instance = 0;    // static singleton pointer

DMD_TranslatorManager::DMD_TranslatorManager()
{
}

DMD_TranslatorManager::~DMD_TranslatorManager()
{
    for (std::vector<DMD_Translator*>::iterator iter(m_translateArray.begin()); iter != m_translateArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_translateArray.clear();
}



// ***************************************************************************************
//     DMD_Translator class
// ***************************************************************************************

DMD_Translator::DMD_Translator(unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV) : 
    UTLBaseTranslator(tId),
    m_tId(tId), 
    _destLV(dest_LV), 
    _srcLV(source_LV),
    _dest_dmdlv(NULL),
    _destAddr(0),
    numErrors(0),
    numSourceVecs(0),
    numSlices(0),
    mtdType(D96_SingleTimeDomain),
    dataRatio(1),
    prevInstIsEval(false),
    lastCondInstr(CSCDPIN96PVB::UnCond),
    prevInstIsRptCpu(false),
    vectorHasLabel(false),
    containsDspSend(false),
    containsCapture(false),
    matchVectorResetNeeded(false),
    loopCPUstart(0),
    msg(),
    loopLevel(0),
    loopCount(0)
{
}

// For Manager when it can't find one - not used at the moment
DMD_Translator::DMD_Translator(unsigned int tId) : 
      UTLBaseTranslator(tId), m_tId(tId)
{
}



// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// ------------------------------------------------------------------------------
//virtual
//
int DMD_Translator::TranslateComplete()
{

    //std::cout <<"================================================\n"; 
    //std::cout <<"Calling translator" << std::endl;
    //std::cout <<"================================================\n"; 
    int status = 0;
    return status;
}


//                                                     (flag on | flag used)
#define FLAG_F1_MASK    0x00000003   //             0011    (0x1 | 0x2)
#define FLAG_F2_MASK    0x0000000C   //             1100    (0x4 | 0x8)
#define FLAG_F3_MASK    0x00000030   //           110000   (0x10 | 0x20)
#define FLAG_CPU_MASK   0x00000300   //       1100000000  (0x100 | 0x200)
#define FLAG_SEQF_MASK  0x00003000   //     110000000000 (0x1000 | 0x2000)#
#define FLAG_FRM_START 0x400
#define FLAG_MATCH 0x01 
#define FLAG_TCI   0x04
#define FLAG_IFAIL 0x08
#define FLAG_CPU   0x10
#define FLAG_F1    0x20
#define FLAG_F2    0x40
#define FLAG_F3    0x80
#define FLAG_SEQF  0x100
#define FLAG_CPU_BIT  4
#define FLAG_F1_BIT   5
#define FLAG_F2_BIT   6
#define FLAG_F3_BIT   7
#define FLAG_SEQF_BIT 8


// Set up translation for setting the flags.
// More than one flag can be set at a time so have to check them all.
// Diamond can't support flags on and off being set at the same time
// so we have to error for this situation.   
// Bit 0 is flag on/off.  Bit 1 is flag used or not used.
// Flag register bits:
//    8 7654 3210
//    1 1111 xxxx
// bit 8 is set for SEQF
// bit 7 is set for F3
// bit 6 is set for F2
// bit 5 is set for F1
// bit 4 is set for CPU
// bit 3 is set for IFAIL
// bit 2 is set for TCI
// bit 1 is set for Match
// bit 0 is set for FrmStart



// Flags for TC and FAIL are in flag bit field in bits 2 and 3.
// The TC/FAIL flags need to be Set when they are OFF.
// The TC/FAIL flags need to be Cleared or Reset when they are ON.
int DMD_Translator::
CheckType2Instrs(unsigned int &instr, unsigned int &operand)
{
    unsigned int temp_instr = 0;
    if ((instr & UTL_GENERIC_TYPE2_MASK) > 0 )  {
       if ((instr & UTL_GENERIC_TYPE1_MASK) > 0)  { // can't have type 1 and 2 together.
          return ERR_MICRO_TYPE1_CONFLICT;
       }
       // Check for Set/Reset combination which is illegal.
       else if ((instr == (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_DISABLED) ) 
		|| (instr == (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_ENABLED)) 
		|| (instr == (UTL_GENERIC_FAIL_SEQF | UTL_GENERIC_FAIL_ENABLED))
		|| (instr == (UTL_GENERIC_FAIL_SEQF | UTL_GENERIC_FAIL_DISABLED))
		|| (instr == (UTL_GENERIC_FAIL_SEQF | UTL_GENERIC_TEST_COUNT_ENABLE))
		) {
	   return ERR_MICRO_TYPE2_CONFLICT;
       }
        else {
	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE ) {
		// set instr to instructions that do a ClearFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED);
                operand |= FLAG_TCI;
            }
            else if ( (instr & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= FLAG_TCI;
            }
	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED ) {
		// set instr to instructions that do a ClearFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED);
                operand |= FLAG_IFAIL;
            }
            else if ( (instr & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= FLAG_IFAIL;
            }

	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= FLAG_MATCH;
            }
	    
            if ( temp_instr != 0 )
                instr  = temp_instr;
        }

    }
    return ERR_NONE;
}

int DMD_Translator::
TranslateFlags(unsigned int value, int& set_flag)
{
   int result = 0;
   int flag_on = 0;
   int flag_used = 0;
   int ret_value = 0;

   // Look at FLAG1
   // Look at each bit individually
   // Pick off bits 0,1
   result = FLAG_F1_MASK & value;
   flag_on = result & 0x1;
   flag_used = (result & 0x02) >> 1;
   if (flag_used) {
      ret_value |= FLAG_F1;  // program bit 5
      set_flag |= (flag_on) ? 0x1 : 0x2;
   }

   // Look at FLAG2
   // Pick off bits 2,3
   result = FLAG_F2_MASK & value;
   flag_on = (result & 0x4) >> 2;
   flag_used = (result & 0x8) >> 3;
   if (flag_used) {
      ret_value |= FLAG_F2;  // program bit 6
      set_flag |= (flag_on) ? 0x1 : 0x2;
   }

   // Look at FLAG3
   // Pick off bits 4,5
   result = FLAG_F3_MASK & value;
   flag_on = (result & 0x10) >> 4;
   flag_used = (result & 0x20) >> 5;
   if (flag_used) {
      ret_value |= FLAG_F3;  // program bit 7
      set_flag |= (flag_on) ? 0x1 : 0x2;
   }

   // Look at SEQF
   // Pick off bits 10,11
   result = FLAG_SEQF_MASK & value;
   flag_on = (result & 0x1000) >> 12;
   flag_used = (result & 0x2000) >> 13;
   if (flag_used) {
      ret_value |= FLAG_SEQF;  // program bit 8
      set_flag |= (flag_on) ? 0x1 : 0x2;
   }

   return ret_value ;
}

// Sets bit number to look in VMC_VGEN_STAT register
// for generic flag setting.
// Can only check the condition of one flag at a time
// so value will only contain one of these settings.
int DMD_Translator::
TranslateCondition(unsigned int value)
{
   int returnVal = 0;
   
   switch (value) {
   case UTL_COND_F1:
      returnVal = FLAG_F1_BIT;  // f1 is bit 5 in the register
   break;
   case UTL_COND_F2:
      returnVal = FLAG_F2_BIT;  // f2 is bit 6 in the register
   break;
   case UTL_COND_F3:
      returnVal = FLAG_F3_BIT;  // f3 is bit 7 in the register
   break;
   case UTL_COND_SEQF:
      returnVal = FLAG_SEQF_BIT;  // SEQF is bit 8 in the register
   break;
   default:
      returnVal = -1;
   break;
   }
   return returnVal;
}



void DMD_Translator::
InitTranslation()
{
    _dest_dmdlv = DMD_PatternLVManager::Instance()->GetPatternLVForTranslation(_destLV.GetID());
    if (_dest_dmdlv != NULL)
        _dest_dmdlv->InitTranslation();

}


void DMD_Translator::
AddUODXrefMainEntry(int source_addr, int entry_type, int num_vecs, int new_end, int table_index)
{
    if (_dest_dmdlv == NULL) return;
    _dest_dmdlv->AddMainXrefEntry (source_addr, entry_type, num_vecs, new_end, table_index);
}

static bool TwoPgidVectorsOverlap(const std::vector<int> &vec1, const std::vector<int> &vec2)
{
    std::set<int> set1(vec1.begin(), vec1.end());
    std::set<int> set2(vec2.begin(), vec2.end());

    int size1 = set1.size();
    int size2 = set2.size();

    set1.insert(set2.begin(), set2.end());

    return (set1.size() < (size1 + size2));
}

#if !defined(STAND_ALONE)
#endif // !defined(STAND_ALONE)

extern bool LtxUseExceptionsInUnitTest;

void DMD_Translator::
ReportError(int offset, int& errNum, std::string& msg) 
{
    static char errMsg[256];

    std::string fileName;
    int srcLineNumber =0;
    _srcLV.GetFileAndLine(offset, fileName, srcLineNumber);
    bool warning = ProcessError(errNum, srcLineNumber, errMsg, msg);
    if (warning) {
	UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
    }
    else {
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
#if !defined(STAND_ALONE)
        if (LtxSoftwareUnitTest && LtxUseExceptionsInUnitTest)
            throw LTXC::Exception::ResetExecution();
#endif // !defined(STAND_ALONE)
    }
    if (warning == false)
	numErrors++;
    errNum = 0;
}



bool InstMovesUp(unsigned int instr)
{
    bool movesUp = false;
    unsigned int type1 = (instr & UTL_GENERIC_TYPE1_MASK);
    switch(type1) {
    case UTL_GENERIC_COND:
    case UTL_GENERIC_JUMP:
    case UTL_GENERIC_COND_JUMP:
    case UTL_GENERIC_END_LOOPA:
    case UTL_GENERIC_END_LOOPB:
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
	movesUp = true;
	break;
    }

    return movesUp;
}


void DMD_Translator::
TranslateVecInstrData( int dataRatio,
		       DataRatioTransType transType,		       
		       std::vector<unsigned int>& prevInsts,
		       bool checkPrevNop,
		       std::vector<DMD_InstrDataRec>& VecinstrRecord,
		       bool containsDspCapture,
		       int & numExtraDestVecs,
		       DMD_InstrData& microInstr)
{
    static DMD_InstrDataRec instrRec;
    _destAddr += dataRatio;

    if (VecinstrRecord.size() == 0) return;

    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int condInstr = CSCDPIN96PVB::UnCond;
    unsigned int operand = 0;
    int errNum =0;

    int inst_index = 0;

    // add the pin reference instructions for this vector
    for (int iindex = 0; iindex < VecinstrRecord.size(); iindex++) {
	if ( containsDspCapture ) {
	    VecinstrRecord[iindex].SetDCStart(1);
	    VecinstrRecord[iindex].SetDCEnd(1);
	}
    }


    numExtraDestVecs = 0;
    if (dataRatio == 1) {
	
	if (VecinstrRecord.size() > 1) {
	    // need to change previous micro-instruction(s), this instructions moving up
	    int numinstBack = _sourceAddr - VecinstrRecord[0].GetVectorId();
	    numExtraDestVecs = VecinstrRecord.size() - numinstBack -1;
	    int vecRecIndex = 0;
	    for (; numinstBack > 0 && errNum == 0; numinstBack--) {
		
		if (checkPrevNop && (prevInsts[((_sourceAddr-numinstBack) % 10)] != UTL_GENERIC_NOP)) {
		    errNum = ERR_PREV_NOP + (numinstBack-1);
		}
		else {
		    
		    destInstr = VecinstrRecord[inst_index].GetMicroInstr();
		    operand = VecinstrRecord[inst_index].GetOperand();
		    condInstr = VecinstrRecord[inst_index].GetCondMicroInstr();
		    bool bStatus = microInstr.ChangeLastElement(destInstr, condInstr, operand, _sourceAddr-1, numinstBack);
		    if (checkPrevNop == true && bStatus == false)
			errNum = ERR_PREV_NOP + (numinstBack-1);
		    inst_index++;
		}
	    }
	    _destAddr += numExtraDestVecs;
	}
	
	// add the remaining records to the end of the list.
	for (; inst_index < VecinstrRecord.size(); inst_index++) {
	    // add the instruction to the microInstr objectl
	    microInstr.AddElement(VecinstrRecord[inst_index]);
	}
    }
    else {
	// translate the instruction into the specified data ratio

	int vecRecIndex = 0;
	int num_extra_vecs = dataRatio - VecinstrRecord.size();
	if (num_extra_vecs < 1) {
	    num_extra_vecs = 0;
	    int num_prev_vecs = VecinstrRecord.size() - dataRatio;
	    for (; num_prev_vecs > 0 && errNum == 0; num_prev_vecs--) {
		
		unsigned int prevSrcAddr = _sourceAddr-((num_prev_vecs-1)/dataRatio +1);
		if (checkPrevNop && (prevInsts[prevSrcAddr % 10] != UTL_GENERIC_NOP)) {
		    errNum = ERR_PREV_NOP;
		}
		else {
		    
		    destInstr = VecinstrRecord[vecRecIndex].GetMicroInstr();
		    operand = VecinstrRecord[vecRecIndex].GetOperand();
		    condInstr = VecinstrRecord[vecRecIndex].GetCondMicroInstr();
		    bool bStatus = microInstr.ChangeLastElement(destInstr, condInstr, operand, prevSrcAddr, num_prev_vecs);
		    if (bStatus == false)
			errNum = ERR_PREV_NOP;
		    vecRecIndex++;
		}
	    }
	    
	}

	if (transType != DataRatioRepeat) {
	    // create NopInstructons and apply Pin Refereces to it
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	    instrRec.SetVectorId(_sourceAddr);
	    if ( containsDspCapture ) {
		instrRec.SetDCStart(1);
		instrRec.SetDCEnd(1);
	    }
	}
	
	switch (transType) {
  	   case DataRatioRepeat:
	       for(int drIndex = 0; drIndex < dataRatio; drIndex++) {
		   microInstr.AddElement(VecinstrRecord[inst_index]);
	       }
	   break;
	   case DataRatioFirst:

	       // add  micro-instructions for this vectors instructions
	       for(; vecRecIndex < VecinstrRecord.size(); vecRecIndex++) {
		   microInstr.AddElement(VecinstrRecord[vecRecIndex]);
	       }
	       
	       // add nops for all remaining vecs for the dataRatio
	       for(int eindex = 0; eindex < num_extra_vecs; eindex++) {
		   microInstr.AddElement(instrRec);
	       }
	   break;

	   case DataRatioLast:

	       // add nops for begining of dataRatio vecs
	       for(int eindex = 0; eindex < num_extra_vecs; eindex++) {
		   microInstr.AddElement(instrRec);
	       }

	       // add  micro-instructions for this vectors instructions
	       for(; vecRecIndex < VecinstrRecord.size(); vecRecIndex++) {
		   microInstr.AddElement(VecinstrRecord[vecRecIndex]);
	       }
	       
	   break;
	}
    }

    if (errNum != 0) {
	ReportError(_sourceAddr, errNum, msg);
    }
}


void DMD_Translator::
ProcessBlockEnd(std::vector<DMD_InstrDataRec>& VecinstrRecord,
		DMD_InstrData& microInstr,
		int dataRatio,
		int numLookAheadVecs)

{
    // Because of instruction lookAheads we need to process the first n vectors of the 
    // next block before writing the block. This means the microInstr now has n extra entries
    // This method will remove the extra entries from microInstr, and copy them into the
    // VecinstrRecord parameter.
    
    VecinstrRecord.clear();
    int numToRemove = numLookAheadVecs*dataRatio;
    int microInstrIndex = microInstr.GetElemCount() - numToRemove;
    if (numToRemove >= 1) {
	// copy the last (extra elements) of the microInstr to the VecinstrRecord
	for (int lah_index = 0; lah_index < numToRemove; lah_index++) {
	    DMD_InstrDataRec& instRec = microInstr[microInstrIndex];
	    VecinstrRecord.push_back(instRec);
	    microInstrIndex++;
	}
    }

    for (int lah_index = 0; lah_index < numToRemove; lah_index++)
	// remove the extra elements for the lookAheadVecs
	microInstr.RemoveLastElement();
    
}

int DMD_Translator::
WriteDestBlock(int blockNumber, DMD_InstrData& microInstr) 
{

    if ( numErrors == 0 && microInstr.GetElemCount() > 0 ) {
	int bufSize = microInstr.GetBufSize();   //bytes, necessary to store this object.
	int bufIntSize  = (bufSize + sizeof(unsigned int) - 1) / sizeof(unsigned int);
	bool allocStatus = _destLV.AllocTSBlockData(blockNumber, DMD_BlockDataSize, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if ( allocStatus == false )
	    return UTL_PatternTranslationError;
	allocStatus = _destLV.AllocTSBlockData(blockNumber, DMD_BlockData, bufSize, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	if ( allocStatus == false )
	    return UTL_PatternTranslationError;
	
	std::vector<unsigned int> dataBuf;
	dataBuf.resize(bufIntSize+1);
	unsigned int* buf = &dataBuf[0];
	
	int ok = 0;
	*buf = bufIntSize +1;
	buf++;
	microInstr.Serialize(buf, 1); 

	bool writeStatus = _destLV.SetTSBlockData(blockNumber, DMD_BlockDataSize, &bufSize, sizeof(int));
	if ( writeStatus == false )
	    return UTL_PatternTranslationError;
        _dest_dmdlv->AddBlockSectionUsed(DMD_BlockDataSize);
	
	writeStatus = _destLV.SetTSBlockData(blockNumber, DMD_BlockData, buf, bufSize);
	if ( writeStatus == false )
	    return UTL_PatternTranslationError;
        _dest_dmdlv->AddBlockSectionUsed(DMD_BlockData);
    }
    
    return 0;
}


DataRatioTransType DMD_Translator::
TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{

    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioRepeat;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int condInstr = CSCDPIN96PVB::UnCond;
    unsigned int operand = 0;

    msg = micro.GetInstStr();
    if ( value == 1 ) {  // change to an increment don't allow to be a repeat.
	destInstr = (containsDspSend) ? CSCDPIN96PVB::ScanInc : CSCDPIN96PVB::Inc;
	operand = 0;
    } 
    else {
	destInstr = (containsDspSend) ? CSCDPIN96PVB::ScanRpt : CSCDPIN96PVB::Return;
	operand = value-2;
	
	if (value > MAX_SIZE) {
	    errNum = ERR_REPEAT;
	}

	if (micro.ContainsMatchPipeline()) {
	    instrRec.SetFlags(DMD_InstMatchPipeline);
	}
	
	if (micro.ContainsSendPipeline()) {
	    instrRec.SetFlags(DMD_InstSendPipeline);
	}
    }

   if (errNum != 0) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    instrRec.SetOperand(operand);
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetCondMicroInstr(condInstr);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    return transType;
}


DataRatioTransType DMD_Translator::
TranslateRptCpu(UTLPatternMicroInstrData& micro,  
		std::vector<unsigned int>& prevInsts,
		std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();

    // We need to SetFlag(CPU) on the vector before the RPT_CPU flag
    if (numSlices > 1) {
	errNum = ERR_INVALID_MTD_INSTR;
	ReportError(_sourceAddr, errNum, msg);
    }
    
    if (vectorHasLabel) {
	errNum = ERR_LABEL_ON_INST;
	ReportError(_sourceAddr, errNum, msg);
    }


    if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] == UTL_GENERIC_STOP_IDLE) {
	errNum = ERR_RPTCPU_PREV_STOP;
	ReportError(_sourceAddr, errNum, msg);
    }


    // We need to SetFlag <CPU_FLAG> on the vector before the RPT_CPU flag since user can't set CPU_FLAG through pattern
    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::SetFlag);
    instrRec.SetOperand(FLAG_CPU);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr-1);
    instrRecs.push_back(instrRec);
    
    // repeat infinite micro used instead
    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::Return);
    instrRec.SetOperand(0xFFFFFFFF);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::ResumeTrig);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);
    prevInstIsRptCpu = true;

   if (errNum != 0) {
       transType = DataRatioTransError;
   }

   
   return transType;
}


DataRatioTransType DMD_Translator::
TranslateCond(UTLPatternMicroInstrData& micro, 
	      std::vector<unsigned int>& prevInsts,
	      bool& checkPrevNop,
	      std::vector<DMD_InstrDataRec>& instrRecs)
{

    // For the D96, the CJMP needed 3 vectors (NOP, COND and CJMP) for the operation.

    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    unsigned int condInstr = CSCDPIN96PVB::UnCond;
    unsigned int operand = 0;
    unsigned int value  = micro.GetOperand();
    prevInstIsEval = true;
    lastCondInstr = condInstr;

    instrRecs.clear();


    // convert COND to EVAL micro instruction
    operand = TranslateCondition(value);
    if ( operand == -1 ) {
	errNum = ERR_UNSUPPORTED_INST;
    } else {

	if (operand == FLAG_SEQF_BIT) {
	    // COND SEQ is set of the jmp instruction following it, it does not use eval
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	    checkPrevNop = false;
	    lastCondInstr =  CSCDPIN96PVB::CondSeqF;
	}
	else {
	    
	    checkPrevNop = true;
	    if ((_sourceAddr > 0 && InstMovesUp(prevInsts[((_sourceAddr-1) % 10)]) == true) ||  dataRatio > 1 ) {
		checkPrevNop = false;
	    }

	    // move the Eval up one vector
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Eval);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);
	    
	    // change orig vector to inc (jmp will be moved here
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	    globalData.Cond(true);
	    lastCondInstr = CSCDPIN96PVB::CondEval;
	}
	
    }


    if (errNum != 0) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;
}

DataRatioTransType DMD_Translator::
TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;
    int setFlags = 0;


    operand = TranslateFlags(value, setFlags);
    if ( setFlags == 0x1 ) {
	destInstr = CSCDPIN96PVB::SetFlag;
	if ((operand & ~FLAG_SEQF) > 0)  // don't set when only SEQF flag
	    globalData.SetFlag(true);
    } 
    else if ( setFlags == 0x2) {
	destInstr = CSCDPIN96PVB::ClearFlag;
	if ((operand & ~FLAG_SEQF) > 0)  // don't set when only SEQF flag
	    globalData.ResetFlag(true);
    } 
    else {
	errNum = (operand > 0) ? ERR_SET_RESET_FLAG : ERR_UNSUPPORTED_INST;
    }

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }


    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);
    
    prevInstIsEval = false;
    return transType;	

}

DataRatioTransType DMD_Translator::
TranslateMatchVector(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;


    if (numSlices > 1) {
	errNum = ERR_INVALID_MTD_INSTR;
	ReportError(_sourceAddr, errNum, msg);
    }

    if (_sourceAddr == 0) {
	errNum = ERR_MATCHVECTOR_FIRSTORLAST;
	ReportError(_sourceAddr, errNum, msg);
    }

    
    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::SetFlag);
    instrRec.SetOperand(0xc);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr-1);
    instrRecs.push_back(instrRec);

    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::Return);
    instrRec.SetOperand(20-2);        // Programs frequency
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRec.SetWFT(255);
    instrRecs.push_back(instrRec);

    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::Exit);
    instrRec.SetOperand(0);       // Exit to OMNI
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRec.SetWFT(255);
    instrRecs.push_back(instrRec);

    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::Return);
    instrRec.SetOperand(10-2);        // Time it takes EXIT to get to OMNI
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRec.SetWFT(255);
    instrRecs.push_back(instrRec);

    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
    instrRec.SetOperand(0);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);
    matchVectorResetNeeded = true;

    AddUODXrefMainEntry(_sourceAddr, Match_Recurse, 4, _destAddr+3, 0);
    globalData.AddMatchVector(_destAddr+3, value);   // save off location and repeat count for loader

    if (((int)value > MAX_MATCH_COUNT) || (value < 0)) {
	errNum = ERR_MATCH_COUNT;
	ReportError(_sourceAddr, errNum, msg);
    }

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }

    return transType;	
}



DataRatioTransType DMD_Translator::
TranslateStartLoop(UTLPatternMicroInstrData& micro, 
		   std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;
    bool InstIsCLoopSEQF = false;
    bool condLoop = false;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {

    case UTL_GENERIC_START_CLOOPA:
    case UTL_GENERIC_START_CLOOPB:
	condLoop = true;
	break;
    }
    
    errNum = CheckLoopHead(&loopStack, srcInstr, value, loopLevel, 2, condLoop);
    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
    }
    if (errNum == ERR_NONE) {
	if (value == 0) {
	    // value == 0 is supposed to be an inifite loop, but D96 does not currently
	    // have hawdware support for this so we will set it to the maximum possible
	    // value ( this takes about 20+ seconds to run).
	    operand = 0xFFFFFFFF;
	}
	else {
	    operand = value - 2;
	}

	if(loopLevel == 0)  {
	    destInstr = CSCDPIN96PVB::LoopStart1;
	    if (condLoop)  
		destInstr = D96_LoopStart1[mtdType];
	}
	else if (loopLevel == 1) { //Nested inside of LoopB
	    destInstr = CSCDPIN96PVB::LoopStart2;
	    if (condLoop)
		destInstr = D96_LoopStart2[mtdType];
	}
	else {
	    //Throw an exception for now- don't flatten additional loops
	    errNum = ERR_LOOP_NEST;
	}
	
	loopLevel = AddLoop(loopStack, (srcInstr&UTL_GENERIC_TYPE1_MASK), destInstr, value, _destAddr, 0);
	
    }
    
    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    
    
    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);

    instrRecs.push_back(instrRec);


    return transType;	
}

DataRatioTransType DMD_Translator::
TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int srcInstr = micro.GetInstr();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;


    // LOOP_CPU instruction causes the pattern system
    // to enter an infinite pattern loop and sets CPU pattern flag.
    // A NOP (INC) is required preceding LOOP_CPU
    
    if (vectorHasLabel) {
	errNum = ERR_LABEL_ON_INST;
	ReportError(_sourceAddr, errNum, msg);
    }

    if (_sourceAddr == 0) {
        errNum = ERR_FIRST_VECTOR_LOOPCPU;
        ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
        return transType;
    }

    // Translate using JMP, save the location to jump to.
    loopCPUstart = _destAddr;

    instrRec.Clear();
    instrRec.SetMicroInstr(CSCDPIN96PVB::SetFlag);
    operand = FLAG_CPU;
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr-1);
    instrRecs.push_back(instrRec);

    if (numSlices > 1) {
	destInstr = CSCDPIN96PVB::SetFlag;
	operand = FLAG_FRM_START;    // flag_frm_start
    }
    else {
	destInstr = CSCDPIN96PVB::Inc;
	operand = 0;
    }
    
    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);
    globalData.LoopCPU(true);

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }

    return transType;	
}


DataRatioTransType DMD_Translator::
TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;
    bool cloop = false;
    unsigned int condInstr = CSCDPIN96PVB::UnCond;
    checkPrevNop = true;

   unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {
	// D96 supports up to 2 nested loops 
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
	operand = TranslateCondition(value);
	if ( operand == -1) {
	    errNum = ERR_UNSUPPORTED_INST;
	    ReportError(_sourceAddr, errNum, msg);
	}
	
	if (operand == FLAG_SEQF_BIT) {
	    condInstr = CSCDPIN96PVB::CondSeqF;
	}
	else
	    globalData.CEndLoop(true);
	cloop = true;
	break;
    }
	

    if (vectorHasLabel) {
	errNum = ERR_LABEL_ON_INST;
	ReportError(_sourceAddr, errNum, msg);
    }

    // check the vector above the endloop to see if it moves up and makes room for the jmp (if it
    // does we do not need to check for a NOP during the TranslateVecInstrData method.
    if ((_sourceAddr > 0 && InstMovesUp(prevInsts[((_sourceAddr-1) % 10)])) || dataRatio > 1) {
	checkPrevNop = false;
    }
	

    unsigned int loopStart = 0;
    unsigned int instrEnum =0;
    if ( GetTopLoopCount(loopStack, loopCount) ) {
	if ( CheckLoopEnd(loopStack, srcInstr, loopCount, loopLevel) ) {
	    loopCount = loopStack.top().loopCount;
	    loopStart = loopStack.top().loopStart;
	    instrEnum = loopStack.top().destInstr;
	    PopLoop(loopStack, loopLevel);    // return loop stack and loop level after removal of current loop from stack
	} else {
	    errNum = ERR_END_LOOP_MISMATCH;
	    ReportError(_sourceAddr, errNum, msg);
	}
    } else {
	errNum = ERR_END_LOOP_MISMATCH;
	ReportError(_sourceAddr, errNum, msg);
    }

    // Now figure out the specifics of the loop and set up the instructions.
    if ( errNum == ERR_NONE ) {
	unsigned int hwLoopEndAddr = _destAddr - 1;

	destInstr = (loopLevel == 1) ? CSCDPIN96PVB::LoopEnd2 : CSCDPIN96PVB::LoopEnd1;
	if (cloop && operand != FLAG_SEQF_BIT) {

	    checkPrevNop = true;
	    // check the vector above the endloop is a nop and the vector 2 above is a moveup
	    if ((_sourceAddr > 1 && prevInsts[((_sourceAddr-1) % 10)] == UTL_GENERIC_NOP &&
		 InstMovesUp(prevInsts[((_sourceAddr-2) % 10)])) || dataRatio > 2) {
		checkPrevNop = false;
	    }


	    // sets eval instr up 2 vecs, loop up 1, inc
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Eval);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	    instrRec.SetVectorId(_sourceAddr-2);
	    instrRecs.push_back(instrRec);
	    condInstr = CSCDPIN96PVB::CondEval;

	}



	// move end loop up one instruction
	instrRec.Clear();
	instrRec.SetMicroInstr(destInstr);
	instrRec.SetOperand(0);
	instrRec.SetCondMicroInstr(condInstr);
	instrRec.SetVectorId(_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change this instr to inc.
	instrRec.Clear();
	instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);
	
	DMDLoopModData endData;
	endData.endLoopOffset = _destAddr;
	endData.opcodeData.opcode.opcode = instrEnum;
	endData.opcodeData.opcode.cond = condInstr;
	globalData.AddLoopData(loopStart, endData);
    }
    else {
	transType = DataRatioTransError;
    }

    return transType;	
}


DataRatioTransType DMD_Translator::
TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;

  if (vectorHasLabel) {
      // error cannot have a label on ENDLOOP_CPU instruction
      errNum = ERR_LABEL_ON_INST;
      ReportError(_sourceAddr, errNum, msg);
  }
  
  if (loopLevel > 0) {
      errNum = ERR_JUMP_IN_LOOP;
      ReportError(_sourceAddr, errNum, msg);
  }

  if (loopCPUstart != -1) {
      if ((_destAddr - loopCPUstart) < 3) { // need 3 vectors at the very minimum
	  errNum = ERR_END_LOOP_CPU_VECTOR_COUNT;
	  ReportError(_sourceAddr, errNum, msg);
      }
  }
	  
  
  // move end loop up one instruction
  instrRec.Clear();
  instrRec.SetMicroInstr(CSCDPIN96PVB::Eval);
  instrRec.SetOperand(4);
  instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
  instrRec.SetVectorId(_sourceAddr-2);
  instrRecs.push_back(instrRec);
  
  // change instr to JMP.
  instrRec.Clear();
  instrRec.SetMicroInstr(CSCDPIN96PVB::Jump);
  instrRec.SetOperand(0);
  instrRec.SetCondMicroInstr(CSCDPIN96PVB::CondEval);
  instrRec.SetVectorId(_sourceAddr-1);
  instrRecs.push_back(instrRec);

  // change this instr to inc.
  instrRec.Clear();
  instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
  instrRec.SetOperand(0);
  instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
  instrRec.SetVectorId(_sourceAddr);
  instrRecs.push_back(instrRec);
	
  globalData.EndLoopCPU(true);

  if (errNum != ERR_NONE) {
      transType = DataRatioTransError;
  }
 
  return transType;
}

DataRatioTransType DMD_Translator::
TranslateJumps(UTLPatternMicroInstrData& micro, 
	       std::vector<unsigned int>& prevInsts,
	       std::vector<unsigned int>& prevValues,
	       bool& checkPrevNop, 
	       const std::vector<int>& blockMicros, 
	       std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;
    unsigned int condInstr = CSCDPIN96PVB::UnCond;
    std::string sJump2Name;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {

    case UTL_GENERIC_COND_JUMP:    // relax restriction on <COND> must precede <CJMP>
	if (!prevInstIsEval) {
	    errNum = ERR_PREVIOUS_NOT_EVAL;
	    ReportError(_sourceAddr, errNum, msg);
	}
	if (numSlices > 1) {
	    errNum = WRN_MTD_CJMP;
	    ReportError(_sourceAddr, errNum, msg);
	}

	condInstr = lastCondInstr;
	globalData.CondJump(true); 
	break;
    }
	
    if (loopLevel > 0)	{
	errNum = ERR_JUMP_IN_LOOP;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }



    const std::string jump_to_name = micro.GetLabelName();
    std::map<const std::string, int>::iterator label_it = labelLookup.find(jump_to_name);
    int label_loc = -1;
    if (label_it != labelLookup.end()) {
	// label is in this already defined in the pattern, jumping backwards
	label_loc = label_it->second;
    }
    if ( (jump_to_name.size() == 0) || (label_loc == _sourceAddr)) { // JMP to dot or jump to the same vector
	instrRec.SetMicroInstr(CSCDPIN96PVB::Return);
	instrRec.SetOperand(0xFFFFFFFF);            // infinite loop 
	instrRec.SetCondMicroInstr(condInstr);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);
	checkPrevNop = false;
    }
    else {
	if (_sourceAddr > 0) {
	    if (label_loc == _sourceAddr-1) { // check for label on the COND vector (previous vector)
		errNum = ERR_MINIMUM_LOOP_VECTORS;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }
	    if(vectorHasLabel) {
		errNum = ERR_LABEL_ON_INST;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }

	    // move the jmp instruction up one vector
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Jump);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondMicroInstr(condInstr);
	    instrRec.SetVectorId(_sourceAddr-1);
	    instrRecs.push_back(instrRec);
	    
	    // change this inst to inc
	    instrRec.Clear();
	    instrRec.SetMicroInstr(CSCDPIN96PVB::Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
	    instrRec.SetVectorId(_sourceAddr);
	    instrRecs.push_back(instrRec);

	    checkPrevNop = true;
	    // check the vector above the jmp/cjmp  to see if it moves up and makes room for the jmp (if it
	    // does we do not need to check for a NOP during the TranslateVecInstrData method.
	    if ((_sourceAddr > 0 && InstMovesUp(prevInsts[((_sourceAddr-1) % 10)])) || dataRatio > 1) {
		checkPrevNop = false;
	    }

	}
	else {
	    errNum = ERR_FIRST_VECTOR;
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
    }

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }


    prevInstIsEval = false;
    return transType;	
}


DataRatioTransType DMD_Translator::
TranslateStop(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int srcInstr = micro.GetInstr();

    if ( srcInstr == UTL_GENERIC_STOP_IDLE ) {
	globalData.AddStopVector(_destAddr);       // save off location
	destInstr = CSCDPIN96PVB::Exit;
    } 

    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(1);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    return transType;	
}


DataRatioTransType DMD_Translator::
TranslateMatchInstrs(unsigned int srcInst, unsigned int operand, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int destInstr = CSCDPIN96PVB::Inc;

    switch ( srcInst ) {

    case (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED):
	destInstr = CSCDPIN96PVB::ClearFlag;
	break;
    case (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF):
	destInstr = CSCDPIN96PVB::SetFlag;
	break;
    }

    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);



    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    return transType;	
}


DataRatioTransType DMD_Translator::
TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr  = (containsDspSend) ? CSCDPIN96PVB::ScanInc : CSCDPIN96PVB::Inc;
    unsigned int operand = 0;

    unsigned int srcInstr = micro.GetInstr();
    int type2 = srcInstr & UTL_GENERIC_TYPE2_MASK;
    if ( ((type2 & UTL_GENERIC_DCA) == UTL_GENERIC_DCA) ||
	 ((type2 & UTL_GENERIC_DCB) == UTL_GENERIC_DCB) ||
	 ((type2 & UTL_GENERIC_DCC) == UTL_GENERIC_DCC) ||
	 ((type2 & UTL_GENERIC_DCD) == UTL_GENERIC_DCD) ) {
	errNum = ERR_UNSUPPORTED_INST;
	ReportError(_sourceAddr, errNum, msg);
    }
    
    // check for SetFlag, ResetFlag used of same vector
    if (((type2 & UTL_GENERIC_FLAG) == UTL_GENERIC_FLAG) && ((type2 & UTL_GENERIC_RESET_FLAG) == UTL_GENERIC_RESET_FLAG)) {
	errNum = ERR_SET_RESET_FLAG;
	ReportError(_sourceAddr, errNum, msg);
    }

    int type4 = micro.GetPinReferenceInstrs();
    if (((type4 & UTL_GENERIC_RESYNC) == UTL_GENERIC_RESYNC)  ||
	((type4 & UTL_GENERIC_START) == UTL_GENERIC_START)) {
	errNum = ERR_UNSUPPORTED_INST;
	ReportError(_sourceAddr, errNum, msg);
    }

    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(0);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);


    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }

    return transType;	
}



DataRatioTransType DMD_Translator::
TranslateNop(UTLPatternMicroInstrData& micro, 
	     bool containsScanPins,
	     int scanChainLength,
	     std::vector<unsigned int>& prevInsts, 
	     std::vector<DMD_InstrDataRec>& instrRecs)
{
    static DMD_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioRepeat;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = CSCDPIN96PVB::Inc;
    unsigned int operand = 0;
    
    if (matchVectorResetNeeded == true) {
	destInstr = CSCDPIN96PVB::ClearFlag;
	operand = 0xc;
	matchVectorResetNeeded = false;
	prevInsts[_sourceAddr % 10] = UTL_GENERIC_FLAG;
    }
    else {
	if (scanChainLength > 0) {
	    // this is a scan vector, set the dest_inst and operand for the scan vector.
	    if (containsScanPins)
		destInstr =  CSCDPIN96PVB::ScanRpt;
	    else
		// this is a scan pattern and a scan vector, but the scan vectors does not have any d96 scan pins
		// make this vector a rpt of the scan chain length.
		destInstr =  CSCDPIN96PVB::Return;
	    operand = scanChainLength-2;
	}
	else
	    destInstr = (containsDspSend) ? CSCDPIN96PVB::ScanInc : CSCDPIN96PVB::Inc;
    }

    instrRec.Clear();
    instrRec.SetMicroInstr(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondMicroInstr(CSCDPIN96PVB::UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;	
}



// Check loop restriction, up to 2 nested loops with 32-bit loop count supported.
// HW limitation check: NOP before JUMP
unsigned int  DMD_Translator::
CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, 
	      unsigned int loopInstr,
	      unsigned int loopCnt, 
	      unsigned int& pLoopLevel, 
	      int MaxNestedLoops, 
	      bool condLoop)
{
    unsigned int size = pLoopStack->size();
    pLoopLevel = size;
    if ( size == MaxNestedLoops) {
        return ERR_EXCEED_MAX_NESTED_LOOP;
    } else if ( loopCnt > OPERAND_31_BIT_MAX || (loopCnt < 0 || loopCnt == 1 || (loopCnt == 0 && condLoop == false))) {
        return (condLoop) ? ERR_CLOOP_COUNT : ERR_LOOP_COUNT;
    } else {
	if (size >0 && loopInstr == pLoopStack->top().srcInstrEnum)
	    return ERR_OVERLAPPING_LOOPS;
    }
        return ERR_NONE;
}


// check if loop head and loop end match. Return true if find such a match. Otherwise return false;
bool DMD_Translator::
CheckLoopEnd(std::stack<LoopStackStruct>& pLoopStack, unsigned int loopSrcInstr, unsigned int loopCnt, unsigned int& pLoopLevel)
{
    unsigned int size = pLoopStack.size();
    unsigned int diff = 0;
    unsigned int headStart = 0;
    unsigned int endStart = 0;

    if ( size > 0 ) {
        LoopStackStruct *pLoopRec = &pLoopStack.top();
        switch ( pLoopRec->srcInstrEnum ) {
            case UTL_GENERIC_START_LOOPA:
            case UTL_GENERIC_START_LOOPB:
                headStart = UTL_GENERIC_START_LOOPA;
                endStart = UTL_GENERIC_END_LOOPA;
                break;

            case UTL_GENERIC_START_CLOOPA:
            case UTL_GENERIC_START_CLOOPB:
                headStart = UTL_GENERIC_START_CLOOPA;
                endStart = UTL_GENERIC_END_CLOOPA;
                break;

  	    case UTL_GENERIC_START_LOOP_CPU:
                headStart = UTL_GENERIC_START_LOOP_CPU;
                endStart = UTL_GENERIC_END_LOOP_CPU;
		break;

            default:
                return false;
                break;
        }

        diff = pLoopRec->srcInstrEnum - headStart;
        if ((loopSrcInstr - endStart) == diff) {
            pLoopLevel = size;
            return true;
        } else
            return false;

    }
    return false;
}

// Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
// Return loop stack size which represents current loop depth after adding the specified loop.
unsigned int DMD_Translator::
AddLoop(std::stack<LoopStackStruct>& pLoopStack, unsigned int loopInstr, unsigned int loopDestInstr,  unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd)
{
    LoopStackStruct aLoop(loopInstr, loopDestInstr, loopCount, loopStart, loopEnd);
    pLoopStack.push(aLoop);
    return pLoopStack.size();
}

// return nested loop level after pop an element from loop stack.
bool DMD_Translator::
PopLoop(std::stack<LoopStackStruct>& pLoopStack, unsigned int& pLoopLevel)
{
    if ( pLoopStack.size() > 0 ) {
        pLoopStack.pop();
        pLoopLevel = pLoopStack.size();
        return true;
    } else {
        pLoopLevel = 0;
        return false;
    }
}

bool DMD_Translator::
GetTopLoopCount(std::stack<LoopStackStruct>& pLoopStack, unsigned int& pLoopCount)
{
    if ( pLoopStack.size() > 0 ) {
        pLoopCount = pLoopStack.top().loopCount;
        return true;
    } else {
        pLoopCount = 0;
        return false;
    }
}





// ------------------------------------------------------------------------------
// Do a Full translation
// ------------------------------------------------------------------------------
//virtual
int DMD_Translator::
Translate()
{

    int i;
    int status = UTL_PatternTranslationOK;
    loopLevel = 0;
    int numLookAheadVecs = 2;
 
    std::vector<unsigned int> instrList(10,0);
    std::vector<unsigned int> instrValue(10,0);
    DataRatioTransType TransType = DataRatioLast;
    UTLPatternType _destLVtype = _destLV.GetPatternType();
    int domainid = _destLV.GetDomainId();
    dataRatio = _destLVtype.GetDataRatio();
    UTLDigitalSlice slice(domainid, dataRatio);
    UTLPatternSupport utlpat = _srcLV.GetParent();

    UTLInstrVarCacheObj enableInsrVarCache(&_destLV);
    UTLSrcPatVarCacheObj enableSrcVarCache(&_srcLV);

    UTL_TranslationType type = (UTL_TranslationType)_destLV.GetTranslationType();

    std::vector<int> destPatPinList = _destLV.GetPinList();

    // No translation required here.
#if !defined(STAND_ALONE)
    
    _dest_dmdlv = DMD_PatternLVManager::Instance()->GetPatternLVForTranslation(_destLV.GetID());
    if (type == LV_PatternVecData) { 
	// partial tralsation vector data changed mark the pattern for reload, this will reload the
	// dirty blocks of the pattern.
	_dest_dmdlv->SetLoaderStatus(DMD_StaleVectors);
	return UTL_PatternTranslationOK;
    }
    else {
	// For anything else - just request setup for re-translate.
	if (type != LV_CompleteTranslation) {
	    // returning UTL_PatternTranslationRequired from a partial translation forces a complete retranslation.	    
	    _destLV.ForceRetranslation();
	    return UTL_PatternTranslationRequired;
	}
	else if (type == LV_NoTranslation)
	    // nothing to do for this digital type
	    return UTL_PatternTranslationOK;
    }


    _dest_dmdlv->SetLoaderStatus(DMD_PatternStale | DMD_InitialLoad);
#endif // !defined(STAND_ALONE)



    int vectorBlockSize = UTLPatternSupport::GetVectorBlockSize();
    int destBlockSize = (vectorBlockSize/dataRatio) * dataRatio;

    loopCPUstart = 0;

    DMD_InstrData microInstr(vectorBlockSize); 

    numSourceVecs = _srcLV.GetPatternSize();
    int numSourceBlocks = _srcLV.GetNumBlocks();

    // create the Generic address cross reference object
    InitTranslation();

    D96_LoopStart1[0] = CSCDPIN96PVB::LoopStart1;
    D96_LoopStart1[1] = CSCDPIN96PVB::LoopStart1;
    D96_LoopStart2[0] = CSCDPIN96PVB::LoopStart2;
    D96_LoopStart2[1] = CSCDPIN96PVB::LoopStart2;
    if (DMD_PatternLV::GetMTDMatchEnableFlag()) {
	D96_LoopStart1[1] = CSCDPIN96PVB::FrmLoopHead1;
	D96_LoopStart2[1] = CSCDPIN96PVB::FrmLoopHead2;
    }
    int errNum = ERR_NONE;


    UTLPatternNamespaceSupport patNameSpace = _srcLV.GetPatternNameSpace();
    UTLDigitalSliceIter sliceIter = patNameSpace.GetDigitalSliceIter();
    numSlices = sliceIter.GetNumSlices();
    mtdType = (numSlices > 1) ? D96_MultiTimeDomain : D96_SingleTimeDomain;
    boolean doContinue = true;

    if (dataRatio != 1) {
	errNum = ERR_DATIO_NOT_SUPPORTED;
	std::stringstream ss;
	ss << dataRatio;
	ss >> msg;
	ReportError(0, errNum, msg);
	doContinue = false;
    }

    UTLPatternType pattype = _srcLV.GetPatternType();
    if (pattype.GetPatternContent() == UTL_KAP_PAT) {
       errNum = ERR_KAP_NOT_SUPPORTED;
       ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
       doContinue = false;
    }

    // make sure there is no regSend 
    if (doContinue) {
	int num_reg_send_refs =  _srcLV.GetNumPinReferences(UTL_PAT_REF_RegSend);
	for (int j = 0; j< num_reg_send_refs; j++) {
	    if(TwoPgidVectorsOverlap(_srcLV.GetPinReferencePinList(UTL_PAT_REF_RegSend, j), destPatPinList)) {
		errNum = ERR_REGSEND_REF_NOT_SUPPORTED;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		doContinue = false;
	    }
	}
    }

    // make sure there is no align
    if (doContinue) {
	int num_align_refs =  _srcLV.GetNumPinReferences(UTL_PAT_REF_Align);
	for (int j = 0; j< num_align_refs; j++) {
	    if(TwoPgidVectorsOverlap(_srcLV.GetPinReferencePinList(UTL_PAT_REF_Align, j), destPatPinList)) {
		errNum = ERR_ALIGN_REF_NOT_SUPPORTED;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		doContinue = false;
	    }
	}
    }


    // build RefId to PinRefIndex lookup
    int numPinRefs =  _srcLV.GetNumPinReferences(UTL_PAT_REF_ANY);
    std::map<int, int> PinRefIdToPinLRefId;
    for ( int i = 0; i < numPinRefs; i++ ) {
        int refid = _srcLV.GetPinReferenceId(UTL_PAT_REF_ANY, i);
        PinRefIdToPinLRefId[refid] = i;
    }


    int num_dsp_send_refs =  _srcLV.GetNumPinReferences(UTL_PAT_REF_DSPSend);
    std::vector<int> DspSendRefIndexToRefId;
    for (int j = 0; j< num_dsp_send_refs; j++) {
	int refid = _srcLV.GetPinReferenceId(UTL_PAT_REF_DSPSend, j);
	DspSendRefIndexToRefId.push_back(refid);
    }


    std::vector<int> DspCaptureRefIndexToRefId;
    int num_dsp_capture_refs = _srcLV.GetNumPinReferences(UTL_PAT_REF_Capture);
    for (int j = 0; j < num_dsp_capture_refs; j++)  {
	int refid = _srcLV.GetPinReferenceId(UTL_PAT_REF_Capture, j);
	DspCaptureRefIndexToRefId.push_back(refid);
    }
	
    int num_dsp_control_refs = num_dsp_send_refs + num_dsp_capture_refs;

    unsigned int initLoc = 0;
    int initCount =0;
    matchVectorResetNeeded = false;

    int srcBlockNumber = 0;
    int destBlockNumber = 0;
    int blockOffset = 0;
    int blockStartVec = 0;
    int numExpandedVecs = 0;
    
    std::vector<int> blockMicros = _srcLV.GetMicroInstrIds(0, true);
    std::vector<int> blockScanLengths = _srcLV.GetScanLengthBlockData(0);
    int blockSize = blockMicros.size();
    destBlockSize = blockSize;

    int lastVectorInBlock = blockSize-1;


    int iPatType = _srcLV.GetPatternType().GetPatternContent();
    bool isScanPat = (iPatType == UTL_SCAN_PAT) ? true : false;
    bool containsScanPins = false;
    if (isScanPat) {
	std::vector<int> patPins = _destLV.GetPinList();
	std::vector<int> scanPins = _srcLV.GetScanPinList();
	std::sort(patPins.begin(), patPins.end());
	std::sort(scanPins.begin(), scanPins.end());
	std::vector<int> d96ScanPins;
	std::set_intersection(patPins.begin(), patPins.end(), scanPins.begin(), scanPins.end(), std::back_inserter(d96ScanPins));
	if (d96ScanPins.size() > 0)
	    containsScanPins = true;

    }


    _sourceAddr = 0;
    int srcAddr = _sourceAddr;
    //  UDIG - need to make sure this is done by the translation object initialize method
    //     _srcLV.SetTranslationState(LV_TranslationInProgress);

    bool blockBoundary = false;  // keeps track ofthe first vector into the next block
    int vectorLoopBegin = 0;     // helps manage crossing over block boundaries 
    prevInstIsEval = false;
    int label_index = -1;
    std::vector<DMD_InstrDataRec> transInstrRecs;


    while ((_sourceAddr < numSourceVecs) && doContinue) {
	
        unsigned int srcInstr;
        DMD_InstrDataRec instrRecord;
	//uint32_t InstrDataFlags = 0;
	unsigned int matchInstOperand = 0;
	bool checkPrevNop = true;


	// At the src pattern block boundary, this is the first vector of the new block, need to read the 
	// source pattern data for this block.
	if ((UTLBaseTranslator::_sourceAddr == (lastVectorInBlock + 1)) == true ) {
	    // read the micro-instructions for the next block
	    srcBlockNumber++;
	    blockStartVec = UTLBaseTranslator::_sourceAddr;
	    blockMicros = _srcLV.GetMicroInstrIds(srcBlockNumber, true);

	    blockScanLengths = _srcLV.GetScanLengthBlockData(srcBlockNumber);
	    blockSize = blockMicros.size();
	    lastVectorInBlock += blockSize;
	}


	vectorHasLabel = false;

	// translate the source vector data
	blockOffset = _sourceAddr - blockStartVec;
	int microid =  blockMicros[blockOffset];
	UTLPatternMicroInstrData micro = _srcLV.GetMicroInstrData(microid);
	int scanChainLength = 0;
	if (blockScanLengths.empty() == false )
	    scanChainLength = blockScanLengths[blockOffset];

	const char* vec_label = _srcLV.GetLabel(_sourceAddr);
	if (vec_label != NULL) {
	    labelLookup[vec_label] = _sourceAddr;
	    vectorHasLabel = true;
	}


	unsigned int value = 0;
	containsDspSend = false;
	containsCapture = false;
	//InstrDataFlags = 0;
	msg = micro.GetInstStr();
	    
	if (micro.IsNOP() == false) {
	    value = micro.GetOperand();
	    srcInstr = micro.GetInstr();

	    bool containsControl = micro.ContainsNext();
	    if (containsControl ) {
		std::set<int> used = micro.GetNextUsed();
		if (num_dsp_send_refs > 0) {
		    // Check that all control Dsp Send Refs are on the vector 
		    int numSeen = 0;
		    for (int j = 0; j< num_dsp_send_refs; j++) {
			int refid = DspSendRefIndexToRefId[j];
                        int lrefid = PinRefIdToPinLRefId[refid];
                        int id = refid;
#if !defined(STAND_ALONE)
                        id = lrefid;
#endif // !defined(STAND_ALONE)
			if ( used.find(id) != used.end() ) {
			    numSeen++; 
			    containsDspSend = true;
			    if (initCount <= 0) {
				errNum = ERR_MISSING_INIT;
				ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
			    }
			}
		    }
		    // Did we have a DSPSend ? If so then all SendRefs have to be on vector
		    if ((numSeen > 0) && (numSeen != num_dsp_send_refs))  {
			errNum = ERR_DSP_SEND;
			ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		    }
		}
		if (num_dsp_capture_refs > 0) {
		    int numSeen = 0;
		    for (int j = 0; j < num_dsp_capture_refs; j++)  {
			int refid = DspCaptureRefIndexToRefId[j];
                        int lrefid = PinRefIdToPinLRefId[refid];
                        int id = refid;
#if !defined(STAND_ALONE)
                        id = lrefid;
#endif // !defined(STAND_ALONE)
			if ( used.find(id) != used.end() ) {
			    numSeen++;
			    containsCapture = true;
			}
		    }
		}
	    }

	    bool containsStart = micro.ContainsStart();
	    if (containsStart) {
		msg = micro.GetInstStr();
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }

	    bool containsAlign = micro.ContainsAlign();
	    if (containsAlign) {
		
		msg = micro.GetInstStr();
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }
		
	    if (micro.ContainsResync()) {
		msg = micro.GetInstStr();
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }
	    
	    if (micro.ContainsTrig()) {
		// validate that the instruction only contains syncrefs and no other
		// micro-instructions.
		if (srcInstr != 0) {
		    errNum = ERR_SYNCREF_ONLY;
		    msg = micro.GetInstStr();
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
	    }


	    if ((srcInstr  & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_SELECT) {
		initLoc =  UTLBaseTranslator::_sourceAddr;
		initCount++;
		
		if (value != 0) {
		    errNum = ERR_INVALID_SELECT_VALUE;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
	    }
		
	    if (containsDspSend) {
		if (initCount < 1) {
		    errNum = ERR_MISSING_INIT;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
		if (utlpat.CheckCyclesBetweenVecs(slice, initLoc, UTLBaseTranslator::_sourceAddr, 96, false) <= 0) {
		    errNum = ERR_DSP_SEND_CYCLE;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
		if (srcInstr != UTL_GENERIC_REPEAT && srcInstr != UTL_GENERIC_NOP) {
		    errNum = ERR_INVAILD_NEXT_SEND_USAGE;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
	    }

	    if (containsCapture) {
		globalData.AddCaptureVector(_destAddr);   // save off location
	    }

	    if (prevInstIsRptCpu) {
		errNum = ERR_POST_REPEAT_CPU;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }
	    prevInstIsRptCpu = false;

	    if (errNum == ERR_NONE) {
		errNum = CheckType2Instrs(srcInstr, matchInstOperand);
		if (errNum != 0)
		    ReportError(_sourceAddr, errNum, msg);
	    }

		
	    instrList[_sourceAddr % 10] = srcInstr;
	    instrValue[_sourceAddr % 10] = value;

	    switch (srcInstr) {
	    case UTL_GENERIC_REPEAT: 
		TransType = TranslateRpt(micro, transInstrRecs);
		break;

	    case UTL_GENERIC_REPEAT_CPU:
		TransType = TranslateRptCpu(micro, instrList, transInstrRecs);
		break;

	    case UTL_GENERIC_COND: 
		TransType = TranslateCond(micro, instrList, checkPrevNop, transInstrRecs);
		break;

	    case UTL_GENERIC_FLAG:
	    case UTL_GENERIC_RESET_FLAG:
		TransType = TranslsateSetClrFlags(micro, transInstrRecs);  
		break;
		
	    case UTL_GENERIC_MATCH_VECTOR: 
		TransType = TranslateMatchVector(micro, transInstrRecs);
		break;

	    case UTL_GENERIC_START_CLOOPA: 
	    case UTL_GENERIC_START_LOOPA: 
	    case UTL_GENERIC_START_LOOPB: 
	    case UTL_GENERIC_START_CLOOPB: 
		TransType = TranslateStartLoop(micro, transInstrRecs);  
		break;

	    case UTL_GENERIC_START_LOOP_CPU: 
		TransType = TranslateStartLoopCpu(micro, transInstrRecs);  
		break;


	    case UTL_GENERIC_END_CLOOPA:
	    case UTL_GENERIC_END_CLOOPB:
	    case UTL_GENERIC_END_LOOPA:
	    case UTL_GENERIC_END_LOOPB:
		TransType = TranslateEndLoop(micro, instrList, checkPrevNop, transInstrRecs);  
		break;

	    case UTL_GENERIC_END_LOOP_CPU:
		TransType = TranslateEndLoopCpu(micro, transInstrRecs);  
		break;
		    
	    case UTL_GENERIC_COND_JUMP:
	    case UTL_GENERIC_JUMP:
		TransType = TranslateJumps(micro, instrList, instrValue, checkPrevNop, blockMicros, transInstrRecs);  
		break;
	    case UTL_GENERIC_STOP_IDLE:
		TransType = TranslateStop(micro, transInstrRecs); 
		break;

	    case (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED):
	    case (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF):
		TransType = TranslateMatchInstrs(srcInstr, matchInstOperand, transInstrRecs); 
		break;


	    case UTL_GENERIC_START_LOOPC:
	    case UTL_GENERIC_START_LOOPD:
	    case UTL_GENERIC_START_LOOPE:
	    case UTL_GENERIC_START_LOOPF:
	    case UTL_GENERIC_START_LOOPG:
	    case UTL_GENERIC_START_LOOPH:
	    case UTL_GENERIC_END_LOOPC:
	    case UTL_GENERIC_END_LOOPD:
	    case UTL_GENERIC_END_LOOPE:
	    case UTL_GENERIC_END_LOOPF:
	    case UTL_GENERIC_END_LOOPG:
	    case UTL_GENERIC_END_LOOPH:
	    case UTL_GENERIC_START_CLOOPC:
	    case UTL_GENERIC_START_CLOOPD:
	    case UTL_GENERIC_START_CLOOPE:
	    case UTL_GENERIC_START_CLOOPF:
	    case UTL_GENERIC_START_CLOOPG:
	    case UTL_GENERIC_START_CLOOPH:
	    case UTL_GENERIC_END_CLOOPC:
	    case UTL_GENERIC_END_CLOOPD:
	    case UTL_GENERIC_END_CLOOPE:
	    case UTL_GENERIC_END_CLOOPF:
	    case UTL_GENERIC_END_CLOOPG:
	    case UTL_GENERIC_END_CLOOPH:
	    case UTL_GENERIC_JUMP_SUB:
	    case UTL_GENERIC_COND_JUMP_SUB:
	    case UTL_GENERIC_JUMP_SUB_INDIRECT:
	    case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:
	    case UTL_GENERIC_RET_SUB:
	    case UTL_GENERIC_COND_RET_SUB:
	    case UTL_GENERIC_LOAD_COUNTERA:
	    case UTL_GENERIC_LOAD_COUNTERB:
	    case UTL_GENERIC_LOAD_COUNTERC:
	    case UTL_GENERIC_LOAD_COUNTERD:
	    case UTL_GENERIC_STOP_FAIL:
	    case UTL_GENERIC_STOP_KEEP_ALIVE:
	    case UTL_GENERIC_SINGLE_PASS_MATCH:
	    case UTL_GENERIC_ARM:
            case UTL_GENERIC_WAIT_USEQ:
            case UTL_GENERIC_USEQ:
            case UTL_GENERIC_USEQ_END:
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(_sourceAddr, errNum, msg);
		break;
		
	    default:
		TransType = TranslateType2Type4(micro, transInstrRecs); 
		break;
	    }
	}//if Micro is NULL then this is a NOOp = 
	else   {
	    TransType = TranslateNop(micro, containsScanPins, scanChainLength, instrList, transInstrRecs); 
	    prevInstIsRptCpu = false;
	}

	
	// copy the transInstrRecs into the microInstr array
	int numExtraDestVecs = 0;
	TranslateVecInstrData(dataRatio, TransType, instrList, checkPrevNop, transInstrRecs,   
			      containsCapture, numExtraDestVecs, microInstr);
	
	_sourceAddr++;
	numExpandedVecs += numExtraDestVecs;
	
	// check if at a block boudary, write the block data, for data ratio 1 we need to wait for the vector
	// after the boudary because we might need to modify the last vector of the block before writing the block.
	if ((srcBlockNumber+1 < numSourceBlocks && (_destAddr - numExpandedVecs)> numLookAheadVecs && (((_destAddr - numLookAheadVecs - numExpandedVecs) % destBlockSize) == 0)) || _sourceAddr == numSourceVecs) {
	    
	    int numExtraVecs = ((microInstr.GetElemCount() - numExpandedVecs) - destBlockSize);
	    // end of a block of vectors plus numLookAheadVecs in the next block; update the endof the block
	    // and prepare for the start of the next blocl.
	    ProcessBlockEnd(transInstrRecs, microInstr, dataRatio, numExtraVecs);
	    
	    // write the block data to the DestLV workspace
	    status = WriteDestBlock(destBlockNumber, microInstr);
	    
            // if we are writing the last block let the CloseFile write thw workspace to the file.
            if (numExtraVecs > 0 && numErrors == 0) {
		// write the workpsace data to the file for the current block.
                _destLV.WriteVectorBlock();
		
		// add the extra elements from the lookahead to the new block
		for (int index = 0; index < numExtraVecs; index++)
		    microInstr.AddElement(transInstrRecs[index]);
	    }
	    
	    // check to see if the last block has extra vectors from the lookahead
	    if (numExtraVecs > 0 && _sourceAddr == numSourceVecs) {
		destBlockNumber++;
		status = WriteDestBlock(destBlockNumber, microInstr);
	    }
	    
	    destBlockNumber++;
	    destBlockSize = blockSize;
	}
	
	instrList[_sourceAddr % 10] = UTL_GENERIC_NOP;
    }//loop over one source block
	
    
    if (doContinue != false && _dest_dmdlv != NULL && numErrors == 0) {

        // Write PatternSize to the file
	bool alloc_status = _destLV.AllocTSData(DMD_PatternSize, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (alloc_status == false)  return UTL_PatternTranslationError;
	
	bool write_status = _destLV.SetTSData(DMD_PatternSize, &_destAddr, sizeof(int));
	if (write_status == false)  return UTL_PatternTranslationError;
        _dest_dmdlv->AddSectionUsed(DMD_PatternSize);

        // write PatternSize to the Dest PatternLV object.
	_dest_dmdlv->SetPatternSize(_destAddr);

	// Write The GlobalData data to the file
	unsigned int global_data_size = globalData.GetBufSize();
	alloc_status = _destLV.AllocTSData(DMD_GLobalDataSize, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (alloc_status == false)  return UTL_PatternTranslationError;
	alloc_status = _destLV.AllocTSData(DMD_GLobalData, global_data_size, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	if (alloc_status == false)  return UTL_PatternTranslationError;

	std::vector<unsigned char> global_buff;
	global_buff.resize(global_data_size);

	unsigned int* buf = (unsigned int*)&global_buff[0];
	globalData.Serialize(buf, true);
	write_status = _destLV.SetTSData(DMD_GLobalDataSize, &global_data_size, sizeof(int));
	if (write_status == false)  return UTL_PatternTranslationError;
        _dest_dmdlv->AddSectionUsed(DMD_GLobalDataSize);

	write_status = _destLV.SetTSData(DMD_GLobalData, buf, global_data_size);
	if (write_status == false)  return UTL_PatternTranslationError;
        _dest_dmdlv->AddSectionUsed(DMD_GLobalData);

	// Write The GlobalData data to the Dest PatternLV object.
	_dest_dmdlv->DeserializeGlobalData(buf, global_data_size);
	
	// Write The XRef data to the file
	//                              source_adr  , entry_type,   num_vecs, new_end,  table_index
	AddUODXrefMainEntry(_sourceAddr-1, Main_Recurse, _destAddr, _destAddr-1, 0);

	// write the Xref Data to the Dest PatternLV object.

	int xref_size = _dest_dmdlv->GetXrefSerializedSize();
	int xref_bytes = xref_size*sizeof(int);

	alloc_status = _destLV.AllocTSData(DMD_XrefSize, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if (alloc_status == false)  return UTL_PatternTranslationError;
	alloc_status = _destLV.AllocTSData(DMD_XrefData, xref_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	if (alloc_status == false)  return UTL_PatternTranslationError;

	IntVector serialized_data;
	_dest_dmdlv->SerializeXrefData(serialized_data);
	buf = (unsigned int*)&serialized_data[0];

	write_status = _destLV.SetTSData(DMD_XrefSize, &xref_bytes, sizeof(int));
	if (write_status == false)  return UTL_PatternTranslationError;
        _dest_dmdlv->AddSectionUsed(DMD_XrefSize);

	write_status = _destLV.SetTSData(DMD_XrefData, buf, xref_bytes);
	if (write_status == false)  return UTL_PatternTranslationError;
        _dest_dmdlv->AddSectionUsed(DMD_XrefData);

	//	_dest_dmdlv->DebugDump(stdout, 0);

    }

    // Set the revision number and write the section revision data to the file
    _dest_dmdlv->SetRevNumberFromContents();
    std::vector<unsigned int> revNumData;
    _dest_dmdlv->SerializeRevNumberData(revNumData);
    if (revNumData.size() > 0 ) {
        // write the rev number data to the file
        int revDataSize = revNumData.size();

        bool allocStatus = _destLV.AllocTSData(DMD_RevisionDataSize, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = _destLV.AllocTSData(DMD_RevisionData, revDataSize* sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

	
        allocStatus = _destLV.SetTSData(DMD_RevisionDataSize, &revDataSize, sizeof(unsigned int));
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = _destLV.SetTSData(DMD_RevisionData, revNumData.data(), sizeof(unsigned int)*revDataSize);
        if ( !allocStatus )
            return UTL_PatternTranslationError;
        
    }

    
    if (numErrors == 0 && errNum == ERR_NONE) {
	//	errNum = CheckLoopStack(loopStack);
	// Check for last vector containing match vector
	errNum = (!errNum && matchVectorResetNeeded) ? ERR_MATCHVECTOR_FIRSTORLAST : errNum;
	if (errNum != ERR_NONE)
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    } 
    

#if defined(STAND_ALONE)    
    if (numErrors > 0)
        _destLV.SetPatternNotUsed();
#endif
    
    
    
    if (_destAddr > 0 && (numErrors == 0))
	status = _destLV.CloseInstrVarFile(); 
    
    if (numErrors > 0 || status != 0) {
	status = UTL_PatternTranslationError;
    }
    
    
    return status;
}
    
bool DMD_Translator::ProcessError(int errNum, int evo_line_number, char* errMsg, const std::string& errMsg2) 
    {
       bool warning = false;
       char message[1024];
       switch (errNum) {
       case ERR_COND: 
	   sprintf(message, "Invalid COND micro instruction.");
	   break;
       case  ERR_SET_RESET_FLAG:
          sprintf(message, "SETFLAG and RESETFLAG instructions can not be on the same vector.");
	   break;
       case ERR_DSP_SEND:
          sprintf(message, "A NEXT micro instruction is required for every DspSend Ref in the pattern.");
	   break;
       case ERR_DSP_SEND_CYCLE:
          sprintf(message, "DSP Send requires 96 tester cycles between SELECT and DSP Send micro instruction.");
	   break;
       case ERR_INVAILD_NEXT_SEND_USAGE:
          sprintf(message, "The NEXT micro instruction for SendRefs can only be combined with the RPT micro-instruction.");
	  break;
       case ERR_CAPTURE:
	   sprintf(message, "Pin \'%s\' is declared in multiple Capture Refs. A pin can not participate in more than one Capture Ref declaration.", errMsg2.c_str());
	   break;
       case ERR_DSP_INIT:
          sprintf(message, "Only one SELECT micro instruction is allowed in a single pattern.");
	   break;
       case ERR_LOOP_NEST:
          sprintf(message, "Invalid Loop nesting.  Nesting of depth 2 is all that is currently supported.");
	   break;
       case ERR_MISSING_INIT:
          sprintf(message,"DSP Send requires an SELECT at least 96 cycles before the micro instruction.");
	   break;
       case ERR_UNSUPPORTED_INST:
	   sprintf(message, "Micro instruction %s is not supported on this instrument.", errMsg2.c_str());
	   break;
       case ERR_OVERLAPPING_LOOPS:
          sprintf(message,"Unable to resolve loop structures.  Check for missing EndLoop statement or overlapping loops.  Loops may be nested but not overlapping.");
	   break;
       case ERR_LOOP_COUNT:
          sprintf(message, "Illegal loop count seen.  Loop count must be between 2 and 2147483647.");
	   break;
        case ERR_CLOOP_COUNT:
	    sprintf(message, "Loop count must be 0 (for infinite) or between 2 and 2147483647.");
            break;
       case ERR_MATCH_COUNT:
          sprintf(message,"Illegal MatchVector count seen.  A legal MatchVector count is from 1 to 65535.");
	   break;
       case ERR_REPEAT:
          sprintf(message, "Repeat count too large.  Maximum repeat count supported is 2G.");
	   break;
       case ERR_PREVIOUS_LOOPEND:
          sprintf(message,"No micro instruction is allowed on the vector which precedes a ENDLOOP instruction.");
	   break;
       case ERR_PREVIOUS_COND_JUMP:
          sprintf(message,"No micro instruction is allowed on the vector which precedes a CJMP instruction.");
	   break;
       case ERR_PREVIOUS_JUMP:
          sprintf(message,"No micro instruction is allowed on the vector which precedes a JMP instruction.");
	   break;
       case ERR_LOOPA_DUPLICATE:
          sprintf(message,"LoopA is already being used.  Illegal use of LoopA.");
	   break;
       case ERR_LOOPB_DUPLICATE:
          sprintf(message,"LoopB is already being used.  Illegal use of LoopB.");
	   break;
       case ERR_LOOPA_VECTOR_COUNT:
          sprintf(message,"At least 1 vector is required inside LoopA.");
	   break;
       case ERR_LOOPB_VECTOR_COUNT:
          sprintf(message,"At least 1 vector is required inside LoopB.");
	   break;
       case ERR_END_LOOPA:
          sprintf(message, "Mismatched start and end for LoopA/CLoopA micro instruction.");
	   break;
       case ERR_END_LOOPB:
          sprintf(message, "Mismatched start and end for LoopB/CLoopB micro instruction.");
	   break;
       case ERR_FLOG_CAPTURE:
          sprintf(message,"The FLOG micro instruction can not be used in a pattern where Capture references are used.");
	   break;
       case ERR_FLOG_DSP_SEND:
          sprintf(message,"The FLOG micro instruction can not be used in a pattern where Dsp Send references are used.");
	   break;
       case ERR_FIRST_VECTOR:
          sprintf(message,"A JMP instruction is not allowed on the first vector in a pattern.");
	   break;
       case ERR_PREVIOUS_LOOPCPU:
          sprintf(message,"No micro instruction is allowed on the vector which precedes a LOOP_CPU instruction.");
	   break;
       case ERR_END_LOOP_CPU:
          sprintf(message,"The last 2 vectors in a LOOP_CPU/ENDLOOP_CPU construct can not contain micro instructions.");
	   break;
       case ERR_END_LOOP_CPU_VECTOR_COUNT:
          sprintf(message,"At least 2 vectors are required between LOOP_CPU and ENDLOOP_CPU.");
	   break;
       case ERR_NO_BEGIN_LOOP_CPU:
          sprintf(message,"ENDLOOP_CPU micro instruction needs a LOOP_CPU instruction.");
	   break;
       case ERR_PREVIOUS_MATCHVECTOR:
          sprintf(message,"No micro instruction is allowed on the vector which precedes a MATCHVECTOR instruction.");
	   break;
       case ERR_POST_REPEAT_CPU:
             sprintf(message,"At least 1 vector, without a micro-instruction, is required following the RPT_CPU instruction."); 
	     break;
       case ERR_MATCHVECTOR_FIRSTORLAST:
          sprintf(message,"A MATCHVECTOR micro instruction is not allowed on the first or last vector.");
	   break;
       case ERR_PREVIOUS_EVAL:
          sprintf(message,"No micro instruction is allowed on the vector which precedes a COND (F1, F2, F3) micro instruction.");
	   break;
       case ERR_JUMP_IN_LOOP:
         sprintf(message,"JUMP, CJUMP and ENDLOOP_CPU micro instructions are not allowed inside LoopA/LoopB constructs.");
	   break;
       case ERR_CAPTURE_REFS:
          sprintf(message,"Not enough Capture Refs for the vector.  All declared Capture Refs must be applied to the same vector.");
	   break;
       case ERR_FIRST_VECTOR_LOOPCPU:
          sprintf(message,"A LOOP_CPU instruction is not allowed on the first vector of the pattern.");
	   break;
       case ERR_MINIMUM_LOOP_VECTORS:
	   sprintf(message,"The address of the CJMP label must resolve to an address located before the COND <flag> statement to ensure there is a minimum of 3 vectors in the loop.");
	   break;
       case ERR_NESTED_END_LOOP_SPACING:
          sprintf(message,"At least 1 vector, without a micro-instruction, is required between the nested ENDLOOPA and ENDLOOPB instructions.");
	   break;
       case ERR_MICRO_TYPE1_CONFLICT:
          sprintf(message,"The TC_ON/TC_OFF/FAIL_ON/FAIL_OFF micro-instructions cannot be combined with other micro-instructions.");
	   break;
       case ERR_MICRO_TYPE2_CONFLICT:
          sprintf(message,"Illegal combination of TC and FAIL. Only two combinations are allowed: <TC_ON,FAIL_ON> or <TC_OFF,FAIL_OFF>. ");
	   break;
       case ERR_PREVIOUS_2_LOOPEND:
          sprintf(message,"No micro instructions are allowed on the 2 vectors preceding a CENDLOOP instruction.");
	   break;
       case ERR_PREVIOUS_NOT_EVAL:
          sprintf(message,"The CJMP micro instruction requires a COND micro instruction  on the preceeding vector.");
	   break;
       case ERR_KAP_NOT_SUPPORTED:
          sprintf(message,"KAP is not a support pattern type for D96 Digital.");
	   break;
       case ERR_SYNCREF_ONLY:
	   sprintf(message,"Vectors with SyncRefs <%s> can not have any other micro-instructions", errMsg2.c_str());
	   break;
       case ERR_RPTCPU_PREV_STOP:
	   sprintf(message,"RPT_CPU instruction can not be immediately preceded by a STOP_IDLE micro-instruction");
	   break;
        case ERR_INVALID_MTD_INSTR:
            sprintf(message,"<%s> is an invalid micro instruction in a mutli time domain pattern.", errMsg2.c_str());
            break;
       case ERR_REGSEND_REF_NOT_SUPPORTED:
          sprintf(message,"Register send reference is not supported on D96 instrument.");
	   break;
       case ERR_ALIGN_REF_NOT_SUPPORTED:
          sprintf(message,"Align reference is not supported on D96 instrument.");
	   break;
        case WRN_MTD_CJMP:
          sprintf(message,"The conditional micro instruction CJMP will not generate a synchronous event across the multiple time domains when using the CPU to control the condition.");
	  warning = true;
	  break;
       case ERR_PREVIOUS_RPTCPU:
	   sprintf(message,"No micro instruction is allowed on the vector which precedes a RPT_CPU instruction.");
	   break;
       //hnalband: SPR153687
       case ERR_INVALID_SELECT_VALUE:
	   sprintf(message,"Invalid SELECT instruction. Only <SELECT 0> is valid for DPIN.");
	   break;
       
       case ERR_PREV_NOP:
	   sprintf(message,"No micro instructions are allowed on the vector which precedes the <%s> instruction.", errMsg2.c_str());
	   break;

       case ERR_2PREV_NOP:
	   sprintf(message,"No micro instructions are allowed on the 2 vectors which precede the <%s> instruction.", errMsg2.c_str());
	   break;

       case ERR_3PREV_NOP:
	   sprintf(message,"No micro instructions are allowed on the 3 vectors which precede the <%s> instruction.", errMsg2.c_str());
	   break;
	
        case ERR_LABEL_ON_INST:
            sprintf(message,"labels are not allowed on a vector with the <%s> micro-instruction.", errMsg2.c_str());
            break;
   
        case ERR_END_LOOP_MISMATCH:
            sprintf(message,"Missing a beginning LOOP statement for <%s> statement.", errMsg2.c_str());
            break;

        case ERR_EXCEED_MAX_NESTED_LOOP:
            sprintf(message,"Exceed maximum nested loops <%s>.", errMsg2.c_str());
            break;

       case ERR_DATIO_NOT_SUPPORTED:
	    sprintf(message,"DataRatio %s is not currently supported on the D96 instrument.", errMsg2.c_str()); // only DataRatio = 1 is currently supported.
	    break;
	    
       case ERR_SCAN_NO_LABELS:
	   sprintf(message,"labels are not allowed in SCAN patterns.");
	   break;

       default:
          sprintf(message,"Unknown error in pattern translation.");
	  break;
       }

       sprintf(errMsg, "D96 Translation, line %d: %s\n", evo_line_number, (const char*) message);
       return warning;
}


// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------
//virtual
int DMD_Translator::
AddTranslatedLabel(int source_offset, const char* label_name)

{
    return 0;
}

// ------------------------------------------------------------------------------
// Translates a user label (source label) at compile time. Sets the LabelIndex
// data member for the DestLV label, and returns the status.

// ------------------------------------------------------------------------------
// Do a partial translation for the specified vector
// Not Required for Diamond
// ------------------------------------------------------------------------------
int DMD_Translator::
Translate(UTL_TranslationType, int)
{
  return 0;
}

// ------------------------------------------------------------------------------
// Translates a user vector (source vector) at compile time.
// Not Required for Diamond
// ------------------------------------------------------------------------------
int DMD_Translator::
TranslateUserVector(int16_t*, int, const char*, int&)
{
  return 0;
}

// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// Not Required for Diamond
// ------------------------------------------------------------------------------
void DMD_Translator::
ParallelTranslationCompete()
{
#if defined(STAND_ALONE)
    printf("        PatternType = D96 Pattern, NumVecs = %d\n", _destAddr);
#endif
}





