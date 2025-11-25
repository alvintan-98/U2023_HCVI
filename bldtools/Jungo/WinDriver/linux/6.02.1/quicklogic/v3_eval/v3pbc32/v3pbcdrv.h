/*********************************************************************
 **
 * Module: V3PBCDRV
 **
 * File Name: V3pbcdrv.h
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

#ifndef _V3PBCDRV_H_
#define _V3PBCDRV_H_

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3PBCDRV_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3PBCDRV_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PBCDRV_H_
#include <vtoolsc.h>
#include "pcivxd.h"
#endif

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

#define V3PBCDRV_Major          0
#define V3PBCDRV_Minor          0x02
#define V3PBCDRV_ID                     UNDEFINED_DEVICE_ID
#define V3PBCDRV_Init_Order     UNDEFINED_INIT_ORDER
#define V3PBCDRV_DeviceID       V3PBCDRV_ID
                                                                        
/*
 * Version number and string for V3PBCDRV
 * Change Version number in two places and above
 */
#define V3PBCDRV_VER 002
#define V3PBCDRV_VER_STR "V3 Semiconductor (c) 1997 V3PBCDRV Version 0.02"

#define VENDORID                (WORD) 0x11b0           // This is the V3 Vendor ID
#define DEVICEID                (WORD) 0x0004           // This is the V3 PBC Device ID

/*
 * I/O Control Codes
 * device type - a unknown device
 * VxD winioctl.h - defines 2048 (0x800) as the base of user define IOCTLs
 */
#define DD_TYPE_FD        FILE_DEVICE_UNKNOWN
#define IOCTL_PBC_BASE                            0x800
#define PBC_IN                                            0x100
#define PBC_OUT                                          0x200

typedef enum
{
        PBC_LINEAR_ADDR_UNMAP=             IOCTL_PBC_BASE+0x0,
        PBC_LINEAR_ADDR_MAP=                     IOCTL_PBC_BASE+0x1,
        PBC_COUNT_CARDS=                                 IOCTL_PBC_BASE+0x2,
        PBC_OPEN_BOARD=                           IOCTL_PBC_BASE+0x3
} enumPBC_CMD;

typedef enum
{
        PBC_DUMMY_IN=                                   IOCTL_PBC_BASE+PBC_IN+0x0
} enumPBC_IN_CMD;

typedef enum
{
        PBC_DUMMY_OUT=                             IOCTL_PBC_BASE+PBC_OUT+0x0
} enumPBC_OUT_CMD;


#define IOCTL_PBC_COUNT_CARDS \
CTL_CODE(DD_TYPE_FD, PBC_COUNT_CARDS, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_PBC_OPEN \
CTL_CODE(DD_TYPE_FD, PBC_OPEN_BOARD, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_PBC_LINEAR_ADDR_MAP \
CTL_CODE(DD_TYPE_FD, PBC_LINEAR_ADDR_MAP, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_PBC_LINEAR_ADDR_UNMAP \
CTL_CODE(DD_TYPE_FD, PBC_LINEAR_ADDR_UNMAP, METHOD_NEITHER, FILE_ANY_ACCESS)

/*
 * I/O Control Error Codes
 */
#define IOCTL_STATUS_SUCCESS    0x1;
#define IOCTL_STATUS_ERROR              0x0;

/*
 * Device Mapping Functions
 */
#define PAGENUM(p)  (((ULONG)(p)) >> 12)
#define PAGEOFF(p)  (((ULONG)(p)) & 0xFFF)
#define PAGEBASE(p) (((ULONG)(p)) & ~0xFFF)
#define _NPAGES_(p, k)  ((PAGENUM((char*)p+(k-1)) - PAGENUM(p)) + 1)

/*********************************************************************
 **
 * Data Structures
 **
 ********************************************************************/

/*
 * Data Structures for I/O Control Functions
 */

#define LPVOID PVOID

typedef struct iorequest_packet {

        /* Output Result Status - IRPERROR_XXXX */
        DWORD dwResult; 

        union parameters_tag {

                struct GetCount_tag {
                        /* Input */
                        DWORD   VendorID;
                        DWORD   DeviceID;       
                        /* Output */
                        DWORD   Count;
                } GetCount;
                
                struct GetInfo_tag {
                        /* Input */
                        DWORD   VendorID;
                        DWORD   DeviceID;       
                        DWORD   Count;
                        DWORD   Instance;
                        /* Output */
                        DWORD   Info;
                } GetInfo;
                
                struct MapDevRequest_tag {
                        /* Input */
                        DWORD   ServiceID;
                        LPVOID  PhysicalAddress;
                        DWORD   SizeInBytes;
                        LPVOID  LinearAddress;
                        /* Output */
                        WORD    Selector;
                } MapDevRequest;

        } Parameters;

} IOREQUESTPACKET, *PIOREQUESTPACKET;

/*********************************************************************
 **
 * Global Variables with scope of only the module that defined GLOBAL_VARIABLES
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3PBCDRV_H_

CHAR VendorString[] = V3PBCDRV_VER_STR;

Begin_VxD_Service_Table(V3PBCDRV)
        VxD_Service(V3PBCDRV_Get_Version)
End_VxD_Service_Table

/*
 * Device Descriptor Block (DDB) Declaration
 */

Declare_Virtual_Device(V3PBCDRV)

/*
 * Here we declare storage for two thunks. Note that these are statically
 * allocated in the locked data segment.
 */
VPICD_HWInt_THUNK       My_Hw_Int_Thunk;        /* Hardware interrupt thunk */
VPICD_EOI_THUNK         My_EOI_Thunk;           /* End-Of-Interrupt (EOI) thunk */

IRQHANDLE IRQHandle;                                    /* to be assigned by VPICD */
                                                                                /* when IRQ is virtualized */

struct  VPICD_IRQ_Descriptor IRQdesc;   /* VxD IRQ structure */

PCI_CONFIG_HEADER ConfigData;                   /* This is a copy of the PCI */

/*
 * Control Block Specification
 */

DefineControlHandler(DEVICE_INIT, OnDeviceInit);
DefineControlHandler(SYSTEM_EXIT, OnSystemExit);
DefineControlHandler(SYS_DYNAMIC_DEVICE_INIT, OnSysDynamicDeviceInit);
DefineControlHandler(SYS_DYNAMIC_DEVICE_EXIT, OnSysDynamicDeviceExit);
DefineControlHandler(W32_DEVICEIOCONTROL, OnW32Deviceiocontrol);
// phil DefineControlHandler(PNP_NEW_DEVNODE, OnPnpNewDevnode);
                                                                                /* Configuration Register */
                                                                                /* Note: only singe device supported */
#endif /* _GLOBAL_VARIABLES_V3PBCDRV_H_ */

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

#ifdef _GLOBAL_VARIABLES_V3PBCDRV_H_
DWORD _cdecl V3PBCDRV_Get_Version();

PVOID MapDevice(PVOID PhysAddress, DWORD SizeInBytes);

VOID UnmapDevice(PVOID LinearAddress, DWORD SizeInBytes);

#endif /* _GLOBAL_VARIABLES_V3PBCDRV_H_ */

#endif /* _V3PBCDRV_H_ */
