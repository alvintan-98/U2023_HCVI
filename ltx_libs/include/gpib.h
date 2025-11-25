/*
**  This source file is the property of LTX Corporation.
**
**           Copyright 1985-1994, LTX Corporation
**
** gpib.h   ---   User GPIB driver header file.
**
** Revision History
**
**  02-04-08    phud    Removed ALIGN_WORD macros out of several struct defs.
**  00-09-20    jjl     Addded HDFA,HDFAC
**  01-11-00    yamd    Added poll gpib adr
**  08-12-99    cheil   Added GPIB_DEFAULT_TIMEOUT constant.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  12-09-91    FLB     Added multiple inclusion protection.
**                      Added inclusion of intp.h.
**                      Removed typedef for MAX_STR_LEN and STRING since they 
**                          are in intp.h.
**  08-15-90    AMM     Added VME register structure GPIB_REGS.
**                      Added data space structure GPIB_DATA_SPACE.
**                      Obsoleted address definitions VME300_BASE and 
**                          TMS9914A_REG since the adresses will now be
**                          determined by placing GPIB_REGS at the base address
**                          defined by the system.
**                      Changed GP_STATUS to GP_STAT to eliminate multiple
**                          definition which conflicts with gpib_cmds.
**  04-02-90    JFS     Changed base address to be compatible with both VME133
**                          and VME147-based testers (FULL 32-bit address).
**  ??-??-84    Sumi    Original Coding
*/
#ifndef GPIB_H
#define GPIB_H

#include "include/intp.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
/* #ifdef	SUN_TCOS */

#define GLBIF_GPIB0_BASE_SUN_TCOS    ( pVmeOffset + 0x00DE6000 )
#define GLBIF_GPIB1_BASE_SUN_TCOS    ( pVmeOffset + 0x00DE8000 )
#define GLBIF_GPIB2_BASE_SUN_TCOS    ( pVmeOffset + 0x00DEA000 )

/* #else */

#define GLBIF_GPIB0_BASE_SIM    0xC0DE6000
#define GLBIF_GPIB1_BASE_SIM    0xC0DE8000
#define GLBIF_GPIB2_BASE_SIM    0xC0DEA000

/* #endif */

#define GPIB_DEFAULT_TIMEOUT  1.0
    
#define GPIB_STATUS_OK           ( 0 )
#define GPIB_STATUS_BAD          ( 1 )

/************************  Auxiliary Commands  *********************/

#define     SWRST           0x80    /* software reset              */
#define     SWRSTC          0x00    /* clear software reset        */
#define     FEOI            0x08    /* send EOI with next byte     */
#define     LON             0x89    /* listen only                 */
#define     LONC            0x09    /* clear listen only           */
#define     TON             0x8A    /* talk only                   */
#define     TONC            0x0A    /* clear talk only             */
#define     GTS             0x0B    /* go to standby               */
#define     IFC             0x8F    /* send interface clear        */
#define     IFCC            0x0F    /* clear send interface clear  */
#define     REN             0x90    /* send remote enable          */
#define     RDIS            0x10    /* clear send remote enable    */
#define     TCS             0x0D    /* take control synchronously  */
#define     TCA             0x0C    /* take control asynchronously */ 
#define     CHIP_RESET      0x1c    /* chip reset */
#define     RHDF            0x02    /*release hold off*/
#define     HDFA            0x83    /* holdoff on all data         */
#define     HDFAC           0x03    /* clear holdoff on all data   */
#define     SW7210          0x99
#define     MICR            0x81
#define     SW9914          0x15
#define     PAGE_IN_ACCR    0x9f
#define     PAGE_IN_IMR2    0x1e
#define     CLEAR_PAGE_IN   0x9c     
#define     CLOCK_FREQ      0x2a
#define     HDFE            0x84    /*hold off on end*/
#define     VSTDL           0x97
#define     STDL            0x95
#define     DAI             0x93    /*disable interrupts*/
#define     PAGE_IN_7210_AUXMR 0x50
      
/********************  Multiline Interface Commands  ***************/

#define     GET             0x08    /* group execute trigger       */
#define     SDCL            0x04    /* select device clear         */
#define     DCL             0x14    /* device clear                */
#define     UNL             0x3F    /* unlisten                    */
#define     UNT             0x5F    /* untalk                      */
#define     SPE             0x18
#define     SPD             0x19
#define     TAG             0x40
#define     LAG             0x20
#define     ADDR_BITS       0x1f    /*valid address bits*/
#define     TCT             0x09    /* take control */
      
/*************************  Register Masks  ************************/

#define     BYTE_INPUT_READY    0x20
#define     BYTE_OUTPUT_READY   0x10 
#define     END_OF_STRING       0x08      
#define     CIC                 0x01
      
#define     LIS_STATE           0x04
#define     TLK_STATE           0x02

                                
/****************************  Misc  *******************************/

#define     GP_MIN_TIME     0.001
#define     TALK            0
#define     LISTEN          1

#define     GP_STR_BUF      1
#define     GP_STAT         2
#define     GP_WORD_BUF    3
#define     GP_BIN_BUF      4
/**********************  VME300 registers  *************************/


typedef struct
    {
    WORD  mar1 ;                  /* 00 */
    WORD  mar2 ;                  /* 02 */
    WORD  mar3 ;                  /* 04 */
    WORD  bcr1 ;                  /* 06 */
    WORD  bcr2 ;                  /* 08 */
    WORD  ctrl_reset ;            /* 0A */
    WORD  amr ;                   /* 0C */
    WORD  csreg ;                 /* 0E */
    WORD  vbrcr ;                 /* 10 */
    WORD  esccr ;                 /* 12 */
    WORD  ucr ;                   /* 14 */
    WORD  fdior ;                 /* 16 */
    WORD  dummy[4] ;              /* 18 take up last addr's before io port */
    }   VME_REG ;


/* TMS9914A read register set: */


typedef struct
    {                                  /*    VME300    GLBIF    */
    BYTE  dummy1 ;
    BYTE  status_0 ;              /* 21 */  /* 01 */
    BYTE  dummy2 ;
    BYTE  status_1 ;              /* 23 */  /* 03 */
    BYTE  dummy3 ;
    BYTE  addr_status ;           /* 25 */  /* 05 */
    BYTE  dummy4 ;
    BYTE  bus_status ;            /* 27 */  /* 07 */
    BYTE  dummy5 ;
    BYTE  addr ;                  /* 29 */  /* 09 */
    BYTE  dummy6 ;
    BYTE  pad ;                   /* 2B */  /* 0B */
    BYTE  dummy7 ;
    BYTE  cmd_pass_thru ;         /* 2D */  /* 0D */
    BYTE  dummy8 ;
    BYTE  in ;                    /* 2F */  /* 0F */
    }   GP_READ_REG ;

                                 
/* TMS9914A write register set: */


typedef struct
    {
    BYTE  dummy1 ;
    BYTE  mask_0 ;                /* 21 */  /* 01 */
    BYTE  dummy2 ;
    BYTE  mask_1 ;                /* 23 */  /* 03 */
    BYTE  dummy3 ;
    BYTE  addr_status ;           /* 25 */  /* 05 */
    BYTE  dummy4 ;
    BYTE  aux_cmd ;               /* 27 */  /* 07 */
    BYTE  dummy5 ;
    BYTE  addr ;                  /* 29 */  /* 09 */
    BYTE  dummy6 ;
    BYTE  serial_poll ;           /* 2B */  /* 0B */
    BYTE  dummy7 ;
    BYTE  par_poll ;              /* 2D */  /* 0D */
    BYTE  dummy8 ;
    BYTE  out ;                   /* 2F */  /* 0F */
    }   GP_WRITE_REG ;


/*
 *   GPIB Register Structures
 */

typedef struct 
        {
        VME_REG vm_reg ;
        union
            {
            GP_READ_REG  gp_rd ;
            GP_WRITE_REG gp_wr ;
            } port ;
        } GPIB_REGS; 


/*********************************************************/
      
/*
 *   GPIB Data Space Requirements
 */

typedef struct
        {
        FLOAT timeout ;              /* timeout - in seconds           */
        WORD  remote ;               /* remote status - YES or NO      */
        WORD  srq_pend ;             /* unacknowledged srq - YES or NO */
        } GPIB_STATUS ;



typedef struct
        {
        FLOAT       gp_time ;
        LWORD       gp_loops_to_wait ;
        BOOL        gp_tout ;
        WORD        gp_last_data ;
        LWORD       gp_buf_size ;    /* gp_buf_size must be contiguous with gp_buffer */
        STRING      gp_buffer ;
        LWORD       gp_st_size ;
        GPIB_STATUS gp_stat ;
        LWORD       gp_word_size ;   /* poll gpib */
        WORD        gp_word_buffer ;
} GPIB_DATA_SPACE;


typedef enum {
  GPIB_GLBIF = 0,
  GPIB_PCI
} GPIB_TYPE;

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* GIPB_Htypedef VOID (* FPTR)() ; */

