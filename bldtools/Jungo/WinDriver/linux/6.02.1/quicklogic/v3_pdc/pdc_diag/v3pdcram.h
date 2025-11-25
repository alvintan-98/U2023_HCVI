/*********************************************************************
 **
 * Module: PDC_DIAG
 **
 * File Name: v3pdcram.h
 **
 * Authors: Raymond Hong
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
 *
 **
 ********************************************************************/

#ifndef _V3PDCRAM_H_
#define _V3PDCRAM_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PDCRAM_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PDCRAM_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/

/* Select V#PDCREG.H include file Mode A Little Endian */
#define _V3PDCREG_H_AL_
#include <v3pdcreg.h>
#include <v3pdc32.h>

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/
#define CPUFREQ66MHZ                    0x42
#define CPUFREQ75MHZ                    0x4b

#define SDRAM_CFG_REF_NDIV_24   0x06000000      /* SDRAM refresh timer value of */
                                                                                        /* 0x18 shifted left 22 bits    */
#define SDRAM_CFG_REF_NDIV_32   0x08000000      /* SDRAM refresh timer value of */
                                                                                        /* 0x20 shifted left 22 bits    */
#define SDRAM_CFG_REF_NDIV_36   0x0c000000      /* SDRAM refresh timer value of */
                                                                                        /* 0x24 shifted left 22 bits    */
#define SDRAMMA10SELECT                 0x0400          /* SDRAM MA10 SELECTED */
#define SDRAMCMDPRECHRG                 0x00bf          /* 0x00b1,SDRAM COMMAND, CS3 */
#define SDRAMMACASCYCLE                 0x0020          /* SDRAM COMMAND, MA CAS CYCLE */
#define SDRAMCMDAUTOREFR                0x00d1          /* SDRAM COMMAND, AUTO REFRESH */
#define SDRAMCMDMODE                    0x00ff          /* 0x00f1 SDRAM COMMAND, MODE */

#define CLKPERIOD100MHZ 10              /* 10nS, clock period for 100MHz */
#define SYSTEMDELAYS    4               /* 4nS, system delay: PDC(3nS) +
                                                                /* circuit board(1nS)  */

#define SDRAM_1G                1024
#define SDRAM_512M              512
#define SDRAM_256M              256
#define SDRAM_128M              128
#define SDRAM_64M               64
#define SDRAM_32M               32
#define SDRAM_16M               16
#define SDRAM_8M                8
#define SDRAM_4M                4
#define SDRAM_2M                2
#define SDRAM_1M                1
#define SDRAM_512K              1

#define SDRAM_BANKX_OFFSET1_256M        0x10000000
#define SDRAM_BANKX_OFFSET1_128M        0x08000000
#define SDRAM_BANKX_OFFSET1_64M         0x04000000
#define SDRAM_BANKX_OFFSET1_32M         0x02000000
#define SDRAM_BANKX_OFFSET1_16M         0x01000000
#define SDRAM_BANKX_OFFSET1_8M          0x00800000
#define SDRAM_BANKX_OFFSET1_4M          0x00400000
#define SDRAM_BANKX_OFFSET1_2M          0x00200000
#define SDRAM_BANKX_OFFSET1_1M          0x00100000
#define SDRAM_BANKX_OFFSET1_512K        0x00080000

#define LB_SDRAM_BASE_DRAMBASE  0x08000000

#define SPDTPC_1        1
#define SPDTPC_2        2
#define SPDTPC_3        3
#define SPDTPC_4        4
#define SPDTRCD_1       1
#define SPDTRCD_2       2
#define SPDTRCD_3       3
#define SPDTRLW_1       1
#define SPDTRLW_2       2
#define SPDTRAS_1       1
#define SPDTRAS_2       2
#define SPDTRAS_3       3
#define SPDTRAS_4       4
#define SPDTRAS_5       5
#define SPDTCAS_1       1
#define SPDTCAS_2       2
#define SPDTCAS_3       3

/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/

struct stSPDDimm
{
        BYTE memtype;
        BYTE nRowAdd;
        BYTE nColAdd;
        BYTE nDimBanks;
        BYTE ModBankDensity;
        BYTE CasLatnSupported;
        BYTE CasLatn1;
        BYTE CasLatn2;
        BYTE CasLatn3;
        BYTE RCDdelay;
        BYTE RPRowPrecharge;
        BYTE RASPulseWidth;
        BYTE REFRefreshpscaler;
        BYTE modBankDensity;
};

struct stSPDParam
{
        DWORD   spdcfgTCAS;
        DWORD   spdcfgTRCD;
        DWORD   spdcfgTRP;
        DWORD   spdcfgTRAS;
        DWORD   spdcfgTDPL;
        DWORD   spdcfgREFSCALE;
        DWORD   spdcfgREFNDIV;
        DWORD   spdcfgColMux;
        DWORD   spdcfgRowMux;
        DWORD   spdcfgTotalmsize;
        DWORD   spdcfgBlkSize;
        DWORD   spdcfgBlk0;
        DWORD   spdcfgBlk1;
        DWORD   spdcfgBlk2;
        DWORD   spdcfgBlk3;
        DWORD   spdcfgLBSDRAMSIZE;
};

struct stSPDTacc
{
        short   spdTPC;
        short   spdTRCD;
        short   spdTRLW;
        short   spdTRAS;
        short   spdTCAS;
};      

/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/


/*********************************************************************
 **
 * Prototypes
 **
 ********************************************************************/

BOOL spdInit(V3PDCHANDLE hPDC, BYTE deviceAddr, BYTE *cpufreq );
BOOL spdPeek(V3PDCHANDLE hPDC, BYTE deviceAddr, struct stSPDDimm *pstSPDDM, struct stSPDParam *pstSPDP, BYTE cpufreq );
void sdramDefaults( struct stSPDDimm *pstSPDDM, struct stSPDParam *pstSPDP, BYTE cpufreq );
void sdramPdcInit(V3PDCHANDLE hPDC,struct stSPDDimm *pstSPDDM, struct stSPDParam *pstSPDP,short dimmem );
void sdramRowColMux(struct stSPDDimm *ptstSPDDM, struct stSPDParam *pstSPDP);
void spdProcess(struct stSPDDimm *pstSPDDM, struct stSPDParam *pstSPDP,struct stSPDTacc *pstSPDTa,BYTE localfreq );

DWORD spdUtilCasLatenFind(struct stSPDDimm *upstSPDDM,struct stSPDTacc *upstSPDTa,BYTE ulocalfreq);
DWORD spdUtilRCDFind(struct stSPDDimm *pstSPDDM,struct stSPDTacc *upstSPDTa,BYTE ulocalfreq);
DWORD spdUtilRPFind(struct stSPDDimm *pstSPDDM,struct stSPDTacc *upstSPDTa,BYTE ulocalfreq);
DWORD spdUtilRASFind(struct stSPDDimm *pstSPDDM,struct stSPDTacc *upstSPDTa,BYTE ulocalfreq);
DWORD spdUtilDPLFind(struct stSPDDimm *pstSPDDM,struct stSPDTacc *upstSPDTa,BYTE ulocalfreq);
DWORD spdUtilREFScaleNDIVFind(struct stSPDDimm *upstSPDDM, BYTE ulocalfreq, struct stSPDParam *upstSPDP);

#ifdef __cplusplus
}
#endif

#endif /* _V3PDCRAM_H_ */
