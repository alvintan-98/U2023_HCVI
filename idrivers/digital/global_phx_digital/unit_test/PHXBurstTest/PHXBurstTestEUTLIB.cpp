////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      PHXTestBurstLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond PatternBurst operation.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <CSCSV_DigiCaptureManager.h>
#include "CSCWaveSchemePerSite.h"
#include <vector>
#include "CSCCP_DrvDataCol.h"
#include "CSCCP_VecDataCol.h"
#include "CSCBasicTypes.h"
#include <string>
#include <UTLErrorHandlerSA.hxx>
#include <UtlDatalogMethod.h> // for GetDatalogEnable
#include <CSCRM_ResMap.h>
#include <map>                               //    STL vector class
#include "CSCInstrumentTypes.h"
#include "XMLSerializer.h"
#include "CSCBasicTypes.h"
#include "CException.h"                      //    CSCException class
#include <vector>                            //    STL vector class

#include <DMD_DigCaptMemMgr.h>

#include <unit_test/LtxUtso.h>

#include "DMD_Pattern.h"
#include "TIPattern.hxx"

using namespace std;


#define TEST_INC_MAPPING        1      
#define TEST_LEVEL_SEP          1      
#define TEST_BURST_RENAME

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; PHXTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in PHXTestIncrementalMapping

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)




#if TEST_INC_MAPPING

int NumPatsLoaded = 0;

void vldCallback( unsigned int * vldStream, unsigned int len )
{
    
	NumPatsLoaded++;

}

utl_HWAttr &GetD96DigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
    }
    return DigitalFilter;
}


void GetPatternInfo(const char* PatName, int& namespaceId,  UTLSrcPatVarSupport& utlSrcPat, UTL::PinML& patPins)
{
    UTL::Pattern pat(PatName);
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,1);
    const UTLPatternNamespaceSupport namespaceSupport = utlpat.GetPatternNameSpace();
    namespaceId = namespaceSupport.GetID();
    utlSrcPat = utlpat.GetSourcePatternVar(digSlice);

    patPins = utlSrcPat.GetPins();
}

void GetDataLookup( UTL::PinML& patPins,
                    UTLSrcPatVarSupport& utlSrcPat,
                    int namespaceId,
                    const DataLookUpTable& dataLookup,
                    std::vector<int>& validPins,
                    std::map<int, std::map<unsigned int, unsigned char>>& lookup)

{
    IMPORT_UT_CONTEXT();


    // get a list of the pins used by this pattern object
    utl_IPinMLIter pinItr;
    utl_IPinML ipins = UTL_GetInternalPinML(patPins);
    // Disable NULL_PINS and pins not of this hwType
    ipins.SetFilter(GetD96DigitalFilter());
    for (pinItr = ipins.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
        const utl_PinSRec& pinRec = (*pinItr);
        int pgid = pinRec.GetPgid();
        validPins.push_back(pgid);
    } // all pins

    std::vector<int>::iterator pinIter;
    for (pinIter = validPins.begin(); pinIter != validPins.end(); pinIter++) {
        int pgid = *pinIter;
        std::vector <unsigned int > ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        std::vector <unsigned int >::iterator gcellIter;
        std::map<unsigned int, unsigned char> gcellToLtsa;
        for (gcellIter = ltog.begin(); gcellIter != ltog.end(); gcellIter++) {
            unsigned int gcellid = *gcellIter;
            if (gcellid != 0) {
                std::map<unsigned int, unsigned char>::const_iterator luItr = dataLookup[pgid].find(gcellid);
                if (luItr != dataLookup[pgid].end()) {
                    unsigned char ltsa = luItr->second;
                    gcellToLtsa[gcellid] = ltsa;
                }
            }
            lookup[pgid] = gcellToLtsa;
        }
    }
}

void GetTsetAndFsetMapping(UTLSrcPatVarSupport& utlSrcPat, 
                      const UTLDigitalSlice& digSlice, 
                      LookUpTable& tsetLookup,
                      LookUpTable& fsetLookup,
                      LookUpTable& patTsetMap,
                      LookUpTable& patFsetMap)

{
    std::set<unsigned int> gwidSupport;
    utlSrcPat.GetGWidsBySlice(digSlice, gwidSupport);
    std::set<unsigned int>::iterator gwidIter;
    for (gwidIter = gwidSupport.begin(); gwidIter != gwidSupport.end(); gwidIter++) {
        unsigned int gwid = *gwidIter;
        short tset = tsetLookup[gwid];
        short fset = fsetLookup[gwid];
        patTsetMap[gwid] = tset;
        patFsetMap[gwid] = fset;
    }
}


// This test verifies that a pattern will be reloaded if the timeset mapping for the
// pattern was modified.
TEST(PHXTestIncrementalMapping)

{
    NumPatsLoaded = 0;
    
    DMD_PatternLV::testPortRegisterVldCallback( &vldCallback );
    cout << endl << endl << "Start of TestDirtyReload test" << endl;
    const UTLDigitalSlice digSlice(0,1);

    {
        // Execute PatIncrAliasMap1, setup intitial timeset mapping
        UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    UTL::PinML patPins;
    int namespaceId;
    UTLSrcPatVarSupport utlSrcPat;
    GetPatternInfo("PatIncrAliasMap1", namespaceId, utlSrcPat, patPins);

        
    const PatternGroupLookup& lkTable = DMD_WFCManager::Instance()->GetPatternGroupLookup(namespaceId);
    const LookUpTable& tsetLookup = lkTable.GetTmSetLookupTable();
    const LookUpTable& fsetLookup = lkTable.GetFmtSetLookupTable();
    DataLookUpTable& dataLookup = (DataLookUpTable&)lkTable.GetDataLookupTable();

    // Get the LTSA mapping used for PatIncrAliasMap1
    std::vector<int> validPins;
    std::map<int, std::map<unsigned int, unsigned char>> ltsaLookup1;
    GetDataLookup( patPins, utlSrcPat, namespaceId, dataLookup, validPins, ltsaLookup1);

    // Verifiy the patern was loaded
    CHECK_EQUAL(1, NumPatsLoaded);


    {
        // Execute PatIncrAliasMap2 which has a different alias usage, this could cause the timeset mapping to be modified.
        UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "IncrAliasMapEdit2_PatSetup");
        CHECK(setupObjects.Valid());
    }

    int namespaceId2;
    UTLSrcPatVarSupport utlSrcPat2;
    UTL::PinML patPins2;
    GetPatternInfo("PatIncrAliasMap2", namespaceId2, utlSrcPat2, patPins2);
    CHECK(namespaceId == namespaceId2);

    // Get the LTSA mapping used for PatIncrAliasMap2
    std::map<int, std::map<unsigned int, unsigned char>> ltsaLookup2;
    std::vector<int> validPins2;
    GetDataLookup( patPins2, utlSrcPat2, namespaceId, dataLookup, validPins2, ltsaLookup2);


    // check to see if the LTAS mapping that was used for PatIncrAliasMap1 has been modified 
    std::map<int, std::map<unsigned int, unsigned char>>::iterator lookupIter;
    int pinIndex = 0;
    bool ltsaMapModified = false;
    for (lookupIter = ltsaLookup1.begin(); lookupIter != ltsaLookup1.end(); lookupIter++) {
        int pgid = lookupIter->first;
        std::map<unsigned int, unsigned char>& pinLookup = lookupIter->second;
        std::map<unsigned int, unsigned char>::iterator gcellIter;
        for (gcellIter = pinLookup.begin(); gcellIter != pinLookup.end(); gcellIter++) {
            unsigned int origGcellId = gcellIter->first;
            unsigned char origLtsa = gcellIter->second;
            unsigned char newLtsa = dataLookup[pinIndex][origGcellId];
            if (origLtsa != newLtsa)
                ltsaMapModified = true;
            CHECK_EQUAL(pgid, validPins[pinIndex]);
        }
        pinIndex++;
    }

    CHECK(ltsaMapModified == FALSE);

    // Verifiy the patern was loaded
    CHECK_EQUAL(2, NumPatsLoaded);

    {
        // Re-Execute the PatIncrAliasMap1 pattern and then verify the LTSA mapping
        UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }


    // Verifiy the patern was not loaded, because the timeset mapping not was modified when the
    // IncrAliasMapEdit2_PatSetup was loaded.
    CHECK_EQUAL(2, NumPatsLoaded);

    // check to see that the lookup for PatIncrAliasMap1 has been modified.
    pinIndex = 0;
    ltsaMapModified = false;
    for (lookupIter = ltsaLookup1.begin(); lookupIter != ltsaLookup1.end(); lookupIter++) {
        int pgid = lookupIter->first;
        std::map<unsigned int, unsigned char>& pinLookup = lookupIter->second;
        std::map<unsigned int, unsigned char>::iterator gcellIter;
        for (gcellIter = pinLookup.begin(); gcellIter != pinLookup.end(); gcellIter++) {
            unsigned int origGcellId = gcellIter->first;
            unsigned char origLtsa = gcellIter->second;
            unsigned char newLtsa = dataLookup[pinIndex][origGcellId];
            if (origLtsa != newLtsa)
                ltsaMapModified = true;
            CHECK_EQUAL(pgid, validPins[pinIndex]);
        }
        pinIndex++;
    }
    CHECK(ltsaMapModified == FALSE);


    // check to see that the lookup for PatIncrAliasMap2 has been modified.
    pinIndex = 0;
    ltsaMapModified = false;
    for (lookupIter = ltsaLookup2.begin(); lookupIter != ltsaLookup2.end(); lookupIter++) {
        int pgid = lookupIter->first;
        std::map<unsigned int, unsigned char>& pinLookup = lookupIter->second;
        std::map<unsigned int, unsigned char>::iterator gcellIter;
        for (gcellIter = pinLookup.begin(); gcellIter != pinLookup.end(); gcellIter++) {
            unsigned int origGcellId = gcellIter->first;
            unsigned char origLtsa = gcellIter->second;
            unsigned char newLtsa = dataLookup[pinIndex][origGcellId];
            if (origLtsa != newLtsa)
                ltsaMapModified = true;
            CHECK_EQUAL(pgid, validPins2[pinIndex]);
        }
        pinIndex++;
    }
    CHECK(ltsaMapModified == FALSE);



    {
        // Execute the PatIncrPeriodTS1 to setup the Tset and Fset mapping
        UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "IncrPeriodTS1_PatSetup");
        CHECK(setupObjects.Valid());
    }


    UTL::PinML patPins3;
    int namespaceId3;
    UTLSrcPatVarSupport utlSrcPat3;
    GetPatternInfo("PatIncrPeriodTS1", namespaceId3, utlSrcPat3, patPins3);

        
    const PatternGroupLookup& lkTable2 = DMD_WFCManager::Instance()->GetPatternGroupLookup(namespaceId3);
    LookUpTable& tsetLookup2 = (LookUpTable&)lkTable2.GetTmSetLookupTable();
    LookUpTable& fsetLookup2 = (LookUpTable&)lkTable2.GetFmtSetLookupTable();
    DataLookUpTable& dataLookup2 = (DataLookUpTable&)lkTable2.GetDataLookupTable();

    // Get the Tset and Fset mapping for PatIncrPeriodTS1
    LookUpTable patTsetMap1;
    LookUpTable patFsetMap1;
    GetTsetAndFsetMapping(utlSrcPat3, digSlice, tsetLookup2,fsetLookup2, patTsetMap1, patFsetMap1);

    // Verify the pattern was loaded.
    CHECK_EQUAL(3, NumPatsLoaded);



    {
        // Execute PatIncrPeriodTS2 which uses different timesets, this could cause the fset and tset mapping to be changed.
        UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "IncrPeriodTS2_PatSetup");
        CHECK(setupObjects.Valid());
    }

    // verify the pattern was loaded when IncrPeriodTS2_PatSetup was executed.
    CHECK_EQUAL(4, NumPatsLoaded);

    UTL::PinML patPins4;
    int namespaceId4;
    UTLSrcPatVarSupport utlSrcPat4;
    GetPatternInfo("PatIncrPeriodTS2", namespaceId4, utlSrcPat4, patPins4);

    // Get the Tset and Fset mapping for PatIncrPeriodTS2
    LookUpTable patTsetMap2;
    LookUpTable patFsetMap2;
    GetTsetAndFsetMapping(utlSrcPat4, digSlice, tsetLookup2,fsetLookup2, patTsetMap2, patFsetMap2);

    // verify the Tset and Fset mapping was not modified for PatIncrPeriodTS1 when PatIncrPeriodTS2 was loaded.
    bool tsetModified = false;
    bool fsetModified = false;
    LookUpTable::iterator tsetIter;
    for (tsetIter = patTsetMap1.begin(); tsetIter != patTsetMap1.end(); tsetIter++) {
        unsigned int gwid = tsetIter->first;
        short origTset = tsetIter->second;
        short tset = tsetLookup2[gwid];
        if (origTset != tset)
            tsetModified = true;
        short origFset = patFsetMap1[gwid];
        short fset = fsetLookup2[gwid];
        if (origFset != fset)
            fsetModified = true;
    }

    CHECK(tsetModified == false);
    CHECK(fsetModified == false);



    {
        // Re-execute the PatIncrPeriodTS1 pattern and verify its fset and tset mapping was not modified and no pattern was loaded.
        UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "IncrPeriodTS1_PatSetup");
        CHECK(setupObjects.Valid());
    }
    
    // verify the pattern was not reloaded after IncrPeriodTS1_PatSetup because the mapping did not change
    CHECK_EQUAL(4, NumPatsLoaded);


    // verify the Tset and Fset mapping was not modified for PatIncrPeriodTS2
    tsetModified = false;
    fsetModified = false;
    for (tsetIter = patTsetMap2.begin(); tsetIter != patTsetMap2.end(); tsetIter++) {
        unsigned int gwid = tsetIter->first;
        short origTset = tsetIter->second;
        short tset = tsetLookup2[gwid];
        if (origTset != tset)
            tsetModified = true;
        short origFset = patFsetMap2[gwid];
        short fset = fsetLookup2[gwid];
        if (origFset != fset)
            fsetModified = true;
    }

    CHECK(tsetModified == false);
    CHECK(fsetModified == false);

    // verify the Tset and Fset mapping was not modified for PatIncrPeriodTS1
    tsetModified = false;
    fsetModified = false;
    for (tsetIter = patTsetMap1.begin(); tsetIter != patTsetMap1.end(); tsetIter++) {
        unsigned int gwid = tsetIter->first;
        short origTset = tsetIter->second;
        short tset = tsetLookup2[gwid];
        if (origTset != tset)
            tsetModified = true;
        short origFset = patFsetMap1[gwid];
        short fset = fsetLookup2[gwid];
        if (origFset != fset)
            fsetModified = true;
    }

    CHECK(tsetModified == false);
    CHECK(fsetModified == false);

}

#endif // TEST_INC_MAPPING

#if TEST_LEVEL_SEP
// checks minimum level separation constraint during Pattern Exec
TEST(TestLevelSep)
{
    cout << endl << endl << "Start of TestLevelSep test" << endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    PinML pins("AllPins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    // turn ON ExtendedValidationMode
    EV_CURTP->SetExtendedValidationMode(true);
    UTL_DRIVER_MANAGER::SetExtendedValidation(true);

    DIGITAL.SetVil(pins, 1.4);  
    DIGITAL.SetVih(pins, 1.5);

    // Extended Validation warning as vih - vil < 0.2
    TMResultM resultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);

    DIGITAL.SetVih(pins, 1.7);
    // Should be OK now as vih - vil > 0.2
    resultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);

    // turn OFF ExtendedValidationMode
    EV_CURTP->SetExtendedValidationMode(false);
    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
}
#endif // TEST_LEVEL_SEP

#if defined(TEST_BURST_RENAME)

TEST (RenamePatternBurst)
{
    std::cout << std::endl << "Start of RenamePatternBurst test" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    PinML pins("AllPins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);


    TMResultM resultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);

    // rename the burst TH1 to TH1_NEW
    EVO_PatSetup* patsetup = (EVO_PatSetup*)TR_FindSymbol("DigSetup");
    CHECK(patsetup != NULL);

    patsetup->SetPatternBurstName(0, "Th1_NEW");
    // this should fail
    resultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);

    // this should pass
    resultsM = DIGITAL.TestPattern(StringS("Th1_NEW"), true, TM_PASS);
}
    
#endif //  defined(TEST_BURST_RENAME)
