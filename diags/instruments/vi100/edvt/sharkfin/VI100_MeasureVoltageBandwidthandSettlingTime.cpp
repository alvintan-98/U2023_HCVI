/*************************************************************************\
* (c) Copyright 2022-2022, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_MeasureVoltageBandwidthandSettlingTime.cpp
//
// Purpose:
// Measure Voltage Bandwidth and Settling Time check for EDVT
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "VI100_MeasureVoltageBandwidthandSettlingTime.h"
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
#include "DcvMeter.h"
#include "system/diag/SYSTEMDiag.h"
#include "support_lib/vi100/sharkfin/vi100Sharkfin.h"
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


LTXC::DCVAPI::DiagStatus VI100_MeasureVoltageBandwidthandSettlingTime::Execute(const utl_IPinML& iPins)
{
    bool testPassed(true);
    int samples(65536);
    // verbose-0 show log of the ADC
    //        -1 show log of the DMM and the sharkfin
    //        -2 show log of the scope
    int  verbose(0);
    int  selectedTpIdx(0); // Default(0) to run all testpoint.
    auto dataPath = "/tmp";
    bool plotFreqResponse = false;
    bool saveCaptureData = false;
    bool saveVFFTData = false;
    double scopeProbeGain(0.0);

    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestPointIdx", selectedTpIdx);
    DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
    DiagSupportLib::GetCharParameter("PlotFreqResponse", plotFreqResponse);
    DiagSupportLib::GetCharParameter("SaveCaptureData", saveCaptureData);
    DiagSupportLib::GetCharParameter("SaveVFFTData", saveVFFTData);
    DiagSupportLib::GetCharParameter("ScopeProbeGain", scopeProbeGain);

    // Get time stamp for CSV file name information
    time_t now  = time(0);
    tm *tmLocal = localtime(&now);
    // Time info format "MonDayHourMin". ex: 08271215
    char str[16];
    strftime(str, 16, "%m%d%H%M", tmLocal);
    string timeInfo(str);

    // Initialize the VI100 ===
    VI.Initialize(viAPins);
    VI.EnableAutomaticRails(viAPins);
    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI.SetMeasureSamples(viAPins, samples);
    VI.SetClampsV(viAPins, 1.25, -1.25);
    VI.ForceI(viAPins, 0, VI100_DcvUtil::r5uA);
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW160k);

    // Sharkfin setup ===
    int sharkfinDutPwrDly = 1e+6;
    int sharkfinRlyDly    = 500e+3;
    if(VI100_DcvUtil::isSim()) {
        sharkfinDutPwrDly = 0;
        sharkfinRlyDly    = 0;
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
        
        // Scope setup ===
        int scopeCmdDly      = 500e+3;
        int triggerStableDly = 1e+6;
        if(VI100_DcvUtil::isSim()) {
            scopeCmdDly      = 0;
            triggerStableDly = 0;
        }
        bool enableScopeTrace {false};
        if (verbose >= 2)
            enableScopeTrace = true;

        // Connect to USB
        SCPI scpiObj("USB1::0x699::0x052c::B013386::INSTR", enableScopeTrace);
        
        int scopeSamples = 1000;
        // Scope: Waveform transfer command
        if(!VI100_DcvUtil::isSim()) {
            scpiObj.setChannelSource(CHANNEL_SRC_CH1);
            scpiObj.setRecordLength(scopeSamples);
            FloatS recordLength = scpiObj.queryRecordLength();
            if (verbose >= 1)
                std::cout << "recordLength= " << (float) recordLength << std::endl;
        }

        int pinIdx {0};
        for(utl_IPinMLIter pinItr = thisCageiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            PinM msrPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
            utl_IPinML msriPin(UTL_GetInternalPinML(msrPin));
            int slot = (*pinItr).GetBoardSlot();
            int chan = (*pinItr).GetBoardChannel() + 1;

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            string vi100Serialnum("");
            if (instr) {
                if (verbose)
                    std::cout << "VI100 Info: " << (*instr) << std::endl;

                Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
                Core::InstrumentId const &digId(digInfo.getId());
                vi100Serialnum = digId.serialNum();
            }

            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::CONNECT);
            
            StringS VI100Chs("VI100_Chan");
            sharkfinObj.SharkfinGroupAdd(VI100Chs);
            sharkfinObj.SharkfinGroupSet(VI100Chs);
            sharkfinObj.SharkfinChannelSet(msrPin, RLY_CLOSE);
            // One sharkfin load bank w/ 8 channels
            int bankIdx = (chan - 1) / 8;
            sharkfinObj.SharkfinDMM(DMM_MV, bankIdx, RLY_CLOSE);
            sharkfinObj.SharkfinRelaySet(RLY_CLOSE);
            Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            if (verbose >= 1) {
                sharkfinObj.SharkfinRelayRead(VI100Chs);
                Cosmos::MicroSecDelay::wait(sharkfinRlyDly);
            }
            
            int vRngIdx(0);
            for(int vRng = 0; vRng < PHX_VI100::MAX_MV_RANGES; ++vRng, ++vRngIdx) {
                if (selectedTpIdx > 0 && ((selectedTpIdx-1) != vRngIdx))
                    continue;
                
                FloatS2D voltagePlotScope(2, scopeSamples);
                double afgVpp = VI100_DcvUtil::MVRanges[vRng] * 0.02 * 2;
                double scopeTDiv(100e-6);
                double scopeScale(afgVpp/4);
                double scopePosition(0.0);
                
                if(!VI100_DcvUtil::isSim()) {
                    // Probe Gain
                    scpiObj.setProbeGain(CHANNEL_SRC_CH1, scopeProbeGain);
                    // v/div
                    scpiObj.setChannelScale(CHANNEL_SRC_CH1, scopeScale);
                    // t/div
                    scpiObj.setHorizontalScale(scopeTDiv);
                    // Trigger Postion
                    scpiObj.setHorizontalPosition();
                    // Shift the waveform to move down.
                    scpiObj.setChannelPosition(CHANNEL_SRC_CH1, scopePosition);
                    // Channel coupling DC
                    scpiObj.setChannelCouplingMode(CHANNEL_SRC_CH1, CHANNEL_COUPLING_MODE_DC);
                    // 20MHz BW limit
                    scpiObj.setChannelBandwidth(CHANNEL_SRC_CH1, 20e6);
                    scpiObj.setTriggerMode(TRIGGER_MODE_AUTO);
                    
                    //Scope AFG
                    scpiObj.setAfgOutputLoadImpedance(AFG_OUTPUT_LOAD_IMPEDANCE_HIGHZ);
                    scpiObj.setAfgArbitraryEmemGenerate(AFG_ARBITRARY_EMEM_GENERATE_SINE);
                    scpiObj.setAfgAmplitude(afgVpp);
                    scpiObj.setAfgOffset(0.0);
                    scpiObj.setAfgArbitraryArbLabel(CHANNEL_IDX_CH4, "");
                    scpiObj.setAfgPeriod(100e-6);
                    scpiObj.setAfgFunction(AFG_ARBITRARY_EMEM_GENERATE_SINE);
                    scpiObj.setAfgOutputState(AFG_OUTPUT_STATE_ON);
                    Cosmos::MicroSecDelay::wait(scopeCmdDly);
                }
                double posVClamp = VI100_DcvUtil::MVRanges[vRng];
                double negVClamp = -VI100_DcvUtil::MVRanges[vRng];
                if(negVClamp < -45.0)
                    negVClamp = -45.0;
                VI.SetMeasureVRange(msrPin, VI100_DcvUtil::MVRanges[vRng]);
                VI.Force(msrPin, VI_FORCE_I, 0.0, VI100_DcvUtil::r5uA, VI100_DcvUtil::MVRanges[vRng], posVClamp, negVClamp, UTL_VOID);
                VI.Gate(msrPin, VI_GATE_ON);
                
                Cosmos::MicroSecDelay::wait(1e6);//1s delay

                // Measure ADC sample data
                FloatM1D vMeasSampleAdc(samples, 0.0);
                FloatM vMeasSim(0.0);
                VI.ClearMeasurements(msrPin);
                VI.SetTimeout(samples * 5e-6 * 1.25);
                VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, vMeasSim);
                // Necessary delay time for scope trigger
                Cosmos::MicroSecDelay::wait(triggerStableDly);
                
                std::stringstream tpName;
                std::stringstream csvFullPath;
                std::ofstream csvFile;
                
                if(saveCaptureData) { // Save measure data to CSV
                    tpName << "MV_BWSettlingTime_Rng" << VI100_DcvUtil::MVRanges[vRng] << "V_Capture";
                    csvFullPath << dataPath << "/" << vi100Serialnum << "_" << tpName.str() << ".csv";
                    csvFile.open(csvFullPath.str(), std::ios::out);
                    csvFile << "Slot=" << slot << " Chan=" << chan << "," << "ADC data" << std::endl;
                    
                    for (int index = 0; index < samples; ++index)
                        csvFile << "," << vMeasSampleAdc[SITE_1][index] << std::endl;
                    csvFile.close();
                }
                
                int totalBins = samples / 2;
                FloatM1D vFFT(totalBins + 1);
                
                // Remove the DC
                vMeasSampleAdc[SITE_1] = vMeasSampleAdc[SITE_1] - MATH.Average(vMeasSampleAdc[SITE_1]);
                //window
                FloatS1D Window = MATH.BlackmanHarrisWindow(samples);
                vMeasSampleAdc[SITE_1] = vMeasSampleAdc[SITE_1] * Window;
                vFFT[SITE_1] = MATH.PowerFFT(vMeasSampleAdc[SITE_1]);
                FloatS pkAmpRef = MATH.Max(vFFT[SITE_1]);

                std::stringstream DlogMsg;
                DlogMsg << "PkAmp_Ref";
                int measureIDlogId(vRngIdx * 1000);    
                double loLim(pkAmpRef - 10);
                double hiLim(pkAmpRef + 10);
                double expectVal(pkAmpRef);

                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureIDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ pkAmpRef,
                    /* expected */ expectVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ DlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                
                if(saveVFFTData) { // Save vFFT data to CSV
                    tpName.str("");
                    tpName << "MV_BWSettlingTime_Rng" << VI100_DcvUtil::MVRanges[vRng] << "V_FFT";

                    csvFullPath.str("");
                    csvFullPath << dataPath << "/" << vi100Serialnum << "_" << tpName.str() << ".csv";
                    csvFile.open(csvFullPath.str(), std::ios::out);
                    csvFile << "Slot=" << slot << " Chan=" << chan << "," << "ADC data" << std::endl;
                    
                    for (int index = 0; index < totalBins + 1; ++index)
                        csvFile << "," << vFFT[SITE_1][index] << std::endl;
                    csvFile.close();
                }
                        
                int point3dBFlag(0);
                FloatS1D responeFreq(101, 0.0);
                FloatS1D responeAmp(101, 0.0);

                for(int sweepFreqIdx = 0; sweepFreqIdx < 101; ++sweepFreqIdx) {
                    double pkAmpFreqSweep(0.0);
                    double sweepfreq(200000 + sweepFreqIdx * 18000);//18kHz/step
                    if(!VI100_DcvUtil::isSim())
                        scpiObj.setAfgPeriod(1/sweepfreq);
                    Cosmos::MicroSecDelay::wait(scopeCmdDly);
                    if(verbose)
                        DCV::GenericDlog::DLogPassMessage(0, 0, 0, "sweep", "");
                    VI.ClearMeasurements(msrPin);
                    VI.StartMeasure(msrPin, VI_MEASURE_V, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
#ifdef DEBUG_DELAY
Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay);//3ms delay
#endif
                    VI.ReadMeasureSamples(msrPin, vMeasSampleAdc, vMeasSim);
                    // Remove the DC
                    vMeasSampleAdc[SITE_1] = vMeasSampleAdc[SITE_1] - MATH.Average(vMeasSampleAdc[SITE_1]);
                    vMeasSampleAdc[SITE_1] = vMeasSampleAdc[SITE_1] * Window;
                    vFFT[SITE_1] = MATH.PowerFFT(vMeasSampleAdc[SITE_1]);
                    //Voltage PkAmp & Freq Loc
                    FloatM1D min_max(4);
                    min_max[SITE_1] = MATH.Xtrm(vFFT[SITE_1]);
                    //pkAmpFreqSweep = MATH.Max(vFFT[SITE_1]);
                    pkAmpFreqSweep = min_max[SITE_1][0];
                    std::cout << "pkAmpRef: " << pkAmpRef << std::endl;
                    std::cout << "pkAmpFreqSweep: " << pkAmpFreqSweep << std::endl;
                    double minus3dB = 20 * MATH.Log(pkAmpFreqSweep / pkAmpRef);
                    std::cout << "minus3dB: " << minus3dB << std::endl;
                    double binFreq = 2e6 / samples;
                    double freqIdx = min_max[SITE_1][1];
                    double freqLocation = binFreq * freqIdx;
                    
                    std::cout << "freqIdx: " << freqIdx << std::endl;
                    std::cout << "freqLocation: " << freqLocation << std::endl;
                    std::cout << "sweepfreq: " << sweepfreq << std::endl;
                    
                    if(VI100_DcvUtil::isSim())
                        minus3dB = -3;
                    if((minus3dB <= -3) && (point3dBFlag == 0)) {
                        point3dBFlag = 1;
                        
                        expectVal = minus3dB;
                        loLim = (minus3dB - 10);
                        hiLim = (minus3dB + 10);
                        DlogMsg.str("");
                        DlogMsg << "Amplitude (-3dB) " << VI100_DcvUtil::MVRanges[vRng] << "V Range";
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureIDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ minus3dB,
                            /* expected */ expectVal,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_VOLT,
                            /* comment  */ DlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                        
                        expectVal = sweepfreq;
                        loLim = (sweepfreq - 10);
                        hiLim = (sweepfreq + 10);
                        DlogMsg.str("");
                        DlogMsg << "Frequency " << sweepfreq << "Hz " << VI100_DcvUtil::MVRanges[vRng] << "V";
                        testPassed &= GenericDlog::DLog(
                            /* testID   */ measureIDlogId,
                            /* slot     */ slot,
                            /* chan     */ chan,
                            /* value    */ sweepfreq,
                            /* expected */ expectVal,
                            /* loLim    */ loLim,
                            /* hiLim    */ hiLim,
                            /* scaling  */ DCV::DLOG_SCALE_AUTO,
                            /* units    */ DCV::DLOG_UNIT_HZ,
                            /* comment  */ DlogMsg.str().c_str(),
                            /* numDigits*/ DCV::DlogDefaultPrecision,
                            /*          */ DCV::STDF_RATIO_LINEAR);
                            
                        // Initiate scope capture and save the waveform
                        FloatS1D inputData(scopeSamples, 0.0);
                        if (!VI100_DcvUtil::isSim()) {
                            float ch1Scale = 0.0;
                            inputData = scpiObj.readOscilloscopeData(CHANNEL_SRC_CH1, ch1Scale);
                        }

                        // Dump scope read back data to csv file and plot
                        for (int index = 0; index < scopeSamples; ++index) {
                            if (VI100_DcvUtil::isSim())
                                inputData[index] = inputData[index] + chan*100;
                            voltagePlotScope[1][index] = inputData[index];
                        }
                        
                        // Save measure data to CSV
                        tpName.str("");
                        tpName << "MV_BWSettlingTime_Rng" << VI100_DcvUtil::MVRanges[vRng] << "V";

                        csvFullPath.str("");
                        csvFullPath << dataPath << "/" << vi100Serialnum << "_" << timeInfo << "_" << tpName.str() << ".csv";
                        csvFile.open(csvFullPath.str(), std::ios::app);
                        csvFile << "Slot=" << slot << " Chan=" << chan << "," << "Scope data" << std::endl;
                        
                        for (int index = 0; index < scopeSamples; ++index)
                            csvFile << "," << voltagePlotScope[1][index] << std::endl;
                        csvFile.close();
                    }
                    responeAmp[sweepFreqIdx] = minus3dB;
                    responeFreq[sweepFreqIdx] = sweepfreq;
                }
                if(plotFreqResponse) {
                    StringS1D headers(2);
                    ostringstream buff;
                    std::stringstream outFileName;
                    //vFFT
                    buff.str("");
                    outFileName.str("");

                    buff << "Slot_" << slot << "_Chan_" << chan << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_Frequency_Response";
                    headers[0] = "Frequency(Hz)";
                    headers[1] = "Frequency Domain (Amp)";

                    FloatS2D freqDomainVDataPlot(2, 101, 0.0);
                    freqDomainVDataPlot[1] = responeAmp;
                    // write data to text file
                    outFileName << dataPath << "/Shark_3_3_MVBWSettlingTime_MVRngIdx_"
                                << vRng << "_" << buff.str().c_str();
                    for (int f = 0; f < 101; ++f) {
                        freqDomainVDataPlot[0][f] = responeFreq[f];
                    }
                    VI100_DcvUtil::WriteSVArray(freqDomainVDataPlot, headers, outFileName.str(), "\t");
                    std::string cmd = VI100_DcvUtil::composePlotCmd(freqDomainVDataPlot, outFileName.str(), 0, headers);
                    VI100_DcvUtil::xyPlot(cmd.c_str(),
                        outFileName.str().c_str(),
                        "Frequency(Hz)",     // x-axis label
                        "Amplitude(dB)",         // y-axis label
                        buff.str().c_str(),  // title
                        false,               // logarithmic scale for X
                        false,               // logarithmic scale for Y
                        0,
                        101,
                        -35.0,
                        1.0,
                        "", 
                        false, // persist
                        0,0, // Y2 min, Y2 max
                        true, // Autoscale X
                        false); // AutoScale Y
                }
                if(!VI100_DcvUtil::isSim())
                    scpiObj.setAfgOutputState(AFG_OUTPUT_STATE_OFF);
            } // vRng loop
            VI.SetClampsV(msrPin, 1.25, -1.25);
            VI.Gate(msrPin, VI_GATE_OFF_HIZ);
            VI100_DcvUtil::SafeMode(msriPin);
            VI100_DcvUtil::ConnectChannelSwitches(msriPin, VI100_DcvUtil::A_HF | VI100_DcvUtil::A_HS | VI100_DcvUtil::A_LS, VI100_DcvUtil::DISCONNECT);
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

void VI100_MeasureVoltageBandwidthandSettlingTime::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
