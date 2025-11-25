//******************************************************************************
//
//  Module : HsioPpmuCalWrapper.cxx
//  Purpose: Source file for HsioPpmuCkWrapper
//
// 20110703 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <iostream>
#include <string.h>

#include "hsioRegistry_cal.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

#include "PpmuVoltageCal.hxx"
#include "PpmuCurrentCal.hxx"
#include "PpmuClampCal.hxx"
#include <HsioSupport.h>

using namespace std;
namespace
{
    bool EnableForceVoltage = false;
    bool EnableMeasureVoltage = false;
    bool EnableVoltageClamp = false;

    template<typename T>
    void LoadParam(T &paramValue, const char * ParamName, T default_value)
    {
        if (!DiagSupportLib::GetCharParameter(ParamName, paramValue))
        {
            paramValue = default_value;
        }
#ifdef DEBUG_PARAM
        cout<< ParamName << "=" << paramValue << endl;
#endif
    }
    // DiagSupportLib::GetCharParameter is not overloaded for float
    void LoadParam(float &paramValue, const char * ParamName, float default_value)
    {
        double tempVal;
        if (DiagSupportLib::GetCharParameter(ParamName, tempVal))
        {
            paramValue = tempVal;
        }
        else
        {
            paramValue = default_value;
        }
#ifdef _DEBUG_
        cout<< ParamName << "=" << paramValue << endl;
#endif
    }
    
    void ReadParams(Opt_struct& Opt)
    {
        LoadParam(EnableForceVoltage, "EnableForceVoltage", false);
        LoadParam(EnableMeasureVoltage, "EnableMeasureVoltage", false);
        LoadParam(Opt.Enable_ForceCurrent_RngA, "EnableForceCurrentRangeA", false);
        LoadParam(Opt.Enable_ForceCurrent_RngB, "EnableForceCurrentRangeB", false);
        LoadParam(Opt.Enable_MeasureCurrent_RngA, "EnableMeasureCurrentRangeA", false);
        LoadParam(Opt.Enable_MeasureCurrent_RngB, "EnableMeasureCurrentRangeB", false);
        LoadParam(Opt.Enable_MeasureCurrent_RngC, "EnableMeasureCurrentRangeC", false);
        LoadParam(EnableVoltageClamp, "EnableVoltageClamp", false);
        LoadParam(Opt.Enable_Current_Clamp_RngA, "EnableCurrentClampRangeA", false);
        LoadParam(Opt.Enable_Current_Clamp_RngB, "EnableCurrentClampRangeB", false);
        
        LoadParam(Opt.FV_high_pt, "FV_high_pt", 3);
        LoadParam(Opt.FV_low_pt , "FV_low_pt", -1);
        LoadParam(Opt.FV_num_pts, "FV_num_pts", 2);
        LoadParam(Opt.MV_high_pt, "MV_high_pt", 3);
        LoadParam(Opt.MV_low_pt, "MV_low_pt", -1);
        LoadParam(Opt.MV_num_pts, "MV_num_pts", 2);
        LoadParam(Opt.FI_rangeA_high_pt, "FI_rangeA_high_pt", 25.6e-3);
        LoadParam(Opt.FI_rangeA_low_pt , "FI_rangeA_low_pt", -25.6e-3);
        LoadParam(Opt.FI_rangeA_num_pts, "FI_rangeA_num_pts", 3);
        LoadParam(Opt.FI_rangeB_high_pt, "FI_rangeB_high_pt", 6.4e-3);
        LoadParam(Opt.FI_rangeB_low_pt , "FI_rangeB_low_pt", -6.4e-3);
        LoadParam(Opt.FI_rangeB_num_pts, "FI_rangeB_num_pts", 3);
        LoadParam(Opt.MI_rangeA_high_pt, "MI_rangeA_high_pt", 25.6e-3);
        LoadParam(Opt.MI_rangeA_low_pt , "MI_rangeA_low_pt", -25.6e-3);
        LoadParam(Opt.MI_rangeA_num_pts, "MI_rangeA_num_pts", 3);
        LoadParam(Opt.MI_rangeB_high_pt, "MI_rangeB_high_pt", 6.4e-3);
        LoadParam(Opt.MI_rangeB_low_pt , "MI_rangeB_low_pt", -6.4e-3);
        LoadParam(Opt.MI_rangeB_num_pts, "MI_rangeB_num_pts", 3);
        LoadParam(Opt.MI_rangeC_high_pt, "MI_rangeC_high_pt", 6.4e-6);
        LoadParam(Opt.MI_rangeC_low_pt , "MI_rangeC_low_pt", -6.4e-6);
        LoadParam(Opt.MI_rangeC_num_pts, "MI_rangeC_num_pts", 3);
        LoadParam(Opt.Vch_high_pt, "Vch_high_pt", 3.0);
        LoadParam(Opt.Vch_low_pt , "Vch_low_pt", 1.5);
        LoadParam(Opt.Vch_num_pts, "Vch_num_pts", 2);
        LoadParam(Opt.Vcl_high_pt, "Vcl_high_pt", 3.0);
        LoadParam(Opt.Vcl_low_pt , "Vcl_low_pt", 0.5);
        LoadParam(Opt.Vcl_num_pts, "Vcl_num_pts", 2);
	LoadParam(Opt.Guardband, "Guardband", 100);
        LoadParam(Opt.ShowErrorAsPercent, "ShowErrorAsPercent", true);
        LoadParam(Opt.GeneratePlotData, "GeneratePlotData", (int)NO_FILE /* or 0*/);
        LoadParam(Opt.SaveCalfile, "SaveCalfile", true);
        LoadParam(Opt.Enable_CMRR_Cal, "Enable_CMRR_Cal", true);
        LoadParam(Opt.resetCalFactors, "resetCalFactors", true); //this is to reset calfactor to nominal before running cal.
    }
}

// ==========================================
// Begin code moved over from TM
// ==========================================
CCV_STATE HSIO_Ppmu_Test(int intPgid)
{
    CCV_STATE overall_result = CCV_PASSED;
    CCV_STATE result;
    
    Opt_struct Opt;
    
    Opt.ExecutionMode = Calibration;
    ReadParams(Opt);
    
    from_dcv_controller dcvData;
    EV_Pgid testPins = EV_Pgid(intPgid);
    dcvData.PinG = &testPins;
    
    HsioPinGroupFilter OnePerSlot(testPins, 5);
    EV_Pgid onePerSlotPins = OnePerSlot.DlogGroup();//contains first pin on each hsio board based on original pingroup(not necessarily the same channel on each card)
    int  numOfHsioSlotsInstalled = onePerSlotPins.NumPins();
    evPinIterator onePinPerSlot(onePerSlotPins);
    
    
    int inst = 0, pinTC = 0;
    EV_Pgid pin;
    
    HsioDCVxferCalDataCal cal_val;
    HsioDCVxferCalDataCal::xferCal res_val;//calfactors
    
    for ( pin = onePinPerSlot.Next(); !onePinPerSlot.Done(); pin = onePinPerSlot.Next() )
    {
        pinTC = pin.GetTCResource();
        inst = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
        cal_val.GetCal(res_val, pin);
        Opt.r32ma_cal_res[inst] = res_val.r32ma;
        Opt.r8ma_cal_res[inst] = res_val.r8ma;
        Opt.r500ua_cal_res[inst] = res_val.r500ua;

    }

    HsioPinGroupFilter AllHsioPins(testPins, 0);//contains all hsio pins
    Opt.test_pins = AllHsioPins.DlogGroup();
    
    PreTestCleanup(Opt.test_pins);//put tester in known state

    if (Opt.test_pins.NumPins() > 0)
    {
        dcvData.type = DcvCheckType; 
        dcvData.registry = localHsioRegistry_cal;
        
        if (EnableForceVoltage)
        {
            dcvData.title = "hsiox_cal: Ppmu Force Voltage";
            PpmuFVCal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
        }
        
        if (EnableMeasureVoltage)
        {
            dcvData.title = "hsiox_cal: Ppmu Measure Voltage";
            PpmuMVCal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }
        
        if (Opt.Enable_ForceCurrent_RngA)
        {
            dcvData.title = "hsiox_cal: Ppmu Force Current RangeA";
            PpmuFICal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }

        if (Opt.Enable_ForceCurrent_RngB)
        {
            dcvData.title = "hsiox_cal: Ppmu Force Current RangeB";
            PpmuFICal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }        

        if (Opt.Enable_MeasureCurrent_RngA)
        {
            dcvData.title = "hsiox_cal: Ppmu Measure Current RangeA";
            PpmuMICal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }
        
        if (Opt.Enable_MeasureCurrent_RngB)
        {
            dcvData.title = "hsiox_cal: Ppmu Measure Current RangeB";
            PpmuMICal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }
        
        if (Opt.Enable_MeasureCurrent_RngC)
        {
            dcvData.title = "hsiox_cal: Ppmu Measure Current RangeC";
            PpmuMICal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }
        
        if (EnableVoltageClamp)
        {
            dcvData.title = "hsiox_cal: Ppmu Voltage Clamp";
            PpmuVoltageClampCal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }
        
        if (Opt.Enable_Current_Clamp_RngA)
        {
            dcvData.title = "hsiox_cal: Ppmu Current Clamp RangeA";
            PpmuCurrentClampCal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }

        if (Opt.Enable_Current_Clamp_RngB)
        {
            dcvData.title = "hsiox_cal: Ppmu Current Clamp RangeB";
            PpmuCurrentClampCal ppmuTest(&dcvData, Opt);
            result = DcvTask::convertStatus(ppmuTest.runDcvTask());
            if (result == CCV_FAILED)
                overall_result = CCV_FAILED;
            
        }
    }
    
    write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
    serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001);
    
    tr_write_int(CBALL, ~0, 0x3, 0);
    tr_write_int(BPMUCFG, ~0, 0x8, 0);//set back to MV mode. Some testmethods require this mode at start. The current measure is setting MI mode on all pins blindly and not restoring.
    tr_write_int(CBALL, ~0, 0x2, 0);

    
    return overall_result;
}
