/*********************************************************************
 **
 * Module: PBC_DIAG
 **
 * File Name: v3pbcdia.h
 **
 * Authors: Phil Sikora
 **
 * Copyright (c) 1997-1999 V3 Semiconductor. All rights reserved.
 *
 * V3 Semiconductor makes no warranties for the use of its products.  V3 does
 * not assume any liability for errors which may appear in these files or
 * documents, however, we will attempt to notify customers of such errors.
 *
 * V3 Semiconductor retains the right to make changes to components,
 * documentation or specifications without notice.
 *
 * Please verify with V3 Semiconductor to be sure you have the latest
 * specifications before finalizing a design.
 **
 * $NoKeywords: $
 **
 * Description:
 * This sub-module localizes the diagnostics for the PCI bridge devices
 * and provides a high level Pass/Fail report.
 **
 ********************************************************************/

#ifndef _V3PBCDIA_H_
#define _V3PBCDIA_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PBCDIA_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PBCDIA_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/


/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

enum {
        SINGLE_PASS = 1,
        CONTINUOUS = 2,
        SETUP = 3
} DIAGNOSTIC_MODE;

enum {
        TYPE_8BIT = 1,
        TYPE_16BIT = 2,
        TYPE_16BIT_8BIT = 3,
        TYPE_32BIT = 4,
        TYPE_32BIT_8BIT = 5,
        TYPE_32BIT_16BIT = 6,
        TYPE_ALL = 7
} DIAGNOSTIC_TYPE;


enum {
        TESTS_MEMORY = 1,
        TESTS_DMA = 2,
        TESTS_DMA_DSCR = 4,
        TESTS_INTERRUPT = 8,
        TESTS_ALL = 15,
} DIAGNOSTIC_TESTS;

typedef enum {
        DELAY_TIME,
        DELAY_USER,
        DELAY_NONE
} DELAY_MODE;


#define MAX_NUMBER_SPACES 70
#define MAX_NUMBER_LINES 24
#define MAX_DELAY_COUNT 20 /* number of delay loops for fifo tests */
#ifdef _DEBUG
#define MAX_SESSIONS 15
#define MAX_USER_DELAY 3000000 /* time in uS */
#else
#define MAX_SESSIONS 250
#define MAX_USER_DELAY 5000000 /* time in uS */
#endif

/*
 * Sample #defines to use the PBC_REG structure mapped on to the PCI bridge
 * A sample of some defines that simplify bit value access is provided
 * The assumption that the PCI bridge registers are memory mapped is
 * made, no test for I/O mapped registers is done.
 */

#define dma_pci_addr0   _dma_pci_addr0._bit.adr 
#define dma_local_addr0 _dma_local_addr0._dword 
#define dma_csr0        _dma_length0._bit 
#define dma_length0     _dma_length0._bit 


#define PBC_DMA_READ            TRUE
#define PBC_DMA_WRITE           FALSE
#define PBC_DMA_BLOCK           TRUE

#define PBC_DMA_STATUS_SUCCESS          TRUE

/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/


/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PBCDIA_H_

FILE *fp;

#endif /* _GLOBAL_VARIABLES_V3PBCDIA_H_ */

/*********************************************************************
 **
 * Global Variables to be exported from this module 
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PBCDIA_H_

/* Variables for diagnostics */
LOCAL_EXTERN    DWORD dwBytes;
LOCAL_EXTERN    DWORD dwLocalAddr;  /* local memory physical pointer + offset */ 
LOCAL_EXTERN    DWORD dwLocalAddrOffset;        /* offset to allow for Monitor RAM*/
                                                                                        /* requirements */
LOCAL_EXTERN    DWORD dwDiagnosticSessions;
LOCAL_EXTERN    DWORD dwDiagnosticDelayCount;
LOCAL_EXTERN    int iDiagnosticMode;
LOCAL_EXTERN    int iDiagnosticType;
LOCAL_EXTERN    int iDiagnosticTests;
LOCAL_EXTERN    int iDiagnosticAperture;
LOCAL_EXTERN    int iNumberOfDebugLines;
LOCAL_EXTERN    int iTotalNumberOfPasses;
LOCAL_EXTERN    int iTotalNumberOfErrors;
LOCAL_EXTERN    DELAY_MODE UserPause;
LOCAL_EXTERN    BOOL fContinuious; 
LOCAL_EXTERN    BOOL fTestFailed;
LOCAL_EXTERN    BOOL fSrcAddrAligned;
LOCAL_EXTERN    BOOL fDesAddrAligned;
LOCAL_EXTERN    BOOL fErrorLevelDetailed;
LOCAL_EXTERN    BOOL fFileLogEnabled;
LOCAL_EXTERN    BOOL fUserComment;

#endif /* _GLOBAL_VARIABLES_V3PBCDIA_H_ */

/*********************************************************************
 **
 * Prototypes
 **
 ********************************************************************/

void V3_Diagnostics();
void V3_DiagnosticTrigger();

#ifdef _GLOBAL_VARIABLES_V3PBCDIA_H_

void V3_DiagnosticTest(char *TestName);
void V3_DiagnosticSetup();
void V3_DiagnosticMenu();
void V3_DiagnosticType();
void V3_DiagnosticPrintTest(char *TestName);
void V3_DiagnosticMessage(char *TestName);
void V3_DiagnosticSpin();
void V3_DiagnosticFormFeed();
void V3_DiagnosticUserPause();
void V3_DiagnosticMemory();
void V3_DiagnosticDMA();
void V3_DiagnosticInterrupt();
void V3_DiagnosticDump();
void V3_DiagnosticDMADscr();

#endif /* _GLOBAL_VARIABLES_V3PBCDIA_H_ */
#ifdef __cplusplus
}
#endif

#endif /* _V3PBCDIA_H_ */
