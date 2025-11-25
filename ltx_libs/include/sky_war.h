/*
 *  sky_war.h   --  Header file containing LTX Sky Warrior interface definitions.
 *
 *  Revision History:
 *
 *  92-01-09    jfs     ANSI Conversion.
 *  14-Dec-89   MDC     Changed all references to defined constants from
 *                      warequ.h to be machine-><field_name>
 *  04-06-89    FLB     Original file adapted from that of warrior.h
 */
/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1988, LTX Corporation, Westwood, MA.
 */

#ifndef SKY_WAR_H
#define SKY_WAR_H

#ifdef _LTX_CXX
    extern "C" {
#endif

/* types of microcode entries */
#define UCODE   'P'
#define DATA    'D'
#define SKIP    'S'
#define COMMENT 'C'     /* a comment actually requires 3 C's seperated by spaces */
#define BUCODE  'W'     /* beginning of microcode */
#define EUCODE  'X'     /* end of microcode */

#undef SKY_MICROCODE

#define SKY_MICROCODE struct sky_microcod
SKY_MICROCODE
    {
    WORD    type;   /* of microcode entry */
    WORD    addr;
    LWORD   data;
    };

#ifdef TCOS
#define PUT_DATA(buf, error)  *(WORD *)machine->VP_DATADR = (buf)->addr; \
                            *(LWORD *)machine->VP_DATMEM = (buf)->data; \
                            (error) = (*(LWORD *)machine->VP_DATMEM != (buf)->data);

#define PUT_CODE(buf, error)  *(WORD *)machine->VP_PRGADR = (buf)->addr; \
                            *(LWORD *)machine->VP_PRGMEM = (buf)->data; \
                            (error) = (*(LWORD *)machine->VP_PRGMEM != (buf)->data);
#else /* SIM */
#define PUT_DATA(buf, error) {};
#define PUT_CODE(buf, error) {};
#endif

    /*********************************************************************************/
    /* definitions extracted from Sky's warrior.h file to make war_reg.h work at LTX */
    /*********************************************************************************/

/*
 *  define the operating systems that we support
 */
#define  SUNOS	1
#define  VMSOS  2
#define  RTUOS  3
#define  ELNOS  4
#define  SYS5   5
#define  PSOSOS 6
#define  ULTRIX 99

#define  LTX    999     /* FLB 04-07-89 */
/*
 *  Define the board types.
 */
#define  WARVME 1
#define  WARAQ  2

/*
 *  Define the data type that the Warrior supports.
 */
#define  IEEEHOST   1
#define  DECGHOST   2

/*
 *  Define the transfers allowed over the host bus.
 */
#define  BIT32XFER  1
#define  BIT16XFER  2

/*
 *  Define the languages that are supported.
 */
#define  UNIXC	 1
#define  VAX11C  2

/*
 *  Define the System Base.
 */
#define OS  LTX
#ifdef SUN4	    /* For the Sun Microsystems */
#define OS 	SUNOS  	        /* This is for Sun4's */
#endif  /* the remainder was before this endif      FLB */

#define LANG   	UNIXC  	    /* Standard C complier */
#define BOARD   WARVME 	    /* This is a VME type board. */
#define WDATA  	IEEEHOST   	/* Using IEEE data types */
#define XFERS  	BIT32XFER  	/* 32 bit i/o transfers */
#define VSB_16B     1  	    /* VSB can't do 16 bit transfers */
#define MAXWAR      1  	    /* Maximum number of Warriors (keep even) {was 4 FLB} */

#ifdef _LTX_CXX
    }
#endif

#endif /* SKY_WAR_H */

