////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      DMDRevNumberSUT.cpp
//
// Description:
//  Software unit test for testing DMD pattern revision number updates
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include <UTL_ModelInterface.h>
//#include <dev/UTLDigitalSupport.h>
#include "DMD_PatternLV.h"


bool CheckPatternCksum (int number)
{
    std::cout << " Start of Pattern CKSUM test " << std::endl;
    char buff[256];

    char cmd[256];
    sprintf(cmd, "rm -rf Patterns.cksum.txt.%d", number);
    system(cmd);
    sprintf(buff, "cksum *.upf | sort > Patterns.cksum.txt.%d", number);
    if (system(buff) != 0 ) {
        std::cout << "Error generating cksum file: Patterns.cksum.txt." << number << std::endl;
        return false;
    }

    sprintf(buff, "diff -q Patterns.cksum.gold.%d Patterns.cksum.txt.%d", number, number);
    if (system(buff) != 0 ) {
        std::cout << "Error comparing cksum file: Patterns.cksum.txt." << number << " with Patterns.cksum.gold." << number << std::endl;
        return false;
    }

    return true;
}


TEST(DMDRevNumbersEqual)
{
        std::cout << "Executing DMDRevNumbersEqual Rev0 upf/release......" << std::endl;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
}


TEST(DMDRevReleaseNumberGreaterThanRelease1)
{

        std::cout << "Executing DMDRevNumberGreaterThanRelease1 ......" << std::endl;

        // compile patterns which have all have DMDRev 1
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 0", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(1);
            CHECK(status == true);
        }
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
}

TEST(DMDRevReleaseNumberGreaterThanRelease2)
{
        std::cout << "Executing DMDRevNumberGreaterThanRelease2 ......" << std::endl;

        // compile patterns which have all have DMDRev 0
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 1", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
}


TEST(DMDRevReleaseNumberGreaterThanRelease3)
{
        std::cout << "Executing DMDRevNumberGreaterThanRelease3 ......" << std::endl;

        // compile patterns  DMDRev rev 1, DMDRptIPat rev2,  DMDSubrPat rev1
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(2, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(1, sectRev);

}


TEST(DMDRevReleaseNumberGreaterThanRelease4)
{
        std::cout << "Executing DMDRevNumberGreaterThanRelease4 ......" << std::endl;

        // compile patterns  all pattern will be rev 3
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 3", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(3);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(1, sectRev);
        
}


TEST(DMDRevReleaseNumberGreaterThanRelease5)
{
        std::cout << "Executing DMDRevNumberGreaterThanRelease5 ......" << std::endl;

        // compile patterns  DMDRev rev 0, DMDRptIPat rev2,  DMDSubrPat rev0
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 4", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(4);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(2, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(1, sectRev);
        
}


TEST(DMDRevReleaseNumberGreaterThanRelease6)
{
        std::cout << "Executing DMDRevNumberGreaterThanRelease6 ......" << std::endl;
        // compile patterns  DMDPat rev 3, DMDRptIPat Rev 6, DMDSubPat rev 5
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(5, dmdRevNumber);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(2, sectRev);
        
}



TEST(DMDRevReleaseNumberLessThanRelease1)
{

        std::cout << "Executing DMDRevReleaseNumberLessThanRelease1 ......" << std::endl;

        // compile patterns which have all have DMDRev 0
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("DMDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev0 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, dmdRevNumber);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(0, sectRev);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
 }



TEST(DMDRevReleaseNumberLessThanRelease2)
{

        std::cout << "Executing DMDRevReleaseNumberLessThanRelease2 ......" << std::endl;

        // compile patterns DMDPat Rev 1,  DMDRptIPat Rev 2, DMDSubrPat Rev 1
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("DMDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(2, dmdRevNumber);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(1, sectRev);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
 
}





TEST(DMDRevReleaseNumberLessThanOrEqual)
{

        std::cout << "Executing DMDRevReleaseNumberLessThanOrEqual ......" << std::endl;

        // compile patterns DMDPat Rev 3,  DMDRptIPat Rev 6, DMDSubrPat Rev 5
        bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 5
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("DMDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev3/Rev5/Rev6 upf with Rev 6 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("DMDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        DMD_PatternLV* dmdPatLV = DMD_PatternLV::GetPatternLV(std::string("DMDPat"), digSlice);
        CHECK(dmdPatLV != NULL);
        int dmdRevNumber = dmdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(5, dmdRevNumber);
        int sectRev =  dmdPatLV->GetSectionRev(DMD_GLobalData);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = dmdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST (CheckPatternCompileErrors)

{
    std::cout << "Executing CheckPatternCompileErrors ......" << std::endl;

    bool status = true;

    cout << " Start of Compile Error Test " << endl;
    char buff[256];
    
    sprintf(buff, "diff -q CompileOutput.txt.gold CompileOutput.txt");
    if (system(buff) != 0 )
	    status = false;
    CHECK( status == true);
    if ( status == true ) {
	    system( "rm -rf CompileOutput.txt");
        }
}


bool PreSetupPattern()
{
    // true -> force pattern compile.
    bool status = CompilePatterns("DMDRevNumberTest.una", "DMD", "-ipct", true, "CompileOutput.txt");
    if (status == true) {
        status = CheckPatternCksum(0);
    }

    return status;
}

bool PostSetup(void)
{
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    UTL_GateModelDriverCalls(false);
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("DMDRevNumberTest.una", PreSetupPattern, PostSetup);






