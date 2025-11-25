/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * dc100.h  --  header file for dc100
 * 
 *******************************************************************************
 */

#ifndef DC100_H
#define DC100_H

/* dc100 channel conversion to dps channel */
#define DC100_CHAN(a)     ((a) ? (20 + (a)) : 24)

/* DDS frequency setting */
#define DDS_MSW_INIT       0x0041
#define DDS_LSW_INIT       0x8937

/* power on/off */
#define DC100_SLEEP        0x0
#define DC100_ACTIVE       0x1

/* default number of points(for averaging) */
#define DC100_AVG_DFLT     10
                                                    
/* measure modes options (for ltx2/dc100_stmts.c)*/
#define DC100_VANILLA      0x0
#define DC100_AVERAGE      0x1
#define DC100_DIFF         0x2

/* measure diff options */
#define DC100_NO_MSD_OPT   0x0
#define DC100_SV_NULL      0x1

/* cmrr dac options */   
#define DC100_NOMINAL      0x1
#define DC100_CALIBRT      0x2
#define DC100_VALUE        0x4

#define DC100_SAV_BIT      0x8
#define DC100_WD_SAV_MSK   0x7

#define DC100_NOMINAL_CMRR 0x800

/* connection relay bit masks */
#define DC100_W1    0x01
#define DC100_W2    0x02
#define DC100_W3    0x04
#define DC100_W4    0x08
#define DC100_W5    0x10
#define DC100_W6    0x20
#define DC100_W7    0x40
#define DC100_W8    0x80

/* dc100 cxn states */
#define DC100_IDLE         ( DC100_W8 | DC100_W7 )
#define DC100_CAL          ( DC100_W7 | DC100_W6 )
#define DC100_CAL_CMRR     ( DC100_W8 | DC100_W6 )
#define DC100_SE_NEG       ( DC100_W4 | DC100_W3 | DC100_W1 )
#define DC100_SE_POS       ( DC100_W3 | DC100_W1 )
#define DC100_BALANCED     ( DC100_W2 | DC100_W1 )

/* definitions */
#define DC100_DVM         DC100_W5

/* misc masks */
#define DC100_CXN_RLY_MSK  0x00f8
#define DC100_CXN_FET_MSK  0x0007
#define DC100_IN_STG_MSK   0x007f
#define DC100_VRNG_MSK     0x0003
#define DC100_MID_G_MSK    0x000c
#define DC100_POST_G_MSK   0x0030
#define DC100_5K_LPF_MSK   0x0040
#define DC100_CAL_RNG_MSK  0x0003

/* dc100 range settings */
#define DC100_VRNG_8V       0x02
#define DC100_VRNG_64V      0x01
#define DC100_VRNG_128V     0x00

/* mid gain settings */
#define DC100_MID_G_16      0x0c
#define DC100_MID_G_8       0x08
#define DC100_MID_G_4       0x04
#define DC100_MID_G_2       0x00

/* post gain settings */
#define DC100_POST_G_8       0x30
#define DC100_POST_G_4       0x20
#define DC100_POST_G_2       0x10
#define DC100_POST_G_1       0x00

/* get_range() constants */
#define DC100_LO_VRNG     0x7d
#define DC100_NO_VRNG     9

/* get_range() measure ranges */
#define DC100_HALF_V  0x0
#define DC100_1_V     0x1
#define DC100_2_V     0x2
#define DC100_4_V     0x3
#define DC100_8_V     0x4
#define DC100_16_V    0x5
#define DC100_32_V    0x6
#define DC100_64_V    0x7
#define DC100_128_V   0x8
#define DC100_MAX_V   (DC100_128_V + 1)

/* dc100 cal ranges */
#define CAL_3V3       0x0 /* its actually 3.3V */
#define CAL_20V       0x1
#define CAL_110V      0x2

/* range macros */
#define  FP_3V3  0x40533333
#define  FP_8V   0x41000000
#define  FP_20V  0x41a00000
#define  FP_110V 0x42dbffff

#define  FP_ABS_LT_3V3( val ) ( (~FP_SIGN_BIT & (LWORD) val) < (LWORD) FP_3V3 )
#define  FP_ABS_LT_20V( val ) ( (~FP_SIGN_BIT & (LWORD) val) < (LWORD) FP_20V )
#define  FP_ABS_GT_110V( val ) ( (~FP_SIGN_BIT & (LWORD) val) > (LWORD) FP_110V )

/* over range error readings */
#define  FP_1KV         0x447a0000
#define  FP_POS_INFNTY  0x7f800000
#define  FP_NEG_INFNTY  0xff800000

/* dc100 hardware state shadow struct */
typedef struct
{
    BYTE  ms_opt;
    BYTE  df_opt;
}OPTS;

typedef struct
{
    BYTE nulled;
    BYTE saved;
}NULD;

typedef struct
{
    LWORD  last_ms_rslt;
    LWORD  max_val;     /* max ieee fp */
    LWORD  max_dev;     /* max dev ieee fp */
    /* LWORD  raw; */
    LCOUNT raw;
    LCOUNT adc_null;    /* 1st pass null meas*/
    LCOUNT max_val_mant;     
    LCOUNT max_dev_mant;
    COUNT  max_val_exp; 
    COUNT  max_dev_exp;
    COUNT  adc_1;       /* 1st pass meas */
    COUNT  adc_2;       /* 2nd pass meas */
    /* COUNT  adc_null;    / * 1st pass null meas*/
    WORD   dds_freq_msw;/* ? */
    WORD   dds_freq_lsw;/* ? */
    WORD   points;
    WORD   p2_gain;     /* 2nd pass gain setting */
    WORD   vrng;        /* used to calc dc100 range & mid/post gains */
    WORD   cmrr_dac;    /* mode=8d(ms nibble)/8e(lsb) */
    WORD   cal_dac;     /* mode=87(msb)/88(lsb) */
    OPTS   options;
    NULD   null;
    BYTE   cal_rng;     /* mode=86 */ 
    BYTE   in_stg;      /* mode=81 */
    BYTE   chan;        /* mode=83 - lower 4 bits*/
    BYTE   rqst_conn;   /* connect chan relays? */
    BYTE   cxn_fet;     /* mode=84 - lower 3 bits*/
    BYTE   cxn_rly;     /* mode=85 - upper 5 bits*/
    BYTE   meas_mode;
}DC100_HW_ST;

/* cal factor structs */

typedef struct
{
    LWORD gain;
    LWORD offset;
}DC100_CALS;

/* write cal factor options */
#define DC100_RNG_GAIN  0x1
#define DC100_RNG_OFF   0x2
#define DC100_DIF_GAIN  0x4
#define DC100_DIF_OFF   0x8
#define DC100_CALS_MSK  0xf
#define DC100_DIF_MSK   0xc

#define DC100_BIT_ERR   0x10

/* write cal_src options */
#define DC100_CALSRC        0
#define DC100_CALSRC_BASE   1
#define DC100_CALSRC_DIFF   2

#define DC100_CALSRC_POS    0
#define DC100_CALSRC_NEG    1

/* dc100 eeprom defines */
#define  DC100_CMRR_DAC_ADDR       0x0
#define  DC100_RNG_CAL_BASE_ADR    0x10
#define  DC100_RNG_O_CAL_OFF       (2 << 5)
#define  DC100_DIF_CAL_BASE_ADR    0x100
#define  DC100_DIF_O_CAL_OFF       (3 << 8)
#define  DC100_CAL_SRC_BASE_ADR    0x400
/* NOTE: the dc100 eeprom is divided into 2- 4k blocks
 *       the first blk is divided into 2 pages
 *       based on filter setting(filter<<11) and contains
 *       all cal factors.
 *
 *       the second blk contains cal src +/- full scale
 *       settings for use with dc100_cal with no dvm
 *       SEE dc100_util.c:load_dc100_cals for additional info.
 */
#define  DC100_OFF_CF_OFFSET   sizeof(LWORD)

/* nominal cal factors */
#define  DC100_NOM_GAIN        0x41100000/* 9.0 */
#define  DC100_GAIN_EXPNT      0x82/*0x41100000 >> 23*/
#define  DC100_NOM_OFF         0x0
#define  DC100_NOM_G256        0x800000

/* dp dac error correction * /
 * #define DP_DAC_ERR_RNG_EXPNT   0x7f / * NO LONGER USED * /
 */

/* debug option flags */
#define      DC100_DBG_MSGS       0x1
#define      DC100_DBG_RESET      0x8

#define DC100_CHECK_ON_T_ALARM( condition, status_code, channel ) \
    { \
    if ( condition ) \
        if( set_alarm( status_code, channel ) ) \
            { \
            DEBUG_AL( pr( "Got an Upgraded Alarm #%+08hl\n", status_code ); ) \
            DEBUG_AL( pr( ">>> ABORTING ACTION PACKET! <<<\n" ); ) \
            return( ABORT_AP ); \
            } \
    }

/* not needed - remove */
#define  FP_8V   0x41000000 /* > */
#define  FP_64V  0x42800000 /* > */
#define  FP_ABS_LT_8V( val ) ( (~FP_SIGN_BIT & (LWORD) val) < (LWORD) FP_8V )
#define  FP_ABS_LT_64V( val ) ( (~FP_SIGN_BIT & (LWORD) val) < (LWORD) FP_64V )


/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

