/*************************************************************************\
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_LeakageTest.cpp
//
// Purpose:
// Leakage Check
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_LeakageTest.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "UnisonDiag.h"
#include "dev/PinGroupFilter.h"
#include "DCVBase.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace LTXC::PHX_VI100;

namespace
{
    enum FORCERVOLTAGE {
        FV0V,
        FV0P5V,
        FVCALV
    };
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_LeakageTest::Execute(const utl_IPinML& iPins)
{
    PinML viAPins;
    utl_IPinML viAiPins;

    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);//TODO temporarily, it will remove later

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    
    bool testPassed = true;
    int meaSamples = 0;
    int numOfPins = viAPins.GetNumPins();
    Core::Register &reg(hwc.getRegister());    
    int const shortChMI = 0x4 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE; // Write DBG_PA RNG IRANGE bits to 4
    int const openChMI = 0x0 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE;
    double expected = 0.0;
    double loLimit = 0.0;
    double hiLimit = 0.0;
    double leakFVRng = 0.0;
    double const iRange = VI100_DcvUtil::r500nA;
    double const vRange = VI100_DcvUtil::r100V;
    double const simI = 3e-9; // For simulation, set a small current   
    FloatM1D meaIResultM1D(numOfPins);
    bool useStartMeasure(true);
    bool dumpData(false);
    bool shortAmmeter(false);
    double bandwidth(5000);

    std::stringstream limitName;
    std::stringstream DlogMsg;

    DiagSupportLib::GetCharParameter("Samples", meaSamples);
    DiagSupportLib::GetCharParameter("LeakageFVRng", leakFVRng);
    DiagSupportLib::GetCharParameter("DumpData", dumpData);
    DiagSupportLib::GetCharParameter("ShortAmmeter", shortAmmeter);
    DiagSupportLib::GetCharParameter("Bandwidth", bandwidth);
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    double forceV[] = {0.0, 0.5, leakFVRng};

    //Initialize the VI100
    VI.SetClampsI(viAPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
    VI100_DcvUtil::SafeMode(viAPins);
    VI.SetBandwidth(viAPins, bandwidth);
    //VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

    // Offset Cal:
    // 1.   On all channels, disconnect all switches.
    // 2.   On all channels, short the MI input (by writing DBG_PA_RNG IRANGE bits to 4).
    // 3.   FV (0V, 0.5V,100V) on all channels.
    // 4.   Wait 10ms and MI on all channels and saved data and datalog as MIOffset(0V, 0.5V).
    // 5.   Repeat 3-4 for all Voltage values.
    // 6.   On all channels, set the MI input back to normal (by writing DBG_PA_RNG IRANGE bits to 0 for 500nA range).
    
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    // Disconnect all switches per cage
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) 
    {
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;
        
        VI100_DcvUtil::DisconnectAllTestSwitches(viAiPins, thctlSlotNum);
    }
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL |  VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);        
    

    int dIDlogId = 0;
    int vTestRng = sizeof(forceV)/sizeof(forceV[0]);
    // For multiple slot, store different slot and channel.
    std::map<int,std::map<int,std::map<int,double>>> offsetCalChs;
    VI.Gate(viAPins, VI_GATE_ON);
        
    for (int vRng = 0; vRng < vTestRng; ++vRng) {
        // Skip 0V and 0.5V TPs
        if (vRng < 2) 
          continue;

        limitName.str("");
        if (vRng > 1) 
            limitName << "Leakage_CharPar_offset"; // Force value is an optional value.
        else 
            limitName << "Leakage_" << forceV[vRng] << "V_offset"; // Get limit of FV0V, FV0.5V
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLimit, hiLimit, 0.0, 0.0, 0.0);
        
        VI.InitializeMeasure(viAPins);
        VI.SetBandwidth(viAPins, 40e3);
        VI.SetMeasureIRange(viAPins, 5e-3);        
        VI.SetClampsI(viAPins, 5e-3, -5e-3);
        VI.ForceV(viAPins, forceV[vRng], vRange);
        
        Cosmos::MicroSecDelay::wait(3000); //3mS delay
        VI.SetMeasureIRange(viAPins, 50e-3);
        VI.SetClampsI(viAPins, 20e-3, -20e-3);        
        VI.SetBandwidth(viAPins, bandwidth);

#if 1 
        if (shortAmmeter) {
          // Write DBG_PA RNG IRANGE bits to 4
          for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(SEG1::VIC::DBG_PA_RNG, shortChMI);        
          }  // for segItr
        }
#endif


        //VI.ClearMeasurements(viAPins);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif
        if (useStartMeasure) { 
          VI.ClearMeasurements(viAPins);
          VI.StartMeasure(viAPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50e-3, meaSamples, UTL_VOID);
          VI.ReadMeasureAverage(viAPins, meaIResultM1D, simI);
          if (dumpData) {
            FloatM2D measureISamples(viAPins.GetNumPins(), meaSamples, 0.0);             
            VI.ReadMeasureSamples(viAPins, measureISamples, simI);
            std::stringstream dataPath;
            dataPath << "/tmp/Leakage_Offset_IData.csv"; 
            VI100_DcvUtil::DumpCapture(measureISamples[SITE_1][0], dataPath.str().c_str());  
          }
        }
        else {
          VI.SetMeasureSamples(viAPins, meaSamples);
          VI.MeasureIAverage(viAPins, meaIResultM1D, simI);          
        }

        utl_IPinMLIter pinIter;
        utl_IRWFloatM1DIter offsetLeakM1DIter(meaIResultM1D, pinIter);
        DlogMsg.str("");
        DlogMsg << "Leakage Force " << forceV[vRng] << "V_offset";

        int pinIdx = 0;
        for(pinIter = viAiPins.Begin(); !pinIter.End(); ++pinIter, ++pinIdx) {
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel() + 1;
            
            double offsetLeak(*offsetLeakM1DIter);
            // TODO: Account for the resistor ratio at 50mA to 500nA ranges
            offsetLeak *= 1.0033e-5;

            if(VI100_DcvUtil::isSim()){
                offsetLeak = expected;
            }
            
            offsetCalChs[slot][chan][vRng] = offsetLeak;

            dIDlogId = forceV[vRng]*100+1000;

            // Offset Cal, datalog
            testPassed &= GenericDlog::DLog(
            /* testID    */ dIDlogId,
            /* slot      */ slot,
            /* channel   */ chan,
            /* Actual    */ offsetLeak,
            /* Expected  */ expected,
            /* Low limit */ loLimit,
            /* High limit*/ hiLimit,
            /* Scale     */ DCV::DLOG_SCALE_AUTO,
            /* Uints     */ DCV::DLOG_UNIT_AMP,
            /* Comments  */ DlogMsg.str().c_str(),
            /* Digits    */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);            

        } // pinIter

    } // vTestRng
    
    VI100_DcvUtil::SafeMode(viAPins);    

#if 1 // Disconnect the shortedMI
    if (shortAmmeter) {

      for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);        
        reg.write(SEG1::VIC::DBG_PA_RNG, openChMI);
      }  // for segItr
    }
#endif

    // Leakage at channel to Segment HF Calbus
    // 1.	FV 100V on selected channels.
    // 2.	Close HF_CAL on one channel per segment.
    // 3.	Wait 10ms and MI on selected channels and saved data and datalog as ChHFtoSegCalBus(100V) [RawMeasurement100V - MIOffset100V].
    // 4.	Open HF_CAL on selected channels.
    // 5.	Repeat 2-4 for all channels.

    //VI.ClearMeasurements(viAPins);

    int const pinNumOfSeg = MAX_CHANNELS_PER_BOARD_16; // There are 16 channels for now, it will chagne to 32 finally. 
    for (int viChan = 0; viChan < pinNumOfSeg; ++viChan) {
        utl_IPinML tstiPins;
        PinML tstPins;
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, tstPins, tstiPins, viChan);
        if (tstPins.GetNumPins() == 0)
            continue;
        
        VI100_DcvUtil::SafeMode(viAPins);        
        VI.SetBandwidth(viAPins, bandwidth);
        // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
        VI.SetClampsI(tstPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
        VI.SetMeasureIRange(tstPins, VI100_DcvUtil::r500nA);
        VI100_DcvUtil::ConnectChannelSwitches(tstiPins, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay        
        
        // Need to program all pins since the calbus guard is driven by ch1/ch17
        VI.InitializeMeasure(viAPins);                
        VI.SetBandwidth(viAPins, 40e3);
        VI.SetMeasureIRange(viAPins, 5e-3);        
        VI.SetClampsI(viAPins, 5e-3, -5e-3);
        VI.ForceV(viAPins, forceV[FVCALV], forceV[FVCALV]);

        Cosmos::MicroSecDelay::wait(100000); //100mS delay
        //Cosmos::MicroSecDelay::wait(3000); //100mS delay
        VI.SetClampsI(viAPins, iRange, -iRange);        
        VI.SetMeasureIRange(viAPins, iRange);
        VI.SetBandwidth(viAPins, bandwidth);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif
            
        FloatM1D chHFtoSegM1D;        
        if (useStartMeasure) {
          VI.StartMeasure(tstPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, iRange, meaSamples, UTL_VOID);
          VI.ReadMeasureAverage(tstPins, chHFtoSegM1D, simI);
          if (dumpData) {
            FloatM2D measureISamples(tstPins.GetNumPins(), meaSamples, 0.0);             
            VI.ReadMeasureSamples(tstPins, measureISamples, simI);
            std::stringstream dataPath;
            dataPath << "/tmp/Leakage_HF_IData.csv"; 
            VI100_DcvUtil::DumpCapture(measureISamples[SITE_1][0], dataPath.str().c_str());  
          }
        }
        else {
          VI.SetMeasureSamples(tstPins, meaSamples);
          VI.MeasureIAverage(tstPins, chHFtoSegM1D, simI);          
        }

        
        utl_IPinMLIter pinIter;
        utl_IRWFloatM1DIter chHFLeakM1DIter(chHFtoSegM1D, pinIter);

        int pinIdx = 0;
        for(pinIter = tstiPins.Begin(); !pinIter.End(); ++pinIter, ++pinIdx) {
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel() + 1;
            
            double chHFtoSeg(*chHFLeakM1DIter);
            chHFtoSeg -= offsetCalChs[slot][chan][FVCALV];            
            
            limitName.str("");
            DlogMsg.str("");
            dIDlogId = 2000;
            limitName << "Leakage_CharPar_HF";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLimit, hiLimit, 0.0, 0.0, 0.0);
            DlogMsg << "Force " << forceV[FVCALV] << "V Leakage_HF";

            if(VI100_DcvUtil::isSim()){
                chHFtoSeg = expected;
            }

            // Leakage HF datalog
            testPassed &= GenericDlog::DLog(
            /* testID    */ dIDlogId,
            /* slot      */ slot,
            /* channel   */ chan,
            /* Actual    */ chHFtoSeg,
            /* Expected  */ expected,
            /* Low limit */ loLimit,
            /* High limit*/ hiLimit,
            /* Scale     */ DCV::DLOG_SCALE_AUTO,
            /* Uints     */ DCV::DLOG_UNIT_AMP,
            /* Comments  */ DlogMsg.str().c_str(),
            /* Digits    */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);            
                        
        } // pinIter
        VI100_DcvUtil::SafeMode(viAPins);                
        VI100_DcvUtil::ConnectChannelSwitches(tstiPins, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);

    } // viChan loop

    // Leakage at channel HS LCL:
    // 1.	FV 100V on all channels.
    // 2.	Close HS_LCL on one channel per segment.
    // 3.	Wait 10ms and MI on all channels and saved data and datalog as ChHFtoSegCalBus(100V) [RawMeasurement100V - MIOffset100V].
    // 4.	Open HS_LCL on selected channels.
    // 5.	Repeat 2-4 for all channels.

    //VI.ClearMeasurements(viAPins);
    
    for (int viChan = 0; viChan < pinNumOfSeg; ++viChan) {
        utl_IPinML tstiPins;
        PinML tstPins;
        VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, tstPins, tstiPins, viChan);
        if (tstPins.GetNumPins() == 0)
            continue;
        
        VI100_DcvUtil::SafeMode(viAPins);
        VI100_DcvUtil::ConnectChannelSwitches(tstiPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
        Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay                
        
        VI.InitializeMeasure(viAPins);        
        VI.SetBandwidth(viAPins, 40e3);
        VI.SetMeasureIRange(viAPins, 5e-3);        
        VI.SetClampsI(viAPins, 5e-3, -5e-3);
        VI.ForceV(viAPins, forceV[FVCALV], forceV[FVCALV]);

        Cosmos::MicroSecDelay::wait(100000); //100mS delay
        //Cosmos::MicroSecDelay::wait(3000); //100mS delay
        VI.SetClampsI(viAPins, iRange, -iRange);        
        VI.SetMeasureIRange(viAPins, iRange);
        VI.SetBandwidth(viAPins, bandwidth);

#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay); //3mS delay
#endif
            
        FloatM1D chHStoSegM1D;        
        if (useStartMeasure) {
          VI.StartMeasure(tstPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, iRange, meaSamples, UTL_VOID);
          VI.ReadMeasureAverage(tstPins, chHStoSegM1D, simI);
          if (dumpData) {
            FloatM2D measureISamples(tstPins.GetNumPins(), meaSamples, 0.0);             
            VI.ReadMeasureSamples(tstPins, measureISamples, simI);
            std::stringstream dataPath;
            dataPath << "/tmp/Leakage_HS_IData.csv"; 
            VI100_DcvUtil::DumpCapture(measureISamples[SITE_1][0], dataPath.str().c_str());  
          }
        }
        else {
          VI.SetMeasureSamples(tstPins, meaSamples);
          VI.MeasureIAverage(tstPins, chHStoSegM1D, simI);          
        }
    
        utl_IPinMLIter pinIter;
        utl_IRWFloatM1DIter chHStoSegM1DIter(chHStoSegM1D, pinIter);

        int pinIdx = 0;
        for(pinIter = tstiPins.Begin(); !pinIter.End(); ++pinIter, ++pinIdx) {

            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel() + 1;        
            
            double chHStoSeg(*chHStoSegM1DIter);
            chHStoSeg -= offsetCalChs[slot][chan][FVCALV];
            
            if(VI100_DcvUtil::isSim()){
                chHStoSeg = expected;
            }                
            
            limitName.str("");
            DlogMsg.str("");
            dIDlogId = 3000;
            limitName << "Leakage_CharPar_HS";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expected, loLimit, hiLimit, 0.0, 0.0, 0.0);
            DlogMsg << "Force " << forceV[FVCALV] << "V Leakage_HS";

            if(VI100_DcvUtil::isSim()){
                chHStoSegM1D[SITE_1] = expected;
            }

            // Leakage HS datalog
            testPassed &= GenericDlog::DLog(
            /* testID    */ dIDlogId,
            /* slot      */ slot,
            /* channel   */ chan,
            /* Actual    */ chHStoSeg,
            /* Expected  */ expected,
            /* Low limit */ loLimit,
            /* High limit*/ hiLimit,
            /* Scale     */ DCV::DLOG_SCALE_AUTO,
            /* Uints     */ DCV::DLOG_UNIT_AMP,
            /* Comments  */ DlogMsg.str().c_str(),
            /* Digits    */ DCV::DlogDefaultPrecision,
            /*           */ DCV::STDF_RATIO_LINEAR);            
            
        } // pinIter
        VI100_DcvUtil::SafeMode(viAPins);
        VI100_DcvUtil::ConnectChannelSwitches(tstiPins, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);

    } // viChan loop
    VI100_DcvUtil::SafeMode(viAPins);    
    VI.Gate(viAPins, VI_GATE_OFF_LOZ);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void VI100_LeakageTest::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
  UTL::PinML viAPins;
  utl_IPinML viAiPins;
  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
  Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());              
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());                  
  for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);        
    reg.write(SEG1::VIC::DBG_PA_RNG,  0x0 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE); // Write DBG_PA RNG IRANGE bits to 0
  }  // for segItr
  VI.Initialize(viAPins);
}


