/*************************************************************************\
* (c) Copyright 2024-2025, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DifferentialMeasureVoltageNoise.cpp
//
// Purpose:
// Differential Measure Voltage Noise Chk. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_DifferentialMeasureVoltageNoise.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"
#include "DcvMeter.h"
#include <math.h>
#include <iomanip>
#include "UnisonDiag.h"
#include "include/DCVBase.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;

// ---------------------------------------------------------------------------

bool VI100_DifferentialMeasureVoltageNoise::MvdNoiseTaskEngrDataCharacterization(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    int verbose(0);
    bool testPassed = true;
    int diffSamples = 65536;
    double selectDiffMVRange = 0.0;
    double selectBWRange = 20000;
    int avgCount = 1;
    bool dumpData = false;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("EngrDataCharacterization_DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("EngrDataCharacterization_SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("EngrDataCharacterization_SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("EngrDataCharacterization_AverageCount", avgCount);
    //DumpData is used in the MVD Noise Characterization.
    //It is for collecting MVD Noise StdDev data.
    DiagSupportLib::GetCharParameter("EngrDataCharacterization_DumpData", dumpData);
    
    UTL::PinML viPerSegPins;
    utl_IPinML viPerSegiPins;

    //Initialize the VI100
    VI.Initialize(viAPins);
    std::string mvdRangeName[3] = {"3VU", "3V", "6V"};
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    int samplesArray[6] = { 131072, 65536, 16384, 4096, 1024, 256 };
    int averageArray[6] = { 2, 4, 16, 64, 256, 1024 };

    utl_IPinML oddIPinML;
    utl_IPinML evenIPinML;
    PinML oddPinML;
    PinML evenPinML;
    VI100_DcvUtil::GetPairPins(iPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
    if(verbose) {
        std::cout << "All Odd Pins: " << oddPinML << std::endl;
        std::cout << "All Even Pins: " << evenPinML << std::endl;
    }
    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath3V, filePath6V;
    std::ofstream myFile;
    std::vector<int> samplesVec, averageVec;
    std::vector<double> stdDev3VVec, stdDev6VVec;
    if(dumpData) {
        filePath3V << dataPath << "/MVD_Noise_SampleRate_200ksps_3V.csv";
        filePath6V << dataPath << "/MVD_Noise_SampleRate_200ksps_6V.csv";
    
        myFile.open(filePath3V.str());
        myFile << "Samples, Average";
        for(int chIdx = 1; chIdx <= 32; ++chIdx)
            myFile << ",Ch" << chIdx << "StdDev";
        myFile << std::endl;
        myFile.close();

        myFile.open(filePath6V.str());
        myFile << "Samples, Average";
        for(int chIdx = 1; chIdx <= 32; ++chIdx)
            myFile << ",Ch" << chIdx << "StdDev";
        myFile << std::endl;
        myFile.close();
    }
    for(int tp = 0; tp < 6; ++tp) {
        int samples = (diffSamples == 0) ? samplesArray[tp] : diffSamples;
        int average = (avgCount == 0) ? averageArray[tp] : avgCount;
        std::cout << std::endl;
        std::cout << "Samples: " << samples << " Average: " << average << std::endl;
        samplesVec.push_back(samples);
        averageVec.push_back(average);
        UTL::PinML viOnePerSlotPins;
        utl_IPinML viOnePerSlotiPins;
        VI100_DcvUtil::GetOnePinPerSlot(viAiPins, viOnePerSlotPins, viOnePerSlotiPins, -1);
        for(utl_IPinMLIter slotItr = viOnePerSlotiPins.Begin(); !slotItr.End(); ++slotItr) {
            int currentSlot = (*slotItr).GetBoardSlot();
            //int chan = (*slotItr).GetBoardChannel();
            //int seg = chan / 16;
            PinML slotPins;
            for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
                int pinSlot = (*pinItr).GetBoardSlot();
                if (currentSlot == pinSlot)
                    slotPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            }
            utl_IPinML slotiPins(UTL_GetInternalPinML(slotPins)); //used later for calculation/dlog iteration

            VI100_DcvUtil::GetPairPins(slotiPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
        
            for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT - 1; ++pin) {
                UTL::PinML perSegChAPinML;
                UTL::PinML perSegChBPinML;
                utl_IPinML perSegChAiPinML;
                utl_IPinML perSegChBiPinML;
                UTL::PinML perSegPairPins;
                utl_IPinML perSegPairiPins;
                UTL::PinML AllChAPinML;
                UTL::PinML AllChBPinML;
            
                VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, perSegChAPinML, perSegChAiPinML, pin);
                VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, perSegChBPinML, perSegChBiPinML, pin+1);

                UTL::PinML firstSegChAPinML;
                UTL::PinML lastSegChBPinML;
                UTL::PinML minusSegChAPinML;
                UTL::PinML minusSegChBPinML;
                utl_IPinML dummyiPinML;
                VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, firstSegChAPinML, dummyiPinML, 0);
                VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, lastSegChBPinML, dummyiPinML, 15);
                //if(pin >= 1)
                //    VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, minusSegChAPinML, dummyiPinML, pin-1);
                //if(pin <= 14)
                //    VI100_DcvUtil::GetOneSpecificPinPerSegment(slotiPins, minusSegChBPinML, dummyiPinML, pin+2);
                if(perSegChAPinML.GetNumPins() == 0 || perSegChBPinML.GetNumPins() == 0)
                    continue;
                if(perSegChAPinML.GetNumPins() != perSegChBPinML.GetNumPins())
                    continue;
                perSegPairPins = perSegChAPinML + perSegChBPinML;
                perSegPairiPins = UTL_GetInternalPinML(perSegPairPins);

                if(verbose) {
                    std::cout << "Seg Odd Pins: " << perSegChAPinML << std::endl;
                    std::cout << "Seg Even Pins: " << perSegChBPinML << std::endl;
                }
                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(perSegPairPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(perSegPairPins, VI100_DcvUtil::r500nA);
                VI100_DcvUtil::ConnectVI100CalResistor(perSegPairiPins, 0.5, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(perSegChAiPinML, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(perSegChBiPinML, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        
                VI.SetBandwidth(perSegPairPins, selectBWRange);
                VI.SetMeasureSamples(perSegPairPins, samples);
                //ChA
                VI.ForceV(perSegChAPinML, 0.0);
                VI.SetMeasureIRange(perSegChAPinML, VI100_DcvUtil::r5mA);
                VI.SetClampsI(perSegChAPinML, 0.005, -0.005);
        
                //ChB
                VI.ForceI(perSegChBPinML, 0.0, VI100_DcvUtil::r5mA);
                VI.SetClampsV(perSegChBPinML, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
                VI.SetMeasureVRange(perSegChBPinML, VI100_DcvUtil::r1p25V);
        
                for(int dvmRng = 1; dvmRng < 3; dvmRng++) {
                    if(selectDiffMVRange !=0 && selectDiffMVRange != VI100_DcvUtil::MVDRanges[dvmRng])
                        continue;
                    FloatM2D dvmMeasureVM1D(perSegChAPinML.GetNumPins(), samples);
                    FloatM simM = 0.0;
                    VI.SetMeasureVRange(perSegChBPinML, perSegChAPinML, VI100_DcvUtil::MVDRanges[dvmRng]);
                    VI.SetAccuracy(perSegChBPinML, accuracyMode[dvmRng]);
                    VI.SetAccuracy(perSegChAPinML, accuracyMode[dvmRng]);
                    VI.SetTimeout(samples * average * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
                    VI.ClearMeasurements(perSegPairPins);
            
                    VI.Gate(perSegPairPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
                    VI.StartMeasureDiff(perSegChBPinML, perSegChAPinML, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVDRanges[dvmRng], samples, UTL_VOID, average);
                    BoolM1D timedOut = VI.Wait(perSegChBPinML);
                    if (timedOut.AnyEqual(true)) {
                        if (verbose) std::cout << "****VI.Wait() Timed Out After StartMeasureDiff****\n";
                        VI.ReadAlarms(perSegChBPinML);//clear alarm status 
                    }
                    VI.ReadMeasureSamples(perSegChBPinML, dvmMeasureVM1D, simM);
                    PinML readPin1 = perSegChBPinML[0];
                    utl_IPinML readiPin1(UTL_GetInternalPinML(readPin1));
                    if (verbose) {
                        int mvdSampleInt;
                        reg.setResource(readiPin1.GetFilteredTesterBusResource());
                        mvdSampleInt = reg.read(MVD_SAMPLE_INT);
                        std::cout << readPin1 << " MVD_SAMPLE_INT: " << mvdSampleInt << std::endl;
                        PinML readPin2 = perSegChBPinML[1];
                        utl_IPinML readiPin2(UTL_GetInternalPinML(readPin2));
                        reg.setResource(readiPin2.GetFilteredTesterBusResource());
                        mvdSampleInt = reg.read(MVD_SAMPLE_INT);
                        std::cout << readPin2 << " MVD_SAMPLE_INT: " << mvdSampleInt << std::endl;
                        std::cout << "perSegChBPinML: " << perSegChBPinML << std::endl;
                        std::cout << "perSegChAPinML: " << perSegChAPinML << std::endl;
                    }
                    int pinIdx(0);
                    for(utl_IPinMLIter pinItr = perSegChAiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                        int slot = (*pinItr).GetBoardSlot();
                        int chan = (*pinItr).GetBoardChannel() + 1;
                        //VI.MeasureVdiffAverage(perSegChBPinML, perSegChAPinML, dvmMeasureVM1D, simM);
                        dvmMeasureVM1D[SITE_1][pinIdx] = dvmMeasureVM1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureVM1D[SITE_1][pinIdx]);
        
                        FloatM vStdDev = MATH.Sigma(dvmMeasureVM1D[SITE_1][pinIdx]);
                        if(dumpData) {
                            if(dvmRng == 1)
                                stdDev3VVec.push_back(vStdDev[SITE_1]);
                            else
                                stdDev6VVec.push_back(vStdDev[SITE_1]);
                        }
                        std::stringstream measureDlogMsg;
                        measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[dvmRng] << " Range / 0.5ohms is connected";
                        if(VI100_DcvUtil::isSim())
                            vStdDev[SITE_1] = 0;
                        double loLim = 0;
                        double hiLim = 0.0005;
            
                        int measureDlogId(100 * dvmRng + 100);
                        testPassed &= GenericDlog::DLog(
                              /* testID   */ measureDlogId,
                              /* slot     */ slot,
                              /* chan     */ chan,
                              /* value    */ vStdDev[SITE_1],
                              /* expected */ 0.0,
                              /* loLim    */ loLim,
                              /* hiLim    */ hiLim,
                              /* scaling  */ DCV::DLOG_SCALE_AUTO,
                              /* units    */ DCV::DLOG_UNIT_VOLT,
                              /* comment  */ measureDlogMsg.str().c_str(),
                              /* numDigits*/ DCV::DlogDefaultPrecision,
                              /*          */ DCV::STDF_RATIO_LINEAR);
                    } // pinItr
                    VI.ForceV(perSegPairPins, 0.0);
                    VI.SetClampsV(perSegPairPins, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
                    VI.Gate(perSegPairPins, VI_GATE_OFF_LOZ);
                } // dvmRng
                // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(perSegPairPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                VI.SetMeasureIRange(perSegPairPins, VI100_DcvUtil::r500nA);
                VI100_DcvUtil::ConnectChannelSwitches(perSegChAiPinML, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(perSegChBiPinML, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(perSegPairiPins, 0.5, VI100_DcvUtil::DISCONNECT);
            } // pin
            // Dump measure data to csv file
            if(dumpData) {
                //3V
                myFile.open(filePath3V.str(), fstream::app);
                for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                    myFile << samplesVec[index] << "," << averageVec[index] << ",";
                    for(unsigned int chIdx = 0; chIdx < 16; chIdx++) {
                        if(chIdx % 2 == 0)
                            myFile << std::setprecision(8) << stdDev3VVec[chIdx] << ",";
                        else
                            myFile << 0 << ",";// seg 1 even channels
                    }
                    for(unsigned int chIdx = 0; chIdx < 16; chIdx++) {
                        if(chIdx % 2 == 1)
                            myFile << std::setprecision(8) << stdDev3VVec[chIdx] << ",";
                        else if(chIdx != 0)
                            myFile << 0 << ",";// seg 2 even channels
                    }
                    myFile << std::endl;
                }
                myFile.close();
                //6V
                myFile.open(filePath6V.str(), fstream::app);
                for (unsigned int index = 0; index < samplesVec.size(); ++index) {
                    myFile << samplesVec[index] << "," << averageVec[index] << ",";
                    for(unsigned int chIdx = 0; chIdx < 16; chIdx++) {
                        if(chIdx % 2 == 0)
                            myFile << std::setprecision(8) << stdDev6VVec[chIdx] << ",";
                        else
                            myFile << 0 << ",";// seg 1 even channels
                    }
                    for(unsigned int chIdx = 0; chIdx < 16; chIdx++) {
                        if(chIdx % 2 == 1)
                            myFile << std::setprecision(8) << stdDev6VVec[chIdx] << ",";
                        else if(chIdx != 0)
                            myFile << 0 << ",";// seg 2 even channels
                    }
                    myFile << std::endl;
                }
                myFile.close();
            }
            stdDev3VVec.clear();
            stdDev6VVec.clear();
        } // slotItr
        samplesVec.clear();
        averageVec.clear();
    } // tp

    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool VI100_DifferentialMeasureVoltageNoise::MvdNoiseTaskGroundedNoise(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    int verbose(0);
    bool testPassed = true;
    int diffSamples = 32767;
    double selectDiffMVRange = 0.0;
    double selectBWRange = 20000;
    int avgCount = 0;
    bool dumpData = false;
    double fiRange(50e-6);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("GroundedNoise_DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("GroundedNoise_SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("GroundedNoise_SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("GroundedNoise_AverageCount", avgCount);
    DiagSupportLib::GetCharParameter("GroundedNoise_DumpData", dumpData);
    DiagSupportLib::GetCharParameter("GroundedNoise_FIRange", fiRange);
    
    UTL::PinML viPerSegPins;
    utl_IPinML viPerSegiPins;

    //Initialize the VI100
    VI.Initialize(viAPins);
    std::string mvdRangeName[3] = {"3VU", "3V", "6V"};
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    
    for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
        UTL::PinML perSegChAPinML;
        UTL::PinML perSegChBPinML;
        utl_IPinML perSegChAiPinML;
        utl_IPinML perSegChBiPinML;
        UTL::PinML perSegPairPins;
        utl_IPinML perSegPairiPins;
    
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, perSegChAPinML, perSegChAiPinML, pin);
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, perSegChBPinML, perSegChBiPinML, pin+1);


        if(perSegChAPinML.GetNumPins() == 0 || perSegChBPinML.GetNumPins() == 0)
            continue;
        if(perSegChAPinML.GetNumPins() != perSegChBPinML.GetNumPins())
            continue;
        perSegPairPins = perSegChAPinML + perSegChBPinML;
        perSegPairiPins = UTL_GetInternalPinML(perSegPairPins);
    
        if(verbose) {
          std::cout << "Seg Odd Pins: " << perSegChAPinML << std::endl;
          std::cout << "Seg Even Pins: " << perSegChBPinML << std::endl;
        }
        
        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
        VI.SetClampsI(perSegPairPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(perSegPairPins, VI100_DcvUtil::r500nA);

        VI100_DcvUtil::ConnectVI100CalResistor(perSegPairiPins, 0.5, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(perSegChAiPinML, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(perSegChBiPinML, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);        
        VI100_DcvUtil::ConnectChannelSwitches(perSegChBiPinML, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

        VI.SetBandwidth(perSegPairPins, selectBWRange);
        VI.SetMeasureSamples(perSegPairPins, diffSamples);
        //ChA
        VI.ForceV(perSegChAPinML, 0.0);
        VI.SetMeasureIRange(perSegChAPinML, VI100_DcvUtil::r5mA);
        VI.SetClampsI(perSegChAPinML, 0.005, -0.005);

        //ChB
        VI.ForceI(perSegChBPinML, 0.0, fiRange);
        VI.SetClampsV(perSegChBPinML, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
        VI.SetMeasureVRange(perSegChBPinML, VI100_DcvUtil::r1p25V);

        for(int dvmRng = 1; dvmRng < 3; dvmRng++) {
            if(selectDiffMVRange !=0 && selectDiffMVRange != VI100_DcvUtil::MVDRanges[dvmRng])
                continue;
            FloatM2D dvmMeasureVM1D(perSegChAPinML.GetNumPins(), diffSamples);
            FloatM simM = 0.0;
            VI.SetMeasureVRange(perSegChBPinML, perSegChAPinML, VI100_DcvUtil::MVDRanges[dvmRng]);
            VI.SetAccuracy(perSegChBPinML, accuracyMode[dvmRng]);
            VI.SetAccuracy(perSegChAPinML, accuracyMode[dvmRng]);
            VI.SetTimeout(diffSamples * avgCount * 5e-6 * 1.25);//slowest sampling rate and 25% headroom
            VI.ClearMeasurements(perSegPairPins);
    
            VI.Gate(perSegPairPins, VI_GATE_ON);
#ifdef DEBUG_DELAY
            Cosmos::MicroSecDelay::wait(5000);//3ms delay
#endif
            VI.StartMeasureDiff(perSegChBPinML, perSegChAPinML, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVDRanges[dvmRng], diffSamples, UTL_VOID, avgCount);
            BoolM1D timedOut = VI.Wait(perSegChBPinML);
            if (timedOut.AnyEqual(true)) {
                if (verbose) std::cout << "****VI.Wait() Timed Out After StartMeasureDiff****\n";
                VI.ReadAlarms(perSegChBPinML);//clear alarm status 
            }
            VI.ReadMeasureSamples(perSegChBPinML, dvmMeasureVM1D, simM);
            if (verbose) {
                std::cout << "perSegChBPinML: " << perSegChBPinML << std::endl;
                std::cout << "perSegChAPinML: " << perSegChAPinML << std::endl;
            }
            int pinIdx(0);
            for(utl_IPinMLIter pinItr = perSegChAiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1;
                if(dumpData) {
                    std::stringstream dataPath;
                    dataPath << "/tmp/DVM_Noise_Data_S" << slot << "C" << chan << "_" << VI100_DcvUtil::MVDRanges[dvmRng] << "V.csv";
                    VI100_DcvUtil::DumpCapture(dvmMeasureVM1D[SITE_1][pinIdx], dataPath.str().c_str());
                }
                //VI.MeasureVdiffAverage(perSegChBPinML, perSegChAPinML, dvmMeasureVM1D, simM);
                dvmMeasureVM1D[SITE_1][pinIdx] = dvmMeasureVM1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureVM1D[SITE_1][pinIdx]);
    
                FloatM vStdDev = MATH.Sigma(dvmMeasureVM1D[SITE_1][pinIdx]);
                std::stringstream measureDlogMsg;
                measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[dvmRng] << " Range / RLoad 0.5ohms";
                if(VI100_DcvUtil::isSim())
                    vStdDev[SITE_1] = 0;
                double expected = 0;
                double loLim = 0;
                double hiLim = 0;

                std::stringstream limitName;
                limitName << "GroundedNoise_" << mvdRangeName[dvmRng];
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLim, hiLim, 0.0, 0.0, 0.0);

                int measureDlogId(100 * dvmRng + 100);
                testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ vStdDev[SITE_1],
                      /* expected */ expected,
                      /* loLim    */ loLim,
                      /* hiLim    */ hiLim,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ measureDlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
            }
        }
        VI.ForceV(perSegPairPins, 0.0);
        VI.Gate(perSegPairPins, VI_GATE_OFF_LOZ);
    
        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
        VI.SetClampsI(perSegPairPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(perSegPairPins, VI100_DcvUtil::r500nA);
        VI.Wait(perSegPairPins);
        VI100_DcvUtil::ConnectChannelSwitches(perSegChAiPinML, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(perSegChBiPinML, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(perSegChBiPinML, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);        
        VI100_DcvUtil::ConnectVI100CalResistor(perSegPairiPins, 0.5, VI100_DcvUtil::DISCONNECT);
    }
    
    VI100_DcvUtil::SafeMode(viAiPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

bool VI100_DifferentialMeasureVoltageNoise::MvdNoiseTaskLoopback(const utl_IPinML& iPins)
{
    struct MvdNoiseStruct
    {
        int testId;
        double vForce;
        double vRange;
        double vrmsLim;
        double vppLim;
        
        // Constructor
        MvdNoiseStruct(
            int testId,
            double vForce,
            double vRange,
            double vrmsLim,
            double vppLim) :
        testId(testId),
        vForce(vForce),
        vRange(vRange),
        vrmsLim(vrmsLim),
        vppLim(vppLim)
        {} 
    };
    
    std::vector<MvdNoiseStruct> MvdNoiseStructs = {
        // testId  vForce  vRange  vrmsLim  vppLim
        // ------ ------- ------- --------  ------
        {      1,    0.0,     2.5,  0.0012,  0.008 },
        {      2,  -10.0,    10.0,  0.0040,  0.008 },
        {      3,    0.0,    10.0,  0.0010,  0.008 },
        {      4,   10.0,    10.0,  0.0040,  0.008 },
        {      5,  -25.0,    25.0,  0.0060,  0.010 },
        {      6,    0.0,    25.0,  0.0012,  0.010 },
        {      7,   25.0,    25.0,  0.0060,  0.010 },
        {      8,  -45.0,   100.0,  0.0080,  0.010 },
        {      9,    0.0,   100.0,  0.0020,  0.012 },
        {     10,   10.0,   100.0,  0.0040,  0.012 },
        {     11,   25.0,   100.0,  0.0060,  0.015 },
        {     12,   80.0,   100.0,  0.0100,  0.030 },
        {     13,  100.0,   100.0,  0.0120,  0.040 },
    };
    
    UTL::PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    int verbose(0);
    bool testPassed = true;
    int diffSamples = 1024;
    double selectDiffMVRange = 0.0;
    double selectBWRange = 20000;
    int avgCount = 0;
    bool dumpData = false;
    bool dlogVpp(false);    

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("Loopback_DiffSamples", diffSamples);
    DiagSupportLib::GetCharParameter("Loopback_SelectDiffMVRange", selectDiffMVRange);
    DiagSupportLib::GetCharParameter("Loopback_SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("Loopback_AverageCount", avgCount);
    DiagSupportLib::GetCharParameter("Loopback_DumpData", dumpData);
    DiagSupportLib::GetCharParameter("Loopback_DlogVpp", dlogVpp);

    //Initialize the VI100
    VI.Initialize(viAPins);
    std::string mvdRangeName[3] = {"3VU", "3V", "6V"};
    std::string rangeName[3] = { "uni-polar 3V", "bi-polar 3V", "6V" };
    VI_ACCURACY_MODE accuracyMode[3] = {VI_ACCURACY_HIGH, VI_ACCURACY_LOW, VI_ACCURACY_HIGH};

    UTL::PinML allChAPinML;
    UTL::PinML allChBPinML;
    utl_IPinML allChAiPinML;
    utl_IPinML allChBiPinML;
    UTL::PinML allPairPins;
    utl_IPinML allPairiPins;
    UTL::PinML viOnePerSegPins;
    utl_IPinML viOnePerSegiPins;
    VI100_DcvUtil::getOnePinPerSegment(viAiPins, viOnePerSegPins, viOnePerSegiPins);
    for(utl_IPinMLIter slotItr = viOnePerSegiPins.Begin(); !slotItr.End(); ++slotItr) {
        int slot = (*slotItr).GetBoardSlot();
        int chan = (*slotItr).GetBoardChannel();
        int seg = chan/16;
        PinML msrPins;
        PinML msrOnlyPins;
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int pinSlot = (*pinItr).GetBoardSlot();
            int pinChan = (*pinItr).GetBoardChannel();
            if (slot == pinSlot && (pinChan/16 == seg)) 
                msrPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
        }
        int numOfPins = msrPins.GetNumPins();
        for(int forceCh = 0; forceCh < numOfPins - 1; ++forceCh) {
            PinML chAPinML = msrPins[forceCh];
            PinML chBPinML = msrPins[forceCh+1];
            utl_IPinML chAiPinML = UTL_GetInternalPinML(chAPinML);
            utl_IPinML chBiPinML = UTL_GetInternalPinML(chBPinML);
            int chAChan(0);
            int chBChan(0);
            for(utl_IPinMLIter pinItr = chAiPinML.Begin(); !pinItr.End(); ++pinItr)
                chAChan = (*pinItr).GetBoardChannel() + 1;
            for(utl_IPinMLIter pinItr = chBiPinML.Begin(); !pinItr.End(); ++pinItr)
                chBChan = (*pinItr).GetBoardChannel() + 1;
            if(chAChan == 16)
                continue;
            if(chAPinML.GetNumPins() == 0 || chBPinML.GetNumPins() == 0)
                continue;
            if(fabs(chAChan - chBChan) != 1)
                continue;
            if(verbose) {
                std::cout << "chAChan channel: " << chAChan << std::endl;
                std::cout << "chBChan channel: " << chBChan << std::endl;
            }
            allChAPinML += chAPinML;
            allChBPinML += chBPinML;
        }
    }
    allChAiPinML = UTL_GetInternalPinML(allChAPinML);
    allChBiPinML = UTL_GetInternalPinML(allChBPinML);
    allPairPins = allChAPinML + allChBPinML;
    allPairiPins = UTL_GetInternalPinML(allPairPins);

    if(verbose) {
        std::cout << "All ChA Pins: " << allChAPinML << std::endl;
        std::cout << "All ChB Pins: " << allChBPinML << std::endl;
        for(int i = 0; i < allChAPinML.GetNumPins(); ++i)
            std::cout << "Pins: " << allChAPinML[i] << "  " << allChBPinML[i] << std::endl;
    }
    for(auto tp : MvdNoiseStructs) {
        //ChA & ChB
        VI.SetMeasureSamples(allPairPins, diffSamples);
        VI.ForceV(allPairPins, tp.vForce, tp.vRange);
        VI.SetMeasureIRange(allPairPins, VI100_DcvUtil::r5mA);
        VI.SetClampsI(allPairPins, 0.005, -0.005);
    
        for(int dvmRng = 1; dvmRng < 3; dvmRng++) {
            if(selectDiffMVRange !=0 && selectDiffMVRange != VI100_DcvUtil::MVDRanges[dvmRng])
                continue;
            FloatM2D dvmMeasureVM1D(allChAPinML.GetNumPins(), diffSamples);
            FloatM simM = 0.0;
                
            // Ramp up at a faster bandwidth
            VI.SetBandwidth(allPairPins, 160e3);
            VI.SetMeasureVRange(allChBPinML, allChAPinML, VI100_DcvUtil::MVDRanges[dvmRng]);
            VI.SetAccuracy(allChBPinML, accuracyMode[dvmRng]);
            VI.SetAccuracy(allChAPinML, accuracyMode[dvmRng]);
            VI.SetTimeout(0.5);
            VI.ClearMeasurements(allPairPins);

            VI.Gate(allPairPins, VI_GATE_ON);
            Cosmos::MicroSecDelay::wait(3000);//3ms delay
            // Set BW back to requested value (5kHz)
            VI.SetBandwidth(allPairPins, selectBWRange);
            Cosmos::MicroSecDelay::wait(3000);//3ms delay
            VI.StartMeasureDiff(allChBPinML, allChAPinML, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVDRanges[dvmRng], diffSamples, UTL_VOID, avgCount);
            BoolM1D timedOut = VI.Wait(allChBPinML);
            if (timedOut.AnyEqual(true)) {
                if (verbose) std::cout << "****VI.Wait() Timed Out After StartMeasureDiff****\n";
                VI.ReadAlarms(allChBPinML);//clear alarm status 
            }
            VI.ReadMeasureSamples(allChBPinML, dvmMeasureVM1D, simM);
            if (verbose) {
              std::cout << "allChBPinML: " << allChBPinML << std::endl;
              std::cout << "allChAPinML: " << allChAPinML << std::endl;
            }
            int pinIdx(0);
            for(utl_IPinMLIter pinItr = allChAiPinML.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
              int slot = (*pinItr).GetBoardSlot();
              int chan = (*pinItr).GetBoardChannel() + 1;
              if(dumpData) {
                std::stringstream dataPath;
                dataPath << "/tmp/DVM_Noise_Loopback_200ksps_Data_S" << slot << "C" << chan << "_FV" << tp.vForce << "_Range" << tp.vRange << ".csv";
                VI100_DcvUtil::DumpCapture(dvmMeasureVM1D[SITE_1][pinIdx], dataPath.str().c_str());
              }
              dvmMeasureVM1D[SITE_1][pinIdx] = dvmMeasureVM1D[SITE_1][pinIdx] - MATH.Average(dvmMeasureVM1D[SITE_1][pinIdx]);

              FloatM vStdDev = MATH.Sigma(dvmMeasureVM1D[SITE_1][pinIdx]);
              std::stringstream measureDlogMsg;
              measureDlogMsg << "DVM Noise uVrms (Standard Deviation) / Diff ADC Measure " << rangeName[dvmRng] << " Range / Force " << tp.vForce << "V Range " << tp.vRange << "V";
              if(VI100_DcvUtil::isSim())
                vStdDev[SITE_1] = 0;
              double loLim = 0;
              double hiLim = tp.vrmsLim;

              int measureDlogId(tp.testId * 10000 + 10000 + 100 * dvmRng + 100);
              testPassed &= GenericDlog::DLog(
                  /* testID   */ measureDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan,
                  /* value    */ vStdDev[SITE_1],
                  /* expected */ 0.0,
                  /* loLim    */ TR_NO_FLOAT,
                  /* hiLim    */ hiLim,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ measureDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);

              if (dlogVpp) {
                double vpp = MATH.Max(dvmMeasureVM1D[SITE_1][pinIdx]) - MATH.Min(dvmMeasureVM1D[SITE_1][pinIdx]);
                measureDlogId += 1;
                measureDlogMsg.str("");
                measureDlogMsg << "DVM Noise Vpp / Diff ADC Measure " << rangeName[dvmRng] << " Range";
                if(VI100_DcvUtil::isSim())
                  vpp = 0;
                loLim = -tp.vppLim;
                hiLim = tp.vppLim;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ measureDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ vpp,
                    /* expected */ 0.0,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ measureDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
              }
            }
            VI.SetClampsV(allPairPins, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
            // Ramp back down at high BW
            VI.SetBandwidth(allPairPins, 160e3);
            VI.Gate(allPairPins, VI_GATE_OFF_LOZ);
        }
    }
    
    VI.Initialize(viAPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus VI100_DifferentialMeasureVoltageNoise::Execute(const utl_IPinML& iPins)
{
    bool totalTestPassed(true);
    
    bool mvdNoiseTaskGroundedNoise(true);
    bool mvdNoiseTaskLoopback(true);
    bool mvdNoiseTaskEngrDataCharacterization(true);
    DiagSupportLib::GetCharParameter("MvdNoiseTaskGroundedNoise", mvdNoiseTaskGroundedNoise);
    DiagSupportLib::GetCharParameter("MvdNoiseTaskLoopback", mvdNoiseTaskLoopback);
    DiagSupportLib::GetCharParameter("MvdNoiseTaskEngrDataCharacterization", mvdNoiseTaskEngrDataCharacterization);

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Subtask
    if (mvdNoiseTaskGroundedNoise == true) {
        DCV::GenericDlog::DLogSubtitle("MVD Noise Task - Grounded Noise");
        totalTestPassed &= MvdNoiseTaskGroundedNoise(iPins);
    }
    
    if (mvdNoiseTaskLoopback == true) {
        DCV::GenericDlog::DLogSubtitle("MVD Noise Task - Loopback");
        totalTestPassed &= MvdNoiseTaskLoopback(iPins);
    }
    
    if (mvdNoiseTaskEngrDataCharacterization == true) {
        DCV::GenericDlog::DLogSubtitle("MVD Noise Task - Engr Data Characterization");
        totalTestPassed &= MvdNoiseTaskEngrDataCharacterization(iPins);
    }
    
    return totalTestPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_DifferentialMeasureVoltageNoise::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
