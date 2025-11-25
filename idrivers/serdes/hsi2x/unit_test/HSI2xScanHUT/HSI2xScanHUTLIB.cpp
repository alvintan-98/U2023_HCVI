//-----------------------------------------------------------------------------
// HSI2xScanHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests does some simple HwScans of the Helios HW similar to the dbgHeliosScan python script.
// Requires a uno file with Two multilane ports, port1 and port2.
//  Multi-site is used to expand the pins utilized. 
//
//  Test utilizes PinGroups: 
//     port1_TX, port1_TXp, port1_TXn, port1_RXp, port1_RXn
//     port2_TX, port2_TXp, port2_TXn, port2_RXp, port2_RXn
//     All_TX, All_TXp, All_TXn, All_RX, All_RXp, All_RXn, All_port1, All_port2
// 
// SysTrigTx is a shared pin connecting to SYSTRIGOUT_1
// SysTrigRx is a shared pin connecting to SYSTRIGOUT_2
// SysTrigBoth is a shared pin connecting to SYSTRIGOUT_3
// 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <Unison.h>
#include <PinSupport.h>
#include <Device.hxx>
#include <TestProg.hxx>

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include <iomanip>
//#include <boost/lexical_cast.hpp>

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using Helios::SV3DResourceConverter;

namespace {
    bool isLoadBoardOn(false);
    int dlogFlags(0);
    SITE first_active_site(SITE_1);

    void PrintUnsignedM1D (UnsignedM1D& Values, std::string  header = "") {
        std::cout << header << std::endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            std::cout << "SITE = " << (*siter) << ", Values =";
            const char *sep = " ";
            for (int pinIndex = 0; pinIndex < Values.GetSize(); ++pinIndex, sep = ", ")
                std::cout << sep << Values[(*siter)][pinIndex];
            std::cout << std::endl;
        }
    }

    const char calcPrintChar(unsigned int val, unsigned int merr) {
        if (val == 0) return '*';
        if (val > merr/4) return ' '; // More that 1/4 err count
        if (val < merr/16) return 'o';
        return '.'; // between 1/16 and 1/4 errors. 
    }
    void PrintEyeScanResult(const PinML &rppins, UnsignedM2D& Values, int xdim, int ydim) {
        int numPoints = Values.GetSize(1);
        int numPins = Values.GetSize(2);
        std::cout << " EyeScan results for:"<<rppins.GetName()<< std::endl;
        if (numPoints != (xdim * ydim)) {
            std::cout << " NonMatching results, EyeScan print skipped."<< std::endl;
            return;
        }
        unsigned int maxFail = Values[SITE_1][0][0];
        if (maxFail < Values[SITE_1][0][ydim-1]) 
            maxFail = Values[SITE_1][0][ydim-1];
        if (maxFail < 1000)
            maxFail = 1000;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
                std::cout << "SITE = " << (*siter) << " PinIndex: "<< pinIndex <<" ************************* "<<maxFail<<std::endl;
                for (int x(0), i(0); x<xdim; ++x) {
                    std::cout << std::setw(4) << (500 + (x * -100)) << "mV ==";
                    for (int y(0); y<ydim; ++y, ++i) 
                        std::cout << calcPrintChar(Values[SITE_1][pinIndex][i], maxFail);
                    std::cout << "|" << std::endl;
                }
            }
        std::cout << "   **************************************************************\n"
                  << std::endl;
    }

    const Cosmos::ArrayOfInt *normLbrdSetup() {
        Cosmos::ArrayOfInt *arr(new Cosmos::ArrayOfInt(4));
        (*arr)[0] = 0x00010101;
        (*arr)[1] = 0x01010101;
        (*arr)[2] = 0x01010101;
        (*arr)[3] = 0x01010101;
        return arr;
    }
    const Cosmos::ArrayOfInt *prbsLbrdSetup() {
        Cosmos::ArrayOfInt *arr(new Cosmos::ArrayOfInt(4));
        (*arr)[0] = 0x01000000;
        (*arr)[1] = 0x00000000;
        (*arr)[2] = 0x00000000;
        (*arr)[3] = 0x00000000;
        return arr;
    }
    const Cosmos::ArrayOfInt &getLbrdInvert(bool txPrbs) {
        if (txPrbs) {
            static const Cosmos::ArrayOfInt *prbsArr(prbsLbrdSetup());
            return *prbsArr;
        }
        static const Cosmos::ArrayOfInt *normArr(normLbrdSetup());
        return *normArr;
    }

    // Filling an M1D with a checker pattern:
#define CHECKER_FILL_M1D(var,dim,val1,val2)                            \
{                                                                      \
    var.Resize(dim, SV_CONTENT_LOSE);                                  \
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)  \
        for (int i = 0; i < dim; i++)                                  \
            var[*siter][i] = (((*siter & 1) && !(i & 1)) ||            \
            (!(*siter & 1) && (i & 1))) ? val1: val2;                  \
}                                                                      \

// Filling an M1D with a column pattern:
#define COL_FILL_M1D(var,dim,val1,val2)                                \
{                                                                      \
    var.Resize(dim, SV_CONTENT_LOSE);                                  \
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)  \
        for (int i = 0; i < dim; i++)                                  \
            var[*siter][i] = (i & 1) ? val2: val1;                     \
}                                                                      \
            
// Filling an M1D with a row pattern:
#define ROW_FILL_M1D(var,dim,val1,val2)                                \
{                                                                      \
    var.Resize(dim, SV_CONTENT_LOSE);                                  \
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)  \
        for (int i = 0; i < dim; i++)                                  \
            var[*siter][i] = (*siter & 1) ? val1: val2;                \
}                                                                      \

}

//-----------------------------------------------------------------------------

TEST(DoBasicPrbsTest)
{
    // Level and Time Steps setup
    { 
        SiteIter site_iter(ActiveSites.Begin());
        first_active_site = *site_iter;
    }
        
    OpVar op_var = OpVar::Find("En_DlogMask"); // First test, update dlogFlags.
    if (op_var.Valid()) {
        dlogFlags = op_var.GetContent().GetFloatValue()[first_active_site];
        std::cout << " DlogFlags = "<<dlogFlags <<std::endl;
    }
    op_var = OpVar::Find("En_Loadboard");
    if (op_var.Valid()) {
        isLoadBoardOn = op_var.GetContent().GetBoolValue()[first_active_site];
        std::cout << " LoadboardOn = "<<isLoadBoardOn <<std::endl;
    }

    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Performing Basic Prbs Test (32Bit per Symbol) " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    op_var = OpVar::Find("En_DoBasicPrbsTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc("HSI2x");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (RunTime.BreakpointActive("PreSetup")){
        RunTime.Breakpoint ("PreSetup", "Prbs pre Setup");
    }

    enum { BitSize32 = 32 };
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(initAlarms, expAlarms);

    Cosmos::CpuTickTime tagSetup0;
    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    UnitTestSetupObjects baseSetup ("BasicSetup1");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("BasicSetup1");
    CHECK(prbsSetup.Valid());

    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.0);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    //SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    //SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    //SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(rxpins, 0);
    Cosmos::CpuTickTime tagSetup1;

    if (RunTime.BreakpointActive("Setup")){
        RunTime.Breakpoint ("Setup", "Prbs after connect/Pin Setup");
    }

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4124; // Must match compare count value.
    DatasetStruct TxPrbs15("Drive",   "", "PRBS15", "COUNT 64, RPT INF"); // PRBS15 = 2^15 = 32768 bit
    DatasetStruct RxPrbs15("Compare", "", "PRBS15", "COUNT 4124");
    SERDES.DefineDataset("TX_PRBS15", txpins, TxPrbs15);
    SERDES.DefineDataset("RX_PRBS15", rxpins, RxPrbs15);

    SERDES.DefineSequence("SeqTX_PRBS15", txpins, SERDES_DISPARITY_NONE, 32); 
    SERDES.AddDataset("SeqTX_PRBS15", "TX_PRBS15"); 
    SERDES.EndSequence("SeqTX_PRBS15");

    SERDES.DefineSequence("SeqRX_PRBS15", rxpins, SERDES_DISPARITY_NONE, 32);
    SERDES.AddDataset("SeqRX_PRBS15", "RX_PRBS15"); 
    SERDES.EndSequence("SeqRX_PRBS15");
    Cosmos::CpuTickTime tagSeq1;

    Cosmos::CpuTickTime tagLoad0;
    SERDES.Select("SeqTX_PRBS15");
    SERDES.Select("SeqRX_PRBS15");
    SERDES.Prepare();
    Cosmos::CpuTickTime tagLoad1;

    Cosmos::CpuTickTime tagTx0;
    SERDES.Start("SeqTX_PRBS15", false); // Start transmitter (immediate).
    TMResultM ttxstat = SERDES.WaitForSequenceResult("SeqTX_PRBS15", TM_PASS); // Assure started before moving on.
    Cosmos::CpuTickTime tagTx1;

    // Setup loopback after starting TX.  Tx setup could clear out prior settings.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
    }
    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "Prbs internal Tx started, ready for Rx Test Start");
    }

    Cosmos::CpuTickTime tagRx0;
    SERDES.Start("SeqRX_PRBS15", false); // Start reciever checking (immediate).
    TMResultM trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagRx1;

    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);
    CHECK_EQUAL(TMResultM(TM_PASS), trxstat);

    PinML rppins("All_RXp");
    unsigned int expTCount(BitSize32 * expSymCount);
    UnsignedM1D expTCntM1D(rppins.GetNumPins(), expTCount);
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);

    CHECK_EQUAL(expECntM1D, errCount); 
    PrintUnsignedM1D(errCount, "BasicPrbs InternalLoopBack. pass condition err counts, expect 0");
    std::cout<<" PrbsTimes: Setup="<<Cosmos::SecondsValue(tagSetup1.time(tagSetup0))
             <<" SeqDefine="<<Cosmos::SecondsValue(tagSeq1.time(tagSeq0))
             <<" SeqLoad="<<Cosmos::SecondsValue(tagLoad1.time(tagLoad0))
             <<" TxStart="<<Cosmos::SecondsValue(tagTx1.time(tagTx0))
             <<" RxStart="<<Cosmos::SecondsValue(tagRx1.time(tagRx0))
             <<std::endl;

    Cosmos::ArrayOfInt rdArr2(16*2); // 16 lanes per segment * 2 (64bit) register
    Cosmos::ArrayOfInt rdArr1(16);   // 16 lanes per segment 32bit register
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        unsigned int syncStat(reg.read(HELIOS::SV3D::BRT_SYNC_RSLT));
        unsigned int bertDur(reg.read(HELIOS::SV3D::BRT_SST_DUR));
        unsigned int bertMod(reg.read(HELIOS::SV3D::BRT_CNT_MODE));
        Cosmos::CpuTickTime tagr0;
        unsigned int errCnt1(reg.read(HELIOS::SV3D::BRT_ERRCNT));
        Cosmos::CpuTickTime tagr1;
        reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT,  rdArr1); 
        Cosmos::CpuTickTime tagr2;
        reg.dmaRead(HELIOS::SV3D::BRT_RCV_BCNT, rdArr2); 
        std::cout<<" BertTestCount:"<<segLaneItr.getRegisterBus().getName()
                 <<" Exp="<<bertDur<<std::hex<<std::setfill('0')
                 <<", Mode="<<bertMod
                 <<", Times="<<Cosmos::SecondsValue(tagr1.time(tagr0))
                 <<" / "<<Cosmos::SecondsValue(tagr2.time(tagr1))
                 <<", SyncResult:"<<std::setw(8)<<syncStat
                 <<std::dec<<std::setfill(' ')
                 <<" PinTestCounts";
        const char* sep ="= ";
        for(int i(0); i<rdArr2.size(); i+= 2, sep=",") {
            union { 
                unsigned int itbl[2];
                unsigned long long whole;
            } splitter;
            splitter.itbl[0] = rdArr2[i+1];
            splitter.itbl[1] = rdArr2[i];
            std::cout<<sep<<splitter.whole;
            CHECK_EQUAL(splitter.whole, expTCount);            
        }
        std::cout<<std::endl;
        CHECK_EQUAL(bertDur, expTCount);
    }
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "BasicPrbsTest: InternalLoopback");
    }

    if (isLoadBoardOn) {
        for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, getLbrdInvert(true)); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
        }
    }

    SERDES.SetVswing(txpins, 0.6);  // VSwing   = 600mV
    FloatM1D timeData(6);
    timeData.SetValue(0, 0.25);
    timeData.SetValue(1, 0.75);
    timeData.SetValue(2, 0.45);
    timeData.SetValue(3, 0.45);
    timeData.SetValue(4, 0.55);
    timeData.SetValue(5, 0.55);
    FloatM1D levelData(6);
    levelData.SetValue(0, 0.0);
    levelData.SetValue(1, 0.0);
    levelData.SetValue(2, 0.2);
    levelData.SetValue(3,-0.2);
    levelData.SetValue(4, 0.2);
    levelData.SetValue(5,-0.2);
    SERDES.SetupEyeMeasure(rppins, timeData, levelData);
    SERDES.Start("SeqRX_PRBS15", false); // Start reciever checking (immediate).
    trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15", TM_FAIL); // Wait for test to complete.
    UnsignedM2D eyePointExpt(rppins.GetNumPins(), 6, 0);
    UnsignedM2D eyePointRslt(rppins.GetNumPins(), 6);
    SERDES.ReadEyeMeasureResult(rppins, eyePointRslt);
    CHECK_EQUAL(eyePointRslt.GetSize(1), 6); // Expect matching error counts.
    CHECK_EQUAL(trxstat, TMResultM(TM_PASS));
    CHECK_EQUAL(eyePointRslt, eyePointExpt);
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: After_0VOD");
    }

    int xdim = 11, ydim=25;
    FloatM1D timeScan(xdim*ydim);
    FloatM1D levelScan(xdim*ydim);
    for(int x(0), i(0); x<xdim; ++x)
        for(int y(0); y<ydim; ++y, ++i) {
            levelScan.SetValue(i, (x*-0.1)+0.5); // Volt hi to low to match print method.
            timeScan .SetValue(i, (y*0.05)-0.1); // Time -10% to 110% left to right to match print method.
        }
    SERDES.SetupEyeMeasure(rppins, timeScan, levelScan);
    SERDES.Start("SeqRX_PRBS15", false); // Start reciever checking (immediate).
    trxstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15", TM_FAIL); // Wait for test to complete.
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
    CHECK_EQUAL(trxstat, TMResultM(TM_FAIL)); // Expect pass&Fail counts.
    UnsignedM2D eyeScanRslt(rppins.GetNumPins(), 0);
    SERDES.ReadEyeMeasureResult(rppins, eyeScanRslt);
    CHECK_EQUAL(eyeScanRslt.GetSize(1), xdim*ydim); // Expect matching error counts.
    PrintEyeScanResult(rppins, eyeScanRslt, xdim, ydim);
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "PrbsTest: After_EyeScan");
    }

    SERDES.SetupEyeMeasure(rppins, UTL_VOID, UTL_VOID);
    
    // Disable loopback mode.
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
    }

    // ========= LoadBoard Setup =========
    if (isLoadBoardOn) {
        for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, getLbrdInvert(true)); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
        }

        SERDES.SetVod   (rxpins, -0.50);  // VThresh  = -0.5V should fail all counts
        SERDES.Start("SeqRX_PRBS15", false); // Start reciever checking (immediate).
        TMResultM tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
        CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
        CHECK_EQUAL(errCount, expTCntM1D);
        PrintUnsignedM1D(expTCntM1D, "BasicPrbs failNeg condition err counts");
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "PrbsTest: AfterNegVOD");
        }

        SERDES.SetVod   (rxpins, 0.50);  // VThresh  = 0.5V should fail all counts
        SERDES.Start("SeqRX_PRBS15", false); // Start reciever checking (immediate).
        tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
        CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
        CHECK_EQUAL(errCount, expTCntM1D);
        PrintUnsignedM1D(errCount, "BasicPrbs failPos condition err counts");
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "PrbsTest: AfterPosVOD");
        }

        SERDES.SetVod   (rxpins, 0.0);  // VThresh back to center of eye. Should pass all counts
        SERDES.Start("SeqRX_PRBS15", false); // Start reciever checking (immediate).
        tstat = SERDES.WaitForSequenceResult("SeqRX_PRBS15", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
        CHECK_EQUAL(tstat, TMResultM(TM_PASS));
        CHECK_EQUAL(errCount, expECntM1D);
        PrintUnsignedM1D(errCount, "BasicPrbs pass condition err counts");
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "PrbsTest: After_0VOD");
        }

    }
}

namespace {
    typedef std::map<int, std::vector<int> > PhaseECountMap; // [Phase] = errCounts
    typedef std::map<int, PhaseECountMap > EyePhaseMap;      // [CmpLvl] [Phase] = errCounts
    typedef Cosmos::ManagedObjectVector<Core::HwRegisterStatus> BusyFlagTable; 

    SV3DResourceConverter hsi2xRxpLanes(Core::Resource("HSI2x_RXP"));

    Core::HwStatus::TagPtr getBusyTag(Core::Register &reg, unsigned int udly) {
        Core::HwStatus::TagPtr tag(reg.getTag(0)); // 20ms time-out for this level of delay.
        tag->append(Core::HwStatus::Event(reg.getStatusItem("SV3D_BUSY"), Core::HwStatus::IsClear), 20000);
        return tag;
    }

    // lanes must be pushed into hwc by a caller
    void progReg(Core::HWContext &hwc, unsigned int rAddr, int rVal) {
        Core::Register &reg(hwc.getRegister()); 
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(rAddr, rVal);
            hwc.usDelay() |= getBusyTag(reg, 0).get();
        }
    }

    // lanes must be pushed into hwc by a caller
    void doPhsMeas(Core::HWContext &hwc, int phsOffs, PhaseECountMap &rslts, int cmpLvl) {
        hwc.usDelay().wait(); // Wait for any prior settling needed.

        progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY, phsOffs); //Write the PhaseDelay value.
        hwc.usDelay().wait(); // Wait to settle.
        {
            Core::SitelessHwResource lanes(hwc.getResource());
            lanes &= hsi2xRxpLanes;
            Core::HWContext::ResourcePusher p(hwc,lanes);
            progReg(hwc, HELIOS::SV3D::BRT_START, 0xff); // then Trigger an immediate BertMeasure.
        }
        if (dlogFlags & 0x4)
            std::cout<<" Cmp/Phs:"<<cmpLvl<<","<<phsOffs<<" ErrCounts:";
        std::vector<int> &eCounts(rslts[phsOffs]); // Auto insert new entry (or overlay prior pOffs)
        Cosmos::ArrayOfInt rdArr(16);

        Core::Register &reg(hwc.getRegister()); 
        hwc.usDelay().wait(); // Wait for measure.
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            const Core::InstrumentInfo &iInfo(segLaneItr.getInstrInfo());
            unsigned int rOffs(iInfo.getInstanceIndex()*32);

            const Core::SitelessHwResource &segLanes(*segLaneItr);
            reg.setResource(segLanes);
            if (segLanes.isSingle()) {
                unsigned int rdVal = reg.read(HELIOS::SV3D::BRT_ERRCNT); 

                rOffs += (segLanes.getFirstResourceItem().getInstrRelativeId() - Helios::MAX_DUTCHANNELS_PER_BOARD);
                while(eCounts.size() <= (rOffs)) 
                    eCounts.push_back(0);
                eCounts[rOffs] = rdVal;
                if (dlogFlags & 0x4) std::cout<<" "<<rdVal;
            }
            else {
                reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT, rdArr); // Read the errCount results.

                rOffs += segLaneItr.getRegisterBus().getBaseRsrc() - iInfo.getBaseRsrc();
                for(int i(0); i<rdArr.size(); ++i) {
                    while(eCounts.size() <= (i+rOffs)) 
                        eCounts.push_back(0);
                    eCounts[i+rOffs] = rdArr[i];
                    if (dlogFlags & 0x4) std::cout<<" "<<rdArr[i];
                }
            }
        }
        if (dlogFlags & 0x4) std::cout<<std::endl;
    }

    struct UiScanControl {
        int posEye; // Pos
        int negEye;
        int eyeStep;
        int negPhs;
        int posPhs;
        int phsStep;
        double dataRate;
        double uiSize;
    };
	
    // lanes must be pushed into hwc by a caller
    void calcPhaseWalk(Core::HWContext &hwc, UiScanControl &sCtrl) {
        Core::Register &reg(hwc.getRegister()); 
        reg.setResource(hwc.getResource().getFirstResourceItem());
        if (reg.isSimMode()) sCtrl.dataRate = 2.4e9;
        else sCtrl.dataRate = ((double)reg.read64(HELIOS::SV3D::DATA_RATE_RD)) / 10.0;
        int minStep(reg.read(HELIOS::SV3D::RX_PHS_STEP));
		if (minStep < 500) minStep = 512;
		sCtrl.uiSize = 1.0 / sCtrl.dataRate;
		int scanLim((int)((sCtrl.uiSize * 1.9) / 1e-15));
		int dstep  ((int)((sCtrl.uiSize / 21.0) / 1e-15));
        int xstep(minStep);
		while (xstep < dstep) xstep += minStep;
		int endVal(0);
		while (endVal < scanLim) endVal += xstep;
		int npoints(((endVal / xstep) *2) +1);
        std::cout<<" DataRate="<<Cosmos::RealValue(sCtrl.dataRate, "Bps")
                 <<",  UiSize="<<Cosmos::SecondsValue(sCtrl.uiSize)
                 <<",  MinStep="<<Cosmos::SecondsValue(minStep*1e-15)
                 <<",  numPoints="<<npoints
                 <<std::endl;
        sCtrl.posPhs  =  endVal;
        sCtrl.negPhs  = -endVal;
        sCtrl.phsStep =   xstep;
    }

    // lanes must be pushed into hwc by a caller
    void doUiWalk(Core::HWContext &hwc, const UiScanControl &sCtrl, PhaseECountMap &rslts, int cmpLvl) {
        for(int pOffs(sCtrl.negPhs); pOffs <= sCtrl.posPhs; pOffs += sCtrl.phsStep)
            doPhsMeas(hwc, pOffs, rslts, cmpLvl); // Phs walks left to right (-Phs to +Phs)
    }

    // lanes must be pushed into hwc by a caller
    void doUiScan(Core::HWContext &hwc, const UiScanControl &sCtrl, PhaseECountMap &rslts, int cmpLvl) {
        Cosmos::CpuTickTime tim0;
        Core::Register &reg(hwc.getRegister()); 
        Core::SitelessHwResource lanes(hwc.getResource());
        lanes &= hsi2xRxpLanes;
        Core::HWContext::ResourcePusher p(hwc,lanes);
        Cosmos::ArrayOfInt scanArr(3);
        scanArr[0] = sCtrl.negPhs;
        scanArr[1] = sCtrl.posPhs;
        scanArr[2] = sCtrl.phsStep;
        Cosmos::CpuTickTime tim1;
        hwc.usDelay().wait(); // Wait for any prior settling needed.
        Cosmos::CpuTickTime tim2;
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.dmaWrite(HELIOS::SV3D::SCN_SYNC_STRT, scanArr); // Trigger scan on selected pins.
            hwc.usDelay() |= getBusyTag(reg, 0).get();
        }
        Cosmos::CpuTickTime tim3;
        hwc.usDelay().wait(); // Wait for scan to complete.
        Cosmos::CpuTickTime tim4;
        int expNum = ((sCtrl.posPhs - sCtrl.negPhs) / sCtrl.phsStep) +1;
        int actNum(reg.read(HELIOS::SV3D::BRT_SCN_LEN)/4); // Read num samples available.
        if ((expNum <= 0) || (expNum != actNum))
            std::cout<<"***** Phs Walk compute error: "<<actNum<<" != "<<expNum<<std::endl;
        if (actNum <= 0) 
            return;

        Cosmos::CpuTickTime tim5a(0), tim5b(0);
        Cosmos::CpuTickTime tim5;
        Cosmos::ArrayOfInt rdArr(actNum);
        for(Core::RsrcItemIter rLaneItr(hwc.getResource()); !rLaneItr.atEnd(); ++rLaneItr) {
            tim5a.tag();
            reg.setResource(*rLaneItr);
            //reg.write(HELIOS::SV3D::BRT_SCN_LEN,0); // Reset pointer for channel data readback
            reg.dmaRead(HELIOS::SV3D::SCN_SYNC_RSLT, rdArr);
            tim5b.tag();
            unsigned int rIdx(rLaneItr.getInstrInfo().getInstanceIndex()*32 + ((rLaneItr.getInstrRelativeId()-Helios::MAX_DUTCHANNELS_PER_BOARD)%32));
            for(int x(0), pOffs(sCtrl.negPhs); pOffs <= sCtrl.posPhs; pOffs += sCtrl.phsStep, ++x) {
                std::vector<int> &eCounts(rslts[pOffs]); // Auto insert new entry (or overlay prior pOffs)
                while(eCounts.size() <= rIdx) 
                    eCounts.push_back(0);
                eCounts[rIdx] = rdArr[x];
            }
        }
        Cosmos::CpuTickTime tim6;
        std::cout<<" Phs Walk Times: "<<Cosmos::SecondsValue(tim6.time(tim0))
                 <<" Extract: "<<Cosmos::SecondsValue(tim6.time(tim5))
                 <<" ("<<Cosmos::SecondsValue(tim5b.time(tim5a))
                 <<") Meas= "<<Cosmos::SecondsValue(tim4.time(tim2))
                 <<" ("<<Cosmos::SecondsValue(tim3.time(tim2))
                 <<"+ "<<Cosmos::SecondsValue(tim4.time(tim3))
                 <<"), GetReady= ("<<Cosmos::SecondsValue(tim1.time(tim0))
                 <<"+ "<<Cosmos::SecondsValue(tim2.time(tim1))
                 <<")"<<std::endl;
    }

    // lanes must be pushed into hwc by a caller
    void doEyeMeas(Core::HWContext &hwc, const UiScanControl &sCtrl, EyePhaseMap &rslts) {
        for(int cmpLvl(sCtrl.posEye); cmpLvl >= sCtrl.negEye; cmpLvl -= sCtrl.eyeStep) {
            progReg(hwc, HELIOS::SV3D::RX_CMP_THRESV, cmpLvl); //Write the Compare value.
            doUiWalk(hwc, sCtrl, rslts[cmpLvl], cmpLvl); // Eye walks top to bottom (+Comp to -Comp)
        }
    }
    unsigned int getMaxErr(const PhaseECountMap &rslts) {
        unsigned int maxErr(0);
        for(PhaseECountMap::const_iterator itr(rslts.begin()), etr(rslts.end()); itr != etr; ++itr) {
            unsigned int i(itr->second.size());
            if (i > 0) {
                --i;
                if (maxErr < itr->second[0])   maxErr = itr->second[0];
                if (maxErr < itr->second[i/3]) maxErr = itr->second[i/3];
                if (maxErr < itr->second[i])   maxErr = itr->second[i];
                break;
            }
        }
        return maxErr;
    }
    char getScanChar(unsigned int val, unsigned int maxErr) {
        if (val == 0)         return '*';  // True Pass
        if (val >= maxErr/4)  return ' ';  // Hard Fail
        if (val >= maxErr/16) return '.';  // Soft fail
        return 'o';                        // Soft pass
    }

    std::string makeHeader(int uiSize, const PhaseECountMap &rslts) {
        std::string hstr;
        hstr += "+";
        int state(0);
        const PhaseECountMap::const_iterator endPhs(rslts.end());
        for(PhaseECountMap::const_iterator phsItr(rslts.begin()); phsItr != endPhs; ++phsItr)
            if (((state == 0) && (phsItr->first > -uiSize/2)) ||
                ((state == 1) && (phsItr->first >= uiSize/2))) {
                hstr += '|';
                state++;
            }
            else hstr += '-';

        hstr += "+";
        return hstr;
    }

    void printUiScan(std::ostream &ostr, Core::SitelessHwResource measLanes, const UiScanControl &sCtrl, const PhaseECountMap &rslts) {
        measLanes &= hsi2xRxpLanes;
        unsigned int maxErr = getMaxErr(rslts);
        std::string hstr = "          "+makeHeader(((int)(sCtrl.uiSize*1e15)+sCtrl.phsStep/4), rslts);
        ostr << hstr << "  Scan:"<<Cosmos::SecondsValue(sCtrl.negPhs*1e-15)
             <<" to "<<Cosmos::SecondsValue(sCtrl.posPhs*1e-15)
             <<", MaxErrCount="<<maxErr
             <<std::endl;
        const PhaseECountMap::const_iterator endPhs(rslts.end());
        for(Core::RsrcItemIter rLaneItr(measLanes); !rLaneItr.atEnd(); ++rLaneItr) {
            const Core::InstrumentInfo &iInfo(rLaneItr.getInstrInfo());
            int chanIdx((iInfo.getInstanceIndex()*32) + ((rLaneItr.getInstrRelativeId()-Helios::MAX_DUTCHANNELS_PER_BOARD)%32));
            ostr << "Chan["<<std::setw(2)<<chanIdx<<"] = ";
            for(PhaseECountMap::const_iterator phsItr(rslts.begin()); phsItr != endPhs; ++phsItr)
                ostr << getScanChar(phsItr->second[chanIdx], maxErr);

            ostr << std::endl;
        }
        ostr << hstr << "  UI:"<<Cosmos::SecondsValue(-sCtrl.uiSize/2)
             <<" to "<<Cosmos::SecondsValue(sCtrl.uiSize/2)
             <<", StepSize="<<Cosmos::SecondsValue(sCtrl.phsStep*1e-15)
             <<std::endl;
    }
    void printEyeMeas(std::ostream &ostr, Core::SitelessHwResource measLanes, const UiScanControl &sCtrl, const EyePhaseMap &rslts) {
        measLanes &= hsi2xRxpLanes;
        unsigned int maxErr = getMaxErr(rslts.begin()->second);
        std::string hstr(makeHeader(((int)(sCtrl.uiSize*1e15)+sCtrl.phsStep/4), rslts.begin()->second));
        const EyePhaseMap::const_reverse_iterator endCmp(rslts.rend());
        for(Core::RsrcItemIter rLaneItr(measLanes); !rLaneItr.atEnd(); ++rLaneItr) {
            const Core::InstrumentInfo &iInfo(rLaneItr.getInstrInfo());
            int chanIdx((iInfo.getInstanceIndex()*32) + ((rLaneItr.getInstrRelativeId()-Helios::MAX_DUTCHANNELS_PER_BOARD)%32));
            ostr << "Chan["<<std::setw(2)<<chanIdx<<"]: "<<hstr <<std::endl;
            for(EyePhaseMap::const_reverse_iterator cmpItr(rslts.rbegin()); cmpItr != endCmp; ++cmpItr) {
                ostr<<" "<<std::setw(4)<<cmpItr->first/1000<<"mV =  ";
                for(PhaseECountMap::const_iterator phsItr(cmpItr->second.begin()), 
                        endPhs(cmpItr->second.end()); phsItr != endPhs; ++phsItr)
                    ostr << getScanChar(phsItr->second[chanIdx], maxErr);
                ostr << std::endl;
            }
        }
        ostr << "          "<< hstr << std::endl;
    }
    // lanes must be pushed into hwc by a caller
    void printFooter(std::ostream &ostr, Core::HWContext &hwc, const UiScanControl &sCtrl) {
        Core::Register &reg(hwc.getRegister());
        hwc.usDelay().wait(); // Wait for measure.
        std::vector<int> brtSync;
        std::vector<int> stbSync;
        std::vector<int> gblStat;
        std::vector<int> hwStat;
        unsigned int tempC(0);
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);

            if (gblStat.empty())
                tempC = reg.read64(HELIOS::SV3D::GBL_TEMP) & 0xff;
            brtSync.push_back(reg.read(HELIOS::SV3D::BRT_SYNC_RSLT));
            stbSync.push_back(reg.read(HELIOS::SV3D::STB_SYNC_RSLT));
            gblStat.push_back(reg.read(HELIOS::SV3D::GBL_STAT)); 
            hwStat .push_back(reg.read(HELIOS::SV3D::DCV_HSTAT)); 
        }
        ostr <<"Module DataRate="<<Cosmos::RealValue(sCtrl.dataRate,"Bit")
             <<", Temp="<<tempC<<"C,  UI="<<Cosmos::SecondsValue(sCtrl.uiSize)
             <<", SyncRslt=Bert("<<std::hex<<std::setfill('0');
        const char *sep="";
        for(int i(0); i<brtSync.size(); ++i, sep=",") ostr<<sep<<brtSync[i];
        ostr<<"),Strobe("; sep="";
        for(int i(0); i<stbSync.size(); ++i, sep=",") ostr<<sep<<stbSync[i];
        ostr<<"), ErrStat=Gbl("; sep="";
        for(int i(0); i<gblStat.size(); ++i, sep=",") ostr<<sep<<gblStat[i];
        ostr<<"),Hw("; sep="";
        for(int i(0); i<hwStat.size(); ++i, sep=",") ostr<<sep<<hwStat[i];
        ostr<<")"<<std::setfill(' ')<<std::dec
            <<std::endl;
    }
}

TEST(En_DoHwScan)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Doing HwScan on test-setup " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    std::string scanPatName;
    OpVar op_var = OpVar::Find("En_HwScanPattern");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if (expr.GetType() == SV_STRING)
            scanPatName = (const char*) op_var.GetContent().GetStringValue()[first_active_site];
    }
    if (scanPatName.empty()) {
        std::cout << "  HwScan pattern not defined, scan disabled." << std::endl;
        return;
    }
    double vswing(0.8);
    op_var = OpVar::Find("En_HwScanVSwing");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if (expr.GetType() == SV_FLOAT)
            vswing = op_var.GetContent().GetFloatValue()[first_active_site];
    }

    std::cout << "  Using HwScan pattern: " << scanPatName 
              <<", VSwing= "<<vswing 
              << std::endl;

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc("HSI2x");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (RunTime.BreakpointActive("PreSetup")){
        RunTime.Breakpoint ("PreSetup", "HwScan pre Setup");
    }

    enum { BitSize32 = 32 };
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(initAlarms, expAlarms);

    Cosmos::CpuTickTime tagSetup0;
    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    UnitTestSetupObjects baseSetup ("BasicSetup3");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup toggleSetup ("BasicSetup3");
    CHECK(toggleSetup.Valid());

    SERDES.SetVswing(txpins, vswing);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.00);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(rxpins, 0);
    Cosmos::CpuTickTime tagSetup1;

    if (RunTime.BreakpointActive("Setup")){
        RunTime.Breakpoint ("Setup", "HwScan after connect/Pin Setup");
    }

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4124; // Must match compare count value.
    DatasetStruct TxDStruct("Drive",   "", scanPatName.c_str(), "COUNT 64, RPT INF");
    DatasetStruct RxDStruct("Compare", "", scanPatName.c_str(), "COUNT 4124");
    SERDES.DefineDataset("TX_DataSet", txpins, TxDStruct);
    SERDES.DefineDataset("RX_DataSet", rxpins, RxDStruct);

    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DataSet"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DataSet"); 
    SERDES.EndSequence("RX_Sequence");
    Cosmos::CpuTickTime tagSeq1;

    Cosmos::CpuTickTime tagLoad0;
    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();
    Cosmos::CpuTickTime tagLoad1;

    Cosmos::CpuTickTime tagTx0;
    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    Cosmos::CpuTickTime tagTx1;

    // ========= LoadBoard Setup =========
    bool isPrbs(scanPatName.find("PRBS") != std::string::npos);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        if (isLoadBoardOn) {
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0);
            reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, getLbrdInvert(isPrbs)); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
        }
        else {
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
        }
    }
    // ========= LoadBoard Setup =========
    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "HwScan Tx started, ready for Rx Test Start");
    }

    Cosmos::CpuTickTime tagRx0;
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagRx1;

    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);
    CHECK_EQUAL(TMResultM(TM_PASS), trxstat);

    PinML rppins("All_RXp");
    unsigned int expTCount(BitSize32 * expSymCount);
    UnsignedM1D expTCntM1D(rppins.GetNumPins(), expTCount);
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);

    CHECK_EQUAL(expECntM1D, errCount); 
    PrintUnsignedM1D(errCount, "TogglePat pass condition err counts, expect 0");
    std::cout<<" TogglePatTimes: Setup="<<Cosmos::SecondsValue(tagSetup1.time(tagSetup0))
             <<" SeqDefine="<<Cosmos::SecondsValue(tagSeq1.time(tagSeq0))
             <<" SeqLoad="<<Cosmos::SecondsValue(tagLoad1.time(tagLoad0))
             <<" TxStart="<<Cosmos::SecondsValue(tagTx1.time(tagTx0))
             <<" RxStart="<<Cosmos::SecondsValue(tagRx1.time(tagRx0))
             <<std::endl;

    Cosmos::ArrayOfInt rdArr(16*2); // 16 lanes per segment * 2 (64bit) register
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        unsigned int syncStat(reg.read(HELIOS::SV3D::BRT_SYNC_RSLT));
        unsigned int bertDur(reg.read(HELIOS::SV3D::BRT_SST_DUR));
        unsigned int bertMod(reg.read(HELIOS::SV3D::BRT_CNT_MODE));
        reg.dmaRead(HELIOS::SV3D::BRT_RCV_BCNT, rdArr); 
        std::cout<<" BertTestCount:"<<segLaneItr.getRegisterBus().getName()
                 <<" Exp="<<bertDur<<std::hex<<std::setfill('0')
                 <<", Mode="<<bertMod
                 <<", SyncResult:"<<std::setw(8)<<syncStat
                 <<std::dec<<std::setfill(' ')
                 <<" PinTestCounts";
        const char* sep ="= ";
        for(int i(0); i<rdArr.size(); i+= 2, sep=",") {
            union { 
                unsigned int itbl[2];
                unsigned long long whole;
            } splitter;
            splitter.itbl[0] = rdArr[i+1];
            splitter.itbl[1] = rdArr[i];
            std::cout<<sep<<splitter.whole;
            CHECK_EQUAL(splitter.whole, expTCount);            
        }
        std::cout<<std::endl;
        CHECK_EQUAL(bertDur, expTCount);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "HwScan setup check");
    }

    bool enEyeMeas = false;
    if (isLoadBoardOn) {
        SERDES.SetVod   (rxpins, -0.50);  // VThresh  = -0.5V should fail all counts
        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        TMResultM tstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
        CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
        CHECK_EQUAL(errCount, expTCntM1D);
        PrintUnsignedM1D(expTCntM1D, "TogglePat failNeg condition err counts");

        SERDES.SetVod   (rxpins, 0.50);  // VThresh  = 0.5V should fail all counts
        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        tstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
        CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
        CHECK_EQUAL(errCount, expTCntM1D);
        PrintUnsignedM1D(errCount, "TogglePat failPos condition err counts");

        SERDES.SetVod   (rxpins, 0.0);  // VThresh back to center of eye. Should pass all counts
        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        tstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
        CHECK_EQUAL(tstat, TMResultM(TM_PASS));
        CHECK_EQUAL(errCount, expECntM1D);
        PrintUnsignedM1D(errCount, "TogglePat pass condition err counts");

        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "HwScan CompLevel check");
        }

        // ========= LoadBoard Setup =========
        op_var = OpVar::Find("En_EyeMeasure");
        if (op_var.Valid()) {
            enEyeMeas = op_var.GetContent().GetBoolValue()[first_active_site];
        }
    }
    UiScanControl scanControl;
    PhaseECountMap uiWalkResults;

    Sites origSites(ActiveSites);
    {
        PinML rpins("port1_R1p+port2_R3p");
        SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
        calcPhaseWalk(hwc, scanControl);
        {
            Cosmos::CpuTickTime tv0;
            doUiScan(hwc, scanControl, uiWalkResults, 0);
            Cosmos::CpuTickTime tv1;
            std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                     <<std::endl;
            printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
        }
        {
            Cosmos::CpuTickTime tv0;
            doUiWalk(hwc, scanControl, uiWalkResults, 0);
            Cosmos::CpuTickTime tv1;
            std::cout<<" UiWalk time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                     <<std::endl;
            printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
        }
        RunTime.SetActiveSites(SITE_1);
        {
            Cosmos::CpuTickTime tv0;
            doUiScan(hwc, scanControl, uiWalkResults, 0);
            Cosmos::CpuTickTime tv1;
            std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                     <<std::endl;
            printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
        }
        {
            Cosmos::CpuTickTime tv0;
            doUiWalk(hwc, scanControl, uiWalkResults, 0);
            Cosmos::CpuTickTime tv1;
            std::cout<<" UiWalk time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                     <<std::endl;
            printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
        }
        {
            PinML rpins("port1_R4p+port2_R4p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R4p+port2_R3p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R4p+port2_R2p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R4p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R3p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R2p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R1p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R2p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
            {
                Cosmos::CpuTickTime tv0;
                doUiWalk(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiWalk time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        RunTime.SetActiveSites(origSites); // Set back to all sites 
    }
    {
        SV3DResourceConverter mLanes(UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
        calcPhaseWalk(hwc, scanControl);
        Cosmos::CpuTickTime tv0;
        progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY, 0); //Write the PhaseDelay value.
        hwc.usDelay().wait(); // Wait to settle.
        Cosmos::CpuTickTime tv1;
        doPhsMeas(hwc, 0, uiWalkResults, 0); // Phs walks left to right (-Phs to +Phs)
        Cosmos::CpuTickTime tv2;
        doUiWalk(hwc, scanControl, uiWalkResults, 0);
        Cosmos::CpuTickTime tv3;
        std::cout<<" UiWalk time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                 <<" "<<Cosmos::SecondsValue(tv2.time(tv1))
                 <<" "<<Cosmos::SecondsValue(tv3.time(tv2))
                 <<std::endl;
        printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
    }
    {
        SV3DResourceConverter mLanes(UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
        calcPhaseWalk(hwc, scanControl);
        Cosmos::CpuTickTime tv0;
        progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY, 0); //Write the PhaseDelay value.
        hwc.usDelay().wait(); // Wait to settle.
        Cosmos::CpuTickTime tv1;
        doPhsMeas(hwc, 0, uiWalkResults, 0); // Phs walks left to right (-Phs to +Phs)
        Cosmos::CpuTickTime tv2;
        doUiScan(hwc, scanControl, uiWalkResults, 0);
        Cosmos::CpuTickTime tv3;
        std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                 <<" "<<Cosmos::SecondsValue(tv2.time(tv1))
                 <<" "<<Cosmos::SecondsValue(tv3.time(tv2))
                 <<std::endl;
        printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
        if (enEyeMeas) {
            scanControl.posEye  =  500000;
            scanControl.negEye  = -500000;
            scanControl.eyeStep =   50000;
            EyePhaseMap eyeMeasResults;
            Cosmos::CpuTickTime tv4;
            doEyeMeas(hwc, scanControl, eyeMeasResults);
            Cosmos::CpuTickTime tv5;
            progReg(hwc, HELIOS::SV3D::RX_CMP_THRESV, 0); //Write the Compare value.
            hwc.usDelay().wait(); // Wait to settle.
            Cosmos::CpuTickTime tv6;
            std::cout<<" EyeMeas time: "<<Cosmos::SecondsValue(tv5.time(tv4))
                 <<" "<<Cosmos::SecondsValue(tv6.time(tv5))
                 <<std::endl;
            printEyeMeas(std::cout, hwc.getResource(), scanControl, eyeMeasResults);
        }
        printFooter(std::cout, hwc, scanControl);
        progReg(hwc, HELIOS::SV3D::RX_PHS_DELAY,  0); //Write the PhaseDelay value.
    }
    {
        RunTime.SetActiveSites(SITE_1);
        {
            PinML rpins("port1_R4p+port2_R4p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R4p+port2_R3p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R4p+port2_R2p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R4p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R3p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R2p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        {
            PinML rpins("port1_R1p+port2_R1p");
            SV3DResourceConverter mLanes(UTL_GetInternalPinML(rpins).GetFilteredTesterBusResource());
            Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
            {
                Cosmos::CpuTickTime tv0;
                doUiScan(hwc, scanControl, uiWalkResults, 0);
                Cosmos::CpuTickTime tv1;
                std::cout<<" UiScan time: "<<Cosmos::SecondsValue(tv1.time(tv0))
                         <<std::endl;
                printUiScan(std::cout, hwc.getResource(), scanControl, uiWalkResults);
            }
        }
        RunTime.SetActiveSites(origSites); // Set back to all sites 
    }
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "After Ui/Eye scan");
    }
}

TEST(En_Do2PinTest)
{
    std::cout << std::endl << "----------------------------------------" << std::endl;
    std::cout              << "Doing 2Pin test-setup " << std::endl;
    std::cout              << "----------------------------------------" << std::endl;

    std::string scanPatName;
    OpVar op_var = OpVar::Find("En_2PinPattern");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if (expr.GetType() == SV_STRING)
            scanPatName = (const char*) op_var.GetContent().GetStringValue()[first_active_site];
    }
    if (scanPatName.empty()) {
        std::cout << "  2Pin pattern not defined, test disabled." << std::endl;
        return;
    }
    std::cout << "  Using 2Pin pattern: " << scanPatName << std::endl;

    PinML txpins("port1_T2p+port1_T4p");
    PinML rxpins("port1_R2p+port1_R4p");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc("HSI2x");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (RunTime.BreakpointActive("PreSetup")){
        RunTime.Breakpoint ("PreSetup", "2Pin pre Setup");
    }

    enum { BitSize32 = 32 };
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(initAlarms, expAlarms);

    Cosmos::CpuTickTime tagSetup0;
    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    UnitTestSetupObjects baseSetup ("BasicSetup2");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup toggleSetup ("BasicSetup2");
    CHECK(toggleSetup.Valid());

    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.00);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(rxpins, 0);
    Cosmos::CpuTickTime tagSetup1;

    if (RunTime.BreakpointActive("Setup")){
        RunTime.Breakpoint ("Setup", "2Pin after connect/Pin Setup");
    }

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4124; // Must match compare count value.
    DatasetStruct TxDStruct("Drive",   "", scanPatName.c_str(), "COUNT 64, RPT INF");
    DatasetStruct RxDStruct("Compare", "", scanPatName.c_str(), "COUNT 4124");
    SERDES.DefineDataset("TX_DataSet", txpins, TxDStruct);
    SERDES.DefineDataset("RX_DataSet", rxpins, RxDStruct);

    SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, BitSize32); 
    SERDES.AddDataset("TX_Sequence", "TX_DataSet"); 
    SERDES.EndSequence("TX_Sequence");

    SERDES.DefineSequence("RX_Sequence", rxpins, SERDES_DISPARITY_NONE, BitSize32);
    SERDES.AddDataset("RX_Sequence", "RX_DataSet"); 
    SERDES.EndSequence("RX_Sequence");
    Cosmos::CpuTickTime tagSeq1;

    Cosmos::CpuTickTime tagLoad0;
    SERDES.Select("TX_Sequence");
    SERDES.Select("RX_Sequence");
    SERDES.Prepare();
    Cosmos::CpuTickTime tagLoad1;
    if (RunTime.BreakpointActive("Setup")){
        RunTime.Breakpoint ("Setup", "2Pin after pattern Setup");
    }

    Cosmos::CpuTickTime tagTx0;
    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    Cosmos::CpuTickTime tagTx1;

    // ========= LoadBoard Setup =========
    bool isPrbs(scanPatName.find("PRBS") != std::string::npos);

    // setup loopback after starting TX.  Tx setup could clear out prior settings.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        if (isLoadBoardOn) {
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0);
            reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, getLbrdInvert(isPrbs)); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
        }
        else {
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
        }
    }
    // ========= LoadBoard Setup =========
    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "2Pin Tx started, ready for Rx Test Start");
    }

    Cosmos::CpuTickTime tagRx0;
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
    Cosmos::CpuTickTime tagRx1;

    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(expAlarms, tstAlarms);
    CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);
    CHECK_EQUAL(TMResultM(TM_PASS), trxstat);

    PinML rppins("All_RXp");
    unsigned int expTCount(BitSize32 * expSymCount);
    UnsignedM1D expTCntM1D(rppins.GetNumPins(), expTCount);
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);

    CHECK_EQUAL(expECntM1D, errCount); 
    PrintUnsignedM1D(errCount, "TogglePat pass condition err counts, expect 0");
    std::cout<<" TogglePatTimes: Setup="<<Cosmos::SecondsValue(tagSetup1.time(tagSetup0))
             <<" SeqDefine="<<Cosmos::SecondsValue(tagSeq1.time(tagSeq0))
             <<" SeqLoad="<<Cosmos::SecondsValue(tagLoad1.time(tagLoad0))
             <<" TxStart="<<Cosmos::SecondsValue(tagTx1.time(tagTx0))
             <<" RxStart="<<Cosmos::SecondsValue(tagRx1.time(tagRx0))
             <<std::endl;

    Cosmos::ArrayOfInt rdArr(16*2); // 16 lanes per segment * 2 (64bit) register
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        unsigned int syncStat(reg.read(HELIOS::SV3D::BRT_SYNC_RSLT));
        unsigned int bertDur(reg.read(HELIOS::SV3D::BRT_SST_DUR));
        unsigned int bertMod(reg.read(HELIOS::SV3D::BRT_CNT_MODE));
        reg.dmaRead(HELIOS::SV3D::BRT_RCV_BCNT, rdArr); 
        std::cout<<" BertTestCount:"<<segLaneItr.getRegisterBus().getName()
                 <<" Exp="<<bertDur<<std::hex<<std::setfill('0')
                 <<", Mode="<<bertMod
                 <<", SyncResult:"<<std::setw(8)<<syncStat
                 <<std::dec<<std::setfill(' ')
                 <<" PinTestCounts";
        const char* sep ="= ";
        for(int i(0); i<rdArr.size(); i+= 2, sep=",") {
            union { 
                unsigned int itbl[2];
                unsigned long long whole;
            } splitter;
            splitter.itbl[0] = rdArr[i+1];
            splitter.itbl[1] = rdArr[i];
            std::cout<<sep<<splitter.whole;
            CHECK_EQUAL(splitter.whole, expTCount);            
        }
        std::cout<<std::endl;
        CHECK_EQUAL(bertDur, expTCount);
    }

    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "2Pin SetupCheck");
    }

   // bool enEyeMeas = false;
    if (isLoadBoardOn) {
        SERDES.SetVod   (rxpins, -0.50);  // VThresh  = -0.5V should fail all counts
        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        TMResultM tstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
        CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
        CHECK_EQUAL(errCount, expTCntM1D);
        PrintUnsignedM1D(expTCntM1D, "TogglePat failNeg condition err counts");

        SERDES.SetVod   (rxpins, 0.50);  // VThresh  = 0.5V should fail all counts
        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        tstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, expTCount);
        CHECK_EQUAL(tstat, TMResultM(TM_FAIL));
        CHECK_EQUAL(errCount, expTCntM1D);
        PrintUnsignedM1D(errCount, "TogglePat failPos condition err counts");

        SERDES.SetVod   (rxpins, 0.0);  // VThresh back to center of eye. Should pass all counts
        SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
        tstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_FAIL); // Wait for test to complete.
        SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);
        CHECK_EQUAL(tstat, TMResultM(TM_PASS));
        CHECK_EQUAL(errCount, expECntM1D);
        PrintUnsignedM1D(errCount, "TogglePat pass condition err counts");

        // ========= LoadBoard Setup =========
        OpVar op_var3 = OpVar::Find("En_EyeMeasure");
        if (op_var3.Valid()) {
            const Expression expr = op_var3.GetContent();
            if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
               ;// enEyeMeas = false;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")){
            RunTime.Breakpoint ("AfterTest", "2Pin CompV check");
        }
    }

    UiScanControl scanControl;
    PhaseECountMap uiWalkResults;
    {
        SV3DResourceConverter mLanes(UTL_GetInternalPinML(rxpins).GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushIt(hwc, mLanes);
        calcPhaseWalk(hwc, scanControl);
        doUiWalk(hwc, scanControl, uiWalkResults, 0);
    }
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "2Pin UI Walk check");
    }
}

unsigned int calcFeedback(unsigned int val, unsigned int feedback) {
    int fbit(0);
    for(; feedback != 0; feedback>>=1, val>>=1) 
        if (feedback &1) 
            fbit ^= val&1;
    return fbit;
}

void createPrbs(std::vector<unsigned int> &prbsPat, unsigned int seed, unsigned int mask, unsigned int feedback) {
    if (seed == 0) seed = mask;
    seed &= mask;
    unsigned int val = seed;
    prbsPat.clear();
    unsigned int maxSize(mask);
    if (maxSize < 100000000) maxSize *=2;
    while(prbsPat.size() < mask) {
        val = calcFeedback(val, feedback) | val << 1;
        val &= mask;
        prbsPat.push_back(val&1);
        if (val == seed) 
            break;
    }
}

void printPrbs(const std::vector<unsigned int> &prbsPat, unsigned int seed, unsigned int mask, unsigned int feedback) {
    std::cout<<" PrbsPat: size="<<prbsPat.size()
             <<std::hex
             <<" seed=0x"<<seed
             <<" mask=0x"<<mask
             <<" feedback=0x"<<feedback
             <<"\n   "; 
    for(int x(0); x<prbsPat.size(); ++x) {
        std::cout<<prbsPat[x];
    }
    std::cout<<std::dec<<std::endl;
}

void printPrbsS1D(const UnsignedS1D &Values, const std::string &header) {
    std::cout << header 
              << std::hex<<std::setfill('0');
    const char *sep="";
    for (int i(0); i < Values.GetSize(); ++i, sep = " ") {
        if ((i % 16) == 0) sep = "\n   ";
        std::cout<<sep<<std::setw(8)<<Values[i];
    }
    std::cout<<std::dec<<std::setfill(' ')
             <<std::endl;
}

void buildPat(UnsignedS1D &patData, unsigned int seed, unsigned int mask, unsigned int feedback) {
}

bool verifyRX(const PinML &allpins, const std::string seqName) {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    SERDES.Start(seqName.c_str(), false); // Start reciever checking (immediate).
    TMResultM trxstat = SERDES.WaitForSequenceResult(seqName.c_str(), TM_PASS); // Start reciever checking (immediate).

    PinML rppins("All_RXp");
    unsigned int expTCount(127 * 512);
    UnsignedM1D expTCntM1D(rppins.GetNumPins(), expTCount);
    UnsignedM1D expECntM1D(rppins.GetNumPins(), 0);
    UnsignedM1D errCount(rppins.GetNumPins(), 0);
    SERDES.ReadCounter(rppins, SERDES_FAIL_COUNTER, errCount, 0);

    PrintUnsignedM1D(errCount, "BasicPrbs InternalLoopBack. pass condition err counts, expect 0");
    Cosmos::ArrayOfInt rdArr(16*2); // 16 lanes per segment * 2 (64bit) register
    SV3DResourceConverter mLanes(UTL_GetInternalPinML(allpins).GetFilteredTesterBusResource());
    for(Core::SegmentRsrcIter segLaneItr(mLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // Read all lanes for each segment.
        unsigned int syncStat(reg.read(HELIOS::SV3D::BRT_SYNC_RSLT));
        unsigned int bertDur(reg.read(HELIOS::SV3D::BRT_SST_DUR));
        unsigned int bertMod(reg.read(HELIOS::SV3D::BRT_CNT_MODE));
        reg.dmaRead(HELIOS::SV3D::BRT_RCV_BCNT, rdArr); 
        std::cout<<" BertTestCount:"<<segLaneItr.getRegisterBus().getName()
                 <<" Exp="<<bertDur<<std::hex<<std::setfill('0')
                 <<", Mode="<<bertMod
                 <<", SyncResult:"<<std::setw(8)<<syncStat
                 <<std::dec<<std::setfill(' ')
                 <<" PinTestCounts";
        const char* sep ="= ";
        for(int i(0); i<rdArr.size(); i+= 2, sep=",") {
            union { 
                unsigned int itbl[2];
                unsigned long long whole;
            } splitter;
            splitter.itbl[0] = rdArr[i+1];
            splitter.itbl[1] = rdArr[i];
            std::cout<<sep<<splitter.whole;
        }
        std::cout<<std::endl;
    }
    if (RunTime.BreakpointActive("AfterTest")){
        RunTime.Breakpoint ("AfterTest", "ManualPrbsTest: InternalLoopback");
    }
    return true;
}

TEST(DoManualPrbs7Test)
{
    std::cout << std::endl << "--------------------------------" << std::endl;
    std::cout              << "Performing Manual Prbs7 Test" << std::endl;
    std::cout              << "--------------------------------" << std::endl;

    OpVar op_var = OpVar::Find("En_DoManualPrbs7Test");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** Test is bypassed **" << endl;
            return;
        }
    }

    PinML txpins("All_TX");
    PinML rxpins("All_RX");
    PinML allpins(txpins+rxpins);
    Core::Resource allPinsRsrc("HSI2x");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (RunTime.BreakpointActive("PreSetup")){
        RunTime.Breakpoint ("PreSetup", "Prbs pre Setup");
    }

    enum { BitSize32 = 32 };
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(initAlarms, expAlarms);

    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    UnitTestSetupObjects baseSetup ("BasicSetup1");
    CHECK(baseSetup.Valid());
    UTL::PatternSetup prbsSetup ("BasicSetup1");
    CHECK(prbsSetup.Valid());

    SERDES.SetVswing(txpins, 0.8);  // VSwing   = 800mV
    SERDES.SetVod   (rxpins, 0.0);  // VThresh  = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    //SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    //SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    //SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(rxpins, 0);

    if (RunTime.BreakpointActive("Setup")){
        RunTime.Breakpoint ("Setup", "Prbs after connect/Pin Setup");
    }

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    DatasetStruct TxPrbs7BI("Drive",   "", "PRBS7", "COUNT 1, RPT INF"); // PRBS7 = 2^7 = 127 bit
    DatasetStruct RxPrbs7BI("Compare", "", "PRBS7", "COUNT 4, RPT 128"); // 127 * 512
    SERDES.DefineDataset("TX_PRBS7_BI", txpins, TxPrbs7BI);
    SERDES.DefineDataset("RX_PRBS7_BI", rxpins, RxPrbs7BI);

    StringS1D pinstr(0);
    UnsignedS1D prbs7Data(4);
    prbs7Data[3] = 0x01061479; // MSW
    prbs7Data[2] = 0x16753e87;
    prbs7Data[1] = 0x126d6f63;
    prbs7Data[0] = 0x4bb9957f; // LSW

    DatasetStruct Tx127Bit("Drive",   "SRAM", "", "COUNT 1, RPT INF"); // PRBS7 = 2^7 = 127 bit
    DatasetStruct Rx127Bit("Compare", "SRAM", "", "COUNT 4, RPT 128"); // 127 * 128
    SERDES.DefineDataset("TX_PRBS7_MAN", txpins, Tx127Bit, prbs7Data, pinstr);
    SERDES.DefineDataset("RX_PRBS7_MAN", rxpins, Rx127Bit, prbs7Data, pinstr);

    SERDES.DefineSequence("SeqTX_PRBS7_BI", txpins, SERDES_DISPARITY_NONE, 127); 
    SERDES.AddDataset("SeqTX_PRBS7_BI", "TX_PRBS7_BI"); 
    SERDES.EndSequence("SeqTX_PRBS7_BI");

    SERDES.DefineSequence("SeqTX_PRBS7_MAN", txpins, SERDES_DISPARITY_NONE, 127); 
    SERDES.AddDataset("SeqTX_PRBS7_MAN", "TX_PRBS7_MAN"); 
    SERDES.EndSequence("SeqTX_PRBS7_MAN");

    SERDES.DefineSequence("SeqRX_PRBS7_BI", rxpins, SERDES_DISPARITY_NONE, 127);
    SERDES.AddDataset("SeqRX_PRBS7_BI", "RX_PRBS7_BI"); 
    SERDES.EndSequence("SeqRX_PRBS7_BI");

    SERDES.DefineSequence("SeqRX_PRBS7_MAN", rxpins, SERDES_DISPARITY_NONE, 127);
    SERDES.AddDataset("SeqRX_PRBS7_MAN", "RX_PRBS7_MAN"); 
    SERDES.EndSequence("SeqRX_PRBS7_MAN");

    SERDES.Select("SeqTX_PRBS7_BI");
    SERDES.Select("SeqTX_PRBS7_MAN");
    SERDES.Select("SeqRX_PRBS7_BI");
    SERDES.Select("SeqRX_PRBS7_MAN");
    SERDES.Prepare();

    SERDES.Start("SeqTX_PRBS7_BI", false); // Start transmitter (immediate).
    TMResultM ttxstat = SERDES.WaitForSequenceResult("SeqTX_PRBS7_BI", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);

    // Setup loopback after starting TX.  Tx setup could clear out prior settings.
    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
    }
    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "Builtin Prbs7 internal Tx started, ready for Rx Test Start");
    }

    std::cout << " TX Builtin PRBS7 running" << std::endl;
    verifyRX(allpins, "SeqRX_PRBS7_BI");
    verifyRX(allpins, "SeqRX_PRBS7_MAN");
    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);
    
    SERDES.Start("SeqTX_PRBS7_MAN", false); // Start transmitter (immediate).
    ttxstat = SERDES.WaitForSequenceResult("SeqTX_PRBS7_MAN", TM_PASS); // Assure started before moving on.
    CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);

    // Setup loopback after starting TX.  Tx setup could clear out prior settings.
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
    }
    if (RunTime.BreakpointActive("PreTest")){
        RunTime.Breakpoint ("PreTest", "Manual Prbs7 internal Tx started, ready for Rx Test Start");
    }

    std::cout << " TX Manual PRBS7 running" << std::endl;
    verifyRX(allpins, "SeqRX_PRBS7_BI");
    verifyRX(allpins, "SeqRX_PRBS7_MAN");
    tstAlarms = SERDES.ReadAlarms(allpins);
    CHECK_EQUAL(tstAlarms, expAlarms);
}
