////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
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
// Author: Michael P. Bruno
// Module: timecal_Defs.hxx
// Created: February 11, 2005
// Description:
//         Include file for Delta-Series timing calibration.
//
// History:
//           050211  -mpb- Created from VX6 file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_DEFS_HXX)
#define TIMECAL_DEFS_HXX
#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>  //For int32, tr_float_t, etc.
#endif

#if !defined(TESTER_CONFIG_H)
#include <tester_config.h>  //For PINS_PER_TPA
#endif

#if !defined(STD_CAL_H)
#include <std_cal.h>
#endif

/* ***************************************************************************** */
/* Timing cal info that needs to be both TC and TPA */

#define EVc_NUM_SS_VERN_BITS 6
#define EVc_NUM_SS_CLK_VALS 3
#define EVc_RISE_FINE_MID 0x10
#define EVc_FALL_FINE_MID 0x100000
#define EVc_FINE_MID 0x100010

enum EVc_TimeCalDriveSearchIndex
{
   EVc_DRIVE_RISE_SEARCH,
   EVc_DRIVE_FALL_SEARCH,
   EVc_DRIVE_ON_RISE_SEARCH,
   EVc_DRIVE_ON_FALL_SEARCH,
   EVc_DRIVE_ON_HIGH_SEARCH,
   EVc_DRIVE_ON_LOW_SEARCH,
   EVc_DRIVE_OFF_RISE_SEARCH,
   EVc_DRIVE_OFF_FALL_SEARCH,
   EVc_MAX_DRIVE_SEARCH_INDEX
};


enum EVc_TCalMuxDriveSearchIndex
{
   EVc_DRIVE_RISE_MUX_SEARCH,
   EVc_DRIVE_FALL_MUX_SEARCH,
   EVc_DRIVE_ON_RISE_MUX_SEARCH,
   EVc_DRIVE_ON_FALL_MUX_SEARCH,
   EVc_DRIVE_OFF_RISE_MUX_SEARCH,
   EVc_DRIVE_OFF_FALL_MUX_SEARCH,
   EVc_MAX_DRIVE_MUX_SEARCH_INDEX
};

enum EVc_TCalCompSearchIndex
{
   EVc_COMP_ES_LOW_SEARCH,
   EVc_COMP_ES_LOWI_SEARCH,
   EVc_COMP_ES_HIGH_SEARCH,
   EVc_COMP_ES_HIGHI_SEARCH,
   EVc_COMP_WIN_LOW_SEARCH,
   EVc_COMP_WIN_HIGH_SEARCH,
   EVc_MAX_COMP_SEARCH_INDEX
};

enum EVc_TCal_Comp_Markers
{
   EVc_CT1,
   EVc_CT2,
   EVc_CT3,
   EVc_CT4,
   EVc_WFCapt_Data
};

struct EVc_TCal_Comp_Searches
{
      tr_float_t CT1_Searches[EVc_MAX_COMP_SEARCH_INDEX];
      tr_float_t CT2_Searches[EVc_MAX_COMP_SEARCH_INDEX];
      tr_float_t CT3_Searches[EVc_MAX_COMP_SEARCH_INDEX];
      tr_float_t CT4_Searches[EVc_MAX_COMP_SEARCH_INDEX];
};

enum EVc_MarkerData
{
   EVc_DriveSearch,
   EVc_DriveMuxSearch,
   EVc_DriveCal,
   EVc_CompSearch,
   EVc_CompSearchZRTD,
   EVc_CompMuxSearch,
   EVc_CompMuxSearchZRTD,
   EVc_CompCal,
   EVc_CompCalZRTD,
   EVc_CompMuxCal,
   EVc_CompMuxCalZRTD,
   EVc_DriveXorSearch
};

enum EVc_TCalIntData
{
   //Single instance items
   EVc_TestHeadNum,
   EVc_TesterType,
   EVc_RelayLbFound,
   EVc_LBTP_pn,
   EVc_CalType,
   EVc_BasePeriodOffset,
   //Per-pin/board items
   EVc_PinToCal,
   EVc_FailBucket,
   EVc_CalValid,
   EVc_MuxPin,
   EVc_DiffPin,
   EVc_LV_Pin,
   EVc_XOR_Pin,
   EVc_BoardToCal,
   EVc_Tester_PEC_SN,
   EVc_File_PEC_SN,
   EVc_PEC_Temp,
   EVc_FPS_Pin,
   EVc_VCO_ClkDly,
   EVc_TMBD_SN,
   EVc_FACB_SN,
   EVc_PEIBal,
   EVc_PEPWADJ,
   EVc_VCO,
   EVc_VCO_CT,
   EVc_PinsPerTP,
   EVc_Default_RTD_Int,  //Default RTD, int value
   EVc_TimeStamp,        //Time that cal started
   EVc_TimeStampFile,    //Timestamp saved in sys_cal_th1
   EVc_DeclaredPin,      //For concurrent test
   EVc_PECRFADJ,         //Rise/Fall adjust for PECHV
   EVc_DiffDriveRF_Cal,  //PECHS driver Rise/Fall cal
   EVc_Tester_BoardType, //PEC board type
   EVc_File_BoardType,   //PEC board type
   EVc_Pin_LoadMode      //Pin load mode
};

#if 0
//The following is used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/04/20
enum EVc_SS_DataType
{
   EVc_SS_CompHigh,
   EVc_SS_CompLow,
   EVc_SS_ClockInternal,
   EVc_SS_ClockExternal,
   EVc_SS_MaxData
};

enum EVc_DelayType
{
   EVc_CoarseDelay,
   EVc_FineDelay,
   EVc_Offset_DDRH,
   EVc_Offset_DDRL,
   EVc_Offset_SDR,
   EVc_MaxDelayType
};
#endif

enum EVc_TCalFltData
{
   //Single instance items
   EVc_Pin_LSB,
   EVc_Per_LSB,
   EVc_Per_Off,
   EVc_Period,
   //Per-pin/board items
   EVc_RTD,
   EVc_RTD_Norm,
   EVc_RTD_Diag,
   EVc_CalLevel,
   EVc_MinSearchValue,
   EVc_MaxLbLength,
   EVc_WFCaptHigh,
   EVc_WFCaptLow,
   EVc_DUT_Length,        //DCL -> Pogo Length (Standard Cal)
   EVc_DUT_FocusLength,   //DCL -> Socket Length (Focus Cal)
   EVc_TP_LengthOffset,   //DCL -> TP Length Difference
   EVc_TP_Length,         //DCL -> TP Length
   EVc_GroupOffset,
   EVc_TG1_Default,
   EVc_TG2_Default,
   EVc_TG3_Default,
   EVc_TG4_Default,
   EVc_TIO,  //
   EVc_T25,  //Approx. 25% of period
   EVc_T50,  //Approx. 50% of period
   EVc_T75,  //Approx. 75% of period
#if 0
//The following is used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/04/20
   EVc_SS_PathDiff,  //Path difference between norm and S/S modes
   EVc_SS_CompDly,   //Compare delay vernier bit value
   EVc_SS_ClkDly,    //Clock delay vernier bit value
   EVc_SS_Offset,    //Clock/Data offset
   EVc_SS_ClkLen,    //External clock loadboard length
   EVc_CompRclkSrch,     //Compare reclock search
   EVc_CompRclkSrchMax,  //Maximum compare reclock search (per board)
   EVc_CompRclkOff,      //Compare reclock offset
   EVc_DriveRclkOff,     //Drive reclock offset
#endif
   EVc_Default_RTD_Flt   //Default RTD, float value
};

enum EVc_TimeCalActions
{
   EVc_PreCalInit,
   EVc_LoadTimeCalPat,
   EVc_Normalize,
   EVc_NormalizeDiag,
   EVc_NormalizeDiagMux,
   EVc_NormalizeGroup,
   EVc_NormalizeFocusFile,
   EVc_LoadDiagTables,
   EVc_LoadFocusTables,
   EVc_DisplayTables,
   EVc_DumpCharInfo,
   EVc_CalcFailPSOffsets,
   EVc_GatherSysInfo,
   EVc_UploadPinRTD,
   EVc_InitPinRTD,
   EVc_StartPat,
   EVc_StopPat,
   EVc_ListFailPins, 
   EVc_ListFailPinsTMU,
   EVc_ListFailPinsPrev,
   EVc_RestoreInitialCondition,
   EVc_StuffBFT,
   EVc_BasicSetup,
   EVc_UploadCtmuLB_Offsets,
   EVc_InitLB_Offsets,
   EVc_UploadCalData,
   EVc_RestoreCalLevels
};


enum EVc_TimeCalActions2
{
   EVc_GetUserModes,
   EVc_SaveInitialCondition
};


enum EVc_CalFileActions
{
   EVc_ChequeStdFiles,
   EVc_LoadStandardCalFile,
   EVc_LoadDiagCalFile,
   EVc_LoadDiagMuxCalFile,
   EVc_ReadSysInfoFile,
   EVc_WriteSysInfoFile,
   EVc_ReadUserFocusFile,
   EVc_SaveStdCalFactors,
   EVc_SaveDiagCalFactors,
   EVc_SaveDiagMuxCalFactors,
   EVc_SaveFocusCalFactors,
   EVc_SaveFocusCalDcvFactors,
   EVc_CheckBoards,
   EVc_CheckPinGroups,
   EVc_CheckFailPins
};


//enum used to denote the timing calibration file type.
enum evK_CalFileType
{
   EVc_STD_Cal,
   EVc_Focus_Cal,
   EVc_Diag_STD_Cal,
   EVc_Diag_MUX_Cal,
   EVc_SysInfo,
   EVc_FX_TMU_Cal,
   EVc_Focus_Cal_DCV
};

/* Define types of marker offsets to be stored */
enum EVc_TimeCalDriveDataIndex
{
   EVc_DRIVE_FALL_DATA,
   EVc_DRIVE_RISE_DATA,
   EVc_DRIVE_OFF_DATA,     /* Average of Rise/Fall */
   EVc_DRIVE_ON_DATA,      /* Average of Rise/Fall */
   EVc_DRIVE_ON_LOW_DATA,
   EVc_DRIVE_ON_HIGH_DATA,
   EVc_MAX_DRIVE_DATA_INDEX
};

enum EVc_TimeCalCT1DataIndex
{
   EVc_COMP_OW_FLOAT_DATA,
   EVc_COMP_OW_VALID_DATA,
   EVc_COMP_OW_LOW_DATA,
   EVc_COMP_OW_HIGH_DATA,
   EVc_COMP_ES1_FLOAT_DATA,
   EVc_COMP_ES1_LOW_DATA,
   EVc_COMP_ES1_LOWI_DATA,
   EVc_COMP_ES1_HIGH_DATA,
   EVc_COMP_ES1_HIGHI_DATA,
   EVc_MAX_CT1_DATA_INDEX
};

enum EVc_TimeCalCT2DataIndex
{
   EVc_COMP_CW_VALID_DATA,
   EVc_COMP_CW_FLOAT_DATA,
   EVc_COMP_CW_LOW_DATA,
   EVc_COMP_CW_HIGH_DATA,
   EVc_COMP_ES2_FLOAT_DATA,
   EVc_COMP_ES2_LOW_DATA,
   EVc_COMP_ES2_LOWI_DATA,
   EVc_COMP_ES2_HIGH_DATA,
   EVc_COMP_ES2_HIGHI_DATA,
   EVc_MAX_CT2_DATA_INDEX
};

enum EVc_IO_CalMode
{
   EVc_IO_ACTIVE_LOAD,
   EVc_IO_VTT
};

struct EVk_timing_full_cal_t : public cal_base_class
{
      int32 ps_tgen;       // Normal PS Capture value, Bits 0 - 5 of FATSPTR

      tr_float_t rtd;
      int32 fps_tgen;
      int decl_pin;
      int32 diff_DriveCal;

      tr_float_t t1_cal[EVc_MAX_DRIVE_DATA_INDEX];
      tr_float_t t2_cal[EVc_MAX_DRIVE_DATA_INDEX];
      tr_float_t t3_cal[EVc_MAX_DRIVE_DATA_INDEX];
      tr_float_t t4_cal[EVc_MAX_DRIVE_DATA_INDEX];
      tr_float_t ct1_cal[EVc_MAX_CT1_DATA_INDEX];
      tr_float_t ct2_cal[EVc_MAX_CT2_DATA_INDEX];
      tr_float_t ct3_cal[EVc_MAX_CT1_DATA_INDEX];
      tr_float_t ct4_cal[EVc_MAX_CT2_DATA_INDEX];

      tr_float_t wf_capt_cal_hi;
      tr_float_t wf_capt_cal_lo;

//#if 0
//The following is used for source/sync data that is currently
//specific to the VX5 tester type only.  I'm removing them until we have
//some kind of source/sync capability again.
//-mpb- 2007/04/20
      tr_float_t ss_CompPathDiffH;
      tr_float_t ss_CompPathDiffL;
      tr_float_t ss_InternalClkOff[EVc_NUM_SS_CLK_VALS];
      tr_float_t ss_ExternalClkOff[EVc_NUM_SS_CLK_VALS];

      tr_float_t ss_CompHighDlyCoarse[EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_CompHighDlyFine[EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_CompLowDlyCoarse[EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_CompLowDlyFine[EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_ClkDlyCoarse[EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_ClkDlyFine[EVc_NUM_SS_VERN_BITS];

      tr_float_t comp_reclock_RawMax;
      tr_float_t comp_reclock_Offset;
      tr_float_t drive_reclock_Offset;
//#endif
};

/* define the size of the arrays offsets to be stored */
static const int32 EVc_TG_MODE_SIZES[] =
{
   EVc_MAX_DRIVE_DATA_INDEX,
   EVc_MAX_DRIVE_DATA_INDEX,
   EVc_MAX_DRIVE_DATA_INDEX,
   EVc_MAX_DRIVE_DATA_INDEX,

   EVc_MAX_CT1_DATA_INDEX,
   EVc_MAX_CT2_DATA_INDEX,
   EVc_MAX_CT1_DATA_INDEX,
   EVc_MAX_CT2_DATA_INDEX,
   1,   /* Waveform Capture Offsets */
   1
};

const tr_float_t EVc_TIMECAL_FILE_REV = 1.0;
const tr_float_t EVc_FOCUSCAL_FILE_REV = 1.0;
const tr_float_t EVc_TMU_FILE_REV = 1.0;

// TCAL-Specific  Macros <<IPB>>

//These allow us the flexibility to set any return value we need
#define RETURN_FAIL     FALSE //Usage: retval = RETURN_FAIL;
#define RETURN_PASS     TRUE  //Usage: retval = RETURN_PASS;
#define SET_FAILED_TRUE ((Options.ignoreprior)? FALSE : TRUE) //Usage: fail_bucket[x]=SETFAILED_TRUE;
#define SET_FAILED_FALSE FALSE //Usage: fail_bucket[x]=SETFAILED_FALSE;

#define OPT_STD_CAL    (Options.tcmethod == EVf_TCALP_TMUX) //Usage: if(OPT_STD_CAL)...
#define OPT_LBTP_CAL   (Options.tcmethod == EVf_TP_LBTP) //Usage: if(OPT_LBTP_CAL)...

//MODULO channel data shifters
#define MOD32(_dc_) ((_dc_) % 32)
#define MOD16(_dc_) ((_dc_) % 16)
#define MOD8(_dc_) ((_dc_) % 8)
#define MOD4(_dc_) ((_dc_) % 4)
#define MOD2(_dc_) ((_dc_) % 2)

//Zero in field of ones

#define ZERO32(_zdc_) (-1 ^ (1 << MOD32(_zdc_)))
#define ZERO16(_zdc_) (-1 ^ (1 << MOD16(_zdc_)))
#define ZERO8(_zdc_) (-1 ^ (1 << MOD8(_zdc_)))
#define ZERO4(_zdc_) (-1 ^ (1 << MOD4(_zdc_)))
#define ZERO2(_zdc_) (-1 ^ (1 << MOD2(_zdc_)))

//One in field of zeroes

#define ONE32(_odc_) (1 << MOD32(_odc_))
#define ONE16(_odc_) (1 << MOD16(_odc_))
#define ONE8(_odc_) (1 << MOD8(_odc_))
#define ONE4(_odc_) (1 << MOD4(_odc_))
#define ONE2(_odc_) (1 << MOD2(_odc_))

// End Macro Section

// TCAL-Specific Constants <<IPB>>

#define TPTCAL_LBTP_EL (0.0 nS)  //Default electrical length given an LBTP (in pS)

// End Constants Section <<IPB>>

#define EVc_CalSlewRate 0xF000


// *********************************************
// ********** VX6 const definitions **********
// *********************************************

//These consts are used by the LoadTiming function to insert the correct
//response format code into the data written to the FATGxxEV registers.

// T1 Drive -------------------------------
const int32 T1_NOA     = 0x00000020;  //Code 0
const int32 T1_LOW     = 0x00000022;  //Code 2
const int32 T1_HIGH    = 0x00000023;  //Code 3
const int32 T1_OFF     = 0x00000024;  //Code 4
const int32 T1_ON      = 0x00000025;  //Code 5
const int32 T1_ON_LOW  = 0x00000026;  //Code 6
const int32 T1_ON_HIGH = 0x00000027;  //Code 7

// T1 Compare -------------------------------
const int32 T1_ES1_FLOAT = 0x00000031;  //Code 17
const int32 T1_ES1_LOW   = 0x00000032;  //Code 18
const int32 T1_ES1_HIGH  = 0x00000033;  //Code 19

const int32 T1_OW_VALID  = 0x00000034;  //Code 20
const int32 T1_OW_FLOAT  = 0x00000035;  //Code 21
const int32 T1_OW_LOW    = 0x00000036;  //Code 22
const int32 T1_OW_HIGH   = 0x00000037;  //Code 23

const int32 T1_ES1_VALID = 0x00000038;  //Code 24
const int32 T1_ES1_LOWI  = 0x0000003E;  //Code 30
const int32 T1_ES1_HIGHI = 0x0000003F;  //Code 31

// T2 Drive -------------------------------
const int32 T2_NOA     = 0x00200000;  //Code 0
const int32 T2_LOW     = 0x00220000;  //Code 2
const int32 T2_HIGH    = 0x00230000;  //Code 3
const int32 T2_OFF     = 0x00240000;  //Code 4
const int32 T2_ON      = 0x00250000;  //Code 5
const int32 T2_ON_LOW  = 0x00260000;  //Code 6
const int32 T2_ON_HIGH = 0x00270000;  //Code 7

// T2 Compare -------------------------------
const int32 T2_ES2_FLOAT = 0x00310000;  //Code 17
const int32 T2_ES2_LOW   = 0x00320000;  //Code 18
const int32 T2_ES2_HIGH  = 0x00330000;  //Code 19

const int32 T2_CW        = 0x003C0000;  //Code 28
// Used for compare verification in tver
const int32 T2_CW_H      = 0x103C0000;  //Code 28  Note: Bit 29 is unused
const int32 T2_CW_L      = 0x203C0000;  //Code 28  Note: Bit 30 is unused

const int32 T2_ES2_VALID = 0x00000038;  //Code 24
const int32 T2_ES2_LOWI  = 0x0000003E;  //Code 30
const int32 T2_ES2_HIGHI = 0x0000003F;  //Code 31


// FATG12EV Misc.
const int32 CLEAR_EAM_BITS   = 0x00001000;
const int32 CLEAR_SYNC_CLOCK = 0x00008000;
const int32 SET_SYNC_CLOCK   = 0x0000C000;

// T3 Drive -------------------------------
const int32 T3_NOA     = 0x00000020;  //Code 0
const int32 T3_LOW     = 0x00000022;  //Code 2
const int32 T3_HIGH    = 0x00000023;  //Code 3
const int32 T3_OFF     = 0x00000024;  //Code 4
const int32 T3_ON      = 0x00000025;  //Code 5
const int32 T3_ON_LOW  = 0x00000026;  //Code 6
const int32 T3_ON_HIGH = 0x00000027;  //Code 7

// T3 Compare -------------------------------
const int32 T3_ES1_FLOAT = 0x00000031;  //Code 17
const int32 T3_ES1_LOW   = 0x00000032;  //Code 18
const int32 T3_ES1_HIGH  = 0x00000033;  //Code 19

const int32 T3_OW_VALID  = 0x00000034;  //Code 20
const int32 T3_OW_FLOAT  = 0x00000035;  //Code 21
const int32 T3_OW_LOW    = 0x00000036;  //Code 22
const int32 T3_OW_HIGH   = 0x00000037;  //Code 23

const int32 T3_ES1_VALID = 0x00000038;  //Code 24
const int32 T3_ES1_LOWI  = 0x0000003E;  //Code 30
const int32 T3_ES1_HIGHI = 0x0000003F;  //Code 31

// T4 Drive -------------------------------
const int32 T4_NOA     = 0x00200000;  //Code 0
const int32 T4_LOW     = 0x00220000;  //Code 2
const int32 T4_HIGH    = 0x00230000;  //Code 3
const int32 T4_OFF     = 0x00240000;  //Code 4
const int32 T4_ON      = 0x00250000;  //Code 5
const int32 T4_ON_LOW  = 0x00260000;  //Code 6
const int32 T4_ON_HIGH = 0x00270000;  //Code 7

// T4 Compare -------------------------------
const int32 T4_ES2_FLOAT = 0x00310000;  //Code 17
const int32 T4_ES2_LOW   = 0x00320000;  //Code 18
const int32 T4_ES2_HIGH  = 0x00330000;  //Code 19

const int32 T4_CW        = 0x003C0000;  //Code 28
// Used for compare verification
const int32 T4_CW_H      = 0x103C0000;  //Code 28  Note: Bit 29 is unused
const int32 T4_CW_L      = 0x203C0000;  //Code 28  Note: Bit 30 is unused

const int32 T4_ES2_VALID = 0x00000038;  //Code 24
const int32 T4_ES2_LOWI  = 0x0000003E;  //Code 30
const int32 T4_ES2_HIGHI = 0x0000003F;  //Code 31

// FATG34EV Misc.
const int32 CLEAR_TG_SEARCH = 0x00001000;
const int32 SET_TG1_SEARCH  = 0x00001100;
const int32 SET_TG2_SEARCH  = 0x00001200;
const int32 SET_TG3_SEARCH  = 0x00001400;
const int32 SET_TG4_SEARCH  = 0x00001800;

// -------------------------------------------------------------------

//NOTE: register names in parens are (TGENZ/PECVX) registers respectively.
//
//Consts to setup TGENX low-speed output conditions (/FAFMTMD register)
//
const int32 FORCE_PASS        = 0x00300000;  //Consts to force TGENX strobe states
const int32 MASK_CT4WIN       = 0x00280000;
const int32 MASK_CT2WIN       = 0x00240000;
const int32 MASK_FLOAT        = 0x00220000;
const int32 MASK_ACTIVE       = 0x00210000;

const int32 SET_DRIVE_HI      = 0x00000300;  //Consts to setup TGENX output
const int32 SET_DRIVE_LO      = 0x00000200;
const int32 SET_IO_ON         = 0x00000C00;
const int32 SET_IO_OFF        = 0x00000800;

const int32 FORCE_DRIVE_HI    = 0x0000000C;  //Consts to override TGENX formatter outputs
const int32 FORCE_DRIVE_LO    = 0x00000008;
const int32 FORCE_IO_ON       = 0x00000003;
const int32 FORCE_IO_OFF      = 0x00000002;
const int32 FORCE_ON_HI       = 0x20 | (FORCE_IO_ON | FORCE_DRIVE_HI);
const int32 FORCE_ON_LO       = 0x20 | (FORCE_IO_ON | FORCE_DRIVE_LO);
const int32 FORCE_OFF_HI      = 0x20 | (FORCE_IO_OFF | FORCE_DRIVE_HI);
const int32 FORCE_OFF_LO      = 0x20 | (FORCE_IO_OFF | FORCE_DRIVE_LO);
const int32 FORCE_HOLD        = 0x30;
const int32 FORCE_CLEAR       = 0x20;

//
//Consts to setup TGENZ low-speed output conditions (/TGMODE register)
//

const int32 DMUX_ENABLE        = 0x00B00000;  //Drive MUX
const int32 DMUX_DISABLE       = 0x00800000;
const int32 CMUX_ENABLE        = 0x00C00000;  //Comp MUX
const int32 CMUX_DISABLE       = 0x00800000;

const int32 EVc_MAX_TPINS  = PINS_PER_TPA;  //512;
const int32 EVc_MAX_CTMUPINS  = 1024;
const int32 CPM_first	   = 16;  //First location of pattern used by timing calibration.
const int32 CPM_last	   = 128;  //Last  location of pattern used by timing calibration.

const int32 nom_MARKER_COMP_SPAN = 0xC8;   //200
const int32 nom_MARKER_DRIVE_SPAN = 0xC8;  //200

const tr_float_t HalfCalLSB = -3.90625e-12;  //Used to try and prevent rounding errors.

const int32 SET_SS_MODE  = 0x10000;
const int32 SET_DDR_MODE = 0x20000;


/* This enum list will be used in a function to select one of the enum EVc_DNT_MARKER_DACS below.
   This is needed due to the non-sequencial addressing of the DACS as well as even/pin considerations. */

enum EVc_DNT_DAC_TYPES
{
   EVc_MARKER_DAC
};

enum EVc_MARKER_VERNS
{
   EVc_VERN_T1,
   EVc_VERN_T2,
   EVc_VERN_T3,
   EVc_VERN_T4,
   EVc_VERN_CT1,
   EVc_VERN_CT2,
   EVc_VERN_CT3,
   EVc_VERN_CT4,
   EVc_MAX_VERN
};

enum EVc_TGENX_MKRS
{
   SELECT_TG1 = 1,
   SELECT_TG2 = 2,
   SELECT_TG3 = 4,
   SELECT_TG4 = 8
};

enum EVc_COMP_VOLT_SELECT
{
   EVc_USE_CVH,
   EVc_USE_CVL
};

const int32 EVc_MARKER_DACS_PER_PIN = 8 ;//add code here

const int32 EVc_BLOCK_WRITE_BUFFER_SIZE = 1000;

const int32 CAL_TIMESET	    = 0x0;

const int32 CPA_stop_count  = 100;
const int32 CPA_ifail_count = (CPA_stop_count - 20);

//Rise time of driver edge
const tr_float_t dspc_VperS = 1.5e9;  //NEW 1/2 Slew rate (in gV/S).
//Rise time of composite pulse
const tr_float_t tcal_VperS = 3.0e9;  //Slew rate (in gV/S)

const tr_float_t Max_Offset = 4.99e-9;  //Max allowable offset between marker cal factors.

inline double EVc_Min(double a, double b)
{
   if (a == TR_NO_FLOAT) return b;
   if (b == TR_NO_FLOAT) return a;
   return ((a < b) ? a : b);
}
inline double EVc_Max(double a, double b)
{
   if (a == TR_NO_FLOAT) return b;
   if (b == TR_NO_FLOAT) return a;
   return ((a > b) ? a : b);
};

#endif  //ifndef TIMECALDEFS_HXX
