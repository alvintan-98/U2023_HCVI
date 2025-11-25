#ifndef cbusInterface_h
#define cbusInterface_h

/*
 *  cbusInterface.h
 *
 *  Copyright 2000, LTX Corporation
 *
 *  Prototype header file for cbusInterface.c
 *
 *  Revision History:
 *
 *    04-08-11  pk    SPR LTXun19497 - add qSpanInit() prototype
 *    01-07-06  pssm  SPR LTXun16424 - added 'transferQBus2PCI32' prototype
 *                                   - added 'qspanRead' and 'qspanWrite' prototypes
 *                                   - removed 'mapPCI2QBus32' prototype
 *    01-06-12  pssm  SPR LTXun16929 - added routine 'mapPCI2QBus32' prototype
 *    00-12-01  pssm  SPR LTXun14139 - created from 'cbusLoad.h'
 *
 */

#ifdef _LTX_CXX
extern "C"
{
#endif

#ifdef LTX_STD_H /* verify if can use LTX definitions */

#include "include/cbus_if.h"
#include "include/tm_rom.h"

IMPORT (cbusInterface.c) LWORD _cpu2cbus16;
IMPORT (cbusInterface.c) LWORD _cpu2cbus32;
IMPORT (cbusInterface.c) LWORD _cbus2cpu;
IMPORT (cbusInterface.c) LWORD _processorBoard;

IMPORT (cbusInterface.c) VOID transferQBus2PCI32 (LWORD *cpuDestAddr, LWORD *cpuSrcAddr, LWORD size);
IMPORT (cbusInterface.c) VOID qspanWrite (LWORD reg, LWORD value);
IMPORT (cbusInterface.c) LWORD qspanRead (LWORD reg);
IMPORT (cbusInterface.c) Gb *cbusGetGbPtr (VOID);
IMPORT (cbusInterface.c) VOID clrCbusCmd (VOID);
IMPORT (cbusInterface.c) STATUS cbusInit (VOID);
IMPORT (cbusInterface.c) int loadLTXdriver (VOID);
IMPORT (cbusInterface.c) STATUS waitTc (INT timeout); /* WAIT_FOREVER, NO_WAIT or number of ticks */
IMPORT (cbusInterface.c) STATUS qSpanInit (VOID);

#else LTX_STD_H /* no, use standard definition (compatible with VxWorks) */

IMPORT unsigned long _cpu2cbus16;
IMPORT unsigned long _cpu2cbus32;
IMPORT unsigned long _cbus2cpu;
IMPORT unsigned long _processorBoard;

IMPORT STATUS cbusInit (VOID);
IMPORT STATUS qSpanInit (VOID);
IMPORT int loadLTXdriver (VOID);

#endif LTX_STD_H

#ifdef _LTX_CXX
}
#endif

#endif  /* cbusInterface_h */
