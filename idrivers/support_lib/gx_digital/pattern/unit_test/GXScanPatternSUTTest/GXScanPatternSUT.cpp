////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXScanPatternSUT.cpp
//
// Description:
//  Software unit test for testing GX pattern module
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>

#include "GX_PatternLV.h"

const char *SetupNames[] = {
        "MSDSetup1",
        "ScanVLSISetup",
};


//----------------------------------------------------------------------------
bool IsDebug() {
        static bool debug = !!::getenv("DIGITAL_DEBUG");
        return debug;
}

// ext defines file extension of the output file. The convention for a gold file name is <PatternSetup name>.ext.gold
bool gx_TestLoopupTablesGoldFile(const char *pPatSetup, const char *ext)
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

void gx_generateDebugDump(char *fileName, int setupNum, UTLDigitalSlice digSlice, unsigned int digital_typeid, GX_PatternLV* gxPatLV)
{
        FILE *fp = fopen(fileName, "w");

        gxPatLV->DumpOpc(digSlice, fp, 0);

        if ( fp != NULL ) {

                GX_RPTiUsage* pRPTiUsage = gxPatLV->GetRPTiLookupTablePointer();
                if ( pRPTiUsage != NULL ) {
                        pRPTiUsage->DebugDump(fp, 0);
                }


                GX_ResolvedSubrData * pSubrData = gxPatLV->GetSubrLookupTablePointer();
                if ( pSubrData != NULL ) {
                    pSubrData->DebugDump(fp, 0);
                }


                fclose(fp);
        }
}



void  TEST_PATTERN(const char* name, int numPatterns, int setupNum)
{    

    IMPORT_UT_CONTEXT();

    UTL::Pattern pat(name);    
    int patid = pat.GetIdentifier(); 
    UTLPatternSupport utlpat(patid); 
    const UTLDigitalSlice digSlice(0,1); 
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX"); 
    UTLPatternType patType(GX_PAT, digital_typeid, 1); 
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType); 
    
    GX_PatternLVManager *gxPatLVMgr = GX_PatternLVManager::Instance(); 
    GX_PatternLV* gxPatLV = gxPatLVMgr->GetPatternLV(utlpatlv); 
    CHECK(gxPatLV != NULL);
    CHECK(gxPatLV->GetPatternLVId() == (numPatterns+patid)); 
    
    char buff[1000]; 
    std::string ext = "debug_dump"; 
    std::string fileName =  SetupNames[setupNum]; 
    fileName += "."; 
    fileName.append(gxPatLV->GetName()); 
    sprintf(buff, "%s.%s", fileName.c_str(), ext.c_str()); 
    gx_generateDebugDump(buff, setupNum, digSlice, digital_typeid, gxPatLV); 
    CHECK(gx_TestLoopupTablesGoldFile(fileName.c_str(), ext.c_str())); 
} 


TEST(GX_ScanPatternLVTest)
{
        std::cout << "Executing GX_ScanPatternLVTest ......" << std::endl;

        int setupNum = 1;
        string patSetupName = SetupNames[setupNum];
        UTL::PatternSetup usetup(SetupNames[setupNum]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setupNum]);
        if ( patsetup != NULL ) {
                ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
        }

        int numPatterns = usetup.GetNumberOfPatterns();

        int numNegPat = 2;
        numPatterns -= numNegPat;

        {
                UTL::Pattern pat("ScanPat");
                int patid = pat.GetIdentifier();
                UTLPatternSupport utlpat(patid);
                const UTLDigitalSlice digSlice(0,1);
                unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
                UTLPatternType patType(GX_PAT, digital_typeid, 1);
                UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType);

                GX_PatternLV* gxPatLV = GX_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
                CHECK(gxPatLV != NULL);
                CHECK(gxPatLV->GetPatternLVId() == (numPatterns+patid));

                UTL::PinML rz_pins("RZPins");
                CHECK(rz_pins.Valid());
                usetup.SetActivePins(rz_pins);  // TODO. Now still no valid pins in pattern

                UTLPatternType utlPatType = gxPatLV->GetPatternType();
                int patTypeContent = utlPatType.GetPatternContent();
                CHECK_EQUAL(patTypeContent, GX_PAT);


                int patParId = gxPatLV->GetParPId();
                CHECK(patParId == -1);

                CHECK(gxPatLV->IsMspgPattern() == false);
                CHECK(gxPatLV->IsKapPattern() == false);

                int patSize = gxPatLV->GetPatternSize();
                CHECK_EQUAL(27720, patSize);

                CHECK_EQUAL(8, gxPatLV->GetSizeOfRPTiLookup()); // get number bytes of RPTiLookup table. Minimum size is 8 bytes representing no RPTi.

                std::string patName = gxPatLV->GetName();
                CHECK_EQUAL(patName.c_str(), "ScanPat");


                // check the  GetScanDatalogInfo method.
                unsigned int startAddr = (gxPatLV->GetParallelPhysicalAddress() / 64)* 8;

                int scanRegNum = 0;
                int scanVecBitNum = 0;
                bool scanVector = true;
                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+2, 9, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, false);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+20, 9, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, false);


                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+8, 0, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 1);
                CHECK_EQUAL(scanVecBitNum, 1);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+8, 99, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 1);
                CHECK_EQUAL(scanVecBitNum, 100);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+17, 100, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 2);
                CHECK_EQUAL(scanVecBitNum, 1);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+17, 102, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 2);
                CHECK_EQUAL(scanVecBitNum, 3);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+17, 119, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 2);
                CHECK_EQUAL(scanVecBitNum, 20);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+17, 163, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 2);
                CHECK_EQUAL(scanVecBitNum, 64);


                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+26, 164, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 3);
                CHECK_EQUAL(scanVecBitNum, 1);
                
                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+26, 199, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 3);
                CHECK_EQUAL(scanVecBitNum, 36);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+30, 9, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, false);


                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+18003, 9, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, false);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+18021, 9, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, false);


                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+18017, 68519, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 902);
                CHECK_EQUAL(scanVecBitNum, 20);
                
                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+18026, 68599, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, true);
                CHECK_EQUAL(scanRegNum, 903);
                CHECK_EQUAL(scanVecBitNum, 36);

                scanVector = gxPatLV->GetScanDatalogInfo(startAddr+18030, 9, scanRegNum, scanVecBitNum);
                CHECK_EQUAL(scanVector, false);

                char buff[256];
                std::string ext = "debug_dump";
                std::string fileName =  SetupNames[setupNum];
                fileName += ".";
                fileName.append(gxPatLV->GetName());
                sprintf(buff, "%s.%s", fileName.c_str(), ext.c_str());
                gx_generateDebugDump(buff, setupNum, digSlice, digital_typeid, gxPatLV);
                CHECK(gx_TestLoopupTablesGoldFile(fileName.c_str(), ext.c_str()));
                std::cout << std::endl;
        }

        TEST_PATTERN("BroadScanPat", numPatterns, setupNum);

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

bool CheckPatternCksum ()
{
    std::cout << "---------------------------------------------" << std::endl;
    std::cout << " Start of Pattern CKSUM test " << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    char buff[256];

    system( "rm -rf Patterns.cksum.txt");
    sprintf(buff, "cksum *.upf | sort > Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error generating cksum file: Patterns.cksum.txt" << std::endl;
        return false;
    }

    sprintf(buff, "diff -q Patterns.cksum.gold Patterns.cksum.txt");
    if (system(buff) != 0 ) {
        std::cout << "Error comparing cksum file: Patterns.cksum.txt with Patterns.cksum.gold" << std::endl;
        return false;
    }

    return true;
}

bool PreSetupPattern()
{
    // true -> force pattern compile.
    bool status = CompilePatterns("GXScanPatternTest.una", "GX", "-ipct", true, "CompileOutput.txt");
    if (status == true) {
        status = CheckPatternCksum();
    }

    EVM_PinModes::InitializeEnum();
    return status;
}

bool PostSetup(void)
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();

	SharedMemory::lock shmLock;			// not referenced
    EV_CURTP->SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    //UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("Site3", EV_LOADBOARD);
    if ( lb != NULL )
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    EVO_PatSetup::CheckAndBindPatterns(TRUE);

    for (int ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
        if (setup != NULL)
            setup -> ClearPatterns();           // causes PatternTranslate to happen
    }

    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("GXScanPatternTest.una", PreSetupPattern, PostSetup);
