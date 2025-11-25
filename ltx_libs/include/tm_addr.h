/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987-1994, LTX Corporation
 *
 *  Assumes :
 *
 *      "include/cbus_if.h"
 *
 *  TM_ADDR.H -- controller addresses & CBUS interface functions
 *                   for generic TM's
 *
 *  Revision History:
 *
 *  98-04-10	pk	fix SET_DMA macro
 *  98-01-09	pk      add CBUS_FIFO data length definitions
 *  97-12-31    pk      add PPC based ans_fifo registers
 *  97-12-18    pk      add new PowerPC registers used to write data to the Cbus
 *  97-11-17	pk	include vxFudge.h if we haven't included tm_arch.h (until all
 *				TM code includes tm_arch.h, we need this
 *  97-11-04	pk	add read access version of the DMA counter @ BASE + 0x40
 *  10-05-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.
 *  03-20-92    FLB     Added conditional include of tm_sim_lib.ph because a need for
 *                          it is hidden in macros defined herein.
 *  11-05-91    tga     Deleted IMPORT references - now included in .ph
 *                          files as part of ANSIfication.
 *  05-27-88    DST     Fixed ADD_HANDSHAKE macro, added 
 *                          RD_STATUS_ADR definition
 *  05-18-88    pbr     Removed '#define CLR_A_RESET_ADR 0xC0000E',
 *                          definded in 'tm_alarms.h' or 'tm_sys_alarms.h'.
 *  01-20-88    JEZ     added ADD_HANDSHAKE.
 *  10-02-87    DST     added "Assumes:" and moved definition
 *                          of CBUS_REGS here from TM_UTIL.H
 *  07-29-87    DAW     update cbus macro defs
 *  06-17-87    DAW     changed CMD_REG_CLR to CMD_REG_CLR()
 *  06-11-87    DAW     rename, move to tm_util subsystem
 */

#ifndef TM_ADDR_H
#define TM_ADDR_H

#ifndef TM_ARCH_H
#include "include/vxFudge.h"
#endif

#ifdef SIM
#include <util/ltx_trans_path.h>
#include "include/tm_sim_lib.ph"
#endif

/*-----  CBUS Interface Register definitions  -----*/

/* structure for tc <-> tm communication for the simulator
 */


typedef struct
    {
    WORD    dma_hi ALIGN_WORD;       	/* 0x0  */
    WORD    dma_low ALIGN_WORD;       	/* 0x2  */
    WORD    hs ALIGN_WORD;       	/* 0x4  */
    WORD    command ALIGN_WORD;       	/* 0x6  */
    WORD    clr_command ALIGN_WORD;	/* 0x8  */
    WORD    tm_status ALIGN_WORD;       /* 0xa  */
    WORD    rd_status ALIGN_WORD;       /* 0xc  */
    WORD    rst_al_clr ALIGN_WORD;      /* 0xe  */
    WORD    set_alarm ALIGN_WORD;       /* 0x10 */    
    WORD    clr_alarm ALIGN_WORD;       /* 0x12 */    
    WORD    rd_alarm ALIGN_WORD;       	/* 0x14 */
	
#ifdef VXWORKS
    WORD    spares1[13] 	ALIGN_WORD;	/* save some space ( 0x16 -> 0x2E) */
    WORD    wr_ans_fifo 	ALIGN_WORD;     /* 0x30 (added for PPC) */
    WORD    clr_ans_fifo 	ALIGN_WORD;     /* 0x32 (added for PPC) */
    WORD    ans_fifo_threshold 	ALIGN_WORD;     /* 0x34 (added for PPC) */
    WORD    spares2[4] 		ALIGN_WORD;     /* save some more space (0x38 -> 0x3E) */
    WORD    rd_dma_hi_adr 	ALIGN_WORD;	/* 0x40 (added for PPC) */
    WORD    rd_dma_lo_adr 	ALIGN_WORD;	/* 0x42 (added for PPC) */
    WORD    rd_ans_fifo_sts 	ALIGN_WORD;     /* 0x44 (added for PPC) */  
#endif	/* VXWORKS */
	
    } CBUS_REGS;         



/*-----  CBUS interface addresses  -----*/

/* VECTOR_DATA, START_OF_RAM, and END_OF_RAM valid only for 68XX0 */
#define VECTOR_DATA     0x400

#define START_OF_RAM    0x7C00
#define END_OF_RAM      0x400000

#ifndef  SIM

#define CLR_CMD_ADR     	(0xC00008 | CBUS_BASE)
#define COMMAND_ADR     	(0xC00006 | CBUS_BASE)
#define DMA_HI_ADR      	(0xC00000 | CBUS_BASE)
#define DMA_LO_ADR      	(0xC00002 | CBUS_BASE)
#define HANDSHAKE_ADR   	(0xC00004 | CBUS_BASE)
#define STATUS_ADR      	(0xC0000A | CBUS_BASE)
#define RD_STATUS_ADR   	(0xC0000C | CBUS_BASE)

/* new PowerPC cbus read / write registers */
#define CBUS_ANS_FIFO_REG	(0xC00030 | CBUS_BASE)
#define CLR_CBUS_ANS_FIFO	(0xC00032 | CBUS_BASE)
#define CBUS_ANS_FIFO_THRESHOLD	(0xC00034 | CBUS_BASE)

#define RD_DMA_HI_ADR		(0xC00040 | CBUS_BASE)
#define RD_DMA_LO_ADR		(0xC00042 | CBUS_BASE)
#define ANS_FIFO_STATUS		(0xC00044 | CBUS_BASE)

#define CMD_REG_CLR_VAL 1;

#else	/* ifndef SIM */

#define CLR_CMD_ADR     (&cbus_regs.clr_command)
#define COMMAND_ADR     (&cbus_regs.command)
#define DMA_HI_ADR      (&cbus_regs.dma_hi)
#define DMA_LO_ADR      (&cbus_regs.dma_lo)
#define HANDSHAKE_ADR   (&cbus_regs.hs)
#define STATUS_ADR      (&cbus_regs.tm_status)
#define RD_STATUS_ADR   (&cbus_regs.rd_status)

/* new PowerPC cbus read / write registers */
#define CBUS_ANS_FIFO_REG 	(&cbus_regs.wr_ans_fifo)
#define CLR_CBUS_ANS_FIFO 	(&cbus_regs.rd_ans_fifo)
#define CBUS_ANS_FIFO_THRESHOLD	(&cbus_regs.clr_ans_fifo)

#define RD_DMA_HI_ADR		(&cbus_regs.rd_dma_hi_adr)
#define RD_DMA_LO_ADR		(&cbus_regs.rd_dma_lo_adr)
#define ANS_FIFO_STATUS		(&cbus_regs.rd_ans_fifo_sts)

#define CMD_REG_CLR_VAL 0;

#endif	/* ifndef SIM */

/* bit definitions for ANS_FIFO_STATUS register */
#define ANS_FIFO_FULL		0x0200
#define ANS_FIFO_EMPTY		0x0400
#define ANS_FIFO_THRESHOLD	0x8000	/* this bit will go true when read fifo has the # of words
					 * in it that is set in the threshold register (0x0c00034)
					 */
/* bit masks for Answer fifo threshold register */
#define ANS_FIFO_THRESHOLD_RANGE	0x00ff

#define HOLD_DMA_CTR    0x01000000


/*-----  CBUS interface function macros  -----*/ 
                        
/* use COMMAND_RCVD macro:    when polling for a command and      */
/* use GET_COMMAND () macro:  when reading a command from         */
/*                            the command register.  This macro   */
/*                            also clears the sw shadow handshake */
/*                            register.  The user SHOULD NOT set  */
/*                            any handshake bits between these    */
/*                            macro calls.                        */
#ifdef VXWORKS
#define COMMAND_RCVD

#define GET_COMMAND(dest)            \
    {                                \
    (dest) = gb->cmd_cpy;	     \
    }

#elif !defined(SIM)

#define COMMAND_RCVD        *(WORD *)(COMMAND_ADR)

#define GET_COMMAND(dest)            \
    {                                \
    (dest) = *(WORD *)(COMMAND_ADR); \
    gb->tm_hs = 0;                   \
    }

#else

#define COMMAND_RCVD        (wait_ebus_cmd ())
          
#define GET_COMMAND(dest)          \
    {                              \
    (dest) = cbus_regs.command;    \
    }

#endif

#ifdef VXWORKS

#define CMD_REG_CLR()		clrCbusCmd();

#else	/* VXWORKS */

#define CMD_REG_CLR()       *(WORD *)(CLR_CMD_ADR) = CMD_REG_CLR_VAL;

#endif	/* VXWORKS */



/*-----  CBUS Macro definitions  -----*/

#define ADD_STATUS(val)                     \
    {                                       \
    gb->tm_state        |= (val);           \
    *(WORD *)STATUS_ADR  = gb->tm_state;    \
    EIEIO_SYNC; \
    SIM_( send_sts () );                    \
    }

#define DEL_STATUS(val)                     \
    {                                       \
    gb->tm_state        &= ~(val);          \
    *(WORD *)STATUS_ADR  = gb->tm_state;    \
    EIEIO_SYNC; \
    SIM_( send_sts () );                    \
    }

#define REM_STATUS(val)                     \
    {                                       \
    gb->tm_state       &= ~(val);           \
    SIM_( send_sts () );                    \
    }

#define SET_STATUS(val)                     \
    {                                       \
    gb->tm_state        = (val);            \
    *(WORD *)STATUS_ADR = gb->tm_state;     \
    EIEIO_SYNC; \
    SIM_( send_sts () );                    \
    }

#ifdef PRPMC800

#if PK_OBSOLETE
   #define SET_DMA(val)                              \
    {                                             \
    *(LWORD *)DMA_HI_ADR = ((LWORD)((((LWORD) (val)) & 0x0FFFFFFF) | PCI2CPU_START | QBUS_BASE_ADRS)) >> 1; EIEIO_SYNC;  \
    }  
#else /* PK_OBSOLETE */
#define SET_DMA(val)        \
    {                       \
    *(LWORD *)DMA_HI_ADR = ((LWORD)(((LWORD) (val)) | PCI2CPU_START | QBUS_BASE_ADRS)) >> 1; EIEIO_SYNC;  \
    }
#endif /* PK_OBSOLETE */

#else /* PRPMC800 */
#define SET_DMA(val)                              \
    {                                             \
    *(LWORD *)DMA_HI_ADR = ((LWORD)((LWORD) (val) | QBUS_BASE_ADRS)) >> 1; EIEIO_SYNC;  \
    }
#endif /* PRPMC800 */

#define GET_DMA_ADR()   (*(LWORD *)RD_DMA_HI_ADR)

#define SET_HANDSHAKE(val)                  \
    {                                       \
    gb->tm_hs              = (val);         \
    *(WORD *)HANDSHAKE_ADR = gb->tm_hs;     \
    EIEIO_SYNC; \
    SIM_( send_hs () );                     \
    }

#define ADD_HANDSHAKE(val)                  \
    {                                       \
    gb->tm_hs              |= (val);        \
    *(WORD *)HANDSHAKE_ADR  = gb->tm_hs;    \
    EIEIO_SYNC; \
    SIM_( send_hs () );                     \
    }

/* use CLR_HANDSHAKE macro only in the ebus simulator to simulate */
/*                   hardware clearing of the handshake register  */
/*                   when the tc set the hardware clearing of the handshake register  */

#define CLR_HANDSHAKE()                     \
    {                                       \
    gb->tm_hs = 0;                          \
    *(WORD *)HANDSHAKE_ADR  = 0;            \
    EIEIO_SYNC; \
    }

/* Setting the threshold to 2/3 the fifo depth causes the fifo to be almost
 * full most of the time.  This makes it more resistant to interrupts than
 * a lesser percentage would.  Setting the block size such that
 * threshold + block size = depth - 1 is safe, since I don't have the specs
 * on the fifo.
 */
#define CBUS_FIFO_DEPTH			256
#define CBUS_THRESHOLD_VAL		( (2 * CBUS_FIFO_DEPTH)/3 )
#define CBUS_FIFO_BLOCK_SIZE		( (CBUS_FIFO_DEPTH-1) - CBUS_THRESHOLD_VAL)

#define CBUS_ANS_FIFO_EMPTY		( *((WORD *) ANS_FIFO_STATUS) & ANS_FIFO_EMPTY)
#define CBUS_ANS_FIFO_FULL		( *((WORD *) ANS_FIFO_STATUS) & ANS_FIFO_FULL)

/* True if the fifo is above the halfway point, so we don't fill it any more */
#define CBUS_ANS_FIFO_ABOVE_THRES       (*((WORD *) ANS_FIFO_STATUS) & ANS_FIFO_THRESHOLD)
	
#define CBUS_RESET_ANS_FIFO		{( *((WORD *) CLR_CBUS_ANS_FIFO) = 1); EIEIO_SYNC;}
#define WR_CBUS_ANS_FIFO(_val)		{( *((WORD *) CBUS_ANS_FIFO_REG) = _val); EIEIO_SYNC;}
#define WR_CBUS_ANS_THRESHOLD(_val)	{( *((WORD *) CBUS_ANS_FIFO_THRESHOLD) = \
					   (_val & ANS_FIFO_THRESHOLD_RANGE)); EIEIO_SYNC;}

#define RESET_CBUS_ANS_FIFO		{( (*(WORD *) CLR_CBUS_ANS_FIFO)	= 0; EIEIO_SYNC;}
/*-----  CBUS states  -----*/

#define  IDLE (WORD)( TM_RDY_BIT | TM_MEM_RDY_BIT | AP_RDY_BIT | COOK_RDY_BIT)
#define  LAS_IDLE (WORD)( TM_RDY_BIT | AP_RDY_BIT | COOK_RDY_BIT)


#endif	/* TM_ADDR_H */
