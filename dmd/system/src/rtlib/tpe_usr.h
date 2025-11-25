/* Copyright (c) 1996-2000  Credence Memory Systems -*- C -*-
 *
 * $common/include/tpe_usr.h - Test Processing Executive user interface
 *
 * Revision History:
 *	5/14/01 S. Griffin; Getting ready for Kalos 2 development
 *		PG execution interface,
 *		PG uram load field segments,
 *		Fail processions interface,
 *		PG SRAM interface, and
 *		PG hardware interface were moved to tpe_PG.h 
 *		#include <tpe_PG.h> was added.
 *
 *		Misc functions, and 
 *		Scratch pad ram interface were moved to tpe_misc.h 
 *		#include <tpe_misc.h> was added.
 *
 *		PMUTEST interface and PMU interface were moved to tpe_PMU.h
 *		#include <tpe_PMU.h> was added.
 *
 *		DPS interface functions were moved to tpe_DPS.h
 *		#include <tpe_DPS.h> was added.
 *
 *		ELEC utility functions interface was moved to tpe_ELEC.h
 *		#include <tpe_ELEC.h> was added.
 *
 *	8/27/2001; S. Griffin
 *		DDTS FREmn06706; Added the function prototype for TPEGetFbin.
 *
 *	9/25/01; S. Griffin
 *		Added IOBuffer to support IFH.
 *		Added HSCBuffer to support High Speed Clock on IFH.
 *
 *  10/30/01: S. Leonard
 *    Inserted PUBLISH_CHOOK keyword on each function prototype line
 *    to make these functions callable from C-Hooks
 *
 *	11/1/01; S. Griffin
 *		Added function prototypes for Flag Register Functions.
 *
 *	12/6/01; S. Griffin
 *		Added function prototype for TPESetHWVar.
 *
 *	1/16/02; S. Griffin
 *		Changed TPEFlag* function prototypes from UINT64 to UINT.
 *
 *	1/23/02; S. Griffin
 *		added PUBLISH_CHOOK RESULT TPESetFlagEnable(UINT flag);
 *
 *	3/15/02; S. Griffin
 *		added #include <edge_formats.h>
 *
 *	2/24/03: S. Leonard
 *		moved prototypes for TPESetHWVar, TPESendUserData to tpe_sys.h
 */

#ifndef _TPE_USR_H
#define _TPE_USR_H

#include <assert.h>
#include <tpe_DPS.h>	/* DPS I/F functions */
#include <edge_formats.h> /* EDGE format definitions */

 
#ifdef __cplusplus
extern "C" {
#endif

/*
 * error returns from TPE functions
 */
//##ModelId=3FCF75B60335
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
 * TPE Levels interface
 */
PUBLISH_CHOOK int TPESetLevelVil(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelVih(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelVol(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelVoh(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelVt(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelIol(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelIoh(const char *pins, double value);
PUBLISH_CHOOK int TPESetLevelVihh(const char *pins, double value);


/*
 * TG hardware interface
 */
PUBLISH_CHOOK int TPESetEdgeFormat(const char *pingrp, int edge, int cycle, EDGE_FORMAT fmt);
PUBLISH_CHOOK int TPESetEdgeTiming(const char *pingrp, int edge, int cycle, REAL sec);


/*
 * KTL data structure interface
 */
PUBLISH_CHOOK int TPEApplyLevelTable(const char *name);
PUBLISH_CHOOK int TPEApplyCycleTable(const char *name);
PUBLISH_CHOOK int TPEApplyPattern(const char *name);
PUBLISH_CHOOK int TPEApplyPmutest(const char *name);
PUBLISH_CHOOK int TPEApplyChook(const char *name);
PUBLISH_CHOOK int TPEApplyDps(const char *name);


/*
 * device and tester information interface
 */
PUBLISH_CHOOK int TPEGetModuleId(void);
PUBLISH_CHOOK UINT TPEGetSerialNumber(void);
PUBLISH_CHOOK const char *TPEGetHostName(void);
PUBLISH_CHOOK const char *TPEGetDeviceId(void);
PUBLISH_CHOOK const char *TPEGetLotNumber(void);
PUBLISH_CHOOK const char *TPEGetOperator(void);
PUBLISH_CHOOK const char *TPEGetComment(void);
PUBLISH_CHOOK const char *TPEGetUserComment(void);
PUBLISH_CHOOK const char *TPEGetProgramName(void);


/*
 * results processing and multi-dut interface
 */
PUBLISH_CHOOK RESULT TPEGetResult(int dut);
PUBLISH_CHOOK int TPESetDutFail(int dut);
PUBLISH_CHOOK int TPESetDutEnable(int dut);
PUBLISH_CHOOK int TPESetDutBin(int dut, const char *binname);
PUBLISH_CHOOK int TPEChangeBin(const char *binname, int hbin, int sbin); /* not supported -- use SET_BIN SEQUENCE directive */
PUBLISH_CHOOK int TPESingleDUT(int dut);
PUBLISH_CHOOK int TPEGetNumDuts(void);
PUBLISH_CHOOK int TPEGetDutBin(int dut, char binname[], int *hardbin, int *softbin, RESULT *result);

#ifdef KALOS_ARCH_1
/*
 * timing offset interface
 */
PUBLISH_CHOOK int TPEClearOffsets(void);
PUBLISH_CHOOK int TPESetOffset(int dut, const char *pinlist, double offset, EDGE_FORMAT fmt);
#endif

/*
 * datalog interface
 */
#ifdef __GNUC__
PUBLISH_CHOOK int TPEDatalogPrintf(const char*, ...) __attribute__ ((format (printf, 1, 2)));
#else
int TPEDatalogPrintf(const char*, ...);
#endif
PUBLISH_CHOOK void TPEDatalogOn(void);
PUBLISH_CHOOK void TPEDatalogOff(void);

/*
 * test execution interface
 */
PUBLISH_CHOOK void TPESetTestNumber(int testno);
PUBLISH_CHOOK int TPEGetTestNumber(void);
PUBLISH_CHOOK const char *TPEGetTestName(void);
PUBLISH_CHOOK void TPESetTestName(const char *name);


/*
 * i960 timer related interface, (1/60 sec resolution)
 */
PUBLISH_CHOOK void TPEStartTimer(void);
PUBLISH_CHOOK REAL TPEGetTimer(void);
PUBLISH_CHOOK void TPEDelayReal(REAL delay);


/*
 * scope sync interface
 */
PUBLISH_CHOOK int TPESyncUramPC(int pc);         /* sync pulse on PC=pc */
PUBLISH_CHOOK int TPESyncCycleNumber(int cycle); /* sync pulse on CYCLE=cycle */


/*
 * console printf interface
 */
#ifdef __GNUC__
PUBLISH_CHOOK int TPEPrintf(const char*, ...) __attribute__ ((format (printf, 1, 2)));
#else
int TPEPrintf(const char*, ...);
#endif
PUBLISH_CHOOK void TPEPrintfOn(void);     /* enable output to console */
PUBLISH_CHOOK void TPEPrintfOff(void);    /* disable output to console */



/*
 * functions for getting time/date of last host command
 */
PUBLISH_CHOOK int TPEdate(int *mon, int *mday, int *year);
PUBLISH_CHOOK int TPEtime(int *hour, int *min, int *sec);


/*
 * functions for getting current wafer info
 */
PUBLISH_CHOOK int TPEGetCurrentWafer(void);
PUBLISH_CHOOK const char *TPEGetCurrentWaferID(void);
PUBLISH_CHOOK void TPEGetCurrentXY(int *x, int *y);


/* VARIABLE functions */
PUBLISH_CHOOK int TPEGetVar(char *name, ELEC *elec);
PUBLISH_CHOOK int TPESetVar(char *name, ELEC *elec);


/* Dialog String */
PUBLISH_CHOOK const char *TPEGetDialogString(char *prompt);


/* fbins */
PUBLISH_CHOOK void TPEIncrementFbin(int fbin);
PUBLISH_CHOOK int TPEGetFbin(int fbin);


/* fkeys */
PUBLISH_CHOOK BOOL TPEIsFkeyOn(FKEY_SYMS fkey);


/* nfs info */
PUBLISH_CHOOK char *kNfsDevInfo(char *buf, int size);
PUBLISH_CHOOK void TPEPrintNfsDevInfo(void);

/* task stack checking */
PUBLISH_CHOOK void TPECheckStack(void);

/* get count of bytes of free memory */
PUBLISH_CHOOK unsigned long TPEGetFreeMem(void);

/* array bounds checking */
PUBLISH_CHOOK int array_check(const char *array, int array_size, int element_size, int subscript, int index_cnt, const char *file, int line);

#define ABC_ASSERT0(a, b) array_check(#a, sizeof(a), sizeof(a[0]), b, 0, __FILE__, __LINE__)
#define ABC_ASSERT1(a, b) array_check(#a, sizeof(a), sizeof(a[0][0]), b, 1, __FILE__, __LINE__)

PUBLISH_CHOOK int TPEGetDutWidth(UINT *dutWidth);
PUBLISH_CHOOK int TPEGetXsize(UINT *XSize);
PUBLISH_CHOOK int TPEGetYsize(UINT *YSize);
PUBLISH_CHOOK int TPEGetZsize(UINT *ZSize);

#ifdef KALOS_ARCH_1
/* IFH Support */
/* ------------*/
PUBLISH_CHOOK RESULT TPEIOBuffer(int ifh_on, char *pingroup);
PUBLISH_CHOOK RESULT TPEHSCBuffer(int hsc_on);
#endif

#ifdef __cplusplus
}
#endif

/* Flag Register Functions - Only applicable to Kalos2 */
/* ----------------------------------------------------*/
#ifdef KALOS_ARCH_2
PUBLISH_CHOOK RESULT TPESetFlagRegister (UINT flag);
PUBLISH_CHOOK RESULT TPEGetFlagRegister (UINT *flag);
PUBLISH_CHOOK RESULT TPESetFlagClear    (UINT flag);
PUBLISH_CHOOK RESULT TPESetFlagEnable   (UINT flag);
PUBLISH_CHOOK RESULT TPEGetFlagEnable   (UINT *flag);
PUBLISH_CHOOK RESULT TPESetFlagSet      (UINT flag);

/*
 * COMMUNICATION RAM
 */
PUBLISH_CHOOK int TPEClearCRAM(void);
PUBLISH_CHOOK UINT64 TPEReadCRAM(UINT loc);

/*
 * HISTORY RAM
 */
//##ModelId=3FCF75A400EB
typedef enum {
  EXCLUDE_NONE    = 0x0,
  NO_LVM_ADDR     = 0x1,
  ARM_TRIG_CYC    = 0x2
} EXCLUSION_FLAG;

PUBLISH_CHOOK int TPEDumpHistRAM(EXCLUSION_FLAG flag);
PUBLISH_CHOOK int TPECompareHistRAM();
#endif


#endif /* _TPE_USR_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
