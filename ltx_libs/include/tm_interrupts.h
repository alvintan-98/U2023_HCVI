/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  TM_INTERRUPTS.H --  contains structures for generic TM's
 *
 * Revision: 
 *
 *  10/05/94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.
 *  12-14-87    JEZ     created.
 */
#ifndef TM_INTERRUPTS_H
#define TM_INTERRUPTS_H

#include "include/ltx_std.h"

/*-----  Interrupt vector structure -----*/



typedef struct
    {
    LWORD h1 ALIGN_WORD;           /*  64  0x100 */
    LWORD h2 ALIGN_WORD;           /*  65  0x104 */
    LWORD h3 ALIGN_WORD;           /*  66  0x108 */
    LWORD h4 ALIGN_WORD;           /*  67  0x10C */
    LWORD timer ALIGN_WORD;        /*  68  0x110 */
    LWORD irq1 ALIGN_WORD;         /*  69  0x114 */
    LWORD irq2 ALIGN_WORD;         /*  6A  0x118 */
    LWORD irq3 ALIGN_WORD;         /*  6B  0x11C */
    }TM_VECTOR_SET;



#endif
