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
// Module: VI100_ForceVoltageShortCircuitClampTest.cpp
//
// Purpose:
// 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_ForceVoltageShortCircuitClampTest.h"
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
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
#include "DcvMeter.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include <string.h>
#include <ctime>
#include "dev/PinGroupFilter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace std;
using namespace LTXC::VI100_SUP_LIB;
using namespace Core;
using namespace LTXC::PHX_VI100::SEG1::VIC;
//=============================================================================

//=============================================================================
LTXC::DCVAPI::DiagStatus VI100_ForceVoltageShortCircuitClampTest::Execute(const utl_IPinML& iPins)
{
    struct vForceStruct
    {
        double bandwidth;
        double vRange;
        double iRange;
        double vForce;
        double iClamp;
        string testItemId;
        StringS relayName;
        string vForceStr;
        string bandwidthStr;

        // Constructor
        vForceStruct(
                double bandwidth,
                double vRange,
                double iRange,
                double vForce,
                double iClamp,
                string testItemId,
                StringS relayName,
                string vForceStr,
                string bandwidthStr) :
            bandwidth(bandwidth),
            vRange(vRange),
            iRange(iRange),
            vForce(vForce),
            iClamp(iClamp),
            testItemId(testItemId),
            relayName(relayName),
            vForceStr(vForceStr),
            bandwidthStr(bandwidthStr)
        {}
    };
    
    std::vector<vForceStruct> tp = {
        // bandwidth  vRange  iRange   vForce  iClamp   testItemId  relayName  vForceStr  bandwidthStr
        // ---------  ------  -------  ------  -------  ----------  ---------  ---------  ------------
        {     160e3,   10.0,  500e-3,    3.0,  500e-3,       "01",     "K12",     "P3V",      "160kHz" },
        {     160e3,   10.0,  500e-3,   -3.0,  500e-3,       "02",     "K11",     "N3V",      "160kHz" },
        {     160e3,   10.0,   50e-3,    3.0,   50e-3,       "03",     "K12",     "P3V",      "160kHz" },
        {     160e3,   10.0,   50e-3,   -3.0,   50e-3,       "04",     "K11",     "N3V",      "160kHz" },
        {     160e3,  100.0,    5e-3,  100.0,    5e-3,       "05",     "K12",   "P100V",      "160kHz" },
        {     160e3,   50.0,    5e-3,  -45.0,    5e-3,       "06",     "K11",    "N45V",      "160kHz" },
        {     160e3,  100.0,  500e-6,  100.0,  500e-6,       "07",     "K12",   "P100V",      "160kHz" },
        {     160e3,   50.0,  500e-6,  -45.0,  500e-6,       "08",     "K11",    "N45V",      "160kHz" },
        {     160e3,   50.0,   50e-6,   45.0,   50e-6,       "09",     "K12",    "P45V",      "160kHz" },
        {     160e3,   50.0,   50e-6,  -45.0,   50e-6,       "10",     "K11",    "N45V",      "160kHz" },
        {     160e3,  100.0,    5e-6,  100.0,    5e-6,       "11",     "K12",   "P100V",      "160kHz" },
        {     160e3,   50.0,    5e-6,  -45.0,    5e-6,       "12",     "K11",    "N45V",      "160kHz" },
        {     160e3,  100.0,  500e-9,  100.0,  500e-9,       "13",     "K12",   "P100V",      "160kHz" },
        {     160e3,   50.0,  500e-9,  -45.0,  500e-9,       "14",     "K11",    "P45V",      "160kHz" },
    };
    
    // Temperature sensor. Read by XADC_CSR.
    const double PA164_LSB_VALUE     = XADC_READ_VAL_LSB_arr[0];

    bool testPassed = true;
    int  measSamples(262144);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose       (0);
    bool plotAdcEnable   = false;
    bool plotNoPersist   = true; // Close the figure right after the display
    int  selectedTpIdx (0); // Default(0) to run all testpoint.
    auto   dataPath = "/tmp";
    double uiBandWidth (0.0);
    double uiForceV (0.0);
    double uiVRange (0.0);
    double uiIRange (0.0);
    double uiIClamp (0.0);
    double uiAdcPlotSamples (0.0);
    double uiAdcPlotStart   (0.0);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("MeasSamples", measSamples);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("PlotAdcEnable",   plotAdcEnable);
    DiagSupportLib::GetCharParameter("PlotNoPersist",   plotNoPersist);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("BandWidth",    uiBandWidth);
    DiagSupportLib::GetCharParameter("ForceVal",     uiForceV);
    DiagSupportLib::GetCharParameter("VRange",       uiVRange);
    DiagSupportLib::GetCharParameter("IRange",       uiIRange);
    DiagSupportLib::GetCharParameter("IClamp",       uiIClamp);
    DiagSupportLib::GetCharParameter("AdcPlotSamples",    uiAdcPlotSamples);
    DiagSupportLib::GetCharParameter("AdcPlotStart",      uiAdcPlotStart);

    double miTolerance(0.0);
    double dummyVar(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTolerance, 0.0, 0.0, 0.0);

    string vi100Serialnum("");

    // Get time stamp for CSV file name information
    time_t now  = time(0);
    tm *tmLocal = localtime(&now);
    // Time info format "MonDayHourMin". ex: 08271215
    char str[16];
    strftime(str, 16, "%m%d%H%M", tmLocal);
    string timeInfo(str);

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    g_dcv_meter->meter_reset();
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);

    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI.SetMeasureSamples(viAPins, measSamples);

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 500e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 1e+3;
        sharkfinRlyDly    = 1e+3;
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

        // Container size
        constexpr int ADC_SAMPLES    = 262144;
        const     int numOfPins      = viAPins.GetNumPins();
        const     int tpSize         = tp.size();
        const     int adcSamplesPlot = uiAdcPlotSamples;
        int           adcPlotStart   = uiAdcPlotStart;
        const     int scopeSamples   = 1000;

        // dim2="numOfPins+1", index-0 for x axis
        FloatS3D voltagePlotAdc   (tpSize, numOfPins*2+1, adcSamplesPlot);

        PinGroupFilter filtGrpBy1(thisCageiPinML, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        for(SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!=slotPinGrpBy1Map.end(); slotItr++) {
                utl_IPinML thisSlotiPinML = ((*slotItr).second);//contains all the pins for this slot

            int pinIdx {0};
            for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                //string vi100Serialnum("");
                vi100Serialnum = "";
                if (instr) {
                    if (verbose)
                        std::cout << "VI100 Info: " << (*instr) << std::endl;
            
                    Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
                    Core::InstrumentId const &digId(digInfo.getId());
                    vi100Serialnum = digId.serialNum();
                }

                // VI100: Close HF_A, HS_A, and LS relays on VI100 channel card (Kelvin Remote)
                VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);

                // Sharkfin: Close HS, HF, and DMM (Voltmeter) relays to have the Kelvin connection on an open load
                sharkfinObj.SharkfinRelayClearAll();
                StringS VI100Chs("VI100_Chan");
                sharkfinObj.SharkfinGroupAdd(VI100Chs);
                sharkfinObj.SharkfinGroupSet(VI100Chs);
                sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);

                // bankIdx: start from 0
                int bankIdx(0);
                bankIdx = (chan - 1) / VI100_DcvUtil::channelPerBank / 2;
                sharkfinObj.SharkfinDMM(DMM_MI, bankIdx, RLY_CLOSE);

                // Set up the channel according to line 1.1 in the table below (Mode, BW, V Rng, I Rng, Clamp)
                for(int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {
                    if(tp[tpIndex].iRange >= 500e-3)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else if (tp[tpIndex].iRange >= 50e-3)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_100_MILLI_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else if (tp[tpIndex].iRange >= 5e-3)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_10_MILLI_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else if (tp[tpIndex].iRange >= 500e-6)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_MILLI_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else if (tp[tpIndex].iRange >= 50e-6)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_100_MICRO_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else if (tp[tpIndex].iRange >= 5e-6)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_10_MICRO_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else if (tp[tpIndex].iRange >= 500e-9)
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_MICRO_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    else
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_I, DcvMeter::DCVM_SLOW_RATE, 1E-4);
                    
                    // Run the selected test point. selectedTpIdx start from 1.
                    if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                        continue;
                    std::stringstream shortRelay;
                    shortRelay << tp[tpIndex].relayName << "_" << (bankIdx+1);
                    sharkfinObj.SharkfinRelay(VI100Chs, shortRelay.str().c_str(), RLY_CLOSE);
                    sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    
                    if (verbose) {
                        sharkfinObj.SharkfinRelayRead(VI100Chs);
                        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    }
                    
                    // If the user setup value is not equal to 0, use the value.
                    double bwRng  = (uiBandWidth == 0) ? tp[tpIndex].bandwidth : uiBandWidth;
                    double forceV = (uiForceV == 0)    ? tp[tpIndex].vForce : uiForceV;
                    double vRng   = (uiVRange == 0)    ? tp[tpIndex].vRange : uiVRange;
                    double iClamp = (uiIClamp == 0)    ? tp[tpIndex].iClamp : uiIClamp;

                    double maxClampI(iClamp);
                    double minClampI(-iClamp);
                    double iRng(tp[tpIndex].iRange);
                    
                    if(uiIRange != 0 && iRng != uiIRange)
                        continue;

                    // Set F Val according to line 1.1
                    VI.SetBandwidth(msrPin, bwRng);
                    // Use single API to trigger scope right before ForceV
                    VI.SetMeasureVRange(msrPin, vRng);
                    VI.Force(msrPin, VI_FORCE_V, 0.0, vRng, iRng, maxClampI, minClampI, UTL_VOID);

                    // Measure ADC sample data
                    FloatM1D vMeasSampleAdc(ADC_SAMPLES, 0.0);
                    FloatM   vMeasSim      (0.0);
                    FloatM1D iMeasSampleAdc(ADC_SAMPLES, 0.0);
                    FloatM   iMeasSim      (0.0);
                    FloatM2D viMeasSampleAdc(numOfPins, 2 * ADC_SAMPLES, 0.0);
                    VI.ClearMeasurements(msrPin);
                    VI.ForceV(msrPin, forceV, vRng);
                    VI.Gate(msrPin, VI_GATE_ON);
                    VI.Wait(msrPin);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(10000);//10ms delay
#endif
                    int segCnt(0);
                    int addressCnt(0);
                    double lsbValue(0.0);
                    double offsetValue(0.0);
                    const int ADDRESS_PTR[] = { 0 ,  1,  2,  3,  4,  5,  6,  7, 8, 9, 10, 11, 12, 13, 14, 15 };// PA164 Ch1-16
                    int PA164_BEGIN_CHANNEL(0);
                    int  testId(0);
                    bool testPassed(true);
                    double expValue(0.0), loLim(0.0), hiLim(0.0);
                    std::stringstream dLogMsg;
                    dLogMsg.str("");
                    // Iterate through each segment
                    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr, ++segCnt) {
                        int slot = (*segItr).getSlotId();
                        const Resource &rsrc(*segItr);
                        int channel = rsrc.getFirstResourceItem().getInstrRelativeId()/2+1;
                        PA164_BEGIN_CHANNEL     = (chan - 1) % MAX_CHANNELS_PER_SEGMENT;
                        
                        if(chan != channel)
                            continue;

                        Core::Register &reg(hwc.getRegister());
                        reg.setResource(*segItr);
                        reg.write(XADC_CSR, XADC_CSR_STIME_WE || (3 << XADC_CSR_STIME_OFFSET));

                        for (const auto &addressPtr : ADDRESS_PTR) {
                            if (addressPtr == PA164_BEGIN_CHANNEL) {
                                // Write 0 to XADC_READ_P to set the address pointer to the first memory location
                                reg.write(XADC_READ_P, PA164_BEGIN_CHANNEL);
                                DiagSupportLib::GetTaskLimits("PA164Temperature", expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                                addressCnt  = chan - 1;
                                lsbValue    = PA164_LSB_VALUE;
                                offsetValue = VI100_DcvUtil::PA164_OFFSET_VALUE;
                                testId      = 500;
                                dLogMsg.str("");
                                dLogMsg << "PA164 Temperature / Before short-circuit";

                                // Read back temperatures of each channel PA164, each Bank Force Dac temperature,
                                // and the VIC Fpga temperature and datalog each value
                                //   a. Need to multiply by the appropriate LSB and offset
                                Cosmos::MicroSecDelay::wait(5000); // 5ms delay                
                                double valXdacRead(-1);
                                valXdacRead = (reg.read(XADC_READ) & 0x0FFF); //TODO
                                if (verbose)
                                  std::cout << "XADC_READ: " << valXdacRead << std::endl;
                                valXdacRead = valXdacRead * lsbValue + offsetValue; 
                                
                                if (VI100_DcvUtil::isSim())
                                    valXdacRead = expValue;
                                
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ testId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ valXdacRead,
                                    /* expected */ expValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                                    /* comment  */ dLogMsg.str().c_str());
                                
                                ++addressCnt;
                            }
                        } // ADDRESS_PTR
                    } // SegmentRsrcIter
                    VI.StartMeasure(msrPin, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, vRng, ADC_SAMPLES, UTL_VOID, 1);
                    StringS currentRelayOn[4] = {
                    "1,1",
                    "2,1",
                    "3,1",
                    "4,1"};
                    if(tp[tpIndex].vForce > 0)
                        sharkfinObj.SharkfinPCurrent(currentRelayOn[(chan-1)/8]);
                    else
                        sharkfinObj.SharkfinNCurrent(currentRelayOn[(chan-1)/8]);
                    
                    if (verbose) {
                        sharkfinObj.SharkfinRelayRead(VI100Chs);
                        Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    }
                    Cosmos::MicroSecDelay::wait(500000); // 500ms delay
                    VI.ReadMeasureSamples(msrPin, viMeasSampleAdc, iMeasSim);
                    double meterMeasure(0.0);
                    g_dcv_meter->make_meter_measurement(meterMeasure);
                    FloatM1D measCurrent;
                    FloatM simM = forceV;
                    VI.MeasureIAverage(msrPin, measCurrent, simM);

                    std::stringstream DlogMsg;
                    int measureIDlogId(tpIndex*1000);
                    double expectVal(0.0);
                    
                    if(forceV > 0) {
                        expectVal = maxClampI;
                        loLim = maxClampI - (fabs(maxClampI) * miTolerance);
                        hiLim = maxClampI + (fabs(maxClampI) * miTolerance);
                    }
                    else {
                        expectVal = minClampI;
                        loLim = minClampI - (fabs(minClampI) * miTolerance);
                        hiLim = minClampI + (fabs(minClampI) * miTolerance);
                    }
                    if(VI100_DcvUtil::isSim())
                        measCurrent[SITE_1][0] = expectVal;

                    DlogMsg.str("");
                    DlogMsg << "FV: " << std::setprecision(2) << Cosmos::VoltageValue(forceV)
                    << " IRange: " << std::setprecision(2) << Cosmos::AmperageValue(iRng)
                    << " IClamp: " << std::setprecision(1) << Cosmos::AmperageValue(maxClampI)
                    << " BW: " << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                    << " VRange: " << std::setprecision(3) << Cosmos::VoltageValue(vRng)
                    << " TP: " << tp[tpIndex].testItemId << " / DMM MI";

                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureIDlogId + 10,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ meterMeasure,
                        /* expected */ expectVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ DlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);
                    
                    DlogMsg.str("");
                    DlogMsg << "FV: " << std::setprecision(2) << Cosmos::VoltageValue(forceV)
                    << " IRange: " << std::setprecision(2) << Cosmos::AmperageValue(iRng)
                    << " IClamp: " << std::setprecision(1) << Cosmos::AmperageValue(maxClampI)
                    << " BW: " << std::setprecision(1) << Cosmos::FrequencyValue(bwRng)
                    << " VRange: " << std::setprecision(3) << Cosmos::VoltageValue(vRng)
                    << " TP: " << tp[tpIndex].testItemId << " / ADC MI";

                    testPassed &= GenericDlog::DLog(
                        /* testID   */ measureIDlogId + 20,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measCurrent[SITE_1][0],
                        /* expected */ expectVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ DlogMsg.str().c_str(),
                        /* numDigits*/ DCV::DlogDefaultPrecision,
                        /*          */ DCV::STDF_RATIO_LINEAR);

                    segCnt = 0;
                    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr, ++segCnt) {
                        int slot = (*segItr).getSlotId();
                        const Resource &rsrc(*segItr);
                        int channel = rsrc.getFirstResourceItem().getInstrRelativeId()/2+1;
                        PA164_BEGIN_CHANNEL     = (chan - 1) % MAX_CHANNELS_PER_SEGMENT;
                        if(chan != channel)
                            continue;

                        Core::Register &reg(hwc.getRegister());
                        reg.setResource(*segItr);
                        reg.write(XADC_CSR, XADC_CSR_STIME_WE || (3 << XADC_CSR_STIME_OFFSET));

                        for (const auto &addressPtr : ADDRESS_PTR) {
                            if (addressPtr == PA164_BEGIN_CHANNEL) {
                                // Write 0 to XADC_READ_P to set the address pointer to the first memory location
                                reg.write(XADC_READ_P, PA164_BEGIN_CHANNEL);
                                DiagSupportLib::GetTaskLimits("PA164Temperature", expValue, loLim, hiLim, 0.0, 0.0, 0.0);
                                addressCnt  = chan - 1;
                                lsbValue    = PA164_LSB_VALUE;
                                offsetValue = VI100_DcvUtil::PA164_OFFSET_VALUE;
                                testId      = 500;
                                dLogMsg.str("");
                                dLogMsg << "PA164 Temperature / After short-circuit";

                                // Read back temperatures of each channel PA164, each Bank Force Dac temperature,
                                // and the VIC Fpga temperature and datalog each value
                                //   a. Need to multiply by the appropriate LSB and offset
                                Cosmos::MicroSecDelay::wait(5000); // 5ms delay
                                double valXdacRead(-1);
                                valXdacRead = (reg.read(XADC_READ) & 0x0FFF); //TODO
                                if (verbose)
                                  std::cout << "XADC_READ: " << valXdacRead << std::endl;
                                valXdacRead = valXdacRead * lsbValue + offsetValue; 
                                
                                if (VI100_DcvUtil::isSim())
                                    valXdacRead = expValue;
                                
                                testPassed &= GenericDlog::DLog(
                                    /* testID   */ testId,
                                    /* slot     */ slot,
                                    /* chan     */ chan,
                                    /* value    */ valXdacRead,
                                    /* expected */ expValue,
                                    /* loLim    */ loLim,
                                    /* hiLim    */ hiLim,
                                    /* scaling  */ DCV::DLOG_SCALE_NONE,
                                    /* units    */ DCV::DLOG_UNIT_DEGREE, // for temperature
                                    /* comment  */ dLogMsg.str().c_str());

                                ++addressCnt;
                            }
                        } // ADDRESS_PTR
                    } // SegmentRsrcIter
                    //VI.ReadMeasureSamples(msrPin, viMeasSampleAdc, iMeasSim);
                    
                    VP.Pick(viMeasSampleAdc[SITE_1][0], 0, 2, vMeasSampleAdc[SITE_1], 0, 1, ADC_SAMPLES);
                    VP.Pick(viMeasSampleAdc[SITE_1][0], 1, 2, iMeasSampleAdc[SITE_1], 0, 1, ADC_SAMPLES);

                    // Initiate scope capture and save the waveform
                    FloatS1D vScopeData(scopeSamples, 0.0);
                    FloatS1D iScopeData(scopeSamples, 0.0);
                    FloatS   riseTimeScope(0.0);
                    FloatS   pOverShootScope(0.0);

                    // Get the data size of "adcSamplesPlot" start from "adcPlotStart" of vMeasSampleAdc
                    if ((adcPlotStart + adcSamplesPlot) > ADC_SAMPLES) {
                        adcPlotStart = 0;
                        std::cout << "CAUTION: adcPlotStart + adcSamplesPlot) should less than max sample size <262144>" << std::endl;
                    }
                    for (int i = 0; i < adcSamplesPlot; ++i) {
                        voltagePlotAdc[tpIndex][pinIdx*2+1][i] = vMeasSampleAdc[SITE_1][adcPlotStart + i];
                        voltagePlotAdc[tpIndex][pinIdx*2+2][i] = iMeasSampleAdc[SITE_1][adcPlotStart + i];
                    }
                    
                    // Specify the vRng to avoid vRng auto change by fvValue
                    VI.ForceV(msrPin, 0.0, vRng);
                    VI.Wait(msrPin);
                    VI100_DcvUtil::IsZeroVolts(msriPin);

                    VI.Gate(msrPin, VI_GATE_OFF_LOZ);
                    StringS currentRelayOff[4] = {
                    "1,0",
                    "2,0",
                    "3,0",
                    "4,0"};
                    if(tp[tpIndex].vForce > 0)
                        sharkfinObj.SharkfinPCurrent(currentRelayOff[(chan-1)/8]);
                    else
                        sharkfinObj.SharkfinNCurrent(currentRelayOff[(chan-1)/8]);
                    Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
                    Cosmos::MicroSecDelay::wait(100000);
                } // testPoint loop

                VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
        
                sharkfinObj.SharkfinReset();
            } // utl_IPinMLIter

            if (thisCage == 0)
                sharkfinObj.SharkfinDutPowerDisable();
            else
                sharkfinObj.SharkfinDutPowerDisable(32);
            Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);
            // Init the DMM
            g_dcv_meter->meter_reset();
            VI.Initialize(viAPins);

            // Save measure data to CSV and plot
            for (int tpIndex = 0; tpIndex < tpSize; ++tpIndex) {

                // Run the selected test point. selectedTpIdx start from 1.
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != tpIndex))
                    continue;

                // If the user setup value is not equal to 0, use the value.
                double bwRng  = (uiBandWidth == 0) ? tp[tpIndex].bandwidth : uiBandWidth;
                double forceV = (uiForceV == 0)    ? tp[tpIndex].vForce : uiForceV;
                double vRng   = (uiVRange == 0)    ? tp[tpIndex].vRange : uiVRange;
                double iClamp = (uiIClamp == 0)    ? tp[tpIndex].iClamp : uiIClamp;
                // Defaut setup is "-2"
                double iRng(tp[tpIndex].iRange);
                
                if(uiIRange != 0 && iRng != uiIRange)
                    continue;

                // If the setup is changed by user, show the latest setup.
                bool uiSetup {false};
                if ((uiBandWidth != 0) || (uiForceV != 0) || (uiVRange != 0) || (uiIClamp != 0))
                    uiSetup = true;
                // For each test condition, save all channels in its own file
                std::stringstream tpName;
                tpName << "FV_ShortCircuit_" << tp[tpIndex].vForceStr << "_" << tp[tpIndex].bandwidthStr
                       << "_VRange" << std::setprecision(2) << vRng
                       << "_IRange" << std::setprecision(2) << iRng
                       << "_IClamp" << std::setprecision(2) << iClamp;
                if (uiSetup) {
                    tpName.str("");
                    tpName << "FV_ShortCircuit_SetUp_FV" << std::setprecision(2) << forceV
                    << "_BW" << std::setprecision(0) << bwRng
                    << "_VRange" << std::setprecision(2) << vRng
                    << "_IRange" << std::setprecision(2) << iRng
                    << "_IClamp" << std::setprecision(2) << iClamp;
                }

                // Each curve header
                StringS1D headers(numOfPins*2+1);
                StringS1D adcHeaders(numOfPins*2+1);
                headers[0] = "Sample";
                adcHeaders[0] = "Sample";
                std::string curveHeader;
                std::string chStr;
                
                std::stringstream csvFullPath;
                csvFullPath << dataPath << "/" << vi100Serialnum << "_" << timeInfo << "_" << tpName.str() << ".csv";
                std::ofstream csvFile;

                csvFile.open(csvFullPath.str());
                int pinCnt = 0;
                for(utl_IPinMLIter pinItr = thisSlotiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinCnt) {
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel() + 1;
                    
                    // For GNU plot header
                    if(chan < 10)
                        chStr = "0" + std::to_string(chan);
                    else
                        chStr = std::to_string(chan);
                    curveHeader = "Slot" + std::to_string(slot) + "_Ch" + std::to_string(chan);
                    headers[pinCnt*2+1] = curveHeader.c_str();
                    headers[pinCnt*2+2] = curveHeader.c_str();
                    adcHeaders[pinCnt*2+1] = curveHeader.c_str();
                    adcHeaders[pinCnt*2+2] = curveHeader.c_str();

                    csvFile << "Slot=" << slot << " Chan=" << chan << "," << "Scope I data" << "," << "Scope V data" << "," << "ADC I data" << "," << "ADC V data" << std::endl;
                    for (int index = 0; index < adcSamplesPlot; ++index) {
                        if (index < adcSamplesPlot)
                            csvFile << "," << voltagePlotAdc[tpIndex][pinCnt*2+2][index] << "," << voltagePlotAdc[tpIndex][pinCnt*2+1][index] << std::endl;
                        else
                            csvFile << "," << "" << "," << "" << std::endl;
                    }
                    csvFile << std::endl;
                }
                csvFile.close();
                
                if (plotAdcEnable) {
                    // Title of chart
                    std::stringstream chartTitle;
                    chartTitle << tpName.str() << "_ADCData";
                    // File path
                    std::stringstream plotPath;
                    plotPath << dataPath << "/" << tpName.str() << "_Type_ADCData_TP_" << tp[tpIndex].testItemId << "_CH_" << chStr;
                    
                    // plot x-axis value =====
                    double scaleSize {0};
                    const int ADC_SAMPLE_RATE = 2e+6;;

                    // Scale x-axis with the fixed time unit (us)
                    // Set scaleSize as 1us/SampleTime or 1us*SampleRate
                    scaleSize = 1e-6 * ADC_SAMPLE_RATE;
                    for (int i=0; i < adcSamplesPlot; ++i)
                        voltagePlotAdc[tpIndex][0][i] = i / scaleSize;

                    VI100_DcvUtil::WriteSVArray(voltagePlotAdc[tpIndex], adcHeaders, plotPath.str(), "\t");

                    std::string cmd = VI100_DcvUtil::composePlotCmd(voltagePlotAdc[tpIndex], plotPath.str(), 0 /*lines*/, adcHeaders, true);
                    std::ostringstream buff;
                    
                    VI100_DcvUtil::xyPlot(
                        cmd.c_str(),              // cmd
                        plotPath.str().c_str(),   // file name
                        "Time unit (us)",         // x-axis label
                        "Measure Current",        // y-axis label
                        chartTitle.str().c_str(), // title
                        false,                    // logarithmic scale for X
                        false,                    // logarithmic scale for Y
                        0.0,                      // xMin
                        adcSamplesPlot,           // xMax
                        0.0,                      // y1Min  // This could be optimized.
                        0.0,                      // y1Max. // This could be optimized.
                        "Measure Current",        // y2Label
                        plotNoPersist,            // nopersist
                        0,                        // y2Min
                        0,                        // y2Max
                        true,                     // autoScaleX
                        false,                    // autoscaleY1
                        true,                     // autoscaleY2
                        false                     // logY2
                        );
                } // if (plotAdcEanble)
            } // Save measure data to CSV and plot
        } // slotItr
    } // cageItr
    

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceVoltageShortCircuitClampTest::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
