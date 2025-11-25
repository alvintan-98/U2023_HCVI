////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      GXRevNumberSUT.cpp
//
// Description:
//  Software unit test for testing GX pattern revision number updates
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include <UTL_ModelInterface.h>
//#include <dev/UTLDigitalSupport.h>
#include <UnisonDriver.h>
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"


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


TEST(XSRevNumbersEqual)
{
        std::cout << "Executing XSRevNumbersEqual Rev0 upf/release......" << std::endl;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(XSRevReleaseNumberGreaterThanRelease1)
{

        std::cout << "Executing XSRevNumberGreaterThanRelease1 ......" << std::endl;

        // compile patterns which have all have XSRev 1
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 0", true, "CompileOutput.txt");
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
        
        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}

TEST(XSRevReleaseNumberGreaterThanRelease2)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease2 ......" << std::endl;

        // compile patterns which have all have XSRev 0
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 1", true, "CompileOutput.txt");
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

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(XSRevReleaseNumberGreaterThanRelease3)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease3 ......" << std::endl;

        // compile patterns  XSRev rev 1, XSCpmDpmPat rev2,  XSSubrPat rev1
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 2", true, "CompileOutput.txt");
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

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

}


TEST(XSRevReleaseNumberGreaterThanRelease4)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease4 ......" << std::endl;

        // compile patterns  all pattern will be rev 3
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 3", true, "CompileOutput.txt");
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

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

}


TEST(XSRevReleaseNumberGreaterThanRelease5)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease5 ......" << std::endl;

        // compile patterns  XSRev rev 0, XSCpmDpmPat rev2,  XSSubrPat rev0
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 4", true, "CompileOutput.txt");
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

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);

        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

}


TEST(XSRevReleaseNumberGreaterThanRelease6)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease6 ......" << std::endl;
        // compile patterns  XSDpmPat rev 3, XSCpmDpmPat Rev 6, XSSubPat rev 5
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 5", true, "CompileOutput.txt");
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

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(5, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);

}


TEST(XSRevReleaseNumberGreaterThanRelease7)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease7 ......" << std::endl;

        // compile patterns  XSDpmPat rev 4, XSCpmDpmPat Rev 6, XSSubPat rev 5
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 6", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(6);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(4, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(5, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV3->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);

}

TEST(XSRevReleaseNumberGreaterThanRelease8)
{
        std::cout << "Executing XSRevNumberGreaterThanRelease8 ......" << std::endl;

        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 7", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(7);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(8, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev = 0;
        sectRev =  xsPatLV->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        sectRev =  xsPatLV->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        sectRev =  xsPatLV->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(9, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV2Cpm->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(8, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        sectRev =  xsPatLV2Dpm->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);

        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(9, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV3->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV3->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(0, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);


        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(9, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV4->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(0, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

}



TEST(XSRevReleaseNumberLessThanRelease1)
{

        std::cout << "Executing XSRevReleaseNumberLessThanRelease1 ......" << std::endl;

        // compile patterns which have all have XSRev 0
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSDpmPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmDpmPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat4 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmOnlyPat", EV_TI_PATTERN));
        CHECK(tipat4 != NULL);
        tipat4->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev0 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        int sectRev =  xsPatLV->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);


        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(0, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(0, sectRev);


}



TEST(XSRevReleaseNumberLessThanRelease2)
{

        std::cout << "Executing XSRevReleaseNumberLessThanRelease2 ......" << std::endl;

        // compile patterns XSDpmPat Rev 1,  XSCpmDpmPat Rev 2, XSSubrPat Rev 1
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSDpmPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmDpmPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat4 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmOnlyPat", EV_TI_PATTERN));
        CHECK(tipat4 != NULL);
        tipat4->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        

        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        int sectRev =  xsPatLV->GetSectionRev(XS_MICRO_TABLE_DATA);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);

        CHECK_EQUAL(1, sectRev);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);


}



TEST(XSRevReleaseNumberLessThanRelease4)
{

        std::cout << "Executing XSRevReleaseNumberLessThanRelease4 ......" << std::endl;

        // compile patterns XSDpmPat Rev 1,  XSCpmDpmPat Rev 2, XSSubrPat Rev 1
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSDpmPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmDpmPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat4 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmOnlyPat", EV_TI_PATTERN));
        CHECK(tipat4 != NULL);
        tipat4->SetUnitTestRevCheckValue(1);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        int sectRev =  xsPatLV->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(1, xsRevNumber);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(2, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

}


TEST(XSRevReleaseNumberLessThanOrEqual)
{

        std::cout << "Executing XSRevReleaseNumberLessThanOrEqual ......" << std::endl;

        // compile patterns XSDpmPat Rev 3,  XSCpmDpmPat Rev 6, XSSubrPat Rev 5
        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSDpmPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmDpmPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat4 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmOnlyPat", EV_TI_PATTERN));
        CHECK(tipat4 != NULL);
        tipat4->SetUnitTestRevCheckValue(1);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev3/Rev5/Rev6 upf with Rev 6 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, xsRevNumber);
        int sectRev =  xsPatLV->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(5, xsRevNumber);

        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(6, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

}


TEST(XSRevReleaseNumberLessThanOrEqual2)
{

        std::cout << "Executing XSRevReleaseNumberLessThanOrEqual ......" << std::endl;

        bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct -rc 7", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(7);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 9
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSDpmPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(2);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmDpmPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(2);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(2);
        EVO_TIPattern* tipat4 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("XSCpmOnlyPat", EV_TI_PATTERN));
        CHECK(tipat4 != NULL);
        tipat4->SetUnitTestRevCheckValue(2);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev8/Rev9/Rev8/Rev9/Rev9 upf with Rev 9 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        XS_PatternLVManager* patMgr =  XS_PatternLVManager::Instance(); 
        CHECK(patMgr != NULL);

        UTL::Pattern pat("XSDpmPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        XS_PatternLV* xsPatLV = patMgr->GetPatternLV("XSDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV != NULL);
        int xsRevNumber = xsPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(8, xsRevNumber);
        bool containsValidData = xsPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        int sectRev = 0;
        sectRev =  xsPatLV->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat2("XSCpmDpmPat");
        CHECK(pat2.Valid());
        XS_PatternLV* xsPatLV2Cpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV2Cpm != NULL);
        xsRevNumber = xsPatLV2Cpm->GetFileRevisionNumber();
        CHECK_EQUAL(9, xsRevNumber);
        containsValidData = xsPatLV2Cpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV2Cpm->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Cpm->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

        XS_PatternLV* xsPatLV2Dpm = patMgr->GetPatternLV("XSCpmDpmPat", XS_DPM_PAT, digSlice);
        CHECK(xsPatLV2Dpm != NULL);
        xsRevNumber = xsPatLV2Dpm->GetFileRevisionNumber();
        CHECK_EQUAL(8, xsRevNumber);
        containsValidData = xsPatLV2Dpm->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Dpm->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV2Dpm->GetSectionRev(XS_XREF_DATA);
        CHECK_EQUAL(1, sectRev);

        
        UTL::Pattern pat3("XSSubrPat");
        CHECK(pat3.Valid());
        XS_PatternLV* xsPatLV3 = patMgr->GetPatternLV("XSSubrPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV3 != NULL);
        xsRevNumber = xsPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(9, xsRevNumber);
        containsValidData = xsPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV3->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV3->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV3->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);


        UTL::Pattern pat4("XSCpmOnlyPat");
        CHECK(pat4.Valid());
        XS_PatternLV* xsPatLV4 = patMgr->GetPatternLV("XSCpmOnlyPat", XS_CPM_PAT, digSlice);
        CHECK(xsPatLV4 != NULL);
        xsRevNumber = xsPatLV4->GetFileRevisionNumber();
        CHECK_EQUAL(9, xsRevNumber);
        containsValidData = xsPatLV4->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        sectRev =  xsPatLV4->GetSectionRev(XS_LABEL_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_TABLE_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  xsPatLV4->GetBlockSectionRev(XSPatWS::XS_WS_MICROID);
        CHECK_EQUAL(1, sectRev);
        sectRev =  xsPatLV4->GetSectionRev(XS_MICRO_INST_REF_TABLE_DATA);
        CHECK_EQUAL(1, sectRev);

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
    bool status = CompilePatterns("XSRevNumberTest.una", "XS", "-ipct", true, "CompileOutput.txt");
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

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("XSRevNumberTest.una", PreSetupPattern, PostSetup);






