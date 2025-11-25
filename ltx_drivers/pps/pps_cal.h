#ifndef PPS_CAL_H
#define PPS_CAL_H

/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 *  PPS_CAL.H -- header file for pps
 *created from pvi_cal.h
 */

#ifndef PPS_H
#include "include/pps.h"
#endif
#ifndef PPS_CHAN_HW_H
#include "pps_chan_hw.h"
#endif

/* Definitions: */

#define PPS_CAL_REVISION_LVL     1   /* tracks table compatibility */
#define PPS_DVM_CAL_REVISION_LVL 1   /* tracks table compatibility */

/* PMPC CAL MEMORY SIZE, all must be a power of 2 */
#define PMPC_CAL_EEPROM_PAGE_SIZE      32   /* SHOULD BE 64 */
#define PMPC_CAL_CHANS_PER_EEPROM       4   /* channels per eeprom on a pmpc */
#define PMPC_CAL_EEPROM_SIZE       8*1024   /* the memory is this big */

#define PPS_CAL_EEROM_WRITTEN   0xdeadbeef  /* identifies EEROM as having been written */

#define PPS_CAL_FACT_POS_INDEX   0
#define PPS_CAL_FACT_NEG_INDEX   1

#define PPS_FLOAT_OK                   0
#define PPS_CHECKSUM_OK                0
#define PPS_EEPROM_FAULT               1
#define PPS_CHECKSUM_ERROR             2
#define PPS_CRC_16_ERROR               4
#define PPS_FLOAT_ERROR                8
#define PPS_EEPROM_UNWRITTEN        0x10
#define PPS_EEPROM_CAL_OUTDATED     0x20
#define PPS_EEPROM_DVM_CAL_OUTDATED 0x40

/* High temp trip alarm for the PMPC, DS1620 chip. In deg C & step size of 0.5 deg C per bit...  */
#define PPS_PMPC_OVER_TEMP_NOM_LIMIT ( 50 * 2 )

typedef enum { WRITE_CHECKSUM            = 0,
               CHECK_CHECKSUM            = 1,
               CHECK_CHECKSUM_AND_CRC_16 = 2 } ePPS_CHECKSUM_CMD;

#define FS_RAIL_ADC (32768/125) /* 125V -> 32768 */

#define QUIESCENT_BOTTOM_SCALE 2.5

/* NOMINAL FLOAT HEAD AMP CAL FACTORS */
#define FS_FV (-32768.0*0.8) /* 1V on 1V range -> 32768*0.8 */
#define FS_FI (-32768.0*0.8) /* 1A on 1A range -> 32768*0.8 */
#define FS_MV (1.0/(32768.0*0.8)) /* 32768*0.8 on 1V range -> 1V */
#define FS_MI (-1.0/(32768.0*0.8)) /* 32768*0.8 on 1A range -> 1A */

/* NOMINAL FLOAT DVM CAL FACTORS */
#define FS_VS (5.0/8.0) /* nominal values */
#define FS_IS (5.0/8.0) /* nominal values */

/* NOMINAL FLOAT HEAD AMP CLAMP CAL FACTORS */
#define FS_CV ( 1.005 * 0.8 * 65536.0 / 128.0 )  
#define FS_CI ( 1.05 * 65536.0 * 0.8 ) 

/* MINIMUM FLOAT HEAD AMP CLAMP VALUES */
#define MINIMUM_CLAMP_V 1.001
#define MINIMUM_CLAMP_I 0.200

/* NOMINAL FLOAT PMPC CAL FACTORS */
#define FS_RV (32768.0/325.0) /* was 344V -> 32768 rail voltages */

#define OFF_RT 7.429                  /* offset for rail trim */
#define FS_RT (65536.0/(16.602-OFF_RT))  /*  16.602V -> 65536, 7.429V -> 0 rail trim */

#define FS_E111 (32768.0/125.0) /* 125V -> 32768 energy voltages */
#define FS_E63  (32768.0/125.0)

#define PERCENT_E111 (20.0/FS_E111) /* 5V -> 100% */
#define PERCENT_E63  (20.0/FS_E63)  /* 5V -> 100% */

typedef struct
    {
    WORD    cf_type;                 /* one of PPS_FLT_VAL, PPS_WORD_VAL */
    LWORD   cf_abs_offset;           /* member offset in structure */
    TEXT   *cf_comment;              /* Cadence Routine Commant string */
    TEXT   *cf_cadence_name;         /* Cadence CONST offset name */
    TEXT   *line_header;
    } PPS_CAL_PRINT;
          
/* PPS_HEAD_DVM_CALS: */

typedef struct
    {
    WORD    hd_amp_eeprom_ld_cnt;
    WORD    pps_cal_revision;
    WORD    pps_dvm_cal_revision;
    WORD    chan_num; /* written by the driver */
    WORD    head_num; /* written by the driver */

    WORD    head_amp_type;
    WORD    head_amp_revision;

    WORD    head_amp_snum_high;
    WORD    head_amp_snum_low;
    WORD    head_amp_variation;

    WORD    dvm_cal_year;
    WORD    dvm_cal_day;
    WORD    dvm_cal_time;

    WORD    amp_cal_year;
    WORD    amp_cal_day;
    WORD    amp_cal_time;

    WORD    quiescent_pos; /* BYTE quiescent_pos[2], [0] == 15v, [1] = 63v */
    WORD    quiescent_neg; /* BYTE quiescent_neg[2] */

    WORD    pos_out_i_lim[PPS_CLAMP_LIMIT_RANGES];
    WORD    neg_out_i_lim[PPS_CLAMP_LIMIT_RANGES];

    WORD    head_amp_over_temp_setting;

    WORD    calibrated_temperature; /* BYTE caled_temp[2] */
    WORD    quiescent_i_111;  /* BYTE quiescent_111[2], [0] = neg, [1] = pos */
    WORD    even_up;
    } PPS_HEAD_AMP_WD_CALS;

typedef struct
    {
    WORD    hd_amp_eeprom_ld_cnt;
    WORD    pps_cal_revision;
    WORD    pps_dvm_cal_revision;
    WORD    chan_num; /* written by the driver */
    WORD    head_num; /* written by the driver */

    WORD    head_amp_type;
    WORD    head_amp_revision;

    WORD    head_amp_snum_high;
    WORD    head_amp_snum_low;
    WORD    head_amp_variation;

    WORD    dvm_cal_year;
    WORD    dvm_cal_day;
    WORD    dvm_cal_time;

    WORD    amp_cal_year;
    WORD    amp_cal_day;
    WORD    amp_cal_time;

    WORD    quiescent_pos; /* BYTE quiescent_pos[2], [0] == 15v, [1] = 63v */
    WORD    quiescent_neg; /* BYTE quiescent_neg[2] */

    WORD    pos_out_i_lim[PPS_CLAMP_LIMIT_RANGES];
    WORD    neg_out_i_lim[PPS_CLAMP_LIMIT_RANGES];

    WORD    head_amp_over_temp_setting;

    WORD    calibrated_temperature; /* BYTE caled_temp[2] */
    WORD    quiescent_i_111;  /* BYTE quiescent_111[2], [0] = neg, [1] = pos */
    WORD    even_up;
    } ECPS_HEAD_AMP_WD_CALS;

typedef struct
    {
    WORD    pmpc_eeprom_ld_cnt;
    WORD    pmpc_type;
    WORD    pmpc_revision;

    WORD    pmpc_snum_high;
    WORD    pmpc_snum_low;
    WORD    pmpc_variation;
    } PPS_PMPC_SN_WD_CALS;

typedef struct
    {
    WORD    pmpc_eeprom_ld_cnt;
    WORD    pps_cal_revision;
    WORD    chan_num; /* written by the driver */
    WORD    head_num; /* written by the driver */

    WORD    pmpc_cal_year;
    WORD    pmpc_cal_day;
    WORD    pmpc_cal_time;

    COUNT   pmpc_over_temp_setting;

    COUNT   pmpc_pos_rail_over_v[6];
    COUNT   pmpc_pos_rail_empty_v[6];
    COUNT   pmpc_pos_rail_under_v[6];

    COUNT   pmpc_neg_rail_over_v[6];
    COUNT   pmpc_neg_rail_empty_v[6];
    COUNT   pmpc_neg_rail_under_v[6];

    WORD    spare;
    WORD    another_spare;
    } PPS_PMPC_WD_CALS;


/* PPS_PMPC_FACTORS   */
typedef struct
    {
    PPS_GAIN_OFF rail_gbl_limit[2];
    PPS_GAIN_OFF rail_trim[2];
    PPS_GAIN_OFF energy_63v[2];
    PPS_GAIN_OFF energy_111v[2];
    PPS_GAIN_OFF pmpc_temperature;
    PPS_GAIN_OFF spare;
    } PPS_PMPC_FACTORS;


typedef struct
    {
    FLOAT   voltage_std    [PPS_DVM_VS_VALUES];
    FLOAT   current_std    [PPS_DVM_IS_VALUES];
    FLOAT   resistance_std [PPS_DVM_RS_VALUES];
    FLOAT   dvm_temp;
    FLOAT   even_up;
    } PPS_DVM_FLT_CALS;

/** Quiescent Current Factory Calibration Settings **/
#define N_RAIL_DAC    (0)
#define P_RAIL_DAC    (1)
typedef struct
    {
    WORD    pRail_15v_nRail_7p5v [2];
    WORD    pRail_7p5v_nRail_15v [2];
    WORD    pRail_7p5v_nRail_7p5v[2];
    WORD    pRail_15v_nRail_15v  [2];
    WORD    pRail_63v_nRail_15v  [2];
    WORD    pRail_111v_nRail_15v [2];
    WORD    pRail_15v_nRail_63v  [2];
    WORD    pRail_15v_nRail_111v [2];
    } PPS_QUIESCENT_CURRENT_FACTORS;

typedef struct
    {
      WORD                          loadCount;
      PPS_QUIESCENT_CURRENT_FACTORS pps_qi_factors;
      WORD                          spare;
    } EEPROM_QI_FORMAT;

#define HEAD_CAL_EEPROM_PAGE_SIZE      32   /* SHOULD BE 64 */

/* PPS_HEAD_AMP_FACTORS: */
typedef struct
    {
    PPS_GAIN_OFF head_amp_fv[PPS_FV_RANGES];
    PPS_GAIN_OFF head_amp_mv[PPS_MV_RANGES];
    PPS_GAIN_OFF head_amp_ms[PPS_MV_RANGES];
    PPS_GAIN_OFF head_amp_fi[PPS_FI_RANGES];
    PPS_GAIN_OFF head_amp_mi[PPS_MI_RANGES];
    PPS_GAIN_OFF head_amp_vmax_clamp;
    PPS_GAIN_OFF head_amp_vmin_clamp;
    PPS_GAIN_OFF head_amp_imax_clamp[PPS_CLAMP_RANGES];
    PPS_GAIN_OFF head_amp_imin_clamp[PPS_CLAMP_RANGES];
    PPS_GAIN_OFF head_amp_temperature;
    PPS_GAIN_OFF spare;
    } PPS_HEAD_AMP_FACTORS;
   
/* ECPS_HEAD_AMP_FACTORS: */
typedef struct
    {
    PPS_GAIN_OFF head_amp_fv[PPS_FV_RANGES];
    PPS_GAIN_OFF head_amp_mv[PPS_MV_RANGES];
    PPS_GAIN_OFF head_amp_ms[PPS_MV_RANGES];
    PPS_GAIN_OFF head_amp_fi[PPS_FI_RANGES];
    PPS_GAIN_OFF head_amp_mi[PPS_MI_RANGES];
    PPS_GAIN_OFF head_amp_rail_power_dac;
    PPS_GAIN_OFF head_amp_vmin_clamp;
    PPS_GAIN_OFF head_amp_imax_clamp[PPS_CLAMP_RANGES];
    PPS_GAIN_OFF head_amp_isink_dac[PPS_CLAMP_RANGES];
    PPS_GAIN_OFF head_amp_temperature;
    PPS_GAIN_OFF spare;
    } ECPS_HEAD_AMP_FACTORS;
   
/* PPS_LWORD_CALS */
typedef struct
    {                    /* DO NOT CHANGE THIS struct */
    LWORD cf_check_sum;  /* cf_check_sum MUST BE HERE */
    LWORD eerom_written; /* eerom_written MUST BE HERE */
    WORD  crc_16;        /* a crc word would be better */
    WORD  even_up;       /* keep it n LWORD's long */
    } PPS_LWORD_CALS;

/* PPS_HEAD_CALS - head releated cal factors */
typedef struct
    {
    PPS_PMPC_SN_WD_CALS pmpc_sn_wd_cals;
    PPS_LWORD_CALS      pmpc_sn_lw_cals;

    PPS_PMPC_WD_CALS    pmpc_wd_cals;
    PPS_PMPC_FACTORS    pmpc_cals;
    PPS_LWORD_CALS      pmpc_lw_cals;

    PPS_HEAD_AMP_WD_CALS  head_amp_wd_cals;
    PPS_HEAD_AMP_FACTORS  head_amp_cals;

    PPS_DVM_FLT_CALS  dvm_dcals;
    PPS_LWORD_CALS    dvm_lw_cals;
    }PPS_PER_CHAN_CAL_FACS;

/* PPS_HEAD_CALS - head releated cal factors */
typedef struct
    {
    PPS_PER_CHAN_CAL_FACS   pps_per_chan_cals[PPS_MAX_CHAN+1];
    }PPS_PER_HEAD_CAL_FACS;

#endif /*  PPS_CAL_H */

