/* configNet.h - network configuration header */

/* Copyright 1984-1997 Wind River Systems, Inc. */

/*
modification history
--------------------
01e,07nov98,dat  SPR 22739, Table entries are now conditional
01d,20nov97,gnn  fixed spr#9555, configurable numRds and numTds
01c,03oct97,gnn  added function prototype for load function
01b,25sep97,gnn  SENS beta feedback fixes
01a,23apr97,map	 written.
*/
 
#ifndef INCnetConfigh
#define INCnetConfigh

#include "vxWorks.h"
#include "end.h"

#define DEC_LOAD_FUNC	dec21x40EndLoad
#define DEC_BUFF_LOAN	1

/* <devAdrs>:<PCIadrs>:<ivec>:<ilevel>:<numRds>:<numTds>:<memBase>:<memSize>:<userFlags> */

#ifdef ULTRA
#   define  DEC_LOAD_STRING "0x81020000:0x80000000:0x09:0x09:-1:-1:-1:0:0x0"
#else
#   define  DEC_LOAD_STRING "0x81020000:0x80000000:0x0a:0x0a:-1:-1:-1:0:0x0"
#endif

IMPORT END_OBJ* DEC_LOAD_FUNC (char*, void*);

END_TBL_ENTRY endDevTbl [] =
{
#ifdef INCLUDE_DC
    { 0, DEC_LOAD_FUNC, DEC_LOAD_STRING, DEC_BUFF_LOAN, NULL, FALSE},
#endif
    { 0, END_TBL_END, NULL, 0, NULL, FALSE},
};

#endif /* INCnetConfigh */
