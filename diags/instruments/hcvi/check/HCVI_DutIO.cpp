/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                        *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_DutIO.cpp
//
// Purpose: Contunity and resistance tests for HCVI DUT I/O pins 
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_DutIO.h"
#include "../common/HCVI_DiagUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "include/DCVBase.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;    // for PinGroupFilter
using namespace DCV;       // for DLOG
using namespace LTXC::PHX_HCVI;
using namespace std;

bool checkFingerBoard(int slot)
{
    if (Core::TesterBusIf::isSimMode())
        return true;

    std::string fingerBoardName = "LTXC_FB_HCVI";
    std::string partNum = "974-2051";

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    std::cout << "Checking finger board in slot " << slot << std::endl;
    int module;
    translator.systemSlot2physicalCageSlot(slot, module);

    if (DCVAPI::DiagSupportAPI::rightFingerBoard(Phx_digitalUtils::getMainStreet(module), slot, fingerBoardName) == false)
    {
        std::ostringstream buff;
        buff << " " << fingerBoardName.c_str() << " PN " << partNum;
        DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "Finger board does not match what the test expects", buff.str().c_str());
        return false;
    }
    return true;
}

void HCVI_DutIO::i2cInitialize()
{
    std::stringstream i2cRsrcName;
    for (int slot = 0; slot < SECOND_THCTL_SLOT; ++slot) { // SECOND_THCTL_SLOT = 62
        if ((UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot) == "PHX_SDU")) {
            sduSlot = slot;
            i2cRsrcName << "Slot" << sduSlot << "_I2C_1";
            i2cPin = i2cRsrcName.str().c_str();
            break;
        }
    }
    Config.ClockFrequency = 400e3;
    Config.SlaveID = 0x0;
    Config.AddressLength = 1;
}

bool HCVI_DutIO::connectHfPhotoRelays(const utl_IPinML& iPins, bool bPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    UnsignedM dataStatus(0);
    UnsignedM data;
    UnsignedS addr;
    if (bPins)
        addr = 0x36; // B pins
    else
        addr = 0x30; // A pins
    Config.SlaveID = addr;
    SYS.ConfigDUTBus(i2cPin, Config);
    SYS.ReadDUTBus(i2cPin, addr, dataStatus, dataStatus);
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        int chan = (*pinItr).GetBoardChannel();
        data |= (1 << chan);
    }
    data = (~data & 0xf) | (dataStatus & lfRelay);
    SYS.WriteDUTBus(i2cPin, addr, data);
    hwc.usDelay().wait(hwc.getRegister().getTag(1000).get());

    return true;
}

bool HCVI_DutIO::disconnectHfPhotoRelays(const utl_IPinML& iPins, bool bPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    UnsignedM dataStatus(0);
    UnsignedM data;
    UnsignedS addr;
    if (bPins)
        addr = 0x36; // B pins
    else
        addr = 0x30; // A pins
    Config.SlaveID = addr;
    SYS.ConfigDUTBus(i2cPin, Config);
    SYS.ReadDUTBus(i2cPin, addr, dataStatus, dataStatus);
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        int chan = (*pinItr).GetBoardChannel();
        data |= (1 << chan);
    }
    data = ((~data & 0xf) | hfRelay) | (dataStatus & lfRelay);
    SYS.WriteDUTBus(i2cPin, addr, data);
    hwc.usDelay().wait(hwc.getRegister().getTag(1000).get());

    return true;
}

bool HCVI_DutIO::connectLfPhotoRelays(const utl_IPinML& iPins, bool bPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    UnsignedM dataStatus(0);
    UnsignedM data;
    UnsignedS addr;
    if (bPins)
        addr = 0x36; // B pins
    else
        addr = 0x30; // A pins
    Config.SlaveID = addr;
    SYS.ConfigDUTBus(i2cPin, Config);
    SYS.ReadDUTBus(i2cPin, addr, dataStatus, dataStatus);
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        int chan = (*pinItr).GetBoardChannel();
        data |= (1 << chan);
    }
    data = (~data & 0xf) | (dataStatus & hfRelay);
    SYS.WriteDUTBus(i2cPin, addr, data);
    hwc.usDelay().wait(hwc.getRegister().getTag(1000).get());

    return true;
}

bool HCVI_DutIO::disconnectLfPhotoRelays(const utl_IPinML& iPins, bool bPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    UnsignedM dataStatus(0);
    UnsignedM data;
    UnsignedS addr;
    if (bPins)
        addr = 0x36; // B pins
    else
        addr = 0x30; // A pins
    Config.SlaveID = addr;
    SYS.ConfigDUTBus(i2cPin, Config);
    SYS.ReadDUTBus(i2cPin, addr, dataStatus, dataStatus);
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        int chan = (*pinItr).GetBoardChannel();
        data |= (1 << chan);
    }
    data = ((~data & 0xf) | lfRelay) | (dataStatus & hfRelay);
    SYS.WriteDUTBus(i2cPin, addr, data);
    hwc.usDelay().wait(hwc.getRegister().getTag(1000).get());

    return true;
}

bool HCVI_DutIO::disconnectAllPhotoRelays()
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    UnsignedM data;
    data = 0x30; // disconnect all relays
    SYS.WriteDUTBus(i2cPin, 0x30, data); // A pins
    SYS.WriteDUTBus(i2cPin, 0x36, data); // B pins
    hwc.usDelay().wait(hwc.getRegister().getTag(1000).get());

    return true;
}

LTXC::DCVAPI::DiagStatus HCVI_DutIO::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool skipFingercardCheck(false);
    bool hfLfTest(true);
    bool hfLsTest(true);
    bool hsLfTest(true);
    bool hsLsTest(true);
    bool hexSenseTests(true);
    bool resistanceTests(true);
    bool allTestsPassed(true);
    int samples(2048);
    
    DiagSupportLib::GetCharParameter("SkipFingercardCheck", skipFingercardCheck);
    DiagSupportLib::GetCharParameter("HfLfTest", hfLfTest);
    DiagSupportLib::GetCharParameter("HfLsTest", hfLsTest);
    DiagSupportLib::GetCharParameter("HsLfTest", hsLfTest);
    DiagSupportLib::GetCharParameter("HsLsTest", hsLsTest);
    DiagSupportLib::GetCharParameter("HexSenseTests", hexSenseTests);
    DiagSupportLib::GetCharParameter("ResistanceTests", resistanceTests);
    DiagSupportLib::GetCharParameter("Samples", samples);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    // Check slot's finger board is installed
    PinML testPins; // Pins with finger board installed
    if (skipFingercardCheck == false)
    {
        PinGroupFilter filtGrpBy1(viAiPins, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr != slotPinGrpBy1Map.end(); ++slotItr)
        {
            const utl_IPinML iPinsPerSlot = ((*slotItr).second); // This contains all the pins for this slot
            int slot = (*slotItr).first;
            bool fbInstalled = checkFingerBoard(slot);
            // Only run the test for slots with the correct fingerboard
            if (fbInstalled == true)
            {
                for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr)
                    testPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            }
        }
    }
    else
        testPins = viAPins;
    
    utl_IPinML testiPins = UTL_GetInternalPinML(testPins);
    i2cInitialize();
    VI.Initialize(testPins);
    VI.SetMeasureSamples(testPins, samples);
    HCVI_DcvUtil::disconnectAllRelays(testiPins);
    CalConnect::connectBoardGndCalRelay(testiPins);
    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);

    if (hfLfTest) {
        DCV::GenericDlog::DLogSubtitle("High Force - Low Force Test");
        allTestsPassed &= HfLfTest(testiPins);
    }
    if (hfLsTest) {
        DCV::GenericDlog::DLogSubtitle("High Force - Low Sense Test");
        allTestsPassed &= HfLsTest(testiPins);
    }
    if (hsLfTest) {
        DCV::GenericDlog::DLogSubtitle("High Sense - Low Force Test");
        allTestsPassed &= HsLfTest(testiPins);
    }
    if (hsLsTest) {
        DCV::GenericDlog::DLogSubtitle("High Sense - Low Sense Test");
        allTestsPassed &= HsLsTest(testiPins);
    }
    if (hexSenseTests) {
        DCV::GenericDlog::DLogSubtitle("Hex Sense Tests");
        allTestsPassed &= HexSenseTests(testiPins);
    }
    if (resistanceTests) {
        DCV::GenericDlog::DLogSubtitle("Resistance Tests");
        allTestsPassed &= ResistanceTests(testiPins);
    }
    
    return allTestsPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool HCVI_DutIO::HfLfTest(const utl_IPinML &testiPins)
{
    bool testPassed(true);
    UTL::PinML testPins = UTL_GetPinMLFromPgid(testiPins.GetPgid());
    double iForce(50e-6); // 50uA
    double expectedValue(0.0);
    FloatM1D resultM1D(testPins.GetNumPins());
    FloatM simM = (float) expectedValue;

    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);

    VI.Force(testPins, VI_FORCE_I, iForce, HCVI_DcvUtil::r50uA, HCVI_DcvUtil::r2p5V, HCVI_DcvUtil::r2p5V, -HCVI_DcvUtil::r2p5V, UTL_VOID);

    FloatM1D v1(testPins.GetNumPins(), 0.0);
    FloatM1D v2(testPins.GetNumPins(), 0.0);
    FloatM1D v3(testPins.GetNumPins(), 0.0);
    FloatM simVal = 0.0;
    // Iterate over A and B ports 
    for (int port(0); port < 2; ++port) { // 0 = A, 1 = B
        bool bPins = (port == 1);
        // Iterate over all 4 HF_CAL relays and close one at a time
        for (int rly(0); rly < 4; ++rly) {
            HCVI_DcvUtil::connectHfDutRelays(testiPins, (1 << rly), bPins);
            HCVI_DcvUtil::connectLfDutRelays(testiPins, (1 << rly), bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v1, simVal);
            // Dlog here
            int testId = 10000 + port * 100 + rly * 10;
            double expected(0.0), loLim(0.0), hiLim(0.0);
            DiagSupportLib::GetTaskLimits("HfLf_Close", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            std::stringstream dlogMsg;
            dlogMsg << "Close HF_" << rly+1 << "_" << (bPins ? "B" : "A") << " and LF_" << rly+1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v1 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v1[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            HCVI_DcvUtil::disconnectHfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 HF relays
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v2, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HfLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Open HF_" << rly+1 << "_" << (bPins ? "B" : "A") << " and Close LF_" << rly+1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v2 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v2[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            HCVI_DcvUtil::disconnectLfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 LF relays
            HCVI_DcvUtil::connectHfDutRelays(testiPins, (1 << rly), bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v3, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HfLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and Open LF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v3 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v3[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            HCVI_DcvUtil::disconnectHfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 HF relays
        } // rly loop
    } // port loop
    CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
    return testPassed;
}
bool HCVI_DutIO::HfLsTest(const utl_IPinML& testiPins)
{
    bool testPassed(true);
    UTL::PinML testPins = UTL_GetPinMLFromPgid(testiPins.GetPgid());
    double iForce(100e-6); // 100uA
    double expectedValue(0.0);
    FloatM1D resultM1D(testPins.GetNumPins());
    FloatM simM = (float)expectedValue;

    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);

    VI.Force(testPins, VI_FORCE_I, iForce, HCVI_DcvUtil::r500uA, HCVI_DcvUtil::r5V, HCVI_DcvUtil::r5V, -HCVI_DcvUtil::r5V, UTL_VOID);

    FloatM1D v1(testPins.GetNumPins(), 0.0);
    FloatM1D v2(testPins.GetNumPins(), 0.0);
    FloatM1D v3(testPins.GetNumPins(), 0.0);
    FloatM1D v4(testPins.GetNumPins(), 0.0);

    FloatM simVal = 0.0;
    // Iterate over A and B ports
    for (int port(0); port < 2; ++port)
    { // 0 = A, 1 = B
        bool bPins = (port == 1);
        // Iterate over all 4 HF_CAL relays and close one at a time
        for (int rly(0); rly < 4; ++rly)
        {
            if (!bPins)
                CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LS_A);
            else
                CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LS_B);
            HCVI_DcvUtil::connectHfDutRelays(testiPins, (1 << rly), bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v1, simVal);
            // Dlog here
            int testId = 20000 + port * 100 + rly * 10;
            double expected(0.0), loLim(0.0), hiLim(0.0);
            DiagSupportLib::GetTaskLimits("HfLs_Close", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            std::stringstream dlogMsg;
            dlogMsg << "Close HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and LS_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v1 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v1[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);       // 3mS
            connectLfPhotoRelays(testiPins, bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v2, simVal);
            testId += 1;
            DiagSupportLib::GetTaskLimits("HfLs_Close", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and LS_" << (bPins ? "B" : "A") << " and Close Photomos LF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v2 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v2[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS

            disconnectLfPhotoRelays(testiPins, bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v3, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HfLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and LS_" << (bPins ? "B" : "A") << " and Open Photomos LF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v3 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v3[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);       // 3mS
            
            connectLfPhotoRelays(testiPins, bPins);
            if (!bPins)
                CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LS_A);
            else
                CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LS_B);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v4, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HfLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and Open LS_" << (bPins ? "B" : "A") << " and Close Photomos LF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v4 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v4[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);       // 3mS
            disconnectLfPhotoRelays(testiPins, bPins);
            HCVI_DcvUtil::disconnectHfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 HF relays
        } // rly loop
    } // port loop
    CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
    return testPassed;
}
bool HCVI_DutIO::HsLfTest(const utl_IPinML &testiPins)
{
    bool testPassed(true);
    UTL::PinML testPins = UTL_GetPinMLFromPgid(testiPins.GetPgid());
    double iForce(100e-6); // 100uA
    double expectedValue(0.0);
    FloatM1D resultM1D(testPins.GetNumPins());
    FloatM simM = (float)expectedValue;

    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);

    VI.Force(testPins, VI_FORCE_I, iForce, HCVI_DcvUtil::r500uA, HCVI_DcvUtil::r5V, HCVI_DcvUtil::r5V, -HCVI_DcvUtil::r5V, UTL_VOID);

    FloatM1D v1(testPins.GetNumPins(), 0.0);
    FloatM1D v2(testPins.GetNumPins(), 0.0);
    FloatM1D v3(testPins.GetNumPins(), 0.0);
    FloatM1D v4(testPins.GetNumPins(), 0.0);

    FloatM simVal = 0.0;
    // Iterate over A and B ports
    for (int port(0); port < 2; ++port)
    { // 0 = A, 1 = B
        bool bPins = (port == 1);
        // Iterate over all 4 HF_CAL relays and close one at a time
        for (int rly(0); rly < 4; ++rly)
        {
            if (!bPins)
                CalConnect::connectChanHsLsRelays(testiPins, CalConnect::HS_A);
            else
                CalConnect::connectChanHsLsRelays(testiPins, CalConnect::HS_B);
            HCVI_DcvUtil::connectLfDutRelays(testiPins, (1 << rly), bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v1, simVal);
            // Dlog here
            int testId = 30000 + port * 100 + rly * 10;
            double expected(0.0), loLim(0.0), hiLim(0.0);
            DiagSupportLib::GetTaskLimits("HsLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            std::stringstream dlogMsg;
            dlogMsg << "Close LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and HS_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v1 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v1[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);       // 3mS
            connectHfPhotoRelays(testiPins, bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v2, simVal);
            testId += 1;
            DiagSupportLib::GetTaskLimits("HsLf_Close", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and HS_" << (bPins ? "B" : "A") << " and Close Photomos HF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v2 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v2[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            
            disconnectHfPhotoRelays(testiPins, bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v3, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HsLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and HS_" << (bPins ? "B" : "A") << " and Open Photomos HF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v3 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v3[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);       // 3mS

            connectHfPhotoRelays(testiPins, bPins);
            if (!bPins)
                CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::HS_A);
            else
                CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::HS_B);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v4, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HsLf_Open", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " and Open HS_" << (bPins ? "B" : "A") << " and Close Photomos HF_" << rly + 1 << "_" << (bPins ? "B" : "A");
            if (HCVI_DcvUtil::isSim())
                v4 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v4[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay);       // 3mS
            disconnectHfPhotoRelays(testiPins, bPins);
            HCVI_DcvUtil::disconnectLfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 LF relays
        } // rly loop
    } // port loop
    CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
    return testPassed;
}
bool HCVI_DutIO::HsLsTest(const utl_IPinML& testiPins)
{
    bool testPassed(true);
    // Implement test logic here
    return testPassed;
}
bool HCVI_DutIO::HexSenseTests(const utl_IPinML &testiPins)
{
    bool testPassed(true);
    // Implement test logic here
    return testPassed;
}
bool HCVI_DutIO::ResistanceTests(const utl_IPinML &testiPins)
{
    bool testPassed(true);
    UTL::PinML testPins = UTL_GetPinMLFromPgid(testiPins.GetPgid());
    double iForce(500e-3); // 500mA
    double expectedValue(0.0);
    FloatM1D resultM1D(testPins.GetNumPins());
    FloatM simM = (float) expectedValue;

    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
    CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);

    VI.Force(testPins, VI_FORCE_I, iForce, HCVI_DcvUtil::r500mA, HCVI_DcvUtil::r2p5V, HCVI_DcvUtil::r2p5V, -HCVI_DcvUtil::r2p5V, UTL_VOID);

    FloatM1D v1(testPins.GetNumPins(), 0.0);
    FloatM1D v2(testPins.GetNumPins(), 0.0);
    FloatM1D v3(testPins.GetNumPins(), 0.0);
    FloatM1D hfResistance(testPins.GetNumPins(), 0.0);
    FloatM1D lfResistance(testPins.GetNumPins(), 0.0);
    FloatM1D pogoAndTraceResistance(testPins.GetNumPins(), 0.0);
    FloatM simVal = 0.0;
    // Iterate over A and B ports
    for (int port(0); port < 2; ++port) { // 0 = A, 1 = B
        bool bPins = (port == 1);
        // Iterate over all 4 HF_x and LF_x relays and close one at a time
        for (int rly(0); rly < 4; ++rly) {
            HCVI_DcvUtil::connectHfDutRelays(testiPins, (1 << rly), bPins);
            HCVI_DcvUtil::connectLfDutRelays(testiPins, (1 << rly), bPins);
            CalConnect::connectChanHsLsRelays(testiPins, (port == 0) ? CalConnect::HS_A : CalConnect::HS_B);
            connectHfPhotoRelays(testiPins, bPins);
            connectLfPhotoRelays(testiPins, bPins);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v1, simVal);
            // Dlog here
            int testId = 60000 + port * 100 + rly * 10;
            double expected(0.0), loLim(0.0), hiLim(0.0);
            DiagSupportLib::GetTaskLimits("Hs_ContactRes", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            std::stringstream dlogMsg;
            dlogMsg << "Close HF_" << rly+1 << "_" << (bPins ? "B" : "A") << ", and Close LF_" << rly+1 << "_" << (bPins ? "B" : "A") << ", and Close HS_" << (bPins ? "B" : "A")
            << ", and Close PhotoMOS HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << ", and Close PhotoMOS LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << ", and Open Local Kelvin";
            if (HCVI_DcvUtil::isSim())
                v1 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v1[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            CalConnect::connectChanHsLsRelays(testiPins, (port == 0) ? CalConnect::LS_A : CalConnect::LS_B);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v2, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("HsLs_ContactRes", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close HF_" << rly+1 << "_" << (bPins ? "B" : "A") << ", and Close LF_" << rly+1 << "_" << (bPins ? "B" : "A") << ", and Close HS_" << (bPins ? "B" : "A") << ", and Close LS_" << (bPins ? "B" : "A")
            << ", and Close PhotoMOS HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << ", and Close PhotoMOS LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << ", and Open Local Kelvin";
            if (HCVI_DcvUtil::isSim())
                v2 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v2[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.Gate(testPins, VI_GATE_OFF_LOZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            CalConnect::disconnectChanHsLsRelays(testiPins, (port == 0) ? CalConnect::HS_A : CalConnect::HS_B);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            VI.MeasureVAverage(testPins, v3, simVal);
            // Dlog here
            testId += 1;
            DiagSupportLib::GetTaskLimits("Ls_ContactRes", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "Close HF_" << rly+1 << "_" << (bPins ? "B" : "A") << ", and Close LF_" << rly+1 << "_" << (bPins ? "B" : "A") << ", and Close LS_" << (bPins ? "B" : "A")
            << ", and Close PhotoMOS HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << ", and Close PhotoMOS LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << ", and Open Local Kelvin";
            if (HCVI_DcvUtil::isSim())
                v3 = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ v3[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            // HF path resistance
            hfResistance[SITE_1] = (v3[SITE_1] - v2[SITE_1]) / iForce;
            testId += 1;
            DiagSupportLib::GetTaskLimits("Hf_Resistance", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "HF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " Path Resistance";
            if (HCVI_DcvUtil::isSim())
                hfResistance = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ hfResistance[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            
            // LF path resistance
            lfResistance[SITE_1] = (v1[SITE_1] - v2[SITE_1]) / iForce;
            testId += 1;
            DiagSupportLib::GetTaskLimits("Lf_Resistance", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "LF_" << rly + 1 << "_" << (bPins ? "B" : "A") << " Path Resistance";
            if (HCVI_DcvUtil::isSim())
                lfResistance = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ lfResistance[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
            
            // 2 pogo pins plus trace on fingerboard resistance
            pogoAndTraceResistance[SITE_1] = v2[SITE_1] / iForce;
            testId += 1;
            DiagSupportLib::GetTaskLimits("PogoAndTrace_Resistance", expected, loLim, hiLim, 0.0, 0.0, 0.0);
            dlogMsg.str("");
            dlogMsg << "PogoAndTrace_" << rly + 1 << "_" << (bPins ? "B" : "A") << " Path Resistance";
            if (HCVI_DcvUtil::isSim())
                pogoAndTraceResistance = expected;
            testPassed &= HCVI_DcvUtil::DLog(
                /* testID    */ testId,
                /* utl_IPinML*/ testiPins,
                /* FloatS1D  */ pogoAndTraceResistance[SITE_1],
                /* expected  */ expected,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ dlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);

            VI.ForceI(testPins, 0.0);
            VI.Gate(testPins, VI_GATE_OFF_HIZ);
            Cosmos::MicroSecDelay::wait(HCVI_DcvUtil::measDelay); // 3mS
            CalConnect::disconnectChanHsLsRelays(testiPins, (port == 0) ? CalConnect::LS_A : CalConnect::LS_B);
            disconnectHfPhotoRelays(testiPins, bPins);
            disconnectLfPhotoRelays(testiPins, bPins);
            HCVI_DcvUtil::disconnectHfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 HF relays
            HCVI_DcvUtil::disconnectLfDutRelays(testiPins, 0xf, bPins); // 0xf = 1111, disconnect all 4 LF relays
        } // rly loop
    } // port loop
    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
    CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
    return testPassed;
}

void HCVI_DutIO::TaskCleanup(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    i2cInitialize();
    disconnectAllPhotoRelays();
    VI.Initialize(viAPins);
}
