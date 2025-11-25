
/*************************************************************************\
 * (c) Copyright 2021-, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Cheng Tao Yu
// Module : VI100_ResistorCal.h
// Created: 04/20/2021
// Purpose: For VI100 resistor calibration
//
//
///////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "VI100_ResistorCal.h"
#include "config/phx_vi100/VI100Globals.h"
#include "DcvPmu.h"
#include "include/DcvMeter.h"
#include "include/DCVBase.h"
#include "VI100_Cal_Vrf_TestID_Registry.h"
#include "VI100_DiagUtil.h"
#include "../check/VI100_Check_TestID_Registry.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "cosmos/cosmlib/numeric/EngValue.h"

//#define VI100_DEBUG
//#ifdef VI100_DEBUG
//static int showDebug(1);
//#else
//static int showDebug(0);
//#endif

using namespace std;
using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_VI100;

// ---------------------------------------------------------------------------

namespace
{
    struct ResistorStruct
    {
        double resistor;
        double fiVal1;
        double fiVal2;
        double currentRange;
        DCVMETER_CLASS::DcvMeter::Measure_Range DmmMeasRange;
        DCVMETER_CLASS::DcvMeter::Measure_Range DmmMeasVolRange;
        std::string dMMVRange;
        std::string resLimits;       

        // Constructor
        ResistorStruct(double resistor,
                double fiVal1,
                double fiVal2,
                double currentRange,
                DCVMETER_CLASS::DcvMeter::Measure_Range DmmMeasRange,
                DCVMETER_CLASS::DcvMeter::Measure_Range DmmMeasVolRange,
                std::string dMMVRange,
                std::string resLimits) :
            resistor(resistor),
            fiVal1(fiVal1),
            fiVal2(fiVal2),
            currentRange(currentRange),
            DmmMeasRange(DmmMeasRange),
            DmmMeasVolRange(DmmMeasVolRange),
            dMMVRange(dMMVRange),
            resLimits(resLimits)
        {}
    };

    struct ResistorChkStruct
    {
      double resistor;
      double fiVal1;
      double fiVal2;
      double currentRange;

      // Constructor
      ResistorChkStruct(double resistor,
          double fiVal1,
          double fiVal2,
          double currentRange) :
        resistor(resistor),
        fiVal1(fiVal1),
        fiVal2(fiVal2),
        currentRange(currentRange)
      {}
    };

    
    enum RESISTOR {
        RES1M,
        RES100K,
        RES10K,
        RES1K,
        RES100,
        RES10,
        RES1,
        RES0P5
    };   
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ResistorCal::Execute(const utl_IPinML& iPins)
{
    //VI100 resisotr cal
    PinML pins;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    int dmmAvgs = 1;
    int nplc = 1;    
       
    int dcvMode = 0;
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode != DCV::checker){    
      DiagSupportLib::GetCharParameter("NPLC", nplc);
      DiagSupportLib::GetCharParameter("DmmAvgs", dmmAvgs);
    }

    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(VI100_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int verbose = 0;
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    std::vector<ResistorStruct> resistorStruct = {
        // Resistor      FI Val1    FI Val2    I-Range      DMM Measure Range                           DMM Measure Voltage Range                      DMM MV Range          Limits Range 
        // ----------   --------    --------   ---------    ----------------------------------------    ------------------------------------------     ------------------    --------------------
        {        1e6,     1.0e-6,    9.0e-6,      10e-6,    DCVMETER_CLASS::DcvMeter::DCVM_1M_OHM,      DCVMETER_CLASS::DcvMeter::DCVM_10_V,           "DMM Range:10V",      "ResLimits_1M_Ohm"  },
        {      100e3,    10.0e-6,   90.0e-6,     100e-6,    DCVMETER_CLASS::DcvMeter::DCVM_100K_OHM,    DCVMETER_CLASS::DcvMeter::DCVM_10_V,           "DMM Range:10V",      "ResLimits_100K_Ohm"},
        {       10e3,   100.0e-6,  900.0e-6,       1e-3,    DCVMETER_CLASS::DcvMeter::DCVM_10K_OHM,     DCVMETER_CLASS::DcvMeter::DCVM_10_V,           "DMM Range:10V",      "ResLimits_10K_Ohm" },
        {        1e3,   100.0e-6,  900.0e-6,       1e-3,    DCVMETER_CLASS::DcvMeter::DCVM_1K_OHM,      DCVMETER_CLASS::DcvMeter::DCVM_1_V,            "DMM Range:1V",      "ResLimits_1K_Ohm"  },
        {        100,   100.0e-6,  900.0e-6,       1e-3,    DCVMETER_CLASS::DcvMeter::DCVM_100_OHM,     DCVMETER_CLASS::DcvMeter::DCVM_100_MILLI_V,    "DMM Range:100mV",       "ResLimits_100_Ohm" },
        {         10,   100.0e-6,  900.0e-6,      10e-3,    DCVMETER_CLASS::DcvMeter::DCVM_100_OHM,     DCVMETER_CLASS::DcvMeter::DCVM_100_MILLI_V,    "DMM Range:100mV",       "ResLimits_10_Ohm"  },
        {          1,    10.0e-3,   90.0e-3,     100e-3,    DCVMETER_CLASS::DcvMeter::DCVM_100_OHM,     DCVMETER_CLASS::DcvMeter::DCVM_100_MILLI_V,    "DMM Range:100mV",    "ResLimits_1_Ohm"   },
        {        0.5,    10.0e-3,   90.0e-3,     100e-3,    DCVMETER_CLASS::DcvMeter::DCVM_100_OHM,     DCVMETER_CLASS::DcvMeter::DCVM_100_MILLI_V,    "DMM Range:100mV",    "ResLimits_0.5_Ohm" },
    };
    
    std::vector<ResistorChkStruct> resistorChkStruct = {
        // Resistor      FI Val1    FI Val2    I-Range      
        // ----------   --------    --------   ---------    
        {        1e6,     1.0e-6,    3.6e-6,      10e-6,    },
        {      100e3,    10.0e-6,   36.6e-6,     100e-6,    },
        {       10e3,   100.0e-6,  366.0e-6,       1e-3,    },
        {        1e3,     1.0e-3,   3.66e-3,      10e-3,    },
        {        100,     5.0e-3,   15.0e-3,     100e-3,    },
        {         10,    45.0e-3,   75.0e-3,     100e-3,    },
        {          1,    45.0e-3,   75.0e-3,     100e-3,    },
        {        0.5,    45.0e-3,   75.0e-3,     100e-3,    },
    };
  
    const unsigned int resCount = resistorStruct.size();
    int dbgDLogID = 0;    
    int meaDelay = 2000; // delay 2mS
    // TODO: Need extra delay before measuring with THCTL VMeter
    if (dcvMode == DCV::checker) 
      meaDelay *= 10;

    VI100_DcvUtil::SafeMode(iPins);      

    // iterate per cage. S2S aligns the slots within a cage to each others.
    PinGroupFilter filtGrpBy1(iPins, 1 );
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());	
    CageIPinMLMap::iterator cageItr;
    int segIdx(0); // Segment index
    
    if (dcvMode != DCV::checker){
        // 1.Initialize the DMM
        g_dcv_meter->meter_reset();
    }

    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) 
    {
        int const cageNum((*cageItr).first);
        const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

        // get per slot PinML 
        PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.	
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;

        int thcSlotNum(FIRST_THCTL_SLOT);
        if (cageNum == 1)
            thcSlotNum = SECOND_THCTL_SLOT;
        // Init (thcSlotNum)    
        g_pmu->init(thcSlotNum);

        if(!g_pmu->is_pmu_calibrated(thcSlotNum))
          std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;
            
        // Iterate over slots
        for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) 
        {
            utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot
            UTL::PinML viAPins;
            utl_IPinML viAiPins;              							                 

            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, viAPins, viAiPins);                       				

            for(utl_IPinMLIter pinIter = viAiPins.Begin(); !pinIter.End(); ++pinIter)
            {
                int slot = (*pinIter).GetBoardSlot();
                int chan = (*pinIter).GetBoardChannel() + 1;
                // Store the measurement of 1KOhm(RSDM)
                double measR1K = 0.0;
                double measR100 = 0.0;
                double measR10 = 0.0;
                // Get segment number;
                segIdx = chan / MAX_CHANNELS_PER_SEGMENT;
                PinM srcSelPin = UTL_GetPinMFromPgid((*pinIter).GetPgid());
                utl_IPinML resSeliPin(UTL_GetInternalPinML(srcSelPin));
                
                // Connects the VI100 board cal bus to the backplane calbus.
                VI100_DcvUtil::ConnectCalBusToBackplane(viAiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::CONNECT);
                // Connect the calsegment to the blackplane.
                VI100_DcvUtil::ConnectSegmentCalSwitches(resSeliPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                if (dcvMode != DCV::checker){
                    // Configure DMM in 4W-resistor mode
                    g_dcv_meter->ConnectDVMResistance(slot, true); 

                    // measure R>100 Ohm with DMM
                    // a.   For each resistor				
                    for(unsigned int resindex = 0; resindex < resCount; ++resindex)
                    {
                        if (resistorStruct[resindex].resistor <= 100.0)               
                          if (!verbose) // if verbose mode, check all resistors with DMM RMeas 
                            continue;
                            
                        double resExpected = 0.0, resHiLimit = 0.0, resLowLimit = 0.0;    
                        DiagSupportLib::GetTaskLimits(resistorStruct[resindex].resLimits.c_str(), resExpected, resLowLimit, resHiLimit, 0.0, 0.0, 0.0);
                        
                        double expected = resistorStruct[resindex].resistor * resExpected; 
                        double hiLimit = expected * resHiLimit;
                        double loLimit = expected * resLowLimit;                    								

                        double measResolution(0);
                        DCVMETER_CLASS::DcvMeter::Measure_Rate measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                        switch(resindex) {
                          case RES1M:
                            measResolution = 100;
                            break;
                          case RES100K:
                            measResolution = 10;
                            break;
                          case RES10K:
                            measResolution = 1;
                            break;
                          case RES1K:
                            measResolution = 0.1;
                            break;
                          case RES100:
                          case RES10:
                          case RES1:
                          case RES0P5:
                            measResolution = 0.01;                          
                            break;
                        }
                        if (nplc == 10)
                          measResolution = measResolution/10;

                        VI100_DcvUtil::ConnectVI100CalResistor(resSeliPin, resistorStruct[resindex].resistor, VI100_DcvUtil::CONNECT);                        
                        g_dcv_meter->set_meter_config(
                                DCVMETER_CLASS::DcvMeter::DCVM_FOUR_RES,
                                resistorStruct[resindex].DmmMeasRange,
                                measRate,
                                measResolution );	

                        // Measure resistor value
                        double meas_res;
                        //g_dcv_meter->make_meter_measurement(meas_res, resistorStruct[resindex].resistor);
                        double sum(0);
                        double result(0);
                        for (int i(0); i < dmmAvgs; ++i) {
                          g_dcv_meter->make_meter_measurement(result, resistorStruct[resindex].resistor);     
                          sum += result;
                        }
                        meas_res = sum/dmmAvgs;
                        
                        if (resindex == RES1K)
                            measR1K = meas_res;  
                        
                        bool testPassed = true;
                        bool resCalPassed = true;
                        
                        if (VI100_DcvUtil::isSim())
                            meas_res = expected;
                                               
                        std::ostringstream tname;
                        if (dcvMode == calibrate)
                            tname << "Calibrate Resistor " << std::setprecision(1) << Cosmos::RealValue(expected, " Ohm DMM 4-Wire Resistor Measure");
                        else
                            tname << "Verify Resistor " << std::setprecision(1) << Cosmos::RealValue(expected, " Ohm DMM 4-Wire Resistor Measure");
                            
                        // Datalog the resistance		
                        resCalPassed &= GenericDlog::DLog(
                                    resindex, 
                                    slot, 
                                    chan, 
                                    meas_res,                                     
                                    expected,
                                    loLimit,  
                                    hiLimit, 
                                    DCV::DLOG_SCALE_AUTO, 
                                    DCV::DLOG_UNIT_OHM, 
                                    tname.str().c_str(),
                                    DCV::DlogDefaultPrecision,
                                    DCV::STDF_RATIO_LINEAR);                                       
                                                    
                        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                        if (instr){                             
                            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                
                            if (dcvMode == verify){                        
                                double resVerify = 0.0; 
                                    
                                std::ostringstream vertname;
                                vertname << "Deviation from Cal " << std::setprecision(1) << Cosmos::RealValue(resistorStruct[resindex].resistor, " Ohm");
                                std::ostringstream verLimits;
                                verLimits << "Ver" << resistorStruct[resindex].resLimits.c_str();
                                
                                //Get the resistor value from calfile
                                resVerify = calData.resistor.getElement()[resindex].getD(segIdx);                            
                                double diff(resVerify - meas_res);                             
                                DiagSupportLib::GetTaskLimits(verLimits.str().c_str(), resExpected, resLowLimit, resHiLimit, 0.0, 0.0, 0.0);
                                double expected = resistorStruct[resindex].resistor * resExpected;                            
                                double hiLimit = resistorStruct[resindex].resistor * resHiLimit;
                                double loLimit = resistorStruct[resindex].resistor * resLowLimit;
                                                                
                                if (VI100_DcvUtil::isSim())
                                    diff = expected;                                                                                   
                                
                                // Resistor verify datalog
                                testPassed &= GenericDlog::DLog(
                                        resindex + 100, 
                                        slot, 
                                        chan,                                     
                                        diff,
                                        expected,
                                        loLimit,  
                                        hiLimit, 
                                        DCV::DLOG_SCALE_NONE, 
                                        DCV::DLOG_UNIT_OHM, 
                                        vertname.str().c_str(),
                                        DCV::DlogDefaultPrecision,
                                        DCV::STDF_RATIO_LINEAR);
                            }
                            else if (dcvMode == calibrate){
                                //Write resistor value to calfile
                                if (resCalPassed) {
                                    calData.resistor.accessElement()[resindex].setD(meas_res, segIdx);
                                }
                                else {
                                    testPassed = resCalPassed;
                                }
                            }                         
                        }                        				
                        // disconnect the resistor again
                        VI100_DcvUtil::ConnectVI100CalResistor(resSeliPin, resistorStruct[resindex].resistor, VI100_DcvUtil::DISCONNECT);

                    } // R >= 1kohm
                    // Disconnects the VI100 board cal bus to the backplane calbus.
                    VI100_DcvUtil::ConnectCalBusToBackplane(viAiPins, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
                    // Disconnect the calsegment to the blackplane.
                    VI100_DcvUtil::ConnectSegmentCalSwitches(resSeliPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);

                    g_dcv_meter->DisconnectDVM(slot);
                    TIME.Wait(0.001); // 1 mS
                } // if (dcvMode != DCV::checker)				

                // test Resistors <= 100 using the THCTL FI and DMM MV
                // Configure THCTL in FI-mode
                g_pmu->init(thcSlotNum); //K17
                g_pmu->gate_off(thcSlotNum, 1);                
                    
                if (dcvMode != DCV::checker){					
                    // Connect DMM in MV mode
                    g_dcv_meter->ConnectDVMVoltage(slot);

                    // Close K17
                    // Connect GPMU FI to THCTL CalBus
                    g_pmu->close_relay_cal_bus(thcSlotNum, 1);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", true); // There is a issue of K17 in the BringUp tool.
                    
                    // Set THctl relays to DMM
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLS_N", false); // K45
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHS_N", false); // K46
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false); // K3
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", true); // K41
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", true); // K44
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG",  false); // K1                    

				    
                    // Open THctl relays
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false); // K22
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false); // K23
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false); // K26
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_IHG_BHG_N", false); // K16 
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_GND",  false); // K28
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_GND",  false); // K27
                    //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND",  false); // K29

                    // Open K47, K5 that are closed under close_relay_cal_bus()
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MLF_BLF_N", false); // K47
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MHF_BHF_N", false); // K5

                    // Make sure hi and lo force are not connected directly
                    // Open K2, K42, K43
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false); // K2
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHF_DHF_N", false); // K42
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLF_DLF_N", false); // K43				
                    TIME.Wait(0.001); // 1 mS
                    
                    // Force current with THCTL (known amount of current)
                    // Force 0 mA
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
                } // if (dcvMode != DCV::checker)
                // Resisor check mode
                // Do chk steps 4-7 
                else{					
                    // initialize THCTL meter
                    g_pmu->close_relay_cal_bus(thcSlotNum, 1);
                    g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", true); // There is a issue of K17 in the BringUp tool.
                    // Set THctl relays
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLS_N", false); // K45
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHS_N", false); // K46
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false); // K3
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false); // K41
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false); // K44
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_DHG",  false); // K1                    
                    
                    // Open THctl relays
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHS_BHF",  false); // K22
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_BLF",  false); // K23
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_BLF",  false); // K26
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_IHG_BHG_N", false); // K16 
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLS_GND",  false); // K28
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_GND",  false); // K27
                    //UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHG_GND",  false); // K29

                    // Open K47, K5 that are closed under close_relay_cal_bus()
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MLF_BLF_N", false); // K47
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MHF_BHF_N", false); // K5

                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MLF_GND_N", false); // K8                    

                    // Make sure hi and lo force are not connected directly
                    // Open K2, K42, K43
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_DLF", false); // K2
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHF_DHF_N", false); // K42
                    UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLF_DLF_N", false); // K43				

                    VI100_DcvUtil::ConnectCalBusToBackplane(resSeliPin, VI100_DcvUtil::LF, VI100_DcvUtil::CONNECT);
                    TIME.Wait(0.003); // 3 mS

                    // Program force current with THCTL (known amount of current)
                    // Force 0 mA
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
                }					

                // Connects the VI100 board cal bus to the backplane calbus.
                VI100_DcvUtil::ConnectCalBusToBackplane(resSeliPin, VI100_DcvUtil::HS | VI100_DcvUtil::HF | VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);
                // Connect the calsegment to the blackplane.
                VI100_DcvUtil::ConnectSegmentCalSwitches(resSeliPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);

                if(verbose > 1) std::cout << std::endl << std::endl;
                double diffCurrent = 0.0;               
                // R <= 100ohm
                for(unsigned int resindex = 0; resindex < resCount; ++resindex)
                {
                    if (dcvMode != DCV::checker){
                        if(100.0 < resistorStruct[resindex].resistor)					
                            continue;
                    }						
                    
                    double resExpected = 0.0, resHiLimit = 0.0, resLowLimit = 0.0;
                    DiagSupportLib::GetTaskLimits(resistorStruct[resindex].resLimits.c_str(), resExpected, resLowLimit, resHiLimit, 0.0, 0.0, 0.0);
                    DCVMETER_CLASS::DcvMeter::Measure_Range dMMVRange(resistorStruct[resindex].DmmMeasVolRange);
                    
                    double calRes = resistorStruct[resindex].resistor;
                    double expected = resistorStruct[resindex].resistor * resExpected; 
                 
                    double hiLimit = expected * resHiLimit;
                    double loLimit = expected * resLowLimit;                                           
                    double meas_volt1(0);
                    double meas_volt2(0);
                    double force_curr1(resistorStruct[resindex].fiVal1);
                    double force_curr2(resistorStruct[resindex].fiVal2);
                    if (dcvMode == DCV::checker) {
                      force_curr1 = resistorChkStruct[resindex].fiVal1;
                      force_curr2 = resistorChkStruct[resindex].fiVal2;
                    }

                    bool testPassed = true;
                    
                    // RSDM algorithm for resistor cal and vrf
                    if (dcvMode != DCV::checker) {
                        // Calculate the Cal transfer values for 1k-->100, 100-->10, 10-->1
                        if ((resindex == RES100) || (resindex == RES10) || (resindex == RES1)) {
                            double compRes = 0.0;                        
                            std::string mvRange = "";
                            
                            if(verbose > 1)
                              std::cout << "\n\ncalRes: " << calRes << std::endl;
                            // 100ohm Resistor (Transfer from 1kohm)
                            if (calRes == resistorStruct[RES100].resistor) {
                                compRes = 1000;
                                dMMVRange = DCVMETER_CLASS::DcvMeter::DCVM_1_V;
                                mvRange = "DMM Range:1V";
                                force_curr1 = 100e-6;
                                force_curr2 = 900e-6;
                            }
                            // 10ohm Resistor (Transfer from 100ohm)
                            else if (calRes == resistorStruct[RES10].resistor) {
                                compRes = 100;
                                dMMVRange = DCVMETER_CLASS::DcvMeter::DCVM_1_V;
                                mvRange = "DMM Range:1V";
                                force_curr1 = 1e-3;
                                force_curr2 = 9e-3;
                            }
                            // 1ohm Resistor (Transfer from 10ohm)
                            else if (calRes == resistorStruct[RES1].resistor) {
                              compRes = 10;
                              dMMVRange = DCVMETER_CLASS::DcvMeter::DCVM_1_V;
                              mvRange = "DMM Range:1V";
                              force_curr1 = 10e-3;
                              force_curr2 = 90e-3;
                            }

                            // Configure DMM MV mode
                            if(verbose > 1) std::cout << "dMMVRange: " << dMMVRange << std::endl;
                            //g_dcv_meter->set_meter_config(DCVMETER_CLASS::DcvMeter::DCVM_VOLTS_DC, dMMVRange, DCVMETER_CLASS::DcvMeter::DCVM_NULL_RATE, 1e-5);
                            double measResolution(0);
                            DCVMETER_CLASS::DcvMeter::Measure_Rate measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                            if(dMMVRange == DCVMETER_CLASS::DcvMeter::DCVM_100_MILLI_V) {
                              if(nplc == 1) {
                                // NPLC = 1
                                measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                                measResolution = 1e-5; // 
                              }
                              else if (nplc == 10) {
                                // NPLC = 10
                                measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                                measResolution = 1e-6; 
                              }

                            }
                            else if(dMMVRange == DCVMETER_CLASS::DcvMeter::DCVM_1_V) {
                              if(nplc == 1) {                              
                                // NPLC = 1
                                measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                                measResolution = 1e-4; 
                              }

                              else if (nplc == 10) {
                                // NPLC = 10
                                measRate = DCVMETER_CLASS::DcvMeter::DCVM_NULL_RATE;
                                measResolution = 1e-6; 
                              }
                            }

                            g_dcv_meter->set_meter_config(DCVMETER_CLASS::DcvMeter::DCVM_VOLTS_DC, dMMVRange, measRate, measResolution);
                                
                            // Set VI100 Resistor relay
                            VI100_DcvUtil::ConnectVI100CalResistor(resSeliPin, compRes, VI100_DcvUtil::CONNECT);
                            if(verbose > 1) std::cout << "currentRange"  <<  resistorStruct[resindex].currentRange << std::endl;
                            g_pmu->force(thcSlotNum, 1, 6.0, 16.0, force_curr1, resistorStruct[resindex].currentRange, DcvPmu::ForceCurrent);
                            
                            // Activate DAC value for the force
                            g_pmu->gate_on(thcSlotNum, 1);
                            Cosmos::MicroSecDelay::wait(meaDelay); // 2mS delay
                            
                            // Measure voltage (MV1res)
                            double sum(0);
                            double result(0);
                            for (int i(0); i < dmmAvgs; ++i) {
                              g_dcv_meter->make_meter_measurement(result, force_curr1 * compRes);     
                              sum += result;
                            }
                            meas_volt1 = sum/dmmAvgs;
                                                        
                            if (verbose)
                            {                        
                                double devExpected = force_curr1 * compRes;
                                double devHiLimit = devExpected * 1.1; // Set 10% limit to measured voltage
                                double devLoLimit = devExpected * 0.90; // Set 10% limit to measured voltage
                                std::ostringstream dname;
                                
                                if (calRes > resistorStruct[RES10].resistor) {
                                    dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr1, "A") << " 1KRMeasV1 " << std::setprecision(1) << Cosmos::RealValue(compRes, " Ohm ") << mvRange;
                                  dbgDLogID = resindex * 1000;
                                }
                                else if (calRes > resistorStruct[RES1].resistor){ 
                                  dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr1, "A") << " 100RMeasV1 " << std::setprecision(1) << Cosmos::RealValue(compRes, " Ohm ") << mvRange;
                                  dbgDLogID = resindex * 1000;
                                }
                                else if (calRes > resistorStruct[RES0P5].resistor){
                                  dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr1, "A") << " 10RMeasV1 " << std::setprecision(1) << Cosmos::RealValue(compRes, " Ohm ") << mvRange;
                                  dbgDLogID = resindex * 1000;
                                }
                                
                                if (VI100_DcvUtil::isSim())
                                    meas_volt1 = devExpected;
                            
                                // DMM MV1 datalog
                                testPassed &= GenericDlog::DLog(
                                        dbgDLogID, 
                                        slot, 
                                        chan, 
                                        meas_volt1, 
                                        devExpected,
                                        devLoLimit,  
                                        devHiLimit, 
                                        DLOG_SCALE_AUTO, 
                                        DCV::DLOG_UNIT_VOLT, 
                                        dname.str().c_str(),
                                        DCV::DlogDefaultPrecision,
                                        DCV::STDF_RATIO_LINEAR);
                            }
                        
                            if(verbose > 1) std::cout << "currentRange"  <<  resistorStruct[resindex].currentRange << std::endl;
                            g_pmu->force(thcSlotNum, 1, 6.0, 16.0, force_curr2, resistorStruct[resindex].currentRange, DcvPmu::ForceCurrent);
                            Cosmos::MicroSecDelay::wait(meaDelay); // 2mS delay
 
                            sum = 0;
                            result = 0;
                            for (int i(0); i < dmmAvgs; ++i) {
                              g_dcv_meter->make_meter_measurement(result, force_curr2 * compRes);
                              sum += result;
                            }
                            meas_volt2 = sum/dmmAvgs;
                            
                            if (verbose)
                            {
                                double devExpected = force_curr2 * compRes;
                                double devHiLimit = devExpected * 1.10; // Set 2% limit to measured voltage
                                double devLoLimit = devExpected * 0.90; // Set 2% limit to measured voltage
                                std::ostringstream dname;

                                if (calRes > resistorStruct[RES10].resistor) {
                                  dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr2, "A") << " 1KRMeasV2 " << std::setprecision(1) << Cosmos::RealValue(compRes, " Ohm ") << mvRange;
                                  dbgDLogID = resindex * 1000 + 1;
                                }
                                else if (calRes > resistorStruct[RES1].resistor){ 
                                  dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr2, "A") << " 100RMeasV2 " << std::setprecision(1) << Cosmos::RealValue(compRes, " Ohm ") << mvRange;
                                  dbgDLogID = resindex * 1000 + 2;
                                }
                                else if (calRes > resistorStruct[RES0P5].resistor){
                                  dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr2, "A") << " 10RMeasV2 " << std::setprecision(1) << Cosmos::RealValue(compRes, " Ohm ") << mvRange;
                                  dbgDLogID = resindex * 1000 + 3;
                                }

                                
                                if (VI100_DcvUtil::isSim())
                                    meas_volt2 = devExpected;

                                // DMM MV2 datalog
                                testPassed &= GenericDlog::DLog(
                                        dbgDLogID, 
                                        slot, 
                                        chan, 
                                        meas_volt2, 
                                        devExpected,
                                        devLoLimit,  
                                        devHiLimit, 
                                        DLOG_SCALE_AUTO, 
                                        DCV::DLOG_UNIT_VOLT, 
                                        dname.str().c_str(),
                                        DCV::DlogDefaultPrecision,
                                        DCV::STDF_RATIO_LINEAR);
                            }
                            
                            //double measRes = (meas_volt2 - meas_volt1) / (force_curr2 - force_curr1);
                            double measRes = 0;
                            if (verbose > 1) std::cout << "measRes1: " << measRes << std::endl;
                            
                            if (calRes == resistorStruct[RES100].resistor) 
                              measRes = measR1K;
                            if (calRes == resistorStruct[RES10].resistor) 
                              measRes = measR100;
                            if (calRes == resistorStruct[RES1].resistor) 
                              measRes = measR10;
                                
                            diffCurrent = (meas_volt2 - meas_volt1) / measRes;
                            if(verbose > 1) {
                              std::cout << "meas_volt2: " << meas_volt2 << " meas_volt1: " << meas_volt1 << " measRes:" << measRes << std::endl;
                              std::cout << "diffCurrent = (meas_volt2 - meas_volt1) / measRes" << std::endl;
                              std::cout << "diffCurrent: " << diffCurrent << std::endl;
                            }
                                                    
                            // Force 0A/Gate off 
                            g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
                            g_pmu->gate_off(thcSlotNum, 1);
                            Cosmos::MicroSecDelay::wait(meaDelay);                            
                            // Disconnent resistor
                            VI100_DcvUtil::ConnectVI100CalResistor(resSeliPin, compRes, VI100_DcvUtil::DISCONNECT);                                                
                        } // if ((resindex == RES100) || (resindex == RES1))
                    } // if (dcvMode == DCV::calibrate)

                    // Set VI100 Resistor relay
                    VI100_DcvUtil::ConnectVI100CalResistor(resSeliPin, calRes, VI100_DcvUtil::CONNECT);                    
                    // If checker, connect and use the Channel ADC
                    if (dcvMode == DCV::checker) {
                      VI100_DcvUtil::ConnectChannelSwitches(resSeliPin, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                      VI100_DcvUtil::ConnectKelvinSwitches(resSeliPin, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                      VI.SetMeasureVRange(srcSelPin, 5.0);
                      VI.SetClampsV(srcSelPin, 5, -5);
                      VI.ForceI(srcSelPin, 0.0);
                      VI.Gate(srcSelPin, VI_GATE_ON);
                    }
                    
                    if (dcvMode != DCV::checker) {
                      double measResolution(0);
                      DCVMETER_CLASS::DcvMeter::Measure_Rate measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                      if(resistorStruct[resindex].DmmMeasVolRange == DCVMETER_CLASS::DcvMeter::DCVM_100_MILLI_V) {
                        if(nplc == 1) {
                          // NPLC = 1
                          measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                          measResolution = 1e-5; // NPLC = 1
                        }
                        else if (nplc == 10) {
                          // NPLC = 10
                          measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                          measResolution = 1e-6; // NPLC =10
                        }
                      }
                      else if(resistorStruct[resindex].DmmMeasVolRange == DCVMETER_CLASS::DcvMeter::DCVM_1_V) {
                        if(nplc == 1) {                              
                          // NPLC = 1
                          measRate = DCVMETER_CLASS::DcvMeter::DCVM_SLOW_RATE;
                          measResolution = 1e-4; 
                        }
                        else if (nplc == 10) {
                          // NPLC = 10
                          measRate = DCVMETER_CLASS::DcvMeter::DCVM_NULL_RATE;
                          measResolution = 1e-6; 
                        }
                      }

                      if(verbose > 1) std::cout << "dMMVRange: " << resistorStruct[resindex].DmmMeasVolRange << std::endl;
                      g_dcv_meter->set_meter_config(DCVMETER_CLASS::DcvMeter::DCVM_VOLTS_DC, resistorStruct[resindex].DmmMeasVolRange, measRate, measResolution);
                    }

                    double iRange = (dcvMode != DCV::checker) ? resistorStruct[resindex].currentRange : resistorChkStruct[resindex].currentRange;
                    if(verbose > 1) std::cout << "currentRange"  <<  resistorStruct[resindex].currentRange << std::endl;
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, force_curr1, iRange, DcvPmu::ForceCurrent);

                    // Gate ON
                    // Activate DAC value for the force
                    g_pmu->gate_on(thcSlotNum, 1);
                    Cosmos::MicroSecDelay::wait(meaDelay); // 2mS delay
                                        
                    FloatM1D measureVM1D(1);
                    FloatM simM = 0.0;
                    // Measure vlotage (MV1res)
                    if (dcvMode != DCV::checker) {
                      //g_dcv_meter->make_meter_measurement(meas_volt1, force_curr1 * calRes);
                      double sum = 0;
                      double result = 0;
                      for (int i(0); i < dmmAvgs; ++i) {
                        g_dcv_meter->make_meter_measurement(result, force_curr1 * calRes);
                        sum += result;
                      }
                      meas_volt1 = sum/dmmAvgs;
                    }
                    else {
                        // Measure with THCTL Voltmeter
                        //g_pmu->measure(slot, 1, &meas_volt1);
                      VI.SetMeasureSamples(srcSelPin, 2048);
                      VI.MeasureVAverage(srcSelPin, measureVM1D, simM);
                      meas_volt1 = measureVM1D[SITE_1][0];
                    }
                        
                    if (verbose)
                    {
                        std::ostringstream dname;
                        if (dcvMode != DCV::checker) {
                            dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr1, "A") << " Measv1 " << std::setprecision(1) << Cosmos::RealValue(expected, " Ohm ") << resistorStruct[resindex].dMMVRange;
                        }
                        else {
                            dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr1, "A") << " Measv1 " << std::setprecision(1) << Cosmos::RealValue(calRes, " Ohm ");
                        }
                        
                        double engexpected = force_curr1 * calRes;
                        double enghiLimit = engexpected * 1.10; // Set 10% limit to measured voltage
                        double engloLimit = engexpected * 0.90; // Set 10% limit to measured voltage
                        // TODO: Checker limits need to be re-visited due to
                        // Noise in THCTL VMeter path
                        if (dcvMode == DCV::checker){
                          enghiLimit *= 3;
                          engloLimit /= 3;
                        }
                        
                        if (VI100_DcvUtil::isSim())
                            meas_volt1 = engexpected;
                        dbgDLogID = resindex * 1000 + 200;
                        // GPMU MV1 datalog
                        testPassed &= GenericDlog::DLog(
                                dbgDLogID, 
                                slot, 
                                chan, 
                                meas_volt1, 
                                engexpected,
                                engloLimit,  
                                enghiLimit, 
                                DLOG_SCALE_AUTO, 
                                DCV::DLOG_UNIT_VOLT, 
                                dname.str().c_str(),
                                DCV::DlogDefaultPrecision,
                                DCV::STDF_RATIO_LINEAR);
                    }

                    if(verbose > 1) std::cout << "currentRange"  <<  resistorStruct[resindex].currentRange << std::endl;
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, force_curr2, iRange, DcvPmu::ForceCurrent);
                    Cosmos::MicroSecDelay::wait(meaDelay); // 2mS delay

                    if (dcvMode != DCV::checker){
                      double sum = 0;
                      double result = 0;
                      for (int i(0); i < dmmAvgs; ++i) {
                        g_dcv_meter->make_meter_measurement(result, force_curr2 * calRes);
                        sum += result;
                      }
                      meas_volt2 = sum/dmmAvgs;
                    }
                    else {
                      // Measure with THCTL Voltmeter
                      //g_pmu->measure(slot, 1, &meas_volt2);
                      VI.MeasureVAverage(srcSelPin, measureVM1D, simM);
                      meas_volt2 = measureVM1D[SITE_1][0];
                    }

                    if (verbose)
                    {
                        std::ostringstream dname;
                        if (dcvMode != DCV::checker) {
                            dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr2, "A") << " Measv2 " << std::setprecision(1) << Cosmos::RealValue(expected, " Ohm ") << resistorStruct[resindex].dMMVRange;
                        }
                        else {
                            dname << "FI " << std::setprecision(1) << Cosmos::RealValue(force_curr2, "A") << " Measv2 " << std::setprecision(1) << Cosmos::RealValue(calRes, " Ohm ");
                        }
                        
                        double engexpected = force_curr2 * calRes;
                        double enghiLimit = engexpected * 1.10; // Set 10% limit to measured voltage
                        double engloLimit = engexpected * 0.90; // Set 10% limit to measured voltage
                        // TODO: Checker limits need to be re-visited due to
                        // Noise in THCTL VMeter path
                        if (dcvMode == DCV::checker){
                          enghiLimit *= 3;
                          engloLimit /= 3;
                        }
                        
                        if (VI100_DcvUtil::isSim())
                            meas_volt2 = engexpected;

                        dbgDLogID = resindex * 1000 + 201;
                        // GPMU MV2 datalog
                        testPassed &= GenericDlog::DLog(
                                dbgDLogID, 
                                slot, 
                                chan, 
                                meas_volt2, 
                                engexpected,
                                engloLimit,  
                                enghiLimit, 
                                DLOG_SCALE_AUTO, 
                                DCV::DLOG_UNIT_VOLT, 
                                dname.str().c_str(),
                                DCV::DlogDefaultPrecision,
                                DCV::STDF_RATIO_LINEAR);
                    }

                    double val_res = 0.0;
                    if(dcvMode == calibrate) {
                        val_res = (meas_volt2 - meas_volt1) / diffCurrent;
                        // Store the Resistor Value to use in calculation of deltaI 
                        if (calRes == resistorStruct[RES100].resistor) 
                          measR100 = val_res;
                        if (calRes == resistorStruct[RES10].resistor) 
                          measR10 = val_res;
                    }
                    else
                        val_res = (meas_volt2 - meas_volt1)/(force_curr2 - force_curr1);

                    if(verbose > 1) {
                      std::cout << "meas_volt2: " << meas_volt2  << " meas_volt1: " << meas_volt1 << " diffCurrent: " << diffCurrent << std::endl;
                      std::cout << "val_res = (meas_volt2 - meas_volt1) / diffCurrent;\n";
                      std::cout << "val_res: " << val_res << std::endl;
                    }

                    if (VI100_DcvUtil::isSim())
                        val_res = expected;
                                                                                           
                    std::ostringstream tname;
                    DLOG_SCALE_ENUM scale = DCV::DLOG_SCALE_AUTO;
                    if(dcvMode == checker){
                        tname << "Check Resistor " << std::setprecision(1) << Cosmos::RealValue(calRes, " Ohm THCTL/ADC Measurement");
                        scale = DCV::DLOG_SCALE_AUTO;
                    }
                    else if(dcvMode == calibrate){
                        tname << "Calibrate Resistor " << std::setprecision(1) << Cosmos::RealValue(expected, " Ohm THCTL/DMM 4-Wire Measurement");
                        scale = DCV::DLOG_SCALE_NONE;
                    }
                    else if(dcvMode == verify){
                        tname << "Verify Resistor " << std::setprecision(1) << Cosmos::RealValue(expected, " Ohm THCTL/DMM 4-Wire Measurement");
                        scale = DCV::DLOG_SCALE_NONE;
                    }
                     
                    bool resCalPassed = true; 
                    // Datalog the resistance		
                    resCalPassed &= GenericDlog::DLog(
                            resindex+10000, 
                            slot, 
                            chan, 
                            val_res, 
                            expected,
                            loLimit,  
                            hiLimit, 
                            scale, 
                            DCV::DLOG_UNIT_OHM, 
                            tname.str().c_str(),
                            DCV::DlogDefaultPrecision,
                            DCV::STDF_RATIO_LINEAR);
                                                                                
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    if (instr){                         
                        VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
                                
                        if (dcvMode == verify){
                            double resVerify = 0.0;
                                
                            std::ostringstream vertname;
                            vertname << "Deviation from Cal " << std::setprecision(1) << Cosmos::RealValue(resistorStruct[resindex].resistor, " Ohm");
                            std::ostringstream verLimits;
                            verLimits << "Ver" << resistorStruct[resindex].resLimits.c_str();
                            //Get the resistor value from calfile
                            resVerify = calData.resistor.getElement()[resindex].getD(segIdx);                            
                            double diff(resVerify - val_res);                            ;                             
                            DiagSupportLib::GetTaskLimits(verLimits.str().c_str(), resExpected, resLowLimit, resHiLimit, 0.0, 0.0, 0.0);
                            double expected = resistorStruct[resindex].resistor * resExpected;                            
                            double hiLimit = resistorStruct[resindex].resistor * resHiLimit;
                            double loLimit = resistorStruct[resindex].resistor * resLowLimit;                        
                            
                            if (VI100_DcvUtil::isSim())
                                diff = expected;
                            
                            // Resistor datalog, verify value = mesRes - caldatdRes
                            testPassed &= GenericDlog::DLog(
                                    resindex + 100, 
                                    slot, 
                                    chan,                                     
                                    diff,
                                    expected,
                                    loLimit,  
                                    hiLimit, 
                                    DCV::DLOG_SCALE_NONE, 
                                    DCV::DLOG_UNIT_OHM, 
                                    vertname.str().c_str(),
                                    DCV::DlogDefaultPrecision,
                                    DCV::STDF_RATIO_LINEAR);
                        }
                        else if (dcvMode == calibrate){
                            //Write resistor value to calfile
                            if (resCalPassed) 
                                calData.resistor.accessElement()[resindex].setD(val_res, segIdx);
                            else 
                                testPassed = resCalPassed;
                        }                        
                    }    
                    // Force 0A/Gate off 
                    g_pmu->force(thcSlotNum, 1, 6.0, 16.0, 0.0, 0.1, DcvPmu::ForceCurrent);
                    g_pmu->gate_off(thcSlotNum, 1);
                    Cosmos::MicroSecDelay::wait(meaDelay);    
                    // Disconnect resistor
                    VI100_DcvUtil::ConnectVI100CalResistor(resSeliPin, resistorStruct[resindex].resistor, VI100_DcvUtil::DISCONNECT);                    
                }

                // Open K17
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "IHF_BHF", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BHF_DHF", false); // K3
                g_pmu->open_relay_cal_bus(thcSlotNum, 1);
                TIME.Wait(0.001); // 1 mS

                // Disconnect GPMU FI from THCTL CalBus (IHF_BHF, O_IHG_BHG_N)
                // Open relays K2, K41, K44, K27
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHF_N", false); // K41
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLF_N", false); // K44
                // UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_BLF_GND", false); // K27

                // Open the relays for DMM
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLS_N", false);
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHS_N", false);

                // Open Relays to THCTL VMETER
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MHF_BHF_N", false); // K5
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_MLF_GND_N", false); // K8    
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLS_DLS_N", false); // K45
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHS_DHS_N", false); // K46
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BHF_DHF_N", false); // K42
                UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_BLF_DLF_N", false); // K43		


                if (dcvMode == DCV::checker) {
                  VI.ForceV(srcSelPin, 0);
                  VI.Gate(srcSelPin, VI_GATE_OFF_LOZ);
                  VI100_DcvUtil::ConnectKelvinSwitches(resSeliPin, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                  VI100_DcvUtil::ConnectChannelSwitches(resSeliPin, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                }
                // Disconnects the VI100 board cal bus to the backplane calbus.
                VI100_DcvUtil::ConnectCalBusToBackplane(resSeliPin, VI100_DcvUtil::CALBUS_ALL, VI100_DcvUtil::DISCONNECT);
                // Disconnect the calsegment to the blackplane.
                VI100_DcvUtil::ConnectSegmentCalSwitches(resSeliPin, VI100_DcvUtil::SW_HS_LS | VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
				
                // Disconnect DMM
                if (dcvMode != DCV::checker)
                    g_dcv_meter->DisconnectDVM(slot);
            } // pin iter
        } // slot iter

        // Set GPMU and DMM to default state
        // reinit the gpmu to get it in a default save state
        g_pmu->init(thcSlotNum);
        // Initialize the DMM
        if (dcvMode != DCV::checker)
            g_dcv_meter->meter_reset();
    } // cage iter
    
    return calstatus;
}  

void VI100_ResistorCal::TaskCleanup(const utl_IPinML& iPins)
{
//    if (showDebug)
//        cout << __PRETTY_FUNCTION__ << endl;

//    // Open relays, not yet
}
