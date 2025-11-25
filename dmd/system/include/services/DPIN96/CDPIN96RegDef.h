
//****************************************************************************
//
// Revision Information:
//
//
//****************************************************************************
//
//   $Workfile: CDPIN96RegDef.h $ 
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2004
//
//   Version:        1.0
//                 
//   Date:           
//
//   Author:         
//
//   Description:    DPIN96 Card Register / Enum / Constant Definitions
//
//-----------------------------------------------------------------------------//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//
//
//=============================================================================

#ifndef CDPIN96REG_DEF_H
#define CDPIN96REG_DEF_H

#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"

namespace dpin96 {

   
    const csc::UINT32 BI_CAL_BUS_RLY       = 0x000130;
    //const csc::UINT32 PE_BASE_ADDR        = 0x100000;

    const csc::UINT32 OMNI_COUNT             = 2;
    const csc::UINT32 MAX_OMNI_URAM_NUM      = 14;
    const csc::UINT32 MAX_OMNI_URAM_REC      = 2048;

    // DPIN96 VPM Constant
    const csc::UINT32 MAX_IC_VPM_RAM_NUM      =     4;
    const csc::UINT32 IC_VPM_SYS_StartGrp     =     0;
    const csc::UINT32 IC_VPM_SYS_EndGrp       =  4095;

    const csc::UINT32 IC_VPM_SYS_Diag_Start   =     0;
    const csc::UINT32 IC_VPM_SYS_Diag_End     =  3071;

    const csc::UINT32 IC_VPM_SYS_Util_Start   =  3072;
    const csc::UINT32 IC_VPM_SYS_Util_End     =  3199;
    const csc::UINT32 IC_VPM_SYS_Util_NUM     =   128;
    
    const csc::UINT32 IC_VPM_SYS_DEF_SIG_Start=  3200;
    const csc::UINT32 IC_VPM_SYS_DEF_SIG_End  =  3211;
    const csc::UINT32 IC_VPM_SYS_DEF_SIG_NUM  =     6;
    const csc::UINT32 IC_VPM_SYS_EVEN         =  3200;
    const csc::UINT32 IC_VPM_SYS_ODD          =  3201;
    const csc::UINT32 IC_VPM_SYS_ALL          =  3202;
    const csc::UINT32 IC_VPM_SYS_UTIL         =  3203;
    const csc::UINT32 IC_VPM_SYS_ALL_WITH_UTIL=  3204;
    const csc::UINT32 RT_VP_CD0               =  3205;
    const csc::UINT32 RT_VP_CD1               =  3206;
    const csc::UINT32 RT_VP_CD2               =  3207;
    const csc::UINT32 RT_VP_USER0             =  3208;
    const csc::UINT32 RT_VP_USER1             =  3209;
    const csc::UINT32 RT_VP_USER2             =  3210;
    const csc::UINT32 IC_VPM_SYS_NULL         =  3211;

    const csc::UINT32 IC_VPM_SYS_JOB_DEF_Start=  3212;
    const csc::UINT32 IC_VPM_SYS_JOB_DEF_End  =  3217;
    const csc::UINT32 IC_VPM_SYS_JOB_DEF_NUM  =     6;
    const csc::UINT32 IC_VPM_SYS_JOB_EVEN     =  3212;
    const csc::UINT32 IC_VPM_SYS_JOB_ODD      =  3213;
    const csc::UINT32 IC_VPM_SYS_JOB_ALL      =  3214;
    const csc::UINT32 IC_VPM_SYS_JOB_UTIL     =  3215;
    const csc::UINT32 IC_VPM_SYS_JOB_ALL_WITH_UTIL= 3216;
    const csc::UINT32 IC_VPM_SYS_JOB_ALL_WITHOUT_SHARED= 3217;


    const csc::UINT32 IC_VPM_SYS_BRD_DEF_Start=  3218;
    const csc::UINT32 IC_VPM_SYS_BRD_DEF_End  =  3376;
    const csc::UINT32 IC_VPM_SYS_BRD_DEF_NUM  =     5;

    const csc::UINT32 IC_VPM_SYS_SCRATCH_MEM   =  3583;

    const csc::UINT32 IC_VPM_SYS_SITE_Start   =  3584;
    const csc::UINT32 IC_VPM_SYS_SITE_End     =  4095;
    const csc::UINT32 IC_VPM_SYS_SITE_NUM     =   512;

    const csc::UINT32 IC_VPM_User_StartGrp    =  4096;
    const csc::UINT32 IC_VPM_User_EndGrp      =  8191;
    const csc::UINT32 IC_VPM_GRP_MAX          =  8191;
    const csc::UINT32 IC_VPM_GRP_WIDTH        =   128;
    const csc::UINT32 IC_VPM_IO_CHAN_NUM      =    96;

    const csc::UINT32 NUM_OF_CHNLS_PER_BRD    =    96;

    // DPIN96 Page Constant
    const csc::UINT32 Page_Omni_0        =  0x0;
    const csc::UINT32 Page_Omni_1        =  0x1;
    const csc::UINT32 Page_Omni_All      =  0x3;
    const csc::UINT32 Page_IC_0          =  0x4;
    const csc::UINT32 Page_IC_All        =  0x7;
    const csc::UINT32 Page_MemCtrl_0     =  0x8;
    const csc::UINT32 Page_MemCtrl_1     =  0x9;
    const csc::UINT32 Page_MemCtrl_All   =  0xB;
    const csc::UINT32 Page_BroadCast     =  0x13;


    // Busy Bit definition
    // CR44864 add new constants to enum HardwareBusy
    // for the register IC_SRDS_BSY
    const csc::UINT32 HardwareBusy_None= 0x0;
    const csc::UINT32 HardwareBusy_All = 0x1;
    const csc::UINT32 HardwareBusy_PE  = 0x2;
    const csc::UINT32 HardwareBusy_DAC = 0x4;
    const csc::UINT32 HardwareBusy_ADC = 0x8;
    const csc::UINT32 HardwareBusy_ADCIN_CNTL = 0x10;
    const csc::UINT32 HardwareBusy_CAL_R_CNTL = 0x20;  
    const csc::UINT32 HardwareBusyMask = 0x3F;  
    

    // system signal definition
    const csc::UINT32 SIG_SysEven   = 3200;
    const csc::UINT32 SIG_SysOdd    = 3201;
    const csc::UINT32 SIG_SysAll    = 3202;
    const csc::UINT32 SIG_SysUtil   = 3203;
    const csc::UINT32 SIG_SysAllWithUtil= 3204;


    // Number of bytes of control data in DRAM record
    const csc::UINT32 MC_CTRL_BYTE_CNT = 10;

    // Number of words of control data in DRAM record
    const csc::UINT32 MC_CTRL_WRD_CNT  =  3;

    // Number of bytes for each per-pin section
    const csc::UINT32 MC_PPIN_SEC_SIZE  = 6;

    const csc::UINT32 MC_OMNI_VEC_BYTE_CNT = 28;

    const csc::UINT32 MC_OMNI_VEC_WRD_CNT  =  7;

    //    const csc::UINT32 IC_PE_GRP_SEL_Addr  = 0x0024;       
    
    const csc::UINT32 PATE_BaseAddress   = 0x100000; // Planet ATE chip base address 
    
    const csc::UINT32 ANS_ADC_BSY_Bit = 0x1;  // IC coverter busy.
    const csc::UINT32 ADC_START_CONVERSION = 0x1;  // bit 0 on ANS_ADC_STRT

    const double ADC_FULLSCALE             = 10.0;      // ADC full range, from -2.5v to +7.5v
    const double DD10963_DASH1x_ADC_FULLSCALE             = 12.0;      // ADC full range, from -2.5v to +12.5v

    const double DD10963_DASH1x_ADC_Meas_Max_Allowance    = 13.5;      // ADC Max Limit = 12.5V
    const double ADC_Meas_Max_Allowance                   = 8.5;       // ADC Max Limit = 7.5V
    const double ADC_Meas_Min_Allowance = -3.5;


    // ANS_ADC_IN_RLY_CNTL bit field definitions
    const unsigned int ANALOG_GND_TO_ADCIN   = 0x8000;   // ANS_ADC_IN_RLY_CNTL, bit 15
    const unsigned int CAL_FH_TO_ADCIN       = 0x10000;  // ANS_ADC_IN_RLY_CNTL, bit 16
    const unsigned int CAL_SH_TO_ADCIN       = 0x20000;  // ANS_ADC_IN_RLY_CNTL, bit 17
    const unsigned int CAL_FL_TO_ADCIN       = 0x40000;  // ANS_ADC_IN_RLY_CNTL, bit 18
    const unsigned int CAL_SL_TO_ADCIN       = 0x80000;  // ANS_ADC_IN_RLY_CNTL, bit 19
    const unsigned int MONITOR_TO_ADCIN      = 0x100000; // ANS_ADC_IN_RLY_CNTL, bit 20
    const unsigned int DAC_TO_ADCIN          = 0x800000; // ANS_ADC_IN_RLY_CNTL, bit 23
    const unsigned int PE_GND_TO_ADC_GND     = 0x200000; // ANS_ADC_IN_RLY_CNTL, bit 21
    const unsigned int LOCAL_GND_TO_ADC_GND  = 0x400000; // ANS_ADC_IN_RLY_CNTL, bit 22

    // Number of Channels on each Omni
    const unsigned int Num_Chans_On_Omni = 48;       // 48 channels on each Omni 

    const csc::UINT32 BI_FF_BUF_DPTH     = 96; 

    const csc::UINT32 VPM_BrdAllEvens   = 1000;     // The value is meanless. Just used to
    const csc::UINT32 VPM_BrdAllOdds    = 1001;     // distingrish with pin number(0 - 95)
    const csc::UINT32 VPM_BrdAllPins    = 1002;

    const csc::UINT64 MAX_MC_DRAM_DEPTH    = 8388608;
    const csc::UINT32 MAX_OMNI_URAM_DEPTH  = 2048;



    // there are 11 mux in OMNI's TG & DRV bit
    enum keTG_MUX_Fmt {
      keTG_MUX_Fmt_First =0,
      keTG_MUX_Fmt_DD = keTG_MUX_Fmt_First,
      keTG_MUX_Fmt_HIZ,
      keTG_MUX_Fmt_MISC,
      keTG_MUX_Fmt_CMP_HI,
      keTG_MUX_Fmt_CMP_LO,
      keTG_MUX_Fmt_OW,
      keTG_MUX_Fmt_CW,
      keTG_MUX_Fmt_FF,
      keTG_MUX_Fmt_IGNF,
      keTG_MUX_Fmt_CAL,
      keTG_MUX_Fmt_FMX,
      keTG_MUX_Fmt_DRV_EXP,
      keTG_MUX_Fmt_Last = keTG_MUX_Fmt_DRV_EXP,
      keTG_NumberOf_keTG_MUX
    };

#ifdef UNUSED_CODE
    const std::string arrkeTG_MUX_Fmt_Names[keTG_NumberOf_keTG_MUX] = {
      "keTG_MUX_Fmt_DD", "keTG_MUX_Fmt_HIZ", 
      "keTG_MUX_Fmt_MISC", "keTG_MUX_Fmt_CMP_HI",
      "keTG_MUX_Fmt_CMP_LO", "keTG_MUX_Fmt_OW", 
      "keTG_MUX_Fmt_CW","keTG_MUX_Fmt_FF",
      "keTG_MUX_Fmt_IGNF", "keTG_MUX_Fmt_CAL", 
      "keTG_MUX_Fmt_FMX", "keTG_MUX_Fmt_DRV_EXP",
    };  // TODO static global object leads to valgrind memory leak.  Code search suggests
        // this array can be deleted.
#endif

    enum keTG_Fmt {
      keTG_Fmt_First = 0,
      keTG_Fmt_L= keTG_Fmt_First,
      keTG_Fmt_H,
      keTG_Fmt_ADDR_M,
      keTG_Fmt_ADDR_N,

      keTG_Fmt_DG_M, // 4     
      keTG_Fmt_DG_N, 
      keTG_Fmt_DG_O,
      keTG_Fmt_DG_P,

      keTG_Fmt_LV_M, // 8
      keTG_Fmt_LV_N,      
      keTG_Fmt_LV_O,  
      keTG_Fmt_LV_P,

      keTG_Fmt_SRC1, // 12
      keTG_Fmt_SRC2,
      keTG_Fmt_Fail_Mux,      
      keTG_Fmt_Previous,	        

      keTG_Fmt_L_,  // 16
      keTG_Fmt_H_,
      keTG_Fmt_ADDR_M_,
      keTG_Fmt_ADDR_N_,

      keTG_Fmt_DG_M_, // 20     
      keTG_Fmt_DG_N_,  
      keTG_Fmt_DG_O_,
      keTG_Fmt_DG_P_,

      keTG_Fmt_LV_M_, // 24
      keTG_Fmt_LV_N_,      
      keTG_Fmt_LV_O_,  
      keTG_Fmt_LV_P_,

      keTG_Fmt_SRC1_, // 28
      keTG_Fmt_SRC2_,
      keTG_Fmt_Fail_Mux_,      
      keTG_Fmt_Previous_,	

      keTG_Fmt_Last = keTG_Fmt_Previous_,
      keTG_Fmt_NumberOf_TG_Fmt
    };

#ifdef UNUSED_CODE
    const std::string arrkeTG_Fmt_Names[keTG_Fmt_NumberOf_TG_Fmt]= {
      "keTG_Fmt_L", "keTG_Fmt_H", "keTG_Fmt_ADDR_M", "keTG_Fmt_ADDR_N",
      "keTG_Fmt_DG_M", "keTG_Fmt_DG_N", "keTG_Fmt_DG_O", "keTG_Fmt_DG_P",
      "keTG_Fmt_LV_M", "keTG_Fmt_LV_N", "keTG_Fmt_LV_O", "keTG_Fmt_LV_P",
      "keTG_Fmt_SRC1", "keTG_Fmt_SRC2", "keTG_Fmt_Fail_Mux", "keTG_Fmt_Previous",

      "keTG_Fmt_L_",   "keTG_Fmt_H_", "keTG_Fmt_ADDR_M_", "keTG_Fmt_ADDR_N_",
      "keTG_Fmt_DG_M_", "keTG_Fmt_DG_N_", "keTG_Fmt_DG_O_", "keTG_Fmt_DG_P_",
      "keTG_Fmt_LV_M_", "keTG_Fmt_LV_N_", "keTG_Fmt_LV_O_", "keTG_Fmt_LV_P_",
      "keTG_Fmt_SRC1_", "keTG_Fmt_SRC2_", "keTG_Fmt_Fail_Mux_", "keTG_Fmt_Previous_"
    };  // TODO static global object leads to valgrind memory leak.  Code search suggests
        // this array can be deleted.
#endif
  //MULTISITE_IMPL_OCT26_2005
  const std::string DMD_MULTISITE_ENV_VAR = "DMD_DPIN96_MULTISITELESS";
  const unsigned long OMNI_VPM_MULTISITE_OFFSET = 8191;

  // for TMS FC measure period range
  const double TMS_FC_RANGE_1 = 10.0e-6;
  const double TMS_FC_RANGE_2 = 100.0e-6;
  const double TMS_FC_RANGE_3 = 1.0e-3;
  const double TMS_FC_RANGE_4 = 10.0e-3;
  const double TMS_FC_RANGE_MIN = 40.0e-9; // minimun range
  const double TMS_FC_RANGE_MAX = 42.0;    // maximun range
  const double TMS_FC_RANGE_RESOLUTION = 10.0e-9; // resolution 
   
  const double TMS_CLOCK_RATE = 100.0e6;       // 100 MHz 
  const double TMS_CLOCK_PERIOD = 2.5e-9;  // 2.5 ns 
  const unsigned long TMS_MAX_START_MUXER = 1; 
  const unsigned long TMS_MAX_STOP_MUXER = 1; 


  //VMC
  const csc::UINT32 VMC_AUTO_FETCH_N_FLUSH = 0x83;
  const csc::UINT32 VMC_VLC_CACHE_SIZE     = 7;
  const csc::UINT32 VMC_CLC_CACHE_SIZE     = 3;
  const csc::UINT32 VMC_INC_PTR_VAL        = 0x400;
  const csc::UINT32 VMC_FLUSH_NOW_VAL      = 0x200;
  const csc::UINT32 VMC_CSR_RESET          = 0X8000;
  const csc::UINT32 VMC_CSR_SCAN_CFG_BUS_RESET = 0X4000;
  const csc::UINT32 VMC_CSR_STATE_MASK     = 0x03000000;

  const csc::UINT32 VMC_VGEN_RESET        =  0x8000;
  const csc::UINT32 VMC_VGEN_RUN_MODE     =  0x81;
  const csc::UINT32 VMC_VGEN_DISABLE_MODE =  0x80;
  const csc::UINT32 VMC_VGEN_INIT         =  0x400;
  const csc::UINT32 VMC_VGEN_FETCH_NOW    =  0x100;
  const csc::UINT32 VMC_VGEN_ENABLE_STOP_VECTOR = 0x1800;
  const csc::UINT32 VMC_VGEN_ENABLE_COND_OPCODES = 0x6000;

  const csc::UINT32 VMC_VGEN_STILTAG_15BITS     = 0x00500000;
  const csc::UINT32 VMC_VGEN_STILTAG_16BITS     = 0x00400000;
  const csc::UINT32 VMC_VGEN_EN_OMNI_CTR        = 0x09000000;
  const csc::UINT32 VMC_VGEN_EN_VMC_CTR         = 0x0A000000;
  const csc::UINT32 VMC_VGEN_EN_CONCURRENT_CTR  = 0x0C000000;
  const csc::UINT32 VMC_VGEN_CONCURRENT_ERROR   = 0x00020000;
  const csc::UINT32 VMC_VGEN_TAGGED_ERROR       = 0x00040000;

  const csc::UINT32 VMC_TRIG_FLG_GFAIL    =  0x1;

  // VMC has 4 JTC ( Jump Target Cache ) 
  // which assigned to 4, 5, 6, 7
  // Ref Sierra
  const csc::UINT32 VMC_MAX_JTC_SIZE      =    4;
  const csc::UINT32 VMC_MAX_JTC_NUM       =   15;
  const csc::UINT32 VMC_MIN_JTC_NUM       =    4;

  // VMC has 8 bits status flags
  // bit 0 is assigned to CGSF
  // bit 1..7 are reserved for future
  // Ref Sierra
  const csc::UINT32 VMC_STAT_ALL_FLAG     =  0xff;
  const csc::UINT32 VMC_STAT_CGSF_FLAG    =  0x1;

  const csc::UINT32 VMC_OPCODE_INC        =  0x0;
  const csc::UINT32 VMC_OPCODE_REPEAT     =  0x1;
  const csc::UINT32 VMC_OPCODE_SCAN_INC   =  0x2;
  const csc::UINT32 VMC_OPCODE_SCAN_REP   =  0x3;
  const csc::UINT32 VMC_OPCODE_LOOP1_HEAD =  0x4;
  const csc::UINT32 VMC_OPCODE_LOOP2_HEAD =  0x5;
  const csc::UINT32 VMC_OPCODE_JUMP       =  0x8;
  const csc::UINT32 VMC_OPCODE_COND_REPEAT=  0x9;
  const csc::UINT32 VMC_OPCODE_COND_GOTO  =  0xa;
  const csc::UINT32 VMC_OPCODE_END1_LOOP  =  0xC;
  const csc::UINT32 VMC_OPCODE_END2_LOOP  =  0xD;
  const csc::UINT32 VMC_OPCODE_CACHE_LOAD =  0x10;
  const csc::UINT32 VMC_OPCODE_SET_FLAG   =  0x18;
  const csc::UINT32 VMC_OPCODE_CLEAR_FLAG =  0x19;
  const csc::UINT32 VMC_OPCODE_SET_TRIG   =  0x1a;
  const csc::UINT32 VMC_OPCODE_EVA        =  0x1b;
  const csc::UINT32 VMC_OPCODE_EXIT       =  0x1f;

  // 
  // Ref VMC_DCM_CSR ( 0x805300 ) bit[0:3]
  const csc::UINT32 VMC_FILTER_TYPE_ERROR_ONLY   =  0x1;
  const csc::UINT32 VMC_FILTER_TYPE_DATA_ONLY    =  0x4;
  const csc::UINT32 VMC_FILTER_ALL               =  0x0;


  //stop vector words
  const csc::UINT32 VMC_VLC_STOP_VECTOR_0 = 0x804060;
  const csc::UINT32 VMC_VLC_STOP_VECTOR_1 = 0x804064;
  const csc::UINT32 VMC_VLC_STOP_VECTOR_2 = 0x804068;
  const csc::UINT32 VMC_VLC_STOP_VECTOR_3 = 0x80406C;
  const csc::UINT32 VMC_VLC_STOP_VECTOR_4 = 0x804070;
  const csc::UINT32 VMC_VLC_STOP_VECTOR_5 = 0x804074;
  const csc::UINT32 VMC_VLC_STOP_VECTOR_6 = 0x804078;

  const csc::UINT32 IC_SCOP_TP1_BOC_0     = 0x0;     // BOC_0  (begining of cycle) default value
  const csc::UINT32 IC_SCOP_TP1_PF        = 0x31;    // Aysnc Fail output to BI
    
  // VMC Capture counters
  enum VMCCaptureCounter { VMC_CAP_COUNTER_TOTAL, VMC_CAP_COUNTER_DC, VMC_CAP_COUNTER_FC };

};

#endif

