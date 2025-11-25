#pragma once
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
// Module:  levels_funcs.hxx
//
// Purpose: External functions for levels cal/ck/ver
//
// History: 2006/11/30 Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <FX1_reg_ranges.hxx>

#include <dcvPinFilter.hxx>
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "dcvPlotFile.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"

#if !defined(LEVELS_DAC_HXX)
#include <levels_DAC.hxx>  //for PecHV_DacInfo class
#endif

#if !defined(diagCriteria_hxx)
#include <diagCriteria.hxx>
#endif

//#if !defined(MeterMan_H)
//#include <MeterMan.h>
//#endif
#include "DcvMeter.h"

//#define HP_ADDRESS 22
//#define hp_integration_time 166.7e-3  // 2 second max
#define MeterManGpib 22
#define DMM_MAX_RESOLUTION_100V 0.0001

// #define PinsPerCard  (PINS_PER_PE)
// #define CardSlot(pin)   (pin / PINS_PER_PE)
// #define Cards_Per_Head  (MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE)
#define STORED_STATE_OFF  if( EV_CURTP -> GetSSFlag( ) ) EV_CURTP -> SetSSFlag ( FALSE ) ;

// #define IsNonInverting(pin)  ((pin & 1) == 0)
// #define InvertingRelativePosition  1

const float OVI_MAX_VOLTAGE = 16.0;

const float Vmid = 11.0;
const float PGL_Imid = 12.0e-3;//(Imax/2)
const float PPMU_Imid = 0.0e-3;//(Imax/2)

const float DCV_R5_PPMU_RES_FX = 1000000.0;
const float DCV_R4_PPMU_RES_FX = 100000.0;
const float DCV_R3_PPMU_RES_FX = 10000.0;
const float DCV_R2_PPMU_RES_FX = 1000.0;
const float DCV_R1_PPMU_RES_FX = 80.6;
//const char *DCV_R5_PPMU_RES_NAME[] = {"1M Ohm  "};
//const char *DCV_R4_PPMU_RES_NAME[] = {"100K Ohm"};
//const char *DCV_R3_PPMU_RES_NAME[] = {"10K Ohm "};
//const char *DCV_R2_PPMU_RES_NAME[] = {"1K Ohm  "};
//const char *DCV_R1_PPMU_RES_NAME[] = {"80.6 Ohm"};

const float DCV_R5_PPMU_RES_HV = 1000000.0;
const float DCV_R4_PPMU_RES_HV = 100000.0;
const float DCV_R3_PPMU_RES_HV = 10000.0;
const float DCV_R2_PPMU_RES_HV = 1000.0;
const float DCV_R1_PPMU_RES_HV = 80.6;

const float DCV_R5_PPMU_RES_HS = 750000.0;
const float DCV_R4_PPMU_RES_HS = 75000.0;
const float DCV_R3_PPMU_RES_HS = 7500.0;
const float DCV_R2_PPMU_RES_HS = 750.0;
const float DCV_R1_PPMU_RES_HS = 53.6;
//const char *DCV_R5_PPMU_RES_NAME_HS[] = {"750K Ohm  "};
//const char *DCV_R4_PPMU_RES_NAME_HS[] = {"75K Ohm   "};
//const char *DCV_R3_PPMU_RES_NAME_HS[] = {"7.5K Ohm  "};
//const char *DCV_R2_PPMU_RES_NAME_HS[] = {"750 Ohm   "};
//const char *DCV_R1_PPMU_RES_NAME_HS[] = {"53.6 Ohm  "};

// const float DCV_R5_PPMU_RES_HD = 750000.0;
// const float DCV_R4_PPMU_RES_HD = 75000.0;
// const float DCV_R3_PPMU_RES_HD = 7500.0;
// const float DCV_R2_PPMU_RES_HD = 750.0;
// const float DCV_R1_PPMU_RES_HD = 53.6;
enum ppmuCalResIndex{
   r1M,
   r100K,
   r10K,
   r1K,
   r80,
   rMaxIndex
};

enum ppmuCalRes{
   calRes_RngA,
   calRes_RngB,
   calRes_RngC,
   calRes_RngD,
   calRes_RngE,
   calRes_MaxIndex
};

static const int NUM_CAL_POINTS = 2;
static const int MAX_NUM_CAL_POINTS = 3;

static const int LOW         =  0;
static const int HIGH        =  1;

static const int numPpmuAvgs =  10;
static const float NOMGAIN   =  1.0;

///////////////////////////////////////////////////////
// TestBay variables
#if 0
static float tb_max_limit = 0.0; // TestBay variable
static float tb_min_limit = 0.0; // TestBay variable
static EV_Pgid tb_test_pins; // TestBay variable
static ev_multi_float tb_ppmu_meas[MAX_TESTER_PINS_ARRAYSIZE];
static EV_Pgid   tb_pin; // TestBay variable
static int tb_pin_index = 0;// TestBay variable
static int32 tb_pinTC; // TestBay variable
static float tb_setval  = 0.0; // TestBay variable
static float tb_step    = 0.0; // TestBay variable
static float tb_CompStart  = 0.0; // TestBay variable
static float tb_TCStart  = 0.0; // TestBay variable
static int   tb_looplimit = 0; // TestBay variable
static int32 tb_loop = 0; // TestBay variable
static float tb_LRange = 0.0; // TestBay variable
static float tb_testPoint = 0.0; // TestBay variable
static const int tb_numPins = 1025;// TestBay variable
static int tb_CVH = 0;// TestBay variable

static char tb_DlogStr [1024];
static float tb_LdStart = 0.0;
static float tb_dvhdvlDiff = 0.0;
static float tb_DRVStart = 0.0;
static float tb_VPGL2Start = 0.0;
static float tb_meas = 0.0;
#endif
///////////////////////////////////////////////////////


// const int32 dcv_PINS_PER_PE_HD = 32;

void BreakPoint_Levels(boolean TestRslt, const char *brk_str);


// class DCV_PlotFile;  //forward declaration

struct Opt_struct {
   EV_Pgid             test_pins;
   int                 guardband;
   int                 ppmu_guardband;
   float               dvh_dvl_diff;
   float               dvh_high_pt;
   float               dvh_low_pt;
   int                 dvh_num_pts;
   float               dvl_high_pt;
   float               dvl_low_pt;
   int                 dvl_num_pts;
   float               comp_high_pt;
   float               comp_low_pt;
   int                 comp_num_pts;
   float               pgl_high_pt;
   float               pgl_low_pt;
   int                 pgl_num_pts;
   float               vref_high_pt;
   float               vref_low_pt;
   int                 vref_num_pts;
   float               vtrm_high_pt;
   float               vtrm_low_pt;
   int                 vtrm_num_pts;
   float               hvtrm_high_pt;
   float               hvtrm_low_pt;
   int                 hvtrm_num_pts;
   float               tch_high_pt;
   float               tch_low_pt;
   int                 tch_num_pts;
   float               tcl_high_pt;
   float               tcl_low_pt;
   int                 tcl_num_pts;
   float               ppmu_i_high_pt;
   float               ppmu_i_low_pt;
   int                 ppmu_i_num_pts;
   float               ppch_high_pt;
   float               ppch_low_pt;
   int                 ppch_num_pts;
   float               ppcl_high_pt;
   float               ppcl_low_pt;
   int                 ppcl_num_pts;
   float               ppmu_vm_high_pt;
   float               ppmu_vm_low_pt;
   int                 ppmu_vm_num_pts;
   float               ppmu_vf_high_pt;
   float               ppmu_vf_low_pt;
   int                 ppmu_vf_num_pts;
   boolean             showErrorAsPercent;
   boolean             Enable_PPMU_CMRR_Cal;
   boolean             Enable_PPMU_IM_Cal;
   boolean             Enable_PPMU_IF_Cal;
   boolean             Enable_Resistor_Cal;
   dcv_TM_Exec_Mode    Execution_Mode;
   boolean             Enable_Plot;
   int                 generatePlotData;
   boolean             resetCalFactors;
   boolean             vtrm;
   boolean             NoRealCalValue;
   boolean             vmchk;
   boolean             vfchk;
   struct EVk_levels_cal_t *CResultsptr;
   struct EVk_levels_cal_t *OldCalptr; 
   dcv_BoardType       boardType;
   boolean             useSerialMeas;
   dcv_MeasDevice      measInstr;  //What instrument used to measure?
   boolean loopCal;   //Loop on calibration?
   int32 maxCalLoops; //Max number of cal loops
   int32 calLoopNum;  //Current cal loop number
   DCV_PlotFile *calData;
   PecHV_DacInfo *dacInfo;
   float               PPCH_MAX;
   float               PPCL_MIN;
//   StiMeterMan  *levelsMeterMan;
};

struct TResult_struct {
      tm_rslt dvh;
      tm_rslt dvl;
      tm_rslt vref;
      tm_rslt vref_l;
      tm_rslt vref_h;
      tm_rslt isrc;
      tm_rslt isnk;
      tm_rslt vtrm;
      tm_rslt hvtrm;
      tm_rslt cvh;
      tm_rslt cvl;
      tm_rslt tch;
      tm_rslt tcl;
      tm_rslt ppmumv;
      tm_rslt ppmufv;
      tm_rslt ppmumi[EV_PEPMEM_MAX_INDEX];
      tm_rslt ppmufi[EV_PEPPMUFI_MAX_INDEX];
      tm_rslt ppmucm[EV_PEPPMUFI_MAX_INDEX];
      tm_rslt ppch;
      tm_rslt ppcl;
      tm_rslt resmeas;
};

typedef struct TResult_struct EVc_SearchResults[NUM_CAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE];

enum EVc_CalSelect
{
   EVc_DriverCal,
   EVc_Comp_Cal,
   EVc_IsrcIsnk_Cal,
   EVc_VrefVtrm_Cal,
   EVc_HVtrm_Cal,
   EVc_SigGuard_Cal,
   EVc_DAC_Cal,
   EVc_PpmuMV_Cal,
   EVc_PpmuFV_Cal,
   EVc_PpmuMI_Cal,
   EVc_PpmuFI_Cal,
   EVc_PpmuResistor_Cal,
   EVc_PpmuCMRR_Cal,
   EVc_PpmuClamp_Cal
};

//Functions for Drive/Comp/Load/Clamp Ck/Cal/Vrf
extern float GetMaxGain(int board_type);
extern float GetMinGain(int board_type);
extern float GetCompAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);
extern float GetDriveAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);
extern float GetVrefAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);
extern float GetVtrmAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);
extern float GetHVtrmAcc(float expected, int Guardband, dcv_TM_Exec_Mode Execution_Mode);
extern float GetPGLAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);
extern float GetClampAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);

//Functions for PPMU Ck/Cal/Vrf
extern float GetResistorAcc(ppmuCalRes resistor, dcv_BoardType board_type, int ppmu_guardband);
extern float GetPpmuCMRRAcc(float expected, evR_PEPPMUFI_enum range, int ppmu_guardband);
extern float GetPpmuMeasureAcc(float expected, evR_PEPMEM_enum range, int ppmu_guardband, float res_val, float res_tol, dcv_TM_Exec_Mode Execution_Mode);
extern float GetPpmuForceAcc(float expected, int ppmu_guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);
extern float GetPpmuForceAcc(float expected, evR_PEPPMUFI_enum range, int ppmu_guardband, float res_val, float res_tol, dcv_TM_Exec_Mode Execution_Mode);
extern float GetPpmuClampAcc(float expected, int ppmu_guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode);

//Functions used in compare cal/ck/vrf
extern void TestCompState(const EV_Pgid& test_pins,  boolean highComp, int32 *boolResults);
extern void CompMeas( boolean isHighComp,
                      float testPoint, float maxMeasure, float minMeasure, float *measure,
                      int *failInfo, Opt_struct &Opt);
// extern int ComparatorMeasure( EV_Pgid test_pins, boolean isHighComp, float testPoint, float maxMeasure, float minMeasure, float *measure, int *failInfo );

//Functions used in driver and vref cal/ck/vrf
extern float MeasureVoltageAdc (int pin, float vrange, float delay, float Min_TCL, float Max_TCH);
extern float MeasureVoltageDmm (EV_Pgid pin, float vrange, float resolution = DMM_MAX_RESOLUTION_100V);
extern double MeasureCurrentDmm (EV_Pgid pin, float irange, float resolution);

//Initialize cal data (if Opt.resetCalFactors is set), init measurement results,
//and load cal structure.
extern void InitCalData(EVc_CalSelect cal_select,
                        Opt_struct &Opt,
                        EVc_SearchResults &results);


//******************************************************************************************************************************
//******************************************************************************************************************************
// getTestID_Off -- Get offset to add to test ID depending on board type.
int32 getTestID_Off(dcv_BoardType brdType);

//                          230030000
//Test Number               ^x
//Test Point / Range          ^x
//Board Type                    ^
//TesterChan / calLoop           ^xxx
const int32 testPointInc =     100000;
const int32 calLoopInc  =        3000;

class DCV_SuppressParamCheck
{
    private:
        bool DoRestore;

    public:
        DCV_SuppressParamCheck();
       ~DCV_SuppressParamCheck ();
};
