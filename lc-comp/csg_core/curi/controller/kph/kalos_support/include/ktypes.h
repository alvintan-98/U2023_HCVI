/* Copyright (c) 1996, Credence Memory Systems -*- C -*-
 *
 * ktypes.h -- kalos types
 *
 */

#ifndef _KTYPES_H
#define _KTYPES_H


/****************************************************************
 *
 *   KK   KKK      AA      LL         OOO      SSSSSS
 *   KK   KK     AA  AA    LL       OO  OO    SS   SS
 *   KK  KK     AA    AA   LL      OO     OO  SS
 *   KKKK       AAAAAAAA   LL      OO     OO  SSSSSS
 *   KK  KK     AA    AA   LL      OO     OO       SS
 *   KK   KK    AA    AA   LLL      OO   OO   SS   SS
 *   KK   KKK   AAA  AAA   LLLLLLL    OOO     SSSSSS  
 *
 * Simple declarations for use throughout all Kalos software.
 * This header file should be the first header file included in
 * any NT or i960 source.
 *
 ****************************************************************/

#include <osid.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Basic Kalos types.
 *
 * These types are used throughout Kalos software and have no 
 * prerequisites. #defines override typedefs.
 */

#ifndef UINT16					/* 16-bit unsigned value  */
#define UINT16 unsigned short
#endif
#ifndef STATUS
#define STATUS int 				/* rt return value type   */
#endif
#define EXTERN extern			/* global instantiation   */

#define DUTWORDS 8
#define DUTBITS (sizeof(ULONG) * 8)

#define MAX_LINELEN 1024
#define SYMBOL_LEN 32
#define EXPRESSION_LEN 128
#define DESCR_LEN 80
#define PASSWORD_LEN 16

#define DEVICE_STR_LEN 64
#define LOT_STR_LEN 64
#define OPER_STR_LEN 64
#define COMMENT_STR_LEN 256
#define DIALOG_STRING_LEN 64
#define MAX_DATALOG_EX_MSG_SIZE 1024    /* see knet::MAX_DLOG_EX_MSG_SIZE */

#define TNAME_LEN 256   /* test name length */
#define DISPLAY_LEN 256

#define MAX_FKEYS 16
#define MAX_FBINS 256


/*
 * OS Specific declarations
 */

#ifdef Kalos_i960
#include <ktypes_i960.h>
#endif

#ifdef Kalos_NT
#include <ktypes_nt.h>
#endif

/*
 * More advanced Kalos types.
 *
 * These types are used throughout Kalos software, but require the
 * OS specific header files to be included first.
 */

typedef INT TVAL;    /* Representation of time       */
typedef INT VVAL;    /* Representation of PE voltage */
typedef INT IVAL;    /* Representation of PE current */
typedef double REAL; /* Representation of PMU        */
typedef REAL PVAL;   /* Representation of PMU        */
typedef INT TMPVAL;   /* Representation of temperature */


/*
 * Data structure types
 */
#ifndef _KSUD_DEF_
#define _KSUD_DEF_
struct s_ksudex
{
  const void* addr;
  unsigned size;
};
#endif

typedef struct elec_tag
{
  double value;
  int volts;
  int amps;
  int secs;
} ELEC;

typedef enum _pin_state {
  PinVil,
  PinVih,
  PinVihh,
  PinOpen,
  PinHiz,
  PinRload,
  PinPmu
} PinState;

typedef enum _dps_state {
  DpsMain,
  DpsAlt,
  DpsOff
} DpsState;

typedef struct dut_tag
{
  ULONG dut_bits[DUTWORDS];
} DUT_MASK;


typedef enum Result
{
  PASS,
  FAIL,
  FAIL_FCT,
  FAIL_DCT,
  FAIL_VALUE,
  INACTIVE,
  NO_RESULT,
  RUNTIME_ERR,
  /* the following values are used by Shmoo interface */
  SKIP,
  HLIMIT,
  SCAN_NO_TRACK,
  SCAN_NO_BSVALUE,
  SCAN_MEASURE,
  /* these two are used to report test condition during looping */
  LOOP_PASS,
  LOOP_FAIL
} RESULT;


typedef enum flagtype_tag
{
  K_IGNORE,
  K_CHECK
} FlagType;


typedef struct limit_tag
{
  FlagType type;
  ELEC limit;
} LIMIT;

/*
 * PMU Test Pin Mode
 */
typedef enum _pin_mode {
  PINMODE_GANG,
  PINMODE_SEQ,
  PINMODE_PARALLEL,
  PINMODE_DPS,
  PINMODE_PAT_PARALLEL,
  PINMODE_SEQ_FAST,
	PINMODE_PATTERN
} PIN_MODE;

typedef enum _dps_unit {
  TPE_DPS_VCC0,
  TPE_DPS_VCC1,
  TPE_DPS_VPP0,
  TPE_DPS_VPP1,
  TPE_DPS_VCC2,
  TPE_DPS_VCC3,
  TPE_DPS_VPP2,
  TPE_DPS_VPP3
} DPS_UNIT;

typedef struct int_64 {
	UINT upper;
	UINT lower;
} int64;

typedef enum { TPE_PG0, TPE_PG1, TPE_PG2, TPE_PG0_S, TPE_PG1_S, TPE_PG2_S } TPE_PG;
typedef enum { TPE_CGA, TPE_CGB, TPE_CGC } TPE_CG;
typedef enum { TPE_DGA, TPE_DGB } TPE_DG;
typedef enum { TPE_LC0, TPE_LC1, TPE_LC2, TPE_LC3 } TPE_LC;

/*
 * edge formats
 */
typedef enum {
  FMT_G2L,  /* go to low */
  FMT_G2H,  /* go to high */
  FMT_G2D,  /* go to data */
  FMT_G2D_, /* go to data bar */
  FMT_G2Z,  /* go to high Z */
  FMT_G2VHH, /* go to VHH */
  FMT_CNT,  /* continue */
  FMT_EL,   /* expect low */
  FMT_EH,   /* expect high */
  FMT_ED,   /* expect data */
  FMT_ED_,  /* expect data bar */
  FMT_EM,   /* expect midband */
  FMT_DC,   /* dont' care */
  FMT_OW,   /* open window */
  FMT_STAY, /* stay, must be paired F1,F2 or F3,F4 */
  FMT_DCLK  /* double clock, must be specified for all edges used */
} EDGE_FORMAT;

/* function key definitions */
typedef enum _fkey_syms {
  FK1, FK2, FK3, FK4, FK5, FK6, FK7, FK8, 
  FK9, FK10, FK11, FK12, FK13, FK14, FK15, FK16
} FKEY_SYMS;

typedef struct _fkey_names_block {
  char names[MAX_FKEYS][SYMBOL_LEN];
} FKEY_NAMES_BLOCK;  /* sent through CMD interface */

/* functional bin definitions */
typedef struct _fbins_block {
  unsigned int fbins[MAX_FBINS];
} FBINS_BLOCK;  /* sent through CMD interface */


#ifdef __cplusplus
}
#endif

#endif /* _KTYPES_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
