/* enet.h   -   Header file defining constants and structures required for
 *              the interface between TCIF and the 3c505 Ethernet controller
 *              being used for the DBUS.
 *              
 *              Assumes that pbu.ins.c and ltx_std.h are included earlier.
 */
/*
 *              Copyright 1989, LTX Corporation, Westwood, MA.
 *              All rights reserved.
 */
/*  Revision History
 *  
 *  06-07-94    JEC     Moved ENET names to tcif.h -- needed isolation from
 *                      apollo pbu stuff.
 *  91-11-19    jfs     ANSI Conversion.
 *  05-02-91    FLB     Added error bit definitions for enet_info errors field so that
 *                          the TCIF might someday use them to advantage.
 *  03-28-91    FLB&GMB Added definition for PCB_DOWN_DATA.
 *  03-12-91    FLB     Changed definition TC_CRASHED to TC_HAS_CRASHED because there
 *                          is a definition for TC_CRASHED in tcif_sts.h which must now
 *                          be included in the same module as this header.
 *  02-27-91    FLB     Added fields msg_accept_on and msg_status so that there is a 
 *                          means to determine if messages can be rejected by the tc.
 *  10-31-90    jfs     Changed ENET_UCODE_NAME from /ltx/sys/3c505.ucode to
 *                          /ltx/sys/ucode.3c505 for DSEE purposes
 *  01-26-89    JFS     Added constants for TCCmd sequences.    
 *  12/05/89    JFS     Original Coding
 *  
 */
/*  ***********************************************************************************
 *  Note:   The design of the TCIF-TC communications requires that the TC be able to
 *          reject a command sent to it because it has something of higher priority
 *          to accomplish.  The TC ROM does not honor this and it is not needed
 *          until powerup has completed, so the design calls for it to not start until
 *          after the TC has sent the first one.
 *          The initialization routine sets the field to NO.
 *          The TC reset routine  sets the field to NO.
 *          The interrupt routine sets the field to YES 
 *              and causes the interrupt to be ignored when the field is set to NO.
 *  ***********************************************************************************
 */
/*  The enet.ddf file should be referenced via the path name
 *        "/ltx/testers/<tester>/sys/enet.ddf"
 */
#ifndef ENET_H
#define ENET_H

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/base.h"
#include <apollo/ec2.h>
#ifdef _LTX_CXX
  extern "C" {
#endif
#include <apollo/pbu.h>
#ifdef _LTX_CXX
  }
#endif

typedef struct enet_regs ENET_REGS;
typedef struct enet_info
    {
    PBU_UNIT                unit;       /* pbu unit # of this device         */
    DDF_PTR                 ddf;        /* pointer to device descriptor file */
    EC_PTR                  ec_ptr;     /* pointer to event count            */ 
    COUNT                   int_ctr;    /* interrupt counter                 */
    ENET_REGS               *enet_regs; /* pointer to mapped 3C505 registers */
    WORD                    EnetSts;    /* software 3C505 status reg         */
    WORD                    TCCmd;      /* current TC Command in process     */
    WORD                    TCSts;      /* current TC STatus flags           */
    LWORD                   TCErr;      /* last TC Error code sent up        */
    LCOUNT                  btr;        /* Data available to be read         */
    ASTAT                   status;     
    LCOUNT                  errors;     /* Counts errors in processing Pcbs  */
    BYTE                    pcbuf[65];  /* buffer for reading Pcbs           */
    COUNT                   pcbuf_size; /* current size of Pcb               */
    COUNT                   pcbuf_ix  ; /* current size of Pcb               */
    BOOL                    msg_accept_on; /* cmd msg's must be accepted when sent */
    WORD                    msg_status; /* holder of msg status, cleared after use */
    WORD                    comm_sts;   /* contains status returned from 3com cleared in send */
    } ENET_INFO;


/*  The physical register layout of the 3C505                     
 */
typedef struct enet_regs        
    {
    BYTE    CmdReg;         /* Host command register    */
    BYTE    Unused1;
    BYTE    StsReg;         /* Host status register     */
    BYTE    Unused2;
    WORD    DataReg;        /* Data I/O register  WORD  */
    BYTE    CtrlReg;        /* Host control register    */
    BYTE    Unused3;
    };

#define WAIT_HLF_MS 100000       /* Count approximately 500 us (should be 250 FLB) */
                   
/* Bits and code definitions for the hardware registers
 */     

/* Host Status Register Bits */
#define DR_READY    0x80            /* Data register ready      */
#define CR_EMPTY    0x40            /* Command register ready   */
#define CR_FULL     0x20            /* Command register full    */
        
#define CR_DIR      0x10            /* Data direction switch    */
#define CR_OUT      0x00            /* Host to Adapter          */
#define CR_IN       0x10            /* Adapter to Host          */
        
#define DMA_DN      0x08            /* Dma transfer completed   */
#define A_FLAG_3    0x04            /* Adapter Flag 3           */
#define A_FLAG_2    0x02            /* Adapter Flag 2           */
#define A_FLAG_1    0x01            /* Adapter Flag 1           */
#define A_FLAGS     (A_FLAG_3 | A_FLAG_2 | A_FLAG_1 )
#define A_ACCEPT    (A_FLAG_1)
#define A_REJECT    (A_FLAG_2)
#define A_TOTALEN   (A_FLAG_1 | A_FLAG_2)
#define A_RESET_OK  0x00                                
#define A_RESET_ACT (A_FLAG_1 | A_FLAG_2)

/* Host DMA Register Bits */
#define DMA_OUT     0x48            /* DMA to Adapter, single   */
#define DMA_IN      0x44            /* DMA from Adapter, single */
#define STD_MSK     0xFF            /* anding mask, no mode change */
#define DMD_MSK     0x3F            /* anding mask, force demand mode  */

/* Host Control Register Bits */
#define ALL_BITS    0xFF
#define ATTN        0x80            /* Get adapter attention */
#define DR_FLUSH    0x40            /* Flush data buffers    */
#define DMA_ENABLE  0x20            /* enable dma            */

#define DR_DIR      0x10            /* data direction switch */
#define DR_OUT      0x00            /* Host to Adapter */
#define DR_IN       0x10            /* Adapter to Host */

#define DMA_IEN     0x08            /* Enable int on DMA complete */
#define CMD_IEN     0x04            /* Enable int on Command in reg */
#define INT_MASK    (DMA_IEN | CMD_IEN)
#define H_FLAG_2    0x02            /* Host flag 2     */
#define H_FLAG_1    0x01            /* Host flag 1     */

#define HARD_RESET  (ATTN | DR_FLUSH)
#define H_FLAGS     (H_FLAG_1 | H_FLAG_2)
#define H_ACCEPT    (H_FLAG_1)
#define H_REJECT    (H_FLAG_2)
#define H_TOTALEN   (H_FLAGS)

#define P_ACCEPT    H_FLAG_1
#define P_REJECT    H_FLAG_2
#define ACC_REJ_MSK (P_ACCEPT | P_REJECT)

 /*#define MAX_DMA_BLK 1024 */
#define MAX_DMA_BLK 64
#define DO_NOTHING  1

/* Constants and structures needed for communication with LANCE/3C505
 * Driver code
 */

typedef struct
    {
    WORD  Lsw;         /*  Word-swapped 32-bit lword */
    WORD  Msw;         /*  Will usually be zero  (if len < 64K) */
    } LSWAP;
                   
/*  Primary Control Blocks for various functions
 */

#define C_CNFG      0x01    /* Configure Adapter Memory PCB */
typedef struct
    {
    WORD    npcbq;          /* 10 */
    WORD    nrcvq;          /* 20 */
    WORD    nmc;            /*  0 */
    WORD    nfd;            /* 65 */
    WORD    nrbuf;          /* 65 */
    WORD    nprog;          /*  1 */
    } sCNFG;

#define L_CNFG      (sizeof (sCNFG))

#define C_CLEAR     0x0C    /* Clear downloaded programs    */
#define L_CLEAR     0x00    /* No data fields               */

#define C_PROG      0x0D    /* Download ucode program       */
typedef struct
    {
    WORD    plen;           /* program length               */
    } sPROG;
#define L_PROG      (sizeof (sPROG))

#define C_EXEC      0x0E    /* start ucode program          */
typedef struct
    {
    WORD    pgmid;          /* always 1 for us, no parms    */
    } sEXEC;
#define L_EXEC      (sizeof (sEXEC))
                                                              
#define C_CNFGR     0x31    /* response PCB to C_CNFG       */
typedef struct
    {
    WORD    sts;            /* -1 = error, 0 = success      */
    } sCNFGR;
#define L_CNFGR     (sizeof (sCNFGR))
                                    
#define C_CLEARR    0x3C    /* response PCB to C_CLEAR      */
typedef struct
    {
    WORD    mempg;          /* available mem in paragraphs  */
    } sCLEARR;
#define L_CLEARR    (sizeof (sCLEARR))

#define C_PROGR     0x3D    /* response PCB to C_PROG       */
typedef struct
    {
    WORD    pid;            /* Id of downloaded program     */
    WORD    poff;           /* offset to beginning          */
    WORD    pseg;           /* segment pointer              */
    WORD    pmempg;         /* memory pages remaining       */
    } sPROGR;
#define L_PROGR     (sizeof (sPROGR))
                                                     
#define C_EXECR     0x3E    /* response PCB to C_EXEC       */
typedef struct
    {
    WORD    pgmid;          /* -1 if request invalid, no parms  */
    } sEXECR;
#define L_EXCRR     (sizeof (sEXECR))

#define C_DMADN      0x04    /* DMA Download data */
#define C_DMAUP      0x05    /* Upload data */
#define C_PIODN      0x06    /* PIO Download data */
#define C_PIOUP      0x07    /* Upload data */
typedef struct
    {
    WORD    len;            /* Data length in bytes (Even!) */
    WORD    off;            /* 3C505 Source offset          */
    WORD    seg;            /* 3C505 Source segment         */
    } sUPDNLD;  
#define L_UPDNLD (sizeof (sUPDNLD))

#define C_STS       0x11    /* 3C505 Status Request         */

#define C_STSR      0x41    /* 3C505 Status Reply           */
typedef struct
    {
    WORD    RomRev;         /* Version/revision of ROM      */
    WORD    RomCsum;        /* Rom Checksum                 */
    WORD    MemSize;        /* Adapter Memory Size in Kb    */
    WORD    FreeOff;        /* Free Memory Offset           */
    WORD    FreeSeg;        /* Free Memory segment          */
    } sSTSR;
#define L_STSR (sizeof (sSTATUS))
                      
typedef struct
    {
    BYTE    Func;
    BYTE    PcbLen;
    } PcbHdr;

/*  Generic PCB structure subsuming all the above
 */
typedef struct
    {
    PcbHdr  Hdr;
    union
        {
        sCNFG   cnfg;
        sPROG   prog;
        sEXEC   exec;
        sCNFGR  cnfgr;
        sCLEARR clearr;
        sPROGR  progr;
        sEXECR  execr;
        sUPDNLD updnld;
        sSTSR   stsr;
        BYTE    Data[62];
        WORD    Wdata[31];
        } typ;
     
    } Pcb;
    
#define C_3C505 0x70

/*  Received when there is data received, when data transmission is complete.
 */
typedef struct
    {
    PcbHdr  Hdr;
    WORD    Flags;       
    COUNT   DLenLo;     /* must be byte-swapped */
    COUNT   DLenHi;     /* may be ignored, always zero */
    WORD    TCCmd;       
    } SetRegPcb;


/*  Bit definitions for the Flags field.
 */
#define C5_HAS_FILE       0x0100
#define C5_BUSY           0x0200
#define C5_FLUSH_BUFFER   0x0400
#define C5_TC_CMD         0x0800
#define C5_SET_ERROR      0x1000

/*  received as response after sending PcbStartup
 */
typedef struct   
    {
    PcbHdr  Hdr;
    BYTE    EnetAddr[6];
    } TestPcb;

/*  Sent when a message is to be sent down the DBUS
 */
typedef struct
    {
    PcbHdr  Hdr;
    LSWAP   DataLen;   /* number of bytes to be transferred */
    WORD    TCCmd;
    } PcbWriteMsg;     /* send two bytes of dummy data if command only */

/*  Primary Control Block codes
 */

#define PCB_WRITE_MSG       0x61
#define PCB_DOWN_DATA       0x63
#define PCB_STARTUP         0x64
#define PCB_SET_REG         0x70

/*  Error status codes for the CMD interface
 */               
#define C5_STS_OK               1
#define C5_NO_UCODE             2
#define C5_NO_MEM               3
#define C5_FILE_ERROR           4
#define C5_CNFG_ERR             5
#define C5_INPCB_TOUT           6
#define C5_OUTPCB_TOUT          7
#define C5_RESET_TOUT           8
#define C5_CLR_ERROR            9
#define C5_PCB_REJECT           10
#define C5_BAD_RESET_FLAGS      11
#define C5_UCODE_ERROR          12
#define C5_DMA_TIMEOUT          13
#define C5_QUIT_DURING_DMA      14
#define C5_DMA_ERROR            15
#define C5_OUTPIO_TOUT          16

/* Error bit definitions for enet_info errors field.
 */
#define PIN_NOT_RDY_BIT         0x0001
#define PIN_TIMEOUT_ERR_BIT     0x0002
#define PIN_REJECT_ERR_BIT      0x0004
#define PIN_BAD_SIZ_ERR_BIT     0x0008
#define PIN_DONE_TOUT_ERR_BIT   0x0010
#define PCB_DOWN_ERR_BIT        0x0020
#define DIN_TIMEOUT_ERR_BIT     0x0040
#define unused_ERR_BIT          0x0080

/* WORD bswap (val)
 *      WORD val;
 *      
 *      Returns the value sent, byte-swapped, i.e., 0x1234 >> 0x3412
 */
#define bswap(val) ( (((val) << 8) & 0xFF00) | (((val) >> 8) & 0x00FF) )

#ifndef LOOP_ONE_SEC                          
/*  This is a guess for the DN4500 */
#define LOOP_ONE_SEC 400000
#define RESET_WAIT   3
#endif
/* DBIF/MBIF look alike bits for the TCSts field on enet_info
 */
#define TC_POWER_ON         0x0001
#define TC_HAS_CRASHED      0x0002
#define TC_WAS_RESET        0x0004
#define TC_ILL_INTERRUPT    0x8000

#endif /* ENET_H */

