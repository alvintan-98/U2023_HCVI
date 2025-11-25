/*************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ProgrammableRailVerifyAtLoad.cpp
//
// Purpose:
// Programmable Rail Accuracy Verify At Full Load
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ProgrammableRailVerifyAtLoad.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "DcvMeter.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/UTLPropertyManager.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;
using namespace Core;
using namespace VI100SHARKFIN;
using LTXC::VI100_SUP_LIB::ClampsI;


// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ProgrammableRailVerifyAtLoad::Execute(const utl_IPinML& iPins)
{
    struct railLoadFVStruct
    {
        int idx;
        double vRange;
        double iRange;
        double vForce;
        double iClamp;
        double bwRange;
        double posRail;
        double negRail;

        // Constructor
        railLoadFVStruct(
                int idx,
                double vRange,
                double iRange,
                double vForce,
                double iClamp,
                double bwRange,
                double posRail,
                double negRail) :
            idx(idx),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            iClamp(iClamp),
            bwRange(bwRange),
            posRail(posRail),
            negRail(negRail)
        {}
    };
    
//    std::vector<railLoadFVStruct> railLoadFVStructs = {
//        //  idx   vRange  iRange   vForce   iClamp    bwRange  posRail  negRail
//        //  ---   ------  -------  ------  ---------  -------  -------  -------
//        {    1,     5.0,  500e-3,    2.5,  233.5e-3,    160e3,    3.0,      0.0 },
//        {    2,     5.0,  500e-3,    2.5,  467.0e-3,    160e3,    3.0,      0.0 },
//        {    3,     5.0,  500e-3,    3.5,  215.0e-3,    160e3,    3.5,      0.0 },
//        {    4,     5.0,  500e-3,    3.5,  430.0e-3,    160e3,    3.5,      0.0 },
//        {    5,    25.0,  500e-3,   23.5,   49.2e-3,    160e3,   23.5,      0.0 },
//        {    6,    25.0,  500e-3,   23.5,   98.5e-3,    160e3,   23.5,      0.0 },
//        {    7,    50.0,  500e-3,   45.0,   25.0e-3,    160e3,   45.0,      0.0 },
//        {    8,    50.0,  500e-3,   45.0,   50.0e-3,    160e3,   45.0,      0.0 },
//        
//        {    9,     5.0,  500e-3,   -2.5,  233.5e-3,    160e3,    0.0,     -3.0 },
//        {   10,     5.0,  500e-3,   -2.5,  467.0e-3,    160e3,    0.0,     -3.0 },
//        {   11,     5.0,  500e-3,   -3.5,  215.0e-3,    160e3,    0.0,     -3.5 },
//        {   12,     5.0,  500e-3,   -3.5,  430.0e-3,    160e3,    0.0,     -3.5 },
//        {   13,    25.0,  500e-3,  -23.5,   49.2e-3,    160e3,    0.0,    -23.5 },
//        {   14,    25.0,  500e-3,  -23.5,   98.5e-3,    160e3,    0.0,    -23.5 },
//        {   15,    50.0,  500e-3,  -45.0,   25.0e-3,    160e3,    0.0,    -45.0 },
//        {   16,    50.0,  500e-3,  -45.0,   50.0e-3,    160e3,    0.0,    -45.0 },
//    };
    
    std::vector<railLoadFVStruct> railLoadFVStructs = {
        //  idx   vRange  iRange   vForce   iClamp    bwRange  posRail  negRail
        //  ---   ------  -------  ------  ---------  -------  -------  -------
        {    1,     5.0,  500e-3,    2.5,  233.5e-3,    160e3,    2.5,     -1.5 },
        {    2,     5.0,  500e-3,    2.5,  467.0e-3,    160e3,   2.75,    -0.25 },
        {    3,     5.0,  500e-3,    3.5,  215.0e-3,    160e3,    3.5,     -1.5 },
        {    4,     5.0,  500e-3,    3.5,  430.0e-3,    160e3,    3.5,      0.0 },
        {    5,    25.0,  500e-3,   23.5,   49.2e-3,    160e3,   23.5,     -1.5 },
        {    6,    25.0,  500e-3,   23.5,   98.5e-3,    160e3,   23.5,      0.0 },
        {    7,    50.0,  500e-3,   45.0,   25.0e-3,    160e3,   45.0,     -1.5 },
        {    8,    50.0,  500e-3,   45.0,   50.0e-3,    160e3,   45.0,      0.0 },
        
        {    9,     5.0,  500e-3,   -2.5,  233.5e-3,    160e3,    1.5,     -2.5 },
        {   10,     5.0,  500e-3,   -2.5,  467.0e-3,    160e3,   0.25,    -2.75 },
        {   11,     5.0,  500e-3,   -3.5,  215.0e-3,    160e3,    1.5,     -3.5 },
        {   12,     5.0,  500e-3,   -3.5,  430.0e-3,    160e3,    0.0,     -3.5 },
        {   13,    25.0,  500e-3,  -23.5,   49.2e-3,    160e3,    1.5,    -23.5 },
        {   14,    25.0,  500e-3,  -23.5,   98.5e-3,    160e3,    0.0,    -23.5 },
        {   15,    50.0,  500e-3,  -45.0,   25.0e-3,    160e3,    1.5,    -45.0 },
        {   16,    50.0,  500e-3,  -45.0,   50.0e-3,    160e3,    0.0,    -45.0 },
    };
    
    struct railLoadFIStruct
    {
        int idx;
        double vRange;
        double iRange;
        double iForce;
        double vClamp;
        double bwRange;
        double posRail;
        double negRail;

        // Constructor
        railLoadFIStruct(
                int idx,
                double vRange,
                double iRange,
                double iForce,
                double vClamp,
                double bwRange,
                double posRail,
                double negRail) :
            idx(idx),
            vRange(vRange),
            iRange(iRange),
            iForce(iForce),
            vClamp(vClamp),
            bwRange(bwRange),
            posRail(posRail),
            negRail(negRail)
        {}
    };
    
    std::vector<railLoadFIStruct> railLoadFIStructs = {
        //  idx   vRange  iRange    iForce   vClamp  bwRange  posRail  negRail
        //  ---   ------  -------  --------  ------  -------  -------  -------
        {    1,     5.0,  500e-3,   467e-3,      0,    160e3,    3.0,      0.0 },
        {    2,     5.0,  500e-3,   430e-3,      3,    160e3,    3.0,      0.0 },
        {    3,     5.0,  500e-3,   348e-3,    4.5,    160e3,    4.5,      0.0 },
        {    4,    10.0,  500e-3,   202e-3,     10,    160e3,   10.0,      0.0 },
        {    5,    25.0,  500e-3,    91e-3,     25,    160e3,   25.0,      0.0 },
        {    6,    50.0,  500e-3,    65e-3,     35,    160e3,   35.0,      0.0 },
        {    7,    50.0,  500e-3,    50e-3,   44.5,    160e3,   44.5,      0.0 },
        
        {    8,     5.0,  500e-3,  -467e-3,      0,    160e3,    0.0,     -3.0 },
        {    9,     5.0,  500e-3,  -430e-3,      3,    160e3,    0.0,     -3.0 },
        {   10,     5.0,  500e-3,  -348e-3,    4.5,    160e3,    0.0,     -4.5 },
        {   11,    10.0,  500e-3,  -202e-3,     10,    160e3,    0.0,    -10.0 },
        {   12,    25.0,  500e-3,   -91e-3,     25,    160e3,    0.0,    -25.0 },
        {   13,    50.0,  500e-3,   -65e-3,     35,    160e3,    0.0,    -35.0 },
        {   14,    50.0,  500e-3,   -50e-3,   44.5,    160e3,    0.0,    -44.5 },
    };
    
    struct allBankFVStruct
    {
        int idx;
        double vRange;
        double iRange;
        double vForce;
        double iClamp;
        double bwRange;
        double posRail;
        double negRail;

        // Constructor
        allBankFVStruct(
                int idx,
                double vRange,
                double iRange,
                double vForce,
                double iClamp,
                double bwRange,
                double posRail,
                double negRail) :
            idx(idx),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            iClamp(iClamp),
            bwRange(bwRange),
            posRail(posRail),
            negRail(negRail)
        {}
    };
    
    std::vector<allBankFVStruct> allBankFVStructs = {
        //  idx   vRange  iRange   vForce   iClamp    bwRange  posRail  negRail
        //  ---   ------  -------  ------  ---------  -------  -------  -------
        {    1,     5.0,  500e-3,    3.0,  467.5e-3,    160e3,    3.0,     -1.5 },
        {    2,    25.0,  500e-3,   25.0,   91.0e-3,    160e3,   25.0,     -1.5 },
        {    3,    50.0,  500e-3,   44.5,   50.0e-3,    160e3,   44.5,     -1.5 },
        {    4,     5.0,  500e-3,   -3.0,  467.5e-3,    160e3,    1.5,     -3.0 },
        {    5,    25.0,  500e-3,  -25.0,   91.0e-3,    160e3,    1.5,    -25.0 },
        {    6,    50.0,  500e-3,  -44.5,   50.0e-3,    160e3,    1.5,    -44.5 },
    };
    
    StringS dmmMiRelayName[8] = {
    "K21,K12,U8,K10_1",
    "K23,K12,U8,K10_1",
    "K25,K18,U12,K10_2",
    "K7,K18,U12,K10_2",
    "K11,K8,U16,K10_3",
    "K17,K8,U16,K10_3",
    "K37,K15,U20,K10_4",
    "K39,K15,U20,K10_4"};
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    bool testPassed = true;
    int verbose(0);
    int bank(0);
    bool beforeForce(false);
    bool afterForce(false);
    int idx(0);
    bool forceVMode(false);
    double vForce(0.0);
    double iClamp(0.0);
    bool forceIMode(false);
    double vClamp(0.0);
    double delayTime(0.0);
    bool afterFV(false);
    bool useSetRails(false);
    double posRail(0.0);
    double negRail(0.0);
    bool allBankFV(false);
    

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Bank", bank);
    DiagSupportLib::GetCharParameter("BeforeForce", beforeForce);
    DiagSupportLib::GetCharParameter("AfterForce", afterForce);
    DiagSupportLib::GetCharParameter("Idx", idx);
    DiagSupportLib::GetCharParameter("ForceVMode", forceVMode);
    DiagSupportLib::GetCharParameter("VForce", vForce);
    DiagSupportLib::GetCharParameter("IClamp", iClamp);
    DiagSupportLib::GetCharParameter("ForceIMode", forceIMode);
    DiagSupportLib::GetCharParameter("VClamp", vClamp);
    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("AfterFV", afterFV);
    DiagSupportLib::GetCharParameter("UseSetRails", useSetRails);
    DiagSupportLib::GetCharParameter("PosRail", posRail);
    DiagSupportLib::GetCharParameter("NegRail", negRail);
    DiagSupportLib::GetCharParameter("AllBankFV", allBankFV);
    
    
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    int targetSlotIdx; // Identify the slot ID of the qualifed channels

    //Initialize the VI100 and DMM
    VI.Initialize(viAPins);
    
    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 3e+6;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 0;
        sharkfinRlyDly = 0;
    }

    PinGroupFilter filtGrpBy1(viAiPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int thisCage = (*cageItr).first;//use cage # to know what thctl to control
        const utl_IPinML thisCageiPinML = ((*cageItr).second);//this contains all the pins for this cage
        PinML thisCagePinML = UTL_GetPinMLFromPgid(thisCageiPinML.GetPgid());

        Core::Resource allPinsRsrc(thisCageiPinML.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

        VI100Sharkfin sharkfinObj;
        bool enableSharkfinTrace {false};
        if (verbose >= 1)
            enableSharkfinTrace = true;
        if(allBankFV == false) {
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
        }
        
        for (SlotRsrcIter slotItr(allPinsRsrc); !slotItr.atEnd(); ++slotItr) {
            targetSlotIdx = (*slotItr).getSlotId();
            int maxBank(0);
            if(VI100ConfigSupport::getBoardTypeBySlotId(targetSlotIdx) == BoardType::VI100_16_BOARD)
                maxBank = 4;
            else if(VI100ConfigSupport::getBoardTypeBySlotId(targetSlotIdx) == BoardType::VI100_32_BOARD)
                maxBank = 8;
    
            if(allBankFV) {
                for(auto tp : allBankFVStructs) {
                    if(idx != 0 && idx != tp.idx)
                        continue;
                    
                    // Sukh: Added conenction to DUT. Need this to connect to
                    // fingerboard where channels are shorted together
                    VI100_DcvUtil::SafeMode(thisCageiPinML);
                    VI100_DcvUtil::ConnectKelvinSwitches(thisCageiPinML, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(thisCageiPinML, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    if(useSetRails) {
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint before rail", "");
                        if(posRail != 0 || negRail != 0)
                            VI.SetRailsV(thisCagePinML, posRail, negRail);
                        else
                            VI.SetRailsV(thisCagePinML, tp.posRail, tp.negRail);
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after rail", "");
                    }
                    FloatM1D measureVFV(thisCagePinML.GetNumPins());
                    FloatM1D measureIFV(thisCagePinML.GetNumPins());
                    FloatM simM = 0.0;
                    VI.SetMeasureVRange(thisCagePinML, tp.vRange);
                    double iClampVal(0.0);
                    if(iClamp != 0.0)
                        iClampVal = iClamp;
                    else
                        iClampVal = tp.iClamp;

                    if(iClampVal > tp.iRange) {
                        VI.SetClampsI(thisCagePinML, 500e-9, -500e-9);
                        VI.SetMeasureIRange(thisCagePinML, tp.iRange);
                        if(tp.idx < 4)
                            VI.SetClampsI(thisCagePinML, iClampVal, 0);
                        else
                            VI.SetClampsI(thisCagePinML, 0, -iClampVal);
                    }
                    else {
                        VI.SetMeasureIRange(thisCagePinML, tp.iRange);
                        if(tp.idx < 4)
                            VI.SetClampsI(thisCagePinML, iClampVal, 0);
                        else
                            VI.SetClampsI(thisCagePinML, 0, -iClampVal);
                    }
                    //VI.SetClampsV(thisCagePinML, VI100_DcvUtil::r5V, -VI100_DcvUtil::r5V);
                    //VI.SetClampsI(thisCagePinML, tp.iClamp, -tp.iClamp);
                    VI.SetBandwidth(thisCagePinML, tp.bwRange);
                    if(beforeForce)
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint before force voltage", " FV = 0V");
                    if(vForce != 0)
                        VI.ForceV(thisCagePinML, vForce, vForce);
                    else
                        VI.ForceV(thisCagePinML, tp.vForce, tp.vRange);
                    
                    if(afterFV)
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after fv and before gate on", "");
                    if(delayTime != 0)
                        Cosmos::MicroSecDelay::wait(delayTime);
                    
                    //VI.Connect(thisCagePinML, VI_CONNECT_PATH::VI_TO_DUT, VI_CONNECT_MODE::VI_MODE_REMOTE);
                    VI.Gate(thisCagePinML, VI_GATE_ON);
                    
                    Cosmos::MicroSecDelay::wait(100000);
                    
                    VI.MeasureVAverage(thisCagePinML, measureVFV, simM);
                    VI.MeasureIAverage(thisCagePinML, measureIFV, simM);
                    
                    double expectdValue = measureVFV[SITE_1][0];
                    double loLim = expectdValue - fabs(expectdValue) * 0.05;
                    double hiLim = expectdValue + fabs(expectdValue) * 0.05;
                    int measureDlogId = tp.idx * 10000;
                    std::stringstream measureDlogMsg;
                    measureDlogMsg.str("");
                    measureDlogMsg << "ADC MV / Force " << tp.vForce << "V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ thisCageiPinML,
                        /* FloatS1D  */ measureVFV[SITE_1],
                        /* expected  */ expectdValue,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ measureDlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
                        
                    expectdValue = measureIFV[SITE_1][0];
                    loLim = expectdValue - fabs(expectdValue) * 0.05;
                    hiLim = expectdValue + fabs(expectdValue) * 0.05;
                    measureDlogId += 10;
                    measureDlogMsg.str("");
                    measureDlogMsg << "ADC MI / Force " << tp.vForce << "V";
                    testPassed &= VI100_DcvUtil::DLog(
                        /* testID    */ measureDlogId,
                        /* utl_IPinML*/ viAiPins,
                        /* FloatS1D  */ measureIFV[SITE_1],
                        /* expected  */ expectdValue,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_AMP,
                        /* comment   */ measureDlogMsg.str().c_str(),
                        /* numDigits */ DCV::DlogDefaultPrecision,
                        /*           */ DCV::STDF_RATIO_LINEAR
                        );
                    VI.ForceV(thisCagePinML, 0);
                    VI.SetClampsI(thisCagePinML, 0.025, -0.025);
                    if(afterForce)
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after force voltage", " FV = 0V");
                    VI.Gate(thisCagePinML, VI_GATE_OFF_LOZ);
    
                    VI100_DcvUtil::SafeMode(thisCagePinML);
                    VI100_DcvUtil::ConnectKelvinSwitches(thisCageiPinML, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(thisCageiPinML, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
    
                }
            }
            else {
                for (int bankCnt = 0; bankCnt < maxBank; ++bankCnt) { //BankCnt;
                    PinML msrPins; // Only reserve the qualified channels.
                    utl_IPinML msrIPins;
                    PinML bankPins; // Slelcted channels of the bank
        
                    std::vector <int> bankRsrcIdxVec; // Combine all channels's resource ID of the bank.
                    for (int i = 0; i < VI100_DcvUtil::channelPerBank; ++i)
                        bankRsrcIdxVec.push_back((bankCnt * VI100_DcvUtil::channelPerBank + i) * NUM_RESOURCES_PER_CHANNEL);
        
                    // Filter qualified pin:
                    // Input resource(thisCageiPinML) might include differrent slot and segment. Therefore, it need specify slot ID.
                    PinGroupFilter filtGrpGanging(thisCageiPinML, bankRsrcIdxVec);
                    utl_IPinML iPinsGrpAllSlot = filtGrpGanging.PinMLGroup();
        
                    for(utl_IPinMLIter iPinItr = iPinsGrpAllSlot.Begin(); !iPinItr.End(); ++iPinItr) {
        
                        int slotIdx = (*iPinItr).GetBoardSlot();
        
                        if (slotIdx == targetSlotIdx)
                            bankPins += UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
                    }
        
                    if (bankPins.GetNumPins() == VI100_DcvUtil::channelPerBank) // Four channels of bank are all selected.
                        msrPins += bankPins;
                    else {                                                     // Some channels of bank are not selected. Skip the bank test
                        utl_IPinML bankIPins = UTL_GetInternalPinML(bankPins);
                        for (utl_IPinMLIter iPinItr = bankIPins.Begin(); !iPinItr.End(); ++iPinItr)
                            std::cout << "All channels of a bank must be selected to run this test. Skipping tests for: Slot=" << targetSlotIdx
                            << ",Chan=" << ((*iPinItr).GetBoardChannel() + 1) << std::endl;
                    }
                    msrIPins = UTL_GetInternalPinML(msrPins);
                    if(msrPins.GetNumPins() == 0)
                        continue;
                    if(bank != bankCnt+1)
                        continue;
                    
                    StringS sharkfinChRly("ChRly");
                    sharkfinObj.SharkfinGroupAdd(sharkfinChRly);
                    sharkfinObj.SharkfinGroupSet(sharkfinChRly);
                    // Add to the active group
                    //sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
                    //int relayIdx = (chan - 1) / 4;
                    sharkfinObj.SharkfinRelay(sharkfinChRly, dmmMiRelayName[bank-1], RLY_CLOSE);
                    // One sharkfin load bank w/ 8 channels
                    //int bankIdx = (chan - 1) / 8;
                    sharkfinObj.SharkfinDMM(DMM_MI, (bank-1)/2, RLY_CLOSE);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    if (verbose) {
                        sharkfinObj.SharkfinRelayRead(sharkfinChRly);
                        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    }
                    
                    VI100_DcvUtil::SafeMode(msrIPins);
                    VI100_DcvUtil::ConnectKelvinSwitches(msrIPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(msrIPins, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
                    if(forceVMode == true && forceIMode == false) {
                        for(auto tp : railLoadFVStructs) {
                            if(idx != 0 && idx != tp.idx)
                                continue;
                            if(useSetRails) {
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint before rail", "");
                                if(posRail != 0 || negRail != 0)
                                    VI.SetRailsV(msrPins, posRail, negRail);
                                else
                                    VI.SetRailsV(msrPins, tp.posRail, tp.negRail);
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after rail", "");
                            }
                            FloatM1D measureVFV(msrPins.GetNumPins());
                            FloatM1D measureIFV(msrPins.GetNumPins());
                            FloatM simM = 0.0;
                            VI.SetMeasureVRange(msrPins, tp.vRange);
                            double iClampVal(0.0);
                            if(iClamp != 0.0)
                                iClampVal = iClamp;
                            else
                                iClampVal = tp.iClamp;

                            if(iClampVal > tp.iRange) {
                                VI.SetClampsI(msrPins, 500e-9, -500e-9);
                                VI.SetMeasureIRange(msrPins, tp.iRange);
                                if(tp.idx < 8)
                                    VI.SetClampsI(msrPins, iClampVal, 0);
                                else
                                    VI.SetClampsI(msrPins, 0, -iClampVal);
                            }
                            else {
                                VI.SetMeasureIRange(msrPins, tp.iRange);
                                if(tp.idx < 8)
                                    VI.SetClampsI(msrPins, iClampVal, 0);
                                else
                                    VI.SetClampsI(msrPins, 0, -iClampVal);
                            }
                            //VI.SetClampsV(msrPins, VI100_DcvUtil::r5V, -VI100_DcvUtil::r5V);
                            //VI.SetClampsI(msrPins, tp.iClamp, -tp.iClamp);
                            VI.SetBandwidth(msrPins, tp.bwRange);
                            if(beforeForce)
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint before force voltage", " FV = 0V");
                            if(vForce != 0)
                                VI.ForceV(msrPins, vForce, vForce);
                            else
                                VI.ForceV(msrPins, tp.vForce, tp.vRange);
                            
                            if(afterFV)
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after fv and before gate on", "");
                            if(delayTime != 0)
                                Cosmos::MicroSecDelay::wait(delayTime);
                            
                            //VI.Connect(msrPins, VI_CONNECT_PATH::VI_TO_DUT, VI_CONNECT_MODE::VI_MODE_REMOTE);
                            VI.Gate(msrPins, VI_GATE_ON);
                            
                            Cosmos::MicroSecDelay::wait(100000);
                            
                            VI.MeasureVAverage(msrPins, measureVFV, simM);
                            VI.MeasureIAverage(msrPins, measureIFV, simM);
                            
                            double expectdValue = measureVFV[SITE_1][0];
                            double loLim = expectdValue - fabs(expectdValue) * 0.05;
                            double hiLim = expectdValue + fabs(expectdValue) * 0.05;
                            int measureDlogId = tp.idx * 10000;
                            std::stringstream measureDlogMsg;
                            measureDlogMsg.str("");
                            measureDlogMsg << "ADC MV / Force " << tp.vForce << "V";
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ msrIPins,
                                /* FloatS1D  */ measureVFV[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_VOLT,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                                
                            expectdValue = measureIFV[SITE_1][0];
                            loLim = expectdValue - fabs(expectdValue) * 0.05;
                            hiLim = expectdValue + fabs(expectdValue) * 0.05;
                            measureDlogId += 10;
                            measureDlogMsg.str("");
                            measureDlogMsg << "ADC MI / Force " << tp.vForce << "V";
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ msrIPins,
                                /* FloatS1D  */ measureIFV[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_AMP,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                            VI.ForceV(msrPins, 0);
                            VI.SetClampsI(msrPins, 0.025, -0.025);
                            if(afterForce)
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after force voltage", " FV = 0V");
                            VI.Gate(msrPins, VI_GATE_OFF_LOZ);
                        }
                    }
                    if(forceIMode == true && forceVMode == false) {
                        for(auto tp : railLoadFIStructs) {
                            if(idx != 0 && idx != tp.idx)
                                continue;
                            if(useSetRails) {
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint before rail", "");
                                if(posRail != 0 || negRail != 0)
                                    VI.SetRailsV(msrPins, posRail, negRail);
                                else
                                    VI.SetRailsV(msrPins, tp.posRail, tp.negRail);
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after rail", "");
                            }
                            FloatM1D measureVFI(msrPins.GetNumPins());
                            FloatM1D measureIFI(msrPins.GetNumPins());
                            FloatM simM = 0.0;
                            VI.SetClampsV(msrPins, 0, -0);
                            VI.SetMeasureVRange(msrPins, tp.vRange);
                            double vClampVal(0.0);
                            if(vClamp != 0.0)
                                vClampVal = vClamp;
                            else
                                vClampVal = tp.vClamp;

                            if(tp.iForce > 0)
                                VI.SetClampsV(msrPins, vClampVal, 0.0);
                            else
                                VI.SetClampsV(msrPins, 0.0, -vClampVal);
                            //VI.SetClampsI(msrPins, tp.iClamp, -tp.iClamp);
                            VI.SetBandwidth(msrPins, tp.bwRange);
                            if(beforeForce)
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint before force voltage", " FI = 0A");
                            VI.ForceI(msrPins, tp.iForce, tp.iRange);
                            
                            //VI.Connect(msrPins, VI_CONNECT_PATH::VI_TO_DUT, VI_CONNECT_MODE::VI_MODE_REMOTE);
                            VI.Gate(msrPins, VI_GATE_ON);
                            
                            Cosmos::MicroSecDelay::wait(100000);
                            
                            VI.MeasureVAverage(msrPins, measureVFI, simM);
                            VI.MeasureIAverage(msrPins, measureIFI, simM);
                            
                            double expectdValue = measureVFI[SITE_1][0];
                            double loLim = expectdValue - fabs(expectdValue) * 0.05;
                            double hiLim = expectdValue + fabs(expectdValue) * 0.05;
                            int measureDlogId = tp.idx * 10000;
                            std::stringstream measureDlogMsg;
                            measureDlogMsg.str("");
                            measureDlogMsg << "ADC MV / Force " << tp.iForce << "A";
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ msrIPins,
                                /* FloatS1D  */ measureVFI[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_VOLT,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                                
                            expectdValue = measureIFI[SITE_1][0];
                            loLim = expectdValue - fabs(expectdValue) * 0.05;
                            hiLim = expectdValue + fabs(expectdValue) * 0.05;
                            measureDlogId += 10;
                            measureDlogMsg.str("");
                            measureDlogMsg << "ADC MI / Force " << tp.iForce << "A";
                            testPassed &= VI100_DcvUtil::DLog(
                                /* testID    */ measureDlogId,
                                /* utl_IPinML*/ msrIPins,
                                /* FloatS1D  */ measureIFI[SITE_1],
                                /* expected  */ expectdValue,
                                /* loLim     */ loLim,
                                /* hiLim     */ hiLim,
                                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                /* units     */ DCV::DLOG_UNIT_AMP,
                                /* comment   */ measureDlogMsg.str().c_str(),
                                /* numDigits */ DCV::DlogDefaultPrecision,
                                /*           */ DCV::STDF_RATIO_LINEAR
                                );
                            VI.ForceI(msrPins, 0);
                            VI.Wait(msrPins);
                            if(afterForce)
                                DCV::GenericDlog::DLogPassMessage(0, 0, 0, "At Breakpoint after force voltage", " FI = 0A");
                            VI.Gate(msrPins, VI_GATE_OFF_HIZ);
                        }
                    }
                    VI100_DcvUtil::SafeMode(thisCagePinML);
                    VI100_DcvUtil::ConnectKelvinSwitches(thisCageiPinML, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(thisCageiPinML, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
            
                    // Reset rLoad relay (Set as open)
                    sharkfinObj.SharkfinRelaySet(RLY_OPEN);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                } // BankCnt
            }
        } // SlotRsrcIter
        sharkfinObj.SharkfinReset();
        if (thisCage == 0)
            sharkfinObj.SharkfinDutPowerDisable();
        else
            sharkfinObj.SharkfinDutPowerDisable(32);
        Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
    } // cageItr
    
    VI.Initialize(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ProgrammableRailVerifyAtLoad::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
