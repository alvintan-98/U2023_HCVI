////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      MPRevNumberSUT.cpp
//
// Description:
//  Software unit test for testing MP pattern revision number updates
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>
#include "MP_PatternLV.h"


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


TEST(MPRevNumbersEqual)
{
        std::cout << "Executing MPRevNumbersEqual Rev0 upf/release......" << std::endl;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(MPRevReleaseNumberGreaterThanRelease1)
{

        std::cout << "Executing MPRevNumberGreaterThanRelease1 ......" << std::endl;

        // compile patterns which have all have MPRev 1
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 0", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(1);
            CHECK(status == true);
        }
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}

TEST(MPRevReleaseNumberGreaterThanRelease2)
{
        std::cout << "Executing MPRevNumberGreaterThanRelease2 ......" << std::endl;

        // compile patterns which have all have MPRev 0
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 1", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(MPRevReleaseNumberGreaterThanRelease3)
{
        std::cout << "Executing MPRevNumberGreaterThanRelease3 ......" << std::endl;

        // compile patterns  MPRev rev 1, MPRptIPat rev2,  MPAlignRefPat rev1
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(MPRevReleaseNumberGreaterThanRelease4)
{
        std::cout << "Executing MPRevNumberGreaterThanRelease4 ......" << std::endl;

        // compile patterns  all pattern will be rev 3
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 3", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(3);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(3, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(3, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(MPRevReleaseNumberGreaterThanRelease5)
{
        std::cout << "Executing MPRevNumberGreaterThanRelease5 ......" << std::endl;

        // compile patterns  MPRev rev 0, MPRptIPat rev2,  MPAlignRefPat rev0
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 4", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(4);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);

        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);

}


TEST(MPRevReleaseNumberGreaterThanRelease6)
{
        std::cout << "Executing MPRevNumberGreaterThanRelease6 ......" << std::endl;
        // compile patterns  MPPat rev 3, MPRptIPat Rev 6, MPSubPat rev 5
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);

}


TEST(MPRevReleaseNumberGreaterThanRelease7)
{
        std::cout << "Executing MPRevNumberGreaterThanRelease7 ......" << std::endl;

        // compile patterns  MPPat rev 4, MPRptIPat Rev 6, MPSubPat rev 5
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 6", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(6);
            CHECK(status == true);
        }

        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
	CHECK(setupObjects.Valid());

        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(4, mpRevNumber);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, mpRevNumber);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        int sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, mpRevNumber);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(false, containsValidData);
        sectRev =  mpPatLV3->GetSectionRev(MP_ALIGN_REF_USAGE_DATA);
        CHECK_EQUAL(1, sectRev);

}



TEST(MPRevReleaseNumberLessThanRelease1)
{

        std::cout << "Executing MPRevReleaseNumberLessThanRelease1 ......" << std::endl;

        // compile patterns which have all have MPRev 0
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(0);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPAlignRefPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev0 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        int sectRev =  mpPatLV->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(0, mpRevNumber);
        sectRev =  mpPatLV3->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(0, sectRev);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}



TEST(MPRevReleaseNumberLessThanRelease2)
{

        std::cout << "Executing MPRevReleaseNumberLessThanRelease2 ......" << std::endl;

        // compile patterns MPPat Rev 1,  MPRptIPat Rev 2, MPAlignRefPat Rev 1
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 4
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(0);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPAlignRefPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(0);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        int sectRev =  mpPatLV->GetSectionRev(MP_INDIRECT_DATA);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, mpRevNumber);
        sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        sectRev =  mpPatLV3->GetSectionRev(MP_INDIRECT_DATA);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}



TEST(MPRevReleaseNumberLessThanRelease4)
{

        std::cout << "Executing MPRevReleaseNumberLessThanRelease4 ......" << std::endl;

        // compile patterns MPPat Rev 1,  MPRptIPat Rev 2, MPAlignRefPat Rev 1
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 2", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(2);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPAlignRefPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(1);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev1/Rev2 upf with Rev 4 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        int sectRev =  mpPatLV->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(2, mpRevNumber);
        sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(1, mpRevNumber);
        sectRev =  mpPatLV3->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = mpPatLV3->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
}


TEST(MPRevReleaseNumberLessThanOrEqual)
{

        std::cout << "Executing MPRevReleaseNumberLessThanOrEqual ......" << std::endl;

        // compile patterns MPPat Rev 3,  MPRptIPat Rev 6, MPAlignRefPat Rev 5
        bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct -rc 5", true, "CompileOutput.txt");
        if (status == true) {
            status = CheckPatternCksum(5);
            CHECK(status == true);
        }
        
        // set the release revision data to release revision 6
        EVO_TIPattern* tipat = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPPat", EV_TI_PATTERN));
        CHECK(tipat != NULL);
        tipat->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat2 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPRptIPat", EV_TI_PATTERN));
        CHECK(tipat2 != NULL);
        tipat2->SetUnitTestRevCheckValue(1);
        EVO_TIPattern* tipat3 = dynamic_cast<EVO_TIPattern*>(TR_FindSymbol("MPAlignRefPat", EV_TI_PATTERN));
        CHECK(tipat3 != NULL);
        tipat3->SetUnitTestRevCheckValue(1);
        
        // read the pattern data to check with the new revision number.
        
        std::cout << "Reading Rev3/Rev5/Rev6 upf with Rev 6 release......" << std::endl;
        
        EVO_PatSetup *patSetup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("DIGSetup1", EV_PAT_SETUP));
        CHECK(patSetup != NULL);
        std::string msg;
        bool resyncStatus = patSetup->ResyncAllPatterns(true, msg);
        CHECK(resyncStatus == true);
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "pwt_levels1", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        UTL::Pattern pat("MPPat");
        CHECK(pat.Valid());
        const UTLDigitalSlice digSlice(0,8);
        MP_PatternLV* mpPatLV = MP_PatternLV::GetPatternLV(std::string("MPPat"), digSlice);
        CHECK(mpPatLV != NULL);
        int mpRevNumber = mpPatLV->GetFileRevisionNumber();
        CHECK_EQUAL(3, mpRevNumber);
        int sectRev =  mpPatLV->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        bool containsValidData = mpPatLV->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat2("MPRptIPat");
        CHECK(pat2.Valid());
        MP_PatternLV* mpPatLV2 = MP_PatternLV::GetPatternLV(std::string("MPRptIPat"), digSlice);
        CHECK(mpPatLV2 != NULL);
        mpRevNumber = mpPatLV2->GetFileRevisionNumber();
        CHECK_EQUAL(6, mpRevNumber);
        sectRev =  mpPatLV2->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        containsValidData = mpPatLV2->ContainsValidData();
        CHECK_EQUAL(true, containsValidData);
        
        UTL::Pattern pat3("MPAlignRefPat");
        CHECK(pat3.Valid());
        MP_PatternLV* mpPatLV3 = MP_PatternLV::GetPatternLV(std::string("MPAlignRefPat"), digSlice);
        CHECK(mpPatLV3 != NULL);
        mpRevNumber = mpPatLV3->GetFileRevisionNumber();
        CHECK_EQUAL(5, mpRevNumber);
        sectRev =  mpPatLV3->GetSectionRev(MP_INDIRECT_DATA);
        CHECK_EQUAL(2, sectRev);
        sectRev =  mpPatLV3->GetSectionRev(MP_ALIGN_REF_USAGE_DATA);
        CHECK_EQUAL(1, sectRev);
        containsValidData = mpPatLV3->ContainsValidData();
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
    bool status = CompilePatterns("MPRevNumberTest.una", "MP", "-ipct", true, "CompileOutput.txt");
    if (status == true) {
        status = CheckPatternCksum(0);
    }

    return status;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("MPRevNumberTest.una", PreSetupPattern, PostSetup);






