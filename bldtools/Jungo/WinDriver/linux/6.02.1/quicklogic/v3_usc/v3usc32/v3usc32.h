/*********************************************************************
 **
 * Module: V3USC32
 **
 * File Name: v3usc32.h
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
 **
 ********************************************************************/

#ifndef _V3USC32_H_
#define _V3USC32_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3USC32_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extren or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3USC32_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/
#ifdef _GLOBAL_VARIABLES_V3USC32_H_
/* Include the V3 Semiconductor device driver option */
#include <v3uscdrv.h>
#endif

/* Include the commerical device driver option */
#include <v3usclib.h>
#include "v3uscdma.h"

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

/* Major and Minor version number */
/* Major number changes if number of APIs changes */
/* Minor number changes for maintenace releases to existing API */
#define V3USC32_MAJOR           2
#define V3USC32_MINOR           18  /* Change v3usc32.rc file as well */

        enum {
                UNKNOWN = 0,
                WINDRVR = 1,
                V3USCDRV = 2
        } DRIVER_MODE;

/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/

#pragma pack(1)

typedef struct {
        BYTE Major;
        BYTE Minor;
        BYTE Rfu1;
        BYTE Rfu2;
} V3USC32_VER;

typedef struct {
        char StringID[9];
        BYTE Major;
        BYTE Minor;
} V3USC32_VENDOR;

#pragma pack()

typedef struct V3USC_DEVICE_tag {
        DWORD   DevNode;
} V3USC_DEVICE;


/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3USC32_H_

DWORD DriverMode;
HANDLE  hDevice = 0;
V3USC_DEVICE hV3;
V3USC32_VENDOR vendor;

/*
 * CreateFile recognizes the string \\.\ as designating a dynamically
 * loadable VxD.
 */
        const PCHAR VxDName = "\\\\.\\V3USCDRV.VXD";
        const PCHAR VxDNameAlreadyLoaded = "\\\\.\\V3USCDRV";

#endif /* _GLOBAL_VARIABLES_V3USC32_H_ */

/*********************************************************************
 **
 * Global Variables to be exported from this module 
 **
 ********************************************************************/


/*********************************************************************
 **
 * Prototypes
 **
 ********************************************************************/

__declspec(dllexport) DWORD V3USC32_CountCards(DWORD VendorID, DWORD DeviceID);
__declspec(dllexport) V3USC32_VER V3USC32_GetVersion(void);
__declspec(dllexport) void V3USC32_GetVendorExtensions(V3USC32_VENDOR *pV3usc32_vendor);
__declspec(dllexport) BOOL  V3USC32_Open(V3USCHANDLE *phV3, DWORD VendorID, DWORD DeviceID, DWORD nCardNum, DWORD Options);
__declspec(dllexport) void  V3USC32_Close(V3USCHANDLE hV3);
__declspec(dllexport) BOOL  V3USC32_IsAddrSpaceActive(V3USCHANDLE hV3, V3USC_BADDR addrSpace);
__declspec(dllexport) void V3USC32_ReadSpaceBlock(V3USCHANDLE hV3, DWORD dwLocalAddr, PVOID buf, DWORD dwBytes, V3USC_BADDR addrSpace);
__declspec(dllexport) void V3USC32_WriteSpaceBlock(V3USCHANDLE hV3, DWORD dwLocalAddr, PVOID buf, DWORD dwBytes, V3USC_BADDR addrSpace);

__declspec(dllexport) BYTE V3USC32_ReadSpaceByte(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwLocalAddr);
__declspec(dllexport) WORD V3USC32_ReadSpaceWord(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwLocalAddr);
__declspec(dllexport) DWORD V3USC32_ReadSpaceDWord(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwLocalAddr);

__declspec(dllexport) void V3USC32_WriteSpaceByte(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwLocalAddr, BYTE data);
__declspec(dllexport) void V3USC32_WriteSpaceWord(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwLocalAddr, WORD data);
__declspec(dllexport) void V3USC32_WriteSpaceDWord(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwLocalAddr, DWORD data);

__declspec(dllexport) BYTE V3USC32_ReadRegByte(V3USCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) WORD V3USC32_ReadRegWord(V3USCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) DWORD V3USC32_ReadRegDWord(V3USCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) void V3USC32_WriteRegByte(V3USCHANDLE hV3, DWORD dwReg, BYTE data);
__declspec(dllexport) void V3USC32_WriteRegWord(V3USCHANDLE hV3, DWORD dwReg, WORD data);
__declspec(dllexport) void V3USC32_WriteRegDWord(V3USCHANDLE hV3, DWORD dwReg, DWORD data);

__declspec(dllexport) BOOL V3USC32_GetPointerToSpace(V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset, DWORD *pPointerToSpace);


__declspec(dllexport) BYTE V3USC32_ReadConfigByte(V3USCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) WORD V3USC32_ReadConfigWord(V3USCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) DWORD V3USC32_ReadConfigDWord(V3USCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) void V3USC32_WriteConfigByte(V3USCHANDLE hV3, DWORD dwReg, BYTE data);
__declspec(dllexport) void V3USC32_WriteConfigWord(V3USCHANDLE hV3, DWORD dwReg, WORD data);
__declspec(dllexport) void V3USC32_WriteConfigDWord(V3USCHANDLE hV3, DWORD dwReg, DWORD data);

__declspec(dllexport) BOOL V3USC32_EEPROMRead(V3USCHANDLE hV3, BYTE bDeviceAddr, BYTE bAddr, BYTE *bData, BOOL fUseConfigCycle);
__declspec(dllexport) BOOL V3USC32_EEPROMWrite(V3USCHANDLE hV3, BYTE bDeviceAddr, BYTE bAddr, BYTE bData, BOOL fUseConfigCycle);

__declspec(dllexport) void V3USC32_PulseLocalReset(V3USCHANDLE hV3, WORD wDelay, BOOL fUseConfigCycle);

__declspec(dllexport) BOOL V3USC32_StartEvent();
__declspec(dllexport) DWORD V3USC32_StopEvent();

/*
 * Functions in Jungo Specific Version 1.x
 */

__declspec(dllexport) BOOL V3USC32_DMAOpen(V3USCHANDLE hV3, WD_DMA *pDMA, DWORD dwBytes);
__declspec(dllexport) void V3USC32_DMAClose(V3USCHANDLE hV3, WD_DMA *pDMA);

/*
 * Functions in Jungo Specific Version 1.x
 */

__declspec(dllexport) BOOL V3USC32_IntEnable(V3USCHANDLE hV3);
__declspec(dllexport) void V3USC32_IntDisable(V3USCHANDLE hV3);
__declspec(dllexport) void V3USC32_IntWait(V3USCHANDLE hV3, V3USC_INTERRUPT *intResult);

/*
 * Functions in Jungo Specific Version 2.x
 */

__declspec(dllexport) DMA_RET_STATUS V3USC32_DMABdListInit(V3USCHANDLE hV3, PUSC_DMA_CTX pDmaCtx, DMA_CTLB_ADR ctlb);
__declspec(dllexport) DMA_RET_STATUS V3USC32_DMASetDscr(V3USCHANDLE hV3, PUSC_DMA_CTX pDmaCtx, DWORD dwSrcAddr, DWORD dwDstAddr, DWORD dwBufLen, DWORD dwParams);
__declspec(dllexport) DMA_RET_STATUS V3USC32_DMAScanDscr(V3USCHANDLE hV3, PUSC_DMA_CTX pDmaCtx);
__declspec(dllexport) DMA_RET_STATUS V3USC32_DMAOperate(V3USCHANDLE hV3, PUSC_DMA_CTX pDmaCtx, DWORD dwParams);
__declspec(dllexport) void                       V3USC32_DMAHalt(V3USCHANDLE hV3, V3_DMA_CHANNEL dmaChannel);
__declspec(dllexport) BOOL                       V3USC32_DMAIsDone(V3USCHANDLE hV3, V3_DMA_CHANNEL dmaChannel);
__declspec(dllexport) DMA_RET_STATUS V3USC32_DMAReset(V3USCHANDLE hV3);


#ifdef __cplusplus
}
#endif

#endif /* _V3USC32_H_ */
