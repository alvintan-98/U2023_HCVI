#ifndef vxFudge_h
#define vxFudge_h
/*
 *	vxFudge.h
 *
 *	Copyright 1997, LTX corporation
 *
 *	This file contains definitions required for PowerPc/Vxworks based TMs,
 *		but not used in existing TMs.
 *	TM oriented .h files which don't yet include tm_arch.h will hopefully
 *		pick up the dummy definitions here!
 *
 *	Revision History:
 *              01-03-05        pssm    SPR LTXun14139 - added support to PPMC750
 *		97-12-09	pk	add FUNCPTR (from vxTypesOld.h)
 *		97-11-17	pk	created
 */
/* as of 97-12-31, a new opcode, TM_GET_ARCHITECTURE was added to differentiate the growing
 *	combinations of TM processor types, as well as OS types.
 *
 *	The TM_GET_ARCHITECTURE return daty consists of a TM_ARCH_DATA struct as defined
 *		below
 *
 */

/* define Processor type values */
#define TYPE_TM_PROC_68000	1
#define TYPE_TM_PROC_68010      2
#define TYPE_TM_PROC_68030      3
#define TYPE_TM_PROC_PPC603     4
#define TYPE_TM_PROC_PPC750     5

/* define Processor hardware options */
#define TM_HAS_FPU		1	/* bit 8 */
#define TM_BIG_ENDIAN		0	/* bit 9 */
#define TM_LITTLE_ENDIAN        0x20    /* bit 9 == 1 */

/* define possible Operating System types */
#define TYPE_TM_OS_LTX		1	/* LTX Proprietary TM Operating System */
#define TYPE_TM_OS_VXWORKS	2	/* TM based on Wind River System's vxWorks OS */

#ifndef ASM_H
typedef struct
    {
    unsigned short type;
    unsigned short options;
    unsigned short os;
    } TM_ARCH_DATA;
#endif

#ifndef VXWORKS	/* Just because I'm paranoid doesn't mean they aren't out to get me !! */

#define CBUS_BASE	0x00000000
#define QBUS_BASE_ADRS	0x00000000

#define EIEIO_SYNC	/* turn this off if ! VXWORKS */

typedef int STATUS;

typedef int            (*FUNCPTR) ();     /* ptr to function returning int */
#endif	/* ifndef VXWORKS */
#endif	/* vxFudge_h */








