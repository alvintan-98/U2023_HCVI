/* Copyright (c) 1996-2000  Credence Memory Systems -*- C -*-
 *
 * tpe_usr.h - Test Processing Executive user interface
 *
 */

#ifndef _TPE_USR_H
#define _TPE_USR_H

#include <ktypes.h>
#include <rt_usr.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * error returns from TPE functions
 */
typedef enum {
  TPE_OKAY,
  TPE_EXISTS,
  TPE_NONEXIST,
  TPE_NOMEM,
  TPE_BADARG,
  TPE_BUFMAX,
  TPE_SYSERR,
  TPE_BUSY,
  TPE_USED,
  TPE_HWMAX,
  TPE_BADSYM,
  TPE_LOADERR,
  TPE_RTERR,
  TPE_BOF_ERROR,
  TPE_NODATA
} TPE_RETURN;


/*
 * PG uram load field segments
 */
typedef enum _uram_field {
  X_FIELD,
  Y_FIELD,
  Z_FIELD
}LOAD_FIELD;


/*
 * PMUTEST interface
 */
RESULT TPEGetPmuTestResult(void);
int TPEGetPmuMeasurement(ELEC *emval);
RESULT TPEJudgeResult(const ELEC *meas, const LIMIT *ulim, const LIMIT *llim);
int TPEGetPmutestForceValue(ELEC *fval);
RESULT TPEExecPmutest(void);


/*
 * PMU interface
 */
int TPEPmuSetBumpV(REAL rval);
int TPEPmuBumpUp(void);
int TPEPmuBumpDown(void);
int TPESetPmuVoltage(REAL voltage);
int TPESetPmuCurrent(REAL amp);
int TPESetAdcSampleInterval(UINT usec);
RESULT TPEMeasPmuPar(void); /* PPMU */
int TPEGetPmuForceValue(ELEC *elec);
RESULT TPEAdcMeasure(void);


/*
 * DPS interface functions
 */
int TPESetDpsVoltage(DPS_UNIT dps, REAL voltage);
int TPESetDpsState(DPS_UNIT dps_unit, DpsState dpsState);
int TPEDpsConnectPmu(DPS_UNIT dps_unit);
int TPEDpsDisconPmu(void);
int TPEGetDpsMeasurement(DPS_UNIT dps, ELEC *meas);


/*
 * TPE Levels interface
 */
int TPESetLevelVil(const char *pins, double value);
int TPESetLevelVih(const char *pins, double value);
int TPESetLevelVol(const char *pins, double value);
int TPESetLevelVoh(const char *pins, double value);
int TPESetLevelVt(const char *pins, double value);
int TPESetLevelIol(const char *pins, double value);
int TPESetLevelIoh(const char *pins, double value);
int TPESetLevelVihh(const char *pins, double value);


/*
 * PG execution interface
 */
RESULT TPEMeasPG(void);
int TPERunPG(void);
int TPERunPGPc(int pc);
int TPERunPGName(const char *patname);
RESULT TPEGetPGResult(void);
int TPELoadPattern(const char *name);
RESULT TPEGetAllPinsResult(void);


/*
 * PG hardware interface
 */
int TPEPGUramModifyLoadVal(TPE_PG pg, UINT pc, UINT loadval_z, UINT loadval_y, UINT loadval_x);
int TPEPGUramModifyLoadValField(TPE_PG pg, UINT addr, LOAD_FIELD field ,UINT loadval);
int TPEPGSetCgPre(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGSetCgCmp(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGSetCgCtr(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGSetCgMsk(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGGetCgCtr(TPE_PG pg, TPE_CG cg, UINT *z, UINT *y, UINT *x);
int TPESetDgramOut(TPE_PG pg, TPE_DG dg, UINT address, UINT word);
int TPESetLoopCounter(TPE_PG pg, TPE_LC lc, UINT loop_cnt);
int TPEGetLoopCounter(TPE_PG tpe_pg, TPE_LC tpe_lc, UINT *loop_cnt);

/*
 * fail processions interface
 */
int TPEReadIOFailMask(UINT *mask);
int TPEReadTotalFailCount(UINT *totfcnt);
int TPEEcrTotFailBit(TPE_PG tpe_pg,UINT dut_width,UINT *totfailbit);


/*
 * PG SRAM interface
 */
int TPEWriteDbmData(TPE_PG pg,UINT dutWdth,UINT absolute_addr,UINT data);
int TPEGetDbmData(TPE_PG pg,UINT dutWdth,UINT absolute_addr,UINT *data);
int TPEGetEcrData(TPE_PG pg, UINT dutWdth,UINT absolute_addr,UINT *data);
int TPEWriteEcrData(TPE_PG tpe_pg,UINT dutWdth,UINT phy_addr,UINT data);
int TPEClearEcrAll(TPE_PG tpe_pg);
int TPEClearEcrDev(TPE_PG tpe_pg);
int TPEClearEcr(TPE_PG tpe_pg,int dut_wdth, int XSize, int YSize) ;

/*
 * Misc functions
 */
int TPERunTest(const char *name);
int TPESetPinState(const char *pinlist, PinState state);



/*
 * Scratch pad ram interface
 */
UINT TPEReadScratchPad(int addr);
void TPEClearScratchPad(void);


/*
 * KTL data structure interface
 */
int TPEApplyLevelTable(const char *name);
int TPEApplyCycleTable(const char *name);
int TPEApplyPattern(const char *name);
int TPEApplyPmutest(const char *name);
int TPEApplyChook(const char *name);
int TPEApplyDps(const char *name);


/*
 * device and tester information interface
 */
int TPEGetModuleId(void);
UINT TPEGetSerialNumber(void);
const char *TPEGetHostName(void);
const char *TPEGetDeviceId(void);
const char *TPEGetLotNumber(void);
const char *TPEGetOperator(void);
const char *TPEGetComment(void);
const char *TPEGetUserComment(void);
const char *TPEGetProgramName(void);


/*
 * results processing and multi-dut interface
 */
RESULT TPEGetResult(int dut);
int TPESetDutFail(int dut);
int TPESetDutBin(int dut, const char *binname);
int TPEChangeBin(const char *binname, int hbin, int sbin); /* not supported -- use SET_BIN SEQUENCE directive */
int TPESingleDUT(int dut);
int TPEGetNumDuts(void);
int TPEGetDutBin(int dut, char binname[], int *hardbin, int *softbin, RESULT *result);

/*
 * timing offset interface
 */
int TPEClearOffsets(void);
int TPESetOffset(int dut, const char *pinlist, double offset, EDGE_FORMAT fmt);


/*
 * datalog interface
 */
#ifdef __GNUC__
int TPEDatalogPrintf(const char*, ...) __attribute__ ((format (printf, 1, 2)));
#else
int TPEDatalogPrintf(const char*, ...);
#endif
void TPEDatalogOn(void);
void TPEDatalogOff(void);

/*
 * test execution interface
 */
void TPESetTestNumber(int testno);
int TPEGetTestNumber(void);
const char *TPEGetTestName(void);
void TPESetTestName(const char *buf);


/*
 * user data interface (not fully documented for receiving side)
 */
void TPESendUserData(char* buf, int bufsiz);


/*
 * i960 timer related interface, (1/60 sec resolution)
 */
void TPEStartTimer(void);
REAL TPEGetTimer(void);
void TPEDelayReal(REAL delay);


/*
 * scope sync interface
 */
int TPESyncUramPC(int pc);         /* sync pulse on PC=pc */
int TPESyncCycleNumber(int cycle); /* sync pulse on CYCLE=cycle */


/*
 * console printf interface
 */
#ifdef __GNUC__
int TPEPrintf(const char*, ...) __attribute__ ((format (printf, 1, 2)));
#else
int TPEPrintf(const char*, ...);
#endif
void TPEPrintfOn(void);     /* enable output to console */
void TPEPrintfOff(void);    /* disable output to console */



/*
 * ELEC utility functions interface
 */
void ElecCpy(ELEC *dest, ELEC *src);
const char *ElecStr(ELEC *elec);
int ElecDivide(ELEC *result, ELEC *val);
int ElecMultiply(ELEC *result, ELEC *val);
int ElecAdd(ELEC *result, ELEC *val);
int ElecSubtract(ELEC *result, ELEC *val);
BOOL IsVolts(ELEC *elec);
BOOL IsAmps(ELEC *elec);
BOOL IsSeconds(ELEC *elec);
BOOL ElecUnitsMatch(ELEC *elec1, ELEC *elec2);
void ElecSetAmps(ELEC *elec, double val);
void ElecSetVolts(ELEC *elec, double val);
void ElecSetSeconds(ELEC *elec, double val);
void ElecSetScalar(ELEC *elec, double val);


/*
 * functions for getting time/date of last host command
 */
int TPEdate(int *mon, int *mday, int *year);
int TPEtime(int *hour, int *min, int *sec);


/*
 * functions for getting current wafer info
 */
int TPEGetCurrentWafer(void);
const char *TPEGetCurrentWaferID(void);
void TPEGetCurrentXY(int *x, int *y);


/* VARIABLE functions */
int TPEGetVar(char *name, ELEC *elec);
int TPESetVar(char *name, ELEC *elec);


/* Dialog String */
const char *TPEGetDialogString(char *prompt);


/* Interface ID */
int TPEApplyInterfaceId(const char *name);


/* fbins */
void TPEIncrementFbin(int fbin);


/* fkeys */
BOOL TPEIsFkeyOn(FKEY_SYMS fkey);


/* nfs info */
char *kNfsDevInfo(char *buf, int size);
void TPEPrintNfsDevInfo(void);

/* array bounds checking */
int array_check(const char *array, int array_size, int element_size, int subscript, int index_cnt, const char *file, int line);

#define ABC_ASSERT0(a, b) array_check(#a, sizeof(a), sizeof(a[0]), b, 0, __FILE__, __LINE__)
#define ABC_ASSERT1(a, b) array_check(#a, sizeof(a), sizeof(a[0][0]), b, 1, __FILE__, __LINE__)

int TPEGetDutWidth(UINT *dutWidth);
int TPEGetXsize(UINT *XSize);
int TPEGetYsize(UINT *YSize);
int TPEGetZsize(UINT *ZSize);


#ifdef __cplusplus
}
#endif

#endif /* _TPE_USR_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
