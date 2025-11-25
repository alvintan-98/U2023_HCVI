////////////////////////////////////////////////////////////////
// File - V3pdclib.h
//
// Library for 'WinDriver for V3 Semiconductor PDC family of devices. 
// The basic idea is to get a handle for the board
// with V3PDC_Open() and use it in the rest of the program
// when calling WD functions.  Call V3PDC_Close() when done.
// 
// Copyright (c) 2003 Jungo Ltd.  http://www.jungo.com
// 
////////////////////////////////////////////////////////////////

#ifndef _PDCLIB_H_
#define _PDCLIB_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Select V3PDCREG.H include file Mode A Little Endian */
#define _V3PDCREG_H_AL_

#include "../../../include/windrvr.h"
#include "v3pdcreg.h"

#define V3PDCLIB_MAJOR 3
#define V3PDCLIB_MINOR 0

typedef struct {
        BYTE Major;
        BYTE Minor;
        BYTE Rfu1;
        BYTE Rfu2;
} VENDOR_API_VER;
    
typedef enum {
    V3PDC_REV_A  = 0,
} V3PDC_REV;

typedef enum
{
    V3PDC_BADDR_MEM_BASE0 = 0,
    V3PDC_BADDR_MEM_BASE1 = 1,
    V3PDC_BADDR_REG_BASE = 2,
    V3PDC_BADDR_PCU_BASE = 3,
    V3PDC_BADDR_ROM_BASE = 4
} V3PDC_BADDR;

typedef enum
{
    V3PDC_MODE_BYTE   = 0,
    V3PDC_MODE_WORD   = 1,
    V3PDC_MODE_DWORD  = 2
} V3PDC_MODE;

enum { V3PDC_RANGE_REG = 0x00000100 };


typedef struct
{
    DWORD dwLocalBase;
    DWORD dwMask;
    DWORD dwBytes;
    DWORD dwAddr;
    DWORD dwAddrDirect;
/*
 * Errata A0-x
 * used to check changing BADDRx values
 */
    DWORD dwPhysAddr;
    BOOL  fIsMemory;
} V3PDC_ADDR_DESC;

typedef struct
{
    HANDLE hWD;
    WD_CARD cardLock;
    WD_INTERRUPT Int;
    WD_PCI_SLOT pciSlot;
    WD_CARD_REGISTER cardReg;
    HANDLE hIntThread;
    V3PDC_ADDR_DESC addrDesc[4];  // Two PCI to local bus apertures
                                  // plus ROM  plus Configuration Mem space 
    BOOL   fUseInt;
    WD_TRANSFER IntTrans[2];
} V3PDC_STRUCT, *V3PDCHANDLE;

typedef struct
{
    DWORD dwCounter;   // number of interrupts received
    DWORD dwLost;      // number of interrupts not yet dealt with
    BOOL fStopped;     // was interrupt disabled during wait
        DWORD dwInterruptStatus; // initial interrupt status
} V3PDC_INTERRUPT;

// options for V3PDC_Open
enum { V3PDC_OPEN_USE_INT =   0x1,
                V3PDC_OPEN_NO_CHECKS = 0x80000000 }; 

// Count number of cards in PCI bus with given VendorID / DeviceID 
// dwVendorID / dwDeviceID -    the VendorID / DeviceID of cards to count
// dwVendorId - PCI Vendor ID to detect. If 0, detects cards from all vendors.
// dwDeviceId - PCI Device ID to detect. If 0, detects all devices.
// if both are '0', counts all PCI cards
DWORD V3PDC_CountCards (DWORD dwVendorID, DWORD dwDeviceID);

// Get version number of vendor's extensions
VENDOR_API_VER V3PDC_GetVersion ();

// Opens a handle to a V3PDC card.  The handle will be used in future calls to the card
// nCardNum - differentiates between cards with same VendorID / DeviceID on the bus (0,1,...)
// dwOptions - 0 if no interrupts needed, or V3PDC_OPEN_USE_INT for use of interrupts in session
// You may use the wildcard option in dwDeviceID / dwVendorID (i.e. use '0') to open all
// cards detected in V3PDC_CountCards (use a loop...)
BOOL V3PDC_Open (V3PDCHANDLE *phV3, DWORD dwVendorID, DWORD dwDeviceID, DWORD nCardNum, DWORD dwOptions);

// must be called when ending session.  Frees handle to card.
void V3PDC_Close (V3PDCHANDLE hV3);

// returns TRUE if addrSpace exists
BOOL V3PDC_IsAddrSpaceActive(V3PDCHANDLE hV3, V3PDC_BADDR addrSpace);

// returns the V3 PDC silicon revision (equates defined in V3PDC_REV)
DWORD V3PDC_GetRevision(V3PDCHANDLE hV3);

// PCI Configuration Cycles
DWORD PCI_ReadBytes(WD_PCI_SLOT pciSlot, DWORD dwOffset, DWORD dwBytes);
void PCI_WriteBytes(WD_PCI_SLOT pciSlot, DWORD dwOffset, DWORD dwBytes, DWORD dwData);

// Read a block of data from card to buffer
// buf - buffer to read data into
// addrSpace - Address space on card to read from 
// dwLocalAddr - offset of address to read, in the address space
// dwBytes - number of bytes to read

// Write a block of data from buffer to card 
// buf - buffer to write data from
// addrSpace - Address space on card to write to
// dwLocalAddr - offset of address to write to, in the address space
// dwBytes - number of bytes to write

// The following functions Read/Write a Byte/Word/DWord to/from an address space on the card
// addrSpace - Address space on card to read to / write from 
// dwOffset - offset of address to read to / write from, in the address space
// data - the data to write.
BYTE V3PDC_ReadSpaceByte (V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset);
void V3PDC_WriteSpaceByte (V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset, BYTE data);
WORD V3PDC_ReadSpaceWord (V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset);
void V3PDC_WriteSpaceWord (V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset, WORD data);
DWORD V3PDC_ReadSpaceDWord (V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset);
void V3PDC_WriteSpaceDWord (V3PDCHANDLE hV3, V3PDC_BADDR addrSpace, DWORD dwOffset, DWORD data);
// Block transfers
void V3PDC_ReadSpaceBlock (V3PDCHANDLE hV3, DWORD dwOffset, PVOID buf, 
                    DWORD dwBytes, V3PDC_BADDR addrSpace);
void V3PDC_WriteSpaceBlock (V3PDCHANDLE hV3, DWORD dwOffset, PVOID buf, 
                     DWORD dwBytes, V3PDC_BADDR addrSpace);

// The following functions Read/Write a Byte/Word/DWord to/from a register
// data - the data to write.
void V3PDC_WriteRegByte (V3PDCHANDLE hV3, DWORD dwReg, BYTE bData);
BYTE V3PDC_ReadRegByte (V3PDCHANDLE hV3, DWORD dwReg);
void V3PDC_WriteRegWord (V3PDCHANDLE hV3, DWORD dwReg, WORD wData);
WORD V3PDC_ReadRegWord (V3PDCHANDLE hV3, DWORD dwReg);
void V3PDC_WriteRegDWord (V3PDCHANDLE hV3, DWORD dwReg, DWORD dwData);
DWORD V3PDC_ReadRegDWord (V3PDCHANDLE hV3, DWORD dwReg);

// Vendor Specific Version 1.x
// Initializes the WD_DMA structure (see windrvr.h) and allocates a contiguous buffer
BOOL V3PDC_DMAOpen(V3PDCHANDLE hV3, WD_DMA *pDMA, DWORD dwBytes);

// Frees the DMA handle, and frees the allocated contiguous buffer
void V3PDC_DMAClose(V3PDCHANDLE hV3, WD_DMA *pDMA);

// Vendor Specific Version 1.x
// Interrupts
BOOL V3PDC_IntEnable(V3PDCHANDLE hV3);
void V3PDC_IntDisable(V3PDCHANDLE hV3);
void V3PDC_IntWait(V3PDCHANDLE hV3, V3PDC_INTERRUPT *intResult);

#ifdef __cplusplus
}
#endif

#endif
