////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      HSIPatternSUT.cpp
//
// Description:
//  Software unit test for testing HSI pattern module
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <fstream>
#include "HSI_PatternLV.h"
#include "HSI_BurstLoader.h"

const char *SetupNames[] = {
    "Setup1",
    "VPSA_MTD",
};



//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

// ext defines file extension of the output file. The convention for a gold file name is <PatternSetup name>.ext.gold
bool hsi_TestGoldFile(const char *pPatSetup, const char *ext)
{
    bool status = false;
    if ( (ext != NULL) ) {
        char buff[256];

        sprintf(buff, "%s.%s", pPatSetup, ext);
        status = true;
        sprintf(buff, "diff -q %s.%s.gold %s.%s", pPatSetup, ext, pPatSetup, ext);
        if (system(buff) != 0)
            status = false;
    }
    return status;
}

void hsi_generateDebugDump(char *fileName, int setupNum, UTLDigitalSlice digSlice, unsigned int digital_typeid, HSI_PatternLV* hsiPatLV)
{
    FILE *fp = fopen(fileName, "w");

    hsiPatLV->DebugDump(fp, 0);
    fclose(fp);
}


class PDPatLoadDebug {

public:
    PDPatLoadDebug() {}
    ~PDPatLoadDebug() {}
    void DumpSlotUsage(std::string msg);
    
private:

};

void PDPatLoadDebug::
DumpSlotUsage(std::string msg)
{
    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    std::cout << "Dump of HSIPatternAlllocator:: " << msg << std::endl;
    for(std::map<int, HSIPatObjectData>::iterator patInfoIter = PA->pidToPatInfo.begin(); patInfoIter != PA->pidToPatInfo.end(); patInfoIter++)   {
        HSIPatObjectData& patData  =  patInfoIter->second;
        UTLInstrPatVarSupport instrVar(patData.patLVId);
        UTL::StringS patName = instrVar.GetName();
        int subPatIndex = 0;
        for (std::vector<SlotUsage>::iterator subPatIter = patData.subPatUsage.begin(); subPatIter != patData.subPatUsage.end(); subPatIter++) {

            std::cout << "Pattern " << patName << "." << subPatIndex << " pid = " << patInfoIter->first  << std::endl;

            SlotUsage& subPatSlotUsage = *subPatIter;
            for (std::map<int, std::vector<int>>::iterator segIter = subPatSlotUsage.begin(); segIter != subPatSlotUsage.end(); segIter++) {
                // get all the patSlots used by this pattern and see if they are used by any other patterns
                int segId = segIter->first;
                std::cout << " SegId = " << segId << std::endl;
                std::vector<int>& patSlots = segIter->second;
                int pgid = 0;
                for (std::vector<int>::iterator pinIter = patSlots.begin(); pinIter != patSlots.end(); pinIter++){
                    std::cout << "    pgid[" << pgid << "] = " << *pinIter << std::endl;
                    pgid++;
                }
                std::cout << std::endl;
            }
        std::cout << std::endl;
        std::cout << std::endl;
        subPatIndex++;
        }
    }

    std::cout << std::endl;
    std::cout << std::endl;
}




void DumpSlotUsage(std::string msg, bool disp=false)

{
    if (disp == false) return;
    PDPatLoadDebug patDebug;
    patDebug.DumpSlotUsage(msg);

}



TEST (CheckPatternCompileErrors)

{
    std::cout << "Executing CheckPatternCompileErrors ......" << std::endl;

    bool status = true;

    cout << "---------------------------------------------" << endl;
    cout << " Start of Micro Instruction Compile Error Test " << endl;
    cout << "---------------------------------------------" << endl;
    char buff[256];
    
    sprintf(buff, "diff -q CompileOutput.txt.gold CompileOutput.txt");
    if (system(buff) != 0 )
	    status = false;
    CHECK( status == true);
    if ( status == true ) {
	    system( "rm -rf CompileOutput.txt");
    }
}




void  TEST_PATTERN(const char* pat_name, int expectedSize, const char* burst_name, int setupNum, int expNumSubPats=1)
{    

    IMPORT_UT_CONTEXT();

    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS(burst_name), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    UTL::Pattern pat(pat_name);
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,1);
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLPatternType patType(HSI_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType);

    HSI_PatternLV* hsiPatLV = HSI_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
    CHECK(hsiPatLV != NULL);


    UTLPatternType utlPatType = hsiPatLV->GetPatternType();
    int patTypeContent = utlPatType.GetPatternContent();
    CHECK_EQUAL(patTypeContent, HSI_PAT);


    CHECK(hsiPatLV->IsKapPattern() == false);

    int patSize = hsiPatLV->GetPatternSize();
    CHECK_EQUAL(patSize, expectedSize);

    int numSubPats = hsiPatLV->GetNumSubPats();
    CHECK_EQUAL(expNumSubPats, numSubPats);


    std::string patName = hsiPatLV->GetName();
    CHECK_EQUAL(patName.c_str(), pat_name);
    
    char buff[1000]; 
    std::string ext = "debug_dump"; 
    std::string fileName =  SetupNames[setupNum]; 
    fileName += "."; 
    fileName.append(hsiPatLV->GetName()); 
    sprintf(buff, "%s.%s", fileName.c_str(), ext.c_str()); 
    hsi_generateDebugDump(buff, setupNum, digSlice, digital_typeid, hsiPatLV); 
    CHECK(hsi_TestGoldFile(fileName.c_str(), ext.c_str())); 
} 


void  TEST_MTD_PATTERN(const char* pat_name,  int setupNum)
{    

    IMPORT_UT_CONTEXT();

    DIGITAL.SetTimeout(10);
    TMResultM resultsM;

    string patSetupName = SetupNames[setupNum];
    UTL::PatternSetup usetup(SetupNames[setupNum]);
    CHECK(usetup.Valid());

    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol(patSetupName.c_str(), EV_PAT_SETUP));
    CHECK(pat_setup != NULL);
    EV_Cpgid cpgid = pat_setup->GetCpgid();
    int namespaceId = (int)cpgid;
    int domainId0 = pat_setup->GetDomainId(0);
    int domainId1 = pat_setup->GetDomainId(1);



    resultsM = DIGITAL.TestPattern(StringS(pat_name), false, TM_PASS);

    UTL::Pattern pat(pat_name);
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);

    UTLDigitalSlice gxSlice(domainId0,1);
    UTLDigitalSlice hsiSlice(domainId1,1);

    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI");
    UTLPatternType patType(HSI_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport hsiInstrPatVar = utlpat.GetTranslatedPatternVar(hsiSlice, patType);

    HSI_PatternLV* hsiPatLV = HSI_PatternLVManager::Instance()->GetPatternLV(hsiInstrPatVar);
    CHECK(hsiPatLV != NULL);

} 

struct patSlotsUsed {
    int segId;
    int slotsused[8];
};



struct patSlotData {
    std::string  patName;
    int          numSubPats;
    int          numSegIds;
    patSlotsUsed slotsUsed[8][4];
};

patSlotData patAllocData[] = {
    { "SimplePatA", 7, 2, 
      {
          {
              {84, {4,   5,  6,  7,  8,  9, 10,  7 }},
              {94, {4,   5,  6,  7,  8,  9, 10,  7 }},
          },
          {
              {84, {11,  12,  13,  13,  13,  13, 13,  13 }},   // loopA 15
              {94, {11,  12,  13,  13,  13,  13, 13,  13 }},
          },
          {
              {84, {14,   15,  16,  17,  17,  17, 17,  17 }},
              {94, {14,   15,  16,  17,  17,  17, 17,  17 }},
          },
          {
              {84, {18,  18, 18,  19,  20,  21, 22,  19 }},   // loopA 140
              {94, {18,  18, 18,  19,  20,  21, 22,  19 }},
          },
          {
              {84, {23,  24,  25,  26,  27,  28, 29, 26 }},
              {94, {23,  24,  25,  26,  27,  28, 29, 26 }},
          },
          {
              {84, {30,  31, 32, 33, 34, 35, 36, 33 }},     // loopA 55
              {94, {30,  31, 32, 33, 34, 35, 36, 33 }},
          },
          {
              {84, {37,   38,  39,  40,  41,  42,  43, 40 }},
              {94, {37,   38,  39,  40,  41,  42,  43, 40 }},
          },
      }
    },
    { "SimplePatB", 1, 2, 
      {
          {
              {84, { 44,   45,  46,  47,  48,  49, 50, 51 }},
              {94, { 44,   45,  46,  47,  48,  49, 50, 51 }},
          }
      }
    },
    { "SimplePatB_AutoFill", 1, 2, 
      {
          {
              {84, { 44,   45,  46,  47,  48,  49, 50, 51 }},
              {94, { 44,   45,  46,  47,  48,  49, 50, 51 }},
          }
      }
    },
    { "SimplePatC", 3, 2, 
      {
          {
              {84, { 52,   52,  52,  52,  53,  54, 55,  56 }},
              {94, { 52,   52,  52,  52,  53,  54, 55,  56 }},
          },
          {
              {84, { 52,   52,  52,  52,  12,  12, 57,  13 }},
              {94, { 52,   52,  52,  52,  12,  12, 57,  13 }},
          },
          {
              {84, { 58,   59,  60,  61,  62,  63, 64,  65 }},
              {94, { 58,   59,  60,  61,  62,  63, 64,  65  }},
          }
      }
    }
};

patSlotData patAllocDataEdit1[] = {   // remove the first loop
    { "SimplePatA", 5, 2, 
      {
          {
              {84, {4,   5,  6,  7,  8,  9, 10,  7 }},
              {94, {4,   5,  6,  7,  8,  9, 10,  7 }},
          },
          {
              {84, {11,  11, 11,  12,  13,  14, 15,  12 }},     // loopA 140
              {94, {11,  11, 11,  12,  13,  14, 15,  12 }},
          },
          {
              {84, {16,  17,  18,  19,  20,  21, 22, 19 }},
              {94, {16,  17,  18,  19,  20,  21, 22, 19 }},
          },
          {
              {84, {23,  24, 25, 26, 27, 28, 29, 26 }},         // loopA 55
              {94, {23,  24, 25, 26, 27, 28, 29, 26 }},
          },
          {
              {84, {30,   31,  32,  33,  34,  35,  36, 33 }},
              {94, {30,   31,  32,  33,  34,  35,  36, 33 }},
          },
      }
    },
    { "SimplePatB", 1, 2, 
      {
          {
              {84, { 44,   45,  46,  47,  48,  49, 50, 51 }},
              {94, { 44,   45,  46,  47,  48,  49, 50, 51 }},
          }
      }
    },
    { "SimplePatC", 3, 2, 
      {
          {
              {84, { 52,   52,  52,  52,  53,  54, 55,  56 }},
              {94, { 52,   52,  52,  52,  53,  54, 55,  56 }},
          },
          {
              {84, { 52,   52,  52,  52,  12,  12, 57,  13 }},
              {94, { 52,   52,  52,  52,  12,  12, 57,  13 }},
          },
          {
              {84, { 58,   59,  60,  61,  62,  63, 64,  65 }},
              {94, { 58,   59,  60,  61,  62,  63, 64,  65  }},
          }
      }
    }
};

patSlotData patAllocDataEdit2[] = {   // remove the first 2 loops
    { "SimplePatA", 3, 2, 
      {
          {
              {84, {4,   5,  6,  7,  8,  9, 10,  7 }},
              {94, {4,   5,  6,  7,  8,  9, 10,  7 }},
          },
          {
              {84, {11,  12, 13,  14,  15,  16, 17,  14 }},     // loopA 55
              {94, {11,  12, 13,  14,  15,  16, 17,  14 }},
          },
          {
              {84, {18,  19,  20,  21,  22,  23, 24, 21 }},
              {94, {18,  19,  20,  21,  22,  23, 24, 21 }},
          },
      }
    },
    { "SimplePatB", 1, 2, 
      {
          {
              {84, { 44,   30,  46,  47,  48,  49, 50, 51 }},
              {94, { 44,   30,  46,  47,  48,  49, 50, 51 }},
          }
      }
    },
    { "SimplePatC", 3, 2, 
      {
          {
              {84, { 52,   52,  52,  52,  53,  54, 55,  56 }},
              {94, { 52,   52,  52,  52,  53,  54, 55,  56 }},
          },
          {
              {84, { 52,   52,  52,  52,  12,  12, 57,  13 }},
              {94, { 52,   52,  52,  52,  12,  12, 57,  13 }},
          },
          {
              {84, { 58,   59,  60,  61,  62,  63, 64,  65 }},
              {94, { 58,   59,  60,  61,  62,  63, 64,  65  }},
          }
      }
    }
};

patSlotData patAllocDataEdit3[] = {   // edit Alias SimplePatB
    { "SimplePatA", 3, 2, 
      {
          {
              {84, {4,   5,  6,  7,  8,  9, 10,  7 }},
              {94, {4,   5,  6,  7,  8,  9, 10,  7 }},
          },
          {
              {84, {11,  12, 13,  14,  15,  16, 17,  14 }},     // loopA 55
              {94, {11,  12, 13,  14,  15,  16, 17,  14 }},
          },
          {
              {84, {18,  19,  20,  21,  22,  23, 24, 21 }},
              {94, {18,  19,  20,  21,  22,  23, 24, 21 }},
          },
      }
    },
    { "SimplePatB", 1, 2, 
      {
          {
              {84, { 44,   25,  46,  47,  48,  49, 50, 51 }},
              {94, { 44,   25,  46,  47,  48,  49, 50, 51 }},
          }
      }
    },
    { "SimplePatC", 3, 2, 
      {
          {
              {84, { 52,   52,  52,  52,  53,  54, 55,  56 }},
              {94, { 52,   52,  52,  52,  53,  54, 55,  56 }},
          },
          {
              {84, { 52,   52,  52,  52,  12,  12, 57,  13 }},
              {94, { 52,   52,  52,  52,  12,  12, 57,  13 }},
          },
          {
              {84, { 58,   59,  60,  61,  62,  63, 64,  65 }},
              {94, { 58,   59,  60,  61,  62,  63, 64,  65  }},
          }
      }
    }
};

patSlotData patAllocDataEdit4[] = {   // edit micro SimplePatB
    { "SimplePatA", 3, 2, 
      {
          {
              {84, {4,   5,  6,  7,  8,  9, 10,  7 }},
              {94, {4,   5,  6,  7,  8,  9, 10,  7 }},
          },
          {
              {84, {11,  12, 13,  14,  15,  16, 17,  14 }},     // loopA 55
              {94, {11,  12, 13,  14,  15,  16, 17,  14 }},
          },
          {
              {84, {18,  19,  20,  21,  22,  23, 24, 21 }},
              {94, {18,  19,  20,  21,  22,  23, 24, 21 }},
          },
      }
    },
    { "SimplePatB", 1, 2, 
      {
          {
              {84, { 25, 26, 27, 28, 29, 30, 31, 32 }},
              {94, { 25, 26, 27, 28, 29, 30, 31, 32 }},
          }
      }
    },
    { "SimplePatC", 3, 2, 
      {
          {
              {84, { 52,   53,  54,  55,  56,  57, 58,  59 }},
              {94, { 52,   53,  54,  55,  56,  57, 58,  59 }},
          }
      }
    }
};


patSlotData patAllocDataEdit5[] = {   // edit add loop to SimplePatB
    { "SimplePatA", 3, 2, 
      {
          {
              {84, {4,   5,  6,  7,  8,  9, 10,  7 }},
              {94, {4,   5,  6,  7,  8,  9, 10,  7 }},
          },
          {
              {84, {11,  12, 13,  14,  15,  16, 17,  14 }},     // loopA 55
              {94, {11,  12, 13,  14,  15,  16, 17,  14 }},
          },
          {
              {84, {18,  19,  20,  21,  22,  23, 24, 21 }},
              {94, {18,  19,  20,  21,  22,  23, 24, 21 }},
          },
      }
    },
    { "SimplePatB", 3, 2, 
      {
          {
              {84, { 25, 26, 27, 28, 29, 30, 31, 32 }},
              {94, { 25, 26, 27, 28, 29, 30, 31, 32 }},
          },
          {
              {84, { 33, 33, 33, 33, 33, 33, 33, 33 }},
              {94, { 33, 33, 33, 33, 33, 33, 33, 33 }},
          },
          {
              {84, { 34, 35, 36, 37, 38, 39, 40, 41 }},
              {94, { 34, 35, 36, 37, 38, 39, 40, 41 }},
          },
      }
    },
    { "SimplePatC", 3, 2, 
      {
          {
              {84, { 52,   52,  52,  52,  53,  54, 55,  56 }},
              {94, { 52,   52,  52,  52,  53,  54, 55,  56 }},
          },
          {
              {84, { 52,   52,  52,  52,  12,  12, 57,  13 }},
              {94, { 52,   52,  52,  52,  12,  12, 57,  13 }},
          },
          {
              {84, { 58,   59,  60,  61,  62,  63, 64,  65 }},
              {94, { 58,   59,  60,  61,  62,  63, 64,  65  }},
          }
      }
    }
};

patSlotData patAllocData_DR32[] = {
    { "SimplePatA_DR32", 1, 2, 
      { 
          {
              {84, {66,  67,  68,  69,  70,  71,  72,  69 }},
              {94, {66,  67,  68,  69,  70,  71,  72,  69 }}
          },
        }
    },
    { "SimplePatB_DR32", 1, 2, 
      {
          {
              {84, { 73,   74,  75,  76,  77, 78,  79,  80 }},
              {94, { 73,   74,  75,  76,  77, 78,  79,  80 }},
          }
      }
    },
};


patSlotData patAllocData_DR64[] = {
    { "SimplePatA_DR64", 1, 2, 
      {
          {
              {84, {81,  82,  83,  84,  85, 86, 87, 84 }},
              {94, {81,  82,  83,  84,  85, 86, 87, 84 }},
          }
      }
    },
    { "SimplePatB_DR64", 1, 2, 
      {
          {
              {84, { 88, 89, 90, 91, 92, 93, 94, 95 }},
              {94, { 88, 89, 90, 91, 92, 93, 94, 95 }},
          }
      }
    },
};


patSlotData patAllocData_DR3[] = {
    { "SimplePatA_DR3", 1, 2, 
      {
          {
              {84, {96, 97, 98, 99, 100, 101, 102, 99 }},
              {94, {96, 97, 98, 99, 100, 101, 102, 99 }},
          }
      }
    },
    { "SimplePatB_DR3", 1, 2, 
      {
          {
              {84, { 103, 104, 105, 106, 107, 108, 109, 110 }},
              {94, { 103, 104, 105, 106, 107, 108, 109, 110 }},
          }
      }
    },
};

patSlotData patAllocData_MTD[] = {
    { "VPatA_MTD", 1, 2, 
      {
          {
              {84, {111, 112,  113, 114,  115, 116, 117, 114 }},
              {94, {111, 112,  113, 114,  115, 116, 117, 114 }},
          }
      }
    },
};

patSlotData patAllocDataD[] = {
    { "SimplePatD", 1, 2, 
      {
          {
              {84, {113,  114,  115,  116,  117,  118, 119,  120 }},
              {94, {112,  113,  114,  115,  116,  117, 118,  119 }},
          }
      }
    },
};

patSlotData patAllocDataE[] = {
    { "SimplePatE", 1, 2, 

      {

          {
              {84, {118,  119,  120,  121,  122,  123, 124,  125 }},
              {94, {118,  119,  120,  121,  122,  123, 124,  125 }},
          }
      }
    },
};


bool CheckSlotAllocation(int numPats, patSlotData* expectedAllocations, int dataRatio, int domainId=0)
{
    IMPORT_UT_CONTEXT();
    UTLDigitalSlice digSlice(domainId, dataRatio);

    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    CHECK(PA != NULL);
    if (PA == NULL) return false;

    bool slotsGood = true;
    for (int patIndex =0; patIndex< numPats; patIndex++) {
        std::string patName = expectedAllocations[patIndex].patName;
        HSI_PatternLV* patlv = HSI_PatternLV::GetPatternLV(patName, digSlice);
        CHECK(patlv != NULL);

        int pid = patlv->GetPID();
        HSIPatObjectData& patData = PA->GetPatternInfo(pid);
        int expected_segIds = expectedAllocations[patIndex].numSegIds;
        for (int subPatIndex = 0; subPatIndex < expectedAllocations[patIndex].numSubPats; subPatIndex++) {
            for (int segIndex = 0; segIndex < expected_segIds; segIndex++) {
                int segId = expectedAllocations[patIndex].slotsUsed[subPatIndex][segIndex].segId;
                CHECK(subPatIndex < patData.subPatUsage.size());
                SlotUsage subPatSlotUsage = patData.subPatUsage[subPatIndex];
                std::map<int, std::vector<int>> ::iterator slotIter = subPatSlotUsage.find(segId);
                if (slotIter != subPatSlotUsage.end()) {
                    std::vector<int>& slotsUsed = slotIter->second;
                    int pinIndex = 0;
                    for (std::vector<int>::iterator pinIter = slotsUsed.begin(); pinIter != slotsUsed.end(); pinIter++) {
                        int slot = *pinIter;
                        int expectedSlot = expectedAllocations[patIndex].slotsUsed[subPatIndex][segIndex].slotsused[pinIndex];
                        if (slot != expectedSlot) {
                            slotsGood = false;
                            CHECK(slotsGood == true);
                            std::cout << "error, patternName = " << patName << ", segId = " << segId << ", pinIndex = " << pinIndex << "expectedSlot = " << expectedSlot << " actualSlot = " << slot << std::endl;
                        }
                        pinIndex++;
                    }
                }
                else
                    slotsGood = false;
            }
        }
    }
    return slotsGood;
}


namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup, int instance)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << "_" << instance << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};


TEST(HSI_PatternLVTest)
{
    std::cout << "Executing HSI_PatternLVTest ......" << std::endl;

    // set category to 400Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);


    int setupNum = 0;
    string patSetupName = SetupNames[setupNum];
    UTL::PatternSetup usetup(SetupNames[setupNum]);
    CHECK(usetup.Valid());


    EVO_PatSetup *pat_setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("Setup1", EV_PAT_SETUP));
    CHECK(pat_setup != NULL);
    EV_Cpgid cpgid = pat_setup->GetCpgid();
    int namespaceId = (int)cpgid;


    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "Setup1");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("SimplePatA"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurstA"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurst2"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurst3"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurst4"), false, TM_PASS);
    CHECK(resultsM == TM_FAIL);

    resultsM = DIGITAL.TestPattern(StringS("SimplePatB_AutoFill"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    /*
    
    // Auto fill pattern before user KAP pattern, not allowed
    UTL::Pattern kapPat(StringS("KapPat1"));
    DIGITAL.SetActiveKeepAlivePattern (kapPat);
    resultsM = DIGITAL.TestPattern(StringS("DIGBurst2_AutoFill"), false, TM_PASS);
    CHECK(resultsM == TM_FAIL);
    DIGITAL.ClearActiveKeepAlivePattern();
    
    */

    TEST_PATTERN("SimplePatA", 478720, "SimplePatA",  setupNum,7);

    bool slotGood =  CheckSlotAllocation(3, patAllocData, 1);
    CHECK (slotGood == true);

    DumpSlotUsage("VerifyPatSlotMapping after Running Burst3");

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);

    CheckReport("Setup1", 0);


    ev_RunTime.Zap();

}

 
TEST(HSI_InvalidPinTypesTest)
{
    std::cout << "Executing HSI_InvalidPinTypesTest ......" << std::endl;

    // set category to 400Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);


    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "SetupInvalidPins");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("InvalidPinTypes"), false, TM_PASS);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    ev_RunTime.Zap();

}


TEST(HSI_DR32_PatternsTest)
{
    std::cout << "Executing HSI_DR32_PatternsTest ......" << std::endl;

    // set category to 200Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(1);

    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "Setup1_DR32");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("SimplePatA_DR32"), false, TM_PASS);
    resultsM = DIGITAL.TestPattern(StringS("SimplePatB_DR32"), false, TM_PASS);

    bool slotGood =  CheckSlotAllocation(2, patAllocData_DR32, 32);
    CHECK (slotGood == true);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    CheckReport("Setup1_DR32", 0);

    ev_RunTime.Zap();

}


TEST(HSI_DR64_PatternsTest)
{
    std::cout << "Executing HSI_DR64_PatternsTest ......" << std::endl;

    // set category to 200Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(1);


    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "Setup1_DR64");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("SimplePatA_DR64"), false, TM_PASS);
    resultsM = DIGITAL.TestPattern(StringS("SimplePatB_DR64"), false, TM_PASS);

    bool slotGood =  CheckSlotAllocation(2, patAllocData_DR64, 64);
    CHECK (slotGood == true);

    CheckReport("Setup1_DR64", 0);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    ev_RunTime.Zap();

}


TEST(HSI_DR3_PatternsTest)
{
    std::cout << "Executing HSI_DR3_PatternsTest ......" << std::endl;

    // set category to 200Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(1);

    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "Setup1_DR3");
    CHECK(utso.Valid());


    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    resultsM = DIGITAL.TestPattern(StringS("SimplePatA_DR3"), false, TM_PASS);
    resultsM = DIGITAL.TestPattern(StringS("SimplePatB_DR3"), false, TM_PASS);

    bool slotGood =  CheckSlotAllocation(2, patAllocData_DR3, 3);
    CHECK (slotGood == true);

    CheckReport("Setup1_DR3", 0);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    ev_RunTime.Zap();

}


TEST(HSI_MTD_PatternLVTest)
{
    std::cout << "Executing HSI_MTD_PatternLVTest ......" << std::endl;

    int setupNum = 1;
    string patSetupName = SetupNames[setupNum];

    // set category to 200Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);

    UnitTestSetupObjects utso("TestGroup_1__0", "Mask1", "diag_levels", patSetupName.c_str());
    CHECK(utso.Valid());

    PinML inPins("InPins");
    PinML outPins("OutPins");

    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);


    TEST_MTD_PATTERN("VPatA_MTD", setupNum);

    bool slotGood =  CheckSlotAllocation(1, patAllocData_MTD, 1, 3);
    CHECK (slotGood == true);

    CheckReport(patSetupName.c_str(), 0);


    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    DumpSlotUsage("VerifyPatSlotMapping after MTD PatternLV Test");
}


void InitializeS2dData(UnsignedS2D& data, utl_IPinML pins, int numWords, int dsIndex)
{
    utl_IPinMLIter piter;
    for(piter = pins.Begin(NO_SITES); !piter.End(); ++piter) {
        int pinIndex = piter->GetPinIndex();
        unsigned int startValue = (dsIndex << 28) | (pinIndex << 24) | dsIndex;
        for (int index = 0; index < numWords; index++) data[pinIndex][index] = startValue + (index&0xFFFFF);
    }
}


void ExecuteSerdesPattern (PinML txpins)
{

    UnitTestSetupObjects utso("TestGroup_1__0", "Mask1", "diag_levels", "PatSetupSerdes");


    SERDES.Connect(txpins, SERDES_DCL_TO_DUT);

    
    SERDES.SetVswing(txpins, 0.6);
    SERDES.SetVcom        (txpins, 0.0);
    SERDES.SetCommonMode  (txpins, SERDES_COM_MODE_OFF);
    SERDES.SetDriveMode   (txpins, SERDES_DRV_MODE_PAT);
    SERDES.SetJitterMode  (txpins, SERDES_JT_MODE_OFF);
    int numSites = ActiveSites.GetNumSites();

    StringS1D TxSymbolInstr(0);
    DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
    FloatS TotalTime = 0;  
    FloatS TotalEndSeqTime = 0;
    uint64_t totalBits = 1024;

    int expSymCount = 4224; // Must match compare count value.

    int numWords =128;

    int numPins = txpins.GetNumPins();
    UnsignedS2D TxSymbolData1(numPins, numWords, 10);
    UnsignedS2D TxSymbolData2(numPins, numWords, 20);
    UnsignedS2D TxSymbolData3(numPins, numWords, 30);
    UnsignedS2D TxSymbolData4(numPins, numWords, 40);
    UnsignedS2D TxSymbolData5(numPins, numWords, 50);
    utl_IPinML pins = UTL_GetInternalPinML(txpins);

    int numDataSets = 5;
    for (int dsIndex = 1; dsIndex <= numDataSets; dsIndex++) {
        switch (dsIndex) {
        case 1: InitializeS2dData(TxSymbolData1, pins, numWords, dsIndex); break;
        case 2: InitializeS2dData(TxSymbolData2, pins, numWords, dsIndex); break;
        case 3: InitializeS2dData(TxSymbolData3, pins, numWords, dsIndex); break;
        case 4: InitializeS2dData(TxSymbolData4, pins, numWords, dsIndex); break;
        case 5: InitializeS2dData(TxSymbolData5, pins, numWords, dsIndex); break;
        }
    }

    SERDES.DefineDataset("dataSet1", txpins, TxStruct, TxSymbolData1, TxSymbolInstr);
    SERDES.DefineDataset("dataSet2", txpins, TxStruct, TxSymbolData2, TxSymbolInstr);
    SERDES.DefineDataset("dataSet3", txpins, TxStruct, TxSymbolData3, TxSymbolInstr);
    SERDES.DefineDataset("dataSet4", txpins, TxStruct, TxSymbolData4, TxSymbolInstr);
    SERDES.DefineDataset("dataSet5", txpins, TxStruct, TxSymbolData5, TxSymbolInstr);
    
    SERDES.DefineSequence("testSerdesSeq", txpins, SERDES_DISPARITY_NONE, 32); 
    SERDES.AddDataset("testSerdesSeq", "dataSet1"); 
    SERDES.AddDataset("testSerdesSeq", "dataSet2"); 
    SERDES.AddDataset("testSerdesSeq", "dataSet3"); 
    SERDES.AddDataset("testSerdesSeq", "dataSet4"); 
    SERDES.AddDataset("testSerdesSeq", "dataSet5"); 
    SERDES.EndSequence("testSerdesSeq");

    SERDES.Select("testSerdesSeq");
    SERDES.Prepare();
    SERDES.Start("testSerdesSeq", false);
    
    SERDES.Stop("testSerdesSeq");

    CheckReport("PatSetupSerdes", 0);

    
    if (RunTime.BreakpointActive("AfterTest"))
        RunTime.Breakpoint("AfterTest", StringS("ExecuteeSerdesPattern AfterTest\n"));
    
    SERDES.Disconnect(txpins, SERDES_DCL_TO_DUT);

}

TEST(HSI_SerdesSequenceTest)
{
    std::cout << "Executing HSI_SerdesSequenceTest ......" << std::endl;
    PinML inPins("InPins");

    // run a serdes sequence with 5 datasets which will fill up 80 pattern slots
    ExecuteSerdesPattern(inPins);

    DumpSlotUsage("VerifyPatSlotMapping after Executing Serdes Patterns Clear");

}


TEST(HSI_TestFillPatMem)
{

    std::cout << "Executing HSI_TestFillPatMem ......" << std::endl;
    // set category to 400Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);


    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "Setup1");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    // Serdes filled up the slots, this pattern will not load
    resultsM = DIGITAL.TestPattern(StringS("SimplePatD"), false, TM_PASS);
    CHECK_EQUAL(TM_FAIL, resultsM);
    bool slotGood =  CheckSlotAllocation(1, patAllocDataD, 1);
    CHECK (slotGood == false);

    CheckReport("Setup1", 1);


    // Serdes filled up the slots, this pattern will not load
    resultsM = DIGITAL.TestPattern(StringS("SimplePatE"), false, TM_PASS);
    CHECK_EQUAL(TM_FAIL, resultsM);


    CheckReport("Setup1", 2);

    // test SERDES.DeleteAllSequences, Serdes.DeleteAllWaveforms
    SERDES.DeleteAllSequences();
    SERDES.DeleteAllWaveforms();

    DumpSlotUsage("After deleting Serdes sequences");
 
    // Reeload the SimplePatE pattern, it should load now
    resultsM = DIGITAL.TestPattern(StringS("SimplePatE"), false, TM_PASS);
    slotGood =  CheckSlotAllocation(1, patAllocDataE, 1);
    CHECK (slotGood == true);


    CheckReport("Setup1", 3);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    ev_RunTime.Zap();
}



struct PatternLoadInfoStruct {
    char PatName[256];
    char BurstName[256];
    bool ExpectedResult;
};


enum EditOp {
    EditInsertVec,
    EditDeleteVec,
    EditVector,
    EditDeleteLabels,
    EditAddLabel,
    EditSavePattern,
    EditRemapPattern,
    EditSetKapPattern,
    EditResetKapPattern,
    EditNone,
};


struct PatEditOperation {
    EditOp     Operation;
    int          vecOffset;
    int          numVecs;
    const char*  vectorAliases;
    const char*   microInstr;
    const char*  wftRef;
    bool         Translate;
    bool         expectPass;
    int          numAllocCheckPats;
    patSlotData* expectedAllocations;
};

struct PatEditStruct {
    PatternLoadInfoStruct patData;
    int                   numEdits;
    PatEditOperation      PatOperation[60];
};

int numIncPatterns = 2;
PatEditStruct patModData[] = {
    { { "SimplePatA" , "DIGBurstA", true}, 13,
      {
          { EditVector, 17, 1, NULL, "nop", NULL, false, true, 0, NULL },               // remove the first loopA
          { EditVector, 20, 1, NULL, "nop", NULL, true, true, 3, patAllocDataEdit1 },   // remove the first EndLoopA
          { EditVector, 24, 1, NULL, "nop", NULL, false, true, 0, NULL },                 // remove the 2nd loopA
          { EditVector, 29, 1, NULL, "nop", NULL, true, true, 3, patAllocDataEdit2 },   // remove the 2nd EndLoopA


          { EditVector, 2, 1, "01100000", NULL, NULL, true, true, 3, patAllocDataEdit2 },   // modify Aliases on 1 vector
          { EditNone, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL },     // do not change anything, just execute the pattern
          { EditSetKapPattern, 0, 0, "KapPat1", NULL, NULL, true, true, 3, patAllocDataEdit2  },      // set acitve KAP pattern
          { EditNone, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL },     // do not change anything, just execute the pattern
          { EditVector, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL  },  // modify Aliases on 1 vector
          { EditVector, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL  },  // modify Aliases on 1 vector
          { EditResetKapPattern, 0, 0, "", NULL, NULL, true, true, 0, NULL },           // reset acitve KAP pattern
          { EditNone, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL },     // do not change anything, just execute the pattern
          { EditVector, 5, 1, NULL, "rpt 2049", NULL, true, true, 3, patAllocDataEdit2   },                                                                                                                        // modify micro-instruction  on 1 vector
      },
    },
    { { "SimplePatB" , "DIGBurst3", true}, 12,
      {
          { EditVector, 2, 1, "01100000", NULL, NULL, true, true, 3, patAllocDataEdit3  },   // modify Aliases on 1 vector
          { EditNone, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL },     // do not change anything, just execute the pattern
          { EditSetKapPattern, 0, 0, "KapPat1", NULL, NULL, true, true, 0, NULL },      // set acitve KAP pattern
          { EditNone, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL },     // do not change anything, just execute the pattern
          { EditVector, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL  },  // modify Aliases on 1 vector
          { EditVector, 2, 1, "01100000", NULL, NULL, true, true, 0, NULL  },  // modify Aliases on 1 vector
          { EditResetKapPattern, 0, 0, "", NULL, NULL, true, true, 0, NULL },           // reset acitve KAP pattern
          { EditVector, 5, 1, NULL, "rpt 2049", NULL, true, true, 3, patAllocDataEdit4 },                                                                                                                        // modify micro-instruction  on 1 vector
          { EditInsertVec, 15, 1024, "00000000", NULL, "T2",true, true, 3, patAllocDataEdit4  },
          { EditVector, 512, 1, NULL, "LoopA 100", NULL, false, true, 0, NULL },                                                                                                                            // modify WFTref on 1 vector
          { EditVector, 1023, 1, NULL, "EndLoopA",  NULL, true, true, 3, patAllocDataEdit5  },                                                                                                                            // modify WFTref on 1 vector
          { EditDeleteVec, 512, 512, NULL, NULL, NULL, true, true, 3, patAllocDataEdit4 },
      },
    },
};




void TestPatternLoad(const char* testName, const char* testGroupName, const char* patSetupName, int numPatterns, PatEditStruct* patModData)

{
    IMPORT_UT_CONTEXT();


    cout << "====================================================================================="  << endl;
    cout <<  "Start of " << testName << " PatternLoad tests" << endl;
    cout << "====================================================================================="  << endl << endl;


    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    // set category to 400Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);


    UnitTestSetupObjects setupObjects(testGroupName, "Mask1", "diag_levels", patSetupName);

    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

        for (int patIndex = 0; patIndex < numPatterns; patIndex++) {
    	    const char* PatName = patModData[patIndex].patData.PatName;
    	    const char* burstName = patModData[patIndex].patData.BurstName;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;

	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;
		switch (patModData[patIndex].PatOperation[editIndex].Operation) {
		case EditVector: 
		    {
			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Aliases " << endl;
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }
			    if (patModData[patIndex].PatOperation[editIndex].microInstr  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Micro = " << patModData[patIndex].PatOperation[editIndex].microInstr << endl;
				bstatus = generic_patlv->SetMicroInstruction(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].microInstr));
				CHECK(bstatus==true);

			    }
			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit WFTRef = " << patModData[patIndex].PatOperation[editIndex].wftRef << endl;
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }
			}
		    }
		    break;
		case EditInsertVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", InsertVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			bstatus = generic_patlv->InsertVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);

			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }

			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }

			}
		    }
		    break;
		case EditDeleteVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			int istatus =  generic_patlv->DeleteVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);
			CHECK(istatus==0);
		    }
		    break;


		case EditDeleteLabels: 
		    {
			cout << "  Modify " << PatName << " Delete label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label;
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

		case EditAddLabel: 
		    {
			cout << "  Modify " << PatName << " Add label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label(patModData[patIndex].PatOperation[editIndex].vectorAliases);
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

                case EditSetKapPattern:
                    {
                        std::string  kapPatName (patModData[patIndex].PatOperation[editIndex].vectorAliases);
                        UTL::Pattern kapPat(StringS(kapPatName.c_str()));
                        DIGITAL.SetActiveKeepAlivePattern (kapPat);

                    }
                    break;

                case EditResetKapPattern:
                    {
                        DIGITAL.ClearActiveKeepAlivePattern();
                    }
                    break;

		}
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;


		if (patModData[patIndex].PatOperation[editIndex].Operation == EditNone)
		    cout << "  Test PatternName = " << PatName << endl;
		resultM = DIGITAL.TestPattern(StringS(burstName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
                if (patModData[patIndex].PatOperation[editIndex].numAllocCheckPats > 0) {
                    bool slotGood =  CheckSlotAllocation(1, patModData[patIndex].PatOperation[editIndex].expectedAllocations, 1);
                    CHECK (slotGood == true);
                }


		if (RunTime.BreakpointActive("AfterBurst"))
		    RunTime.Breakpoint("AfterBurst", StringS("Incremental Edit\n"));
	    }
	}
    }

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);
}

// ***************************************************************************** 
// evX1 Unidirectional Format Tests



TEST(ModifyAPIs)
{
    std::cout << "Executing ModifyAPI test......" << std::endl;

    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "Setup1");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    PinML outPins("OutPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Connect(outPins, DIGITAL_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    // Serdes filled up the slots, this pattern will not load
    resultsM = DIGITAL.TestPattern(StringS("SimplePatA"), false, TM_PASS);

    DIGITAL.ModifyRepeatCounter("SimplePatA.rptLabel", 10);
    DIGITAL.ModifyLoopCounter("SimplePatA.loopLabel",40);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(outPins, DIGITAL_DCL_TO_DUT);

    ev_RunTime.Zap();
}



TEST(X1Pats)
{
    
    TestPatternLoad("SimplePatA Test","TestGroup_0__0", "Setup1", numIncPatterns, patModData);

}


TEST(HSIBurstLabelError)
{
    std::cout << "Executing HSIBurstLabelError ......" << std::endl;

    // set category to 400Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);

    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "SetupBurstErr");
    CHECK(utso.Valid());

}

TEST(HSIInvaldBurstTest)
{
    std::cout << "Executing HSIInvaldBurstTest ......" << std::endl;

    // set category to 400Mhz
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "time_specs", EV_SPEC));
    spec->SetActiveCategory(0);

    UnitTestSetupObjects utso("TestGroup_0__0", "Mask1", "diag_levels", "SetupBurstErr");
    CHECK(utso.Valid());

    DIGITAL.SetTimeout(10);
    PinML inPins("InPins");
    SERDES.Connect(inPins, SERDES_DCL_TO_DUT);
    SERDES.SetVihVil(inPins, 0, 3);

    TMResultM resultsM;

    
    // Auto fill pattern before user KAP pattern, not allowed
    UTL::Pattern kapPat(StringS("KapPat2n"));
    DIGITAL.SetActiveKeepAlivePattern (kapPat);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurstValidStartEnd"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurst2_AutoFill2"), false, TM_PASS);
    CHECK(resultsM == TM_FAIL);
    DIGITAL.ClearActiveKeepAlivePattern();
    

    resultsM = DIGITAL.TestPattern(StringS("SimplePatB2_AutoFill"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurst2_AutoFill2"), false, TM_PASS);
    CHECK(resultsM == TM_PASS);

    resultsM = DIGITAL.TestPattern(StringS("DIGBurst3_AutoFillErr"), false, TM_PASS);
    CHECK(resultsM == TM_FAIL);

    SERDES.Disconnect(inPins, SERDES_DCL_TO_DUT);

    ev_RunTime.Zap();

}

