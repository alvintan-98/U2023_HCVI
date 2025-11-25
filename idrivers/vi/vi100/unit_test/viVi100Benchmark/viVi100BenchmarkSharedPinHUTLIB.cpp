/*************************************************************************\
* (c) Copyright 2024-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "viVi100Benchmark.h"

namespace
{
    // -----------------------------------------------------------------------------------
    void GetPinsFromStrategy(const vi100PinStrategy pinStrategy, PinML& testPins, PinML& testRefPins) {
        static const PinML NonDiffPins_gang0("NonDiffPins_gang0");
        static const PinML VDiffBelowPins_gang0("VDiffBelowPins_gang0");
        static const PinML VDiffBelowRefPins_gang0("VDiffBelowRefPins_gang0");

        testPins.Erase();
        testRefPins.Erase();

        switch(pinStrategy) {
            case NonDiffPins:
                testPins = NonDiffPins_gang0;
                break;
            case VDiffBelowPins:
            case VDiffWithDmmPins:
                testPins = VDiffBelowPins_gang0;
                testRefPins = VDiffBelowRefPins_gang0;
                break;
            default: // should not reach here
                VERBOSE_TEXT(std::cout << "Unreasonable pin strategy usage." << std::endl);
                break;
        }
    }

    // -----------------------------------------------------------------------------------
    void LevelsPinGroupSupport(PinML testPins, const std::string& name)
    {
        ::Levels* levels(nullptr);
        BaseSymbol *symb = TR_FindSymbol(name.c_str());
        if (symb != NULL) {
            if (symb->GetType() == EV_LEVELS) {
                 levels = static_cast<::Levels*>(symb);
            }
        }

        if (levels != nullptr) {
            // std::cout << "levels: " << levels->GetName() << std::endl;
            std::ostringstream stm;
            utl_IPinML ipins = UTL_GetInternalPinML(testPins);
            ipins.DisableInvalidPins();
            unsigned cnt(0);
            utl_IPinMLIter piter = (ipins.Begin());
            SITE firstSite((*piter).GetSite());
            for (; !piter.End(); ++piter) {
                if (firstSite == (*piter).GetSite()) {
                    if (cnt) {
                        stm << "+";
                    }
                    stm << (*piter).GetPinName();
                    ++cnt;
                }
            }
            // std::cout << "pin string: " << stm.str() << std::endl;
            int numColumns = levels->GetNumOfColumns();
            for (int col(0); col < numColumns; ++ col) {
                // std::cout << "col: " << col << std::endl;
                // std::cout << "old pinGroup: (" << levels->GetPinGroupStr(col) << ")" << std::endl;
                levels->ChangePinGroup(col, stm.str().c_str());
                // std::cout << "new pinGroup: " << levels->GetPinGroupStr(col) << std::endl;
            }
        }
    }
}

// -----------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
    PrintTestName();

    doNotRunHUT = false;  // initialze back to false for opvar changes.

    const char* pnumBrds(getenv("vi100NumBoards"));
    const char* pnumSites(getenv("vi100NumSites"));
    const char* pgangNum(getenv("vi100GangNum"));

    if (pnumBrds)
        vi100NumBoards = atoi(pnumBrds);
    else
        vi100NumBoards = intVar("AdapterBoardCheck_NumBoards");

    if (pnumSites)
        vi100NumSites = atoi(pnumSites);
    else
        vi100NumSites = intVar("AdapterBoardCheck_NumSites");

    if (pgangNum)
        vi100GangNum = atoi(pgangNum);
    else
        vi100GangNum = intVar("AdapterBoardCheck_GangNum");

    // For the Adapterboard test the header information needs to come after boards, sites, and gang are set as global variables.
    PrintTestHeaderInformation();

    const int MAX_BRDS_TO_USE(2);
    int numVi10016Brds(0);
    int numVi10032Brds(0);
    int cnt(0);
    Core::Resource allRsrcs("AllSystemResources");
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        if (cnt < MAX_BRDS_TO_USE) {
            Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
            Core::InstrumentId const &id(iInfo.getId());
            const std::string &partNum(id.partNum());
            const std::string &varNum(id.variationId());
            // const std::string &revNum(id.revisionId());
            // std::cout<<"  Slot: " << rItr.getSlotId() << " partNum: " << partNum << " varNum: " << varNum << std::endl;
            if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) == 0) {
                ++numVi10016Brds;
                ++cnt;
            }
            else if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) == 0) {
                ++numVi10032Brds;
                ++cnt;
            }
        }
    }

    if (cnt == 0) {
        std::cout << "Skipping HUT run, no VI100 boards found." << std::endl;
        doNotRunHUT = true;
        return;
    }

    int maxSitesToTest(0);
    int maxBrdsToTest(0);
    if (numVi10016Brds) {
        if (vi100NumBoards < MAX_BRDS_TO_USE) {
            maxSitesToTest = 2;
            maxBrdsToTest = 1;
        }
        else if(numVi10016Brds >= MAX_BRDS_TO_USE) { // can either be 1 or 2 vi100_16 brds
            maxSitesToTest = 4;
            maxBrdsToTest = 2;
        }
        else if (numVi10032Brds) {
            maxSitesToTest = 4;
            maxBrdsToTest = 2;
        }
        else {
            maxSitesToTest = 2;
            maxBrdsToTest = 1;
        }
    }
    else if (numVi10032Brds >= MAX_BRDS_TO_USE) { // can either be 1 or 2 vi100_32 brds
        if (vi100NumBoards < MAX_BRDS_TO_USE) {
            maxSitesToTest = 8;
            maxBrdsToTest = 1;
        }
        else {
            maxSitesToTest = 8;
            maxBrdsToTest = 2;
        }
    }
    else { // single vi100_32
        // PinSharingBenchmark has 1board 8sites adapterboard, but BasicBenchmark does not
        maxSitesToTest = 8;
        maxBrdsToTest = 1;
    }

    std::cout << "maxBrdsToTest: " << maxBrdsToTest << " maxSitesToTest: " << maxSitesToTest << std::endl;
    if (vi100NumBoards > maxBrdsToTest) {
        std::cout << "Skipping HUT run, Too many boards requested. Requested boards: " << vi100NumBoards << " detected boards: " << maxBrdsToTest << std::endl;
        doNotRunHUT = true;
        return;
    }

    if (vi100NumSites > maxSitesToTest) {
        std::cout << "Skipping HUT run, Too many sites requested than resources available. Requested sites: " << vi100NumSites << " supported sites: " << maxSitesToTest << std::endl;
        doNotRunHUT = true;
        return;
    }

    if((numVi10032Brds == MAX_BRDS_TO_USE) && (MAX_BRDS_TO_USE == vi100NumBoards) && (numVi10016Brds != MAX_BRDS_TO_USE) && (4 == vi100NumSites)) {
        std::cout << "Skipping HUT run, Do not need to test VI100_32 (2 boards) with 4 sites." << std::endl;
        doNotRunHUT = true;
        return;
    }

    std::string defaultLB("brd1_1site_gang0");  // safe adapterboard to load in case a selected adapterboard has insufficient resources.

    std::stringstream needAdapterboard;
    needAdapterboard << "brd" << vi100NumBoards <<"_" << vi100NumSites << "site_gang" << vi100GangNum;
    // std::cout << "needAdapterboard: " << needAdapterboard.str() << std::endl;

    const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard.str().c_str());
    CHECK(desiredAdapterboard.Valid());
    if ( !desiredAdapterboard.Valid() ) {
        doNotRunHUT = false;
        VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
        SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
        return;
    }

    bool validAdapterboard = SetActiveAdapterboard(needAdapterboard.str().c_str());
    if (!validAdapterboard) {
        doNotRunHUT = false;
        VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
        SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
        return;
    }

    // Note: static ganging is being used and the PinType used by the adapterboard will determine ganging.
    // FIXME need to figure out how to support dynamic ganging testing. Focus on SetConfig and SetConfigIndependent APIs.

    UT_DEBUG::displayPins(TestProgram::GetActiveAdapterboard().GetPinList());

    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Set Act_Settle
    ActiveSettleControl::GetInstance().SetIsUnitTestProgram(true);  // Tell the class this is coming from an HUT (not to be used for FUT or PUT).
#endif

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
    LTXC::VI100_SUP_LIB::enableCalBypass();

    // override LB_PRESENT because HUT doesn't test with a loadboard
    VI100_CommonUtil::LbPresentBypass(vi100Rsrcs);

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
        }
    }
#endif
}

//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_16 ("SEG1-VIC-1855-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    VERBOSE_TEXT(std::cout << "Minimum FPGA Revisions" << std::endl);
    CPIn_FpgaRevMin.Display();
    VIC_FpgaRevMin_16.Display();
    VIC_FpgaRevMin_32_SEG1.Display();
    VIC_FpgaRevMin_32_SEG2.Display();
    VERBOSE_TEXT(std::cout << std::endl);

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    // for each installed VI100_PN
    VERBOSE_TEXT(std::cout << "Actual FPGA Revisions" << std::endl);
    const utl_IPinML iPinML = UTL_GetInternalPinML(testPins);
    Core::SitelessHwResource sitelessPinRsrc(iPinML.GetFilteredTesterBusResource()); // NOTE: use site less resource in case site(s) is(are) disable in the first HUT run
    for (Core::SlotRsrcIter i_slot(sitelessPinRsrc); !i_slot.atEnd(); ++i_slot)
    {
        IntS slot = i_slot.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        bool isVI100_16(instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16); // true: VI100_16, false: VI100_32
        BoolS slotValid(false);
        BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
        int instr_at_slot = brdInfo.PartNumber;
        CHECK_EQUAL(true, slotValid);

        // Display the board information similar to the way it appears in the cmiService log
        Core::InstrumentInfo const &iInfo(i_slot.getInstrInfo());
        std::cout << "  " << iInfo << ", PN# " << brdInfo.Prefix << "-" << brdInfo.PartNumber << ", SN# " << brdInfo.SerialNumber << ", VRev " << brdInfo.Variation << "." << brdInfo.Revision << std::endl;

        // For HW VI100_32 -02 version, VI100_16 -05 version, Measure Ovf/Uvf Alarm test should be skipped.
        if ((isVI100_16 && brdInfo.Variation == 5) || (!isVI100_16 && brdInfo.Variation == 2))
            isVi100_32v2_16v5 = true;

        {
            using namespace SEG0::CPIN;
            Core::RegisterBus &cpinRegBus(instr->getRegisterBusByName(SegmentInfo::CPIN_SEG_NAME));
            SegmentInfo::CacheCpinSegRegisterBus(slot, cpinRegBus);
            reg.setRegisterBus(cpinRegBus);
            const uint32_t cpinFpgaRev(reg.read(FPGA_REV));

            // Display and check the CPIn FPGA Rev info
            FpgaRev CPIn_FpgaRev("CPIn FPGA Revision",
                                 ((cpinFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            CPIn_FpgaRev.Display(slot);
            CHECK(CPIn_FpgaRev >= CPIn_FpgaRevMin);
        }

        {
            using namespace SEG1::VIC;
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG1_NAME));
            SegmentInfo::CacheVicSeg1RegisterBus(slot, vicRegBus);
            reg.setRegisterBus(vicRegBus);
            regBusForTraceMark = &vicRegBus;
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName(isVI100_16 ? "SEG1-VIC-1855-FPGA Revision" : "SEG1-VIC-1854-FPGA Revision");

            // Display and check the VIC FPGA Rev info
            FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            VIC_FpgaRev.Display(slot);
            CHECK(VIC_FpgaRev >= (isVI100_16 ? VIC_FpgaRevMin_16 : VIC_FpgaRevMin_32_SEG1));
        }

        {
            // for VI100_32 Segment2
            if (!isVI100_16) {
                using namespace SEG1::VIC; // register FPGA_REV has the same name and address in segment1 and segment2
                Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG2_NAME));
                reg.setRegisterBus(vicRegBus);
                const uint32_t vicFpgaRev(reg.read(FPGA_REV));
                std::string vicFpgaRevName("SEG2-VIC-1854-FPGA Revision");

                // Display and check the VIC FPGA Rev info
                FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                    ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

                VIC_FpgaRev.Display(slot);
                CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                if (VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2) {
                    // Disable Act_Settle
                    ACT_SETTLE_Changed = true;
                    ActiveSettleControl::GetInstance().SetActiveSettle(0);
                }
#endif
            }
        }
    }
}

//------------------------------------------------------------------------------
// Setup high voltage. Report an error if the setup fails.
// Note: This test must be executed after the LoadBoardCheck and before any test that needs to produce high voltage and it must not be bypassed.
//------------------------------------------------------------------------------
TEST(HighVoltageSetup)
{
    PrintTestName();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());

    bool ret = true;
    bool EnableHighVoltageOverride(true);
    bool EnableHighVoltageOverrideStatusCheck(false);
    int HVPowerUpDelay_us(2000000);
    int HVPowerDownDelay_us(5000);
    CHECK((ret = hvHelper.Setup(reg, EnableHighVoltageOverride, HVPowerUpDelay_us, HVPowerDownDelay_us, EnableHighVoltageOverrideStatusCheck, verboseLevel() >= 5)));
    if (!ret) {
        VERBOSE_TEXT(std::cout << "The SoftwareHighVoltageOverride failed and HV testing will be skipped." << std::endl);
    }
}

TEST(EnableSimTrace)
{
    if (doNotRunHUT) {
        // std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    enableSimTrace = false;
    PrintTestName();
    enableSimTrace = true;
    std::cout << "SimTrace has been enabled!\n";

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    if (regBusForTraceMark == NULL)
    {
        const utl_IPinML iPinML = UTL_GetInternalPinML(testPins);
        Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(pinRsrc); !slotItr.atEnd(); ++slotItr) {
            IntS slot = slotItr.getSlotId();
            Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName("Seg1"));
            regBusForTraceMark = &vicRegBus;
        }
    }
}

// -----------------------------------------------------------------------------------
// No-Op test to cause test infrastructure initialization so TTR APIs show their actual time
// Cannot disable this test.  Needs to be the first test ran that uses StartTest.
TEST(NoOp)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);
    auto NoOp = [](PinSetupStruct pinStruct){  };
    StartTest("TC.NoOp.1, NoOp ", NonDiffPins, useFakeTime, NoOp);
}

// -----------------------------------------------------------------------------------
#if 0
TEST(GangingConfig)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }
    bool useFakeTime(false);
}
#endif
// -----------------------------------------------------------------------------------

TEST(Force)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    PinSetupStruct pinStructForNonTest;
    pinStructForNonTest.pins    += testPins;
    pinStructForNonTest.refPins += testRefPins;

    bool useFakeTime(false);

    auto ForceDefault = [](PinSetupStruct pinStruct) {
        // reset forceI, forceV, vrange, irange, mvrange, vclamps and iclamps to default
        VI.Force(pinStruct.pins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID);
        VI.Force(pinStruct.pins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_FORCE_IRANGE  , VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
    };
    auto Force30uA_Irng50uA_MVrng5V_Vcl5V       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 30_uA, 50_uA,    5_V,   5_V,   -5_V, UTL_VOID       ); };
    auto Force0A_Irng5mA_MVrng2_5V_Vcl2_5V      = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I,   0_A,  5_mA,  2.5_V, 2.5_V, -2.5_V, UTL_VOID       ); };
    auto Force4V_Vrng5V_Irng50uA_Icl50uA        = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V,   4_V,   5_V,  50_uA, 50_uA, -50_uA, UTL_VOID       ); };
    auto Force0V_Vrng2_5V_Irng5mA_Icl5mA        = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V,   0_V, 2.5_V,   5_mA,  5_mA,  -5_mA, UTL_VOID       ); };
    auto Force0V_Vrng2_5V_Irng5mA_Icl5mA_Apply  = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V,   0_V, 2.5_V,   5_mA,  5_mA,  -5_mA, VI_FORCE_APPLY ); };
    auto Force0V_Vrng2_5V_Irng5mA_Icl5mA_Remove = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V,   0_V, 2.5_V,   5_mA,  5_mA,  -5_mA, VI_FORCE_REMOVE); };

    StartTest("TC.F_SP.1, From default;  Do VI.Force(pins, FI, 30uA, 50uA, 5V, 5, -5, UTL_VOID)",
                          NonDiffPins, useFakeTime, Force30uA_Irng50uA_MVrng5V_Vcl5V      , ForceDefault                          );
    StartTest("TC.F_SP.2, From state resulting from the prior scenario; Do VI.Force(pins, FI, 0, 5mA, 2.5V, 2.5, -2.5, UTL_VOID)",
                          NonDiffPins, useFakeTime, Force0A_Irng5mA_MVrng2_5V_Vcl2_5V    , Force30uA_Irng50uA_MVrng5V_Vcl5V       );
    StartTest("TC.F_SP.3, From default; Do VI.Force(pins, FV, 4, 5, 50uA, 50uA, -50uA, UTL_VOID)",
                          NonDiffPins, useFakeTime, Force4V_Vrng5V_Irng50uA_Icl50uA       , ForceDefault                          );
    StartTest("TC.F_SP.4, From state resulting from the prior scenario; Do VI.Force(pins, FV, 0, 2.5, 5mA, 5mA, -5mA, UTL_VOID)",
                          NonDiffPins, useFakeTime, Force0V_Vrng2_5V_Irng5mA_Icl5mA       , Force4V_Vrng5V_Irng50uA_Icl50uA       );
    StartTest("TC.F_SP.5, No-Op: From prior state do VI.Force(pins, VI_FORCE_V, 0, 2.5, 5mA, 5mA, -5mA, VI_FORCE_REMOVE)",
                          NonDiffPins, useFakeTime, Force0V_Vrng2_5V_Irng5mA_Icl5mA_Remove, Force0V_Vrng2_5V_Irng5mA_Icl5mA       );
    // Isolate Gate On and Connect Remote components of the execution time based on state from the prior scenario
    StartTest("TC.F_SP.6, From prior state do VI.Force(pins, VI_FORCE_V, 0, 2.5, 5mA, 5mA, -5mA, VI_FORCE_APPLY)",
                          NonDiffPins, useFakeTime, Force0V_Vrng2_5V_Irng5mA_Icl5mA_Apply , Force0V_Vrng2_5V_Irng5mA_Icl5mA_Remove);
    // Isolate Gate Off LoZ and Disconnect components of the execution time based on state from the prior scenario
    StartTest("TC.F_SP.7, From prior state do VI.Force(pins, VI_FORCE_V, 0, 2.5, 5mA, 5mA, -5mA, VI_FORCE_REMOVE)",
                          NonDiffPins, useFakeTime, Force0V_Vrng2_5V_Irng5mA_Icl5mA_Remove, Force0V_Vrng2_5V_Irng5mA_Icl5mA_Apply );

    // restore to default state
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);
    VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
    VI.EnableAutomaticRails(testPins);
}

// same as TEST(MCL) in viVi100BenchmarkHUTLIB.cpp
TEST(MCL)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    PinSetupStruct pinStructForNonTest;
    pinStructForNonTest.pins    += testPins;
    pinStructForNonTest.refPins += testRefPins;

    bool useFakeTime(false);

    // auto ForceCurrentDefault                   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 2.5V); };
    auto LevelForceCurrentDefault                 = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefault"); };
    // auto ForceCurrentDefaultAndMVRng100V       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 100.0V, 2.5V, -2.5V, UTL_VOID); };
    auto LevelForceCurrentDefaultAndMVRng100V     = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndMVRng100V"); };
    // auto ForceCurrentDefaultAndMVRng2_5V       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 2.5V, 2.5V, -2.5V, UTL_VOID); };
    auto LevelForceCurrentDefaultAndMVRng2_5V     = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndMVRng2_5V"); };
   //  auto ForceCurrentDefaultAndVclampMax46V    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 46V, -2.5V); };
    auto LevelForceCurrentDefaultAndVclampMax46V  = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndVclampMax46V"); };
    // auto ForceCurrentDefaultAndVclampMax1_5V   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 1.5V, -2.5V); };
    auto LevelForceCurrentDefaultAndVclampMax1_5V = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndVclampMax1_5V"); };
    // auto ForceCurrentDefaultAndVclamps1_5V     = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 1.5V); };
    auto LevelForceCurrentDefaultAndVclamps1_5V   = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndVclamps1_5V"); };
    // auto Force1_8                              = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 500nA, 500nA, 100V, -45V); };
    auto LevelForce_1_8                           = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_Force1_8"); };

    auto ForceCurrentDefault_1_1_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefault");
    };
    auto ForceCurrentDefaultAndMVRng100V_1_2_Presetup    = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 100.0_V, 2.5_V, -2.5_V, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndMVRng100V");
    };
    auto ForceCurrentDefaultAndMVRng100V_1_3_Presetup    = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 100.0_V, 2.5_V, -2.5_V, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndMVRng2_5V");
    };
    auto ForceCurrentDefault_1_4_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndVclampMax46V");
    };
    auto ForceCurrentDefaultAndVclampMax46V_1_5_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 46_V, -2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefault");
    };
    auto ForceCurrentDefault_1_6_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndVclamps1_5V");
    };
    auto ForceCurrentDefaultAndVclamps1_5V_1_7_Presetup  = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 1.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndVclampMax1_5V");
    };
    auto Force_1_8_Presetup                             = [](PinSetupStruct pinStruct) {
        VI.SetClampsI(pinStruct.pins, 0.0_A);
        VI.SetMeasureIRange(pinStruct.pins, 5_mA);
        VI.Force(pinStruct.pins, VI_FORCE_V, 1.5_V, 2.5_V, 0.5_A, 50_mA, -50_mA, UTL_VOID);
        VI.SetClampsI(pinStruct.pins, 0.0_A);
        VI.ForceV(pinStruct.pins, VI_FORCE_V, 0.0_V);
        VI.SetMeasureVRange(pinStruct.pins, 100_V); // Force3_8 will set the vclamps up to -45V, 100V; in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
        LevelsPinGroupSupport(pinStruct.pins, "Level_Force1_8");
    };

    // auto ForceVoltageDefault                  = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 5mA); };
    auto ForceVoltageDefaultAndMVRng2_5V         = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
                                                                             VI.SetMeasureVRange(pinStruct.pins, 2.5_V); }; // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    auto ForceVoltageDefaultAndMVRng50V          = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
                                                                             VI.SetMeasureVRange(pinStruct.pins, 50_V); };  // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    auto LevelForceVoltageDefault                = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefault"); };
    // auto ForceVoltageDefaultAndMIRng5mA       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 5mA, 5mA, -5mA, UTL_VOID); };
    auto LevelForceVoltageDefaultAndMIRng5mA     = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndMIRng5mA"); };
    // auto ForceVoltageDefaultAndMIRng50mA      = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 50mA, 5mA, -5mA, UTL_VOID); };
    auto LevelForceVoltageDefaultAndMIRng50mA    = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndMIRng50mA"); };
    // auto ForceVoltageDefaultAndIclampMax0A    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 0A, -5mA); };
    auto LevelForceVoltageDefaultAndIclampMax0A  = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndIclampMax0A"); };
    // auto ForceVoltageDefaultAndIclamps2_5mA   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 2.5mA); };
    auto LevelForceVoltageDefaultAndIclamps2_5mA = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndIclamps2_5mA"); };
    // auto ForceVoltageDefaultAndIclampMin0A    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 5mA, -0A); };
    auto LevelForceVoltageDefaultAndIclampMin0A  = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndIclampMin0A"); };

    auto ForceVoltageDefault_2_1_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefault");
    };
    auto ForceVoltageDefaultAndMIRng5mA_2_2_Presetup     = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndMIRng5mA");
    };
    auto ForceVoltageDefaultAndMIRng5mA_2_3_Presetup     = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndMIRng50mA");
    };
    auto ForceVoltageDefaultAndMIRng5mA_2_4_Presetup     = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMax0A");
    };
    auto ForceVoltageDefault_2_5_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclamps2_5mA");
    };
    auto ForceVoltageDefault_2_6_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMin0A");
    };
    auto ForceVoltageAndCurrentDefault_2_7_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndMIRng50mA");
    };
    auto ForceVoltageAndCurrentDefault_2_8_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMax0A");
    };
    auto ForceVoltageAndCurrentDefault_2_9_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclamps2_5mA");
    };
    auto ForceVoltageAndCurrentDefault_2_10_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMin0A");
    };

    // TC.MCL_SP.1.x ========================================================================================================================
    // Same as TF.F.3.x except testing Levels Object to do the Force instead of the API.
    // TC.MCL_SP.1.1, API: VI.Force, Port: A
    // Force FI No-Op #1: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.1, Force FI -> No-Op #1", NonDiffPins, useFakeTime, LevelForceCurrentDefault, ForceCurrentDefault_1_1_Presetup);

    // TC.MCL_SP.1.2, API: VI.Force, Port: A
    // Force FI No-Op #2: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 100.0, 2.5, -2.5, UTL_VOID)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.2, Force FI -> No-Op #2", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndMVRng100V, ForceCurrentDefaultAndMVRng100V_1_2_Presetup);

    // TC.MCL_SP.1.3, API: VI.Force, Port: A
    // Force FI only change MVrange: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5, 2.5, -2.5, UTL_VOID)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.3, Force FI -> MVrange only change", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndMVRng2_5V, ForceCurrentDefaultAndMVRng100V_1_3_Presetup);

    // TC.MCL_SP.1.4, API: VI.Force, Port: A
    // Force FI only change VclampMax (increase to be > 45): From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 46, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax change will cause RAIL_REF to become EN100 RailVmax RAIL_REF.POS changed and RailVmin unchanged.
    ForceVoltageDefaultAndMVRng50V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.4, Force FI -> VclampMax only change(increase)", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndVclampMax46V, ForceCurrentDefault_1_4_Presetup);

    // TC.MCL_SP.1.5, API: VI.Force, Port: A
    // Force FI only change VclampMax (decrease to be < 45): From default + gate on state + VI.Force(pins, VI_FORCE_I, 0, 0.005, 46, -2.5); call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax change will cause RAIL_REF to become EN100 disabled, RailVmax RAIL_REF.POS changed and RailVmin unchanged.
    ForceVoltageDefaultAndMVRng50V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.5, Force FI -> VclampMax only change(decrease)", NonDiffPins, useFakeTime, LevelForceCurrentDefault, ForceCurrentDefaultAndVclampMax46V_1_5_Presetup);

    // TC.MCL_SP.1.6, API: VI.Force, Port: A
    // Force FI only change both Vclamps: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS changed and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.6, Force FI -> both Vclamps change", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndVclamps1_5V, ForceCurrentDefault_1_6_Presetup);

    // TC.MCL_SP.1.7, API: VI.Force, Port: A
    // Force FI only change VclampMin: From default + gate on state + VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5); call VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS unchanged and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.7, Force FI -> VclampMin only change", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndVclampMax1_5V, ForceCurrentDefaultAndVclamps1_5V_1_7_Presetup);

    // TC.MCL_SP.1.8, API: VI.Force, Port: A
    // Force FI downgrade Irng: From default + gate on + preSetup shown in cell note; do testSetup shown in cell note.
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS unchanged and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL_SP.1.8, Force FI -> Downgrade Irng", NonDiffPins, useFakeTime, LevelForce_1_8, Force_1_8_Presetup);

    // TC.MCL_SP.2.x ========================================================================================================================
    // Same as TF.F.4.x except testing Levels Object to do the Force instead of the API.
    // TC.MCL_SP.2.1, API: VI.Force, Port: A
    // Force FV No-Op #1: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005)
    StartTest("TC.MCL_SP.2.1, Force FV -> No-Op #1", NonDiffPins, useFakeTime, LevelForceVoltageDefault, ForceVoltageDefault_2_1_Presetup);

    // TC.MCL_SP.2.2, API: VI.Force, Port: A
    // Force FV No-Op #2: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0.005, -0.005, UTL_VOID)
    StartTest("TC.MCL_SP.2.2, Force FV -> No-Op #2", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndMIRng5mA, ForceVoltageDefaultAndMIRng5mA_2_2_Presetup);

    // TC.MCL_SP.2.3, API: VI.Force, Port: A
    // Force FV only change MIrange: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.050, 0.005, -0.005, UTL_VOID)
    StartTest("TC.MCL_SP.2.3, Force FV -> MIrange only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndMIRng50mA, ForceVoltageDefaultAndMIRng5mA_2_3_Presetup);

    // TC.MCL_SP.2.4, API: VI.Force, Port: A
    // Force FV only change IclampMax: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0, -0.005)
    StartTest("TC.MCL_SP.2.4, Force FV -> IclampMax only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMax0A, ForceVoltageDefaultAndMIRng5mA_2_4_Presetup);

    // TC.MCL_SP.2.5, API: VI.Force, Port: A
    // Force FV only change both Iclamps: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.0025)
    StartTest("TC.MCL_SP.2.5, Force FV -> both Iclamps change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclamps2_5mA, ForceVoltageDefault_2_5_Presetup);

    // TC.MCL_SP.2.6, API: VI.Force, Port: A
    // Force FV only change IclampMin: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0)
    StartTest("TC.MCL_SP.2.6, Force FV -> IclampMin only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMin0A, ForceVoltageDefault_2_6_Presetup);

    // TC.MCL_SP.2.7, API: VI.Force, Port: A
    // Force FI to FV & only change MIrange: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.050, 0.005, -0.005, UTL_VOID)
    StartTest("TC.MCL_SP.2.7, Force FI -> FV & MIrange only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndMIRng50mA, ForceVoltageAndCurrentDefault_2_7_Presetup);

    // TC.MCL_SP.2.8, API: VI.Force, Port: A
    // Force FI to FV & only change IclampMax: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0, -0.005)
    StartTest("TC.MCL_SP.2.8, Force FI -> FV & IclampMax only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMax0A, ForceVoltageAndCurrentDefault_2_8_Presetup);

    // TC.MCL_SP.2.9, API: VI.Force, Port: A
    // Force FI to FV & only change both Iclamps: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.0025)
    StartTest("TC.MCL_SP.2.9, Force FI -> FV & both Iclamps change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclamps2_5mA, ForceVoltageAndCurrentDefault_2_9_Presetup);

    // TC.MCL_SP.2.10, API: VI.Force, Port: A
    // Force FI to FV & only change IclampMin: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0)
    StartTest("TC.MCL_SP.2.10, Force FI -> FV & IclampMin only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMin0A, ForceVoltageAndCurrentDefault_2_10_Presetup);

    // restore to default state
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);
    VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
    VI.EnableAutomaticRails(testPins);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
}

TEST(SyncSSite)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    } // If the maxSitesToTest or maxBrdsToTest does not match the hardware status, return directly.

    // Load adapterboard
    StringS originalActiveAdapterboardName = TestProg.GetActiveAdapterboard().GetName();
    {
        std::string defaultLB("brd1_1site_gang0");  // safe adapterboard to load in case a selected adapterboard has insufficient resources.

        std::stringstream needAdapterboard;
        needAdapterboard << originalActiveAdapterboardName << "_SSS";
        // need to change to SyncSSite adapterboards (with _SSS)
        std::cout << "needAdapterboard: " << needAdapterboard.str() << std::endl;

        const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard.str().c_str());
        CHECK(desiredAdapterboard.Valid());
        if ( !desiredAdapterboard.Valid() ) {
            VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
            SetActiveAdapterboard(originalActiveAdapterboardName);  // Set back to the original adapterboard so we can proceed the next block.
            return;
        }

        bool validAdapterboard = SetActiveAdapterboard(needAdapterboard.str().c_str());
        if (!validAdapterboard) {
            VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
            SetActiveAdapterboard(originalActiveAdapterboardName);  // Set back to the original adapterboard so we can proceed the next block.
            return;
        }

        // Note: static ganging is being used and the PinType used by the adapterboard will determine ganging.
        // FIXME need to figure out how to support dynamic ganging testing. Focus on SetConfig and SetConfigIndependent APIs.

        UT_DEBUG::displayPins(TestProgram::GetActiveAdapterboard().GetPinList());

        const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register& reg(hwc.getRegister());

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // Set Act_Settle
        ActiveSettleControl::GetInstance().SetIsUnitTestProgram(true);  // Tell the class this is coming from an HUT (not to be used for FUT or PUT).
#endif

        // FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
        LTXC::VI100_SUP_LIB::enableCalBypass();

        // override LB_PRESENT because HUT doesn't test with a loadboard
        VI100_CommonUtil::LbPresentBypass(vi100Rsrcs);

#ifdef XADC_AMUX_GND
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
            const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
            if (IsO2Variant(rsrcItem)) {
                reg.setResource(rsrcItem);
                reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
            }
        }
#endif
    }

    bool useFakeTime(false);
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);
    Sites allSites(NO_SITES);
    for(int ii(0); ii<numSites; ii++) {
        allSites += curSites[ii];
    }

    // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("MySyncTable");
    VERBOSE_CHECK(setupObjects.Valid());
    const StringS syncRefMeasure("MySyncRefMeasure");
    const StringS syncRefSource ("MySyncRefSource");
    const PinML   trigPinMeasure("trigpin1");
    const PinML   trigPinSource ("trigpin2");
    constexpr double invalidMeasureValue(888.77e-3);
    constexpr double stepTrigInterval(300.0e-6);
    constexpr double delayTime(2e-6);
    constexpr double timeout(9000 * 1e-6);
    constexpr double bandWidth(40e3);
    const bool GenerateSystemTriggersUsingSEQ(boolVar("GenerateSystemTriggersUsingSEQ"));

    PinML testAllPins;
    PinML testAllRefPins;
    GetPinsFromStrategy(NonDiffPins, testAllPins, testAllRefPins);

    for (bool usingUnsharedPins : {true, false}) {
        if (usingUnsharedPins) RunTime.SetActiveSites(SITE_1);

        // FvMvTrigger test using shared pins with Cpu Trigger
        {
            const VIMeasureTypeS testingMeasureType(VI_MEASURE_V);
            const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
            const StringS wfName("FvRamp1V");
            constexpr unsigned wfLoopCnt(3);
            constexpr unsigned wfSamples(16);
            constexpr double wfSampRate(500);
            constexpr double wfStartLv(1_V);
            constexpr double wfStopLv(3_V);
            constexpr unsigned numAvg(3);
            constexpr unsigned numSamples(48);
            constexpr double preForce(5_V);
            const double forceRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(preForce).GetRange());
            const double wfRange(forceRng);
            const double measRng(forceRng);
            constexpr double measDelay(2_ms);

            auto fvMvTriggerTest = [&] (PinSetupStruct pinStruct) {
                VI.SetInvalidMeasureValue(pinStruct.pins, invalidMeasureValue);
                VI.SetBandwidth(pinStruct.pins, bandWidth);
                VI.ForceV(pinStruct.pins, preForce);
                VI.DefineRampWaveform(wfName, pinStruct.pins, wfStartLv, wfStopLv, wfSamples, VI_FORCE_V);
                VI.SetWaveformRange(wfName, wfRange);
                VI.SetWaveformSampleRate(wfName, wfSampRate);
                VI.SetWaveformLoopCount(wfName, wfLoopCnt);
                VI.LoadWaveform(wfName);
                VI.SelectWaveform(wfName, pinStruct.pins);
                VI.PrepareWaveform();
                VI.Gate(pinStruct.pins, VI_GATE_ON);
                VI.Wait(pinStruct.pins); // give time for preForce to stabilize before awg start
                VI.SetTimeout(GetAcqTime(numSamples, numAvg, measDelay, false) + measDelay);
                VI.ClearMeasurements(pinStruct.pins);
                VI.StartMeasure(pinStruct.pins, testingMeasureType, testingMeasureMode, measRng, numSamples, measDelay, numAvg);
                VI.StartWaveform(pinStruct.pins);
                VI.Wait(pinStruct.pins);
                UnsignedM1D measCount;
                VI.ReadMeasureCount(pinStruct.pins, measCount, 0);
                FloatM2D resultM2D;
                VI.ReadMeasureSamples(pinStruct.pins, resultM2D, static_cast<FloatM2D>(UTL_VOID));
                VI.StopWaveform(pinStruct.pins);
                VI.DeleteWaveform(wfName);
                VI.SetTimeout(timeout);
                VI.Gate(pinStruct.pins, VI_GATE_OFF_LOZ);
                VI.Wait(pinStruct.pins);
            };
            auto preFvMvTriggerTest = [&] (PinSetupStruct pinStruct) {
                VI.SetInvalidMeasureValue(pinStruct.pins, VI100_DEF_INVALID_MEASURE_VALUE);
                VI.SetBandwidth(pinStruct.pins, VI100_DEF_BANDWIDTH);
                VI.SetTimeout(VI100_DEF_TIMEOUT);
                VI.Force(pinStruct.pins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
                VI.SetMeasureVRange(pinStruct.pins, VI100_DEF_MEASURE_VRANGE);
                VI.SetRailsV(pinStruct.pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
                VI.EnableAutomaticRails(pinStruct.pins);
                VI.InitializeMeasure(pinStruct.pins);
            };

            // TC.SSS_SP.1, FvMvTriggerCpu
            StartTest(usingUnsharedPins ? "TC.SSS.1, FvMvTriggerCpu" : "TC.SSS_SP.1, FvMvTriggerCpu", NonDiffPins, useFakeTime, fvMvTriggerTest, preFvMvTriggerTest);

            // restore defaults
            VI.SetInvalidMeasureValue(testAllPins, VI100_DEF_INVALID_MEASURE_VALUE);
            VI.SetBandwidth(testAllPins, VI100_DEF_BANDWIDTH);
            VI.SetTimeout(VI100_DEF_TIMEOUT);
            VI.Force(testAllPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
            VI.SetMeasureVRange(testAllPins, VI100_DEF_MEASURE_VRANGE);
            VI.SetRailsV(testAllPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
            VI.EnableAutomaticRails(testAllPins);
            VI.InitializeMeasure(testAllPins);
        }

        // FiMiTrigger test using shared pins with VI_TRIGGER_START
        {
            const VIMeasureTypeS testingMeasureType(VI_MEASURE_I);
            const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
            const VITriggerTypeS trigType(VI_TRIGGER_START);
            const StringS wfName("FiRamp30uA");
            constexpr unsigned wfLoopCnt(4);
            constexpr unsigned wfSamples(32);
            constexpr double wfSampRate(10.0e3);
            constexpr double wfStartLv(40_uA);
            constexpr double wfStopLv(30_uA);
            constexpr unsigned numAvg(9);
            constexpr unsigned numSamples(128);
            constexpr double preForce(50_uA);
            const double forceRng(LTXC::VI100_SUP_LIB::HwMIRangeInfo(preForce).GetRange());
            const double wfRange(forceRng);
            const double measRng(forceRng);
            constexpr double measDelay(100_us);
            constexpr double resistor(100.0e3); // 100k Ohm
            const double vClamps(fabs(preForce * resistor));
            const double measVRng(vClamps);

            auto fiMiTriggerStartTest = [&] (PinSetupStruct pinStruct) {
                VI.SetInvalidMeasureValue(pinStruct.pins, invalidMeasureValue);

                std::vector<pair<int, pair<int, int>>> segMap;
                std::set<int> insertChannelIndex;
                const utl_IPinML ipins(UTL_GetInternalPinML(pinStruct.pins));
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    const utl_PinSRec &pinSRec = *pinIter;
                    const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
                    const int slotId = rsrcItem.getSlotId();
                    const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
                    const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
                    if (0 == insertChannelIndex.count(pinSRec.GetPinIndex())) {
                        insertChannelIndex.insert(pinSRec.GetPinIndex());
                        segMap.push_back({pinSRec.GetPinIndex(), std::make_pair(segment, slotId)});
                    }
                }

                std::set<int> usedChannelIndex;
                for (int index(0); index < segMap.size(); index++) {
                    if (0 == usedChannelIndex.count(index)) {
                        std::set<pair<int, int>> usedSeg;
                        usedSeg.insert(segMap[index].second);
                        PinML testPins(pinStruct.pins[segMap[index].first]);
                        usedChannelIndex.insert(index);
                        // find channels in other segments
                        for (int channelIter(index + 1); channelIter < segMap.size(); channelIter++) {
                            if (0 == usedSeg.count(segMap[channelIter].second) && 0 == usedChannelIndex.count(channelIter)) {
                                usedSeg.insert(segMap[channelIter].second);
                                testPins += pinStruct.pins[segMap[channelIter].first];
                                usedChannelIndex.insert(channelIter);
                            }
                        }
                        const unsigned& numTestPins(testPins.GetNumPins());

                        if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }

                        VI.ForceI(testPins, preForce);
                        VI.SetMeasureVRange(testPins, measVRng);
                        VI.SetClampsV(testPins, vClamps, -vClamps);
                        VI.SetBandwidth(testPins, bandWidth);
                        VI.DefineRampWaveform(wfName, testPins, wfStartLv, wfStopLv, wfSamples, VI_FORCE_I);
                        VI.SetWaveformRange(wfName, wfRange);
                        VI.SetWaveformSampleRate(wfName, wfSampRate);
                        VI.SetWaveformLoopCount(wfName, wfLoopCnt);
                        VI.LoadWaveform(wfName);

                        VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure);
                        VI.ConnectSourceTrigger(testPins, trigType, syncRefSource);
                        VI.SelectWaveform(wfName, testPins);
                        VI.PrepareWaveform();
                        VI.Gate(testPins, VI_GATE_ON);
                        VI.Wait(testPins); // give time for preForce to stabilize before awg start

                        VI.ClearMeasurements(testPins);
                        VI.StartMeasure(testPins, testingMeasureType, testingMeasureMode, measRng, numSamples, measDelay, numAvg);
                        VI.StartWaveform(testPins);
                        TIME.Wait(delayTime);// give time for awg to start and stabilize before triggering measure, the FW requested minimum delay = 2us

                        TriggerGenerator trigGen(trigPinMeasure, trigPinSource, wfSamples, stepTrigInterval, syncRefMeasure, syncRefSource);
                        trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);

                        const double runningTime(max(1.0 / wfSampRate * numSamples, GetAcqTime(numSamples, numAvg, measDelay, false)));
                        VI.SetTimeout(runningTime);
                        VI.Wait(testPins);
                        UnsignedM1D measCount;
                        VI.ReadMeasureCount(testPins, measCount, 0);
                        FloatM2D resultM2D;
                        VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID));

                        VI.StopWaveform(testPins);
                        VI.DeleteWaveform(wfName);
                        VI.DisconnectMeasureTrigger(testPins, trigType);
                        VI.DisconnectSourceTrigger(testPins, trigType);
                        VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                        VI.Wait(testPins);
                        if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }
                    }
                }
            };
            auto preFiMiTriggerStartTest = [&] (PinSetupStruct pinStruct) {
                VI.SetInvalidMeasureValue(pinStruct.pins, VI100_DEF_INVALID_MEASURE_VALUE);
                VI.SetTimeout(VI100_DEF_TIMEOUT);
                VI.SetBandwidth(pinStruct.pins, VI100_DEF_BANDWIDTH);
                VI.Force(pinStruct.pins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID);
                VI.Force(pinStruct.pins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
                VI.SetMeasureVRange(pinStruct.pins, VI100_DEF_MEASURE_VRANGE);
                VI.SetRailsV(pinStruct.pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
                VI.EnableAutomaticRails(pinStruct.pins);
                VI.InitializeMeasure(pinStruct.pins);
            };

            // TC.SSS_SP.2, FiMiTriggerStart
            StartTest(usingUnsharedPins ? "TC.SSS.2, FiMiTriggerStart" : "TC.SSS_SP.2, FiMiTriggerStart", NonDiffPins, useFakeTime, fiMiTriggerStartTest, preFiMiTriggerStartTest);

            // restore defaults
            VI.SetInvalidMeasureValue(testAllPins, VI100_DEF_INVALID_MEASURE_VALUE);
            VI.SetTimeout(VI100_DEF_TIMEOUT);
            VI.SetBandwidth(testAllPins, VI100_DEF_BANDWIDTH);
            VI.Force(testAllPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID);
            VI.Force(testAllPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
            VI.SetMeasureVRange(testAllPins, VI100_DEF_MEASURE_VRANGE);
            VI.SetRailsV(testAllPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
            VI.EnableAutomaticRails(testAllPins);
            VI.InitializeMeasure(testAllPins);
        }

        // FvMivdiffTrigger test using shared pins with VI_TRIGGER_STEP
        {
            const VIMeasureTypeS testingMeasureType(VI_MEASURE_I_VDIFF);
            const VIMeasureModeS testingMeasureMode(VI_MEASURE_SAMPLES);
            const VITriggerTypeS trigType(VI_TRIGGER_STEP);
            const StringS wfName("FvTriangle1V");
            constexpr unsigned wfLoopCnt(3);
            constexpr unsigned wfSamples(16);
            constexpr double wfSampRate(5.0e3);
            constexpr double wfStartLv(1_V);
            constexpr double wfPeakLv(3_V);
            constexpr unsigned numAvg(20);
            constexpr unsigned numSamples(48);
            constexpr unsigned numVISamples(numSamples * 2);
            constexpr double resistor(100.0e3); // 100k Ohm
            constexpr double force0V(0.0);
            constexpr double preForce(4_V);
            const double fvRng(LTXC::VI100_SUP_LIB::HwMVRangeInfo(preForce).GetRange());
            const double forceI(preForce / resistor);
            const double miRng(LTXC::VI100_SUP_LIB::HwMIRangeInfo(forceI).GetRange());
            const double clampMax(miRng);
            const double clampMin(-miRng);
            const double wfRng(fvRng);
            constexpr double mvdRng(3.0);
            constexpr double measDelay(20_us);
            const VIAccuracyS accuracy(VI_ACCURACY_LOW);

            auto fvMivdiffTriggerTest = [&] (PinSetupStruct pinStruct) {
                VI.SetAccuracy(pinStruct.pins, accuracy);
                VI.SetInvalidMeasureValue(pinStruct.pins, invalidMeasureValue);

                std::vector<pair<int, pair<int, int>>> segMap;
                std::set<int> insertChannelIndex;
                const utl_IPinML ipins(UTL_GetInternalPinML(pinStruct.pins));
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    const utl_PinSRec &pinSRec = *pinIter;
                    const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
                    const int slotId = rsrcItem.getSlotId();
                    const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
                    const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
                    if (0 == insertChannelIndex.count(pinSRec.GetPinIndex())) {
                        insertChannelIndex.insert(pinSRec.GetPinIndex());
                        segMap.push_back({pinSRec.GetPinIndex(), std::make_pair(segment, slotId)});
                    }
                }

                std::set<int> usedChannelIndex;
                for (int index(0); index < segMap.size(); index++) {
                    if (0 == usedChannelIndex.count(index)) {
                        std::set<pair<int, int>> usedSeg;
                        usedSeg.insert(segMap[index].second);
                        PinML testPins(pinStruct.pins[segMap[index].first]);
                        PinML testRefPins(pinStruct.refPins[segMap[index].first]);
                        usedChannelIndex.insert(index);
                        // find channels in other segments
                        for (int channelIter(index + 1); channelIter < segMap.size(); channelIter++) {
                            if (0 == usedSeg.count(segMap[channelIter].second) && 0 == usedChannelIndex.count(channelIter)) {
                                usedSeg.insert(segMap[channelIter].second);
                                testPins += pinStruct.pins[segMap[channelIter].first];
                                testRefPins += pinStruct.refPins[segMap[channelIter].first];
                                usedChannelIndex.insert(channelIter);
                            }
                        }
                        const unsigned& numTestPins(testPins.GetNumPins());

                        const PinML forcePins(testPins + testRefPins);
                        const int   numForcePins(forcePins.GetNumPins());
                        VI.SetBandwidth(forcePins, bandWidth);
                        VI.ForceV(forcePins, force0V, fvRng);
                        // connect cal resistor for MI
                        if (!SetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }

                        const FloatM1D forceVM1D(numForcePins, preForce);
                        const FloatM1D fvRngM1D(numForcePins, fvRng);
                        const FloatM1D miRngM1D(numForcePins, miRng);
                        const FloatM1D clampMaxM1D(numForcePins, clampMax);
                        const FloatM1D clampMinM1D(numForcePins, clampMin);
                        VI.Force(forcePins, VI_FORCE_V, forceVM1D, fvRngM1D, miRngM1D, clampMaxM1D, clampMinM1D, UTL_VOID);
                        VI.DefineTriangleWaveform(wfName, forcePins, wfStartLv, wfPeakLv, wfSamples, VI_FORCE_V);
                        VI.SetWaveformRange(wfName, wfRng);
                        VI.SetWaveformSampleRate(wfName, wfSampRate);
                        VI.SetWaveformLoopCount(wfName, wfLoopCnt);
                        VI.LoadWaveform(wfName);

                        VI.SetMeasureVRange(testPins, testRefPins, mvdRng);  // need to set the MVD range prior to arming the waveform to avoid FCM Page Errors
                        VI.ConnectMeasureTrigger(testPins, trigType, syncRefMeasure);
                        VI.ConnectSourceTrigger(forcePins, trigType, syncRefSource);
                        VI.SelectWaveform(wfName, forcePins);
                        VI.PrepareWaveform();
                        VI.Gate(forcePins, VI_GATE_ON);
                        VI.Wait(forcePins); // give time for preForce to stabilize before awg start

                        VI.ClearMeasurements(testPins);
                        VI.StartMeasureDiff(testPins, testRefPins, testingMeasureType, testingMeasureMode, mvdRng, numSamples, measDelay, numAvg);
                        VI.StartWaveform(forcePins);
                        TIME.Wait(delayTime); // give time for awg to start and stabilize before triggering measure, the FW requested minimum delay = 2us

                        // Generate trigger
                        VI.SetTimeout(GetAcqTime(numVISamples, numAvg, measDelay, false));
                        TriggerGenerator trigGen(trigPinMeasure, trigPinSource, numSamples, stepTrigInterval, syncRefMeasure, syncRefSource, VI100_MIN_MEASURE_DELAY_MVD * 2 * numAvg); // source trigger delay: gives time for each measure sample to be complete before each source sample. considering MI and MVD are done in sequence.
                        trigGen.run(trigType, GenerateSystemTriggersUsingSEQ);
                        VI.Wait(testPins); // no timeout should occur
                        UnsignedM1D measCount;
                        VI.ReadMeasureCount(testPins, measCount, 0);
                        FloatM2D resultM2D;
                        VI.ReadMeasureSamples(testPins, resultM2D, static_cast<FloatM2D>(UTL_VOID));

                        VI.StopWaveform(forcePins);
                        VI.DeleteWaveform(wfName);
                        VI.DisconnectMeasureTrigger(testPins, trigType);
                        VI.DisconnectSourceTrigger(forcePins, trigType);
                        VI.SetTimeout(timeout);
                        VI.Force(forcePins, VI_FORCE_V, force0V, force0V, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
                        VI.Gate(forcePins, VI_GATE_OFF_LOZ);
                        VI.Wait(forcePins);

                        if (!ResetChannelSwitches(testPins, resistor, __CLASS_NAME__, __FILE__, __LINE__)) {
                            // Fail to change cal relay switch status
                            COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                        }
                    }
                }
            };
            auto preFvMivdiffTriggerTest = [&] (PinSetupStruct pinStruct) {
                VI.SetInvalidMeasureValue(pinStruct.pins, VI100_DEF_INVALID_MEASURE_VALUE);
                VI.SetBandwidth(pinStruct.pins, VI100_DEF_BANDWIDTH);
                VI.SetTimeout(VI100_DEF_TIMEOUT);
                VI.Force(pinStruct.pins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
                VI.SetMeasureVRange(pinStruct.pins, VI100_DEF_MEASURE_VRANGE);
                VI.SetRailsV(pinStruct.pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
                VI.EnableAutomaticRails(pinStruct.pins);
                VI.InitializeMeasure(pinStruct.pins);
            };

            // TC.SSS_SP.3, FvMiVdiffTriggerStep
            StartTest(usingUnsharedPins ? "TC.SSS.3, FvMiVdiffTriggerStep" : "TC.SSS_SP.3, FvMiVdiffTriggerStep", VDiffBelowPins, useFakeTime, fvMivdiffTriggerTest, preFvMivdiffTriggerTest);

            // restore defaults
            VI.SetInvalidMeasureValue(testAllPins, VI100_DEF_INVALID_MEASURE_VALUE);
            VI.SetBandwidth(testAllPins, VI100_DEF_BANDWIDTH);
            VI.SetTimeout(VI100_DEF_TIMEOUT);
            VI.Force(testAllPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
            VI.SetMeasureVRange(testAllPins, VI100_DEF_MEASURE_VRANGE);
            VI.SetRailsV(testAllPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
            VI.EnableAutomaticRails(testAllPins);
            VI.InitializeMeasure(testAllPins);
            if (usingUnsharedPins) RunTime.SetActiveSites(allSites);
        }
    }

    // restore defaults
    VI.SetInvalidMeasureValue(testAllPins, VI100_DEF_INVALID_MEASURE_VALUE);
    VI.SetBandwidth(testAllPins, VI100_DEF_BANDWIDTH);
    VI.SetTimeout(VI100_DEF_TIMEOUT);
    VI.Gate(testAllPins, VI_GATE_OFF_LOZ);
    VI.Wait(testAllPins);
    VI.SetMeasureVRange(testAllPins, VI100_DEF_MEASURE_VRANGE);
    VI.Force(testAllPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN, UTL_VOID);
    VI.Force(testAllPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_MEASURE_IRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN, UTL_VOID);
    VI.SetRailsV(testAllPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
    VI.EnableAutomaticRails(testAllPins);
    VI.InitializeMeasure(testAllPins);
    SetActiveAdapterboard(originalActiveAdapterboardName);
}

// FIXME, to be implemented
TEST(DCTEST)
{
    PrintTestName();
    PrintTestHeaderInformation();
}

TEST(SysConnect)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);

    const PinML pinCh1("pinCh1");
    const PinML pinCh2("pinCh2");
    const PinML pinCh3("pinCh3");
    auto SysDisconnect        = [&pinCh1](PinSetupStruct pinStruct){ SYS.Disconnect(pinCh1, pinStruct.dmmPins); };
    auto SysDisconnectAll     = [](PinSetupStruct pinStruct){ SYS.DisconnectAll(); };
    auto SysGetConnectState   = [](PinSetupStruct pinStruct){ SYS.GetConnectState(pinStruct.dmmPins); };
    auto SysConnectSE = [&pinCh1](PinSetupStruct pinStruct){
        SYS.Connect(pinCh1            , SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE,
                    pinStruct.dmmPins , SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V);
    };
    auto SysConnectDiffHigh = [&pinCh1, &pinCh2](PinSetupStruct pinStruct){
        SYS.Connect(pinCh1            , SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH ,
                    pinStruct.dmmPins , SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V, pinCh2);
    };
    auto SysConnectDiffCmeHigh = [&pinCh1](PinSetupStruct pinStruct){
        SYS.Connect(pinCh1            , SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH,
                    pinStruct.dmmPins , SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V, pinCh1);
    };
    auto SysConnectDiffHigh_ch2_3 = [&pinCh2, &pinCh3](PinSetupStruct pinStruct){
        SYS.Connect(pinCh2            , SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH ,
                    pinStruct.dmmPins , SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V, pinCh3);
    };

    StartTest("TC.SYS.1.1, Disconnect() -> No-Op #1", VDiffWithDmmPins, useFakeTime, SysDisconnect);
    StartTest("TC.SYS.1.2, DisconnectAll -> No-Op #2", VDiffWithDmmPins, useFakeTime, SysDisconnectAll);
    StartTest("TC.SYS.1.3, GetConnectState when nothing is connected", VDiffWithDmmPins, useFakeTime, SysGetConnectState);
    StartTest("TC.SYS.1.4, DMM disconnected to connected VI100 SE", VDiffWithDmmPins, useFakeTime, SysConnectSE, SysDisconnect);
    StartTest("TC.SYS.1.5, Disconnect from SE", VDiffWithDmmPins, useFakeTime, SysDisconnect, SysConnectSE);
    StartTest("TC.SYS.1.6, DMM disconnected to connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh, SysDisconnect);
    StartTest("TC.SYS.1.7, Disconnect from Diff High", VDiffWithDmmPins, useFakeTime, SysDisconnect, SysConnectDiffHigh);
    StartTest("TC.SYS.1.8, DMM disconnected to connected VI100 Diff CME High", VDiffWithDmmPins, useFakeTime, SysConnectDiffCmeHigh, SysDisconnect);
    StartTest("TC.SYS.1.9, Disconnect from Diff CME High", VDiffWithDmmPins, useFakeTime, SysDisconnect, SysConnectDiffCmeHigh);
    StartTest("TC.SYS.1.10, DMM connected VI100 SE to connected VI100 Diff CME High", VDiffWithDmmPins, useFakeTime, SysConnectDiffCmeHigh, SysConnectSE);
    StartTest("TC.SYS.1.11, DMM connected VI100 Diff CME High to connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh, SysConnectDiffCmeHigh);
    StartTest("TC.SYS.1.12, DMM connected VI100 Diff High to connected VI100 SE", VDiffWithDmmPins, useFakeTime, SysConnectSE, SysConnectDiffHigh);
    StartTest("TC.SYS.1.13, DMM connected VI100 SE to connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh, SysConnectSE);
    StartTest("TC.SYS.1.14, DMM connected VI100 Diff High to connected VI100 Diff High -> No-Op #3", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh);
    StartTest("TC.SYS.1.15, DMM connected VI100 Diff High Ch1:2 to connected VI100 Diff High Ch2:3", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh_ch2_3, SysConnectDiffHigh);
    StartTest("TC.SYS.1.16, GetConnectState when connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysGetConnectState);
    SYS.DisconnectAll();
}

//------------------------------------------------------------------------------
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(LastTest)
{
    PrintTestName();

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());

    bool ret = true;
    CHECK((ret = hvHelper.Reset(reg)));
    if (!ret) {
        VERBOSE_TEXT(std::cout << "The disabling of the high voltage override failed." << std::endl);
    }

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Set Act_Settle
    if (ACT_SETTLE_Changed) {
        unsigned ActSettleReset_us(40);
        ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleReset_us);
    }
#endif

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    LTXC::VI100_SUP_LIB::disableCalBypass();

    // reset LB_PRESENT
    VI100_CommonUtil::LbPresentReset(vi100Rsrcs);

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE);
        }
    }
#endif
}
