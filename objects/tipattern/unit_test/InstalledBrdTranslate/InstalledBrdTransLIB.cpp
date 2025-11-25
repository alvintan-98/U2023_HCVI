////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      InatalledBrdTransLIB.cpp
//
// Description:
//  EUT to verify the correct errors are given if a pattern is translated incrementally and
//  the system does not contain all the  board types that are used in the PinUsage statement.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif


#include <Pgid.hxx>
#include <shmem_struct.h>
#include <evc_Pgid.hxx>
#include <rtts_stubs.h>
#include <TIPattern.hxx>
#include <WFTData.hxx>
#include <PatternLV.hxx>


// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxSutMacros.h>
#include <memory>
#include <TriggerRefId.hxx>
#include <PatternMap.hxx>
#include <object_load.hxx> // for getUnisonString
#undef TC
#include <EV_FlexFile.h>
#include "fileapi/FileStream.h"


using namespace stgcore;

class EVP_TestTransObj {
public:
    EVP_TestTransObj() {}
    ~EVP_TestTransObj() {}
    void RemapPattern(EVO_PatSetup* patSetup, int row);
   
private:

};

void EVP_TestTransObj::RemapPattern(EVO_PatSetup* patSetup, int row)
{
    IMPORT_UT_CONTEXT();
        
    std::string pmapName = patSetup->GetNamespace();
    pmapName += "__pm";
    EVO_PatternMap *pmap = (EVO_PatternMap*) TR_FindSymbol (pmapName.c_str(), EV_PATTERN_MAP);
    CHECK(pmap != NULL);
    pmap->RequestRemap(0);
}


TEST(TestIncompleteCompile)
{
    EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("VPSA");
    CHECK(patsetup != NULL);
    //    patsetup->CheckAndBindPatterns(true);


    UnitTestSetupObjects setup ("Test1__0", "ACMask", "DCMask", "FuncLevels", "VPSA");
    CHECK(setup.Valid());
    if (!setup.Valid()) return;
    DIGITAL.SetTimeout(10);
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;


    EVP_TestTransObj testObj;

//---------------------------------------------------------------------------------------------------------- 
    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(PatA) " << endl;
    cout << "-------------------------------" << endl;

    // Translate should pass
    std::cout << std::endl << "Test pattern intial load" << std::endl;
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "VPatA", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);

       

    std::string patMicro;
    std::string newVector;
    std::string origVector;
    bool status = true;


    // --------------------------------------------------------------------
    // Verify set micro-instructions method
    // --------------------------------------------------------------------

    status = generic_patlv->GetMicroInstruction(0, patMicro);
    CHECK(status == true);
    CHECK(patMicro.empty() == true);
    std::string newMicro  = "FAIL_ON";
    status = generic_patlv->SetMicroInstruction(0, newMicro);
    CHECK(status == true);

    // Translate should pass
    std::cout << std::endl << "Test pattern after modify" << std::endl;
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);
    
    // save the changes to the pattern
    auto fileptr = FileAPI::OFileStream("savedPatA.uno");
    CHECK_ABORT_FAIL(fileptr != nullptr);

    // Save the pattern file
    const char *unisonString(ObjectProcess::getUnisonString());
    *fileptr << unisonString;
    vpat->SavePattern(fileptr, 0);

    // destruct the tipattern object, to cause it to reread from the upf file.
    vpat->Destruct(true);


    // make the system think there are GX and D96 instruments in the system.
    // This should make the TIPattern::initialize method give the imcomplete translation error.
    EVP_DigitalId d96Instr("D96", true);

    // force the mapping of the pattern to happen again, reread the upf file, the upf file should
    // now have GX translation count 2, D96 translation count 1
    testObj.RemapPattern(patsetup, 0);

    EVO_PatSetup::CheckAndBindPatterns(true);

    // reload from upf, this should fail because the number of translations for D96 and GX are different
    std::cout << std::endl << "Test pattern after remap" << std::endl;
    resultsM = DIGITAL.TestPattern(StringS("VPatA"), false, TM_PASS);

}


// Test the condition whare a pattern is has more than one PinUsage and
// the translation is missing for the Translation that is being by the
// tester configuration. I do not know how the user upf was created so
// this test simulates the condition by using a pattern compiled with
// 1 pin usage for D96, then incrementally change to the pattern to 
// contain a pin usage for GX and saving the pattern. This creates a
// PatternLV with 2 pin usages but only a translation for D96.
TEST(TestMissingTranslation )
{
    TMResultM resultsM;

    EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("VPSB");
    CHECK(patsetup != NULL);

    EVP_TestTransObj testObj;
    const char *unisonString(ObjectProcess::getUnisonString());


    EVO_TIPattern *vpatb = (EVO_TIPattern*) TR_FindSymbol ( "VPatB", EV_TI_PATTERN);
    CHECK(vpatb != NULL);
    
    PatternLV* generic_patlvb = vpatb->GetGenericPatternLVI(0);
    CHECK(generic_patlvb != NULL);


    // Modify the pattern to add a pinUsage for GX
    EVP_PinSupportData* pin_usage_support_obj = generic_patlvb->GetPinSupportData();
    int numPinUsages = (pin_usage_support_obj != NULL) ? pin_usage_support_obj->GetNumPinUsages() : 0;

    const char* pinlist = pin_usage_support_obj->GetPinUsagePins(0);
    
    // Add PinUsage for GX, this should cause a translation error because the pattern does not contain a
    // GX translation, it was originally compiled for only D96.
    pin_usage_support_obj->SetPinUsageDigitalType(numPinUsages, "GX");
    pin_usage_support_obj->SetPinUsagePins(numPinUsages, pinlist);

    bool pstatus = pin_usage_support_obj->ResyncPerPinData();
    CHECK(pstatus == TRUE);

    // force the pin_usage information to be written to the file.
    generic_patlvb->SetFileDirtyBits(LV_PinListDirty);

    // Save the pattern file

    // save the changes to the pattern
    auto fileptrB = FileAPI::OFileStream("savedPatB.uno");
    CHECK_ABORT_FAIL(fileptrB != nullptr);

    *fileptrB << unisonString;
    vpatb->SavePattern(fileptrB, 0);


    // destruct the tipattern object, to cause it to reread from the upf file.
    vpatb->Destruct(true);


    // force the mapping of the pattern to happen again, reread the upf file, the upf file should
    // be missing GX translations, D96 has translation count
    testObj.RemapPattern(patsetup, 0);

    // Bind patterns will fail because the GX Translation does not exist.
    EVO_PatSetup::CheckAndBindPatterns(true);

}












