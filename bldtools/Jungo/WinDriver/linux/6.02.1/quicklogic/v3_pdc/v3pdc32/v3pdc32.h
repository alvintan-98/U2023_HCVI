/*********************************************************************
 **
 * Module: V3PDC32
 **
 * File Name: v3pdc32.h
 **
 * Authors: Vadim Moshinsky, Phil Sikora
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

#ifndef _V3PDC32_H_
#define _V3PDC32_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PDC32_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PDC32_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/
#ifdef _GLOBAL_VARIABLES_V3PDC32_H_
/* Include the V3 Semiconductor device driver option */
#include <v3pdcdrv.h>
#endif

/* Include the commerical device driver option */
#include <v3pdclib.h>

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

/* Major and Minor version number */
/* Major number changes if number of APIs changes */
/* Minor number changes for maintenace releases to existing API */
#define V3PDC32_MAJOR           1
#define V3PDC32_MINOR           0  /* Change v3pdc32.rc file as well */

        enum {
                UNKNOWN = 0,
                WINDRVR = 1,
                V3PDCDRV = 2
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
} V3PDC32_VER;

typedef struct {
        char StringID[9];
        BYTE Major;
        BYTE Minor;
} V3PDC32_VENDOR;

#pragma pack()

typedef struct V3PDC_DEVICE_tag {
        DWORD   DevNode;
} V3PDC_DEVICE;


/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PDC32_H_

DWORD DriverMode;
HANDLE  hDevice = 0;
V3PDC_DEVICE hV3;
V3PDC32_VENDOR vendor;

/*
 * CreateFile recognizes the string \\.\ as designating a dynamically
 * loadable VxD.
 */
        const PCHAR VxDName = "\\\\.\\V3PDCDRV.VXD";
        const PCHAR VxDNameAlreadyLoaded = "\\\\.\\V3PDCDRV";

#endif /* _GLOBAL_VARIABLES_V3PDC32_H_ */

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

__declspec(dllexport) DWORD V3PDC32_CountCards(DWORD VendorID, DWORD DeviceID);
__declspec(dllexport) V3PDC32_VER V3PDC32_GetVersion(void);
__declspec(dllexport) void V3PDC32_GetVendorExtensions(V3PDC32_VENDOR *pV3pdc32_vendor);
__declspec(dllexport) BOOL  V3PDC32_Open(V3PDCHANDLE *phV3, DWORD VendorID, DWORD DeviceID, DWORD nCardNum, DWORD Options);
__declspec(dllexport) void  V3PDC32_Close(V3PDCHANDLE hV3);
__declspec(dllexport) BOOL  V3PDC32_IsAddrSpaceActive(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace);
__declspec(dllexport) void V3PDC32_ReadSpaceBlock(V3PDCHANDLE hV3, DWORD dwLocalAddr, PVOID buf, DWORD dwBytes, V3PDC_BADDR addrSpace);
__declspec(dllexport) void V3PDC32_WriteSpaceBlock(V3PDCHANDLE hV3, DWORD dwLocalAddr, PVOID buf, DWORD dwBytes, V3PDC_BADDR addrSpace);

__declspec(dllexport) BYTE V3PDC32_ReadSpaceByte(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwLocalAddr);
__declspec(dllexport) WORD V3PDC32_ReadSpaceWord(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwLocalAddr);
__declspec(dllexport) DWORD V3PDC32_ReadSpaceDWord(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwLocalAddr);

__declspec(dllexport) void V3PDC32_WriteSpaceByte(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwLocalAddr, BYTE data);
__declspec(dllexport) void V3PDC32_WriteSpaceWord(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwLocalAddr, WORD data);
__declspec(dllexport) void V3PDC32_WriteSpaceDWord(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwLocalAddr, DWORD data);

__declspec(dllexport) BYTE V3PDC32_ReadRegByte(V3PDCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) WORD V3PDC32_ReadRegWord(V3PDCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) DWORD V3PDC32_ReadRegDWord(V3PDCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) void V3PDC32_WriteRegByte(V3PDCHANDLE hV3, DWORD dwReg, BYTE data);
__declspec(dllexport) void V3PDC32_WriteRegWord(V3PDCHANDLE hV3, DWORD dwReg, WORD data);
__declspec(dllexport) void V3PDC32_WriteRegDWord(V3PDCHANDLE hV3, DWORD dwReg, DWORD data);

__declspec(dllexport) BOOL V3PDC32_GetPointerToSpace(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset, DWORD *pPointerToSpace);


__declspec(dllexport) BYTE V3PDC32_ReadConfigByte(V3PDCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) WORD V3PDC32_ReadConfigWord(V3PDCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) DWORD V3PDC32_ReadConfigDWord(V3PDCHANDLE hV3, DWORD dwReg);
__declspec(dllexport) void V3PDC32_WriteConfigByte(V3PDCHANDLE hV3, DWORD dwReg, BYTE data);
__declspec(dllexport) void V3PDC32_WriteConfigWord(V3PDCHANDLE hV3, DWORD dwReg, WORD data);
__declspec(dllexport) void V3PDC32_WriteConfigDWord(V3PDCHANDLE hV3, DWORD dwReg, DWORD data);

__declspec(dllexport) BOOL V3PDC32_EEPROMRead(V3PDCHANDLE hV3, BYTE bDeviceAddr, BYTE bAddr, BYTE *bData, BOOL fUseConfigCycle);
__declspec(dllexport) BOOL V3PDC32_EEPROMWrite(V3PDCHANDLE hV3, BYTE bDeviceAddr, BYTE bAddr, BYTE bData, BOOL fUseConfigCycle);

__declspec(dllexport) void V3PDC32_PulseLocalReset(V3PDCHANDLE hV3, WORD wDelay, BOOL fUseConfigCycle);

__declspec(dllexport) BOOL V3PDC32_StartEvent();
__declspec(dllexport) DWORD V3PDC32_StopEvent();

/*
 * Functions in Jungo Specific Version 1.x
 */

__declspec(dllexport) BOOL V3PDC32_DMAOpen(V3PDCHANDLE hV3, WD_DMA *pDMA, DWORD dwBytes);
__declspec(dllexport) void V3PDC32_DMAClose(V3PDCHANDLE hV3, WD_DMA *pDMA);

__declspec(dllexport) BOOL V3PDC32_IntEnable(V3PDCHANDLE hV3);
__declspec(dllexport) void V3PDC32_IntDisable(V3PDCHANDLE hV3);
__declspec(dllexport) void V3PDC32_IntWait(V3PDCHANDLE hV3, V3PDC_INTERRUPT *intResult);

#ifdef __cplusplus
}
#endif

#endif /* _V3PDC32_H_ */
