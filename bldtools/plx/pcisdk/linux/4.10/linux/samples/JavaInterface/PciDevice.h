#ifndef _PCI_DEVICE_H
#define _PCI_DEVICE_H

/******************************************************************************
 *
 * File Name:
 *
 *      PciDevice.h
 *
 * Description:
 *
 *      Definitions for PCI functions
 *
 * Revision History:
 *
 *      04-30-02 : PCI SDK v3.50
 *
 ******************************************************************************/


#include "PlxTypes.h"




/*************************************
 *          Definitions
 ************************************/
typedef struct _DEVICE_NODE
{
    DEVICE_LOCATION      Device;                        // Device location information
    U32                  ChipType;                      // PLX Chip type
    U8                   Revision;                      // PLX Chip revision
    BOOLEAN              Flag_IsPlxDevice;              // Flag to specify if this is a PLX device
    BOOLEAN              bSelected;                     // Flag to specify if device is selected
    struct _DEVICE_NODE *pNext;                         // Pointer to next node in device list
} DEVICE_NODE;




/*************************************
 *            Globals
 ************************************/
extern DEVICE_NODE *pDeviceList;




/*************************************
 *            Functions
 ************************************/
void
DeviceListCreate(
    void
    );

void
DeviceListDisplay(
    void
    );

void
DeviceListFree(
    void
    );

void
DevicePropertiesFill(
    DEVICE_NODE *pNode
    );

DEVICE_NODE*
GetDevice(
    U8      index,
    BOOLEAN bPlxOnly
    );




#endif
