#pragma once
#ifndef datalog_DEFINED
#define datalog_DEFINED

#include <iostream>
#include <fstream>
#include "ktypes.h"
#include <assert.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MARGIN  10  /* defines the +/- MARGIN% for all parametric tests */

/************************
 analog test log format 
 ************************/
enum {
  PTST_PREC0 = 0xF0,
  PTST_PREC1 = 0x10,
  PTST_PREC2 = 0x20,
  PTST_PREC3 = 0x30,

  PTST_UNIT_V  = 0x00,
  PTST_UNIT_mV = 0x01,
  PTST_UNIT_mA = 0x02,
  PTST_UNIT_uA = 0x03,
  PTST_UNIT_nA = 0x04,
  PTST_UNIT_us = 0x05,
  PTST_UNIT_ns = 0x06,
  PTST_UNIT_ps = 0x07,
  PTST_UNIT_Oh = 0x08,
  PTST_UNIT_pF = 0x09,
  PTST_UNIT_NULL = 0x0a,
  PTST_UNIT_MHz  = 0x0b,
  PTST_UNIT_KHz = 0x0c,

  PTST_FORCEDLG = 0x00100000

};

/*****************************
 digital test log format
 *****************************/
#define BTST_SHORT	0x00000000
#define BTST_LONG	0x80000000

extern unsigned cd_slicemode;


/*****************************
 slice mode functions
 *****************************/
#define CD_SLICE_ALL (1<<16)  //0x10000
extern int  CD_SLICE_CH(int n);


/*****************************
 Datalog Header Flags
 *****************************/

/* Format (bits 3:0) */
enum {
  HDR1 = 1,
  HDR2 = 2,
  HDR3 = 3,
};

/* Message level (bits 7:4) */
#define CD_MSG(n)   (((n)&0xF)<<4)
#define CD_MSG_STD  (CD_MSG(0))
#define CD_MSG_HELP (CD_MSG(1))

/* Destination slices (bits 16:8) */
#define CD_SLICE_ALL (1<<16)  //0x10000
extern int CD_SLICE_CH(int n);

extern int rt_printf(const char *fmt, ...);
extern int dlg_hdr(UINT txt_flags , const char *fmt, ...);
/*******************
 datalog functions
 *******************/

extern void dlg_frc_fail(void);
extern int dlg_ptest(double val);
extern int dlg_btest(UINT addr, UINT act, UINT exp);
extern int dlg_pbtest48(UINT addr, UINT *vplist, UINT *actlist, UINT exp);
extern int dlg_pbtest6(unsigned addr, unsigned *vplist, unsigned *actlist, unsigned exp);
extern int dlg_pbtest_tg(unsigned addr, unsigned *tglist, unsigned *actlist, unsigned exp);
extern int dlg_ntest(unsigned val, unsigned lolim, unsigned hilim);
extern int dlg_pntest48(unsigned *vplist, unsigned *vallist, unsigned lolim, unsigned hilim);
extern void dlg_marker();
/* 
CdStats dlg_pptest48_stats();
*/
void CdArmPtestSPC(int nChans, int nTests);
void CdArmNtestSPC(int nChans, int nTests);
void CdDisArmPtestSPC();
void CdDisArmNtestSPC();
extern int dlg_SliceModeErr();
extern BOOL dlg_SetSliceOffset(int slice);
extern void dlg_getlastfail(UINT* vplist, BYTE* pResult);

extern int sum_ptest_init(double lolim, double hilim, int fmt);
extern int sum_pptest48(UINT *vplist, double *vallist);
extern int sum_pbtest48(UINT *vplist, UINT *vallist, UINT exp);
extern int sum_pntest48(UINT *vplist, UINT *vallist, UINT lolim, UINT hilim); 

extern void SetAbortFlag();


/**********************************
 * TPE / KRT (cal/diag interface)
 **********************************/

extern unsigned int TestCount;
char *TPEGetTestID(int width);
extern void TPESetTestCount(unsigned int count);
extern void TPEIncTestCount(unsigned int count);
extern void TPESetPassFail(int passFail);

int TPEGetLowestSelModule(void);

//##ModelId=403F8A680122
typedef void (*F_TNMAP)(const char* tbname, UINT tbnum, UINT *vplist);


F_TNMAP CdRegisterTNMapper(F_TNMAP _newfunc);

/* 
 * application dependent user variables
 */
enum
{
	N_CDDBG_INTS=5,
	N_CDDBG_FLOATS=5
};
//##ModelId=403F8A660314
typedef struct CdDebugFlags
{
  int int1;				
  int int2;
  int int3;
  int int4;
  int int5;
  double float1;
  double float2;
  double float3;
  double float4;
  double float5;
  UINT msglvl_threshold;
} CD_DEBUG_FLAGS;


extern CD_DEBUG_FLAGS cd_debug_flags;
extern CD_DEBUG_FLAGS debug_flags_step;



// BJW, 2004-08-02
extern void setSlot(int slot);
extern void setSlice(int slice);
extern unsigned int getSlot();
extern unsigned int getSlice();
extern char *getSlotStr();
extern char *getSlotSlice();



#ifdef Kalos_NT
#pragma pack()
#endif

#ifdef __cplusplus
}
#endif

#endif
