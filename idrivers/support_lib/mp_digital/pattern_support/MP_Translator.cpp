#include "MP_Translator.h"
//#include "MP_PVOB.h"
#include "TS_Pattern.h"
#include <iomanip>
#include <sstream>
#include <stack>
#include <string>

//#define DEBUG_MP_TRANSLATOR        1

using namespace MP_OPCODE;
using namespace PVPG_VECTOR_CACHE;

#if defined(STAND_ALONE)
#endif

#define MAX_LOOP_SIZE         0x7FFFFFFF
const int MinMTDKapCycles = 1;

#define  MAX_KAP_VECTORS 255
#define  MIN_SCAN_ELEMENTS 512
const int MINIMUM_VEC_COUNT = 8;
const int MinMPVectors = 4;


enum {
   ERR_NONE,
   ERR_COND,
   ERR_SET_RESET_FLAG,
   ERR_DSP_SEND,
   ERR_CAPTURE,
   ERR_DSP_INIT,
   ERR_LOOP_NEST,
   ERR_MISSING_INIT,
   ERR_UNSUPPORTED_INST,
   ERR_OVERLAPPING_LOOPS,
   ERR_LOOP_COUNT,
   ERR_CLOOP_COUNT,
   ERR_REPEAT,
   ERR_PREVIOUS_LOOPEND,
   ERR_PREVIOUS_COND_JUMP,
   ERR_PREVIOUS_JUMP,
   ERR_LOOP_DUPLICATE,
   ERR_LOOPA_VECTOR_COUNT,
   ERR_LOOPB_VECTOR_COUNT,
   ERR_END_LOOPA,
   ERR_END_LOOPB,
   ERR_FIRST_VECTOR,
   ERR_PREVIOUS_LOOPCPU,
   ERR_END_LOOP_CPU,
   ERR_END_LOOP_CPU_VECTOR_COUNT,
   ERR_NO_BEGIN_LOOP_CPU,
   ERR_PREVIOUS_EVAL,
   ERR_JUMP_IN_LOOP,
   ERR_CAPTURE_REFS,
   ERR_MINIMUM_LOOP_VECTORS,
   ERR_NESTED_END_LOOP_SPACING,
   ERR_MICRO_TYPE1_CONFLICT,
   ERR_MICRO_TYPE2_CONFLICT,
   ERR_PREVIOUS_2_LOOPEND,
   ERR_PREVIOUS_NOT_EVAL,
   ERR_SYNCREF_ONLY,
   ERR_END_LOOP,
   ERR_PREVIOUS_CLOOPEND,
   ERR_PREVIOUS_COND_JMPKA,
   ERR_JMPKA_IN_LOOP,
   ERR_KAP_EXCEED_MAX_VECTOR_COUNT,
   ERR_SCAN_MIM_SCAN_ELEMENTS,
   ERR_SCAN_MOD_SCAN_ELEMENTS,
   ERR_SCAN_IO_PIN_ERROR,
   ERR_LABEL_ON_CJMP,
   ERR_LABEL_ON_JMP,
   ERR_END_LOOP_MISMATCH,
   ERR_EXCEED_MAX_NESTED_LOOP,
   ERR_EXCEED_MAX_JTC,
   ERR_EXCEED_MAX_NESTED_JSR,
   ERR_EXCEED_MAX_SEND_REF_WF,
   ERR_BOUNDARY_ERR,
   ERR_ILLEGAL_FLAG,
   ERR_MAX_ALIAS_COUNT,
   ERR_NON_BUS_PINS,
   ERR_NON_MOD_LABEL,
   ERR_VECTOR_COUNT_TOO_SMALL,
   ERR_ALIAS_DIRECTION,
   ERR_ALIAS_SOURCE,
   ERR_ALIAS_DATA,
   ERR_REPEAT_INDIRECT,
   ERR_REPEATI_TABLE_TOO_LARGE,
   ERR_PREVIOUS_REPEAT_CPU,
   ERR_END_COND_LOOP,
   ERR_END_BRANCH,
   ERR_ALIGNREF_ONLY,
   ERR_DIFFERENT_SPMATCH_MODES,
   ERR_INVALID_MTD_INSTR,
   WRN_MTD_CJMP,
   ERR_INVALID_MTD_RPT_VALUE,
   ERR_KAP_MTD_FIRST_VEC_NOP,
   ERR_KAP_MTD_CYCLES,
   ERR_REGSEND_REF_NOT_SUPPORTED,
   ERR_DSPSEND_REF_NOT_SUPPORTED,
   ERR_MIN_MP_VECS,
   ERR_INVALID_KAP_RPT_VALUE,
   ERR_LABEL_ON_INST,
   ERR_DATIO_NOT_SUPPORTED,
   ERR_PREV_NOP
};




bool FirstVecInst(UTLPatternMicroInstrData& micro)
{
    bool firstVecInstr = true;
    unsigned int instr = micro.GetInstr();
    unsigned int type1 = (instr & UTL_GENERIC_TYPE1_MASK);
    switch(type1) {
    case UTL_GENERIC_JUMP:
    case UTL_GENERIC_COND_JUMP:
    case UTL_GENERIC_END_LOOPA:
    case UTL_GENERIC_END_LOOPB:
    case UTL_GENERIC_REPEAT_CPU:
    case UTL_GENERIC_START_LOOP_CPU:
    case UTL_GENERIC_END_LOOP_CPU:
    case UTL_GENERIC_STOP_KEEP_ALIVE:
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB: {
	bool jmpToDot = false;
	    if (type1 == UTL_GENERIC_JUMP) {
		std::string jmpLabel = micro.GetLabelName();
		int labelOffset = micro.GetLabelOffset();
		if ( jmpLabel.size() == 0 && labelOffset == 0 ) { 
		    jmpToDot = true;
		}
	    }
	
	if (jmpToDot == false)
	    firstVecInstr = false;
    }
	break;
    }

    return firstVecInstr;
}



MP_Translator::MP_Translator(unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV) :
    UTLBaseTranslator(tId),
    _tId(tId),
    _destLV(dest_LV),
    _srcLV(source_LV),
    _destMPlv(NULL),
    _destAddr(0),
    NumErrors(0),
    numSourceVecs(0),
    numSlices(0),
    mtdType(MP_SingleTimeDomain),
    pattype(UTL_LOGIC_PAT, 0, 1),
    dataRatio(8),
    prevInstIsEval(false),
    lastCondInstr(UnCond),
    vectorHasLabel(false),
    InstIsCEndLoopSEQF(false),
    dataRatioMult(1),
    nextRecordSetFCon(false),
    checkBranchInstrs(false),
    msg(),
    loopLevel(0),
    loopCount(0),
    loopStart(0),
    loopEnd(0)
   
{
}



//                                                      (flag on | flag used)
#define FLAG_F1_MASK    0x00000003   //             0011    (0x1 | 0x2)
#define FLAG_F2_MASK    0x0000000C   //             1100    (0x4 | 0x8)
#define FLAG_F3_MASK    0x00000030   //           110000   (0x10 | 0x20)
#define FLAG_CPU_MASK   0x00000300   //       1100000000  (0x100 | 0x200)
#define FLAG_SEQF_MASK  0x00003000   //     110000000000 (0x1000 | 0x2000)
#define FLAG_CPU_BIT  4
#define FLAG_F1_BIT   5
#define FLAG_F2_BIT   6
#define FLAG_F3_BIT   7
#define FLAG_SEQF_BIT 8

#define FLAG_ON  0x01
#define FLAG_OFF 0x02

// Set up translation for setting the flags.
// More than one flag can be set at a time so have to check them all.
// Torando can't support flags on and off being set at the same time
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


#if !defined(STAND_ALONE)
#include "thread_exception.hxx"
#endif // !defined(STAND_ALONE)

extern bool LtxUseExceptionsInUnitTest;

void MP_Translator::
ReportError(int offset, int& errNum, std::string& msg) 
{
    static char errMsg[256];

    std::string fileName;
    std::string errExtraMsg;
    int srcLineNumber =0;
    _srcLV.GetFileAndLine(offset, fileName, srcLineNumber);
    bool warning = ProcessError(errNum, srcLineNumber, errMsg, msg, errExtraMsg);
    if (warning) {
	UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
    }
    else {
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
#if !defined(STAND_ALONE)
        if (LtxSoftwareUnitTest && LtxUseExceptionsInUnitTest)
            throw LTXC::Exception::ResetExecution();
#endif // !defined(STAND_ALONE)
	NumErrors++; 
    }
    errNum = 0;
}

//-----------------------------------
// Return set of aliases used by the specified pin
//-----------------------------------
bool MP_Translator::
GetAliasesUsed(int pgid, std::set<char>& aliasUsed) 
{
    UTLPatternNamespaceSupport patNameSpace = _srcLV.GetPatternNameSpace();
    bool lstatus = true;
    char alias;
    aliasUsed.clear();
    
    std::set<int> cellIdsUsed;
    lstatus = _srcLV.GetCellIds(pgid,cellIdsUsed);
    
    if (lstatus != true) { 
	return false;
    }
    for (std::set<int>::iterator it=cellIdsUsed.begin(); it!=cellIdsUsed.end(); ++it) {
	alias = patNameSpace.GetAlias(pgid,*it);
	aliasUsed.insert(alias);
    }
    return true;
}


//-----------------------------------
// Check number of aliases per pin.
//-----------------------------------
bool MP_Translator::CheckAliasesPerPin(int &status)
{
    bool doContinue = true;
    int errNum = ERR_NONE;
    int errNum2 = ERR_NONE;
    std::string msg;
    std::string errExtraMsg;
    std::string dirStr;
    std::string sourceStr;
    std::string dataStr;

    std::set<int> cellIdsUsed;
    std::set<char> aliasUsed;
    char alias;
    const char *pinName = NULL;
    
    std::set<int> errorList;
    std::vector<int> pin_list = _destLV.GetPinList();
    int pinSize = pin_list.size();
    
    bool lstatus = true;

    std::string fileName;
    int srcLineNumber = _sourceAddr;
    int address = (_sourceAddr > 0) ? (_sourceAddr-1) : 0;
    _srcLV.GetFileAndLine(address, fileName, srcLineNumber);
    char errMsg[1024];
    char errOut[1024];

    UTLAliasMapSupport aliasMap(-1); // make a new one
    (void)aliasMap.GetNumAliasGroups();  // force cache to reset.

    UTLPatternNamespaceSupport patNameSpace = _srcLV.GetPatternNameSpace();
    UTLAliasMapSupport::UTLAliasInfo aliasInfo;

    for (int i = 0; i < pinSize; i++) {
        int pgid = pin_list[i]; 
        UTLAliasMapSupport aliasMap = patNameSpace.GetAliasMap(pgid);
        if (!aliasMap.Valid()) {
            /* TBD error */
        }
        aliasUsed.clear();
	doContinue = GetAliasesUsed(pgid, aliasUsed);
	if (doContinue == false) {
	    status = -1;
	    break;
	}
        for (std::set<char>::iterator it=aliasUsed.begin(); it!=aliasUsed.end(); ++it) {
            alias = *it;
            aliasInfo = aliasMap.GetAliasInfo(alias);
            switch(aliasInfo.AliasDirection)  {
                case UTLAliasMapSupport::UTL_AM_DIR_BOTH:
                    errNum = ERR_ALIAS_DIRECTION;
                    dirStr = "Both";
                    break;
                default:  // the rest are allowed.
                    break;
            }
            if (errNum == ERR_ALIAS_DIRECTION) {
                pinName = _srcLV.GetPinName(pgid);
                sprintf(errMsg, "\'%c\' on pin %s", alias, pinName);
                ProcessError(errNum, srcLineNumber, errMsg, dirStr, errExtraMsg);
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                errNum = ERR_NONE;
            }
            errNum = ERR_ALIAS_SOURCE;
            switch(aliasInfo.AliasSource) {
                case UTLAliasMapSupport::UTL_AM_SRC_APG:
                    sourceStr =  "APG";
                    break;
                case UTLAliasMapSupport::UTL_AM_SRC_REGSEND:
                    sourceStr =  "REGSEND";
                    break;
                case UTLAliasMapSupport::UTL_AM_SRC_REGSEND_I:
                    sourceStr =  "REGSENDI";
                    break;
                case UTLAliasMapSupport::UTL_AM_SRC_DSPSEND:
                    sourceStr =  "DSPSEND ";
                    break;
                case UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS:
                    sourceStr =  "PREVIOUS";
                    break;
                default:
                    errNum = ERR_NONE;
                    break;
            }
            if ( ( aliasInfo.AliasData > 1 ) || ( aliasInfo.AliasData < -1 ) ) {
                errNum = ERR_ALIAS_DATA;
                char num[10];
                sprintf(num, "%d", aliasInfo.AliasData);
                dataStr = num;
                pinName = _srcLV.GetPinName(pgid);
                sprintf(errMsg, "\'%c\' on pin %s", alias, pinName);
                ProcessError(errNum, srcLineNumber, errMsg, dataStr, errExtraMsg);
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                errNum = ERR_NONE;
            }
            if (errNum == ERR_ALIAS_SOURCE) {
                pinName = _srcLV.GetPinName(pgid);
                sprintf(errMsg, "\'%c\' on pin %s", alias, pinName);
                ProcessError(errNum, srcLineNumber, errMsg, sourceStr, errExtraMsg);
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                errNum = ERR_NONE;
            }
        }
    }
    return doContinue;
}





bool MP_Translator::
CheckScanPin(int scanPinPgid)
{

    enum ScanPinDir_t {
	scanPinDirUndefined,
	scanPinInput,
	scanPinOutput
    };

    bool pinValid = true;
    int errNum = ERR_NONE;
    int errNum2 = ERR_NONE;
    std::string msg;
    std::string errExtraMsg;


    // get the AliasMap support object for this pin
    UTLPatternNamespaceSupport patNameSpace = _srcLV.GetPatternNameSpace();
    UTLAliasMapSupport::UTLAliasInfo aliasInfo;
    UTLAliasMapSupport aliasMap = patNameSpace.GetAliasMap(scanPinPgid);
    std::set<char> aliasUsed;
    bool bstatus =  GetAliasesUsed(scanPinPgid, aliasUsed);
    if (bstatus == false) {
	// need error message for this (it should never happen)
	return false;
    }
    
    ScanPinDir_t scanPinDir = scanPinDirUndefined;

    for (std::set<char>::iterator it=aliasUsed.begin(); it!=aliasUsed.end(); ++it) {
	char alias = *it;
	aliasInfo = aliasMap.GetAliasInfo(alias);
	switch(aliasInfo.AliasDirection)  {
	case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
	    if (scanPinDir == scanPinDirUndefined)
		scanPinDir = scanPinInput;
	    else if (scanPinDir == scanPinOutput) {
		errNum = ERR_SCAN_IO_PIN_ERROR;
		pinValid = false;
	    }
		
	    break;
	case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
	case UTLAliasMapSupport::UTL_AM_DIR_MASK:
	    if (scanPinDir == scanPinDirUndefined)
		scanPinDir = scanPinOutput;
	    else if (scanPinDir == scanPinInput) {
		errNum = ERR_SCAN_IO_PIN_ERROR;
		pinValid = false;
	    }
	    break;
	    
	case UTLAliasMapSupport::UTL_AM_DIR_BOTH:
	    pinValid = false;
	    errNum = ERR_SCAN_IO_PIN_ERROR;
	    break;
	default:  // the rest are allowed.
	    break;
	}

	if (errNum == ERR_SCAN_IO_PIN_ERROR) {


	    const char *pinName = _srcLV.GetPinName(scanPinPgid);
	    char errMsg[1024];
	    sprintf(errMsg, "pin %s", pinName);
	    ProcessError(errNum, -1,  errMsg, "", errExtraMsg);
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    break;
	}
    }
    return pinValid;
}


bool MP_Translator::
CheckScanPins() 
{
    bool doContinue = true;
    std::vector<int> scanPins = _srcLV.GetScanPinList();
    std::vector<int>::iterator scanPinsIter;
    for (scanPinsIter = scanPins.begin(); scanPinsIter != scanPins.end(); scanPinsIter++) {
	bool scanPinValid = CheckScanPin(*scanPinsIter);
	if (scanPinValid == false) {
	    doContinue = false;
	}
    }
    return doContinue;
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


int MP_Translator::AddTranslatedLabel(int source_offset, const char* label_name)
{
    return 0;
}


void MP_Translator::
TranslateVecInstrData( int dataRatio,
		       DataRatioTransType transType,		       
		       std::vector<unsigned int>& prevInsts,
		       bool checkPrevNop,
		       std::vector<MP_InstrDataRec>& VecinstrRecord,
		       bool containsDspCapture,
		       MP_InstrData& microInstr)
{
    static MP_InstrDataRec instrRec;
    _destAddr += dataRatio;

    if (VecinstrRecord.size() == 0) return;

    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    int errNum =0;

    int inst_index = 0;
    if (VecinstrRecord.size() > 1)
	inst_index = VecinstrRecord.size()-1;

    // add the pin reference instructions for this vector
    for (int iindex = 0; iindex < VecinstrRecord.size(); iindex++) {
	if ( containsDspCapture )
	    VecinstrRecord[iindex].SetDataCaptureCtrl(DATA_CAPTURE_CONTROL::CAPTURE_THIS_CYCLE);
    }



    if (dataRatioMult == 1) {
	
    if (VecinstrRecord.size() > 1) {
	// need to change previous micro-instruction(s), this instructions moving up
	int numinstBack = VecinstrRecord.size() -1;
	int vecRecIndex = 0;
	for (; numinstBack > 0 && errNum == 0; numinstBack--) {

	    if (checkPrevNop && (prevInsts[((_sourceAddr-numinstBack) % 10)] != UTL_GENERIC_NOP)) {
		errNum = ERR_PREV_NOP;
	    }
	    else {

		bool status = VecinstrRecord[vecRecIndex].GetOpcode(&destInstr);
		status = VecinstrRecord[vecRecIndex].GetOperand(&operand);
		status = VecinstrRecord[vecRecIndex].GetCondition(&condInstr);
		bool bStatus = microInstr.ChangeLastElement(destInstr, condInstr, operand, _sourceAddr-1, numinstBack);
		if (checkPrevNop == true && bStatus == false)
		    errNum = ERR_PREV_NOP;
		vecRecIndex++;
	    }
	}
    }

    if (nextRecordSetFCon) {  
	// instr following cond SEQF loop needs to turn fail capture back on
	VecinstrRecord[inst_index].SetFailCaptureCtrl(FC_ON_CONTINUOUS);
	nextRecordSetFCon = false;
    }

    if (InstIsCEndLoopSEQF) {
	nextRecordSetFCon = true;
	InstIsCEndLoopSEQF = false;
    }
    
    
    // add the instruction to the microInstr objectl
    microInstr.AddElement(VecinstrRecord[inst_index]);
    }
    else {
	// translate the instruction into the specified data ratio

	int vecRecIndex = 0;
	int num_extra_vecs = dataRatioMult - VecinstrRecord.size();
	if (num_extra_vecs < 1) {
	    num_extra_vecs = 0;
	    int num_prev_vecs = VecinstrRecord.size() - dataRatioMult;
	    for (; num_prev_vecs > 0 && errNum == 0; num_prev_vecs--) {
		
		unsigned int prevSrcAddr = _sourceAddr-((num_prev_vecs-1)/dataRatioMult +1);
		if (checkPrevNop && (prevInsts[prevSrcAddr % 10] != UTL_GENERIC_NOP)) {
		    errNum = ERR_PREV_NOP;
		}
		else {
		    
		    bool status = VecinstrRecord[vecRecIndex].GetOpcode(&destInstr);
		    status = VecinstrRecord[vecRecIndex].GetOperand(&operand);
		    status = VecinstrRecord[vecRecIndex].GetCondition(&condInstr);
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
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetVectorId(_sourceAddr);
	    if ( containsDspCapture )
		instrRec.SetDataCaptureCtrl(DATA_CAPTURE_CONTROL::CAPTURE_THIS_CYCLE);
	}
	
	switch (transType) {
  	   case DataRatioRepeat:
	       for(int drIndex = 0; drIndex < dataRatioMult; drIndex++) {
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


void MP_Translator::
ProcessBlockEnd(std::vector<MP_InstrDataRec>& VecinstrRecord,
		MP_InstrData& microInstr,
		int dataRatio,
		int numLookAheadVecs)

{
    // Because of instruction lookAheads we need to process the first n vectors of the 
    // next block before writing the block. This means the microInstr now has n extra entries
    // This method will remove the extra entries from microInstr, and copy them into the
    // VecinstrRecord parameter.
    
    VecinstrRecord.clear();
    int numToRemove = numLookAheadVecs*dataRatioMult;
    int microInstrIndex = microInstr.GetElemCount() - numToRemove;
    if (numToRemove >= 1) {
	// copy the last (extra elements) of the microInstr to the VecinstrRecord
	for (int lah_index = 0; lah_index < numToRemove; lah_index++) {
	    MP_InstrDataRec& instRec = microInstr[microInstrIndex];
	    VecinstrRecord.push_back(instRec);
	    microInstrIndex++;
	}
    }

    for (int lah_index = 0; lah_index < numToRemove; lah_index++)
	// remove the extra elements for the lookAheadVecs
	microInstr.RemoveLastElement();
    
}

int MP_Translator::
WriteDestBlock(int blockNumber, MP_InstrData& microInstr) 
{

    if ( NumErrors == 0 && microInstr.GetElemCount() > 0 ) {
	int bufSize = microInstr.GetBufSize();   //bytes, necessary to store this object.
	int bufIntSize  = (bufSize + sizeof(unsigned int) - 1) / sizeof(unsigned int);
	bool allocStatus = _destLV.AllocTSBlockData(blockNumber, MP_BLOCK_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if ( allocStatus == false )
	    return UTL_PatternTranslationError;

	allocStatus = _destLV.AllocTSBlockData(blockNumber, MP_BLOCK_DATA, bufSize, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	if ( allocStatus == false )
	    return UTL_PatternTranslationError;
	
	std::vector<unsigned int> dataBuf;
	dataBuf.resize(bufIntSize+1);
	unsigned int* buf = &dataBuf[0];
	
	int ok = 0;
	*buf = bufIntSize +1;
	buf++;
	microInstr.Serialize(buf, 1); 
#ifdef DEBUG_MP_TRANSLATOR
	// Block data is stored in little endian format (lower 32-bit at lower address).
	// bufSize is number of bytes including a uint32 (number of vectors) + bytes of vector data in the block
	// bufSize = (1 + NumVec * 2) * 4 bytes
	unsigned int *p = buf;
	std::cout << std::endl << "Block Data Block# = " << std::dec << blockNumber << ", BufSizeInBytes ((1 + NumVec * 2) * 4) = " << bufSize << std::endl;
	std::cout << "NumVec = " << std::dec << *p << std::endl;
	p++;
	for ( unsigned int i = 0; i < (bufSize - 1) / sizeof(unsigned int); i++ ) {
	    std::cout << std::hex << std::setw(8) << std::setfill('0') << *p << " ";
	    if ( (i % 20) == 19 ) {
		std::cout << std::endl;
	    }
	    p++;
	}
	std::cout << std::endl;
#endif
	bool writeStatus = _destLV.SetTSBlockData(blockNumber, MP_BLOCK_DATA_SIZE, &bufSize, sizeof(int));
	if ( writeStatus == false )
	    return UTL_PatternTranslationError;
       _destMPlv->AddBlockSectionUsed(MP_BLOCK_DATA_SIZE);
	
	writeStatus = _destLV.SetTSBlockData(blockNumber, MP_BLOCK_DATA, buf, bufSize);
	if ( writeStatus == false )
	    return UTL_PatternTranslationError;
       _destMPlv->AddBlockSectionUsed(MP_BLOCK_DATA);
    }
    
    return 0;
}


DataRatioTransType MP_Translator::
TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{

    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioRepeat;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;

    msg = micro.GetInstStr();
    if ( value == 1 ) {  // change to an increment don't allow to be a repeat.
	destInstr = Inc;
	operand = 0;
    } 
    else {
	destInstr = Rpt;
	operand = value-2;
	
	if (micro.ContainsMatchPipeline()) {
	    operand = 0;  // system match pipeline is filled in during load.
	    instrRec.SetContainsMatchPipelineFlag(true);
	}
	
	if ( value > MP_MAX_REPEATI_VALUE ) { // largest allowed on a RPT instr is 2^31-1.
	    errNum = ERR_REPEAT;
	} 
	else if ( operand > MP_MAX_REPEAT_VALUE ) { // can't do more than 2^20 directly.
	    destInstr = IndirRpt;
	    unsigned int rptIIndex = 0;
	    if ( _destMPlv->AddRptIEntry(operand, _destAddr, &rptIIndex) ) {
		if (rptIIndex > MP_RPTI_LOOKUP_LEN) {  // rptI map can only contain 1024 values
		    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		}
		else {
		    operand = rptIIndex;
		}
	    }
	    else  // something else went wrong with inserting in the map.
		errNum = ERR_REPEAT_INDIRECT;
	    
	    if (pattype.GetPatternContent() == UTL_KAP_PAT) {
		errNum = ERR_INVALID_KAP_RPT_VALUE;
	    }
	}
    }

   if (errNum != 0) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    instrRec.SetOperand(operand);
    instrRec.SetOpcode(destInstr);
    instrRec.SetCondition(condInstr);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    return transType;
}


DataRatioTransType MP_Translator::
TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();

    // We need to SetFlag(CPU) on the vector before the RPT_CPU flag
    if (numSlices > 1) {
	errNum = ERR_INVALID_MTD_INSTR;
	ReportError(_sourceAddr, errNum, msg);
    }
    else {
	if (vectorHasLabel) {
	    errNum = ERR_LABEL_ON_INST;
	    ReportError(_sourceAddr, errNum, msg);
	}

	// We need to SetFlag <CPU_FLAG> on the vector before the RPT_CPU flag since user can't set CPU_FLAG through pattern
	instrRec.Clear();
	instrRec.SetOpcode(CondSetFlag);
	instrRec.SetOperand(MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(_sourceAddr-1);
	instrRecs.push_back(instrRec);

	// Now create the RPTI value for an infinite repeat.
	unsigned int operand = 0;
	unsigned int rptIIndex = 0;
	if ( _destMPlv->AddRptIEntry(MP_MAX_32_BIT_VALUE, _sourceAddr, &rptIIndex) ) {
	    if (rptIIndex > MP_RPTI_LOOKUP_LEN) {
		errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		ReportError(_sourceAddr, errNum, msg);
	    }
	    else {
		operand = rptIIndex;
	    }
	}
	else { // something else went wrong with inserting in the map. Error is already reported when adding RPTi to the table
	    errNum = ERR_REPEAT_INDIRECT;
	    ReportError(_sourceAddr, errNum, msg);
	}

	// repeat infinite micro used instead
	instrRec.Clear();
	instrRec.SetOpcode(IndirRpt);
	instrRec.SetOperand(operand);
	instrRec.SetCondition(CPUFlag);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);
    }

   if (errNum != 0) {
       transType = DataRatioTransError;
   }

   
   return transType;
}


DataRatioTransType MP_Translator::
TranslateCond(UTLPatternMicroInstrData& micro, 
	      std::vector<unsigned int>& prevInsts,
	      int nextSrcInst,
	      bool& checkPrevNop,
	      std::vector<MP_InstrDataRec>& instrRecs)
{

    // EVAL opcode is not used for the Tornado hardware even though it was made available for 
    // backward compatability.
    // For the D96, the CJMP needed 3 vectors (NOP, COND and CJMP) for the operation.
    // But the Tornado instruction has an opcode condition field, so the CJMP only needs two
    // vectors (COND and CJMP) for the operation. The condition on <COND> vector is saved to set opcode
    // condition for following branching vector. The <COND> turns into a simple increment.
    // Source  vector                  OpcodeCond              Opcode
    // ==============                  ==========              ======
    // <COND>                         unconditional           Increment
    // <Branching>                    OpCond value          BranchingOpcode

    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    unsigned int value  = micro.GetOperand();

    instrRecs.clear();


    // convert COND to EVAL micro instruction
    operand = TranslateCondition(value, &condInstr);
    if ( operand == -1 ) {
	errNum = ERR_UNSUPPORTED_INST;
    } else {
	prevInstIsEval = true;
	lastCondInstr = condInstr;
	globalData.Cond(true);

	// change orig vector to inc (jmp will be moved here
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);
    }


    if (errNum != 0) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;
}

DataRatioTransType MP_Translator::
TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;
    unsigned int setFlags = 0;


    operand = TranslateFlags(value, setFlags);
    if ( setFlags == FLAG_ON ) {
	destInstr = CondSetFlag;
	if ( (operand & ~MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF) > 0 )  // don't set when only SEQF flag
	    globalData.SetFlag(true);
    } 
    else if ( setFlags == FLAG_OFF) {
	destInstr = CondClearFlag;
	if ( (operand & ~MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF) > 0 )  // don't set when only SEQF flag
	    globalData.ResetFlag(true);
    } 
    else {
	errNum = (operand > 0) ? ERR_SET_RESET_FLAG : ERR_ILLEGAL_FLAG;
    }

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }


    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);
    
    return transType;	

}


DataRatioTransType MP_Translator::
TranslateStartLoop(UTLPatternMicroInstrData& micro, 
		   int& blockNumber,
		   int& blockStartVec,
		   std::vector<int>& blockMicros,
		   std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;
    bool InstIsCLoopSEQF = false;

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }


    bool condLoop = false;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {

    case UTL_GENERIC_START_CLOOPA:
    case UTL_GENERIC_START_CLOOPB:
	condLoop = true;
	break;
    }
    
    errNum = CheckLoopHead(&loopStack, srcInstr, value, &loopLevel, 2, condLoop);
    if (errNum == ERR_NONE) {
	if (value == 0) {
	    // value == 0  is a infinite loop
	    operand = OPERAND_20_BIT_MAX;
	}
	else {
	    operand = (value & OPERAND_20_BIT_MAX) - 2 ;
	}
	
	loopLevel = AddLoop(&loopStack, (srcInstr&UTL_GENERIC_TYPE1_MASK), value, _destAddr, 0);
	if(loopLevel == 1)  {
	    destInstr = MP_OPCODE::FrameLoopStart1;
	    if (condLoop)  
		destInstr = MPLoopStart1[mtdType];
	}
	else if (loopLevel == 2) { //Nested inside of LoopB
	    destInstr = MP_OPCODE::FrameLoopStart2;
	    if (condLoop)
		destInstr = MPLoopStart2[mtdType];
	}
	else {
	    //Throw an exception for now- don't flatten additional loops
	    errNum = ERR_LOOP_NEST;
	}
	
	if (condLoop) {
	    // get the CEndLoop condition
	    CondOpcode CendLoopCond = GetCLoopCondition(srcInstr, _sourceAddr, numSourceVecs, blockNumber, blockStartVec, blockMicros);
	    if (CendLoopCond == SeqF) {
		InstIsCLoopSEQF = true;
	    }
	}
    }
    
    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    
    
    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    if (InstIsCLoopSEQF) {
	instrRec.SetFailCaptureCtrl(FC_LOG_OFF);
    }

    instrRecs.push_back(instrRec);


    return transType;	
}

DataRatioTransType MP_Translator::
TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int srcInstr = micro.GetInstr();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;


    // LOOP_CPU instruction causes the pattern system
    // to enter an infinite pattern loop and sets CPU pattern flag.
    // A NOP (INC) is required preceding LOOP_CPU
    
    if (vectorHasLabel) {
	errNum = ERR_LABEL_ON_INST;
	ReportError(_sourceAddr, errNum, msg);
    }


    if (errNum == ERR_NONE) {
	errNum = CheckLoopHead(&loopStack, srcInstr, value, &loopLevel, 2, true);
	if ( errNum == ERR_NONE ) {
	    loopLevel = AddLoop(&loopStack, (srcInstr&UTL_GENERIC_TYPE1_MASK), value, _destAddr, 0);
	    if(loopLevel > 2)  {
		//Throw an exception for now- don't flatten additional loops
		errNum = ERR_LOOP_NEST;
		ReportError(_sourceAddr, errNum, msg);
	    }
	}
    }


    instrRec.Clear();
    instrRec.SetOpcode(CondSetFlag);
    operand = MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU;
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr-1);
    instrRecs.push_back(instrRec);
    
    instrRec.Clear();
    instrRec.SetOpcode((loopLevel == 1) ? MPLoopStart1[mtdType] : MPLoopStart2[mtdType]);
    instrRec.SetOperand(OPERAND_20_BIT_MAX);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }

    return transType;	
}


DataRatioTransType MP_Translator::
TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;
    unsigned int condInstr = UnCond;

   unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {
	// Tornado supports up to 2 nested loops with upper 12-bit loop count stored as a parameter of LOOPA-B
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
	operand = TranslateCondition(value, &condInstr);
	if ( operand == -1 ||  condInstr < SeqF) {
	    errNum = ERR_UNSUPPORTED_INST;
	    ReportError(_sourceAddr, errNum, msg);
	}
	
	if (condInstr == SeqF) {
	    InstIsCEndLoopSEQF = true;
	}

	if ( (_sourceAddr + 2) >= numSourceVecs ) {   // not on last 2 vectors
	    errNum = ERR_END_COND_LOOP;
	    ReportError(_sourceAddr, errNum, msg);
	}
	else if (_sourceAddr == numSourceVecs -2) {
	    checkBranchInstrs = true;
	}


	globalData.CEndLoop(true);
	break;
    }
	

    if (vectorHasLabel) {
	errNum = ERR_LABEL_ON_INST;
	ReportError(_sourceAddr, errNum, msg);
    }

    if ( GetTopLoopCount(&loopStack, &loopCount) ) {
	if ( CheckLoopEnd(&loopStack, srcInstr, loopCount, &loopLevel) ) {
	    loopCount = loopStack.top().loopCount;
	    loopStart = loopStack.top().loopStart;
	    PopLoop(&loopStack, &loopLevel);    // return loop stack and loop level after removal of current loop from stack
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

	destInstr = (loopLevel == 1) ? CondLoopEnd2 : CondLoopEnd1;
	if ( loopCount > OPERAND_20_BIT_MAX ) { // upper 3 nibbles set at <ENDLOOP>
	    operand = loopCount >> LOOP_HIGH_COUNT_STRAT_BIT;
	} else {
	    if (loopCount == 0) {
		// LoopCount == 0 is an infinite loop
		operand = OPERAND_12_BIT_MAX;
	    }
	    else
		operand = 0;
	}

	// move end loop up one instruction
	instrRec.Clear();
	instrRec.SetOpcode(destInstr);
	instrRec.SetOperand(operand);
	instrRec.SetCondition(condInstr);
	instrRec.SetVectorId(_sourceAddr-1);
	instrRecs.push_back(instrRec);

	// change this instr to inc.
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(_sourceAddr);

	instrRecs.push_back(instrRec);
	
	globalData.AddLoopStartEnd(loopStart, _destAddr-8 );
    }
    else {
	transType = DataRatioTransError;
    }

    return transType;	
}


DataRatioTransType MP_Translator::
TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;

  if ( (_sourceAddr + 2) >= numSourceVecs ) {   // not on last 2 vectors
	errNum = ERR_END_COND_LOOP;
	ReportError(_sourceAddr, errNum, msg);
  } 
  else if (_sourceAddr == numSourceVecs -2) {
      checkBranchInstrs = true;
  }

  if (vectorHasLabel) {
      // error cannot have a label on ENDLOOP_CPU instruction
      errNum = ERR_LABEL_ON_INST;
      ReportError(_sourceAddr, errNum, msg);
  }
    

  
  if ( GetTopLoopCount(&loopStack, &loopCount) ) {
      if ( CheckLoopEnd(&loopStack, UTL_GENERIC_END_LOOP_CPU, OPERAND_12_BIT_MAX, &loopLevel) ) {
	  loopStart = loopStack.top().loopStart;
	  PopLoop(&loopStack, &loopLevel);    // return loop stack and loop level after removal of current loop from stack
      } else {
	  errNum = ERR_END_LOOP_MISMATCH;
	  ReportError(_sourceAddr, errNum, msg);
      }
  } else {
      errNum = ERR_END_LOOP_MISMATCH;
      ReportError(_sourceAddr, errNum, msg);
  }
  
  if (errNum != ERR_NONE && (_sourceAddr - loopStart) < 2) { // need 3 vectors at the very minimum
      errNum = ERR_END_LOOP_CPU_VECTOR_COUNT;
      ReportError(_sourceAddr, errNum, msg);
  } 
  
  destInstr = (loopLevel==0) ? CondLoopEnd1 : CondLoopEnd2;
  
  // move end loop up one instruction
  instrRec.Clear();
  instrRec.SetOpcode(destInstr);
  instrRec.SetOperand(OPERAND_12_BIT_MAX);
  instrRec.SetCondition(CPUFlag);
  instrRec.SetVectorId(_sourceAddr-1);
  instrRecs.push_back(instrRec);
  
  // change instr to inc.
  instrRec.Clear();
  instrRec.SetOpcode(Inc);
  instrRec.SetOperand(0);
  instrRec.SetCondition(UnCond);
  instrRec.SetVectorId(_sourceAddr);
  instrRecs.push_back(instrRec);
  
  globalData.EndLoopCPU(true);

  if (errNum != ERR_NONE) {
      transType = DataRatioTransError;
  }
 
  return transType;
}

DataRatioTransType MP_Translator::
TranslateJumps(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, const std::vector<int>& blockMicros, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;
    unsigned int condInstr = UnCond;
    std::string sJump2Name;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {

    case UTL_GENERIC_COND_JUMP:    // relax restriction on <COND> must precede <CJMP>
	condInstr = lastCondInstr;
	if (!prevInstIsEval) {
	    errNum = ERR_PREVIOUS_NOT_EVAL;
	    ReportError(_sourceAddr, errNum, msg);
	}
	if (numSlices > 1) {
	    errNum = WRN_MTD_CJMP;
	    ReportError(_sourceAddr, errNum, msg);
	}
	break;
    }

    if (checkBranchInstrs) {
	errNum = ERR_END_BRANCH;
	ReportError(_sourceAddr, errNum, msg);
    }
	
    sJump2Name = (char *)micro.GetLabelName();
    bool jmpToDot = false;
    int labelLoc = -1;
    if ( sJump2Name.length() > 0 ) {
	std::vector<std::string > jumpStr;
	jumpStr.push_back(sJump2Name);
	std::map<std::string, unsigned int>::iterator labelIt = m_labelLookup.find(sJump2Name);
	if ( labelIt != m_labelLookup.end() ) {
	    // label is already defined in the pattern, jumping backwards
	    labelLoc = labelIt->second;
	    if  (labelLoc == _sourceAddr)
		jmpToDot = true;
	    
	    if (srcInstr == UTL_GENERIC_COND_JUMP) {
		if (labelLoc == _sourceAddr || labelLoc == _sourceAddr-1) {
		    errNum = ERR_MINIMUM_LOOP_VECTORS;
		    ReportError(_sourceAddr, errNum, msg);
		}
	    }
	}
	else {
	    // insert label if forward searching finds the label
	    // build label table from srcLV object
	    int labelOffset = _srcLV.GetLabelLocation(sJump2Name.c_str());
	    labelLoc = UTLBaseTranslator::_sourceAddr + labelOffset;
	    if ( labelOffset != -1 ) { // found forwarding label
		labelLookup.insert(std::make_pair(sJump2Name, labelLoc));
	    } 
	}
    }
    else
	jmpToDot = true;
	
    // check <JMP .> repeat current vector till stopped/aborted
    if ( errNum == ERR_NONE && jmpToDot ) {    
	
	// repeat infinite micro used instead	    
	instrRec.Clear();
	
	unsigned int rptIIndex = 0;
	if ( _destMPlv->AddRptIEntry(0xFFFFFFFF, _sourceAddr, &rptIIndex) ) {
	    if ( rptIIndex > MP_RPTI_LOOKUP_LEN) {  // rptI map can only contain 1024 values
		errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		ReportError(_sourceAddr, errNum, msg);
	    }
	    else {
		operand = rptIIndex;
	    }
	}
	else { // something else went wrong with inserting in the map. Error is already reported when adding RPTi to the table
	    errNum = ERR_REPEAT_INDIRECT;
	    ReportError(_sourceAddr, errNum, msg);
	}
	
	instrRec.SetOpcode(IndirRpt);
	instrRec.SetOperand(operand);
	instrRec.SetCondition(condInstr);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);
	
    } else {
	if (errNum == ERR_NONE && vectorHasLabel) {
	    // error cannot have a label on JMP instruction
	    errNum = ERR_LABEL_ON_INST;
	    ReportError(_sourceAddr, errNum, msg);
	}
	    
	if (errNum == ERR_NONE && loopLevel > 0 ) {
	    errNum = ERR_JUMP_IN_LOOP;
	    ReportError(_sourceAddr, errNum, msg);
	}
	
	if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
	    if (dataRatio == 1 && (srcInstr == UTL_GENERIC_JUMP  || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND)) {
		checkPrevNop = true;
	    }
	    else
		checkPrevNop = false;
	}

	int cacheNum = 0;
	if ( !_destMPlv->AddJumpTargetCacheLookupEntry((unsigned int)labelLoc, cacheNum) ) {
	    errNum = ERR_EXCEED_MAX_JTC;
	    std::stringstream ss;
	    ss << NUM_JUMP_TGT_CACHE_MAX;
	    ss >> msg;
	}
	operand = cacheNum;

	
	
	// move the jmp instruction up one vector
	instrRec.Clear();
	instrRec.SetOpcode(Jump);
	instrRec.SetOperand(operand);
	instrRec.SetCondition(condInstr);
	instrRec.SetVectorId(_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change this inst to inc
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);
	
	if ( srcInstr == UTL_GENERIC_COND_JUMP )
	    globalData.CondJump(true);
	else
	    globalData.Jump(true);
    }
	

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }
    prevInstIsEval = false;


    return transType;	
}


DataRatioTransType MP_Translator::
TranslateStop(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;
    unsigned int srcInstr = micro.GetInstr();

    if ( srcInstr == UTL_GENERIC_STOP_IDLE ) {
	globalData.AddStopVector(_destAddr);       // save off location
	destInstr = Halt;
    } 
    else {
	globalData.AddStopFailVector(_destAddr);   // save off location
	destInstr = HaltFail;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;	
}

DataRatioTransType MP_Translator::
TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;

    if (vectorHasLabel) {
	errNum = ERR_LABEL_ON_INST;
	ReportError(_sourceAddr, errNum, msg);
    }
    if (checkBranchInstrs) {
	errNum = ERR_END_BRANCH;
	ReportError(_sourceAddr, errNum, msg);
    }
    
    destInstr =  JumpKA;
    operand = 16;  // Cache number used for strictly KA

    if ( _sourceAddr > 0 ) {
	
	// move the jmpka up one vector
	instrRec.Clear();
	instrRec.SetOpcode(JumpKA);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change the instr to a inc
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(_sourceAddr);
	instrRecs.push_back(instrRec);

	globalData.JumpKA(true);
	globalData.AddStopKAVector((_destAddr-8));
    } 

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }

    return transType;	
}

DataRatioTransType MP_Translator::
TranslateMatchInstrs(unsigned int srcInst, unsigned int operand, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int destInstr = Inc;

    switch ( srcInst ) {

    case (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED):
	destInstr = CondClearFlag;
	break;
    case (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF):
	destInstr = CondSetFlag;
	break;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);



    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;	
}


DataRatioTransType MP_Translator::
TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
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

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);


    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
    }

    return transType;	
}

DataRatioTransType MP_Translator::
TranslsateSinglePassMatch(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs)
{

    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    unsigned int value  = micro.GetOperand();
    instrRecs.clear();
    instrRec.Clear();
    
    if (globalData.GetSPMatchMode() != MP_SPMatchNone && globalData.GetSPMatchMode() != (MPSPMatchMode_t)(value&0x3)) {
	// already setup the SPMatchMode and this vector has a different mode, this is an error
	errNum = ERR_DIFFERENT_SPMATCH_MODES;
    }
    else if (globalData.GetSPMatchMode() == MP_SPMatchNone) {
	globalData.SetSPMatchMode((MPSPMatchMode_t)(value&0x3));
    }
    
    globalData.AddMatchVector(_destAddr, 8);
    
    instrRec.Clear();
    instrRec.SetOpcode(SinglePassMatch);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    
    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    
    return transType;	
    
}


DataRatioTransType MP_Translator::
TranslateNop(UTLPatternMicroInstrData& micro, int scanChainLen, std::vector<MP_InstrDataRec>& instrRecs)
{
    static MP_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioRepeat;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int operand = 0;

    if (scanChainLen == 0) {
	if ( numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0 && MP_PatternLV::GetMTDMatchEnableFlag()) {
	    destInstr = CondSetFlag;
	    operand = MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START;
	}
	else {
	    destInstr = Inc;
	    operand = 0;
	}
    }
    else if (scanChainLen/dataRatio <= (MP_MAX_REPEAT_VALUE) ) { 
	destInstr = ScanRpt;
	operand = (scanChainLen/dataRatio)-2;
    }
    else {
	destInstr = ScanIndirRpt;
	operand = (scanChainLen/dataRatio)-2;   // indirection scan repeat required
	unsigned int rptIIndex = 0;
	if (_destMPlv->AddRptIEntry(operand, UTLBaseTranslator::_sourceAddr, &rptIIndex) ) {
	    if (rptIIndex > MP_RPTI_LOOKUP_LEN) {
		errNum = ERR_REPEATI_TABLE_TOO_LARGE;
	    }
	    else {
		operand = rptIIndex;
	    }
	}
	else {
	    errNum = ERR_REPEAT_INDIRECT;
	}
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	ReportError(_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;	
}



// ------------------------------------------------------------------------------
// Do a Full translation. This function performs micro instruction translation
// as well as hardware error checking.
// ------------------------------------------------------------------------------
//virtual
int MP_Translator::Translate()
{
    int status = 0;
    bool bStatus = false;
    bool invalidInstr = false;
    std::vector<unsigned int> instrList(10,0);
    std::vector<std::string > lastLabel;
    DataRatioTransType TransType = DataRatioLast;

    // one micro-instruction can be expanded to 3 worst case;
    int maxMPInstExpansion = 2;
    int errNum = ERR_NONE;

    UTLPatternSupport utlpat = _srcLV.GetParent();
    int domainid = _destLV.GetDomainId();
    UTLPatternType DestPattype = _destLV.GetPatternType();
    dataRatio = DestPattype.GetDataRatio();

    UTLDigitalSlice slice(domainid, dataRatio);

    std::vector<int> destPatPinList = _destLV.GetPinList();  // filtered pin list
    if (destPatPinList.size() == 0) return status;


    if (dataRatio != 8) {
	errNum = ERR_DATIO_NOT_SUPPORTED;
	std::stringstream ss;
	ss << dataRatio;
	ss >> msg;
	ReportError(0, errNum, msg);
	return -1;
    }

    UTL_TranslationType type = (UTL_TranslationType)_destLV.GetTranslationType();
    
    UTLPatternType destPatType = _destLV.GetPatternType();
    dataRatioMult = dataRatio / 8;
    int numLookAheadVecs = (maxMPInstExpansion-1)/dataRatioMult; 

    int iPatType = _srcLV.GetPatternType().GetPatternContent();
    bool isScanPat = (iPatType == UTL_SCAN_PAT) ? true : false;
    boolean doContinue = true;

#if !defined(STAND_ALONE)
    _destMPlv = MP_PatternLVManager::Instance()->GetPatternLVForTranslation(_destLV.GetID());
    if ( type == LV_PatternVecData ) {
        // partial translation vector data changed mark the pattern for reload, this will reload the
        // dirty blocks of the pattern.
	Translate(type, 0);  // for gcov coverage (does nothing).
	doContinue = CheckAliasesPerPin(status);
	if (doContinue && isScanPat)
	    doContinue = CheckScanPins();
	if (doContinue == true) {
	    _destMPlv->SetLoaderStatus(MP_StaleVectors);
	    return UTL_PatternTranslationOK;
	}
	else
	    return UTL_PatternTranslationError;
    }
    else {
        // For anything else - just request setup for re-translation.
        if (type == LV_NoTranslation) {
            // nothing to do for this digital type
            return UTL_PatternTranslationOK;
        }
        else if ( type != LV_CompleteTranslation ) {
            // returning UTL_PatternTranslationRequired from a partial translation forces a complete retranslation.         
            _destLV.ForceRetranslation();
            _destMPlv->SetLoaderStatus(MP_PatternStale); // flag everything stale, we don't know what will change
            return UTL_PatternTranslationRequired;
        }
    }
#endif // !defined(STAND_ALONE)

    int vectorBlockSize = UTLPatternSupport::GetVectorBlockSize();
    int destBlockSize = (vectorBlockSize/dataRatio) * dataRatio;

    int loopCPUstart = -1;

    MP_InstrData microInstr(vectorBlockSize);
    MP_InstrData *pMicroInstr = &microInstr;
    uint32_t InstrDataFlags = 0;
    numSourceVecs = _srcLV.GetPatternSize();
    int numSourceBlocks = _srcLV.GetNumBlocks();

    // create the Generic address cross reference object
    InitTranslation();

    MPLoopStart1[0]  = MP_OPCODE::FrameLoopStart1;
    MPLoopStart1[1]  = MP_OPCODE::FrameLoopStart1;
    MPLoopStart2[0]  = MP_OPCODE::FrameLoopStart2;
    MPLoopStart2[1]  = MP_OPCODE::FrameLoopStart2;
    if (MP_PatternLV::GetMTDMatchEnableFlag()) {
	MPLoopStart1[1] =  MP_OPCODE::FrameLoopStart1MTD;
	MPLoopStart2[1] =  MP_OPCODE::FrameLoopStart2MTD;
    }

    std::string errExtraMsg;

    UTLPatternNamespaceSupport patNameSpace = _srcLV.GetPatternNameSpace();
    UTLDigitalSliceIter sliceIter = patNameSpace.GetDigitalSliceIter();
    numSlices = sliceIter.GetNumSlices();
    mtdType = (numSlices > 1) ? MP_MultiTimeDomain : MP_SingleTimeDomain;


    if (doContinue == true) {
         doContinue = CheckAliasesPerPin(status);
    }

    if (numSourceVecs < MinMPVectors) {
        errNum = ERR_MIN_MP_VECS;
        ReportError(0, errNum, msg);
        doContinue = false;
    }

    pattype = _srcLV.GetPatternType();
    if ( pattype.GetPatternContent() == UTL_KAP_PAT ) {
#ifdef DEBUG_MP_TRANSLATOR
        printf ("MP_Translator::Translate(), KAP pattern type\n");
#endif

        if ( numSourceVecs > MAX_KAP_VECTORS ) {
            errNum = ERR_KAP_EXCEED_MAX_VECTOR_COUNT;
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
            ReportError(0, errNum, msg);
        }

	// Verify the KAP pattern has the minimum number of cycles.
	if (numSlices > 1) {
	    bool required_num_cycles = false;
	    // check cycles between start and end, include cycles for endVec
	    required_num_cycles = utlpat.CheckCyclesBetweenVecs(slice, 0, numSourceVecs-1, MinMTDKapCycles, true);
	    if (required_num_cycles == false) {
		errNum = ERR_KAP_MTD_CYCLES;
		//		msg = (const char*)_srcLV.GetDomainName();
		ReportError(0, errNum, msg);
		doContinue = false;
	    }
	}
    }

    // make sure there is no regSend reference
    if (doContinue) {
	int num_reg_send_refs =  _srcLV.GetNumPinReferences(UTL_PAT_REF_RegSend);
	for (int j = 0; j< num_reg_send_refs; j++) {
	    // check in RegSend ref is used and it contains pins for this PatternLV
	    if(TwoPgidVectorsOverlap(_srcLV.GetPinReferencePinList(UTL_PAT_REF_RegSend, j), destPatPinList)) {
		errNum = ERR_REGSEND_REF_NOT_SUPPORTED;
		ReportError(0, errNum, msg);
	    }
	}
    }

    // make sure there is no DSPSend reference
    if (doContinue) {
	int num_dsp_send_refs =  _srcLV.GetNumPinReferences(UTL_PAT_REF_DSPSend);
	for (int j = 0; j< num_dsp_send_refs; j++) {
	    // check in SendRef is used and it contains pins for this PatternLV
	    if(TwoPgidVectorsOverlap(_srcLV.GetPinReferencePinList(UTL_PAT_REF_DSPSend, j), destPatPinList)) {
		errNum = ERR_DSPSEND_REF_NOT_SUPPORTED;
		ReportError(0, errNum, msg);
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

    // build DSP capture reference index to reference ID table
    std::vector<int> DspCaptureRefIndexToRefId;
    int numDspCaptureRefs = _srcLV.GetNumPinReferences(UTL_PAT_REF_Capture);
    for ( int i = 0; i < numDspCaptureRefs; i++ ) {
        int refid = _srcLV.GetPinReferenceId(UTL_PAT_REF_Capture, i);
        DspCaptureRefIndexToRefId.push_back(refid);
    }

    // build Align reference index to reference ID table
    std::vector<int> AlignRefIndexToRefId;
    int numAlignRefs = _srcLV.GetNumPinReferences(UTL_PAT_REF_Align);
    for ( int i = 0; i < numAlignRefs; i++ ) {
        int refid = _srcLV.GetPinReferenceId(UTL_PAT_REF_Align, i);
        AlignRefIndexToRefId.push_back(refid);
    }

    unsigned int initCycle = 0;
    bool initSeen = false;

    int srcBlockNumber = 0;
    int destBlockNumber = 0;
    int blockOffset = 0;
    int blockStartVec = 0;

    std::vector<int> blockMicros = _srcLV.GetMicroInstrIds(0, true); // get block 0 micro instruction ids
    std::vector<int> blockScanLens = _srcLV.GetScanLengthBlockData(0); 
    int blockSize = blockMicros.size();
    destBlockSize = blockSize;
    int lastVectorInBlock = blockSize - 1;      // 0 based last vector number for block 0
    bool blockBoundary = false;  // keeps track of the first vector into the next block

    //    if (dataRatioMult > 1 && _srcLV.DataRatioAliasesDiffer()) {
    //	CheckDataRatioAliasError(0, blockMicros);
    //    }



    InstIsCEndLoopSEQF = false;    // keep track when a <CENDLOOP SEQF> happens
    nextRecordSetFCon = false;      // CLoop SEQF requires Fail capture to be turned off during loop
    lastCondInstr = UnCond; // the condition instruction portion of the last opcode seen.

    std::string sJump2Name;

    _sourceAddr = 0;
    bool allocStatus = false;
    bool writeStatus = false;
    unsigned int *buf;

    if (isScanPat) {

	int num_scan_elements =_srcLV.GetPatternSize(UTL_ScanBlk);
	if (num_scan_elements < MIN_SCAN_ELEMENTS) {
	    errNum = ERR_SCAN_MIM_SCAN_ELEMENTS;
	    std::stringstream ss;
	    ss << num_scan_elements;
	    ss >> msg;
	    doContinue = false;
	}
	if (num_scan_elements % 8 != 0) {
	    errNum = ERR_SCAN_MOD_SCAN_ELEMENTS;
	    std::stringstream ss;
	    ss << num_scan_elements;
	    ss >> msg;
	    doContinue = false;
	}
	if (doContinue == true) {
	    doContinue = CheckScanPins();
	    if (doContinue == false) {
		return -1;
	    }
	}
    }


    if ( numSourceVecs < (MINIMUM_VEC_COUNT/dataRatio)) {
      errNum = ERR_VECTOR_COUNT_TOO_SMALL;
      char errMsg[200 ];
      std::stringstream ss;
      ss << numSourceVecs;
      ss >> msg;
      doContinue = false;
    }

    bool containsCapture = false;
    std::vector<MP_InstrDataRec> transInstrRecs;

    while ( (_sourceAddr < numSourceVecs) && doContinue ) {
        unsigned int srcInstr = Inc;
	unsigned int value = 0;     // operand

	bool checkPrevNop = true;
	bool fatalVecError = false;
	containsCapture = false;
	bool containsAlignRef = false;
	unsigned int matchInstOperand = 0;
	vectorHasLabel = false;

	// At the src pattern block boundary, this is the first vector of the new block, need to read the 
	// source pattern data for this block.
	if ((_sourceAddr == (lastVectorInBlock + 1)) == true ) {
	    // read the micro-instructions for the next block
	    srcBlockNumber++;
	    blockStartVec = _sourceAddr;
	    blockMicros = _srcLV.GetMicroInstrIds(srcBlockNumber, true);

	    blockScanLens = _srcLV.GetScanLengthBlockData(srcBlockNumber);
	    blockSize = blockMicros.size();
	    lastVectorInBlock += blockSize;

	    //	    if (dataRatioMult > 1 && _srcLV.DataRatioAliasesDiffer()) {
	    //		CheckDataRatioAliasError(_sourceAddr, blockMicros);
	    //	    }
	    
	}

	

	// translate the source vector data 
	blockOffset = _sourceAddr - blockStartVec;
	int microId =  blockMicros[blockOffset];
	UTLPatternMicroInstrData micro = _srcLV.GetMicroInstrData(microId);
	int scanChainLen = 0;
	if (blockScanLens.empty() == false) {
	    scanChainLen = blockScanLens[blockOffset];
	}


	// Process Labels on the vector
	int numLabelsAtVec = _srcLV.GetNumLabels(_sourceAddr);
	char* vecLabel;
	for ( int i = 0; i < numLabelsAtVec; i++ ) {
	    vecLabel = (char *)_srcLV.GetLabel(_sourceAddr, i);
	    if ( vecLabel != NULL ) {
		vectorHasLabel = true;
		lastLabel.push_back(vecLabel);
		
		std::map<std::string, unsigned int>::iterator labelIt = m_labelLookup.find(vecLabel);
		if ( labelIt == m_labelLookup.end() ) {
		    m_labelLookup.insert(std::make_pair(vecLabel, UTLBaseTranslator::_sourceAddr));
		}
	    }
	}

	srcInstr = micro.GetInstr();
	value = micro.GetOperand();
	msg = micro.GetInstStr();

	bool containsSendPipelineConst = micro.ContainsSendPipeline();
	if (containsSendPipelineConst) {
	    msg = "RPT SendPipeline";
	    errNum = ERR_UNSUPPORTED_INST;
	}

	// This is an array where the entries wrap around as we keep track of the 
	// instructions.  No need to keep track of any more then the last 10 at any time.
	// When it fills up it just starts adding at the beginning again.
	instrList[_sourceAddr % 10] = srcInstr;


	if ( micro.IsNOP() == false ) {    // has micro instruction for current source vector
	    
	    if ( numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0) {
		errNum = ERR_KAP_MTD_FIRST_VEC_NOP;
		ReportError(_sourceAddr, errNum, msg);
	    }
	    
	    bool containsNext = micro.ContainsNext();
	    if (containsNext ) {
		std::set<int> used = micro.GetNextUsed();
		if (numDspCaptureRefs > 0) {
		    for (int j = 0; j < numDspCaptureRefs; j++)  {
			int refid = DspCaptureRefIndexToRefId[j];
                        int lrefid = PinRefIdToPinLRefId[refid];			
                        int id = refid;
#if ! (STAND_ALONE)
                        id = lrefid;
#endif // ! (STAND_ALONE)
			if ( used.find(id) != used.end() ) {
			    containsCapture = true;
			}
		    }
		}
	    }

	    bool containsHold = micro.ContainsHold();
	    /*  Supported but nothing to do.
		if (containsHold) {
		msg = micro.GetInstStr();
		errNum = ERR_UNSUPPORTED_INST;
		}
	    */
            
	    if (micro.ContainsResync()) {
		msg = micro.GetInstStr();
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(_sourceAddr, errNum, msg);
	    }

	    if (micro.ContainsStart()) {
		msg = micro.GetInstStr();
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(_sourceAddr, errNum, msg);
	    }

	    if (micro.ContainsTrig()) {
		// validate that the instruction only contains syncrefs and no other
		// micro-instructions.
		if (srcInstr != 0) {
		    errNum = ERR_SYNCREF_ONLY;
		    msg = micro.GetInstStr();
		    ReportError(_sourceAddr, errNum, msg);
		}
	    }

	    if (micro.ContainsAlign()) {
		containsAlignRef = true;
		// validate that the instruction only contains align refs and no other
		// micro-instructions.
		if (srcInstr != 0) {
		    errNum = ERR_ALIGNREF_ONLY;
		    msg = micro.GetInstStr();
		}
		else {
		    std::set<int> alignused  = micro.GetAlignUsed();
		    for (int refIndex = 0 ; refIndex < numAlignRefs; refIndex++) {
			int alignrefid = AlignRefIndexToRefId[refIndex];   
                        int lrefid = PinRefIdToPinLRefId[alignrefid];			
                        int id = alignrefid;
#if !(STAND_ALONE)
                        id = lrefid;
#endif // !defined(STAND_ALONE)
			if ( alignused.find(id) != alignused.end() ) {
#if !(STAND_ALONE)
			    const StringS alignRefName =  _srcLV.GetPinReferenceName(UTL_PAT_REF_Align, refIndex);
			    const char *refName = (const char*)alignRefName;
#else
			    const char *refName =  _srcLV.GetPinReferenceNameByIndex(refIndex);
#endif
			    if (_destMPlv != NULL)
				
				_destMPlv->AddAlignRefLoc(refName, _destAddr);
			}
		    }
		}
	    }
        
	    if (containsCapture) {
		globalData.AddCaptureVector(_destAddr);   // save off location
	    }
        
	    if (errNum == ERR_NONE) {
		errNum = CheckType2Instrs(srcInstr, matchInstOperand);
		if (errNum != 0)
		    ReportError(_sourceAddr, errNum, msg);
	    }
	    

                        

	    
	    if ( _sourceAddr == 0 && FirstVecInst(micro) == false) { // can't be on first vector
		errNum = ERR_FIRST_VECTOR;
		ReportError(_sourceAddr, errNum, msg);
		fatalVecError = true;  // don't check for other errors on this vector
	    }
	    

	    if (fatalVecError == false) {
		std::vector<std::string > labelList;
		
		// validate each micro instruction
		switch ( srcInstr ) {
		case UTL_GENERIC_REPEAT: // for both REPEAT and REPEAT indirect
		    TransType = TranslateRpt(micro, transInstrRecs);  
		    break;
		    
		case UTL_GENERIC_REPEAT_CPU:
		    TransType = TranslateRptCpu(micro, transInstrRecs);  
		    break;

		case UTL_GENERIC_COND:   
		    {
			int nextSrcInst = UTL_GENERIC_NOP;
			if (dataRatioMult == 1) {
			    if (_sourceAddr == lastVectorInBlock) {
				
				// at the end of the source block. if not at the end of the pattern
				// read the next block of the source pattern to get the next micro-instruction
				if (_sourceAddr+1 != numSourceVecs) {
				    // read the source pattern data for the next block
				    blockStartVec = _sourceAddr+1;
				    srcBlockNumber++;
				    blockMicros = _srcLV.GetMicroInstrIds(srcBlockNumber, true);
				    blockScanLens = _srcLV.GetScanLengthBlockData(srcBlockNumber);
				    blockSize = blockMicros.size();
				    lastVectorInBlock += blockSize;
				    //				    if (dataRatioMult > 1 && _srcLV.DataRatioAliasesDiffer()) {
				    //					CheckDataRatioAliasError(_sourceAddr, blockMicros);
				    //				    }
				    
				    int nextMicroId =  blockMicros[0];
				    UTLPatternMicroInstrData nextMicro = _srcLV.GetMicroInstrData(nextMicroId);
				    nextSrcInst = nextMicro.GetInstr();
				}
			    }
			    else {
				// read this next micro instr which is in this block.
				int nextMicroId =  blockMicros[blockOffset+1];
				UTLPatternMicroInstrData nextMicro = _srcLV.GetMicroInstrData(nextMicroId);
				nextSrcInst = nextMicro.GetInstr();
			    }
			}
			
			TransType = TranslateCond(micro, instrList, nextSrcInst, checkPrevNop, transInstrRecs);  
		    }
		    break;
		    
		case UTL_GENERIC_FLAG:  
		case UTL_GENERIC_RESET_FLAG:  
		    TransType = TranslsateSetClrFlags(micro, transInstrRecs);  
		    break;
		    
		    
		case UTL_GENERIC_SINGLE_PASS_MATCH: 
		    TransType = TranslsateSinglePassMatch(micro, transInstrRecs);
		    break;
		    
		case UTL_GENERIC_START_LOOPA: 
		case UTL_GENERIC_START_CLOOPA: 
		case UTL_GENERIC_START_LOOPB: 
		case UTL_GENERIC_START_CLOOPB: 
		    TransType = TranslateStartLoop(micro, srcBlockNumber, blockStartVec, blockMicros, transInstrRecs);  
		    break;
		    
		    
		case UTL_GENERIC_END_CLOOPA:
		case UTL_GENERIC_END_CLOOPB:
		case UTL_GENERIC_END_LOOPA:
		case UTL_GENERIC_END_LOOPB:
		    TransType = TranslateEndLoop(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;
		    
		case UTL_GENERIC_START_LOOP_CPU:
		    TransType = TranslateStartLoopCpu(micro, transInstrRecs);  
		    break;
		    
		case UTL_GENERIC_END_LOOP_CPU:
		    TransType = TranslateEndLoopCpu(micro, transInstrRecs);  
		    break;
		    

		case UTL_GENERIC_JUMP:
		case UTL_GENERIC_COND_JUMP: 
		    TransType = TranslateJumps(micro, instrList, checkPrevNop, blockMicros, transInstrRecs);  
		    break;
                    
		case UTL_GENERIC_STOP_IDLE:
		case UTL_GENERIC_STOP_FAIL:
		    TransType = TranslateStop(micro, transInstrRecs); 
		    break;
		    
		case UTL_GENERIC_STOP_KEEP_ALIVE:   
		    TransType = TranslateStopKA(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;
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
		case UTL_GENERIC_MATCH_VECTOR:
		case UTL_GENERIC_USEQ:
		case UTL_GENERIC_USEQ_END:
		    errNum = ERR_UNSUPPORTED_INST;
		    ReportError(_sourceAddr, errNum, msg);
		    break;


		default:
		    TransType = TranslateType2Type4(micro, transInstrRecs); 
		    break;
		} // end of switch
            }  // end fatalError
	} // end of if contains micro instruction
	else {    // this is NOP
	    TransType = TranslateNop(micro, scanChainLen, transInstrRecs); 
	}
	
	
	// copy the transInstrRecs into the microInstr array
	TranslateVecInstrData(dataRatio, TransType, instrList, checkPrevNop, transInstrRecs,   
			      containsCapture, microInstr);
	
	_sourceAddr++;
	int destOffset = _destAddr/dataRatio;

	// check if at a block boudary, write the block data, for data ratio 1 we need to wait for the vector
	// after the boudary because we might need to modify the last vector of the block before writing the block.
	if ((srcBlockNumber+1 < numSourceBlocks && destOffset > numLookAheadVecs && (((destOffset - numLookAheadVecs) % destBlockSize) == 0)) || _sourceAddr == numSourceVecs) {
	    
	    int numExtraVecs = (microInstr.GetElemCount() % destBlockSize);
	    // end of a block of vectors plus numLookAheadVecs in the next block; update the endof the block
	    // and prepare for the start of the next blocl.
	    ProcessBlockEnd(transInstrRecs, microInstr, dataRatio, numExtraVecs);
	    
	    // write the block data to the DestLV workspace
	    status = WriteDestBlock(destBlockNumber, microInstr);
	    
            // if we are writing the last block let the CloseFile write thw workspace to the file.
            if (numExtraVecs > 0 && NumErrors == 0) {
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
	
	
    } // end of while - loop source vector
    

    if ( doContinue && _destMPlv != NULL && NumErrors == 0) {
        bool allocStatus = _destLV.AllocTSData(MP_PATTERN_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return -1;
	_destMPlv->SetPatternSize(_destAddr);	
	
        allocStatus = _destLV.SetTSData(MP_PATTERN_SIZE, &_destAddr, sizeof(unsigned int));
        if ( !allocStatus ) return -1;
       _destMPlv->AddSectionUsed(MP_PATTERN_SIZE);

        //-----------------------------------
        // write global data to the file
        //-----------------------------------
        // globalData.DebugDump(stdout, 0);
        int numBytes = globalData.GetBufSize();
        allocStatus = _destLV.AllocTSData(MP_GLOBAL_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus )  return -1;
        allocStatus = _destLV.AllocTSData(MP_GLOBAL_DATA, numBytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return -1;

        std::vector<unsigned int> globalBuff;
        globalBuff.resize(numBytes/4+1);

        buf = (unsigned int*)&globalBuff[0];
        globalData.Serialize(buf, true);
        writeStatus = _destLV.SetTSData(MP_GLOBAL_DATA_SIZE, &numBytes, sizeof(int));
        if ( !writeStatus ) return -1;
        _destMPlv->AddSectionUsed(MP_GLOBAL_DATA_SIZE);

        writeStatus = _destLV.SetTSData(MP_GLOBAL_DATA, buf, numBytes);
        if ( !writeStatus ) return -1;
        _destMPlv->AddSectionUsed(MP_GLOBAL_DATA);
#ifdef DEBUG_MP_TRANSLATOR
        std::cout << std::endl << "Global Data: NumBytes = " << std::dec << numBytes << std::endl;
        unsigned int stopVecCnt = buf[1];
        for ( unsigned int i = 0; i < numBytes / sizeof(unsigned int); i++ ) {
            if ( (i % 10) == 0 && i > 0 ) {
                std::cout << std::endl;
            }
            std::cout << std::hex << std::setw(8) << std::setfill('0') << buf[i] << " ";
        }
        std::cout << std::endl;
#endif
	// copy the new global data into the object.
	_destMPlv->DeserializeGlobalData(globalBuff);
        //_destMPlv->DebugDump(stdout, 0);

        //------------------------------------------------
        // Write REPEAT indirect lookup class to the file
        //------------------------------------------------
        std::vector<unsigned int> serializedRptData;
        _destMPlv->SerializeRptIUsageData(serializedRptData);
        int numElements = serializedRptData.size();
        numBytes = numElements*sizeof(unsigned int);
        allocStatus = _destLV.AllocTSData(MP_INDIRECT_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return -1;
        allocStatus = _destLV.AllocTSData(MP_INDIRECT_DATA, numBytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return -1;

        buf = (unsigned int*)&serializedRptData[0];
        writeStatus = _destLV.SetTSData(MP_INDIRECT_DATA_SIZE, &numBytes, sizeof(unsigned int));
        if ( !writeStatus )  return -1;
        if ( _destMPlv->GetNumRptIUsage() > 0)
            _destMPlv->AddSectionUsed(MP_INDIRECT_DATA_SIZE);

        writeStatus = _destLV.SetTSData(MP_INDIRECT_DATA, buf, numBytes);
        if ( !writeStatus ) return -1;
        if ( _destMPlv->GetNumRptIUsage() > 0)
            _destMPlv->AddSectionUsed(MP_INDIRECT_DATA);

#ifdef DEBUG_MP_TRANSLATOR
        std::cout << std::endl << "REPEAT Indirect Lookup Data: NumEntries = " << std::dec << numElements << std::endl;
        for ( unsigned int i = 0; i < numElements ; i++ ) {
            if ( (i % 10) == 0 && i > 0 ) {
                std::cout << std::endl;
            }
            std::cout << buf[i] << " ";
        }
        std::cout << std::endl;
#endif

       //    _destMPlv->DebugDump(stdout, 0);
         
       // write the AlignRefUsage data to the file
       std::vector<int> serialized_align_ref_data;
       _destMPlv->SerializeAlignRefUsageData(serialized_align_ref_data);
       int num_elements = serialized_align_ref_data.size();
       int num_bytes = num_elements*4;
    
       allocStatus = _destLV.AllocTSData(MP_ALIGN_REF_USAGE_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
       if (allocStatus == false)  return -1;
       allocStatus = _destLV.AllocTSData(MP_ALIGN_REF_USAGE_DATA, num_bytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
       if (allocStatus == false)  return -1;

       buf = (unsigned int*)&serialized_align_ref_data[0];
       writeStatus = _destLV.SetTSData(MP_ALIGN_REF_USAGE_DATA_SIZE, &num_bytes, sizeof(int));
       if (writeStatus == false)  return -1;
       if (_destMPlv->GetNumAlignRefUsageLocs() > 0)
           _destMPlv->AddSectionUsed(MP_ALIGN_REF_USAGE_DATA_SIZE);
       writeStatus = _destLV.SetTSData(MP_ALIGN_REF_USAGE_DATA, buf, num_bytes);
       if (writeStatus == false)  return -1;
       if (_destMPlv->GetNumAlignRefUsageLocs() > 0)
           _destMPlv->AddSectionUsed(MP_ALIGN_REF_USAGE_DATA);
       
       //    _destMPlv->DebugDump(stdout, 0);

    }

    // Set the revision number and write the section revision data to the file
    _destMPlv->SetRevNumberFromContents();
    std::vector<unsigned int> revNumData;
    _destMPlv->SerializeRevNumberData(revNumData);
    if (revNumData.size() > 0 ) {
        // write the rev number data to the file
        int revDataSize = revNumData.size();

        bool allocStatus = _destLV.AllocTSData(MP_REVISION_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = _destLV.AllocTSData(MP_REVISION_DATA, revDataSize* sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

	
        allocStatus = _destLV.SetTSData(MP_REVISION_DATA_SIZE, &revDataSize, sizeof(unsigned int));
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = _destLV.SetTSData(MP_REVISION_DATA, revNumData.data(), sizeof(unsigned int)*revDataSize);
        if ( !allocStatus )
            return UTL_PatternTranslationError;
    }

    if ( errNum != ERR_NONE ) {
        int address = (_sourceAddr > 0) ? (_sourceAddr-1) : 0;
	ReportError(address, errNum, msg);
    }

#if defined(STAND_ALONE)
    if ( NumErrors > 0) {
	    _destLV.SetPatternNotUsed();
	    _destMPlv = NULL;  // the dest PatternLV is destructed by SetPatternNotUsed
    }
#endif // defined(STAND_ALONE)

    if ( _destAddr > 0 && NumErrors == 0 )
        status = _destLV.CloseInstrVarFile();

    if (NumErrors > 0)
        status = UTL_PatternTranslationError;

    // clear various tables stored in current pattern LV object
    if (NumErrors == 0 && _destMPlv != NULL) {
	_destMPlv->RemapPattern();
    }

    return status;
}


// ------------------------------------------------------------------------------
// Do a partial translation for the specified vector
// Not Required for DPIN192
// ------------------------------------------------------------------------------
int MP_Translator::Translate(UTL_TranslationType, int)
{
    return 0;
}


// ------------------------------------------------------------------------------
// Translates a user vector (source vector) at compile time.
// Not Required for Diamond
// ------------------------------------------------------------------------------
int MP_Translator::TranslateUserVector(int16_t*, int, const char*, int&)
{
    return 0;
}


// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// Not Required for Diamond
// ------------------------------------------------------------------------------
void MP_Translator::ParallelTranslationCompete()
{
#if defined(STAND_ALONE)
    printf("        PatternType = MP Pattern, NumVecs = %d\n", _destAddr);
#endif
}

bool MP_Translator::ProcessError(int errNum, int evoLineNumber, char* errMsg, const std::string& errMsg2, const std::string &errExtraMsg)
{
    bool warning = false;
    char message[1024];
    switch (errNum) {
        case ERR_COND:
            sprintf(message, "Invalid use of COND micro instruction, The COND micro instruction must be immediately followed by CJMP.");
            break;
        case  ERR_SET_RESET_FLAG:
            sprintf(message, "SETFLAG and RESETFLAG instructions can not be on the same vector.");
            break;
        case ERR_ILLEGAL_FLAG:
            sprintf(message, "Unrecognized flag specified in SETFLAG or RESETFLAG micro instruction.");
            break;
        case ERR_CAPTURE:
            sprintf(message, "Pin \'%s\' is declared in multiple Capture Refs. A pin can not participate in more than one Capture Ref declaration.", errMsg2.c_str());
            break;
        case ERR_LOOP_NEST:
            sprintf(message, "Invalid Loop nesting.  Nesting of depth 2 is all that is currently supported.");
            break;
        case ERR_UNSUPPORTED_INST:
            sprintf(message, "Micro instruction <%s> is not supported on this instrument.", errMsg2.c_str());
            break;
        case ERR_OVERLAPPING_LOOPS:
            sprintf(message,"Unable to resolve loop structures.  Check for missing EndLoop statement or overlapping loops.  Loops may be nested but not overlapping.");
            break;
        case ERR_LOOP_COUNT:
            sprintf(message, "Illegal loop count seen.  Loop count must be between 2 and 2147483647.");
            break;
        case ERR_CLOOP_COUNT:
	    sprintf(message, "Loop count must be 0 (for infinite) or between 2 and 2147483647");
            break;
        case ERR_REPEAT:
            sprintf(message, "Repeat count too large.  Maximum repeat count allowed is 2147483647.");
            break;
        case ERR_REPEAT_INDIRECT:
            sprintf(message, "Problems loading repeat count into the indirect register for micro instruction <%s>.", errMsg2.c_str());
            break;
        case ERR_REPEATI_TABLE_TOO_LARGE:
            sprintf(message, "The internal table containing indirect repeat values has overflowed due to micro instruction <%s>.", errMsg2.c_str());
            break;
        case ERR_PREVIOUS_LOOPEND:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a %s instruction.", (errMsg2.size() > 0) ? errMsg2.c_str() : "LOOPEND ");
            break;
        case ERR_PREVIOUS_CLOOPEND:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a %s instruction.", (errMsg2.size() > 0) ? errMsg2.c_str() : "CLOOPEND ");
            break;
        case ERR_PREVIOUS_COND_JUMP:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a CJMP instruction.");
            break;
        case ERR_PREVIOUS_JUMP:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a JMP instruction.");
            break;
        case ERR_LOOP_DUPLICATE:
            sprintf(message,"Invalid nested loops.");
            break;
        case ERR_LOOPA_VECTOR_COUNT:
            sprintf(message,"At least 1 vector is required inside LoopA.");
            break;
        case ERR_LOOPB_VECTOR_COUNT:
            sprintf(message,"At least 1 vector is required inside LoopB.");
            break;
        case ERR_FIRST_VECTOR:
            sprintf(message,"Micro instruction <%s> is not allowed on the first vector in a pattern.", (errMsg2.size() > 0) ? errMsg2.c_str() : "JMP");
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
        case ERR_PREVIOUS_EVAL:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a COND (F1, F2, F3, SEQF) micro instruction.");
            break;
        case ERR_JUMP_IN_LOOP:
            sprintf(message,"JMP, CJMP micro instructions are not allowed inside LoopA/LoopB constructs.");
            break;
        case ERR_CAPTURE_REFS:
            sprintf(message,"Not enough Capture Refs for the vector.  All declared Capture Refs must be applied to the same vector.");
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
            sprintf(message,"No micro instructions are allowed on the 2 vectors preceding a CLOOPEND instruction.");
            break;
        case ERR_PREVIOUS_NOT_EVAL:
            sprintf(message,"The CJMP micro instruction requires a COND micro instruction  on the preceeding vector.");
            break;
        case ERR_KAP_EXCEED_MAX_VECTOR_COUNT:
            sprintf(message,"KAP vector count of <%s> exceeds maximum allowed count of <%d>.", errMsg2.c_str(),MAX_KAP_VECTORS);
            break;
        case ERR_KAP_MTD_FIRST_VEC_NOP:
            sprintf(message,"The first vector in a KAP multiple time domain pattern must be a NOP");
            break;
        case ERR_SCAN_MIM_SCAN_ELEMENTS:
            sprintf(message,"Pattern has %s scan elements, scan patterns must contain at least %d scan elements.", errMsg2.c_str(), MIN_SCAN_ELEMENTS);
            break;
        case ERR_SCAN_MOD_SCAN_ELEMENTS:
            sprintf(message,"Pattern has %s scan elements, scan patterns scan vectors must be a mod 8 length..", errMsg2.c_str());
            break;
        case ERR_SCAN_IO_PIN_ERROR:
            sprintf(message,"Pattern has scan pins switch from input to output, %s ", errMsg);
	    break;
        case ERR_SYNCREF_ONLY:
            sprintf(message,"Vectors with SyncRefs <%s> can not have any other micro instructions", errMsg2.c_str());
            break;
        case ERR_ALIGNREF_ONLY:
            sprintf(message,"Vectors with AlignRefs <%s> can not have any other micro instructions", errMsg2.c_str());
            break;
        case ERR_LABEL_ON_CJMP:
            sprintf(message,"An unresolved label, \'%s\', was seen on a CJMP micro instruction.", errMsg2.c_str());
            break;
        case ERR_LABEL_ON_JMP:
            sprintf(message,"An unresolved label, \'%s\', was seen on a JMP micro instruction.", errMsg2.c_str());
            break;
        case ERR_END_LOOP_MISMATCH:
            sprintf(message,"Missing a beginning LOOP statement for <%s> statement.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_NESTED_LOOP:
            sprintf(message,"Exceed maximum nested loops <%s>.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_JTC:
            sprintf(message,"Exceed maximum jump target cache blocks <%s>.", errMsg2.c_str());
            break;
        case ERR_BOUNDARY_ERR:
            sprintf(message,"The <%s> micro instruction is not on a modulo %s boundary.", errMsg2.c_str(), errExtraMsg.c_str());
            break;
        case  ERR_DSP_SEND:
            sprintf(message, "DSP Send References are not supported on this instrument.");
            break;
        case  ERR_MAX_ALIAS_COUNT:
            sprintf(message, "The MP instrument has a limit of 5 aliases per pin.\n %s", errMsg2.c_str());
            break;
        case  ERR_NON_BUS_PINS:
            sprintf(message, "The MP instrument requires all pins be contained within buses.%s", errMsg2.c_str());
        break;    
        case ERR_LABEL_ON_INST:
            sprintf(message,"labels are not allowed on a vector with a %s micro-instruction.", errMsg2.c_str());
            break;
        case  ERR_NON_MOD_LABEL:
            sprintf(message, "The label '%s' is not on a modulo %s vector.", errMsg2.c_str(), errExtraMsg.c_str());
        break;    
        case  ERR_VECTOR_COUNT_TOO_SMALL:
            sprintf(message, "There must be at least 32 vectors in the pattern.");
            break;
        case  ERR_ALIAS_DIRECTION:
            sprintf(message, "Alias character %s has an AliasMap direction of \"%s\" which is unsupported on the MP instrument.", errMsg, errMsg2.c_str());
            break;
        case  ERR_ALIAS_SOURCE:
            sprintf(message, "Alias character %s has an AliasMap source of \"%s\" which is unsupported on the MP instrument.", errMsg, errMsg2.c_str());
            break;
        case  ERR_ALIAS_DATA:
            sprintf(message, "Alias character %s has an AliasMap data of \"%s\" which is unsupported on the MP instrument.", errMsg, errMsg2.c_str());
            break;
        case ERR_PREVIOUS_REPEAT_CPU:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a RPT_CPU instruction.");
            break;
        case ERR_END_BRANCH:
            sprintf(message,"%s is a branching instruction which is not allowed on the last 2 vectors of the pattern.", errMsg2.c_str());
            break;
        case ERR_END_COND_LOOP:
            sprintf(message,"A minimum of two non-branching micro instructions are required after the %s instruction seen at the end of the pattern.", errMsg2.c_str());
            break;
        case ERR_DIFFERENT_SPMATCH_MODES:
            sprintf(message,"The pattern contains more that one SPMATCH mode, all SPMATCH micro-instructions must use the same mode in the pattern.");
	break;
        case ERR_INVALID_MTD_INSTR:
            sprintf(message,"%s is an invalid micro instruction in a mutliple time domain pattern.", errMsg2.c_str());
            break;
        case WRN_MTD_CJMP:
            sprintf(message,"The conditional micro instruction CJMP will not generate a synchronous event across the multiple time domains when using the CPU to control the condition.");
	    warning = true;
            break;
       case ERR_INVALID_MTD_RPT_VALUE:
            sprintf(message,"Invalid RPT value,  %s is not supported in a MultiTimeDomain pattern.", errMsg2.c_str());
	    break;	    
        case ERR_KAP_MTD_CYCLES:
            sprintf(message,"MP: The Keep Alive pattern does not have the minimum number of cycles for multiple time domain (%d cycles required).",MinMTDKapCycles);
	    //            sprintf(message,"MP: The Keep Alive pattern for Domain %s does not have the minimum number of cycles for multiple time domain (%d cycles required).", errMsg2.c_str(), MinMTDKapCycles);
	    break;
       case ERR_REGSEND_REF_NOT_SUPPORTED:
          sprintf(message,"Register send reference is not supported on MP instrument.");
	   break;
       case ERR_DSPSEND_REF_NOT_SUPPORTED:
          sprintf(message,"DSP send Reference is not supported on MP instrument.");
	   break;
       case ERR_MIN_MP_VECS:
          sprintf(message,"The minimum number of vectors for the MP instrument is 4.");
          break;
        case ERR_INVALID_KAP_RPT_VALUE:
            sprintf(message,"Invalid RPT value, the maximum value in Kap pattern is %d.", 0xFFFFF);
	    break;
       case ERR_DATIO_NOT_SUPPORTED:
	    sprintf(message,"DataRatio %s is not currently supported on the MP instrument.", errMsg2.c_str()); // only DataRatio = 8 is currently supported.
	   break;
        case ERR_PREV_NOP:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a %s instruction.", errMsg2.c_str());
            break;

        default:
            sprintf(message,"Unknown error in pattern translation.");
            break;
    }

    if (evoLineNumber >= 0)
	sprintf(errMsg, "MP Translation, line %d: %s\n", evoLineNumber, (const char*) message);
    else
	sprintf(errMsg, "MP Translation, %s\n",(const char*) message);
    return warning;
}

void MP_Translator::InitTranslation()
{
    _destMPlv = MP_PatternLVManager::Instance()->GetPatternLVForTranslation(_destLV.GetID());
    if ( _destMPlv != NULL )
        _destMPlv->InitTranslation();
}

// Set up translation for setting the flags.
// More than one flag can be set at a time so have to check them all.
// We can't support flags on and off being set at the same time
// so we have to error for this situation.
//  Bit 0 and 1 are reserved.
// SEQ_STAT_FLG Flag register bits:
//   8  7654 3210
//   1  1111 1111
// bit 8 is set for SEQF
// bit 7 is set for F3
// bit 6 is set for F2
// bit 5 is set for F1
// bit 4 is set for CPU
// bit 3 is set for IFAIL
// bit 2 is set for TCI
// bit 1 is set for Match
// bit 0 is set for FrmStart
int MP_Translator::TranslateFlags(unsigned int value, unsigned int& set_flag)
{
    int result = 0;
    int flag_on = 0;
    int flag_used = 0;
    int ret_value = 0;

    // Look at FLAG1
    // Pick off bits 0,1
    result = FLAG_F1_MASK & value;
    flag_on = result & 0x1;
    flag_used = (result & 0x02) >> 1;
    if (flag_used) {
        ret_value |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1;  // program bit 5
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

       // Look at FLAG2
    // Pick off bits 2,3
    result = FLAG_F2_MASK & value;
    flag_on = (result & 0x4) >> 2;
    flag_used = (result & 0x8) >> 3;
    if (flag_used) {
        ret_value |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2;  // program bit 6
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

    // Look at FLAG3
    // Pick off bits 4,5
    result = FLAG_F3_MASK & value;
       flag_on = (result & 0x10) >> 4;
       flag_used = (result & 0x20) >> 5;
       if (flag_used) {
           ret_value |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3;  // program bit 7
           set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
       }

       // Look at SEQF
       // Pick off bits 10,11
       result = FLAG_SEQF_MASK & value;
       flag_on = (result & 0x1000) >> 12;
       flag_used = (result & 0x2000) >> 13;
       if (flag_used) {
           ret_value |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF;  // program bit 8
           set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
       }

       return ret_value;
}


bool ContainsCEndLoop(const UTLPatternMicroInstrData& microInst)
{
    bool contains_cendloop = false;
    unsigned int type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
    if ((type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
        (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH))
        contains_cendloop = true;
    return contains_cendloop;
}


MP_OPCODE::CondOpcode MP_Translator::
GetCLoopCondition(unsigned int srcInstr, 
		  unsigned int srcAddr, 
		  unsigned int patSize,
		  int block, 
		  int startBlockVec,
		  std::vector<int>& blockMicros)
{
    CondOpcode condition = UnCond;
    int blockSize = blockMicros.size();
    int lastVectorInBlock = startBlockVec+blockSize-1;
    std::vector<int>* microInstrs = &blockMicros;
    // find the endLoop instruction that macthes the loop srcInstr
    bool endLoopFound = false;
    UTLPatternMicroInstrData microData;
    std::vector<int> bMicros;
    int blockNumber = block;
    for (int vecOffset = srcAddr+1; vecOffset < patSize && endLoopFound == false; vecOffset++) {
	int blockOffset = vecOffset - startBlockVec;
	if (vecOffset == lastVectorInBlock+1) {
	    bMicros = _srcLV.GetMicroInstrIds(blockNumber+1, true);
	    blockSize = bMicros.size();
	    microInstrs = &bMicros;
	    startBlockVec = vecOffset;
	    lastVectorInBlock += blockSize;
	    blockNumber++;
	    blockOffset = 0;
	}
	unsigned int targetInstrId = (*microInstrs)[blockOffset];
	microData = _srcLV.GetMicroInstrData(targetInstrId);
	if (ContainsCEndLoop(microData)) {
	    // check to see that this matches the start cloop instr
	    unsigned int targetInstr = microData.GetInstr();
	    switch (srcInstr) {
	    case UTL_GENERIC_START_CLOOPA: 
		if (targetInstr == UTL_GENERIC_END_CLOOPA)
		    endLoopFound = true;
		break;
	    case UTL_GENERIC_START_CLOOPB: 
		if (targetInstr == UTL_GENERIC_END_CLOOPB)
		    endLoopFound = true;
		break;
	    }
	}
    }
    if (endLoopFound) {
	unsigned int value = microData.GetOperand();
	int flag = 0;
	unsigned int icond = 0;
	flag=TranslateCondition(value, &icond);
	    condition = (MP_OPCODE::CondOpcode)icond;
    }

    return condition;
}


// *pOpcond : opcode condition which is 3-bit wide field in 64-bit instruction
int MP_Translator::TranslateCondition(unsigned int value, unsigned int *pOpCond)
{
    int returnVal = 0;

    *pOpCond = UnCond;
    switch (value) {
        case UTL_COND_SEQF:
                returnVal = FLAG_SEQF_BIT;  // f1 is bit 8 in the register
                *pOpCond = SeqF;
                break;
        case UTL_COND_F1:
                returnVal = FLAG_F1_BIT;  // f1 is bit 5
                *pOpCond = UserFlag1;
                break;
        case UTL_COND_F2:
                returnVal = FLAG_F2_BIT;  // f2 is bit 6 in the register
                *pOpCond = UserFlag2;
                break;
        case UTL_COND_F3:
                returnVal = FLAG_F3_BIT;  // f3 is bit 7 in the register
                *pOpCond = UserFlag3;
                break;
        default:
                returnVal = -1;
                *pOpCond = UnCond;
                break;
    }
    return returnVal;
}


int MP_Translator::
CheckType2Instrs(unsigned int &instr, unsigned int &operand)
{

    unsigned int temp_instr = 0;;
    if ( (instr & UTL_GENERIC_TYPE2_MASK) > 0 )  {
       if ( (instr & UTL_GENERIC_TYPE1_MASK) > 0 )  { // can't have type 1 and 2 together.
           return ERR_MICRO_TYPE1_CONFLICT;
       }
       // Check for Set/Reset combination which is illegal.
       else if ( (instr == (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_DISABLED) )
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
                operand |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
            }
            else if ( (instr & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
            }
	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED ) {
		// set instr to instructions that do a ClearFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED);
                operand |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL;
            }
            else if ( (instr & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL;
            }

	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_MATCH;
            }
          if ( temp_instr != 0 )
              instr  = temp_instr;
       }
    }
    return ERR_NONE;
}


// Check loop restriction, up to 2 nested loops with 32-bit loop count supported.
// Higher 12-bit loop count stored as a parameter with LOOPA~B. Lower 20-bit
// loop count stored as a parameter with ENDLOOPA~B.
// HW limitation check: NOP before JUMP
unsigned int  MP_Translator::
CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, 
	      unsigned int loopInstr,
	      unsigned int loopCnt, 
	      unsigned int *pLoopLevel, 
	      int MaxNestedLoops, 
	      bool condLoop)
{
    unsigned int size = pLoopStack->size();
    *pLoopLevel = size;
    if ( size == MaxNestedLoops) {
        return ERR_EXCEED_MAX_NESTED_LOOP;
    } else if ( loopCnt > OPERAND_31_BIT_MAX || (loopCnt < 0 || loopCnt == 1 || (loopCnt == 0 && condLoop == false))) {
        return (condLoop) ? ERR_CLOOP_COUNT : ERR_LOOP_COUNT;
    } else {
	if (size >0 && loopInstr == pLoopStack->top().instrEnum)
	    return ERR_LOOP_DUPLICATE;
    }
        return ERR_NONE;
}


// check if loop head and loop end match. Return true if find such a match. Otherwise return false;
bool MP_Translator::
CheckLoopEnd(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCnt, unsigned int *pLoopLevel)
{
    unsigned int size = pLoopStack->size();
    unsigned int diff = 0;
    unsigned int headStart = 0;
    unsigned int endStart = 0;

    if ( size > 0 ) {
        LoopStackStruct *pLoopRec = &pLoopStack->top();
        switch ( pLoopRec->instrEnum ) {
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

        diff = pLoopRec->instrEnum - headStart;
        if ( ((loopInstr - endStart) == diff) && (loopCnt <= MAX_MP_LOOP_COUNT) && (loopCnt >= MIN_MP_LOOP_COUNT) ) {
            *pLoopLevel = size;
            return true;
        } else
            return false;

    }
    return false;
}

// Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
// Return loop stack size which represents current loop depth after adding the specified loop.
unsigned int MP_Translator::
AddLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd)
{
    LoopStackStruct aLoop(loopInstr, loopCount, loopStart, loopEnd);
    pLoopStack->push(aLoop);
    return pLoopStack->size();
}

// return nested loop level after pop an element from loop stack.
bool MP_Translator::
PopLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopLevel)
{
    if ( pLoopStack->size() > 0 ) {
        pLoopStack->pop();
        *pLoopLevel = pLoopStack->size();
        return true;
    } else {
        *pLoopLevel = 0;
        return false;
    }
}

bool MP_Translator::
GetTopLoopCount(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopCount)
{
    if ( pLoopStack->size() > 0 ) {
        *pLoopCount = pLoopStack->top().loopCount;
        return true;
    } else {
        *pLoopCount = 0;
        return false;
    }
}

