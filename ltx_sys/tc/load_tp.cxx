/*
 *  load_tp.c  -- routine used to load a cadence test program.
 */
/*
 *  This source file is the property of LTX Corporation.
 *             Copyright 1984, LTX Corporation
 */
/*
 *  REVISION HISTORY:
 *
 *   Revision history is intentionally removed,rewrote to support Cadence Engine
 */
#define COMPILER_VER     0x00020003

#include <stdio.h>
#include <string.h>
#include <errno.h>




#include "include/tp.h"


INSTANCE_TBL instance_table;

#define Bstr(b)         ((b) ? "YES" : " NO")

#ifdef DEBUG_ON

#define DUMP_RRT     (debug_proc & 8)

#else

#define DUMP_RRT     (0)

#endif

#define DUMP_PROCTAB        (debug_proc & 16)
#define DUMP_INIT_PGMBLK    (debug_proc &  2)
#define DUMP_MOD_PGMBLK     (debug_proc &  4)

extern BOOL using_sim;

// ZXCV ??
