//******************************************************************************
//
//  Module : HsioLevelsCkWrapper.cxx
//  Purpose: Source file for HsioLevelsCkWrapper
//
// 20110719 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <iostream>
#include <iterator>
#include <vector>
#include <algorithm>
#include <string>
#include <stdexcept>

#include "hsioRegistry_vrf.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

#include "PpmuVoltageCkVrf.hxx"
#include "PpmuCurrentCkVrf.hxx"
#include "PpmuClampCkVrf.hxx"

#include "HsioDCVxferCalData.hxx"// for XML cal
#include <HsioSupport.h>

using namespace std;
namespace
{

    vector<bool> EnableForceCurrentRangeA;
    vector<bool> EnableForceCurrentRangeB;
    vector<bool> EnableMeasureCurrentRangeA;
    vector<bool> EnableMeasureCurrentRangeB;
    vector<bool> EnableMeasureCurrentRangeC;
    vector<bool> EnableCurrentClampRangeA;
    vector<bool> EnableCurrentClampRangeB;
    vector<bool> EnableCornerRngATest;
    vector<bool> EnableCornerRngBTest;
    vector<bool> EnableForceVoltage;
    vector<bool> EnableMeasureVoltage;
    vector<bool> EnableVoltageClamp;
    vector<bool> EnableVcom;

    int number_of_columns;

    vector<float> FV_high_pt;
    vector<float> FV_low_pt;
    vector<int> FV_num_pts;
    vector<float> MV_high_pt;
    vector<float> MV_low_pt;
    vector<int> MV_num_pts;
    vector<float> FI_rangeA_high_pt;
    vector<float> FI_rangeA_low_pt;
    vector<int> FI_rangeA_num_pts;
    vector<float> FI_rangeB_high_pt;
    vector<float> FI_rangeB_low_pt;
    vector<int> FI_rangeB_num_pts;
    vector<float> MI_rangeA_high_pt;
    vector<float> MI_rangeA_low_pt;
    vector<int> MI_rangeA_num_pts;
    vector<float> MI_rangeB_high_pt;
    vector<float> MI_rangeB_low_pt;
    vector<int> MI_rangeB_num_pts;
    vector<float> MI_rangeC_high_pt;
    vector<float> MI_rangeC_low_pt;
    vector<int> MI_rangeC_num_pts;
    vector<float> Vch_high_pt;
    vector<float> Vch_low_pt;
    vector<int> Vch_num_pts;
    vector<float> Vcl_high_pt;
    vector<float> Vcl_low_pt;
    vector<int> Vcl_num_pts;
    vector<float> I_clamp_rangeA_high_pt;
    vector<float> I_clamp_rangeA_low_pt;
    vector<int> I_clamp_rangeA_num_pts;
    vector<float> I_clamp_rangeB_high_pt;
    vector<float> I_clamp_rangeB_low_pt;
    vector<int> I_clamp_rangeB_num_pts;
    vector<float> Vcom_high_pt;
    vector<float> Vcom_low_pt;
    vector<int> Vcom_num_pts;

    vector<int> Guardband;
    vector<bool> ShowErrorAsPercent;
    vector<int> GeneratePlotData;


    vector<float> Corner_v_start_pt;
    vector<float> Corner_v_stop_pt;
    vector<float> Corner_i_rngA_start_pt;
    vector<float> Corner_i_rngA_stop_pt ;
    vector<float> Corner_i_rngB_start_pt;
    vector<float> Corner_i_rngB_stop_pt;
    vector<int> Corner_i_num_pts;
    vector<int> Corner_v_num_pts;

    // The code of this function was taken from http://oopweb.com/CPP/Documents/CPPHOWTO/Volume/C++Programming-HOWTO-7.html
    void Tokenize(vector<string>& tokens, const string& str, const string& delimiters = ",;| <>")
    {
        // Skip delimiters at beginning.
        string::size_type lastPos = str.find_first_not_of(delimiters, 0);
        // Find first "non-delimiter".
        string::size_type pos     = str.find_first_of(delimiters, lastPos);
        
        while (string::npos != pos || string::npos != lastPos)
        {
            // Found a token, add it to the vector.
            tokens.push_back(str.substr(lastPos, pos - lastPos));
            // Skip delimiters.  Note the "not_of"
            lastPos = str.find_first_not_of(delimiters, pos);
            // Find next "non-delimiter"
            pos = str.find_first_of(delimiters, lastPos);
        }
    }
    
    template<typename T>
    void ParseArgumentArrayStr(vector<T>& param_array, vector<string>& string_param_array, const char * argument_name)
    {
        param_array.clear();
        for(unsigned int i = 0; i< string_param_array.size(); ++i )
        {
            T val = T();
            stringstream str(string_param_array[i]);
            if (str >> val)
            {
                param_array.push_back(val);
            }
            else
            {
                throw invalid_argument((string(argument_name) + " argument array parse error.").c_str());
            }
        }
    };
    
//    template <class T>
//    void display_container( const T& v ) {
//       // display elements
//       std::copy(v.begin(), v.end(), ostream_iterator<typename T::value_type>(cout, "\n"));
//    }

    template<>
    void ParseArgumentArrayStr<bool>(vector<bool>& param_array, vector<string>& string_param_array, const char * argument_name)
    {
        param_array.clear();
        for(unsigned int i = 0; i< string_param_array.size(); ++i )
        {
            
            string val = string_param_array[i];

            transform(val.begin(), val.end(), val.begin(), ::tolower);
            
            if (val == "true" || val == "1" )
            {
                param_array.push_back(true);
            }
            else if (val == "false" || val == "0" )
            {
                param_array.push_back(false);
            }
            else
            {
                throw invalid_argument((string(argument_name) + " argument array parse error.").c_str());
            }
        }	
    };
    
    template<typename T>
    void ReadArrayArgument(vector<T>& param_array, const char * argument_name, int number_of_columns)
    {
        const char * str;
        string str_tmp;

        if (!DiagSupportLib::GetCharParameter(argument_name, str)) //If CharParameter not found, load default
        {
//             throw invalid_argument((string("DiagSupportLib::GetCharParameter can't read ") + 
//                                    argument_name).c_str());
            str_tmp = '0';
            for(int ii = 1; ii < number_of_columns; ii++)
                str_tmp += ",0";
            str = str_tmp.c_str();
        }

        vector<string> string_param_array;

        Tokenize(string_param_array, str);

        if ((signed)string_param_array.size() != number_of_columns)
        {
            throw invalid_argument((string(argument_name) + " array size isn't correct").c_str());
        }
        
        ParseArgumentArrayStr(param_array, string_param_array, argument_name);
    };
    
    bool LoadCommonParams()
    {
        try
        {
            if (!DiagSupportLib::GetCharParameter("number_of_columns", number_of_columns))
            {
                cout<< "number_of_columns can't find."<<endl;
                return false;
            }
            
            if (number_of_columns <= 0)
            {
                cout<< "number_of_columns should be positive number."<<endl;
                return false;
            }
            
            ReadArrayArgument(EnableForceCurrentRangeA, "EnableForceCurrentRangeA", number_of_columns);
            ReadArrayArgument(EnableForceCurrentRangeB, "EnableForceCurrentRangeB", number_of_columns);
            ReadArrayArgument(EnableMeasureCurrentRangeA, "EnableMeasureCurrentRangeA", number_of_columns);
            ReadArrayArgument(EnableMeasureCurrentRangeB, "EnableMeasureCurrentRangeB", number_of_columns);
            ReadArrayArgument(EnableMeasureCurrentRangeC, "EnableMeasureCurrentRangeC", number_of_columns);
            ReadArrayArgument(EnableCurrentClampRangeA, "EnableCurrentClampRangeA", number_of_columns);
            ReadArrayArgument(EnableCurrentClampRangeB, "EnableCurrentClampRangeB", number_of_columns);
            ReadArrayArgument(EnableCornerRngATest, "EnableCornerRngATest", number_of_columns);
            ReadArrayArgument(EnableCornerRngBTest, "EnableCornerRngBTest", number_of_columns);
            ReadArrayArgument(EnableForceVoltage, "EnableForceVoltage", number_of_columns);
            ReadArrayArgument(EnableMeasureVoltage, "EnableMeasureVoltage", number_of_columns);
            ReadArrayArgument(EnableVoltageClamp, "EnableVoltageClamp", number_of_columns);
            ReadArrayArgument(EnableVcom, "EnableVcom", number_of_columns);
            
            ReadArrayArgument(FV_high_pt, "FV_high_pt", number_of_columns);
            ReadArrayArgument(FV_low_pt, "FV_low_pt", number_of_columns);
            ReadArrayArgument(FV_num_pts, "FV_num_pts", number_of_columns);
            ReadArrayArgument(MV_high_pt, "MV_high_pt",  number_of_columns);
            ReadArrayArgument(MV_low_pt, "MV_low_pt",  number_of_columns);
            ReadArrayArgument(MV_num_pts, "MV_num_pts", number_of_columns);
            ReadArrayArgument(FI_rangeA_high_pt, "FI_rangeA_high_pt", number_of_columns);
            ReadArrayArgument(FI_rangeA_low_pt, "FI_rangeA_low_pt", number_of_columns);
            ReadArrayArgument(FI_rangeA_num_pts, "FI_rangeA_num_pts", number_of_columns);
            ReadArrayArgument(FI_rangeB_high_pt, "FI_rangeB_high_pt", number_of_columns);
            ReadArrayArgument(FI_rangeB_low_pt, "FI_rangeB_low_pt", number_of_columns);
            ReadArrayArgument(FI_rangeB_num_pts, "FI_rangeB_num_pts", number_of_columns);
            ReadArrayArgument(MI_rangeA_high_pt, "MI_rangeA_high_pt", number_of_columns);
            ReadArrayArgument(MI_rangeA_low_pt, "MI_rangeA_low_pt", number_of_columns);
            ReadArrayArgument(MI_rangeA_num_pts, "MI_rangeA_num_pts", number_of_columns);
            ReadArrayArgument(MI_rangeB_high_pt, "MI_rangeB_high_pt", number_of_columns);
            ReadArrayArgument(MI_rangeB_low_pt, "MI_rangeB_low_pt", number_of_columns);
            ReadArrayArgument(MI_rangeB_num_pts, "MI_rangeB_num_pts", number_of_columns);
            ReadArrayArgument(MI_rangeC_high_pt, "MI_rangeC_high_pt", number_of_columns);
            ReadArrayArgument(MI_rangeC_low_pt, "MI_rangeC_low_pt", number_of_columns);
            ReadArrayArgument(MI_rangeC_num_pts, "MI_rangeC_num_pts", number_of_columns);
            ReadArrayArgument(Vch_high_pt, "Vch_high_pt", number_of_columns);
            ReadArrayArgument(Vch_low_pt, "Vch_low_pt", number_of_columns);
            ReadArrayArgument(Vch_num_pts, "Vch_num_pts", number_of_columns);
            ReadArrayArgument(Vcl_high_pt, "Vcl_high_pt", number_of_columns);
            ReadArrayArgument(Vcl_low_pt, "Vcl_low_pt", number_of_columns);
            ReadArrayArgument(Vcl_num_pts, "Vcl_num_pts", number_of_columns);
            ReadArrayArgument(I_clamp_rangeA_high_pt, "I_clamp_rangeA_high_pt", number_of_columns);
            ReadArrayArgument(I_clamp_rangeA_low_pt, "I_clamp_rangeA_low_pt", number_of_columns);
            ReadArrayArgument(I_clamp_rangeA_num_pts, "I_clamp_rangeA_num_pts", number_of_columns);
            ReadArrayArgument(I_clamp_rangeB_high_pt, "I_clamp_rangeB_high_pt", number_of_columns);
            ReadArrayArgument(I_clamp_rangeB_low_pt, "I_clamp_rangeB_low_pt", number_of_columns);
            ReadArrayArgument(I_clamp_rangeB_num_pts, "I_clamp_rangeB_num_pts", number_of_columns);
            ReadArrayArgument(Vcom_high_pt, "Vcom_high_pt", number_of_columns);
            ReadArrayArgument(Vcom_low_pt, "Vcom_low_pt", number_of_columns);
            ReadArrayArgument(Vcom_num_pts, "Vcom_num_pts", number_of_columns);
            
            ReadArrayArgument(Guardband, "Guardband", number_of_columns);
            ReadArrayArgument(ShowErrorAsPercent, "ShowErrorAsPercent", number_of_columns);
            ReadArrayArgument(GeneratePlotData, "GeneratePlotData", number_of_columns);
            
            ReadArrayArgument(Corner_v_start_pt, "Corner_v_start_pt", number_of_columns);
            ReadArrayArgument(Corner_v_stop_pt, "Corner_v_stop_pt", number_of_columns);
            ReadArrayArgument(Corner_i_rngA_start_pt, "Corner_i_rngA_start_pt", number_of_columns);
            ReadArrayArgument(Corner_i_rngA_stop_pt , "Corner_i_rngA_stop_pt", number_of_columns);
            ReadArrayArgument(Corner_i_rngB_start_pt, "Corner_i_rngB_start_pt", number_of_columns);
            ReadArrayArgument(Corner_i_rngB_stop_pt, "Corner_i_rngB_stop_pt", number_of_columns);
            ReadArrayArgument(Corner_i_num_pts, "Corner_i_num_pts", number_of_columns);
            ReadArrayArgument(Corner_v_num_pts, "Corner_v_num_pts", number_of_columns);
        }
        catch(invalid_argument &ex)
        {
            cout << ex.what() << endl;
            return false;
        }
        
        return true;
    }

   
}

// ==========================================
// Begin code moved over from TM
// ==========================================
    
CCV_STATE HSIO_Ppmu_Test(int intPgid)
{
    CCV_STATE overall_result = CCV_PASSED;
    CCV_STATE test_result;
    
    if (!LoadCommonParams())
    {
        return CCV_NOT_RUN;
    }

    for (int column = 0; column < number_of_columns; column++)
    {
        Opt_struct Opt;
        
        Opt.ExecutionMode = Verification;
        Opt.FV_high_pt = FV_high_pt[column];
        Opt.FV_low_pt  = FV_low_pt[column];
        Opt.FV_num_pts = FV_num_pts[column];
        Opt.MV_high_pt = MV_high_pt[column];
        Opt.MV_low_pt  = MV_low_pt[column];
        Opt.MV_num_pts = MV_num_pts[column];
        Opt.FI_rangeA_high_pt = FI_rangeA_high_pt[column];
        Opt.FI_rangeA_low_pt  = FI_rangeA_low_pt[column];
        Opt.FI_rangeA_num_pts = FI_rangeA_num_pts[column];
        Opt.FI_rangeB_high_pt = FI_rangeB_high_pt[column];
        Opt.FI_rangeB_low_pt  = FI_rangeB_low_pt[column];
        Opt.FI_rangeB_num_pts = FI_rangeB_num_pts[column];
        Opt.MI_rangeA_high_pt = MI_rangeA_high_pt[column];
        Opt.MI_rangeA_low_pt  = MI_rangeA_low_pt[column];
        Opt.MI_rangeA_num_pts = MI_rangeA_num_pts[column];
        Opt.MI_rangeB_high_pt = MI_rangeB_high_pt[column];
        Opt.MI_rangeB_low_pt  = MI_rangeB_low_pt[column];
        Opt.MI_rangeB_num_pts = MI_rangeB_num_pts[column];
        Opt.MI_rangeC_high_pt = MI_rangeC_high_pt[column];
        Opt.MI_rangeC_low_pt  = MI_rangeC_low_pt[column];
        Opt.MI_rangeC_num_pts = MI_rangeC_num_pts[column];
        Opt.Vch_high_pt = Vch_high_pt[column];
        Opt.Vch_low_pt  = Vch_low_pt[column];
        Opt.Vch_num_pts = Vch_num_pts[column];
        Opt.Vcl_high_pt = Vcl_high_pt[column];
        Opt.Vcl_low_pt  = Vcl_low_pt[column];
        Opt.Vcl_num_pts = Vcl_num_pts[column];
        Opt.I_clamp_rangeA_high_pt = I_clamp_rangeA_high_pt[column];
        Opt.I_clamp_rangeA_low_pt  = I_clamp_rangeA_low_pt[column];
        Opt.I_clamp_rangeA_num_pts = I_clamp_rangeA_num_pts[column];
        Opt.I_clamp_rangeB_high_pt = I_clamp_rangeB_high_pt[column];
        Opt.I_clamp_rangeB_low_pt  = I_clamp_rangeB_low_pt[column];
        Opt.I_clamp_rangeB_num_pts = I_clamp_rangeB_num_pts[column]; 
        Opt.Vcom_high_pt = Vcom_high_pt[column];
        Opt.Vcom_low_pt  = Vcom_low_pt[column];
        Opt.Vcom_num_pts = Vcom_num_pts[column];
        Opt.Enable_ForceCurrent_RngA = EnableForceCurrentRangeA[column];
        Opt.Enable_ForceCurrent_RngB = EnableForceCurrentRangeB[column];
        Opt.Enable_MeasureCurrent_RngA = EnableMeasureCurrentRangeA[column];
        Opt.Enable_MeasureCurrent_RngB = EnableMeasureCurrentRangeB[column];
        Opt.Enable_MeasureCurrent_RngC = EnableMeasureCurrentRangeC[column];
        Opt.Enable_Current_Clamp_RngA = EnableCurrentClampRangeA[column];
        Opt.Enable_Current_Clamp_RngB = EnableCurrentClampRangeB[column];
        Opt.Guardband = Guardband[column];
        Opt.ShowErrorAsPercent = ShowErrorAsPercent[column];
        Opt.GeneratePlotData = GeneratePlotData[column];
        
        Opt.EnableCornerRngATest = EnableCornerRngATest[column];
        Opt.EnableCornerRngBTest = EnableCornerRngBTest[column];
        Opt.Corner_v_start_pt = Corner_v_start_pt[column];
        Opt.Corner_v_stop_pt = Corner_v_stop_pt[column];
        Opt.Corner_i_rngA_start_pt = Corner_i_rngA_start_pt[column];
        Opt.Corner_i_rngA_stop_pt = Corner_i_rngA_stop_pt[column];
        Opt.Corner_i_rngB_start_pt = Corner_i_rngB_start_pt[column];
        Opt.Corner_i_rngB_stop_pt = Corner_i_rngB_stop_pt[column];
        Opt.Corner_i_num_pts = Corner_i_num_pts[column];
        Opt.Corner_v_num_pts = Corner_v_num_pts[column];

        HsioPinGroupFilter OnePerSlot(evc_Pgid(intPgid), 5);
        EV_Pgid onePerSlotPins = OnePerSlot.DlogGroup();//contains first pin on each hsio board based on original pingroup(not necessarily the same channel on each card)
        int  numOfHsioSlotsInstalled = onePerSlotPins.NumPins();
        evPinIterator onePinPerSlot(onePerSlotPins);
        
        int inst = 0, pinTC = 0;
        EV_Pgid pin;
        
        HsioDCVxferCalDataVerify::Load();
        HsioDCVxferCalDataVerify cal_val;
        HsioDCVxferCalDataVerify::xferCal res_val;
        
        onePinPerSlot.Start();
        for ( pin = onePinPerSlot.Next(); !onePinPerSlot.Done(); pin = onePinPerSlot.Next() ) {
            pinTC = pin.GetTCResource();
            inst = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);	
            cal_val.GetCal(res_val, pin);
            Opt.r32ma_cal_res[inst] = res_val.r32ma;
            Opt.r8ma_cal_res[inst] = res_val.r8ma;
            Opt.r500ua_cal_res[inst] = res_val.r500ua;
        }
        
        HsioPinGroupFilter AllHsioPins(EV_Pgid(intPgid), 0);//contains all hsio pins
        Opt.test_pins = AllHsioPins.DlogGroup();
        
        PreTestCleanup(Opt.test_pins);//put tester in known state

        if (Opt.test_pins.NumPins() > 0)
        {
            from_dcv_controller dcvData;
            dcvData.type = DcvVerifyType; 
            dcvData.registry = localHsioRegistry_vrf;

            if (EnableForceVoltage[column])
            {
                dcvData.title = "hsiox_vrf: Ppmu Force Voltage";
                PpmuFVCkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (EnableMeasureVoltage[column])
            {
                dcvData.title = "hsiox_vrf: Ppmu Measure Voltage";
                PpmuMVCkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (Opt.Enable_ForceCurrent_RngA)
            {
                dcvData.title = "hsiox_vrf: Ppmu Force Current RangeA";
                PpmuFICkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (Opt.Enable_ForceCurrent_RngB)
            {
                dcvData.title = "hsiox_vrf: Ppmu Force Current RangeB";
                PpmuFICkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
         
            if (Opt.Enable_MeasureCurrent_RngA)
            {
                dcvData.title = "hsiox_vrf: Ppmu Measure Current RangeA";
                PpmuMICkVrf ppmuTest(&dcvData, Opt);
                test_result =  DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (Opt.Enable_MeasureCurrent_RngB )
            {
                dcvData.title = "hsiox_vrf: Ppmu Measure Current RangeB";
                PpmuMICkVrf ppmuTest(&dcvData, Opt);
                test_result =  DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (Opt.Enable_MeasureCurrent_RngC )
            {
                dcvData.title = "hsiox_vrf: Ppmu Measure Current RangeC";
                PpmuMICkVrf ppmuTest(&dcvData, Opt);
                test_result =  DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (EnableVoltageClamp[column])
            {
                dcvData.title = "hsiox_vrf: Ppmu Voltage Clamp";
                PpmuVClampCkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if ( Opt.Enable_Current_Clamp_RngA)
            {
                dcvData.title = "hsiox_vrf: Ppmu Current Clamp RangeA";
                PpmuIClampCkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (Opt.Enable_Current_Clamp_RngB)
            {
                dcvData.title = "hsiox_vrf: Ppmu Current Clamp RangeB";
                PpmuIClampCkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
            
            if (Opt.EnableCornerRngATest || Opt.EnableCornerRngBTest)
            {
                dcvData.title = "hsiox_vrf: Ppmu Corner";
                PpmuCornerVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }

            if (EnableVcom[column])
            {
                dcvData.title = "hsiox_vrf: Ppmu Vcom Voltage";
                PpmuVcomCkVrf ppmuTest(&dcvData, Opt);
                test_result = DcvTask::convertStatus( ppmuTest.runDcvTask() ) ;
                if (test_result == CCV_FAILED)
                    overall_result = CCV_FAILED;
            }
        }

        write_int(BPMUMON,    Opt.test_pins, 0x9F28); //missing in system reset; TEMPORARY
        
        tr_write_int(CBALL, ~0, 0x3, 0);
        tr_write_int(BPMUCFG, ~0, 0x8, 0);//set back to MV mode. Some testmethods require this mode at start. The current measure is setting MI mode on all pins blindly and not restoring.
        tr_write_int(CBALL, ~0, 0x2, 0);
        serdes_disconnect_pins(Opt.test_pins, EV_SERDES_DCL, 0.001);
        
//         if (Opt.plotData != NULL) delete Opt.plotData;
    }

    return overall_result;
}
