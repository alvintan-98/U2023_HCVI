///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013-2014 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of         //
//                   The United States.                                  //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author     : Ming Fu
// Module     : MPT_VrfFirmware.cpp
// Created    : 01/08.2013
// Description: Firmware Verify for MP1.
//
// History    : 01/08/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "MPT_Verify_TestID_Registry.h"  // MPT_vrf_Registry
#include "MPT_PatternSupport.h"          // MPT class definition.
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include <iomanip>
#include <iostream>
#include "dcvFindLib.h"

using namespace std;
using namespace UDS;
using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG0::CPIN;
using namespace LTXC::PHX_MP1::SEG1::CPIN;
using namespace LTXC::PHX_MP1::SEG1::PAT;


//------------------------------------------------------------------------
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//------------------------------------------------------------------------
#define DEBUG_PRINT(x, y)                                   \
do {                                                        \
    cout << left << setw(30) << (x) << ": " << (y) << endl; \
} while(false)

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {

    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

    // return true is on simulator
    bool isSim() {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    bool isLbBrdCorrect;
    int verbose;
    //int MAX_MEM_CH = 72;

    // Pattern Test Types
    enum PatTestTypes {
        PAT_LOADER_TEST,
        PAT_REPEAT_OPCODE_TEST,
        PAT_JUMP_OPCODE_TEST,
        PAT_SET_FLAG_OPCODE_TEST,
        PAT_CLEAR_FLAG_OPCODE_TEST,
        PAT_TRIGGER_OPCODE_TEST,
        PAT_FLAG_CONDITION_TEST,
        PAT_GLOBAL_CONDITION_TEST,
        PAT_FAIL_CAPTURE_ATTRIBUTE_TEST,
        PAT_IGNORE_FAIL_ATTRIBUTE_TEST,
        PAT_REPLICATION_ATTRIBUTE_TEST,
        PAT_STANDARD_MATCH_TEST,
        PAT_SAME_CYCLE_MATCH_TEST,
        PAT_KEEP_ALIVE_TEST,
        PAT_SCAN_TEST,

        SEQ_MIN_MAX_PERIOD_TEST,
        SEQ_MIN_MAX_REPEAT_TEST,
        SEQ_MIN_MAX_LOOP_TEST,
        SEQ_BACK_TO_BACK_LOOPS_TEST,
        SEQ_BACK_TO_BACK_JUMPS_TEST,
        SEQ_SDR_TO_DDR_TEST,
        SEQ_DDR_TO_SDR_TEST,
        SEQ_IOS_MASK_TEST,
        SEQ_HALT_TEST,
        SEQ_HALT_FAIL_TEST,
        SEQ_HALT_ON_COUNT_TEST,
        SEQ_NESTED_LOOPS_TEST,
        SEQ_T0_OFFSET_TEST,
        SEQ_KEEP_ALIVE_TEST,
        SEQ_DCM_CAPTURE_MAP_TEST,
        SEQ_PIN_MODE_PATTERN_TEST,
        SEQ_PIN_MODE_HIGH_TEST,
        SEQ_PIN_MODE_LOW_TEST,
        SEQ_PIN_MODE_OFF_CMP_HIGH_TEST,
        SEQ_PIN_MODE_OFF_CMP_LOW_TEST,
        SEQ_PIN_MODE_PAT_CMP_MASK_TEST,
        PIN_STATE_TEST_DRIVER_OFF,
        GENERIC_FAIL_CAPTURE_TEST,
        GENERIC_DATA_CAPTURE_TEST,
    };

    PatTestTypes testType;

    // Event log
    enum EventLog {
        TX_EVENT_LOG,
        RX_EVENT_LOG,
    };

    // Flag Opcode
    enum FlagOpCode {
        FLAG1,
        FLAG2,
        FLAG3,
    };

    // Pattern vector
    int vectLoadAddr = 0x0;
    int vectDataSize = 0;
    unsigned long long testVectCnt = 0;
    int *testPatData[72];
    std::vector<int> opcodeData;
    std::vector<int> operandData;
    std::vector<int> perPinData;
    std::vector<int *> testPatList;

    // Segment Attribute
    int _DC;
    int _FC;
    int _SR;
    int _IGNF;

}


/************************************************************************
 * Parse the diag pattern file:
 ************************************************************************/
static void Parse(char const *fileName, int direction)
{
  using namespace LTXC::MP1DiagPatPsr;
  bool isMemAllocated=false;

  testPatList.clear();

  MP1DiagPatternParser *mp1Parser(MP1DiagPatternParser::currentParser());
  mp1Parser->setStoreVecDatum(true);
  mp1Parser->parse(fileName, true);
  mp1Parser->setStoreVecDatum(false);

  if (verbose) {
    std::cout << *mp1Parser << std::endl;
  }

  //-----------------------------------------------------------------
  // Sequence Map;
  //-----------------------------------------------------------------
  for (SequenceMap::const_iterator str(mp1Parser->sequences.begin()),
       sEnd(mp1Parser->sequences.end()); str != sEnd; ++str)
  {
    Sequence const *const seq(str->second);

    // Main parallel segment order tables
    Playlist const &mainPlaylist(seq->getPlaylist(seq->mainPlaylistName));
    Cosmos::ArrayOfInt data;
    mainPlaylist.getIArray(data);
    int segSize   = data.size();
    int segAddr   = mainPlaylist.loadAddress;
    int attrFlags = mainPlaylist.attributesFlags;
    _DC   = (attrFlags >> 1) & 0x1;
    _FC   = (attrFlags >> 0) & 0x1;
    _SR   = (attrFlags >> 3) & 0x1;
    _IGNF = (attrFlags >> 2) & 0x1;

    if (verbose) {
      printf("**** Parallel Segment Order Table in SODIMM ****\n");
      printf("attrFlags = 0x%x\n", attrFlags);
      printf("DC        = %d\n", _DC);
      printf("FC        = %d\n", _FC);
      printf("SR        = %d\n", _SR);
      printf("IGNF      = %d\n", _IGNF);
      printf("SegAddr   = 0x%x\n", segAddr);
      printf("SegSize   = %d\n", segSize);
      for (int i=0; i<segSize; i++) {
        printf("SegData[%d]: 0x%x\n", i, data[i]);
      }
    }

    // Scan segment order tables
    if (!seq->scanPlaylistName.empty()) {
      Playlist const &scanPlaylist(seq->getPlaylist(seq->scanPlaylistName));
      Cosmos::ArrayOfInt data;
      scanPlaylist.getIArray(data);
      int scanAddr = scanPlaylist.loadAddress;

      if (verbose) {
        printf("ScanAddr = 0x%x\n", scanAddr);
      }
    }
  } //SequenceMap

  //-----------------------------------------------------------------
  // IOSet lookup table
  //-----------------------------------------------------------------
  Cosmos::ArrayOfInt data;
  mp1Parser->iosCurrent->getIArray(data);
  int iosSize = data.size();

  if (verbose) {
    printf("\n**** IOSet Lookup Table in IOS Memory ****\n");
    printf("IosSize = %d\n", iosSize);
    for (int i=0; i<iosSize; i++) {
      printf("IosData[%2d]: 0x%x\n", i, data[i]);
    }
  }

  //-----------------------------------------------------------------
  // Vector pattern:
  //-----------------------------------------------------------------
  //int NumOfPatBlocks = mp1Parser->patterns.size();
  //printf("NumOfPatBlock = %d\n", NumOfPatBlocks);
  int  fileVectSize = 0;
  int *filePatData[72];

  int patBlockIndx=0;
  for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
       sEnd(mp1Parser->patterns.end()); patItr != sEnd; ++patItr, ++patBlockIndx)
  {
    LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
    Cosmos::ArrayOfInt data;
    pat->getIArray(data);
    vectLoadAddr = pat->loadAddress;
    vectDataSize = data.size();
    fileVectSize = pat->vecDatums.size();

    VectorList vectors = pat->vectors;
    int /*userData,*/ opcode, operand;
    int totalCycleCnt =0;

    opcodeData.clear();
    operandData.clear();

    // iterate for each vector
    int currentCycle(0);
    for (VectorList::const_iterator vecItr(vectors.begin()), sEnd(vectors.end());
         vecItr != sEnd; ++vecItr)
    {
      int numUserVectors = (**vecItr).numUserVectors;
      //cout << "numUserVectors = " << numUserVectors << endl;
      totalCycleCnt = numUserVectors;

      int *vectorDataImage = (**vecItr).data;  // one set of 32 user vectors plus 8 opcodes and IO Sets
      int *channelData = vectorDataImage;

      // TODO:  Get rid of nested loop, and make this more efficient.
      for (int ch=0; ch<72; ++ch) {
        for (int v=0; v<numUserVectors; ++v) {
          int addr   = Vector::Datum[0];
          int offset = Vector::Datum[1];
          int mask   = Vector::Datum[2];
          // TODO:  account for channel number.
          //userData = ((channelData[ch]) >> (offset+v)) & mask;
          addr   = Vector::Opcode[0];
          offset = Vector::Opcode[1];
          mask   = Vector::Opcode[2];
          opcode = ((*(vectorDataImage+(addr+(v/8)))) >> (offset)) & mask;
          opcodeData.push_back(opcode);
          addr   = Vector::Operand[0];
          offset = Vector::Operand[1];
          mask   = Vector::Operand[2];
          operand = ((*(vectorDataImage+(addr+(v/8)))) >> (offset)) & mask;
          operandData.push_back(operand);
          if ((opcode == Vector::RPT) && (ch==0)) {
            int repeat_count = operand+1;
            for (int rpt=0; rpt<repeat_count; ++rpt) {
              ++totalCycleCnt;
              //userData.push_back(userData);
              opcodeData.push_back(opcode);
              operandData.push_back(1);
              ++currentCycle;
            }
          }
          //if (ch==0) {
          //  printf("ch[%2d][%2d]: userData=0x%08x, opcode=%d, operand=%d\n",
          //          ch, v, userData, opcode, operand);
          //}
        }
      }
      ++currentCycle;
    }
    //printf("totalCycleCnt = %d\n", totalCycleCnt);

    //-------------------------------------------
    // Vector pattern data information
    //-------------------------------------------
    if (verbose) {
      printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
      printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
      printf("vectDataSize = %d\n", vectDataSize);
      printf("fileVectSize = %d\n", fileVectSize);

      int vecIdx = 0;
      for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
           vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
           vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
      {
        std::string const &vecDatum(*vecDatumItr);
        printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
      }
      printf("\n");
    }

    for (int i=0; i<MAX_MEM_CH; i++) {
      filePatData[i] = new int[fileVectSize];
    }

    int vecIdx = 0;
    for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
         vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
         vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
    {
      std::string const &vecDatum(*vecDatumItr);
      for (int ch=0; ch<MAX_MEM_CH; ++ch) {
        switch (vecDatum[ch]) {
          // 0 and 1 cover the possible values for drive pins.
          case '0': filePatData[71-ch][vecIdx] = 0; break;
          case '1': filePatData[71-ch][vecIdx] = 1; break;
          // H, L, and X are "don't care" for our purposes.
          default : filePatData[71-ch][vecIdx] = 2; break;
        }
        //printf("filePatData[%2d][%d] = 0x%x\n", 71-ch, vecIdx,
        //        filePatData[71-ch][vecIdx]);
      }
    }

    //-------------------------------------------
    //Change pattern data
    //-------------------------------------------
    //int repeatCnt;
    int loopCnt;
    int numOfJumps;

    switch (testType)
    {
      //=================================================
      //testType: SEQ_SDR_TO_DDR_TEST
      //=================================================
      case SEQ_SDR_TO_DDR_TEST:
      case SEQ_DDR_TO_SDR_TEST:
        testVectCnt  = 24;

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        for (int v=0; v<testVectCnt; v++)
        {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }
        break;

      //=================================================
      //testType: SEQ_IOS_MASK_TEST
      //=================================================
      case SEQ_IOS_MASK_TEST:
        testVectCnt  = 40;

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        for (int v=0; v<testVectCnt; v++) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }
        break;

      //=================================================
      //testType: SEQ_BACK_TO_BACK_JUMPS_TEST
      //=================================================
      case SEQ_BACK_TO_BACK_JUMPS_TEST:
        numOfJumps = 10;
        testVectCnt = numOfJumps*16 + 2*8;

        if (!isMemAllocated) {
          isMemAllocated = true;

          for (int i=0; i<MAX_MEM_CH; i++) {
            testPatData[i] = new int[testVectCnt];
            testPatList.push_back(testPatData[i]);
          }
        }
        break;

      //=================================================
      //testType: SEQ_BACK_TO_BACK_LOOPS_TEST
      //=================================================
      case SEQ_BACK_TO_BACK_LOOPS_TEST:
        loopCnt     = 4;   //TODO: change to 2 after fixing pattern parser
        testVectCnt = (3*loopCnt+3*loopCnt+1+1+1)*8;

        if (!isMemAllocated) {
          isMemAllocated = true;

          for (int i=0; i<MAX_MEM_CH; i++) {
            testPatData[i] = new int[testVectCnt];
            testPatList.push_back(testPatData[i]);
          }
        }
        break;

      //=================================================
      //testType: SEQ_MIN_MAX_REPEAT_TEST
      //=================================================
      case SEQ_MIN_MAX_REPEAT_TEST:
        testVectCnt = (6 + 0xFFFFE + 0xFFFFE) * 8;
#if 0
        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        int startV, endV;

        // 1st 8 vectors
        startV = 0;
        endV   = 16;
        for (int v=startV; v<endV; v+=8) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            for (int i=0; i<8; i++) {
              testPatData[ch][v+i] = filePatData[ch][i];
            }
          }
        }

        // 2nd 8 vectors
        startV = 16;
        endV   = 32; //TODO
        for (int v=startV; v<endV; v+=8) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            for (int i=0; i<8; i++) {
              testPatData[ch][v+i] = filePatData[ch][8+i];
            }
          }
        }

        // 3rd 8 vectors
        startV = 32; //TODO
        endV   = 48; //TODO
        for (int v=startV; v<endV; v+=8) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            for (int i=0; i<8; i++) {
              testPatData[ch][v+i] = filePatData[ch][16+i];
            }
          }
        }

        // 4th 8 vectors
        startV = 48; //TODO
        endV   = 64; //TODO
        for (int v=startV; v<endV; v+=8) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            for (int i=0; i<8; i++) {
              testPatData[ch][v+i] = filePatData[ch][24+i];
            }
          }
        }

        // 5th 8 vectors
        startV = 64; //TODO
        endV   = 72; //TODO
        for (int v=startV; v<endV; v+=8) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            for (int i=0; i<8; i++) {
              testPatData[ch][v+i] = filePatData[ch][32+i];
            }
          }
        }
#endif
        break;

      //=================================================
      //testType: SEQ_MIN_MAX_LOOP_TEST
      //=================================================
      case SEQ_MIN_MAX_LOOP_TEST:
        //testVectCnt  = (3*2+3*0xfffffffcULL+1)*8; //TODO
        testVectCnt  = (3*4+3*0xfffffffeULL+1)*8;
        //printf("testVectCnt = %llu\n", testVectCnt);

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }
        break;

      //=================================================
      //testType: SEQ_HALT_TEST
      //=================================================
      case SEQ_HALT_TEST:
        testVectCnt  = 24;

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        for (int v=0; v<testVectCnt; v++)
        {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }
        break;

      //=================================================
      //testType: SEQ_HALT_ON_COUNT_TEST
      //=================================================
      case SEQ_HALT_ON_COUNT_TEST:
        testVectCnt  = 1*8;

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        for (int v=0; v<testVectCnt; v++)
        {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }
        break;

      //=================================================
      //testType: SEQ_HALT_FAIL_TEST
      //=================================================
      case SEQ_HALT_FAIL_TEST:
        testVectCnt  = 16;

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        // Repeat first 8 vectors 4 times (8x4=32)
        for (int v=0; v<testVectCnt; v++)
        {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }
        break;

      //=================================================
      //testType: SEQ_NESTED_LOOPS_TEST
      //=================================================
      case SEQ_NESTED_LOOPS_TEST:
        testVectCnt  =   253*8;

#if 0
        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        for (int rep=0; rep<480; rep+=96)
        {
          // First 8 vectors
          for (int v=rep; v<rep+8; v+=8) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<8; i++) {
                testPatData[ch][v+i] = filePatData[ch][0+i];
              }
            }
          }

          // The following 24x3 vectors <L2HEAD 3>
          for (int v=rep+8; v<rep+80; v+=24) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<24; i++) {
                testPatData[ch][v+i] = filePatData[ch][8+i];
              }
            }
          }

          // The following 16 vectors <L1HEAD 5>
          for (int v=rep+80; v<rep+96; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][32+i];
              }
            }
          }
        }

        // The last 8 vectors
        for (int v=480; v<488; v+=8) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            for (int i=0; i<8; i++) {
              testPatData[ch][v+i] = filePatData[ch][48+i];
            }
          }
        }
#endif
        break;

      //=================================================
      //testType: SEQ_T0_OFFSET_TEST
      //=================================================
      case SEQ_T0_OFFSET_TEST:
        testVectCnt = 16;

        if (!isMemAllocated) {
          isMemAllocated = true;

          for (int i=0; i<MAX_MEM_CH; i++) {
            testPatData[i] = new int[testVectCnt];
            testPatList.push_back(testPatData[i]);
          }
        }
        break;

      //=================================================
      //testType: SEQ_DCM_CAPTURE_MAP_TEST
      //=================================================
      case SEQ_DCM_CAPTURE_MAP_TEST:
        testVectCnt = 16;

        if (!isMemAllocated) {
          isMemAllocated = true;

          for (int i=0; i<MAX_MEM_CH; i++) {
            testPatData[i] = new int[testVectCnt];
            testPatList.push_back(testPatData[i]);
          }
        }
        for (int v=0; v<testVectCnt; ++v) {
          for (int ch=0; ch<MAX_MEM_CH; ch++) {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }

        break;

      //=================================================
      //testType: others
      //=================================================
      default:
        testVectCnt = fileVectSize;

        for (int i=0; i<MAX_MEM_CH; i++) {
          testPatData[i] = new int[testVectCnt];
          testPatList.push_back(testPatData[i]);
        }

        for (int v=0; v<testVectCnt; ++v)
        {
          for (int ch=0; ch<MAX_MEM_CH; ch++)
          {
            testPatData[ch][v] = filePatData[ch][v];
          }
        }
    }

    for (int i=0; i<MAX_MEM_CH; i++) {
      delete[] filePatData[i];
    }

  } //PatternMap

  //-------------------------------------------
  // Print pattern data
  //-------------------------------------------
  if (verbose) {
    switch (testType) {
      case SEQ_MIN_MAX_REPEAT_TEST    :
      case SEQ_MIN_MAX_LOOP_TEST      :
      case SEQ_BACK_TO_BACK_LOOPS_TEST:
      case SEQ_BACK_TO_BACK_JUMPS_TEST:
      case SEQ_NESTED_LOOPS_TEST      :
      case SEQ_T0_OFFSET_TEST         :
        break;
      default:
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
    }
  }
}


/************************************************************************
 * Check Pin Fail Counter:
 ************************************************************************/
static bool CheckPinFailCnt(const utl_IPinML& iPins, int expFailCnt, bool dlog)
{
  int  regAddr = PFC_FAIL_CNT;
  int  failCnt=0, slot, ch;
  char dlogMsg[256];
  bool status=true;

  //-----------------------------------------------------------------
  // Resources: 0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82
  //-----------------------------------------------------------------
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  // pins: 0,1,2,3, ......., 83
  PinGroupFilter filtGrpBy1(iPins, 1);
  utl_IPinML grp1_iPins(filtGrpBy1.PinMLGroup());

  // pins: 9, 21, 33, 45, 57, ...
  PinGroupFilter filtByPin9(iPins, 12, 9);
  utl_IPinML grp2_iPins(filtByPin9.PinMLGroup());

  // pins: 11, 23, 35, 47, 59, ...
  PinGroupFilter filtByPin11(iPins, 12, 11);
  utl_IPinML grp3_iPins(filtByPin11.PinMLGroup());

  // Transfer IPinML to PinML
  PinML grp1_ML = UTL_GetPinMLFromPgid(grp1_iPins.GetPgid());
  PinML grp2_ML = UTL_GetPinMLFromPgid(grp2_iPins.GetPgid());
  PinML grp3_ML = UTL_GetPinMLFromPgid(grp3_iPins.GetPgid());

  // Add two groups together
  PinML newGrp_ML = grp1_ML;
  if (grp2_iPins.GetNumPins()) {
    newGrp_ML -= grp2_ML;
  }
  if (grp3_iPins.GetNumPins()) {
    newGrp_ML -= grp3_ML;
  }

  utl_IPinML testPins = UTL_GetInternalPinML(newGrp_ML);
  Core::Resource rsrc(testPins.GetFilteredTesterBusResource());
  //int totalPins = testPins.GetNumPins()+1;

  switch (testType) {
    case SEQ_HALT_TEST          :
    case SEQ_HALT_FAIL_TEST     :
    case SEQ_HALT_ON_COUNT_TEST :

      //loop on all resources:
      for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
      {
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());
        slot = rItr.getSlotId();
        ch   = rItr.getInstrRelativeId();

        if ((ch!=12) && (ch!=13) && (ch!=14) && (ch!=15) && (ch!=16) &&
            (ch!=17) && (ch!=18) && (ch!=19) && (ch!=20) && (ch!=22)) {
              continue;
        }

        int rdData = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rdData=0x%08X", slot, regAddr, rdData);
        //PAT_DIAG_DEBUG(verbose, "Pin fail counter", dlogMsg);
        failCnt += rdData;

        // Dlog
        if (isSim()) {
          rdData = expFailCnt;
        }
        snprintf(dlogMsg, sizeof(dlogMsg), "Pin %2d fail count", ch);
        status &= GenericDlog::DLog(0, slot, ch, rdData, expFailCnt,
                                    expFailCnt, expFailCnt,
                                    DCV::DLOG_SCALE_NONE,
                                    DCV::DLOG_UNIT_INT, dlogMsg);
      }
      break;

    default:
      //loop on all resources:
      for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
      {
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());
        slot = rItr.getSlotId();
        ch   = rItr.getInstrRelativeId();

        int rdData = reg.read(regAddr);
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
                "rdData=0x%08X", slot, regAddr, rdData);
        //PAT_DIAG_DEBUG(verbose, "Pin fail counter", dlogMsg);
        failCnt += rdData;

        // Dlog
        if (rdData) {
          snprintf(dlogMsg, sizeof(dlogMsg), "Pin %2d fail count", ch);
          status &= GenericDlog::DLog(0, slot, ch, rdData, expFailCnt,
                                      expFailCnt, expFailCnt,
                                      DCV::DLOG_SCALE_NONE,
                                      DCV::DLOG_UNIT_INT, dlogMsg);
        }
      }
  }

#if 0
  if ((dlog) || (verbose))
  {
    int expTotalFailCnt = expFailCnt * totalCh;
    snprintf(dlogMsg, sizeof(dlogMsg), "Total Pin Fail Count");
    status &= GenericDlog::DLog(-1, slot, 0, failCnt, expTotalFailCnt,
                                expTotalFailCnt, expTotalFailCnt,
                                DCV::DLOG_SCALE_NONE,
                                DCV::DLOG_UNIT_INT, dlogMsg);
  }
#endif

  return status;
}



/************************************************************************
 * SetPeriod()
 ************************************************************************/
static void SetPeriod(const utl_IPinML& iPins, double period, unsigned repDecRate)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  // call the MP1DiagPatternLoader::setPeriod() instead of UTL DIGITAL_DIAG
  // to avoid utl_IPinML->PinML->utl_IPinML->Resource conversion.
  // OK to use MP1DiagPatternLoader since this code is for MP1 only.
  // MP1DiagPatternLoader::setPeriod() handles all the digital events registration.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->setPeriod(hwc, period, repDecRate);
}

/************************************************************************
 * Check Replication Rate
 ************************************************************************/
static bool CheckRepRate(const utl_IPinML& iPins, unsigned repRate)
{
  bool status=true;
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    HWContext::ResourcePusher pushit(hwc,*slotItr );
    reg.setResource(hwc.getResource());
    int slot   = slotItr.getSlotId();
    unsigned rdData = reg.read(REPDEC_RATE) & 0xff;
    //printf("REPDEC_RATE = 0x%x\n", rdData);

    if (isSim()) {
      rdData = repRate;
    }

    if (rdData != repRate) {
      status &= GenericDlog::DLog(-1, "Check replication rate: REPDEC_RATE",
                      rdData, repRate, repRate, U_HEX32, NULL, slot, 0);
    }
  }
  return status;
}


/************************************************************************
 * Set Tx/Rx Common Offset, and Port Offset
 ************************************************************************/
static bool SetT0Offset(const utl_IPinML& iPins, int regAddr, int t0offsetVal)
{
  char strMsg[256];
  const char *regName;

  if (regAddr == T0_OFFSET_CM) {
    regName = "T0_OFFSET_CM";
  } else if (regAddr == RX_T0_OFFSET_CM) {
    regName = "RX_T0_OFFSET_CM";
  } else if (regAddr == TX_T0_OFFSET_PE) {
    regName = "TX_T0_OFFSET_PE";
  } else if (regAddr == RX_T0_OFFSET_PE) {
    regName = "RX_T0_OFFSET_PE";
  }

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int startupDlyAddr = STARTUP_DLY;
    int wrData = (t0offsetVal/2 << STARTUP_DLY_VAL_OFFSET);
    reg.write(startupDlyAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, startupDlyAddr, wrData);
    PAT_DIAG_DEBUG(verbose, regName, strMsg);

    reg.write(regAddr, t0offsetVal/2);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, t0offsetVal/2);
    PAT_DIAG_DEBUG(verbose, regName, strMsg);
  }

  TIME.Wait(10e-6);

  return true;
}

/************************************************************************
 * Program RPTI_MEM
 ************************************************************************/
// TODO: This is a workaround for a bug in the diag pattern parser / loader.
// It should be deleted after the bug is fixed.
static bool ProgramRPTiMem(const utl_IPinML& iPins)
{
  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    reg.write(RPTI_MEM_P, 0);
    reg.write(RPTI_MEM, 0x1);
    reg.write(RPTI_MEM, 0xFFFFC);
  }

  return true;
}

/************************************************************************
 * Clear Halt-Fail bit (read clear)
 ************************************************************************/
static bool ClearHaltFail(const utl_IPinML& iPins)
{
  int  regAddr = FCC_CSR;
  char dlogMsg[256];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    // Read clear
    int rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    PAT_DIAG_DEBUG(verbose, "Clear Halt-Fail bit", dlogMsg);

    // Read back to verify
    rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    PAT_DIAG_DEBUG(verbose, "Check Halt-Fail bit", dlogMsg);

    // Dlog
    int rdVal = rdData & FCC_CSR_ST_HALT_FL;
    if (rdVal) {
      snprintf(dlogMsg, sizeof(dlogMsg), "Clear Halt-Fail bit");
			status &= GenericDlog::DLog(-1, slot, 0, rdVal, 0, 0, 0,
                  DLOG_SCALE_NONE, DLOG_UNIT_HEX16, dlogMsg);
    }
  }

  return status;
}

/************************************************************************
 * Check FCC CSR status
 ************************************************************************/
static bool CheckFccStatus(const utl_IPinML& iPins, int expVal)
{
  int  regAddr = FCC_CSR;
  char dlogMsg[256];
  bool status=true;

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdData = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdData);
    PAT_DIAG_DEBUG(verbose, "FCC_CSR", dlogMsg);

    // Dlog
    int rdVal = rdData & expVal;
    if (isSim()) {
      rdVal = expVal;
    }

    if (expVal & FCC_CSR_ST_HALT) {
      snprintf(dlogMsg, sizeof(dlogMsg), "Check Halt status");
    } else if (expVal & FCC_CSR_ST_HALT_FL) {
      snprintf(dlogMsg, sizeof(dlogMsg), "Check Halt-Fail status");
    }
    status &= GenericDlog::DLog(-1, slot, 0, rdVal, expVal, expVal, expVal,
                  DLOG_SCALE_NONE, DLOG_UNIT_HEX16, dlogMsg);
  }

  return status;
}

/************************************************************************
 * Check Sequencer Cycle Counter A:
 * This is the primary cycle counter.
 * expectCycleCountA is the expected Sequencer cycle count (DUT cycles / 8)
 * This overload checks for an exact match (cycle count must == expect)
 ************************************************************************/
static bool CheckCycleCntA(const utl_IPinML& iPins, bool dlog,
  unsigned long long expCycleCntA)
{
  int  regAddr=FCC_TSTCA;
  char dlogMsg[256];
  bool status=true;
  unsigned int expCycleCnt32 = expCycleCntA & 0xFFFFFFFF;

  if (verbose) {
    printf("testVectCnt   = %llu\n",  testVectCnt);
    printf("expCycleCntA   = %llu\n", expCycleCntA);
    printf("expCycleCnt32 = %d\n"  ,  expCycleCnt32);
  }

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdCycleCnt = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdCycleCnt);
    PAT_DIAG_DEBUG(verbose, "Read sequencer cycle counter", dlogMsg);

    if (isSim()) {
      rdCycleCnt = expCycleCntA;
    }

    if ((dlog) || (verbose)) {
      if (expCycleCntA >= 0xFFFFFFFFULL) {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle A count (32 bits only)");
      } else {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle A count");
      }
      status &= GenericDlog::DLog(-1, slot, 0, rdCycleCnt, expCycleCnt32,
                          expCycleCnt32, expCycleCnt32, DCV::DLOG_SCALE_NONE,
                          DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}

/************************************************************************
 * Check Sequencer Cycle Counter A (the primary cycle counter).
 * This overload checks if the count is within a certain range, which is
 * useful for tests such as Halt on Fail, where the pipeline length from
 * DUT comparator to Sequencer fail detect is not specified as a hard constant
 ************************************************************************/
static bool CheckCycleCntA(const utl_IPinML& iPins, bool dlog,
  unsigned long long expCycleCntA,
  unsigned long long lower,
  unsigned long long upper)
{
  int  regAddr=FCC_TSTCA;
  char dlogMsg[256];
  bool status=true;
  unsigned int expCycleCnt32 = expCycleCntA & 0xFFFFFFFF;
  unsigned int lower32 = lower & 0xFFFFFFFF;
  unsigned int upper32 = upper & 0xFFFFFFFF;

  if (verbose) {
    printf("testVectCnt   = %llu\n",  testVectCnt);
    printf("lower32 = %d\n"  ,  lower32);
    printf("upper32 = %d\n"  ,  upper32);
  }

  // Get resources
	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdCycleCnt = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdCycleCnt);
    PAT_DIAG_DEBUG(verbose, "Read sequencer cycle counter", dlogMsg);

    if (isSim()) {
      rdCycleCnt = expCycleCntA;
    }

    if ((dlog) || (verbose)) {
      if  (upper >= 0xFFFFFFFFULL)  {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle A count (32 bits only)");
      } else {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle A count");
      }
      status &= GenericDlog::DLog(-1, slot, 0, rdCycleCnt, expCycleCnt32,
                          lower32, upper32, DCV::DLOG_SCALE_NONE,
                          DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}

/************************************************************************
 * Check Sequencer Cycle Counter B:
 * This is the alternate cycle counter (skips TCI cycles).
 * expectCycleCountB is the expected Sequencer cycle count (DUT cycles / 8)
 ************************************************************************/
static bool CheckCycleCntB(const utl_IPinML& iPins, bool dlog,
  unsigned long long expCycleCntB)
{
  int  regAddr=FCC_TSTCB;
  char dlogMsg[256];
  bool status=true;
  //unsigned long long  expCycleCntB = testVectCnt/8;
  unsigned int expCycleCnt32 = expCycleCntB & 0xFFFFFFFF;

  if (verbose) {
    printf("testVectCnt   = %llu\n",  testVectCnt);
    printf("expCycleCntB   = %llu\n", expCycleCntB);
    printf("expCycleCnt32 = %d\n"  ,  expCycleCnt32);
  }

  // Get resources
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources:
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    int rdCycleCnt = reg.read(regAddr);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X", slot, regAddr, rdCycleCnt);
    PAT_DIAG_DEBUG(verbose, "Read sequencer cycle counter", dlogMsg);

    if (isSim()) {
      rdCycleCnt = expCycleCntB;
    }

    if ((dlog) || (verbose)) {
      if (expCycleCntB >= 0xFFFFFFFFULL) {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle B count (32 bits only)");
      } else {
        snprintf(dlogMsg, sizeof(dlogMsg),
                "Total Sequencer Cycle B count");
      }
      status &= GenericDlog::DLog(-1, slot, 0, rdCycleCnt, expCycleCnt32,
                          expCycleCnt32, expCycleCnt32, DCV::DLOG_SCALE_NONE,
                          DCV::DLOG_UNIT_INT, dlogMsg);
    }
  }

  return status;
}


/************************************************************************
 * Verify KAP: PE0->PE1 only
 ************************************************************************/
//    Pattern myKAP {
//    Type = KAP;
//    LoadAddress = $C5DC;
//    //
//    //                                1 1 1 1 1 1 1 1 1 1
//    //           0 1 2 3 4 5 6 7 8 9  0 1 2 3 4 5 6 7 8 9
//    kap12     * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * ;
//              * [1 1 1 1 1 1 1 1 1 1  H H H H H H H H H H]1 [X]52 * <JMP kap12>;
//    }
static bool VerifyKAP(const utl_IPinML& iPins, int expKapPat)
{
  int  regAddr;
  int  slot, ch;
  char dlogMsg[256];
  bool status=true;
  int  rdData[10] = {0x0,};

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  // Check KAP status
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();

    regAddr = VGEN_CSR;
    int rdKapVal = reg.read(regAddr) & VGEN_CSR_KAP;
    int expKapStatus = 0;
    if (expKapPat) {
      expKapStatus = VGEN_CSR_KAP;
    }

    // dlog
    if (isSim()) {
      rdKapVal = expKapStatus;
    }
    snprintf(dlogMsg, sizeof(dlogMsg), "KAP status (VGEN_CSR)");
    status &= GenericDlog::DLog(-1,slot,0,rdKapVal,expKapStatus,expKapStatus,
                                expKapStatus, DCV::DLOG_SCALE_NONE,
                                DCV::DLOG_UNIT_HEX16, dlogMsg);
  }

  // Get KAP pattern:
  int i=0;
  regAddr = PE_RX_RB;
  for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();
    ch   = rItr.getInstrRelativeId();
    if ((ch != 12) && (ch != 13) && (ch != 14) && (ch != 15) && (ch != 16) &&
        (ch != 17) && (ch != 18) && (ch != 19) && (ch != 20) && (ch != 22))
    {
      continue;
    }

    rdData[i] = reg.read(regAddr) & 0xFF;
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
            "rdData=0x%08X (ch %d)", slot, regAddr, rdData[i], ch);
    PAT_DIAG_DEBUG(verbose, "PE receive data", dlogMsg);

    if (isSim()) {
      rdData[i] = expKapPat;
    }

    i++;
  }

  // Dlog
  i = 0;
  for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();
    ch   = rItr.getInstrRelativeId();
    if ((ch != 12) && (ch != 13) && (ch != 14) && (ch != 15) && (ch != 16) &&
        (ch != 17) && (ch != 18) && (ch != 19) && (ch != 20) && (ch != 22))
    {
      continue;
    }

    snprintf(dlogMsg, sizeof(dlogMsg), "KAP Pattern (PE_RX_RB) (ch %-2d)", ch);
    status &= GenericDlog::DLog(-1, slot, ch, rdData[i], expKapPat, expKapPat,
                                expKapPat, DCV::DLOG_SCALE_NONE,
                                DCV::DLOG_UNIT_HEX16, dlogMsg);
    i++;
  }

  return status;
}

/************************************************************************
 * Verify the captured count and data
 ************************************************************************/
static bool VerifyCnt(const utl_IPinML& iPins, bool dlog,
                      bool checkPinFailCnt,
                      bool checkTxCnt, bool checkRxCnt,
                      const int expPinFailCnt,
                      const int expGlobalFailCnt,
                      const int expCapFailCnt,
                      const int txVecCnt,
                      const int rxVecCnt,
                      const int captureType)
{
  bool status=true;
  unsigned long long  expCycleCntA;
  if ((testType==SEQ_SDR_TO_DDR_TEST) || (testType==SEQ_DDR_TO_SDR_TEST)) {
    expCycleCntA = testVectCnt/4;
  } else {
    expCycleCntA = testVectCnt/8;
  }

  if (checkPinFailCnt) {
    status &= CheckPinFailCnt(iPins, expPinFailCnt, dlog);
  }

  status &= CheckGlobalFailCnt(iPins, expGlobalFailCnt, dlog, verbose);
  status &= CheckCaptureFailCnt(iPins, expCapFailCnt, dlog, verbose);
  status &= CheckCycleCnt(iPins, expCycleCntA, dlog, verbose);

  if (checkTxCnt) {
    status &= CheckTxVectorCnt(iPins, dlog, txVecCnt, verbose);
  }

  if (checkRxCnt) {
    status &= CheckRxVectorCnt(iPins, dlog, rxVecCnt, verbose, captureType);
  }

  return status;
}


/************************************************************************
 * Verify the captured count and data
 * Args:
 *   captureType:   0 == fail capture, 1 == data capture
 ************************************************************************/
static bool VerifyCount(const utl_IPinML& iPins, bool dlog, int captureType)
{
  bool status=true;
  int expPinFailCnt    = 0;
  int expGlobalFailCnt = 0;
  int expCapFailCnt    = 0;
  unsigned long long  expCycleCntA;
  if ((testType==SEQ_SDR_TO_DDR_TEST) || (testType==SEQ_DDR_TO_SDR_TEST)) {
    expCycleCntA = testVectCnt/4;
  } else {
    expCycleCntA = testVectCnt/8;
  }

  status &= CheckPinFailCnt(iPins, expPinFailCnt, dlog);
  status &= CheckGlobalFailCnt(iPins, expGlobalFailCnt, dlog, verbose);
  status &= CheckCaptureFailCnt(iPins, expCapFailCnt, dlog, verbose);
  status &= CheckCycleCnt(iPins, expCycleCntA, dlog, verbose);
  status &= CheckTxVectorCnt(iPins, dlog, testVectCnt, verbose);
  status &= CheckRxVectorCnt(iPins, dlog, testVectCnt, verbose, captureType);

  return status;
}

// Alternate verison of VerifyCount which takes all the 'expect' values as
// input arguments.
static bool VerifyCount(const utl_IPinML& iPins, bool dlog,
  const unsigned long long expectCycleCountA ,  // expected FCC_TSTCA
  const unsigned long long expectCycleCountB ,  // expected FCC_TSTCB
  const int expPinFailCnt     ,  // expected # of failing pins (this s/b an array)
  const unsigned long long expGlobalFailCnt  ,  // expected # of failing vectors (reg GFC_FAIL_CNT)
  const unsigned long long expCapFailCnt,        // expected # of failing vectors (reg CSC_FAIL)
  const int captureType     // data or fail capture
  )
{
  bool status=true;

  // Check fail count
  status &= CheckPinFailCnt(iPins, expPinFailCnt, dlog);
  status &= CheckGlobalFailCnt(iPins, expGlobalFailCnt, dlog, verbose);
  status &= CheckCaptureFailCnt(iPins, expCapFailCnt, dlog, verbose);

  switch (testType) {

    case GENERIC_FAIL_CAPTURE_TEST:
    case GENERIC_DATA_CAPTURE_TEST:
      status &= CheckCycleCntA(iPins, dlog, expectCycleCountA);
      status &= CheckCycleCntB(iPins, dlog, expectCycleCountB);
      break;

    default:
      status &= CheckTxVectorCnt(iPins, dlog, testVectCnt, verbose);
      status &= CheckRxVectorCnt(iPins, dlog, testVectCnt, verbose, captureType);
  }

  return status;
}

/************************************************************************
 * Verify captured data
 ************************************************************************/
static bool VerifyData(const utl_IPinML& iPins, int direction, int captureType, int patBlkNum=0)
{
  bool status=true;
  char strMsg[256];
  int  regAddr, wrData;
  int  patBlockIndx;
  int  fileVectSize = 0;
  int *filePatData[72];
  using namespace LTXC::MP1DiagPatPsr;
  MP1DiagPatternParser *mp1Parser(MP1DiagPatternParser::currentParser());

  //-----------------------------------------------------------------
  // Vector pattern from file:
  //-----------------------------------------------------------------
  std::string tempFilePath;
  switch (testType) {
    //=====================================
    // Back-to-Back Loops Test
    //=====================================
    case SEQ_BACK_TO_BACK_LOOPS_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_BackToBackLoop.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
        Cosmos::ArrayOfInt data;
        pat->getIArray(data);
        vectLoadAddr = pat->loadAddress;
        vectDataSize = data.size();
        fileVectSize = pat->vecDatums.size();

        if (verbose) {
          printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
          printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
          printf("vectDataSize = %d\n", vectDataSize);
          printf("fileVectSize = %d\n", fileVectSize);

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
          }
          printf("\n");
        }

        for (int i=0; i<MAX_MEM_CH; i++) {
          filePatData[i] = new int[fileVectSize];
        }

        int vecIdx = 0;
        for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
             vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
             vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
        {
          std::string const &vecDatum(*vecDatumItr);
          for (int ch=0; ch<MAX_MEM_CH; ++ch) {
            switch (vecDatum[ch]) {
              case '0': filePatData[71-ch][vecIdx] = 0; break;
              case '1': filePatData[71-ch][vecIdx] = 1; break;
              default : filePatData[71-ch][vecIdx] = 2; break;
            }
          }
        }

        int v;
        int loopCnt  = 4; //TODO: change to 2 after fixing pattern parser
        int lastVect = 0;

        if (patBlockIndx == 1) {
          // The first L1HEAD Loop block
          for (v=0; v<3*8*loopCnt; v+=24) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<24; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
          lastVect = v;
          //printf("lastVect = %d\n", lastVect);

          // The second L1HEAD Loop block
          for (v=lastVect; v<lastVect+3*8*loopCnt; v+=24) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<24; i++) {
                testPatData[ch][v+i] = filePatData[ch][24+i];
              }
            }
          }
          lastVect = v;
          //printf("lastVect = %d\n", lastVect);

          // The Jump block
          for (v=lastVect; v<lastVect+2*8; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][48+i];
              }
            }
          }
          lastVect = v;
          //printf("lastVect = %d\n", lastVect);
        }

        // The last 8 vectors (jump 8 vectors)
        else if (patBlockIndx == 0) {
          for (v=2*3*8*loopCnt+2*8; v<2*3*8*loopCnt+3*8; v+=8) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<8; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        for (int i=0; i<MAX_MEM_CH; i++) {
          delete[] filePatData[i];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      break;

    //=====================================
    // Pin State Test
    //=====================================
    case PIN_STATE_TEST_DRIVER_OFF:
      {
        vectDataSize = 8;

        // Vector pattern has 8 incr vectors.
        for (int ch=0; ch<MAX_MEM_CH; ch++) {
          for (int i=0; i<vectDataSize; i++) {
            testPatData[ch][i] = 0;
          }
        }
      }
      break;

    //=====================================
    // Back-to-Back Jumps Test
    //=====================================
    case SEQ_BACK_TO_BACK_JUMPS_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_BackToBackJump.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
        Cosmos::ArrayOfInt data;
        pat->getIArray(data);
        vectLoadAddr = pat->loadAddress;
        vectDataSize = data.size();
        fileVectSize = pat->vecDatums.size();

        if (verbose) {
          printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
          printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
          printf("vectDataSize = %d\n", vectDataSize);
          printf("fileVectSize = %d\n", fileVectSize);

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
          }
          printf("\n");
        }

        for (int i=0; i<MAX_MEM_CH; i++) {
          filePatData[i] = new int[fileVectSize];
        }

        int vecIdx = 0;
        for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
             vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
             vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
        {
          std::string const &vecDatum(*vecDatumItr);
          for (int ch=0; ch<MAX_MEM_CH; ++ch) {
            switch (vecDatum[ch]) {
              case '0': filePatData[71-ch][vecIdx] = 0; break;
              case '1': filePatData[71-ch][vecIdx] = 1; break;
              default : filePatData[71-ch][vecIdx] = 2; break;
            }
          }
        }

        if (patBlockIndx == 0) {
          // 1st INCR
          for (int v=0; v<8; v+=8) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<8; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }

          // 1st jump
          for (int v=8; v<3*8; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][8+i];
              }
            }
          }

          // 2nd jump
          for (int v=24; v<40; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][32+i];
              }
            }
          }
        }

        // 3rd jump
        else if (patBlockIndx == 1) {
          for (int v=40; v<56; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 4th jump
        else if (patBlockIndx == 2) {
          for (int v=56; v<72; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 5th jump
        else if (patBlockIndx == 3) {
          for (int v=72; v<88; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 6th jump
        else if (patBlockIndx == 4) {
          for (int v=88; v<104; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 7th jump
        else if (patBlockIndx == 5) {
          for (int v=104; v<120; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 8th jump
        else if (patBlockIndx == 6) {
          for (int v=120; v<136; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 9th jump
        else if (patBlockIndx == 7) {
          for (int v=136; v<152; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // 10th jump
        else if (patBlockIndx == 8) {
          for (int v=152; v<168; v+=16) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<16; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        // last block
        else if (patBlockIndx == 9) {
          for (int v=168; v<(168+8); v+=8) {
            for (int ch=0; ch<MAX_MEM_CH; ch++) {
              for (int i=0; i<8; i++) {
                testPatData[ch][v+i] = filePatData[ch][i];
              }
            }
          }
        }

        for (int i=0; i<MAX_MEM_CH; i++) {
          delete[] filePatData[i];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }
      break;

    //=====================================
    // SDR to DDR Test
    //=====================================
    case SEQ_SDR_TO_DDR_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_SdrDdr.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 1;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // DDR to SDR Test
    //=====================================
    case SEQ_DDR_TO_SDR_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_DdrSdr.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 0;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // IOS Mask Test
    //=====================================
    case SEQ_IOS_MASK_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_IosMask.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 0;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // PIN MODE: HIGH
    //=====================================
    case SEQ_PIN_MODE_HIGH_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_PinMode2.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 1;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // PIN MODE: LOW
    //=====================================
    case SEQ_PIN_MODE_LOW_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_PinMode3.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 0;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // PIN MODE: OFF (CMP_HIGH)
    //=====================================
    case SEQ_PIN_MODE_OFF_CMP_HIGH_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_PinMode4.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 1;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // PIN MODE: OFF (CMP_LOW)
    //=====================================
    case SEQ_PIN_MODE_OFF_CMP_LOW_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_PinMode5.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 0;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // PIN MODE: ON (CMP_MASK)
    //=====================================
    case SEQ_PIN_MODE_PAT_CMP_MASK_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_PinMode6.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      for (int ch=9; ch>=0; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = 0;
        }
      }

      for (int ch=71; ch>=10; ch--) {
        for (int vect=0; vect<testVectCnt; vect++) {
          testPatData[ch][vect] = filePatData[ch][vect];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;

    //=====================================
    // T0 Offset Test
    //=====================================
    case SEQ_T0_OFFSET_TEST :
      mp1Parser->setStoreVecDatum(true);
      tempFilePath = GetPatternFilePath("mpt","FwVrf_T0Offset.pat");
      mp1Parser->parse(tempFilePath.c_str(), true);
      mp1Parser->setStoreVecDatum(false);

      //-----------------------------------------------------------------
      // Vector pattern:
      //-----------------------------------------------------------------
      patBlockIndx=0;
      for (PatternMap::const_iterator patItr(mp1Parser->patterns.begin()),
           sEnd(mp1Parser->patterns.end()); patItr!=sEnd; ++patItr, ++patBlockIndx)
      {
        if (patBlkNum == patBlockIndx)
        {
          LTXC::MP1DiagPatPsr::Pattern const *const pat(patItr->second);
          Cosmos::ArrayOfInt data;
          pat->getIArray(data);
          vectLoadAddr = pat->loadAddress;
          vectDataSize = data.size();
          fileVectSize = pat->vecDatums.size();

          if (verbose) {
            printf("\n**** Vector Pattern Data in MPAT SODIMM ****\n");
            printf("vectLoadAddr = 0x%x\n", vectLoadAddr);
            printf("vectDataSize = %d\n", vectDataSize);
            printf("fileVectSize = %d\n", fileVectSize);

            int vecIdx = 0;
            for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
                 vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
                 vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
            {
              std::string const &vecDatum(*vecDatumItr);
              printf("V%-3d: %s\n", vecIdx, vecDatum.c_str());
            }
            printf("\n");
          }

          for (int i=0; i<MAX_MEM_CH; i++) {
            filePatData[i] = new int[fileVectSize];
          }

          int vecIdx = 0;
          for (LTXC::MP1DiagPatPsr::Pattern::VecDatumList::const_iterator
               vecDatumItr(pat->vecDatums.begin()), iEnd(pat->vecDatums.end());
               vecDatumItr != iEnd; ++vecDatumItr, ++vecIdx)
          {
            std::string const &vecDatum(*vecDatumItr);
            for (int ch=0; ch<MAX_MEM_CH; ++ch) {
              switch (vecDatum[ch]) {
                case '0': filePatData[71-ch][vecIdx] = 0; break;
                case '1': filePatData[71-ch][vecIdx] = 1; break;
                default : filePatData[71-ch][vecIdx] = 2; break;
              }
            }
          }
        }
      }

      //-------------------------------
      // T0_OFFSET_CM:
      //-------------------------------
      // Delay 0 UI
      if (patBlkNum == 0) {
        for (int ch=71; ch>=0; ch--) {
          for (int vect=0; vect<testVectCnt; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect];
          }
        }

      // Delay 1 UI
      } else if (patBlkNum == 1) {
        for (int ch=71; ch>=0; ch--) {
          testPatData[ch][0] = filePatData[ch][0];
          for (int vect=1; vect<testVectCnt; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect-1];
          }
        }

      // Delay 2 UIs
      } else if (patBlkNum == 2) {
        for (int ch=71; ch>=0; ch--) {
          testPatData[ch][0] = filePatData[ch][0];
          testPatData[ch][1] = filePatData[ch][0];
          for (int vect=2; vect<testVectCnt; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect-2];
          }
        }

      // Delay 3 UIs
      } else if (patBlkNum == 3) {
        for (int ch=71; ch>=0; ch--) {
          testPatData[ch][0] = filePatData[ch][0];
          testPatData[ch][1] = filePatData[ch][0];
          testPatData[ch][2] = filePatData[ch][0];
          for (int vect=3; vect<testVectCnt; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect-3];
          }
        }
      }

      //-------------------------------
      // RX_T0_OFFSET_CM:
      //-------------------------------
      // Delay 0 UI
      else if (patBlkNum == 4) {
        for (int ch=71; ch>=0; ch--) {
          for (int vect=0; vect<testVectCnt; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect];
          }
        }

      // Delay 1 UI
      } else if (patBlkNum == 5) {
        for (int ch=71; ch>=0; ch--) {
          for (int vect=0; vect<testVectCnt-1; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect+1];
          }
          testPatData[ch][testVectCnt-1] = filePatData[ch][0];
        }

      // Delay 2 UIs
      } else if (patBlkNum == 6) {
        for (int ch=71; ch>=0; ch--) {
          for (int vect=0; vect<testVectCnt-2; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect+2];
          }
          testPatData[ch][testVectCnt-2] = filePatData[ch][0];
          testPatData[ch][testVectCnt-1] = filePatData[ch][0];
        }

      // Delay 3 UIs
      } else if (patBlkNum == 7) {
        for (int ch=71; ch>=0; ch--) {
          for (int vect=0; vect<testVectCnt-3; vect++) {
            testPatData[ch][vect] = filePatData[ch][vect+3];
          }
          testPatData[ch][testVectCnt-3] = filePatData[ch][0];
          testPatData[ch][testVectCnt-2] = filePatData[ch][0];
          testPatData[ch][testVectCnt-1] = filePatData[ch][0];
        }
      }

      if (verbose) {
        PrintVectData("FILE: VECTOR PATTERN FROM FILE",
                      testVectCnt, testPatData, direction);
      }

      for (int i=0; i<MAX_MEM_CH; i++) {
        delete[] filePatData[i];
      }
      break;
  }

  //-------------------------------------------------------
  // Force sequencer to a HALT state, and flush csc to dram
  //-------------------------------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    regAddr = VGEN_CSR;
    wrData  = VGEN_CSR_CPU_HALT;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "VGEN_CSR_CPU_HALT", strMsg);

#if 1
    regAddr = CSC_CSR;
    wrData  = CSC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CSC_CSR_FLUSH_NOW", strMsg);

    regAddr = CLC_CSR;
    wrData  = CLC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CLC_CSR_FLUSH_NOW", strMsg);
#endif
  }

  //-------------------------------------------------------
  // Check for busy
  //-------------------------------------------------------
  if (!(CheckCapBusy(iPins, verbose))) {
    return false;
  }

  //-------------------------------------------------------
  // Verify memory data
  //-------------------------------------------------------

  // Loop on all slots
  PinGroupFilter filtGrpByPin(iPins, 1);
  SlotIPinMLMap slotPinGrpByPinMap(filtGrpByPin.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotPinItr;

  for (slotPinItr = slotPinGrpByPinMap.begin();
       slotPinItr!= slotPinGrpByPinMap.end(); slotPinItr++ )
  {
    utl_IPinML ThisSlotPinMl =((*slotPinItr).second);
    Resource slotRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());
    SlotRsrcIter slotItr(slotRsrc);
    HWContext::ResourcePusher slotPush(hwc, *slotItr);
    reg.setResource(hwc.getResource());
    int slot = slotItr.getSlotId();

    // Read raw data from xpat sodimm memory
    if (verbose) {
      int *rawData;
      rawData = new int[testVectCnt];
      status &= GetRxMemRawData(slot, reg, 0x0, testVectCnt, rawData, verbose, captureType);
      if (rawData) delete[] rawData;
    }

    // Read pattern data from xpat sodimm memory
    int *readPatData[MAX_MEM_CH];
    for (int i=0; i<MAX_MEM_CH; i++) {
      readPatData[i] = new int[testVectCnt];
    }
    status &= GetRxMemVectPattern(slot, reg, 0x0, testVectCnt, direction, 2,
                                  testPatData, readPatData, verbose, false,
                                  captureType);

    //----------------------------------------------
    // Debug print
    //----------------------------------------------
    if (verbose) {
      std::ostringstream ossTx[1024];
      std::ostringstream ossRx[1024];
      string strTx[1024];
      string strRx[1024];

      for (int vect=0; vect<testVectCnt; vect++)
      {
        for (int ch=71; ch>=0; ch--)
        {
          if ((testPatData[ch][vect] != 0) && (testPatData[ch][vect] != 1)){
            ossTx[vect] << strTx[vect] << ".";
            ossRx[vect] << strRx[vect] << readPatData[ch][vect];
          } else {
            ossTx[vect] << strTx[vect] << testPatData[ch][vect];
            ossRx[vect] << strRx[vect] << ".";
          }

        }
      }

      printf("-----------------------------------------------------------"
             "------------------------------\n");
      printf("                 PE6        PE5        PE4       PE3       "
             "PE2       PE1       PE0       \n");
      printf("-----------------------------------------------------------"
             "------------------------------\n");

      bool *err;
      err = new bool[testVectCnt];
      for (int vect=0; vect<testVectCnt; vect++) {
        err[vect] = false;
      }

      for (utl_IPinMLIter pIter=ThisSlotPinMl.Begin(); !pIter.End(); ++pIter)
      {
        int txDutPin = (*pIter).GetBoardChannel();
        int txMemCh  = GetMemCh(txDutPin);
        if (txMemCh == 99) {
          continue; // Skip unused pins
        }

        //int txMemCh  = ConvertDutPinToMemCh(txDutPin);
        //if (txMemCh == -1) {
        //  continue; // Skip unused pins
        //}

        // Skip compare pins (check the first vector)
        if (testPatData[txMemCh][0] == 2) {
          continue;
        }

        for (int vect=0; vect<testVectCnt; vect++)
        {
          int rxMemCh = GetRxMemCh(txMemCh);
          if (rxMemCh == 99) {
            continue;
          }

          if (testPatData[txMemCh][vect] != readPatData[rxMemCh][vect])
          {
            err[vect] = true;
          }
        }
      }

      for (int vect=0; vect<testVectCnt; vect++)
      {
        if (err[vect] == true) {
          printf("V%-4d: FAIL: Tx: %s\n", vect, ossTx[vect].str().c_str());
          printf("             Rx: %s\n\n", ossRx[vect].str().c_str());
        }
      }
      printf("\n");

      delete[] err;
    }

    // dlog
    for (utl_IPinMLIter pIter=ThisSlotPinMl.Begin(); !pIter.End(); ++pIter)
    {
      int failCnt  = 0;
      int txDutPin = (*pIter).GetBoardChannel();
      int rxDutPin = GetRxDutPin(txDutPin);

      int txMemCh  = GetMemCh(txDutPin);
      if (txMemCh == 99) {
        continue;
      }

      int rxMemCh = GetRxMemCh(txMemCh);
      if (rxMemCh == 99) {
        continue;
      }

      // Skip compare pins (check the first vector)
      if (testPatData[txMemCh][0] == 2) {
        continue;
      }

      string txDutPinName = GetDutPinName(txDutPin);
      string rxDutPinName = GetDutPinName(rxDutPin);

      int logVectCnt=0;
      for (int vect=0; vect<testVectCnt; vect++)
      {
        if (testPatData[txMemCh][vect] != readPatData[rxMemCh][vect]) {
          failCnt++;
        }

        logVectCnt++;
      }
      //printf("logVectCnt = %d\n", logVectCnt);

      int passCnt = logVectCnt - failCnt;
      snprintf(strMsg,sizeof(strMsg),"Num of vectors passed (%s->%s) "
              "(%2d->%2d)", txDutPinName.c_str(), rxDutPinName.c_str(),
              txDutPin, rxDutPin);
      status &= GenericDlog::DLog(-1, slot, rxDutPin, passCnt, logVectCnt,
                           logVectCnt, logVectCnt, DCV::DLOG_SCALE_NONE,
                           DCV::DLOG_UNIT_INT, strMsg);
    }

    // Deallocate the array
    for (int i=0; i<MAX_MEM_CH; i++) {
      delete[] readPatData[i];
    }
  }

#if 0
  // Deallocate the array
  for (int i=0; i<MAX_MEM_CH; i++) {
    delete[] testPatData[i];
  }
#endif

  return status;
}

/************************************************************************
 * Verify captured data
 ************************************************************************/
static bool VerifyDCM(const utl_IPinML& iPins, int wordn, int bitn,
  int selPin, int captureType)
{
  bool status=true;
  char strMsg[256];
  int  regAddr, wrData;

  for (int v=0; v<testVectCnt; v++) {
    for (int ch=0; ch<MAX_MEM_CH; ch++) {
      if (ch == bitn) {
        testPatData[ch][v] = 1;
      } else {
        testPatData[ch][v] = 0;
      }
    }
  }

  //-------------------------------------------------------
  // Force sequencer to a HALT state, and flush csc to dram
  //-------------------------------------------------------
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    regAddr = VGEN_CSR;
    wrData  = VGEN_CSR_CPU_HALT;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "VGEN_CSR_CPU_HALT", strMsg);

    regAddr = CSC_CSR;
    wrData  = CSC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CSC_CSR_FLUSH_NOW", strMsg);

    regAddr = CLC_CSR;
    wrData  = CLC_CSR_FLUSH_NOW;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "CLC_CSR_FLUSH_NOW", strMsg);
  }

  //-------------------------------------------------------
  // Check for busy
  //-------------------------------------------------------
  if (!(CheckCapBusy(iPins, verbose))) {
    return false;
  }

  //-------------------------------------------------------
  // Verify memory data
  //-------------------------------------------------------

  // Loop on all slots
  PinGroupFilter filtGrpByPin(iPins, 1);
  SlotIPinMLMap slotPinGrpByPinMap(filtGrpByPin.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotPinItr;

  for (slotPinItr = slotPinGrpByPinMap.begin();
       slotPinItr!= slotPinGrpByPinMap.end(); slotPinItr++ )
  {
    utl_IPinML ThisSlotPinMl =((*slotPinItr).second);
    Resource slotRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());
    SlotRsrcIter slotItr(slotRsrc);
    HWContext::ResourcePusher slotPush(hwc, *slotItr);
    reg.setResource(hwc.getResource());
    int slot = slotItr.getSlotId();

    // Read raw data from xpat sodimm memory
    if (verbose) {
      int *rawData;
      rawData = new int[testVectCnt];
      status &= GetRxMemRawData(slot, reg, 0x0, testVectCnt, rawData, verbose, captureType);
      if (rawData) delete[] rawData;
    }

    // Read pattern data from xpat sodimm memory
    int *rdPatData[MAX_MEM_CH];
    for (int i=0; i<MAX_MEM_CH; i++) {
      rdPatData[i] = new int[testVectCnt];
    }
    status &= GetRxMemVectPattern(slot, reg, 0x0, testVectCnt, 1, wordn,
                                  testPatData, rdPatData, verbose, false,
                                  captureType);

    // dlog
    int failCnt  = 0;
    int logVectCnt=0;
    for (int vect=0; vect<testVectCnt; vect++) {
      if (isSim()) {
        rdPatData[bitn][vect] = testPatData[bitn][vect];
      }
      //printf("Exp = %d, Got = %d\n", testPatData[bitn][vect],
      //      rdPatData[bitn][vect]);

      if (testPatData[bitn][vect] != rdPatData[bitn][vect]) {
        failCnt++;
      }

      logVectCnt++;
    }
    //printf("logVectCnt = %d\n", logVectCnt);

    int passCnt = logVectCnt - failCnt;
    snprintf(strMsg,sizeof(strMsg),"Num of vectors passed (Map ch%-2d->ch%-2d)",
            selPin, bitn);
    status &= GenericDlog::DLog(-1, slot, bitn, passCnt, logVectCnt,
                         logVectCnt, logVectCnt, DCV::DLOG_SCALE_NONE,
                         DCV::DLOG_UNIT_INT, strMsg);

    // Deallocate the array
    for (int i=0; i<MAX_MEM_CH; i++) {
      delete[] rdPatData[i];
    }
  }

  return status;
}

/************************************************************************
 * Set DCM
 ************************************************************************/
static void SetDCM(const utl_IPinML& iPins, int wordn, int bitn, int selPin)
{
  char strMsg[256];
  int regAddr, wrData;

  // Get resources
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    thisSlotRsrc = hwc.getResource();
    reg.setResource(thisSlotRsrc);
    int slot = rItr.getSlotId();

    // Disable all pins
    for (int i=0; i<72; i++) {
      regAddr = DCM_MAP_P;
      wrData  = DCM_MAP_P_BITN_WE | (i << DCM_MAP_P_BITN_OFFSET);
      reg.write(regAddr, wrData);

      regAddr = DCM_MAP;
      wrData  = (0 << DCM_MAP_EN_OFFSET);
      reg.write(regAddr, wrData);
    }

    // Program DCM_MAP_P
    regAddr = DCM_MAP_P;
    // DATA_MD == 0 means the vec addr and cyc count will be included.
    wrData  = DCM_MAP_P_WORDN_WE       | (wordn << DCM_MAP_P_WORDN_OFFSET) |
              DCM_MAP_P_BITN_WE        | (bitn  << DCM_MAP_P_BITN_OFFSET)  |
              DCM_MAP_P_VEC_DATA_MD_WE | (0     << DCM_MAP_P_VEC_DATA_MD_OFFSET) ;
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "Set DCM WORDN and BITN", strMsg);
    TIME.Wait(100e-3);

    // Program DCM_MAP
    regAddr = DCM_MAP;
    wrData  = DCM_MAP_EN | (selPin << DCM_MAP_SEL_OFFSET);
    reg.write(regAddr, wrData);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
            "wrData=0x%08X", slot, regAddr, wrData);
    PAT_DIAG_DEBUG(verbose, "Set DCM pin channel", strMsg);
  }
}

/************************************************************************
 * Clear DCM
 ************************************************************************/
static void ClearDCM(const utl_IPinML& iPins)
{
  int regAddr, wrData;

  // Get resources
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    thisSlotRsrc = hwc.getResource();
    reg.setResource(thisSlotRsrc);

    for (int i=0; i<72; i++) {
      // Program DCM_MAP_P
      regAddr = DCM_MAP_P;
      wrData  = DCM_MAP_P_WORDN_WE       | (2 << DCM_MAP_P_WORDN_OFFSET) |
                DCM_MAP_P_BITN_WE        | (i << DCM_MAP_P_BITN_OFFSET);
      reg.write(regAddr, wrData);

      // Program DCM_MAP
      regAddr = DCM_MAP;
      wrData  = DCM_MAP_EN | (i << DCM_MAP_SEL_OFFSET);
      reg.write(regAddr, wrData);
    }
  }
}

/************************************************************************
 * Set KAP
 ************************************************************************/
static void SetKAP(const utl_IPinML& iPins, char const *patName)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->setKAP(hwc, patName);
}

/************************************************************************
 * Clear KAP
 ************************************************************************/
static void ClearKAP(const utl_IPinML& iPins)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->clearKAP(hwc);
}

// Set the RX offset timing (AKA RX bit shift) for the channels to be tested.
// Writes to the RX_T0_OFFSET_PE register are additive (cumulative)!
// Therefore, diags which call this function before a pattern burst must call
// it again after the pattern burst (with a negative offset), to undo the bit
// shift.  Otherwise, subsequent diags will fail.
// Args:
//   iPins     - channels under test
//   rxOffset - RX offset, in seconds.
static void setRxOffset(const utl_IPinML& iPins, double rxOffset)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->setRxOffset(hwc, rxOffset);
}

/************************************************************************
 * Verify the captured count and data
 ************************************************************************/
static bool VerifyCountAndData(const utl_IPinML& iPins, int direction,
  bool checkCnt, int captureType)
{
  bool status=true;

  // Verify pattern count:
  status &= VerifyCount(iPins, checkCnt, captureType);

  // Verify pattern data:
  status &= VerifyData(iPins, direction, captureType);

  return status;
}

///////////////////////////////////////////////////////////////////////////
/////////////////// FIRMWARE VERIFY        ////////////////////////////////
///////////////////////////////////////////////////////////////////////////

//*************************************************************************
// FwVry: Setup
//*************************************************************************
// Setup is intended for initializing hardware.
// It is called before Execute() and once per task execution.
DCVAPI::DiagStatus MPT_FwVrf_Setup::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  // Get task parameters
  GenericDlog::useRegistry(MPT_vrf_Registry);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  PAT_DIAG_DEBUG(verbose, "FwVrf: Setup", "");

  //==========================================================
  // Check load board
  //==========================================================
  //status &= CheckLoadBoard(iPins, verbose);
  if (status) {
    isLbBrdCorrect = true;
  } else {
    isLbBrdCorrect = false;
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  //==========================================================
  // Setup
  //==========================================================
  SaveOrigRegVal(iPins, verbose);      // Save original register values
  FullReset(iPins, verbose);           // Reset drivers
  SerdesReset(iPins, verbose);         // Reset serdes
  DcvPatternSetup(iPins, verbose);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Cleanup
//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute().
DCVAPI::DiagStatus MPT_FwVrf_Cleanup::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  Unload(iPins);                // Abort and unload the pattern file
  DcvPatternCleanup(iPins);           // Disconnect and Cleanup
  FullReset(iPins, verbose);          // Reset drivers
  RestoreOrigRegVal(iPins, verbose);  // Restore original regiser values

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// FwVry: Min and Max Period Test
//*************************************************************************
//    Period = 1.0ns;    //DUT: 1.0GHz, Sequencer: 125 MHz
//    Period = 1.25ns;   //DUT: 800MHz, Sequencer: 100 MHz
//    Period = 1.67ns;   //DUT: 600MHz, Sequencer: 75MHz
//    Period = 1.875ns;  //DUT: 533MHz, Sequencer: 66.67MHz
//-------------------------------------------------------------------------

DCVAPI::DiagStatus MPT_FwVrf_MinMaxPeriod::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_MinMaxPeriod.pat");
  char   dlogMsg[256];

  //TODO: change MaxFreq=1066.0
  //double MinFreq=533.0, MaxFreq=1066.0, FreqStep=266.0; //MHz
  double MinFreq=533.0, FreqStep=266.0; //MHz

  unsigned MinRepRate=1,  MaxRepRate=128;
  int    direction=1;
  bool   status=true;
  testType = SEQ_MIN_MAX_PERIOD_TEST;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Min and Max Period");
  DiagSupportLib::GetCharParameter("Verbose", verbose);
	double MaxFreq=533.0;
  DiagSupportLib::GetCharParameter("MaxFreq", MaxFreq);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Loop on all periods
  for (double freq=MinFreq; freq<=MaxFreq; freq += FreqStep)
  {
    // Loop on all replication rates
    for (unsigned repRate=MinRepRate; repRate<=MaxRepRate; repRate *= 2)
    {
      double period = 1.0*1e-6/freq;
      snprintf(dlogMsg, sizeof(dlogMsg), "Freq=%6.1fMHz, Period=%gs, "
              "RepRate=%d", freq, period, repRate);
      DCV::GenericDlog::DLogSubtitle(dlogMsg);

      // Clear capture memory
      if (!isSim()) {
        ClearRxMemData(iPins, 0x0, 0x3ffffff, 0x100, verbose, DCV::DataCapture);
      }

      setRxOffset(iPins, period * 0.5);
      SetPeriod(iPins, period, repRate);                  // Set period
      status &= Start(iPins, "mySeq1", 1.0, false, true, verbose); // Start pattern
      status &= CheckRepRate(iPins, repRate); // Check replication rate
      status &= VerifyData(iPins, direction, DCV::DataCapture); // Verify captured data
    }
  }

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: SDR and DDR Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_SeqSdrDdr::Execute(const utl_IPinML& iPins)
{
  std::string patFileNames[] = {
    GetPatternFilePath("mpt","FwVrf_SdrDdr.pat"),
    GetPatternFilePath("mpt","FwVrf_DdrSdr.pat"),
  };
  unsigned const numPatFiles = sizeof(patFileNames) / sizeof(patFileNames[0]);
  std::string sequenceNames[] = {
    "mySdrToDdrSeq",
    "myDdrToSdrSeq",
  };
  //unsigned long long const expCycleCountA[] = { 6, 6 };
  //unsigned long long const expCycleCountB[] = { 6, 6 };
	double const period = 1.875e-9;  // 533 MHz

  // In the first pattern, we expect half the cycles to fail (the odd cycles,
  // where drive data = previous drive data, and the DDR compare pins compare
  // for the opposite value).
  int const expPinFailCnt[]     = { 24, 0 };
  unsigned long long const expGlobalFailCnt[]  = { 24, 0 };
  unsigned long long const expCapFailCnt[]     = { 24, 0 };
  unsigned long long const expTxVecCnt[]       = { 24, 24 };
  unsigned long long const expRxVecCnt[]       = { 24, 0 };

  int  direction=1;
  bool status=true;
  PatTestTypes patTestType[] = { SEQ_SDR_TO_DDR_TEST, SEQ_DDR_TO_SDR_TEST };

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: SDR and DDR");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }
  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  for (unsigned i=0; i < numPatFiles; i++) {
    testType = patTestType[i];
    GenericDlog::DLogTestMessage(0, "Pattern %s", sequenceNames[i].c_str());

    // Parse data from pattern file:
    Parse(patFileNames[i].c_str(), direction);

    // Pattern sequencer setup:
    if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Load pattern data into the memory:
    if (!Load(iPins, patFileNames[i].c_str(), verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    setRxOffset(iPins, period * 0.5);
    // Start pattern sequencer:
    if (!Start(iPins, sequenceNames[i].c_str(),1.0,false,true,verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Verify capture count
    if (testType == SEQ_SDR_TO_DDR_TEST) {
      status &= VerifyCnt(iPins, true, false, true, true, expPinFailCnt[i],
                          expGlobalFailCnt[i], expCapFailCnt[i],
                          expTxVecCnt[i], expRxVecCnt[i], DCV::FailCapture);
    } else {
      status &= VerifyCnt(iPins, true, false, true, true, expPinFailCnt[i],
                          expGlobalFailCnt[i], expCapFailCnt[i],
                          expTxVecCnt[i], expRxVecCnt[i], DCV::FailCapture);
    }

    // Verify capture data:
    status &= VerifyData(iPins, direction, DCV::FailCapture);

    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: IOSet Mask Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_IosMask::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_IosMask.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_IOS_MASK_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: IOS Mask");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count
  status &= VerifyCnt(iPins, true, true, true, true, 0, 0, 0, 40, 0, DCV::FailCapture);

  // Verify capture data:
  status &= VerifyData(iPins, direction, DCV::FailCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Back-to-Back Loops Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_BackToBackLoop::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_BackToBackLoop.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_BACK_TO_BACK_LOOPS_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Back-to-Back Loops");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count
  status &= VerifyCnt(iPins, true, true, false, true, 0, 0, 0, 216, 216, DCV::DataCapture);

  // Verify capture data:
  status &= VerifyData(iPins, direction, DCV::DataCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Min and Max Repeat Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_MinMaxRepeat::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_MinMaxRepeat.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_MIN_MAX_REPEAT_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Min and Max Repeat");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Program RPTi_MEM
  ProgramRPTiMem(iPins);  //TODO: remove after fixing pattern parser

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  // Timeout is 5 seconds.
  if (!Start(iPins, "mySeq1", 5.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count:
  status &= VerifyCnt(iPins, true, true, false, true, 0, 0, 0, 0, 16777232, DCV::DataCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Back-to-Back Jump Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_BackToBackJump::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_BackToBackJump.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_BACK_TO_BACK_JUMPS_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Back-to-Back Jumps");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count
  status &= VerifyCnt(iPins, true, true, false, true, 0, 0, 0, 0, 176, DCV::DataCapture);

  // Verify capture data:
  status &= VerifyData(iPins, direction, DCV::DataCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Halt-Fail Opcode Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_HaltFailOpcode::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_HaltFail.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_HALT_FAIL_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Halt Fail");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    char dlogMsg[256];
    int const chan = 0;
    int const slot = 0;  // TODO:  iterate utl_IPinML to get slot
    snprintf(dlogMsg, sizeof(dlogMsg),
      "Loopback fingerboard not detected.");
    GenericDlog::DLogFailMessage(0, slot, chan, dlogMsg, "");
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Clear Halt-Fail bit
  if (!ClearHaltFail(iPins)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count:
  status &= VerifyCnt(iPins, true, true, true, true, 16, 16, 16, 16, 16, DCV::FailCapture);

  // Check FCC status
  status &= CheckFccStatus(iPins, FCC_CSR_ST_HALT_FL);

  Unload(iPins);
	// Undo the change to the RX bit shift.

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Halt Opcode Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_HaltOpcode::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_Halt.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_HALT_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Halt");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    char dlogMsg[256];
    int const chan = 0;
    int const slot = 0;  // TODO:  iterate utl_IPinML to get slot
    snprintf(dlogMsg, sizeof(dlogMsg),
      "Loopback fingerboard not detected.");
    GenericDlog::DLogFailMessage(0, slot, chan, dlogMsg, "");
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Setup halt-on-count mode
  //SetupHaltOnCountMode(iPins, 18);

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count:
  status &= VerifyCnt(iPins, true, true, true, true, 1, 1, 1, 24, 1, DCV::FailCapture);

  // Check FCC status
  status &= CheckFccStatus(iPins, FCC_CSR_ST_HALT);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Halt on Count Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_HaltOnCount::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_HaltOnCount.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_HALT_ON_COUNT_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Halt on Count");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    char dlogMsg[256];
    int const chan = 0;
    int const slot = 0;  // TODO:  iterate utl_IPinML to get slot
    snprintf(dlogMsg, sizeof(dlogMsg),
      "Loopback fingerboard not detected.");
    GenericDlog::DLogFailMessage(0, slot, chan, dlogMsg, "");
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count:
  status &= VerifyCnt(iPins, true, true, true, true, 8, 8, 8, 8, 8, DCV::FailCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Min and Max Loop Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_MinMaxLoop::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_MinMaxLoop.pat");
  int  direction=1;
  bool status=true;
  char dlogMsg[256];
  testType = SEQ_MIN_MAX_LOOP_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Min and Max Loop");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  snprintf(dlogMsg, sizeof(dlogMsg), "This test will take 3 minutes to finish ...");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  // Timeout is 210 seconds, typical execution time is 197 sec.
  if (!Start(iPins, "mySeq1", 210.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count:
  status &= VerifyCnt(iPins, true, true, false, false, 0, 0, 0, 0, 0, DCV::DataCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: Nested Loops Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_NestedLoops::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_NestedLoops.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_NESTED_LOOPS_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Nested Loops");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify capture count:
  status &= VerifyCnt(iPins, true, true, false, false, 0, 0, 0, 0, 0, DCV::DataCapture);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// FwVry: Match Loop Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_MatchLoop::Execute(const utl_IPinML& iPins)
{
  // The first pattern is for the match found case.  The second pattern is for
  // the match timeout case.
  std::string patternFileNames[] = {
    GetPatternFilePath("mpt","MatchLoop1.pat"),
    GetPatternFilePath("mpt","MatchLoop2.pat"),
  };
  unsigned const numPatternFileNames = sizeof(patternFileNames) / sizeof(patternFileNames[0]) ;
  unsigned long long const expCycleCountA[]    = { 263, 25608 };
  unsigned long long const expCycleCountB[]    = { 4, 4 };
  int const expPinFailCnt[]                    = { 0, 100 };
  unsigned long long const expGlobalFailCnt[]  = { 0, 100 };
  unsigned long long const expCapFailCnt[]     = { 0, 100 };
  int  direction=1;
  bool status=true;
  testType = GENERIC_FAIL_CAPTURE_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Match Loop");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

for (unsigned i=0; i < numPatternFileNames; ++i)
  {
    switch (i) {
    case 0:
      GenericDlog::DLogTestMessage(0, "Pattern 1 - Match Found");
      break;
    case 1:
      GenericDlog::DLogTestMessage(0, "Pattern 2 - No Match Found");
    };
    // Parse data from pattern file:
    Parse(patternFileNames[i].c_str(), direction);

    // Check serdes alive
    if (!isSim()) {
      if (!CheckSerdesAlive(iPins, verbose)) {
        return DCVAPI::DIAGSTATUS_FAIL;
      }
    }

    // Pattern sequencer setup:
    // TODO:  set TCI_MD in CGEN_CSR
    if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Load pattern data into the memory:
    if (!Load(iPins, patternFileNames[i].c_str(), verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    setRxOffset(iPins, period * 0.5);
    // Start pattern sequencer:
    if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Verify cycle count, not capture memory:
#if 0
    unsigned long long expCycleCountA = 263;
    unsigned long long expCycleCountB = 4;
    int expPinFailCnt     = 0;
    unsigned long long expGlobalFailCnt  = 0;
    unsigned long long expCapFailCnt     = 0;
#endif
    status &= VerifyCount(iPins, true, expCycleCountA[i], expCycleCountB[i],
      expPinFailCnt[i], expGlobalFailCnt[i], expCapFailCnt[i],
      DCV::FailCapture);

    Unload(iPins);
  }

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// Match Loop with Halt on Global Fail
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_MatchLpHaltFail::Execute(const utl_IPinML& iPins)
{
  // The first pattern is for the match found case.  The second pattern is for
  // the match timeout case.
  std::string patFile2 = GetPatternFilePath("mpt","MatchLoop3.pat");
  int  direction=1;
  bool status=true;
  testType = GENERIC_FAIL_CAPTURE_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Match Loop with Halt on Global Fail");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(patFile2.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  // TODO:  set TCI_MD in CGEN_CSR
  if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, patFile2.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq2HF", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify cycle count, not capture memory:
  unsigned long long expCycleCountA = 156;
  unsigned long long expCycleCountB = 1;
  int expPinFailCnt     = 8;
  unsigned long long expGlobalFailCnt  = 8;
  unsigned long long expCapFailCnt     = 8;
  // Check fail count
  status &= CheckPinFailCnt(iPins, expPinFailCnt, true);
  status &= CheckGlobalFailCnt(iPins, expGlobalFailCnt, true, verbose);
  status &= CheckCaptureFailCnt(iPins, expCapFailCnt, true, verbose);
  {
  // +/- 50, because fail pipe length is unknown.
  status &= CheckCycleCntA(iPins, true, expCycleCountA, expCycleCountA, expCycleCountA);
  status &= CheckCycleCntB(iPins, true, expCycleCountB);
  }

  Unload(iPins);
  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// FwVry: T0 Offset Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_T0Offset::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_T0Offset.pat");
  int  direction=1;
  bool status=true;
  char dlogMsg[256];
  testType = SEQ_T0_OFFSET_TEST;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: T0 Offset");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }


  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Set Period
#ifdef TODO_USE_HIGH_SPEED
  double period = 0.93874e-9; //DUT=1065MHz, Seq=125MHz
#else
  double period = 1.87500e-9; //DUT=533MHz,  Seq=66.67MHz
#endif
  SetPeriod(iPins, period, 1);
  setRxOffset(iPins, period * 0.5);

  double freq = 1/period * 1e-6;
  int t0offsetVal;
  char const *seqName;

  //---------------------------------------------------------------
  // Test Tx Common Offset: delay UI=0, 1, 2, 3
  //---------------------------------------------------------------
  for (int ui=0; ui<=3; ui++)
  {
    t0offsetVal = ui*period/1.220703125e-12;

    snprintf(dlogMsg, sizeof(dlogMsg), "Testing Tx Common Offset : "
    "UI = %d, Freq = %.1fMHz, Period = %gs, OffsetVal = %d", ui, freq,
    period, t0offsetVal);
    DCV::GenericDlog::DLogSubtitle(dlogMsg);

    if (ui == 0) {
      seqName = "mySeq1";
    } else if (ui == 1) {
      seqName = "mySeq2";
    } else if (ui == 2) {
      seqName = "mySeq3";
    } else if (ui == 3) {
      seqName = "mySeq4";
    }

    // Clear capture memory
    if (!isSim()) {
      ClearRxMemData(iPins, 0x0, 0x3ffffff, 0x100, verbose, DCV::DataCapture);
    }

    // Set T0_OFFSET_CM
    SetT0Offset(iPins, T0_OFFSET_CM, t0offsetVal);

    // Start pattern sequencer:
    if (!Start(iPins, seqName, 1.0, false, true, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Verify capture data:
    status &= VerifyData(iPins, direction, DCV::DataCapture, ui);
  }

  // Reset T0_OFFSET_CM
  SetT0Offset(iPins, T0_OFFSET_CM, 0);

  //---------------------------------------------------------------
  // Test Rx Common Offset: delay UI=0, 1, 2, 3
  //---------------------------------------------------------------
  for (int ui=0; ui<=3; ui++)
  {
    t0offsetVal = ui*period/1.220703125e-12;

    snprintf(dlogMsg, sizeof(dlogMsg), "Testing Rx Common Offset : "
    "UI = %d, Freq = %.1fMHz, Period = %gs, OffsetVal = %d", ui, freq,
    period, t0offsetVal);
    DCV::GenericDlog::DLogSubtitle(dlogMsg);

    if (ui == 0) {
      seqName = "mySeq5";
    } else if (ui == 1) {
      seqName = "mySeq6";
    } else if (ui == 2) {
      seqName = "mySeq7";
    } else if (ui == 3) {
      seqName = "mySeq8";
    }

    // Clear capture memory
    if (!isSim()) {
      ClearRxMemData(iPins, 0x0, 0x3ffffff, 0x100, verbose, DCV::DataCapture);
    }

    // Set RX_T0_OFFSET_CM
    SetT0Offset(iPins, RX_T0_OFFSET_CM, t0offsetVal);

    // Start pattern sequencer:
    if (!Start(iPins, seqName, 1.0, false, true, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Verify capture data:
    status &= VerifyData(iPins, direction, DCV::DataCapture, ui+4);
  }

  // Reset RX_T0_OFFSET_CM
  SetT0Offset(iPins, RX_T0_OFFSET_CM, 0);

  //---------------------------------------------------------------
  // Test Tx Port Offset: delay UI=0, 1, 2, 3
  //---------------------------------------------------------------
  for (int ui=0; ui<=3; ui++)
  {
    t0offsetVal = ui*period/1.220703125e-12;

    snprintf(dlogMsg, sizeof(dlogMsg), "Testing Tx Port Offset : "
    "UI = %d, Freq = %.1fMHz, Period = %gs, OffsetVal = %d", ui, freq,
    period, t0offsetVal);
    DCV::GenericDlog::DLogSubtitle(dlogMsg);

    if (ui == 0) {
      seqName = "mySeq1";
    } else if (ui == 1) {
      seqName = "mySeq2";
    } else if (ui == 2) {
      seqName = "mySeq3";
    } else if (ui == 3) {
      seqName = "mySeq4";
    }

    // Clear capture memory
    if (!isSim()) {
      ClearRxMemData(iPins, 0x0, 0x3ffffff, 0x100, verbose, DCV::DataCapture);
    }

    // Set TX_T0_OFFSET_PE
    SetT0Offset(iPins, TX_T0_OFFSET_PE, t0offsetVal);

    // Start pattern sequencer:
    if (!Start(iPins, seqName, 1.0, false, true, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Verify capture data:
    status &= VerifyData(iPins, direction, DCV::DataCapture, ui);
  }

  // Reset TX_T0_OFFSET_PE
  SetT0Offset(iPins, TX_T0_OFFSET_PE, 0);

  //---------------------------------------------------------------
  // Test Rx Port Offset: delay UI=0, 1, 2, 3
  //---------------------------------------------------------------
  for (int ui=0; ui<=3; ui++)
  {
    t0offsetVal = ui*period/1.220703125e-12;

    snprintf(dlogMsg, sizeof(dlogMsg), "Testing Rx Port Offset : "
    "UI = %d, Freq = %.1fMHz, Period = %gs, OffsetVal = %d", ui, freq,
    period, t0offsetVal);
    DCV::GenericDlog::DLogSubtitle(dlogMsg);

    if (ui == 0) {
      seqName = "mySeq5";
    } else if (ui == 1) {
      seqName = "mySeq6";
    } else if (ui == 2) {
      seqName = "mySeq7";
    } else if (ui == 3) {
      seqName = "mySeq8";
    }

    // Clear capture memory
    if (!isSim()) {
      ClearRxMemData(iPins, 0x0, 0x3ffffff, 0x100, verbose, DCV::DataCapture);
    }

    // Set RX_T0_OFFSET_PE
    SetT0Offset(iPins, RX_T0_OFFSET_PE, t0offsetVal);

    // Start pattern sequencer:
    if (!Start(iPins, seqName, 1.0, false, true, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    // Verify capture data:
    status &= VerifyData(iPins, direction, DCV::DataCapture, ui+4);
  }

  // Reset RX_T0_OFFSET_PE
  SetT0Offset(iPins, RX_T0_OFFSET_PE, 0);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// FwVry: DCM Capture Map Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_DcmCaptureMap::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_DcmCaptureMap.pat");
  int  direction=1;
  char dlogMsg[256];
  bool status=true;
	double const period = 1.875e-9;  // 533 MHz

  testType = SEQ_DCM_CAPTURE_MAP_TEST;

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: DCM Capture Map");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  int startSelPin = 0, endSelPin = 19;
  int startWordn  = 0, endWordn  = 3;
  int startBitn   = 0, endBitn   = 0;

  // Test a single pin from each of PEs
  for (int selPin=startSelPin; selPin<=endSelPin; selPin+=10)
  {
    // Test WORDN=0,1,2,3 (32/64/96/128 bit maps)
    for (int wordn=startWordn, bitMap=(startWordn+1)*32; wordn<=endWordn;
         wordn++, bitMap+=32)
    {
      if (wordn == 0) {
        endBitn = 31;
      } else if (wordn == 1) {
        endBitn = 63;
      } else {
        endBitn = 71;
      }

      snprintf(dlogMsg, sizeof(dlogMsg), "Testing Pin %d: Map from "
              "CH0 -> CH%d (%d bit map)", selPin, endBitn, bitMap);
      DCV::GenericDlog::DLogSubtitle(dlogMsg);

      // Test all bits position (BITN = 0->71)
      for (int bitn=startBitn; bitn<=endBitn; bitn++)
      {
        // Set DCM
        SetDCM(iPins, wordn, bitn, selPin);

        // Verify capture data:
        status &= VerifyDCM(iPins, wordn, bitn, selPin, DCV::DataCapture);
      }
    }
  }

  // Clear DCM
  ClearDCM(iPins);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// FwVry: Keep Alive Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_KeepAlive::Execute(const utl_IPinML& iPins)
{
  std::string fileName = GetPatternFilePath("mpt","FwVrf_KeepAlive.pat");
  int  direction=1;
  bool status=true;
  testType = SEQ_KEEP_ALIVE_TEST;
	double const period = 1.875e-9;  // 533 MHz

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Keep Alive");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    char dlogMsg[256];
    int const chan = 0;
    int const slot = 0;  // TODO:  iterate utl_IPinML to get slot
    snprintf(dlogMsg, sizeof(dlogMsg),
      "Loopback fingerboard not detected.");
    GenericDlog::DLogFailMessage(0, slot, chan, dlogMsg, "");
  }

  // Parse data from pattern file:
  Parse(fileName.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, fileName.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  setRxOffset(iPins, period * 0.5);
  // Set KAP
  SetKAP(iPins, "myKAP");

  // Start pattern sequencer:
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify KAP pattern
  status &= VerifyKAP(iPins, 0xF);

  // Clear KAP
  ClearKAP(iPins);

  // Exit KAP
  if (!Start(iPins, "mySeq2", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify KAP pattern
  status &= VerifyKAP(iPins, 0x0);

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


//*************************************************************************
// Pin State Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_PinState::Execute(const utl_IPinML& iPins)
{
  std::string patFile = GetPatternFilePath("mpt","PinState1.pat");
  int  direction=1;
  bool status=true;
  int const testIDincr = -100;
  testType = GENERIC_FAIL_CAPTURE_TEST;
  DIGITAL_DRV_STATE drvStates[] = {
    DIGITAL_DRV_STATE_OFF,   // TODO:  What is the expected comparator output for this?
    DIGITAL_DRV_STATE_LOW,
    DIGITAL_DRV_STATE_HIGH,
  };
  const char *drvStateNames[] = {
    "Driver Pin State Off",   // currently untested
    "Driver Pin State Low",
    "Driver Pin State High",
  };
  unsigned const numDrvStates = sizeof(drvStates) / sizeof(drvStates[0]);

  GenericDlog::useRegistry(MPT_vrf_Registry);
  GenericDlog::DLogTestTitle("FwVrf: Pin State Test");
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Check loopback board type
  if (!isLbBrdCorrect) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Parse data from pattern file:
  Parse(patFile.c_str(), direction);

  // Check serdes alive
  if (!isSim()) {
    if (!CheckSerdesAlive(iPins, verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  // Pattern sequencer setup:
  if (!SeqSetup(iPins, false, testVectCnt, DCV::FailCapture, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Load pattern data into the memory:
  if (!Load(iPins, patFile.c_str(), verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  // Override any previous level setups
  DIGITAL.SetVih (pins, 2.0);  //Drive high
  DIGITAL.SetVil (pins, 1.0);  //Drive low
  for (unsigned d=0; d<numDrvStates; d++)
  {
    GenericDlog::DLogTestMessage(0, "%s", drvStateNames[d]);
    // Set Driver Pin State
    DIGITAL.SetDriveState(pins, drvStates[d]);

    // Do not start pattern execution.  Just do all the pattern setups.
    if (!Start(iPins,"mySeq1",1.0,false,false /*doStartBurst*/,verbose)) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    for (int cmp=0; cmp<4; cmp += 3) {
      // Check each comparator output twice; once with Voh above the expected
      // driver level, and again with Voh below the expected driver level.
      // Since there's only one comparator per channel, two sweeps are needed
      // to verify the driver level is within the expected range.

      // Test at Voh = 0V and 3V, expecting low and high, respectively
      double Voh = cmp;
      DIGITAL.SetVoh(pins, Voh);
      DigitalCmpStateM expect = ((cmp==0) ? DIGITAL_CMP_STATE_HIGH : DIGITAL_CMP_STATE_LOW);

      if (d == DIGITAL_DRV_STATE_OFF) {
        // For driver state == off, the driver output level is unknown, but
        // capture memory should contain all zeroes (per Anup).
        testType = PIN_STATE_TEST_DRIVER_OFF;
        VerifyData(iPins, direction, DCV::FailCapture);
      }
      // Visit each pin and read the actual comparator output, which should
      // reflect the driver pin state.
      else {
        DigitalCmpStateM1D  stateM1D;
        // Choose expected comparator value based on driver value.
        DIGITAL.ReadCompareState(pins, stateM1D, expect /*sim val*/);
        // Convert multisite enum array to a siteless Float array, as expected by the datalogger.
        IntS1D int_stateS1D = stateM1D[SITE_1];
        FloatS1D stateS1D   = int_stateS1D;
        ostringstream comment;
        comment << drvStateNames[d] ;
        comment << ", Voh =  " << Voh ;
        status &= UnisonDlog::DLog(testIDincr,
            iPins,
            stateS1D,     // value(s) to be logged.
            static_cast<int>(expect[SITE_1]),
            static_cast<int>(expect[SITE_1]),
            static_cast<int>(expect[SITE_1]),
            DLOG_SCALE_NONE,
            DLOG_UNIT_INT,
            comment.str().c_str());
      }
    }  // for cmp
  } // for d

  Unload(iPins);

  return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//*************************************************************************
// Pin Mode Test
//*************************************************************************
DCVAPI::DiagStatus MPT_FwVrf_PinMode::Execute(const utl_IPinML& iPins)
{
	std::string patFile1 = GetPatternFilePath("mpt","FwVrf_PinMode1.pat");
	std::string patFile2 = GetPatternFilePath("mpt","FwVrf_PinMode2.pat");
	std::string patFile3 = GetPatternFilePath("mpt","FwVrf_PinMode3.pat");
	std::string patFile4 = GetPatternFilePath("mpt","FwVrf_PinMode4.pat");
	std::string patFile5 = GetPatternFilePath("mpt","FwVrf_PinMode5.pat");
	std::string patFile6 = GetPatternFilePath("mpt","FwVrf_PinMode6.pat");
	double const period = 1.875e-9;  // 533 MHz

	int  direction=1;
	bool status=true;
	testType = GENERIC_FAIL_CAPTURE_TEST;
	const char *drvModeNames[] = {
		"Drive Mode Pattern",   // DIGITAL_DRV_MODE_PATTERN
		"Drive Mode Low",       // DIGITAL_DRV_MODE_LOW
		"Drive Mode High",      // DIGITAL_DRV_MODE_HIGH
		"Drive Mode Off",       // DIGITAL_DRV_MODE_OFF
	};
	const char *cmpModeNames[] = {
		"Compare Mode Pattern",   // DIGITAL_CMP_MODE_PATTERN
		"Compare Mode Mask",      // DIGITAL_CMP_MODE_MASK
	};
	const char *loadModeNames[] = {
		"Load Mode Off",   // DIGITAL_LD_MODE_OFF
		"Load Mode Active Load",
		"Load Mode Vtt",   // DIGITAL_LD_MODE_VTT
		"Load Mode HVtt",
		"Load Mode Rload",
	};

	GenericDlog::useRegistry(MPT_vrf_Registry);
	GenericDlog::DLogTestTitle("FwVrf: Pin Mode Test");
	DiagSupportLib::GetCharParameter("Verbose", verbose);

	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	// Check loopback board type
	if (!isLbBrdCorrect) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

	// Check serdes alive
	if (!isSim()) {
		if (!CheckSerdesAlive(iPins, verbose)) {
			return DCVAPI::DIAGSTATUS_FAIL;
		}
	}

  //--------------------------------------------
  // Test Pin Mode: PATTERN
  //--------------------------------------------
  testType = SEQ_PIN_MODE_PATTERN_TEST;
  GenericDlog::DLogTestMessage(0, "Driver Pin Mode: %s",
                               drvModeNames[DIGITAL_DRV_MODE_PATTERN]);

	// Parse data from pattern file:
	Parse(patFile1.c_str(), direction);

	// Pattern sequencer setup:
	if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

	// Load pattern data into the memory:
	if (!Load(iPins, patFile1.c_str(), verbose)) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

  // Set Driver & Comparator mode to process pattern data.
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
#if 0
  // Example syntax for setting differential mode:
  UTL_DIGITALDIAG::instance()->SetDifferentialMode(pins, DIGITAL_DIFF_INPUT);
#endif

  setRxOffset(iPins, period * 0.5);
  // Start pattern execution.
  if (!Start(iPins, "mySeq1", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify pattern counters and data:
  status &= VerifyCountAndData(iPins, direction, true, DCV::FailCapture);
  Unload(iPins);

  //--------------------------------------------
  // Test Pin Mode: HIGH
  //--------------------------------------------
  testType = SEQ_PIN_MODE_HIGH_TEST;
  GenericDlog::DLogTestMessage(0, "Driver Pin Mode: %s",
                               drvModeNames[DIGITAL_DRV_MODE_HIGH]);

	// Parse data from pattern file:
	Parse(patFile2.c_str(), direction);

	// Pattern sequencer setup:
	if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

	// Load pattern data into the memory:
	if (!Load(iPins, patFile2.c_str(), verbose)) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

  // Set Driver mode to HIGH.
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  // Start pattern execution.
  if (!Start(iPins, "mySeq2", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify pattern counters and data:
  status &= VerifyCountAndData(iPins, direction, true, DCV::FailCapture);
  Unload(iPins);

  //--------------------------------------------
  // Test Pin Mode: LOW
  //--------------------------------------------
  testType = SEQ_PIN_MODE_LOW_TEST;
  GenericDlog::DLogTestMessage(0, "Driver Pin Mode: %s",
                               drvModeNames[DIGITAL_DRV_MODE_LOW]);

	// Parse data from pattern file:
	Parse(patFile3.c_str(), direction);

	// Pattern sequencer setup:
	if (!SeqSetup(iPins, false, testVectCnt, DCV::DataCapture, verbose)) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

	// Load pattern data into the memory:
	if (!Load(iPins, patFile3.c_str(), verbose)) {
		return DCVAPI::DIAGSTATUS_FAIL;
	}

  // Set Driver mode to LOW.
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

  // Start pattern execution.
  if (!Start(iPins, "mySeq3", 1.0, false, true, verbose)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // Verify pattern counters and data:
  status &= VerifyCountAndData(iPins, direction, true, DCV::FailCapture);
  Unload(iPins);

  //--------------------------------------------
  // Test Pin Mode: OFF
  //--------------------------------------------
	// Test driver OFF mode with two pattern bursts, in conjunction with
	// DIGITAL_LD_MODE_VTT. The comparators will be used to
	// verify that the drivers are at or above VTT, regardless of drive data
	// in the pattern.  Vtt should be programmed to the midpoint between Vil
	// and Vih.  Comparator levels (Voh) should be set to Vtt - 0.3V (when
	// pattern data is compare high), or Vtt + 0.3V (when pattern data is
	// compare low).

	for (int subtest=0; subtest<3; subtest++) {
		double const Vtt = 1.5;
		double Voh;
		std::string sequenceName;
		std::string patFile;
		DIGITAL_DRV_MODE  driveMode;
		DIGITAL_CMP_MODE  cmpMode;
		DIGITAL_LOAD_MODE loadMode;
		switch (subtest) {
		case 0:  // Driver Off, pattern compare high
      testType = SEQ_PIN_MODE_OFF_CMP_HIGH_TEST;
			Voh = Vtt - 0.5;
			patFile   = patFile4;
			sequenceName = "mySeq4";
			driveMode = DIGITAL_DRV_MODE_OFF;
			cmpMode   = DIGITAL_CMP_MODE_PATTERN;
			loadMode  = DIGITAL_LD_MODE_VTT;
			break;
		case 1:  // Driver Off, pattern compare low
      testType = SEQ_PIN_MODE_OFF_CMP_LOW_TEST;
			Voh = Vtt + 0.5;
			patFile   = patFile5;
			sequenceName = "mySeq5";
			driveMode = DIGITAL_DRV_MODE_OFF;
			cmpMode   = DIGITAL_CMP_MODE_PATTERN;
			loadMode  = DIGITAL_LD_MODE_VTT;
			break;
		case 2:  // Driver On, Comparator mask mode
      testType = SEQ_PIN_MODE_PAT_CMP_MASK_TEST;
			Voh = 1.5;
			patFile   = patFile6;
			sequenceName = "mySeq6";
			driveMode = DIGITAL_DRV_MODE_PATTERN;
			cmpMode   = DIGITAL_CMP_MODE_MASK;
			loadMode  = DIGITAL_LD_MODE_OFF;
			break;
		};

		// Parse pattern file, setup Sequencer, load pattern.
		Parse(patFile.c_str(), direction);
		if (!Load(iPins, patFile.c_str(), verbose)) {
			return DCVAPI::DIAGSTATUS_FAIL;
		}
		DIGITAL.SetDriveMode(pins, driveMode);
		DIGITAL.SetCompareMode(pins, cmpMode);
		DIGITAL.SetLoadMode(pins, loadMode);
		DIGITAL.SetVil(pins, 0.0);
		DIGITAL.SetVih(pins, 3.0);
		if (loadMode == DIGITAL_LD_MODE_VTT) {
			DIGITAL.SetVref(pins, Vtt);
		}
		DIGITAL.SetVoh(pins, Voh);
		GenericDlog::DLogTestMessage(0, "Driver Pin Mode: %s, Voh=%g, Vtt=%g",
			drvModeNames[driveMode], Voh, Vtt);
		GenericDlog::DLogTestMessage(0, "Comparator Pin Mode = %s, Load mode = %s",
			cmpModeNames[cmpMode], loadModeNames[loadMode]);

		// Start pattern execution.
		if (!Start(iPins, sequenceName.c_str(), 1.0, false, true, verbose)) {
			return DCVAPI::DIAGSTATUS_FAIL;
		}

    // Verify pattern counters and data:
    status &= VerifyCountAndData(iPins, direction, true, DCV::FailCapture);
		DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
		Unload(iPins);
	}

	Unload(iPins);

  DIGITAL.SetDriveMode  (pins, DIGITAL_DRV_MODE_PATTERN);
  DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
  DIGITAL.SetLoadMode   (pins, DIGITAL_LD_MODE_OFF     );
  DIGITAL.SetVil (pins, 0.0);
  DIGITAL.SetVih (pins, 3.0);
  DIGITAL.SetVoh (pins, 0.0);
  DIGITAL.SetVref(pins, 1.5);

	return (status) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}



