/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_NoiseCheck.cpp
//
// Purpose: This test checks the noise level on each ADC channel with calibration resistor connected using a voltage source by measuring standard deviation AC component of MV.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_Noise.h"
#include "../common/HCVI_DiagUtil.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/config/hcviCalData.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "cosmlib/numeric/EngValue.h"                                       // for GenericDlog::
#include <iomanip>
#include <math.h>

using namespace UTL;
using namespace std;
using namespace DCV;
using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCVAPI;    // for PinGroupFilter
// ---------------------------------------------------------------------------
bool HCVI_Noise::runNoiseCheck(const utl_IPinML& iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;
    utl_IPinML srciPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    
    bool testPassed(true);
    bool breakBeforeStart(false);
    bool useStartMeasure(false);
    double selectRange(0.0);
    int samples(4000);
    int delayTime(0);

    DiagSupportLib::GetCharParameter("DelayTime", delayTime);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("BreakBeforeStart", breakBeforeStart);

    FloatM2D measureVData(viAPins.GetNumPins(), samples);
    VI.Initialize(viAPins);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW20k);
    CalConnect::connectBoardGndCalRelay(viAiPins);  
    for(uint pin = 1; pin <= NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
        PinML testPins;
        utl_IPinML testiPins;
        HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
        CalConnect::connectChanHsLsRelays(testiPins, CalConnect::GND_COMM);
        VI.SetMeasureIRange(testPins, HCVI_DcvUtil::r50mA);
        VI.SetClampsI(testPins, 0.01, -0.01); //set Clamps +=10mA
#ifdef USE_FPVI_POWERBOX
        HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
        VI.SetRailsV(testPins, 25.0, -25.0, VI_RAILS_BALANCED); //set Rails +25V/-25V
#endif
        for(unsigned int vRng = 0; vRng < PHX_HCVI::MAX_MV_RANGES; ++vRng) {
            if((selectRange != 0) && (HCVI_DcvUtil::MVRanges[vRng] != selectRange))
                continue;
            double vForce(0.0);
            VI.SetMeasureSamples(testPins, samples);
            VI.SetMeasureVRange(testPins, HCVI_DcvUtil::MVRanges[vRng]);
            VI.ForceV(testPins, 0.0);
            VI.Gate(testPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(delayTime); // 10ms delay
            if (useStartMeasure) {
                VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, HCVI_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                VI.ReadMeasureSamples(testPins, measureVData, 0.0);
            }
            else {
                if (breakBeforeStart) DCV::GenericDlog::DLogPassMessage(0, 0, 999, "Before Measure", "");
                VI.MeasureVSamples(viAPins, measureVData, 0.0);
            }

            double expectedValue(vForce);
            double loLim(0);
            double hiLim(0);
            std::stringstream limitName;
            limitName << "V_RMS_" << HCVI_DcvUtil::MVRanges[vRng] << "V";
            double expectVal(0.0);
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
            
            loLim = expectedValue - (HCVI_DcvUtil::MVRanges[vRng] * 0.0003) - 0.0015;
            hiLim = expectedValue + (HCVI_DcvUtil::MVRanges[vRng] * 0.0003) + 0.0015;
            int testID = vRng * 1000;
            std::stringstream DlogMsg;
            DlogMsg << "RMS Noise Voltage on the " << HCVI_DcvUtil::MVRanges[vRng] << " Volt Range";

            int localPinIdx(0);
            for(utl_IPinMLIter pinItr = testiPins.Begin(); !pinItr.End(); ++pinItr, ++localPinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                if(HCVI_DcvUtil::isSim())
                    measureVData[SITE_1][localPinIdx] = expectedValue;
            
                FloatM rms_voltage = MATH.RMS(measureVData[SITE_1][localPinIdx]);
                testPassed &= GenericDlog::DLog(
                      /* testID   */ testID,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ rms_voltage[SITE_1],
                      /* expected */ 0.0,
                      /* loLim    */ loLim ,
                      /* hiLim    */ hiLim ,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
            }
            VI.ForceV(testPins, 0.0);
            VI.Gate(viAPins, VI_GATE_OFF_LOZ);
        }
        VI.SetRailsV(testPins, 2.5, -2.5);
    }
    VI.Initialize(viAPins);
    return testPassed; 
}

bool HCVI_Noise::runNoiseCheckVI(const utl_IPinML& iPins, bool userMode, bool engrMode)
{
    string MVRangeNames[] = { "r0p1V", "r1V", "r2p5V", "r5V", "r10V", "r25V", "r60V" };

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    bool useStartMeasure(false);
    bool testPassed = true;
    int samples = 262144;
    bool doMVRange = false;
    bool doMIRange = false;
    bool doEDVT = false;
    bool dumpData = false;
    unsigned int mvRangeNum = 0;
    unsigned int miRangeNum = 0;
    unsigned int bwRangeNum = 0;
    unsigned int fvRangeNum = 1;
    int verbose = 0;
    bool plotTimeDomain = false;
    bool plotFreqDomain = false;
    double bwSel = 0;
    double iRangeSel = 0;
    double vRangeSel = 0;
    int itemSel = -1;
    double rLoadFI(0.5);    
    double rLoadFV(0.5);    
    double rLoad(0.0);    
    bool skipHigherBWs(true);
    bool RichDebug(false);
    bool breakBeforeStart(false);
    bool shortInputChar(true);

    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("DoMVRange", doMVRange);
    DiagSupportLib::GetCharParameter("DoMIRange", doMIRange);
    DiagSupportLib::GetCharParameter("DoEDVT", doEDVT);//engineer mode
    DiagSupportLib::GetCharParameter("DumpData", dumpData);
    DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
    DiagSupportLib::GetCharParameter("PlotFreqDomain", plotFreqDomain);
    DiagSupportLib::GetCharParameter("BwSel", bwSel);
    DiagSupportLib::GetCharParameter("iRangeSel", iRangeSel);
    DiagSupportLib::GetCharParameter("vRangeSel", vRangeSel);
    DiagSupportLib::GetCharParameter("ItemSel", itemSel);
    DiagSupportLib::GetCharParameter("rLoadFI", rLoadFI);    
    DiagSupportLib::GetCharParameter("rLoadFV", rLoadFV);    
    DiagSupportLib::GetCharParameter("SkipHigherBWs", skipHigherBWs);
    DiagSupportLib::GetCharParameter("RichDebugFI", RichDebug);
    DiagSupportLib::GetCharParameter("BreakBeforeStart", breakBeforeStart);
    DiagSupportLib::GetCharParameter("ShortInputFI", shortInputChar);
    DiagSupportLib::GetCharParameter("UseStartMeasure", useStartMeasure);
    if(HCVI_DcvUtil::isSim())
        samples = 2048;
    
    struct userModeTestPoint
    {
        double mvRange;
        double fvRange;
        double iRange;
        double bwRange;

        userModeTestPoint(
            double mvRange,
            double fvRange,
            double iRange,
            double bwRange) :
            mvRange(mvRange),
            fvRange(fvRange),
            iRange(iRange),
            bwRange(bwRange) {}
    };

    //Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
    //item 0:Acquire grounded input Noise of the Measure Channels MV/MI
    //item 1:Acquire Composite Voltage Sourece and Measure Noise
    //[DEPRECATED]item 2:Measure Noise as a function of CM level, FI Mode:This will primaryily be part of EDVT only(+90%)
    //[DEPRECATED]item 3:Measure Noise as a function of CM level, FI Mode:This will primaryily be part of EDVT only(-90%)
    //[DEPRECATED]item 4:Measure Noise as a function of CM level, FV Mode:This will primaryily be part of EDVT only(+90%)
    //[DEPRECATED]item 5:Measure Noise as a function of CM level, FV Mode:This will primaryily be part of EDVT only(-90%)
    //item 6-9:BoardUser Mode.FV Mode Composite Noise testing
    //item 10-11:BoardUser Mode. FI Mode Composite Noise testing
    vector <userModeTestPoint> userModeTP = {
        // mvRnage | fvRnage | iRange | bwRnage //
        {       2.5,       10,    50e-3,   160e3 }, // item6: FIMV for GNDed, FVMV for Loopback
        {       2.5,       60,    50e-3,   160e3 }, // item7: FIMV for GNDed, FVMV for Loopback
        {        25,       10,    50e-3,   160e3 }, // item8: FIMV for GNDed, FVMV for Loopback 
        {        25,       60,    50e-3,   160e3 }, // item9: FIMV for GNDed, FVMV for Loopback
        {      0.10,      2.5,    50e-3,   160e3 }, // item10: FVMI for GNDed(shortInput), FIMI for Loopback
        {      0.10,      2.5,     5e-3,   160e3 }, // item11: FVMI for GNDed(shortInput), FIMI for Loopback
        {      0.10,      2.5,   500e-6,   160e3 }, // item12: FVMI for GNDed(shortInput), FIMI for Loopback
    };
    //Initialize the HCVI
    VI.Initialize(viAPins);
    int startItem(0);
    int endItem(0);
    if(doEDVT) {//have to put EDVT loadboard
        startItem = 0;
        endItem = 6;
    }
    else if(engrMode) {
        startItem = 0;
        endItem = 2;
    }   
    else if(userMode) {
        startItem = 6;
        endItem = 13;
    }

    for(int item = startItem; item < endItem; ++item) {
        //std::cout << "Item: " << item << std::endl;
        if ((itemSel != -1) && (itemSel != item))
            continue;
        switch (item) {
            case 1: 
            case 2:
            case 3:
            case 10:
            case 11:
            case 12:
                rLoad = rLoadFI;
                break;
            case 0:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                rLoad = rLoadFV;
                break;
            default:
                rLoad = 0;
                break;
        }
        if(item == 0) {//current ranges and BW ranges
            if(doMVRange)
                mvRangeNum = PHX_HCVI::MAX_MV_RANGES;
            else
                mvRangeNum = 1;//1.25V
            fvRangeNum = 1;
            miRangeNum = PHX_HCVI::MAX_MI_RANGES;
            bwRangeNum = 8;//FI has 8 BW ranges
        }
        else if(item == 1) {//voltage ranges
            mvRangeNum = PHX_HCVI::MAX_MV_RANGES;
            if(doMIRange)
                miRangeNum = PHX_HCVI::MAX_MI_RANGES;
            else
                miRangeNum = 1;//MI range 500nA

            fvRangeNum = 1; 
            bwRangeNum = 6;//FV has 6 BW ranges
        }
        else if(item > 5 && item < 10) {
            mvRangeNum = PHX_HCVI::MAX_MV_RANGES;
            miRangeNum = PHX_HCVI::MAX_MI_RANGES;
            bwRangeNum = 6;//FV has 6 BW ranges
        }
        else if(item > 9 && item < 13) {
            mvRangeNum = PHX_HCVI::MAX_MV_RANGES;
            miRangeNum = PHX_HCVI::MAX_MI_RANGES;
            bwRangeNum = 8;//FI has 6 BW ranges
        }


        for(unsigned int fvRng = 0; fvRng < fvRangeNum; ++fvRng) {
            for(unsigned int vRng = 0; vRng < mvRangeNum; ++vRng) {
                if ((vRangeSel != 0) && (vRangeSel != HCVI_DcvUtil::MVRanges[vRng]))
                    continue;
                if (userMode == true && userModeTP[item-startItem].mvRange != HCVI_DcvUtil::MVRanges[vRng])
                    continue;
                VI.SetRailsV(viAPins, 1.5, -1.5);//Make sure the rail is minimum.
                VI.EnableAutomaticRails(viAPins);
                //VI.SetRailsV(viAPins, 25, -25, VI_RAILS_BALANCED);//Make sure the rail is minimum.
#ifdef USE_FPVI_POWERBOX
                HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#endif

                for(unsigned int iRng = 0; iRng < miRangeNum; ++iRng) {
                    if ((iRangeSel != 0) && (iRangeSel != HCVI_DcvUtil::IRanges[iRng]))
                        continue;
                    if (userMode == true && userModeTP[item-startItem].iRange != HCVI_DcvUtil::IRanges[iRng])
                        continue;
                    for(unsigned int bw = 0; bw < bwRangeNum; ++bw) {
                        if ((bwSel != 0) && (bwSel !=  HCVI_DcvUtil::BWRanges[bw]))
                            continue;
                        if (skipHigherBWs) {
                            if ((HCVI_DcvUtil::BWRanges[bw] == 320e3) || (HCVI_DcvUtil::BWRanges[bw] == 640e3))
                                continue;
                        }
                        if (userMode == true && userModeTP[item-startItem].bwRange != HCVI_DcvUtil::BWRanges[bw])
                            continue;

                        int numLoops(2);
                        double rLoadAct(rLoad);
                        bool shortInput(false);
                        double fiNoise(0.0);
                        double fiNoiseData1(0.0);
                        double fiNoiseData2(0.0);
                        double fvNoise(0.0);
                        double fvNoiseData1(0.0);
                        double fvNoiseData2(0.0);
                        stringstream fiNoiseDlogMsg;
                        stringstream fvNoiseDlogMsg;
                        // loop 0 added to measure Grounded Input Noise
                        for (int i(0); i < numLoops; ++i) {
                            if( i == 0) {
                                if ((item >= 6) && (item <= 9 ))
                                    rLoad = 10;
                                if ((item == 1) || (item == 10) || (item == 11 ) || (item == 12 )){
                                    shortInput = shortInputChar;
                                    rLoad = 0;                
                                }
                                if (item == 1)
                                    fvRangeNum = PHX_HCVI::MAX_FV_RANGES;                
                                if (item == 0) {
                                    fvRangeNum = 1;    
                                    rLoad = 10;
                                }
                            }
                            else {
                                if (item == 1)
                                    fvRangeNum = 1;                
                                if (item == 0)
                                    fvRangeNum = PHX_HCVI::MAX_FV_RANGES;                
                            }
                            // only connect the rLoad for the first channel and leave it connected for subsequent chans
                            bool loadConnected(false);
                            int numSegsConnected(0);
                            for(int pin = 1; pin <= PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI; ++pin) {
                                PinML testPins;
                                utl_IPinML testiPins;
                                HCVI_DcvUtil::getOnePinPerSlot(viAiPins, testPins, testiPins, pin);
                                int numPins = testPins.GetNumPins();
                                if(numPins == 0)
                                    continue;
                                FloatM2D measureIData(numPins,samples, 0.0);
                                FloatM2D measureVData(numPins,samples, 0.0);
                                FloatM2D simData(numPins,samples, 0.0);
                                FloatM2D measureVIData(numPins, 2 * samples, 0.0);

                                VI.Force(testPins, VI_FORCE_V, 0.0, HCVI_DcvUtil::r2p5V, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
                                VI.SetClampsI(testPins, 10e-9);
                                if(!loadConnected || (numPins > numSegsConnected)) {
                                    if (verbose) std::cout << "rLoad: " << rLoad << std::endl;
                                    if (rLoad != 0){
                                        CalConnect::connectBoardCalResistor(testiPins, rLoad);
                                        loadConnected = true;
                                        numSegsConnected = numPins;
                                        if (verbose) std::cout << "numSegsConnected: " << numSegsConnected << std::endl;
                                    }
                                }
                                if (rLoad == 0)
                                    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                                else
                                    CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
                                if(item  == 4 || item == 5) {
                                    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS);
                                    CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LS_CAL);
                                }
                                else{
                                    if (rLoad != 0) {
                                        // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
                                        VI.SetClampsI(testPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
                                        VI.SetMeasureIRange(testPins, HCVI_DcvUtil::r5uA);
                                        CalConnect::connectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                                        CalConnect::connectChanHfLfRelays(testiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
                                    }
                                }
                                if(doMVRange || item != 0)//item 1,2,3,4,5,6-11 need to set or doMVRange is true
                                    VI.SetMeasureVRange(testPins, HCVI_DcvUtil::MVRanges[vRng]);
                                if(doMIRange || item != 1)//item 0,2,3,4,5,6-11 need to set or doMIRange is true
                                    VI.SetMeasureIRange(testPins, HCVI_DcvUtil::IRanges[iRng]);

                                std::stringstream ForceDlogMsg;                        
                                bool fvMode(true);
                                if(item == 0) {//current ranges and BW ranges
                                    if (RichDebug) {
                                        CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                                        CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                                        HCVI_DcvUtil::disconnectBoardCalResistorLs(testiPins, rLoad);;//set currently pin
                                        HCVI_DcvUtil::disconnectBoardCalResistorHs(testiPins, rLoad);//set currently pin
                                    }
                                    if (i == 0) {
                                        VI.SetClampsV(testPins, 1, -1);
                                        VI.Gate(testPins, VI_GATE_OFF_HIZ);
                                        VI.SetClampsV(testPins, 0.1, -0.1);
                                        VI.ForceI(testPins, 0.0, 500e-6);
                                        ForceDlogMsg << "ForceI 0A / ";
                                        fvMode = false;
                                    }
                                    else {
                                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                        VI.SetClampsI(testPins, 10e-9);
                                        VI.ForceV(testPins, 0.0, HCVI_DcvUtil::FVRanges[fvRng]);
                                        ForceDlogMsg << "ForceV 0V / "
                                            << std::setprecision(3) << Cosmos::VoltageValue(HCVI_DcvUtil::FVRanges[fvRng]) << "FVRange / ";
                                        fvMode = true;
                                    }
                                    if (rLoad != 0)
                                        ForceDlogMsg << "rLoad " << rLoad << "ohms / ";

                                }
                                else if(item == 1) {//voltage ranges
                                    if (i == 0) {
                                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                        VI.SetClampsI(testPins, 10e-9);
                                        VI.ForceV(testPins, 0.0, HCVI_DcvUtil::FVRanges[fvRng]);
                                        ForceDlogMsg << "ForceV 0V / "
                                            << std::setprecision(3) << Cosmos::VoltageValue(HCVI_DcvUtil::FVRanges[fvRng]) << "FVRange / ";
                                        fvMode = true;
                                    }
                                    else {
                                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                        VI.SetClampsV(testPins, 0.1, -0.1);
                                        VI.ForceI(testPins, 0.0, HCVI_DcvUtil::IRanges[iRng]);
                                        ForceDlogMsg << "ForceI 0A / ";
                                        fvMode = false;
                                    }
                                    if (rLoad != 0)
                                        ForceDlogMsg << "rLoad " << rLoad << "ohms / ";
                                }
                                else if(item > 5 && item < 10) {//UserMode FVMI
                                    if (i == 0) {
                                        VI.SetClampsV(testPins, 0.1, -0.1);
                                        VI.Gate(testPins, VI_GATE_OFF_HIZ);
                                        VI.ForceI(testPins, 0.0, 500e-6);
                                        ForceDlogMsg << "ForceI 0A / ";
                                        fvMode = false;
                                    }
                                    else {
                                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                        VI.SetClampsI(testPins, 10e-9);
                                        VI.ForceV(testPins, 0.0, userModeTP[item-startItem].fvRange);
                                        ForceDlogMsg << "ForceV 0V / "
                                            << std::setprecision(3) << Cosmos::VoltageValue(userModeTP[item-startItem].fvRange) << "FVRange / ";
                                        fvMode = true;
                                    }
                                    if (rLoad != 0)
                                        ForceDlogMsg << "rLoad " << rLoad << "ohms / ";
                                }
                                else if(item > 9 && item < 13) {//UserMode FIMV

                                    if (i == 0) {
                                        VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                        VI.SetClampsI(testPins, 10e-9);
                                        VI.ForceV(testPins, 0.0, userModeTP[item-startItem].fvRange);
                                        ForceDlogMsg << "ForceV 0V / "
                                            << std::setprecision(3) << Cosmos::VoltageValue(userModeTP[item-startItem].fvRange) << "FVRange / ";
                                        fvMode = true;
                                    }
                                    else {
                                        VI.Gate(testPins, VI_GATE_OFF_HIZ);
                                        VI.SetClampsV(testPins, 0.1, -0.1);
                                        VI.ForceI(testPins, 0.0, HCVI_DcvUtil::IRanges[iRng]);
                                        ForceDlogMsg << "ForceI 0A / ";
                                        fvMode = false;
                                    }
                                    if (rLoad != 0)
                                        ForceDlogMsg << "rLoad " << rLoad << "ohms / ";
                                }

                                VI.SetBandwidth(testPins, HCVI_DcvUtil::BWRanges[bw]);
                                double waitTime = 12 * (1 / (2 * M_PI * HCVI_DcvUtil::BWRanges[bw]));
                                TIME.Wait(waitTime);
                                VI.ClearMeasurements(testPins);
                                VI.SetSamplesAverageCount(testPins, 1);                        
                                VI.SetMeasureVRange(testPins, HCVI_DcvUtil::MVRanges[vRng]);
                                VI.SetMeasureSamples(testPins, samples);
                                VI.Gate(testPins, VI_GATE_ON);
                                VI.Wait(testPins);
                                Cosmos::MicroSecDelay::wait(3000);//3ms delay
                                if (useStartMeasure) {
                                    VI.StartMeasure(testPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, HCVI_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                                    VI.ReadMeasureSamples(testPins, measureVIData, simData);
                                }
                                else {
                                    if (breakBeforeStart) DCV::GenericDlog::DLogPassMessage(0, 0, 999, "Before Measure", "");                          
                                    VI.MeasureVSamples(testPins, measureVData, simData);
                                    VI.MeasureISamples(testPins, measureIData, simData);
                                }

                                int localPinIdx(0);
                                // Proecess and dlog 1 chan at a time
                                for(utl_IPinMLIter pinItr = testiPins.Begin(); !pinItr.End(); ++pinItr, ++localPinIdx) {
                                    int slot = (*pinItr).GetBoardSlot();
                                    int chan = (*pinItr).GetBoardChannel(); 

                                    if (useStartMeasure) {
                                        VP.Pick(measureVIData[SITE_1][localPinIdx], 0, 2, measureVData[SITE_1][localPinIdx], 0, 1, samples);
                                        VP.Pick(measureVIData[SITE_1][localPinIdx], 1, 2, measureIData[SITE_1][localPinIdx], 0, 1, samples);
                                    }

                                    if (dumpData) {
                                        if (i == 0) {
                                            if (shortInput) {
                                                std::stringstream dataPath;
                                                dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                                                    << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << "_" 
                                                    << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << "BW_VData_ShortedAmmeter.csv"; 
                                                HCVI_DcvUtil::dumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
                                                dataPath.str("");
                                                dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                                                    << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << "_" 
                                                    << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << "BW_IData_ShortedAmmeter.csv";
                                                HCVI_DcvUtil::dumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
                                            }
                                            else {
                                                std::stringstream dataPath;
                                                dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                                                    << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << "_" 
                                                    << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << "BW_VData_GroundedInput.csv"; 
                                                HCVI_DcvUtil::dumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
                                                dataPath.str("");
                                                dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                                                    << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << "_" 
                                                    << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << "BW_IData_GroundedInput.csv";
                                                HCVI_DcvUtil::dumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
                                            }
                                        }
                                        else {
                                            std::stringstream dataPath;
                                            dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                                                << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << "_" 
                                                << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << "BW_VData.csv"; 
                                            HCVI_DcvUtil::dumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
                                            dataPath.str("");
                                            dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                                                    << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << "_" 
                                                    << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << "BW_IData.csv";
                                            HCVI_DcvUtil::dumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
                                        }
                                    }

                                    stringstream limitName;
                                    double loLim  = 0.0;
                                    double hiLim  = 0.0;
                                    double expectVal = 0.0;

                                    std::stringstream DlogMsg;
                                    int measureDlogId(vRng * 1000000 + 1000000 + iRng * 100000 + 100000 + bw * 10000 + 10000 + item * 1000 + 1000);


                                    if (verbose) {
                                        limitName << "V_RMS";
                                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                                        //RMS
                                        FloatM vRMS = MATH.RMS(measureVData[SITE_1][localPinIdx]);
                                        FloatM iRMS = MATH.RMS(measureIData[SITE_1][localPinIdx]);
                                        DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(HCVI_DcvUtil::MVRanges[vRng]) << " Range / " 
                                            << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << " Range / BW " 
                                            << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << " Voltage RMS";
                                        measureDlogId += 10;
                                        testPassed &= GenericDlog::DLog(
                                            /* testID   */ measureDlogId,
                                            /* slot     */ slot,
                                            /* chan     */ chan,
                                            /* value    */ vRMS[SITE_1],
                                            /* expected */ 0.0,
                                            /* loLim    */ loLim,
                                            /* hiLim    */ hiLim,
                                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                            /* units    */ DCV::DLOG_UNIT_VOLT,
                                            /* comment  */ DlogMsg.str().c_str(),
                                            /* numDigits*/ DCV::DlogDefaultPrecision,
                                            /*          */ DCV::STDF_RATIO_LINEAR);
                                        limitName.str("");
                                        limitName << "I_RMS";
                                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                                        DlogMsg.str("");
                                        DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(HCVI_DcvUtil::MVRanges[vRng]) << " Range / " 
                                            << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << " Range / BW " 
                                            << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << " Current RMS";
                                        measureDlogId += 10;
                                        testPassed &= GenericDlog::DLog(
                                            /* testID   */ measureDlogId,
                                            /* slot     */ slot,
                                            /* chan     */ chan,
                                            /* value    */ iRMS[SITE_1],
                                            /* expected */ 0.0,
                                            /* loLim    */ loLim,
                                            /* hiLim    */ hiLim,
                                            /* scaling  */ DCV::DLOG_SCALE_MICRO,
                                            /* units    */ DCV::DLOG_UNIT_AMP,
                                            /* comment  */ DlogMsg.str().c_str(),
                                            /* numDigits*/ DCV::DlogDefaultPrecision,
                                            /*          */ DCV::STDF_RATIO_LINEAR);
                                    }
                                    // Standard Deviation
                                    // Remove the DC
                                    measureVData[SITE_1][localPinIdx] = measureVData[SITE_1][localPinIdx] - MATH.Average(measureVData[SITE_1][localPinIdx]);
                                    measureIData[SITE_1][localPinIdx] = measureIData[SITE_1][localPinIdx] - MATH.Average(measureIData[SITE_1][localPinIdx]);

                                    FloatM vStdDev = MATH.Sigma(measureVData[SITE_1][localPinIdx]);
                                    FloatM iStdDev = MATH.Sigma(measureIData[SITE_1][localPinIdx]);
                                    limitName.str("");
                                    if (item == 1)
                                        limitName << "FV_";
                                    if (item > 5 && item < 13) {
                                        limitName << "V_StdDev_MVRng_" << HCVI_DcvUtil::MVRanges[vRng]
                                            << "V_FVRng_" << userModeTP[item-startItem].fvRange
                                            << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng])
                                            << "_" << i;
                                    }
                                    else {
                                        limitName << "V_StdDev_" << HCVI_DcvUtil::MVRanges[vRng] << "V";
                                    }
                                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                                    DlogMsg.str("");
                                    DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(HCVI_DcvUtil::MVRanges[vRng]) << "MVRange / ";
                                    if ((item > 5 && item < 10) && (i == 0))
                                        DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(500e-6) << " Range / ";
                                    else
                                        DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << " Range / ";
                                    DlogMsg << "BW " << std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << " Voltage StdDev";
                                    fvNoiseDlogMsg.str("");
                                    fvNoiseDlogMsg << DlogMsg.str();
                                    fvNoiseDlogMsg << " / FV Noise";

                                    measureDlogId += 10;
                                    if (i == 0) {
                                        if (shortInput)
                                            DlogMsg << " Shorted Ammeter Noise";
                                        else
                                            DlogMsg << " Grounded Noise";
                                        measureDlogId += 1;
                                    }
                                    if((i != 0) || ((i == 0) && !fvMode)) {
                                        if(i == 0) {
                                            fvNoiseData1 = vStdDev[SITE_1];
                                            DlogMsg << " / MV Noise";
                                        }
                                        else
                                            fvNoiseData2 = vStdDev[SITE_1];
                                        testPassed &= GenericDlog::DLog(
                                            /* testID   */ measureDlogId,
                                            /* slot     */ slot,
                                            /* chan     */ chan,
                                            /* value    */ vStdDev[SITE_1],
                                            /* expected */ expectVal,
                                            /* loLim    */ loLim,
                                            /* hiLim    */ hiLim,
                                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                            /* units    */ DCV::DLOG_UNIT_VOLT,
                                            /* comment  */ DlogMsg.str().c_str(),
                                            /* numDigits*/ DCV::DlogDefaultPrecision,
                                            /*          */ DCV::STDF_RATIO_LINEAR);
                                    }
                                    limitName.str("");
                                    if (item == 1)
                                        limitName << "FV_";
                                    if (item > 5 && item < 13) {
                                        limitName << "I_StdDev_MVRng_" << HCVI_DcvUtil::MVRanges[vRng]
                                            << "V_FVRng_" << userModeTP[item-startItem].fvRange
                                            << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng])
                                            << "_" << i;
                                    }
                                    else {
                                        limitName << "I_StdDev_" << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]);
                                    }
                                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                                    DlogMsg.str("");
                                    DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(HCVI_DcvUtil::MVRanges[vRng]) << "MVRange / ";
                                    if ((item > 5 && item < 10) && (i == 0))
                                        DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(500e-6) << " Range / ";
                                    else
                                        DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng]) << " Range / ";
                                    DlogMsg  << "BW "<< std::setprecision(1) << Cosmos::FrequencyValue(HCVI_DcvUtil::BWRanges[bw]) << " Current StdDev";
                                    fiNoiseDlogMsg.str("");                    
                                    fiNoiseDlogMsg << DlogMsg.str();
                                    fiNoiseDlogMsg << " / FI Noise";
                                    measureDlogId += 10;
                                    if (i == 0) {
                                        if (shortInput)
                                            DlogMsg << " Shorted Ammeter Noise";
                                        else
                                            DlogMsg << " Grounded Noise";
                                        measureDlogId += 1;
                                    }
                                    if((i != 0) || ((i == 0) && fvMode)) {
                                        if(i == 0) {
                                            fiNoiseData1 = iStdDev[SITE_1];
                                            DlogMsg << " / MI Noise";
                                        }
                                        else {
                                            fiNoiseData2 = iStdDev[SITE_1];
                                        }
                                        testPassed &= GenericDlog::DLog(
                                            /* testID   */ measureDlogId,
                                            /* slot     */ slot,
                                            /* chan     */ chan,
                                            /* value    */ iStdDev[SITE_1],
                                            /* expected */ expectVal,
                                            /* loLim    */ loLim,
                                            /* hiLim    */ hiLim,
                                            /* scaling  */ DCV::DLOG_SCALE_MICRO,
                                            /* units    */ DCV::DLOG_UNIT_AMP,
                                            /* comment  */ DlogMsg.str().c_str(),
                                            /* numDigits*/ DCV::DlogDefaultPrecision,
                                            /*          */ DCV::STDF_RATIO_LINEAR);
                                    }

                                    if(i != 0 && fvMode) {
                                        limitName.str("");
                                        limitName << "V_StdDev_MVRng_" << HCVI_DcvUtil::MVRanges[vRng]
                                            << "V_FVRng_" << userModeTP[item-startItem].fvRange
                                            << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng])
                                            << "_FV";
                                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                                        //fvNoiseDlogMsg << " / FV Noise";
                                        fvNoise = MATH.Sqrt(fvNoiseData1 * fvNoiseData1 + fvNoiseData2 * fvNoiseData2);
                                        measureDlogId = measureDlogId - 10 + 2;
                                        testPassed &= GenericDlog::DLog(
                                            /* testID   */ measureDlogId,
                                            /* slot     */ slot,
                                            /* chan     */ chan,
                                            /* value    */ fvNoise,
                                            /* expected */ expectVal,
                                            /* loLim    */ loLim,
                                            /* hiLim    */ hiLim,
                                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                                            /* units    */ DCV::DLOG_UNIT_VOLT,
                                            /* comment  */ fvNoiseDlogMsg.str().c_str(),
                                            /* numDigits*/ DCV::DlogDefaultPrecision,
                                            /*          */ DCV::STDF_RATIO_LINEAR);
                                    }

                                    if((i != 0) && !fvMode) {
                                        limitName.str("");
                                        limitName << "I_StdDev_MVRng_" << HCVI_DcvUtil::MVRanges[vRng]
                                            << "V_FVRng_" << userModeTP[item-startItem].fvRange
                                            << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(HCVI_DcvUtil::IRanges[iRng])
                                            << "_FI";
                                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                                        //fiNoiseDlogMsg << " / FI Noise";
                                        fiNoise = MATH.Sqrt(fiNoiseData1 * fiNoiseData1 + fiNoiseData2 * fiNoiseData2);
                                        measureDlogId += 3;
                                        testPassed &= GenericDlog::DLog(
                                            /* testID   */ measureDlogId,
                                            /* slot     */ slot,
                                            /* chan     */ chan,
                                            /* value    */ fiNoise,
                                            /* expected */ expectVal,
                                            /* loLim    */ loLim,
                                            /* hiLim    */ hiLim,
                                            /* scaling  */ DCV::DLOG_SCALE_MICRO,
                                            /* units    */ DCV::DLOG_UNIT_AMP,
                                            /* comment  */ fiNoiseDlogMsg.str().c_str(),
                                            /* numDigits*/ DCV::DlogDefaultPrecision,
                                            /*          */ DCV::STDF_RATIO_LINEAR);
                                    }
                                   
                                } // pin iter

                                if (fvMode)
                                    VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                else
                                    VI.Gate(testPins, VI_GATE_OFF_HIZ);
                                // TODO: Is this needed?
                                TIME.Wait(waitTime);
                                // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
                                VI.SetClampsI(testPins, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
                                VI.SetMeasureIRange(testPins, HCVI_DcvUtil::r5uA);
                                CalConnect::connectChanHsLsRelays(testiPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
                                CalConnect::disconnectChanHsLsRelays(testiPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
                                CalConnect::disconnectChanHfLfRelays(testiPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
                                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                                VI.SetBandwidth(testPins, HCVI_DcvUtil::BW5k);
                            } // pin loop
                            CalConnect::disconnectBoardCalResistor(viAiPins, rLoad);
                            HCVI_DcvUtil::disconnectAllRelays(viAiPins, false);
                            rLoad =  rLoadAct;
                            shortInput = false;
                        } // i loop
                    } // bw
                } // irange
            } //vrange
        } //fvrange
        //In order to avoid bandwidth errors when we change Force type. We need to set the bandwidth to the default value.
        VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    } // item sel

    return testPassed; 
}

LTXC::DCVAPI::DiagStatus HCVI_Noise::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    bool engNoiseChk(false);
    bool noiseCheck(false);
    bool noiseCheckVI(false);
    bool userMode = false;
    bool engrMode = false;

    DiagSupportLib::GetTaskParameter("EngNoiseChk", engNoiseChk, false);
    DiagSupportLib::GetCharParameter("NoiseCheck", noiseCheck);
    DiagSupportLib::GetCharParameter("NoiseCheckVI", noiseCheckVI);
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);

    if (engNoiseChk) {
        std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
        if (taskName.compare("Engr Noise Chk") == 0) {
            GenericDlog::DLogTestTitle("Engr Noise Chk");
            userMode = false;
            engrMode = true;
        }
        testPassed &= runNoiseCheckVI(iPins, userMode, engrMode);
    }
    else {
        DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
        if (noiseCheck) {
            DCV::GenericDlog::DLogSubtitle("Noise Chk");
            testPassed &= runNoiseCheck(iPins);
        }
        if (noiseCheckVI) {
            DCV::GenericDlog::DLogSubtitle("Noise Chk VI");
            userMode = true;
            engrMode = false;
            testPassed &= runNoiseCheckVI(iPins, userMode, engrMode);
        }
    }
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
void HCVI_Noise::TaskCleanup(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    VI.SetBandwidth(viAPins, HCVI_DcvUtil::BW5k);
    VI.Initialize(viAPins);
}
// ---------------------------------------------------------------------------
