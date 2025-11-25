
/* Copyright (c) 1996, Credence Memory Systems -*- C -*-
 *
 * deviceif.h -- device interface values used to control handlers/probers
 *
 */

#ifndef _DEVICEIF_H
#define _DEVICEIF_H

#include "ktypes.h"
#include "dlogex_types.h"

/* array size for storing wafer ID -- results in max of 23-character ID */
#define WAFER_ID_SIZE 24

/* parallel test macros and definitions */

/* macros for setting DUT masks */
/* first parameter is DUT number, second is pointer to DUT_MASK struct */
#define	DUT_SET(n, p)	((p)->dut_bits[(n)/DUTBITS] |= (1 << ((n) % DUTBITS)))
#define	DUT_CLR(n, p)	((p)->dut_bits[(n)/DUTBITS] &= ~(1 << ((n) % DUTBITS)))
#define	DUT_ISSET(n, p)	((p)->dut_bits[(n)/DUTBITS] & (1 << ((n) % DUTBITS)))
#define DUT_ZERO(p) memset((char *)(p), '\0', sizeof(*(p)))
#if DUTWORDS==8
#define DUTS_OR(p, q) ((p)->dut_bits[0] |= (q)->dut_bits[0], \
								(p)->dut_bits[1] |= (q)->dut_bits[1], \
								(p)->dut_bits[2] |= (q)->dut_bits[2], \
								(p)->dut_bits[3] |= (q)->dut_bits[3], \
								(p)->dut_bits[4] |= (q)->dut_bits[4], \
								(p)->dut_bits[5] |= (q)->dut_bits[5], \
								(p)->dut_bits[6] |= (q)->dut_bits[6], \
								(p)->dut_bits[7] |= (q)->dut_bits[7])
#define DUTS_EQUAL(p, q) (((p)->dut_bits[0] == (q)->dut_bits[0]) \
								&& ((p)->dut_bits[1] == (q)->dut_bits[1]) \
								&& ((p)->dut_bits[2] == (q)->dut_bits[2]) \
								&& ((p)->dut_bits[3] == (q)->dut_bits[3]) \
								&& ((p)->dut_bits[4] == (q)->dut_bits[4]) \
								&& ((p)->dut_bits[5] == (q)->dut_bits[5]) \
								&& ((p)->dut_bits[6] == (q)->dut_bits[6]) \
								&& ((p)->dut_bits[7] == (q)->dut_bits[7]))
#else
#define DUTS_OR(p, q) ((p)->dut_bits[0] |= (q)->dut_bits[0], \
								(p)->dut_bits[1] |= (q)->dut_bits[1]) 
#define DUTS_EQUAL(p, q) (((p)->dut_bits[0] == (q)->dut_bits[0]) \
								&& ((p)->dut_bits[1] == (q)->dut_bits[1]))
#endif
typedef enum _di_device_type {
  DI_SIMULATION,
  DI_PROBER,
  DI_HANDLER
} DI_DEVICE_TYPE;

typedef enum _di_test_mode {
  DI_AUTO_TEST,
  DI_DIRECTED_TEST
} DI_TEST_MODE;

typedef enum _di_interface_type {
  DI_GPIB,
  DI_RS_232,
  DI_TTL,
  DI_IF_SIMULATION
} DI_INTERFACE_TYPE;

typedef enum _dev_event {
  DEV_NOT_READY,
  DEV_READY,
  DEV_START_OF_WAFER,
  DEV_END_OF_WAFER,
  DEV_START_OF_LOT,
  DEV_END_OF_LOT,
  DEV_WAFER_ALIGNMENT_ERROR,
  DEV_COMM_ERROR
} DEV_EVENT;

typedef enum _di_wafer_flat
{
  FLAT_TOP,
  FLAT_BOTTOM,
  FLAT_LEFT,
  FLAT_RIGHT,
  FLAT_UNDEFINED
} DI_WAFER_FLAT;

typedef enum _di_wafer_origin
{
  ORIGIN_BOTTOM_LEFT,
  ORIGIN_BOTTOM_RIGHT,
  ORIGIN_TOP_LEFT,
  ORIGIN_TOP_RIGHT,
  ORIGIN_UNDEFINED
} DI_WAFER_ORIGIN;

typedef enum _di_wafer_size
{
  WAFER_SIZE_4,
  WAFER_SIZE_4_5,
  WAFER_SIZE_5,
  WAFER_SIZE_6,
  WAFER_SIZE_8,
  WAFER_SIZE_9,
  WAFER_SIZE_10,
  WAFER_SIZE_11,
  WAFER_SIZE_12,
  WAFER_SIZE_UNDEFINED
} DI_WAFER_SIZE;

typedef enum _di_die_config
{
  DI_1_DIE,     /* single die */
  DI_2_DIAG_TL, /* die 1 top left */
  DI_2_DIAG_BL, /* die 1 bottom left */
  DI_2_DIAG_TR, /* die 1 top right */
  DI_2_DIAG_BR, /* die 1 bottom right */
  DI_2_VERT_T,  /* die 1 top */
  DI_2_VERT_B,  /* die 1 bottom */
  DI_2_HORZ_L,  /* die 1 left */
  DI_2_HORZ_R,  /* die 1 right */
  DI_4_VERT_T,  /* die 1 top */
  DI_4_VERT_B,  /* die 1 bottom */
  DI_4_HORZ_L,  /* die 1 left */
  DI_4_HORZ_R,  /* die 1 right */
  DI_8_VERT_T_T,  /* die 1 top die 4 top*/
  DI_8_VERT_T,  /* die 1 top */
  DI_8_VERT_B,  /* die 1 bottom */
  DI_8_HORZ_L,  /* die 1 left */
  DI_8_HORZ_R,  /* die 1 right */
} DI_DIE_CONFIG;

/*
 * device information struct set by loaded handler/prober
 */
typedef struct _di_device_info {
  DI_DEVICE_TYPE type;
  char model[32];
  DI_TEST_MODE testMode;
  DI_INTERFACE_TYPE ifType;
  DI_WAFER_FLAT flat;
  DI_WAFER_ORIGIN origin;
  DI_WAFER_SIZE waferSize;
  int indexX; /* um */
  int indexY;
  DI_DIE_CONFIG dieConfig;
  int hotChuckTemp; /* deg C, 0 indicates unknown */
  int nDuts;  /* 0 indicates unknown */
  int nWafers;  /* for debugging */
} DI_DEVICE_INFO;

/*
 * device settings passed to handler/prober
 */
typedef struct _di_device_settings {
  int numDUTs;      /* active module mask */
  char name[32];    /* device name */
  int PAD;          /* DUTs per module */
} DI_DEVICE_SETTINGS;

/*
 * result packet passed from target
 */
typedef struct result_pkt_tag {
  int type;
  int dutNum;
  int moduleId;
  RESULT result;
  int softbin;
  int hardbin;
  int x;        /* wafer map GUI x/y coordinates, if applicable (should always be >= 0) */
  int y;
  int x_prober; /* prober x/y, calculated using offsets from x/y (if set by DLL, can be negative) */
  int y_prober;
} RESULT_PKT;

/*
 * wafer mask definition
 */
#define WAFER_MASK_X_DIM 201
#define WAFER_MASK_Y_DIM 201
typedef char WAFER_MASK[WAFER_MASK_Y_DIM][WAFER_MASK_X_DIM];

#ifdef Kalos_NT /* following prototypes available only under NT */

#if (!defined(DLLPROTO))
#if !defined(_KNETDLL_)
#define DLLPROTO __declspec(dllimport)
#else
#define DLLPROTO __declspec(dllexport)
#endif
#endif

/*
 * function prototypes from KNET
 */
/* Front Panel shared variables interface */
DLLPROTO const char *KGetCurrentProgramName(UINT module);
DLLPROTO const char *KGetCurrentFullProgramName(UINT module);
DLLPROTO const char *KGetSitemapFile(void);
DLLPROTO const char *KGetKpjFile(void);
DLLPROTO LPCTSTR KGetDevice(void);
DLLPROTO void KSetLotNum(LPCTSTR name);
DLLPROTO LPCTSTR KGetLotNum(void);
DLLPROTO void KSetOperator(LPCTSTR name);
DLLPROTO LPCTSTR KGetOperator(void);
DLLPROTO void KSetComment(LPCTSTR name);
DLLPROTO LPCTSTR KGetComment(void);
DLLPROTO void KSetUserComment(LPCTSTR name);
DLLPROTO LPCTSTR KGetUserComment(void);
DLLPROTO void KSetSerialNumber(UINT number);
DLLPROTO UINT KGetSerialNumber(void);
DLLPROTO unsigned char *KGetHostname(void);
DLLPROTO int KGetDUTsPerModule(void);
DLLPROTO void KSetProberXYOffset(int xoffset, int yoffset);
DLLPROTO int KWriteDatalogEx(void *data, UINT size);

#endif

#endif /* do not add anything below this line */
