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

//#include <dev/UTLDigitalSupport.h>
#include "GX_PatternLV.h"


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


TEST(GXRevNumbersEqual)
{

        std::cout << "Executing GXRevNumbersEqual Rev0 upf/release......" << std::endl;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(GXRevReleaseNumberGreaterThanRelease1)
{

        std::cout << "Executing GXRevNumberGreaterThanRelease1 ......" << std::endl;

        // compile patterns which have all have GXRev 1
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 0", true, "CompileOutput.txt");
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
        
        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}

TEST(GXRevReleaseNumberGreaterThanRelease2)
{
        std::cout << "Executing GXRevNumberGreaterThanRelease2 ......" << std::endl;

        // compile patterns which have all have GXRev 0
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 1", true, "CompileOutput.txt");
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

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(GXRevReleaseNumberGreaterThanRelease3)
{
        std::cout << "Executing GXRevNumberGreaterThanRelease3 ......" << std::endl;

        // compile patterns  GXRev rev 1, GXRptIPat rev2,  GXSubrPat rev1
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 2", true, "CompileOutput.txt");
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

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(GXRevReleaseNumberGreaterThanRelease4)
{
        std::cout << "Executing GXRevNumberGreaterThanRelease4 ......" << std::endl;

        // compile patterns  all pattern will be rev 3
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 3", true, "CompileOutput.txt");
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

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(3, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(3, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(GXRevReleaseNumberGreaterThanRelease5)
{
        std::cout << "Executing GXRevNumberGreaterThanRelease5 ......" << std::endl;

        // compile patterns  GXRev rev 0, GXRptIPat rev2,  GXSubrPat rev0
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 4", true, "CompileOutput.txt");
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

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);

        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(GXRevReleaseNumberGreaterThanRelease6)
{
        std::cout << "Executing GXRevNumberGreaterThanRelease6 ......" << std::endl;
        // compile patterns  GXPat rev 3, GXRptIPat Rev 6, GXSubPat rev 5
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 5", true, "CompileOutput.txt");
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

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);

}


TEST(GXRevReleaseNumberGreaterThanRelease7)
{
        std::cout << "Executing GXRevNumberGreaterThanRelease7 ......" << std::endl;

        // compile patterns  GXPat rev 4, GXRptIPat Rev 6, GXSubPat rev 5
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 6", true, "CompileOutput.txt");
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

        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(4, gxRevNumber);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, gxRevNumber);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, gxRevNumber);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  gxPatLV3->GetSectionRev(GX_WS_RET_DATA);
        CHECK_EQUAL(1, sectRev);

}



TEST(GXRevReleaseNumberLessThanRelease1)
{

        std::cout << "Executing GXRevReleaseNumberLessThanRelease1 ......" << std::endl;

        // compile patterns which have all have GXRev 0
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXSubrPat", EV_TI_PATTERN));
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
        
        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        int sectRev =  gxPatLV->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, gxRevNumber);
        sectRev =  gxPatLV3->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}



TEST(GXRevReleaseNumberLessThanRelease2)
{

        std::cout << "Executing GXRevReleaseNumberLessThanRelease2 ......" << std::endl;

        // compile patterns GXPat Rev 1,  GXRptIPat Rev 2, GXSubrPat Rev 1
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXSubrPat", EV_TI_PATTERN));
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
        
        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        int sectRev =  gxPatLV->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, gxRevNumber);
        sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        sectRev =  gxPatLV3->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}



TEST(GXRevReleaseNumberLessThanRelease4)
{

        std::cout << "Executing GXRevReleaseNumberLessThanRelease4 ......" << std::endl;

        // compile patterns GXPat Rev 1,  GXRptIPat Rev 2, GXSubrPat Rev 1
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXSubrPat", EV_TI_PATTERN));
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
        
        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        int sectRev =  gxPatLV->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, gxRevNumber);
        sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, gxRevNumber);
        sectRev =  gxPatLV3->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = gxPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(GXRevReleaseNumberLessThanOrEqual)
{

        std::cout << "Executing GXRevReleaseNumberLessThanOrEqual ......" << std::endl;

        // compile patterns GXPat Rev 3,  GXRptIPat Rev 6, GXSubrPat Rev 5
        bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("GXSubrPat", EV_TI_PATTERN));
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
        
        UTL::Pattern pat("GXPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,1);
        GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(std::string("GXPat"), digSlice);
        CHECK(gxPatLV != NULL);
        int gxRevNumber = gxPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, gxRevNumber);
        int sectRev =  gxPatLV->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = gxPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("GXRptIPat");
        CHECK(pat2.Valid());
        GX_PatternLV* gxPatLV2 = GX_PatternLV::GetPatternLV(std::string("GXRptIPat"), digSlice);
        CHECK(gxPatLV2 != NULL);
        gxRevNumber = gxPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, gxRevNumber);
        sectRev =  gxPatLV2->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = gxPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("GXSubrPat");
        CHECK(pat3.Valid());
        GX_PatternLV* gxPatLV3 = GX_PatternLV::GetPatternLV(std::string("GXSubrPat"), digSlice);
        CHECK(gxPatLV3 != NULL);
        gxRevNumber = gxPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, gxRevNumber);
        sectRev =  gxPatLV3->GetSectionRev(GX_WS_RPT_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  gxPatLV3->GetSectionRev(GX_WS_RET_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = gxPatLV3->ContainsValidData();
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
    bool status = CompilePatterns("GXRevNumberTest.una", "GX", "-ipct", true, "CompileOutput.txt");
    if (status == true) {
        status = CheckPatternCksum(0);
    }

    return status;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("GXRevNumberTest.una", PreSetupPattern, PostSetup);






