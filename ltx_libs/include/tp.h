/* tp.h -- include file defining structures pertinent to testplans
 *         procedures and functions.
 * Copyright 1984, LTX Corporation, Westwood, MA
 *
 *  REVISION HISTORY:
 *  
 *  09-17-92    pk      Change VTI_VERSION to to 9 to support new TRP_EOL opcode used
 *                          to handle ^Q,HALT in a more orderly fashion; add
 *                          VTI_EOL_VERSION to track TRP_EOL capability
 *  12-04-91    FLB     Added parens arround definition of NO_PROG_ACTIVE to ensure
 *                          that the unary minus operator is used.
 */

#ifndef TP_H
#define TP_H

#include "include/vti_dseg.h"
#include "include/tc_tmethod.h"


/* Definitions for Virtual and Physical Test Image Files
 */ 

#define NO_PROG_ACTIVE  (-1)

#define PGM_HDR_SIZE    256
#define FIRST_FUSION_VTI_VERSION 11  /* Do not change this! */
#define VTI_VERSION     11  /*support for FUSION */
#define OLD_VTI_VERSION 10  /*this will be removed later */
#define FIRST_PMODEL_VTI_VERSION 12
#define PMODEL_VTI_VERSION 13
/*******************************************************************/
/*
pk/jfs, 09/11/92::::

DO NOT! I REPEAT DO NOT EVER CHANGE THE FOLLOWING 2 DEFINITIONS

*/
#define VTI_EOL_COMPAT  8
#define VTI_EOL_VERSION 9
/*******************************************************************/

#define VTI_SIGNATURE   0xDEADADDE
#define SPARC_CPU  0x01000001
#define INTEL_CPU  0x02000002

#define CPU_TYPE INTEL_CPU

typedef struct proc_block
    { 
    LWORD  code_start;  /* Offset from Proc_block addr to code. */
    LCOUNT code_size;   /* BYTEs of code in procedure */
    LWORD  local_size;  /* Local Storage Size */
    LCOUNT di_start;    /* offset of di records for this procedure */
    LCOUNT di_size;     /* size of all di records (in bytes) */
    LCOUNT total_size;  /* sizeof (PROC_BLOCK) + code_size + ap_size; */
    LWORD  stack_growth;/* Maximum amount of stack growth within this procedure in bytes */
    COUNT  proc_num;    /* number assigned to this procedure */
    } PROC_BLOCK;


#define PB_ED_LOAD      0x0001      /* load this pattern from the editor, rather 
                                       than from the object file */ 
#define PB_VTI_FLAGS    0x0000      /* flag value for vti files */
#define PB_ED_FLAGS     PB_ED_LOAD  /* flag value for loading from editor */

typedef struct iovar_rec IOVAR_REC;

typedef VOID (*TPIO_CLOSE_FCT_PTR)
    (
    IOVAR_REC  *desc,
    BOOL        del,
    BOOL        hard_copy,
    LWORD      *status
    );
typedef VOID (*TPIO_WRITE_FCT_PTR)
    (
    IOVAR_REC  *desc,
    BYTE       *buffer,
    LWORD       cnt,
    LWORD      *status
    );
typedef VOID (*TPIO_READ_FCT_PTR)
    (
    IOVAR_REC  *desc,
    BYTE       *buffer,
    LWORD       cnt,
    LWORD      *status
    );
typedef VOID (*TPIO_FLUSH_FCT_PTR)
    (
    IOVAR_REC  *desc,
    BOOL        reply,
    LWORD      *status
    );
typedef VOID (*TPIO_SEEK_FCT_PTR)
    (
    IOVAR_REC  *desc,
    LCOUNT      pos,
    LWORD      *status
    );
typedef VOID (*TPIO_STD_FCT_PTR)
    (
    IOVAR_REC  *desc,
    LWORD      *status
    );

/* Structures used by the i/o manager
 */                    
typedef struct  
    {
    TPIO_CLOSE_FCT_PTR  close    ;
    TPIO_WRITE_FCT_PTR  write    ;
    TPIO_READ_FCT_PTR   read     ;
    TPIO_FLUSH_FCT_PTR  flush    ;
    TPIO_SEEK_FCT_PTR   seek     ;
    TPIO_STD_FCT_PTR    truncate ;
    TPIO_STD_FCT_PTR    control  ;
    TPIO_STD_FCT_PTR    xtra     ;
    } IO_DTAB;                                  

struct iovar_rec
    {              
    WORD    type;
    WORD    object;
    WORD    in_object;  /* for those devices with separate input buffers */
    WORD    mode;
    WORD    st_mode;    /* st_mode from fstat() call */
    BYTE    *buf_hdr;
    BYTE    *in_buf_hdr;
    LWORD   flags;           
    IO_DTAB disp_tab;
    };       



/* Defines for vti_flags.  Start at 0x00000002 because 0x00000001 was originally
 * set starting in R10.5 to denote that the VTI file may have class data.  
 * To handle pre-Cadence Test Method VTI files, it turns out best to set 
 * VTI_HAS_CLASS_DATA only when there the VTI file actually has class data.
 */
#define VTI_HAS_CLASS_DATA 0x00000002  /* Has class data */

typedef struct pgmhdr
        {                                                              
        LWORD signature;    /* code identifying a file as ".vti"    */
        LWORD cpu_type;     /* code identifying which architecture this vti was created in */
        BOOL  no_batch;     /* File not suitable for batch load     */ 
        LWORD vti_flags;    /* Feature flags (useful for adding features) */ 
        BOOL  check_stack;  /* Check stack 0 = NO, else = YES       */
        LWORD real_vti_size; /* real size */
        WORD  vti_version;  /* Program structure version            */ 
        WORD  version;      /* Compiler Version                     */ 
        WORD  revision;     /* and revision numbers                 */ 
        COUNT year;         /* program datestamp                    */ 
        COUNT month;                                                   
        COUNT day;
        COUNT hour;         /* program timestamp                    */
        COUNT minute;
        COUNT second;    
        BYTE  spare[214];   /* padded out to 256 characters         */ 
        } PGMHDR;                                                      

/*  In the structure below, all "offsets" are relative to the address
 *      at which the initial PGM_BLOCK is loaded.  A partially filled
 *      PGM_BLOCK heads Virtual and Physical Test Images.
 *
 *  IMPORTANT NOTE (bobg, 11/13/02): Only add fields to the end of this struct.
 *      Otherwise, gdmp will not handle VTIs built by an earlier version of led.
 *      Also, executing a program may cause the TC to hang (it did for me).  
 *      I ended up using two obsolete fields (nvtab_size, nvtab_ptr became 
 *      max_mod_id, clstab) to avoid adding new fields to this struct, so I'm 
 *      not sure that adding fields to the end will work -- I just know that 
 *      adding new fields anywhere but at the end will not work.
 */
typedef struct pgm_block
    {
    BYTE    pgm_hdr[PGM_HDR_SIZE];     /* Control header block         */
    LCOUNT  pgm_size;                  /* total program size as loaded, i.e.,  */
                                       /*    sizeof (PGM_BLOCK)                */
                                       /*  + (sizeof (LCOUNT) * proc_cnt)      */
                                       /*  + sum of proc sizes                 */
                                       /*  + data_size + rrt_size + ptcm_size  */
    LCOUNT  proc_cnt;                  /* current actual procedure count       */
    LCOUNT  max_procs;                 /* current maximum procedure number     */
    PROC_BLOCK **procs;                /* pointer to proc table which contains */
                                       /*     pointer to each procedure        */
    LCOUNT  data_size;      /* total size of data segment           */
    WORD   *data_seg;       /* pointer to data segment              */
    LWORD   static_disize;  /* size of static/const di records (in bytes) */
    DINIT  *static_di;      /* pointer to static di records         */
    LWORD   global_disize;  /* size of global di records (in bytes) */
    DINIT  *global_di;      /* pointer to global di records         */
    LCOUNT  rrt_size;       /* size of res. rqmts table             */
    WORD   *rrt_ptr;        /* pointer to res. rqmts table          */
    LWORD   clstab_size;    /* size of class table                  */
    CLASS_HDR *clstab_ptr;    /* pointer to class table               */
    LCOUNT  dlog_size;      /* size of dlog table                   */ 
    WORD   *dlog_ptr;       /* pointer to dlog table                */
    IOVAR_REC *io_tab[33];  /* pointers to i/o descriptor records   */
    struct tc_info *tcinfo; /* points to TC-generated accessory data*/
    LWORD   max_mod_id;     /* Max module id in class table         */
    CLSTAB_ENTRY *clstab;   /* pointer to class table               */
    } PGM_BLOCK;                                                  


/*  Two TC command structures depend on PROC_BLOCK and PGM_BLOCK:
 */

typedef struct
    {
    PGM_BLOCK   pblk;
    } TC_LOAD_PGM_T;

typedef struct
    {
    COUNT       pgm_no;
    COUNT       pcd_no;
    PROC_BLOCK  pb;
    } TC_PROC_CMD_T;

typedef struct tp_rrt_header
    {                       /* Header common to all TMs for Resource table*/
    WORD    tmid;           /* The TM id (taken from "tm_types.h")*/
    WORD    opt;            /* Boollean: (TM declared optional ? 1 : 0)*/
    WORD    apk_size;       /* Size of action packet that follows in bytes*/
    } TP_RRT_HEADER;        /* Action packet starts here and is TM depended*/


#endif


