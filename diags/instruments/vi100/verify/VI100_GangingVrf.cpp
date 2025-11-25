/*************************************************************************\
 * (c) Copyright 2021-2025, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_GangingVrf.cpp
//
// Purpose: This test verify the channel's current-voltage characteristics.
//
// Description:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_GangingVrf.h"
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "DCVBase.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "cosmlib/numeric/EngValue.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "DcvPmu.h"
#include "DcvMeter.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;

namespace {
    struct tpSetUp {
        /*rLoad*/         double rLoad;
        /*vForce*/        double vForce;
        /*iClamp*/        double iClamp;
        /*iForce*/        double iForce;
        /*vClamp*/        double vClamp;
        /*iRange*/        int    iRange;
        /*rLoadIdx*/      int    rLoadIdx;

        // Constructor
        tpSetUp(
            double rLoad,
            double vForce,
            double iClamp,
            double iForce,
            double vClamp,
            int    iRange,
            int    rLoadIdx) :
        rLoad(rLoad),
        vForce(vForce),
        iClamp(iClamp),
        iForce(iForce),
        vClamp(vClamp),
        iRange(iRange),
        rLoadIdx(rLoadIdx)
        {} 
    };

    std::vector <tpSetUp> tpSetUpVec = {
        //          rLoad          vForce   iClamp   iForce     vClamp   iRange  rLoadIdx
        //----------------------  ------   ------   ---------   ------  -------- -------- 
        { VI100_DcvUtil::r1Mohm,     0.5,   500e-9,    500e-9,     0.5,      0,         0},
        { VI100_DcvUtil::r100Kohm,   0.5,     5e-6,      5e-6,     0.5,      1,         1},
        { VI100_DcvUtil::r10Kohm,    0.5,    50e-6,     50e-6,     0.5,      2,         2},
        { VI100_DcvUtil::r1Kohm,     0.5,   500e-6,    500e-6,     0.5,      3,         3},
        { VI100_DcvUtil::r100ohm,    0.5,     5e-3,      5e-3,     0.5,      4,         4},
        { VI100_DcvUtil::r10ohm,     0.5,    50e-3,     50e-3,     0.5,      5,         5},
        { VI100_DcvUtil::rP5ohm,    0.25,   500e-3,    500e-3,    0.25,      6,         7},
    };
}

void filterGangPins(const utl_IPinML &iPins, int bank, int gang, UTL::PinML &masterPins, UTL::PinML &gangChPins, utl_IPinML &masterIPins, utl_IPinML &gangChIPins)
{
    // Group master channel
    std::vector<int> masterChVec;
    int masterChIdx = (bank * VI100_DcvUtil::channelPerBank) * NUM_RESOURCES_PER_CHANNEL;
    if (gang == 5) { // Gang 5 indicates gang 2 using ch3 and ch4.
        masterChIdx += (2 * NUM_RESOURCES_PER_CHANNEL);
    }
    masterChVec.push_back(masterChIdx);
    PinGroupFilter filtGrpMaster(iPins, masterChVec);
    masterIPins = filtGrpMaster.PinMLGroup();
    masterPins = UTL_GetPinMLFromPgid(masterIPins.GetPgid());
    // Group Ganging channel
    std::vector<int> gangChVec;
    int gangPins(gang);
    if (gang == 5) // Gang 5 indicates gang 2 using ch3 and ch4.
        gangPins = 2;
    for (int gangCnt = 0; gangCnt < gangPins; ++gangCnt) {
        int gangChIdx = (bank * VI100_DcvUtil::channelPerBank + gangCnt) * NUM_RESOURCES_PER_CHANNEL;
        if (gang == 5)
            gangChIdx +=  (2 * NUM_RESOURCES_PER_CHANNEL);
        // Gang x1 uses Channels 1 (index 0)
        // Gang x2 uses Channels 1,2 (index 0, 2)
        // Gang x3 uses Channels 1,2,4 (index 0, 2, 6)
        // Gang x4 uses Channels 1,2,3,4 (index 0, 2, 4, 6)
        // Gang x2 uses Channels 3,4 (index 4, 6)
        if (gangCnt == 2)
            gangChIdx += NUM_RESOURCES_PER_CHANNEL; // Ch4 (index 6)
        else if (gangCnt == 3)
            gangChIdx -= NUM_RESOURCES_PER_CHANNEL; // Ch3 (index 4)
        gangChVec.push_back(gangChIdx);
    }
    PinGroupFilter filtGrpGang(iPins, gangChVec);
    gangChIPins = filtGrpGang.PinMLGroup();
    gangChPins = UTL_GetPinMLFromPgid(gangChIPins.GetPgid());
}

LTXC::DCVAPI::DiagStatus VI100_GangingVrf::Execute(const utl_IPinML& iPins)
{
    bool testPassed(false);

    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    PinML      msrPins; // Only reserve the qualified channels.
    utl_IPinML msrIPins;
    VI100_DcvUtil::GetAPinsOfAllBanks(viAiPins, msrPins, msrIPins);

    if (msrPins.GetNumPins() != 0) {
        // Subtask
        double selectRange(0.0);
        bool doFIMI(true);
        bool doFVMI(true);
        bool useStartMeasure(false);
        DiagSupportLib::GetCharParameter("SelectIRange", selectRange);
        DiagSupportLib::GetCharParameter("DoFIMI", doFIMI);
        DiagSupportLib::GetCharParameter("DoFVMI", doFVMI);
        DiagSupportLib::GetCharParameter("ParallelCapture", useStartMeasure);

        if (doFVMI) {
            DCV::GenericDlog::DLogSubtitle("FVMI Ganging");
            for (const auto& tp : tpSetUpVec) {
                if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRange] != selectRange))
                  continue;
                FVMITest(msrIPins,
                    tp.rLoad,
                    tp.vForce,
                    tp.iClamp,
                    tp.iRange,
                    tp.rLoadIdx,
                    useStartMeasure);
            }
        }

        if (doFIMI) {
            DCV::GenericDlog::DLogSubtitle("FIMI Ganging");
            for (const auto& tp : tpSetUpVec) {
                if((selectRange != 0) && (VI100_DcvUtil::FIRanges[tp.iRange] != selectRange))
                    continue;
                FIMITest(msrIPins,
                    tp.rLoad,
                    tp.iForce*.95,
                    tp.vClamp*.95,
                    tp.iRange,
                    tp.rLoadIdx,
                    useStartMeasure);
            }
        }
    }
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool VI100_GangingVrf::FVMITest(const utl_IPinML& iPins, double rLoad, double vForce, double iClamp, int iRange, int rLoadIdx, bool useStartMeasure)
{
    bool testPassed(false);
    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    int measureDlogId(0);
    double expectVal(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    int verbose(0);
    int samples(2048);
    int gangNumber(0);
    int meterType(1);
    int calInterval(0);
    std::string limName;
    
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("Gang", gangNumber);
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);

    std::string dmmType("");
    std::string calInt("");
    if (meterType == 3458)
        dmmType = "_3458";
    else if (meterType == 34401)
        dmmType = "_34401";
    if (calInterval == 0)
        calInt = "_6months";
    else if (calInterval == 1)
        calInt = "_30days";
    else if (calInterval == 2)
        calInt = "_24hr";
    limName = calInt + dmmType;

    g_dcv_meter->meter_reset();
    // Configure DMM MV mode
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3); // NPLC = 1
    // Program DMM input resistance to 10 GOhms
    g_dcv_meter->SetInputResistance(10.0E+09);
    
    VI100_DcvUtil::SafeMode(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    // gangIdx = 0, Gang x1 uses Channels 1 (index 0)
    // gangIdx = 1, Gang x2 uses Channels 1,2 (index 0, 2)
    // gangIdx = 2, Gang x2 uses Channels 3,4 (index 4, 6)
    // gangIdx = 3, Gang x3 uses Channels 1,2,4 (index 0, 2, 6)
    // gangIdx = 4, Gang x4 uses Channels 1,2,3,4 (index 0, 2, 4, 6)
    const int gangArray[5] = { 1, 2, 5, 3, 4 }; // gang index
    
    for (int gangIdx = 0; gangIdx < 5; gangIdx++) {
        int gang = gangArray[gangIdx];
        if (gangNumber != 0 && gangNumber != gang)
            if(!(gangNumber == 2 && gang == 5))
                continue;
        if (verbose > 1) {
            std::cout << "rLoad:" << rLoad << std::endl;
            std::cout << "vForce:" << vForce << std::endl;
            std::cout << "iClamp:" << iClamp << std::endl;
            std::cout << "iRange:" << iRange << std::endl;
            std::cout << "rLoadIdx:" << rLoadIdx << std::endl;
        }
        VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
        VI.SetMeasureSamples(viAPins, samples);
        VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRange]);
        VI.SetClampsI(viAPins, iClamp, -iClamp);
        VI.SetMeasureVRange(viAPins, 2.5);
        VI.SetTimeout(samples * 5e-6 * 1.25); //slowest sampling rate and 25% headroom

        utl_IPinML masterIPins;
        PinML masterPins;
        utl_IPinML gangChIPins;
        PinML gangChPins;
        PinGroupFilter filtGrpBy1(viAiPins, 1 );
        CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
        for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
            int thisCage = (*cageItr).first; //use cage # to know what thctl to control
            const utl_IPinML thisCageiPinML = ((*cageItr).second); //this contains all the pins for this cage
            int thcSlotNum(FIRST_THCTL_SLOT);
            if (thisCage == 1)
                thcSlotNum = SECOND_THCTL_SLOT;
            PinML thisCagePinML = UTL_GetPinMLFromPgid(thisCageiPinML.GetPgid());
        
            PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
            SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
            for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
                utl_IPinML thisSlotiPinML = ((*slotItr).second); //contains all the pins for this slot
                int slotFromCage = (*slotItr).first;
                // Connect DMM in MV mode
                g_dcv_meter->ConnectDVMVoltage(slotFromCage);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
                for (int bankCnt = 0; bankCnt < 8; ++bankCnt) {
                    filterGangPins(thisSlotiPinML, bankCnt, gang, masterPins, gangChPins, masterIPins, gangChIPins);
                    PinML slavePins = gangChPins;
                    if ( gang > 1)
                        slavePins = gangChPins - masterPins;
                    if (verbose > 1) {
                        std::cout << "gangChPin: " << gangChPins << std::endl;
                        std::cout << "slavePins: " << slavePins << std::endl;
                    }
                    if (gangChIPins.GetNumPins() == 0) // If without qualified ganging channels, skip test.
                        continue;
            
                    FloatM1D measureI(masterPins.GetNumPins(), 0.0);
                    FloatM1D miError(masterPins.GetNumPins(), 0.0);
            
                    utl_IPinML slaveIPins = UTL_GetInternalPinML(slavePins);
                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(gangChPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(gangChPins, VI100_DcvUtil::r500nA);
                    VI100_DcvUtil::ConnectCalBusToBackplane(masterIPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectSegmentCalSwitches(masterIPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectVI100CalResistor(masterIPins, rLoad, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(masterIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(slaveIPins, VI100_DcvUtil::HF_CAL  | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(slaveIPins, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(masterIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

                    int multiply(0);
                    if (((VI100_DcvUtil::MIRanges[iRange] == VI100_DcvUtil::r500mA) || (VI100_DcvUtil::MIRanges[iRange] == VI100_DcvUtil::r50mA))  && gang > 2)
                        multiply = 2;
                    else
                        multiply = gang;
                    if (gang == 5)
                        multiply = 2;
            
                    expectVal = (vForce/rLoad) * multiply;
                    int gangFactor(gang);
                    if (gang == 5)
                        gangFactor = 2;
                    VI.SetConfig(masterPins, VI_CONFIG_CONTINUOUS, VI100_DcvUtil::r500mA * gangFactor, 2.5);
                    VI.SetMeasureIRange(masterPins, VI100_DcvUtil::MIRanges[iRange] * multiply);
                    VI.SetClampsI(masterPins, iClamp * multiply, -iClamp * multiply);

                    double desiredI = vForce / rLoad;
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotFromCage));
                    VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                    int segIdx = bankCnt / VI100_DcvUtil::BankPerSegment;
                    double calRes = calData.resistor.accessElement()[rLoadIdx].getD(segIdx);
                    double adjForceVal = desiredI * calRes * multiply;

                    VI.ForceV(masterPins, adjForceVal);
                    VI.Gate(masterPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
                    double meterMeasureV(0.0);
                    g_dcv_meter->make_meter_measurement(meterMeasureV);
                    if (useStartMeasure) {
                        VI.ClearMeasurements(masterPins);
                        VI.StartMeasure(masterPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, VI100_DcvUtil::MIRanges[iRange] * multiply, samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureIAverage(masterPins, measureI, expectVal);

                    if (useStartMeasure)
                        VI.ReadMeasureAverage(masterPins, measureI, expectVal);

                    if (verbose > 0)
                        std::cout << "adjForceVal: " << adjForceVal << " calRes: " << calRes << " meterMeasureV: " << meterMeasureV << " dmm/res: " << (meterMeasureV/calRes) << " adcMeas: " << measureI[SITE_1][0] << "\n";
            
                    miError = (meterMeasureV / calRes) - measureI;
                    stringstream dLogMsg;
                    dLogMsg << "IRange: " << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << " / ForceV:" << vForce * multiply << "V / Resistor:" << rLoad << "ohms / Gang x" << gangFactor << " / MI Error" << std::endl;
                    measureDlogId = 100000 + gang * 10000 + iRange * 100 + 10;

                    double dummyVar(0.0);
                    double miOffsetSpec(0.0);
                    double miGainSpec(0.0);
                    stringstream limitName;
                    limitName.str("");
                    limitName << "MIGainSpec" << limName; 
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
            
                    loLim = -((fabs(expectVal) * miGainSpec) + (miOffsetSpec * gangFactor));
                    hiLim =((fabs(expectVal) * miGainSpec) + (miOffsetSpec * gangFactor));

                    if (VI100_DcvUtil::isSim())
                        miError = 0.0;

                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ miError[SITE_1],
                        /* expected  */ 0.0,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );

                    FloatM vRangeM = VI.GetForceVRange(masterPins[0]);
                    double fvOffsetSpec(0.0);
                    double fvGainSpec(0.0);
                    limitName.str("");
                    limitName << "FvGainSpec" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "FvOffsetSpec_" << vRangeM[SITE_1] << "V" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);

                    loLim = -((fabs(adjForceVal) * fvGainSpec) + (fvOffsetSpec * gangFactor));
                    hiLim =((fabs(adjForceVal) * fvGainSpec) + (fvOffsetSpec * gangFactor));

                    double fvError(0);
                    fvError = meterMeasureV - adjForceVal;
                    if (VI100_DcvUtil::isSim())
                        fvError = 0.0;
                    FloatM1D FvError(masterPins.GetNumPins(), fvError);
                    stringstream dLogMsgV;
                    dLogMsgV << "IRange: " << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << " / ForceV:" << vForce * multiply << "V / Resistor:" << rLoad << "ohms / Gang x" << gangFactor << " / FV Error" << std::endl;

                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId+1,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ FvError[SITE_1],
                        /* expected  */ 0.0,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ dLogMsgV.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
  
                    VI.ForceV(masterPins, 0.0);
                    VI.SetClampsV(masterPins, 0.5, -0.5);
                    VI.Gate(masterPins, VI_GATE_OFF_HIZ);
                    VI.SetConfigIndependent(masterPins);
                    VI100_DcvUtil::IsZeroVolts(gangChIPins);

                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(gangChPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(gangChPins, VI100_DcvUtil::r500nA);
                    // Disconnect
                    VI100_DcvUtil::ConnectKelvinSwitches(gangChIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectVI100CalResistor(masterIPins, rLoad, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectSegmentCalSwitches(masterIPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectCalBusToBackplane(masterIPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
                } // bank
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false);
                // Disconnect DMM
                g_dcv_meter->DisconnectDVM(slotFromCage);
            } // slot
        } // cage
    } // gang
    VI100_DcvUtil::SafeMode(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    
    return testPassed;
}

bool VI100_GangingVrf::FIMITest(const utl_IPinML& iPins, double rLoad, double iForce, double vClamp, int iRange, int rLoadIdx, bool useStartMeasure)
{
    bool testPassed(false);
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    int measureDlogId(0);
    double expectVal(0.0);
    double loLim(0.0);
    double hiLim(0.0);
    int samples(2048);
    int verbose(0);
    int gangNumber(0);
    int meterType(1);
    int calInterval(0);
    std::string limName;
    
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("Gang", gangNumber);
    DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);

    std::string dmmType("");
    std::string calInt("");
    if (meterType == 3458)
        dmmType = "_3458";
    else if (meterType == 34401)
        dmmType = "_34401";
    if (calInterval == 0)
        calInt = "_6months";
    else if (calInterval == 1)
        calInt = "_30days";
    else if (calInterval == 2)
        calInt = "_24hr";
    limName = calInt + dmmType;

    g_dcv_meter->meter_reset();
    // Configure DMM MV mode
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_SLOW_RATE, 1E-3); // NPLC = 1
    // Program DMM input resistance to 10 GOhms
    g_dcv_meter->SetInputResistance(10.0E+09);
    
    VI100_DcvUtil::SafeMode(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    
    for (int gangIdx = 1; gangIdx <= /*VI100_DcvUtil::channelPerBank*/ 5; gangIdx++) {
        //if (gangIdx == 4)
        //    continue;
        int gang = gangIdx;
        if (gangIdx == 3)
            gang = 5;
        if (gangIdx == 4)
            gang = 3;
        if (gangIdx == 5)
            gang = 4;
        if (gangNumber != 0 && gangNumber != gang)
            if(!(gangNumber == 2 && gang == 5))
                continue;
        if (verbose > 1) {
            std::cout << "rLoad:" << rLoad << std::endl;
            std::cout << "iForce:" << iForce << std::endl;
            std::cout << "vClamp:" << vClamp << std::endl;
            std::cout << "iRange:" << iRange << std::endl;
            std::cout << "rLoadIdx:" << rLoadIdx << std::endl;
        }
        VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
        VI.SetMeasureSamples(viAPins, samples);
        VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRange]);
        VI.SetClampsI(viAPins, VI100_DcvUtil::MIRanges[iRange], -VI100_DcvUtil::MIRanges[iRange]);
        VI.SetClampsV(viAPins, vClamp, -vClamp);
        VI.SetMeasureVRange(viAPins, 2.5);
        VI.SetTimeout(samples * 5e-6 * 1.25); //slowest sampling rate and 25% headroom

        utl_IPinML masterIPins;
        PinML masterPins;
        utl_IPinML gangChIPins;
        PinML gangChPins;
        PinGroupFilter filtGrpBy1(viAiPins, 1 );
        CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
        for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
            int thisCage = (*cageItr).first; //use cage # to know what thctl to control
            const utl_IPinML thisCageiPinML = ((*cageItr).second); //this contains all the pins for this cage
            int thcSlotNum(FIRST_THCTL_SLOT);
            if (thisCage == 1)
                thcSlotNum = SECOND_THCTL_SLOT;
            PinML thisCagePinML = UTL_GetPinMLFromPgid(thisCageiPinML.GetPgid());

            PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
            SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
            for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
                utl_IPinML thisSlotiPinML = ((*slotItr).second); //contains all the pins for this slot
                int slotFromCage = (*slotItr).first;
                // Connect DMM in MV mode
                g_dcv_meter->ConnectDVMVoltage(slotFromCage);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false);
                for (int bankCnt = 0; bankCnt < 8; ++bankCnt) {
                    filterGangPins(thisSlotiPinML, bankCnt, gang, masterPins, gangChPins, masterIPins, gangChIPins);
                    PinML slavePins = gangChPins;
                    if ( gang > 1)
                      slavePins = gangChPins - masterPins;
                    if (verbose > 1) {
                        std::cout << "gangChPin: " << gangChPins << std::endl;
                        std::cout << "slavePins: " << slavePins << std::endl;
                    }
                    if (gangChIPins.GetNumPins() == 0) // If without qualified ganging channels, skip test.
                        continue;
            
                    FloatM1D measureI(masterPins.GetNumPins(), 0.0);
                    FloatM1D measureV(masterPins.GetNumPins(), 0.0);
                    FloatM1D miError(masterPins.GetNumPins(), 0.0);
            
                    utl_IPinML slaveIPins = UTL_GetInternalPinML(slavePins);
                    VI100_DcvUtil::IsZeroVolts(gangChIPins);
                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(gangChPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(gangChPins, VI100_DcvUtil::r500nA);
                    VI100_DcvUtil::ConnectCalBusToBackplane(masterIPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectSegmentCalSwitches(masterIPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectVI100CalResistor(masterIPins, rLoad, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

                    int multiply(0);
                    if (VI100_DcvUtil::FIRanges[iRange] == VI100_DcvUtil::r500mA && gang > 2)
                        multiply = 2;
                    else
                        multiply = gang;
                    if (gang == 5)
                        multiply = 2;

                    double desiredV = iForce * rLoad;
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotFromCage));
                    VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                    int segIdx = bankCnt / VI100_DcvUtil::BankPerSegment;
                    double calRes = calData.resistor.accessElement()[rLoadIdx].getD(segIdx);
                    double adjForceVal = (desiredV / calRes) * multiply;

                    expectVal = iForce * multiply;
                    int gangFactor(gang);
                    if (gang == 5)
                        gangFactor = 2;
                    VI.SetConfig(masterPins, VI_CONFIG_CONTINUOUS, VI100_DcvUtil::r500mA * gangFactor, fabs(desiredV * multiply));
                    VI.SetMeasureIRange(masterPins, VI100_DcvUtil::MIRanges[iRange] * multiply);
                    VI.SetClampsV(masterPins, vClamp * multiply, -vClamp * multiply);
                    VI.ForceI(masterPins, adjForceVal, VI100_DcvUtil::MIRanges[iRange] * multiply);
                    VI.Gate(masterPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); // 3ms delay
#endif
                    double meterMeasureV(0.0);
                    g_dcv_meter->make_meter_measurement(meterMeasureV);
                    if (useStartMeasure) {
                        VI.ClearMeasurements(masterPins);
                        VI.StartMeasure(masterPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, VI100_DcvUtil::MIRanges[iRange] * multiply, samples, UTL_VOID, 1);
                    }
                    else
                        VI.MeasureIAverage(masterPins, measureI, expectVal);
                   

                    if (useStartMeasure)
                        VI.ReadMeasureAverage(masterPins, measureI, expectVal);
                    VI.MeasureVAverage(masterPins, measureV, expectVal);

#if 0 // To dump capture samples
                    IntM slot = masterPins[0].GetSlotNumber();
                    IntM chan = masterPins[0].GetSlotChannel();
                    FloatM2D measureIData(masterPins.GetNumPins(),samples, 0.0);
                    VI.MeasureISamples(masterPins, measureIData, expectVal);
                    std::stringstream dataPath;
                    dataPath << "/tmp/Gangx" << gangFactor << "_SLOT" << slot[SITE_1] << "_CH" << chan[SITE_1] << "_data.csv"; 
                    std::cout << "Dumping Data to " << dataPath.str().c_str() << std::endl;
                    FloatS2D measureIDataS2D(measureIData[SITE_1]);
                    VI100_DcvUtil::DumpCapture(measureIDataS2D, dataPath.str().c_str());
#endif
                    if (verbose > 0)
                        std::cout << "adjForceVal: " << adjForceVal << " calRes: " << calRes << " meterMeasureV: " << meterMeasureV << " dmm/res: " << (meterMeasureV/calRes) << " adcMeas: " << measureI[SITE_1][0] << "\n";
                    miError = (meterMeasureV / calRes) - measureI;
                    stringstream dLogMsg;
                    dLogMsg << "IRange: " << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << " / ForceI:" << iForce * multiply << "A / Resistor:" << rLoad << "ohms / Gang x" << gangFactor << " / MI Error" << std::endl;
                    measureDlogId = 100000 + gang * 10000 + iRange * 100;

                    double dummyVar(0.0);
                    double miOffsetSpec(0.0);
                    double miGainSpec(0.0);
                    stringstream limitName;
                    limitName.str("");
                    limitName << "MIGainSpec" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);

                    loLim = -((fabs(expectVal) * miGainSpec) + (miOffsetSpec * gangFactor));
                    hiLim =((fabs(expectVal) * miGainSpec) + (miOffsetSpec * gangFactor));

                    if (VI100_DcvUtil::isSim())
                        miError = 0.0;

                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ miError[SITE_1],
                        /* expected  */ 0,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );

                    double fiOffsetSpec(0.0);
                    double fiGainSpec(0.0);
                    limitName.str("");
                    limitName << "FIGainSpec" << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
                    limitName.str("");
                    limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << limName;
                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);

                    loLim = -((fabs(expectVal) * fiGainSpec) + (fiOffsetSpec * gangFactor));
                    hiLim =((fabs(expectVal) * fiGainSpec) + (fiOffsetSpec * gangFactor));

                    double fiError(0);
                    fiError = (meterMeasureV/calRes) - adjForceVal;
                    if (VI100_DcvUtil::isSim())
                        fiError = 0.0;
                    FloatM1D FiError(masterPins.GetNumPins(), fiError);
                    stringstream dLogMsgV;
                    dLogMsgV << "IRange: " << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRange]) << " / ForceI:" << iForce * multiply << "A / Resistor:" << rLoad << "ohms / Gang x" << gangFactor << " / FI Error" << std::endl;

                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId+1,
                        /* utl_IPinML*/ masterIPins,
                        /* FloatS1D  */ FiError[SITE_1],
                        /* expected  */ 0.0,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ dLogMsgV.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );

                    VI.ForceI(masterPins, 0.0);
                    VI.Gate(masterPins, VI_GATE_OFF_HIZ);
                    VI.SetConfigIndependent(masterPins);
                    VI100_DcvUtil::IsZeroVolts(gangChIPins);

                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(gangChPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(gangChPins, VI100_DcvUtil::r500nA);
                    // Disconnect
                    VI100_DcvUtil::ConnectKelvinSwitches(gangChIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(gangChIPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectVI100CalResistor(masterIPins, rLoad, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectSegmentCalSwitches(masterIPins, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectCalBusToBackplane(masterIPins, VI100_DcvUtil::HS | VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
                } // bank
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N",  false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N",  false);
                // Disconnect DMM
                g_dcv_meter->DisconnectDVM(slotFromCage);
            } // slot
        } // cage
    } // gang
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Initialize(viAPins);
    VI100_DcvUtil::SafeMode(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

    return testPassed;
}
