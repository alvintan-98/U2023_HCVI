/*
 * Copyright 1999 by StepTech, Inc.
 * All rights reserved.
 */

#ifndef	_STBREG_H
#define	_STBREG_H

#pragma ident	"@(#)stbreg.h	1.00	99/12/30 MR"

#include <sys/types.h>
#include <sys/isa_defs.h>

#ifdef	__cplusplus
	extern "C" {
#endif

/* Address Endian Bits */

#define	STB_ADDR_SWAP_HALF_WORDS	4	/* 0x00040000 */
#define	STB_ADDR_SWAP_BYTES			2	/* 0x00020000 */
#define	STB_ADDR_SWAP_BITS			1	/* 0x00010000 */

#define _LITTLE_ENDIAN 1

#ifndef STB_LITTLE_ENDIAN
	#if defined(_LITTLE_ENDIAN) && !defined(_BIG_ENDIAN)
		#define	STB_LITTLE_ENDIAN 1
	#elif defined(_BIG_ENDIAN) && !defined(_LITTLE_ENDIAN)
		#define	STB_LITTLE_ENDIAN 0
	#endif
#endif

/* STEP BUS REGISTERS */

#define STEPPCI_MCSR	0x0F
#define STEPPCI_MWAR	0x09
#define STEPPCI_MWTC	0x0A
#define STEPPCI_MRAR	0x0B
#define STEPPCI_MRTC	0x0C
#define STEPPCI_INTCSR  0x01		/*0x0E AMCC, our offset 4 is Interrupt_Enable_Register*/
#define STEPPCI_INTINFO 0x02		/* offset 8 is Interrupt_Register*/

		/* Command Group */

#define STEPPCI_RESET			0x00
#define STEPPCI_INTREN			0x04
#define STEPPCI_INTRRD			0x08
#define STEPPCI_SEQ_CMD			0x0C
#define STEPPCI_SEQ_ABORT 		0x010
#define STEPPCI_SEQ_STAT		0x014
#define STEPPCI_PH_PROG			0x018

		/* Control Group */

#define STEPPCI_SEQ_ADDR 		0x80	/* Will translate to 0x200 as byte offset */
#define STEPPCI_SEQ_DATA		0x100	/* Will translate to 0x400 as byte offset */
#define STEPPCI_TMR1			0x82	/* Will translate to 0x208 as byte offset */
#define STEPPCI_TMR2			0x83	/* Will translate to 0x20C as byte offset */
#define STEPPCI_SET_TRG  		0x84	/* Will translate to 0x210 as byte offset */
#define STEPPCI_RST_TRG			0x85	/* Will translate to 0x214 as byte offset */
#define STEPPCI_READ_TRG		0x86	/* Will translate to 0x218 */
#define STEPPCI_SET_BOX_MODL_ID	0x87	/* Will translate to 0x21C */

		/* SRAM Group */

#define STEPPCI_SEQ_DATA		0x100	/* Will translate to 0x400 */

		/* Misc. Masks */
#define STEPPCI_DISABLE_ALL_INTS						0x00000000
#define STEPPCI_ENABLE_ALL_INTS							0xFFFFFFFF
#define STEPPCI_NON_BUSMASTERED_INT_ENABLE_MASK			0x00000001
#define STEPPCI_PRESERVE_INTCSR_MASK					0xFFFFFFFE
#define STEPPCI_INT_ENABLE_MASK							0x00030000
#define STEPPCI_MWTC_IS_ZERO							0x00000080

#define STEPPCI_ENABLE_ACCV_INTR        0x00000002
#define STEPPCI_ENABLE_EOSEQ_INTR       0x00000004
#define STEPPCI_ENABLE_SEQTOUT_INTR     0x00000008
#define STEPPCI_ENABLE_T1_INTR          0x00000100
#define STEPPCI_ENABLE_T2_INTR          0x00000200
#define STEPPCI_ENABLE_PIO_A_INTR       0x00008000		/* The bits are shifted right by 1 !!!!! */
#define STEPPCI_ENABLE_PIO_B_INTR       0x00010000
#define STEPPCI_ENABLE_PIO_C_INTR 	    0x00020000
#define STEPPCI_ENABLE_PIO_D_INTR       0x00040000
#define STEPPCI_DISABLE_ACCV_INT        0xFFFFFFFD
#define STEPPCI_DISABLE_EOSEQ_INTR      0xFFFFFFFB
#define STEPPCI_DISABLE_SEQTOUT_INTR    0xFFFFFFF7
#define STEPPCI_DISABLE_T1_INT          0xFFFFFEFF
#define STEPPCI_DISABLE_T2_INT          0xFFFFFDFF
#define STEPPCI_DISABLE_PIO_A_INT       0xFFFEFFFF
#define STEPPCI_DISABLE_PIO_B_INT       0xFFFDFFFF
#define STEPPCI_DISABLE_PIO_C_INT       0xFFFBFFFF
#define STEPPCI_DISABLE_PIO_D_INT       0xFFF7FFFF

#define INT_ALL_INT_CLR                 0xFFFFFFFF
#define INT_ACCV_CLR                    0x00000002
#define INT_EOSEQ_CLR                   0x00000004
#define INT_SEQTOUT_CLR                 0x00000008
#define INT_TIMER_1_CLR                 0x00000100
#define INT_TIMER_2_CLR                 0x00000200
#define INT_PIO_A_CLR                   0x00010000
#define INT_PIO_B_CLR                   0x00020000
#define INT_PIO_C_CLR                   0x00040000
#define INT_PIO_D_CLR                   0x00080000

#define	STB_NONE			0xFFFFFFFF

#ifdef	__cplusplus
}
#endif

#endif	/* !_PVIPREG_H */
