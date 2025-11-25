
/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/


/////////////////////////////////////////////////////////////////////////////////////
/// \file     VIS72_DCV_LIB.cpp
/// \brief    OnLibraryLoad and OnLibraryUnload call for VIS72_DCV_LIB
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include "vis72_brd_chk/vis72_brd_SetupAndCleanUp.h"
#include "vis72_brd_chk/vis72_brd_Power_Overload_chk.h"
#include "vis72_brd_chk/vis72_brd_DPS_PVM_Mux_chk.h"
#include "vis72_brd_chk/vis72_brd_LoopBack_Relay_chk.h"
#include "vis72_brd_chk/vis72_brd_Cal_Resistor_chk.h"
#include "vis72_brd_chk/vis72_brd_Source_Wave_Func_chk.h"
#include "vis72_brd_chk/vis72_brd_CBIT_Bypass_Relay_chk.h"
#include "vis72_brd_chk/vis72_brd_AD5560_Interface_chk.h"
#include "vis72_brd_chk/vis72_brd_PCL_ADC_Interface_chk.h"
#include "vis72_brd_chk/vis72_brd_PVM_ADC_Interface_chk.h"
#include "vis72_brd_chk/vis72_brd_PVM_ADC_Stability_chk.h"
#include "vis72_brd_chk/vis72_brd_DDR2_Interface_chk.h"
#include "vis72_brd_chk/vis72_brd_DPS_ADC_chk.h"
#include "vis72_brd_chk/vis72_brd_PCL_DAC_Level_chk.h"
#include "vis72_brd_chk/vis72_brd_PCL_Alarm_chk.h"
#include "vis72_brd_chk/vis72_brd_DPS_Alarm_chk.h"
#include "vis72_brd_chk/vis72_brd_Read_Temp_Sensors.h"
#include "vis72_brd_chk/vis72_brd_Shadow_Memory_chk.h"
#include "vis72_brd_chk/vis72_brd_DUT_io_chk.h"
#include "vis72_brd_chk/vis72_brd_Port_Expander_Chain_chk.h"
#include "vis72_brd_chk/vis72_brd_TMU_Functional_chk.h"
#include "vis72_brd_chk/vis72_brd_Revision.h"
#include "vis72_brd_chk/vis72_brd_Power_Monitor_chk.h"

#include "vis72_tmu_chk/vis72_TMU_LbW_I_Comp_Acc_dv.h"
#include "vis72_tmu_chk/vis72_TMU_LbW_Vcomp_Acc_dv.h"

#include "vis72_vi_cal/vis72_vi_cal.h"

#include "vis72_vi_vrf/vis72_vi_SetupAndCleanUp.h"
#include "vis72_vi_vrf/vis72_vi_PVM_MV_vrf.h"
#include "vis72_vi_vrf/vis72_vi_PCL_Voltage_Cut_Off_dv.h"
#include "vis72_vi_vrf/vis72_vi_PCL_FI_MI_MV_vrf.h"
#include "vis72_vi_vrf/vis72_vi_PCL_Open_Voltage_vrf.h"
#include "vis72_vi_vrf/vis72_vi_DPS_IClamp_vrf.h"
#include "vis72_vi_vrf/vis72_vi_DPS_FV_MI_vrf.h"
#include "vis72_vi_vrf/vis72_vi_DPS_FV_MV_vrf.h"
#include "vis72_vi_vrf/vis72_vi_Read_Calibration_Values_dv.h"
#include "vis72_vi_vrf/vis72_vi_PVM_Thermal_Sensor_dv.h"
#include "vis72_vi_vrf/vis72_vi_DPS_Gang_vrf.h"
#include "vis72_vi_vrf/vis72_vi_DPS_MI_CMRR_vrf.h"

#include "vis72_vi_dv/vis72_PCL_Ganging_dv.h"
#include "vis72_vi_dv/vis72_DPS_Ganging_dv.h"
#include "vis72_vi_dv/vis72_Chan_Load_dissipation_dv.h"
#include "vis72_vi_dv/vis72_LoadBoard_FV_MV_DUT.h"
#include "vis72_vi_dv/vis72_LoadBoard_DPS_LOS_DGS_dv.h"
#include "vis72_vi_dv/vis72_vi_Loadboard_Resistor_Cal_dv.h"
#include "vis72_vi_dv/vis72_vi_Board_Power_Dissipation_dv.h"
#include "vis72_vi_dv/vis72_DPS_IClamp_recovery_dv.h"
#include "vis72_vi_dv/vis72_Dynamic_Specifications.h"
#include "vis72_vi_dv/vis72_CrossTalk.h"
#include "vis72_vi_dv/vis72_vi_clamp_at_trippoint.h"
#include "vis72_vi_dv/vis72_Noise_Test.h"
#include "vis72_vi_dv/vis72_vi_PCL_CMRR_vrf.h"
#include "vis72_vi_dv/vis72_vi_PCL_at_DUT_vrf.h"
#include "vis72_vi_dv/vis72_vi_DPS_MI_at_DUT_vrf.h"


// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
    // ======================================
    // Checker tasks 
    // ======================================   
    taskFactory.Register<vis72_brd_Setup>("vis72_brd_Setup");
    taskFactory.Register<vis72_brd_CleanUp>("vis72_brd_CleanUp");
    taskFactory.Register<vis72_brd_Revision>("vis72_brd_Revision");
    taskFactory.Register<vis72_brd_Power_Overload_chk>("vis72_brd_Power_Overload_chk");
    taskFactory.Register<vis72_brd_DPS_PVM_Mux_chk>("vis72_brd_DPS_PVM_Mux_chk");
    taskFactory.Register<vis72_brd_LoopBack_Relay_chk>("vis72_brd_LoopBack_Relay_chk");
    taskFactory.Register<vis72_brd_Cal_Resistor_chk>("vis72_brd_Cal_Resistor_chk");
    taskFactory.Register<vis72_brd_Source_Wave_Func_chk>("vis72_brd_Source_Wave_Func_chk");
    taskFactory.Register<vis72_brd_CBIT_Bypass_Relay_chk>("vis72_brd_CBIT_Bypass_Relay_chk");
    taskFactory.Register<vis72_brd_AD5560_Interface_chk>("vis72_brd_AD5560_Interface_chk");
    taskFactory.Register<vis72_brd_PCL_ADC_Interface_chk>("vis72_brd_PCL_ADC_Interface_chk");
    taskFactory.Register<vis72_brd_PVM_ADC_Interface_chk>("vis72_brd_PVM_ADC_Interface_chk");
    taskFactory.Register<vis72_brd_PVM_ADC_Stability_chk>("vis72_brd_PVM_ADC_Stability_chk");
    taskFactory.Register<vis72_brd_DDR2_Interface_chk>("vis72_brd_DDR2_Interface_chk");
    taskFactory.Register<vis72_brd_DPS_ADC_chk>("vis72_brd_DPS_ADC_chk");
    taskFactory.Register<vis72_brd_PCL_DAC_Level_chk>("vis72_brd_PCL_DAC_Level_chk");
    taskFactory.Register<vis72_brd_PCL_Alarm_chk>("vis72_brd_PCL_Alarm_chk");
    taskFactory.Register<vis72_brd_DPS_Alarm_chk>("vis72_brd_DPS_Alarm_chk");
    taskFactory.Register<vis72_brd_Shadow_Memory_chk>("vis72_brd_Shadow_Memory_chk");
    taskFactory.Register<vis72_brd_DUT_io_chk>("vis72_brd_DUT_io_chk");
    taskFactory.Register<vis72_brd_Port_Expander_Chain_chk>("vis72_brd_Port_Expander_Chain_chk");
    taskFactory.Register<vis72_brd_TMU_Functional_chk>("vis72_brd_TMU_Functional_chk");
    taskFactory.Register<vis72_brd_Read_Temp_Sensors>("vis72_brd_Read_Temp_Sensors");
    taskFactory.Register<vis72_brd_Power_Monitor_chk>("vis72_brd_Power_Monitor_chk");
    taskFactory.Register<vis72_vi_DPS_Gang_vrf>("vis72_vi_DPS_Gang_vrf");
    taskFactory.Register<vis72_vi_PVM_Thermal_Sensor_dv>("vis72_brd_Checker_Pvm_Thermal_Sensor_chk");

    taskFactory.Register<vis72_TMU_LbW_I_Comp_Acc_dv>("TMUVerificationTmuLbWICompAcc");
    taskFactory.Register<vis72_TMU_LbW_Vcomp_Acc_dv>("TMUVerificationTmuLbWVCompAcc");

    // ======================================
    // Cal tasks
    // ======================================
    taskFactory.Register<VIS72_VI_cal>("VICalibration");

    // ======================================
    // Verify tasks
    // ====================================== 
    taskFactory.Register<vis72_vi_Setup>("vis72_vi_Setup");
    taskFactory.Register<vis72_vi_CleanUp>("vis72_vi_CleanUp");
    taskFactory.Register<vis72_vi_PCL_Voltage_Cut_Off_dv>("VIVerificationPclVoltageCutOff");
    taskFactory.Register<vis72_vi_PCL_FI_MI_MV_vrf>("VIVerificationPclFIMIMV");
    taskFactory.Register<vis72_vi_PCL_Open_Voltage_vrf>("VIVerificationPclOpenVoltage");
    taskFactory.Register<vis72_vi_DPS_IClamp_vrf>("VIVerificationDpsIClamp");
    taskFactory.Register<vis72_vi_DPS_FV_MI_vrf>("VIVerificationDPSFVMI");
    taskFactory.Register<vis72_vi_DPS_FV_MV_vrf>("VIVerificationDpsFVMV");
    taskFactory.Register<vis72_vi_Read_Calibration_Values_dv>("VIVerificationReadCalibrationValues");
//    taskFactory.Register<vis72_vi_PVM_Thermal_Sensor_dv>("VIVerificationPvmThermalSensor");
    taskFactory.Register<vis72_vi_PVM_MV_vrf>("VIVerificationPvmMV");
    taskFactory.Register<vis72_PCL_Ganging_dv>("VIVerificationPCLGanging");
    taskFactory.Register<vis72_DPS_Ganging_dv>("VIVerificationDPSGanging");
    taskFactory.Register<vis72_Chan_Load_dissipation_dv>("VIVerificationChanLoadDissipation");

    taskFactory.Register<vis72_LoadBoard_FV_MV_DUT>("VIVerificationFVMVAtDut");
    taskFactory.Register<vis72_LoardBoard_DPS_LOS_DGS_dv>("VIVerificationLoadBoardDPSLOSDGS");
    taskFactory.Register<vis72_vi_Loadboard_Resistor_Cal_dv>("VIVerificationLoadboardResistorCal");
    taskFactory.Register<vis72_vi_Board_Power_Dissipation_dv>("VIVerificationBoardPowerDissipation");
    taskFactory.Register<vis72_DPS_IClamp_recovery_dv>("VIVerificationDPSIClampRecovery");
    taskFactory.Register<vis72_Dynamic_Specifications>("VIVerificationDynamicSpecifications");
    taskFactory.Register<vis72_CrossTalk>("VIVerificationCrossTalk");
    taskFactory.Register<vis72_vi_clamp_at_trippoint>("VIVerificationClampAtTrippoint");
    taskFactory.Register<vis72_Noise_Test>("VIVerificationNoiseTest");
    taskFactory.Register<vis72_vi_DPS_MI_CMRR_vrf>("VIVerificationDPSMI_CMRR");
    taskFactory.Register<vis72_vi_PCL_CMRR_vrf>("VIverificationPCLCMRR");
    taskFactory.Register<vis72_vi_PCL_at_DUT_vrf>("VIverificationPCLatDUT");
    taskFactory.Register<vis72_vi_DPS_MI_at_DUT_vrf>("VIverificationDPSMIatDUT");
   // ======================================
   // Common tasks
   // ======================================   

   // ======================================

   // ======================================
   // Factory tasks
   // ======================================   


   //Characterization tasks
 
   // ======================================
    
    return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
    return true;
}
