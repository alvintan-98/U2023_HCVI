/* Copyright (c) 1996-2000  Credence Memory Systems -*- C -*-
 *
 * tpe_sys.h - Test Processing Executive system (internal) interface
 *
 * Revision History:
 *	
 *	8/30/02; S. Griffin
 *		Added function prototype for TPEApplyK2Edgeset.
 *  9/2/02: S. Leonard
 *    Changed return type to RESULT for TPEApplyK2Edgeset
 *	2/24/03: S. Leonard
 *		Moved here from tpe_usr.h: TPESendUserData, TPESetHWVar
 */

#ifndef _TPE_SYS_H
#define _TPE_SYS_H

#include <ktypes.h>
#include <osid.h>
#include <assert.h>

#ifdef K1_RT_COMPAT
#include <k1_rt_compat\k1_rt_usr.h>
#else
#include <rt_usr.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif




/***************************************
 * TPE undocumented or private functions
 ***************************************/
RESULT TPEGetPmuTestAdcResult(void);
RESULT TPEMeasPmuSeq(void);
RESULT TPEMeasPmuSeqHot(void);
int TPESetAdcTrigCycle(int cycle);
int TPECalcPmuMeasurement(void);
int TPEPmuInitScan(REAL start, REAL delta, UINT steps);
int TPEPmuStep(void);
int TPEPmuSetBumpVint(int val);
int TPEApplyTimingtable(const char *name);
int TPEApplySequence(const char *name);
int TPEApplyFormatTable(const char *name);
int TPEApplyPeriodTable(const char *name);
int TPEApplyLevelSet(const char *name); /* not currently supported -- use TPEApplyLevelTable */
RESULT TPEApplyK2Edgeset(const char *name);



const char *TPEGetHostIP(void);

void TPESetBin(int dut, int hbin, int sbin);
int TPEGetHardBin(int dut);
int TPEGetSoftBin(int dut);
BOOL TPECheckPass(int dut);
void TPESetResult(int dut, RESULT result);

int TPEDisableDUT(int dut);

/* datalog interface */
BOOL TPECheckDatalogMode(int mode);
BOOL TPECheckTestMode(int mode);
BOOL TPEIsDatalogSetTo(int modemask);

void TPEUpdateDisplay(void);

/* counters API - these functions may go away */
int TPEGetTotalTested(void);
int TPEGetTotalPass(void);
int TPEGetTotalFail(void);
int TPEGetTotalRetest(void);
int TPEGetTotalSoftBin(int binNum);
int TPEGetTotalHardBin(int binNum);

int TPEPgInit(void);
int TPEPgRestart(UINT pc);

/* user data */
void TPESendUserData(char* buf, int bufsiz);
void TPESendUserDataEx(const struct s_ksudex* tab, unsigned num);
void TPESendDBMDataEx(const struct s_ksudex* tab, unsigned num);

/* NVM data */
void TPESendNvmData(int size, void* pData);

/* Runtime Message */
void TPESendRuntimeMsg(int cmd, int size, void* pData);

/* i960 timer related functions, good to 1/60 of a second */
void TPESleep(ULONG sec);

/* system timer functions */
void TPEDelayNsec(UINT nsec);

/* VARIABLE functions */
int TPESetVarExp(char *name, ELEC *elec, char *exp, char *parsed_exp);
int TPESetHWVar(char *name, ELEC *elec);

/* Mdut */
int TPEGetMdutResult();

/* Caldiag */
int TPEGetLowestSelModule(void);


/* display bytes remaining */
void TPEPrintFreeMem(void);

#ifdef __cplusplus
}
#endif

#endif /* _TPE_SYS_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
