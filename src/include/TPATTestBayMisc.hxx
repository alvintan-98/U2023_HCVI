//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Anh Luong
// Module: TPATTBDiag.hxx
// Created: Nov 10, 1994
// Description:
//

#ifndef TPATTBDIAG_HXX
#define TPATTBDIAG_HXX

#ifndef RTTS_STUBS_H
#include "rtts_stubs.h"
#endif
//#include "rtls_stubs.h"
#ifndef PRIMITIVES_H
#include "primitives.h"
#endif
#include <string.h>
#include <memory.h>
#include "register_names.h"
#ifndef DIAGDATALOG_HXX
#include <DiagDatalog.hxx>
#endif
#ifndef TESTER_STRUCT_H
#include <tester_struct.h>
#endif
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#include <stdlib.h>
#include <stdio.h>
#include <sys/file.h>
#ifdef PRIVATE
#undef PRIVATE
#endif
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <unistd.h>

#define Base1 0x00000000 //Other Memories
#define Base2 0x00400000 //Registers
#define Base3 0x00800000 //Main Memory

#define STATUS 0x0000
#define VMECON 0x0040
#define ADDRCTR 0x0080
#define ARANGE 0x00C0
#define ABASE 0x0100
#define GEOREG 0x0180
#define VMECON2 0x01C0
#define CYCLE 0x0200
#define TCLK 0x0240
#define OFFSET 0x0280
#define CLOCKSEL 0x0300
#define TRUPADD 0x0340
#define TIMADCTR 0x0380
#define TADMEMCTR 0x0400
#define ID 0x0440

#define STATUSRaw STATUS | Base2
#define VMECONRaw VMECON | Base2
#define ADDRCTRRaw ADDRCTR | Base2
#define ARANGERaw ARANGE | Base2 
#define ABASERaw ABASE | Base2
#define GEOREGRaw GEOREG | Base2
#define VMECON2Raw VMECON2 | Base2
#define CYCLERaw CYCLE | Base2
#define TCLKRaw TCLK | Base2
#define OFFSETRaw OFFSET | Base2
#define CLOCKSELRaw CLOCKSEL | Base2
#define TRUPADDRaw TRUPADD | Base2
#define TIMADCTRRaw TIMADCTR | Base2
#define TADMEMCTRRaw TADMEMCTR | Base2
#define IDRaw ID | Base2

extern int32 TestCounts, FailCounts;
extern int32 Start, Stop;
extern char InfoBuf[256];

extern const char *vme_driver;
extern unsigned int mapped_size;
extern unsigned int offset_mask;
extern unsigned int addr_mask;
extern unsigned int max_addr;
extern void *base_ptr;
extern unsigned int base_offset;
extern unsigned int moving_base; 
extern int driver;

extern int32 AsciiToInt( const char* input ,int Start);
extern void map_in(unsigned int offset);
extern unsigned int * convert_addr(unsigned int offset);
extern void InitTestBoard(boolean Display);
extern unsigned int ReadOneWord(unsigned int offset, boolean Display);
extern void WriteOneWord(unsigned int offset, unsigned int data, boolean Display);
extern void ReadBlockMemory(unsigned int offset, int32 LowLimit, int32 HighLimit, unsigned int ExpData, int32 RdMask, DiagDatalog *ErrorLog);
extern void WriteBlockMemory(unsigned int offset, int32 LowLimit, int32 HighLimit, unsigned int WriteData, int32 WrMask);
extern void Readback(int32 Reg, int32 ExpData, int32 RdBack, DiagDatalog *ErrorLog, boolean Display);
extern void SetUpTimingRegisters( unsigned int offset, int32 Offset, int32 TClock, int32 Cycle, boolean Display);
extern void SetupControlRegisters( int32 Data1, int32 Data2, boolean Display);
extern void ReadBlockMemoryByTrill(int32 LowLimit, int32 HighLimit, unsigned int ExpData, int32 RdMask, DiagDatalog *ErrorLog);
extern void WriteBlockMemoryByTrill(int32 LowLimit, int32 HighLimit, unsigned int WriteData, int32 WrMask);

#endif
