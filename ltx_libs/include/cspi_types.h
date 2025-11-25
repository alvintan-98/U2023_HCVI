/*  cspi_types.h    Contains type definitions for cspi_vp board.   
 *  
 *  CONFIDENTIAL and PROPRIETARY INFORMATION
 *  OF LTX CORPORATION, LTX PARK, WESTWOOD MA. 02090
 *
 *  Revision History:
 *  05/11/94    rjn     Created
 */

#ifndef CSPI_TYPES_PH
#define CSPI_TYPES_PH

                       
#include "include/cspi_defines.h"
#include <mtplib/mtp_endian.hxx>
#include "ltx_std.h"
#include <byteswap.h>

/* this structure is a map of EXEC space.  The HSL routines use        */
/* pointer cs->cm-> to point to the start (in host memory window)      */
/* of EXEC space.  The window size is different in AT, VME systems.    */
/*                                                                     */
/* The "sys_space" array is a dummy to insure that the remainder       */
/* of the structure after it starts at 0xFFFF F000 in memory.          */
/*                                                                     */
/* The "dma" array reserves space for a DMA work area that is          */
/* used differently for each host.                                     */
/*                                                                     */
/* When the i860 is booted OR gets an interrupt or trap, it begins     */
/* executing the code that is located at SC address FFFF FF00. At      */
/* open time the HSL places a jmp instruction there to redirect        */
/* i860 execution to the start of the SC Supervisor code. Above        */
/* this is an area of sf_flags used to talk between code (HSL,TSL,     */
/* monitor,SSL etc.) on host and SC.                                   */


/*              Layout of SuperCard EXEC Space                         */
/*                                                                     */
/* Structure         AP Memory Address (16)          Length (16)       */
/* ---------         ----------------------          -----------       */
/* sys_space             FFF8 2000                    7D000            */
/* dma, etc.             FFFF F000                      C00            */
/* mailbox,              FFFF FC00                      300            */
/*   lokbox, ext_intr                                                  */
/* jump instr. to trap   FFFF FF00                       40            */
/*    handler                                                          */
/* system communication  FFFF FF40                       40 (16 flags) */
/*   flags                                                             */
/* internal system       FFFF FF80                       60 (24 flags) */
/*    flags                                                            */
/* boot flags            FFFF FFE0                       20 (8 flags)  */




typedef struct {        /* cmtype */


#ifndef DRIVER
          char sys_space[61440];  /* SuperCard System Space */
#endif /* DRIVER */



/* ***************************************** */
/* * Define maximun number of SC supported   */
/* ***************************************** */
#define MAX_SC 64   /* Maximun number of SC that one user may open */
                     /* Used for the interrrup array in extintr.s */
                     /* Initialized to zero in bootup.s  An increase */
                     /* in this number will cause a rev lock between */
                     /* master and slave communiciation during a */
                     /* task swap */

    /* the following part must align at address 0xFFFFF000 in memory */

    
    LCOUNT   sf_start;  /* 1: host service request */
    LCOUNT   sf_hib;    /* 2: host interface block adrs */
    LCOUNT   sf_done;   /* 3: host service flag/status */

    LCOUNT   sf_direction;    /* 4: DMA direction */
    LCOUNT   sf_count;    /* 5: DMA number of elements */
    LCOUNT   sf_elsiz;    /* 6: DMA element size */
    LCOUNT   sf_hva;    /* 7: DMA host address */
    LCOUNT   sf_hstride;    /* 8: DMA host stride */
    LCOUNT   sf_vme;    /* 9: DMA SC address */
    LCOUNT   sf_scstride;    /* 10: DMA SC stride */
    LCOUNT   slave_intr[2];    /* slave intr flag area */
    LCOUNT   dma_arr[756];    /* 12: unused DMA space */
 
    LCOUNT   mailbox[32];    /* MSG message array */
    LCOUNT   lockbox[32];    /* LOK lock array */
    LCOUNT   ext_intr[64][2];    /* ext intr flag area */

    /* the following part must align at address 0xFFFFFF00 in memory    */
    /* The first 2 cache lines are for 16 instructions filled in by the */

    LCOUNT   opcode0;
    LCOUNT   opcode1;
    LCOUNT   opcode2;
    LCOUNT   opcode3;
    LCOUNT   opcode4;
    LCOUNT   opcode5;
    LCOUNT   opcode6;
    LCOUNT   opcode7;
    LCOUNT   opcode8;
    LCOUNT   opcode9;
    LCOUNT   opcode10;
    LCOUNT   opcode11;
    LCOUNT   opcode12;
    LCOUNT   opcode13;
    LCOUNT   opcode14;
    LCOUNT   opcode15;

/* System communication flags, cannot be cached in */

    LCOUNT   sf_dnxl;    /* 16: 1=>Start FCB, 0=>FCB done */
    LCOUNT   sf_bind;    /* 17: Binding, 0=>FCB avail to host */
    LCOUNT   sf_ibdn;    /* 18: 0=>FFT input buffer avail to host */
    LCOUNT   sf_intr;    /* 19: 0=polling, s=interrupt host on dnxl */
    LCOUNT   sf_err;    /* 20: error flag when supervisor aborts */
    LCOUNT   sf_dump;    /* 21: AP address of info dump on aborts */
    LCOUNT   sf_cache;    /* 22: 0=disable data caching, else enable */
    LCOUNT   sf_ip;    /* 23: DMA in progress ( software ) */
    LCOUNT   sf_extintr;    /* 24: says if an ext intrpt is waiting */
    LCOUNT   sf_turn;    /* 25: flag used by dma & ext interupts */
    LCOUNT   sf_debug;    /* 26: 0=general dump, else debug mode */
    LCOUNT   sf_sl_stack;    /* 27: pointer to slave stack */
    LCOUNT   sf_sl_vram;    /* 28: pointer to slave stack */
    LCOUNT   sf_errno;    /* 29: errno value from host */
    LCOUNT   sf_m_sl_synch;    /* 30: master/slave sync flag */
    LCOUNT   sf_com_xtra;    /* 31: extra for later use */

/* System internal flags, may be cache in after boot up */

    LCOUNT   sf_rev;    /* 32: SuperCard supervisor Revision */
    LCOUNT   sf_swrev;    /* 33: SuperCard ssl Revision */
    LCOUNT   sf_util;    /* 34: SuperCard utility Revision */
    LCOUNT   sf_hid;    /* 35: Host System ID number */

    LCOUNT   sf_fcb;    /* 36: Byte offset of FCBarray from CM-> */
    LCOUNT   sf_board;    /* 37: board type */
    LCOUNT   sf_heap;    /* 38: Begining of heap pointer  */
    LCOUNT   sf_spare1;    /* 39: not used */

    LCOUNT   sf_st_option;    /* 40: stack option set up by monitor */
    LCOUNT   sf_stack;    /* 41: address for beginning of stack */
    LCOUNT   sf_bstack;    /* 42: address for end of stack */
    LCOUNT   sf_tab;    /* 43: Byte offset of Costab from CM-> */

    LCOUNT   sf_toem;    /* 44: total bytes USED in EXEC memory from CM */
    LCOUNT   sf_todm;    /* 45: total bytes in DATA memory */
    LCOUNT   sf_chain;    /* 46: used by monitor: no host use */
    LCOUNT   sf_rpcinfo;    /* 47: pointer to info used by RPC */
    LCOUNT   sf_vsb_info;    /* 48: pointer to info used by VSB */
    LCOUNT   sf_vram;    /* 49: pointer to info used by VSB */
    LCOUNT   sf_mxheap;    /* 50: maximum heap address available */
    LCOUNT   sf_stbss;    /* 51: starting address of bss section */
    LCOUNT   sf_szbss;    /* 52: size of bss section */
    LCOUNT   sf_sysdis;    /* 53: pointer to system dispatch */
    LCOUNT   sf_csradd;    /* 54: pointer to csr address, used for SSL switchit */
    LCOUNT   sf_vecintr;    /* 55: pointer to processor interrupt vector to host */

/* Trap handler initial reserve area, unknown from the host */

    LCOUNT   sf_cache_r1;    /* 56: saved r1 upon trap handler entry */
    LCOUNT   sf_cache_r2;    /* 57: saved stack pointer */
    LCOUNT   sf_cache_psr_le;    /* 58: saved psr; little endian */
    LCOUNT   sf_cache_psr_be;    /* 59: saved psr; big endian */
    LCOUNT   sf_cache_dirbase;    /* 60: saved dirbase */
    LCOUNT   sf_cache_epsr;    /* 61: saved epsr */
    LCOUNT   sf_cache_xtra[2];    /* 62-63: extras for later use */

} CMTYPE;

typedef   struct gstype 
    {
    LWORD address;
    union { /* no endian issue; not used */
        LCOUNT stringptr[2] ;
        TEXT name[8];
        } nameclass;
    struct gstype *next;
    } globalsymtype;

struct  reg_def {
    WORD padd[2];
    WORD upper;
    WORD lower;
};

struct csreg {
        struct reg_def csr;
        struct reg_def ecsr;
        struct reg_def ident;
        struct reg_def mem_cfg;
 
        struct reg_def vme_interface_csr;
        struct reg_def reserved;
 
        struct reg_def iocon_base_addr;
        struct reg_def iocon_base_addr_mod;
 
        struct reg_def data_A_base_addr;
        struct reg_def data_A_base_addr_mod;
        struct reg_def data_A_map;
        struct reg_def data_A_size;
 
        struct reg_def data_B_base_addr;
        struct reg_def data_B_base_addr_mod;
        struct reg_def data_B_map;
        struct reg_def data_B_size;
};

union info /* fixed endian issue */
    {
    LWORD reslong;
    struct 
        {
            BITFIELD4(    /* Linux Endian issue */
                TEXT res,
                TEXT type,
                TEXT vector,
                TEXT ipl
                )
        } board;
};

typedef struct rt {
   LWORD vsbgrp[MAXVSB];
   LWORD sc_addr[MAXSC];
   LWORD csr_addr[MAXSC];
   union info reserved[MAXSC];
} RT;

typedef struct
	{
	float	r, i;
	} COMPLEX;

typedef LWORD SCVP  ;
                    
typedef struct
{
    signed int    sbr,        /* for CSPI. will contain address of their dispatch routine */
            user_sbr;   /* for CSPI. ?? */

    void * v1;
    signed int   i1;
                  
    void * v2;
    signed int   i2;

    void * v3;
    signed int   i3;

    signed int len;       /* length of operation */
    signed int flag;

}fcbtype;
#ifdef OBSOLETE
typedef struct
	{
    LCOUNT sbr,		/* SSL Subroutine ID number */
   	    user_sbr,       /* FCB type flag - ssl=0,abi=1,indexed=2 */
   	    yb,		/* Base address of Y vector - Arg1 */
   	    ab,		/* Address of A scalar - Arg3 */
		ub,		/* Base address of U vector - Arg2 */
		bb,		/* Address of B scalar - Arg4 */
		vb,		/* Base address of V vector - Arg5 */
        cb,             /* Address of C scalar - Arg6 */
		siz,		/* size of output vector - Arg7 */
		arg8,		/* Address of Arg8  */
		arg9,		/* Address of Arg9  */
		arg10,		/* Address of Arg10  */
		arg11 ;		/* Address of Arg11  */
        union  {                /* value of C scalar if needed */
            LCOUNT arg12;     /* Address of Arg12 */
            FLOAT c;        /* used when value is a float */
            LCOUNT ic; } scc; /* used when value is an integer */
        union  {                /* Value of B scalar -- spare 1 */
            LCOUNT arg13;     /* Address of Arg13 */
            FLOAT  b;       /* used when value is a float */
            LCOUNT  ib; } scb; /* used when value is an integer */
        union {                  /* Value of A scalar -- spare 1 */
            LCOUNT arg14;      /* Address of Arg14 */
            FLOAT a;         /* used when value is a float */
            LCOUNT ia; } sca;  /* used when value is an integer */
	} fcbtype;
#endif

typedef struct 
    {
	LCOUNT entry ;            /* entry point address */
   	LCOUNT Top_of_Data_mem ;  /* Top of DATA memory */
   	LCOUNT Bottom_of_Text ;
   	LCOUNT Bottom_of_Data ;
   	LCOUNT Bottom_of_Exec ;
   	LCOUNT textaddr ;         /* base address of text */
   	LCOUNT textsize ;         /* size of text */
   	LCOUNT dataddr ;          /* base address of data */
    LCOUNT datasize ;         /* size of data */  
   	LCOUNT bssaddr ;          /* base address of bss */
    LCOUNT bsssize ;          /* size of bss */  

    }MEM_LAYOUT;



typedef   struct 
    { 
    INT fd;
    LCOUNT csunit;
    LCOUNT vnum ;
    LCOUNT promrev;
    TEXT *loadfile ;
    CMTYPE *cm;
    COMPLEX *xdm;
    SCVP dm;
    LCOUNT cmsize;
    LCOUNT xdmsize;
    LCOUNT dmsize;
    LCOUNT maxfft;
    fcbtype *fcb0ptr ; /* host ptr to fcb0 address in EXEC mem*/
    LCOUNT maxfcb;
    LCOUNT chls;   /* 1FCB offset during chain definition */
    LCOUNT running;
    LCOUNT eintr;
    LCOUNT debug;
    LCOUNT cmfd;
    LCOUNT dmfd;
    SCVP em;
    WORD nlnno ;
    LCOUNT lnnoptr;
    char *strp;
    globalsymtype *globals;
    struct ldfile *ldptr ;
    MEM_LAYOUT *ld_info ;
    SCVP param ;
    LCOUNT winpos;

    } CSINFOTYPE;


typedef struct 
    {       
    LCOUNT   sc_extmine_vme[64];
    LCOUNT   sc_dm_vme[64];
    LCOUNT   sc_csr_vme[64];
    LCOUNT   sc_from;
    LCOUNT   my_host_req;
    VOID   (*my_def_rpc)() ;
                                    /* pointer to the RPC function */
    LCOUNT   my_scno;	     /* this is which map I am on */
    LCOUNT   max_scno;     /* total number of open APs */
    LCOUNT   rpc_set;	     /* indicates the RPC setup is done */
    LCOUNT   rpc_disable;  /* RPCs cannot interupt RPCs */
    LCOUNT   rpc_inprog;   /* an RPC is running */
    LCOUNT   my_host_inf; /* to send info to/from host */
    LCOUNT   rpc_xtras[7];   /* want it on a cache-line */
				     /* and also want some extras */
} rpcinfo;

/* ******************************************************* */
/* iobuff_info data structure                              */
/* ******************************************************* */

 struct iobuff_info 
    { 
    LWORD  iobuff_id; /* Identification */
    VOID   (*dma_done_rpc)() ; /* RPC to run on dma done */
    VOID   (*io_sig_rpc)() ; /* RPC to run on mailbox signal */
    VOID   (*clck_ovf_rpc)() ; 
                      /* RPC to run on clock overflow */
    LCOUNT   dmaset_inprog; /* a dma is in progress */
                 /* accessed through locking mechanism, indicates */
    LCOUNT   iostat;  /* last dma status */
    LCOUNT   gtr;  /* gross timer register */

    LCOUNT   val; /* value of clock when halted */

    LCOUNT   clkintrate; /* clock interrupt rate */

    LCOUNT   dma_enable_intr;
    LCOUNT   iopad[6];  /* Padd vector to fill out to 2 cache lines */

}  ;

struct vec_regs {
       struct reg_def reserved[14];
       struct reg_def int_pri_level;
       struct reg_def vector_address;
       struct reg_def reserved_2[16];
};

typedef struct
{
    signed int SC3_status; /* status returned by SC3 at end of operation */
    signed int scal1_ptr;
    signed int scal2_ptr;
    signed int scal3_ptr;
    signed int scal4_ptr;
    signed int scal5_ptr;
    signed int scal6_ptr;
    signed int scal7_ptr;
    signed int scal8_ptr;
    signed int scal9_ptr;

    void *buff_ptr;
    signed int buff_size;

    double scal1;
    double scal2;
}TC_SC3_INTF;

#endif /*  CSPI_TYPES_PH */
#define CSPI_TYPES_PH

