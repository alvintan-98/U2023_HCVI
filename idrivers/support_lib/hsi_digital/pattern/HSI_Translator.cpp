#include "HSI_Translator.h"
#include "UTLDigitalSupport.h"

#include <iomanip>
#include <sstream>
#include <bitset>
#include <boost/math/common_factor.hpp>

#include <algorithm>    // std::sort

//#define DEBUG_HSI_TRANSLATOR            1
//#define DEBUG_HSI_PATSEL_TRANSLATOR    1
const int MinMTDKapCycles = 1;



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


    
    return  retstr;

}


 


HSI_TranslationData::
HSI_TranslationData(std::vector<int>& pinList, UTLPatternNamespaceSupport nameSpace):
    outputData(),
    patPinList(pinList),
    numVectors(0),
    bitMask(0x00000001),
    patNameSpace(nameSpace),
    aliasMaps(),
    aliasInfoCache(),
    largestPgid(-1)
    
    
{
    largestPgid = *std::max_element(pinList.begin(), pinList.end());
    outputData.resize(largestPgid+1, -1);
    std::vector<int>::iterator pin_it;

    // initalize the per pin AliasMap data.
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        UTLAliasMapSupport aliasMap = patNameSpace.GetAliasMap(pin_pgid);
        aliasMap.EnableCache();
        aliasMaps[pin_pgid] = aliasMap;

        std::map<short int,  UTLAliasMapSupport::UTLAliasInfo> cellidToAliasInfo;
        aliasInfoCache[pin_pgid] = cellidToAliasInfo;
    }

}
               
        
HSI_TranslationData::
~HSI_TranslationData() 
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
std::vector<short int> HSI_TranslationData::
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
// ProcessRptData - adds data for vectors that are repeated into the outputData array
// --------------------------------------------------------------------------------------
bool HSI_TranslationData::
ProcessRptData(int& destAddr,
               std::vector<std::vector<bool>>& vectorBits, 
               int& vstart, 
               bool& outputDataFull)
{
    bool allVectorProcessed = false;
    outputDataFull = false;
    int numVecs = vectorBits.size();
    int startIndex = vstart;
    int vindex = 0;
    for (vindex = startIndex; vindex < numVecs && outputDataFull == false; vindex++) {
        std::vector<bool>& dataBits = vectorBits[vindex];
        
        std::vector<int>::iterator pin_it;
        for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
            int pin_pgid = *pin_it;
            if (numVectors == 0) 
                outputData[pin_pgid] = 0;
            if (dataBits[pin_pgid])
                outputData[pin_pgid] |= bitMask;
        }
        
        numVectors++;
        destAddr++;
        bitMask <<= 1;
        
        if (numVectors == 32) {
            outputDataFull = true;
            // r  et to start the next set of vectors.
            numVectors = 0;
            bitMask = 0x00000001;
        }
        vstart++;
    }
    if (vindex >= numVecs)
        allVectorProcessed = true;
    return allVectorProcessed;
}

// --------------------------------------------------------------------------------------
// Check vectorData in srcVecData for valid aliases, then add the bits to the outputData.
// Return value is true there are no alias errors, and false if the vector contains invalid 
// aliases. The outputDataFull paramater will be true when 32 bits have been filled into
// the outputData array.
// --------------------------------------------------------------------------------------
bool HSI_TranslationData::
CheckVectorData(UTLSrcPatVarSupport srcLV,
                int srcVector, 
                int& destAddr,
                std::vector< short int>& srcVecData,
                bool containsRpt,
                std::vector<std::vector<bool>>& vectorBits,
                bool& outputDataFull)
    
{
    bool aliasError = false;
    outputDataFull = false;

    std::string errorMsg;
    std::string invalidAliasesMsg;
    std::set<char> invalidAliases;
    std::string kapInvalidAliasesMsg;
    std::set<char> kapInvalidAliases;
    std::vector<bool> dataBits;
    if (containsRpt)
        dataBits.resize(largestPgid+1, false);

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
            std::cout << "Internal Translation error, cannot lookup cellid forthe Pattern " << srcLV.GetName() << std::endl;
            return false;
        }
#endif

        // check the current vector for invalid aliases (HSI2X digital can only have drive aliases)
        
        std::map<short int, UTLAliasMapSupport::UTLAliasInfo>& cellToAliasInfo = aliasInfoCache[pin_pgid];
        if (cellToAliasInfo.find(cellid) == cellToAliasInfo.end()) {
            UTLAliasMapSupport& pinAliasMap = aliasMaps[pin_pgid];
            const char alias = patNameSpace.GetAlias(pin_pgid, cellid);
            
            // get the cellid direction and add it to the cache.
            UTLAliasMapSupport::UTLAliasInfo aliasInfo = pinAliasMap.GetAliasInfo(alias);
            cellToAliasInfo[cellid] = aliasInfo;
        }
        
        UTLAliasMapSupport::UTLAliasInfo aliasInfo = cellToAliasInfo[cellid];
        UTLAliasMapSupport::UTLAliasDirection  cellDir = aliasInfo.AliasDirection;
        int aliasData = aliasInfo.AliasData;
        if (cellDir != UTLAliasMapSupport::UTL_AM_DIR_INPUT) {
            // the cell direction is not valid for this pin
            aliasError = true;
            const char alias = patNameSpace.GetAlias(pin_pgid, cellid);
            if (alias != -1)
                if (invalidAliases.find(alias) == invalidAliases.end()) {
                    if (invalidAliases.size() > 0)
                        invalidAliasesMsg += ", ";
                    
                    invalidAliases.insert(alias);
                    invalidAliasesMsg += alias;
                }
        }
        
        if (numVectors == 0) {
            outputData[pin_pgid] = 0;
        }
        
        if (aliasData == 1) {
            outputData[pin_pgid] |= bitMask;
            if (containsRpt)
                dataBits[pin_pgid] = true;
        }
    }
    if (containsRpt)
        vectorBits.push_back(dataBits);

    numVectors++;
    destAddr++;
    bitMask <<= 1;
    if (aliasError) {
        int srcLineNumber =0;
        std::string fileName;
        srcLV.GetFileAndLine(srcVector, fileName, srcLineNumber);

        if (invalidAliasesMsg.size() > 0) {
            if (invalidAliasesMsg.size() == 1)
                std::cout << "Invalid alias usage on line " << srcLineNumber << " . The Direction on type HSI pins can only be Drive. The following alias is not valid:  " << invalidAliasesMsg << std::endl;
            else
                std::cout << "Invalid alias usage on line " << srcLineNumber << " . The Direction on type HSI pins can only be Drive. The following aliases are not valid:  " << invalidAliasesMsg << std::endl;
        }
        return aliasError;
    }

    if (numVectors == 32) {
        outputDataFull = true;
        // reset to start the next set of vectors.
        numVectors = 0;
        bitMask = 0x00000001;
    }
    return aliasError;
}

// --------------------------------------------------------------------------------------
// Add an element to the output data vector for all pins. Return true if the block is full.
// --------------------------------------------------------------------------------------
hsiBlockStatus HSI_TranslationData::
AddOutputData(std::vector<std::vector< unsigned int> >& destVecData, int& blockSize, bool partialData)
{
    hsiBlockStatus outputBlockStatus = hsiPartialBlock;
    if (numVectors == 0 && partialData) {
        std::vector<int>::iterator pin_it = patPinList.begin();
	int pin_pgid = *pin_it;
        std::vector<unsigned int>& pinData  = destVecData[pin_pgid];
        if (pinData.size() == 0)
            outputBlockStatus = hsiBlockEmpty;
        else
            outputBlockStatus = hsiBlockFull;
        return outputBlockStatus;
    }

    std::vector<int>::iterator pin_it;
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        std::vector<unsigned int>& pinData  = destVecData[pin_pgid];
        pinData.push_back(outputData[pin_pgid]);
        if (pin_it == patPinList.begin()) {
            blockSize = pinData.size();
        }
    }
    if (blockSize == 8192)
        outputBlockStatus = hsiBlockFull;

    return outputBlockStatus;
}


// ------------------------------------------------------------------------------
// copy the data from destVecData into vectorBits
// ------------------------------------------------------------------------------
void HSI_TranslationData::
copyVectorBits(std::vector<std::vector< unsigned int> >& destVecData, std::vector<std::vector<bool>>& vectorBits)
{
    // the data is stored in destVecData verically per pin, there is a array of int32s per pin, the data in the
    // vector bits is stored horizontaly (array of vectors or array of bools per pin)

    std::vector<int>::iterator pin_it;
    for (pin_it = patPinList.begin(); pin_it != patPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        // vector data for pin pgid
        std::vector<unsigned int>& pinData  = destVecData[pin_pgid];
        if (vectorBits.size() == 0) {
            // initialize vectorBit memory
            int numPinVecs = pinData.size()*32 + numVectors;
            vectorBits.resize(numPinVecs);
            for (int vecIndex = 0; vecIndex < numPinVecs; vecIndex++)
                vectorBits[vecIndex].resize(largestPgid+1);
        }
        
        // copy the whole words stored in dataVecData
        unsigned int dataBitMask = 0x00000001;
        int numWords   = pinData.size();
        for (int wIndex = 0; wIndex < numWords; wIndex++) {
            dataBitMask = 0x00000001;
            for (int bitIndex = 0; bitIndex < 32; bitIndex++) {
                int vecNum = wIndex*32 + bitIndex;
                vectorBits[vecNum][pin_pgid] = ((pinData[wIndex] & dataBitMask) == dataBitMask);
                dataBitMask <<= 1;
            }
        }

        // copy the partial words stored in HSI_TranslationData
        dataBitMask = 0x00000001;
        unsigned int pinVecData = outputData[pin_pgid];
        for (int index = 0; index < numVectors; index++) {
            int vecNum = numWords*32 + index;
            vectorBits[vecNum][pin_pgid] = ((pinVecData & dataBitMask) == dataBitMask);
            dataBitMask <<= 1;
        }
    }
}


HSI_Translator::HSI_Translator(unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV) :
    UTLBaseTranslator(tId),
    m_tId(tId),
    m_utlpat(),
    m_destLV(dest_LV),
    m_srcLV(source_LV),
    m_pDestHSI2XLV(NULL),
    m_destAddr(0),
    m_destBlockSize(0),
    destPinList(),
    largestPgid(-1),
    numSourceVecs(0),
    numSlices(0),
    pattype(UTL_END_PATTERN_CONTENT_TYPES, 0, 0),
    dataRatio(1),
    domainIndex(0),
    mtdType(HSI_SingleTimeDomain),
    loopNum(-1),

    // The following variables are used in the translation loop
    msg(),
    NumErrors(0),
    loopStartLoc(-1)
    
    
{
}

#if !defined(STAND_ALONE)
#include "thread_exception.hxx"
#endif // !defined(STAND_ALONE)

extern bool LtxUseExceptionsInUnitTest;

void HSI_Translator::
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

static bool TwoPgidVectorsEqual(const std::vector<int> &vec1, const std::vector<int> &vec2)
{
    std::set<int> set1(vec1.begin(), vec1.end());
    std::set<int> set2(vec2.begin(), vec2.end());

    int size1 = set1.size();
    int size2 = set2.size();
    return (set1==set2);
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



int HSI_Translator::
WriteDestBlock(int dest_block_num, int& dest_block_offset) 
{
    bool status = true;
    if (NumErrors == 0) {
        // update block information
        HSI2XBlockData currentBlock(dest_block_offset, m_destBlockSize);
        blockData.push_back(currentBlock);
        dest_block_offset += m_destBlockSize;
        
	//	std::cout << "WriteDestBlock = " << dest_block_num << ". m_destBlockSize = " << m_destBlockSize << std::endl;
        
        // allocate space in the pattern workspace upstairs for the vector data of the pin
        std::vector<int>::iterator pin_it;
        int pinIndex;
        for (pin_it = destPinList.begin(), pinIndex = 0; pin_it != destPinList.end() && status; pin_it++, pinIndex++) {
            status =  m_destLV.AllocTSBlockData(dest_block_num, (int)HSI_WS_PIN_DATA + pinIndex,
                                                m_destBlockSize * sizeof(unsigned int),
                                                UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        }
        if (status == false) return UTL_PatternTranslationError;
        
        
        // write the pin cellids
        for (pin_it = destPinList.begin(), pinIndex = 0; pin_it != destPinList.end() && status; pin_it++, pinIndex++) {
            
            int pgid = *pin_it;
            std::vector<unsigned int>& pinData = destVecData[pgid];
            int destBlockSize = pinData.size();
            
            status =  m_destLV.SetTSBlockData(dest_block_num, (int)HSI_WS_PIN_DATA + pinIndex, (void*)pinData.data(), destBlockSize*sizeof(unsigned int));
            if (status == true) m_pDestHSI2XLV->AddBlockSectionUsed(HSI_WS_PIN_DATA);
        }
    }
    
    return 0;
}

int HSI_Translator::
OutputBlockData(HSI_TranslationData& transData, int& dest_block_num, int& dest_block_offset, bool outputBlockFull, bool partialData)
{
    hsiBlockStatus  blockStatus = transData.AddOutputData(destVecData, m_destBlockSize, true);
    std::vector<int>::iterator pin_it;
    
    int status = 0;
    if (blockStatus != hsiBlockEmpty) {
        // write the block data to the DestLV workspace
        status = WriteDestBlock(dest_block_num, dest_block_offset);
        dest_block_num++;
    }
    
    if (UTLBaseTranslator::_sourceAddr != numSourceVecs)
        // update the workspace with the block data, don't do this if this is the last block
        // the CloseInstrVarFile method will update the last block
        m_destLV.WriteVectorBlock();
    
    // create the dest block data to prepare for the next block
    if (blockStatus == hsiBlockFull) {
        for (pin_it = destPinList.begin(); pin_it != destPinList.end(); pin_it++) {
            int pin_pgid = *pin_it;
            destVecData[pin_pgid].clear();
        }
    }
    
    return status;
}


int HSI_Translator::
TranslateMicroInsructions(int srcMicroAddr, 
                          bool mixedInstr,
                          HSI_TranslationData& transData, 
                          UTLPatternMicroInstrData& micro, 
                          int& dest_block_num, 
                          int& dest_block_offset, 
                          bool partialData,
                          std::vector<std::vector<bool>>& vectorRptBits,
                          bool kapPat)
{
    int errNum = ERR_NONE;
    unsigned int srcInstr = micro.GetInstr();
    unsigned int value  = micro.GetOperand();
    int status = 0;

    if ( micro.IsNOP() == false ) {      // has micro instruction for current source vector
	
        if ( errNum == ERR_NONE ) {
            msg = GetType1InstrName(srcInstr, value);
            std::string type2 = GetType2InstrName(srcInstr);
            if (msg.empty() == false && type2.empty() == false)
                msg += ", ";
            msg += type2;;
        }
        
        bool containsTrig = micro.ContainsTrig();
        if (containsTrig && mixedInstr == false) {
            errNum = ERR_UNSUPPORTED_INST;
            msg = "TRIG";
            ReportError(srcMicroAddr, errNum, msg);
        }
        
            
        // validate each micro instructions
        switch ( srcInstr ) {
        case UTL_GENERIC_REPEAT:  
            status  = TranslateRpt(m_destAddr, transData, micro, dest_block_num,  dest_block_offset, partialData, vectorRptBits);  
            break;
        case UTL_GENERIC_START_LOOPA:
        case UTL_GENERIC_START_LOOPB:
        case UTL_GENERIC_START_LOOPC:
        case UTL_GENERIC_START_LOOPD:
        case UTL_GENERIC_START_LOOPE:
        case UTL_GENERIC_START_LOOPF:
        case UTL_GENERIC_START_LOOPG:
        case UTL_GENERIC_START_LOOPH:
            if (kapPat == false)
                TranslateStartLoop(srcMicroAddr,micro);  
            else {
                errNum = ERR_INVALID_KAP_INSTR;
                ReportError(srcMicroAddr, errNum, msg);
            }
            break;
            
            // HSI will des not support nested loops
        case UTL_GENERIC_END_LOOPA:
        case UTL_GENERIC_END_LOOPB:
        case UTL_GENERIC_END_LOOPC:
        case UTL_GENERIC_END_LOOPD:
        case UTL_GENERIC_END_LOOPE:
        case UTL_GENERIC_END_LOOPF:
        case UTL_GENERIC_END_LOOPG:
        case UTL_GENERIC_END_LOOPH:
            if (kapPat == false)
            TranslateEndLoop(srcMicroAddr,micro);  
            else {
                errNum = ERR_INVALID_KAP_INSTR;
                ReportError(srcMicroAddr, errNum, msg);
            }
            break;
            
        case UTL_GENERIC_FLAG:
        case UTL_GENERIC_RESET_FLAG:
            if (mixedInstr == false) {
                errNum = ERR_UNSUPPORTED_INST;
                ReportError(srcMicroAddr, errNum, msg);
            }
            break;
                
        case UTL_GENERIC_NOP:
            TranslateNop(micro); 
            break;

        default:
            errNum = ERR_UNSUPPORTED_INST;
            ReportError(srcMicroAddr, errNum, msg);
            break;  
            
        } // end of switch
	
    } // end of if contains micro instruction
    else {    // this is NOOP
        TranslateNop(micro); 
    }
    return status;
}



int HSI_Translator::
TranslateRpt(int& destAddr, 
             HSI_TranslationData& transData, 
             UTLPatternMicroInstrData& micro, 
             int& dest_block_num, 
             int& dest_block_offset, 
             bool partialData,
             std::vector<std::vector<bool>>& vectorBits) 
{
    unsigned int numLoops  = micro.GetOperand() -1;
    hsiBlockStatus  blockStatus = hsiBlockEmpty;
    int status = 0;

    for (int rptIndex = 0; rptIndex < numLoops; rptIndex++) {
        // add the data bits for one user vector
        int startIndex = 0;
        bool rptComplete = false;
        while (rptComplete == false) {
            bool outputDataFull = false;
            rptComplete =    transData.ProcessRptData(destAddr, vectorBits, startIndex, outputDataFull);
            if (outputDataFull) {
                // the 32 bit word is full add the word to the destVecData
                blockStatus = transData.AddOutputData(destVecData, m_destBlockSize);
                if (blockStatus == hsiBlockFull) { 
                    status = OutputBlockData(transData, dest_block_num,  dest_block_offset, true, partialData);
                }
            }
        }
    }
    vectorBits.clear();
    int errNum = ERR_NONE;

    AddHSIXrefEntry(_sourceAddr, destAddr);
    return status;
}


void HSI_Translator::
TranslateStartLoop(int srcMicroAddr,UTLPatternMicroInstrData& micro)
{
    int errNum = ERR_NONE;

    // check loop location, loops must begin at a 512 vector boundary
    if ((loopStartLoc % 512) != 0) {

        std::stringstream ss;
        ss << loopStartLoc;
        ss >> msg;

        errNum = ERR_INVALID_LOOP_START_LOC;
        ReportError(srcMicroAddr, errNum, msg);
    }

    unsigned int value  = micro.GetOperand();
    unsigned int srcInstr = micro.GetInstr();
    if (value > 65534) {
        std::stringstream ss;
        ss << value;
        ss >> msg;

        errNum = ERR_INVALID_LOOP_VALUE;
        ReportError(srcMicroAddr, errNum, msg);
    }

    switch ( srcInstr ) {


    case UTL_GENERIC_START_LOOPA:
    case UTL_GENERIC_START_LOOPB:
    case UTL_GENERIC_START_LOOPC:
    case UTL_GENERIC_START_LOOPD:
    case UTL_GENERIC_START_LOOPE:
    case UTL_GENERIC_START_LOOPF:
    case UTL_GENERIC_START_LOOPG:
    case UTL_GENERIC_START_LOOPH:
	{
            loopNum++;
            loopDataType loopData(loopStartLoc, value);
            patLoops.push_back(loopData);
	}
	
    }
}



void  HSI_Translator::
TranslateEndLoop(int srcMicroAddr,UTLPatternMicroInstrData& micro)
{
    int errNum = ERR_NONE;
    loopDataType& loopData = patLoops[loopNum];
    loopData.numVecs = (m_destAddr - loopData.loopStart);   // note m_destAddr is pointing to the next vector when the micro-instruction is translated

    // check the size of loop, make sure it is a multiple of 512 vectors;
    if (loopData.numVecs < 512 || ((loopData.numVecs % 512) != 0)) {
        std::stringstream ss;
        ss << loopData.numVecs;
        ss >> msg;

        errNum = ERR_INVALID_LOOP_SIZE;
        ReportError(srcMicroAddr, errNum, msg);
    }

    // done with the loop translation, not in a loop
    loopStartLoc = -1;
}



void HSI_Translator::
TranslateNop(UTLPatternMicroInstrData& micro)
{
    int errNum = ERR_NONE;
    
}



// ------------------------------------------------------------------------------
// Duplicate the KAP pattern vectors
// ------------------------------------------------------------------------------
int HSI_Translator::
expandKapPattern(int& dest_block_num, 
                 int& dest_block_offset, 
                 HSI_TranslationData& transData)
{
    int lcmVal = boost::math::lcm(m_destAddr, 512);
    int num_duplicates = lcmVal / m_destAddr;
    std::vector<std::vector<bool>> patRptBits;
    transData.copyVectorBits(destVecData, patRptBits);
    UTLPatternMicroInstrData rptMicro(UTL_GENERIC_REPEAT, num_duplicates);
    int status  = TranslateRpt(m_destAddr, transData, rptMicro, dest_block_num,  dest_block_offset, false, patRptBits);  
    return status;
    
}


// ------------------------------------------------------------------------------
// Read the source patterns block micro-instr data for the specified block. Returns
// the block size
// ------------------------------------------------------------------------------
int HSI_Translator::
GetGenBlockInstr(int& block)
{
    int blockSize;

    // Read the micro-instructions
    genBlockStartVec = UTLBaseTranslator::_sourceAddr / dataRatio;
    genMicroIdData = m_srcLV.GetMicroInstrIds(block, true);
    blockSize = genMicroIdData.size();
    genLastVectorInBlock = genBlockStartVec + blockSize -1;
    block++;
    return blockSize;
}


// ------------------------------------------------------------------------------
// Read the source patterns block vector data for the specified block. Returns
// the block size
// ------------------------------------------------------------------------------
int HSI_Translator::
GetDRVectorBlockData(int& block)
{

    
    int blockSize = 0;
    bool append = false;
    int newBlockSize =  0;

    // Read the micro-instructions
    drBlockStartVec = UTLBaseTranslator::_sourceAddr;

    // read the vector cellids
    std::vector<int>::iterator pin_it;
    for (pin_it = destPinList.begin(); pin_it != destPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        std::vector<short int>& pinData = srcVecCellData[pin_pgid];
        int buffer_size = pinData.size();
        
	short int* buffer = pinData.data();
	blockSize =  m_srcLV.GetVectorData(block, UTL_NormalBlk, pin_pgid, buffer, buffer_size, false, true);
	if (blockSize < 0) return -1;
    }

    drLastVectorInBlock = drBlockStartVec + blockSize -1;

    block++;
    return blockSize;
}


// ------------------------------------------------------------------------------
// Do a Full translation. This function performs micro instruction translation
// as well as hardware error checking.
// ------------------------------------------------------------------------------
//virtual
int HSI_Translator::Translate()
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
    if (dataRatio > 64) {
        errNum = ERR_INVALID_DATA_RATIO;
        std::stringstream ss;
        ss << dataRatio;
        ss >> msg;
        ReportError(0, errNum, msg);
        doContinue = false;
    }

    UTLDigitalSlice slice(domainid, dataRatio);
    bool invalidInstr = false;

    // one micro-instruction can be expanded to 3 worst case;
    int maxHSI2XInstExpansion = 3;


    static const unsigned int FLAG_USED_MASK = 0xA2A;    // 1010 0010 1010

    UTL_TranslationType type = (UTL_TranslationType)m_destLV.GetTranslationType();


#if !defined(STAND_ALONE)
    m_pDestHSI2XLV = HSI_PatternLVManager::Instance()->GetPatternLVForTranslation(m_destLV);
    if ( type == LV_PatternVecData ) {
        // partial translation vector data changed mark the pattern for reload, this will reload the
        // dirty blocks of the pattern.
        std::vector<int> dirtyPins = m_srcLV.GetDirtyPins();
        m_pDestHSI2XLV->SetDirtyPins(dirtyPins);

        m_destLV.ForceRetranslation();
        m_pDestHSI2XLV->SetLoaderStatus(HSI_NeedsPartialDataLoad);
        return UTL_PatternTranslationRequired;
    }
    else  {
        // For anything else - just request setup for re-translate.
        if ( type != LV_CompleteTranslation ) {
            // returning UTL_PatternTranslationRequired from a partial translation forces a complete re-translation.
            m_destLV.ForceRetranslation();
            if ( m_pDestHSI2XLV )
                m_pDestHSI2XLV->SetLoaderStatus(HSI_NeedsReload);
            return UTL_PatternTranslationRequired;
        } else if ( type == LV_NoTranslation )
            // nothing to do for this digital type
            return UTL_PatternTranslationOK;
    }

    // complete translation force the pattern to be reloaded.
    m_pDestHSI2XLV->MarkPatternForReload();

#endif // !defined(STAND_ALONE)


    int vectorBlockSize = UTLPatternSupport::GetVectorBlockSize();

    // set size of full DestBlock (not it might be less than 8192 depending on the dataRatio)
    int destBlockSize = (vectorBlockSize/dataRatio) * dataRatio;
    int numLookAheadVecs = ((maxHSI2XInstExpansion-1)/dataRatio)*dataRatio; 
    int droffset = (dataRatio == 1) ? 1 : 0;
    int dest_block_num = 0;

    numSourceVecs = m_srcLV.GetPatternSize()*dataRatio;
    int numSourceBlocks = m_srcLV.GetNumBlocks();

    // create the Generic address cross reference object
    InitTranslation();



    UTLPatternNamespaceSupport patNameSpace = m_srcLV.GetPatternNameSpace();
    UTLPatternNamespaceSupport patNameSpaceCellids = patNameSpace;
    UTLDigitalSliceIter sliceIter = patNameSpace.GetDigitalSliceIter();
    numSlices = sliceIter.GetNumSlices();
    mtdType = HSI_SingleTimeDomain;
    if (numSlices > 1) {
        mtdType = HSI_MultiTimeDomain;
#if defined(STAND_ALONE)
        bool sameDomains = true;
        int sliceDomain = -1;
        int loopIndex = 0;
        for (sliceIter.Begin(); !sliceIter.End(); ++sliceIter) {
            int domain = (*sliceIter).GetDomainId();
            if (sliceDomain == -1)
                sliceDomain = domain;
            else if (domain != sliceDomain)
                sameDomains = false;
            if (domain == domainid)
                domainIndex = loopIndex;
            loopIndex++;
        }
        if (sameDomains == false)
            patNameSpaceCellids = UTLPatternNamespaceSupport(domainIndex);
#endif
    }

    bool kapPat = false;
    pattype = m_srcLV.GetPatternType();
    if ( pattype.GetPatternContent() == UTL_KAP_PAT ) {

        kapPat = true;
	// Verify the KAP pattern has the minimum number of cycles.
	if (numSlices > 1) {
	    
	}
	
    }

    int iPatType = m_srcLV.GetPatternType().GetPatternContent();
    if (iPatType != UTL_LOGIC_PAT && iPatType != UTL_KAP_PAT) {
        errNum = ERR_INVALID_PATTERN_TYPE;
        ReportError(0, errNum, msg);
        doContinue = false;
    }



    // make sure there are no align references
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

    // make sure there are no DspSend references
    int numDspSendRefs =  m_srcLV.GetNumPinReferences(UTL_PAT_REF_DSPSend);
    for ( int i = 0; i < numDspSendRefs; i++ ) {
        if(TwoPgidVectorsOverlap(m_srcLV.GetPinReferencePinList(UTL_PAT_REF_DSPSend, i), m_destLV.GetPinList())) {
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
            errNum = ERR_DSP_REF_NOT_SUPPORTED;
            ReportError(0, errNum, msg);
            doContinue = false;
        }
    }

    // make sure there are no RegSend references
    int numRspSendRefs =  m_srcLV.GetNumPinReferences(UTL_PAT_REF_RegSend);
    for ( int i = 0; i < numRspSendRefs; i++ ) {
        if(TwoPgidVectorsOverlap(m_srcLV.GetPinReferencePinList(UTL_PAT_REF_RegSend, i), m_destLV.GetPinList())) {
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
            errNum = ERR_REGSEND_REF_NOT_SUPPORTED;
            ReportError(0, errNum, msg);
            doContinue = false;
        }
    }


    // build DSP capture reference index to reference ID table
    int numDspCaptureRefs = m_srcLV.GetNumPinReferences(UTL_PAT_REF_Capture);
    for ( int i = 0; i < numDspCaptureRefs; i++ ) {
        if(TwoPgidVectorsOverlap(m_srcLV.GetPinReferencePinList(UTL_PAT_REF_Capture, i), m_destLV.GetPinList())) {
            std::stringstream ss;
            ss << numSourceVecs;
            ss >> msg;
            errNum = ERR_CAPTURE_REF_NOT_SUPPORTED;
            ReportError(0, errNum, msg);
            doContinue = false;
        }
    }


    unsigned int initLoc = 0;
    bool initSeen = false;

    int drBlockNumber = 0;
    int genBlockNumber = 0;
    int blockOffset = 0;
    int dest_block_offset = 0;
    bool mixedInstr = false;

    // resize the vec_data arrays  (pins, pin data is stored with the pgid as the index)
    destPinList = m_destLV.GetPinList();
    std::vector<int> srcPinList = m_srcLV.GetPinList();

    if(TwoPgidVectorsEqual(srcPinList, destPinList) == false) {
        mixedInstr = true;
    }



    largestPgid = *std::max_element(destPinList.begin(), destPinList.end());

    srcVecCellData.resize(largestPgid+1);
    destVecData.resize(largestPgid+1);
    
    // resize the pin block sizes for all the pins used the dest patternlv
    std::vector<int>::iterator pin_it;
    for (pin_it = destPinList.begin(); pin_it != destPinList.end(); pin_it++) {
	int pin_pgid = *pin_it;
        srcVecCellData[pin_pgid].resize(vectorBlockSize);
    }

    HSI_TranslationData transData(destPinList, patNameSpaceCellids);

    int drBlockSize = GetGenBlockInstr(genBlockNumber);
    if (drBlockSize < 0 ) {
        doContinue = false;
    }

    int genBlockSize = GetDRVectorBlockData(drBlockNumber);
    if (genBlockSize < 0 ) {
        doContinue = false;
    }

    std::vector<std::vector<bool>> vectorRptBits;
    bool containsRpt = false;

    bool blockBoundary = false;  // keeps track of the first vector into the next block
    int initCount = 0;

    std::string sJump2Name;

    UTLBaseTranslator::_sourceAddr = 0;
    //TODO:  UDIG - need to make sure this is done by the translation object initialize method
    //     m_srcLV.SetTranslationState(LV_TranslationInProgress);
    bool allocStatus = false;
    unsigned int *buf;



    std::vector<unsigned int > patSelIdSupport;
    m_srcLV.GetVectorPatSelIdsBySlice(slice, 0, patSelIdSupport);
    UTLPatternMicroInstrData micro;

    bool defaultVecUsed = m_srcLV.DefaultVectorDefined();
    std::vector<std::vector<short int>> defaultVectorCellids;
    if (defaultVecUsed) {
        defaultVectorCellids = m_srcLV.GetDefaultVectorCellIds();
    }
    bool padding = false;
    int dataRatioIndex = 0;
    bool translatePadVec = false;

    while ( ((UTLBaseTranslator::_sourceAddr < numSourceVecs) || ((padding && (dataRatioIndex < dataRatio)) && ((m_destAddr % 512) != 0))) && doContinue ) {
        unsigned int srcInstr = 0;

        bool containsDspRef = false;
        bool containsDspSend = false;
        bool containsRspSend = false;
        bool containsDspCapture = false;
        bool containsTrig = false;
	bool checkPrevNop = true;
	unsigned int matchInstOperand = 0;
        int microSrcAddr = UTLBaseTranslator::_sourceAddr / dataRatio;
        bool microAddr = (UTLBaseTranslator::_sourceAddr % dataRatio) == 0;

        if (padding == false) {
            // At the src pattern block boundary, this is the first vector of the new block, need to read the 
            // source pattern data for this block.
            if ((UTLBaseTranslator::_sourceAddr == (drLastVectorInBlock + 1))) {
                // read the source dataRatio vector data, and micro-instructions for the next block
                genBlockSize = GetDRVectorBlockData(drBlockNumber);
            }
            
            // At the src pattern block boundary, this is the first vector of the new block, need to read the 
            // source pattern data for this block.
            if ((microAddr && microSrcAddr == (genLastVectorInBlock + 1))) {
                // read the source generic  micro-instructions for the next block
                drBlockSize = GetGenBlockInstr(genBlockNumber);
            }
        }


        blockOffset = UTLBaseTranslator::_sourceAddr  -drBlockStartVec;
	
        if (microAddr == true ) {
            if (microSrcAddr != 0) {
                // translate the previous vectors micro-instruction, all the data ratio vectors data have
                // been prorcessed at this point.
                status = TranslateMicroInsructions(microSrcAddr-1, mixedInstr,transData, micro, dest_block_num,  dest_block_offset, false, vectorRptBits, kapPat);
            }

            if (padding == false) {
                // translate the source vector data
                int microBlockOffset = microSrcAddr - genBlockStartVec;
                int microId =  genMicroIdData[microBlockOffset];
                micro = m_srcLV.GetMicroInstrData(microId);
                srcInstr = micro.GetInstr();
                containsRpt = (srcInstr == UTL_GENERIC_REPEAT);
                if (srcInstr == UTL_GENERIC_START_LOOPA || srcInstr == UTL_GENERIC_START_LOOPB || srcInstr == UTL_GENERIC_START_LOOPC || srcInstr == UTL_GENERIC_START_LOOPD ||
                    srcInstr == UTL_GENERIC_START_LOOPE || srcInstr == UTL_GENERIC_START_LOOPF || srcInstr == UTL_GENERIC_START_LOOPG || srcInstr == UTL_GENERIC_START_LOOPH) {
                    if (loopStartLoc != -1) {
                        // nested loops are not allowed, error
                        errNum = ERR_NESTED_LOOPS_NOT_SUPPORTED;
                        ReportError(microSrcAddr, errNum, msg);
                    }
                    else
                        loopStartLoc = m_destAddr;
                }
            }
        }

        /*
        // check for invalid label, labels only allowed on the first vector
	int numLabelsAtVec = 0;
        if (microAddr && padding == false) {
            numLabelsAtVec = m_srcLV.GetNumLabels(microSrcAddr);
            if (numLabelsAtVec > 0 && microSrcAddr >0) {
                errNum = ERR_INVALID_LABEL_LOC;
                ReportError(microSrcAddr, errNum, msg);
            }
        }
        */
	
	
	bool fatalVecError = false;          // a fatalVecError will prevent any more error checking for the current vector.
	bool dspError = false;
        std::vector<short int> vectorData;
        if (padding == false)
            vectorData = transData.GetVectorData(blockOffset, srcVecCellData);
        else {
            vectorData = transData.GetVectorData(dataRatioIndex, defaultVectorCellids);
        }

        if (padding) {
            containsRpt = true;
            dataRatioIndex++;
            if (dataRatioIndex  == dataRatio) {
                int fact = (m_destAddr / 512) +1;
                int rptValue = (fact*512)/dataRatio - (m_destAddr / dataRatio);
                UTLPatternMicroInstrData rptMicro(UTL_GENERIC_REPEAT, rptValue);
                micro = rptMicro;

                int extraVecs = rptValue*dataRatio;
                errNum = WARNING_AUTOFILL_VECS;
                std::stringstream ss;
                ss << extraVecs;
                ss >> msg;

                ReportError(microSrcAddr, errNum, msg);

                translatePadVec = true;
            }
        }

        // check for vector data alias and check for possible compression of the vector data
        bool outputDataFull = false;
        hsiBlockStatus  blockStatus = hsiBlockEmpty;
        bool aliasError = transData.CheckVectorData(m_srcLV, UTLBaseTranslator::_sourceAddr, m_destAddr, vectorData, containsRpt, vectorRptBits, outputDataFull);
        if (aliasError) {
            status = UTL_PatternTranslationError;
            NumErrors++;
        }
        else  if (outputDataFull) {
            blockStatus = transData.AddOutputData(destVecData, m_destBlockSize);
        }


	
        UTLBaseTranslator::_sourceAddr++;

        // if a end of src vectors and defaultVecUSed enable padding if not at 512 vec mod
        if  ((UTLBaseTranslator::_sourceAddr == numSourceVecs) && defaultVecUsed && ((m_destAddr % 512) != 0) && (pattype.GetPatternContent() != UTL_KAP_PAT)) {
            if (micro.IsNOP() || (micro.IsRptOnly() && (((m_destAddr + (micro.GetOperand() -1)*dataRatio) % 512) != 0)))
            padding = true;
        }

	// check if at a block boundary, write the block data, for data ratio 1 we need to wait for the vector
	// after the boudary because we might need to modify the last vector of the block before writing the block.
	if (blockStatus == hsiBlockFull || (((UTLBaseTranslator::_sourceAddr == numSourceVecs) && padding == false) || (translatePadVec == true))  ) {

            // translate mirco-instruction on the last vector.
            status = TranslateMicroInsructions(microSrcAddr, mixedInstr,transData, micro, dest_block_num,  dest_block_offset, false, vectorRptBits, kapPat);

            // If KAP pattern and numVecs < 512, expand the pattern to be a multiple of 512 vectors)
            if (pattype.GetPatternContent() == UTL_KAP_PAT && ((m_destAddr % 512) != 0) && m_destAddr < 512) {
                status = expandKapPattern(dest_block_num,  dest_block_offset,transData);
            }

            status = OutputBlockData(transData, dest_block_num,  dest_block_offset, blockStatus == hsiBlockFull, true);
	}

	
    } // end of while - loop source vector

    if ((pattype.GetPatternContent() == UTL_LOGIC_PAT && ((m_destAddr % 512) != 0)) || ((pattype.GetPatternContent() == UTL_KAP_PAT) && ((m_destAddr % 512) != 0))) {
        std::stringstream ss;
        ss << m_destAddr;
        ss >> msg;
        if (kapPat)
            errNum = ERR_INVALID_KAP_PATTERN_SIZE;
        else
            errNum = ERR_INVALID_PATTERN_SIZE;
        ReportError(0, errNum, msg);
    }


    if (padding)
        m_globalData.SetPatternPadded();
        
    // create subPat list
    HSISubPatType subPat(0, m_destAddr/32, 1);
    int startWord = 0;
    int prevNumWords = 0;
    int numLoops = patLoops.size();
    if (numLoops > 0) {
        for (int loopIndex = 0; loopIndex < numLoops; loopIndex++) {
            if (loopIndex < patLoops.size()) {
                loopDataType& loopData = patLoops[loopIndex];
                if (loopData.loopStart == 0) {
                    // first block of vectors is a loop
                    subPat.numWords = loopData.numVecs/32;
                    subPats.push_back(subPat);
                    startWord = subPat.startWord + subPat.numWords;
                }
                else {
                    if (((loopData.loopStart/32) - startWord) > 0) {
                        // block of vectors bewteen last subPat and the loop start location
                        subPat.startWord = startWord;
                        subPat.numWords =  ((loopData.loopStart/32) - startWord);
                        subPat.rptValue = 1;
                        subPats.push_back(subPat);
                    }
                    
                    subPat.startWord = loopData.loopStart/32;
                    subPat.numWords = loopData.numVecs/32;
                    subPat.rptValue = loopData.rptValue;
                    subPats.push_back(subPat);
                    
                    startWord = subPat.startWord + subPat.numWords;
                }
            }
        }
    }

    if (startWord == 0 || (((m_destAddr/32) - startWord) > 0)) {
        // add the last record for the remaining vectors
        subPat.startWord = startWord;
        subPat.numWords = ((((m_destAddr-1)/32)+1) - startWord);
        subPat.rptValue = 1;
        subPats.push_back(subPat);
    }
    
    if (subPats.size() > 12) {
        std::stringstream ss;
        ss << subPats.size();
        ss >> msg;
        errNum = ERR_INVALID_NUM_LOOPS; 
        ReportError(0, errNum, msg);
    }
    
    if ( doContinue && m_pDestHSI2XLV != NULL && NumErrors == 0) {
        bool allocStatus = m_destLV.AllocTSData(HSI_WS_PATTERN_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;
	
        allocStatus = m_destLV.SetTSData(HSI_WS_PATTERN_SIZE, &m_destAddr, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;


        // write global data to the file
        int numBytes = m_globalData.GetBufSize();
        allocStatus = m_destLV.AllocTSData(HSI_GLOBAL_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.SetTSData(HSI_GLOBAL_DATA_SIZE, &numBytes, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(HSI_GLOBAL_DATA, numBytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return UTL_PatternTranslationError;
	    
        unsigned int gdBuf =0;
        m_globalData.Serialize(&gdBuf, true);
        allocStatus = m_destLV.SetTSData(HSI_GLOBAL_DATA, &gdBuf, numBytes);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(HSI_WS_BLOCK_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        int numBlocks = blockData.size();
        allocStatus = m_destLV.SetTSData(HSI_WS_BLOCK_DATA_SIZE, &numBlocks, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(HSI_WS_BLOCK_DATA, numBlocks*sizeof(HSI2XBlockData), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.SetTSData(HSI_WS_BLOCK_DATA, blockData.data(), numBlocks*sizeof(HSI2XBlockData));
        if ( !allocStatus ) return UTL_PatternTranslationError;


        allocStatus = m_destLV.AllocTSData(HSI_SUB_PAT_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus ) return UTL_PatternTranslationError;

        int numSubPats = subPats.size();
        allocStatus = m_destLV.SetTSData(HSI_SUB_PAT_DATA_SIZE, &numSubPats, sizeof(unsigned int));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(HSI_SUB_PAT_DATA, numSubPats*sizeof(HSISubPatType), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus ) return UTL_PatternTranslationError;
	
        allocStatus = m_destLV.SetTSData(HSI_SUB_PAT_DATA, subPats.data(), numSubPats*sizeof(HSISubPatType));
        if ( !allocStatus ) return UTL_PatternTranslationError;

        if ( WriteHSIXref() == -1)
            return UTL_PatternTranslationError;
	
	// update the pattern size of the existing HSI_PatternLV object.
	m_pDestHSI2XLV->SetPatternSize(m_destAddr);
	
    }
    
    // Set the revision number and write the section revision data to the file
    m_pDestHSI2XLV->SetRevNumberFromContents();
    std::vector<unsigned int> revNumData;
    m_pDestHSI2XLV->SerializeRevNumberData(revNumData);
    if (revNumData.size() > 0 ) {
        // write the rev number data to the file
        int revDataSize = revNumData.size();

        bool allocStatus = m_destLV.AllocTSData(HSI_REVISION_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = m_destLV.AllocTSData(HSI_REVISION_DATA, revDataSize* sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
        if ( !allocStatus )
            return UTL_PatternTranslationError;

	
        allocStatus = m_destLV.SetTSData(HSI_REVISION_DATA_SIZE, &revDataSize, sizeof(unsigned int));
        if ( !allocStatus )
            return UTL_PatternTranslationError;

        allocStatus = m_destLV.SetTSData(HSI_REVISION_DATA, revNumData.data(), sizeof(unsigned int)*revDataSize);
        if ( !allocStatus )
            return UTL_PatternTranslationError;
        
    }
    
    char *errMsg = NULL;

#if defined(STAND_ALONE)
    if ( NumErrors > 0) {
        m_destLV.SetPatternNotUsed();
	m_pDestHSI2XLV = NULL; // dest PatternLV is destructed by SetPatternNotUsed
    }
#else
    m_srcLV.RemoveMicroDataCache();
#endif //  defined(STAND_ALONE)
    
    if ( m_destAddr > 0 && NumErrors == 0 )
        status = m_destLV.CloseInstrVarFile();

    
    if (NumErrors > 0)
        status = UTL_PatternTranslationError;
    
    // clear various tables stored in current pattern LV object
    if (m_pDestHSI2XLV != NULL) {
	// read the contents of the newly create upf file.
	m_pDestHSI2XLV->RemapPattern();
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
int HSI_Translator::Translate(UTL_TranslationType, int)
{
    return 0;
}

// ------------------------------------------------------------------------------
// Translates a user vector (source vector) at compile time.
// Not Required for Stinger
// ------------------------------------------------------------------------------
int HSI_Translator::TranslateUserVector(int16_t*, int, const char*, int&)
{
    return 0;
}

// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------
int HSI_Translator::AddTranslatedLabel(int source_offset, const char* label_name)
{
    return 0;
}

// ------------------------------------------------------------------------------
// Finish up translation, add extra vector if needed to make an even number of
// vectors, cleanup objects, write the last block of the file.
// Not Required for Diamond
// ------------------------------------------------------------------------------
void HSI_Translator::ParallelTranslationCompete()
{
#if defined(STAND_ALONE)
    printf("        PatternType = HSI2X Pattern, NumVecs = %u \n", m_destAddr);
#endif
}

bool HSI_Translator::ProcessError(int errorNum, int evoLineNumber, char* errMsg, const std::string& errMsg2)
{
    bool warning = false;
    char message[1024];
    std::string msg;
    std::stringstream ss;
    switch (errorNum) {
        case ERR_UNSUPPORTED_INST:
            sprintf(message, "Micro instruction %s is not supported on this instrument.", errMsg2.c_str());
            break;
        case ERR_INVALID_KAP_INSTR:
            sprintf(message, "Invalid Micro instruction %s is not supported in Kap patterns on this instrument.", errMsg2.c_str());
            break;
        case ERR_LOOP_COUNT:
            sprintf(message, "Illegal loop count seen.  Loop count must be between 2 and 2147483647.");
            break;
        case ERR_REPEAT:
            sprintf(message, "Repeat count too large.  Maximum repeat count supported is 2147483647.");
            break;
       case ERR_ALIGN_REF_NOT_SUPPORTED:
          sprintf(message,"Align reference is not supported on the HSI2X instrument.");
	   break;
       case ERR_DSP_REF_NOT_SUPPORTED:
          sprintf(message,"Send reference is not supported on the HSI2X instrument.");
	   break;
       case ERR_REGSEND_REF_NOT_SUPPORTED:
          sprintf(message,"RegSend reference is not supported on the HSI2X instrument.");
	   break;
       case ERR_CAPTURE_REF_NOT_SUPPORTED:
          sprintf(message,"Capture reference is not supported on the HSI2X instrument.");
	   break;
       case ERR_INVALID_PATTERN_SIZE:
           sprintf(message,"The number vectors must be a muliple of 512 vectors, the pattern has %s vectors.", errMsg2.c_str());
	   break;
       case ERR_INVALID_KAP_PATTERN_SIZE:
           sprintf(message,"The number vectors in a KAP pattern must be a muliple of 512 vectors, the pattern has %s vectors.", errMsg2.c_str());
	   break;
       case ERR_NESTED_LOOPS_NOT_SUPPORTED:
          sprintf(message,"Nested loops are not supported on the HSI2X instrument.");
          break;
       case ERR_INVALID_LOOP_START_LOC:
           sprintf(message,"Invalid loop start location (vector %s), the loop must start on a 512 vectors boundary.", errMsg2.c_str());
	   break;

       case ERR_INVALID_LOOP_SIZE:
           sprintf(message,"Invalid loop size, the loop must contain a multiple of 512 vectors. The loop has %s vectors.", errMsg2.c_str());
	   break;

       case ERR_INVALID_LOOP_VALUE:
           sprintf(message,"Invalid loop count '%s', the maximum loop cound is 65534.", errMsg2.c_str());
	   break;

       case ERR_INVALID_NUM_LOOPS:
           sprintf(message,"Invalid number of sub patterns '%s'. There can be a maximum of 12 sub patterns in a pattern. Sub patterns are created when loops are used in the pattern.", errMsg2.c_str());
	   break;

       case WARNING_AUTOFILL_VECS:
           sprintf(message,"Using the DefaultVector to automatically fill the pattern with %s vectors.to make the size be a multiple of 512 vectors. Note: this pattern can only be the last pattern of a burst..", errMsg2.c_str());
           warning = true;
           break;

       case ERR_INVALID_PATTERN_TYPE:
          sprintf(message,"Invalid pattern type, The HSI2x instrument only supports Logic and Kap patterns.");
          break;

       case ERR_INVALID_DATA_RATIO:
          sprintf(message,"Invalid DataRatio '%s', the maximum DataRatio allowed is 64.", errMsg2.c_str());
          break;

       case ERR_INVALID_LABEL_LOC:
          sprintf(message,"Invalid Label, labels are only allowed on the first vector in HSI patterns.");
          break;

       default:
            sprintf(message,"Unknown error in pattern translation.");
            break;
    }

    sprintf(errMsg, "HSI2X Translation, line %d: %s\n", evoLineNumber, (const char*) message);
    return warning;
}

void HSI_Translator::InitTranslation()
{
    m_pDestHSI2XLV = HSI_PatternLVManager::Instance()->GetPatternLVForTranslation(m_destLV);
    if ( m_pDestHSI2XLV != NULL )
        m_pDestHSI2XLV->InitTranslation();
}



bool isLoopInstr(unsigned int type1) 
{
    bool isLoop = false;
    if (type1 == UTL_GENERIC_START_LOOPA || UTL_GENERIC_START_LOOPB || UTL_GENERIC_START_LOOPC || UTL_GENERIC_START_LOOPD ||
	type1 == UTL_GENERIC_START_LOOPE || UTL_GENERIC_START_LOOPF || UTL_GENERIC_START_LOOPG || UTL_GENERIC_START_LOOPH ||
	type1 == UTL_GENERIC_START_CLOOPA || UTL_GENERIC_START_CLOOPB || UTL_GENERIC_START_CLOOPC || UTL_GENERIC_START_CLOOPD ||
	type1 == UTL_GENERIC_START_CLOOPE || UTL_GENERIC_START_CLOOPF || UTL_GENERIC_START_CLOOPG || UTL_GENERIC_START_CLOOPH)
	isLoop = true;
    return isLoop;
}

void HSI_Translator::AddHSIXrefEntry(int sourceAddr, int endAddr)
{
    m_pDestHSI2XLV->AddHSI2XXrefEntry(sourceAddr, 0, endAddr);

}

int  HSI_Translator::WriteHSIXref()
{
    unsigned int xrefSize = m_pDestHSI2XLV->GetXrefSerializedSize();
    if ( xrefSize == 0 )
        return 0;

    int xrefBytes = xrefSize * sizeof(unsigned int);
    bool allocStatus = m_destLV.AllocTSData(HSI_XREF_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
    if (allocStatus == false)  return UTL_PatternTranslationError;

    allocStatus = m_destLV.AllocTSData(HSI_XREF_DATA, xrefBytes, UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
    if (allocStatus == false)  return UTL_PatternTranslationError;
        
    IntVector serialized_data;
    m_pDestHSI2XLV->SerializeXrefData(serialized_data);
    unsigned int *buf = (unsigned int*)&serialized_data[0];

    int write_status = m_destLV.SetTSData(HSI_XREF_SIZE, &xrefBytes, sizeof(int));
    if (write_status == false)  return UTL_PatternTranslationError;
    m_pDestHSI2XLV->AddSectionUsed(HSI_XREF_SIZE);

    write_status = m_destLV.SetTSData(HSI_XREF_DATA, buf, xrefBytes);
    if (write_status == false)  return UTL_PatternTranslationError;
    m_pDestHSI2XLV->AddSectionUsed(HSI_XREF_DATA);

    return 0;

}




// ***************************************************************************************
//     HSI_TranslatorManager class
// ***************************************************************************************

HSI_TranslatorManager* HSI_TranslatorManager::m_instance = 0;    // static singleton pointer

HSI_TranslatorManager::HSI_TranslatorManager()
{
}

HSI_TranslatorManager::~HSI_TranslatorManager()
{
    for (std::vector<HSI_Translator*>::iterator iter(m_translateArray.begin()); iter != m_translateArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_translateArray.clear();
}

