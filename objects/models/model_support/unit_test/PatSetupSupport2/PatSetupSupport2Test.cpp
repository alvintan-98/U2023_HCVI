////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Niraj Rangwala
// Module:  PatSetupSupport2Test.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          10/15/2013  NMR  Created to test PatSetupSupport with AdapterBoard
//                           having digital pins at larger than 512 index.
//
////////////////////////////////////////////////////////////////////////////////

#include <PSeq.hxx>
#include <RunTimeData.hxx>
#include <Device.hxx>
#include <PinGroupExpr.hxx>

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <dev/UTLDriverManager.h>
#include <UTL_ModelInterface.h>
#include "UTLPatSetupSupport.h"
#include "UTLCommonDigitalSupport.h"
#include "UTL_TimingResolver.h"
#include "UTL_GenBurstExec.h"
#include "TestProg_Stage3.hxx"
#include "utl_PinML.h"

const char *Setup1 = "DigSetup";
const char *Setup2 = "DigSetup2";
const char *LB1 = "Site2";

// ---------------------------------------------------------------------------

TEST(PatternSetup)
{
    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL) {
        ((BaseSymbol *)setup) -> ExecPrep();
        setup -> RegisterPatSetup();
        int cid = ev_RunTime.GetLastSpecCxt ();
        setup -> LoadTiming();

        PatternSetup s1 = RunTime.GetActivePatternSetup();
        CHECK(s1.Valid());

        UTLWFCompilerSupport wfc(s1.GetIdentifier());           // use the digital setup identifier for its wfcompiler support
        CHECK(wfc.Valid());
        CHECK(wfc.GetParentName() == Setup1);
        UTLPatternNamespaceSupport pns = wfc.GetPatternNameSpace();
        CHECK(pns.Valid());
        CHECK(pns.GetName() == "VLSI");
        CHECK(wfc.GetNumDigitalSlices() == 1);
        CHECK(wfc.GetNumDomains() == 1);
        CHECK(wfc.GetDomainId(0) == 0);
        CHECK(wfc.GetNumDataRatio(0) == 1);
        CHECK(wfc.GetDataRatio(0, 0) == 1);
        CHECK(wfc.GetPeriodRatio(0) == 1);
        CHECK(wfc.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
        CHECK(wfc.GetDomainRatio(0) == 1);
        CHECK(wfc.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
        PinML pins = wfc.GetPins();
        CHECK(pins.Valid());
        int num_setup_pins = pins.GetNumPins();
        CHECK(num_setup_pins == 48);
        std::vector<int> PinIds(num_setup_pins, -1);

        int ii = 0, pin = 0, min_pgid = 0xFFFF, max_pgid = 0;
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        for (utl_IPinMLIter it1 = iPins.Begin(NO_SITES); !it1.End(); ++it1) {
            int pin_pgid = (*it1).GetPgid();
            // std::cout << "Pin: " << pin << ", is Pgid: " << pin_pgid << std::endl;
            PinIds[pin++] = pin_pgid;
            if (min_pgid > pin_pgid) {
                min_pgid = pin_pgid;
            }
            if (max_pgid < pin_pgid) {
                max_pgid = pin_pgid;
            }
        }
        CHECK(min_pgid == 515);
        CHECK(max_pgid == min_pgid+num_setup_pins-1);

        utl_IPinMLIter pinIter = iPins.Begin();
        int hwType = (*pinIter).GetHardwareType();
        for (pin = 0; pin < pins.GetNumPins(); pin++) {
            CHECK(wfc.IsValidPinForHwType(PinIds[pin], hwType) == true);                // unit test should only have this driver
            CHECK(wfc.GetPinExpr(PinIds[pin]).Valid());
        }

                                                        // test WFCGroup services
        UTLDigitalSlice slice;
        CHECK(wfc.GetNumGroups(slice) == 2);
        for (ii = 0; ii < wfc.GetNumGroups(slice); ii++) {
            UTLWFCGroupSupport wcg = wfc.GetGroup(slice, ii);
            CHECK(wcg.Valid());
            CHECK(wcg.GetPins() == pins);
            CHECK(wcg.GetGroupIndex() == ii);
            CHECK(wcg.GetName() == ((ii == 0) ? "W0" : "W1"));
            UTL::Expression pere = wcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
            CHECK(pere.Valid());
            CHECK(pere.GetFloatValue() >= 0.0);
            CHECK(pere.GetFloatValue() < 1.0);
            UTLWFTNameSupport wftn = wcg.GetWFTName();
            CHECK(wftn.Valid());
            CHECK(strcmp(wftn.GetName(), ((ii == 0) ? "W0" : "W1")) == 0);
            for (pin = 0; pin < pins.GetNumPins(); pin++) {
                int numgcell = wcg.GetNumGCells(PinIds[pin]);
                CHECK(numgcell > 0);
                for (int zz = 0; zz < numgcell; zz++) {
                    UTLGCellSupport gcell = wcg.GetGCell(PinIds[pin], zz);
                    CHECK(gcell.Valid());
                    CHECK(gcell.GetWFTName(PinIds[pin]) == wftn);
                    CHECK(gcell.GetAlias(PinIds[pin]) != ' ');
                    CHECK(wcg.GetWaveformSlot(PinIds[pin], zz) >= 0);
                    CHECK(wcg.GetWFCellID(PinIds[pin], zz) >= 0);
                }
            }
                                                        // test GWid interface
            int ngwids = wcg.GetNumGWids();
            CHECK(ngwids == 9);                         // test case should have 9 (x and Z go together)
            for (int zz = 0; zz < ngwids; zz++) {
                UTLGWidSupport gwid = wcg.GetGWid(zz);
                CHECK(gwid.Valid());
                for (pin = 0; pin < pins.GetNumPins(); pin++) {
                    CHECK(wcg.GetWaveformSlot(PinIds[pin], gwid) >= 0);
                    CHECK(gwid.GetAliasGroupId(PinIds[pin]) >= 0);
                }
            }
        }
        CHECK(wfc.GetGroup(slice, 2).Valid() == false);
                                                        // test PinMode services
        for (pin = 0; pin < pins.GetNumPins(); pin++) {
            UTLPinModeInfoSupport pm = wfc.GetPinModeInfo(PinIds[pin]);
            CHECK(pm.Valid());
            PinML pins = pm.GetPinModeRowPins();
            UTL::PINMODE_MUX mux = pm.GetMuxMode();
            UTL::PINMODE_DIFF diff = pm.GetDiffMode();
            UTL::PINMODE_DRIVE drv = pm.GetDriveMode();
            UTL::PINMODE_COMPARE cmp = pm.GetCompareMode();
            UTL::PINMODE_LOAD ld = pm.GetLoadMode();
            UTL::PINMODE_CLOCK clk = pm.GetClockMode();
            CHECK(mux == UTL::PMMUX_NONE);
            CHECK(diff == UTL::PMDIF_NONE);
            CHECK(drv == UTL::PMDRV_PATTERN);
            CHECK(cmp == UTL::PMCMP_PATTERN);
            CHECK(ld == UTL::PMLD_OFF);
            CHECK(clk == PMCLK_T0);
        }
                                                        // test CompositeCell services
        for (pin = 0; pin < pins.GetNumPins(); pin++) {
            int num_wfs = wfc.GetNumCCells(PinIds[pin]);
            CHECK(num_wfs > 0);
            std::vector<int> WFRowIds(20, -2);
            for (int zz = 0; zz < num_wfs; zz++) {
                UTLCCellSupport ccell = wfc.GetCompositeCell(PinIds[pin], zz);
                CHECK(ccell.Valid());
                CHECK(ccell.GetGCell().Valid());
                CHECK(ccell.GetWFCellName().Length() > 0);
                int wfcgnum = ccell.GetWFCGroupIndex();
                CHECK(wfcgnum >= 0);
                CHECK(wfcgnum < 2);
                UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                CHECK(ainfo.AliasGroupId < 20);
                CHECK(ainfo.IsScan == false);
                CHECK(ainfo.IsKap == false);
                CHECK(ainfo.Alias > '\0');
                CHECK(ainfo.WFRowId >= 0);
                CHECK((WFRowIds[ainfo.AliasGroupId] == -2) || (WFRowIds[ainfo.AliasGroupId] == ainfo.WFRowId));
                WFRowIds[ainfo.AliasGroupId] = ainfo.WFRowId;

                std::vector<std::pair<UTL_StateType, UTL::Expression> > devents;
                int num_dr = ccell.GetWaveformInfo(EVT_DriveWFType, devents);;
                CHECK(num_dr > 0);
                for (int aa = 1; aa < num_dr; aa++) {
                    CHECK(devents[aa].first > 0);
                    CHECK(devents[aa].second.Valid());
                    CHECK(devents[aa].second.GetFloatValue() >= 0.0);
                }

                std::vector<std::pair<UTL_StateType, UTL::Expression> > cevents;
                int num_cp = ccell.GetWaveformInfo(EVT_CompareWFType, cevents);;
                CHECK(num_cp == cevents.size());
            }
        }
                // Test the UTLDigitalSetupSupport class
        UTLDigitalSetupSupport ds1(s1.GetIdentifier());
        CHECK(ds1.Valid());
        CHECK(ds1.GetName() == Setup1);
        pns = ds1.GetPatternNameSpace();
        CHECK(pns.Valid());
        CHECK(pns.GetName() == "VLSI");
        CHECK(ds1.GetNumDigitalSlices() == 1);
        CHECK(ds1.GetNumDomains() == 1);
        CHECK(ds1.GetDomainId(0) == 0);
        CHECK(ds1.GetNumDataRatio(0) == 1);
        CHECK(ds1.GetDataRatio(0, 0) == 1);
        CHECK(ds1.GetPeriodRatio(0) == 1);
        CHECK(ds1.GetPeriodRatio(UTLDigitalSlice(0, 1)) == 1);
        CHECK(ds1.GetDomainRatio(0) == 1);
        CHECK(ds1.GetDomainRatio(UTLDigitalSlice(0, 1)) == 1);
        pins = ds1.GetPins();
        CHECK(pins.Valid());
        num_setup_pins = pins.GetNumPins();
        CHECK(num_setup_pins == 48);

        int num_pats = ds1.GetNumPatterns();
        CHECK(num_pats == 2);
        for (ii = 0; ii < num_pats; ii++) {
            UTLPatternSupport pat = ds1.GetPattern(ii);
            CHECK(pat.Valid());
        }
    }
    ev_RunTime.Zap();
}

// ---------------------------------------------------------------------------

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    UTL_GateModelDriverCalls(true);
    Loadboard* lb = (Loadboard *)TR_FindSymbol(LB1, EV_LOADBOARD);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
    }

    EVO_PatSetup::CheckAndBindPatterns(TRUE);

    EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(Setup1);
    if (setup != NULL) {
        setup -> ClearPatterns();                               // causes PatternTranslate to happen
    }

    setup = (EVO_PatSetup *)TR_FindSymbol(Setup2);
    if (setup != NULL) {
        setup -> ClearPatterns();                               // causes PatternTranslate to happen
    }
    return true;
}

// ---------------------------------------------------------------------------

bool PresetupPattern()
{
    CompilePatterns("PatSetupSupport2.una", "D96", "-subr");
    return true;
}

// ---------------------------------------------------------------------------

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatSetupSupport2.una", PresetupPattern, SetupForTests);

// ---------------------------------------------------------------------------
