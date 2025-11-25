////////////////////////////////////////////////////////////////
// File - V3pbclib.h
//
// Library for 'WinDriver for V3 Semiconductor PBC family of devices. 
// The basic idea is to get a handle for the board
// with V3PBC_Open() and use it in the rest of the program
// when calling WD functions.  Call V3PBC_Close() when done.
// 
// Copyright (c) 2003 Jungo Ltd.  http://www.jungo.com
// 
////////////////////////////////////////////////////////////////

#ifndef _PBCLIB_H_
#define _PBCLIB_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Select V3PBCREG.H include file Mode A Little Endian */
#define _V3PBCREG_H_AL_

#include "..\..\..\include\windrvr.h"
#include "v3pbcreg.h"

#define V3PBCLIB_MAJOR 4
#define V3PBCLIB_MINOR 0

typedef struct {
        BYTE Major;
        BYTE Minor;
        BYTE Rfu1;
        BYTE Rfu2;
} VENDOR_API_VER;
    
typedef enum {
    V3PBC_REV_A  = 0,
    V3PBC_REV_B0 = 1,
    V3PBC_REV_B1 = 2,
    V3PBC_REV_B3 = 3,
} V3PBC_REV;

typedef enum {
    V3EBC_REV_A0  = 4,
    V3EBC_REV_A1  = 5,  
} V3EPC_REV;

typedef enum
{
    V3PBC_ADDR_IO_BASE = 0,
    V3PBC_ADDR_BASE0   = 1,
    V3PBC_ADDR_BASE1   = 2,
    V3PBC_ADDR_ROM     = 3
} V3PBC_ADDR;

typedef enum
{
    V3PBC_MODE_BYTE   = 0,
    V3PBC_MODE_WORD   = 1,
    V3PBC_MODE_DWORD  = 2
} V3PBC_MODE;

enum { V3PBC_RANGE_REG = 0x00000100 };


typedef struct
{
    DWORD dwLocalBase;
    DWORD dwMask;
    DWORD dwBytes;
    DWORD dwAddr;
    DWORD dwAddrDirect;
    BOOL  fIsMemory;
} V3PBC_ADDR_DESC;

typedef struct
{
    HANDLE hWD;
    WD_CARD cardLock;
    WD_INTERRUPT Int;
    WD_PCI_SLOT pciSlot;
    WD_CARD_REGISTER cardReg;
    HANDLE hIntThread;
    V3PBC_ADDR_DESC addrDesc[4];  // Two PCI to local bus apertures
                                  // plus ROM  plus Configuration Mem space 
    BOOL   fUseInt;
    WD_TRANSFER IntTrans[2];
    DWORD       dwReg_PCI_MAP0;
} V3PBC_STRUCT, *V3PBCHANDLE;

typedef struct
{
    DWORD dwCounter;   // number of interrupts received
    DWORD dwLost;      // number of interrupts not yet dealt with
    BOOL  fStopped;    // was interrupt disabled during wait
        DWORD dwInterruptStatus;
} V3PBC_INTERRUPT;

#if 0
typedef struct _dma_dscr
{
        DWORD dwDmaPciAddr;                     // Next DMA_PCI_ADDRx value
        DWORD dwDmaLocalAddr;           // Next DMA_LOCAL_ADDRx value
        union _dma_ctrl {
                DWORD dwDmaCtrlLen;             // Next DMA_CSRx Next DMA_LENGTHx value
                struct _bitfields {
                        int Len  : 24;
                        int Ctrl : 8;
                } dclr;
        };
        DWORD dwDmaCtlbAddr;    // Next DMA_CTLB_ADDRx value
} PBC_DMA_DSCR, *pPBC_DMA_DSCR;

#define PBC_DMA_DSCR_SET_CTRL(p,v) (((pPBC_DMA_DSCR)p)->dclr.Ctrl = v)
#define PBC_DMA_DSCR_SET_LEN(p,v)  (((pPBC_DMA_DSCR)p)->dclr.Len = v)
#endif

typedef enum
{
    V3_DMA_0 = 0,
    V3_DMA_1 = 1
} V3_DMA_CHANNEL;

// options for V3PBC_Open
enum { V3PBC_OPEN_USE_INT =   0x1,
                V3PBC_OPEN_NO_CHECKS = 0x80000000 }; 

// Count number of cards in PCI bus with given VendorID / DeviceID 
// dwVendorID / dwDeviceID -    the VendorID / DeviceID of cards to count
// dwVendorId - PCI Vendor ID to detect. If 0, detects cards from all vendors.
// dwDeviceId - PCI Device ID to detect. If 0, detects all devices.
// if both are '0', counts all PCI cards
DWORD V3PBC_CountCards (DWORD dwVendorID, DWORD dwDeviceID);

// Get version number of vendor's extensions
VENDOR_API_VER V3PBC_GetVersion ();

// Opens a handle to a V3PBC card.  The handle will be used in future calls to the card
// nCardNum - differentiates between cards with same VendorID / DeviceID on the bus (0,1,...)
// dwOptions - 0 if no interrupts needed, or V3PBC_OPEN_USE_INT for use of interrupts in session
// You may use the wildcard option in dwDeviceID / dwVendorID (i.e. use '0') to open all
// cards detected in V3PBC_CountCards (use a loop...)
BOOL V3PBC_Open (V3PBCHANDLE *phV3, DWORD dwVendorID, DWORD dwDeviceID, DWORD nCardNum, DWORD dwOptions);

// must be called when ending session.  Frees handle to card.
void V3PBC_Close (V3PBCHANDLE hV3);

// returns TRUE if addrSpace exists
BOOL V3PBC_IsAddrSpaceActive(V3PBCHANDLE hV3, V3PBC_ADDR addrSpace);

// returns the V3 PBC silicon revision (equates defined in V3PBC_REV)
DWORD V3PBC_GetRevision(V3PBCHANDLE hV3);

// Core Functions Version 5.x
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
BYTE V3PBC_ReadSpaceByte (V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset);
void V3PBC_WriteSpaceByte (V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset, BYTE data);
WORD V3PBC_ReadSpaceWord (V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset);
void V3PBC_WriteSpaceWord (V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset, WORD data);
DWORD V3PBC_ReadSpaceDWord (V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset);
void V3PBC_WriteSpaceDWord (V3PBCHANDLE hV3, V3PBC_ADDR addrSpace, DWORD dwOffset, DWORD data);
// Block transfers
void V3PBC_ReadSpaceBlock (V3PBCHANDLE hV3, DWORD dwOffset, PVOID buf, 
                    DWORD dwBytes, V3PBC_ADDR addrSpace);
void V3PBC_WriteSpaceBlock (V3PBCHANDLE hV3, DWORD dwOffset, PVOID buf, 
                     DWORD dwBytes, V3PBC_ADDR addrSpace);

// The following functions Read/Write a Byte/Word/DWord to/from a register
// data - the data to write.
void V3PBC_WriteRegByte (V3PBCHANDLE hV3, DWORD dwReg, BYTE bData);
BYTE V3PBC_ReadRegByte (V3PBCHANDLE hV3, DWORD dwReg);
void V3PBC_WriteRegWord (V3PBCHANDLE hV3, DWORD dwReg, WORD wData);
WORD V3PBC_ReadRegWord (V3PBCHANDLE hV3, DWORD dwReg);
void V3PBC_WriteRegDWord (V3PBCHANDLE hV3, DWORD dwReg, DWORD dwData);
DWORD V3PBC_ReadRegDWord (V3PBCHANDLE hV3, DWORD dwReg);

// Initializes the WD_DMA structure (see windrvr.h) and allocates a contiguous buffer
BOOL V3PBC_DMAOpen(V3PBCHANDLE hV3, WD_DMA *pDMA, DWORD dwBytes);

// Frees the DMA handle, and frees the allocated contiguous buffer
void V3PBC_DMAClose(V3PBCHANDLE hV3, WD_DMA *pDMA);

// Start DMA to/from card.
// pDMA - initialized with V3PBC_DMAOpen
// fRead - TRUE: read from card to buffer.  FALSE: write from buffer to card
// fBlocking - TRUE: wait until DMA is done
// dwBytes - number of bytes to transfer (must be a multiple of 4)
// dwOffset - offset in DMA buffer to read to / write from.
// dwLocalAddr - local address on card to write to / read from
BOOL V3PBC_DMAStart(V3PBCHANDLE hV3, V3_DMA_CHANNEL dmaChannel, WD_DMA *pDMA, BOOL fRead,
    BOOL fBlocking, DWORD dwBytes, DWORD dwOffset, DWORD dwLocalAddr);

// Start DMA to/from card.
// pDMA - initialized with V3PBC_DMAOpen
// fRead - TRUE: read from card to buffer.  FALSE: write from buffer to card
// fBlocking - TRUE: wait until DMA is done
// dwBytes - number of bytes to transfer (must be a multiple of 4)
// dwOffset - offset in DMA buffer to read to / write from.
// dwLocalAddr - local address on card to write to / read from
// dwLocalAddrDscr - address of the first buffer descriptor in DMA chan mode
BOOL V3PBC_DMAStartChain(V3PBCHANDLE hV3, V3_DMA_CHANNEL dmaChannel, WD_DMA *pDMA, BOOL fRead,
    BOOL fBlocking, DWORD dwBytes, DWORD dwOffset, DWORD dwLocalAddr, DWORD dwLocalAddrDscr);


// Used to test if DMA is done. (Use when V3PBC_DMAStart was called with fBlocking==FALSE) 
BOOL V3PBC_DMAIsDone(V3PBCHANDLE hV3, V3_DMA_CHANNEL dmaChannel);

// Vendor Specific Version 3.x
// Interrupts
BOOL V3PBC_IntEnable(V3PBCHANDLE hV3);
void V3PBC_IntDisable(V3PBCHANDLE hV3);
void V3PBC_IntWait(V3PBCHANDLE hV3, V3PBC_INTERRUPT *intResult);

#ifdef __cplusplus
}
#endif

#endif
