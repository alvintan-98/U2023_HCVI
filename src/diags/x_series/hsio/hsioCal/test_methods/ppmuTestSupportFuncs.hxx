////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  ppmuTestSupportFuncs.hxx
//
// Purpose: External functions for HSIO ppmu cal/ck/ver
//
// History:
//          20091117 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(PPMUTESTSUPPORTFUNCS_HXX)
#define PPMUTESTSUPPORTFUNCS_HXX

#include <FX1_reg_ranges.hxx>

#include <dcvPlotFile.hxx>
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"

#if !defined(diagCriteria_hxx)
#endif

#if !defined(DcvTask_Hxx)
#endif

// #include "HsioDCVcalData.hxx"// for XML cal structures
#include "HsioDcvLibrary.hxx"// for MAX_SYS_HSIO_QTY and other common constants
#include "etic/EVe_SerdesConnect.hxx"// for serdes_disconnect_pins

#define STORED_STATE_OFF  if( EV_CURTP -> GetSSFlag( ) ) EV_CURTP -> SetSSFlag ( FALSE ) ;

const float OVI_MAX_VOLTAGE = 16.0;
// const int PPMU_TEST_INC = 10;

//what is the power dissipation rating of the resistors?
const float DCV_R7_RES = 65.0;
const float DCV_R6_RES = 250.0;
const float DCV_R4_RES = 3900.0;

//const char *DCV_RNGA_PPMU_RES_NAME[] = {"65 Ohm  "};
//const char *DCV_RNGB_PPMU_RES_NAME[] = {"250 Ohm"};


// enum hsioPpmuCalResIndex{
//    r65,
//    r250,
//    rMaxIndex
// };
// enum dcv_HsioPpmuIrng{
//    dcv_HSIO_RANGE_A,
//    dcv_HSIO_RANGE_B,
//    dcv_HSIO_MAX_IRANGE_INDEX
// };

// enum hsioPpmuCalRes{
//    calRes_RngA,
//    calRes_RngB,
//    calRes_MaxIndex
// };

// static const int NUM_VCAL_POINTS = 2;//3 points used for current calibration/2 points for everything else
// static const int NUM_ICAL_POINTS = 3;
// static const int NUM_CAL_POINTS_ARRAYSIZE = 3;

// static const int LOW_PT      =  0;
// static const int HIGH_PT     =  1;
// static const int ZERO_PT     =  2;

// static const float NOMGAIN   =  1.0;


static const int numPpmuAvgs =  10;


void BreakPoint_Levels(boolean TestRslt, const char *brk_str);


struct Opt_struct {
   dcv_TM_Exec_Mode  ExecutionMode;
   EV_Pgid           test_pins;
   float             FV_high_pt;
   float             FV_low_pt;
   int               FV_num_pts;
   float             MV_high_pt;
   float             MV_low_pt;
   int               MV_num_pts;
   float             FI_rangeA_high_pt;
   float             FI_rangeA_low_pt;
   int               FI_rangeA_num_pts;
   float             FI_rangeB_high_pt;
   float             FI_rangeB_low_pt;
   int               FI_rangeB_num_pts;
   float             MI_rangeA_high_pt;
   float             MI_rangeA_low_pt;
   int               MI_rangeA_num_pts;
   float             MI_rangeB_high_pt;
   float             MI_rangeB_low_pt;
   int               MI_rangeB_num_pts;
   float             MI_rangeC_high_pt;
   float             MI_rangeC_low_pt;
   int               MI_rangeC_num_pts;
   float             Vch_high_pt;
   float             Vch_low_pt;
   int               Vch_num_pts;
   float             Vcl_high_pt;
   float             Vcl_low_pt;
   int               Vcl_num_pts;
   float             I_clamp_rangeA_high_pt;
   float             I_clamp_rangeA_low_pt;
   int               I_clamp_rangeA_num_pts;
   float             I_clamp_rangeB_high_pt;
   float             I_clamp_rangeB_low_pt;
   int               I_clamp_rangeB_num_pts;
   float             Vcom_high_pt;
   float             Vcom_low_pt;
   int               Vcom_num_pts;
   int               Guardband;
   bool              ShowErrorAsPercent;
   int               GeneratePlotData;
   bool              Enable_CMRR_Cal;
   bool              Enable_ForceCurrent_RngA;
   bool              Enable_ForceCurrent_RngB;
   bool              Enable_MeasureCurrent_RngA;
   bool              Enable_MeasureCurrent_RngB;
   bool              Enable_MeasureCurrent_RngC;
   bool              Enable_Current_Clamp_RngA;
   bool              Enable_Current_Clamp_RngB;
   bool              SaveCalfile;
   bool              resetCalFactors;
   bool              NoRealCalValue;
   float             r32ma_cal_res[MAX_SYS_HSIO_QTY];
   float             r8ma_cal_res[MAX_SYS_HSIO_QTY];
   float             r500ua_cal_res[MAX_SYS_HSIO_QTY];
   bool              EnableCornerRngATest;
   bool              EnableCornerRngBTest;
   float             Corner_v_start_pt;
   float             Corner_v_stop_pt;
   float             Corner_i_rngA_start_pt;
   float             Corner_i_rngA_stop_pt;
   float             Corner_i_rngB_start_pt;
   float             Corner_i_rngB_stop_pt;
   int               Corner_i_num_pts;
   int               Corner_v_num_pts;
   int               column_number;

   DCV_PlotFile      results;
};

struct TResult_struct {
      DcvStatus ppmumv;
      DcvStatus ppmufv;
      DcvStatus ppmumi[EV_BPMUADC_MAX_INDEX];
      DcvStatus ppmufi[EV_BP_MAX_INDEX];
      DcvStatus ppmucm[EV_BPMUADC_MAX_INDEX];
      DcvStatus ppmuvch;
      DcvStatus ppmuvcl;
      DcvStatus ppmuich[EV_BPMUADC_MAX_INDEX-EV_BP_ADCIM7];
      DcvStatus ppmuicl[EV_BPMUADC_MAX_INDEX-EV_BP_ADCIM7];
      DcvStatus ppmuvcom;
};


//Functions for PPMU Ck/Cal/Vrf
float GetMaxGain(void);
float GetMinGain(void);
float GetPpmuCMRRAcc(float expected, evR_BPMUADC_enum range, int ppmu_guardband);
float GetPpmuMeasureAcc(float expected, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode);
float GetPpmuMeasureAcc(float expected, evR_BPMUADC_enum range, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode);
float GetPpmuForceAcc(float expected, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode);
float GetPpmuForceAcc(float expected, evR_BPMUIF_enum range, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode);
float GetPpmuVClampAcc(float expected, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode);
float GetPpmuIClampAcc(float expected, evR_BPMUADC_enum range, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode);

void hsio_voltage_ppmu(const EV_Pgid &pin_def, const ev_multi_float &value, float v_range, float i_range, float clamp_lo, float clamp_hi, ev_RTLS_on_off state, float delay);

void PreTestCleanup(EV_Pgid pins); //cleanup to be done prior to ppmu testing to insure system is in a known state


#endif
