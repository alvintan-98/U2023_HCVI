////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PDRevNumberSUT.cpp
//
// Description:
//  Software unit test for testing PD pattern revision number updates
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>
#include "PD_PatternLV.h"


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


TEST(PDRevNumbersEqual)
{

        std::cout << "Executing PDRevNumbersEqual Rev0 upf/release......" << std::endl;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(PDRevReleaseNumberGreaterThanRelease1)
{

        std::cout << "Executing PDRevNumberGreaterThanRelease1 ......" << std::endl;

        // compile patterns which have all have PDRev 1
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 0", true, "CompileOutput.txt");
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
        
        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}

TEST(PDRevReleaseNumberGreaterThanRelease2)
{
        std::cout << "Executing PDRevNumberGreaterThanRelease2 ......" << std::endl;

        // compile patterns which have all have PDRev 0
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 1", true, "CompileOutput.txt");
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

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(PDRevReleaseNumberGreaterThanRelease3)
{
        std::cout << "Executing PDRevNumberGreaterThanRelease3 ......" << std::endl;

        // compile patterns  PDRev rev 1, PDRptIPat rev2,  PDSubrPat rev1
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 2", true, "CompileOutput.txt");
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

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(PDRevReleaseNumberGreaterThanRelease4)
{
        std::cout << "Executing PDRevNumberGreaterThanRelease4 ......" << std::endl;

        // compile patterns  all pattern will be rev 3
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 3", true, "CompileOutput.txt");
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

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(3, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(3, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(PDRevReleaseNumberGreaterThanRelease5)
{
        std::cout << "Executing PDRevNumberGreaterThanRelease5 ......" << std::endl;

        // compile patterns  PDRev rev 0, PDRptIPat rev2,  PDSubrPat rev0
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 4", true, "CompileOutput.txt");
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

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);

        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(PDRevReleaseNumberGreaterThanRelease6)
{
        std::cout << "Executing PDRevNumberGreaterThanRelease6 ......" << std::endl;
        // compile patterns  PDPat rev 3, PDRptIPat Rev 6, PDSubPat rev 5
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 5", true, "CompileOutput.txt");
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

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);

}


TEST(PDRevReleaseNumberGreaterThanRelease7)
{
        std::cout << "Executing PDRevNumberGreaterThanRelease7 ......" << std::endl;

        // compile patterns  PDPat rev 4, PDRptIPat Rev 6, PDSubPat rev 5
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 6", true, "CompileOutput.txt");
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

        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(4, pdRevNumber);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, pdRevNumber);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, pdRevNumber);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  pdPatLV3->GetSectionRev(PD_WS_RET_DATA);
        CHECK_EQUAL(1, sectRev);

}



TEST(PDRevReleaseNumberLessThanRelease1)
{

        std::cout << "Executing PDRevReleaseNumberLessThanRelease1 ......" << std::endl;

        // compile patterns which have all have PDRev 0
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev0 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        int sectRev =  pdPatLV->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, pdRevNumber);
        sectRev =  pdPatLV3->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}



TEST(PDRevReleaseNumberLessThanRelease2)
{

        std::cout << "Executing PDRevReleaseNumberLessThanRelease2 ......" << std::endl;

        // compile patterns PDPat Rev 1,  PDRptIPat Rev 2, PDSubrPat Rev 1
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        int sectRev =  pdPatLV->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, pdRevNumber);
        sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        sectRev =  pdPatLV3->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}



TEST(PDRevReleaseNumberLessThanRelease4)
{

        std::cout << "Executing PDRevReleaseNumberLessThanRelease4 ......" << std::endl;

        // compile patterns PDPat Rev 1,  PDRptIPat Rev 2, PDSubrPat Rev 1
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(1);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        int sectRev =  pdPatLV->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, pdRevNumber);
        sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, pdRevNumber);
        sectRev =  pdPatLV3->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = pdPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(PDRevReleaseNumberLessThanOrEqual)
{

        std::cout << "Executing PDRevReleaseNumberLessThanOrEqual ......" << std::endl;

        // compile patterns PDPat Rev 3,  PDRptIPat Rev 6, PDSubrPat Rev 5
        bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("PDSubrPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(1);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev3/Rev5/Rev6 upf with Rev 6 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("PDPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(std::string("PDPat"), digSlice);
        CHECK(pdPatLV != NULL);
        int pdRevNumber = pdPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, pdRevNumber);
        int sectRev =  pdPatLV->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = pdPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("PDRptIPat");
        CHECK(pat2.Valid());
        PD_PatternLV* pdPatLV2 = PD_PatternLV::GetPatternLV(std::string("PDRptIPat"), digSlice);
        CHECK(pdPatLV2 != NULL);
        pdRevNumber = pdPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, pdRevNumber);
        sectRev =  pdPatLV2->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = pdPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("PDSubrPat");
        CHECK(pat3.Valid());
        PD_PatternLV* pdPatLV3 = PD_PatternLV::GetPatternLV(std::string("PDSubrPat"), digSlice);
        CHECK(pdPatLV3 != NULL);
        pdRevNumber = pdPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, pdRevNumber);
        sectRev =  pdPatLV3->GetSectionRev(PD_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  pdPatLV3->GetSectionRev(PD_WS_RET_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = pdPatLV3->ContainsValidData();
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
    bool status = CompilePatterns("PDRevNumberTest.una", "PD", "-ipct", true, "CompileOutput.txt");
    if (status == true) {
        status = CheckPatternCksum(0);
    }

    return status;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PDRevNumberTest.una", PreSetupPattern, PostSetup);






