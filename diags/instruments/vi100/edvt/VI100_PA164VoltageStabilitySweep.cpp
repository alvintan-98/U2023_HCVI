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
// Module: VI100_PA164VoltageStabilitySweep.cpp
//
// Purpose:
// PA164 Voltage Stability Sweep.
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_PA164VoltageStabilitySweep.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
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


using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_PA164VoltageStabilitySweep::Execute(const utl_IPinML& iPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    
    UTL::PinML viOnePerSlotPins;
    utl_IPinML viOnePerSlotiPins;
    
    double const vrfPoints[10] = { 100, 80, 40.5, 20, 0, -10, -20, -30, -40.5, -45};
    
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.Initialize(viAPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    double selectRange = 0.0;
    int numTestPoints(3);
    int samples = 0;
    double selectBWRange = 20000;
    bool disableCmrrCals(false);
    int meterType(1);
    int calInterval(0);
    std::string limName;
    bool useDefault(false);
    double startV(100);
    double stopV(-45);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetCharParameter("SelectRange", selectRange);
    DiagSupportLib::GetCharParameter("Samples", samples);
    DiagSupportLib::GetCharParameter("SelectBWRange", selectBWRange);
    DiagSupportLib::GetCharParameter("DisableCmrrCals", disableCmrrCals);
    DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
    DiagSupportLib::GetCharParameter("StartV", startV);
    DiagSupportLib::GetCharParameter("StopV", stopV);
    if (numTestPoints == 0){
      numTestPoints = 10;
      useDefault = true;
    }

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
    //std::cout << "limName = " << limName << std::endl;

    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Determine first and last VI100 slot, first and second cage presence, and
    // initialize all cal values to default.
    if (disableCmrrCals) {
      std::cout << "MI/FI CMRR Cals disbaled\n";
      for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
          VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
          Core::HWContext::ResourcePusher push(hwc, (*sItr));
          calData.adc.miCmrrSlope.writeDefaultsToHw(hwc);
          calData.adc.miCmrrH.writeDefaultsToHw(hwc);
          calData.adc.miCmrrL.writeDefaultsToHw(hwc);
          calData.dac.fiCmrrH.writeDefaultsToHw(hwc);
          calData.dac.fiCmrrL.writeDefaultsToHw(hwc);
        }
      }
    }
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);

    stringstream limitName;
    double loLim(0.0);
    double hiLim(0.0);
    double dummyVar(0.0);
    double miTol(0.0);
    double mvTol(0.0);
    DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);

    // Dump measure data to csv file
    auto dataPath = "/tmp";
    std::stringstream filePath;
    filePath << dataPath << "/MeasureCurrentCmrrEngrModeOnly.csv";
    std::ofstream myFile;
    std::vector<int> channelVec;
    std::vector<double> voltageVec, mVppVec, mVrmsVec;

    double tp(0.0);
    for(int i = 0; i < numTestPoints; i++) {
      tp = startV + i * ((stopV - startV) / (numTestPoints - 1));
      voltageVec.push_back(tp);
    }
    myFile.open(filePath.str());
    myFile << ",";
    for(int index = 0; index < numTestPoints; index++)
        myFile << voltageVec[index] << ",";
    myFile << std::endl;
    myFile.close();

    //int vRng = 6;//100V range
    FloatM1D measureVM1D(viAPins.GetNumPins());
    FloatM1D measureIM1D(viAPins.GetNumPins());
    FloatM2D measureVM2D(viAPins.GetNumPins(), samples);
    FloatM resultM;
    FloatM simM = (float)(0.0);

    FloatM2D cmrrCalculateI(numTestPoints, viAPins.GetNumPins());
    FloatM2D cmrrCalculateV(numTestPoints, viAPins.GetNumPins());
    FloatM1D cmrrCalculateVerify(viAPins.GetNumPins());
    FloatS3D adcPlot(7, viAPins.GetNumPins()+1, numTestPoints);     
    std::stringstream measureIDlogMsg;
    std::stringstream measureVDlogMsg;
    double expectValue(0.0);
    VI.SetBandwidth(viAPins, selectBWRange);
    VI.SetMeasureSamples(viAPins, samples);
    for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
      int chan = (*pinItr).GetBoardChannel() + 1;
      channelVec.push_back(chan);
    }
    for(int iRng = PHX_VI100::MAX_MI_RANGES-1; iRng >= 0; --iRng) {
        if((selectRange != 0) && (VI100_DcvUtil::MIRanges[iRng] != selectRange))
            continue;
        if(VI100_DcvUtil::MIRanges[iRng] == 0.5 || VI100_DcvUtil::MIRanges[iRng] == 0.05 || VI100_DcvUtil::MIRanges[iRng] == 0.000005 || VI100_DcvUtil::MIRanges[iRng] == 0.0000005)
            continue;
        if (VI100_DcvUtil::MIRanges[iRng] > 5e-3) {
          // Change to higher range first, then update IClamps
          VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);        
          VI.SetClampsI(viAPins, 0.015, -0.015);
        }
        else {
          // Update to smaller IClamps first, then change IRange
          VI.SetClampsI(viAPins, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);
          VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);  
        }
        
        for(int testpoint = 0; testpoint < numTestPoints; testpoint++) {
          double vForce(0.0);
            
          if (useDefault)
            vForce = vrfPoints[testpoint];
          else
            vForce = startV + testpoint * ((stopV - startV) / (numTestPoints - 1));
            // Cannot force more than 45V at the 500mA range due to power restrictions
            if(VI100_DcvUtil::MIRanges[iRng] == VI100_DcvUtil::r500mA && vForce > 45) {
              if (dcvMode == DCV::calibrate)
                vForce = 40.5;
              else
                vForce = 45.0;
            }

            // Max Neg voltage is -45V for VI100
            if(vForce < -45) {
              vForce = -45;
            }
            int vppDlogId(10000 + iRng * 1000 + testpoint);
            int vrmsDlogId(20000 + iRng * 1000 + testpoint);
            
            if (VI100_DcvUtil::MIRanges[iRng] > VI100_DcvUtil::r5mA)
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, 0.015, -0.015);
            else if ((VI100_DcvUtil::MIRanges[iRng] < VI100_DcvUtil::r5mA)) {
              // Ramp up in a higher current range for the smallest I Ranges
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
              Cosmos::MicroSecDelay::wait(100000);//100ms delay
              VI.SetClampsI(viAPins, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);
              VI.SetMeasureIRange(viAPins, VI100_DcvUtil::MIRanges[iRng]);              
            }
            else
              VI.Force(viAPins, VI_FORCE_V, vForce, vForce, VI100_DcvUtil::MIRanges[iRng], -VI100_DcvUtil::MIRanges[iRng]);

            VI.Wait(viAPins);
            VI.Gate(viAPins, VI_GATE_ON);
            VI.Wait(viAPins);

#ifdef DEBUG_DELAY
            Cosmos::MicroSecDelay::wait(60000);//30ms delay
#endif
            VI.MeasureVSamples(viAPins, measureVM2D, simM);

            int pinIdx = 0;
            double vpp(0.0);
            double vrms(0.0);
            for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
              int slot = (*pinItr).GetBoardSlot();
              int chan = (*pinItr).GetBoardChannel() + 1;
              vpp = MATH.Max(measureVM2D[SITE_1][pinIdx]) - MATH.Min(measureVM2D[SITE_1][pinIdx]);
              vrms = MATH.Sigma(measureVM2D[SITE_1][pinIdx]);

              //std::cout << "iRng" << iRng << " testpoint" << testpoint << " pinIdx" << pinIdx;
              mVppVec.push_back(vpp);
              mVrmsVec.push_back(vrms);

              measureVDlogMsg.str("");
              measureVDlogMsg << "Force "<< vForce << "V MV " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / mVpp";
              
              expectValue = 0;
              
              if(vForce > 50)
                hiLim = 0.107;
              else if(vForce > 25)
                hiLim = 0.07;
              else if(vForce > 10)
                hiLim = 0.06;
              else if(vForce > -15)
                hiLim = 0.04;
              else if(vForce > -30)
                hiLim = 0.06;
              else
                hiLim = 0.07;
              loLim = -hiLim;
              testPassed &= GenericDlog::DLog(
                vppDlogId,
                slot,
                chan,
                vpp,
                expectValue,
                loLim,
                hiLim,
                DCV::DLOG_SCALE_AUTO,
                DCV::DLOG_UNIT_VOLT,
                measureVDlogMsg.str().c_str(),
                DCV::DlogDefaultPrecision,
                DCV::STDF_RATIO_LINEAR);

              measureVDlogMsg.str("");
              measureVDlogMsg << "Force "<< vForce << "V MV " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / mVrms";
              
              expectValue = 0;
              loLim = -0.035;
              hiLim = 0.035;
              testPassed &= GenericDlog::DLog(
                vrmsDlogId,
                slot,
                chan,
                vrms,
                expectValue,
                loLim,
                hiLim,
                DCV::DLOG_SCALE_AUTO,
                DCV::DLOG_UNIT_VOLT,
                measureVDlogMsg.str().c_str(),
                DCV::DlogDefaultPrecision,
                DCV::STDF_RATIO_LINEAR);
            }
        } // for testpoint
        myFile.open(filePath.str(), fstream::app);
        myFile << "Current Range " << VI100_DcvUtil::MIRanges[iRng] << std::endl;

        for (unsigned int index = 0; index < channelVec.size(); ++index) {
          myFile << channelVec[index] << ",";
          for(int tp = 0; tp < numTestPoints; tp++)
            myFile << mVppVec[tp * channelVec.size() + index] << ",";
          myFile << std::endl;

          myFile << channelVec[index] << ",";
          for(int tp = 0; tp < numTestPoints; tp++)
            myFile << mVrmsVec[tp * channelVec.size() + index] << ",";
          myFile << std::endl;
        }
        myFile.close();
        mVppVec.clear();
        mVrmsVec.clear();
        VI.ForceV(viAPins, 0);
    } // irange loop
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);
    VI.Wait(viAPins);
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
    if (disableCmrrCals){
      // Write calData to Hw
      for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
          VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
          Core::HWContext::ResourcePusher push(hwc, (*sItr));
          calData.adc.miCmrrSlope.writeDataToHw(hwc);
          calData.adc.miCmrrH.writeDataToHw(hwc);
          calData.adc.miCmrrL.writeDataToHw(hwc);
          calData.dac.fiCmrrH.writeDataToHw(hwc);
          calData.dac.fiCmrrL.writeDataToHw(hwc);
        }
      }
    }
    VI.EnableAutomaticRails(viAPins);
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_PA164VoltageStabilitySweep::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;

}
