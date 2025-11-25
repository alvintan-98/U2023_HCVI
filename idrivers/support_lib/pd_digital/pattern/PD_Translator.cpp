#include "PD_Translator.h"
#include "UTLDigitalSupport.h"
#include "UTLCommonDigitalSupport.h"
//#include "EVO_AliasMap.hxx"

#include <iomanip>
#include <sstream>
#include <bitset>

#include <algorithm>    // std::sort

//#define DEBUG_PD_TRANSLATOR            1
//#define DEBUG_PD_PATSEL_TRANSLATOR    1
const int MinMTDKapCycles = 1;

using namespace PD_OPCODE;
using namespace PVPG_VECTOR_CACHE;
using namespace PD_PD3PAT;
using namespace PDPat;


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


PD_TranslationData::
PD_TranslationData(std::vector<int>& pinList, UTLPatternNamespaceSupport nameSpace):
    cellIds(),
    patPinList(pinList),
    numVectors(0),
    rptValue(0),
    patNameSpace(nameSpace),
    aliasMaps(),
    aliasDirCache()
    
    
{
    int largestPgid = *std::max_element(pinList.begin(), pinList.end());
    cellIds.resize(largestPgid+1, -1);
    std::vector<int>::iterator pin_it;

    // initalize the per pin AliasMap data.
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        UTLAliasMapSupport aliasMap = patNameSpace.GetAliasMap(pin_pgid);
        aliasMap.EnableCache();
        aliasMaps[pin_pgid] = aliasMap;

        std::map<short int,  UTLAliasMapSupport::UTLAliasDirection> cellidToDir;
        aliasDirCache[pin_pgid] = cellidToDir;
    }

}
               
        
PD_TranslationData::
~PD_TranslationData() 
{
    std::vector<int>::iterator pin_it;
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        UTLAliasMapSupport aliasMap = aliasMaps[pin_pgid];
        aliasMap.DisableCache();
    }   
}


// --------------------------------------------------------------------------------------
// returns array of cellids for the specified vector offset. The pins which are not
// in the pinList will have a cellid which is -1.
// --------------------------------------------------------------------------------------
std::vector<short int> PD_TranslationData::
GetVectorData(int offset, std::vector<std::vector< short int> >& srcVecData)
{
    int largestPgid = *std::max_element(patPinList.begin(), patPinList.end());
    std::vector<short int> vecData(largestPgid+1, -1);
    std::vector<int>::iterator pin_it;
    
    // get all the pin data cellids for the specified vector
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        short int cellid = srcVecData[pin_pgid][offset];
        vecData[pin_pgid] = cellid;
    }
    return vecData;
}

    
// --------------------------------------------------------------------------------------
// Check vectorData in srcVecData for valid aliases, then check to see if the data
// can be compressed with previous vectors. Set compressData to true if vector is compressed
// and false if it cannot be compressed with previous data. compareData will be true if
// the vector contains compare aliases. Return value is true there are alias errors, and false
// if the vector contains invalid aliases.
// --------------------------------------------------------------------------------------
bool PD_TranslationData::
CheckVectorData(UTLSrcPatVarSupport srcLV,
                int srcVector, 
                bool kapPattern,
                std::vector< short int>& srcVecData,
                bool& compareData)
    
{
    bool aliasError = false;
    compareData = true;
    std::vector<short int> currentData;

    std::string errorMsg;
    std::string invalidAliasesMsg;
    std::set<char> invalidAliases;
    std::string kapInvalidAliasesMsg;
    std::set<char> kapInvalidAliases;

    // get all the pin data cellids for the specified vector
    std::vector<int>::iterator pin_it;
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        short int lcellid = srcVecData[pin_pgid];
        short int cellid = lcellid;
#if !defined(STAND_ALONE)        
        std::vector<int> lcellToCell = srcLV.GetLCellIdToCellIdLookup(pin_pgid);
        if (lcellid < lcellToCell.size())
            cellid = lcellToCell[lcellid];
        else {
            std::cout << "Internal Translation error, cannot lookup cellid for Kap Pattern " << srcLV.GetName() << std::endl;
            return false;
        }
#endif

        // check the current vector for invalid aliases (PD digital can only have compare aliases)

        std::map<short int, UTLAliasMapSupport::UTLAliasDirection>& cellToDirCache = aliasDirCache[pin_pgid];
        if (cellToDirCache.find(cellid) == cellToDirCache.end()) {
            UTLAliasMapSupport& pinAliasMap = aliasMaps[pin_pgid];
            const char alias = patNameSpace.GetAlias(pin_pgid, cellid);

            // get the cellid direction and add it to the cache.
            UTLAliasMapSupport::UTLAliasInfo aliasInfo = pinAliasMap.GetAliasInfo(alias);
            cellToDirCache[cellid] = aliasInfo.AliasDirection;
        }

        UTLAliasMapSupport::UTLAliasDirection  cellDir = cellToDirCache[cellid];
        if (cellDir != UTLAliasMapSupport::UTL_AM_DIR_OUTPUT && cellDir != UTLAliasMapSupport::UTL_AM_DIR_MASK) {
            // the cell direction is not valid for this pin
            aliasError = true;
            const char alias = patNameSpace.GetAlias(pin_pgid, cellid);
            if (alias != -1)
                if (invalidAliases.find(alias) == invalidAliases.end())
                    {
                        if (invalidAliases.size() > 0)
                            invalidAliasesMsg += ", ";

                        invalidAliases.insert(alias);
                        
                        invalidAliasesMsg += alias;
                    }
        }
        if (kapPattern && cellDir != UTLAliasMapSupport::UTL_AM_DIR_MASK) {
            // Keep Alive patterns can only have masked pin data

            aliasError = true;
            const char alias = patNameSpace.GetAlias(pin_pgid, cellid);
            if (alias != -1)
                if (kapInvalidAliases.find(alias) == kapInvalidAliases.end()) {
                    if (kapInvalidAliases.size() > 0)
                        kapInvalidAliasesMsg += ", ";

                    kapInvalidAliases.insert(alias);
                    kapInvalidAliasesMsg += alias;
                }
        }
            
        if (cellDir != UTLAliasMapSupport::UTL_AM_DIR_OUTPUT)
            compareData = false;
    }
    if (aliasError) {
        int srcLineNumber =0;
        std::string fileName;
        srcLV.GetFileAndLine(srcVector, fileName, srcLineNumber);

        if (invalidAliasesMsg.size() > 0) {
            if (invalidAliasesMsg.size() == 1)
                std::cout << "Invalid alias usage on line " << srcLineNumber << " . The Direction on type PD pins can only be Output or Mask. The following alias is not valid:  " << invalidAliasesMsg << std::endl;
            else
                std::cout << "Invalid alias usage on line " << srcLineNumber << " . The Direction on type PD pins can only be Output or Mask. The following aliases are not valid:  " << invalidAliasesMsg << std::endl;
        }
        if (kapInvalidAliasesMsg.size() > 0) {
            if (kapInvalidAliasesMsg.size() == 1)
                std::cout << "Invalid alias usage in KAP pattern on line " << srcLineNumber << " . The Direction on type PD KAP pins can only be Mask. The following alias is not valid:  " << kapInvalidAliasesMsg << std::endl;
            else
                std::cout << "Invalid alias usage in KAP pattern on line " << srcLineNumber << " . The Direction on type PD KAP pins can only be Mask. The following aliases are not valid:  " << kapInvalidAliasesMsg << std::endl;
        }
        return aliasError;
    }


    return aliasError;
}

void PD_TranslationData::
CheckVectorCompression(UTLPatternMicroInstrData& currentMicro,
                       int nextMicroInstr,
                       std::vector< short int>& srcVecData,
                       bool& compressible,
                       bool& dataCompressed) 
{
    compressible = false;
    dataCompressed = false;

    // check to see if the current micro-instruction is compressible or not (only rpt and nop instructions are compressible
    if (((currentMicro.IsRptOnly() && currentMicro.ContainsSendPipeline() == false && currentMicro.ContainsMatchPipeline() == false) || currentMicro.IsNOP())) {
        
        // if the instruction is a rpt and the next instr requires a NOP preceding it the rpt must be compressed with previous
        // vectors to be able to be used. In that case the compressed rpt value with be split to satisify the preceeding nop
        // requirement.
        
        bool nextInstrRequiresNop = false;
        if (currentMicro.IsRptOnly() &&  ((nextMicroInstr >= UTL_GENERIC_END_LOOPA && nextMicroInstr <= UTL_GENERIC_END_LOOPD ) ||
                                          (nextMicroInstr >= UTL_GENERIC_END_LOOPE && nextMicroInstr <= UTL_GENERIC_END_LOOPH ) ||
                                          (nextMicroInstr >= UTL_GENERIC_END_CLOOPA && nextMicroInstr <= UTL_GENERIC_END_CLOOPD ) ||
                                          (nextMicroInstr >= UTL_GENERIC_END_CLOOPE && nextMicroInstr <= UTL_GENERIC_END_CLOOPH ) ||
                                          (nextMicroInstr >= UTL_GENERIC_JUMP_SUB && nextMicroInstr <= UTL_GENERIC_COND_JUMP) ||
                                          (nextMicroInstr == UTL_GENERIC_RET_SUB || (nextMicroInstr >= UTL_GENERIC_END_LOOP_CPU && nextMicroInstr <= UTL_GENERIC_COND_JUMP_SUB_INDIRECT)) ||
                                          (nextMicroInstr == UTL_GENERIC_STOP_KEEP_ALIVE)))
            nextInstrRequiresNop = true;
        
        
        if (nextInstrRequiresNop == false)
            compressible = true;
        
        int count = 1;
        if (currentMicro.IsRptOnly())
            count = currentMicro.GetOperand();
        
        // see vector data is available to potentialy be compressed.
        if (numVectors >= 1) {
            
            // is the vector alias data the same
            if (srcVecData == cellIds) {
                // update the rpt value
                rptValue += count;
                numVectors++;
                dataCompressed = true;
                compressible = true;
            }
        }
    }
}
    
// --------------------------------------------------------------------------------------
// Reset the data after a vector failed to compress.
// --------------------------------------------------------------------------------------
void PD_TranslationData::
ResetCompression (bool compressible, UTLPatternMicroInstrData& currentMicro, std::vector< short int>& srcVecData)
{
    numVectors = 0;
    rptValue = 0;
    if (compressible == true) {
        cellIds = srcVecData;

        int count = 1;
        if (currentMicro.IsRptOnly())
            count = currentMicro.GetOperand();
        rptValue = count;
        numVectors = 1;
    }
}





PD_Translator::PD_Translator(unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV) :
    UTLBaseTranslator(tId),
    m_tId(tId),
    m_utlpat(),
    m_destLV(dest_LV),
    m_srcLV(source_LV),
    m_pDestPDLV(NULL),
    m_destAddr(0),
    
    numSourceVecs(0),
    numSlices(0),
    globalData(),
    mtdType(PD_SingleTimeDomain),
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
    lastCondInstr(0),
    prevInstIsEval(false),
    isEval(false),
    srcBlockStartVec(0),
    lastSrcVectorInBlock(0),
    srcBlockSize(0),
    domainIndex(0),
    srcVecCellData(),
    srcMicroIdData(),
    srcVectorIdData(),
    msg(),
    NumErrors(0),
    enableCompression(false)
    
    
{
}

#if !defined(STAND_ALONE)
#include "thread_exception.hxx"
#endif // !defined(STAND_ALONE)

extern bool LtxUseExceptionsInUnitTest;

void PD_Translator::
ReportError(int offset, int& errNum, std::string& msg) 
{
    static char errMsg[256];

    std::string fileName;
    int srcLineNumber =0;
#if defined(STAND_ALONE)
    m_srcLV.GetFileAndLine(offset, fileName, srcLineNumber);
    bool warning = ProcessError(errNum, srcLineNumber, errMsg, msg);
#else
    bool warning = ProcessError(errNum, offset, errMsg, msg);
#endif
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


int PD_Translator::
WriteDestBlock(int dest_block_num, 
               int& dest_block_offset,
               PD_InstrData& microInstr)

{
    if (NumErrors == 0 &&  microInstr.GetElemCount() > 0 ) {
	int numVecs =  microInstr.GetElemCount();
        int lastSrcVec = microInstr[numVecs-1].GetSrcOffset();
        // update block information
        PDBlockData currentBlock(dest_block_offset, numVecs);
        blockData.push_back(currentBlock);
        dest_block_offset += numVecs;

	//	std::cout << "WriteDestBlock = " << dest_block_num << ". numVecs = " << numVecs << std::endl;

        
        // Allocate Memory in the WorkSpace upstairs for vectorIds
        bool status = m_destLV.AllocTSBlockData(dest_block_num, (int)PD_WS_VECID, numVecs*sizeof(int), 
                                        UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if (status == false) return UTL_PatternTranslationError;

        //  allocate space in the pattern workspace upstairs for the micro-instructions.
        status = m_destLV.AllocTSBlockData(dest_block_num, (int)PD_WS_MICROID, numVecs * sizeof(uint64_t)+ sizeof(int), 
                                      UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if (status == false) return UTL_PatternTranslationError;

        // allocate space in the pattern workspace upstairs for the vector data of the pin
        std::vector<int>::iterator pin_it;
        int pinIndex;
        for (pin_it = destPinList.begin(), pinIndex = 0; pin_it != destPinList.end() && status; pin_it++, pinIndex++) {
            status =  m_destLV.AllocTSBlockData(dest_block_num, (int)PD_WS_PIN_DATA + pinIndex,
                                                numVecs * sizeof(short int),
                                                UTLInstrPatVarSupport::UTL_INST_PAT_LTXZIP);
        }
        if (status == false) return UTL_PatternTranslationError;

        unsigned int* buf = NULL;

        // write the VectorId data
        std::vector<int> compressVecIds(numVecs, -1);
        for (int vecIndex = 0; vecIndex < numVecs; vecIndex++) {
            int srcBlockOffset = microInstr[vecIndex].GetSrcOffset() - srcBlockStartVec;
            compressVecIds[vecIndex] = srcVectorIdData[srcBlockOffset];
        }

        buf = (unsigned int *)compressVecIds.data();
	status = m_destLV.SetTSBlockData(dest_block_num, PD_WS_VECID, buf, numVecs*sizeof(int));
	if (status == false )  return UTL_PatternTranslationError;
        m_pDestPDLV->AddBlockSectionUsed(PD_WS_VECID);
        

        // write the pin cellids
        for (pin_it = destPinList.begin(), pinIndex = 0; pin_it != destPinList.end() && status; pin_it++, pinIndex++) {
            
            int pgid = *pin_it;
            std::vector<short int>& pinCellIds = srcVecCellData[pgid];
            
            std::vector<unsigned short> compressPinCellIds(numVecs, 0);
            for (int vecIndex = 0; vecIndex < numVecs; vecIndex++) {
                int srcBlockOffset = microInstr[vecIndex].GetSrcOffset() - srcBlockStartVec;
                compressPinCellIds[vecIndex] = pinCellIds[srcBlockOffset];
            }

            status =  m_destLV.SetTSBlockData(dest_block_num, (int)PD_WS_PIN_DATA + pinIndex, (void*)compressPinCellIds.data(), numVecs*sizeof(short int));
            if (status == true) m_pDestPDLV->AddBlockSectionUsed(PD_WS_PIN_DATA);
        }

        // Write the microInstr last Serialize clears the data.
        std::vector<unsigned int> dataBuf;
        int bufSize = (numVecs*2) + 1;
	dataBuf.resize(bufSize);
	buf = (unsigned int *)&(dataBuf[0]);
 	microInstr.Serialize(buf, true);  //true -> Serialize the data to write to WS

	status = m_destLV.SetTSBlockData(dest_block_num, PD_WS_MICROID, buf, (bufSize)*sizeof(int));
	if (status == false )  return UTL_PatternTranslationError;
        m_pDestPDLV->AddBlockSectionUsed(PD_WS_MICROID);

        
        int origSrcSize = srcVectorIdData.size();
        if (origSrcSize > vectorBlockSize) {

            // update the source data.  The source data contains one than blocks of data because destination
            // block can span multiple source blocks. Now that the destination block is written update the source
            // data to remove the src vectors that have been translated.
            
            // update the srcVectorIdData
            int srcVecOffset = (lastSrcVec+1) - srcBlockStartVec;

            srcBlockStartVec = lastSrcVec+1;
            srcBlockSize = origSrcSize - srcVecOffset;
            lastSrcVectorInBlock = srcBlockStartVec + srcBlockSize -1;
            
            int srcOffset = 0;
            int blkOffset = 0;
            for (srcOffset = srcVecOffset, blkOffset = 0; srcOffset < origSrcSize; srcOffset++) {
                srcVectorIdData[blkOffset++] = srcVectorIdData[srcOffset]; 
            }
            srcVectorIdData.resize(srcBlockSize);

            // resize src micro-instructions
            for (srcOffset = srcVecOffset, blkOffset = 0; srcOffset < origSrcSize; srcOffset++) {
                srcMicroIdData[blkOffset++] = srcMicroIdData[srcOffset]; 
            }
            srcMicroIdData.resize(srcBlockSize);

            // resize the vector data
            for (pin_it = destPinList.begin(); pin_it != destPinList.end(); pin_it++) {
                int pin_pgid = *pin_it;
                std::vector<short int>& pinData = srcVecCellData[pin_pgid];
                for (srcOffset = srcVecOffset, blkOffset = 0; srcOffset < origSrcSize; srcOffset++) {
                    pinData[blkOffset++] = pinData[srcOffset]; 
                }
                pinData.resize(srcBlockSize);
            }
        }
    }
    return 0;
}


void PD_Translator::
TranslateVecInstrData( std::vector<unsigned int>& prevInsts,
		       bool checkPrevNop,
		       std::vector<PD_InstrDataRec>& VecinstrRecord,
		       PD_InstrData& microInstr)
{
    static PD_InstrDataRec instrRec;
    m_destAddr += 1;
    if (m_destAddr >= 7)
        enableCompression = true;

    if (VecinstrRecord.size() == 0) return;

    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    int errNum =0;

    int inst_index = 0;
    if (VecinstrRecord.size() > 1)
	inst_index = VecinstrRecord.size()-1;

	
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
    
    if (errNum != 0) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}


void PD_Translator::
ProcessBlockEnd(std::vector<PD_InstrDataRec>& VecinstrRecord,
		PD_InstrData& microInstr,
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
	    PD_InstrDataRec& instRec = microInstr[microInstrIndex];
	    VecinstrRecord.push_back(instRec);
	    microInstrIndex++;
	}
    }

    for (int lah_index = 0; lah_index < numToRemove; lah_index++)
	// remove the extra elements for the lookAheadVecs
	microInstr.RemoveLastElement();
    
}




void PD_Translator::
TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs, int srcOffset) 
{

    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;
    instrRecs.clear();
    instrRec.Clear();

    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;

    if ( value == 1 ) {  // change to an increment don't allow to be a repeat.
	destInstr = Inc;
	operand = 0;
    } else {
	destInstr = CondRpt;
	
	
	if (micro.ContainsMatchPipeline()) {
	    instrRec.SetContainsMatchPipelineFlag(true);
	}
	
	if ( value > PD_MAX_31_BIT_VALUE ) {
	    errNum = ERR_REPEAT;
	} else if ( value > (PD_MAX_20_BIT_VALUE) ) { // RPTI used instead
	    destInstr = CondIndirRpt;
	    unsigned int rptIIndex = 0;
	    
	    if ( m_pDestPDLV->AddRptIEntry(value-2, m_destAddr, &rptIIndex) ) {
		if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
		    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		}
		else {
		    operand = rptIIndex;
		}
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
    }
    instrRec.SetOperand(operand);
    instrRec.SetOpcode(destInstr);
    instrRec.SetCondition(condInstr);
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-srcOffset);
    instrRecs.push_back(instrRec);

}


void PD_Translator::
TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{

    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;

    instrRecs.clear();

    // Restriction for PD still exists: The vector containing a RPT_CPU can't be used as the branch-to address of a JMP, JSR, CJMP, or CJSR.
    // Translator does not know whether it is JMP, JSR, CJMP, or CJSR label or not resolved label. So no restriction check is applied here.

    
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
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
    instrRecs.push_back(instrRec);

    unsigned int operand = 0;
    unsigned int rptIIndex = 0;
    if ( m_pDestPDLV->AddRptIEntry(0xFFFFFFFF, m_destAddr, &rptIIndex) ) {
	if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
	    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
	}
	else {
	    operand = rptIIndex;
	}
    }

    if (errNum != 0) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

    // repeat infinite micro used instead
    instrRec.Clear();
    instrRec.SetOpcode(CondIndirRpt);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(CPUFlag);
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

}
 
void PD_Translator::
TranslateCond(UTLPatternMicroInstrData& micro,
	      std::vector<unsigned int>& prevInsts,
	      int nextSrcInstr,
	      bool& checkPrevNop, 
	      std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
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

	// If COND and CJMP/CJSR/CJSRI/CRET are on consecutive vectors, move <COND> up one vector
	    if ( (nextSrcInstr == UTL_GENERIC_COND_JUMP) ||
	     (nextSrcInstr == UTL_GENERIC_COND_JUMP_SUB) ||
	     (nextSrcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
	      (nextSrcInstr == UTL_GENERIC_COND_RET_SUB) ) {
	    
	    if (vectorHasLabel) {
		// error cannot have a label on COND immediately followed by a cjmp, cjsr, cjsri or cret instruction
		errNum = ERR_LABEL_ON_PREV_COND;
	    }
	    
	    if (UTLBaseTranslator::_sourceAddr == 0) {
		errNum = ERR_FIRST_VECTOR;
	    }
	    else {

		if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP && InstMovesUp(prevInsts[((_sourceAddr-1) % 10)]) == false ) {
                    checkPrevNop = true;
		}

		// move the Eval up one vector
		instrRec.Clear();
		instrRec.SetOpcode(Eval);
		instrRec.SetOperand(operand);
		instrRec.SetCondition(UnCond);
		instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
		instrRecs.push_back(instrRec);

		// change orig vector to inc (jmp will be moved here
		instrRec.Clear();
		instrRec.SetOpcode(Inc);
		instrRec.SetOperand(0);
		instrRec.SetCondition(UnCond);
		instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
		instrRecs.push_back(instrRec);
	    }
	} else {
	    // just an eval by itself
	    instrRec.Clear();
	    instrRec.SetOpcode(Eval);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	    globalData.Cond(true);
	}
    }
    
    if (errNum != 0) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }

}


void PD_Translator::
TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{


    static PD_InstrDataRec instrRec;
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
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    
}


void PD_Translator::
TranslateStartLoop(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;

    unsigned int srcInstr = micro.GetInstr();
    switch ( srcInstr ) {


    case UTL_GENERIC_START_CLOOPA:
    case UTL_GENERIC_START_CLOOPB:
    case UTL_GENERIC_START_CLOOPC:
    case UTL_GENERIC_START_CLOOPD:
    case UTL_GENERIC_START_CLOOPE:
    case UTL_GENERIC_START_CLOOPF:
    case UTL_GENERIC_START_CLOOPG:
    case UTL_GENERIC_START_CLOOPH:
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

	    int MaxNestedLoops = PVPG_VECTOR_CACHE::MAX_NESTED_LOOP;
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
		    destInstr = PDLoopStart[mtdType];
		else
		    // FrameStartMTD only is used for conditional loops
		    destInstr = FrameLoopStart;
		
	    } else {
		if ( errNum == ERR_EXCEED_MAX_NESTED_LOOP ) {
		    std::stringstream ss;
		    ss << MaxNestedLoops;
		    ss >> msg;
		}
	    }
	    
	    if (errNum != ERR_NONE) {
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	    }
	    

	    instrRec.Clear();
	    instrRec.SetOpcode(destInstr);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	}
	
    }

}


void PD_Translator::
TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();

    // LOOP_CPU instruction causes the pattern system
    // to enter an infinite pattern loop and sets CPU pattern flag.
    // A NOP is required preceding LOOP_CPU
    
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
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
    instrRecs.push_back(instrRec);
    
    instrRec.Clear();
    instrRec.SetOpcode(PDLoopStart[mtdType]);
    instrRec.SetOperand(OPERAND_20_BIT_MAX);
    instrRec.SetCondition(UnCond);
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);
    
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
    else
	loopLevel = AddLoop(&loopStack, UTL_GENERIC_START_LOOP_CPU, MAX_PD_RPT_COUNT, m_destAddr, 0);
}

void  PD_Translator::
TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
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
	
	destInstr = CondLoopEnd;
	operand = TranslateCondition(value, &condInstr);
	if ( operand == -1 ||  condInstr < SeqF) {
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
	
	if (vectorHasLabel) {
	    // error cannot have a label on ENDLOOP/CENDLOOP instruction
	    errNum = ERR_LABEL_ON_INST;
	}
	
	if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP) {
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



	    // move end loop up one instruction
	    instrRec.Clear();
	    instrRec.SetOpcode(destInstr);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(condInstr);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);

	    // change this instr to inc.
	    instrRec.Clear();
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);

	    PD_ModLoopData modLoopData;
	    modLoopData.endLoopOffset = hwLoopEndAddr;
	    modLoopData.condition = condInstr;
	    globalData.AddLoopStartEnd(loopStart, modLoopData);
	}
	
	if (errNum != 0) {
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
	
    }
}



void  PD_Translator::
TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();

    // Complex micro instruction which requires two distinct instructions to execute.
    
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
	instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change instr to inc.
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	instrRecs.push_back(instrRec);
	
	globalData.EndLoopCPU(true);
    }
    
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}


void PD_Translator::
TranslateJumps(UTLPatternMicroInstrData& micro, 
	       std::vector<unsigned int>& prevInsts, 
	       bool& checkPrevNop, 
	       const std::vector<int>& blockMicros, 
	       std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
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
	    PD_Translator::LabelLookupStruct & labelData = m_labelLookup[sJump2Name];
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
	    if ( m_pDestPDLV->AddRptIEntry(0xFFFFFFFF, m_destAddr, &rptIIndex) ) {
		if ( rptIIndex > MAX_RPTi_RAM_SIZE ) {  // rptI map can only contain 1024 values
		    errNum = ERR_REPEATI_TABLE_TOO_LARGE;
		}
		else {
		    operand = rptIIndex;
		}
	    }
	    
	    instrRec.SetOpcode(CondIndirRpt);
	    instrRec.SetOperand(operand);
	    instrRec.SetCondition(condInstr);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);

	} else {
	    if (vectorHasLabel) {
		// error cannot have a label on JMP instruction
		errNum = ERR_LABEL_ON_INST;
	    }
	    
	    if ( loopLevel > 0 ) {
		errNum = ERR_JUMP_IN_LOOP;
	    }
	    
	    if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
		if (srcInstr == UTL_GENERIC_JUMP  || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND) {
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
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);

	    // change this inst to inc
	    instrRec.Clear();
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
   
	    if ( srcInstr == UTL_GENERIC_COND_JUMP )
		globalData.CondJump(true);
	    else
		globalData.Jump(true);
	}
	
	
	if (errNum != ERR_NONE) {
	    ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
	}
	
      }
    }
}
	

void PD_Translator::
TranslateJmpSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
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
	
	
	if ( srcInstr == UTL_GENERIC_COND_JUMP_SUB || srcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT )
	    condInstr = CondEval;

	if (srcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT || srcInstr == UTL_GENERIC_JUMP_SUB_INDIRECT)
	    indirect = true;
	    
	
	if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
	    if (((srcInstr == UTL_GENERIC_JUMP_SUB) || (srcInstr == UTL_GENERIC_JUMP_SUB_INDIRECT)) || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND) {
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
		instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
		instrRecs.push_back(instrRec);

		// change the instr to a inc
		instrRec.Clear();
		instrRec.SetOpcode(Inc);
		instrRec.SetOperand(0);
		instrRec.SetCondition(UnCond);
		instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
		instrRecs.push_back(instrRec);
	    }
	    
	    if ( srcInstr == UTL_GENERIC_COND_JUMP_SUB || srcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT )
		globalData.CJSR(true);
	    else
		globalData.JSR(true);
	}
	
    }

    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}

void  PD_Translator::
TranslateRetSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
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

    case UTL_GENERIC_RET_SUB:

	if ( loopLevel > 0 ) {
	    errNum = ERR_CRET_IN_LOOP;
	}

	if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
	    if (srcInstr == UTL_GENERIC_RET_SUB || prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_COND) {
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
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
	    instrRecs.push_back(instrRec);

	    // change the instr to a inc
	    instrRec.Clear();
	    instrRec.SetOpcode(Inc);
	    instrRec.SetOperand(0);
	    instrRec.SetCondition(UnCond);
	    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	    instrRecs.push_back(instrRec);
	    
	}
    }
	
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}

void PD_Translator::
TranslateStop(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;

    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;


    unsigned int srcInstr = micro.GetInstr();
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
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

}

void PD_Translator::
TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
    int errNum = ERR_NONE;
    checkPrevNop = true;

    instrRecs.clear();

    // source vector needs a JMP to load the KAP label in the pattern (the last vector).
    // TODO: need TIPattern support for loop micro instruction allowed in a KAP. TIPattern only supports RPT in a KAP.
    
    unsigned int srcInstr = micro.GetInstr();
    
    if ( loopStack.size() > 0 ) {
	errNum = ERR_STOP_KA_IN_LOOP;
    }
    
    if (vectorHasLabel) {
	// error cannot have a label on STOP_KA instruction
	errNum = ERR_LABEL_ON_INST;
    }
    
    if (_sourceAddr > 0 && prevInsts[((_sourceAddr-1) % 10)] != UTL_GENERIC_NOP ) {
        checkPrevNop = true;
    }
    

    
    if ( UTLBaseTranslator::_sourceAddr > 0 ) {

	// move the jsr up one vector
	instrRec.Clear();
	instrRec.SetOpcode(JumpKA);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-1);
	instrRecs.push_back(instrRec);
	
	// change the instr to a inc
	instrRec.Clear();
	instrRec.SetOpcode(Inc);
	instrRec.SetOperand(0);
	instrRec.SetCondition(UnCond);
	instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
	instrRecs.push_back(instrRec);
    } 
    
    globalData.JumpKA(true);

    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}

void PD_Translator::
TranslateMatchInstrs(unsigned int srcInst, unsigned int operand, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
    instrRecs.clear();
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
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

}




void PD_Translator::
TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs)
{
    static PD_InstrDataRec instrRec;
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
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr);
    instrRecs.push_back(instrRec);

    
    if (errNum != ERR_NONE) {
	ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
    }
}


void PD_Translator::
TranslateNop(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs, int srcOffset)
{
    static PD_InstrDataRec instrRec;
    
    instrRecs.clear();
    unsigned int value  = micro.GetOperand();
    unsigned int destInstr = Inc;
    unsigned int condInstr = UnCond;
    unsigned int operand = 0;
    bool condLoop = false;
    
    if ( numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0 && PD_PatternLV::GetMTDMatchEnableFlag()) {
        destInstr = CondSetFlag;
        operand = PD_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START;
    }
    else {
        destInstr = Inc;
        operand = 0;
    }

    instrRec.Clear();
    instrRec.SetOpcode(destInstr);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(UnCond);
    instrRec.SetSrcOffset(UTLBaseTranslator::_sourceAddr-srcOffset);
    instrRecs.push_back(instrRec);
    
}


// ------------------------------------------------------------------------------
// Read the source patterns block data for the specified block. Returns
// the block size
// ------------------------------------------------------------------------------
int PD_Translator::
GetVectorBlockData(const UTLDigitalSlice& slice,
                   bool incBlkStartAddr,
                   int& block)
{

    
    int blockSize = 0;
    bool append = false;
    int origBlockSize  = 0;
    int newBlockSize =  0;
    if (srcMicroIdData.size() == 0) {

        srcBlockStartVec = UTLBaseTranslator::_sourceAddr;
        if (incBlkStartAddr) srcBlockStartVec++;

        srcMicroIdData = m_srcLV.GetMicroInstrIds(block, true);
        blockSize = srcMicroIdData.size();

        srcVectorIdData.clear();
        srcVectorIdData = m_srcLV.GetVectorIds(block, true);
    }
    else {
        // append the data for the next block on the end of the current block data we need all the source block
        // data that was used in the dest block when the dest block is written.
        append = true;
        std::vector<int> newMicros;
        newMicros = m_srcLV.GetMicroInstrIds(block, true);
        newBlockSize = newMicros.size();
        srcMicroIdData.insert(srcMicroIdData.end(), newMicros.begin(), newMicros.end());
        blockSize = srcMicroIdData.size();

        std::vector<int> newVecIds;
        newVecIds = m_srcLV.GetVectorIds(block, true);
        srcVectorIdData.insert(srcVectorIdData.end(), newVecIds.begin(), newVecIds.end());
    }
    lastSrcVectorInBlock = srcBlockStartVec + blockSize -1;
        


    std::vector<int>::iterator pin_it;
    for (pin_it = destPinList.begin(); pin_it != destPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        int offset = 0;
        int buffer_size = blockSize;
        std::vector<short int>& pinData = srcVecCellData[pin_pgid];
        if (append) {
            offset = pinData.size();
            pinData.resize(blockSize);
            buffer_size = newBlockSize;
        }
        
	short int* buffer = &pinData[offset];
	int vblock_size =  m_srcLV.GetVectorData(block, UTL_NormalBlk, pin_pgid, buffer, buffer_size, false, true);
	if (vblock_size < 0 || vblock_size != buffer_size) return -1;
    }
    block++;
    return blockSize;
}


int  PD_Translator::
CheckForEndOfBlock(int& dest_block_num,
                   int& dest_block_offset,
                   int numLookAheadVecs,
                   int srcOffset,
                   PD_InstrData& microInstr)
{
    int status = UTL_PatternTranslationOK;

    // check if at a block boudary, write the block data, for data ratio 1 we need to wait for the vector
    // after the boudary because we might need to modify the last vector of the block before writing the block.
    int numMicrosInBlock = microInstr.GetElemCount();
    if ((numMicrosInBlock == vectorBlockSize+numLookAheadVecs) || UTLBaseTranslator::_sourceAddr+srcOffset == numSourceVecs) {
	
        int numExtraVecs = 0;
        if (numMicrosInBlock > vectorBlockSize)
            numExtraVecs = numMicrosInBlock - vectorBlockSize;

        // end of a block of vectors plus numLookAheadVecs in the next block; update the endof the block
        // and prepare for the start of the next blocl.
        std::vector<PD_InstrDataRec> transInstrRecs;
        ProcessBlockEnd(transInstrRecs, microInstr, numExtraVecs);
        

               

        // write the block data to the DestLV workspace
        status = WriteDestBlock(dest_block_num, dest_block_offset, microInstr);
        
        // if we are writing the last block let the CloseFile write thw workspace to the file.
        // The last block cannot have extra vectors its size will be 8192 or smaller.
        if (numExtraVecs > 0  && NumErrors == 0) {
            // write the workpsace data to the file for the current block.
            m_destLV.WriteVectorBlock();
            
            // add the extra elements from the lookahead to the new block
            for (int index = 0; index < numExtraVecs; index++)
                microInstr.AddElement(transInstrRecs[index]);
        }
        
        // check to see if the last block has extra vectors from the lookahead
        if (numExtraVecs > 0 && UTLBaseTranslator::_sourceAddr+1 == numSourceVecs) {
            dest_block_num++;
            status = WriteDestBlock(dest_block_num, dest_block_offset, microInstr);
        }
        
        dest_block_num++;
    }
    return status;
}


int PD_Translator::
GetLookAheadSrcInstr(const UTLDigitalSlice& slice,
                     int& blockNumber, 
                     int  blockOffset)
{
    int nextSrcInst = UTL_GENERIC_NOP;
    if (UTLBaseTranslator::_sourceAddr == lastSrcVectorInBlock) {
        
        // at the end of the source block. if not at the end of the pattern
        // read the next block of the source pattern to get the next micro-instruction
        if (UTLBaseTranslator::_sourceAddr+1 != numSourceVecs) {
            
            // append the source vector data, pat select and micro-instructions for the next block to (blockMicros, srcVectorIdData, and srcVecCellData)
            srcBlockSize = GetVectorBlockData(slice, true, blockNumber);
        }
    }
    
    if (UTLBaseTranslator::_sourceAddr+1 != numSourceVecs) {
        // read this next micro instr which is in this block.
        int nextMicroId =  srcMicroIdData[blockOffset+1];
        UTLPatternMicroInstrData nextMicro = m_srcLV.GetMicroInstrData(nextMicroId);
        nextSrcInst = nextMicro.GetInstr();
    }
    return nextSrcInst;
}
    

// ------------------------------------------------------------------------------
// Do a Full translation. This function performs micro instruction translation
// as well as hardware error checking.
// ------------------------------------------------------------------------------
//virtual
int PD_Translator::Translate()
{
    int status = UTL_PatternTranslationOK;
    bool bStatus = true;
    int errNum = ERR_NONE;
    boolean doContinue = true;
    NumErrors = 0;
    m_utlpat = m_srcLV.GetParent();

    int domainid = m_destLV.GetDomainId();
    UTLPatternType DestPattype = m_destLV.GetPatternType();
    dataRatio = DestPattype.GetDataRatio();
    if (dataRatio > 1) {
        errNum = ERR_DATA_RATIO_NOT_SUPPORTED;
        ReportError(0, errNum, msg);
        return UTL_PatternTranslationError;
    }
    
    UTLDigitalSlice slice(domainid, dataRatio);
    bool invalidInstr = false;
    std::vector<unsigned int> instrList(10,0);

    std::vector<std::string > lastLabel;

    loopLevel = 0;
    loopCount = 0;
    loopStart = 0;
    loopEnd = 0;
    jsrLevel = 0;

    // one micro-instruction can be expanded to 3 worst case;
    int maxPDInstExpansion = 3;


    static const unsigned int FLAG_USED_MASK = 0xA2A;    // 1010 0010 1010

    UTL_TranslationType type = (UTL_TranslationType)m_destLV.GetTranslationType();


#if !defined(STAND_ALONE)
    m_pDestPDLV = PD_PatternLVManager::Instance()->GetPatternLVForTranslation(m_destLV);
    // For anything else - just request setup for re-translate.
    if ( type != LV_CompleteTranslation ) {
        // returning UTL_PatternTranslationRequired from a partial translation forces a complete re-translation.
        m_destLV.ForceRetranslation();
        if ( m_pDestPDLV )
            m_pDestPDLV->SetLoaderStatus(PD_PatternStale);
        return UTL_PatternTranslationRequired;
    } else if ( type == LV_NoTranslation )
        // nothing to do for this digital type
        return UTL_PatternTranslationOK;

    // complete translation force the pattern to be reloaded.
    m_pDestPDLV->MarkPatternForReload();

#endif // !defined(STAND_ALONE)

    vectorBlockSize = UTLPatternSupport::GetVectorBlockSize();

    destPinList = m_destLV.GetPinList();
    largestPgid = *std::max_element(destPinList.begin(), destPinList.end());

    // set size of full DestBlock (not it might be less than 8192 depending on the dataRatio)
    int numLookAheadVecs = (maxPDInstExpansion-1); 
    int droffset =  1;
    int dest_block_num = 0;
    int dest_block_offset = 0;

    PD_InstrData microInstr(vectorBlockSize);
    PD_InstrData *pMicroInstr = &microInstr;
    numSourceVecs = m_srcLV.GetPatternSize();
    int numSourceBlocks = m_srcLV.GetNumBlocks();
    enableCompression = false;
    int minimumPatSie = 8;

    // check to see if all pins in the src pattern are type pd digital
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("PD"); 
    std::vector<int> srcPinList = m_srcLV.GetPinList();
    std::vector<int> pdPinList;
    int numPdPins = m_srcLV.GetValidDigitalTypePins(slice, digital_typeid, pdPinList);
    bool onlyPdPins = (srcPinList.size() == numPdPins);

    // create the Generic address cross reference object
    InitTranslation();

    PDLoopStart[0] = FrameLoopStart;
    PDLoopStart[1] = FrameLoopStart;
    if (PD_PatternLV::GetMTDMatchEnableFlag())
	PDLoopStart[1] = FrameLoopHead; 


    UTLPatternNamespaceSupport patNameSpace = m_srcLV.GetPatternNameSpace();
    UTLPatternNamespaceSupport patNameSpaceCellids = patNameSpace;
    UTLDigitalSliceIter sliceIter = patNameSpace.GetDigitalSliceIter();
    numSlices = sliceIter.GetNumSlices();
    mtdType = PD_SingleTimeDomain;
    if (numSlices > 1) {
        mtdType = PD_MultiTimeDomain;
#if defined(STAND_ALONE)
        patNameSpaceCellids = UTLPatternNamespaceSupport(domainIndex);
#endif
    }
    mtdType = (numSlices > 1) ? PD_MultiTimeDomain : PD_SingleTimeDomain;
    pattype = m_srcLV.GetPatternType();
    if ( pattype.GetPatternContent() == UTL_KAP_PAT ) {

	if ( numSourceVecs > MAX_PD_KAP_VEC_COUNT ) {
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
            errNum = ERR_KAP_EXCEED_MAX_VECTOR_COUNT;
	    ReportError(0, errNum, msg);
        } else if ( numSourceVecs < MIN_PD_KAP_VEC_COUNT ) {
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



    unsigned int initLoc = 0;
    bool initSeen = false;

    int blockNumber = 0;
    int blockOffset = 0;

    // resize the vec_data arrays  (pins, pin data is stored with the pgid as the index)
    srcVecCellData.resize(largestPgid+1);
    
    // resize the pin block sizes for all the pins used the dest patternlv
    std::vector<int>::iterator pin_it;
    for (pin_it = destPinList.begin(); pin_it != destPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        srcVecCellData[pin_pgid].resize(vectorBlockSize);
    }

    std::vector<std::vector<short int>> pd2Data;
    PD_TranslationData transData(destPinList, patNameSpaceCellids);


    srcBlockSize = GetVectorBlockData(slice, false, blockNumber);
    if (srcBlockSize < 0 ) {
        doContinue = false;
    }


    std::string sJump2Name;

    UTLBaseTranslator::_sourceAddr = 0;
    int srcAddr = UTLBaseTranslator::_sourceAddr;
    //TODO:  UDIG - need to make sure this is done by the translation object initialize method
    //     m_srcLV.SetTranslationState(LV_TranslationInProgress);
    bool allocStatus = false;
    bool writeStatus = false;
    unsigned int *buf;
    int iPatType = m_srcLV.GetPatternType().GetPatternContent();

    UTLPatternType srcPatType = m_srcLV.GetPatternType();
    std::vector<PD_InstrDataRec> transInstrRecs;
    bool previousVecInvalidLastVec = false;



    while ( (UTLBaseTranslator::_sourceAddr < numSourceVecs) && doContinue ) {
        unsigned int srcInstr = Inc;
	unsigned int value = 0;

        bool containsTrig = false;
	bool checkPrevNop = true;
	unsigned int matchInstOperand = 0;

	// At the src pattern block boundary, this is the first vector of the new block, need to read the 
	// source pattern data for this block.
	if ((UTLBaseTranslator::_sourceAddr == (lastSrcVectorInBlock + 1))) {
            
            // read the source vector data, pat select and micro-instructions for the next block
            srcBlockSize = GetVectorBlockData(slice, false, blockNumber);
            
	}

	vectorHasLabel = false;
	
	// translate the source vector data
	blockOffset = UTLBaseTranslator::_sourceAddr - srcBlockStartVec;
	int microId =  srcMicroIdData[blockOffset];
	UTLPatternMicroInstrData micro = m_srcLV.GetMicroInstrData(microId);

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
	srcInstr = micro.GetInstr();
	value = micro.GetOperand();
        std::vector<short int> vectorData = transData.GetVectorData(blockOffset, srcVecCellData);

        bool compressible, dataCompressed, compareData, aliasError = false;
        compressible = false;
        dataCompressed = false;
        int nextSrcInstr = GetLookAheadSrcInstr(slice, blockNumber, blockOffset);

        
        // check for vector data alias and check for possible compression of the vector data
        aliasError = transData.CheckVectorData(m_srcLV, UTLBaseTranslator::_sourceAddr, pattype.GetPatternContent() == UTL_KAP_PAT, vectorData, compareData);
        if (aliasError == false) {
            // check vector compression
            if (enableCompression && vectorHasLabel == false && (!(numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0)))
                transData.CheckVectorCompression(micro, nextSrcInstr, vectorData, compressible, dataCompressed);
        }
        else {
            status = UTL_PatternTranslationError;
        }
        
        if (enableCompression) {
            // translation for pd2, only save the vectors which contain compare data on all pins.
            if (compareData && micro.IsNOP()) {
                int pdSize = pd2Data.size();
                pd2Data.push_back(vectorData);
                m_pDestPDLV->SubmitPd2xVectorAddr(pdSize, UTLBaseTranslator::_sourceAddr);
            }
            
            // check for compression of vector data
            if (dataCompressed && (UTLBaseTranslator::_sourceAddr < numSourceVecs-1)) {
                // compressed vector data process the next vector
                UTLBaseTranslator::_sourceAddr++;
                srcAddr = UTLBaseTranslator::_sourceAddr;
                instrList[UTLBaseTranslator::_sourceAddr % 10] = UTL_GENERIC_NOP;
                continue;
            }
            else {
                
                
                // The current vector is not compressed, get the compressed data from the previous vectors 
                // or the potentially compressible data and update the microInstr with this data.
                if (transData.GetNumCompressedVecs() >= 1) {
                    bool nopsOnly = false;
                    // check the current micro-instruction to see if we need to split the compressed vectors into 2 vectors instead of 1
                    
                    unsigned int rptValue = transData.GetRepeatValue();
                    bool splitCompressedVector = false;
                    if (rptValue > 1) {
                        if  (micro.IsNOP() == false) {
                            if (srcInstr == UTL_GENERIC_COND) {
                                if (((nextSrcInstr == UTL_GENERIC_COND_JUMP) ||
                                     (nextSrcInstr == UTL_GENERIC_COND_JUMP_SUB) ||
                                     (nextSrcInstr == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
                                     (nextSrcInstr == UTL_GENERIC_COND_RET_SUB)) ) {
                                    splitCompressedVector = true;
                                }
                            }
                            else if ((srcInstr >= UTL_GENERIC_END_LOOPA && srcInstr <= UTL_GENERIC_END_LOOPD ) ||
                                     (srcInstr >= UTL_GENERIC_END_LOOPE && srcInstr <= UTL_GENERIC_END_LOOPH ) ||
                                     (srcInstr >= UTL_GENERIC_END_CLOOPA && srcInstr <= UTL_GENERIC_END_CLOOPD ) ||
                                     (srcInstr >= UTL_GENERIC_END_CLOOPE && srcInstr <= UTL_GENERIC_END_CLOOPH ) ||
                                     (srcInstr >= UTL_GENERIC_JUMP_SUB && srcInstr <= UTL_GENERIC_COND_JUMP) ||
                                     (srcInstr == UTL_GENERIC_RET_SUB || (srcInstr >= UTL_GENERIC_START_LOOP_CPU && srcInstr <= UTL_GENERIC_COND_JUMP_SUB_INDIRECT)) ||
                                     (srcInstr == UTL_GENERIC_STOP_KEEP_ALIVE))
                                splitCompressedVector = true;
                        }
                        
                        int numComressed = transData.GetNumCompressedVecs() -1;
                        // split the repeat if this vector if the previous vectors were compressed (numComressed>0) and the previous vector was an
                        // invalid last vector and the vector being translated has a label or this is the last vector in the pattern
                        if (numComressed > 0 && (previousVecInvalidLastVec || pattype.GetPatternContent() == UTL_KAP_PAT) && (vectorHasLabel || (dataCompressed && UTLBaseTranslator::_sourceAddr == numSourceVecs-1)))
                            splitCompressedVector = true;
                        
                        if (splitCompressedVector) {
                            rptValue -= 1;
                            if (rptValue == 1)
                                nopsOnly = true;
                        }
                        
                        if (splitCompressedVector)
                            numComressed -= 1;
                        //                      if (numComressed > 0)
                        //                          std::cout << "Compressed vectors, srcAddr = " << UTLBaseTranslator::_sourceAddr << ", num compressed = " << numComressed << std::endl;
                        
                        // write the compressed RPT micro-instruction and vector data
                        UTLPatternMicroInstrData rptInstr(UTL_GENERIC_REPEAT,  rptValue);
                        TranslateRpt(rptInstr, transInstrRecs,1);  
                        
                        // copy the transInstrRecs into the microInstr array
                        TranslateVecInstrData(instrList, checkPrevNop, transInstrRecs, microInstr);
                        previousVecInvalidLastVec = false;   // previous vector was a nop or rpt
                        
                        int sourceOffset = 0;
                        if (dataCompressed && splitCompressedVector == false)
                            // if this vector is compressed and it is the last source vector it is being processed here and
                            // the end of the block needs to happen at this point. If it is not compressed we are processing
                            // previous vectors and the the check for end should happen after this current vector is processed
                            // which occurs below.
                            sourceOffset = 1;
                        status = CheckForEndOfBlock(dest_block_num, dest_block_offset, numLookAheadVecs, sourceOffset, microInstr);
                        
                    }
                    
                    if (splitCompressedVector || rptValue == 1) {
                        // write a nop for the vector
                        UTLPatternMicroInstrData NopInstr(UTL_GENERIC_NOP,  1);
                        TranslateNop(NopInstr, transInstrRecs,1);  
                        
                        int sourceOffset = 0;
                        if (dataCompressed && splitCompressedVector == true)
                            // if this vector is compressed and it is the last source vector it is being processed here and
                            // the end of the block needs to happen at this point. If it is not compressed we are processing
                            // previous vectors and the the check for end should happen after this current vector is processed
                            // which occurs below.
                            sourceOffset = 1;
                        
                        // copy the transInstrRecs into the microInstr array
                        TranslateVecInstrData(instrList, checkPrevNop, transInstrRecs, microInstr);
                        previousVecInvalidLastVec = false;   // previous vector was a nop or rpt
                        
                        status = CheckForEndOfBlock(dest_block_num, dest_block_offset, numLookAheadVecs, sourceOffset, microInstr);
                        
                        if (splitCompressedVector) 
                            instrList[(UTLBaseTranslator::_sourceAddr-1) % 10] = UTL_GENERIC_NOP;  // fake the translator into thinking the previous source vector is a nop
                    }
                    
                    if (transData.GetNumCompressedVecs() > 1 && nopsOnly == false) {
                        int lastVecOffset = 0;
                        int splitCompOffset = 0;
                        if (splitCompressedVector)
                            // last src vector compressed is one up because of the split
                            splitCompOffset = 1;
                        if (UTLBaseTranslator::_sourceAddr == numSourceVecs-1)
                            // the xref is normally added on the vector after the compressed vectors, for the last vector in the pattern
                            // it is added at the last compressed vector, the source addr has not been incremented to the next vector yet.
                            // This offset will correct the xref entry if the pattern ends on a compressed vector.
                            if (dataCompressed)
                                lastVecOffset = 1;
                        // add an entry into the pd3x Xref
                        int destAddr = ((splitCompressedVector) ?(m_destAddr-2) : (m_destAddr-1));
                        m_pDestPDLV->AddPd3xXrefEntry(UTLBaseTranslator::_sourceAddr-splitCompOffset+lastVecOffset-1, destAddr, destAddr);
                    }
                }
                transData.ResetCompression(compressible, micro, vectorData);
                if ((compressible && (UTLBaseTranslator::_sourceAddr < numSourceVecs-1)) || (dataCompressed && UTLBaseTranslator::_sourceAddr == numSourceVecs-1)) {
                    UTLBaseTranslator::_sourceAddr++;
                    srcAddr = UTLBaseTranslator::_sourceAddr;
                    instrList[UTLBaseTranslator::_sourceAddr % 10] = UTL_GENERIC_NOP;
                    continue;
                }
                
                previousVecInvalidLastVec = PD_PatternLV::IsInvalidInstLastVector(micro);
            }
        }

	srcAddr = UTLBaseTranslator::_sourceAddr;
	instrList[srcAddr % 10] = srcInstr;     // TODO: why is 10?
	
	if ( micro.IsNOP() == false ) {      // has micro instruction for current source vector
	    
	    if ( numSlices > 1 && pattype.GetPatternContent() == UTL_KAP_PAT && _sourceAddr == 0) {
		errNum = ERR_KAP_MTD_FIRST_VEC_NOP;
		ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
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
	    

	    if ( errNum == ERR_NONE ) {
		errNum = CheckType2Instrs(srcInstr, matchInstOperand, msg);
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


	    if (fatalVecError == false) {

                std::vector<std::string > labelList;
                // validate each micro instructions
                switch ( srcInstr ) {
                case UTL_GENERIC_REPEAT:  
		    TranslateRpt(micro, transInstrRecs);  
		    break;
                case UTL_GENERIC_REPEAT_CPU:
		    TranslateRptCpu(micro, transInstrRecs);  
		    break;
                case UTL_GENERIC_COND:
		    {

			TranslateCond(micro, instrList, nextSrcInstr, checkPrevNop, transInstrRecs);  
		    }
		    break;
                case UTL_GENERIC_RESET_FLAG:
                case UTL_GENERIC_FLAG:    // SETFLAG opcode
		    TranslsateSetClrFlags(micro, transInstrRecs);  
		    break;
		    

                case UTL_GENERIC_START_CLOOPA:
                case UTL_GENERIC_START_CLOOPB:
                case UTL_GENERIC_START_CLOOPC:
                case UTL_GENERIC_START_CLOOPD:
                case UTL_GENERIC_START_CLOOPE:
                case UTL_GENERIC_START_CLOOPF:
                case UTL_GENERIC_START_CLOOPG:
                case UTL_GENERIC_START_CLOOPH:
                case UTL_GENERIC_START_LOOPA:
                case UTL_GENERIC_START_LOOPB:
                case UTL_GENERIC_START_LOOPC:
                case UTL_GENERIC_START_LOOPD:
                case UTL_GENERIC_START_LOOPE:
                case UTL_GENERIC_START_LOOPF:
                case UTL_GENERIC_START_LOOPG:
                case UTL_GENERIC_START_LOOPH:
		    TranslateStartLoop(micro, transInstrRecs);  
		    break;

                case UTL_GENERIC_START_LOOP_CPU:
		    TranslateStartLoopCpu(micro, transInstrRecs);  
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
		    TranslateEndLoop(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case UTL_GENERIC_END_LOOP_CPU:
		    TranslateEndLoopCpu(micro, transInstrRecs);  
		    break;

                case UTL_GENERIC_COND_JUMP:
                case UTL_GENERIC_JUMP: 
		    TranslateJumps(micro, instrList, checkPrevNop, srcMicroIdData, transInstrRecs);  
		    break;

                case UTL_GENERIC_COND_JUMP_SUB:
                case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:
                case UTL_GENERIC_JUMP_SUB:
                case UTL_GENERIC_JUMP_SUB_INDIRECT:
		    TranslateJmpSubr(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case UTL_GENERIC_RET_SUB:
                case UTL_GENERIC_COND_RET_SUB:
		    TranslateRetSubr(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case UTL_GENERIC_STOP_IDLE:
                case UTL_GENERIC_STOP_FAIL:
		    TranslateStop(micro, transInstrRecs); 
		    break;
		    

                case UTL_GENERIC_STOP_KEEP_ALIVE:    // <STOP_KA> - KAP only can contain LOOP and RPT besides NOP micro instruction
		    TranslateStopKA(micro, instrList, checkPrevNop, transInstrRecs);  
		    break;

                case (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED):
                case (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF):
		    TranslateMatchInstrs(srcInstr, matchInstOperand, transInstrRecs); 
                    break;


                case UTL_GENERIC_SELECT:
                case UTL_GENERIC_WAIT_USEQ:
                case UTL_GENERIC_USEQ:
                case UTL_GENERIC_USEQ_FAIL:
                case UTL_GENERIC_USEQ_END:
                case UTL_GENERIC_MATCH_VECTOR:
                    {
                        if (onlyPdPins) {
                            errNum = ERR_UNSUPPORTED_INST;
                            ReportError(UTLBaseTranslator::_sourceAddr, errNum, msg);
                        }
                        else {
                            TranslateNop(micro, transInstrRecs); 
                        }
                    }
		    break;
		    
		    
                default:
		    TranslateType2Type4(micro, transInstrRecs); 
                    break;

                } // end of switch
	    }

	    
	} // end of if contains micro instruction
	else {    // this is NOOP
	    TranslateNop(micro, transInstrRecs); 
	}
	
	// copy the transInstrRecs into the microInstr array
	TranslateVecInstrData(instrList, checkPrevNop, transInstrRecs, microInstr);
        status = CheckForEndOfBlock(dest_block_num, dest_block_offset, numLookAheadVecs, 1, microInstr);

	UTLBaseTranslator::_sourceAddr++;
	srcAddr = UTLBaseTranslator::_sourceAddr;

	instrList[UTLBaseTranslator::_sourceAddr % 10] = UTL_GENERIC_NOP;
	
    } // end of while - loop source vector

    if (m_destAddr >  MAX_PD_PATTERN_SIZE) {
        errNum = ERR_MAX_PATSIZE;
        std::stringstream ss;
        ss << m_destAddr;
        ss >> msg;
        ReportError(0, errNum, msg);
        doContinue = false;
    }



    if ( doContinue && m_pDestPDLV != NULL && NumErrors == 0) {
        bool allocStatus = m_destLV.AllocTSData(PD_WS_PATTERN_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;
	
        allocStatus = m_destLV.SetTSData(PD_WS_PATTERN_SIZE, &m_destAddr, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        // Pattern block data
        allocStatus = m_destLV.AllocTSData(PD_WS_BLOCK_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;
	
        int numBlocks = blockData.size();
        allocStatus = m_destLV.SetTSData(PD_WS_BLOCK_DATA_SIZE, &numBlocks, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(PD_WS_BLOCK_DATA, numBlocks*sizeof(PDBlockData), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return UTL_PatternTranslationError;
	
        allocStatus = m_destLV.SetTSData(PD_WS_BLOCK_DATA, blockData.data(), numBlocks*sizeof(PDBlockData));
        if ( !allocStatus ) return UTL_PatternTranslationError;
	
	// update the pattern size of the existing PD_PatternLV object.
	m_pDestPDLV->SetPatternSize(m_destAddr);
	
        // write global data to the file
        int numBytes = globalData.GetBufSize();
        allocStatus = m_destLV.AllocTSData(PD_WS_GLOBAL_DATA_SIZE,sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(PD_WS_GLOBAL_DATA, numBytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return UTL_PatternTranslationError;
        
        std::vector<unsigned char> globalBuff;
        globalBuff.resize(numBytes);
	    
        buf = (unsigned int*)&globalBuff[0];
        globalData.Serialize(buf, true);
        writeStatus = m_destLV.SetTSData(PD_WS_GLOBAL_DATA_SIZE, &numBytes, sizeof(int));
        if ( !writeStatus ) return UTL_PatternTranslationError;
        m_pDestPDLV->AddSectionUsed(PD_WS_GLOBAL_DATA_SIZE);

        writeStatus = m_destLV.SetTSData(PD_WS_GLOBAL_DATA, buf, numBytes);
        if ( !writeStatus ) return UTL_PatternTranslationError;
        m_pDestPDLV->AddSectionUsed(PD_WS_GLOBAL_DATA);
        
        // update the global data in the pattern object
        m_pDestPDLV->DeserializeGlobalData(buf, numBytes);
	
        // write pattern source select table to the file
	
#ifdef DEBUG_PD_TRANSLATOR
        m_pDestPDLV->DumpSynRefMap(stdout, 0);
#endif
        // Write RPTi lookup table to the file
        if ( WriteRPTiLookupTable() == -1 ) return UTL_PatternTranslationError;
    }
    
    if ( WriteRetLookupTable() == -1 )
        return UTL_PatternTranslationError;
     
    if ( WritePD3xXref() == -1)
        return UTL_PatternTranslationError;

    // Set the revision number and write the section revision data to the file
    m_pDestPDLV->SetRevNumberFromContents();
    std::vector<unsigned int> revNumData;
    m_pDestPDLV->SerializeRevNumberData(revNumData);
    if (revNumData.size() > 0 ) {
        // write the rev number data to the file
        int revDataSize = revNumData.size();
        
        bool allocStatus = m_destLV.AllocTSData(PD_REVISION_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(PD_REVISION_DATA, revDataSize* sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.SetTSData(PD_REVISION_DATA_SIZE, &revDataSize, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.SetTSData(PD_REVISION_DATA, revNumData.data(), sizeof(unsigned int)*revDataSize);
        if ( !allocStatus ) return UTL_PatternTranslationError;
        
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

    char *errMsg = NULL;

#if defined(STAND_ALONE)
    if ( NumErrors > 0) {
        m_destLV.SetPatternNotUsed();
	m_pDestPDLV = NULL; // dest PatternLV is destructed by SetPatternNotUsed
    }
#endif //  defined(STAND_ALONE)
    
    if ( m_destAddr > 0 && NumErrors == 0 )
        status = m_destLV.CloseInstrVarFile();

    
    if (NumErrors > 0)
        status = UTL_PatternTranslationError;
    
    // clear various tables stored in current pattern LV object
    if (m_pDestPDLV != NULL) {
	// read the contents of the newly create upf file.
	m_pDestPDLV->RemapPattern();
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
int PD_Translator::Translate(UTL_TranslationType, int)
{
    return 0;
}

// ------------------------------------------------------------------------------
// Translates a user vector (source vector) at compile time.
// Not Required for Stinger
// ------------------------------------------------------------------------------
int PD_Translator::TranslateUserVector(int16_t*, int, const char*, int&)
{
    return 0;
}

// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------
int PD_Translator::AddTranslatedLabel(int source_offset, const char* label_name)
{
    return 0;
}

// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// Not Required for Diamond
// ------------------------------------------------------------------------------
void PD_Translator::ParallelTranslationCompete()
{
#if defined(STAND_ALONE)
    printf("        PatternType = PD Pattern, NumVecs = %u \n", m_destAddr);
#endif
}

bool PD_Translator::ProcessError(int errorNum, int evoLineNumber, char* errMsg, const std::string& errMsg2)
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
        case ERR_UNSUPPORTED_INST:
            sprintf(message, "Micro instruction %s is not supported on this instrument.", errMsg2.c_str());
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
        case ERR_FIRST_VECTOR:
            sprintf(message,"A %s instruction is not allowed on the first vector in a pattern.", errMsg2.c_str());
            break;
        case ERR_JUMP_IN_LOOP:
            sprintf(message,"The JMP and CJMP micro instructions are not allowed inside Loops.");
            break;
        case ERR_CRET_IN_LOOP:
            sprintf(message,"The RET and CRET micro instructions are not allowed inside Loops.");
            break;
        case ERR_MICRO_TYPE2_CONFLICT:
            sprintf(message,"Illegal combination of TC and FAIL. Only two combinations are allowed: <TC_ON,FAIL_ON> or <TC_OFF,FAIL_OFF>. ");
            break;
        case ERR_KAP_EXCEED_MAX_VECTOR_COUNT:
            sprintf(message,"KAP vector count <%s> exceeds maximum <%d> allowed.", errMsg2.c_str(), MAX_PD_KAP_VEC_COUNT);
            break;
        case ERR_KAP_LESS_THAN_MIN_VECTOR_COUNT:
            sprintf(message,"KAP vector count <%s> is less than minimum <%d> allowed.", errMsg2.c_str(), MIN_PD_KAP_VEC_COUNT);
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
        case ERR_LABEL_ON_PREV_COND:
            sprintf(message,"labels are not allowed on vectors which contain a COND micro-instruction and are immeadiately followed by a vector with a %s micro-instruction.", errMsg2.c_str());
            break;
        case ERR_END_LOOP_MISMATCH:
            sprintf(message,"Mismatch <%s> found.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_NESTED_LOOP:
            sprintf(message,"Exceed maximum nested loops <%s>.", errMsg2.c_str());
            break;
        case ERR_EXCEED_MAX_NESTED_JSR:
            sprintf(message,"Exceed maximum nested JSRs <%s>.", errMsg2.c_str());
            break;
        case ERR_JSR_LABEL_WO_RET:
            sprintf(message, "JSR label <%s> is not associated with a RET micro instruction.", errMsg2.c_str());
            break;
        case ERR_REPEATI_TABLE_TOO_LARGE:
            sprintf(message, "RPTi index exceeds maximum RPTi lookup table <%d> allowed.", MAX_RPTi_RAM_SIZE);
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
        case ERR_INVALID_KAP_RPT_VALUE:
            sprintf(message,"Invalid RPT value, the maximum value in Kap pattern is %d.", 0xFFFFF);
	    break;
        case ERR_KAP_MTD_CYCLES:
            sprintf(message,"PD: The Keep Alive pattern does not have the minimum number of cycles for multiple time domain (%d cycles required).",MinMTDKapCycles);
	    //            sprintf(message,"PD: The Keep Alive pattern for Domain %s does not have the minimum number of cycles for multiple time domain (%d cycles required).", errMsg2.c_str(), MinMTDKapCycles);
	    break;
       case ERR_ALIGN_REF_NOT_SUPPORTED:
          sprintf(message,"Align reference is not supported on PD instrument.");
	   break;
       case ERR_DATA_RATIO_NOT_SUPPORTED:
           sprintf(message,"DataRatio > 1 is not supported on PD instrument.");
	   break;
        case ERR_MAX_PATSIZE:
            sprintf(message,"The contains %s vectors, the maximum pattern size for PD digital patterns is %d.", errMsg2.c_str(), MAX_PD_PATTERN_SIZE);
            break;
        default:
            sprintf(message,"Unknown error in pattern translation.");
            break;
    }

#if defined(STAND_ALONE)
    sprintf(errMsg, "PD Translation, line %d: %s\n", evoLineNumber, (const char*) message);
#else
    sprintf(errMsg, "PD Translation, vector %d: %s\n", evoLineNumber, (const char*) message);
#endif
    return warning;
}

void PD_Translator::InitTranslation()
{
    m_pDestPDLV = PD_PatternLVManager::Instance()->GetPatternLVForTranslation(m_destLV);
    if ( m_pDestPDLV != NULL )
        m_pDestPDLV->InitTranslation();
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
int PD_Translator::TranslateFlags(unsigned int value, unsigned int& set_flag)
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
int PD_Translator::TranslateCondition(unsigned int value, unsigned int *pOpCond)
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
        default:
            returnVal = -1;
            *pOpCond = UnCond;
            break;
    }
    return returnVal;
}


int PD_Translator::CheckType2Instrs(unsigned int &instr, unsigned int &operand, std::string& errMsg)
{
    unsigned int temp_instr = 0;
    unsigned int type2 = instr & UTL_GENERIC_TYPE2_MASK;
    if ( type2 > 0)  {
        // Check for Set/Reset combination which is illegal.
        if ( (instr == (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_DISABLED) )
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
                operand |= PD_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
            }
            else if ( (instr & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= PD_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
            }
	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED ) {
		// set instr to instructions that do a ClearFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_ENABLE | UTL_GENERIC_FAIL_ENABLED);
                operand |= PD_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL;
            }
            else if ( (instr & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED ) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= PD_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL;
            }

	    // modify instr so all set instr on on so swich in (src_instr) case is found, the operand contains
	    // the flags that are actually being set
            if ( (instr & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF) {
		// set instr to instructions that do a SetFlag
                temp_instr |= (UTL_GENERIC_TEST_COUNT_DISABLE | UTL_GENERIC_FAIL_DISABLED | UTL_GENERIC_FAIL_SEQF);
                operand |= PD_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_MATCH;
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
unsigned int  PD_Translator::CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, 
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
bool PD_Translator::CheckLoopEnd(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCnt, unsigned int *pLoopLevel)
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
        if ( ((loopInstr - endStart) == diff) && (loopCnt == 0 || ((loopCnt <= MAX_PD_LOOP_COUNT) && (loopCnt >= MIN_PD_LOOP_COUNT))) ) {
            *pLoopLevel = size;
            return true;
        } else
            return false;

    }
    return false;
}

// Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
// Return loop stack size which represents current loop depth after adding the specified loop.
unsigned int PD_Translator::AddLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd)
{
    LoopStackStruct aLoop(loopInstr, loopCount, loopStart, loopEnd);
    pLoopStack->push(aLoop);
    return pLoopStack->size();
}

// return nested loop level after pop an element from loop stack.
bool PD_Translator::PopLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopLevel)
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

bool PD_Translator::GetTopLoopCount(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopCount)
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
unsigned int PD_Translator::CheckJsr(std::stack<unsigned int> *pJsrStack, unsigned int *pJsrLevel)
{
    unsigned int size = pJsrStack->size();
    *pJsrLevel = size;
    if ( size == PVPG_VECTOR_CACHE::MAX_NESTED_JSR ) {
        return ERR_EXCEED_MAX_NESTED_JSR;
    } else
        return ERR_NONE;
}

void PD_Translator::RegisterLabelType(std::vector<std::string > labelStr, unsigned int type)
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
int PD_Translator::WriteRPTiLookupTable()
{
    unsigned int numBytes = m_pDestPDLV->GetSizeOfRPTiLookup();
    if ( numBytes > 0 ) {
        bool allocStatus = m_destLV.AllocTSData(PD_WS_RPT_INDIRECT_DATA_SIZE,
                                            sizeof(unsigned int),
                                            UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) {
            return -1;
        } else {
            allocStatus = m_destLV.AllocTSData(PD_WS_RPT_INDIRECT_DATA,
                                                numBytes,
                                                UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
            if ( !allocStatus )
                return -1;
        }

        std::map<unsigned int, std::vector<PD_RPTiVecInfo> > rptiLookup = m_pDestPDLV->GetRPTiLookupTable();
        std::vector<unsigned int> rptiLookupOrderMap = m_pDestPDLV->GetRPTiLookupTableRepeats();
        PD_RPTiUsage *pRPTiUsage = new PD_RPTiUsage(rptiLookup, rptiLookupOrderMap);
        if ( !pRPTiUsage )
            return -1;

        std::vector<unsigned int> rptiLookupData;
        pRPTiUsage->Serialize(rptiLookupData);
#ifdef DEBUG_PD_TRANSLATOR
        std::cout << "RPTi data after serialization and before going to hardware" << std::endl;
        for ( unsigned int i = 0; i < rptiLookupData.size(); i++ )
        {
            std::cout << i << "\t" << rptiLookupData[i] << std::endl;
        }

        pRPTiUsage->Deserialize(rptiLookupData);
        pRPTiUsage->DebugDump(stdout, 0);
#endif
        unsigned int *buf = (unsigned int*)&(*&rptiLookupData)[0];

        bool writeStatus = m_destLV.SetTSData(PD_WS_RPT_INDIRECT_DATA_SIZE, &numBytes, sizeof(unsigned int));
        if ( !writeStatus ) {
	    delete pRPTiUsage;
            return -1;
        } else {
            if (m_pDestPDLV->GetNumOfRPTiUsage() > 0)
                m_pDestPDLV->AddSectionUsed(PD_WS_RPT_INDIRECT_DATA_SIZE);
            writeStatus = m_destLV.SetTSData(PD_WS_RPT_INDIRECT_DATA, buf, numBytes);
            if ( !writeStatus )
	    {
	        delete pRPTiUsage;
                return -1;
	    }
            if (m_pDestPDLV->GetNumOfRPTiUsage() > 0)
                m_pDestPDLV->AddSectionUsed(PD_WS_RPT_INDIRECT_DATA);
        }
#ifdef DEBUG_PD_TRANSLATOR
        int numRPTi = m_pDestPDLV->GetNumOfRPTiUsage();
        std::cout << std::endl << "RPTi Lookup Data: NumEntries = " << std::dec << numRPTi << ", BufSizeInBytes =" << numBytes << std::endl;

        std::map<unsigned int, std::vector<PD_RPTiVecInfo> > rptiTable = m_pDestPDLV->GetRPTiLookupTable();
        std::vector<unsigned int> rptiLookupRepeats = m_pDestPDLV->GetRPTiLookupTableRepeats();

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


int PD_Translator::WriteRetLookupTable()
{
    unsigned int numRet = m_retLookup.size();
    if ( numRet == 0 )
        return 0;

    int numBytes = m_retLookup.size() * sizeof(unsigned int) + sizeof(unsigned int);
    bool allocStatus = m_destLV.AllocTSData(PD_WS_RET_DATA_SIZE,
                                             sizeof(unsigned int),
                                             UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
    if ( !allocStatus ) {
        return -1;
    }  else {
        allocStatus = m_destLV.AllocTSData(PD_WS_RET_DATA,
                                           numBytes,
                                           UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus )
            return -1;

        std::vector<unsigned char> globalBuff;
        globalBuff.resize(numBytes);

        unsigned int *buf = (unsigned int*)&globalBuff[0];
        unsigned int *savedBuf = buf;
        *buf =  numRet;

#ifdef DEBUG_PD_TRANSLATOR
        std::cout << "Writing RET Lookup Table to upf: NumRets = " << std::dec << *buf << ", NumBytes = " << numBytes << std::endl;
        std::cout << std::setw(10) << std::setfill(' ') << "Index" <<
        std::setw(20) << std::setfill(' ') << "VecLoc" << std::endl;
#endif
        buf++;

        for ( unsigned int index = 0; index < m_retLookup.size(); index++ ) {
#ifdef DEBUG_PD_TRANSLATOR
            std::cout << std::setw(10) << std::setfill(' ') << index <<
                        std::setw(20) << std::setfill(' ') << m_retLookup[index] << std::endl;
#endif
            *buf = m_retLookup[index];
            buf++;
        }

        bool writeStatus = m_destLV.SetTSData(PD_WS_RET_DATA_SIZE, &numBytes, sizeof(int));
        if ( !writeStatus )
            return -1;
        m_pDestPDLV->AddSectionUsed(PD_WS_RET_DATA_SIZE);
        writeStatus = m_destLV.SetTSData(PD_WS_RET_DATA, savedBuf, numBytes);
        if ( !writeStatus )
            return -1;
#ifdef DEBUG_PD_TRANSLATOR
        std::cout << std::endl;
#endif
        m_pDestPDLV->AddSectionUsed(PD_WS_RET_DATA);
    }
    return 0;
}


int PD_Translator::WritePD3xXref()
{
    unsigned int xrefSize = m_pDestPDLV->GetXrefSerializedSize();
    if ( xrefSize == 0 )
        return 0;

    int xrefBytes = xrefSize * sizeof(unsigned int);
    bool allocStatus = m_destLV.AllocTSData(PD_PD3X_XREF_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
    if (allocStatus == false)  return UTL_PatternTranslationError;

    allocStatus = m_destLV.AllocTSData(PD_PD3X_XREF_DATA, xrefBytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
    if (allocStatus == false)  return UTL_PatternTranslationError;
        
    IntVector serialized_data;
    m_pDestPDLV->SerializeXrefData(serialized_data);
    unsigned int *buf = (unsigned int*)&serialized_data[0];

    int write_status = m_destLV.SetTSData(PD_PD3X_XREF_SIZE, &xrefBytes, sizeof(int));
    if (write_status == false)  return UTL_PatternTranslationError;
    m_pDestPDLV->AddSectionUsed(PD_PD3X_XREF_SIZE);

    write_status = m_destLV.SetTSData(PD_PD3X_XREF_DATA, buf, xrefBytes);
    if (write_status == false)  return UTL_PatternTranslationError;
    m_pDestPDLV->AddSectionUsed(PD_PD3X_XREF_DATA);

    return 0;
}



