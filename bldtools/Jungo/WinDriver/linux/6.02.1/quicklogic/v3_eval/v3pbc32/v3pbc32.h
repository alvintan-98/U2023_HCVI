/*********************************************************************
 **
 * Module: V3PBC32
 **
 * File Name: v3pbc32.h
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

#ifndef _V3PBC32_H_
#define _V3PBC32_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PBC32_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PBC32_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/
#ifdef _GLOBAL_VARIABLES_V3PBC32_H_
/* Include the V3 Semiconductor device driver option */
#include <v3pbcdrv.h>
#endif

/* Include the commerical device driver option */
#include <v3pbclib.h>
#include "v3pbcdma.h"

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

/* Major and Minor version number */
/* Major number changes if number of APIs changes */
/* Minor number changes for maintenace releases to existing API */
#define V3PBC32_MAJOR           6
#define V3PBC32_MINOR           4  /* Change v3pbc32.rc file as well */

        enum {
                UNKNOWN = 0,
                WINDRVR = 1,
                V3PBCDRV = 2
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
} V3PBC32_VER;

typedef struct {
        char StringID[9];
        BYTE Major;
        BYTE Minor;
} V3PBC32_VENDOR;

#pragma pack()

typedef struct V3PBC_DEVICE_tag {
        DWORD   DevNode;
} V3PBC_DEVICE;


/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PBC32_H_

DWORD DriverMode;
HANDLE  hDevice = 0;
V3PBC_DEVICE hV3;
V3PBC32_VENDOR vendor;

/*
 * CreateFile recognizes the string \\.\ as designating a dynamically
 * loadable VxD.
 */
        const PCHAR VxDName = "\\\\.\\V3PBCDRV.VXD";
        const PCHAR VxDNameAlreadyLoaded = "\\\\.\\V3PBCDRV";

#endif /* _GLOBAL_VARIABLES_V3PBC32_H_ */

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

__declspec(dllexport) DWORD V3PBC32_CountCards(DWORD VendorID, DWORD DeviceID);
__declspec(dllexport) V3PBC32_VER V3PBC32_GetVersion(void);
__declspec(dllexport) void V3PBC32_GetVendorExtensions(V3PBC32_VENDOR *pV3pbc32_vendor);
__declspec(dllexport) BOOL  V3PBC32_Open(V3PBCHANDLE *phV3, DWORD VendorID, DWORD DeviceID, DWORD nCardNum, DWORD Options);
__declspec(dllexport) void  V3PBC32_Close(V3PBCHANDLE hV3);
__declspec(dllexport) BOOL  V3PBC32_IsAddrSpaceActive(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace);
__declspec(dllexport) void V3PBC32_ReadSpaceBlock(V3PBCHANDLE hV3, DWORD dwLocalAddr, PVOID buf, DWORD dwBytes, V3PBC_ADDR addrSpace);
__declspec(dllexport) void V3PBC32_WriteSpaceBlock(V3PBCHANDLE hV3, DWORD dwLocalAddr, PVOID buf, DWORD dwBytes, V3PBC_ADDR addrSpace);

__declspec(dllexport) BYTE V3PBC32_ReadSpaceByte(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwLocalAddr);
__declspec(dllexport) WORD V3PBC32_ReadSpaceWord(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwLocalAddr);
__declspec(dllexport) DWORD V3PBC32_ReadSpaceDWord(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwLocalAddr);

__declspec(dllexport) void V3PBC32_WriteSpaceByte(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwLocalAddr, BYTE data);
__declspec(dllexport) void V3PBC32_WriteSpaceWord(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwLocalAddr, WORD data);
__declspec(dllexport) void V3PBC32_WriteSpaceDWord(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwLocalAddr, DWORD data);

__declspec(dllexport) BYTE V3PBC32_ReadRegByte(V3PBCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) WORD V3PBC32_ReadRegWord(V3PBCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) DWORD V3PBC32_ReadRegDWord(V3PBCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) void V3PBC32_WriteRegByte(V3PBCHANDLE hV3, DWORD dwReg, BYTE data);
__declspec(dllexport) void V3PBC32_WriteRegWord(V3PBCHANDLE hV3, DWORD dwReg, WORD data);
__declspec(dllexport) void V3PBC32_WriteRegDWord(V3PBCHANDLE hV3, DWORD dwReg, DWORD data);

/*
 * Funtions in Core Version 3.x
 */

__declspec(dllexport) BOOL V3PBC32_GetPointerToSpace(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset, DWORD *pPointerToSpace);

/*
 * Funtions in Core Version 5.x
 */

__declspec(dllexport) BYTE V3PBC32_ReadConfigByte(V3PBCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) WORD V3PBC32_ReadConfigWord(V3PBCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) DWORD V3PBC32_ReadConfigDWord(V3PBCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) void V3PBC32_WriteConfigByte(V3PBCHANDLE hV3, DWORD dwReg, BYTE data);
__declspec(dllexport) void V3PBC32_WriteConfigWord(V3PBCHANDLE hV3, DWORD dwReg, WORD data);
__declspec(dllexport) void V3PBC32_WriteConfigDWord(V3PBCHANDLE hV3, DWORD dwReg, DWORD data);

/*
 * Funtions in Helper Library Version 6.x
 */
__declspec(dllexport) BOOL V3PBC32_EEPROMRead(V3PBCHANDLE hV3, BYTE bDeviceAddr, BYTE bAddr, BYTE *bData, BOOL fUseConfigCycles);
__declspec(dllexport) BOOL V3PBC32_EEPROMWrite(V3PBCHANDLE hV3, BYTE bDeviceAddr, BYTE bAddr, BYTE bData, BOOL fUseConfigCycles);

__declspec(dllexport) void V3PBC32_PulseLocalReset(V3PBCHANDLE hV3, WORD wDelay, BOOL fUseConfigCycle);

__declspec(dllexport) BOOL V3PBC32_StartEvent();
__declspec(dllexport) DWORD V3PBC32_StopEvent();

/*
 * Functions in Jungo Specific Version 2.x
 */

__declspec(dllexport) BOOL V3PBC32_DMAOpen(V3PBCHANDLE hV3, WD_DMA *pDMA, DWORD dwBytes);
__declspec(dllexport) void V3PBC32_DMAClose(V3PBCHANDLE hV3, WD_DMA *pDMA);

__declspec(dllexport) BOOL V3PBC32_DMAStart(V3PBCHANDLE hV3, V3_DMA_CHANNEL dmaChannel, WD_DMA *pDMA, BOOL fRead, BOOL fBlocking, DWORD dwBytes, DWORD dwOffset, DWORD dwLocalAddr);
__declspec(dllexport) BOOL V3PBC32_DMAStartChain(V3PBCHANDLE hV3, V3_DMA_CHANNEL dmaChannel, WD_DMA *pDMA, BOOL fRead, BOOL fBlocking, DWORD dwBytes, DWORD dwOffset, DWORD dwLocalAddr, DWORD dwLocalAddrDscr);

__declspec(dllexport) BOOL V3PBC32_DMAIsDone(V3PBCHANDLE hV3, V3_DMA_CHANNEL dmaChannel);

/*
 * Functions in Jungo Specific Version 3.x
 */

__declspec(dllexport) BOOL V3PBC32_IntEnable(V3PBCHANDLE hV3);
__declspec(dllexport) void V3PBC32_IntDisable(V3PBCHANDLE hV3);
__declspec(dllexport) void V3PBC32_IntWait(V3PBCHANDLE hV3, V3PBC_INTERRUPT *intResult);


/*
 * Functions in Jungo Specific Version 4.x
 */
__declspec(dllexport) BOOL V3PBC32_DMAMngInit(V3PBCHANDLE hV3, PPBC_DMA_CTX pDmaCtx, DWORD dwLocalAddr, DWORD dwVirtualAddr, DWORD dwDscrOffset, DWORD dwType, DWORD dwBdNum);
__declspec(dllexport) BOOL V3PBC32_DMASetDscr(PPBC_DMA_CTX pDmaCtx, DWORD dwPhisAddr, DWORD dwLocalAddr, DWORD dwBufLen, BYTE bControl, DWORD dwFlags);
__declspec(dllexport) BOOL V3PBC32_DMAOperate(V3PBCHANDLE hV3, PPBC_DMA_CTX pDmaCtx);

#ifdef __cplusplus
}
#endif

#endif /* _V3PBC32_H_ */
