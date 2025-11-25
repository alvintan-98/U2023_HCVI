#include "GX_Translator.h"
#include "UTLDigitalSupport.h"

#include <iomanip>
#include <sstream>
#include <bitset>

#include <algorithm>    // std::sort

//#define DEBUG_GX_TRANSLATOR            1
//#define DEBUG_GX_PATSEL_TRANSLATOR    1
const int MinMTDKapCycles = 1;

using namespace GX_OPCODE;
using namespace PVPG_VECTOR_CACHE;
using namespace GX_STGPAT;
using namespace GXPat;


std::string GetType1InstrName(unsigned int instr, int value) 
{
    std::string retstr;
    unsigned int type1 = (instr & UTL_GENERIC_TYPE1_MASK);
    switch(type1) {
    case UTL_GENERIC_COND:	retstr ="COND"; break;
    case UTL_GENERIC_ARM:  retstr ="ARM"; break;
    case UTL_GENERIC_JUMP_SUB:  retstr ="JSR"; break;
    case UTL_GENERIC_COND_JUMP_SUB:  retstr ="CJSR"; break;
    case UTL_GENERIC_JUMP:  retstr ="JMP"; break;
    case UTL_GENERIC_COND_JUMP: retstr ="CJMP"; break;
    case UTL_GENERIC_END_LOOPA: retstr ="ENDLOOPA";   break;
    case UTL_GENERIC_END_LOOPB: retstr ="ENDLOOPB";   break; 
    case UTL_GENERIC_END_LOOPC: retstr ="ENDLOOPC";   break;
    case UTL_GENERIC_END_LOOPD: retstr ="ENDLOOPD";   break;
    case UTL_GENERIC_END_LOOPE: retstr ="ENDLOOPE";   break;
    case UTL_GENERIC_END_LOOPF: retstr ="ENDLOOPF";   break;
    case UTL_GENERIC_END_LOOPG: retstr ="ENDLOOPG";   break;
    case UTL_GENERIC_END_LOOPH: retstr ="ENDLOOPH";   break;
    case UTL_GENERIC_SINGLE_PASS_MATCH:  retstr ="SPMATCH";  break;
    case UTL_GENERIC_SELECT:    retstr = "SELECT"; break;
    case UTL_GENERIC_REPEAT:    retstr ="RPT";  break;
    case UTL_GENERIC_START_LOOPA:  retstr ="LOOPA"; break;
    case UTL_GENERIC_START_LOOPB:  retstr ="LOOPB"; break;
    case UTL_GENERIC_START_LOOPC:  retstr ="LOOPC"; break;
    case UTL_GENERIC_START_LOOPD:  retstr ="LOOPD"; break;
    case UTL_GENERIC_START_LOOPE:  retstr ="LOOPE"; break;
    case UTL_GENERIC_START_LOOPF:  retstr ="LOOPF"; break;
    case UTL_GENERIC_START_LOOPG:  retstr ="LOOPG"; break;
    case UTL_GENERIC_START_LOOPH:  retstr ="LOOPH"; break;
    case UTL_GENERIC_LOAD_COUNTERA: retstr ="LCA";  break;
    case UTL_GENERIC_LOAD_COUNTERB: retstr ="LCB";  break;
    case UTL_GENERIC_LOAD_COUNTERC: retstr ="LCC";  break;
    case UTL_GENERIC_LOAD_COUNTERD: retstr ="LCD";  break;
    case UTL_GENERIC_MATCH_VECTOR: retstr ="MATCHVECTOR"; break;
    case UTL_GENERIC_STOP_IDLE:  retstr ="STOP_IDLE";   break;
    case UTL_GENERIC_STOP_FAIL:  retstr ="STOP_FAIL";   break;
    case UTL_GENERIC_REPEAT_CPU: retstr ="RPT_CPU";     break;
    case UTL_GENERIC_START_LOOP_CPU: retstr ="LOOP_CPU";   break;
    case UTL_GENERIC_END_LOOP_CPU:   retstr ="ENDLOOP_CPU";  break;
    case UTL_GENERIC_RET_SUB: retstr ="RET"; break;
    case UTL_GENERIC_COND_RET_SUB: retstr ="CRET"; break;
    case UTL_GENERIC_JUMP_SUB_INDIRECT:  retstr ="JSRI";  break;
    case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:   retstr ="CJSRI"; break;
    case UTL_GENERIC_STOP_KEEP_ALIVE: retstr ="STOP_KA"; break;
    case UTL_GENERIC_END_CLOOPA: retstr ="CENDLOOPA";	break;
    case UTL_GENERIC_END_CLOOPB: retstr ="CENDLOOPB";	break;
    case UTL_GENERIC_END_CLOOPC: retstr ="CENDLOOPC";	break;
    case UTL_GENERIC_END_CLOOPD: retstr ="CENDLOOPD";	break;
    case UTL_GENERIC_END_CLOOPE: retstr ="CENDLOOPE";	break;
    case UTL_GENERIC_END_CLOOPF: retstr ="CENDLOOPF";	break;
    case UTL_GENERIC_END_CLOOPG: retstr ="CENDLOOPG";	break;
    case UTL_GENERIC_END_CLOOPH: retstr ="CENDLOOPH";	break;
    case UTL_GENERIC_START_CLOOPA:  retstr ="CLOOPA"; break;
    case UTL_GENERIC_START_CLOOPB:  retstr ="CLOOPB"; break;
    case UTL_GENERIC_START_CLOOPC:  retstr ="CLOOPC"; break;
    case UTL_GENERIC_START_CLOOPD:  retstr ="CLOOPD"; break;
    case UTL_GENERIC_START_CLOOPE:  retstr ="CLOOPE"; break;
    case UTL_GENERIC_START_CLOOPF:  retstr ="CLOOPF"; break;
    case UTL_GENERIC_START_CLOOPG:  retstr ="CLOOPG"; break;
    case UTL_GENERIC_START_CLOOPH:  retstr ="CLOOPH"; break;

    case UTL_GENERIC_USEQ: retstr = "USEQ"; break;
    case UTL_GENERIC_USEQ_END: retstr = "USEQ_END"; break;
    case UTL_GENERIC_USEQ_FAIL: retstr = "USEQ_FAIL"; break;

    }

    switch(type1) {
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
    case UTL_GENERIC_END_CLOOPC:
    case UTL_GENERIC_END_CLOOPD:
    case UTL_GENERIC_END_CLOOPE:
    case UTL_GENERIC_END_CLOOPF:
    case UTL_GENERIC_END_CLOOPG:
    case UTL_GENERIC_END_CLOOPH:
	switch (value) {
        case UTL_COND_SEQF: retstr += " SEQF"; break;
        case UTL_COND_F1:  retstr += " F1";  break;
        case UTL_COND_F2: retstr += " F2"; break;
        case UTL_COND_F3: retstr += " F3"; break;
	}
    }

    return retstr;
}

std::string GetType2InstrName(unsigned int instr) 
{
    std::string retstr;

    unsigned int type2 = (instr & UTL_GENERIC_TYPE2_MASK);
    if ((type2 & UTL_GENERIC_DCA) == UTL_GENERIC_DCA)
	retstr += "CA--";
    if ((type2 & UTL_GENERIC_DCB) == UTL_GENERIC_DCB) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "CB--";
    }
    if ((type2 & UTL_GENERIC_DCC) == UTL_GENERIC_DCC) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "CC--";
    }
    if ((type2 & UTL_GENERIC_DCD) == UTL_GENERIC_DCD) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "CD--";
    }
    if ((type2 & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "FAIL_ON";
    }
    if ((type2 & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "FAIL_OFF";
    }
    if ((type2 & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "TC_ON";
    }
    if ((type2 & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "TC_OFF";
    }

    if ((type2 & UTL_GENERIC_FLAG) >0) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "SETFLAG";
    }
    
    if ((type2 & UTL_GENERIC_RESET_FLAG ) >0) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "RESETFLAG";
    }

    if ((type2 & UTL_GENERIC_WAIT_USEQ) == UTL_GENERIC_WAIT_USEQ) {
	if (retstr.size() > 0) retstr += ", ";
	retstr += "USEQ_WAIT";
    }

    
    return  retstr;

}


 
bool FirstVecInst(unsigned int instr)
{
    bool firstVecInstr = true;
    unsigned int type1 = (instr & UTL_GENERIC_TYPE1_MASK);
    switch(type1) {
    case UTL_GENERIC_JUMP_SUB:
    case UTL_GENERIC_COND_JUMP_SUB:
    case UTL_GENERIC_JUMP:
    case UTL_GENERIC_COND_JUMP:
    case UTL_GENERIC_END_LOOPA:
    case UTL_GENERIC_END_LOOPB:
    case UTL_GENERIC_END_LOOPC:
    case UTL_GENERIC_END_LOOPD:
    case UTL_GENERIC_END_LOOPE:
    case UTL_GENERIC_END_LOOPF:
    case UTL_GENERIC_END_LOOPG:
    case UTL_GENERIC_END_LOOPH:
    case UTL_GENERIC_REPEAT_CPU:
    case UTL_GENERIC_START_LOOP_CPU:
    case UTL_GENERIC_END_LOOP_CPU:
    case UTL_GENERIC_RET_SUB:
    case UTL_GENERIC_COND_RET_SUB:
    case UTL_GENERIC_JUMP_SUB_INDIRECT:
    case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:
    case UTL_GENERIC_STOP_KEEP_ALIVE:
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
    case UTL_GENERIC_END_CLOOPC:
    case UTL_GENERIC_END_CLOOPD:
    case UTL_GENERIC_END_CLOOPE:
    case UTL_GENERIC_END_CLOOPF:
    case UTL_GENERIC_END_CLOOPG:
    case UTL_GENERIC_END_CLOOPH:
	firstVecInstr = false;
	break;
    }

    return firstVecInstr;
}


bool InstMovesUp(unsigned int instr)
{
    bool movesUp = false;
    unsigned int type1 = (instr & UTL_GENERIC_TYPE1_MASK);
    switch(type1) {
    case UTL_GENERIC_JUMP_SUB:
    case UTL_GENERIC_COND_JUMP_SUB:
    case UTL_GENERIC_JUMP:
    case UTL_GENERIC_COND_JUMP:
    case UTL_GENERIC_END_LOOPA:
    case UTL_GENERIC_END_LOOPB:
    case UTL_GENERIC_END_LOOPC:
    case UTL_GENERIC_END_LOOPD:
    case UTL_GENERIC_END_LOOPE:
    case UTL_GENERIC_END_LOOPF:
    case UTL_GENERIC_END_LOOPG:
    case UTL_GENERIC_END_LOOPH:
    case UTL_GENERIC_RET_SUB:
    case UTL_GENERIC_COND_RET_SUB:
    case UTL_GENERIC_JUMP_SUB_INDIRECT:
    case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
    case UTL_GENERIC_END_CLOOPC:
    case UTL_GENERIC_END_CLOOPD:
    case UTL_GENERIC_END_CLOOPE:
    case UTL_GENERIC_END_CLOOPF:
    case UTL_GENERIC_END_CLOOPG:
    case UTL_GENERIC_END_CLOOPH:
	movesUp = true;
	break;
    }

    return movesUp;
}



GX_Translator::GX_Translator(unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV) :
    UTLBaseTranslator(tId),
    m_tId(tId),
    m_utlpat(),
    m_destLV(dest_LV),
    m_srcLV(source_LV),
    m_pDestGXLV(NULL),
    m_destAddr(0),
    
    numSourceVecs(0),
    numSlices(0),
    isMSPG(false),
    globalData(),
    mtdType(GX_SingleTimeDomain),
    mspgSubLen(0),
    useqStartLoc(0),
    isEndUSeq(false),
    pattype(UTL_END_PATTERN_CONTENT_TYPES, 0, 0),
    dataRatio(1),
    
    loopStack(),
    loopLevel(0),
    loopCount(0),
    loopStart(0),
    loopEnd(0),
    jsrStack(),    // used to deal with nested JSRs
    jsrLevel(0),
    
    // The following variables are used in the translation loop
    vectorHasLabel(false),
    prevInstrEndUseq(false),
    scanChainLength(0),
    msg(),
    NumErrors(0)
    
    
{
}

#if !defined(STAND_ALONE)
#include "thread_exception.hxx"
#endif // !defined(STAND_ALONE)

extern bool LtxUseExceptionsInUnitTest;

void GX_Translator::
ReportError(int offset, int& errNum, std::string& msg) 
{
    static char errMsg[256];

    std::string fileName;
    int srcLineNumber =0;
    m_srcLV.GetFileAndLine(offset, fileName, srcLineNumber);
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
	NumErrors++;
    errNum = 0;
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


bool PinListSubSet(const std::vector<int> &pins, const std::vector<int> &subset_pins)
{
    std::vector<int> lpins = pins;
    std::vector<int> lsubset_pins = subset_pins;
    std::sort(lpins.begin(), lpins.end());
    std::sort(lsubset_pins.begin(), lsubset_pins.end());
    bool subset = std::includes(lpins.begin(), lpins.end(), lsubset_pins.begin(), lsubset_pins.end()); 
    return subset;
}


bool CheckMSPGJmpLoc(int useqStartLoc, const UTLSrcPatVarSupport& srcLV, const std::vector<int>& blockMicros, int jmpLoc)
{
    bool validJmp = true;
    for (int loc = jmpLoc -1; loc >= useqStartLoc && validJmp == true; loc--) {
	int MicroId =  blockMicros[loc];
	UTLPatternMicroInstrData Micro = srcLV.GetMicroInstrData(MicroId);
	unsigned int instr = Micro.GetInstr();
	if (instr == UTL_GENERIC_USEQ_END)
	    validJmp = false;
	else {
	    if (instr == UTL_GENERIC_USEQ && loc > useqStartLoc)
		validJmp = false;
	}

    }
    return validJmp;
}


bool CheckMSPGWftrefs(int useqStartLoc, const UTLSrcPatVarSupport& srcLV, int endUseqLoc)
{
    bool samewftrefs = true;
    std::vector<int> vecids = srcLV.GetVectorIds(0, true);
    std::vector<int> ltogvecids = srcLV.GetLVectorIdToVectorIdLookup();
    unsigned int vecid = vecids[useqStartLoc];
    
    UTLVectorIdSupport vecidSupport(ltogvecids[vecid]);
    UTLWFTNameSupport wftname = vecidSupport.GetWFTName();
    for (int loc = useqStartLoc+1; loc<endUseqLoc && samewftrefs == true; loc++) {
	unsigned int cvecid = vecids[loc];
	UTLVectorIdSupport cvecidSupport(ltogvecids[cvecid]);
	UTLWFTNameSupport Curwftname = cvecidSupport.GetWFTName();
	if (wftname != Curwftname)
	    samewftrefs = false;
    }    

    return samewftrefs;
}


void GetMSPGUSeqPinsPerVec(int block, std::vector<UTLPinListIdSupport> & useqPinsPerVec, const UTLSrcPatVarSupport& srcLV)
{
    useqPinsPerVec.clear();
    std::vector<int> vecids = srcLV.GetVectorIds(block, true);
    std::vector<int> ltogvecids = srcLV.GetLVectorIdToVectorIdLookup();
    std::vector<int>::iterator vecIdIter;
    for (vecIdIter = vecids.begin(); vecIdIter != vecids.end(); vecIdIter++) {
	unsigned int vecid = *vecIdIter;
	UTLVectorIdSupport vecidSupport(ltogvecids[vecid]);
	UTLPinListIdSupport headerId = vecidSupport.GetPinListId();
	useqPinsPerVec.push_back(headerId);
    }
}


 bool CheckMSPGUSeqPins(int useqStartLoc, int endUseqLoc, const std::vector<UTLPinListIdSupport>& pinListPerVec)
{
    bool sameUseqPins = true;
    if (useqStartLoc < 0 || useqStartLoc >= pinListPerVec.size() || endUseqLoc >= pinListPerVec.size())
	return false;

    UTLPinListIdSupport headerId = pinListPerVec[useqStartLoc];
    for (int loc = useqStartLoc+1; loc<endUseqLoc && sameUseqPins == true; loc++) {
	UTLPinListIdSupport curheaderId = pinListPerVec[loc];
	if (headerId != curheaderId)
	    sameUseqPins = false;
    }

    return sameUseqPins;
}


void GX_Translator::
CheckDataRatioAliasError(int blockStartVec, std::vector<int>& blockMicros)
{
    std::map<int, std::vector<int16_t>> vecData;
    int numVecs = 0;
    int srcBlockSize = m_utlpat.GetVectorBlockSize();
    int destBockSize = srcBlockSize/dataRatio;
    int numSrcVecs = blockMicros.size();
    int vec_offset = 0;
    int currentDestBlock = -1;
    std::vector<int> pinList =  m_destLV.GetPinList();
    
    //  check to see if this block contains any RPT or RPT_CPU and check vectors that have
    //  these instructions to make sure the data for each dataRatio index is the same, if not
    //  give an error.
    for (vec_offset =0; vec_offset < numSrcVecs; vec_offset++) {
	int microId =  blockMicros[vec_offset];
	UTLPatternMicroInstrData micro = m_srcLV.GetMicroInstrData(microId);
	int microinst = micro.GetInstr();
	if (microinst == UTL_GENERIC_REPEAT_CPU || microinst ==  UTL_GENERIC_REPEAT) {
	    // found possible error condition, check the vector data for this source vector.
	    // get the location in the data ratio workspace were this data is contained
	    int vec_num = blockStartVec + vec_offset;
	    int dest_block = vec_num/destBockSize;
	    int dest_offset = (vec_num-blockStartVec)*dataRatio;
	    
	    if (dest_block != currentDestBlock) {
		// vector data has not been read in for this block, read the dataRatio vector data for
		// all the pins.
		vecData.clear();
		for (std::vector<int>::iterator piter = pinList.begin(); piter != pinList.end(); piter++) {
		    int pgid = *piter;
		    std::vector<int16_t> pinData;
		    pinData.resize(srcBlockSize);
		    int16_t* data_buffer = pinData.data();
			numVecs = m_srcLV.GetVectorData(dest_block, UTL_NormalBlk, pgid, data_buffer, srcBlockSize, false, true);
		    if (numVecs == -1) {
			std::string errMsg;
			errMsg = "Internal error in DMD_PatternLV::LoadSlice(): Problems encountered in \"GetVectorData\" where there may be an invalid block number, invalid pin, or the buffer may be too small.";
			UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg.c_str());
			return;
		    }
		    vecData[pgid] = pinData;
		}
	    }
	
	    // chcek pin data for this vector to make sure all the data ratio 
	    bool  newPin = true;
	    std::string msg;
	    bool error= false;
	    for (std::vector<int>::iterator piter = pinList.begin(); piter != pinList.end(); piter++) {
		int pgid = *piter;
		newPin = true;
		int16_t cellData = -1;
		std::vector<int16_t>& pinVecData = vecData[pgid];
		if (dest_offset +dataRatio-1 < pinVecData.size()) {
		    for (int offset = 0; offset < dataRatio; offset++) {
			if (newPin){
			    cellData = pinVecData[dest_offset+offset];
			    newPin = false;
			}
			else if (cellData != pinVecData[dest_offset+offset]) {
			    if (error == true)
				msg += ", ";
			    const char* pinName = m_srcLV.GetPinName(pgid);
			    msg += pinName; 
			    error = true;
			    break;
			}
		    }
		}
	    }
	    if (error == true) {
		int errNum = ERR_DATA_RATIO_ALIAS_ERR;
		ReportError (vec_num, errNum, msg);
	    }
	}
    }
}

int GX_Translator::
WriteDestBlock(int dest_block_num, GX_InstrData& microInstr) 
{
    if (NumErrors == 0 &&  microInstr.GetElemCount() > 0 ) {
	int numVecs =  microInstr.GetElemCount();
	//	std::cout << "WriteDestBlock = " << dest_block_num << ". numVecs = " << numVecs << std::endl;

	int bufSize = microInstr.GetBufSize();   //bytes, necessary to store this object.
	int bufIntSize  = (bufSize + sizeof(unsigned int) - 1) / sizeof(unsigned int);
	
	bool allocStatus = m_destLV.AllocTSBlockData(dest_block_num, GX_WS_BLOCK_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
	if ( allocStatus == false )
	    return UTL_PatternTranslationError;
	allocStatus = m_destLV.AllocTSBlockData(dest_block_num, GX_WS_BLOCK_DATA, bufSize, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	if ( allocStatus == false )
	    return UTL_PatternTranslationError;
	
	std::vector<unsigned int> dataBuf;
	dataBuf.resize(bufIntSize+1);
	unsigned int* buf = (unsigned int *)(dataBuf.data());
	
	int ok = 0;
	*buf = bufIntSize +1;
	buf++;
	microInstr.Serialize(buf, 1);  //write to WS
#ifdef DEBUG_GX_TRANSLATOR
	// Block data is stored in little endian format (lower 32-bit at lower address).
	// bufSize is number of bytes including a uint32 (number of vectors) + bytes of vector data in the block
	// bufSize = (1 + NumVec * 2) * 4 bytes
	unsigned int *p = buf;
	std::cout << std::endl << "Block Data Block# = " << std::dec << blockNumber << ", BufSizeInBytes ((1 + NumVec * 2) * 4) = " << bufSize << std::endl;
	std::cout << "NumVec = " << std::dec << *p << std::endl;
	p++;
	
	std::cout << "        64-bit micro instruction displayed as the following bit order with lower 32-bit first" << std::endl;
	std::cout << "        33222222222211111111110000000000 66665555555555444444444433333333" << std::endl;
	std::cout << "        10987654321098765432109876543210 32109876543210987654321098765432" << std::endl;
	
	for ( unsigned int i = 0; i < (bufSize - 1) / sizeof(unsigned int); i++ ) {
	    std::bitset<32> x(*p);
	    if ( (i % 2) == 0 ) {
		std::cout << i/2 << "\t" << x;
	    } else {
		std::cout << " " << x << std::endl;
	    }
	    p++;
	}
	std::cout << std::endl;
#endif
	bool writeStatus = m_destLV.SetTSBlockData(dest_block_num, GX_WS_BLOCK_DATA_SIZE, &bufSize, sizeof(int));
	if ( writeStatus == false )
	    return UTL_PatternTranslationError;
        m_pDestGXLV->AddBlockSectionUsed(GX_WS_BLOCK_DATA_SIZE);
	writeStatus = m_destLV.SetTSBlockData(dest_block_num, GX_WS_BLOCK_DATA, buf, bufSize);
	if ( writeStatus == false )
	    return UTL_PatternTranslationError;
        m_pDestGXLV->AddBlockSectionUsed(GX_WS_BLOCK_DATA);
    }
    return 0;
}


void GX_Translator::
TranslateVecInstrData( int dataRatio,
		       DataRatioTransType transType,		       
		       std::vector<unsigned int>& prevInsts,
		       bool checkPrevNop,
		       std::vector<GX_InstrDataRec>& VecinstrRecord,
		       bool containsDspSend,
		       bool containsRspSend,
		       bool containsDspCapture,
		       GX_InstrData& microInstr)
{
    static GX_InstrDataRec instrRec;
    m_destAddr += dataRatio;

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
	if ( containsDspSend )
	    VecinstrRecord[iindex].SetDspControl(DSPG_CONTROL::NEXT);
	if ( containsRspSend )
	    VecinstrRecord[iindex].SetRspControl(RSPG_CONTROL::NEXT);
	if ( containsDspCapture )
	    VecinstrRecord[iindex].SetDataCaptureControl(DATA_CAPTURE_CONTROL::CAPTURE_THIS_CYCLE);
    }



    if (dataRatio == 1) {
	
    if (VecinstrRecord.size() > 1) {
	// need to change previous micro-instruction(s), this instructions moving up
	int numinstBack = VecinstrRecord.size() -1;
	int vecRecIndex = 0;
	for (; numinstBack > 0 && errNum == 0; numinstBack--) {

	    if (checkPrevNop && (prevInsts[((_sourceAddr-numinstBack) % 10)] != UTL_GENERIC_NOP)) {
		errNum = ERR_PREV_NOP;
	    }
	    else {

		/*bool status =*/ VecinstrRecord[vecRecIndex].GetOpcode(&destInstr);
		/*status =*/ VecinstrRecord[vecRecIndex].GetOperand(&operand);
		/*status =*/ VecinstrRecord[vecRecIndex].GetCondition(&condInstr);
		bool bStatus = microInstr.ChangeLastElement(destInstr, condInstr, operand, UTLBaseTranslator::_sourceAddr-1, numinstBack);
		if (checkPrevNop == true && bStatus == false)
		    errNum = ERR_PREV_NOP;
		vecRecIndex++;
	    }
	}
    }
    
    // add the instruction to the microInstr objectl
    microInstr.AddElement(VecinstrRecord[inst_index]);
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
		    
		    /*bool status =*/ VecinstrRecord[vecRecIndex].GetOpcode(&destInstr);
		    /*status =*/ VecinstrRecord[vecRecIndex].GetOperand(&operand);
		    /*status =*/ VecinstrRecord[vecRecIndex].GetCondition(&condInstr);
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
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    if ( containsDspSend )
		instrRec.SetDspControl(DSPG_CONTROL::NEXT);
	    if ( containsRspSend )
		instrRec.SetRspControl(RSPG_CONTROL::NEXT);
	    if ( containsDspCapture )
		instrRec.SetDataCaptureControl(DATA_CAPTURE_CONTROL::CAPTURE_THIS_CYCLE);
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
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}


void GX_Translator::
ProcessBlockEnd(std::vector<GX_InstrDataRec>& VecinstrRecord,
		GX_InstrData& microInstr,
		int dataRatio,
		int numLookAheadVecs)

{
    // Because of instruction lookAheads we need to process the first n vectors of the 
    // next block before writing the block. This means the microInstr now has n extra entries
    // This method will remove the extra entries from microInstr, and copy them into the
    // VecinstrRecord parameter.
    
    VecinstrRecord.clear();
    int numToRemove = numLookAheadVecs;
    int microInstrIndex = microInstr.GetElemCount() - numToRemove;
    if (numToRemove >= 1) {
	// copy the last (extra elements) of the microInstr to the VecinstrRecord
	for (int lah_index = 0; lah_index < numToRemove; lah_index++) {
	    GX_InstrDataRec& instRec = microInstr[microInstrIndex];
	    VecinstrRecord.push_back(instRec);
	    microInstrIndex++;
	}
    }

    for (int lah_index = 0; lah_index < numToRemove; lah_index++)
	// remove the extra elements for the lookAheadVecs
	microInstr.RemoveLastElement();
    
}




DataRatioTransType GX_Translator::
TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs) 
{

    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioRepeat;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;

    if ( scanChainLength ) {
	instrRec.SetDspControl(DSPG_CONTROL::NEXT);
    }

    
    if ( value == 1 ) {  // change to an increment don't allow to be a repeat.
	destInstr = Inc;
	operand = 0;
    } else {
	destInstr = CondRpt;
	
	if (micro.ContainsSendPipeline()) {
	    instrRec.SetContainsSendPipelineFlag(true);
	}
	
	if (micro.ContainsMatchPipeline()) {
	    instrRec.SetContainsMatchPipelineFlag(true);
	}
	
 	if ( value > GX_MAX_31_BIT_VALUE ) {
	    errNum = ERR_REPEAT;
	} else if ( value > (GX_MAX_20_BIT_VALUE) ) { // RPTI used instead
	    destInstr = CondIndirRpt;
	    unsigned int rptIIndex = 0;
	    
	    if ( m_pDestGXLV->AddRptIEntry(value-2, UTLBaseTranslator::_sourceAddr, &rptIIndex) ) {
		if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
		    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		}
		else {
		    operand = rptIIndex;
		}
	    }
	    else { // something else went wrong with inserting in the map. Error is already reported when adding RPTi to the table
		errNum = ERR_REPEAT_INDIRECT;
	    }
	    
	    if (isMSPG) {
		errNum = ERR_INVALID_MSPG_RPT_VALUE;
	    }

	    if (pattype.GetPatternContent() == UTL_KAP_PAT) {
		errNum = ERR_INVALID_KAP_RPT_VALUE;
	    }
	    
	} else {    // 20-bit repeat
	    operand = value - 2;
	}
    }
    
    if (errNum != 0) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    instrRec.SetOperand(operand);
    instrRec.SetOpcode(destInstr);
    instrRec.SetCondition(condInstr);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

    return transType;
}


DataRatioTransType GX_Translator::
TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{

    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();

    // Restriction for GX still exists: The vector containing a RPT_CPU can't be used as the branch-to address of a JMP, JSR, CJMP, or CJSR.
    // Translator does not know whether it is JMP, JSR, CJMP, or CJSR label or not resolved label. So no restriction check is applied here.

    if ( isMSPG ) {
	errNum = ERR_INVALID_MSPG_INSTR;
    }
    
    if (vectorHasLabel) {
	// error cannot have a label on RPT_CPU instruction
	errNum = ERR_LABEL_ON_INST;
    }
    
    if (numSlices > 1)
	errNum = ERR_INVALID_MTD_INSTR;

    
    // We need to SetFlag <CPU_FLAG> on the vector before the RPT_CPU flag since user can't set CPU_FLAG through pattern
    instrRec.Clear();
    instrRec.SetOpcode(CondSetFlag);
    instrRec.SetOperand(SEQ_STAT_FLG::SEQ_STAT_FLG_CPU);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
    instrRecs.push_back(instrRec);

    unsigned int operand = 0;
    unsigned int rptIIndex = 0;
    if ( m_pDestGXLV->AddRptIEntry(0xFFFFFFFF, UTLBaseTranslator::_sourceAddr, &rptIIndex) ) {
	if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
	    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
	}
	else {
	    operand = rptIIndex;
	}
    }
    else { // something else went wrong with inserting in the map. Error is already reported when adding RPTi to the table
	errNum = ERR_REPEAT_INDIRECT;
    }

    if (errNum != 0) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    // repeat infinite micro used instead
    instrRec.Clear();
    instrRec.SetOpcode(CondIndirRpt);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(CPUFlag);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

    return transType;
}
 
DataRatioTransType GX_Translator::
TranslateCond(UTLPatternMicroInstrData& micro,
	      std::vector<unsigned int>& prevInsts,
	      int nextSrcInstr,
	      bool& checkPrevNop, 
	      std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();

    unsigned int value  = micro.GetOperand();
    //unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    checkPrevNop = false;

    // convert COND to EVAL micro instruction
    //destInstr = Eval;
    operand = TranslateCondition(value, &condInstr);
    if ( operand == -1 ) {
	errNum = ERR_COND;
    } else {

	if (isMSPG && condInstr != SeqF) {
	    errNum = ERR_INVALID_MSPG_INSTR;
	    msg = micro.GetInstStr();
	}
	
	// If COND and CJMP/CJSR/CJSRI/CRET are on consecutive vectors, move <COND> up one vector
	else if (dataRatio == 1 && ((nextSrcInstr == UTL_GENERIC_COND_JUMP) ||
	     (nextSrcInstr == UTL_GENERIC_COND_JUMP_SUB) ||
	     (nextSrcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
	      (nextSrcInstr == UTL_GENERIC_COND_RET_SUB)) ) {
	    
	    if (vectorHasLabel) {
		// error cannot have a label on COND immediately followed by a cjmp, cjsr, cjsri or cret instruction
		errNum = ERR_LABEL_ON_PREV_COND;
	    }
	    
	    if (UTLBaseTranslator::_sourceAddr == 0) {
		errNum = ERR_FIRST_VECTOR;
	    }
	    else {

		if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP && InstMovesUp(prevInsts[((_sourceAddr-1) % 10)]) == false ) {
		    if (dataRatio == 1) {
			checkPrevNop = true;
		    }
		    else
			checkPrevNop = false;
		}

		// move the Eval up one vector
		instrRec.Clear();
		instrRec.SetOpcode(Eval);
		instrRec.SetOperand(operand);
		instrRec.SetCondition(UnCond);
		instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
		instrRecs.push_back(instrRec);

		// change orig vector to inc (jmp will be moved here
		instrRec.Clear();
		instrRec.SetOpcode(Inc);
		instrRec.SetOperand(0);
		instrRec.SetCondition(UnCond);
		instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
		instrRecs.push_back(instrRec);
	    }
	} else {
	    // just an eval by itself
	    instrRec.Clear();
	    instrRec.SetOpcode(Eval);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	    globalData.Cond(true);
	}
    }
    
    if (errNum != 0) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;
}


DataRatioTransType GX_Translator::
TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{


    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    unsigned int setFlags = 0;
    
    operand = TranslateFlags(value, setFlags);
    if ( setFlags == FLAG_ON ) {
	destInstr = CondSetFlag;
	if ( (operand & ~SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF) > 0 )  // don't set when only SEQF flag
	    globalData.SetFlag(true);
    } else if ( setFlags == FLAG_OFF) {
	destInstr = CondClearFlag;
	if ( (operand & ~SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF) > 0 )  // don't set when only SEQF flag
	    globalData.ResetFlag(true);
    } else {
	// Look at CPU
	// Pick off bits 8, 9
	int result = FLAG_CPU_MASK & value;
	int flagOn = (result & 0x100) >> 8;
	int flagUsed = (result & 0x200) >> 9;
	if ( flagUsed ) {
	    msg = "CPU flag";
	    errNum = ERR_FLAG_NOT_SUPPORT;
	} else
	    errNum = ERR_SET_RESET_FLAG;
    }
    
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    
    return transType;	
}


DataRatioTransType GX_Translator::
TranslateStartLoop(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {

    case (UTL_GENERIC_START_LOOPA | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPB | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPC | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPD | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPE | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPF | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPG | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_LOOPH | UTL_GENERIC_WAIT_USEQ):
	{
	    if (isMSPG)
		errNum = ERR_INVALID_MSPG_INSTR;
	    else 
		errNum = ERR_INVALID_USEQ_WAIT_USAGE;
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
	break;

    case UTL_GENERIC_START_CLOOPA:
    case UTL_GENERIC_START_CLOOPB:
    case UTL_GENERIC_START_CLOOPC:
    case UTL_GENERIC_START_CLOOPD:
    case UTL_GENERIC_START_CLOOPE:
    case UTL_GENERIC_START_CLOOPF:
    case UTL_GENERIC_START_CLOOPG:
    case UTL_GENERIC_START_CLOOPH:
    case (UTL_GENERIC_START_CLOOPA | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPB | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPC | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPD | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPE | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPF | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPG | UTL_GENERIC_WAIT_USEQ):
    case (UTL_GENERIC_START_CLOOPH | UTL_GENERIC_WAIT_USEQ):
	condLoop = true;
	// fall through
    case UTL_GENERIC_START_LOOPA:
    case UTL_GENERIC_START_LOOPB:
    case UTL_GENERIC_START_LOOPC:
    case UTL_GENERIC_START_LOOPD:
    case UTL_GENERIC_START_LOOPE:
    case UTL_GENERIC_START_LOOPF:
    case UTL_GENERIC_START_LOOPG:
    case UTL_GENERIC_START_LOOPH:
	{
	    if ( isMSPG ) {
		switch(srcInstr) {
		case UTL_GENERIC_START_LOOPE:
		case UTL_GENERIC_START_LOOPF:
		case UTL_GENERIC_START_LOOPG:
		case UTL_GENERIC_START_LOOPH:
		case UTL_GENERIC_START_CLOOPE:
		case UTL_GENERIC_START_CLOOPF:
		case UTL_GENERIC_START_CLOOPG:
		case UTL_GENERIC_START_CLOOPH:
		case (UTL_GENERIC_START_CLOOPA | UTL_GENERIC_WAIT_USEQ):  // USEQ_WAIT is only valid in PSPG pattern
		case (UTL_GENERIC_START_CLOOPB | UTL_GENERIC_WAIT_USEQ):
		case (UTL_GENERIC_START_CLOOPC | UTL_GENERIC_WAIT_USEQ):
		case (UTL_GENERIC_START_CLOOPD | UTL_GENERIC_WAIT_USEQ):
		case (UTL_GENERIC_START_CLOOPE | UTL_GENERIC_WAIT_USEQ):
		case (UTL_GENERIC_START_CLOOPF | UTL_GENERIC_WAIT_USEQ):
		case (UTL_GENERIC_START_CLOOPG | UTL_GENERIC_WAIT_USEQ):
		case (UTL_GENERIC_START_CLOOPH | UTL_GENERIC_WAIT_USEQ):
		    errNum = ERR_INVALID_MSPG_INSTR;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		    break;
		}
	    }
	    
	    int MaxNestedLoops = PVPG_VECTOR_CACHE::MAX_NESTED_LOOP;
	    if (isMSPG)
		MaxNestedLoops = 4;
	    
	    errNum = CheckLoopHead(&loopStack, value, &loopLevel, MaxNestedLoops, condLoop);
	    if ( errNum == ERR_NONE ) {
		if (value == 0) {
		    // value == 0  is a infinite loop
		    operand = OPERAND_20_BIT_MAX;
		}
		else {
		    operand = (value & OPERAND_20_BIT_MAX) - 2 ;
		}

		loopLevel = AddLoop(&loopStack, (srcInstr&UTL_GENERIC_TYPE1_MASK), value, m_destAddr, 0);
		
		if (condLoop)
		    destInstr = GXLoopStart[mtdType];
		else
		    // FrameStartMTD only is used for conditional loops
		    destInstr = FrameLoopStart;
		
		if (isMSPG == false && ((srcInstr & UTL_GENERIC_WAIT_USEQ) == UTL_GENERIC_WAIT_USEQ)) {
		    // Loop or Cloop with WAITUSEQ modifier changes to FrameLoopHead
		    destInstr = FrameLoopHead;
		}
		
		
	    } else {
		if ( errNum == ERR_EXCEED_MAX_NESTED_LOOP ) {
		    if (isMSPG)
			errNum = ERR_EXCEED_MAX_NESTED_LOOP_MSPG;
		    std::stringstream ss;
		    ss << MaxNestedLoops;
		    ss >> msg;
		}
	    }
	    
	    if (errNum != ERR_NONE) {
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		transType = DataRatioTransError;
	    }
	    

	    instrRec.Clear();
	    instrRec.SetOpcode(destInstr);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	}
	
    }

    return transType;
}


DataRatioTransType GX_Translator::
TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();

    // LOOP_CPU instruction causes the pattern system
    // to enter an infinite pattern loop and sets CPU pattern flag.
    // A NOP is required preceding LOOP_CPU
    
    if ( isMSPG ) {
	errNum = ERR_INVALID_MSPG_INSTR;
    }
    
    // not on last 2 vectors
    if ( (UTLBaseTranslator::_sourceAddr + 2) >= numSourceVecs ) {
	errNum = ERR_LAST_2_VEC;
    }
    
    if (vectorHasLabel) {
	// error cannot have a label on LOOP_CPU instruction
	errNum = ERR_LABEL_ON_INST;
    }
    
    if (errNum == ERR_NONE) {
	errNum = CheckLoopHead(&loopStack, 0, &loopLevel, PVPG_VECTOR_CACHE::MAX_NESTED_LOOP, true);
	if (errNum != ERR_NONE) {
	    std::stringstream ss;
	    ss << PVPG_VECTOR_CACHE::MAX_NESTED_LOOP;
	    ss >> msg;
	}
    }

    instrRec.Clear();
    instrRec.SetOpcode(CondSetFlag);
    instrRec.SetOperand(SEQ_STAT_FLG::SEQ_STAT_FLG_CPU);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
    instrRecs.push_back(instrRec);
    
    instrRec.Clear();
    instrRec.SetOpcode(GXLoopStart[mtdType]);
    instrRec.SetOperand(OPERAND_20_BIT_MAX);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }
    else
	loopLevel = AddLoop(&loopStack, UTL_GENERIC_START_LOOP_CPU, MAX_GX_RPT_COUNT, m_destAddr, 0);


    return transType;
}

DataRatioTransType  GX_Translator::
TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;
    checkPrevNop = true;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {
	// Stinger will support up to 8 nested loops with upper 12-bit loop count stored as a parameter of LOOPA~H.
    case UTL_GENERIC_END_CLOOPA:
    case UTL_GENERIC_END_CLOOPB:
    case UTL_GENERIC_END_CLOOPC:
    case UTL_GENERIC_END_CLOOPD:
    case UTL_GENERIC_END_CLOOPE:
    case UTL_GENERIC_END_CLOOPF:
    case UTL_GENERIC_END_CLOOPG:
    case UTL_GENERIC_END_CLOOPH:
	
	condLoop = true;
	destInstr = CondLoopEnd;
	operand = TranslateCondition(value, &condInstr);
	if ( operand == -1 ||  condInstr < SeqF || condInstr > MspgBsy) {
	    errNum = ERR_COND;
	}
	
	globalData.CEndLoop(true);
	// fall through
    case UTL_GENERIC_END_LOOPA:
    case UTL_GENERIC_END_LOOPB:
    case UTL_GENERIC_END_LOOPC:
    case UTL_GENERIC_END_LOOPD:
    case UTL_GENERIC_END_LOOPE:
    case UTL_GENERIC_END_LOOPF:
    case UTL_GENERIC_END_LOOPG:
    case UTL_GENERIC_END_LOOPH:
	
	if ( isMSPG ) {
	    switch(srcInstr) {
	    case UTL_GENERIC_END_LOOPE:
	    case UTL_GENERIC_END_LOOPF:
	    case UTL_GENERIC_END_LOOPG:
	    case UTL_GENERIC_END_LOOPH:
	    case UTL_GENERIC_END_CLOOPE:
	    case UTL_GENERIC_END_CLOOPF:
	    case UTL_GENERIC_END_CLOOPG:
	    case UTL_GENERIC_END_CLOOPH:
		errNum = ERR_INVALID_MSPG_INSTR;
		break;
	    }
	}
	
	if (isMSPG && condLoop && condInstr != SeqF) {
	    errNum = ERR_INVALID_MSPG_INSTR;
	}
	
	if (vectorHasLabel) {
	    // error cannot have a label on ENDLOOP/CENDLOOP instruction
	    errNum = ERR_LABEL_ON_INST;
	}
	
	if (dataRatio == 1 && (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP) ) {
	    checkPrevNop = true;
	}
	else
	    checkPrevNop = false;

	if ( GetTopLoopCount(&loopStack, &loopCount) ) {
	    if ( CheckLoopEnd(&loopStack, srcInstr, loopCount, &loopLevel) ) {
		loopCount = loopStack.top().loopCount;
		loopStart = loopStack.top().loopStart;
		PopLoop(&loopStack, &loopLevel);    // return loop stack and loop level after removal of current loop from stack
	    } else {
		errNum = ERR_END_LOOP_MISMATCH;
	    }
	} else {
	    errNum = ERR_END_LOOP_MISMATCH;
	}
	
	// Now figure out the specifics of the loop and set up the instructions.
	if ( errNum == ERR_NONE ) {
	    unsigned int hwLoopEndAddr = m_destAddr - 1;

	    destInstr = CondLoopEnd;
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


	    if (condInstr == MspgBsy) {

		// check to make sure the 2 previous vectors are both nops
		if (_sourceAddr > 1 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP || prevInsts[((_sourceAddr-2) % 10)] != UTL_GENERIC_NOP) {
		    errNum = ERR_PREVIOUS_2_LOOPEND;
		    checkPrevNop = false;
		    transType = DataRatioTransError;
		}

		// add eval two vectors before cendloop
		instrRec.Clear();
		instrRec.SetOpcode(Eval);
		instrRec.SetOperand(SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START_BIT);
		instrRec.SetCondition(UnCond);
		instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-2);
		instrRecs.push_back(instrRec);
	    }

	    // move end loop up one instruction
	    instrRec.Clear();
	    instrRec.SetOpcode(destInstr);
	    instrRec.SetOperand(operand);
	    if (condInstr == MspgBsy)
		condInstr = CondEval;
	    instrRec.SetCondition(condInstr);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);

	    // change this instr to inc.
	    instrRec.Clear();
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);

	    GX_ModLoopData modLoopData;
	    modLoopData.endLoopOffset = hwLoopEndAddr;
	    modLoopData.condition = condInstr;
	    globalData.AddLoopStartEnd(loopStart, modLoopData);
	}
	
	if (errNum != 0) {
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    transType = DataRatioTransError;
	}
	
    }
    return transType;
}



DataRatioTransType  GX_Translator::
TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();

    // Complex micro instruction which requires two distinct instructions to execute.
    
    if ( isMSPG ) {
	errNum = ERR_INVALID_MSPG_INSTR;
    }
    
    if ( (UTLBaseTranslator::_sourceAddr + 2) >= numSourceVecs ) {   // not on last 2 vectors
	errNum = ERR_LAST_2_VEC;
    } else if (vectorHasLabel) {
	// error cannot have a label on ENDLOOP_CPU instruction
	errNum = ERR_LABEL_ON_INST;
    }
    

    if (errNum == 0) {

	if ( GetTopLoopCount(&loopStack, &loopCount) ) {
	    if ( CheckLoopEnd(&loopStack, UTL_GENERIC_END_LOOP_CPU, loopCount, &loopLevel) ) {
		PopLoop(&loopStack, &loopLevel);    // return loop stack and loop level after removal of current loop from stack
	    } else {
		errNum = ERR_END_LOOP_MISMATCH;
	    }
	} else {
	    errNum = ERR_END_LOOP_MISMATCH;
	}

	
	// move end loop up one instruction
	instrRec.Clear();
	instrRec.SetOpcode(CondLoopEnd);
	instrRec.SetOperand(OPERAND_12_BIT_MAX);
	instrRec.SetCondition(CPUFlag);
	instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change instr to inc.
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	instrRecs.push_back(instrRec);
	
	globalData.EndLoopCPU(true);
    }
    
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	transType = DataRatioTransError;
    }

    return transType;
}


DataRatioTransType GX_Translator::
TranslateJumps(UTLPatternMicroInstrData& micro, 
	       std::vector<unsigned int>& prevInsts, 
	       bool& checkPrevNop, 
	       const std::vector<int>& blockMicros, 
	       std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    checkPrevNop = true;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    //unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;
    std::string sJump2Name;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {

    case UTL_GENERIC_COND_JUMP:    // relax restriction on <COND> must precede <CJMP>
	condInstr = CondEval;
	if (numSlices > 1) {
	    errNum = WRN_MTD_CJMP;
	}
	
	
    case UTL_GENERIC_JUMP: {
	operand = 0;
	sJump2Name = (char *)micro.GetLabelName();
	bool jmpToDot = false;
	if ( sJump2Name.length() > 0 ) {
	    std::vector<std::string > jumpStr;
	    jumpStr.push_back(sJump2Name);
	    RegisterLabelType(jumpStr, LABEL_TYPE_ENUM::JMP_TYPE);
	    GX_Translator::LabelLookupStruct & labelData = m_labelLookup[sJump2Name];
	    int labelLoc = labelData.srcAddr;
	    if  (labelLoc == UTLBaseTranslator::_sourceAddr)
		jmpToDot = true;
	}
	else
	    jmpToDot = true;
	
	// check <JMP .> repeat current vector till stopped/aborted
	if ( jmpToDot ) {    
	    
	    // repeat infinite micro used instead	    
	    instrRec.Clear();

	    unsigned int rptIIndex = 0;
	    if ( m_pDestGXLV->AddRptIEntry(0xFFFFFFFF, UTLBaseTranslator::_sourceAddr, &rptIIndex) ) {
		if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
		    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		}
		else {
		    operand = rptIIndex;
		}
	    }
	    else { // something else went wrong with inserting in the map. Error is already reported when adding RPTi to the table
		errNum = ERR_REPEAT_INDIRECT;
	    }
	    
	    instrRec.SetOpcode(CondIndirRpt);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(condInstr);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);

	} else {
	    if (vectorHasLabel) {
		// error cannot have a label on JMP instruction
		errNum = ERR_LABEL_ON_INST;
	    }
	    
	    if (isMSPG) {
		bool validMspgJmp = false;
		int labelOffset = m_srcLV.GetLabelLocation(sJump2Name.c_str());
		if (labelOffset >= useqStartLoc)
		    validMspgJmp = CheckMSPGJmpLoc(useqStartLoc, m_srcLV, blockMicros, labelOffset);
		if (labelOffset == -1 || validMspgJmp == false) {
		    errNum = ERR_INVALID_MSPG_JMP;
		}
		else
		    operand = labelOffset;
	    }
	    
	    
	    
	    if ( loopLevel > 0 ) {
		errNum = ERR_JUMP_IN_LOOP;
	    }
	    
	    if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
		if (dataRatio == 1 && (srcInstr == UTL_GENERIC_JUMP  || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND)) {
		    checkPrevNop = true;
		}
		else
		    checkPrevNop = false;
	    }
 	    
	    //destInstr =  CondJump;

	    // move the jmp instruction up one vector
	    instrRec.Clear();
	    instrRec.SetOpcode(CondJump);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(condInstr);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);

	    // change this inst to inc
	    instrRec.Clear();
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
   
	    if ( srcInstr == UTL_GENERIC_COND_JUMP )
		globalData.CondJump(true);
	    else
		globalData.Jump(true);
	}
	
	
	if (errNum != ERR_NONE) {
	    if (errNum != WRN_MTD_CJMP)
		transType = DataRatioTransError;
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
	
      }
    }

    return transType;
}
	

DataRatioTransType GX_Translator::
TranslateJmpSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    checkPrevNop = true;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;
    std::string sJump2Name;
    bool indirect  = false;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {
    case UTL_GENERIC_COND_JUMP_SUB:
    case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:
    case UTL_GENERIC_JUMP_SUB:
    case UTL_GENERIC_JUMP_SUB_INDIRECT:
	
	if ( isMSPG ) {
	    errNum = ERR_INVALID_MSPG_INSTR;
	}
	
	if ( srcInstr == UTL_GENERIC_COND_JUMP_SUB || srcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT )
	    condInstr = CondEval;

	if (srcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT || srcInstr == UTL_GENERIC_JUMP_SUB_INDIRECT)
	    indirect = true;
	    
	
	if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
	    if ( dataRatio == 1 && (((srcInstr == UTL_GENERIC_JUMP_SUB) || (srcInstr == UTL_GENERIC_JUMP_SUB_INDIRECT)) || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND)) {
		checkPrevNop = true;
	    }
	    else
		checkPrevNop = false;
	}
	
	if (vectorHasLabel) {
	    // error cannot have a label on JSR, CJSR, JSRI, CJSRI instruction
	    errNum = ERR_LABEL_ON_INST;
	}
	
	
	destInstr =  indirect ?  CondJSRI : CondJSR;
	operand = 0;
	if  (errNum == ERR_NONE )
	    errNum = CheckJsr(&jsrStack, &jsrLevel);
	if ( errNum == ERR_NONE ) {
	    // Check here for previous COND with label or label on this JSR vector
	    sJump2Name = (char *)micro.GetLabelName();
	    if ( sJump2Name.size() > 0 ) {
		// register the label with m_labelLookup object.
		std::vector<std::string > jumpStr;
		jumpStr.push_back(sJump2Name);
		RegisterLabelType(jumpStr, LABEL_TYPE_ENUM::SUBR_TYPE);
	    }
	    if ( UTLBaseTranslator::_sourceAddr > 0 ) {

		// move the jsr up one vector
		instrRec.Clear();
		instrRec.SetOpcode(destInstr);
		instrRec.SetOperand(operand);
		instrRec.SetCondition(condInstr);
		instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
		instrRecs.push_back(instrRec);

		// change the instr to a inc
		instrRec.Clear();
		instrRec.SetOpcode(Inc);
		instrRec.SetOperand(0);
		instrRec.SetCondition(UnCond);
		instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
		instrRecs.push_back(instrRec);
	    }
	    
	    if ( srcInstr == UTL_GENERIC_COND_JUMP_SUB || srcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT )
		globalData.CJSR(true);
	    else
		globalData.JSR(true);
	}
	
    }

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    return transType;
}

DataRatioTransType  GX_Translator::
TranslateRetSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    checkPrevNop = true;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    //unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;
    //bool isCondMicro = false;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {
    case UTL_GENERIC_COND_RET_SUB:
	//isCondMicro = true;
	condInstr = CondEval;
	if ( isMSPG ) {
	    errNum = ERR_INVALID_MSPG_INSTR;
	}

    case UTL_GENERIC_RET_SUB:

	if ( !isMSPG && loopLevel > 0 ) {
	    errNum = ERR_CRET_IN_LOOP;
	}

	if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
	    if (dataRatio == 1 && (srcInstr == UTL_GENERIC_RET_SUB || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND)) {
		checkPrevNop = true;
	    }
	    else
		checkPrevNop = false;
	}


	if (vectorHasLabel) {
	    // error cannot have a label on RET/CRET instruction
	    errNum = ERR_LABEL_ON_INST;
	}
	
	//destInstr =  Return;
	m_retLookup.push_back(UTLBaseTranslator::_sourceAddr);
	if ( UTLBaseTranslator::_sourceAddr > 0 ) {

	    // move the Return up one vector
	    instrRec.Clear();
	    instrRec.SetOpcode(Return);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(condInstr);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);

	    // change the instr to a inc
	    instrRec.Clear();
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	    
	}
    }
	
    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    return transType;
}

DataRatioTransType GX_Translator::
TranslateStop(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;


    unsigned int srcInstr = micro.GetInstr();
    if ( isMSPG ) {
	errNum = ERR_INVALID_MSPG_INSTR;
    }
    
    if ( srcInstr == UTL_GENERIC_STOP_IDLE ) {
	globalData.AddStopVector(m_destAddr);   // save off location
	destInstr = Halt;
    } else {
	globalData.AddStopFailVector(m_destAddr);   // save off location
	destInstr = HaltFail;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    return transType;
}

DataRatioTransType GX_Translator::
TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    checkPrevNop = true;

    instrRecs.clear();

    // source vector needs a JMP to load the KAP label in the pattern (the last vector).
    // TODO: need TIPattern support for loop micro instruction allowed in a KAP. TIPattern only supports RPT in a KAP.
    
    unsigned int srcInstr = micro.GetInstr();
    if ( isMSPG ) {
	errNum = ERR_INVALID_MSPG_INSTR;
    }
    
    
    if ( loopStack.size() > 0 ) {
	errNum = ERR_STOP_KA_IN_LOOP;
    }
    
    if (vectorHasLabel) {
	// error cannot have a label on STOP_KA instruction
	errNum = ERR_LABEL_ON_INST;
    }
    
    if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
	if (dataRatio == 1) {
	    checkPrevNop = true;
	}
	else
	    checkPrevNop = false;
    }
    

    
    if ( UTLBaseTranslator::_sourceAddr > 0 ) {

	// move the jsr up one vector
	instrRec.Clear();
	instrRec.SetOpcode(JumpKA);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change the instr to a inc
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
	instrRecs.push_back(instrRec);
    } 
    
    globalData.JumpKA(true);

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    return transType;
}

DataRatioTransType GX_Translator::
TranslateMatchInstrs(unsigned int srcInst, unsigned int operand, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int destInstr = Inc;

    switch ( srcInst ) {

    case (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED):
	destInstr = CondClearFlag;
	break;
    case (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF):
	destInstr = CondSetFlag;
	break;
	
    case UTL_GENERIC_USEQ_FAIL:
	if ( isMSPG == false) {
	    errNum = ERR_INVALID_INST_NOT_USEQ;
	}

	destInstr = CondSetFlag;
	operand = SEQ_STAT_FLG::SEQ_STAT_FLG_DEADDUT;
	break;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    return transType;
}


DataRatioTransType GX_Translator::
TranslateStartUSeq(UTLPatternMicroInstrData& micro, std::vector<std::string> lastLabel, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    
    instrRecs.clear();
    unsigned int value  = micro.GetOperand();

    if ( isMSPG == false) {
	errNum = ERR_INVALID_INST_NOT_USEQ;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	return transType;
    }


    if (value < GX_MIN_USEQ_VALUE || value > GX_MAX_USEQ_VALUE) {
	errNum = ERR_INVALID_USEQ_VALUE;
	std::stringstream ss;
	ss << value;
	ss >> msg;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    mspgSubLen = 0;
    RegisterLabelType(lastLabel, LABEL_TYPE_ENUM::MSPG_TYPE);


    if (_sourceAddr != 0 && useqStartLoc == -1 || _sourceAddr > 0 && prevInstrEndUseq == false) {
	errNum = ERR_INVALID_MSPG_STRUCTURE;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    useqStartLoc = _sourceAddr;
    globalData.CJSRMspg(true);
    
    instrRec.Clear();
    instrRec.SetOpcode(UseqFrame);
    instrRec.SetOperand(value & OPERAND_20_BIT_MAX);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    
    
    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    return transType;
}

DataRatioTransType GX_Translator::
TranslateEndUSeq(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs, const std::vector<UTLPinListIdSupport>& pinListPerVec)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;

    if ( isMSPG == false) {
	errNum = ERR_INVALID_INST_NOT_USEQ;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	return transType;
    }

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();

    if ( (mspgSubLen + 1) < MIN_GX_MSPG_SUB_VEC ) {
	errNum =  ERR_MIN_MSPG_SUB_VEC;
	std::stringstream ss;
	ss << (mspgSubLen + 1);
	ss >> msg;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    unsigned int srcInstr = micro.GetInstr();
    msg = GetType1InstrName(srcInstr, value);
    
    if (vectorHasLabel) {
	// error cannot have a label on ENDUSEQ instruction
	errNum = ERR_LABEL_ON_INST;
    }

    bool sameWftrefs = CheckMSPGWftrefs(useqStartLoc, m_srcLV, UTLBaseTranslator::_sourceAddr);
    if (sameWftrefs == false) {
	errNum = ERR_MSPG_WFTREFS;
    }
    else {
	bool sameUseqPins = CheckMSPGUSeqPins(useqStartLoc, UTLBaseTranslator::_sourceAddr, pinListPerVec);
	if (sameUseqPins == false)
	    errNum = ERR_MSPG_USEQ_PINS;
    }

    // move the Return up one vector
    instrRec.Clear();
    instrRec.SetOpcode(Return);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr-1);
    instrRecs.push_back(instrRec);
    
    // change the instr to a inc
    instrRec.Clear();
    instrRec.SetOpcode(Inc);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    isEndUSeq = true;

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    return transType;
}

DataRatioTransType GX_Translator::
TranslateSelect(UTLPatternMicroInstrData& micro, 			    
		int numDspRefs,
		std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioFirst;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
 
    // operand bit[15] m_pDestGXLV - 0:dsp, 1:rsp
    //         bit[6:0] - segment pointer value not resolved until SOT is created by PatternExec.
    //                      Use dummy waveform index value instead. The real DSP or RSP sot pointer value will be set by PatternExec.
    if (numDspRefs > 0 ) {
	if ( value > (GX_MAX_SEND_REF_WAVEFORM - 1) ) {
	    errNum = ERR_EXCEED_MAX_SEND_REF_WF;
	    std::stringstream ss;
	    ss << value;
	    ss >> msg;
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
	
    }

    instrRec.Clear();
    instrRec.SetOpcode(Select);
    instrRec.SetOperand(value);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    

    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    return transType;
}

DataRatioTransType GX_Translator::
TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioLast;
    int errNum = ERR_NONE;
    unsigned int destInstr = Inc;
    instrRecs.clear();


    bool invalidInst = false;
    unsigned int srcInstr = micro.GetInstr();
    int type1 = srcInstr  & UTL_GENERIC_TYPE1_MASK;
    switch ( type1 ) {
    case UTL_GENERIC_LOAD_COUNTERA:
    case UTL_GENERIC_LOAD_COUNTERB:
    case UTL_GENERIC_LOAD_COUNTERC:
    case UTL_GENERIC_LOAD_COUNTERD:
    case UTL_GENERIC_MATCH_VECTOR:
	errNum = ERR_UNSUPPORTED_INST;
	break;
    }
    
    int type2 = srcInstr & UTL_GENERIC_TYPE2_MASK;
    if ( ((type2 & UTL_GENERIC_DCA) == UTL_GENERIC_DCA) ||
	 ((type2 & UTL_GENERIC_DCB) == UTL_GENERIC_DCB) ||
	 ((type2 & UTL_GENERIC_DCC) == UTL_GENERIC_DCC) ||
	 ((type2 & UTL_GENERIC_DCD) == UTL_GENERIC_DCD) ) {
	msg = GetType2InstrName(srcInstr);
	errNum = ERR_UNSUPPORTED_INST;
    }
    
    // check for SetFlag, ResetFlag used of same vector
    if (((type2 & UTL_GENERIC_FLAG) == UTL_GENERIC_FLAG) && ((type2 & UTL_GENERIC_RESET_FLAG) == UTL_GENERIC_RESET_FLAG)) {
	errNum = ERR_SET_RESET_FLAG;
    }

    bool containsTrig = micro.ContainsTrig();
    
    if (errNum == ERR_NONE && containsTrig) {
	instrRec.Clear();
	// set TRIG micro instruction and 0 as operand
	destInstr = CondTrigger;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(0);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

    
    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    return transType;
}


DataRatioTransType GX_Translator::
TranslateNop(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs)
{
    static GX_InstrDataRec instrRec;
    DataRatioTransType transType = DataRatioRepeat;
    int errNum = ERR_NONE;
    
    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;
    

    
    // check for a scan vector. The parallel scan vector has not have associated micro instruction from parser.
    if ( scanChainLength > 0 ) {
	// this is a scan vector, set the dest_inst and operand for the scan vector.
	destInstr =  CondRpt;
	operand = scanChainLength - 2;

 	if ( operand > GX_MAX_31_BIT_VALUE ) 
	    errNum = ERR_SCAN_REPEAT;
	else if ( scanChainLength > (GX_MAX_20_BIT_VALUE) ) { // RPTI used instead
	    destInstr = CondIndirRpt;
	    unsigned int rptIIndex = 0;
	    
	    if ( m_pDestGXLV->AddRptIEntry(scanChainLength-2, UTLBaseTranslator::_sourceAddr, &rptIIndex) ) {
		if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
		    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		}
		else {
		    operand = rptIIndex;
		}
	    }
	}
    } else {
	if ( numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0 && GX_PatternLV::GetMTDMatchEnableFlag()) {
	    destInstr = CondSetFlag;
	    operand = GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START;
	}
	else {
	    destInstr = Inc;
	    operand = 0;
	}
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetVectorId(UTLBaseTranslator::_sourceAddr);
    if ( scanChainLength > 0 ) 
	instrRec.SetDspControl(DSPG_CONTROL::NEXT);
    
    instrRecs.push_back(instrRec);
    
    if (errNum != ERR_NONE) {
	transType = DataRatioTransError;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    return transType;
}

bool GX_Translator::
CheckPatSeelect(std::vector<unsigned int>& patSelIdSupport, int srcBlockSize) 
{
    bool patSelecValid = true;
    // Set Pattern Select
    UTLPatSelectSupport uptPSel;
    unsigned int blockOffset = UTLBaseTranslator::_sourceAddr % srcBlockSize;
    if ( blockOffset < patSelIdSupport.size() ) {
	unsigned int pselId = patSelIdSupport[blockOffset];
	uptPSel = UTLPatSelectSupport(pselId);
    }
    
    int pselIdIndex = uptPSel.GetPatSelIdIndex();
    if ( pselIdIndex < 0 && pselIdIndex >= MAX_PAT_SEL_RAM_DEPTH ) {
	int errNum = ERR_MAX_PSELIDS_USED;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	patSelecValid = false;
    }
    return patSelecValid;
}


// ------------------------------------------------------------------------------
// Do a Full translation. This function performs micro instruction translation
// as well as hardware error checking.
// ------------------------------------------------------------------------------
//virtual
int GX_Translator::Translate()
{
    int status = UTL_PatternTranslationOK;
    bool bStatus = true;
    NumErrors = 0;
    m_utlpat = m_srcLV.GetParent();

    int domainid = m_destLV.GetDomainId();
    UTLPatternType DestPattype = m_destLV.GetPatternType();
    dataRatio = DestPattype.GetDataRatio();
    UTLDigitalSlice slice(domainid, dataRatio);
    bool invalidInstr = false;
    std::vector<unsigned int> instrList(10,0);

    std::vector<std::string > lastLabel;
    DataRatioTransType TransType = DataRatioLast;

    loopLevel = 0;
    loopCount = 0;
    loopStart = 0;
    loopEnd = 0;
    jsrLevel = 0;

    // one micro-instruction can be expanded to 3 worst case;
    int maxGXInstExpansion = 3;


    static const unsigned int FLAG_USED_MASK = 0xA2A;    // 1010 0010 1010

    UTL_TranslationType type = (UTL_TranslationType)m_destLV.GetTranslationType();


#if !defined(STAND_ALONE)
    m_pDestGXLV = GX_PatternLVManager::Instance()->GetPatternLVForTranslation(m_destLV);
    if ( type == LV_PatternVecData ) {
        // partial translation vector data changed mark the pattern for reload, this will reload the
        // dirty blocks of the pattern.
        m_pDestGXLV->SetLoaderStatus(GX_StaleVectors);
        return UTL_PatternTranslationOK;
    } else {
        // For anything else - just request setup for re-translate.
        if ( type != LV_CompleteTranslation ) {
            // returning UTL_PatternTranslationRequired from a partial translation forces a complete re-translation.
            m_destLV.ForceRetranslation();
            if ( m_pDestGXLV )
                m_pDestGXLV->SetLoaderStatus(GX_PatternStale);
            return UTL_PatternTranslationRequired;
        } else if ( type == LV_NoTranslation )
            // nothing to do for this digital type
            return UTL_PatternTranslationOK;
    }

    // complete translation force the pattern to be reloaded.
    m_pDestGXLV->MarkPatternForReload();

#endif // !defined(STAND_ALONE)

    int vectorBlockSize = UTLPatternSupport::GetVectorBlockSize();

    // set size of full DestBlock (not it might be less than 8192 depending on the dataRatio)
    int destBlockSize = (vectorBlockSize/dataRatio) * dataRatio;
    int numLookAheadVecs = ((maxGXInstExpansion-1)/dataRatio)*dataRatio; 
    int droffset = (dataRatio == 1) ? 1 : 0;
    int dest_block_num = 0;

    GX_InstrData microInstr(vectorBlockSize);
    GX_InstrData *pMicroInstr = &microInstr;
    numSourceVecs = m_srcLV.GetPatternSize();
    int numSourceBlocks = m_srcLV.GetNumBlocks();
    int numDestBlocks = (((numSourceVecs-1)*dataRatio) / vectorBlockSize) +1;

    // create the Generic address cross reference object
    InitTranslation();

    GXLoopStart[0] = FrameLoopStart;
    GXLoopStart[1] = FrameLoopStart;
    if (GX_PatternLV::GetMTDMatchEnableFlag())
	GXLoopStart[1] = FrameLoopHead;

    boolean doContinue = true;
    int errNum = ERR_NONE;

    UTLPatternNamespaceSupport patNameSpace = m_srcLV.GetPatternNameSpace();
    UTLDigitalSliceIter sliceIter = patNameSpace.GetDigitalSliceIter();
    numSlices = sliceIter.GetNumSlices();
    mtdType = (numSlices > 1) ? GX_MultiTimeDomain : GX_SingleTimeDomain;

    pattype = m_srcLV.GetPatternType();
    if ( pattype.GetPatternContent() == UTL_KAP_PAT ) {

	if ( numSourceVecs > MAX_GX_KAP_VEC_COUNT ) {
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
            errNum = ERR_KAP_EXCEED_MAX_VECTOR_COUNT;
	    ReportError(0, errNum, msg);
        } else if ( numSourceVecs < MIN_GX_KAP_VEC_COUNT ) {
            errNum = ERR_KAP_LESS_THAN_MIN_VECTOR_COUNT;
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
	    ReportError(0, errNum, msg);
        }
        std::set<unsigned int> gwids;
        m_srcLV.GetGWidsByDomain(gwids);
        if (gwids.size() > 1) {
            errNum = ERR_KAP_MULTIPLE_GWIDS;
            std::stringstream ss;
            ss << gwids.size();
            ss >> msg;
	    ReportError(0, errNum, msg);
            doContinue = false;
        }

	// Verify the KAP pattern has the minimum number of cycles.
	if (numSlices > 1) {
	    

	    bool required_num_cycles = false;
	    // check cycles between start/end include cycles from end (true)
	    required_num_cycles = m_utlpat.CheckCyclesBetweenVecs(slice, 0, numSourceVecs-1, MinMTDKapCycles, true);
	    if (required_num_cycles == false) {
		errNum = ERR_KAP_MTD_CYCLES;
		//		msg = (const char*)m_srcLV.GetDomainName();
		ReportError(0, errNum, msg);
		doContinue = false;
	    }
	}
	
    }

    // make sure there is no align reference
    if ( doContinue ) {
	int num_align_refs =  m_srcLV.GetNumPinReferences(UTL_PAT_REF_Align);
	for (int j = 0; j< num_align_refs; j++) {
	    if(TwoPgidVectorsOverlap(m_srcLV.GetPinReferencePinList(UTL_PAT_REF_Align, j), m_destLV.GetPinList())) {
		std::stringstream ss;
		ss << numSourceVecs;
		ss >> msg;
		errNum = ERR_ALIGN_REF_NOT_SUPPORTED;
		ReportError(0, errNum, msg);
		doContinue = false;
	    }
	}
    }


    // build RefId to PinRefIndex lookup
    int numPinRefs =  m_srcLV.GetNumPinReferences(UTL_PAT_REF_ANY);
    std::map<int, int> PinRefIdToPinLRefId;
    for ( int i = 0; i < numPinRefs; i++ ) {
        int refid = m_srcLV.GetPinReferenceId(UTL_PAT_REF_ANY, i);
        PinRefIdToPinLRefId[refid] = i;
    }

    // build DSP send reference index to reference ID table
    int numDspSendRefs =  m_srcLV.GetNumPinReferences(UTL_PAT_REF_DSPSend);
    std::vector<int> DspSendRefIndexToRefId;
    std::vector<std::vector<int>> DspSendRefIndexToPinList;
    for ( int i = 0; i < numDspSendRefs; i++ ) {
        int refid = m_srcLV.GetPinReferenceId(UTL_PAT_REF_DSPSend, i);
        DspSendRefIndexToRefId.push_back(refid);
	std::vector<int> refPins = m_srcLV.GetPinReferencePinList(UTL_PAT_REF_DSPSend, i);
	DspSendRefIndexToPinList.push_back(refPins);
    }

    // build RSP send reference index to reference ID table
    int numRspSendRefs =  m_srcLV.GetNumPinReferences(UTL_PAT_REF_RegSend);
    std::vector<int> RspSendRefIndexToRefId;
    std::vector<std::vector<int>> RspSendRefIndexToPinList;
    for ( int i = 0; i < numRspSendRefs; i++ ) {
        int refid = m_srcLV.GetPinReferenceId(UTL_PAT_REF_RegSend, i);
        RspSendRefIndexToRefId.push_back(refid);
	std::vector<int> refPins = m_srcLV.GetPinReferencePinList(UTL_PAT_REF_RegSend, i);
	RspSendRefIndexToPinList.push_back(refPins);
    }

    // build DSP capture reference index to reference ID table
    std::vector<int> DspCaptureRefIndexToRefId;
    int numDspCaptureRefs = m_srcLV.GetNumPinReferences(UTL_PAT_REF_Capture);
    for ( int i = 0; i < numDspCaptureRefs; i++ ) {
        int refid = m_srcLV.GetPinReferenceId(UTL_PAT_REF_Capture, i);
        DspCaptureRefIndexToRefId.push_back(refid);
    }


    unsigned int initLoc = 0;
    bool initSeen = false;

    int blockNumber = 0;
    int blockOffset = 0;
    int blockStartVec = 0;
    useqStartLoc = -1;
    prevInstrEndUseq = false;

    std::vector<int> blockMicros = m_srcLV.GetMicroInstrIds(0, true);
    std::vector<int> blockScanLengths = m_srcLV.GetScanLengthBlockData(0); // scan chain length per vector array
    int srcBlockSize = blockMicros.size();
    if (srcBlockSize*dataRatio <= 8192 && numSourceBlocks == 1)
	destBlockSize = srcBlockSize*dataRatio;
    int lastSrcVectorInBlock = srcBlockSize - 1;      // 0 based last vector number for block 0
    bool blockBoundary = false;  // keeps track of the first vector into the next block
    int initCount = 0;
    if (dataRatio > 1 && m_srcLV.DataRatioAliasesDiffer()) {
	CheckDataRatioAliasError(0, blockMicros);
    }


    std::string sJump2Name;

    UTLBaseTranslator::_sourceAddr = 0;
    int srcAddr = UTLBaseTranslator::_sourceAddr;
    //TODO:  UDIG - need to make sure this is done by the translation object initialize method
    //     m_srcLV.SetTranslationState(LV_TranslationInProgress);
    bool allocStatus = false;
    bool writeStatus = false;
    unsigned int *buf;

    bool isScan = false;
    int iPatType = m_srcLV.GetPatternType().GetPatternContent();
    bool isScanPat = (iPatType == UTL_SCAN_PAT) ? true : false;
    uint64_t totalScanLen = 0;

    bool containsScanPins = false;
    if (isScanPat) {
	std::vector<int> patPins = m_destLV.GetPinList();
	std::vector<int> scanPins = m_srcLV.GetScanPinList();
	std::sort(patPins.begin(), patPins.end());
	std::sort(scanPins.begin(), scanPins.end());
	std::vector<int> gxScanPins;
	std::set_intersection(patPins.begin(), patPins.end(), scanPins.begin(), scanPins.end(), std::back_inserter(gxScanPins));
	if (gxScanPins.size() > 0)
	    containsScanPins = true;
    }


    //int iScanLen = m_srcLV.GetScanLen();
    //std::vector<UTL_ScanLoadSupportData> scanData = m_srcLV.GetScanBlockData(0);;
#ifdef DEBUG_GX_TRANSLATOR
    if ( isScanPat ) {
        std::cout << "Pattern Type : Scan Pattern, Block Num 0" << std::endl;
        int tmpSize = blockScanLengths.size();
        for ( int i = 0; i < tmpSize; i++ ) {
            if ( blockScanLengths[i] > 0 )
                std::cout << "\tScan Loc : " << std::dec << i << ", ScanLength : " << blockScanLengths[i] << std::endl;
        }
    }
#endif

    std::vector<UTLPinListIdSupport> useqPinsPerVec;
    isMSPG = false;
    UTLPatternType srcPatType = m_srcLV.GetPatternType();
    if (srcPatType.GetPatternContent() == UTL_USEQ_PAT) {
	GetMSPGUSeqPinsPerVec(0, useqPinsPerVec, m_srcLV);
	isMSPG = true;
    }
    mspgSubLen = 0;
    isEndUSeq = false;


    std::vector<unsigned int > patSelIdSupport;
    m_srcLV.GetVectorPatSelIdsBySlice(slice, 0, patSelIdSupport);
    std::vector<GX_InstrDataRec> transInstrRecs;


    while ( (UTLBaseTranslator::_sourceAddr < numSourceVecs) && doContinue ) {
        unsigned int srcInstr = Inc;
	unsigned int value = 0;

        bool containsDspRef = false;
        bool containsDspSend = false;
        bool containsRspSend = false;
        bool containsDspCapture = false;
        bool containsTrig = false;
	bool checkPrevNop = true;
	unsigned int matchInstOperand = 0;

	// At the src pattern block boundary, this is the first vector of the new block, need to read the 
	// source pattern data for this block.
	if ((UTLBaseTranslator::_sourceAddr == (lastSrcVectorInBlock + 1))) {
	    // read the micro-instructions for the next block
	    blockNumber++;
	    blockStartVec = UTLBaseTranslator::_sourceAddr;
	    blockMicros = m_srcLV.GetMicroInstrIds(blockNumber, true);
	    if (isMSPG)
		GetMSPGUSeqPinsPerVec(blockNumber, useqPinsPerVec, m_srcLV);

	    blockScanLengths = m_srcLV.GetScanLengthBlockData(blockNumber);
	    srcBlockSize = blockMicros.size();
	    lastSrcVectorInBlock += srcBlockSize;
	    if (dataRatio > 1 && m_srcLV.DataRatioAliasesDiffer()) {
		CheckDataRatioAliasError(UTLBaseTranslator::_sourceAddr, blockMicros);
	    }
	    
		
	    patSelIdSupport.clear();
	    m_srcLV.GetVectorPatSelIdsBySlice(slice, blockNumber, patSelIdSupport);
	    
	}

	vectorHasLabel = false;
	isEndUSeq = false;
	
	// translate the source vector data
	blockOffset = UTLBaseTranslator::_sourceAddr - blockStartVec;
	int microId =  blockMicros[blockOffset];
	UTLPatternMicroInstrData micro = m_srcLV.GetMicroInstrData(microId);
	scanChainLength = 0;
	if (blockScanLengths.empty() == false) {
	    scanChainLength = blockScanLengths[blockOffset];
	    totalScanLen += scanChainLength;
	}
	
	// TODO: fix me only apply the first label
	// register label to label lookup table
	
	int numLabelsAtVec = m_srcLV.GetNumLabels(UTLBaseTranslator::_sourceAddr);
	char* vecLabel;
	for ( int i = 0; i < numLabelsAtVec; i++ ) {
	    vecLabel = (char *)m_srcLV.GetLabel(UTLBaseTranslator::_sourceAddr, i);
	    if ( vecLabel != NULL ) {
		vectorHasLabel = true;
		lastLabel.push_back(vecLabel);
		
		std::map<std::string, LabelLookupStruct>::iterator labelIt = m_labelLookup.find(vecLabel);
		if ( labelIt == m_labelLookup.end() ) {
		    LabelLookupStruct newLabel(LABEL_TYPE_ENUM::REGULAR_TYPE, UTLBaseTranslator::_sourceAddr);
		    m_labelLookup.insert(std::make_pair(vecLabel, newLabel));
		} else {
		    labelIt->second.srcAddr = UTLBaseTranslator::_sourceAddr;
		}
	    }
	}
	
	
	bool fatalVecError = false;          // a fatalVecError will prevent any more error checking for the current vector.
	bool dspError = false;
	srcInstr = micro.GetInstr();
	value = micro.GetOperand();
	
	if (isMSPG && prevInstrEndUseq && srcInstr != UTL_GENERIC_USEQ) {
	    errNum = ERR_INVALID_MSPG_STRUCTURE;
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
	
	srcAddr = UTLBaseTranslator::_sourceAddr;
	instrList[srcAddr % 10] = srcInstr;     // TODO: why is 10?
	
	if ( micro.IsNOP() == false ) {      // has micro instruction for current source vector
	    
	    if ( numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0) {
		errNum = ERR_KAP_MTD_FIRST_VEC_NOP;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }
	    
	    
	    // DSP and RSP send micro instruction. Need pattern source selection to decide whether it is DSP or RSP send.
	    if ( micro.ContainsNext() || micro.ContainsHold() ) {
		// not specifying HOLD micro instruction yields the same result as specifying HOLD micro instruction
		// Get bit fields for the DspControlId that is used in a NEXT dsp instr
		std::set<int> used = (micro.ContainsNext()) ? micro.GetNextUsed() : micro.GetHoldUsed();
		
		if ( numDspSendRefs > 0 ) {
		    // Check that all control Dsp Send Refs are on the vector
		    int numSeen = 0;
		    for ( int i = 0; i< numDspSendRefs; i++ ) {
			int refid = DspSendRefIndexToRefId[i];
                        int lrefid = PinRefIdToPinLRefId[refid];
                        int id = refid;
#if !defined(STAND_ALONE)
                        id = lrefid;
#endif // !defined(STAND_ALONE)
			if ( used.find(id) != used.end() ) {
			    numSeen++;
			    containsDspRef = true;
			    if (micro.ContainsNext()) 
				containsDspSend = true;
			    if ( initCount < 1 ) {
				errNum = ERR_DSP_MISSING_INIT;
				ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
				dspError = true;
			    }

			    if (isMSPG) {
				// check to make sure the DspSend pins are a subset of the USeqPins used on
				// this vector
				std::vector<int> refPins = DspSendRefIndexToPinList[i];
				std::vector<int> useqPins = useqPinsPerVec[blockOffset].GetPinList();
				if (PinListSubSet(useqPins, refPins) == false) {
				    errNum = ERR_INVALID_PIN_REF_USEQ;
				    msg = "SendRef '";
				    std::string useqPinsName = useqPinsPerVec[blockOffset].GetNameString();
				    std::string refName = m_srcLV.GetPinReferenceNameString(UTL_PAT_REF_DSPSend, i);
				    msg += refName;
				    msg += "' contains pins that are not a subset of the USeqPins '";
				    msg += useqPinsName;
				    msg += "' used on this vector.";
				    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
				    dspError = true; 
				}
				
			    }
			}
		    }
		}
		
		if ( numRspSendRefs > 0 ) {
		    // Check that all control Rsp Send Refs are on the vector
		    int numSeen = 0;
		    for ( int i = 0; i< numRspSendRefs; i++ ) {
			int refid = RspSendRefIndexToRefId[i];
                        int lrefid = PinRefIdToPinLRefId[refid];
                        int id = refid;
#if !defined(STAND_ALONE)
                        id = lrefid;
#endif // !defined(STAND_ALONE)
			if ( used.find(id) != used.end() ) {
			    numSeen++;
			    if (micro.ContainsNext())
				containsRspSend = true;

			    if (isMSPG) {
				// check to make sure the RegSend pins are a subset of the USeqPins used on
				// this vector
				const std::vector<int> refPins = RspSendRefIndexToPinList[i];
				const std::vector<int> useqPins = useqPinsPerVec[blockOffset].GetPinList();
				if (PinListSubSet(useqPins, refPins) == false) {
				    errNum = ERR_INVALID_PIN_REF_USEQ;
				    std::string useqPinsName = useqPinsPerVec[blockOffset].GetNameString();
				    std::string refName = m_srcLV.GetPinReferenceNameString(UTL_PAT_REF_RegSend, i);

				    msg = "RegSendRef '";
				    msg += refName;
				    msg += "' contains pins that are not a subset of the USeqPins '";
				    msg += useqPinsName;
				    msg += "' used on this vector.";
				    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
				    dspError = true;
				}
				
			    }
			}
		    }
		}
		
		if ( numDspCaptureRefs > 0 ) {
		    for ( int i = 0; i < numDspCaptureRefs; i++ ) {
			int refid = DspCaptureRefIndexToRefId[i];
                        int lrefid = PinRefIdToPinLRefId[refid];
                        int id = refid;
#if !defined(STAND_ALONE)
                        id = lrefid;
#endif // !defined(STAND_ALONE)
			if ( used.find(id) != used.end() ) {
			    if (micro.ContainsNext())
				containsDspCapture = true;
			}
		    }
		}
		
		if (isMSPG && containsDspCapture) {
		    errNum = ERR_INVALID_MSPG_INSTR;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
		
	    } // end of contiansNext
	    
	    if ( micro.ContainsStart() ) {
		msg = "START";
		errNum = ERR_UNSUPPORTED_INST;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		fatalVecError = true;
	    }
	    
	    
	    // validate that the instruction only contains syncrefs and no other
	    // micro-instructions.
	    int syncRefId = 0;
	    containsTrig = micro.ContainsTrig();
	    if ( containsTrig ) {
		if ( srcInstr != 0 ) {
		    errNum = ERR_SYNCREF_ONLY;
		    msg = "TRIG";
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		    fatalVecError = true;
		}
	    }
	    
	    // <SELECT> is used to specify which DSP/RSP send waveform to activate. Only one <SELECT> is allowed for DPIN96.
	    // Allowed if <SELECT packet_number> is in ascending order for GX
	    if ( (srcInstr  & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_SELECT ) {
		initLoc =  UTLBaseTranslator::_sourceAddr;
		initCount++;
		initSeen = true;
	    }
	    
	    if (dspError == false&& containsDspRef && (errNum == ERR_NONE) ) {
		if ( !initSeen ) {
		    errNum = ERR_DSP_MISSING_INIT;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		}
		else {
		    // m_totalCycle is not updated yet
		    if ( (micro.ContainsNext() || micro.ContainsHold()) && !containsTrig ) {
			// check to see if there are enough cycles between the Select and the NEXT.
			if (m_utlpat.CheckCyclesBetweenVecs(slice, initLoc, UTLBaseTranslator::_sourceAddr, STGPAT_LIMIT_ENUM::DSP_MIN_CYCLE, false) <= 0) {
			    errNum = ERR_DSP_SEND_CYCLE;
			    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
			}
		    }
		}
	    }
	    
	    if ( errNum == ERR_NONE ) {
		errNum = CheckType2Instrs(srcInstr, matchInstOperand, isMSPG, msg);
		if (errNum != ERR_NONE) {
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		    fatalVecError = true;
		}
		
	    }

	    if ( errNum == ERR_NONE )
		msg = GetType1InstrName(srcInstr, value);
	    
	    
	    if ( UTLBaseTranslator::_sourceAddr == 0 && FirstVecInst(srcInstr) == false) { // can't be on first vector
		errNum = ERR_FIRST_VECTOR;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		fatalVecError = true;  // don't check for other errors on this vector
	    }

	    if (CheckPatSeelect(patSelIdSupport, srcBlockSize) == false)
		fatalVecError = true;
	    

	    if (fatalVecError == false) {

                std::vector<std::string > labelList;
                // validate each micro instructions
                switch ( srcInstr ) {
                case UTL_GENERIC_REPEAT:  
		    TransType = TranslateRpt(micro, transInstrRecs);  
		    break;
                case UTL_GENERIC_REPEAT_CPU:
		    TransType = TranslateRptCpu(micro, transInstrRecs);  
		    break;
                case UTL_GENERIC_COND:
		    {
			int nextSrcInst = UTL_GENERIC_NOP;
			if (dataRatio == 1) {
			    if (UTLBaseTranslator::_sourceAddr == lastSrcVectorInBlock) {
				
				// at the end of the source block. if not at the end of the pattern
				// read the next block of the source pattern to get the next micro-instruction
				if (UTLBaseTranslator::_sourceAddr+1 != numSourceVecs) {
				    // read the source pattern data for the next block
				    blockStartVec = UTLBaseTranslator::_sourceAddr+1;
				    blockNumber++;
				    blockMicros = m_srcLV.GetMicroInstrIds(blockNumber, true);
				    blockScanLengths = m_srcLV.GetScanLengthBlockData(blockNumber);
				    srcBlockSize = blockMicros.size();
				    lastSrcVectorInBlock += srcBlockSize;
				    if (dataRatio > 1 && m_srcLV.DataRatioAliasesDiffer()) {
					CheckDataRatioAliasError(UTLBaseTranslator::_sourceAddr, blockMicros);
				    }
				    
				    patSelIdSupport.clear();
				    m_srcLV.GetVectorPatSelIdsBySlice(slice, blockNumber, patSelIdSupport);
				    
				    int nextMicroId =  blockMicros[0];
				    UTLPatternMicroInstrData nextMicro = m_srcLV.GetMicroInstrData(nextMicroId);
				    nextSrcInst = nextMicro.GetInstr();
				}
			    }
			    else {
				// read this next micro instr which is in this block.
				int nextMicroId =  blockMicros[blockOffset+1];
				UTLPatternMicroInstrData nextMicro = m_srcLV.GetMicroInstrData(nextMicroId);
				nextSrcInst = nextMicro.GetInstr();
			    }
			}

			TransType = TranslateCond(micro, instrList, nextSrcInst, checkPrevNop, transInstrRecs);  
		    }
		    break;
                case UTL_GENERIC_RESET_FLAG:
                case UTL_GENERIC_FLAG:    // SETFLAG opcode
		    TransType = TranslsateSetClrFlags(micro, transInstrRecs);  
		    break;
		    

                case UTL_GENERIC_START_CLOOPA:
                case UTL_GENERIC_START_CLOOPB:
                case UTL_GENERIC_START_CLOOPC:
                case UTL_GENERIC_START_CLOOPD:
                case UTL_GENERIC_START_CLOOPE:
                case UTL_GENERIC_START_CLOOPF:
                case UTL_GENERIC_START_CLOOPG:
                case UTL_GENERIC_START_CLOOPH:
                case (UTL_GENERIC_START_CLOOPA | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPB | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPC | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPD | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPE | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPF | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPG | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_CLOOPH | UTL_GENERIC_WAIT_USEQ):
                case UTL_GENERIC_START_LOOPA:
                case UTL_GENERIC_START_LOOPB:
                case UTL_GENERIC_START_LOOPC:
                case UTL_GENERIC_START_LOOPD:
                case UTL_GENERIC_START_LOOPE:
                case UTL_GENERIC_START_LOOPF:
                case UTL_GENERIC_START_LOOPG:
                case UTL_GENERIC_START_LOOPH:
                case (UTL_GENERIC_START_LOOPA | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPB | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPC | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPD | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPE | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPF | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPG | UTL_GENERIC_WAIT_USEQ):
                case (UTL_GENERIC_START_LOOPH | UTL_GENERIC_WAIT_USEQ):
		    TransType = TranslateStartLoop(micro, transInstrRecs);  
		    break;

                case UTL_GENERIC_START_LOOP_CPU:
		    TransType = TranslateStartLoopCpu(micro, transInstrRecs);  
		    break;

                // Stinger will support up to 8 nested loops with upper 12-bit loop count stored as a parameter of LOOPA~H.
                case UTL_GENERIC_END_CLOOPA:
                case UTL_GENERIC_END_CLOOPB:
                case UTL_GENERIC_END_CLOOPC:
                case UTL_GENERIC_END_CLOOPD:
                case UTL_GENERIC_END_CLOOPE:
                case UTL_GENERIC_END_CLOOPF:
                case UTL_GENERIC_END_CLOOPG:
                case UTL_GENERIC_END_CLOOPH:
                case UTL_GENERIC_END_LOOPA:
                case UTL_GENERIC_END_LOOPB:
                case UTL_GENERIC_END_LOOPC:
                case UTL_GENERIC_END_LOOPD:
                case UTL_GENERIC_END_LOOPE:
                case UTL_GENERIC_END_LOOPF:
                case UTL_GENERIC_END_LOOPG:
                case UTL_GENERIC_END_LOOPH:
		    TransType = TranslateEndLoop(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case UTL_GENERIC_END_LOOP_CPU:
		    TransType = TranslateEndLoopCpu(micro, transInstrRecs);  
		    break;

                case UTL_GENERIC_COND_JUMP:
                case UTL_GENERIC_JUMP: 
		    TransType = TranslateJumps(micro, instrList, checkPrevNop, blockMicros, transInstrRecs);  
		    break;

                case UTL_GENERIC_COND_JUMP_SUB:
                case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:
                case UTL_GENERIC_JUMP_SUB:
                case UTL_GENERIC_JUMP_SUB_INDIRECT:
		    TransType = TranslateJmpSubr(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case UTL_GENERIC_RET_SUB:
                case UTL_GENERIC_COND_RET_SUB:
		    TransType = TranslateRetSubr(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case UTL_GENERIC_STOP_IDLE:
                case UTL_GENERIC_STOP_FAIL:
		    TransType = TranslateStop(micro, transInstrRecs); 
		    break;
		    

                case UTL_GENERIC_STOP_KEEP_ALIVE:    // <STOP_KA> - KAP only can contain LOOP and RPT besides NOP micro instruction
		    TransType = TranslateStopKA(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED):
                case (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF):
		case UTL_GENERIC_USEQ_FAIL:
		    TransType = TranslateMatchInstrs(srcInstr, matchInstOperand, transInstrRecs); 
                    break;

		case UTL_GENERIC_WAIT_USEQ:
		    errNum = ERR_INVALID_USEQ_WAIT_USAGE;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		    break;

                case UTL_GENERIC_USEQ: // mark the start of MSPG pattern only, no micro instruction generated
		    TransType = TranslateStartUSeq(micro, lastLabel, transInstrRecs); 
                    break;

                case UTL_GENERIC_USEQ_END:
		    TransType = TranslateEndUSeq(micro, transInstrRecs, useqPinsPerVec); 
                    break;

                case UTL_GENERIC_SELECT:
		    TransType = TranslateSelect(micro, numDspSendRefs, transInstrRecs); 
                    break;

                case UTL_GENERIC_MATCH_VECTOR:
                    errNum = ERR_UNSUPPORTED_INST;
		    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
		    break;
		    
		    
                default:
		    TransType = TranslateType2Type4(micro, transInstrRecs); 
                    break;

                } // end of switch
	    }

	    
	} // end of if contains micro instruction
	else {    // this is NOOP
	    TransType = TranslateNop(micro, transInstrRecs); 
	}
	
	// copy the transInstrRecs into the microInstr array
	TranslateVecInstrData(dataRatio, TransType, instrList, checkPrevNop, transInstrRecs,   
			      containsDspSend, containsRspSend, containsDspCapture, microInstr);
	

	UTLBaseTranslator::_sourceAddr++;
	srcAddr = UTLBaseTranslator::_sourceAddr;

	// check if at a block boudary, write the block data, for data ratio 1 we need to wait for the vector
	// after the boudary because we might need to modify the last vector of the block before writing the block.
	if ((dest_block_num +1< numDestBlocks && m_destAddr > numLookAheadVecs && (((m_destAddr - numLookAheadVecs) % destBlockSize) == 0)) || UTLBaseTranslator::_sourceAddr == numSourceVecs) {
		
	    int numExtraVecs = (microInstr.GetElemCount() % destBlockSize);
	    // end of a block of vectors plus numLookAheadVecs in the next block; update the endof the block
	    // and prepare for the start of the next blocl.
	    ProcessBlockEnd(transInstrRecs, microInstr, dataRatio, numExtraVecs);

	    // write the block data to the DestLV workspace
	    status = WriteDestBlock(dest_block_num, microInstr);

            // if we are writing the last block let the CloseFile write thw workspace to the file.
            if ((numExtraVecs > 0 || dest_block_num+1 < numDestBlocks) && NumErrors == 0) {
		// write the workpsace data to the file for the current block.
                m_destLV.WriteVectorBlock();

		// add the extra elements from the lookahead to the new block
		for (int index = 0; index < numExtraVecs; index++)
		    microInstr.AddElement(transInstrRecs[index]);
	    }

	    // check to see if the last block has extra vectors from the lookahead
	    if (numExtraVecs > 0 && UTLBaseTranslator::_sourceAddr == numSourceVecs) {
		dest_block_num++;
		status = WriteDestBlock(dest_block_num, microInstr);
	    }

	    dest_block_num++;
	    // check to see if the number of destination vectors remaining is less than
	    // 8192, and set the destBlockSize to the number remaining.
	    if ((numSourceVecs - srcAddr)*dataRatio + numExtraVecs <= 8192)
		destBlockSize = (numSourceVecs - srcAddr)*dataRatio + numExtraVecs;
	}

	instrList[UTLBaseTranslator::_sourceAddr % 10] = UTL_GENERIC_NOP;
    
	prevInstrEndUseq = false;
	if (isEndUSeq)
	    prevInstrEndUseq = true;
	
	mspgSubLen++;
	
    } // end of while - loop source vector


    // The last vector of the MSPG pattern must have EndUseq
    if (isMSPG && isEndUSeq == false && numSourceVecs > 0) {
	errNum = ERR_INVALID_MSPG_STRUCTURE;
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	doContinue = false;
    }
    
    
    if ( doContinue && m_pDestGXLV != NULL && NumErrors == 0) {
        bool allocStatus = m_destLV.AllocTSData(GX_WS_PATTERN_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus )
            return UTL_PatternTranslationError;
	
        allocStatus = m_destLV.SetTSData(GX_WS_PATTERN_SIZE, &m_destAddr, sizeof(unsigned int));
        if ( !allocStatus )
            return UTL_PatternTranslationError;
	
	// update the pattern size of the existing GX_PatternLV object.
	m_pDestGXLV->SetPatternSize(m_destAddr);
	
        // write global data to the file
        int numBytes = globalData.GetBufSize();
        allocStatus = m_destLV.AllocTSData(GX_WS_GLOBAL_DATA_SIZE,
					   sizeof(unsigned int),
					   UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) {
            return UTL_PatternTranslationError;
        } else {
            allocStatus = m_destLV.AllocTSData(GX_WS_GLOBAL_DATA,
					       numBytes,
					       UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
            if ( !allocStatus )
                return UTL_PatternTranslationError;
	    
            std::vector<unsigned char> globalBuff;
            globalBuff.resize(numBytes);
	    
            buf = (unsigned int*)&globalBuff[0];
            globalData.Serialize(buf, true);
            writeStatus = m_destLV.SetTSData(GX_WS_GLOBAL_DATA_SIZE, &numBytes, sizeof(int));
            if ( !writeStatus )
                return UTL_PatternTranslationError;
            m_pDestGXLV->AddSectionUsed(GX_WS_GLOBAL_DATA_SIZE);
            writeStatus = m_destLV.SetTSData(GX_WS_GLOBAL_DATA, buf, numBytes);
            if ( !writeStatus )
                return UTL_PatternTranslationError;
            m_pDestGXLV->AddSectionUsed(GX_WS_GLOBAL_DATA);

	    // update the global data in the pattern object
	    m_pDestGXLV->DeserializeGlobalData(buf, numBytes);
        }
	
        // write pattern source select table to the file
	
#ifdef DEBUG_GX_TRANSLATOR
        m_pDestGXLV->DumpSynRefMap(stdout, 0);
#endif
        // Write RPTi lookup table to the file
        if ( WriteRPTiLookupTable() == -1 )
            return UTL_PatternTranslationError;
    }
    
    if ( WriteRetLookupTable() == -1 )
        return UTL_PatternTranslationError;
     
    // Set the revision number and write the section revision data to the file
    m_pDestGXLV->SetRevNumberFromContents();
    std::vector<unsigned int> revNumData;
    m_pDestGXLV->SerializeRevNumberData(revNumData);
    if (revNumData.size() > 0 ) {
        // write the rev number data to the file
        int revDataSize = revNumData.size();

        bool allocStatus = m_destLV.AllocTSData(GX_REVISION_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(GX_REVISION_DATA, revDataSize* sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

	
        allocStatus = m_destLV.SetTSData(GX_REVISION_DATA_SIZE, &revDataSize, sizeof(unsigned int));
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = m_destLV.SetTSData(GX_REVISION_DATA, revNumData.data(), sizeof(unsigned int)*revDataSize);
        if ( !allocStatus )
            return UTL_PatternTranslationError;
        
    }

    bool displayed_error = false;
    if ( NumErrors == 0 && errNum == ERR_NONE ) {
	// Report error if a JSR label doesn't come with RET
	std::map<std::string, LabelLookupStruct>::iterator rpos;
	for (rpos = m_labelLookup.begin(); rpos != m_labelLookup.end(); rpos++) {
	    bool matchedFound = false;
	    if ( rpos->second.labelType == LABEL_TYPE_ENUM::SUBR_TYPE ) {
		// find nearest RET instruction
		std::vector<unsigned int >::iterator retIter = m_retLookup.begin();
		for ( ; retIter!= m_retLookup.end(); ++retIter ) {
		    if ( rpos->second.srcAddr < *retIter ) {
			matchedFound = true;
			break;
		    }
		}
		
		if ( (!matchedFound) && (rpos->second.srcAddr != 0xFFFFFFFF) ) {
		    errNum = ERR_JSR_LABEL_WO_RET;
		    msg = rpos->first;
		    int address = (rpos->second.srcAddr > 0) ? (rpos->second.srcAddr) : 0;
		    ReportError(address, errNum, msg);
		} 
	    }
	}
    }
    
    if ( isScanPat && containsScanPins && totalScanLen < GX_STGPAT::MIN_GX_TOTAL_SCAN_LEN_PER_PATTERN ) {
        errNum = ERR_MIN_TOTAL_SCAN_LEN_PER_PATTERN;
        std::stringstream ss;
        ss << totalScanLen;
        ss >> msg; 
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    
    char *errMsg = NULL;

#if defined(STAND_ALONE)
    if ( NumErrors > 0) {
        m_destLV.SetPatternNotUsed();
	m_pDestGXLV = NULL; // dest PatternLV is destructed by SetPatternNotUsed
    }
#endif //  defined(STAND_ALONE)
    
    if ( m_destAddr > 0 && NumErrors == 0 )
        status = m_destLV.CloseInstrVarFile();

    
    if (NumErrors > 0)
        status = UTL_PatternTranslationError;
    
    // clear various tables stored in current pattern LV object
    if (m_pDestGXLV != NULL) {
	// read the contents of the newly create upf file.
	m_pDestGXLV->RemapPattern();
    }
    
    //  UDIG - need to make sure this is done by the translation object TranslationComplete method or UTL_Translate
    //    SourcePat.SetTranslationState(LV_TranslationDone);
    //    fprintf (stdout, "Executing DMD translation code. \n");
    return status;
}

// ------------------------------------------------------------------------------
// Do a partial translation for the specified vector
// Not Required for Stinger
// ------------------------------------------------------------------------------
int GX_Translator::Translate(UTL_TranslationType, int)
{
    return 0;
}

// ------------------------------------------------------------------------------
// Translates a user vector (source vector) at compile time.
// Not Required for Stinger
// ------------------------------------------------------------------------------
int GX_Translator::TranslateUserVector(int16_t*, int, const char*, int&)
{
    return 0;
}

// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------
int GX_Translator::AddTranslatedLabel(int source_offset, const char* label_name)
{
    return 0;
}

// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// Not Required for Diamond
// ------------------------------------------------------------------------------
void GX_Translator::ParallelTranslationCompete()
{
#if defined(STAND_ALONE)
    printf("        PatternType = GX Pattern, NumVecs = %u \n", m_destAddr);
#endif
}

bool GX_Translator::ProcessError(int errorNum, int evoLineNumber, char* errMsg, const std::string& errMsg2)
{
    bool warning = false;
    char message[1024];
    std::string msg;
    std::stringstream ss;
    switch (errorNum) {
        case ERR_COND:
            sprintf(message, "Invalid COND micro instruction.");
            break;
        case  ERR_SET_RESET_FLAG:
            sprintf(message, "SETFLAG and RESETFLAG instructions can not be on the same vector.");
            break;
        case ERR_DSP_SEND:
            sprintf(message, "A NEXT micro instruction is required for every DspSend Ref in the pattern.");
            break;
        case ERR_RSP_SEND:
            sprintf(message, "A NEXT micro instruction is required for every RspSend Ref in the pattern.");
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
        case ERR_DSP_SEND_CYCLE:
        case ERR_DSP_MISSING_INIT:
            sprintf(message,"DSP Send requires an SELECT at least %d cycles between SELECT and DSP Send micro instruction.", STGPAT_LIMIT_ENUM::DSP_MIN_CYCLE);
            break;
        case ERR_RSP_MISSING_INIT:
            sprintf(message,"RSP Send requires an SELECT at least %d cycles between SELECT and RSP Send micro instruction.", STGPAT_LIMIT_ENUM::RSP_MIN_CYCLE);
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
        case ERR_REPEAT:
            sprintf(message, "Repeat count too large.  Maximum repeat count supported is 2147483647.");
            break;
        case ERR_SCAN_REPEAT:
            sprintf(message, "Scan chain length count too large.  Maximum scan chain length supported is 2147483647.");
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
        case ERR_FLOG_CAPTURE:
            sprintf(message,"The FLOG micro instruction can not be used in a pattern where Capture references are used.");
            break;
        case ERR_FLOG_DSP_SEND:
            sprintf(message,"The FLOG micro instruction can not be used in a pattern where Dsp Send references are used.");
            break;
        case ERR_FIRST_VECTOR:
            sprintf(message,"A %s instruction is not allowed on the first vector in a pattern.", errMsg2.c_str());
            break;
        case ERR_LOOP_CPU_NO_LOOP_COUNT:
            sprintf(message,"No loop count is allowed for a LOOP_CPU instruction.");
            break;
        case ERR_JUMP_IN_LOOP:
            sprintf(message,"The JMP and CJMP micro instructions are not allowed inside Loops.");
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
            sprintf(message,"Cannot combine micro-instructions %s on the same vector.", errMsg2.c_str());
            break;
        case ERR_MICRO_TYPE2_CONFLICT:
            sprintf(message,"Illegal combination of TC and FAIL. Only two combinations are allowed: <TC_ON,FAIL_ON> or <TC_OFF,FAIL_OFF>. ");
            break;
        case ERR_PREVIOUS_2_LOOPEND:
            sprintf(message,"No micro instructions are allowed on the 2 vectors preceding a CENDLOOP USBF instruction.");
            break;
        case ERR_PREVIOUS_NOT_EVAL:
            sprintf(message,"The CJMP micro instruction requires a COND micro instruction  on the preceeding vector.");
            break;
        case ERR_KAP_EXCEED_MAX_VECTOR_COUNT:
            sprintf(message,"KAP vector count <%s> exceeds maximum <%d> allowed.", errMsg2.c_str(), MAX_GX_KAP_VEC_COUNT);
            break;
        case ERR_KAP_LESS_THAN_MIN_VECTOR_COUNT:
            sprintf(message,"KAP vector count <%s> is less than minimum <%d> allowed.", errMsg2.c_str(), MIN_GX_KAP_VEC_COUNT);
            break;
        case ERR_KAP_MULTIPLE_GWIDS:
            sprintf(message,"KAP global timeset usage <%s> is greater than one (single WFTRef with single AliasMap group used on each pin).", errMsg2.c_str());
            break;
        case ERR_KAP_MTD_FIRST_VEC_NOP:
            sprintf(message,"The first vector is a KAP multiple time domain pattern must be a NOP");
            break;
        case ERR_SYNCREF_ONLY:
            sprintf(message,"Vectors with SyncRefs <%s> can not have any other micro-instructions", errMsg2.c_str());
            break;
        case ERR_LABEL_ON_INST:
            sprintf(message,"labels are not allowed on a vector with a %s micro-instruction.", errMsg2.c_str());
            break;
        case ERR_INVALID_MTD_INSTR:
            sprintf(message,"%s is an invalid micro instruction in a multiple time domain pattern.", errMsg2.c_str());
            break;
        case ERR_INVALID_MSPG_INSTR:
            sprintf(message,"%s is an invalid micro instruction in a USeq pattern.", errMsg2.c_str());
	    break;
        case ERR_INVALID_USEQ_WAIT_USAGE:
            sprintf(message,"%s invalid USEQ_WAIT usage, the USEQ_WAIT modifier can only be used with CLOOP instructions.", errMsg2.c_str());
	    break;
        case ERR_INVALID_MSPG_JMP:
            sprintf(message,"Cannot jump out of USEQ/USEQ_END block in a USeq pattern.");
	    break;
        case ERR_MSPG_WFTREFS:
            sprintf(message,"USeq patterns must use the same Waveform Reference for all vectors in a USEQ/USEQ_END block.");
	    break;
        case ERR_MSPG_USEQ_PINS:
            sprintf(message,"USeq patterns must use the same USeqPins for all vectors in a USEQ/USEQ_END block.");
	    break;
        case ERR_LABEL_ON_PREV_COND:
            sprintf(message,"labels are not allowed on vectors which contain a COND micro-instruction and are immeadiately followed by a vector with a %s micro-instruction.", errMsg2.c_str());
            break;
        case ERR_END_LOOP_MISMATCH:
            sprintf(message,"Mismatch <%s> found.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_NESTED_LOOP:
            sprintf(message,"Exceed maximum nested loops <%s>.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_NESTED_LOOP_MSPG:
            sprintf(message,"Exceed maximum nested loops <%s> in a USeq pattern.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_JTC:
            sprintf(message,"Exceed maximum jump target cache blocks <%s>.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_NESTED_JSR:
            sprintf(message,"Exceed maximum nested JSRs <%s>.", errMsg2.c_str());
            break;
        case ERR_JSR_IN_LOOP:
            sprintf(message,"JSR is not allowed in a loop.");
            break;
        case ERR_CJSR_IN_LOOP:
            sprintf(message,"CJSR is not allowed in a loop.");
            break;
        case ERR_JSRI_IN_LOOP:
            sprintf(message,"JSRI is not allowed in a loop.");
            break;
        case ERR_CJSRI_IN_LOOP:
            sprintf(message,"CJSRI is not allowed in a loop.");
            break;
        case ERR_EXCEED_MAX_SEND_REF_WF:
	    sprintf(message,"<SELECT %s>. the  SELECT instance number exceeds maximum allowed <%d>.", errMsg2.c_str(), GX_MAX_SEND_REF_WAVEFORM-1);
            break;
        case ERR_MSPG_INIT:
            sprintf(message, "SELECT packet number must start at 0 and increase in ascending order for a single pattern.");
            break;
        case ERR_START_MS:
            sprintf(message, "Usage of USEQ micro instruction is not correct");
            break;
        case ERR_END_MS:
            sprintf(message, "Usage of USEQ_END micro instruction is not correct");
            break;
        case ERR_INVALID_MSPG_STRUCTURE:
            sprintf(message, "Invalid USeq pattern structure, the USeq pattern must only contain USEQ/USEQ_END blocks");
            break;
        case ERR_NO_JSR_LABEL_BEFORE_RET:
            sprintf(message, "No JSR label is associated with a RET micro instruction.");
            break;
        case ERR_JSR_LABEL_WO_RET:
            sprintf(message, "JSR label <%s> is not associated with a RET micro instruction.", errMsg2.c_str());
            break;
        case ERR_REPEATI_TABLE_TOO_LARGE:
            sprintf(message, "RPTi index exceeds maximum RPTi lookup table <%d> allowed.", MAX_RPTi_RAM_SIZE);
            break;
        case ERR_MIN_TOTAL_SCAN_LEN_PER_PATTERN:
            sprintf(message, "Total number of scan elements <%s> per pattern is less than minimum <%d> required.", errMsg2.c_str(), MIN_GX_TOTAL_SCAN_LEN_PER_PATTERN);
            break;
        case ERR_MIN_MSPG_SUB_VEC:
            sprintf(message, "The number of USeq subroutine vectors is %s. The minimum number of vectors required in an USeq subroutine is %d.", errMsg2.c_str(), MIN_GX_MSPG_SUB_VEC);
            break;
        case ERR_FLAG_NOT_SUPPORT:
            sprintf(message, "%s is not supported for SETFLAG or RESETFLAG .", errMsg2.c_str());
            break;
        case ERR_STOP_KA_IN_LOOP:
            sprintf(message, "STOP_KA is not allowed in a loop.");
            break;
        case ERR_LAST_2_VEC:
            sprintf(message, "%s can't be on last two vectors.", errMsg2.c_str());
            break;
        case ERR_PREV_NOP:
            sprintf(message,"No micro instruction is allowed on the vector which precedes a %s instruction.", errMsg2.c_str());
            break;
        case WRN_MTD_CJMP:
            sprintf(message,"The conditional micro instruction CJMP will not generate a synchronous event across the multiple time domains when using the CPU to control the condition.");
	    warning = true;
            break;
        case ERR_INVALID_MTD_RPT_VALUE:
            sprintf(message,"Invalid RPT value,  %s is not supported in a multiple time domain pattern.", errMsg2.c_str());
	    break;
        case ERR_INVALID_MSPG_RPT_VALUE:
            sprintf(message,"Invalid RPT value, the maximum value in USeq pattern is %d.", 0xFFFFF);
	    break;
        case ERR_INVALID_KAP_RPT_VALUE:
            sprintf(message,"Invalid RPT value, the maximum value in Kap pattern is %d.", 0xFFFFF);
	    break;
        case ERR_KAP_MTD_CYCLES:
            sprintf(message,"GX: The Keep Alive pattern does not have the minimum number of cycles for multiple time domain (%d cycles required).",MinMTDKapCycles);
	    //            sprintf(message,"GX: The Keep Alive pattern for Domain %s does not have the minimum number of cycles for multiple time domain (%d cycles required).", errMsg2.c_str(), MinMTDKapCycles);
	    break;
       case ERR_ALIGN_REF_NOT_SUPPORTED:
          sprintf(message,"Align reference is not supported on GX instrument.");
	   break;
       case ERR_SELECT_WITH_NO_REFS:
	   sprintf(message,"Select use but no corresponding PinReferences are contained in the pattern.");
	   break;
       case ERR_DATA_RATIO_ALIAS_ERR:
	   sprintf(message,"DataRatio transltion error. The following pins have different data for vectors with RPT or RPT_CPU:  %s.", errMsg2.c_str());
	   break;
       case ERR_INVALID_PIN_REF_USEQ:
	   sprintf(message,"Invalid PinReference usage, %s", errMsg2.c_str());
	   break;

        case ERR_INVALID_USEQ_VALUE:
            sprintf(message,"<USEQ %s>, Invalid USEQ value, the value must be greater than or equal to %d and less than or equal to %d", errMsg2.c_str(), GX_MIN_USEQ_VALUE, GX_MAX_USEQ_VALUE);
	    break;
        case ERR_INVALID_INST_NOT_USEQ:
            sprintf(message,"Invalid micro instruction, '%s' is only supported for Pattern type: USeq.", errMsg2.c_str());
	    break;
        default:
            sprintf(message,"Unknown error in pattern translation.");
            break;
    }

    sprintf(errMsg, "GX Translation, line %d: %s\n", evoLineNumber, (const char*) message);
    return warning;
}

void GX_Translator::InitTranslation()
{
    m_pDestGXLV = GX_PatternLVManager::Instance()->GetPatternLVForTranslation(m_destLV);
    if ( m_pDestGXLV != NULL )
        m_pDestGXLV->InitTranslation();
}

// Set up translation for setting the flags.
// More than one flag can be set at a time so have to check them all.
// Stinger can't support flags on and off being set at the same time
// so we have to error for this situation.
//  Bit 0 and 1 are reserved.
// SEQ_STAT_FLG Flag register bits:
//   8  7654 3210
//   1  1111 1111
// bit10 is set for MBSY
// bit 8 is set for SEQF
// bit 7 is set for F3
// bit 6 is set for F2
// bit 5 is set for F1
// bit 4 is set for CPU
// bit 3 is set for IFAIL
// bit 1 is set for MATCH
// bit 0 is set for FRM_START
int GX_Translator::TranslateFlags(unsigned int value, unsigned int& set_flag)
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
        ret_value |= SEQ_STAT_FLG::SEQ_STAT_FLG_F1;  // program bit 5
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

    // Look at FLAG2
    // Pick off bits 2,3
    result = FLAG_F2_MASK & value;
    flag_on = (result & 0x4) >> 2;
    flag_used = (result & 0x8) >> 3;
    if (flag_used) {
        ret_value |= SEQ_STAT_FLG::SEQ_STAT_FLG_F2;  // program bit 6
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

    // Look at FLAG3
    // Pick off bits 4,5
    result = FLAG_F3_MASK & value;
    flag_on = (result & 0x10) >> 4;
    flag_used = (result & 0x20) >> 5;
    if (flag_used) {
        ret_value |= SEQ_STAT_FLG::SEQ_STAT_FLG_F3;  // program bit 7
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

    // Look at SEQF
    // Pick off bits 10,11
    result = FLAG_SEQF_MASK & value;
    flag_on = (result & 0x1000) >> 12;
    flag_used = (result & 0x2000) >> 13;
    if (flag_used) {
        ret_value |= SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF;  // program bit 8
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

    // Look at MBSY
    // Pick off bits 14,15
    result = FLAG_MBSY_MASK & value;
    flag_on = (result & 0x4000) >> 14;
    flag_used = (result & 0x8000) >> 15;
    if (flag_used) {
        ret_value |= (0x1 << SEQ_STAT_FLG::SEQ_STAT_FLG_MBSY_BIT);  // program bit 10
        set_flag |= (flag_on) ? FLAG_ON : FLAG_OFF;
    }

    return ret_value;
}

// *pOpcond : opcode condition which is 3-bit wide field in 64-bit instruction
int GX_Translator::TranslateCondition(unsigned int value, unsigned int *pOpCond)
{
    int returnVal = 0;

    *pOpCond = CondEval;
    switch (value) {
        case UTL_COND_SEQF:
            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT;     // SEQF is bit 8 in the register
            *pOpCond = SeqF;
            break;
	    /*
        case UTL_COND_CPU:
            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_CPU_BIT;    // f1 is bit 4 in the register
            *pOpCond = CPUFlag;
            break;
	    */
        case UTL_COND_F1:
            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_F1_BIT;    // f1 is bit 5
            *pOpCond = UserFlag1;
            break;
        case UTL_COND_F2:
            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_F2_BIT;    // f2 is bit 6 in the register
            *pOpCond = UserFlag2;
            break;
        case UTL_COND_F3:
            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_F3_BIT;    // f3 is bit 7 in the register
            *pOpCond = UserFlag3;
            break;
        case UTL_COND_USBF:

	    // temporary change <COND USBF> to eval 9
            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START_BIT;    // f3 is bit 10 in the register
	    //            returnVal = SEQ_STAT_FLG::SEQ_STAT_FLG_MBSY_BIT;    // f3 is bit 10 in the register
            *pOpCond = MspgBsy;
            break;
        default:
            returnVal = -1;
            *pOpCond = UnCond;
            break;
    }
    return returnVal;
}




bool isLoopInstr(unsigned int type1) 
{
    bool isLoop = false;
    if (type1 == UTL_GENERIC_START_LOOPA  || type1 == UTL_GENERIC_START_LOOPB  ||
        type1 == UTL_GENERIC_START_LOOPC  || type1 == UTL_GENERIC_START_LOOPD  ||
        type1 == UTL_GENERIC_START_LOOPE  || type1 == UTL_GENERIC_START_LOOPF  ||
        type1 == UTL_GENERIC_START_LOOPG  || type1 == UTL_GENERIC_START_LOOPH  ||
        type1 == UTL_GENERIC_START_CLOOPA || type1 == UTL_GENERIC_START_CLOOPB ||
        type1 == UTL_GENERIC_START_CLOOPC || type1 == UTL_GENERIC_START_CLOOPD ||
        type1 == UTL_GENERIC_START_CLOOPE || type1 == UTL_GENERIC_START_CLOOPF ||
        type1 == UTL_GENERIC_START_CLOOPG || type1 == UTL_GENERIC_START_CLOOPH)
        isLoop = true;
    return isLoop;
}

int GX_Translator::CheckType2Instrs(unsigned int &instr, unsigned int &operand, bool mspgPat, std::string& errMsg)
{
    unsigned int temp_instr = 0;
    unsigned int type2 = instr & UTL_GENERIC_TYPE2_MASK;
    if ( type2 > 0)  {
        if ( (instr & UTL_GENERIC_TYPE1_MASK) > 0 )  { // can't have type 1 and 2 together.
	    unsigned int type1 = instr & UTL_GENERIC_TYPE1_MASK;
	    // Loop, Cloop, WAITUSEQ are alloed in non mspg pattern
	    if (!(isLoopInstr(type1) && ((type2 & UTL_GENERIC_WAIT_USEQ) == UTL_GENERIC_WAIT_USEQ) && mspgPat == false)) {
		errMsg = GetType1InstrName(instr, -1) + " and " + GetType2InstrName(instr);
		return ERR_MICRO_TYPE1_CONFLICT;
	    }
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
	else if (mspgPat && (((instr & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE) || ((instr & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE))) {
	    errMsg = GetType2InstrName(instr);
	    return ERR_INVALID_MSPG_INSTR;
	}
        else {
	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE ) {
		// set instr to instructions that do a ClearFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED);
                operand |= GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
            }
            else if ( (instr & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
            }
	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED ) {
		// set instr to instructions that do a ClearFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED);
                operand |= GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL;
            }
            else if ( (instr & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL;
            }

	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_MATCH;
            }
	    
            if ( temp_instr != 0 )
                instr  = temp_instr;
        }
    }
    return ERR_NONE;
}

// Check loop restriction, up to 8 nested loops with 32-bit loop count supported.
// Higher 12-bit loop count stored as a parameter with LOOPA~H. Lower 20-bit
// loop count stored as a parameter with ENDLOOPA~H.
// HW limitation check: NOP before JUMP
unsigned int  GX_Translator::CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, 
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
    } else
        return ERR_NONE;
}

// check if loop head and loop end match. Return true if find such a match. Otherwise return false;
bool GX_Translator::CheckLoopEnd(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCnt, unsigned int *pLoopLevel)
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
            case UTL_GENERIC_START_LOOPC:
            case UTL_GENERIC_START_LOOPD:
                headStart = UTL_GENERIC_START_LOOPA;
                endStart = UTL_GENERIC_END_LOOPA;
                break;

            case UTL_GENERIC_START_LOOPE:
            case UTL_GENERIC_START_LOOPF:
            case UTL_GENERIC_START_LOOPG:
            case UTL_GENERIC_START_LOOPH:
                headStart = UTL_GENERIC_START_LOOPE;
                endStart = UTL_GENERIC_END_LOOPE;
                break;

            case UTL_GENERIC_START_CLOOPA:
            case UTL_GENERIC_START_CLOOPB:
            case UTL_GENERIC_START_CLOOPC:
            case UTL_GENERIC_START_CLOOPD:
                headStart = UTL_GENERIC_START_CLOOPA;
                endStart = UTL_GENERIC_END_CLOOPA;
                break;

            case UTL_GENERIC_START_CLOOPE:
            case UTL_GENERIC_START_CLOOPF:
            case UTL_GENERIC_START_CLOOPG:
            case UTL_GENERIC_START_CLOOPH:
                headStart = UTL_GENERIC_START_CLOOPE;
                endStart = UTL_GENERIC_END_CLOOPE;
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
        if ( ((loopInstr - endStart) == diff) && (loopCnt == 0 || ((loopCnt <= MAX_GX_LOOP_COUNT) && (loopCnt >= MIN_GX_LOOP_COUNT))) ) {
            *pLoopLevel = size;
            return true;
        } else
            return false;

    }
    return false;
}

// Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
// Return loop stack size which represents current loop depth after adding the specified loop.
unsigned int GX_Translator::AddLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd)
{
    LoopStackStruct aLoop(loopInstr, loopCount, loopStart, loopEnd);
    pLoopStack->push(aLoop);
    return pLoopStack->size();
}

// return nested loop level after pop an element from loop stack.
bool GX_Translator::PopLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopLevel)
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

bool GX_Translator::GetTopLoopCount(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopCount)
{
    if ( pLoopStack->size() > 0 ) {
        *pLoopCount = pLoopStack->top().loopCount;
        return true;
    } else {
        *pLoopCount = 0;
        return false;
    }
}

// Check JSR restriction, up to 4 nested JSRs supported.
unsigned int GX_Translator::CheckJsr(std::stack<unsigned int> *pJsrStack, unsigned int *pJsrLevel)
{
    unsigned int size = pJsrStack->size();
    *pJsrLevel = size;
    if ( size == PVPG_VECTOR_CACHE::MAX_NESTED_JSR ) {
        return ERR_EXCEED_MAX_NESTED_JSR;
    } else
        return ERR_NONE;
}

void GX_Translator::RegisterLabelType(std::vector<std::string > labelStr, unsigned int type)
{
    for ( int i = 0; i < labelStr.size(); i++ ) {
        std::map<std::string, LabelLookupStruct>::iterator labelIt = m_labelLookup.find(labelStr[i]);
        if ( labelIt == m_labelLookup.end() ) {
            LabelLookupStruct newLabel(type, 0xFFFFFFFF);
            m_labelLookup.insert(std::make_pair(labelStr[i], newLabel));  // can we assume vector address for non-resolved label is 0
        }
    }

    std::map<std::string, LabelLookupStruct>::iterator pos;
    for ( pos = m_labelLookup.begin(); pos != m_labelLookup.end(); pos++ ) {
        for ( int i = 0; i < labelStr.size(); i++ ) {
            if (  (labelStr[i] == pos->first) && (type != pos->second.labelType) ) {
                pos->second.labelType = type;
            }
        }
    }
}



// Write RPTi lookup table to the file
int GX_Translator::WriteRPTiLookupTable()
{
    unsigned int numBytes = m_pDestGXLV->GetSizeOfRPTiLookup();
    if ( numBytes > 0 ) {
        bool allocStatus = m_destLV.AllocTSData(GX_WS_RPT_INDIRECT_DATA_SIZE,
                                            sizeof(unsigned int),
                                            UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) {
            return -1;
        } else {
            allocStatus = m_destLV.AllocTSData(GX_WS_RPT_INDIRECT_DATA,
                                                numBytes,
                                                UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
            if ( !allocStatus )
                return -1;
        }

        std::map<unsigned int, std::vector<GX_RPTiVecInfo> > rptiLookup = m_pDestGXLV->GetRPTiLookupTable();
        std::vector<unsigned int> rptiLookupOrderMap = m_pDestGXLV->GetRPTiLookupTableRepeats();
        GX_RPTiUsage *pRPTiUsage = new GX_RPTiUsage(rptiLookup, rptiLookupOrderMap);
        if ( !pRPTiUsage )
            return -1;

        std::vector<unsigned int> rptiLookupData;
        pRPTiUsage->Serialize(rptiLookupData);
#ifdef DEBUG_GX_TRANSLATOR
        std::cout << "RPTi data after serialization and before going to hardware" << std::endl;
        for ( unsigned int i = 0; i < rptiLookupData.size(); i++ )
        {
            std::cout << i << "\t" << rptiLookupData[i] << std::endl;
        }

        pRPTiUsage->Deserialize(rptiLookupData);
        pRPTiUsage->DebugDump(stdout, 0);
#endif
        unsigned int *buf = (unsigned int*)&(*&rptiLookupData)[0];

        bool writeStatus = m_destLV.SetTSData(GX_WS_RPT_INDIRECT_DATA_SIZE, &numBytes, sizeof(unsigned int));
        if ( !writeStatus ) {
	    delete pRPTiUsage;
            return -1;
        } else {
            if (m_pDestGXLV->GetNumOfRPTiUsage() > 0)
                m_pDestGXLV->AddSectionUsed(GX_WS_RPT_INDIRECT_DATA_SIZE);
            writeStatus = m_destLV.SetTSData(GX_WS_RPT_INDIRECT_DATA, buf, numBytes);
            if ( !writeStatus )
	    {
	        delete pRPTiUsage;
                return -1;
	    }
            if (m_pDestGXLV->GetNumOfRPTiUsage() > 0)
                m_pDestGXLV->AddSectionUsed(GX_WS_RPT_INDIRECT_DATA);
        }
#ifdef DEBUG_GX_TRANSLATOR
        int numRPTi = m_pDestGXLV->GetNumOfRPTiUsage();
        std::cout << std::endl << "RPTi Lookup Data: NumEntries = " << std::dec << numRPTi << ", BufSizeInBytes =" << numBytes << std::endl;

        std::map<unsigned int, std::vector<GX_RPTiVecInfo> > rptiTable = m_pDestGXLV->GetRPTiLookupTable();
        std::vector<unsigned int> rptiLookupRepeats = m_pDestGXLV->GetRPTiLookupTableRepeats();

        std::cout << std::dec << "Index    RepeatCount    VectorLocations" << std::endl;

        std::map<unsigned int, std::vector<unsigned int> >::iterator iter;
        for ( int index = 0; index < rptiLookupRepeats.size(); index++ ) {
            unsigned int  rptValue = rptiLookupRepeats[index];
            iter = rptiTable.find(rptValue);

            std::cout << std::dec << index << "\t" << iter->first << "\t";
            std::vector<unsigned int > vecLocs = iter->second;
            for ( int i = 0; i < vecLocs.size(); i++ ) {
                std::cout << vecLocs[i] << " ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
#endif
        if ( pRPTiUsage )
            delete pRPTiUsage;
    }
    return 0;
}


int GX_Translator::WriteRetLookupTable()
{
    unsigned int numRet = m_retLookup.size();
    if ( numRet == 0 )
        return 0;

    int numBytes = m_retLookup.size() * sizeof(unsigned int) + sizeof(unsigned int);
    bool allocStatus = m_destLV.AllocTSData(GX_WS_RET_DATA_SIZE,
                                             sizeof(unsigned int),
                                             UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
    if ( !allocStatus ) {
        return -1;
    }  else {
        allocStatus = m_destLV.AllocTSData(GX_WS_RET_DATA,
                                           numBytes,
                                           UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus )
            return -1;

        std::vector<unsigned char> globalBuff;
        globalBuff.resize(numBytes);

        unsigned int *buf = (unsigned int*)&globalBuff[0];
        unsigned int *savedBuf = buf;
        *buf =  numRet;

#ifdef DEBUG_GX_TRANSLATOR
        std::cout << "Writing RET Lookup Table to upf: NumRets = " << std::dec << *buf << ", NumBytes = " << numBytes << std::endl;
        std::cout << std::setw(10) << std::setfill(' ') << "Index" <<
        std::setw(20) << std::setfill(' ') << "VecLoc" << std::endl;
#endif
        buf++;

        for ( unsigned int index = 0; index < m_retLookup.size(); index++ ) {
#ifdef DEBUG_GX_TRANSLATOR
            std::cout << std::setw(10) << std::setfill(' ') << index <<
                        std::setw(20) << std::setfill(' ') << m_retLookup[index] << std::endl;
#endif
            *buf = m_retLookup[index];
            buf++;
        }

        bool writeStatus = m_destLV.SetTSData(GX_WS_RET_DATA_SIZE, &numBytes, sizeof(int));
        if ( !writeStatus )
            return -1;
        m_pDestGXLV->AddSectionUsed(GX_WS_RET_DATA_SIZE);
        writeStatus = m_destLV.SetTSData(GX_WS_RET_DATA, savedBuf, numBytes);
        if ( !writeStatus )
            return -1;
#ifdef DEBUG_GX_TRANSLATOR
        std::cout << std::endl;
#endif
        m_pDestGXLV->AddSectionUsed(GX_WS_RET_DATA);
    }
    return 0;
}

// ***************************************************************************************
//     GX_TranslatorManager class
// ***************************************************************************************

GX_TranslatorManager* GX_TranslatorManager::m_instance = 0;    // static singleton pointer

GX_TranslatorManager::GX_TranslatorManager()
{
}

GX_TranslatorManager::~GX_TranslatorManager()
{
    for (std::vector<GX_Translator*>::iterator iter(m_translateArray.begin()); iter != m_translateArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_translateArray.clear();
}

