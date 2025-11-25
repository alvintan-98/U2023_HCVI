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
 * Revision History:
 *	3/15/02; S. Griffin
 *		+ Moved Edge Format definitions to edge_formats.h
 *
 ****************************************************************/

//#ifdef __cplusplus
//extern "C" {
//#endif

/*
 * Basic Kalos types.
 *
 * These types are used throughout Kalos software and have no 
 * prerequisites. #defines override typedefs.
 */

typedef void* RtAddress;


#ifndef UINT16					/* 16-bit unsigned value  */
//#define UINT16 unsigned short
typedef unsigned short UINT16;
#define UINT16 UINT16
#endif

//#ifndef STATUS
//#define STATUS int 				/* rt return value type   */
typedef int STATUS;
//#define STATUS STATUS
//#endif

#define EXTERN extern			/* global instantiation   */

#define DUTWORDS 16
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
#define HOSTNAME_STR_LEN 64
#define PROGRAM_STR_LEN 256				/* modified from 32 in 1.9 */
#define MAX_DATALOG_EX_MSG_SIZE 1024    /* see knet::MAX_DLOG_EX_MSG_SIZE */
#define MAX_AXIS_STEPS 100              /* max number of steps in an axis */


#define TNAME_LEN 256   /* test name length */
#define DISPLAY_LEN 256

#define MAX_FKEYS 16
#define MAX_FBINS 256


// We left-shifted all OMNI register/ram's address to the left by 2 
// bits when we replaced rt_addr.h and rt_addr_impl.h by
// dmd_addr.h and dmd_addr_impl.h.
#define DB_TO_PCI_ADDR  2


/*
 * OS Specific declarations
 */
/*  cko
//#ifdef Kalos_i960
//#include <ktypes_i960.h>
//#endif

//#ifdef Kalos_NT
//#include <ktypes_nt.h>
//#endif
*/
// need type definition to port Linux
//#include <ktypes_dmd.h>
typedef unsigned int ULONG;
 // 32_to_64_porting
typedef unsigned int  UINT;
typedef unsigned char BYTE;
typedef int INT;
//typedef unsigned int DWORD;            
typedef unsigned short WORD;
typedef int BOOL;

#ifndef FALSE
#define FALSE  0
#endif

#ifndef TRUE 
#define TRUE  1
#endif

#ifndef OK
#define OK  0
#endif

#ifndef ERROR
#define ERROR  -1
#endif

#ifndef ASSERT
#define ASSERT assert
#endif

/*
 * More advanced Kalos types.
 *
 * These types are used throughout Kalos software, but require the
 * OS specific header files to be included first.
 */

typedef INT TVAL;    /* Representation of time       */
//##ModelId=3FCF75B8005D
typedef INT VVAL;    /* Representation of PE voltage */
//##ModelId=3FCF75A501D3
typedef INT IVAL;    /* Representation of PE current */
//##ModelId=3FCF75A80028
typedef double REAL; /* Representation of PMU        */
//##ModelId=3FCF75A702D0
typedef REAL PVAL;   /* Representation of PMU        */
//##ModelId=3FCF75B600DC
typedef INT TMPVAL;   /* Representation of temperature */


/*
 * Data structure types
 */
//##ModelId=3FCF75BB0224
#ifndef _KSUD_DEF_
#define _KSUD_DEF_
struct s_ksudex
{
    //##ModelId=3FCF75D001D4
  const void* addr;
    //##ModelId=3FCF75D001E8
  unsigned size;
};
#endif

//##ModelId=3FCF75A40055
typedef struct elec_tag
{
  double value;
  int volts;
  int amps;
  int secs;
} ELEC;

//##ModelId=3FCF75A70334
typedef enum _pin_state {
  PinVil,
  PinVih,
  PinVihh,
  PinOpen,
  PinHiz,
  PinRload,
  PinPmu
} PinState;

//##ModelId=3FCF75A3036A
typedef enum _dps_state {
  DpsMain,
  DpsAlt,
  DpsOff
} DpsState;

//##ModelId=3FCF75A30310
typedef struct dut_tag
{
  ULONG dut_bits[DUTWORDS];
} DUT_MASK;


//##ModelId=3FCF75A8008C
typedef enum Result
{
  RT_PASS,
  RT_FAIL,
  RT_FAIL_FCT,
  RT_FAIL_DCT,
  RT_FAIL_VALUE,
  RT_INACTIVE,
  RT_NO_RESULT,
  RT_RUNTIME_ERR,
  /* the following values are used by Shmoo interface */
  RT_SKIP,
  RT_HLIMIT,
  RT_SCAN_NO_TRACK,
  RT_SCAN_NO_BSVALUE,
  RT_SCAN_MEASURE,
  /* these two are used to report test condition during looping */
  RT_LOOP_PASS,
  RT_LOOP_FAIL
} RESULT;


//##ModelId=3FCF75A4036C
typedef enum flagtype_tag
{
  K_IGNORE,
  K_CHECK
} FlagType;


//##ModelId=3FCF75A5034F
typedef struct limit_tag
{
  FlagType type;
  ELEC limit;
} LIMIT;

/*
 * PMU Test Pin Mode
 */
//##ModelId=3FCF75A70276
typedef enum _pin_mode {
  PINMODE_GANG,
  PINMODE_SEQ,
  PINMODE_PARALLEL,
  PINMODE_DPS,
  PINMODE_PAT_PARALLEL,
  PINMODE_SEQ_FAST,
	PINMODE_PATTERN
} PIN_MODE;


//##ModelId=3FCF75B80324
/*
 * Both Diamond S/W and Envision have their own definitions for int64, the compilation 
 * error will be called out when both of them are included.
 */
#ifndef INT_64_IS_DEFINED_ALREADY
#define INT_64_IS_DEFINED_ALREADY
typedef struct int_64 {
	unsigned int upper;
	unsigned int lower;
} int64;
#endif // INT_64_IS_DEFINED_ALREADY

//##ModelId=3FCF75B602BD
typedef enum {
  TPE_PG0, TPE_PG1, TPE_PG2, TPE_PG0_S, TPE_PG1_S, TPE_PG2_S
} TPE_PG;

//##ModelId=3FCF75B603B7
typedef enum {
  TPE_SRAM0 = 10,   TPE_SRAM1,  TPE_SRAM2,    TPE_SRAM3,
  TPE_SRAM4,        TPE_SRAM5,  TPE_SRAM6,    TPE_SRAM7,
  TPE_SRAM8,        TPE_SRAM9,  TPE_SRAM10,   TPE_SRAM11,
  TPE_SRAM12,       TPE_SRAM13, TPE_SRAM14,   TPE_SRAM15,
  TPE_SRAM16,       TPE_SRAM17, TPE_SRAM18,   TPE_SRAM19,
  TPE_SRAM20,       TPE_SRAM21, TPE_SRAM22,   TPE_SRAM23,
  TPE_SRAM24,       TPE_SRAM25, TPE_SRAM26,   TPE_SRAM27,
  TPE_SRAM28,       TPE_SRAM29, TPE_SRAM30,   TPE_SRAM31,
  TPE_SRAM_ALL
} TPE_SRAM;

//##ModelId=3FCF75B60155
typedef enum { TPE_CGA, TPE_CGB, TPE_CGC, TPE_CGD, TPE_CGE, TPE_CGF } TPE_CG;
//##ModelId=3FCF75B601CD
typedef enum { TPE_DGA, TPE_DGB } TPE_DG;
//##ModelId=3FCF75B60245
typedef enum { TPE_LC0, TPE_LC1, TPE_LC2, TPE_LC3 } TPE_LC;



/* function key definitions */
//##ModelId=3FCF75A40308
typedef enum _fkey_syms {
  FK1, FK2, FK3, FK4, FK5, FK6, FK7, FK8, 
  FK9, FK10, FK11, FK12, FK13, FK14, FK15, FK16
} FKEY_SYMS;

//##ModelId=3FCF75A402A3
typedef struct _fkey_names_block {
  char names[MAX_FKEYS][SYMBOL_LEN];
} FKEY_NAMES_BLOCK;  /* sent through CMD interface */

/* functional bin definitions */
//##ModelId=3FCF75A4023F
typedef struct _fbins_block {
  unsigned int fbins[MAX_FBINS];
} FBINS_BLOCK;  /* sent through CMD interface */

/* keyword used in function prototypes to publish entry point for access from C-Hooks */
//##ModelId=3FCF75A703A2
#define PUBLISH_CHOOK

/* quadrant specifier for Kalos 2 */

typedef enum _quadrant {
  QUAD_A=0, QUAD_B, QUAD_C, QUAD_D
} QUADRANT;


//#ifdef __cplusplus
//}
//#endif

#endif /* _KTYPES_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
