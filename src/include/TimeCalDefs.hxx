////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1997 by LTX,                 //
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
// Module: TimCalDefs.hxx
// Created: Nov 05, 1997
// Description:
//         Include file for Delta-Series timing calibration.
// History:
//          11/05/97 -mpb- New!
//            000225 -mpb- LTXun09633 - Update enums for VX500.  Removed D50 code.
//            000503 -mpb- LTXun10042 - Moved CTMU specific consts into wtdts2070.hxx
//            030612 -mpb- LTXun21566 - Add new compare enums.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMCALDEFS_HXX)
#define TIMCALDEFS_HXX

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>  //For int32, tr_float_t, etc.
#endif

#if !defined(TESTER_CONFIG_H)
#include <tester_config.h>  //For PINS_PER_TPA
#endif

/* ***************************************************************************** */
/* Timing cal info that needs to be both TC and TPA */

/* Define types of marker offsets to be stored */
enum EVc_TimeCalDriveDataIndex
{
#if 0
   EVc_DRIVE_MIN_OFFSET,   /* Minimum offset value for drive */
#endif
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
#if 0
   EVc_COMP_CT1_MIN_OFFSET,   /* Minimum offset value for compare */
#endif
   EVc_COMP_OW_FLOAT_DATA,
   EVc_COMP_OW_VALID_DATA,
   EVc_COMP_OW_LOW_DATA,
   EVc_COMP_OW_HIGH_DATA,
   EVc_COMP_ES1_FLOAT_DATA,
   EVc_COMP_ES1_LOW_DATA,
   EVc_COMP_ES1_LOWI_DATA,
   EVc_COMP_ES1_HIGH_DATA,
   EVc_COMP_ES1_HIGHI_DATA,
   EVc_COMP_ES3_FLOAT_DATA,
   EVc_COMP_ES3_LOW_DATA,
   EVc_COMP_ES3_HIGH_DATA,
   EVc_MAX_CT1_DATA_INDEX
};

enum EVc_TimeCalCT2DataIndex
{
#if 0
   EVc_COMP_CT2_MIN_OFFSET,   /* Minimum offset value for compare */
#endif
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

/* define the size of the arrays offsets to be stored */
static const int32 EVc_TG_MODE_SIZES[] =
{
   EVc_MAX_DRIVE_DATA_INDEX,
   EVc_MAX_DRIVE_DATA_INDEX,
   EVc_MAX_DRIVE_DATA_INDEX,
   EVc_MAX_DRIVE_DATA_INDEX,

#if 0
   EVc_MAX_CT1_DATA_INDEX,
   EVc_MAX_CT2_DATA_INDEX,
   EVc_MAX_CT1_DATA_INDEX,
   EVc_MAX_CT2_DATA_INDEX,
   1,   /* Waveform Capture Offsets */
   1
#elif defined(VX250)
   EVc_MAX_CT1_DATA_INDEX,
   EVc_MAX_CT2_DATA_INDEX,
   5   /* Waveform Capture Offsets */
#endif   
};

static const char *EVc_DNT_EDGEDAC_NAMES[] =
{
   "DELAY HILO",
   "WIDTH HILO",
   "DELAY ONOFF",
   "WIDTH ONOFF",
#if 0
   "DELAY HRESP",
   "WIDTH HRESP",
   "DELAY LRESP",
   "WIDTH LRESP"
#endif   
};

#if 0
static const char *EVc_DNT_MKRDAC_NAMES[] =
{
   "T1 Span",
   "T2 Span",
   "T3 Span",
   "T4 Span",
   "CT1 Span",
   "CT2 Span",
   "CT3 Span",
   "CT4 Span"
};
#elif defined(VX250)
static const char *EVc_DNT_MKRDAC_NAMES[] =
{
   "CT1 Span",
   "CT2 Span",
   "T1 Span",
   "T2 Span",
   "T3 Span",
   "T4 Span"
};
#endif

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

//const int32 MOD32(int32 _dc_) { return ((_dc_) % 32); }
//const int32 MOD16(int32 _dc_) { return ((_dc_) % 16); }
//const int32 MOD8(int32 _dc_) { return ((_dc_) % 8); }
//const int32 MOD4(int32 _dc_) { return ((_dc_) % 4); }
//const int32 MOD2(int32 _dc_) { return ((_dc_) % 2); }

//Zero in field of ones
//const int32 ZERO32(int32 _zdc_) { return (-1 ^ (1 << MOD32(_zdc_))); }
//const int32 ZERO16(int32 _zdc_) { return (-1 ^ (1 << MOD16(_zdc_))); }
//const int32 ZERO8(int32 _zdc_) { return (-1 ^ (1 << MOD8(_zdc_))); }
//const int32 ZERO4(int32 _zdc_) { return (-1 ^ (1 << MOD4(_zdc_))); }
//const int32 ZERO2(int32 _zdc_) { return (-1 ^ (1 << MOD2(_zdc_))); }
            
//One in field of zroes
//const int32 ONE32(int32 _odc_) { return (1 << MOD32(_odc_)); }
//const int32 ONE16(int32 _odc_) { return (1 << MOD16(_odc_)); }
//const int32 ONE8(int32 _odc_) { return (1 << MOD8(_odc_)); }
//const int32 ONE4(int32 _odc_) { return (1 << MOD4(_odc_)); }
//const int32 ONE2(int32 _odc_) { return (1 << MOD2(_odc_)); }

// End Macro Section

// TCAL-Specific Constants <<IPB>>

#define TPTCAL_LBTP_EL (0.0 nS)  //Default electrical length given an LBTP (in pS)

// End Constants Section <<IPB>>

//extern void ev_PT_mark_mem_dirty (int vec, int mem_num);

// *********************************************
// ********** VX500 const definitions **********
// *********************************************

#if 0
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

const int32 T1_ES3_FLOAT = 0x00000039;  //Code 25
const int32 T1_ES3_LOW   = 0x0000003A;  //Code 26
const int32 T1_ES3_HIGH  = 0x0000003B;  //Code 27

const int32 T1_OW_VALID = 0x00000034;  //Code 20
const int32 T1_OW_FLOAT = 0x00000035;  //Code 21
const int32 T1_OW_LOW   = 0x00000036;  //Code 22
const int32 T1_OW_HIGH  = 0x00000037;  //Code 24

// T2 Drive -------------------------------
const int32 T2_NOA     = 0x00200000;
const int32 T2_LOW     = 0x00220000;
const int32 T2_HIGH    = 0x00230000;
const int32 T2_OFF     = 0x00240000;
const int32 T2_ON      = 0x00250000;
const int32 T2_ON_LOW  = 0x00260000;
const int32 T2_ON_HIGH = 0x00270000;

// T2 Compare -------------------------------
const int32 T2_CW       = 0x003C0000;  //Code 28

const int32 T2_ES2_FLOAT = 0x00390000;  //Code 25
const int32 T2_ES2_LOW   = 0x003A0000;  //Code 26
const int32 T2_ES2_HIGH  = 0x003B0000;  //Code 27

// FATG12EV Misc.
const int32 CLEAR_EAM_BITS   = 0x00001000;
const int32 CLEAR_SYNC_CLOCK = 0x00008000;
const int32 SET_SYNC_CLOCK   = 0x0000C000;

// T3 Drive -------------------------------
const int32 T3_NOA     = 0x00000020;
const int32 T3_LOW     = 0x00000022;
const int32 T3_HIGH    = 0x00000023;
const int32 T3_OFF     = 0x00000024;
const int32 T3_ON      = 0x00000025;
const int32 T3_ON_LOW  = 0x00000026;
const int32 T3_ON_HIGH = 0x00000027;

// T3 Compare -------------------------------
const int32 T3_ES1_FLOAT = 0x00000031;
const int32 T3_ES1_LOW   = 0x00000032;
const int32 T3_ES1_HIGH  = 0x00000033;

const int32 T3_ES3_FLOAT = 0x00000039;
const int32 T3_ES3_LOW   = 0x0000003A;
const int32 T3_ES3_HIGH  = 0x0000003B;

const int32 T3_OW_VALID = 0x00000034;
const int32 T3_OW_FLOAT = 0x00000035;
const int32 T3_OW_LOW   = 0x00000036;
const int32 T3_OW_HIGH  = 0x00000037;

// T4 Drive -------------------------------
const int32 T4_NOA     = 0x00200000;
const int32 T4_LOW     = 0x00220000;
const int32 T4_HIGH    = 0x00230000;
const int32 T4_OFF     = 0x00240000;
const int32 T4_ON      = 0x00250000;
const int32 T4_ON_LOW  = 0x00260000;
const int32 T4_ON_HIGH = 0x00270000;

// T4 Compare -------------------------------
const int32 T4_CW       = 0x003C0000;

const int32 T4_ES2_FLOAT = 0x00390000;
const int32 T4_ES2_LOW   = 0x003A0000;
const int32 T4_ES2_HIGH  = 0x003B0000;

// FATG34EV Misc.
const int32 CLEAR_TG_SEARCH = 0x00001000;
const int32 SET_TG1_SEARCH  = 0x00001100;
const int32 SET_TG2_SEARCH  = 0x00001200;
const int32 SET_TG3_SEARCH  = 0x00001400;
const int32 SET_TG4_SEARCH  = 0x00001800;

// -------------------------------------------------------------------

//NOTE: register names in parens are (TGENX/FARMNT) registers respectively.
//
//Consts to setup TGENX low-speed output conditions (FAFMTMD register)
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
//Consts to setup TGENX low-speed output conditions (TGMODE/FATGMD register)
//

//Consts to select TGENX DCOMP output
const int32 DCOMP_COMP_MKRS   = 0x00180000;  //Monitor CT1 - CT4 (div 2) selected by FATSPTR set to 4 - 7
const int32 DCOMP_HILO        = 0x00190000;
const int32 DCOMP_ONOFF       = 0x001A0000;
const int32 DCOMP_COMPLO      = 0x001B0000;
const int32 DCOMP_COMPHI      = 0x001C0000;
const int32 DCOMP_VTEST_DIV2  = 0x001D0000;
const int32 DCOMP_VTEST_DIV1K = 0x001E0000;
const int32 DCOMP_AC_TESTPATH = 0x001F0000;  //??

const int32 SYNC_FREERUN      = 0x00006000;
const int32 SYNC_GATED        = 0x00005000;
const int32 SYNC_OFF          = 0x00000800;
const int32 SYNC_T1T2         = 0x00000A00;
const int32 SYNC_T3T4         = 0x00000C00;

const int32 MUX_ENABLE        = 0x00000180;  //Drive MUX
const int32 MUX_DISABLE       = 0x00000100;

const int32 MODE_EWM          = 0x00000040;
const int32 MODE_HFM          = 0x00000060;
const int32 MODE_NO_EAM       = 0x00000010;
const int32 MODE_EAM          = 0x00000018;

//Consts to setup the TGENX waveform sample source (FATSPTR register)
const int32 WFSEL_NORM        = 0x04000000;  //Sample compare signals from testhead
const int32 WFSEL_HION        = 0x05000000;  //Sample Hi and ON outputs
const int32 WFSEL_ER2ER1      = 0x06000000;  //Sample bits 28 & 27
const int32 WFSEL_ER4ER3      = 0x07000000;  //Sample bits 30 & 29

const int32 ERROR_CLEAR       = 0x80000000;  //Clear bits 27 - 30 of FATSPTR

const tr_float_t HalfCalLSB = -3.90625e-12;  //Used to try and prevent rounding errors.

// *********************************************
// ********** VX250 const definitions **********
// *********************************************

#elif defined(VX250)
//These consts are used by the LoadTiming function to insert the correct
//response format code into the data written to the TG registers.
//const int32 MarkerMask	      = 0xFFC00;  //Mask off the vernier bits.
//const int32 PeriodMask	      = 0xFFFF8;  //Mask off the vernier bits.

const int32 T1_NOA     = 0x00000008;
const int32 T1_LOW     = 0x0000000A;
const int32 T1_HIGH    = 0x0000000B;
const int32 T1_OFF     = 0x0000000C;
const int32 T1_ON      = 0x0000000D;
const int32 T1_ON_LOW  = 0x0000000E;
const int32 T1_ON_HIGH = 0x0000000F;
const int32 T2_NOA     = 0x08000000;
const int32 T2_LOW     = 0x0A000000;
const int32 T2_HIGH    = 0x0B000000;
const int32 T2_OFF     = 0x0C000000;
const int32 T2_ON      = 0x0D000000;
const int32 T2_ON_LOW  = 0x0E000000;
const int32 T2_ON_HIGH = 0x0F000000;

const int32 T3_NOA     = 0x00000020;
const int32 T3_LOW     = 0x00000022;
const int32 T3_HIGH    = 0x00000023;
const int32 T3_OFF     = 0x00000024;
const int32 T3_ON      = 0x00000025;
const int32 T3_ON_LOW  = 0x00000026;
const int32 T3_ON_HIGH = 0x00000027;
const int32 T4_NOA     = 0x20000000;
const int32 T4_LOW     = 0x22000000;
const int32 T4_HIGH    = 0x23000000;
const int32 T4_OFF     = 0x24000000;
const int32 T4_ON      = 0x25000000;
const int32 T4_ON_LOW  = 0x26000000;
const int32 T4_ON_HIGH = 0x27000000;

const int32 T3_ES1_FLOAT = 0x00000031;
const int32 T3_ES1_LOW   = 0x00000032;
const int32 T3_ES1_HIGH  = 0x00000033;

const int32 T3_ES2_FLOAT = 0x00000039;
const int32 T3_ES2_LOW   = 0x0000003A;
const int32 T3_ES2_HIGH  = 0x0000003B;

const int32 T3_ES3_FLOAT = 0x0000003D;
const int32 T3_ES3_LOW   = 0x0000003E;
const int32 T3_ES3_HIGH  = 0x0000003F;

const int32 T3_WIN      = 0x00000030;
const int32 T3_CW_VALID = 0x00000034;
const int32 T3_CW_FLOAT = 0x00000035;
const int32 T3_CW_LOW   = 0x00000036;
const int32 T3_CW_HIGH  = 0x00000037;

const int32 T4_ES1_FLOAT = 0x31000000;
const int32 T4_ES1_LOW   = 0x32000000;
const int32 T4_ES1_HIGH  = 0x33000000;

const int32 T4_ES2_FLOAT = 0x39000000;
const int32 T4_ES2_LOW   = 0x3A000000;
const int32 T4_ES2_HIGH  = 0x3B000000;

const int32 T4_ES3_FLOAT = 0x3D000000;
const int32 T4_ES3_LOW   = 0x3E000000;
const int32 T4_ES3_HIGH  = 0x3F000000;

const int32 T4_WIN = 0x30000000;
const int32 T4_CW_VALID = 0x34000000;
const int32 T4_CW_FLOAT = 0x35000000;
const int32 T4_CW_LOW   = 0x36000000;
const int32 T4_CW_HIGH  = 0x37000000;

//NOTE: register names in parens are (TGENX/FARMNT) registers respectively.
//
//Consts to setup TGENX low-speed output conditions (FAFMTMD register)
//

//Consts to select TGENX DCOMP output
const int32 DCOMP_HILO        = 0x19000000;
const int32 DCOMP_ONOFF       = 0x1A000000;
const int32 DCOMP_COMPHI      = 0x1B000000;
const int32 DCOMP_COMPLO      = 0x1C000000;
const int32 DCOMP_VTEST_DIV2  = 0x1D000000;
const int32 DCOMP_VTEST_DIV2K = 0x1E000000;
const int32 DCOMP_REFCLK      = 0x1F000000;  //Name??

const int32 FORCE_PASS        = 0x00080000;  //Consts to force TGENX strobe states
const int32 MASK_VALID        = 0x00040000;
const int32 MASK_FLOAT        = 0x00020000;
const int32 MASK_ACTIVE       = 0x00010000;

const int32 SET_DRIVE_HI      = 0x00000300;  //Consts to setup TGENX output
const int32 SET_DRIVE_LO      = 0x00000200;
const int32 SET_IO_ON         = 0x00000C00;
const int32 SET_IO_OFF        = 0x00000800;

const int32 FORCE_DRIVE_NONE  = 0x00000000;  //Consts to override TGENX formatter outputs
const int32 FORCE_DRIVE_HI    = 0x0000000C;
const int32 FORCE_DRIVE_LO    = 0x00000008;
const int32 FORCE_IO_NONE     = 0x00000000;
const int32 FORCE_IO_ON       = 0x00000003;
const int32 FORCE_IO_OFF      = 0x00000002;
const int32 FORCE_ON_HI       = 0x10 | (FORCE_IO_ON | FORCE_DRIVE_HI);
const int32 FORCE_ON_LO       = 0x10 | (FORCE_IO_ON | FORCE_DRIVE_LO);
const int32 FORCE_OFF_HI      = 0x10 | (FORCE_IO_OFF | FORCE_DRIVE_HI);
const int32 FORCE_OFF_LO      = 0x10 | (FORCE_IO_OFF | FORCE_DRIVE_LO);
const int32 FORCE_CLEAR       = 0x10;

//Consts to setup TGENX (SETUP/FASETUP register)
const int32 VERN_TEST_ON      = 0x07000000;  //Turn on AND reset oscillator
const int32 SCPS_ADD_1NS      = 0x00050000;  //Add fixed 1nS delay to sync clock PS
//const int32 FPS_ADD_2NS       = 0x00009000;  //Add time to fail clock PS
//const int32 FPS_ADD_4NS       = 0x0000A000;
//const int32 FPS_ADD_6NS       = 0x0000B000;
//const int32 FPS_ADD_8NS       = 0x0000C000;
//const int32 FPS_ADD_10NS      = 0x0000D000;
//const int32 FPS_ADD_12NS      = 0x0000E000;
//const int32 FPS_ADD_14NS      = 0x0000F000;
const int32 PS_ADD_1NS        = 0x00000050;  //Add fixed 1nS delay to PS
//const int32 RTD_MIN_46        =0x00000060;
//const int32 RTD_MIN_20        =0x00000040;

//Consts to setup TGENX modes (TGMODE/FATGMD register)
const int32 SYNC_FREERUN      = 0xC0000000;
const int32 SYNC_GATED        = 0xA0000000;
const int32 SYNC_OFF          = 0x10000000;
const int32 SYNC_T1T2         = 0x14000000;
const int32 SYNC_T3T4         = 0x18000000;

const int32 MUX_ENABLE        = 0x03000000;  //Drive MUX
const int32 MUX_DISABLE       = 0x02000000;

const int32 MODE_EWM          = 0x00800000;
const int32 MODE_HFM          = 0x00A00000;
const int32 MODE_SMM          = 0x00C00000;

const int32 EXPS_TG1          = 0x00000100;
const int32 EXPS_TG2          = 0x00000200;
const int32 EXPS_TG3          = 0x00000400;
const int32 EXPS_TG4          = 0x00000800;

//Consts to setup the TGENX waveform sample source (FATSPTR register)
const int32 WFSEL_NORM        = 0x04000000;  //Sample compare signals from testhead
const int32 WFSEL_HION        = 0x05000000;  //Sample Hi and ON outputs
const int32 WFSEL_ER2ER1      = 0x06000000;  //Sample bits 28 & 27
const int32 WFSEL_ER4ER3      = 0x07000000;  //Sample bits 30 & 29

const int32 ERROR_CLEAR       = 0x80000000;  //Clear bits 27 - 30 of FATSPTR

//Consts to enable ACPMU and Compare MUX (FAMODE register)
const int32 COMP_MUX_WP        = 0x01000000;
const int32 ACPMU_RHI_ENABLE   = 0x00003000;
const int32 ACPMU_RHI_DISABLE  = 0x00002000;
const int32 ACPMU_RLO_ENABLE   = 0x00000C00;
const int32 ACPMU_RLO_DISABLE  = 0x00000800;

//Consts to add fixed delays (FACAPDLY register)
const int32 HSDC_EN_CH0       = 0x06000000;  //Enable HSDC for pin 0
const int32 HSDC_DIS_CH0      = 0x04000000;  //Disable HSDC for pin 0
const int32 HSDC_EN_CH8       = 0x18000000;  //Enable HSDC for pin 8
const int32 HSDC_DIS_CH8      = 0x10000000;  //Disable HSDC for pin 8

const int32 EPS_ADD_2NS       = 0x000C0000;  //Add a fixed 2nS delay to EPS
const int32 FPS_ADD_2NS       = 0x00003000;  //Add a fixed 2nS delay to FPS

const tr_float_t HalfCalLSB = -7.812500e-12;  //Used to try and prevent rounding errors.
#endif  //#elif defined(VX250)

const int32 EVc_MAX_TPINS  = PINS_PER_TPA;  //512;
const int32 EVc_MAX_CTMUPINS  = 256;
const int32 CPM_first	   = 16;  //First location of pattern used by timing calibration.
const int32 CPM_last	   = 17;  //Last  location of pattern used by timing calibration.

/* Nominal values for TGENX marker span DACs */
#if 0
const int32 nom_MARKER_COMP_SPAN_FCT = 0x91;   //145  Ando
const int32 nom_MARKER_DRIVE_SPAN_FCT = 0x91;  //145  Ando
#endif  

const int32 nom_MARKER_COMP_SPAN = 0xC8;   //200
const int32 nom_MARKER_DRIVE_SPAN = 0xC8;  //200

/* Nominal values for FARMNT 'Edge' chip DACs */
const int32 nom_EDGE_COMP_SPAN = 0xFF;
const int32 nom_EDGE_COMP_WIDTH = 0x7F;
const int32 nom_EDGE_DRIVE_SPAN = 0xFF;
const int32 nom_EDGE_DRIVE_WIDTH = 0x7F;

/*struct EVk_PS_Capture_cal_t
{
      int ps_tgenx;
      int ps_sync;
};*/

enum EVc_PS_CAPT_TYPES
{
   EVc_PS_TGENX,     /* Per Pin */
   EVc_PS_SYNC,      /* Per Pin */
   EVc_PS_PIN_FAIL,  /* Per Pin */
   EVc_PS_SCGEN,     /* Per FARMNT */
   EVc_PS_FARM_FAIL, /* Per FARMNT */
   EVc_PS_EXTEND,    /* Per FARMNT */
   EVc_PS_SCOPE,     /* Per TSINT */
#if 0
   EVc_PS_TSINT_SCGEN,  /* Per TSINT, SCGEN PS Capture */
   EVc_PS_TGEN8E_FAIL /* Per (EVEN) Pin TGEN8E for FCT Ando */
#else
   EVc_PS_TSINT_SCGEN  /* Per TSINT, SCGEN PS Capture */
#endif
};

/* This enum list will be used in a function to select one of the enum EVc_DNT_MARKER_DACS below.
   This is needed due to the non-sequencial addressing of the DACS as well as even/pin considerations. */

enum EVc_DNT_DAC_TYPES
{
   EVc_MARKER_DAC,
#if 0
   EVc_MARKER_DAC2,				/* vx125 Ando   */
#endif
   EVc_EDGECHIP_DAC
};

#if 0
enum EVc_DNT_EDGECHIP_DACS
{
   EVc_EDGE_DELAY_HILO,
   EVc_EDGE_DELAY_ONOFF,
   EVc_EDGE_WIDTH_HILO,
   EVc_EDGE_WIDTH_ONOFF,
   EVc_MAX_EDGE_DAC
};

enum EVc_DNT_MARKER_DACS
{
   EVc_MARKER_SPAN_T1,
   EVc_MARKER_SPAN_T2,
   EVc_MARKER_SPAN_T3,
   EVc_MARKER_SPAN_T4,
   EVc_MARKER_SPAN_CT1,
   EVc_MARKER_SPAN_CT2,
   EVc_MARKER_SPAN_CT3,
   EVc_MARKER_SPAN_CT4,
   EVc_MAX_MARKER_DAC
};
#elif defined(VX250)
enum EVc_DNT_EDGECHIP_DACS
{
   EVc_EDGE_DELAY_HILO,
   EVc_EDGE_WIDTH_HILO,
   EVc_EDGE_DELAY_ONOFF,
   EVc_EDGE_WIDTH_ONOFF,
   EVc_EDGE_DELAY_HRESP,
   EVc_EDGE_WIDTH_HRESP,
   EVc_EDGE_DELAY_LRESP,
   EVc_EDGE_WIDTH_LRESP,
   EVc_MAX_EDGE_DAC
};

enum EVc_DNT_MARKER_DACS
{
   EVc_MARKER_SPAN_CT1,
   EVc_MARKER_SPAN_CT2,
   EVc_MARKER_SPAN_T1,
   EVc_MARKER_SPAN_T2,
   EVc_MARKER_SPAN_T3,
   EVc_MARKER_SPAN_T4,
   EVc_MAX_MARKER_DAC
};

/* enums for accessing the vernier DACs on the FARMNT board.
   They are to be used for data written to bits 18 - 22 of the FAAPFG register. */
enum EVc_DNT_FARM_DAC_ADDRS
{
   /* "Edge" chip DACs */
   EVc_EDGE_VDEL_DHILO,   /* HI/LO Delay DAC */
   EVc_EDGE_VDEL_DONOFF,  /* ON/OFF Delay DAC */
   EVc_EDGE_VWID_DHILO,   /* HI/LO Width DAC */
   EVc_EDGE_VWID_DONOFF,  /* ON/OFF Width DAC */
   EVc_EDGE_VDEL_LRS_EVEN, /* LO Resp Delay DAC */
   EVc_EDGE_VDEL_LRS_ODD,
   EVc_EDGE_VWID_LRS_EVEN, /* LO Resp Width DAC */
   EVc_EDGE_VWID_LRS_ODD,
   EVc_EDGE_VDEL_HRS_EVEN, /* HI Resp Delay DAC */
   EVc_EDGE_VDEL_HRS_ODD,
   EVc_EDGE_VWID_HRS_EVEN, /* HI Resp Width DAC */
   EVc_EDGE_VWID_HRS_ODD,
   /* Marker DACs */
   EVc_FARMNT_VDAC_T2, /* VDAC3 */
   EVc_FARMNT_VDAC_T1, /* VDAC2 */
   EVc_FARMNT_VDAC_CT2, /* VDAC5 */
   EVc_FARMNT_VDAC_CT1, /* VDAC4 */
   EVc_FARMNT_VDAC_T4_EVEN, /* VDAC?_EVEN */
   EVc_FARMNT_VDAC_T3_EVEN, /* VDAC?_EVEN */
   EVc_FARMNT_VDAC_T4_ODD,  /* VDAC?_ODD */
   EVc_FARMNT_VDAC_T3_ODD   /* VDAC?_ODD */
};
#endif

enum EVc_TGENX_MKRS
{
   SELECT_TG1 = 1,
   SELECT_TG2 = 2,
   SELECT_TG3 = 4,
   SELECT_TG4 = 8
};

#if 0
const int32 EVc_MARKER_DACS_PER_PIN = 8;
const int32 EVc_EDGE_DACS_PER_PIN = 4;

#elif defined(VX250)
const int32 EVc_MARKER_DACS_PER_PIN = 6;
const int32 EVc_EDGE_DACS_PER_PIN = 8;
#else
const int32 EVc_MARKER_DACS_PER_PIN = 6;
const int32 EVc_EDGE_DACS_PER_PIN = 8;
#endif

const int32 EVc_BLOCK_WRITE_BUFFER_SIZE = 1000;

const int32 CAL_TIMESET	    = 0x0;

const int32 CPA_stop_count  = 100;
const int32 CPA_ifail_count = (CPA_stop_count - 20);

const int32 Repeat_len = 15;  //No. of loops for repeatability

//Rise time of driver edge
const tr_float_t dspc_VperS = 1.5e9;  //NEW 1/2 Slew rate (in gV/S).
//Rise time of composite pulse
const tr_float_t tcal_VperS = 3.0e9;  //Slew rate (in gV/S)

const tr_float_t TMUX_Relay_Delay = 60e-3;  //Settling delay for TMUX relays (Also used for ACPMU relays)

const tr_float_t Max_Offset = 4.99e-9;  //Max allowable offset between marker cal factors.

const tr_float_t Verify_Start = 100e-9;
const tr_float_t Verify_increment = 1e-9;
const int32 Verify_num_of_steps = 50;

//Here are the pin levels used for standard timing calibration.
static const tr_float_t CalLevelVil = 0.0;
//static const tr_float_t CalLevelVil_HV = 0.0;//jrm - RMV
static const tr_float_t CalLevelVih = 3.0;
//static const tr_float_t CalLevelVih_HV = 20.0;
static const tr_float_t VihVilDiff = CalLevelVih - CalLevelVil;
//static const tr_float_t VihVilDiff_HV = CalLevelVih_HV - CalLevelVil_HV;
//Set VREF, VIL->VIH transition, and VIH->VIL transition levels to half way between VIL and VIH.
static const tr_float_t CalLevelVref = 1.5;  //CalLevelVil + (VihVilDiff / 2);
//static const tr_float_t CalLevelVref_HV = 6.0;  //CalLevelVil + (VihVilDiff / 2);

//NOTE:  The calculated static consts below (commented out) do not seem to work!
//       for some strange reason, the compiler doesn't make the correct calculation!
//       I tried a small test file and the mechanism seems to work fine.  -mpb- 11/20/96
//static const tr_float_t CalLevelVilVih = CalLevelVil + (VihVilDiff / 2);
static const tr_float_t CalLevelVilVih = 1.5;
//static const tr_float_t CalLevelVilVih_HV = 10.0;
//static const tr_float_t CalLevelVihVil = CalLevelVil + (VihVilDiff / 2);
static const tr_float_t CalLevelVihVil = 1.5;
//static const tr_float_t CalLevelVihVil_HV = 10.0;
//Set OnHi to VREF + 1/4 of VIH-VIL
//Set OnLo to VREF - 1/4 of VIH-VIL
//static const tr_float_t CalLevelOnHi = CalLevelVref + (VihVilDiff / 4);
static const tr_float_t CalLevelOnHi = 2.25;
//static const tr_float_t CalLevelOnHi_HV = 15.0;
//static const tr_float_t CalLevelOnLo = CalLevelVref - (VihVilDiff / 4);
static const tr_float_t CalLevelOnLo = 0.75;
//static const tr_float_t CalLevelOnLo_HV = 5.0;
//Set OffHi to VIL + 1/4 of VIH-VIL
//Set OffLo to VIH - 1/4 of VIH-VIL
//static const tr_float_t CalLevelOffHi = CalLevelVil + (VihVilDiff / 4);
static const tr_float_t CalLevelOffHi = 0.75;
//static const tr_float_t CalLevelOffHi_HV = 5.0;
//static const tr_float_t CalLevelOffLo = CalLevelVih - (VihVilDiff / 4);
static const tr_float_t CalLevelOffLo = 2.25;
//static const tr_float_t CalLevelOffLo_HV = 15.0;

const tr_float_t DCLNODE_TO_RELAY = 467.37e-12;  //Empirically derived Hybrid to DCL length offset.
const tr_float_t EVc_LBTP_LENGTH_MIN = 1.6e-9;  //Min one-way length from DCL to TP
const tr_float_t EVc_LBTP_LENGTH_MAX = 2.3e-9;  //Max one-way length from DCL to TP
const tr_float_t EVc_LBTP_LENGTH_64_MIN = 2.3e-9;  //Min length for each 64th pin
const tr_float_t EVc_LBTP_LENGTH_64_MAX = 2.7e-9;  //Max length for each 64th pin

//enum used to denote the timing calibration file type.
enum evK_CalFileType
{
   EVc_Normal_Cal,
   EVc_Diag_SBC_Cal,    //No longer used
   EVc_Diag_FRZ_Cal,    //No longer used
   EVc_Diag_EDGE_Cal,   //No longer used
   EVc_Diag_AWIND_Cal,  //No longer used
   EVc_Diag_FWIND_Cal,  //No longer used
   EVc_Diag_MUX_Cal,    //No longer used - future?
   EVc_Focus_Cal,
   EVc_Diag_STD_Cal,
   EVc_SysInfo,
   EVc_Diag_HV_Cal,
   EVc_HV_Cal
};

#endif  //ifndef TIMECALDEFS_HXX

