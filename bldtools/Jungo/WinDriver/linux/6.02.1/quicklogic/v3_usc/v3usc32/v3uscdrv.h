/*********************************************************************
 **
 * Module: V3USCDRV
 **
 * File Name: V3uscdrv.h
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

#ifndef _V3USCDRV_H_
#define _V3USCDRV_H_

/*
 * If the global variables are to be instantiated in a specific module
 * then GLOBAL_VARIABLES is define just prior to including this file.
 * The GLOBAL_VARIABLES variable is promptly undefined to prevent other
 * modules from instantiating their global variables.
 * The _GLOBAL_VARIABLES_V3USCDRV_H_ define can then be used to istantiate
 * and global variables.
 * LOCAL_EXTERN is a macro for extern or nothing depending on how this include
 * file is called the variable will be accessible.
 */

#undef LOCAL_EXTERN
#ifdef GLOBAL_VARIABLES
        #undef GLOBAL_VARIABLES
        #define _GLOBAL_VARIABLES_V3USCDRV_H_
        #define LOCAL_EXTERN
#else /* GLOBAL VARIABLES */
        #define LOCAL_EXTERN extern
#endif /* GLOBAL_VARIABLES */

/*********************************************************************
 **
 * Include files that this include file depends on.
 **
 ********************************************************************/

#ifdef _GLOBAL_VARIABLES_V3USCDRV_H_
#include <vtoolsc.h>
#include "pcivxd.h"
#endif

/*********************************************************************
 **
 * Equates
 **
 ********************************************************************/

#define V3USCDRV_Major          0
#define V3USCDRV_Minor          0x01
#define V3USCDRV_ID                     UNDEFINED_DEVICE_ID
#define V3USCDRV_Init_Order     UNDEFINED_INIT_ORDER
#define V3USCDRV_DeviceID       V3USCDRV_ID
                                                                        
/*
 * Version number and string for V3USCDRV
 * Change Version number in two places and above
 */
#define V3USCDRV_VER 002
#define V3USCDRV_VER_STR "V3 Semiconductor (c) 1997-1999 V3USCDRV Version 0.01"

#define VENDORID                (WORD) 0x11b0           /* This is the V3 Vendor ID */
#define DEVICEID                (WORD) 0x0100           //*This is the V3 USC Device ID */

/*
 * I/O Control Codes
 * device type - a unknown device
 * VxD winioctl.h - defines 2048 (0x800) as the base of user define IOCTLs
 */
#define DD_TYPE_FD        FILE_DEVICE_UNKNOWN
#define IOCTL_USC_BASE                            0x800
#define USC_IN                                            0x100
#define USC_OUT                                          0x200

typedef enum
{
        USC_LINEAR_ADDR_UNMAP=             IOCTL_USC_BASE+0x0,
        USC_LINEAR_ADDR_MAP=                     IOCTL_USC_BASE+0x1,
        USC_COUNT_CARDS=                                 IOCTL_USC_BASE+0x2,
        USC_OPEN_BOARD=                           IOCTL_USC_BASE+0x3
} enumUSC_CMD;

typedef enum
{
        USC_DUMMY_IN=                                   IOCTL_USC_BASE+USC_IN+0x0
} enumUSC_IN_CMD;

typedef enum
{
        USC_DUMMY_OUT=                             IOCTL_USC_BASE+USC_OUT+0x0
} enumUSC_OUT_CMD;


#define IOCTL_USC_COUNT_CARDS \
CTL_CODE(DD_TYPE_FD, USC_COUNT_CARDS, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_USC_OPEN \
CTL_CODE(DD_TYPE_FD, USC_OPEN_BOARD, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_USC_LINEAR_ADDR_MAP \
CTL_CODE(DD_TYPE_FD, USC_LINEAR_ADDR_MAP, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_USC_LINEAR_ADDR_UNMAP \
CTL_CODE(DD_TYPE_FD, USC_LINEAR_ADDR_UNMAP, METHOD_NEITHER, FILE_ANY_ACCESS)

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

#ifdef _GLOBAL_VARIABLES_V3USCDRV_H_

CHAR VendorString[] = V3USCDRV_VER_STR;

Begin_VxD_Service_Table(V3USCDRV)
        VxD_Service(V3USCDRV_Get_Version)
End_VxD_Service_Table

/*
 * Device Descriptor Block (DDB) Declaration
 */

Declare_Virtual_Device(V3USCDRV)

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
#endif /* _GLOBAL_VARIABLES_V3USCDRV_H_ */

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

#ifdef _GLOBAL_VARIABLES_V3USCDRV_H_
DWORD _cdecl V3USCDRV_Get_Version();

PVOID MapDevice(PVOID PhysAddress, DWORD SizeInBytes);

VOID UnmapDevice(PVOID LinearAddress, DWORD SizeInBytes);

#endif /* _GLOBAL_VARIABLES_V3USCDRV_H_ */

#endif /* _V3USCDRV_H_ */
