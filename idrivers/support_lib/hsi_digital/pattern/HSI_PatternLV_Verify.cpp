// ***************************************************************************** 

// HSI_PatternLV_Verify.cpp
// ***************************************************************************** 


// Author: Gary Tellgren
// Module: HSI_PatternLV_Verify.cpp
// Created: Oct 1, 2010
// Description:
//
// Change Log:
//   GLT 05/24/2016 - Create file to contain PatternVerify code.
//

#include "UTLPatternSupport.h"
#include "HSI_PatternLV.h"
#include "HSI_BurstLoader.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#if !defined(STAND_ALONE)
//    #include "HSI_PatternExec.h"
    #include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"

    #include "testerbus/manager/InstrumentTable.h"
    #include "instrument_generic/generic/Instrument.h"


#endif

#include "UTLDigitalSupport.h"
#include <vector>

#include "config/phx_hsi1x/HeliosGlobals.h"
#include <iomanip>
#include <cmath>
#include <bitset>
#include <algorithm>

// #define DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT 1

#define ERR_MESSAGE_LEN                         1024
const char* ev_Indent (int indent);

#if !defined(STAND_ALONE)
#include <fstream>
#include <iostream>
#include "XDB/Phoenix/derived/registers/THCTL.h"


using namespace LTXC;
using namespace Cosmos;


utl_HWAttr &GetHSI2XDigitalFilter();




void HSI_PatternLV::
DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData)
{
    std::vector<unsigned int>::const_iterator viter;
    int index = 0;
    for (viter = expectedData.begin(); viter != expectedData.end();viter++,index++) {
	if (*viter != actualData[index])
	    printf ("  expectedData[%d] = 0x%x, actualData[%d] = 0x%x \n",  index, *viter, index, actualData[index]);
    }
    printf ("\n");
}




bool HSI_PatternLV::
VerifyPattern(UTLDigitalSlice slice)
{
    bool verifyStatus = true;
    printf ("Start PatternVerify Pattern %s, DomainId = %d, DataRatio = %d \n", GetName().c_str(), slice.GetDomainId(), slice.GetDataRatio());

    // get pin information needed to do the verify
    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::map<int,int> pgidLookup;
    int largestPgid = 0;
    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();


    UTL::PinML patPinML = m_patLV.GetPins();
    utl_IPinML iPins;
    if ( patPinML.Valid() ) {
        iPins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetHSI2XDigitalFilter());

        int pinIndex = 0;
	for (utl_IPinMLIter pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
	    int pgid = pinRec.GetPgid();
	    largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
	    validPins.push_back(pgid);
            pgidLookup[pgid] = pinIndex;
            pinIndex++;
	}
    }

    int signalCount = validPins.size();
    if (signalCount == 0) return true;

    // this is the list of pins that was written to the pattern file. The pins are written in the pin index order
    // to access the data use the index into this array. Note: this list can be different than ValidPins because
    // it contains all pattern pins, validPins does not have NULL Pins.
    std::vector<int> patPinList = m_patLV.GetPinList();
        

    // Get the expect data by reading the pattern data from the file

    int numWords = ((m_patternSize+31)/32);
    UTL::UnsignedS2D digPinData(patPinList.size(), numWords, 0);
    int blockVectorCount = utlPat.GetVectorBlockSize();

    int vec_offset = 0;
    int numBlocks = m_patLV.GetNumBlocks();
    int bufferSize = blockVectorCount;
    char errMsg[1024];



    unsigned int* stptr = NULL;
    unsigned int* spptr = NULL;
    int value_dim = digPinData.GetSize(1);
    // Get the pointers to the S2D result 
    digPinData.GetPointers(stptr, spptr);

    for ( int currentBlock = 0; currentBlock < numBlocks; currentBlock++ ) {
        bool force_seek = true;
        int numVecs = blockData[currentBlock].size;
        int blockOffset = blockData[currentBlock].offset;
        
        int sigIdx = 0;
        for ( int pinIndex = 0; pinIndex < patPinList.size(); pinIndex++ ) {
            // read all the data and filter it later on if we want to skip any
            int pgid = validPins[sigIdx];
            if (patPinList[pinIndex] != validPins[sigIdx]) {
                // skip this pin it is not part of the pins to load
                force_seek = true;
                continue;
            }
            
            //=========== Read pin data - the vertical stripes of vector data ============//
            // if compressed data is returned, numDataBytes represents compressed data size
            int numDataBytes = m_patLV.GetTSBlockData(currentBlock, (int)HSI_WS_PIN_DATA + pinIndex, (void*)(&stptr[numWords*pinIndex + blockOffset]), blockVectorCount, false, true, force_seek);
            
            sigIdx++;
        } // end of looping each pin
            
        if ((Core::TesterBus::TesterItf::isSimMode() == true) && (currentBlock >= 2) && (!(m_debugPrint))) {
            // Under simulator excersize the patternVerify code for couple of blocks only
            break; // out of for ( int currentBlock = 0; ...) loop
        }
        
    } // end of loop each data block

    TMResultM result;
    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    HSIPatObjectData& allocInfo = PA->GetPatternInfo(m_PId);

    UTL_PROPERTY_MANAGER *SerdesPMan = HSI_BurstLoader::GetSerderPropertyManager();
    bool kap = (utlSrcPat.GetPatternType().GetPatternContent() == UTL_KAP_PAT) ? true : false;


    int numSubPats = subPatData.size();
    if (numSubPats == 1) {
        StringS patternName = StringS(GetName().c_str());
        UnsignedM2D expectData(patPinList.size(), numWords);
        expectData[SITE_1] = digPinData;

        UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_DIG_VERIFY_PAT_DATA_TASK, patternName, iPins, expectData, &allocInfo.subPatUsage[0], &pgidLookup, kap, result);
        SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
        if (result != TM_PASS)
            verifyStatus = false;
    }
    else {
        for (int subPatIndex =0; subPatIndex < numSubPats; subPatIndex++) {
            HSISubPatType subPat = subPatData[subPatIndex];
            
            UTL::UnsignedS2D subPatPinData(patPinList.size(), subPat.numWords, 0);
            unsigned int* subPatDataPtr = NULL;
            unsigned int* subPatDataEndPtr = NULL;
            // Get the pointers to the S2D subPat data 
            subPatPinData.GetPointers(subPatDataPtr, subPatDataEndPtr);

            // copy the data from the digPinData for the subPat into the subPatPinData for each pin
            int sigIdx = 0;
            for ( int pinIndex = 0; pinIndex < patPinList.size(); pinIndex++ ) {
                int pgid = validPins[sigIdx];
                if (patPinList[pinIndex] != validPins[sigIdx]) {
                    continue;
                }
                // copy data from the digPinData into subPatPinData for the subPat
                for (int wordOffset = 0; wordOffset < subPat.numWords; wordOffset++) {
                    subPatDataPtr[subPat.numWords*pinIndex + wordOffset] = stptr[numWords*pinIndex + subPat.startWord+wordOffset];
                }
                sigIdx++;
            }

            UnsignedM2D expectData(patPinList.size(), subPat.numWords);
            expectData[SITE_1] = subPatPinData;
            
            std::string patName;
            std::stringstream patNameStr;
            patNameStr << GetName() << "." << subPatIndex;
            patNameStr >> patName;
            StringS patternName(patName.c_str());
            bool kap = (utlSrcPat.GetPatternType().GetPatternContent() == UTL_KAP_PAT) ? true : false;


            UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_DIG_VERIFY_PAT_DATA_TASK, patternName, iPins, expectData, &allocInfo.subPatUsage[subPatIndex], &pgidLookup, kap, result);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
            if (result != TM_PASS)
                verifyStatus = false;
        }
    }

    if (verifyStatus == false) {
	sprintf(errMsg, "PatternVerify failed");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
    }

    printf ("PatternVerify Complete, verify = %s \n", ((verifyStatus) ? "Good" : "Fail"));
    return verifyStatus;

}

#endif



