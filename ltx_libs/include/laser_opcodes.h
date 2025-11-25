/*******************************************************************************
 *    This header file is the property of LTX Corporation.
 *
 *          Copyright 1989, LTX Corporation
 *
 *
 *  LASER_OPCODES.H -- Opcodes and Syntax constants for the LASER
 *                  
 *
 *  REVISION HISTORY: (Most Recent First) 
 *     
 *  Mar-29-94   alski   Added ALIGN_WORD to structs.
 *  Mar-19-92   blk     Merged all 4.3 software with 4.4.
 ***********************************************
 *  Feb-21-92   BLK     Added a laser diag load structure.
 *  Feb-14-92   BLK     changed the size of READ_SML_ALIGN_DATA to array of 6 floats
 *  Jan-06-91   HCM     Added die_4_1, die_4_2, die_5_1, and die_5_2 to LASER_WAFER
 *  Nov-91      DRE     Numerous changes for LX100.
 ************************************************
 *  Dec-11-91   Wendy   ANSI task force, added protection
 *  Oct-21-91   DRE     Added support for PM line and output setting.
 *  Oct-17-91   DRE     Added support for 'with minor flat' for 'set laser prober
 *                      flat orientation to ...' statement.
 *  July 1991   DRE     Constantly updating this file, adding structures, define's,
 *                      etc. to support new syntax and TC based laser driver for LX100.
 *  25-Jun-91   DRE     Added definitions for new action packet opcodes for LX100.
 *                      Also added constant definitions to go in these APs.
 *  24-Jun-91   DRE     Added READ_ENERGY_OPT definition for LX100 development.
 *  20-Dec-89   dre     Added diagnostic opcodes and spares (since diagnostic...
 *                      ...opcode are in Boot ROM, use the spare opcodes     ...
 *                      ...before the diag opcodes to prevent having to burn ...
 *                      ...a new Boot ROM.
 *  15-Dec-89   blk     Added las_upload opcode.
 *  06-Dec-89 ALEX+BLK  Added b_t_opt in BEAM_VEL and defined two constants.
 *  01-Dec-89   ALEX    Added constants for parsing the "fast mode" statements
 *  23-Oct-89   blk     Added 8 new opcodes.
 *  20_Oct-89   blk     Added LAS_READ, LAS_SET, LAS_FAST_MEASURE, LAS_FAST_READ
 *  19-Oct-89   blk     fixed offset to/from struct.
 *  17-Oct-89   blk     Added laser status page opcode.
 *  16-Oct-89   ALEX    Added new opcode LAS_READ_ALARMS.
 *  27-Sep-89   ALEX    Added new opcodes and syntax constants.
 *  19-Jul-89   blk     Created original. 
 *******************************************************************************
 */          
#ifndef LASER_OPCODES_H 
#define LASER_OPCODES_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif



/*******************************************************************************
 *                            LASER OPCODES
 *******************************************************************************
 */                     


                                                               /*Hex,Dec */
#define LAS_EOP                     0x01                       /*---,--- */
#define LAS_MANUAL_CONT             TM_MAX_GLOBAL_OP + 0x02    /* 41, 65 */

#define LAS_MOVE_BEAM               TM_MAX_GLOBAL_OP + 0x03    /* 42, 66 */
#define LAS_SET_BEAM                TM_MAX_GLOBAL_OP + 0x04    /* 43, 67 */
#define LAS_OFFSET_BEAM             TM_MAX_GLOBAL_OP + 0x05    /* 44, 68 */
#define LAS_OFFSET_TO               TM_MAX_GLOBAL_OP + 0x06    /* 45, 69 */
#define LAS_OFFSET_FROM             TM_MAX_GLOBAL_OP + 0x07    /* 46, 70 */
#define LAS_READ_POS                TM_MAX_GLOBAL_OP + 0x08    /* 47, 71 */
#define LAS_READ_OFFSET             TM_MAX_GLOBAL_OP + 0x09    /* 48, 72 */
#define LAS_READ_STAT               TM_MAX_GLOBAL_OP + 0x0a    /* 49, 73 */
#define LAS_TV_ILLUM                TM_MAX_GLOBAL_OP + 0x0b    /* 4A, 74 */
#define LAS_TV_TIMEOUT              TM_MAX_GLOBAL_OP + 0x0c    /* 4B, 75 */
#define LAS_TV_MAG                  TM_MAX_GLOBAL_OP + 0x0d    /* 4C, 76 */
#define LAS_START_FLAG              TM_MAX_GLOBAL_OP + 0x0e    /* 4D, 77 */
#define LAS_ON_BUTTON               TM_MAX_GLOBAL_OP + 0x0f    /* 4E, 78 */
#define LAS_SET_PUMP                TM_MAX_GLOBAL_OP + 0x10    /* 4F, 79 */
#define LAS_SET_OUTPUT              TM_MAX_GLOBAL_OP + 0x11    /* 50, 80 */
#define LAS_READ_ENERGY             TM_MAX_GLOBAL_OP + 0x12    /* 51, 81 */
#define LAS_SPOT_SZ                 TM_MAX_GLOBAL_OP + 0x13    /* 52, 82 */
#define LAS_PULSE                   TM_MAX_GLOBAL_OP + 0x14    /* 53, 83 */
#define LAS_SET_TRIM                TM_MAX_GLOBAL_OP + 0x15    /* 54, 84 */
#define LAS_SET_TRIM_AT             TM_MAX_GLOBAL_OP + 0x16    /* 55, 85 */
#define LAS_LIMIT_TRIM              TM_MAX_GLOBAL_OP + 0x17    /* 56, 86 */
#define LAS_LIMIT_TRIM_AT           TM_MAX_GLOBAL_OP + 0x18    /* 57, 87 */
#define LAS_CLEAR_LIMITS            TM_MAX_GLOBAL_OP + 0x19    /* 58, 88 */
#define LAS_STOP                    TM_MAX_GLOBAL_OP + 0x1a    /* 59, 89 */
#define LAS_READ_ALARMS             TM_MAX_GLOBAL_OP + 0x1b    /* 5A, 90 */
#define LAS_STATUS                  TM_MAX_GLOBAL_OP + 0x1c    /* 5B, 91 */
#define LAS_READ_ADR                TM_MAX_GLOBAL_OP + 0x1d    /* 5C, 92 */
#define LAS_SET_ADR                 TM_MAX_GLOBAL_OP + 0x1e    /* 5D, 93 */
#define LAS_FAST_MEASURE            TM_MAX_GLOBAL_OP + 0x1f    /* 5E, 94 */
#define LAS_FAST_READ               TM_MAX_GLOBAL_OP + 0x20    /* 5F, 95 */
#define LAS_LIMIT_XING              TM_MAX_GLOBAL_OP + 0x21    /* 60, 96 */
#define LAS_SET_CLOCKS              TM_MAX_GLOBAL_OP + 0x22    /* 61, 97 */
#define LAS_CLR_CLOCKS              TM_MAX_GLOBAL_OP + 0x23    /* 62, 98 */
#define LAS_GATE                    TM_MAX_GLOBAL_OP + 0x24    /* 63, 99 */
#define LAS_CLR_FAST_MODE           TM_MAX_GLOBAL_OP + 0x25    /* 64,100 */
#define LAS_READ_TRKBALL            TM_MAX_GLOBAL_OP + 0x26    /* 65,101 */
#define LAS_DISPLAY                 TM_MAX_GLOBAL_OP + 0x27    /* 66,102 */
#define LAS_INIT                    TM_MAX_GLOBAL_OP + 0x28    /* 67,103 */
#define LAS_NMI                     TM_MAX_GLOBAL_OP + 0x29    /* 68,104 */   
#define LAS_SPARE_2                 TM_MAX_GLOBAL_OP + 0x2a    /* 69,105, Spare 2 */
#define LAS_SPARE_3                 TM_MAX_GLOBAL_OP + 0x2b    /* 6A,106, Spare 3 */
#define LAS_SPARE_4                 TM_MAX_GLOBAL_OP + 0x2c    /* 6B,107, Spare 4 */
#define LAS_SPARE_5                 TM_MAX_GLOBAL_OP + 0x2d    /* 6C,108, Spare 5 */
#define LAS_DIAG_ID                 TM_MAX_GLOBAL_OP + 0x2e    /* 6D,109 */
#define LAS_UPLOAD                  TM_MAX_GLOBAL_OP + 0x2f    /* 6E,110 */
#define LAS_DIAG_DNLD               LAS_UPLOAD
#define LAS_DIAG_REV                TM_MAX_GLOBAL_OP + 0x30    /* 6F,111 */
#define LAS_DIAG_GO                 TM_MAX_GLOBAL_OP + 0x31    /* 70,112 */
#define LAS_DIAG_INTMEM             TM_MAX_GLOBAL_OP + 0x32    /* 71,113 */
#define LAS_DIAG_MEM68K             TM_MAX_GLOBAL_OP + 0x33    /* 72,114 */
#define LAS_DIAG_INTENB             TM_MAX_GLOBAL_OP + 0x34    /* 73,115 */
#define LAS_DIAG_INSTAT             TM_MAX_GLOBAL_OP + 0x35    /* 74,116 */
#define LAS_DIAG_STOPHR             TM_MAX_GLOBAL_OP + 0x36    /* 75,117 */
#define LAS_DIAG_LEDS               TM_MAX_GLOBAL_OP + 0x37    /* 76,118 */
#define LAS_DIAG_READ               TM_MAX_GLOBAL_OP + 0x38    /* 77,119 */
#define LAS_DIAG_WRITE              TM_MAX_GLOBAL_OP + 0x39    /* 78,120 */
/*
 *      New definitions for LX100 (LX100 uses above opcodes as well)
 */
#define LAS_READ_POS_LX100          TM_MAX_GLOBAL_OP + 0x3a    /* 79,121 */
#define LAS_ANGLE_MOVE              TM_MAX_GLOBAL_OP + 0x3b    /* 7A,122 */
#define LAS_MOVE_BEAM_LX100         TM_MAX_GLOBAL_OP + 0x3c    /* 7B,123 */
#define LAS_SET_ENERGY              TM_MAX_GLOBAL_OP + 0x3d    /* 7C,124 */
#define LAS_MOVE_WAFER              TM_MAX_GLOBAL_OP + 0x3e    /* 7D,125 */
#define LAS_READ_WAFER              TM_MAX_GLOBAL_OP + 0x3f    /* 7E,126 */
#define LAS_WAFER                   TM_MAX_GLOBAL_OP + 0x40    /* 7F,127 */
#define LAS_TARGET                  TM_MAX_GLOBAL_OP + 0x41    /* 80,128 */
#define LAS_PARAM                   TM_MAX_GLOBAL_OP + 0x42    /* 81,129 */
#define LAS_PROBER                  TM_MAX_GLOBAL_OP + 0x43    /* 82,130 */
#define LAS_ALIGN                   TM_MAX_GLOBAL_OP + 0x44    /* 83,131 */
#define LAS_FOCUS                   TM_MAX_GLOBAL_OP + 0x45    /* 84,132 */
#define LAS_SET_SYNC_TRIM           TM_MAX_GLOBAL_OP + 0x46    /* 85,133 */
#define LAS_CLR_SYNC_TRIM           TM_MAX_GLOBAL_OP + 0x47    /* 86,134 */
#define LAS_START_DIE               TM_MAX_GLOBAL_OP + 0x48    /* 87,135 */
#define LAS_SET_CHUCK_TEMP          TM_MAX_GLOBAL_OP + 0x49    /* 88,136 */
#define LAS_READ_GALVO_LIMS         TM_MAX_GLOBAL_OP + 0x4a    /* 89,137 */
#define LAS_READ_STAGE_LIMS         TM_MAX_GLOBAL_OP + 0x4b    /* 8A,138 */
#define LAS_FILE_UPDATE             TM_MAX_GLOBAL_OP + 0x4c    /* 8B,139 */
#define LAS_PM_OUTPUT               TM_MAX_GLOBAL_OP + 0x4d    /* 8C,140 */
#define LAS_SET_REMOTE_PM           TM_MAX_GLOBAL_OP + 0x4e    /* 8D,141 */
#define LAS_SET_PM                  TM_MAX_GLOBAL_OP + 0x4f    /* 8E,142 */
#define LAS_UTILITY                 TM_MAX_GLOBAL_OP + 0x50    /* 8F,143 */
#define LAS_PROBE_ALIGN             TM_MAX_GLOBAL_OP + 0X51    /* 90,144 */
#define LAS_SET_PROBE_PARAM         TM_MAX_GLOBAL_OP + 0X52    /* 91,145 */
#define LAS_RD_PROBE_PARAM          TM_MAX_GLOBAL_OP + 0X53    /* 92,146 */
#define LAS_SET_PROBE_PLATE         TM_MAX_GLOBAL_OP + 0X54    /* 93,147 */
#define LAS_SET_Z_STAGE             TM_MAX_GLOBAL_OP + 0X55    /* 94,148 */
#define LAS_RD_FOCUS_DATA           TM_MAX_GLOBAL_OP + 0X56    /* 95,149 */
#define LAS_RD_ALIGN_DATA           TM_MAX_GLOBAL_OP + 0X57    /* 96,150 */

#define LAS_MAX_OPCODE              LAS_RD_ALIGN_DATA


/*******************************************************************************
 *                         OPCODE STRUCTURES
 *******************************************************************************
 */



typedef struct
    {
    WORD    event_no ALIGN_WORD;
    WORD    to_by ALIGN_WORD;
    FLOAT   coord_one ALIGN_WORD;
    FLOAT   coord_two ALIGN_WORD;
    } MOV_BEAM;





typedef struct
    {
    WORD    bm_tm ALIGN_WORD;
    WORD    max_flag ALIGN_WORD;
    FLOAT   x_vel ALIGN_WORD;
    FLOAT   y_vel ALIGN_WORD;
    FLOAT   time ALIGN_WORD;
    } BM_VEL;





typedef struct
    {
    FLOAT   coord_one ALIGN_WORD;
    FLOAT   coord_two ALIGN_WORD;
    FLOAT   rotated ALIGN_WORD;
    } OFFSET_BY;





typedef struct
    {
    FLOAT   coord_one ALIGN_WORD;
    FLOAT   coord_two ALIGN_WORD;
    FLOAT   coord_three ALIGN_WORD;
    FLOAT   coord_four ALIGN_WORD;
    WORD    fr_opcode ALIGN_WORD;
    FLOAT   coord_five ALIGN_WORD;
    FLOAT   coord_six ALIGN_WORD;
    FLOAT   coord_seven ALIGN_WORD;
    FLOAT   coord_eight ALIGN_WORD;
    } OFFSET_TO;







typedef struct
    {
    FLOAT   tv_illum ALIGN_WORD;
    } SET_ILLUM;





typedef struct
    {
    FLOAT   tv_tout ALIGN_WORD;
    } SET_TOUT;





typedef struct
    {
    FLOAT   power ALIGN_WORD;
    } SET_POWER;





typedef struct
    {
    WORD    type ALIGN_WORD;
    WORD    number ALIGN_WORD;   
    } PULSE_LASER;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    WORD    to_by ALIGN_WORD;
    FLOAT   coord_one ALIGN_WORD;
    FLOAT   coord_two ALIGN_WORD;
    WORD    cw_mode ALIGN_WORD;
    FLOAT   bite_sz ALIGN_WORD;
    WORD    int_ext ALIGN_WORD;
    FLOAT   q_rate ALIGN_WORD; 
    WORD    sup_flag ALIGN_WORD;
    } SET_LASER_TRIM;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    FLOAT   angle_theda ALIGN_WORD;
    WORD    cw_mode ALIGN_WORD;
    FLOAT   bite_sz ALIGN_WORD;
    WORD    int_ext ALIGN_WORD;
    FLOAT   q_rate ALIGN_WORD;
    WORD    sup_flag ALIGN_WORD;
    } SET_LASER_TRIM_AT;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    WORD    to_by ALIGN_WORD;
    FLOAT   coord_one ALIGN_WORD;
    FLOAT   coord_two ALIGN_WORD;
    WORD    valid_flag ALIGN_WORD;
    FLOAT   coord_three ALIGN_WORD;
    FLOAT   coord_four ALIGN_WORD;
    } LIMIT_LASER_TRIM;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    FLOAT   coord_one ALIGN_WORD;
    WORD    valid_flag ALIGN_WORD;
    FLOAT   coord_two ALIGN_WORD;
    } LIMIT_LASER_TRIM_AT;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    } CLR_LASER_LIMITS;





typedef struct
    {
    WORD    alarm ALIGN_WORD;
    } READ_LASER_ALARMS;





typedef struct
    {
    FLOAT   result_type[2] ALIGN_WORD;
    } READ_LASER_POS;





typedef struct
    {
    COUNT   result_type[2] ALIGN_WORD;
    } READ_LASER_TRACK;





typedef struct
    {
    FLOAT   result_type[3] ALIGN_WORD;
    } READ_LASER_OFFSET;





typedef struct
    {
    WORD    result_type ALIGN_WORD;
    } READ_LASER_STAT;





typedef struct
    {
    FLOAT   result_type ALIGN_WORD;
    } READ_LASER_ENERGY;





typedef struct
    {
    WORD    result_type[2] ALIGN_WORD;
    } READ_LASER_WAFER;





typedef struct
    {
    FLOAT   result_type[4] ALIGN_WORD;
    } READ_GALVO_LIMITS;





typedef struct
    {
    FLOAT   result_type[4] ALIGN_WORD;
    } READ_STAGE_LIMITS;





typedef struct
    {
    FLOAT   result_type[8] ALIGN_WORD;
    } READ_PROBE_PARAM;





typedef struct
    {
    FLOAT   result_type[76] ALIGN_WORD;
    } READ_FOCUS_DATA;





typedef struct
    {
    FLOAT   result_type[6] ALIGN_WORD;
    } READ_SML_ALIGN_DATA;





typedef struct
    {
    FLOAT   result_type[2000] ALIGN_WORD;
    } READ_BIG_ALIGN_DATA;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    WORD    on_off ALIGN_WORD;
    WORD    mode ALIGN_WORD;
    FLOAT   q_rate ALIGN_WORD;
    WORD    sup_flag ALIGN_WORD;
    WORD    int_ext ALIGN_WORD;
    } GATE_LASER;





typedef struct
    {
    WORD    flag ALIGN_WORD;
    } LASER_START_FLAG;





typedef struct
    {
    WORD    mode ALIGN_WORD;
    FLOAT   time ALIGN_WORD;
    } LASER_ON_BUTTON;





typedef struct
    {
    WORD    type ALIGN_WORD;       /* enable or disable */
    WORD    crossing ALIGN_WORD;
    WORD    step ALIGN_WORD;
    } LASER_CROSSING;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    WORD    len ALIGN_WORD;
    WORD    sexp ALIGN_WORD;
    } LASER_SET_CLKS;





typedef struct
    {
    WORD    event_no ALIGN_WORD;
    WORD    len ALIGN_WORD;
    WORD    sexp ALIGN_WORD;
    } LASER_CLR_CLKS;





typedef struct
    {
    WORD    data ALIGN_WORD;
    } LASER_READ_ADR;





typedef struct
    {
    WORD    tm_id ALIGN_WORD;
    WORD    data_type ALIGN_WORD;
    LWORD   size ALIGN_WORD;
    LCOUNT  *dest_addr ALIGN_WORD;
    } LASER_FAST_MODE;





typedef struct
    {
    WORD    tm_id ALIGN_WORD;
    } LASER_FAST_CLR;    





typedef struct
    {
    WORD    sts_id ALIGN_WORD;
    } LASER_STS_OP;





typedef struct
    {
    LCOUNT    prog_size ALIGN_WORD;
    LCOUNT    start_pc ALIGN_WORD;
    } LASER_DIAG_LOAD;





typedef struct
    {
    WORD      ap_size ALIGN_WORD;
    WORD      opcode ALIGN_WORD;
    LCOUNT    prog_size ALIGN_WORD;
    LCOUNT    start_pc ALIGN_WORD;
    } LASER_DN_LOAD;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    eoap ALIGN_WORD;
    } LASER_DIAG_ID;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    option ALIGN_WORD;     /* 0 = check laser type, 1 = set type to LX85, 2 = set type to LX100 */
    } LASER_VALIDATE;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    eoap ALIGN_WORD;
    } LASER_DIAG_DNLD;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    app ALIGN_WORD;        /* type of application the LX100 should load */
    WORD    eoap ALIGN_WORD;
    } LASER_INIT;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    eoap ALIGN_WORD;
    } LASER_NMI;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    pos_type ALIGN_WORD;   /* galvo position or stage position */
    } LASER_READ_POS_LX100;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    event ALIGN_WORD;
    FLOAT   angle ALIGN_WORD;
    FLOAT   length ALIGN_WORD;
    } LASER_ANGLE_MOVE;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    hi_low_wd ALIGN_WORD;  /* high magnification or low magnification */
    } LASER_TV_MAG;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    event ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* galvo or stage move */
    WORD    to_by ALIGN_WORD;      /* absolute or relative move */
    WORD    array_flg ALIGN_WORD;  /* array address present or not */
    LWORD   x ALIGN_WORD;
    LWORD   y ALIGN_WORD;
    } LASER_MOVE_BEAM_LX100;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    max_energy ALIGN_WORD;
    FLOAT   energy ALIGN_WORD;
    } LASER_SET_ENERGY;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_READ_ENERGY;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    event ALIGN_WORD;
    FLOAT   angle ALIGN_WORD;
    FLOAT   length ALIGN_WORD;
    WORD    mode ALIGN_WORD;       /* RF mode or CW (continuous wave) mode */
    FLOAT   bite_size ALIGN_WORD;  /* bite size = vel / rep rate */
    WORD    clock ALIGN_WORD;      /* current clock, internal clock, external clock */
    FLOAT   q_rate ALIGN_WORD;     /* rep rate in Hertz */
    WORD    suppress ALIGN_WORD;   /* current suppression, 1st laser pulse suppression disabled, ...
                           ... 1st laser pulse suppression enabled. */
    } LASER_SET_TRIM_AT;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    event ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* wafer trim or wafer ink */
    WORD    inker ALIGN_WORD;      /* inker number to use during inking process */
    WORD    array_flg ALIGN_WORD;  /* array address present or not */
    WORD    x ALIGN_WORD;          /* X die position index */
    WORD    y ALIGN_WORD;          /* Y die position index */
    } LASER_MOVE_WAFER;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_READ_WAFER;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* X, Y, theta, or focus parameter setting for .target file */
    FLOAT   x ALIGN_WORD;
    FLOAT   y ALIGN_WORD;
    } LASER_TARGET;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* load, unload, vision align, profile, or train parameter ...
                           ... for .wafer file */
    WORD    die_flg ALIGN_WORD;    /* die fields meaningless, die fields has 3,2 array */
    WORD    die_1_1 ALIGN_WORD;
    WORD    die_1_2 ALIGN_WORD;
    WORD    die_2_1 ALIGN_WORD;
    WORD    die_2_2 ALIGN_WORD;
    WORD    die_3_1 ALIGN_WORD;
    WORD    die_3_2 ALIGN_WORD;
    WORD    die_4_1 ALIGN_WORD;   
    WORD    die_4_2 ALIGN_WORD;
    WORD    die_5_1 ALIGN_WORD;
    WORD    die_5_2 ALIGN_WORD;
    WORD    size_flg ALIGN_WORD;   /* size field meaningless or feature size integer valid */
    WORD    size ALIGN_WORD;       /* feature size */
    WORD    confirm_flg ALIGN_WORD;    /* confirm field meaningless or confirm integer valid */
    WORD    confirm ALIGN_WORD;        /* confirm integer */
    WORD    profile_arry_flg ALIGN_WORD;   /* profile array meaningless or profile array valid */
    WORD    profile_1_1 ALIGN_WORD;
    WORD    profile_1_2 ALIGN_WORD;
    WORD    profile_2_1 ALIGN_WORD;
    WORD    profile_2_2 ALIGN_WORD;
    WORD    profile_3_1 ALIGN_WORD;
    WORD    profile_3_2 ALIGN_WORD;
    WORD    profile_4_1 ALIGN_WORD;
    WORD    profile_4_2 ALIGN_WORD;
    WORD    profile_5_1 ALIGN_WORD;
    WORD    profile_5_2 ALIGN_WORD;
    WORD    alt_flg ALIGN_WORD;
    WORD    alternate ALIGN_WORD;
    } LASER_WAFER;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* galvo limits, spot size, die size, die origin, or theta nominal ...
                                      ... parameter for .param file */
    WORD    galvo_flg ALIGN_WORD;      /* galvo field meaningless, valid floats, valid array */
    LWORD   galvo_x ALIGN_WORD;        /* galvo X floating point value */
    LWORD   galvo_y ALIGN_WORD;        /* galvo Y floating point value */
    WORD    spot_size_flg ALIGN_WORD;  /* spot size meaningless or valid float follows */
    LWORD   spot_sz_x ALIGN_WORD;      /* spot size X floating point value */
    LWORD   spot_sz_y ALIGN_WORD;      /* spot size Y floating point value */
    WORD    die_size_flg ALIGN_WORD;   /* die size field meaningless, valid floats, valid array */
    LWORD   die_sz_x ALIGN_WORD;       /* die size X floating point value */
    LWORD   die_sz_y ALIGN_WORD;       /* die size Y floating point value */
    WORD    origin_flg ALIGN_WORD;     /* die origin meaningless or die origin word is valid */
    WORD    origin ALIGN_WORD;
    WORD    theta_flg ALIGN_WORD;      /* theta field meaningless or theta nominal float is valid */
    FLOAT   theta_nom ALIGN_WORD;
    } LASER_PARAM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* die size, preset die, wafer diameter, z stage limits, ...
                        ... z stage overtravel, z stage clearance, dimension units, ...
                        ... or flat orientation for .prober file */
    WORD    die_sz_flg ALIGN_WORD; /* die size coordinates meaningless or valid */
    FLOAT   die_sz_x ALIGN_WORD;
    FLOAT   die_sz_y ALIGN_WORD;
    WORD    diam_flg ALIGN_WORD;   /* diameter meaningless or valid */
    FLOAT   diameter ALIGN_WORD;
    WORD    z_stg_lim_flg ALIGN_WORD;  /* z stage limits meaningless or valid */
    FLOAT   z_stg_lim_x ALIGN_WORD;
    FLOAT   z_stg_lim_y ALIGN_WORD;
    WORD    z_overtrvl_flg ALIGN_WORD; /* z overtravel field meaningless or valid */
    FLOAT   z_overtravel ALIGN_WORD;
    WORD    z_clr_flg ALIGN_WORD;      /* z clearance field meaningless or valid */
    FLOAT   z_clearance ALIGN_WORD;
    WORD    z_align_ht_flg ALIGN_WORD; /* z stage align height field meaningless or valid */
    FLOAT   z_align_ht ALIGN_WORD;
    WORD    preset_die_flg ALIGN_WORD; /* preset die field meaningless or valid */
    WORD    preset_die_x ALIGN_WORD;
    WORD    preset_die_y ALIGN_WORD;
    WORD    dim_flg ALIGN_WORD;        /* dimension units field meaningless or valid */
    WORD    dim_units ALIGN_WORD;
    WORD    orient_flg ALIGN_WORD;     /* flat orientation field meaningless or valid */
    WORD    flat_orient ALIGN_WORD;
    WORD    minor_flat ALIGN_WORD;     /* 0 = no minor flat, 1 = wafer has a minor flat */
    WORD    inker_flg ALIGN_WORD;      /* inker pulse width field meaningless or valid */
    WORD    inker ALIGN_WORD;          /* integer number of milliseconds for pulse width */
    } LASER_PROBER;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* length, separation, energy, target width, width delta, number, ...
                        ... contrast, or gain for .align file */
    WORD    length_flg ALIGN_WORD; /* length field meaningless or valid */
    FLOAT   length ALIGN_WORD;
    WORD    separ_flg ALIGN_WORD;  /* separation field meaningless or valid */
    FLOAT   separation ALIGN_WORD;
    WORD    energy_flg ALIGN_WORD; /* energy field meaningless or valid */
    FLOAT   energy ALIGN_WORD;
    WORD    target_w_flg ALIGN_WORD;   /* target width field meaningless or valid */
    FLOAT   target_width ALIGN_WORD;
    WORD    w_delta_flg ALIGN_WORD;    /* width delta field meaningless or valid */
    FLOAT   width_delta ALIGN_WORD;
    WORD    number_flg ALIGN_WORD;     /* number field meaningless or valid */
    WORD    number ALIGN_WORD;
    WORD    contrast_flg ALIGN_WORD;   /* contrast fields meaningless or valid */
    FLOAT   min_contrast ALIGN_WORD;
    FLOAT   max_contrast ALIGN_WORD;
    WORD    gain_flg ALIGN_WORD;       /* gain fields meaningless or valid */
    WORD    reflective ALIGN_WORD;     /* constants that represent 1, 3, 10 */
    WORD    incident ALIGN_WORD;       /* constants that represent 1, 3, 10 */
    } LASER_ALIGN;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;       /* length, separation, energy, target width, width delta, z range, ...
                        ... z step, number, samples, contrast, gain or direction for .align file */
    WORD    length_flg ALIGN_WORD; /* length field meaningless or valid */
    FLOAT   length ALIGN_WORD;
    WORD    separ_flg ALIGN_WORD;  /* separation field meaningless or valid */
    FLOAT   separation ALIGN_WORD;
    WORD    energy_flg ALIGN_WORD; /* energy field meaningless or valid */
    FLOAT   energy ALIGN_WORD;
    WORD    target_w_flg ALIGN_WORD;   /* target width field meaningless or valid */
    FLOAT   target_width ALIGN_WORD;
    WORD    w_delta_flg ALIGN_WORD;    /* width delta field meaningless or valid */
    FLOAT   width_delta ALIGN_WORD;
    WORD    z_range_flg ALIGN_WORD;    /* z range field meaningless or valid */
    FLOAT   z_range ALIGN_WORD;
    WORD    z_step_flg ALIGN_WORD;     /* z step field meaningless or valid */
    WORD    z_step ALIGN_WORD;
    WORD    number_flg ALIGN_WORD;     /* number field meaningless or valid */
    WORD    number ALIGN_WORD;
    WORD    samples_flg ALIGN_WORD;    /* samples field meaningless or valid */
    WORD    samples ALIGN_WORD;
    WORD    contrast_flg ALIGN_WORD;   /* contrast fields meaningless or valid */
    FLOAT   min_contrast ALIGN_WORD;
    FLOAT   max_contrast ALIGN_WORD;
    WORD    gain_flg ALIGN_WORD;       /* gain fields meaningless or valid */
    WORD    reflective ALIGN_WORD;     /* constants that represent 1, 3, 10 */
    WORD    incident ALIGN_WORD;       /* constants that represent 1, 3, 10 */
    WORD    dir_flg ALIGN_WORD;        /* focus direction field meaningless or valid */
    WORD    direction ALIGN_WORD;      /* X direction or Y direction */
    } LASER_FOCUS;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    event ALIGN_WORD;
    WORD    type ALIGN_WORD;
    } LASER_SET_SYNC_TRIM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    event ALIGN_WORD;
    } LASER_CLR_SYNC_TRIM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    die ALIGN_WORD;            /* focus or align */
    WORD    plot ALIGN_WORD;           /* do or do not generate plot information */
    } LASER_START_DIE;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    FLOAT   temp ALIGN_WORD;
    } LASER_SET_CHUCK_TEMP;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_RD_GALVO_LIMITS;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_RD_STAGE_LIMITS;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_FILE_UPDATE;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;           /* enable or disable */
    WORD    remote_flg ALIGN_WORD;
    WORD    scount ALIGN_WORD;
    WORD    sexp ALIGN_WORD;
    } LASER_PM_OUTPUT;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    hi_lo ALIGN_WORD;
    } LASER_SET_REMOTE_PM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    scount ALIGN_WORD;
    WORD    sexp ALIGN_WORD;
    WORD    hi_lo ALIGN_WORD;
    } LASER_SET_PM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;
    } LASER_UTILITY;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    valid_points ALIGN_WORD;   /* number of valid points, start at beginning of array */
    LWORD   pos_1_1 ALIGN_WORD;        /* floating point X value for probe location 1 */
    LWORD   pos_1_2 ALIGN_WORD;        /* floating point Y value for probe location 1 */
    LWORD   pos_2_1 ALIGN_WORD;        /* floating point X value for probe location 2 */
    LWORD   pos_2_2 ALIGN_WORD;        /* floating point Y value for probe location 2 */
    LWORD   pos_3_1 ALIGN_WORD;        /* floating point X value for probe location 3 */
    LWORD   pos_3_2 ALIGN_WORD;        /* floating point Y value for probe location 3 */
    LWORD   pos_4_1 ALIGN_WORD;        /* floating point X value for probe location 4 */
    LWORD   pos_4_2 ALIGN_WORD;        /* floating point Y value for probe location 4 */
    LWORD   pos_5_1 ALIGN_WORD;        /* floating point X value for probe location 5 */
    LWORD   pos_5_2 ALIGN_WORD;        /* floating point Y value for probe location 5 */
    LWORD   pos_6_1 ALIGN_WORD;        /* floating point X value for probe location 6 */
    LWORD   pos_6_2 ALIGN_WORD;        /* floating point Y value for probe location 6 */
    LWORD   pos_7_1 ALIGN_WORD;        /* floating point X value for probe location 7 */
    LWORD   pos_7_2 ALIGN_WORD;        /* floating point Y value for probe location 7 */
    LWORD   pos_8_1 ALIGN_WORD;        /* floating point X value for probe location 8 */
    LWORD   pos_8_2 ALIGN_WORD;        /* floating point Y value for probe location 8 */
    LWORD   pos_9_1 ALIGN_WORD;        /* floating point X value for probe location 9 */
    LWORD   pos_9_2 ALIGN_WORD;        /* floating point Y value for probe location 9 */
    LWORD   pos_10_1 ALIGN_WORD;       /* floating point X value for probe location 10 */
    LWORD   pos_10_2 ALIGN_WORD;       /* floating point Y value for probe location 10 */
    LWORD   pos_11_1 ALIGN_WORD;       /* floating point X value for probe location 11 */
    LWORD   pos_11_2 ALIGN_WORD;       /* floating point Y value for probe location 11 */
    LWORD   pos_12_1 ALIGN_WORD;       /* floating point X value for probe location 12 */
    LWORD   pos_12_2 ALIGN_WORD;       /* floating point Y value for probe location 12 */
    LWORD   pos_13_1 ALIGN_WORD;       /* floating point X value for probe location 13 */
    LWORD   pos_13_2 ALIGN_WORD;       /* floating point Y value for probe location 13 */
    LWORD   pos_14_1 ALIGN_WORD;       /* floating point X value for probe location 14 */
    LWORD   pos_14_2 ALIGN_WORD;       /* floating point Y value for probe location 14 */
    LWORD   pos_15_1 ALIGN_WORD;       /* floating point X value for probe location 15 */
    LWORD   pos_15_2 ALIGN_WORD;       /* floating point Y value for probe location 15 */
    LWORD   pos_16_1 ALIGN_WORD;       /* floating point X value for probe location 16 */
    LWORD   pos_16_2 ALIGN_WORD;       /* floating point Y value for probe location 16 */
    } LASER_PROBE_ALIGN;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    LWORD   param_1 ALIGN_WORD;
    LWORD   param_2 ALIGN_WORD;
    LWORD   param_3 ALIGN_WORD;
    LWORD   param_4 ALIGN_WORD;
    LWORD   param_5 ALIGN_WORD;
    LWORD   param_6 ALIGN_WORD;
    LWORD   param_7 ALIGN_WORD;
    LWORD   param_8 ALIGN_WORD;
    } LASER_SET_PROBE_PARAM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_RD_PROBE_PARAM;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    direction ALIGN_WORD;      /* up or down */
    } LASER_SET_PROBE_PLATE;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    direction ALIGN_WORD;      /* up or down */
    } LASER_SET_Z_STAGE;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    } LASER_RD_FOCUS_DATA;





typedef struct
    {
    WORD    len ALIGN_WORD;
    WORD    opcode ALIGN_WORD;
    WORD    type ALIGN_WORD;
    } LASER_RD_ALIGN_DATA;





typedef struct
    {
    WORD   event_no ALIGN_WORD;
    } LASER_STOP;





/*******************************************************************************
 *                              SYNTAX CONSTANTS
 *******************************************************************************
 */
#define UPLOAD              1

#define LASER_CLOCKS_SET_SIZE   8

#define INVALID_OPT_FIELD   0
#define VALID_OPT_FIELD     1
#define VALID_ARRAY_FIELD   2

#define LAS_ABSOLUTE        0
#define LAS_RELATIVE        1                                             

/*  For "enable" statement options
 *  ------------------------------
 */
#define LASER_ENABLE        1
#define LASER_DISABLE       2

#define NEG_STEP            1
#define POS_STEP            2

#define REMOTE_PM_OUTPUT    1

/*  For "gate" statement options
 *             where IN_CW is used by a "set" stmt as well.
 *  -------------------------------------------------------
 */
#define AT_Q_RATE           1
#define IN_CW               2

/*  For "pulse" statement options
 *  -----------------------------
 */
#define PULSE_WITH_CLK      0
#define PULSE_WITH_EVENT    1
#define PULSE_WITHOUT_OPT   2

/*  For "read" statement options
 *  ----------------------------
 */
#define READ_POSITION_OPT       1
#define READ_STATUS_OPT         2
#define READ_OFFSET_OPT         3
#define READ_ALARMS_OPT         4
#define READ_ADDRESS_OPT        5
#define READ_TRACKBALL_OPT      6
#define READ_ENERGY_OPT         7
#define READ_WAFER_OPT          8
#define READ_LIMITS_OPT         9
#define READ_PROBE_PARAM_OPT    10
#define READ_FOCUS_DATA_OPT     11
#define READ_ALIGN_DATA_OPT     12

#define LAS_TO_OPT          0
#define LAS_BY_OPT          1

#define LAS_DEV_OPT         0
#define LAS_BEAM_OPT        1
#define LAS_TRACK_OPT       2

#define LAS_BEAM_ST         0
#define LAS_TRIM_ST         1
#define LAS_HAND_ST         2
#define LAS_MANL_ST         3

#define LAS_X_1_ALIGN_DATA      1   /* status, contrast min, contrast max, target cntr, width */
#define LAS_X_2_ALIGN_DATA      2   /* convoluted x */
#define LAS_X_3_ALIGN_DATA      3   /* convoluted y */
#define LAS_X_4_ALIGN_DATA      4   /* normalized y */
#define LAS_X_5_ALIGN_DATA      5   /* incident y   */
#define LAS_X_6_ALIGN_DATA      6   /* reflected y  */
#define LAS_Y_1_ALIGN_DATA      7   /* status, contrast min, contrast max, target cntr, width */
#define LAS_Y_2_ALIGN_DATA      8   /* convoluted x */
#define LAS_Y_3_ALIGN_DATA      9   /* convoluted y */
#define LAS_Y_4_ALIGN_DATA      10  /* normalized y */
#define LAS_Y_5_ALIGN_DATA      11  /* incident y   */
#define LAS_Y_6_ALIGN_DATA      12  /* reflected y  */
#define LAS_THETA_1_ALIGN_DATA  13  /* status, contrast min, contrast max, target cntr, width */
#define LAS_THETA_2_ALIGN_DATA  14  /* convoluted x */
#define LAS_THETA_3_ALIGN_DATA  15  /* convoluted y */
#define LAS_THETA_4_ALIGN_DATA  16  /* normalized y */
#define LAS_THETA_5_ALIGN_DATA  17  /* incident y   */
#define LAS_THETA_6_ALIGN_DATA  18  /* reflected y  */

/*  For "set" statement options
 *  ---------------------------
 */
#define BEAM_VEL            0
#define TRIM_VEL            1

#define PROC_BUTTON         0
#define FOOT_SWITCH         1
#define MANUAL_SLIDE        2
#define SOFT_KEY_1          3
#define SOFT_KEY_2          4
#define SOFT_KEY_3          5
#define SOFT_KEY_4          6

#define ON_TOGGLE           0
#define ON_TIME_DUR         1
#define ON_SINGLE_PULSE     2

#define TO_OPTION           0
#define BY_OPTION           1
#define AT_OPTION           2

#define PULSE_ONLY          0
#define PULSE_WITH_OPT      1

#define DEFAULT_SUPPR       0
#define WITHOUT_SUPPR       1
#define WITH_SUPPR          2

/*
 * #define IN_CW            2   was defined above in the "gate" stmts.
 */

#define TRIM_OPT_NUM        3
#define TRIM_OPT_MASK       (BIT0 | BIT1 | BIT2)
#define BITE_SIZE           BIT0
#define Q_RATE              BIT1
#define IN_EX_CLK           BIT2
#define BITE_AND_Q          (BIT0 | BIT1)
#define BITE_AND_CLK        (BIT0 | BIT2)
#define Q_AND_CLK           (BIT1 | BIT2)

/*  For "fast mode" statement options
 *  ---------------------------------
 */

#define DEV_OPT_NUM         16
#define DEV_OPT_MASK        (BIT0 | BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6 | BIT7 \
                            | BIT8 | BIT9 | BIT10 | BIT11 | BIT12 | BIT13 | BIT14 | BIT15)
#define DEV_AP_1            BIT0
#define DEV_AP_2            BIT1
#define DEV_AP_3            BIT2
#define DEV_AP_4            BIT3 
#define DEV_AP_5            BIT4 
#define DEV_AP_6            BIT5 
#define DEV_AP_7            BIT6 
#define DEV_AP_8            BIT7 
#define DEV_AP_9            BIT8 
#define DEV_AP_10           BIT9 
#define DEV_AP_11           BIT10 
#define DEV_AP_12           BIT11 
#define DEV_DPS_1           BIT12
#define DEV_DPS_2           BIT13
#define DEV_MS              BIT14
#define DEV_TMU             BIT15

/*  For LAS_READ_POS_LX100
 *  ----------------------
 */

#define GALVO_OPT           0
#define STAGE_OPT           1

/*  For LAS_TV_MAG
 *  --------------
 */

#define MAG_LOW             0
#define MAG_HIGH            1

/*  For LAS_MOVE_WAFER
 *  ------------------
 */

#define MV_WAFER_TRIM_OPT   0
#define MV_WAFER_INK_OPT    1

/*  For LAS_WAFER
 *  -------------
 */

#define WAFER_LOAD          0
#define WAFER_UNLOAD        1
#define WAFER_VISION_ALIGN  2
#define WAFER_PROFILE       3
#define WAFER_TRAIN         4

#define WITH_DIE_OPT        BIT0
#define FEATURE_OPT         BIT1
#define CONFIRM_OPT         BIT2
#define ALTERNATE_OPT       BIT3

/*  For LAS_PARAM
 *  -------------
 */

#define PARAM_SPOT_SIZE     0
#define PARAM_GALVO_LIMS    1
#define PARAM_DIE_SIZE      2
#define PARAM_ORIGIN        3
#define PARAM_THETA         4

#define LOWER_LEFT          0
#define LOWER_MIDDLE        1
#define LOWER_RIGHT         2
#define CENTER_LEFT         3
#define CENTER_MIDDLE       4
#define CENTER_RIGHT        5
#define UPPER_LEFT          6
#define UPPER_MIDDLE        7
#define UPPER_RIGHT         8

/*  For LAS_PROBER
 *  --------------
 */

#define PROBER_DIE_SIZE     0
#define PROBER_Z_LIMITS     1
#define PROBER_WAFER_DIAM   2
#define PROBER_Z_ALIGN_HT   3
#define PROBER_PRESET_DIE   4
#define PROBER_DIM_UNITS    5
#define PROBER_FLAT_ORIENT  6
#define PROBER_Z_OVERTRAVEL 7
#define PROBER_Z_CLEARANCE  8
#define PROBER_INKER_PULSE  9

#define METRIC_OPT          1
#define ENGLISH_OPT         0

#define DEGREES_0           0
#define DEGREES_90          1
#define DEGREES_180         2
#define DEGREES_270         3

/*  For LAS_TARGET
 *  --------------
 */

#define DIE_X_OPT           0
#define DIE_Y_OPT           1
#define DIE_THETA_OPT       2
#define DIE_FOCUS_OPT       3

/*  For LAS_ALIGN
 *  -------------
 */

#define ALIGN_LENGTH        0
#define ALIGN_SEPAR         1
#define ALIGN_ENERGY        2
#define ALIGN_TARGET        3
#define ALIGN_W_DELTA       4
#define ALIGN_NUMBER        5
#define ALIGN_CONTRAST      6
#define ALIGN_GAIN          7

/* For LAS_ALIGN and LAS_FOCUS */

#define REFL_1              0
#define REFL_3              1
#define REFL_10             2

#define INCD_1              0
#define INCD_3              1
#define INCD_10             2

/*  For LAS_FOCUS
 *  -------------
 */

#define FOCUS_LENGTH        0
#define FOCUS_SEPAR         1
#define FOCUS_ENERGY        2
#define FOCUS_TARGET        3
#define FOCUS_W_DELTA       4
#define FOCUS_RANGE         5
#define FOCUS_Z_STEP        6
#define FOCUS_NUMBER        7
#define FOCUS_SAMPLES       8
#define FOCUS_CONTRAST      9
#define FOCUS_GAIN          10
#define FOCUS_DIRECTION     11

#define FOCUS_DIR_X         0
#define FOCUS_DIR_Y         1

/*  For LAS_START_DIE
 *  -----------------
 */

#define START_DIE_FOCUS_OPT 0
#define START_DIE_ALIGN_OPT 1

#define WITHOUT_PLOT        0
#define WITH_PLOT           1

/*  For TM_VALIDATE_CONFIG
 *  ----------------------
 */

#define CHECK_TYPE          0
#define SET_LX85_TYPE       1
#define SET_LX100_TYPE      2

#define LX85_TYPE           85
#define LX100_TYPE          100

/*  For LAS_SET_ENERGY
 *  ------------------
 */

#define VARY_ENERGY         0
#define MAX_ENERGY          1

/*  For LAS_SET_REMOTE_PM
 *  ---------------------
 */

#define REMOTE_ENABLE_LO    0
#define REMOTE_ENABLE_HI    1

/*  For LAS_SET_PM
 *  ---------------------
 */

#define ENABLE_LO           0
#define ENABLE_HI           1

/*  For LAS_SET_SYNC_TRIM
 *  ---------------------
 */

#define NORMAL_SYNC_TRIM    0
#define FAST_SYNC_TRIM      1

/*  For LAS_UTILITY
 *  ---------------------
 */

#define BEAM_UTILITY        0
#define PROBER_UTILITY      1

/*  For LAS_SET_PROBE_PLATE and LAS_SET_Z_STAGE
 *  -------------------------------------------
 */

#define SET_UP              1
#define SET_DOWN            2


#ifdef  _LTX_CXX
    }
#endif

#endif /* laser_opcodes_h */


