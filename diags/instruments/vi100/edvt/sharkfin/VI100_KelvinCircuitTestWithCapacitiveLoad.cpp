/*************************************************************************\
* (c) Copyright 2024-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_KelvinCircuitTestWithCapacitiveLoad.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_KelvinCircuitTestWithCapacitiveLoad.h"
#include "VI100_SCPI.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"
#include "genericDlog.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "../../common/VI100_DiagUtil.h"
#include "../../check/VI100_Check_TestID_Registry.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "DcvMeter.h"
#include <string.h>
#include <ctime>
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_KelvinCircuitTestWithCapacitiveLoad::Execute(const utl_IPinML& iPins)
{
    struct kelvinCircuitStruct
    {
        int idx;
        double expectedValue;
        int chABIdx;
        LOAD_TYPE cLoadType;
        string kelvinHi;
        string kelvinLow;

        // Constructor
        kelvinCircuitStruct(
                int idx,
                double expectedValue,
                int chABIdx,
                LOAD_TYPE cLoadType,
                string kelvinHi,
                string kelvinLow) :
            idx(idx),
            expectedValue(expectedValue),
            chABIdx(chABIdx),
            cLoadType(cLoadType),
            kelvinHi(kelvinHi),
            kelvinLow(kelvinLow)
        {}
    };
    
    std::vector<kelvinCircuitStruct> kelvinCircuitStructs = {
        //  idx   expectedValue  chABIdx  cLoadType              kelvinHi                        kelvinLow
        //  ---   -------------  -------  ---------    -----------------------------    --------------------------
        {    1,          0.200,       0,       C1N,         "Kelvin Hi:Connected A",       "Kelvin Low:Connected" },
        {    2,          0.392,       0,       C1N,   "Kelvin Hi:Disconnected A HF",       "Kelvin Low:Connected" },
        {    3,          0.392,       0,       C1N,   "Kelvin Hi:Disconnected A HS",       "Kelvin Low:Connected" },
        {    4,          0.392,       0,       C1N,         "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {    5,          0.585,       0,       C1N,      "Kelvin Hi:Connected A HF",    "Kelvin Low:Disconnected" },
        {    6,          0.585,       0,       C1N,      "Kelvin Hi:Connected A HS",    "Kelvin Low:Disconnected" },
        {    7,          0.392,       0,       C1N,        "Kelvin Hi:Disconnected",       "Kelvin Low:Connected" },
        {    8,          0.585,       0,       C1N,        "Kelvin Hi:Disconnected",    "Kelvin Low:Disconnected" },

        {    9,          0.200,       0,      C10N,         "Kelvin Hi:Connected A",       "Kelvin Low:Connected" },
        {   10,          0.392,       0,      C10N,   "Kelvin Hi:Disconnected A HF",       "Kelvin Low:Connected" },
        {   11,          0.392,       0,      C10N,   "Kelvin Hi:Disconnected A HS",       "Kelvin Low:Connected" },
        {   12,          0.392,       0,      C10N,         "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {   13,          0.585,       0,      C10N,      "Kelvin Hi:Connected A HF",    "Kelvin Low:Disconnected" },
        {   14,          0.585,       0,      C10N,      "Kelvin Hi:Connected A HS",    "Kelvin Low:Disconnected" },
        {   15,          0.392,       0,      C10N,        "Kelvin Hi:Disconnected",       "Kelvin Low:Connected" },
        {   16,          0.585,       0,      C10N,        "Kelvin Hi:Disconnected",    "Kelvin Low:Disconnected" },

        {   17,          0.200,       0,     C100N,         "Kelvin Hi:Connected A",       "Kelvin Low:Connected" },
        {   18,          0.392,       0,     C100N,   "Kelvin Hi:Disconnected A HF",       "Kelvin Low:Connected" },
        {   19,          0.392,       0,     C100N,   "Kelvin Hi:Disconnected A HS",       "Kelvin Low:Connected" },
        {   20,          0.392,       0,     C100N,         "Kelvin Hi:Connected A",    "Kelvin Low:Disconnected" },
        {   21,          0.585,       0,     C100N,      "Kelvin Hi:Connected A HF",    "Kelvin Low:Disconnected" },
        {   22,          0.585,       0,     C100N,      "Kelvin Hi:Connected A HS",    "Kelvin Low:Disconnected" },
        {   23,          0.392,       0,     C100N,        "Kelvin Hi:Disconnected",       "Kelvin Low:Connected" },
        {   24,          0.585,       0,     C100N,        "Kelvin Hi:Disconnected",    "Kelvin Low:Disconnected" },
    };
    
    StringS sharkfinRly[8][2] = {
        { "K21,K12,U8", "K22,K14,U10"},
        { "K23,K12,U8", "K24,K14,U10"},
        {"K25,K18,U12", "K26,K20,U14"},
        { "K7,K18,U12",  "K9,K20,U14"},
        { "K11,K8,U16", "K13,K10,U18"},
        { "K17,K8,U16", "K19,K10,U18"},
        {"K37,K15,U20", "K38,K16,U22"},
        {"K39,K15,U20", "K40,K16,U22"},
    };
    
    bool   testPassed      {true};
    // verbose-0 show log of the scope measurement
    //        -1 show log of the sharkfin
    //        -2 show log of the scope
    int    verbose         {0};
    // Default(0) to run all testpoint.
    int    selectedTpIdx   {0};
    int    measAvgSamples  {2048};
    int    startMeasSamples(2048);
    double selectBWRange(5000);
    auto   dataPath = "/tmp";

    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("MeasAvgSamples", measAvgSamples);
    DiagSupportLib::GetCharParameter("StartMeasSamples", startMeasSamples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);


    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI.SetMeasureSamples(viAPins, startMeasSamples);
    VI.SetTimeout(startMeasSamples * 2 * 5e-6 * 1.25);//slowest sampling rate and 25% headroom

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 3e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 1;
        sharkfinRlyDly    = 1;
    }

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage

        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace {false};
        if (verbose >= 1)
            enableSharkfinTrace = true;

        if (thisCage == 0) {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace);
            sharkfinObj.SharkfinDutPowerEnable();
        }
        else {
            sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, 32);
            sharkfinObj.SharkfinDutPowerEnable(32);
        }
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
        sharkfinObj.SharkfinReset();
        
        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr) {
            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;
            int sharkfinRlyIdx = (chan - 1) / 4;
            int bankIdx = (chan - 1) / 8;
            
            sharkfinObj.SharkfinRelayClearAll();
            StringS sharkfinChRly("ChRly");
            sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
            sharkfinObj.SharkfinGroupSet(sharkfinChRly);
            
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);

            double mvTolerance(0.0);
            double dummyVar(0.0);
            DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTolerance, 0.0, 0.0, 0.0);
            
            for(auto tp : kelvinCircuitStructs) {
                if (selectedTpIdx > 0 && (selectedTpIdx != tp.idx))
                    continue;

                VI100_DcvUtil::SafeMode(msriPin);
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_CLOSE);
                VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::CONNECT);
                if(tp.idx == 1) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 2) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 3) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 4) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 5) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 6) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 7) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 8) {
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 9) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 10) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 11) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 12) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 13) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 14) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 15) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 16) {
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 17) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 18) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 19) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 20) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 21) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 22) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 23) {
                    VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                else if(tp.idx == 24) {
                    sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_CLOSE);
                }
                
                sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                if(verbose > 0) {
                    sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    std::cout << std::endl;
                }

                FloatM1D vMeasAverageAdc(1);
                //FloatM1D vMeasSampleAdc(startMeasSamples, 0.0);
                FloatM   vMeasSim      (0.0);
                double iForce(0.00001);
                FloatM2D measVIData(1, 2 * startMeasSamples, 0.0);
                FloatM2D vMeasSampleAdc(1, startMeasSamples, 0.0);
                FloatM2D iMeasSampleAdc(1, startMeasSamples, 0.0);

                VI.SetBandwidth(msrPin, selectBWRange);
                VI.SetMeasureVRange(msrPin, VI100_DcvUtil::r1p25V);
                VI.SetClampsV(msrPin, 1.25, -1.25);
                VI.ForceI(msrPin, 0.0, VI100_DcvUtil::r50uA);
                VI.ClearMeasurements(msrPin);
                //VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::r1p25V, startMeasSamples, UTL_VOID, 1);
                VI.StartMeasure(msrPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::r1p25V, startMeasSamples, UTL_VOID, 1);
                VI.ForceI(msrPin, iForce, VI100_DcvUtil::r50uA);
                VI.Gate(msrPin, VI_GATE_ON);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                if(tp.idx > 16)
                    Cosmos::MicroSecDelay::wait(100000);
                VI.Wait(msrPin);
                //VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, vMeasSim);
                VI.ReadMeasureSamples(msrPin, measVIData, vMeasSim);
                VI.SetMeasureSamples(viAPins, measAvgSamples);
                VI.MeasureVAverage(msrPin, vMeasAverageAdc, vMeasSim);

                VP.Pick(measVIData[SITE_1][0], 0, 2, vMeasSampleAdc[SITE_1][0], 0, 1, startMeasSamples);
                VP.Pick(measVIData[SITE_1][0], 1, 2, iMeasSampleAdc[SITE_1][0], 0, 1, startMeasSamples);
                
                std::stringstream DlogMsg;
                int measureDlogId(tp.idx*1000);
                double loLim = tp.expectedValue - (tp.expectedValue * mvTolerance) - 0.0005;
                double hiLim = tp.expectedValue + (tp.expectedValue * mvTolerance) + 0.0005;
                
                if(VI100_DcvUtil::isSim())
                    vMeasAverageAdc[SITE_1][0] = tp.expectedValue;
                DlogMsg.str("");
                DlogMsg << "Test Item: " << tp.idx << " ADC FI = " << std::setprecision(1) << Cosmos::AmperageValue(iForce) << " " << tp.kelvinHi << "   " << tp.kelvinLow << " CLoad = " << preLoadType[tp.cLoadType];
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId + 20,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ vMeasAverageAdc[SITE_1][0],
                    /* expected */ tp.expectedValue,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                VI.ForceI(msrPin, 0, VI100_DcvUtil::r50uA);
                VI.Gate(msrPin, VI_GATE_OFF_HIZ);
                VI100_DcvUtil::SafeMode(msriPin);
                VI100_DcvUtil::ConnectKelvinSwitches(msriPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

                // Reset rLoad relay (Set as open)
                sharkfinObj.SharkfinRelay(sharkfinChRly, sharkfinRly[sharkfinRlyIdx][tp.chABIdx], RLY_OPEN);
                sharkfinObj.SharkfinLoad(tp.cLoadType, bankIdx, RLY_OPEN);
                sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                
                // Save measure data to CSV
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/KelvinCircuitTestWIthCapacitiveLoad_Slot" << slot << "_Ch" << chan << "_TP" << tp.idx << "_Voltage.csv";
                std::ofstream csvFile;
                csvFile.open(csvFullPath.str());
                csvFile << "Slot=" << slot << " Chan=" << chan << ","  << "ADC data" << std::endl;
                
                for (int index = 0; index < startMeasSamples; ++index) {
                    csvFile << "," << vMeasSampleAdc[SITE_1][0][index] << std::endl;
                }
                csvFile.close();

                csvFullPath.str("");
                csvFullPath << dataPath << "/KelvinCircuitTestWIthCapacitiveLoad_Slot" << slot << "_Ch" << chan << "_TP" << tp.idx << "_Current.csv";
                csvFile.open(csvFullPath.str());
                csvFile << "Slot=" << slot << " Chan=" << chan << ","  << "ADC data" << std::endl;
                
                for (int index = 0; index < startMeasSamples; ++index) {
                    csvFile << "," << iMeasSampleAdc[SITE_1][0][index] << std::endl;
                }
                csvFile.close();

            } // testPoint loop

            VI100_DcvUtil::SafeMode(viAPins);
            VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);

            sharkfinObj.SharkfinReset();
        } // utl_IPinMLIter

        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_KelvinCircuitTestWithCapacitiveLoad::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
