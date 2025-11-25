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
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"

// debug code to catch intermittent CON_BSY stuck bit
// remove code here (TestKelvin benchmark) and in vi100.cpp once resolve
// strategy: when in stuck condition, capture settle debug logs
// check for stuck is done when waiting for CON_BSY prior to first wr any FCM page regs (ie FI, gate)
// 1. disable adc capture to start settle log to capture memory
// 2. for each TestKelvin benchmark test and loops
// 3.  optional pre test setup
// 4.  TestKelvin: fullpath: connect, setup, measure M1
// 5.  restart settle log
// 6.  TestKelvin: if fail, High path: connect, setup, measure M2
// 7.  restart settle log
// 8.  optional post test setup
#define VI100_DEBUG_CONBUSY

using namespace VI100SHARKFIN;

namespace
{
    int loopNo(0); // shall be modified only in TEST(AdapterBoardCheck) which should not be skipped
    const int MAX_BRDS_TO_USE(isDxV() ? 1 : 2);
    int numVi10016Brds(0);
    int numVi10032Brds(0);
    int vi100NumBoards_TK_SP(0);
    int vi100NumSites_TK_SP(0);
    int vi100GangNum_TK_SP(0);

    VI100Sharkfin sharkfinObj(false);
    const StringS sharkfinChRly("ChRly");
    constexpr int NUM_CHANNELS_PER_RLY = 4;
    constexpr int NUM_RLYS = 8; //portA only
    const std::string sharkfinRly[NUM_RLYS][2] = {
        //  HF    HS
        { "K21", "U8"}, // ch1-4
        { "K23", "U8"}, // ch5-8
        { "K25", "U12"}, // ch9-12
        {  "K7", "U12"}, // ch13-16
        { "K11", "U16"}, // ch17-20
        { "K17", "U16"}, // ch21-24
        { "K37", "U20"}, // ch25-28
        { "K39", "U20"}, // ch29-32
    };

    const StringS sharkfinLoadRly[NUM_RLYS] = {
        { "K12"}, // ch1-8
        { "K18"}, // ch9-16
        {  "K8"}, // ch17-24
        { "K15"}, // ch25-32
    };

    class SharkfinBoard {
    public:
        static void appendHFRelay(std::ostringstream &ss, const int chan) {
            int idx = (chan - 1) / NUM_CHANNELS_PER_RLY;
            if (idx >= 0 && idx < NUM_RLYS) {
                ss << (ss.str().empty() ? sharkfinRly[idx][0] : "," + std::string(sharkfinRly[idx][0]));
            }
        }

        static void appendHSRelay(std::ostringstream &ss, const int chan) {
            int idx = (chan - 1) / NUM_CHANNELS_PER_RLY;
            if (idx >= 0 && idx < NUM_RLYS) {
                ss << (ss.str().empty() ? sharkfinRly[idx][1] : "," + std::string(sharkfinRly[idx][1]));
            }
        }

        void connectRload(const int chan, const double rLoad) {
            if (rLoad == 0) return;

            const int numbersOfChannelPerGroup = 8;
            const int bankIdx = (chan - 1) / numbersOfChannelPerGroup;
            LOAD_TYPE loadType(R1);
            if (rLoad == 1.0) loadType = R1;
            if (rLoad == 10.0) loadType = R10;
            if (rLoad == 100.0) loadType = R100;
            if (rLoad == 1e3) loadType = R1K;
            if (rLoad == 1e4) loadType = R10K;
            if (rLoad == 1e5) loadType = R100K;
            if (rLoad == 10e6) loadType = R10M;

            connectedRload[bankIdx] = loadType;

            sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[bankIdx], RLY_CLOSE);
            sharkfinObj.SharkfinLoad(loadType, bankIdx, RLY_CLOSE);
        }

        void disconnectRload() {
            for (auto it = connectedRload.begin(); it != connectedRload.end();) {
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[it->first], RLY_OPEN);
                sharkfinObj.SharkfinLoad(it->second, it->first, RLY_OPEN);
                it = connectedRload.erase(it); // Erase element and get the next iterator
            }
        }

        void connectCload(const int chan, const double cLoad) {
            if (cLoad == 0) return;

            const int numbersOfChannelPerGroup = 8;
            const int bankIdx = (chan - 1) / numbersOfChannelPerGroup;
            LOAD_TYPE loadType(C1U);
            if (cLoad == 1.0e-6) loadType = C1U;
            if (cLoad == 100.0e-9) loadType = C100N;
            if (cLoad == 10.0e-9) loadType = C10N;
            if (cLoad == 1.0e-9) loadType = C1N;

            connectedCload[bankIdx] = loadType;

            sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[bankIdx], RLY_CLOSE);
            sharkfinObj.SharkfinLoad(loadType, bankIdx, RLY_CLOSE);
        }

        void disconnectCload() {
            for (auto it = connectedCload.begin(); it != connectedCload.end();) {
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinLoadRly[it->first], RLY_OPEN);
                sharkfinObj.SharkfinLoad(it->second, it->first, RLY_OPEN);
                it = connectedCload.erase(it); // Erase element and get the next iterator
            }
        }

    private:
        std::map<int, LOAD_TYPE> connectedRload; // bandIdx, loadType
        std::map<int, LOAD_TYPE> connectedCload; // bandIdx, loadType
    };

    std::string getHFHSSharkfinRelay(const int chan) {
        std::ostringstream ss;
        SharkfinBoard::appendHFRelay(ss, chan);
        SharkfinBoard::appendHSRelay(ss, chan);
        return ss.str();
    }

    // -----------------------------------------------------------------------------------
    void GetPinsFromStrategy(const vi100PinStrategy pinStrategy, PinML& testPins, PinML& testRefPins) {
        static const PinML NonDiffPins_gang0      ("NonDiffPins_gang0");
        static const PinML NonDiffSharedPins_gang0("NonDiffPins_sharedPin_gang0");

        testPins.Erase();
        // no measurement benchmark in this HUTLIB now
        testRefPins.Erase();

        switch(pinStrategy) {
            case NonDiffPins:
                testPins = NonDiffPins_gang0;
                break;
            case NonDiffSharedPins:
                testPins = NonDiffSharedPins_gang0;
                break;
            default: // should not reach here
                VERBOSE_TEXT(std::cout << "Unreasonable pin strategy usage." << std::endl);
                break;
        }
    }

    void PrintTestHeaderInformation_TestKelvin_SP()
    {
        time_t timev;
        time(&timev);
        char time_buf[128];
        struct tm t;
        struct tm *tmp = &t;
        std::cout << "Build: " <<  ev_GetTargetName()  << "  " << asctime_r(localtime_r(&timev, tmp), time_buf); // asctime_r terminates with \n.

        std::cout << "Tester: " << SYS.GetTesterName() << "; " << vi100NumBoards_TK_SP << " Boards; " << vi100NumSites_TK_SP << " Sites; " << "Gang " << vi100GangNum_TK_SP << std::endl;
    }

    bool CheckandActiveBoard(const bool isSharedPins=false) {
        int maxSitesToTest(0);
        int maxBrdsToTest(0);
        const int numBoards(isSharedPins? vi100NumBoards_TK_SP : vi100NumBoards);
        const int numSites (isSharedPins? vi100NumSites_TK_SP : vi100NumSites);
        const int numGang  (isSharedPins? vi100GangNum_TK_SP : vi100GangNum);

        if (isDxV()) {
            if (isSharedPins) maxSitesToTest = 4;
            else maxSitesToTest = 2;
            maxBrdsToTest = 1;
        }
        else {
            if (numVi10032Brds >= MAX_BRDS_TO_USE) { // can either be 1 or 2 vi100_32 brds
                if (numBoards < MAX_BRDS_TO_USE) {
                    if (isSharedPins) maxSitesToTest = 4;
                    else maxSitesToTest = 2;
                    maxBrdsToTest = 1;
                }
                else {
                    if (isSharedPins) maxSitesToTest = 8;
                    else maxSitesToTest = 4;
                    maxBrdsToTest = 2;
                }
            }
            else { // single vi100_32
                if (isSharedPins) maxSitesToTest = 4;
                else maxSitesToTest = 2;
                maxBrdsToTest = 1;
            }
        }

        std::cout << "maxBrdsToTest: " << maxBrdsToTest << " maxSitesToTest: " << maxSitesToTest << std::endl;
        if (numBoards > maxBrdsToTest) {
            std::cout << "Skipping HUT run, Too many boards requested. Requested boards: " << numBoards << " detected boards: " << maxBrdsToTest << std::endl;
            doNotRunHUT = true;
            return false;
        }

        if (numSites > maxSitesToTest) {
            std::cout << "Skipping HUT run, Too many sites requested than resources available. Requested sites: " << numSites << " supported sites: " << maxSitesToTest << std::endl;
            doNotRunHUT = true;
            return false;
        }

        std::string defaultLB;  // safe adapterboard to load in case a selected adapterboard has insufficient resources.
        std::stringstream needAdapterboard;
        if (isDxV()) {
            defaultLB = isSharedPins ? "brd1_1site_gang0_SP_onDxV" : "brd1_1site_gang0_onDxV";
            needAdapterboard << "brd" << numBoards <<"_" << numSites << "site_gang" << numGang << (isSharedPins ? "_SP_onDxV" : "_onDxV");
        }
        else {
            defaultLB = isSharedPins ? "brd1_1site_gang0_SP_onDmdx" : "brd1_1site_gang0_onDmdx";
            needAdapterboard << "brd" << numBoards <<"_" << numSites << "site_gang" << numGang << (isSharedPins ? "_SP_onDmdx" : "_onDmdx");
        }
        std::cout << "needAdapterboard: " << needAdapterboard.str() << std::endl;

        const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard.str().c_str());

        if ( !desiredAdapterboard.Valid() ) {
            doNotRunHUT = false;
            VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
            SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
        }

        bool validAdapterboard = SetActiveAdapterboard(needAdapterboard.str().c_str());
        if (!validAdapterboard) {
            doNotRunHUT = false;
            VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
            SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
        }

        return true;
    }
}

// -----------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
    PrintTestName();
    loopNo += 1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    //if (1 != loopNo)
    //  return;

    doNotRunHUT = false;  // initialze back to false for opvar changes.

    const char* pnumBrds(getenv("vi100NumBoards"));
    const char* pnumSites(getenv("vi100NumSites"));
    const char* pgangNum(getenv("vi100GangNum"));
    const char* pnumBrds_SP(getenv("vi100NumBoards_SP"));
    const char* pnumSites_SP(getenv("vi100NumSites_SP"));
    const char* pgangNum_SP(getenv("vi100GangNum_SP"));
    const bool  isTestKelvin_SP(boolVar("TestKelvin_SP"));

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

    if (pnumBrds_SP)
        vi100NumBoards_TK_SP = atoi(pnumBrds_SP);
    else
        vi100NumBoards_TK_SP = intVar("AdapterBoardCheck_NumBoards_SP");

    if (pnumSites_SP)
        vi100NumSites_TK_SP = atoi(pnumSites_SP);
    else
        vi100NumSites_TK_SP = intVar("AdapterBoardCheck_NumSites_SP");

    if (pgangNum_SP)
        vi100GangNum_TK_SP = atoi(pgangNum_SP);
    else
        vi100GangNum_TK_SP = intVar("AdapterBoardCheck_GangNum_SP");

    // For the Adapterboard test the header information needs to come after boards, sites, and gang are set as global variables.
    PrintTestHeaderInformation();

    Core::Resource allRsrcs("AllSystemResources");
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        if (numVi10032Brds < MAX_BRDS_TO_USE) {
            Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
            Core::InstrumentId const &id(iInfo.getId());
            const std::string &partNum(id.partNum());
            const std::string &varNum(id.variationId());
            // const std::string &revNum(id.revisionId());
            // std::cout<<"  Slot: " << rItr.getSlotId() << " partNum: " << partNum << " varNum: " << varNum << std::endl;
            if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) == 0) {
                ++numVi10016Brds;
            }
            if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) == 0) {
                ++numVi10032Brds;
            }
        }
    }

    if (numVi10016Brds > 0) {
        std::cout << "Skipping HUT run, not support VI100_16 boards." << std::endl;
        doNotRunHUT = true;
        return;
    }

    if (numVi10032Brds == 0) {
        std::cout << "Skipping HUT run, no VI100_32 boards found." << std::endl;
        doNotRunHUT = true;
        return;
    }

    if (!CheckandActiveBoard()) return; // check or active AdaptorBoard failed

    // Initialize Sharkfin after choosing correct AdaptorBoard
    static int verboseLvl(-1);
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        std::cout << "Verbose Level = " << verboseLvl << std::endl;
    }
    bool enableSharkfinTrace(false);
    if (verboseLvl >= 5)
        enableSharkfinTrace = true;

    const int sharkfinDutPwrDly = (isSimMode) ? 1 : 1e+6;
    const PinM& i2cPin("SDUI2C1");
    const PinML& i2cPwrPins("powerPins");
    sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, i2cPin);
    sharkfinObj.SharkfinDutPowerEnable(i2cPwrPins);

    Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);

    if (verboseLvl >= 5) {
        std::cout << "ReadDUTPower i2cPwrPins" << SYS.ReadDUTPowerStatus(i2cPwrPins) << std::endl;
    }

    sharkfinObj.SharkfinReset();
    std::string sharkfinID = sharkfinObj.SharkfinIDNumberRead();
    // confirmed sharkfinID is 974-1856
    if ( sharkfinID.find("1856") != std::string::npos ) {
        std::cout << "Allowed Sharkfin matches" << std::endl << std::endl;
    }
    else {
        doNotRunHUT = true;
        std::cout << "Allowed Sharkfin does not match" << std::endl << std::endl;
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
    //if (1 != loopNo)
    //  return;
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    VERBOSE_TEXT(std::cout << "Minimum FPGA Revisions" << std::endl);
    CPIn_FpgaRevMin.Display();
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
            CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG1);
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

namespace { // helpers for TestKelvin and TestKelvin_SP
    auto NoviceTestKelvin_AtTestCondition = [](PinSetupStruct pinStruct){
        // pre-setting
        VI.SetBandwidth(pinStruct.pins, 40e3);
        VI.Force(pinStruct.pins, VI_FORCE_I, 10e-6, 50e-6, 0.5); // Defaults: 10uA in 50uA range, Mvrange=1.25V, Vclamp=+-0.5V
        // do not gate_on otherwise TestKelvin() validation fails MV<=1% MVrange & MI<=1%Irange as it conflicts with previous Force API
        VI.ClearMeasurements(pinStruct.pins);
        VI.SetMeasureSamples(pinStruct.pins, 1);
        VI.SetMeasureVRange(pinStruct.pins, 1.25);
        VI.SetMeasureDelay(pinStruct.pins, 256e-6);
        VI.SetSamplesAverageCount(pinStruct.pins, 512);
        VI.SetTimeout(512e-6); // 2* acquisition time= 2* 512 acq * 500ns
    };

#ifdef VI100_DEBUG_CONBUSY
    class ChkFcmPageErr {
        const std::string Cxt;
    public:
        bool check(const char* file, const int line, bool fromConstructor=false, bool fromDestructor=false) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            CHECK(false == ((fromConstructor == true) && (fromDestructor == true)));

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            bool detected(false);

            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                // Check each segment to determine if a FCM_PAGE_ERR occurred
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned int vicStat(reg.read(VIC_STAT)); // Read the raw status
                const unsigned int status(reg.read(VIC_FASTCLP_FCM_ERR)); // Read the raw status
                if ( (vicStat & VIC_STAT_FCM_PAGE_ERR) || (status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) ) {
                    detected = true;
                    // Report the FCM_PAGE_ERR
                    std::cout << "Detected FCM_PAGE_ERR on " << segIter.getRegisterBus().getName()
                              << "! VIC_STAT,0x" << std::hex << vicStat << ", VIC_FASTCLP_FCM_ERR,0x" << (status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) << std::dec;
                    if ( fromDestructor ) {
                        std::cout << ", End of TEST(" << Cxt << ")" << std::endl;
                    } else {
                        std::cout << ", TEST(" << Cxt << "), File: " << file << ", Line: " << line << std::endl;
                    }

                    // Clear FCM_PAGE_ERR
                    reg.write(VIC_FASTCLP_FCM_ERR, status);

                    // Confirm it cleared the FCM_PAGE_ERR
                    CHECK(0 == (reg.read(VIC_STAT) & VIC_STAT_FCM_PAGE_ERR));
                    CHECK(0 == (reg.read(VIC_FASTCLP_FCM_ERR) & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR));
                }
                if ( fromConstructor ) {
                    // Enable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, (VIC_GCSR_FCM_PAGE_ERR_EN_WE | VIC_GCSR_FCM_PAGE_ERR_EN));
                } else if ( fromDestructor ) {
                    // Disable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, VIC_GCSR_FCM_PAGE_ERR_EN_WE);
                }
                //std::cout << "VIC_GCSR,0x" << std::hex << reg.read(VIC_GCSR) << std::endl;
            }
            return(detected);
        }

        ChkFcmPageErr(std::string const& cxt, const char* file, const int line) : Cxt(cxt) {
            check(file, line, true, false);
        }

        ~ChkFcmPageErr() {
            check(NULL, -1, false, true);
        }
    };
#endif
}

TEST(TestKelvin)
{
    PrintTestName();
    PrintTestHeaderInformation();
    CheckandActiveBoard(false);
#ifdef VI100_DEBUG_CONBUSY
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
    if (1 == loopNo) {
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
      ActiveSettleControl::GetInstance().SetActiveSettle();
#endif
      Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
      Core::Register& reg(hwc.getRegister());
      using namespace LTXC::PHX_VI100::SEG1::VIC;
      Core::Resource const &rsrc(getAllVI100Resources()); // need to instantiate outside of for loop
      // enable on activeSettle debug log to adc mem. turn on by disabling adc capture (DIG_CSR.EN=0)
      for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        reg.write(SETTLE_CTL, SETTLE_CTL_CAPTURE_EN_WE | (0x1 << SETTLE_CTL_CAPTURE_EN_OFFSET));
      }
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
      //std::cout<<"IsActiveSettleEnabled,"<<ActiveSettleControl::GetInstance().IsActiveSettleEnabled()<<std::endl;
#endif
    }
#endif
    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    // Sharkfin Setup
    const int sharkfinRlyDly = (isSimMode) ? 1 : 3e+3;

    sharkfinObj.SharkfinReset();

    sharkfinObj.SharkfinRelayClearAll();
    sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
    sharkfinObj.SharkfinGroupSet(sharkfinChRly);

    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    //Connect to testPins HF/HS relays
    SharkfinBoard sharkfinBoard;
    std::string connectedRlys;
    const utl_IPinML testIPins(UTL_GetInternalPinML(testPins));
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;

        StringS relays(getHFHSSharkfinRelay(channel).c_str());
        if (relays != "") {
            sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);
            connectedRlys += (connectedRlys.empty() ? relays : "," + relays);
        }
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE);
#ifdef VI100_DEBUG_CONBUSY
    VI.ClearMeasurements(testPins);
#endif

    // VI.GetTestKelvinLimits()
    FloatM2D lowLimitM2D_unsized, highLimitM2D_unsized;
    auto NoviceTestKelvinLimits_UnsizeBuffer = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_unsized, highLimitM2D_unsized);
    };

    const int numPins(testPins.GetNumPins());
    FloatM1D testIforceM1D(numPins, 10e-6);
    FloatM1D testRLoadM1D(numPins);
    double rLoadVal(0);
    double cLoadVal(0);
    FloatM2D lowLimitM2D_sized(2, numPins);
    FloatM2D highLimitM2D_sized(2, numPins);

    auto NoviceTestKelvinLimits_SizedBuffer = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_sized, highLimitM2D_sized);
    };

    rLoadVal = 1e5;
    testRLoadM1D = FloatM1D(numPins, rLoadVal);

    auto ExpertTestKelvinLimits_DEFAULT = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_sized, highLimitM2D_sized, testIforceM1D, testRLoadM1D, VI_TEST_KELVIN_DEFAULT);
    };

    auto ExpertTestKelvinLimits_HIGH = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_sized, highLimitM2D_sized, testIforceM1D, testRLoadM1D, VI_TEST_KELVIN_HIGH);
    };

    // VI.TestKelvin()
    VITestKelvinResultStruct results_unsized;
    auto NoviceTestKelvin_UnsizeBuffer = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_unsized);
    };

    VITestKelvinResultStruct results_sized;
    results_sized.TestResultHigh = TMResultM1D(numPins);
    results_sized.TestResultLow  = TMResultM1D(numPins);
    results_sized.MeasureVoltage = FloatM2D(2, numPins);

    auto NoviceTestKelvin_SizedBuffer = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized);
    };

    auto NoviceTestKelvin_RestoreTestCondition = [](PinSetupStruct pinStruct){
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.SetBandwidth(pinStruct.pins, VI100_DEF_BANDWIDTH);
        VI.ForceI(pinStruct.pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE);
        VI.ForceV(pinStruct.pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
        VI.SetMeasureVRange(pinStruct.pins, VI100_DEF_MEASURE_VRANGE); // after FV as FV changes MVrange
        VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
        VI.ClearMeasurements(pinStruct.pins);
        VI.SetMeasureSamples(pinStruct.pins, VI100_DEF_MEASURE_SAMPLES);
        VI.SetMeasureDelay(pinStruct.pins, VI100_DEF_MEASURE_DELAY);
        VI.SetSamplesAverageCount(pinStruct.pins, VI100_DEF_SAMPLES_AVG_COUNT);
    };

    auto ExpertTestKelvin_HIGH = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, VI_TEST_KELVIN_HIGH);
    };

    auto ExpertTestKelvin_HIGHLOW = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, VI_TEST_KELVIN_HIGHLOW);
    };

    auto ExpertTestKelvin_FI = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, testIforceM1D);
    };

    auto ExpertTestKelvin_FI_RLOAD = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, testIforceM1D, testRLoadM1D);
    };

    auto ExpertTestKelvin_RLOAD = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, UTL_VOID, testRLoadM1D);
    };

    auto ExpertTestKelvin_CLOAD = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, testIforceM1D);
    };

    // VI.GetTestKelvinLimits
    StartTest("TC.TK.1, GetTestKelvinLimits Novice form using unsized results buffers", NonDiffPins, useFakeTime, NoviceTestKelvinLimits_UnsizeBuffer);
    StartTest("TC.TK.2, GetTestKelvinLimits Novice form using correctly sized results buffers", NonDiffPins, useFakeTime, NoviceTestKelvinLimits_SizedBuffer);
    StartTest("TC.TK.3, GetTestKelvinLimits Expert form using correctly sized results buffers, Iforce=100uA, Rload=1M, TestKelvinPath=VI_TEST_KELVIN_DEFAULT", NonDiffPins, useFakeTime, ExpertTestKelvinLimits_DEFAULT);
    StartTest("TC.TK.4, GetTestKelvinLimits Expert form using correctly sized results buffers, Iforce=100uA, Rload=1M, TestKelvinPath=VI_TEST_KELVIN_HIGH", NonDiffPins, useFakeTime, ExpertTestKelvinLimits_HIGH);

    // VI.TestKelvin
    StartTest("TC.TK.5, Novice form using unsized results buffers", NonDiffPins, useFakeTime, NoviceTestKelvin_UnsizeBuffer);
    StartTest("TC.TK.6, Novice form using correctly sized results buffers", NonDiffPins, useFakeTime, NoviceTestKelvin_SizedBuffer);
    StartTest("TC.TK.7, Novice form using correctly sized results buffers when channel already at test condition", NonDiffPins, useFakeTime, NoviceTestKelvin_SizedBuffer, NoviceTestKelvin_AtTestCondition, NoviceTestKelvin_RestoreTestCondition);
    StartTest("TC.TK.8.1, Expert form using correctly sized results buffers and TestKelvinPath=VI_TEST_KELVIN_HIGH", NonDiffPins, useFakeTime, ExpertTestKelvin_HIGH);
    StartTest("TC.TK.8.2, Expert form using correctly sized results buffers and TestKelvinPath=VI_TEST_KELVIN_HIGHLOW", NonDiffPins, useFakeTime, ExpertTestKelvin_HIGHLOW);
    StartTest("TC.TK.9.1, Expert form using correctly sized results buffers and Iforce=10uA", NonDiffPins, useFakeTime, ExpertTestKelvin_FI);

    // Connect Rload
    rLoadVal = 10e6;
    testIforceM1D = FloatM1D(numPins, 10.02e-6);
    testRLoadM1D = FloatM1D(numPins, rLoadVal);
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;
        sharkfinBoard.connectRload(channel, rLoadVal);
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }
    StartTest("TC.TK.9.2, Expert form using correctly sized results buffers and Iforce=10uA, Rload=10M", NonDiffPins, useFakeTime, ExpertTestKelvin_FI_RLOAD);
    sharkfinBoard.disconnectRload();

    // Connect Rload
    rLoadVal = 1e3;
    testIforceM1D = FloatM1D(numPins, 100e-6);
    testRLoadM1D = FloatM1D(numPins, rLoadVal);
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;
        sharkfinBoard.connectRload(channel, rLoadVal);
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }
    StartTest("TC.TK.9.3, Expert form using correctly sized results buffers and Rload=1K", NonDiffPins, useFakeTime, ExpertTestKelvin_RLOAD);
    sharkfinBoard.disconnectRload();

    // Connect Cload
    cLoadVal = 1e-9;
    testIforceM1D = FloatM1D(numPins, 10e-6);
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;
        sharkfinBoard.connectCload(channel, cLoadVal);
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }

    StartTest("TC.TK.10, Expert form using correctly sized results buffers and Cload=1N", NonDiffPins, useFakeTime, ExpertTestKelvin_CLOAD);
    sharkfinBoard.disconnectCload();

    // reset HF/HS
    sharkfinObj.SharkfinRelay(sharkfinChRly, connectedRlys.c_str(), RLY_OPEN);
    sharkfinObj.SharkfinRelaySet(RLY_OPEN);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    // restore to default state
    VI.Disconnect(testPins);
}

TEST(TestKelvin_SP)
{
    PrintTestName();
    PrintTestHeaderInformation_TestKelvin_SP();
    CheckandActiveBoard(true);

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffSharedPins, testPins, testRefPins);

    // Sharkfin Setup
    const int sharkfinRlyDly = (isSimMode) ? 1 : 3e+3;

    sharkfinObj.SharkfinReset();

    sharkfinObj.SharkfinRelayClearAll();
    sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
    sharkfinObj.SharkfinGroupSet(sharkfinChRly);

    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    //Connect to testPins HF/HS relays
    SharkfinBoard sharkfinBoard;
    std::string connectedRlys;
    const utl_IPinML testIPins(UTL_GetInternalPinML(testPins));
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;

        StringS relays(getHFHSSharkfinRelay(channel).c_str());
        if (relays != "") {
            sharkfinObj.SharkfinRelay(sharkfinChRly, relays, RLY_CLOSE);
            connectedRlys += (connectedRlys.empty() ? relays : "," + relays);
        }
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE);

    // VI.GetTestKelvinLimits()
    FloatM2D lowLimitM2D_unsized, highLimitM2D_unsized;
    auto NoviceTestKelvinLimits_UnsizeBuffer = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_unsized, highLimitM2D_unsized);
    };

    const int numPins(testPins.GetNumPins());
    FloatM1D testIforceM1D(numPins, 10e-6);
    FloatM1D testRLoadM1D(numPins);
    double rLoadVal(0);
    double cLoadVal(0);
    FloatM2D lowLimitM2D_sized(2, numPins);
    FloatM2D highLimitM2D_sized(2, numPins);

    auto NoviceTestKelvinLimits_SizedBuffer = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_sized, highLimitM2D_sized);
    };

    rLoadVal = 1e5;
    testRLoadM1D = FloatM1D(numPins, rLoadVal);

    auto ExpertTestKelvinLimits_DEFAULT = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_sized, highLimitM2D_sized, testIforceM1D, testRLoadM1D, VI_TEST_KELVIN_DEFAULT);
    };

    auto ExpertTestKelvinLimits_HIGH = [&](PinSetupStruct pinStruct){
        VI.GetTestKelvinLimits(pinStruct.pins, lowLimitM2D_sized, highLimitM2D_sized, testIforceM1D, testRLoadM1D, VI_TEST_KELVIN_HIGH);
    };

    // VI.TestKelvin()
    VITestKelvinResultStruct results_unsized;
    auto NoviceTestKelvin_UnsizeBuffer = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_unsized);
    };

    VITestKelvinResultStruct results_sized;
    results_sized.TestResultHigh = TMResultM1D(numPins);
    results_sized.TestResultLow  = TMResultM1D(numPins);
    results_sized.MeasureVoltage = FloatM2D(2, numPins);

    auto NoviceTestKelvin_SizedBuffer = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized);
    };

    auto NoviceTestKelvin_RestoreTestCondition = [](PinSetupStruct pinStruct){
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.SetBandwidth(pinStruct.pins, VI100_DEF_BANDWIDTH);
        //VI.ForceI(pinStruct.pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE); // FIXME why this causes MI@1%range fail for SP only?
        VI.ForceV(pinStruct.pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
        VI.SetMeasureVRange(pinStruct.pins, VI100_DEF_MEASURE_VRANGE); // after FV as FV changes MVrange
        VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
        VI.ClearMeasurements(pinStruct.pins);
        VI.SetMeasureSamples(pinStruct.pins, VI100_DEF_MEASURE_SAMPLES);
        VI.SetMeasureDelay(pinStruct.pins, VI100_DEF_MEASURE_DELAY);
        VI.SetSamplesAverageCount(pinStruct.pins, VI100_DEF_SAMPLES_AVG_COUNT);
    };

    auto ExpertTestKelvin_HIGH = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, VI_TEST_KELVIN_HIGH);
    };

    auto ExpertTestKelvin_FI_RLOAD = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, testIforceM1D, testRLoadM1D);
    };

    auto ExpertTestKelvin_CLOAD = [&](PinSetupStruct pinStruct){
        VI.TestKelvin(pinStruct.pins, results_sized, UTL_VOID, testIforceM1D);
    };

    // VI.GetTestKelvinLimits
    StartTest("TC.TK_SP.1, GetTestKelvinLimits Novice form using unsized results buffers", NonDiffSharedPins, useFakeTime, NoviceTestKelvinLimits_UnsizeBuffer);
    StartTest("TC.TK_SP.2, GetTestKelvinLimits Novice form using correctly sized results buffers", NonDiffSharedPins, useFakeTime, NoviceTestKelvinLimits_SizedBuffer);
    StartTest("TC.TK_SP.3, GetTestKelvinLimits Expert form using correctly sized results buffers, Iforce=100uA, Rload=1M, TestKelvinPath=VI_TEST_KELVIN_DEFAULT", NonDiffSharedPins, useFakeTime, ExpertTestKelvinLimits_DEFAULT);
    StartTest("TC.TK_SP.4, GetTestKelvinLimits Expert form using correctly sized results buffers, Iforce=100uA, Rload=1M, TestKelvinPath=VI_TEST_KELVIN_HIGH", NonDiffSharedPins, useFakeTime, ExpertTestKelvinLimits_HIGH);

    // VI.TestKelvin
    StartTest("TC.TK_SP.5, Novice form using unsized results buffers", NonDiffSharedPins, useFakeTime, NoviceTestKelvin_UnsizeBuffer);
    StartTest("TC.TK_SP.6, Novice form using correctly sized results buffers", NonDiffSharedPins, useFakeTime, NoviceTestKelvin_SizedBuffer);
    StartTest("TC.TK_SP.7, Novice form using correctly sized results buffers when channel already at test condition", NonDiffSharedPins, useFakeTime, NoviceTestKelvin_SizedBuffer, NoviceTestKelvin_AtTestCondition, NoviceTestKelvin_RestoreTestCondition);
    StartTest("TC.TK_SP.8, Expert form using correctly sized results buffers and TestKelvinPath=VI_TEST_KELVIN_HIGH", NonDiffSharedPins, useFakeTime, ExpertTestKelvin_HIGH);

    // Connect Rload
    rLoadVal = 10e6;
    testIforceM1D = FloatM1D(numPins, 10.02e-6);
    testRLoadM1D = FloatM1D(numPins, rLoadVal);
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;
        sharkfinBoard.connectRload(channel, rLoadVal);
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }
    StartTest("TC.TK_SP.9, Expert form using correctly sized results buffers and Iforce=10uA, Rload=10M", NonDiffSharedPins, useFakeTime, ExpertTestKelvin_FI_RLOAD);
    sharkfinBoard.disconnectRload();

    // Connect Cload
    cLoadVal = 1e-9;
    testIforceM1D = FloatM1D(numPins, 10e-6);
    for (utl_IPinMLIter pinIter = testIPins.Begin(); !pinIter.End(); ++pinIter) {
        const utl_PinSRec &pinSRec = *pinIter;
        const int channel = pinSRec.GetBoardChannel() + 1;
        sharkfinBoard.connectCload(channel, cLoadVal);
    }
    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    if (verboseLevel() >= 5) {
        std::cout << "##########SharkfinRelayRead##########" << std::endl;
        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
    }

    StartTest("TC.TK.10, Expert form using correctly sized results buffers and Cload=1N", NonDiffSharedPins, useFakeTime, ExpertTestKelvin_CLOAD);
    sharkfinBoard.disconnectCload();

    // reset HF/HS
    sharkfinObj.SharkfinRelay(sharkfinChRly, connectedRlys.c_str(), RLY_OPEN);
    sharkfinObj.SharkfinRelaySet(RLY_OPEN);
    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

    // restore to default state
    VI.Disconnect(testPins);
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

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Set Act_Settle
    if (ACT_SETTLE_Changed) {
        unsigned ActSettleReset_us(40);
        ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleReset_us);
    }
#endif

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    LTXC::VI100_SUP_LIB::disableCalBypass();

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

    //Power off sharkfin at the end of the whole tests
    const int sharkfinDutPwrDly = (isSimMode) ? 1 : 1e+6;
    const PinML& i2cPwrPins("powerPins");
    sharkfinObj.SharkfinReset();
    sharkfinObj.SharkfinDutPowerDisable(i2cPwrPins);
    Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
}
