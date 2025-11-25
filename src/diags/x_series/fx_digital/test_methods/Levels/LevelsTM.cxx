/*****************************************************************************************
  
  Module : LevelsTM.cxx
  Purpose: TestMethod file LevelsTM
  History:
  
 
                   
*****************************************************************************************/
///////////////////////////////////////////////////////////////////////////////////

//      TR_DEBUG bit usage: 

//      LEVELS bits:
//        BIT_0:   Not used
//        BIT_1:   General info
//        BIT_2:   Breakpoints at load of calfactors
//        BIT_3:   Force execution of PPMI FI cal
//        BIT_15:  Use serial PMU measurements instead of PPMU
//        BIT_31:  skip PPMU CMRR Cal

//      STD_CAL bits
//        BIT_31:  save cal factors in simulate mode

////////////////////////////////////////////////////////////////////////////////////

#include "LevelsTM.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "LevelsTM.mid"
#include <rtls_stubs.h> //system_reset
#include <levels_Cal_Comp.hxx>
#include <levels_Cal_DAC.hxx>
#include <levels_Cal_Drive.hxx>
#include <levels_Cal_PGL.hxx>
#include <levels_Cal_SigGuard.hxx>
#include <levels_CkVrf_Comp.hxx>
#include <levels_CkVrf_Drive.hxx>
#include <levels_CkVrf_PGL.hxx>
#include <levels_CkVrf_SigGuard.hxx>
#include <ppmu_Cal.hxx>
#include <ppmu_CkVrf.hxx>

//#if !defined(LTXDIAGS_HXX)
//#include <IDrivers/LTXdiags.hxx>  //For GetIDriverPointer
//#endif
#include <InitTester.h>  //For GetIDriverPointer

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

namespace
{
    int boardType = -1;
    int taskType = 0;
    int taskSelect = 0;
//                                 Cal                   Check                    Verify
//                                  FX   HV   HS   HD
//int Guardband_arg[3][4]       = {{100, 100, 100, 100}, {100, 100, 100, 100}, {100, 100, 100, 100}};
//int PPMU_Guardband_arg[3][4]  = {{100, 100, 100, 100}, {100, 100, 100, 100}, {100, 100, 100, 100}};

//evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray();
    int                                 GuardbandVal(100); 
    int                                 PPMU_GuardbandVal(100);
//                                                   Cal                        Check                           Verify
//                                          FX     HV    HS     HD
    tr_float_t   DVH_high_pt_arg[3][4] = {{  5.0, 18.0,  4.8,  4.8 }, {  5.0,  20.0,  6.5,   6.5  }, {  5.0, 24.0,  6.5,   6.5  }};
    tr_float_t   DVH_low_pt_arg[3][4]  = {{  0.0,  2.0, -0.3, -0.3 }, { -1.0,   2.0, -1.75, -1.75 }, { -1.0, 0.0, -1.75, -1.75 }};
    int          DVH_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 3, 3, 3, 3 }}; 
    tr_float_t   DVL_high_pt_arg[3][4] = {{  5.0, 14.0,  4.8,  4.8 }, {  5.0,  20.0,  6.25,  6.25 }, {  5.0, 20.0,  6.25,  6.25 }};
    tr_float_t   DVL_low_pt_arg[3][4]  = {{  0.0,  0.0, -0.3, -0.3 }, { -1.0,  -1.0, -2.0,  -2.0  }, { -1.0, -1.0, -2.0,  -2.0  }};
    int          DVL_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 3, 3, 3, 3 }};
    boolean      Enable_Driver_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   VTRM_high_pt_arg[3][4] = {{ 5.0, 5.0,  4.8,  4.8 }, {  5.7,  5.7,  6.5,  6.5 }, {  5.7,  5.7,  6.5,  6.5 }};
    tr_float_t   VTRM_low_pt_arg[3][4]  = {{ 0.0, 0.0, -0.3, -0.3 }, { -1.5, -1.0, -2.0, -2.0 }, { -1.5, -1.0, -2.0, -2.0 }};
    int          VTRM_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 3, 3, 3, 3 }};
    boolean      Enable_VTRM_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   HVTRM_high_pt_arg[3][4] = {{ 5.0, 5.0, 5.0, 5.0 }, { 5.0, 5.0, 10.0, 10.0 }, { 5.0, 5.0, 13.0, 13.0 }};
    tr_float_t   HVTRM_low_pt_arg[3][4]  = {{ 0.0, 0.0, 0.0, 0.0 }, { 0.0, 0.0, -1.0, -1.0 }, { 0.0, 0.0, -2.0, -2.0 }};
    int          HVTRM_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 3, 3, 3, 3 }};
    boolean      Enable_HVTRM_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   COMP_high_pt_arg[3][4] = {{ 5.0,  18.0,  4.8,  4.8 }, {  5.0,  20.0,  5.0,  5.0 }, {  5.0, 20.0,  6.5,  6.5 }};
    tr_float_t   COMP_low_pt_arg[3][4]  = {{ 0.0,  -1.0, -0.3, -0.3 }, { -1.0,  -1.0, -1.0, -1.0 }, { -1.0, -1.0, -2.0, -2.0 }};
    int          COMP_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 3, 4, 3, 3 }};
    boolean      Enable_Comparator_arg[4] = { FALSE, FALSE, FALSE, FALSE };
//    boolean      Enable_Diff_Comparator_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   PGL_high_pt_arg[3][4] = {{ 20.0e-3, 13.0e-3, 9.0e-3, 9.0e-3 }, { 20.0e-3, 12.0e-3, 10.0e-3, 10.0e-3 }, { 20.0e-3, 15.0e-3, 10.0e-3, 10.0e-3 }};
    tr_float_t   PGL_low_pt_arg[3][4]  = {{  3.0e-3,  3.0e-3, 2.0e-3, 2.0e-3 }, {  5.0e-3,  3.0e-3,  0.0e-3,  0.0e-3 }, {  5.0e-3,  0.1e-3,  0.0e-3,  0.0e-3 }};
    int          PGL_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 3, 3, 3, 3 }};
    boolean      Enable_PGL_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   VREF_high_pt_arg[3][4] = {{ 5.0,  18.0,  4.8,  4.8 }, {  5.0,  20.0,  6.5,  6.5 }, {  5.0, 20.0,  6.5,  6.5 }};
    tr_float_t   VREF_low_pt_arg[3][4]  = {{ 0.0,   4.0, -0.3, -0.3 }, { -1.0,  -2.0, -2.0, -2.0 }, { -1.0, -2.0, -2.0, -2.0 }};
    int          VREF_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 4, 4, 4, 4 }};

    tr_float_t   TCH_high_pt_arg[3][4] = {{ 5.0, 15.0, 5.0, 5.0 }, { 6.0, 15.0, 6.0, 6.0 }, { 6.0, 15.0, 7.0, 7.0 }};
    tr_float_t   TCH_low_pt_arg[3][4]  = {{ 0.0,  5.0, 0.5, 0.5 }, { 4.0,  2.0, 0.5, 0.5 }, { 4.0,  1.0, 0.0, 0.0 }};
    int          TCH_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};
    tr_float_t   TCL_high_pt_arg[3][4] = {{ 5.0, 10.0,   3.2,  3.2 }, {  2.0, 15.0,  4.5,   4.5  }, {  2.0, 15.0,  4.5,   4.5  }};
    tr_float_t   TCL_low_pt_arg[3][4]  = {{ 0.0,  0.0,  -0.7, -0.7 }, { -2.0, -1.5, -2.25, -2.25 }, { -2.0, -1.5, -2.25, -2.25 }};
    int          TCL_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};
    boolean      Enable_SignalGuard_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   Ppmu_MV_high_pt_arg[3][4] = {{  5.0, 5.0, 5.0, 5.0 }, { 5.0, 15.0, 5.0, 5.0 }, { 5.0, 5.0, 5.0, 5.0 }};
    tr_float_t   Ppmu_MV_low_pt_arg[3][4]  = {{  0.0, 0.0, 0.0, 0.0 }, { 0.0,  0.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0, 0.0 }};
    int          Ppmu_MV_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};
    boolean      Enable_PPMU_Voltage_Measure_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   Ppmu_FV_high_pt_arg[3][4] = {{ 5.0, 5.0, 5.0, 5.0 }, { 5.0, 15.0, 5.0, 5.0 }, { 5.0, 5.0, 5.0, 5.0 }};
    tr_float_t   Ppmu_FV_low_pt_arg[3][4]  = {{ 0.0, 0.0, 0.0, 0.0 }, { 0.0,  0.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0, 0.0 }};
    int          Ppmu_FV_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};
    boolean      Enable_PPMU_Voltage_Force_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   Ppmu_IF_IM_high_pt_arg[3][4]  = {{ 80, 80, 80, 80 }, { 80, 80, 75, 75 }, { 75, 75, 75, 75 }};
    tr_float_t   Ppmu_IF_IM_low_pt_arg[3][4]   = {{ 20, 20, 20, 20 }, { 40, 40, 25, 25 }, { 25, 25, 25, 25 }};
    int          Ppmu_IF_IM_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};
    boolean      Enable_PPMU_Current_Measure_arg[4] = { FALSE, FALSE, FALSE, FALSE };
    boolean      Enable_PPMU_Current_Force_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    tr_float_t   PPCH_high_pt_arg[3][4] = {{ 5.0, 5.0, 5.0, 5.0 }, { 5.0, 14.0, 12.0, 12.0 }, { 5.0, 5.0, 5.0, 5.0 }};
    tr_float_t   PPCH_low_pt_arg[3][4]  = {{ 0.0, 0.0, 0.0, 0.0 }, { 0.0,  2.0, 0.0, 0.0  }, { 0.0,  0.0,  0.0,  0.0 }};
    int          PPCH_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};

    tr_float_t   PPCL_high_pt_arg[3][4] = {{ 5.0, 5.0, 5.0, 5.0 }, { 5.0, 14.0,  6.0,  6.0 }, { 5.0, 5.0,  5.0,  5.0 }};
    tr_float_t   PPCL_low_pt_arg[3][4]  = {{ 0.0, 0.0, 0.0, 0.0 }, { 0.0,  2.0, -1.5, -1.5 }, { 0.0, 0.0, 0.0, 0.0 }};
    int          PPCL_num_points_arg[3][4] = {{ 2, 2, 2, 2 }, { 2, 2, 2, 2 }, { 2, 2, 2, 2 }};
    boolean      Enable_PPMU_Voltage_Clamp_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    boolean      Enable_PPMU_Comparator_arg[4] = { FALSE, FALSE, FALSE, FALSE };

    boolean      EnableResistorCal(FALSE);
    boolean      EnableDAC_Cal(FALSE);
    boolean      SaveCalFile_arg(TRUE);
    boolean      Show_Error_As_Percent(TRUE);
    boolean      EnablePpmuCmrrCal(FALSE); 
    dcv_TM_Exec_Mode    ExecutionMode;
    dcv_PlotDataFormat  GeneratePlotData(NO_FILE);


//__FIX_ME__  This is for levels ONLY - NOT PPMU
//                                                              Cal                                                      Check                                                Verify
//                                                FX           HV            HS            HD
    boolean        Use_Serial_Measure[3][4] = {{ FALSE,        TRUE,         TRUE,         TRUE },         { FALSE,        FALSE,        TRUE,         TRUE,        }, { FALSE,        TRUE,         TRUE,         TRUE }};
    dcv_MeasDevice Serial_Meas_Device[3][4] = {{ MeasUsingPMU, MeasUsingDmm, MeasUsingPMU, MeasUsingPMU }, { MeasUsingPMU, MeasUsingPMU, MeasUsingPMU, MeasUsingPMU }, { MeasUsingPMU, MeasUsingDmm, MeasUsingPMU, MeasUsingPMU }};
//    boolean*                            Enable_DAC_Cal_arg;

   int column;
    int execMode;
    std::string testTitle;
};

void LevelsTM::setupTask(evc_Pgid testPins, int testSel)
{
    PinsUT = testPins;

    DiagSupportLib::GetTaskParameter("TaskSelect", taskSelect, 0);

    //PPMU = 0,
    //DCL = 1,
    DiagSupportLib::GetTaskParameter("TaskType", taskType, 0);

    //Calibration = 0,
    //Checker = 1,
    //Verification = 2
    DiagSupportLib::GetTaskParameter("ExecMode", execMode, 0);
    ExecutionMode = (dcv_TM_Exec_Mode)execMode;

    DiagSupportLib::GetTaskParameter("BoardType", boardType, Pec_FX);
    boardType = (dcv_BoardType)boardType;


   switch(boardType)
   {
   case Pec_FX:  //dcv_PECFX:
       column = 0;
       break;
   case Pec_HV:  //dcv_PECFXHV:
       column = 1;
       break;
   case Pec_HS:  //dcv_PECHS:
       column = 2;
       break;
   case Pec_HD:  //dcv_PECFX2:
       column = 3;
       break;
   default:
       column = 0;
       break;
   }

}
////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////


tm_rslt LevelsTM::Execute(void)
{
   tm_rslt Test_result  = NO_TEST;
   tm_rslt Final_result = NO_TEST;
//   int num_pins = 0
   int calLoop = 0;
   char datastr[1024];
   char calType[32] = {0};
   boolean save_cal_factors    = TRUE;
//   boolean loadboard_status_ok = FALSE;
   DiagCriteriaFlt Logger;
   int numCalLoops = 1;

   dcv_PinFilter     PinFilter;
   
   PecHV_DacInfo DAC_Info;

   int32 thloop = ev_ts->UserConfig.test_head;  //, loop = 0;
   //boolean firstTest = TRUE;

//   StiMeterMan* levelsMeterMan = NULL;
   bool dmmStatus = true;  //Assume OK

   Opt_struct Opt;
   struct EVk_levels_cal_t CResults[MAX_TESTER_PINS_ARRAYSIZE];
   struct EVk_levels_cal_t OldCal[MAX_TESTER_PINS_ARRAYSIZE];

//   EVO_FlowNode *TempNode = ev_RunTime.GetEVOFlowNode ();

   boolean      StoredState = EV_CURTP -> GetSSFlag( );// save current status
   STORED_STATE_OFF;

//   printf("ExecutionMode = %d, column = %d\n", ExecutionMode, column);

   bool tmpBool;

    if (DiagSupportLib::GetCharParameter("Drive", tmpBool))
    { Enable_Driver_arg[column] = tmpBool; }
    else
    { Enable_Driver_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("VTerm", tmpBool))
    { Enable_VTRM_arg[column] = tmpBool; }
    else
    { Enable_VTRM_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("HVTerm", tmpBool))
    { Enable_HVTRM_arg[column] = tmpBool; }
    else
    { Enable_HVTRM_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("Compare", tmpBool))
    { Enable_Comparator_arg[column] = tmpBool; }
    else
    { Enable_Comparator_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("Pgl", tmpBool))
    { Enable_PGL_arg[column] = tmpBool; }
    else
    { Enable_PGL_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("SignalGuard", tmpBool))
    { Enable_SignalGuard_arg[column] = tmpBool; }
    else
    { Enable_SignalGuard_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("PpmuMV", tmpBool))
    { Enable_PPMU_Voltage_Measure_arg[column] = tmpBool; strcpy(calType, "Volt_"); }
    else
    { Enable_PPMU_Voltage_Measure_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("PpmuFV", tmpBool))
    { Enable_PPMU_Voltage_Force_arg[column] = tmpBool; strcpy(calType, "Volt_"); }
    else
    { Enable_PPMU_Voltage_Force_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("ResistorCal", tmpBool))
    { EnableResistorCal = tmpBool; }
    else
    { EnableResistorCal = false; }

    if (DiagSupportLib::GetCharParameter("CMRR", tmpBool))
    { EnablePpmuCmrrCal = tmpBool; }
    else
    { EnablePpmuCmrrCal = false; }

    if (DiagSupportLib::GetCharParameter("PpmuMI", tmpBool))
    { Enable_PPMU_Current_Measure_arg[column] = tmpBool; strcpy(calType, "Current_"); }
    else
    { Enable_PPMU_Current_Measure_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("PpmuFI", tmpBool))
    { Enable_PPMU_Current_Force_arg[column] = tmpBool; strcpy(calType, "Current_"); }
    else
    { Enable_PPMU_Current_Force_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("PpmuVClamp", tmpBool))
    { Enable_PPMU_Voltage_Clamp_arg[column] = tmpBool; strcpy(calType, "Clamp_"); }
    else
    { Enable_PPMU_Voltage_Clamp_arg[column] = false; }

    if (DiagSupportLib::GetCharParameter("DacCal", tmpBool))
    { EnableDAC_Cal = tmpBool; }
    else
    { EnableDAC_Cal = false; }

// for (column = 0; column < NumberOfColumns; column++)
 {
      tm_rslt Column_result  = NO_TEST;
      
      // if (ShowErrorAsPercent)
      //    Logger.set(PercentError); // obsolete


      //Stuff 'Opt' struct with TM input args.
      Opt.vmchk = Enable_PPMU_Voltage_Measure_arg[column];
      Opt.vfchk = Enable_PPMU_Voltage_Force_arg[column];
      Opt.ppmu_guardband = PPMU_GuardbandVal;

      Opt.dvh_high_pt = DVH_high_pt_arg[ExecutionMode][column];
      Opt.dvh_low_pt = DVH_low_pt_arg[ExecutionMode][column];
      Opt.dvh_num_pts = DVH_num_points_arg[ExecutionMode][column];
      Opt.dvl_high_pt = DVL_high_pt_arg[ExecutionMode][column];
      Opt.dvl_low_pt = DVL_low_pt_arg[ExecutionMode][column];
      Opt.dvl_num_pts = DVL_num_points_arg[ExecutionMode][column];
      Opt.comp_high_pt = COMP_high_pt_arg[ExecutionMode][column];
      Opt.comp_low_pt = COMP_low_pt_arg[ExecutionMode][column];
      Opt.comp_num_pts = COMP_num_points_arg[ExecutionMode][column];
      Opt.pgl_high_pt = PGL_high_pt_arg[ExecutionMode][column];
      Opt.pgl_low_pt = PGL_low_pt_arg[ExecutionMode][column];
      Opt.pgl_num_pts = PGL_num_points_arg[ExecutionMode][column];
      Opt.vref_high_pt = VREF_high_pt_arg[ExecutionMode][column];
      Opt.vref_low_pt = VREF_low_pt_arg[ExecutionMode][column];
      Opt.vref_num_pts = VREF_num_points_arg[ExecutionMode][column];
      Opt.vtrm_high_pt = VTRM_high_pt_arg[ExecutionMode][column];
      Opt.vtrm_low_pt = VTRM_low_pt_arg[ExecutionMode][column];
      Opt.vtrm_num_pts = VTRM_num_points_arg[ExecutionMode][column];
      Opt.hvtrm_high_pt = HVTRM_high_pt_arg[ExecutionMode][column];
      Opt.hvtrm_low_pt  = HVTRM_low_pt_arg[ExecutionMode][column];
      Opt.hvtrm_num_pts = HVTRM_num_points_arg[ExecutionMode][column];

      Opt.tch_high_pt = TCH_high_pt_arg[ExecutionMode][column];
      Opt.tch_low_pt = TCH_low_pt_arg[ExecutionMode][column];
      Opt.tch_num_pts = TCH_num_points_arg[ExecutionMode][column];
      Opt.tcl_high_pt = TCL_high_pt_arg[ExecutionMode][column];
      Opt.tcl_low_pt = TCL_low_pt_arg[ExecutionMode][column];
      Opt.tcl_num_pts = TCL_num_points_arg[ExecutionMode][column];

      Opt.ppmu_i_high_pt = Ppmu_IF_IM_high_pt_arg[ExecutionMode][column];
      Opt.ppmu_i_low_pt = Ppmu_IF_IM_low_pt_arg[ExecutionMode][column];
      Opt.ppmu_i_num_pts = Ppmu_IF_IM_num_points_arg[ExecutionMode][column];

      Opt.ppch_high_pt = PPCH_high_pt_arg[ExecutionMode][column];
      Opt.ppch_low_pt = PPCH_low_pt_arg[ExecutionMode][column];
      Opt.ppch_num_pts = PPCH_num_points_arg[ExecutionMode][column];

      Opt.ppcl_high_pt = PPCL_high_pt_arg[ExecutionMode][column];
      Opt.ppcl_low_pt = PPCL_low_pt_arg[ExecutionMode][column];
      Opt.ppcl_num_pts = PPCL_num_points_arg[ExecutionMode][column];

      Opt.ppmu_vm_high_pt = Ppmu_MV_high_pt_arg[ExecutionMode][column];
      Opt.ppmu_vm_low_pt = Ppmu_MV_low_pt_arg[ExecutionMode][column];
      Opt.ppmu_vm_num_pts = Ppmu_MV_num_points_arg[ExecutionMode][column];

      Opt.ppmu_vf_high_pt = Ppmu_FV_high_pt_arg[ExecutionMode][column];
      Opt.ppmu_vf_low_pt = Ppmu_FV_low_pt_arg[ExecutionMode][column];
      Opt.ppmu_vf_num_pts = Ppmu_FV_num_points_arg[ExecutionMode][column];

      Opt.Enable_PPMU_CMRR_Cal = EnablePpmuCmrrCal;
      Opt.Enable_PPMU_IM_Cal = Enable_PPMU_Current_Measure_arg[column];
      Opt.Enable_PPMU_IF_Cal = Enable_PPMU_Current_Force_arg[column];
      Opt.Enable_Resistor_Cal = EnableResistorCal;
      Opt.Execution_Mode = ExecutionMode;
      Opt.generatePlotData = GeneratePlotData;
      Opt.CResultsptr = CResults;
      Opt.OldCalptr = OldCal;
      Opt.guardband  = GuardbandVal;
      Opt.showErrorAsPercent  = Show_Error_As_Percent;
      Opt.boardType = (dcv_BoardType)boardType;
      Opt.useSerialMeas = Use_Serial_Measure[ExecutionMode][column];
      Opt.measInstr = Serial_Meas_Device[ExecutionMode][column];
      Opt.loopCal = FALSE;
      Opt.maxCalLoops = 1;
      Opt.calLoopNum = 0;
      Opt.dacInfo = &DAC_Info;

      if( Opt.boardType == Pec_HV )
         Opt.dvh_dvl_diff = (Opt.Execution_Mode == Verification) ? 1.0 : 3.0;
      else if( Opt.boardType == Pec_FX )
         Opt.dvh_dvl_diff = 300.0e-3;
      else
         Opt.dvh_dvl_diff = 300.0e-3;

       if ( Opt.Execution_Mode != Checker ) {
         Opt.NoRealCalValue = FALSE;
	 if ( (evK_diskloadinit_std_cal(EVk_LEVELS_KEY, Opt.CResultsptr, thloop, FALSE) != 1) ) {  //load cal file from disk
	    Logger.printf("Level cal file not found - default cal factors loaded \n");
	    Opt.NoRealCalValue = TRUE;
	 } else
	    Opt.NoRealCalValue = FALSE;
       }

//      if ( TempNode != NULL ) {
//	 TempNode->PreExec();       // execute all of the test object's entry objects.
//	 EV_Mcl &mcl = TempNode->GetEntryMcl();
//	 mcl.Execute();//Load entry objects   
//      } // end if ...

       const EV_Pgid& tempPinsUT(PinsUT);
       XS_VerifyPinGroup(tempPinsUT);

      switch(execMode)
      {
      case 0:  //cal
	  if (taskType == 0)
	      testTitle = "Calibrate_PPMU_";
	  else
	      testTitle = "Calibrate_Levels_";
	  break;
      case 1:  //checker
	  if (taskType == 0)
	      testTitle = "Check_PPMU_";
	  else
	      testTitle = "Check_Levels_";
	  break;
      case 2:  //verify
	  if (taskType == 0)
	      testTitle = "Verify_PPMU_";
	  else
	      testTitle = "Verify_Levels_";
	  break;
      }
      switch(Opt.boardType)
      {
         case Pec_FX:
	     testTitle += "PECFX";
	     Opt.test_pins = PinFilter.GetFxPins(PinsUT); //Test_pins_arg[column]);
	     numCalLoops = 2;
	     Opt.PPCH_MAX = reg_limits[+PEPPCH+Opt.boardType].max_limit;
	     Opt.PPCL_MIN = reg_limits[+PEPPCL+Opt.boardType].min_limit;
	     break;
         case Pec_HV:
         if (execMode == 0 && taskType == 0) // PPMU Calibration
             testTitle += calType;
	     testTitle += "PECHV";
	     Opt.test_pins = PinFilter.GetHvPins(PinsUT); //Test_pins_arg[column]);
	     //	 write_int(PERLY, Opt.test_pins, 0x8000);//open DUT relay(PECHV) - should only need to do this once at start of test method.
	     numCalLoops = 1;
	     Opt.PPCH_MAX = reg_limits[+PEPPCH+Opt.boardType].max_limit;
	     Opt.PPCL_MIN = reg_limits[+PEPPCL+Opt.boardType].min_limit;
	     break;
         case Pec_HS:
	     testTitle += "PECHS";
	     Opt.test_pins = PinFilter.GetHsPins(PinsUT); //Test_pins_arg[column]);
	     numCalLoops = 1;
	     Opt.PPCH_MAX = reg_limits[+PEPPCH+Opt.boardType].max_limit;
	     Opt.PPCL_MIN = reg_limits[+PEPPCL+Opt.boardType].min_limit;
	     break;
         case Pec_HD:
	     testTitle += "PECHD";
	     Opt.test_pins = PinFilter.GetHdPins(PinsUT); //Test_pins_arg[column]);
	     Opt.PPCH_MAX = reg_limits[+PEPPCH+Opt.boardType-1].max_limit;
	     Opt.PPCL_MIN = reg_limits[+PEPPCL+Opt.boardType-1].min_limit;
	     numCalLoops = 1;
	     break;
      }

      // Changeable data setting
      if (taskType == 0) // PPMU
      {
          if (ExecutionMode == Calibration) // PPMU Calibration
          {
              Opt.useSerialMeas = FALSE;
              if (Opt.boardType == Pec_HV)
              {
                  Opt.measInstr = MeasUsingPMU;
                  if (Enable_PPMU_Current_Measure_arg[column] || Enable_PPMU_Current_Force_arg[column]) // Current Measure or Force Calibration
                      Opt.ppmu_i_low_pt = 40.0;
                  if (Enable_PPMU_Voltage_Clamp_arg[column]) // Voltage Clamp Calibration
                  {
                      Opt.ppch_high_pt = 14.0;
                      Opt.ppch_low_pt = 2.0;
                      Opt.ppcl_high_pt = 14.0;
                  }
                  if (Enable_PPMU_Voltage_Measure_arg[column] || Enable_PPMU_Voltage_Force_arg[column]) // Voltage Measure or Force Calibration
                  {
                      Opt.ppmu_vm_high_pt = 15.0;
                      Opt.ppmu_vm_low_pt = -2.0;
                      Opt.ppmu_vf_high_pt = 20.0;
                      Opt.ppmu_vf_low_pt = -2.0;
                  }
              }
              else
                  if (Opt.boardType == Pec_FX)
                  {
                      Opt.ppmu_i_low_pt = 40.0;
                      Opt.ppmu_vm_high_pt = 5.02;
                      Opt.ppmu_vm_low_pt = -0.02;
                  }
                  else
                  {
                      Opt.ppmu_vm_high_pt = 12.0;
                      Opt.ppmu_vf_high_pt = 12.0;
                  }
          }
          else if (ExecutionMode == Verification) // PPMU Verification
          {
              if (Opt.boardType == Pec_FX)
              {
                  Opt.ppmu_i_high_pt = 80.0;
                  Opt.ppmu_i_low_pt = 40.0;
              }
              else
              {
                  Opt.ppmu_vm_low_pt = -2.0;
                  Opt.ppmu_vf_low_pt = -2.0;
                  Opt.useSerialMeas = FALSE;
                  if (Opt.boardType == Pec_HV)
                  {
                      Opt.ppmu_vm_high_pt = 24.0;
                      Opt.ppmu_vm_num_pts = 5;
                      Opt.ppmu_vf_high_pt = 24.0;
                      Opt.ppmu_i_high_pt = 80.0;
                      Opt.ppmu_i_low_pt = 40.0;
                      Opt.ppch_high_pt = 1.0;
                      Opt.ppch_low_pt = 20.0;
                      Opt.ppcl_high_pt = -1.5;
                      Opt.ppcl_low_pt = 17.5;
                      Opt.measInstr = MeasUsingPMU;
                  }
                  else
                  {
                      Opt.ppmu_vm_high_pt = 13.0;
                      Opt.ppmu_vf_high_pt = 13.0;
                      Opt.ppmu_i_high_pt = 100.0;
                      Opt.ppmu_i_low_pt = 0.0;
                      Opt.ppch_high_pt = 13.25;
                      Opt.ppch_low_pt = -1.75;
                      Opt.ppcl_high_pt = 12.75;
                      Opt.ppcl_low_pt = -2.25;
                  }
              }
          }
      }

      // don't run if no pins are configured
      if (Opt.test_pins.NumPins() > 0)
      {
	  sprintf(datastr, testTitle.c_str());  //EV_NS(evc_RunTime::GetTestColTitle(column)));
//         if (Opt.useSerialMeas)
//         {
//            strcat(datastr, " (Serial measure using");
//            if (Opt.measInstr == MeasUsingDmm)
//               strcat(datastr, " DMM)");
//            else
//               strcat(datastr, " PMU)");
//         }
         Logger.displayTestTitle(EV_NS(datastr));

         //SPR 119770 -mpb-  Add code to check DMM status and initialize if need be.
         if (EVt_CONNECTED_TO_TESTER)
         {
            //If we're running calibration or any ck/cal/vrf on non PECFX and the
            //DMM object is NULL and has not yet been attempted to be initialized
            //then we need to initialize the DMM object and set up the DMM itself.
            if (((Opt.Execution_Mode == Calibration) || (Opt.boardType != Pec_FX)) && (dmmStatus == true))
            {
               //Try to get a pointer to the DMM
               dmmStatus =  g_dcv_meter->meter_reset();
            }
    
         //If no DMM
         if (((Opt.Execution_Mode == Calibration) || (Opt.boardType == Pec_HV)) && (dmmStatus == false))
         {
            printf("-F- DMM not found!!!!! ");
            if (Opt.Execution_Mode == Calibration)
               printf("Cannot run calibation!!!!!\n");
            else if (Opt.boardType == Pec_HV)
            {
               printf("Cannot run PECHV ");
               if (Opt.Execution_Mode == Checker)
                  printf("checker!!!!!\n");
               else if (Opt.Execution_Mode == Verification)
                  printf("verification!!!!!\n");
            }
            Final_result = Column_result = FAIL;
	    return((tm_rslt)FALSE);
//            continue;  //Don't run anything else in this column
         }
         }  //if (EVt_CONNECTED_TO_TESTER)


//          if (firstTest)
         if (FALSE)
         {
            printf("Running system_reset\n");
            system_reset((ev_RTLS_sys_resources)(RESET_DCV));
            EVt_delay (400e-3, "", __FILE__, __LINE__);
            //firstTest = FALSE;
         }

         if ( Opt.Execution_Mode == Calibration )
         {
            EV_Pgid pin;
            int32 pin_index, pinTC;
            int32 brdnum;
            reg_names BdIDReg = ev_name_to_reg_name("PEXBID");
            for (pin_index = 0; pin_index < Opt.test_pins.NumPins(); pin_index++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

               pin = Opt.test_pins.GetPgid(pin_index);
               pinTC = pin.GetTCNum();
               brdnum = pinTC / 16;

               if (!EVt_CONNECTED_TO_TESTER)
                  Opt.CResultsptr[pinTC].serialNum = 11280000 + (brdnum * 2);
               else
                  Opt.CResultsptr[pinTC].serialNum = ev_ts->GetBdSerialNum(BdIDReg, ~0, brdnum);
            }

         }

	 if(Opt.boardType == Pec_HV)
	    write_int(PPBUG, Opt.test_pins, 0x81100000);//set multiplexor delay(PECHV)

////*******************************************************************////
////***********      PPMU Voltage Measure Check/Cal/Verify  ***********////
////*******************************************************************////
         if ( Enable_PPMU_Voltage_Measure_arg[column] || Enable_PPMU_Voltage_Force_arg[column] )
         {
            if ( Opt.Execution_Mode == Calibration )
            {
               for ( calLoop = 0; calLoop < 1; calLoop++ ) //multipass not needed for measure functions
 	       {
 		  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;

		  if ( Enable_PPMU_Voltage_Measure_arg[column])
                  {
                     Test_result = PpmuVoltageMeasCal(Opt);

                     if ( Column_result != FAIL )
                        Column_result = Test_result;
                  }

 	       }
            }
            else
            {
                  Test_result = PpmuVoltageTest(Opt);
                  if ( Column_result != FAIL )
                     Column_result = Test_result;
            } 
         }

////*******************************************************************////
////***********    PECHV Central DAC Calibration    ******************////
////*******************************************************************////
         if ((Opt.Execution_Mode == Calibration) && (EnableDAC_Cal) && (Opt.boardType == Pec_HV))
         {
            Test_result = CalPECHV_DACs(Opt);
            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }

////*******************************************************************////
////************      PPMU Voltage Force Calibration    ***************////
////*******************************************************************////
         if ( Enable_PPMU_Voltage_Force_arg[column])
         {
            if ( Opt.Execution_Mode == Calibration )
            {
	       if(  Opt.boardType == Pec_HV )
		  numCalLoops = 2;

               for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
 	       {
 		  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
                  Test_result = PpmuVoltageForceCal(Opt);

                  if ( Column_result != FAIL )
                     Column_result = Test_result;
 	       }
            }
         }

////*******************************************************************////
////***********    PPMU Cal Resistors Calibration    ******************////
////*******************************************************************////

         if ( EnableResistorCal && (Opt.Execution_Mode == Calibration ))
         {
            Opt.calLoopNum = 0;
	    Opt.resetCalFactors = TRUE;
            Test_result = PpmuResCal(Opt);
            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }//end if( Enable_Resistor_cal )      


////*******************************************************************////
////***********      PPMU Current Tests             *******************////
////*******************************************************************////

         if ( Enable_PPMU_Current_Measure_arg[column] || Enable_PPMU_Current_Force_arg[column] )
         {
            if ( Opt.Execution_Mode == Calibration )
            {
               for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
                  Opt.calLoopNum = calLoop;
                  Test_result =  PpmuICal(Opt);
                  if ( Column_result != FAIL )
                     Column_result =  Test_result;
               }
            }
            else
            {
               if ( Enable_PPMU_Current_Measure_arg[column] )
               {
		     Test_result =  PpmuImTest(Opt);
		     if ( Column_result != FAIL )
			Column_result =  Test_result;
               }
               if ( Enable_PPMU_Current_Force_arg[column] )
               {
                  Test_result =  PpmuIfTest(Opt);
                  if ( Column_result != FAIL )
                     Column_result =  Test_result;	      
               }
            }
         }

////*******************************************************************////
////***********      PPMU Comparator Tests          *******************////
////*******************************************************************////

         if ( Enable_PPMU_Comparator_arg[column] )
         {
	    //            Test_result = PpmuCompare(Opt);
            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }

////*******************************************************************////
////***********      PPMU Clamp Calibration         *******************////
////*******************************************************************////

         if ( Enable_PPMU_Voltage_Clamp_arg[column] )
         {
            if ( Opt.Execution_Mode == Calibration )
            {
               for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
                  Opt.calLoopNum = calLoop;
                  Test_result =  PpmuClampCal(Opt);
                  if ( Column_result != FAIL )
                     Column_result =  Test_result;
               }
            }
            else
            {
               Test_result =  PpmuClampTest(Opt);
               if ( Column_result != FAIL )
                  Column_result =  Test_result;
            }
         }

////*******************************************************************////            
////***********            END PPMU CODE            *******************////
////*******************************************************************////            

////*******************************************************************////            
////***********      Driver Check/Cal/Verify        *******************////
////*******************************************************************////            
         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if ( Enable_Driver_arg[column] ) // calibrate DVH and DVL if enabled
         {
            if ( Opt.Execution_Mode == Calibration)
            {
	       if(  Opt.boardType == Pec_HV )
		  numCalLoops = 2;

               for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;
                  Opt.calLoopNum = calLoop;
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
		  Test_result = DriverCal(Opt);
               }
            }
            else
               Test_result = DriverTest(Opt);

            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }

////*******************************************************************////            
////*************         VTRM Check/Cal/Verify     *******************////
////*******************************************************************////   

         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if ( Enable_VTRM_arg[column] )
         {
            Opt.vtrm = TRUE;
            if ( Opt.Execution_Mode == Calibration)
            {
 	       if(  Opt.boardType == Pec_HV )
		  numCalLoops = 1;

              for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;
                  Opt.calLoopNum = calLoop;
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
		  Test_result = VRefVTrmCal(Opt);
               }
            }
            else
            {
               Test_result = VRefVTrmTest(Opt); 
            }

            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }

////*******************************************************************////            
////********    HVTRM Check/Cal/Verify  (PECHS/PECHD Only) ************////
////*******************************************************************////   

         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if ( Enable_HVTRM_arg[column] )
         {
            Opt.vtrm = TRUE;
            if ( Opt.Execution_Mode == Calibration)
            {
               for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;
                  Opt.calLoopNum = calLoop;
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
		  Test_result = HVTrmCal(Opt);
               }
            }
            else
            {
               Test_result = HVTrmTest(Opt); 
            }

            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }

////*******************************************************************////            
////***********      Comparator Check/Cal/Verify    *******************////
////*******************************************************************////            
         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if ( Enable_Comparator_arg[column] )
	 {
	    if ( Opt.Execution_Mode == Calibration)
            {
	       if(  Opt.boardType == Pec_HV )
		  numCalLoops = 1;

	       for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
	       {
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;
                  Opt.calLoopNum = calLoop;
		  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
		  Test_result = CompCal(Opt); 
	       }
	    }
	    else
	    {
	       Test_result = CompTest(Opt); 
	    }

	    if (Column_result != FAIL)
	       Column_result =  Test_result;
         }


////*******************************************************************////            
////***********      Programmable Load Check/Cal/Verify  **************////
////*******************************************************************////            
         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if ( Enable_PGL_arg[column] ) // calibrate ISRC and ISNK if enabled in TestTool
         {
            Opt.vtrm = FALSE;
            if ( Opt.Execution_Mode == Calibration )
            {
	       if(  Opt.boardType == Pec_HV )
		  numCalLoops = 2;

               for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;
                  Opt.calLoopNum = calLoop;
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
		  Test_result = PGLCal(Opt);
               }
            }
            else
            {
               Test_result = PglTest(Opt); 
            }

            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }
//// ******************************************************************////
//// **********      Transmission Clamp Check/Cal/Verify   ************////
//// ******************************************************************////
         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if ( Enable_SignalGuard_arg[column] )
         {
            if ( Opt.Execution_Mode == Calibration )
            {
	       if(  Opt.boardType == Pec_HV )
		  numCalLoops = 2;

	       for ( calLoop = 0; calLoop < numCalLoops; calLoop++ )
               {
                  if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;
                  Opt.calLoopNum = calLoop;
                  Opt.resetCalFactors  = (calLoop == 0) ? TRUE : FALSE;
		  Test_result = SignalGuardCal(Opt);
               }
            }
            else
            {
               Test_result = SignalGuardTest(Opt);
            }

            if ( Column_result != FAIL )
               Column_result =  Test_result;
         }

//// ******************************************************************////
//// ******************************************************************////
//// **********      Write the cal factors to disk  *******************///
//// ******************************************************************////
//// ******************************************************************////
         if ( tr_sp->reset_flag != EVs_RUN_MODE ) return NO_TEST;

         if (Opt.Execution_Mode == Calibration)
         {
            if (SaveCalFile_arg)
            {
               if (EVt_CONNECTED_TO_TESTER || TR_DEBUG(STD_CAL, BIT_31, FALSE))
               {
                  if (Column_result == PASS)
                     save_cal_factors = TRUE;
                  else
                  {
                     sprintf(datastr, "-- CALIBRATION FAILED FOR LEVELS CALIBRATION ON TEST HEAD %d -- \n\n    Update the cal file with the data from the passing tests?", thloop+1);
                     save_cal_factors =  (boolean)tr_error_handler (ERR_YES_NO, STD_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, datastr);
                  }
               }

               if (save_cal_factors == TRUE)
               {
                  Logger.printf("writing cal factors to disk and TPA for Test Head %d... ", thloop + 1);
                  if( evK_save_std_cal (EVk_LEVELS_KEY,  Opt.CResultsptr,  thloop) ) // write the new calfile to the disk
		     Logger.printf("Cal Factors Saved\n");
		  else
		  {
		     Logger.printf("*** ERROR WRITING LEVELS CALFILE *** - check file permissions for cal file and directory\n");		     
		     Final_result = FAIL;
		  }
	       }
               else
                  Logger.printf("Cal factors not updated\n");

	       //fixed	       EVt_delay(0.5, "delay", __FILE__, __LINE__);//this prevents the HV busy bit from locking up

               evK_diskload_std_cal (EVk_LEVELS_KEY, thloop); // load cal factors from disk to TPA - do always. Syncs up cal file and TPA
            }  //Save cal factors
         }  //if Calibration
      }  //if NumPins > 0

      EV_CURTP -> SetSSFlag ( StoredState ); // return to previous stored state state

      if ( (Final_result != FAIL) && (Column_result != NO_TEST) )
         Final_result = Column_result;
   } //column loop

//   EVt_TM_RETURN(Final_result, EVt_result_colors);   
   return((tm_rslt)FALSE);

} //end Execute

void LevelsTM::StartUp(void) {}
boolean LevelsTM::ParamCheck(void) {return ev_True;}
void LevelsTM::Reset(void) {}
const char* LevelsTM::CompileDate () {return __DATE__ " " __TIME__;}






