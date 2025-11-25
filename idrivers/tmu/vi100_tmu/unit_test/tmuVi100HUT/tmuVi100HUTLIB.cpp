/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// tmuVi100HUTLIB.cpp
//-----------------------------------------------------------------------------

#include "../tmuVi100UT.h" // code shared by EUT and HUT
#include "cosmlib/autolog/AutoLog.h"
#include "testerbus/manager/TesterItf.h"  // for SimTraceLogging
#include <sys/utsname.h>

using namespace VI100_TMU_UT;

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
#define GATE_OFF(pins, delay_us) VERBOSE(GateOff(pins, VI_GATE_OFF_LOZ, delay_us));
#else
#define GATE_OFF(pins, delay_us) VERBOSE(GateOff(pins, VI_GATE_OFF_LOZ));
#endif

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
#define WAIT_UNTIL_NOT_BUSY(pins, delay_us) usleep(delay_us);
#else
#define WAIT_UNTIL_NOT_BUSY(pins, delay_us) CHECK(WaitUntilNotBusy(pins));
#endif

namespace
{
    //----------------------------------------------------------------------------
    // File constants
    //----------------------------------------------------------------------------

    unsigned constexpr PHX_VI100_16_PN(1855);
    unsigned constexpr PHX_VI100_32_PN(1854);
    unsigned constexpr MINSAMPLES_STATUS_CHK(5);
    unsigned constexpr ACTIVE_SETTLE_MAX_TIMEOUT_US(500000);            // 500ms

    bool enableVerbose(false);

    //----------------------------------------------------------------------------
    // File variables
    //----------------------------------------------------------------------------
    bool adapterBoardIsSet(false);
    int maxSites(0);
    double Meas_Precision(0.0);
    bool EnableDefaultValuesCheck(false);

    int loopNo(0); // shall be modified only in TEST(InitializeAdapterBoard) which cannot be skipped

    //----------------------------------------------------------------------------
    // Helper functions and classes
    //----------------------------------------------------------------------------
    //----------------------------------------------------------------------------------------------
    // This function is to Wait for the specified pins to be not busy, e.g. active settle completed.
    //  N.B. an active waveform or capture will obscure active settle completion determination.
    //----------------------------------------------------------------------------------------------
    bool WaitUntilNotBusy(const UTL::PinML& pinML, unsigned delay_us = ACTIVE_SETTLE_MAX_TIMEOUT_US) {
        IMPORT_UT_CONTEXT(); // to use CHECK
        bool waitDetectedTimeout(false);

        FloatS prior_timeout = VI.GetTimeout();
        FloatS busy_timeout(delay_us * 1e-6);
        VI.SetTimeout(busy_timeout);
        BoolM1D actWaitVal(VI.Wait(pinML));
        VERBOSE_CHECK(checkEqual(pinML, false, actWaitVal)); // no timeout should occur
        if ( actWaitVal.AnyEqual(true) ) {
            waitDetectedTimeout = true;
            // TODO? - Check for active settle timeout by checking VI_ALARM_GATE reported by VI.ReadAlarms() and if true then check gate alarm condition
            // reported via VI.ManageAlarms(pinML, VI_ALARM_ACTION_GET_CONDITION, VI_ALARM_GATE, alarmCondition)
            if ( delay_us < ACTIVE_SETTLE_MAX_TIMEOUT_US ) {
                std::cout << "WaitUntilNotBusy delay_us(" << delay_us << ") < ACTIVE_SETTLE_MAX_TIMEOUT_US("
                                                          << ACTIVE_SETTLE_MAX_TIMEOUT_US << ") may be reason for VI.Wait() reporting timeout was detected." << std::endl;
            }
        }
        VI.SetTimeout(prior_timeout);
        return(false == waitDetectedTimeout);
    }
    //----------------------------------------------------------------------------
    // This function is to do the work of GateOff since the FW won't be ready for a while.
    //----------------------------------------------------------------------------
    void GateOff(const UTL::PinML& pinML, VI_GATE_STATE gateState, unsigned delay_us = ACTIVE_SETTLE_MAX_TIMEOUT_US) {
        IMPORT_UT_CONTEXT(); // to use CHECK

#ifndef USE_GATEOFF_WORK_AROUND
        FloatS prior_timeout = VI.GetTimeout();
        FloatS gate_timeout(delay_us * 1e-6);
        VI.SetTimeout(gate_timeout);
        VI.Gate(pinML, gateState);
        BoolM1D actWaitVal(VI.Wait(pinML));
        VERBOSE_CHECK(checkEqual(pinML, false, actWaitVal)); // no timeout should occur
        if ( actWaitVal.AnyEqual(true) && (delay_us < ACTIVE_SETTLE_MAX_TIMEOUT_US) ) {
            std::cout << "GateOff delay_us(" << delay_us << ") < ACTIVE_SETTLE_MAX_TIMEOUT_US("
                                             << ACTIVE_SETTLE_MAX_TIMEOUT_US << ") may be reason for VI.Wait() reporting timeout was detected." << std::endl;
        }
        VI.SetTimeout(prior_timeout);
#else
        if (VI_GATE_OFF_LOZ == gateState) {
            FloatM1D forceValue   = FloatM1D(pinML.GetNumPins(), 0.0);
            FloatM1D forceRange   = VI.GetForceVRange(pinML);
            FloatM1D measureRange = VI.GetMeasureVRange(pinML);
            VI.Gate(pinML, VI_GATE_OFF_LOZ);
            VI.ForceV(pinML, forceValue, forceRange);
            VI.SetMeasureVRange(pinML, measureRange);
        }
        else if (VI_GATE_OFF_HIZ == gateState) {
            FloatM1D forceValue   = FloatM1D(pinML.GetNumPins(), 0.0);
            FloatM1D forceRange   = VI.GetForceIRange(pinML);
            VI.Gate(pinML, VI_GATE_OFF_HIZ);
            VI.ForceI(pinML, forceValue, forceRange);
        }
        else {
            VERBOSE_TEXT(std::cout << "GateOff gateState: " << gateState << " should be VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ" << std::endl);
            CHECK(false);
        }
        usleep(delay_us); // Remove when FW takes care of delays.
#endif
    }

    //----------------------------------------------------------------------------
    // Display a subset of /proc/meminfo entries
    // To see the description of each entry: > man proc
    void PrintMemInfo(bool printAll=false)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        // The set of /proc/meminfo entries that are normally displayed
        std::set<std::string> meminfoDisplay = { "MemTotal", "MemFree", "MemAvailable", "SwapCached", "SwapTotal", "SwapFree", "Shmem" };

        std::string line;
        const char *filename("/proc/meminfo");
        std::ifstream myfile (filename);
        if (myfile.is_open()) {
            std::cout << std::endl;
            std::cout << "Parsing file \"" << filename << "\"" << std::endl;
            while(getline (myfile,line)) {
                std::size_t endOfName = line.find(":");
                std::string name = line.substr(0, endOfName);
                if(printAll)
                    std::cout << line << std::endl;
                else {
                    if(meminfoDisplay.find(name) != meminfoDisplay.end()) {
                        std::cout << line << std::endl;
                    }
                }
            }
            myfile.close();
        }
        else {
            CHECK(false);
            std::cout << std::endl;
            std::cout << "PrintMemInfo was unable to open file \"" << filename << "\"" << std::endl;
        }
        std::cout << std::endl;
    }

   //----------------------------------------------------------------------------
#define ENABLE_FCM_PAGE_ERR_CHK
// Use the following to check the status in the midst of a property execution: chkFcmPageErr.check(__FILE__, __LINE__);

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
                    const unsigned int chkVicStat(reg.read(VIC_STAT));
                    const unsigned int chkVicFastClpFcmErr(reg.read(VIC_FASTCLP_FCM_ERR));
                    CHECK(0 == (chkVicStat & VIC_STAT_FCM_PAGE_ERR));
                    CHECK(0 == (chkVicFastClpFcmErr & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR));
                }
                if ( fromConstructor ) {
                    // Enable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, (VIC_GCSR_FCM_PAGE_ERR_EN_WE | VIC_GCSR_FCM_PAGE_ERR_EN));
                } else if ( fromDestructor ) {
                    // Disable FCM_PAGE_ERR checking in the FW
                    reg.write(VIC_GCSR, VIC_GCSR_FCM_PAGE_ERR_EN_WE);
                }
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

    // perform validation at end of individual test to make sure cached properties and
    // the associated FW registers are restored to defaults
    // to consider validation time, place object after PrintTestName object (see code below):
    // -----------------------
    //    PrintTestName();
    //    TMUVI100StatusValidator Validator;
    // -----------------------
    class TMUVI100StatusValidator {
    public:
        TMUVI100StatusValidator() {
            if(EnableDefaultValuesCheck){
                fprintf(stdout, "-- Enabled default values validation\n");
                pins = PinML("AllVi100"); //this will make the pins valid
            }
        }
        ~TMUVI100StatusValidator() {
            if(pins.ValidGroup()) {
                CheckDefaultsByAPIs(pins);
                CheckDefaultsByVIAPIs(pins);
            }
        }

    private:
        PinML pins;
    };

    class AutoMarker {
        const std::string Cxt;
    public:
        AutoMarker(std::string const& cxt) : Cxt(cxt) {
            if (Core::TesterBus::TesterItf::isLoggingOn()) {
                Cosmos::AutoLog log;
                log << "VI100TraceMark (Enter): " << Cxt << std::endl;
            }
        }
        ~AutoMarker() {
            if (Core::TesterBus::TesterItf::isLoggingOn()) {
                Cosmos::AutoLog log;
                log << "VI100TraceMark (Exit ): " << Cxt << std::endl;
            }
        }
        void appendMsg(std::string const& msg) {
            if (Core::TesterBus::TesterItf::isLoggingOn()) {
                Cosmos::AutoLog log;
                log << msg << std::endl;
            }
        }
    };
} // namespace

//------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
    PrintTestName();

    // CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6436, 0, 100))); // DMDxPpmu50ohmFixture (DMDx 50 Ohm Fixture), part number 650-6436
    UT_LoadBoardInfo(); // display load board info; no pass/fail needed

    // Initialize Global variables from opvars.
    Meas_Precision = floatVar("Meas_Precision");
    EnableDefaultValuesCheck = boolVar("EnableDefaultValuesCheck");

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
    // LTXC::VI100_SUP_LIB::enableCalBypass();

    // override LB_PRESENT because HUT doesn't test with a loadboard
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    VI100_CommonUtil::LbPresentBypass(vi100Rsrcs);
}

//------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
    PrintTestName();

    loopNo += 1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    if (1 == loopNo) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);
        std::cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName
                  << "\nSimulator     = " << ((isSimMode) ? "true" : "false") << std::endl;
    }

    // Only needed on first execution
    if (adapterBoardIsSet == false) {

        // check if THCTL is installed in 2nd bucket
        BoolS isSlot62Valid(false);
        SYS.TesterBoardInfo(TESTHEAD_CRATE, 62, isSlot62Valid);

        // calculate min and max of slot
        const int minSlot(0);
        const int maxSlot(isSlot62Valid ? 61 : 29);

        // iterate each slot
        int vi100Count(0);
        for ( int slot(minSlot); slot <= maxSlot; ++slot ) {
            BoolS slotValid(false);
            BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
            if (slotValid) {
                if (isDMDx() || isDxV()) {
                    if (brdInfo.PartNumber == PHX_VI100_16_PN)
                        ++vi100Count;
                    if (brdInfo.PartNumber == PHX_VI100_32_PN)
                        ++vi100Count;
                }
            }
        }
        std::cout << "InitializeAdapterBoard Number of VI100 boards: " << vi100Count << std::endl;

        StringS adapterBoardS("AdapterBoard_vi100");
        maxSites = 2;

        Adapterboard adapterBoard(adapterBoardS);
        if (adapterBoard.Valid()) {
            BaseSymbol *symb = TR_FindSymbol((const char *)adapterBoardS);
            if (symb != NULL) {
                EV_CURTP -> SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << adapterBoardS << std::endl;
                adapterBoardIsSet = true;
            }
        }
        CHECK(adapterBoardIsSet);
    }

    // Determine whether extra Verbose output is desired
    enableVerbose = (5 <= verboseLevel()) ? true : false;

    // Print memory values
    PrintMemInfo(enableVerbose);
}

//------------------------------------------------------------------------------
// Display Cage/Slot/FPGA info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();

    // perform at first loop only
    if (1 < loopNo)
        return;

    // Check the actual against the minimum FPGA revisions
    // FIXME review this change after BETA
    class FpgaRev
    {
    private:
        std::string Name;
        int Major, Minor, Rev;

    public:
        FpgaRev(const std::string Name, int Major, int Minor, int Rev)
            :Name(Name),  Major(Major), Minor(Minor), Rev(Rev)
            {}

        bool operator >=(const FpgaRev &rhs) const
            {
                return (isSimMode ? true : ((Major >= rhs.Major) && (Minor >= rhs.Minor) && (Rev >= rhs.Rev)));
            }

        void Display() const
            {
                std::cout << "  " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
            }

        void Display(int slot) const
        {
            std::cout << "       Slot " << std::setw(2) << std::setfill(' ') << slot << ", ";
            BoolS slotValid(false);
            StringS1D Info = SYS.GetHardwareType(slot, slotValid);
            //CHECK_EQUAL(true, slotValid);
            if ( slotValid ) {
                //CHECK_EQUAL(1, Info.GetSize());
                RStringS1DIter instr = Info.Begin();
                std::cout << "HWType " << *instr << ", ";
            }
            std::cout << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }
    };

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    std::cout << "Minimum FPGA Revisions" << std::endl;
    CPIn_FpgaRevMin.Display();
    VIC_FpgaRevMin_32_SEG1.Display();
    VIC_FpgaRevMin_32_SEG2.Display();
    std::cout << std::endl;

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    // for each installed VI100_PN
    std::cout << "Actual FPGA Revisions" << std::endl;
    const utl_IPinML iPinML = UTL_GetInternalPinML("AllVi100");
    Core::SitelessHwResource sitelessPinRsrc(iPinML.GetFilteredTesterBusResource()); // NOTE: use site less resource in case site(s) is(are) disable in the first HUT run
    for (Core::SlotRsrcIter i_slot(sitelessPinRsrc); !i_slot.atEnd(); ++i_slot) {
        IntS slot = i_slot.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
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
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName("SEG1-VIC-1854-FPGA Revision");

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
        }
    }
}

//------------------------------------------------------------------------------
// TEST Levels APIs.
//------------------------------------------------------------------------------
TEST(Levels)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    TMUVI100StatusValidator Validator;

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    FloatM1D const defClampImax(VI.GetClampImax(pins));
    FloatM1D const defClampImin(VI.GetClampImin(pins));
    FloatM1D const defClampVmax(VI.GetClampVmax(pins));
    FloatM1D const defClampVmin(VI.GetClampVmin(pins));

    const int TMULevels = 4;
    const double voh[TMULevels] = {-1.0,  3.5, -1.5, 4.9};
    const double vol[TMULevels] = {-1.5, -2.0,  1.5, 1.9};
    const double ioh[TMULevels] = {-5.0e-6,  35e-6, -150e-6, 4.9e-3};
    const double iol[TMULevels] = {-9.5e-6, -20e-6,  150e-6, 1.9e-3};
    const double ioffset[TMULevels] = {2e-6, 5e-6,  50e-6, 0.5e-3};
    const double resistor[TMULevels] = {1.0e5, 1.0e5, 1.0e4, 1.0e3};

    TMResultM stateRes;
    TMUCMPStateM1D cmpState(pins.GetNumPins());

    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    subTestHeader("Scalar cases for testing Voh, Vol, ReadCompareState, TestCompareState with VOLTAGE_MODE");

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    for(int combined_i = 0; combined_i < 2; ++combined_i)
    {
        for( int i = 0; i < TMULevels; ++i )
        {
            const double v_high = voh[i];
            const double v_low = vol[i];
            const double v_offset = 0.050; //set v_force using a 50mV offset of the cpov level

            if(0 == combined_i)
            {
                VERBOSE(TMU.SetVoh(pins, voh[i]));
                VERBOSE_CHECK(checkClose(pins, voh[i], TMU.GetVoh(pins), PRECISION));
                VERBOSE(TMU.SetVol(pins, vol[i]));
                VERBOSE_CHECK(checkClose(pins, vol[i], TMU.GetVol(pins), PRECISION));
            }
            else
            {
                VERBOSE(TMU.SetVohVol(pins, voh[i], vol[i]));
                VERBOSE_CHECK(checkClose(pins, voh[i], TMU.GetVoh(pins), PRECISION));
                VERBOSE_CHECK(checkClose(pins, vol[i], TMU.GetVol(pins), PRECISION));
            }

            for (int v_index = 0; v_index < 4; ++v_index)
            {
                double v_force;
                TMUCMPStateS exp_testState;

                switch(v_index)
                {
                    default:
                        /*FALL THROUGH*/
                    case 0: // test target: LOW
                        v_force = v_low - v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_LOW;      }
                        else                {   exp_testState = TMU_CMP_STATE_FLOAT;    }   // v_low > v_high so expected state differs
                        break;
                    case 1: // test target: FLOAT, just above vol
                        v_force = v_low + v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_FLOAT;    }
                        else                {   exp_testState = TMU_CMP_STATE_HIGH;     }   // v_low > v_high so expected state differs
                        break;
                    case 2: // test target: FLOAT, just below voh
                        v_force = v_high - v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_FLOAT;    }
                        else                {   exp_testState = TMU_CMP_STATE_LOW;      }   // v_low > v_high so expected state differs
                        break;
                    case 3: // test target: HIGH
                        v_force = v_high + v_offset;
                        if(v_high > v_low)  {   exp_testState = TMU_CMP_STATE_HIGH;     }
                        else                {   exp_testState = TMU_CMP_STATE_FLOAT;    }   // v_low > v_high so expected state differs
                        break;
                }

                const double maxrange = std::max({fabs(v_force), fabs(v_low), fabs(v_high)});
                VERBOSE(VI.ForceV(pins, v_force));
                VERBOSE(VI.SetMeasureVRange(pins, maxrange));
                WAIT_UNTIL_NOT_BUSY(pins, delay_us);

                ss.str(""); ss.clear();
                ss << " v_high  " << v_high <<
                    " v_low " << v_low <<
                    " v_force " << v_force <<
                    " exp_testState " << exp_testState;
                subTestHeader(ss.str());

                VERBOSE(TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, exp_testState));
                VERBOSE_CHECK(checkEqual(pins, exp_testState, cmpState));

                for(int state_i = TMU_CMP_STATE_LOW; state_i <= TMU_CMP_STATE_FLOAT; ++state_i)
                {
                    UTL::TMU_CMP_STATE state_test = static_cast<UTL::TMU_CMP_STATE>(state_i);
                    VERBOSE(TMU.TestCompareState (pins, state_test, TMU_CMP_VOLTAGE, stateRes));
                    TMResultM expTestResult((state_test == exp_testState) ? UTL::TM_PASS : UTL::TM_FAIL);
                    if (isSimMode)
                        CHECK_EQUAL(UTL::TM_PASS, stateRes);
                    else
                        CHECK_EQUAL(((state_test == exp_testState) ? UTL::TM_PASS : UTL::TM_FAIL), stateRes);
                }
            }
        }
    }

    VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    GATE_OFF(pins, delay_us);

    subTestHeader("Scalar cases for testing Ioh, Iol, ReadCompareState, TestCompareState with CURRENT_MODE");
    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT));

    for( int i = 0; i < TMULevels; ++i )
    {
        const double i_high = ioh[i];
        const double i_low = iol[i];
        const double i_offset = ioffset[i];

        std::set<int> usedInstance;
        const utl_IPinML ipinsA(UTL_GetInternalPinML(pins));
        for (utl_IPinMLIter pinIter = ipinsA.Begin(); !pinIter.End(); ++pinIter) {
            int instance((*pinIter).GetInstance());
            int channel((*pinIter).GetBoardChannel());

            if (usedInstance.count(instance) == 0) {
                PinML testPins;
                utl_IPinML itestPins;
                GetOneSpecificPinPerSegment(ipinsA, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                Core::Resource pinRsrc(itestPins.GetFilteredTesterBusResource());
                const int numTestPins(testPins.GetNumPins());
                TMUCMPStateM1D cmpState(numTestPins);

                // Mark the testpin as being used.
                for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                    int instance2(pItr->GetInstance());
                    usedInstance.insert(instance2);
                }
                VERBOSE(VI.ForceV(testPins, 0));
                if (!SetChannelSwitches(testPins, resistor[i], __CLASS_NAME__, __FILE__, __LINE__)) {
                    // Fail to change cal relay switch status
                    COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                }

                for(int combined_i = 0; combined_i < 2; ++combined_i)
                {
                    //SetIoh, Iol
                    if(0 == combined_i)
                    {
                        VERBOSE(TMU.SetIoh(testPins, ioh[i]));
                        VERBOSE_CHECK(checkClose(testPins, ioh[i], TMU.GetIoh(testPins), PRECISION));
                        VERBOSE(TMU.SetIol(testPins, iol[i]));
                        VERBOSE_CHECK(checkClose(testPins, iol[i], TMU.GetIol(testPins), PRECISION));
                    }
                    else
                    {
                        VERBOSE(TMU.SetIohIol(testPins, ioh[i], iol[i]));
                        VERBOSE_CHECK(checkClose(testPins, ioh[i], TMU.GetIoh(testPins), PRECISION));
                        VERBOSE_CHECK(checkClose(testPins, iol[i], TMU.GetIol(testPins), PRECISION));
                    }

                    for (int i_index = 0; i_index < 4; ++i_index)
                    {
                        double i_force;
                        TMUCMPStateS exp_testState;

                        switch(i_index)
                        {
                            default:
                                /*FALL THROUGH*/
                            case 0: // test target: LOW
                                i_force = i_low - i_offset;
                                if(i_high > i_low)  {   exp_testState = TMU_CMP_STATE_LOW;      }
                                else                {   exp_testState = TMU_CMP_STATE_FLOAT;    }   // i_low > i_high so expected state differs
                                break;
                            case 1: // test target: FLOAT, just above vol
                                i_force = i_low + i_offset;
                                if(i_high > i_low)  {   exp_testState = TMU_CMP_STATE_FLOAT;    }
                                else                {   exp_testState = TMU_CMP_STATE_HIGH;     }   // i_low > i_high so expected state differs
                                break;
                            case 2: // test target: FLOAT, just below voh
                                i_force = i_high - i_offset;
                                if(i_high > i_low)  {   exp_testState = TMU_CMP_STATE_FLOAT;    }
                                else                {   exp_testState = TMU_CMP_STATE_LOW;      }   // i_low > i_high so expected state differs
                                break;
                            case 3: // test target: HIGH
                                i_force = i_high + i_offset;
                                if(i_high > i_low)  {   exp_testState = TMU_CMP_STATE_HIGH;     }
                                else                {   exp_testState = TMU_CMP_STATE_FLOAT;    }   // i_low > i_high so expected state differs
                                break;
                        }

                        const double maxIrange = std::max({fabs(i_force), fabs(i_low), fabs(i_high)});
                        const double maxVrange = resistor[i] * maxIrange;
                        const double forceV(i_force * resistor[i]);
                        VERBOSE(VI.Force(testPins, VI_FORCE_V, forceV, maxVrange, maxIrange, maxIrange, -maxIrange, UTL_VOID));
                        VERBOSE(VI.SetMeasureVRange(testPins, maxVrange));

                        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                        WAIT_UNTIL_NOT_BUSY(testPins, delay_us);

                        ss.str(""); ss.clear();
                        ss << " i_high  " << i_high <<
                            " i_low " << i_low <<
                            " i_force " << i_force <<
                            " exp_testState " << exp_testState;
                        subTestHeader(ss.str());

                        VERBOSE(TMU.ReadCompareState(testPins, TMU_CMP_CURRENT, cmpState, exp_testState));
                        VERBOSE_CHECK(checkEqual(testPins, exp_testState, cmpState));

                        for(int state_i = TMU_CMP_STATE_LOW; state_i <= TMU_CMP_STATE_FLOAT; ++state_i)
                        {
                            UTL::TMU_CMP_STATE state_test = static_cast<UTL::TMU_CMP_STATE>(state_i);
                            VERBOSE(TMU.TestCompareState (testPins, state_test, TMU_CMP_CURRENT, stateRes));
                            TMResultM expTestResult((state_test == exp_testState) ? UTL::TM_PASS : UTL::TM_FAIL);
                            if (isSimMode)
                                CHECK_EQUAL(UTL::TM_PASS, stateRes);
                            else
                                CHECK_EQUAL(((state_test == exp_testState) ? UTL::TM_PASS : UTL::TM_FAIL), stateRes);
                        }

                        GATE_OFF(testPins, delay_us);
                    }
                }

                // disconnect resistor
                if (!ResetChannelSwitches(testPins, resistor[i], __CLASS_NAME__, __FILE__, __LINE__)) {
                    // Fail to change cal relay switch status
                    COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                }
            }
        }
    }

    //Restore to default
    subTestHeader("Restore Defaults");
    VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetClampsI(pins, defClampImax, defClampImin);
    VI.SetClampsV(pins, defClampVmax, defClampVmin);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    VI.SetMeasureIRange(pins, VI100_DEF_MEASURE_IRANGE);
    TMU.SetMeasureMode(pins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(pins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(pins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    GATE_OFF(pins, delay_us);
}

//------------------------------------------------------------------------------
// Test Measure Atomic APIs in TMU_MEASURE_VOLTAGE mode.
//------------------------------------------------------------------------------
TEST(MeasureVoltageAtomic)
{
    PrintTestName();
#ifdef ENABLE_FCM_PAGE_ERR_CHK
    ChkFcmPageErr chkFcmPageErr(__CLASS_NAME__, __FILE__, __LINE__);
#endif
    TMUVI100StatusValidator Validator;

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    PinML pins("All_A");
    CHECK(pins.Valid());

    struct TMUMeasureTestStruct
    {
        const TMU_MEASURE_TYPE type;
        const double timeout;
        const unsigned samples;
        const double expval;
        const int startedge;
        const int stopedge;
        const int startcomp;
        const int stopcomp;
        const int digitizemode;

        TMUMeasureTestStruct(TMU_MEASURE_TYPE type, double timeout, unsigned samples, double expval,
                             int startedge, int stopedge, int startcomp, int stopcomp, int digitizemode) :
                             type(type), timeout(timeout), samples(samples), expval(expval), startedge(startedge), stopedge(stopedge), startcomp(startcomp), stopcomp(stopcomp), digitizemode(digitizemode) {}
    };

    std::vector<TMUMeasureTestStruct> tmuMeasureTestStruct = {
        {   TMU_MEASURE_DIGITIZED,   0.2,   1,       0,                 -1,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {   TMU_MEASURE_DIGITIZED,   0.5,   5,  0.0009,                 -1,   -1,           -1,            -1,   TMU_DIGITIZE_ABSOLUTE },
        {   TMU_MEASURE_DIGITIZED,   5.0, 512,  0.0021,   TMU_FALLING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {  TMU_MEASURE_DUTY_CYCLE,   0.3,   1,      30,                 -1,   -1,           -1,            -1,                      -1 },
        {  TMU_MEASURE_DUTY_CYCLE,   0.3,   1,      30,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {  TMU_MEASURE_DUTY_CYCLE,   1.5,   5,      30,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   0.2,   1,  333.33,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   0.2,   1,  333.33,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   1.0,   5,  333.33,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   0.2,   1,   0.003,                 -1,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   0.2,   1,   0.003,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   1.0,   5,   0.003,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   0.2,   1,  0.0015,    TMU_RISING_EDGE,   -1, TMU_CMP_HIGH,   TMU_CMP_LOW,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   1.0,   5,  0.0015,   TMU_FALLING_EDGE,   -1,  TMU_CMP_LOW,  TMU_CMP_HIGH,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
    };

    const double wfStartValue(-5);
    const double wfStopOrPeakValue(5);
    const unsigned wfSamples(90);
    const double forceRange(5.0);
    const double wfSampleRate(30000.0);
    const unsigned wfLoopCount(0);
    const double voh(2.0);
    const double vol(-2.0);

    VERBOSE(VI.SetBandwidth(pins, 20e3));
    VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
    VERBOSE(VI.SetMeasureVRange(pins, forceRange));

    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", pins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", pins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE(TMU.SetVohVol(pins, voh, vol));
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
    VERBOSE(TMU.SetTriggerEventDelay(pins, 0));
    VERBOSE(TMU.SetTriggerTimeDelay(pins, 0));

    TMUStatusM1D status;
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    subTestHeader("Scalar cases for testing different kinds of measure types with VOLTAGE_MODE");

    for (auto& test : tmuMeasureTestStruct) {

        ss.str(""); ss.clear();
        ss << " MeasureType  " << test.type <<
            " MeasureSamples " << test.samples <<
            " ExpectedResult " << test.expval <<
            " StartEdge " << test.startedge <<
            " StartComparator " << test.startcomp <<
            " StopComparator " << test.stopcomp <<
            " DigitizeMode " << test.digitizemode;
        subTestHeader(ss.str());

        double tolerance((isSimMode) ? PRECISION : test.expval * Meas_Precision);
        // resize the results array to the expected number of samples
        results_samples.Resize(pins.GetNumPins(), test.samples, SV_CONTENT_LOSE);

        // Force back to the waveform initial level
        VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(pins, delay_us);

        VERBOSE(TMU.SetTimeout(test.timeout));

        switch (test.type) {
            case TMU_MEASURE_DIGITIZED:
            {
                if (test.startedge == -1 && test.samples == 1)
                    VERBOSE(TMU.SetDigitizeMeasure(pins, 1.0, static_cast<TMUDigitizeModeS>(test.digitizemode)));
                else if (test.startedge == -1 && test.samples != 1)
                    VERBOSE(TMU.SetDigitizeMeasure(pins, 1.0, test.samples, static_cast<TMUDigitizeModeS>(test.digitizemode)));
                else
                    VERBOSE(TMU.SetDigitizeMeasure(pins, 1.0, test.samples, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUDigitizeModeS>(test.digitizemode)));
            }
            break;
            case TMU_MEASURE_DUTY_CYCLE:
            {
                if (test.startedge == -1)
                    VERBOSE(TMU.SetDutyCycleMeasure(pins, 1.0));
                else if (test.samples == 1)
                    VERBOSE(TMU.SetDutyCycleMeasure(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge)));
                else
                    VERBOSE(TMU.SetDutyCycleMeasure(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples));
            }
            break;
            case TMU_MEASURE_FALL_TIME:
            {
                if (test.samples == 1)
                    VERBOSE(TMU.SetFallTimeMeasure(pins));
                else
                    VERBOSE(TMU.SetFallTimeMeasure(pins, test.samples));
            }
            break;
            case TMU_MEASURE_FREQUENCY:
            {
                if (test.startedge == -1)
                    VERBOSE(TMU.SetFrequencyMeasure(pins, 1.0));
                else if (test.samples == 1)
                    VERBOSE(TMU.SetFrequencyMeasure(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge)));
                else
                    VERBOSE(TMU.SetFrequencyMeasure(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples));
            }
            break;
            case TMU_MEASURE_PERIOD:
            {
                if (test.startedge == -1)
                    VERBOSE(TMU.SetPeriodMeasure(pins, 1.0));
                else if (test.samples == 1)
                    VERBOSE(TMU.SetPeriodMeasure(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge)));
                else
                    VERBOSE(TMU.SetPeriodMeasure(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples));
            }
            break;
            case TMU_MEASURE_PULSE_WIDTH:
            {
                if (test.samples == 1)
                    VERBOSE(TMU.SetPulseWidthMeasure(pins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp)));
                else
                    VERBOSE(TMU.SetPulseWidthMeasure(pins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp), test.samples));
            }
            break;
            case TMU_MEASURE_RISE_TIME:
            {
                if (test.samples == 1)
                    VERBOSE(TMU.SetRiseTimeMeasure(pins));
                else
                    VERBOSE(TMU.SetRiseTimeMeasure(pins, test.samples));
            }
            break;
        }

        VERBOSE_CHECK(checkEqual(pins, test.type, TMU.GetMeasurementType(pins)));
        VERBOSE_CHECK(checkEqual(pins, test.samples, TMU.GetMeasureSamples(pins)));
        if (test.startedge != -1) VERBOSE_CHECK(checkEqual(pins, test.startedge, TMU.GetStartEdge(pins)));
        if (test.startcomp != -1) VERBOSE_CHECK(checkEqual(pins, test.startcomp, TMU.GetStartComparator(pins)));
        if (test.stopcomp != -1) VERBOSE_CHECK(checkEqual(pins, test.stopcomp, TMU.GetStopComparator(pins)));
        if (test.digitizemode != -1) VERBOSE_CHECK(checkEqual(pins, test.digitizemode, TMU.GetDigitizeMode(pins)));
        VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, status));

        VERBOSE(TMU.Start(pins));
        VERBOSE(VI.StartWaveform(pins));
        if (!isSimMode && MINSAMPLES_STATUS_CHK < test.samples)
        {
            // only when multiple samples are capture
            // or capture is sometimes already finished on low sample counts
            VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING));
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_MEASURING, status));
        }
        VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
        VERBOSE(VI.StopWaveform(pins));
        WAIT_UNTIL_NOT_BUSY(pins, delay_us);

        // Check measure results as expected
        if (test.type == TMU_MEASURE_DIGITIZED) {
            if (1 < test.samples) {
                FloatM1D digitized_sample_expM1D(test.samples, 0);
                FloatM2D digitized_sample_expM2D(pins.GetNumPins(), test.samples);
                FloatM2D digitized_toleranceM2D(pins.GetNumPins(), test.samples);
                double digitized_exp[test.samples];
                double digitized_avg_exp(0.0);
                double prev(0.0);
                const double wfreq = (1 / wfSampleRate) * wfSamples;
                for (int i = 1; i < test.samples; ++i) {
                    digitized_exp[i] = (i % 2) ? test.expval : (wfreq - test.expval);
                    if (TMU_DIGITIZE_ABSOLUTE == test.digitizemode) {
                        prev += digitized_exp[i];
                        digitized_avg_exp += prev;
                        digitized_sample_expM1D.SetValue(i, prev);
                    }
                    else {
                        digitized_avg_exp += digitized_exp[i];
                        digitized_sample_expM1D.SetValue(i, digitized_exp[i]);
                    }
                }
                digitized_avg_exp /= test.samples;
                for (int n = 0; n < pins.GetNumPins(); ++n)
                    digitized_sample_expM2D.SetValue(n, digitized_sample_expM1D.Slice(0, test.samples -1));
                if (isSimMode)
                    digitized_toleranceM2D = PRECISION;
                else
                    digitized_toleranceM2D = digitized_sample_expM2D * Meas_Precision;

                VERBOSE(TMU.ReadMeasureAverage(pins, results_average, FloatM1D(pins.GetNumPins(), digitized_avg_exp)));
                VERBOSE_CHECK(checkClose(pins, digitized_avg_exp, results_average, tolerance));
                VERBOSE(TMU.ReadMeasureSamples(pins, results_samples, digitized_sample_expM2D));
                VERBOSE_CHECK(checkClose(pins, digitized_sample_expM2D, results_samples, digitized_toleranceM2D));
            }
            else {
                VERBOSE(TMU.ReadMeasureSamples(pins, results_samples, 0.0));
                CHECK_EQUAL(0.0, results_samples);
            }
        }
        else {
            VERBOSE(TMU.ReadMeasureAverage(pins, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
            VERBOSE(TMU.ReadMeasureSamples(pins, results_samples, test.expval));
            VERBOSE_CHECK(checkClose(pins, test.expval, results_average, tolerance));
            VERBOSE_CHECK(checkClose(pins, test.expval, results_samples, tolerance));
        }

        VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, status));
    }

    VERBOSE(VI.DeleteAllWaveforms());

    subTestHeader("Scalar cases for testing SetMeasureDelay with VOLTAGE_MODE");

    std::vector<TMUMeasureTestStruct> tmuDelayMeasureTestStruct = {
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0009,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0021,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,  -0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0009,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,   0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0021,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
    };

    PinML majorpins("pin2_A");
    PinML refpins("pin28_A");
    PinML delayallpins(majorpins+refpins);
    double tolerance;

    const double ref_wfStartValue(5);
    const double ref_wfStopOrPeakValue(-5);

    // Use SyncRef trigger to guarantee two waveforms starting in sync
    const StringS syncRefName("syncRefTMUTrigger");
    const PinML   trigPin("sysTrigOut1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
    VERBOSE(VI.ConnectSourceTrigger(delayallpins, VI_TRIGGER_START, syncRefName));

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", majorpins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", majorpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(VI.DefineTriangleWaveform("RefTestWaveform", refpins, ref_wfStartValue, ref_wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("RefTestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("RefTestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("RefTestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("RefTestWaveform"));
    VERBOSE(VI.SelectWaveform("RefTestWaveform", refpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetVohVol(delayallpins, voh, vol));

    for (auto& test : tmuDelayMeasureTestStruct) {

        ss.str(""); ss.clear();
        ss << " MeasureSamples " << test.samples <<
            " ExpectedResult " << test.expval <<
            " StartEdge " << test.startedge <<
            " StartComparator " << test.startcomp <<
            " StopEdge " << test.stopedge <<
            " StopComparator " << test.stopcomp;
        subTestHeader(ss.str());

        if (test.expval == 0)
            tolerance = (isSimMode) ? PRECISION : wfSamples/wfSampleRate;
        else
            tolerance = (isSimMode) ? PRECISION : test.expval * Meas_Precision;

        // resize the results array to the expected number of samples
        results_samples.Resize(majorpins.GetNumPins(), test.samples, SV_CONTENT_LOSE);
        status.Resize(majorpins.GetNumPins());

        // Force back to the waveform initial level
        VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
        VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

        VERBOSE(TMU.SetTimeout(test.timeout));
        if (test.samples == 1)
            VERBOSE(TMU.SetDelayMeasure(majorpins, refpins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUEdgeTypeS>(test.stopedge), static_cast<TMUComparatorS>(test.stopcomp)));
        else
            VERBOSE(TMU.SetDelayMeasure(majorpins, refpins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUEdgeTypeS>(test.stopedge), static_cast<TMUComparatorS>(test.stopcomp), test.samples));

        VERBOSE_CHECK(checkEqual(delayallpins, test.type, TMU.GetMeasurementType(delayallpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.samples, TMU.GetMeasureSamples(majorpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startedge, TMU.GetStartEdge(refpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startcomp, TMU.GetStartComparator(refpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopedge, TMU.GetStopEdge(majorpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopcomp, TMU.GetStopComparator(majorpins)));

        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));

        VERBOSE(TMU.Start(majorpins));
        VERBOSE(VI.StartWaveform(delayallpins));
        VERBOSE(SYS.GenerateTrigger(trigPin));
        if (!isSimMode && MINSAMPLES_STATUS_CHK < test.samples)
        {
            // only when multiple samples are capture
            // or capture is sometimes already finished on low sample counts
            VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_MEASURING));
            VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_MEASURING, status));
        }
        VERBOSE_CHECK(checkEqual(majorpins, false, TMU.Wait(majorpins)));
        VERBOSE(VI.StopWaveform(delayallpins));
        WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

        // Check measure results as expected
        VERBOSE(TMU.ReadMeasureAverage(majorpins, results_average, FloatM1D(majorpins.GetNumPins(), test.expval)));
        VERBOSE_CHECK(checkClose(majorpins, test.expval, results_average, tolerance));

        VERBOSE(TMU.ReadMeasureSamples(majorpins, results_samples, test.expval));
        VERBOSE_CHECK(checkClose(majorpins, test.expval, results_samples, tolerance));

        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));
    }

    VERBOSE(VI.DeleteAllWaveforms());
    VERBOSE(VI.DisconnectSourceTrigger(delayallpins, VI_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(trigPin));

    subTestHeader("non-Scalar cases for testing different measure types with VOLTAGE_MODE");
    PinML pinsGroupA;
    PinML pinsGroupB;
    PinML pinsAll("All_B");

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform2", pinsAll, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform2", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform2", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform2", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform2"));
    VERBOSE(VI.SelectWaveform("TestWaveform2", pinsAll));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetVohVol(pinsAll, voh, vol));

    VERBOSE(VI.ForceV(pinsAll, wfStartValue, forceRange));
    WAIT_UNTIL_NOT_BUSY(pinsAll, delay_us);

    bool groupA(true);
    FloatM1D exp_avgM1D(pinsAll.GetNumPins());
    FloatM1D toleranceM1D(pinsAll.GetNumPins());

    const double tmuNonScalarexpVal[] = {333.33, 0.0006};
    const unsigned tmuNonScalarSamples[] = {1, 5};

    for (int i = 0; i < pinsAll.GetNumPins(); ++i) {
        if (groupA) {
            pinsGroupA += pinsAll[i];
            exp_avgM1D.SetValue(i, tmuNonScalarexpVal[0]);
            toleranceM1D.SetValue(i, (isSimMode) ? PRECISION : tmuNonScalarexpVal[0] * Meas_Precision);
        }
        else {
            pinsGroupB += pinsAll[i];
            exp_avgM1D.SetValue(i, tmuNonScalarexpVal[1]);
            toleranceM1D.SetValue(i, (isSimMode) ? PRECISION : tmuNonScalarexpVal[1] * Meas_Precision);
        }
        groupA = !groupA;
    }

    VERBOSE(TMU.SetFrequencyMeasure(pinsGroupA, 1.0, TMU_RISING_EDGE, tmuNonScalarSamples[0]));
    VERBOSE(TMU.SetRiseTimeMeasure(pinsGroupB, tmuNonScalarSamples[1]));

    // resize the results array to the expected number of samples
    results_average.Resize(pinsAll.GetNumPins());
    VERBOSE(TMU.SetTimeout(1.0));
    VERBOSE(TMU.Start(pinsAll));
    VERBOSE(VI.StartWaveform(pinsAll));
    VERBOSE_CHECK(checkEqual(pinsAll, false, TMU.Wait(pinsAll)));
    VERBOSE(VI.StopWaveform(pinsAll));
    WAIT_UNTIL_NOT_BUSY(pinsAll, delay_us);

    // Check measure results as expected
    VERBOSE(TMU.ReadMeasureAverage(pinsAll, results_average, exp_avgM1D));
    VERBOSE_CHECK(checkClose(pinsAll, exp_avgM1D, results_average, toleranceM1D));

    VERBOSE(VI.DeleteAllWaveforms());

    // restore to default state
    subTestHeader("Restore Defaults");
    VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH);
    TMU.SetMeasureMode(pins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(pins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(pins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.SetDigitizeMeasure(pins, PRECISION, VI100_DIGITIZE_MODE_DFLT);
    TMU.SetRiseTimeMeasure(pins);
    GATE_OFF(pins, delay_us);
}

//------------------------------------------------------------------------------
// Test Measure Atomic APIs in TMU_MEASURE_CURRENT mode.
//------------------------------------------------------------------------------
TEST(MeasureCurrentAtomic)
{
    PrintTestName();
    TMUVI100StatusValidator Validator;

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    // FIXME: use "All_A" once the FW FS 0.66 is assimilated and corresponding VIC firmware is ready.
    // PinML pins("All_A");
    PinML pins("pin3_A+pin26_A");
    CHECK(pins.Valid());

    struct TMUMeasureTestStruct
    {
        const TMU_MEASURE_TYPE type;
        const double timeout;
        const unsigned samples;
        const double expval;
        const int startedge;
        const int stopedge;
        const int startcomp;
        const int stopcomp;
        const int digitizemode;

        TMUMeasureTestStruct(TMU_MEASURE_TYPE type, double timeout, unsigned samples, double expval,
                             int startedge, int stopedge, int startcomp, int stopcomp, int digitizemode) :
                             type(type), timeout(timeout), samples(samples), expval(expval), startedge(startedge), stopedge(stopedge), startcomp(startcomp), stopcomp(stopcomp), digitizemode(digitizemode) {}
    };

    std::vector<TMUMeasureTestStruct> tmuMeasureTestStruct = {
        {   TMU_MEASURE_DIGITIZED,   0.2,   1,       0,                 -1,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {   TMU_MEASURE_DIGITIZED,   0.5,   5,  0.0009,                 -1,   -1,           -1,            -1,   TMU_DIGITIZE_ABSOLUTE },
        {   TMU_MEASURE_DIGITIZED,   5.0, 512,  0.0021,   TMU_FALLING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {  TMU_MEASURE_DUTY_CYCLE,   0.3,   1,      30,                 -1,   -1,           -1,            -1,                      -1 },
        {  TMU_MEASURE_DUTY_CYCLE,   0.3,   1,      30,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {  TMU_MEASURE_DUTY_CYCLE,   1.5,   5,      30,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   0.2,   1,  333.33,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   0.2,   1,  333.33,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   1.0,   5,  333.33,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   0.2,   1,   0.003,                 -1,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   0.2,   1,   0.003,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   1.0,   5,   0.003,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   0.2,   1,  0.0015,    TMU_RISING_EDGE,   -1, TMU_CMP_HIGH,   TMU_CMP_LOW,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   1.0,   5,  0.0015,   TMU_FALLING_EDGE,   -1,  TMU_CMP_LOW,  TMU_CMP_HIGH,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
    };

    const double wfStartValue(-5);
    const double wfStopOrPeakValue(5);
    const unsigned wfSamples(90);
    const double forceRange(5.0);
    const double wfSampleRate(30000.0);
    const unsigned wfLoopCount(0);
    const double resistance(10e3);
    const double measureIRange(500e-6);
    const double ioh(200e-6);
    const double iol(-200e-6);

    VERBOSE(VI.SetBandwidth(pins, 20e3));
#if 1
    std::set<int> usedInstance;
    utl_IPinML const ipins(UTL_GetInternalPinML(pins));
    for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
        int instance((*pinIter).GetInstance());
        int channel((*pinIter).GetBoardChannel());
        if (usedInstance.count(instance) == 0) {
            PinML testPins;
            utl_IPinML itestPins;
            GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
            const int numTestPins(testPins.GetNumPins());
            // Mark the testpin as being used.
            for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                int instance2(pItr->GetInstance());
                usedInstance.insert(instance2);
            }
            VERBOSE(VI.ForceV(testPins, 0));
            if (!SetChannelSwitches(testPins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
                // Fail to change cal relay switch status
                COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
            }

            VERBOSE(VI.ForceV(testPins, wfStartValue, forceRange));
            VERBOSE(VI.SetClampsI(testPins, measureIRange, -measureIRange));
            VERBOSE(VI.SetMeasureIRange(testPins, measureIRange));

            VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            WAIT_UNTIL_NOT_BUSY(pins, delay_us);

            VERBOSE(VI.DefineTriangleWaveform("TestWaveform", testPins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
            VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
            VERBOSE(VI.LoadWaveform("TestWaveform"));
            VERBOSE(VI.SelectWaveform("TestWaveform", testPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(TMU.SetMeasureMode(testPins, TMU_MEASURE_CURRENT));
            VERBOSE(TMU.SetIohIol(testPins, ioh, iol));

            TMUStatusM1D status;
            FloatM2D results_samples (numTestPins);
            FloatM1D results_average (numTestPins);

            subTestHeader("Scalar cases for testing different kinds of measure types with CURRENT_MODE");

            for (auto& test : tmuMeasureTestStruct) {

                ss.str(""); ss.clear();
                ss << " MeasureType  " << test.type <<
                    " MeasureSamples " << test.samples <<
                    " ExpectedResult " << test.expval <<
                    " StartEdge " << test.startedge <<
                    " StartComparator " << test.startcomp <<
                    " StopComparator " << test.stopcomp <<
                    " DigitizeMode " << test.digitizemode;
                subTestHeader(ss.str());

                double tolerance((isSimMode) ? PRECISION : test.expval * Meas_Precision);
                // resize the results array to the expected number of samples
                results_samples.Resize(numTestPins, test.samples, SV_CONTENT_LOSE);

                VERBOSE(TMU.SetTimeout(test.timeout));

                switch (test.type) {
                    case TMU_MEASURE_DIGITIZED:
                    {
                        if (test.startedge == -1 && test.samples == 1)
                            VERBOSE(TMU.SetDigitizeMeasure(testPins, 1.0, static_cast<TMUDigitizeModeS>(test.digitizemode)));
                        else if (test.startedge == -1 && test.samples != 1)
                            VERBOSE(TMU.SetDigitizeMeasure(testPins, 1.0, test.samples, static_cast<TMUDigitizeModeS>(test.digitizemode)));
                        else
                            VERBOSE(TMU.SetDigitizeMeasure(testPins, 1.0, test.samples, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUDigitizeModeS>(test.digitizemode)));
                    }
                    break;
                    case TMU_MEASURE_DUTY_CYCLE:
                    {
                        if (test.startedge == -1)
                            VERBOSE(TMU.SetDutyCycleMeasure(testPins, 1.0));
                        else if (test.samples == 1)
                            VERBOSE(TMU.SetDutyCycleMeasure(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge)));
                        else
                            VERBOSE(TMU.SetDutyCycleMeasure(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples));
                    }
                    break;
                    case TMU_MEASURE_FALL_TIME:
                    {
                        if (test.samples == 1)
                            VERBOSE(TMU.SetFallTimeMeasure(testPins));
                        else
                            VERBOSE(TMU.SetFallTimeMeasure(testPins, test.samples));
                    }
                    break;
                    case TMU_MEASURE_FREQUENCY:
                    {
                        if (test.startedge == -1)
                            VERBOSE(TMU.SetFrequencyMeasure(testPins, 1.0));
                        else if (test.samples == 1)
                            VERBOSE(TMU.SetFrequencyMeasure(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge)));
                        else
                            VERBOSE(TMU.SetFrequencyMeasure(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples));
                    }
                    break;
                    case TMU_MEASURE_PERIOD:
                    {
                        if (test.startedge == -1)
                            VERBOSE(TMU.SetPeriodMeasure(testPins, 1.0));
                        else if (test.samples == 1)
                            VERBOSE(TMU.SetPeriodMeasure(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge)));
                        else
                            VERBOSE(TMU.SetPeriodMeasure(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples));
                    }
                    break;
                    case TMU_MEASURE_PULSE_WIDTH:
                    {
                        if (test.samples == 1)
                            VERBOSE(TMU.SetPulseWidthMeasure(testPins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp)));
                        else
                            VERBOSE(TMU.SetPulseWidthMeasure(testPins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp), test.samples));
                    }
                    break;
                    case TMU_MEASURE_RISE_TIME:
                    {
                        if (test.samples == 1)
                            VERBOSE(TMU.SetRiseTimeMeasure(testPins));
                        else
                            VERBOSE(TMU.SetRiseTimeMeasure(testPins, test.samples));
                    }
                    break;
                }

                VERBOSE_CHECK(checkEqual(testPins, test.type, TMU.GetMeasurementType(testPins)));
                VERBOSE_CHECK(checkEqual(testPins, test.samples, TMU.GetMeasureSamples(testPins)));
                if (test.startedge != -1) VERBOSE_CHECK(checkEqual(testPins, test.startedge, TMU.GetStartEdge(testPins)));
                if (test.startcomp != -1) VERBOSE_CHECK(checkEqual(testPins, test.startcomp, TMU.GetStartComparator(testPins)));
                if (test.stopcomp != -1) VERBOSE_CHECK(checkEqual(testPins, test.stopcomp, TMU.GetStopComparator(testPins)));
                if (test.digitizemode != -1) VERBOSE_CHECK(checkEqual(testPins, test.digitizemode, TMU.GetDigitizeMode(testPins)));
                VERBOSE(TMU.ReadStatus(testPins, status, TMU_STATUS_IDLE));
                VERBOSE_CHECK(checkEqual(testPins, TMU_STATUS_IDLE, status));

                VERBOSE(TMU.Start(testPins));
                VERBOSE(VI.StartWaveform(testPins));
                if (!isSimMode && MINSAMPLES_STATUS_CHK < test.samples)
                {
                    // only when multiple samples are capture
                    // or capture is sometimes already finished on low sample counts
                    VERBOSE(TMU.ReadStatus(testPins, status, TMU_STATUS_MEASURING));
                    VERBOSE_CHECK(checkEqual(testPins, TMU_STATUS_MEASURING, status));
                }
                VERBOSE_CHECK(checkEqual(testPins, false, TMU.Wait(testPins)));
                VERBOSE(VI.StopWaveform(testPins));

                // Force back to the waveform initial level
                VERBOSE(VI.ForceV(testPins, wfStartValue, forceRange));
                WAIT_UNTIL_NOT_BUSY(testPins, delay_us);

                // Check measure results as expected
                if (test.type == TMU_MEASURE_DIGITIZED) {
                    if (1 < test.samples) {
                        FloatM1D digitized_sample_expM1D(test.samples, 0);
                        FloatM2D digitized_sample_expM2D(numTestPins, test.samples);
                        FloatM2D digitized_toleranceM2D(numTestPins, test.samples);
                        double digitized_exp[test.samples];
                        double digitized_avg_exp(0.0);
                        double prev(0.0);
                        const double wfreq = (1 / wfSampleRate) * wfSamples;
                        for (int i = 1; i < test.samples; ++i) {
                            digitized_exp[i] = (i % 2) ? test.expval : (wfreq - test.expval);
                            if (TMU_DIGITIZE_ABSOLUTE == test.digitizemode) {
                                prev += digitized_exp[i];
                                digitized_avg_exp += prev;
                                digitized_sample_expM1D.SetValue(i, prev);
                            }
                            else {
                                digitized_avg_exp += digitized_exp[i];
                                digitized_sample_expM1D.SetValue(i, digitized_exp[i]);
                            }
                        }
                        digitized_avg_exp /= test.samples;
                        for (int n = 0; n < numTestPins; ++n)
                            digitized_sample_expM2D.SetValue(n, digitized_sample_expM1D.Slice(0, test.samples -1));
                        if (isSimMode)
                            digitized_toleranceM2D = PRECISION;
                        else
                            digitized_toleranceM2D = digitized_sample_expM2D * Meas_Precision;

                        VERBOSE(TMU.ReadMeasureAverage(testPins, results_average, FloatM1D(numTestPins, digitized_avg_exp)));
                        VERBOSE_CHECK(checkClose(testPins, digitized_avg_exp, results_average, tolerance));
                        VERBOSE(TMU.ReadMeasureSamples(testPins, results_samples, digitized_sample_expM2D));
                        VERBOSE_CHECK(checkClose(testPins, digitized_sample_expM2D, results_samples, digitized_toleranceM2D));
                    }
                    else {
                        VERBOSE(TMU.ReadMeasureSamples(testPins, results_samples, 0.0));
                        CHECK_EQUAL(0.0, results_samples);
                    }
                }
                else {
                    VERBOSE(TMU.ReadMeasureAverage(testPins, results_average, FloatM1D(numTestPins, test.expval)));
                    VERBOSE(TMU.ReadMeasureSamples(testPins, results_samples, test.expval));
                    VERBOSE_CHECK(checkClose(testPins, test.expval, results_average, tolerance));
                    VERBOSE_CHECK(checkClose(testPins, test.expval, results_samples, tolerance));
                }

                VERBOSE(TMU.ReadStatus(testPins, status, TMU_STATUS_IDLE));
                VERBOSE_CHECK(checkEqual(testPins, TMU_STATUS_IDLE, status));
            }

            VERBOSE(VI.DeleteAllWaveforms());
            GATE_OFF(testPins, delay_us);

            if (!ResetChannelSwitches(testPins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
                // Fail to change cal relay switch status
                COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
            }
        }
    }
#endif
#if 1
    subTestHeader("Scalar cases for testing SetMeasureDelay with CURRENT_MODE");

    std::vector<TMUMeasureTestStruct> tmuDelayMeasureTestStruct = {
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0009,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0021,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,  -0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0009,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,   0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0021,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
    };

    PinML majorpins("pin2_A");
    PinML refpins("pin28_A");
    PinML delayallpins(majorpins+refpins);
    double tolerance;

    const double ref_wfStartValue(5);
    const double ref_wfStopOrPeakValue(-5);

    TMUStatusM1D status;
    FloatM2D results_samples (majorpins.GetNumPins());
    FloatM1D results_average (majorpins.GetNumPins());

    if (!SetChannelSwitches(delayallpins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
        // Fail to change cal relay switch status
        COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
    }

    VERBOSE(VI.SetBandwidth(delayallpins, 20e3));
    VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
    VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
    VERBOSE(VI.SetClampsI(delayallpins, measureIRange, -measureIRange));
    VERBOSE(VI.SetMeasureIRange(delayallpins, measureIRange));

    VERBOSE(VI.Gate(delayallpins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

    // Use SyncRef trigger to guarantee two waveforms starting in sync
    const StringS syncRefName("syncRefTMUTrigger");
    const PinML   trigPin("sysTrigOut1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
    VERBOSE(VI.ConnectSourceTrigger(delayallpins, VI_TRIGGER_START, syncRefName));

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", majorpins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", majorpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(VI.DefineTriangleWaveform("RefTestWaveform", refpins, ref_wfStartValue, ref_wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("RefTestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("RefTestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("RefTestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("RefTestWaveform"));
    VERBOSE(VI.SelectWaveform("RefTestWaveform", refpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetMeasureMode(delayallpins, TMU_MEASURE_CURRENT));
    VERBOSE(TMU.SetIohIol(delayallpins, ioh, iol));

    for (auto& test : tmuDelayMeasureTestStruct) {

        ss.str(""); ss.clear();
        ss << " MeasureSamples " << test.samples <<
            " ExpectedResult " << test.expval <<
            " StartEdge " << test.startedge <<
            " StartComparator " << test.startcomp <<
            " StopEdge " << test.stopedge <<
            " StopComparator " << test.stopcomp;
        subTestHeader(ss.str());

        if (test.expval == 0)
            tolerance = (isSimMode) ? PRECISION : wfSamples/wfSampleRate;
        else
            tolerance = (isSimMode) ? PRECISION : test.expval * Meas_Precision;

        // resize the results array to the expected number of samples
        results_samples.Resize(majorpins.GetNumPins(), test.samples, SV_CONTENT_LOSE);
        status.Resize(majorpins.GetNumPins());

        VERBOSE(TMU.SetTimeout(test.timeout));
        if (test.samples == 1)
            VERBOSE(TMU.SetDelayMeasure(majorpins, refpins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUEdgeTypeS>(test.stopedge), static_cast<TMUComparatorS>(test.stopcomp)));
        else
            VERBOSE(TMU.SetDelayMeasure(majorpins, refpins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUEdgeTypeS>(test.stopedge), static_cast<TMUComparatorS>(test.stopcomp), test.samples));

        VERBOSE_CHECK(checkEqual(delayallpins, test.type, TMU.GetMeasurementType(delayallpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.samples, TMU.GetMeasureSamples(majorpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startedge, TMU.GetStartEdge(refpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startcomp, TMU.GetStartComparator(refpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopedge, TMU.GetStopEdge(majorpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopcomp, TMU.GetStopComparator(majorpins)));

        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));

        VERBOSE(TMU.Start(majorpins));
        VERBOSE(VI.StartWaveform(delayallpins));
        VERBOSE(SYS.GenerateTrigger(trigPin));
        if (!isSimMode && MINSAMPLES_STATUS_CHK < test.samples)
        {
            // only when multiple samples are capture
            // or capture is sometimes already finished on low sample counts
            VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_MEASURING));
            VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_MEASURING, status));
        }
        VERBOSE_CHECK(checkEqual(majorpins, false, TMU.Wait(majorpins)));
        VERBOSE(VI.StopWaveform(delayallpins));
        // Force back to the waveform initial level
        VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
        VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

        // Check measure results as expected
        VERBOSE(TMU.ReadMeasureAverage(majorpins, results_average, FloatM1D(majorpins.GetNumPins(), test.expval)));
        VERBOSE_CHECK(checkClose(majorpins, test.expval, results_average, tolerance));

        VERBOSE(TMU.ReadMeasureSamples(majorpins, results_samples, test.expval));
        VERBOSE_CHECK(checkClose(majorpins, test.expval, results_samples, tolerance));

        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));
    }

    VERBOSE(VI.DeleteAllWaveforms());
    VERBOSE(VI.DisconnectSourceTrigger(delayallpins, VI_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(trigPin));
    GATE_OFF(delayallpins, delay_us);

    if (!ResetChannelSwitches(delayallpins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
        // Fail to change cal relay switch status
        COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
    }

#endif

    // restore to default state
    PinML allpins(pins+delayallpins);
    VI.SetBandwidth(allpins, VI100_DEF_BANDWIDTH);
    VI.ForceV(allpins, 0,VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(allpins, VI100_DEF_MEASURE_VRANGE);
    VI.SetMeasureIRange(allpins, VI100_DEF_MEASURE_IRANGE);
    VI.SetClampsI(allpins, VI100_DEF_ICLAMP_MAX, VI100_DEF_ICLAMP_MIN);
    TMU.SetMeasureMode(allpins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(allpins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(allpins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.SetDigitizeMeasure(allpins, PRECISION, VI100_DIGITIZE_MODE_DFLT);
    TMU.SetRiseTimeMeasure(allpins);
    GATE_OFF(allpins, delay_us);
}

//------------------------------------------------------------------------------
// Test Measure Statements APIs in TMU_MEASURE_VOLTAGE mode.
//------------------------------------------------------------------------------
TEST(MeasureVoltage)
{
    PrintTestName();
    TMUVI100StatusValidator Validator;

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    PinML pins("All_A");
    CHECK(pins.Valid());

    struct TMUMeasureTestStruct
    {
        const TMU_MEASURE_TYPE type;
        const double timeout;
        const unsigned samples;
        const double expval;
        const int startedge;
        const int stopedge;
        const int startcomp;
        const int stopcomp;
        const int digitizemode;

        TMUMeasureTestStruct(TMU_MEASURE_TYPE type, double timeout, unsigned samples, double expval,
                             int startedge, int stopedge, int startcomp, int stopcomp, int digitizemode) :
                             type(type), timeout(timeout), samples(samples), expval(expval), startedge(startedge), stopedge(stopedge), startcomp(startcomp), stopcomp(stopcomp), digitizemode(digitizemode) {}
    };

    std::vector<TMUMeasureTestStruct> tmuMeasureTestStruct = {
        {   TMU_MEASURE_DIGITIZED,   0.2,   1,       0,    TMU_RISING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {   TMU_MEASURE_DIGITIZED,   0.5,   5,  0.0009,    TMU_RISING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_ABSOLUTE },
        {   TMU_MEASURE_DIGITIZED,   5.0, 512,  0.0021,   TMU_FALLING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {  TMU_MEASURE_DUTY_CYCLE,   0.3,   1,      30,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {  TMU_MEASURE_DUTY_CYCLE,   1.5,   5,      30,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   0.2,   1,  333.33,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   1.0,   5,  333.33,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   0.2,   1,   0.003,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   1.0,   5,   0.003,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   0.2,   1,  0.0015,    TMU_RISING_EDGE,   -1, TMU_CMP_HIGH,   TMU_CMP_LOW,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   1.0,   5,  0.0015,   TMU_FALLING_EDGE,   -1,  TMU_CMP_LOW,  TMU_CMP_HIGH,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
    };

    const double wfStartValue(-5);
    const double wfStopOrPeakValue(5);
    const unsigned wfSamples(90);
    const double forceRange(5.0);
    const double wfSampleRate(30000.0);
    const unsigned wfLoopCount(0);
    const double voh(2.0);
    const double vol(-2.0);

    VERBOSE(VI.SetBandwidth(pins, 20e3));
    VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
    VERBOSE(VI.SetMeasureVRange(pins, forceRange));

    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", pins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", pins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE(TMU.SetVohVol(pins, voh, vol));
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
    VERBOSE(TMU.SetTriggerEventDelay(pins, 0));
    VERBOSE(TMU.SetTriggerTimeDelay(pins, 0));

    TMUStatusM1D status;
    FloatM2D results_samples (pins.GetNumPins());
    FloatM1D results_average (pins.GetNumPins());

    subTestHeader("Scalar cases for testing different kinds of measure types with VOLTAGE_MODE");

    for (auto& test : tmuMeasureTestStruct) {

        ss.str(""); ss.clear();
        ss << " MeasureType  " << test.type <<
            " MeasureSamples " << test.samples <<
            " ExpectedResult " << test.expval <<
            " StartEdge " << test.startedge <<
            " StartComparator " << test.startcomp <<
            " StopComparator " << test.stopcomp <<
            " DigitizeMode " << test.digitizemode;
        subTestHeader(ss.str());

        double tolerance((isSimMode) ? PRECISION : test.expval * Meas_Precision);
        // resize the results array to the expected number of samples
        results_samples.Resize(pins.GetNumPins(), test.samples, SV_CONTENT_LOSE);

        FloatM1D digitized_sample_expM1D(test.samples, 0);
        FloatM2D digitized_sample_expM2D(pins.GetNumPins(), test.samples);
        FloatM2D digitized_toleranceM2D(pins.GetNumPins(), test.samples);
        if (test.type == TMU_MEASURE_DIGITIZED) {
            if (1 < test.samples) {
                double digitized_exp[test.samples];
                double digitized_avg_exp(0.0);
                double prev(0.0);
                const double wfreq = (1 / wfSampleRate) * wfSamples;
                for (int i = 1; i < test.samples; ++i) {
                    digitized_exp[i] = (i % 2) ? test.expval : (wfreq - test.expval);
                    if (TMU_DIGITIZE_ABSOLUTE == test.digitizemode) {
                        prev += digitized_exp[i];
                        digitized_avg_exp += prev;
                        digitized_sample_expM1D.SetValue(i, prev);
                    }
                    else {
                        digitized_avg_exp += digitized_exp[i];
                        digitized_sample_expM1D.SetValue(i, digitized_exp[i]);
                    }
                }
                digitized_avg_exp /= test.samples;
                for (int n = 0; n < pins.GetNumPins(); ++n)
                    digitized_sample_expM2D.SetValue(n, digitized_sample_expM1D.Slice(0, test.samples -1));
                if (isSimMode)
                    digitized_toleranceM2D = PRECISION;
                else
                    digitized_toleranceM2D = digitized_sample_expM2D * Meas_Precision;
            }
        }

        VERBOSE(TMU.SetTimeout(test.timeout));
        VERBOSE(VI.StartWaveform(pins));

        switch (test.type) {
            case TMU_MEASURE_DIGITIZED:
            {
                VERBOSE(TMU.MeasureDigitize(pins, 1.0, test.samples, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUDigitizeModeS>(test.digitizemode), results_samples, digitized_sample_expM2D));
            }
            break;
            case TMU_MEASURE_DUTY_CYCLE:
            {
                VERBOSE(TMU.MeasureDutyCycle(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
            }
            break;
            case TMU_MEASURE_FALL_TIME:
            {
                VERBOSE(TMU.MeasureFallTime(pins, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
                VERBOSE(TMU.MeasureFallTime(pins, UnsignedM1D(pins.GetNumPins(), test.samples), results_samples, FloatM2D(pins.GetNumPins(), test.samples, test.expval)));
            }
            break;
            case TMU_MEASURE_FREQUENCY:
            {
                VERBOSE(TMU.MeasureFrequency(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples, results_average, test.expval));
            }
            break;
            case TMU_MEASURE_PERIOD:
            {
                VERBOSE(TMU.MeasurePeriod(pins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
            }
            break;
            case TMU_MEASURE_PULSE_WIDTH:
            {
                VERBOSE(TMU.MeasurePulseWidth(pins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp), results_average, FloatM1D(pins.GetNumPins(), test.expval)));
                VERBOSE(TMU.MeasurePulseWidth(pins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp), UnsignedM1D(pins.GetNumPins(), test.samples), results_samples, FloatM2D(pins.GetNumPins(), test.samples, test.expval)));
            }
            break;
            case TMU_MEASURE_RISE_TIME:
            {
                VERBOSE(TMU.MeasureRiseTime(pins, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
                VERBOSE(TMU.MeasureRiseTime(pins, UnsignedM1D(pins.GetNumPins(), test.samples), results_samples, FloatM2D(pins.GetNumPins(), test.samples, test.expval)));
            }
            break;
        }

        VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, status));

        VERBOSE(VI.StopWaveform(pins));
        // Force back to the waveform initial level
        VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(pins, delay_us);

        // Check measure results as expected
        if (test.type == TMU_MEASURE_DIGITIZED) {
            if (1 < test.samples) {
                VERBOSE_CHECK(checkClose(pins, digitized_sample_expM2D, results_samples, digitized_toleranceM2D));
            }
            else {
                CHECK_EQUAL(0.0, results_samples);
            }
        }
        else {
            if (test.type == TMU_MEASURE_DUTY_CYCLE  ||
                test.type == TMU_MEASURE_FALL_TIME   ||
                test.type == TMU_MEASURE_FREQUENCY   ||
                test.type == TMU_MEASURE_PERIOD      ||
                test.type == TMU_MEASURE_PULSE_WIDTH ||
                test.type == TMU_MEASURE_RISE_TIME) {
                VERBOSE_CHECK(checkClose(pins, test.expval, results_average, tolerance));
            }
            if (test.type == TMU_MEASURE_FALL_TIME   ||
                test.type == TMU_MEASURE_PULSE_WIDTH ||
                test.type == TMU_MEASURE_RISE_TIME) {
                VERBOSE_CHECK(checkClose(pins, test.expval, results_samples, tolerance));
            }
        }
    }

    VERBOSE(VI.DeleteAllWaveforms());

    subTestHeader("Scalar cases for testing SetMeasureDelay with VOLTAGE_MODE");

    std::vector<TMUMeasureTestStruct> tmuDelayMeasureTestStruct = {
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0009,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0021,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,  -0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0009,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,   0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0021,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
    };

    PinML majorpins("pin2_A");
    PinML refpins("pin28_A");
    PinML delayallpins(majorpins+refpins);
    double tolerance;

    const double ref_wfStartValue(5);
    const double ref_wfStopOrPeakValue(-5);

    // Use SyncRef trigger to guarantee two waveforms starting in sync
    const StringS startSeqName("StartSyncBurst");
    const StringS syncRefName("syncRefTMUTrigger");
    const PinML   trigPin("sysTrigOut1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
    // Create data sequence for delaying waveform start
    {
        // do not VERBOSE within time sensitive seq recording
        Resource evsLinks("IMA0_EVSLINKS"); // THCTL event switch links resources
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        VERBOSE(SEQ.BeginRecording(startSeqName));
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setResource(evsLinks); // This will allocate the HW data sequencer
        SEQ.Wait(1.0e-3); // Force to delay 1ms before starting waveform
        SYS.GenerateTrigger(trigPin);
        VERBOSE(SEQ.EndRecording());
    }

    VERBOSE(VI.ConnectSourceTrigger(delayallpins, VI_TRIGGER_START, syncRefName));

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", majorpins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", majorpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(VI.DefineTriangleWaveform("RefTestWaveform", refpins, ref_wfStartValue, ref_wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("RefTestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("RefTestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("RefTestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("RefTestWaveform"));
    VERBOSE(VI.SelectWaveform("RefTestWaveform", refpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetVohVol(delayallpins, voh, vol));

    VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
    VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
    WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

    for (auto& test : tmuDelayMeasureTestStruct) {

        ss.str(""); ss.clear();
        ss << " MeasureSamples " << test.samples <<
            " ExpectedResult " << test.expval <<
            " StartEdge " << test.startedge <<
            " StartComparator " << test.startcomp <<
            " StopEdge " << test.stopedge <<
            " StopComparator " << test.stopcomp;
        subTestHeader(ss.str());

        if (test.expval == 0)
            tolerance = (isSimMode) ? PRECISION : wfSamples/wfSampleRate;
        else
            tolerance = (isSimMode) ? PRECISION : test.expval * Meas_Precision;

        // resize the results array to the expected number of samples
        results_samples.Resize(majorpins.GetNumPins(), test.samples, SV_CONTENT_LOSE);
        status.Resize(majorpins.GetNumPins());

        VERBOSE(TMU.SetTimeout(test.timeout));

        VERBOSE(VI.StartWaveform(delayallpins));
        VERBOSE(SEQ.SetTimeout(3.0));
        VERBOSE(SEQ.Start(startSeqName));

        VERBOSE(TMU.MeasureDelay(majorpins, refpins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUEdgeTypeS>(test.stopedge), static_cast<TMUComparatorS>(test.stopcomp), test.samples, results_samples, test.expval));

        VERBOSE(SEQ.Wait());
        VERBOSE(SEQ.Stop());

        VERBOSE_CHECK(checkEqual(delayallpins, test.type, TMU.GetMeasurementType(delayallpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.samples, TMU.GetMeasureSamples(majorpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startedge, TMU.GetStartEdge(refpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startcomp, TMU.GetStartComparator(refpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopedge, TMU.GetStopEdge(majorpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopcomp, TMU.GetStopComparator(majorpins)));
        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));

        VERBOSE(VI.StopWaveform(delayallpins));
        // Force back to the waveform initial level
        VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
        VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

        // Check measure results as expected
        VERBOSE_CHECK(checkClose(majorpins, test.expval, results_samples, tolerance));
    }

    VERBOSE(VI.DeleteAllWaveforms());
    VERBOSE(VI.DisconnectSourceTrigger(delayallpins, VI_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(trigPin));
    VERBOSE(SEQ.DeleteAll());

    // restore to default state
    subTestHeader("Restore Defaults");
    VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH);
    TMU.SetMeasureMode(pins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(pins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(pins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.SetDigitizeMeasure(pins, PRECISION, VI100_DIGITIZE_MODE_DFLT);
    TMU.SetRiseTimeMeasure(pins);
    GATE_OFF(pins, delay_us);
}

//------------------------------------------------------------------------------
// Test Measure Statements APIs in TMU_MEASURE_CURRENT mode.
//------------------------------------------------------------------------------
TEST(MeasureCurrent)
{
    PrintTestName();
    TMUVI100StatusValidator Validator;

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    // FIXME: use "All_A" once the FW FS 0.66 is assimilated and corresponding VIC firmware is ready.
    // PinML pins("All_A");
    PinML pins("pin3_A+pin26_A");
    CHECK(pins.Valid());

    struct TMUMeasureTestStruct
    {
        const TMU_MEASURE_TYPE type;
        const double timeout;
        const unsigned samples;
        const double expval;
        const int startedge;
        const int stopedge;
        const int startcomp;
        const int stopcomp;
        const int digitizemode;

        TMUMeasureTestStruct(TMU_MEASURE_TYPE type, double timeout, unsigned samples, double expval,
                             int startedge, int stopedge, int startcomp, int stopcomp, int digitizemode) :
                             type(type), timeout(timeout), samples(samples), expval(expval), startedge(startedge), stopedge(stopedge), startcomp(startcomp), stopcomp(stopcomp), digitizemode(digitizemode) {}
    };

    std::vector<TMUMeasureTestStruct> tmuMeasureTestStruct = {
        {   TMU_MEASURE_DIGITIZED,   0.2,   1,       0,    TMU_RISING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {   TMU_MEASURE_DIGITIZED,   0.5,   5,  0.0009,    TMU_RISING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_ABSOLUTE },
        {   TMU_MEASURE_DIGITIZED,   5.0, 512,  0.0021,   TMU_FALLING_EDGE,   -1,           -1,            -1,   TMU_DIGITIZE_RELATIVE },
        {  TMU_MEASURE_DUTY_CYCLE,   0.3,   1,      30,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {  TMU_MEASURE_DUTY_CYCLE,   1.5,   5,      30,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FALL_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   0.2,   1,  333.33,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_FREQUENCY,   1.0,   5,  333.33,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   0.2,   1,   0.003,    TMU_RISING_EDGE,   -1,           -1,            -1,                      -1 },
        {      TMU_MEASURE_PERIOD,   1.0,   5,   0.003,   TMU_FALLING_EDGE,   -1,           -1,            -1,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   0.2,   1,  0.0015,    TMU_RISING_EDGE,   -1, TMU_CMP_HIGH,   TMU_CMP_LOW,                      -1 },
        { TMU_MEASURE_PULSE_WIDTH,   1.0,   5,  0.0015,   TMU_FALLING_EDGE,   -1,  TMU_CMP_LOW,  TMU_CMP_HIGH,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   0.2,   1,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
        {   TMU_MEASURE_RISE_TIME,   1.0,   5,  0.0006,                 -1,   -1,           -1,            -1,                      -1 },
    };

    const double wfStartValue(-5);
    const double wfStopOrPeakValue(5);
    const unsigned wfSamples(90);
    const double forceRange(5.0);
    const double wfSampleRate(30000.0);
    const unsigned wfLoopCount(0);
    const double resistance(10e3);
    const double measureIRange(500e-6);
    const double ioh(200e-6);
    const double iol(-200e-6);

    VERBOSE(VI.SetBandwidth(pins, 20e3));
#if 1
    std::set<int> usedInstance;
    utl_IPinML const ipins(UTL_GetInternalPinML(pins));
    for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
        int instance((*pinIter).GetInstance());
        int channel((*pinIter).GetBoardChannel());
        if (usedInstance.count(instance) == 0) {
            PinML testPins;
            utl_IPinML itestPins;
            GetOneSpecificPinPerSegment(ipins, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
            const int numTestPins(testPins.GetNumPins());
            // Mark the testpin as being used.
            for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                int instance2(pItr->GetInstance());
                usedInstance.insert(instance2);
            }
            VERBOSE(VI.ForceV(testPins, 0));
            if (!SetChannelSwitches(testPins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
                // Fail to change cal relay switch status
                COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
            }

            VERBOSE(VI.ForceV(testPins, wfStartValue, forceRange));
            VERBOSE(VI.SetClampsI(testPins, measureIRange, -measureIRange));
            VERBOSE(VI.SetMeasureIRange(testPins, measureIRange));

            VERBOSE(VI.Gate(testPins, VI_GATE_ON));
            WAIT_UNTIL_NOT_BUSY(testPins, delay_us);

            VERBOSE(VI.DefineTriangleWaveform("TestWaveform", testPins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
            VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
            VERBOSE(VI.LoadWaveform("TestWaveform"));
            VERBOSE(VI.SelectWaveform("TestWaveform", testPins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(TMU.SetMeasureMode(testPins, TMU_MEASURE_CURRENT));
            VERBOSE(TMU.SetIohIol(testPins, ioh, iol));

            TMUStatusM1D status;
            FloatM2D results_samples (numTestPins);
            FloatM1D results_average (numTestPins);

            subTestHeader("Scalar cases for testing different kinds of measure types with CURRENT_MODE");

            for (auto& test : tmuMeasureTestStruct) {

                ss.str(""); ss.clear();
                ss << " MeasureType  " << test.type <<
                    " MeasureSamples " << test.samples <<
                    " ExpectedResult " << test.expval <<
                    " StartEdge " << test.startedge <<
                    " StartComparator " << test.startcomp <<
                    " StopComparator " << test.stopcomp <<
                    " DigitizeMode " << test.digitizemode;
                subTestHeader(ss.str());

                double tolerance((isSimMode) ? PRECISION : test.expval * Meas_Precision);
                // resize the results array to the expected number of samples
                results_samples.Resize(numTestPins, test.samples, SV_CONTENT_LOSE);

                FloatM1D digitized_sample_expM1D(test.samples, 0);
                FloatM2D digitized_sample_expM2D(pins.GetNumPins(), test.samples);
                FloatM2D digitized_toleranceM2D(pins.GetNumPins(), test.samples);
                if (test.type == TMU_MEASURE_DIGITIZED) {
                    if (1 < test.samples) {
                        double digitized_exp[test.samples];
                        double digitized_avg_exp(0.0);
                        double prev(0.0);
                        const double wfreq = (1 / wfSampleRate) * wfSamples;
                        for (int i = 1; i < test.samples; ++i) {
                            digitized_exp[i] = (i % 2) ? test.expval : (wfreq - test.expval);
                            if (TMU_DIGITIZE_ABSOLUTE == test.digitizemode) {
                                prev += digitized_exp[i];
                                digitized_avg_exp += prev;
                                digitized_sample_expM1D.SetValue(i, prev);
                            }
                            else {
                                digitized_avg_exp += digitized_exp[i];
                                digitized_sample_expM1D.SetValue(i, digitized_exp[i]);
                            }
                        }
                        digitized_avg_exp /= test.samples;
                        for (int n = 0; n < pins.GetNumPins(); ++n)
                            digitized_sample_expM2D.SetValue(n, digitized_sample_expM1D.Slice(0, test.samples -1));
                        if (isSimMode)
                            digitized_toleranceM2D = PRECISION;
                        else
                            digitized_toleranceM2D = digitized_sample_expM2D * Meas_Precision;
                    }
                }

                VERBOSE(TMU.SetTimeout(test.timeout));
                VERBOSE(VI.StartWaveform(testPins));

                switch (test.type) {
                    case TMU_MEASURE_DIGITIZED:
                    {
                        VERBOSE(TMU.MeasureDigitize(testPins, 1.0, test.samples, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUDigitizeModeS>(test.digitizemode), results_samples, digitized_sample_expM2D));
                    }
                    break;
                    case TMU_MEASURE_DUTY_CYCLE:
                    {
                        VERBOSE(TMU.MeasureDutyCycle(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
                    }
                    break;
                    case TMU_MEASURE_FALL_TIME:
                    {
                        VERBOSE(TMU.MeasureFallTime(testPins, results_average, FloatM1D(testPins.GetNumPins(), test.expval)));
                        VERBOSE(TMU.MeasureFallTime(testPins, test.samples, results_samples, test.expval));
                    }
                    break;
                    case TMU_MEASURE_FREQUENCY:
                    {
                        VERBOSE(TMU.MeasureFrequency(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples, results_average, test.expval));
                    }
                    break;
                    case TMU_MEASURE_PERIOD:
                    {
                        VERBOSE(TMU.MeasurePeriod(testPins, 1.0, static_cast<TMUEdgeTypeS>(test.startedge), test.samples, results_average, FloatM1D(pins.GetNumPins(), test.expval)));
                    }
                    break;
                    case TMU_MEASURE_PULSE_WIDTH:
                    {
                        VERBOSE(TMU.MeasurePulseWidth(testPins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp), results_average, FloatM1D(pins.GetNumPins(), test.expval)));
                        VERBOSE(TMU.MeasurePulseWidth(testPins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUComparatorS>(test.stopcomp), test.samples, results_samples, test.expval));
                    }
                    break;
                    case TMU_MEASURE_RISE_TIME:
                    {
                        VERBOSE(TMU.MeasureRiseTime(testPins, results_average, FloatM1D(testPins.GetNumPins(), test.expval)));
                        VERBOSE(TMU.MeasureRiseTime(testPins, test.samples, results_samples, test.expval));
                    }
                    break;
                }

                VERBOSE(TMU.ReadStatus(testPins, status, TMU_STATUS_IDLE));
                VERBOSE_CHECK(checkEqual(testPins, TMU_STATUS_IDLE, status));

                VERBOSE(VI.StopWaveform(testPins));
                // Force back to the waveform initial level
                VERBOSE(VI.ForceV(testPins, wfStartValue, forceRange));
                WAIT_UNTIL_NOT_BUSY(testPins, delay_us);

                // Check measure results as expected
                if (test.type == TMU_MEASURE_DIGITIZED) {
                    if (1 < test.samples) {
                        VERBOSE_CHECK(checkClose(testPins, digitized_sample_expM2D, results_samples, digitized_toleranceM2D));
                    }
                    else {
                        CHECK_EQUAL(0.0, results_samples);
                    }
                }
                else {
                    if (test.type == TMU_MEASURE_DUTY_CYCLE  ||
                        test.type == TMU_MEASURE_FALL_TIME   ||
                        test.type == TMU_MEASURE_FREQUENCY   ||
                        test.type == TMU_MEASURE_PERIOD      ||
                        test.type == TMU_MEASURE_PULSE_WIDTH ||
                        test.type == TMU_MEASURE_RISE_TIME) {
                        VERBOSE_CHECK(checkClose(testPins, test.expval, results_average, tolerance));
                    }
                    if (test.type == TMU_MEASURE_FALL_TIME   ||
                        test.type == TMU_MEASURE_PULSE_WIDTH ||
                        test.type == TMU_MEASURE_RISE_TIME) {
                        VERBOSE_CHECK(checkClose(testPins, test.expval, results_samples, tolerance));
                    }
                }
            }

            VERBOSE(VI.DeleteAllWaveforms());
            GATE_OFF(testPins, delay_us);

            if (!ResetChannelSwitches(testPins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
                // Fail to change cal relay switch status
                COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
            }
        }
    }
#endif
#if 1
    subTestHeader("Scalar cases for testing SetMeasureDelay with CURRENT_MODE");

    std::vector<TMUMeasureTestStruct> tmuDelayMeasureTestStruct = {
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0009,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0021,   TMU_RISING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0015,   TMU_RISING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,        0,  TMU_FALLING_EDGE,  TMU_RISING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,  -0.0006,  TMU_FALLING_EDGE,  TMU_RISING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,  -0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.5,   5,   0.0009,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW, TMU_CMP_HIGH,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,        0,   TMU_RISING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   0.1,   1,   0.0006,   TMU_RISING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0021,  TMU_FALLING_EDGE, TMU_FALLING_EDGE, TMU_CMP_HIGH,  TMU_CMP_LOW,   -1 },
        { TMU_MEASURE_DELAY,   1.0,  10,   0.0015,  TMU_FALLING_EDGE, TMU_FALLING_EDGE,  TMU_CMP_LOW,  TMU_CMP_LOW,   -1 },
    };

    PinML majorpins("pin2_A");
    PinML refpins("pin28_A");
    PinML delayallpins(majorpins+refpins);
    double tolerance;

    const double ref_wfStartValue(5);
    const double ref_wfStopOrPeakValue(-5);

    TMUStatusM1D status;
    FloatM2D results_samples (majorpins.GetNumPins());

    if (!SetChannelSwitches(delayallpins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
        // Fail to change cal relay switch status
        COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
    }

    VERBOSE(VI.SetBandwidth(delayallpins, 20e3));
    VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
    VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
    VERBOSE(VI.SetClampsI(delayallpins, measureIRange, -measureIRange));
    VERBOSE(VI.SetMeasureIRange(delayallpins, measureIRange));

    VERBOSE(VI.Gate(delayallpins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

    // Use SyncRef trigger to guarantee two waveforms starting in sync
    const StringS startSeqName("StartSyncBurst");
    const StringS syncRefName("syncRefTMUTrigger");
    const PinML   trigPin("sysTrigOut1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
    // Create data sequence for delaying waveform start
    {
        // do not VERBOSE within time sensitive seq recording
        Resource evsLinks("IMA0_EVSLINKS"); // THCTL event switch links resources
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        VERBOSE(SEQ.BeginRecording(startSeqName));
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setResource(evsLinks); // This will allocate the HW data sequencer
        SEQ.Wait(1.0e-3); // Force to delay 1ms before starting waveform
        SYS.GenerateTrigger(trigPin);
        VERBOSE(SEQ.EndRecording());
    }

    VERBOSE(VI.ConnectSourceTrigger(delayallpins, VI_TRIGGER_START, syncRefName));

    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", majorpins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", majorpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(VI.DefineTriangleWaveform("RefTestWaveform", refpins, ref_wfStartValue, ref_wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("RefTestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("RefTestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("RefTestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("RefTestWaveform"));
    VERBOSE(VI.SelectWaveform("RefTestWaveform", refpins));
    VERBOSE(VI.PrepareWaveform());

    VERBOSE(TMU.SetMeasureMode(delayallpins, TMU_MEASURE_CURRENT));
    VERBOSE(TMU.SetIohIol(delayallpins, ioh, iol));

    for (auto& test : tmuDelayMeasureTestStruct) {

        ss.str(""); ss.clear();
        ss << " MeasureSamples " << test.samples <<
            " ExpectedResult " << test.expval <<
            " StartEdge " << test.startedge <<
            " StartComparator " << test.startcomp <<
            " StopEdge " << test.stopedge <<
            " StopComparator " << test.stopcomp;
        subTestHeader(ss.str());

        if (test.expval == 0)
            tolerance = (isSimMode) ? PRECISION : wfSamples/wfSampleRate;
        else
            tolerance = (isSimMode) ? PRECISION : test.expval * Meas_Precision;

        // resize the results array to the expected number of samples
        results_samples.Resize(majorpins.GetNumPins(), test.samples, SV_CONTENT_LOSE);
        status.Resize(majorpins.GetNumPins());

        VERBOSE(TMU.SetTimeout(test.timeout));

        VERBOSE(VI.StartWaveform(delayallpins));
        VERBOSE(SEQ.SetTimeout(3.0));
        VERBOSE(SEQ.Start(startSeqName));

        VERBOSE(TMU.MeasureDelay(majorpins, refpins, static_cast<TMUEdgeTypeS>(test.startedge), static_cast<TMUComparatorS>(test.startcomp), static_cast<TMUEdgeTypeS>(test.stopedge), static_cast<TMUComparatorS>(test.stopcomp), test.samples, results_samples, test.expval));

        VERBOSE(SEQ.Wait());
        VERBOSE(SEQ.Stop());

        VERBOSE_CHECK(checkEqual(delayallpins, test.type, TMU.GetMeasurementType(delayallpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.samples, TMU.GetMeasureSamples(majorpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startedge, TMU.GetStartEdge(refpins)));
        VERBOSE_CHECK(checkEqual(refpins, test.startcomp, TMU.GetStartComparator(refpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopedge, TMU.GetStopEdge(majorpins)));
        VERBOSE_CHECK(checkEqual(majorpins, test.stopcomp, TMU.GetStopComparator(majorpins)));
        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));

        VERBOSE(TMU.ReadStatus(majorpins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(majorpins, TMU_STATUS_IDLE, status));

        VERBOSE(VI.StopWaveform(delayallpins));
        // Force back to the waveform initial level
        VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
        VERBOSE(VI.ForceV(refpins, ref_wfStartValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

        // Check measure results as expected
        VERBOSE_CHECK(checkClose(majorpins, test.expval, results_samples, tolerance));
    }

    VERBOSE(VI.DeleteAllWaveforms());
    VERBOSE(VI.DisconnectSourceTrigger(delayallpins, VI_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(trigPin));
    VERBOSE(SEQ.DeleteAll());
    GATE_OFF(delayallpins, delay_us);

    if (!ResetChannelSwitches(delayallpins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
        // Fail to change cal relay switch status
        COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
    }

#endif

    // restore to default state
    PinML allpins(pins+delayallpins);
    VI.SetBandwidth(allpins, VI100_DEF_BANDWIDTH);
    VI.ForceV(allpins, 0,VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(allpins, VI100_DEF_MEASURE_VRANGE);
    VI.SetMeasureIRange(allpins, VI100_DEF_MEASURE_IRANGE);
    VI.SetClampsI(allpins, VI100_DEF_ICLAMP_MAX, VI100_DEF_ICLAMP_MIN);
    TMU.SetMeasureMode(allpins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(allpins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(allpins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.SetDigitizeMeasure(allpins, PRECISION, VI100_DIGITIZE_MODE_DFLT);
    TMU.SetRiseTimeMeasure(allpins);
    GATE_OFF(allpins, delay_us);
}

//------------------------------------------------------------------------------
// TEST Wait API.
//------------------------------------------------------------------------------
TEST(Wait)
{
    PrintTestName();
    TMUVI100StatusValidator Validator;

    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    PinML pins("All_A");
    CHECK(pins.Valid());

    const double wfStartValue(-5);
    const double wfStopOrPeakValue(5);
    const unsigned wfSamples(90);
    const double forceRange(5.0);
    const double wfSampleRate(30000.0);
    const unsigned wfLoopCount(0);
    const double voh(2.0);
    const double vol(-2.0);
    TMUStatusM1D status;

    VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
    VERBOSE(VI.SetMeasureVRange(pins, forceRange));

    VERBOSE(VI.SetBandwidth(pins, 20e3));
    VERBOSE(VI.DefineTriangleWaveform("TestWaveform", pins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
    VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
    VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
    VERBOSE(VI.LoadWaveform("TestWaveform"));
    VERBOSE(VI.SelectWaveform("TestWaveform", pins));
    VERBOSE(VI.PrepareWaveform());

    subTestHeader("TMU.Wait timeout - no waveform is generated");
    VERBOSE(TMU.SetTimeout(100e-3));
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE(TMU.SetVohVol(pins, voh, vol));
    VERBOSE(TMU.SetFallTimeMeasure(pins));
    VERBOSE(TMU.Start(pins));
    if (!isSimMode)
        VERBOSE_CHECK(checkEqual(pins, true, TMU.Wait(pins)));
    // restore TMU status after finishing
    VERBOSE(VI.StartWaveform(pins));
    VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
    VERBOSE(VI.StopWaveform(pins));

    subTestHeader("TMU.Wait timeout - timeout value is too short");
    VERBOSE(TMU.SetTimeout(1e-6));
    VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
    VERBOSE(VI.SetMeasureVRange(pins, forceRange));
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE(TMU.SetVohVol(pins, voh, vol));
    VERBOSE(TMU.SetRiseTimeMeasure(pins, 100));
    VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_IDLE));
    VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, status));

    VERBOSE(TMU.Start(pins));
    VERBOSE(VI.StartWaveform(pins));
    VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING));
    VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_MEASURING, status));
    if (!isSimMode)
        VERBOSE_CHECK(checkEqual(pins, true, TMU.Wait(pins)));
    VERBOSE(VI.StopWaveform(pins));
    VERBOSE(VI.DeleteAllWaveforms());

    // restore to default state
    VI.ForceV(pins, 0, VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH);
    TMU.SetVohVol(pins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(pins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.SetRiseTimeMeasure(pins);
    GATE_OFF(pins, delay_us);
}

//------------------------------------------------------------------------------
// TEST SetTrigger, SetTriggerEventDelay, SetTriggerTimeDelay APIs.
//------------------------------------------------------------------------------
TEST(Triggers)
{
    PrintTestName();
    TMUVI100StatusValidator Validator;

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    PinML pins("All_A");
    CHECK(pins.Valid());

    const double wfStartValue(-5);
    const double wfStopOrPeakValue(5);
    const unsigned wfSamples(90);
    const double forceRange(5.0);
    const double voh(2.0);
    const double vol(-2.0);

    VERBOSE(VI.SetBandwidth(pins, 20e3));
    VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
    VERBOSE(VI.SetMeasureVRange(pins, forceRange));

    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    WAIT_UNTIL_NOT_BUSY(pins, delay_us);

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE(TMU.SetVohVol(pins, voh, vol));

    TMUStatusM1D status;
    FloatM2D results_samples (pins.GetNumPins());
    const double timeout(100e-3);
    const double samplecnt(10);
    const double invalidMeasureValue(888.77e-3);

    subTestHeader("SetTrigger with TMU_TRIGGER_ON_SYNCREF behaves correctly");
    {
        const double wfSampleRate(30000.0);
        const unsigned wfLoopCount(0);
        const double expval(0.0006);
        const double tolerance((isSimMode) ? PRECISION : expval * Meas_Precision);
        const StringS syncRefName("syncRefTMUTrigger");
        const PinML trigPin("sysTrigOut1");

        VERBOSE(VI.DefineTriangleWaveform("TestWaveform", pins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("TestWaveform", forceRange));
        VERBOSE(VI.SetWaveformSampleRate("TestWaveform", wfSampleRate));
        VERBOSE(VI.SetWaveformLoopCount("TestWaveform", wfLoopCount));
        VERBOSE(VI.LoadWaveform("TestWaveform"));
        VERBOSE(VI.SelectWaveform("TestWaveform", pins));
        VERBOSE(VI.PrepareWaveform());

        VERBOSE(TMU.SetInvalidMeasureValue(pins, invalidMeasureValue));
        VERBOSE(TMU.SetTimeout(timeout));
        VERBOSE(TMU.SetRiseTimeMeasure(pins, samplecnt));

        VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
        VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRefName));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(checkEqual(pins, syncRefName, TMU.GetTriggerSyncRef(pins)));

        VERBOSE(VI.StartWaveform(pins));
        VERBOSE(TMU.Start(pins));

        // Check the TMU doesn't start measuring if no trigger
        VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_IDLE));
        VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, status));

        if (!isSimMode)
            VERBOSE_CHECK(checkEqual(pins, true, TMU.Wait(pins)));
        VERBOSE(TMU.ReadMeasureSamples(pins, results_samples, invalidMeasureValue));
        VERBOSE_CHECK(checkEqual(pins, FloatM2D(pins.GetNumPins(), samplecnt, invalidMeasureValue), results_samples));

        // Check the TMU does start measuring if trigger has been generated
        VERBOSE(TMU.Start(pins));
        VERBOSE(SYS.GenerateTrigger(trigPin));

        VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_MEASURING));
        VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_MEASURING, status));
        VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));

        VERBOSE(VI.StopWaveform(pins));
        VERBOSE(SYS.DisconnectSyncRef(trigPin));

        VERBOSE(TMU.ReadMeasureSamples(pins, results_samples, expval));
        VERBOSE_CHECK(checkClose(pins, expval, results_samples, tolerance));
    }
    VERBOSE(VI.DeleteAllWaveforms());

    subTestHeader("SetTrigger with TriggeEventDelay behaves correctly on SetRiseTimeMeasure, SetFallTimeMeasure, SetPulseWidthMeasure");
    {
        struct TMUTriggerEventDelayTestStruct
        {
            const TMU_MEASURE_TYPE type;
            const double wf1expval;
            const double wf2expval;

            TMUTriggerEventDelayTestStruct(TMU_MEASURE_TYPE type, double wf1expval, double wf2expval) :
                                           type(type), wf1expval(wf1expval), wf2expval(wf2expval) {}
        };
        std::vector<TMUTriggerEventDelayTestStruct> tmuTriggerEventDelayTestStruct = {
            {TMU_MEASURE_FALL_TIME,   0.0006,  0.0009},
            {TMU_MEASURE_RISE_TIME,   0.0006,  0.0009},
            {TMU_MEASURE_PULSE_WIDTH, 0.0015, 0.00225},
        };

        const double wf1SampleRate(30000);
        const double wf2SampleRate(20000);
        const unsigned wf1LoopCount(5);
        const unsigned wf2LoopCount(0);
        const unsigned eventDelay(2);
        FloatM1D sample_expM1D(samplecnt, 0);
        FloatM2D sample_expM2D(pins.GetNumPins(), samplecnt);
        FloatM2D toleranceM2D(pins.GetNumPins(), samplecnt);

        VERBOSE(TMU.SetTimeout(1));

        for (auto& test: tmuTriggerEventDelayTestStruct) {
            for (int i = 0; i < wf1LoopCount-eventDelay; ++i)
                sample_expM1D.SetValue(i, test.wf1expval);
            for (int i = wf1LoopCount-eventDelay; i < samplecnt; ++i)
                sample_expM1D.SetValue(i, test.wf2expval);
            for (int n = 0; n < pins.GetNumPins(); ++n)
                sample_expM2D.SetValue(n, sample_expM1D.Slice(0, samplecnt -1));
            if (isSimMode)
                toleranceM2D = PRECISION;
            else
                toleranceM2D = sample_expM2D * Meas_Precision;

            VERBOSE(VI.ForceV(pins, wfStartValue, forceRange));
            WAIT_UNTIL_NOT_BUSY(pins, delay_us);

            VERBOSE(VI.DefineTriangleWaveform("TestWaveform1", pins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformRange("TestWaveform1", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("TestWaveform1", wf1SampleRate));
            VERBOSE(VI.SetWaveformLoopCount("TestWaveform1", wf1LoopCount));
            VERBOSE(VI.LoadWaveform("TestWaveform1"));
            VERBOSE(VI.SelectWaveform("TestWaveform1", pins));
            VERBOSE(VI.PrepareWaveform());

            VERBOSE(VI.DefineTriangleWaveform("TestWaveform2", pins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
            VERBOSE(VI.SetWaveformRange("TestWaveform2", forceRange));
            VERBOSE(VI.SetWaveformSampleRate("TestWaveform2", wf2SampleRate));
            VERBOSE(VI.SetWaveformLoopCount("TestWaveform2", wf2LoopCount));
            VERBOSE(VI.LoadWaveform("TestWaveform2"));

            VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
            VERBOSE(TMU.SetTriggerEventDelay(pins, eventDelay));
            switch (test.type) {
                case TMU_MEASURE_FALL_TIME:
                    VERBOSE(TMU.SetFallTimeMeasure(pins, samplecnt));
                    break;
                case TMU_MEASURE_RISE_TIME:
                    VERBOSE(TMU.SetRiseTimeMeasure(pins, samplecnt));
                    break;
                case TMU_MEASURE_PULSE_WIDTH:
                    VERBOSE(TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, samplecnt));
                    break;
            }

            VERBOSE(TMU.Start(pins));
            // waveform1 with samplerate = 30000
            VERBOSE(VI.StartWaveform(pins));
            VERBOSE(VI.Wait(pins));
            // waveform2 with samplerate = 20000
            VERBOSE(VI.SelectWaveform("TestWaveform2", pins));
            VERBOSE(VI.PrepareWaveform());
            VERBOSE(VI.StartWaveform(pins));

            VERBOSE(TMU.Wait(pins));
            VERBOSE(TMU.ReadMeasureSamples(pins, results_samples, sample_expM2D));
            VERBOSE_CHECK(checkClose(pins, sample_expM2D, results_samples, toleranceM2D));
            VERBOSE(VI.StopWaveform(pins));
        }
        VERBOSE(VI.DeleteAllWaveforms());
    }

    subTestHeader("SetTrigger with TriggeEventDelay behaves correctly on SetDelayMeasure");
    {
        PinML majorpins("pin2_A");
        PinML refpins("pin28_A");
        PinML delayallpins(majorpins+refpins);

        const double wf1SampleRate(30000);
        const double wf2SampleRate(20000);
        const unsigned wf1LoopCount(5);
        const unsigned wf2LoopCount(0);
        const double wf1expval(-0.0015);
        const double wf2expval(-0.00225);
        const unsigned eventDelay(2);
        FloatM1D sample_expM1D(samplecnt, 0);
        FloatM2D sample_expM2D(majorpins.GetNumPins(), samplecnt);
        FloatM2D toleranceM2D(majorpins.GetNumPins(), samplecnt);

        for (int i = 0; i < wf1LoopCount-eventDelay; ++i)
            sample_expM1D.SetValue(i, wf1expval);
        for (int i = wf1LoopCount-eventDelay; i < samplecnt; ++i)
            sample_expM1D.SetValue(i, wf2expval);
        for (int n = 0; n < majorpins.GetNumPins(); ++n)
            sample_expM2D.SetValue(n, sample_expM1D.Slice(0, samplecnt -1));
        if (isSimMode)
            toleranceM2D = PRECISION;
        else
            toleranceM2D = sample_expM2D * Meas_Precision;

        VERBOSE(VI.ForceV(majorpins, wfStartValue, forceRange));
        VERBOSE(VI.ForceV(refpins, wfStopOrPeakValue, forceRange));
        WAIT_UNTIL_NOT_BUSY(delayallpins, delay_us);

        // Use SyncRef trigger to guarantee two waveforms starting in sync
        const StringS syncRefName("syncRefTMUTrigger");
        const PinML   trigPin("sysTrigOut1");

        VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
        VERBOSE(VI.ConnectSourceTrigger(delayallpins, VI_TRIGGER_START, syncRefName));

        VERBOSE(VI.DefineTriangleWaveform("TestWaveform1", majorpins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("TestWaveform1", forceRange));
        VERBOSE(VI.SetWaveformSampleRate("TestWaveform1", wf1SampleRate));
        VERBOSE(VI.SetWaveformLoopCount("TestWaveform1", wf1LoopCount));
        VERBOSE(VI.LoadWaveform("TestWaveform1"));
        VERBOSE(VI.SelectWaveform("TestWaveform1", majorpins));
        VERBOSE(VI.DefineTriangleWaveform("RefTestWaveform1", refpins, wfStopOrPeakValue, wfStartValue, wfSamples, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("RefTestWaveform1", forceRange));
        VERBOSE(VI.SetWaveformSampleRate("RefTestWaveform1", wf1SampleRate));
        VERBOSE(VI.SetWaveformLoopCount("RefTestWaveform1", wf1LoopCount));
        VERBOSE(VI.LoadWaveform("RefTestWaveform1"));
        VERBOSE(VI.SelectWaveform("RefTestWaveform1", refpins));
        VERBOSE(VI.PrepareWaveform());

        VERBOSE(VI.DefineTriangleWaveform("TestWaveform2", majorpins, wfStartValue, wfStopOrPeakValue, wfSamples, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("TestWaveform2", forceRange));
        VERBOSE(VI.SetWaveformSampleRate("TestWaveform2", wf2SampleRate));
        VERBOSE(VI.SetWaveformLoopCount("TestWaveform2", wf2LoopCount));
        VERBOSE(VI.LoadWaveform("TestWaveform2"));
        VERBOSE(VI.DefineTriangleWaveform("RefTestWaveform2", refpins, wfStopOrPeakValue, wfStartValue, wfSamples, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("RefTestWaveform2", forceRange));
        VERBOSE(VI.SetWaveformSampleRate("RefTestWaveform2", wf2SampleRate));
        VERBOSE(VI.SetWaveformLoopCount("RefTestWaveform2", wf2LoopCount));
        VERBOSE(VI.LoadWaveform("RefTestWaveform2"));

        VERBOSE(TMU.SetTrigger(majorpins, majorpins, TMU_TRIGGER_IMMEDIATE));
        VERBOSE(TMU.SetTriggerEventDelay(majorpins, eventDelay));
        VERBOSE(TMU.SetDelayMeasure(majorpins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, samplecnt));

        VERBOSE(TMU.Start(majorpins));
        // waveform1 with samplerate = 30000
        VERBOSE(VI.StartWaveform(delayallpins));
        VERBOSE(SYS.GenerateTrigger(trigPin));
        VERBOSE(VI.Wait(delayallpins));
        // waveform2 with samplerate = 20000
        VERBOSE(VI.SelectWaveform("TestWaveform2", majorpins));
        VERBOSE(VI.SelectWaveform("RefTestWaveform2", refpins));
        VERBOSE(VI.PrepareWaveform());
        VERBOSE(VI.StartWaveform(delayallpins));
        VERBOSE(SYS.GenerateTrigger(trigPin));

        VERBOSE(TMU.Wait(majorpins));
        VERBOSE(TMU.ReadMeasureSamples(majorpins, results_samples, sample_expM2D));
        VERBOSE_CHECK(checkClose(majorpins, sample_expM2D, results_samples, toleranceM2D));
        VERBOSE(VI.StopWaveform(delayallpins));
        VERBOSE(VI.DisconnectSourceTrigger(delayallpins, VI_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef(trigPin));
        VERBOSE(VI.DeleteAllWaveforms());
    }

    subTestHeader("SetTrigger with TriggeTimeDelay behaves correctly on FrequencyByCount");
    {
        const double wfStartValue_freq(0);
        const double wfStopOrPeakValue_freq(3);
        const double wfSampleRate_freq(500000);
        const unsigned wfSamples_freq(6);
        const unsigned pulseCount(2);
        const double expFrequency(wfSampleRate_freq/wfSamples_freq);
        const double tolerance_freq = (isSimMode) ? PRECISION : expFrequency * Meas_Precision;
        const unsigned wfLoopCount_freq(10);
        FloatM1D results_freq;

        VERBOSE(VI.ForceV(pins, wfStartValue_freq, forceRange));
        VERBOSE(VI.SetMeasureVRange(pins, forceRange));
        WAIT_UNTIL_NOT_BUSY(pins, delay_us);

        VERBOSE(TMU.SetTimeout(timeout));
        VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE));
        VERBOSE(TMU.SetTriggerTimeDelay(pins, 0));

        VERBOSE(VI.SetBandwidth(pins, 160e3));
        VERBOSE(VI.DefineTriangleWaveform("TestWaveformFreq", pins, wfStartValue_freq, wfStopOrPeakValue_freq, wfSamples_freq, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("TestWaveformFreq", forceRange));
        VERBOSE(VI.SetWaveformSampleRate("TestWaveformFreq", wfSampleRate_freq));
        VERBOSE(VI.SetWaveformLoopCount("TestWaveformFreq", wfLoopCount_freq));
        VERBOSE(VI.LoadWaveform("TestWaveformFreq"));
        VERBOSE(VI.SelectWaveform("TestWaveformFreq", pins));
        VERBOSE(VI.PrepareWaveform());

        //Measure expected frequency if TriggerTimeDelay is 0
        // VERBOSE(VI.StartWaveform(pins));
        // VERBOSE(TMU.MeasureFrequencyByCount(pins, pulseCount, expFrequency, results_freq, expFrequency));
        // VERBOSE_CHECK(checkClose(pins, expFrequency, results_freq, tolerance_freq));
        // VERBOSE(VI.StopWaveform(pins));

        //With TriggerTimeDelay = waveform running time, no pulse count will happen
        const double delaytime(wfSamples_freq/wfSampleRate_freq*wfLoopCount_freq);
        VERBOSE(TMU.SetTriggerTimeDelay(pins, delaytime));
        VERBOSE(VI.StartWaveform(pins));
        VERBOSE(TMU.MeasureFrequencyByCount(pins, pulseCount, expFrequency, results_freq, 0));
        VERBOSE_CHECK(checkClose(pins, 0, results_freq, PRECISION));
        VERBOSE(VI.StopWaveform(pins));
        VERBOSE(VI.DeleteAllWaveforms());
    }

    // Restore to default
    FloatM1D results_freq;
    VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH);
    VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    TMU.SetMeasureMode(pins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(pins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(pins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
    TMU.SetTriggerEventDelay(pins, 0);
    TMU.SetTriggerTimeDelay(pins, 0);
    TMU.SetDigitizeMeasure(pins, PRECISION, VI100_DIGITIZE_MODE_DFLT);
    TMU.MeasureFrequencyByCount(pins, 1, VI100_FREQUENCY_HIGH_DFLT, results_freq, VI100_FREQUENCY_HIGH_DFLT);
    TMU.SetRiseTimeMeasure(pins);
    TMU.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
    GATE_OFF(pins, delay_us);
}

//------------------------------------------------------------------------------
// Test MeasureFrequencyByCount related APIs.
//------------------------------------------------------------------------------
TEST(FrequencyByCount)
{
    PrintTestName();
    TMUVI100StatusValidator Validator;

    std::stringstream ss;
    int delay_us(0);
    delay_us = intVar("Force_Meas_Delay_us", delay_us);

    PinML pins("All_B");
    CHECK(pins.Valid());

    FloatM1D const defClampImax(VI.GetClampImax(pins));
    FloatM1D const defClampImin(VI.GetClampImin(pins));
    FloatM1D const defClampVmax(VI.GetClampVmax(pins));
    FloatM1D const defClampVmin(VI.GetClampVmin(pins));

    struct TMUFrequencyByCountTestStruct
    {
        const VIWaveformTypeS wfType;
        const double wfStartValue;
        const double wfStopOrPeakValue;
        const unsigned wfSamples;
        const double forceVRange;
        const double wfSampleRate;
        const unsigned wfLoopCount;
        const double timeout;
        const unsigned pulsecount;
        const double levelhigh; //VOH or IOH
        const double levellow;  //VOL or IOL
        const TMU_MEASURE_MODE mode;
        const TMU_EDGE_TYPE edge;

        TMUFrequencyByCountTestStruct(VIWaveformTypeS wfType, double wfStartValue, double wfStopOrPeakValue, unsigned wfSamples,
                                      double forceVRange, double wfSampleRate, unsigned wfLoopCount,
                                      double timeout, unsigned pulsecount, double levelhigh, double levellow, TMU_MEASURE_MODE mode, TMU_EDGE_TYPE edge) :
                                      wfType(wfType), wfStartValue(wfStartValue), wfStopOrPeakValue(wfStopOrPeakValue), wfSamples(wfSamples),
                                      forceVRange(forceVRange), wfSampleRate(wfSampleRate), wfLoopCount(wfLoopCount),
                                      timeout(timeout), pulsecount(pulsecount), levelhigh(levelhigh), levellow(levellow), mode(mode), edge(edge) {}
    };

    std::vector<TMUFrequencyByCountTestStruct> tmuFrequencyByCountTestStruct = {
        {VI_WAVEFORM_TRIANGLE,  -5,     5,   90,  5.0,   30000.0,  0,  1.0,  200,     2,     -2,  TMU_MEASURE_VOLTAGE, TMU_FALLING_EDGE},
        {VI_WAVEFORM_RAMP,     2.5,  -2.5,  100,  5.0,  100000.0,  0,  1.0,  400,     1,     -1,  TMU_MEASURE_VOLTAGE, TMU_FALLING_EDGE},
        {VI_WAVEFORM_TRIANGLE,  -5,     5,   90,  5.0,   30000.0,  0,  1.0,  100,  2e-3,  -2e-3,  TMU_MEASURE_CURRENT,  TMU_RISING_EDGE},
    };

    VERBOSE(VI.SetBandwidth(pins, 20e3));
    VERBOSE(TMU.SetTriggerEventDelay(pins, 0));
    VERBOSE(TMU.SetTriggerTimeDelay(pins, 0));

    const double resistance(1e3);
    const uint32_t maxCount = VI100_DIGITAL_FREQ_COUNT_MAX;
    const double maxGateTime = VI100_READ_GATE_TIME_MAX;
    double tolerance;

    for (auto& test : tmuFrequencyByCountTestStruct) {
        const double expFrequency(test.wfSampleRate/test.wfSamples);
        double expgatetime(min(min(maxCount, test.pulsecount) / expFrequency, maxGateTime));
        if (expgatetime < SEG1::VIC::TM_FREQ_GATE_GATE_LSB) expgatetime = 0;
        const double expResolution((expgatetime == 0) ? NAN : 1./expgatetime);

        ss.str(""); ss.clear();
        ss << " pulseCount " << test.pulsecount <<
            " Voh/Ioh " << test.levelhigh <<
            " Vol/Iol " << test.levellow <<
            " TriggerEdge " << test.edge;
        subTestHeader(ss.str());

        VERBOSE(VI.ForceV(pins, test.wfStartValue, test.forceVRange));
        VERBOSE(VI.SetMeasureVRange(pins, test.forceVRange));

        if (test.wfType == VI_WAVEFORM_TRIANGLE)
            VERBOSE(VI.DefineTriangleWaveform("TestWaveform", pins, test.wfStartValue, test.wfStopOrPeakValue, test.wfSamples, VI_FORCE_V));
        else if (test.wfType == VI_WAVEFORM_RAMP)
            VERBOSE(VI.DefineRampWaveform("TestWaveform", pins, test.wfStartValue, test.wfStopOrPeakValue, test.wfSamples, VI_FORCE_V));
        VERBOSE(VI.SetWaveformRange("TestWaveform", test.forceVRange));
        VERBOSE(VI.SetWaveformSampleRate("TestWaveform", test.wfSampleRate));
        VERBOSE(VI.SetWaveformLoopCount("TestWaveform", test.wfLoopCount));
        VERBOSE(VI.LoadWaveform("TestWaveform"));
        VERBOSE(VI.SelectWaveform("TestWaveform", pins));
        VERBOSE(VI.PrepareWaveform());

        VERBOSE(TMU.SetTimeout(test.timeout));
        VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, test.edge));

        if (test.mode == TMU_MEASURE_VOLTAGE) {
            TMUStatusM1D status;
            FloatM1D results_freq;
            UnsignedM1D result_pulseCount;
            FloatM1D result_GateTime;
            FloatM1D result_Resolution;

            VERBOSE(VI.Gate(pins, VI_GATE_ON));
            WAIT_UNTIL_NOT_BUSY(pins, delay_us);

            VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
            VERBOSE(TMU.SetVohVol(pins, test.levelhigh, test.levellow));

            VERBOSE(VI.StartWaveform(pins));

            VERBOSE(TMU.MeasureFrequencyByCount(pins, test.pulsecount, expFrequency, results_freq, expFrequency));
            VERBOSE_CHECK(checkEqual(pins, false, TMU.Wait(pins)));
            VERBOSE(TMU.ReadStatus(pins, status, TMU_STATUS_IDLE));
            VERBOSE_CHECK(checkEqual(pins, TMU_STATUS_IDLE, status));

            tolerance = (isSimMode) ? PRECISION : expFrequency * Meas_Precision;
            VERBOSE_CHECK(checkClose(pins, expFrequency, results_freq, tolerance));

            tolerance = (isSimMode) ? PRECISION : test.pulsecount * Meas_Precision;
            VERBOSE(TMU.ReadPulseCount(pins, result_pulseCount, test.pulsecount));
            VERBOSE_CHECK(checkClose(pins, test.pulsecount, result_pulseCount, tolerance));

            tolerance = (isSimMode) ? PRECISION : expgatetime * Meas_Precision;
            VERBOSE(TMU.ReadGateTime(pins, result_GateTime, expgatetime));
            VERBOSE_CHECK(checkClose(pins, expgatetime, result_GateTime, tolerance));

            tolerance = (isSimMode) ? PRECISION : expResolution * Meas_Precision;
            VERBOSE(TMU.ReadResolution(pins, result_Resolution, expResolution));
            VERBOSE_CHECK(checkClose(pins, expResolution, result_Resolution, tolerance));

            VERBOSE(VI.StopWaveform(pins));
            GATE_OFF(pins, delay_us);
        }
        else if (test.mode == TMU_MEASURE_CURRENT) {
            TMUStatusM1D status;
            FloatM1D results_freq;
            UnsignedM1D result_pulseCount;
            FloatM1D result_GateTime;
            FloatM1D result_Resolution;

            const double measureIRange(test.forceVRange/resistance);
            VERBOSE(VI.SetClampsI(pins, measureIRange, -measureIRange));
            VERBOSE(VI.SetMeasureIRange(pins, measureIRange));

            VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT));
            VERBOSE(TMU.SetIohIol(pins, test.levelhigh, test.levellow));

            std::set<int> usedInstance;
            const utl_IPinML ipinsA(UTL_GetInternalPinML(pins));
            for (utl_IPinMLIter pinIter = ipinsA.Begin(); !pinIter.End(); ++pinIter) {
                int instance((*pinIter).GetInstance());
                int channel((*pinIter).GetBoardChannel());

                if (usedInstance.count(instance) == 0) {
                    PinML testPins;
                    utl_IPinML itestPins;
                    GetOneSpecificPinPerSegment(ipinsA, testPins, itestPins, channel, instance & 1); // channel number is 0-base, want to match resource.
                    Core::Resource pinRsrc(itestPins.GetFilteredTesterBusResource());
                    const int numTestPins(testPins.GetNumPins());
                    TMUCMPStateM1D cmpState(numTestPins);

                    // Mark the testpin as being used.
                    for(utl_IPinMLIter pItr = itestPins.Begin(); !pItr.End(); ++pItr) {
                        int instance2(pItr->GetInstance());
                        usedInstance.insert(instance2);
                    }

                    if (!SetChannelSwitches(testPins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
                        // Fail to change cal relay switch status
                        COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                    }

                    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
                    WAIT_UNTIL_NOT_BUSY(testPins, delay_us);

                    VERBOSE(VI.StartWaveform(testPins));

                    VERBOSE(TMU.MeasureFrequencyByCount(testPins, test.pulsecount, expFrequency, results_freq, expFrequency));
                    VERBOSE_CHECK(checkEqual(testPins, false, TMU.Wait(testPins)));
                    VERBOSE(TMU.ReadStatus(testPins, status, TMU_STATUS_IDLE));
                    VERBOSE_CHECK(checkEqual(testPins, TMU_STATUS_IDLE, status));

                    tolerance = (isSimMode) ? PRECISION : expFrequency * Meas_Precision;
                    VERBOSE_CHECK(checkClose(testPins, expFrequency, results_freq, tolerance));

                    tolerance = (isSimMode) ? PRECISION : test.pulsecount * Meas_Precision;
                    VERBOSE(TMU.ReadPulseCount(testPins, result_pulseCount, test.pulsecount));
                    VERBOSE_CHECK(checkClose(testPins, test.pulsecount, result_pulseCount, tolerance));

                    tolerance = (isSimMode) ? PRECISION : expgatetime * Meas_Precision;
                    VERBOSE(TMU.ReadGateTime(testPins, result_GateTime, expgatetime));
                    VERBOSE_CHECK(checkClose(testPins, expgatetime, result_GateTime, tolerance));

                    tolerance = (isSimMode) ? PRECISION : expResolution * Meas_Precision;
                    VERBOSE(TMU.ReadResolution(testPins, result_Resolution, expResolution));
                    VERBOSE_CHECK(checkClose(testPins, expResolution, result_Resolution, tolerance));

                    VERBOSE(VI.StopWaveform(testPins));
                    GATE_OFF(testPins, delay_us);

                    // disconnect resistor
                    if (!ResetChannelSwitches(testPins, resistance, __CLASS_NAME__, __FILE__, __LINE__)) {
                        // Fail to change cal relay switch status
                        COSMOS_THROW(Cosmos::RuntimeError, "Cal relay switch error", "Risk of Cal Relay hot switch is detected.");
                    }
                }
            }
        }
        VERBOSE(VI.DeleteAllWaveforms());
    }

    // restore to default state
    subTestHeader("Restore Defaults");
    FloatM1D results_freq;
    VI.SetBandwidth(pins, VI100_DEF_BANDWIDTH);
    VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    VI.SetClampsI(pins, defClampImax, defClampImin);
    VI.SetClampsV(pins, defClampVmax, defClampVmin);
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    VI.SetMeasureIRange(pins, VI100_DEF_MEASURE_IRANGE);
    TMU.SetMeasureMode(pins, VI100_MEASURE_MODE_DFLT);
    TMU.SetVohVol(pins, VI100_VOH_DFLT, VI100_VOL_DFLT);
    TMU.SetIohIol(pins, VI100_IOH_DFLT, VI100_IOL_DFLT);
    TMU.MeasureFrequencyByCount(pins, 1, VI100_FREQUENCY_HIGH_DFLT, results_freq, VI100_FREQUENCY_HIGH_DFLT);
    TMU.SetRiseTimeMeasure(pins);
    TMU.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
}

//------------------------------------------------------------------------------
// TEST TMU Initialize API
// This test block already contains CheckNonDefaultsByAPIs and CheckNonDefaultRegisters
// No need to include TMUVI100StatusValidator in the beginning.
//------------------------------------------------------------------------------
TEST(Initialize)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    std::stringstream ss;

    // Levels
    VERBOSE(TMU.SetVohVol(pins, 1, -1));
    VERBOSE(TMU.SetIohIol(pins, 1e-6, -1e-6));
    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT));
    // Misc, call SetTimeout with small value before MeasureFrequencyByCount
    VERBOSE(TMU.SetTimeout(1e-9));
    // Triggers
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE));
    VERBOSE(TMU.SetTriggerTimeDelay(pins, 1e-6));
    // TMU Measure
    FloatM1D results_freq;
    VERBOSE(TMU.SetInvalidMeasureValue(pins, 88877));
    VERBOSE(TMU.MeasureFrequencyByCount(pins, 10, 1000, results_freq, 1000)); // with IohIol 1uA and Irange 5mA in TMU_MEASURE_CURRENT, the small fluctuation can make some pluse count
    // TSU Measure
    const StringS syncRefName("syncRef2TMUTrigger");
    const PinML trigPin("sysTrigOut2");
    VERBOSE(SYS.ConnectSyncRef(trigPin, syncRefName));
    VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRefName));
    VERBOSE(TMU.SetTriggerEventDelay(pins, 1));
    VERBOSE(TMU.SetDigitizeMeasure(pins, 20.0e6, 10, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE));
    VERBOSE(TMU.SetDelayMeasure(pins, pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 256));
    VERBOSE(VI.SetClampsI(pins, 5e-6, -5e-6));
    VERBOSE(VI.SetMeasureIRange(pins, 5e-6));

    VERBOSE(TMU.SetTimeout(2));
    VERBOSE(TMU.Start(pins));
    VERBOSE(SYS.GenerateTrigger(trigPin));

    subTestHeader("Check all sites which should be non-default before TMU.Initialize");
    CheckNonDefaultsByAPIs(pins);
    CheckNonDefaultRegisters(pins);

    subTestHeader("Site loop test. Initialize sites one by one and check only the properties of initialized sites were restored to defaults");
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);
    Sites uninitializedSites(NO_SITES);
    for(int i = 0; i < numSites; ++i) {
        uninitializedSites += curSites[i];
    }
    Sites initializedSites(NO_SITES);
    const Sites savedSites(ActiveSites);
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        SiteSetRestore siteSetRestore(site);

        // Initialize this site
        VERBOSE(TMU.Initialize(pins));
        initializedSites += site;
        uninitializedSites -= site;

        // Check all initialized sites
        RunTime.SetActiveSites(initializedSites);
        ss.str(""); ss.clear();
        ss << "Site(s) " << initializedSites << " were initialized. Verify the properties were restored to defaults.";
        subTestHeader(ss.str());
        CheckDefaultRegisters(pins);
        CheckDefaultsByAPIs(pins);

        // Check all uninitialized sites
        if (uninitializedSites == NO_SITES) {
            // All sites were initialized. No need to test the uninitialized properties.
            break;
        }
        RunTime.SetActiveSites(uninitializedSites);
        ss.str(""); ss.clear();
        ss << "Site(s) " << uninitializedSites << " are not initialized yet. Verify the properties remain non-default.";
        subTestHeader(ss.str());
        CheckNonDefaultsByAPIs(pins);
        CheckNonDefaultRegisters(pins);
    }
    // restore to default
    VERBOSE(VI.ForceV(pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE));
    VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));
    VERBOSE(VI.SetRailsV(pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN));
    VERBOSE(VI.EnableAutomaticRails(pins));
    VERBOSE_CHECK(checkClose(pins, VI100_TIMEOUT_DFLT, TMU.GetTimeout(), PRECISION));
    VERBOSE(SYS.DisconnectSyncRef(trigPin));
    VERBOSE(VI.SetMeasureIRange(pins, VI100_DEF_MEASURE_IRANGE));
    VERBOSE(VI.SetClampsI(pins, VI100_DEF_ICLAMP_MAX, VI100_DEF_ICLAMP_MIN));
}

//------------------------------------------------------------------------------
// Restore high voltage enable to the status before SW override.
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(LastTest)
{
    PrintTestName();

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    // LTXC::VI100_SUP_LIB::disableCalBypass();

    // reset LB_PRESENT
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    VI100_CommonUtil::LbPresentReset(vi100Rsrcs);
}
