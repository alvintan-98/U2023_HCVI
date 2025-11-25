////////////////////////////////////////////////////////////////
// File - V3usclib.h
//
// Library for 'WinDriver for V3 Semiconductor USC family of devices. 
// The basic idea is to get a handle for the board
// with V3USC_Open() and use it in the rest of the program
// when calling WD functions.  Call V3USC_Close() when done.
// 
// Copyright (c) 2003 Jungo Ltd.  http://www.jungo.com
// 
////////////////////////////////////////////////////////////////

#ifndef _USCLIB_H_
#define _USCLIB_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "..\..\..\include\windrvr.h"
/* Select V3USCREG.H include file Mode A Little Endian */
#define _V3USCREG_H_AL_

#include "v3uscreg.h"

#define V3USCLIB_MAJOR 3
#define V3USCLIB_MINOR 0

typedef struct {
        BYTE Major;
        BYTE Minor;
        BYTE Rfu1;
        BYTE Rfu2;
} VENDOR_API_VER;
    
/*
 * Removed stepping enum to v3uscreg.h
 */
typedef enum
{
    V3USC_BADDR_I2O_BASE = 0,
    V3USC_BADDR_MEM_BASE = 1,
    V3USC_BADDR_REG_BASE = 2,
    V3USC_BADDR_PCU_BASE = 3,
    V3USC_BADDR_ROM_BASE = 4
} V3USC_BADDR;

typedef enum
{
    V3USC_MODE_BYTE   = 0,
    V3USC_MODE_WORD   = 1,
    V3USC_MODE_DWORD  = 2
} V3USC_MODE;

enum { V3USC_RANGE_REG = 0x00000200 };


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
} V3USC_ADDR_DESC;

typedef struct
{
    HANDLE hWD;
    WD_CARD cardLock;
    WD_INTERRUPT Int;
    WD_PCI_SLOT pciSlot;
    WD_CARD_REGISTER cardReg;
    HANDLE hIntThread;
    V3USC_ADDR_DESC addrDesc[4];  // Two PCI to local bus apertures
                                  // plus ROM  plus Configuration Mem space 
    BOOL   fUseInt;
        BYTE   RevID;
    WD_TRANSFER IntTrans[2];
} V3USC_STRUCT, *V3USCHANDLE;

typedef struct
{
    DWORD dwCounter;   // number of interrupts received
    DWORD dwLost;      // number of interrupts not yet dealt with
    BOOL fStopped;     // was interrupt disabled during wait
        DWORD dwInterruptStatus; // initial interrupt status
} V3USC_INTERRUPT;

// options for V3USC_Open
enum { V3USC_OPEN_USE_INT =   0x1,
                V3USC_OPEN_NO_CHECKS = 0x80000000 }; 

// Count number of cards in PCI bus with given VendorID / DeviceID 
// dwVendorID / dwDeviceID -    the VendorID / DeviceID of cards to count
// dwVendorId - PCI Vendor ID to detect. If 0, detects cards from all vendors.
// dwDeviceId - PCI Device ID to detect. If 0, detects all devices.
// if both are '0', counts all PCI cards
DWORD V3USC_CountCards (DWORD dwVendorID, DWORD dwDeviceID);

// Get version number of vendor's extensions
VENDOR_API_VER V3USC_GetVersion ();

// Opens a handle to a V3USC card.  The handle will be used in future calls to the card
// nCardNum - differentiates between cards with same VendorID / DeviceID on the bus (0,1,...)
// dwOptions - 0 if no interrupts needed, or V3USC_OPEN_USE_INT for use of interrupts in session
// You may use the wildcard option in dwDeviceID / dwVendorID (i.e. use '0') to open all
// cards detected in V3USC_CountCards (use a loop...)
BOOL V3USC_Open (V3USCHANDLE *phV3, DWORD dwVendorID, DWORD dwDeviceID, DWORD nCardNum, DWORD dwOptions);

// must be called when ending session.  Frees handle to card.
void V3USC_Close (V3USCHANDLE hV3);

// returns TRUE if addrSpace exists
BOOL V3USC_IsAddrSpaceActive(V3USCHANDLE hV3, V3USC_BADDR addrSpace);

// returns the V3 USC silicon revision (equates defined in V3USC_REV)
DWORD V3USC_GetRevision(V3USCHANDLE hV3);

// returns the V3 USC silicon revision (equates defined in V3USC_REV)
// used for initial RevID definition on any USC device
DWORD V3USC_GetConfigRevision(V3USCHANDLE hV3);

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
BYTE V3USC_ReadSpaceByte (V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset);
void V3USC_WriteSpaceByte (V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset, BYTE data);
WORD V3USC_ReadSpaceWord (V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset);
void V3USC_WriteSpaceWord (V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset, WORD data);
DWORD V3USC_ReadSpaceDWord (V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset);
void V3USC_WriteSpaceDWord (V3USCHANDLE hV3, V3USC_BADDR addrSpace, DWORD dwOffset, DWORD data);
// Block transfers
void V3USC_ReadSpaceBlock (V3USCHANDLE hV3, DWORD dwOffset, PVOID buf, 
                    DWORD dwBytes, V3USC_BADDR addrSpace);
void V3USC_WriteSpaceBlock (V3USCHANDLE hV3, DWORD dwOffset, PVOID buf, 
                     DWORD dwBytes, V3USC_BADDR addrSpace);

// The following functions Read/Write a Byte/Word/DWord to/from a register
// data - the data to write.
void V3USC_WriteRegByte (V3USCHANDLE hV3, DWORD dwReg, BYTE bData);
BYTE V3USC_ReadRegByte (V3USCHANDLE hV3, DWORD dwReg);
void V3USC_WriteRegWord (V3USCHANDLE hV3, DWORD dwReg, WORD wData);
WORD V3USC_ReadRegWord (V3USCHANDLE hV3, DWORD dwReg);
void V3USC_WriteRegDWord (V3USCHANDLE hV3, DWORD dwReg, DWORD dwData);
DWORD V3USC_ReadRegDWord (V3USCHANDLE hV3, DWORD dwReg);

// Vendor Specific Version 1.x
// Initializes the WD_DMA structure (see windrvr.h) and allocates a contiguous buffer
BOOL V3USC_DMAOpen(V3USCHANDLE hV3, WD_DMA *pDMA, DWORD dwBytes);

// Frees the DMA handle, and frees the allocated contiguous buffer
void V3USC_DMAClose(V3USCHANDLE hV3, WD_DMA *pDMA);

// Vendor Specific Version 1.x
// Interrupts
BOOL V3USC_IntEnable(V3USCHANDLE hV3);
void V3USC_IntDisable(V3USCHANDLE hV3);
void V3USC_IntWait(V3USCHANDLE hV3, V3USC_INTERRUPT *intResult);

#ifdef __cplusplus
}
#endif

#endif
