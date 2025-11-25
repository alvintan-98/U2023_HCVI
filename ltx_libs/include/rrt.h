/*
**      This source file is the property of LTX Corporation.
**          Copyright 1986-1994, LTX Corporation, Westwood, MA.
**
**  rrt.h   ---     Resource table structure.
**
**  Assumes:
**          include/head_util.h     for HEAD_ID_TYPE and HEAD_SET_TYPE
**          include/tm_types.h      for TM_TABLE_SIZE
**
**  NOTE:   That an assembly header file is made from this file.
**
** Revision History:
**
**  02-04-30    ming    ALIGNMENT project - Removed ALIGN_WORD from all structures.
**  02-04-22    phud    REmoved ALIGN_WORD/ALIGN_BYTE macros from structure defs.
**  01-01-27    pssm    SPR LTXun15188 - added field 'first' to structure 'dev_ent' (DEV_ENT)
**  97-01-02    pk      include tm_arch.h and add TM_ARCH_DATA tmArchData to DEV_ENT
**  95-07-25    rjn     Fixed TBOOL to align on BYTE, not WORD
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  04-13-92    FLB     Added tmid_all field to the resources struct so that there
**                          would be a place to keep the tmid_list.
**  12-05-91    FLB     Modified the use of ASM_H so that the new DEV_ENT can be
**                          handled properly.
**  11-15-91    FLB     Added typedefs for function pointers needed for DEV_ENT fields.
**  11-11-91    FLB     Moved the MC_LIST... definitions and changed the type of
**                          the 'base' field from (WORD *) to (TM_DEV_BASE_T *)
**                          because that is what it is considered to be.
**                          This required defining union TM_DEV_BASE_T.
**  09-22-89    FLB     Added field head_set to struct DEV_ENT so that the head
**                          assignment can be tied to the USER_CONFIG file rather than
**                          the USER_PWR_UP file.
**  06-21-89    FLB     Added the definitions for multicast lists since they are needed
**                          to define a DEV_ENT and all users will need this file
**                          because they will also need the definition of a DEV_ENT.
**                      Changed the type of DEV_ENT field, tm_all, from and array of
**                          WORDs to an array of MC_LIST_MEMBERs and the size of the
**                          array from MAX_TM_ALL to TM_TABLE_SIZE because the most
**                          that is required is one entry per TM rather than saying
**                          that there may be a need for two WORDs per TM.
**  06-07-89    FLB     Added preprocessor directives to have the RESOURCES struct 
**                          definition deleted during processing by asm_h.
**  05-18-89    FLB     Moved MAX_HEAD_NUM, HEAD_ID_TYPE and HEAD_SET_TYPE to 
**                          head_util.h so that they can be shared across
**                          multiple subsystems.
**                      Moved MAX_TM_ALL to tm_types.h where it more logically belongs.
**                          Since it should depend upon the definition of MAX_TM
**                          which is there, placing it there also eliminates the
**                          need for this header file to depend upon tm_types.h.
**                      Deleted MAX_CRATE since this definition must be shared
**                          with the TCIF which uses MAX_CRATE_NUM from pwrup.h.
**                          All users of MAX_CRATE from here should convert to
**                          using MAX_CRATE_NUM from pwrup.h so that all are in
**                          full agreement.
**  05-10-89    FLB     Added fields bank and tmid to the dev_ent structure so
**                          that bank assignments would be correct, and the
**                          routines using dev_ent's without knowing their source
**                          would have access to the tmid.
**  04-28-89    FLB     Added types HEAD_ID_TYPE and HEAD_SET_TYPE.
**                      Altered type dev_ent to include a data_space field to hold
**                          entry dependent data.
*/
#ifndef RRT_H
#define RRT_H

#include "include/ltx_std.h"
#include "include/tm_types.h"

#ifndef TM_ARCH_H
#include "include/vxFudge.h"
#endif	/* TM_ARCH_H */

typedef struct dev_ent DEV_ENT;

/************************************************************************************
 * The following is deleted when used by asm_h.
 ************************************************************************************
 */
                /* function prototypes for DEV_ENT fields */

        /* cookie dispatcher routine */
typedef VOID (*DEV_CKDISP_FCT_PTR)
    (
    WORD       cookie,
    DEV_ENT   *tm_dev
    );
        /* action packet dispatcher routine */
typedef VOID (*DEV_APDISP_FCT_PTR)
    (
    WORD    *ap,
    DEV_ENT *tm_dev
    );
        /* read data routine (TC drvr only) */
typedef LWORD *(*DEV_GETDAT_FCT_PTR)
    (
    DEV_ENT *tm_dev
    );
        /* init routine */
typedef VOID (*DEV_INIT_FCT_PTR)
    (
    DEV_ENT *tm_dev
    );
        /* read alarm routine (TC drvr only) */
typedef LWORD *(*DEV_RD_ALS_FCT_PTR)
    (
    DEV_ENT *tm_dev
    );

/* The following are needed to use multicast lists and the global driver.
 */
typedef struct
    {
    WORD    crate_num;
    WORD    sel_mask;
    }   EXT_MC_ENTRY ;

typedef DEV_ENT *TC_MC_ENTRY ;

typedef union mc_list_member
    {
    EXT_MC_ENTRY    ext_tm;
    TC_MC_ENTRY     tc_tm;
    }   MC_LIST_MEMBER ;

#define Is_End_Of_MC_List(lst)  ( (lst).tc_tm == NULL )

typedef struct
    {
    COUNT   size;
    COUNT   member[TM_TABLE_SIZE];
    } TMID_LIST;

/* The following data is needed per head.
 */
typedef struct                                              
    {
    DEV_ENT        *restab;                 /* resource table */
    MC_LIST_MEMBER  tm_all [TM_TABLE_SIZE]; /* TM list */       
    TMID_LIST       tmid_all;               /* TMID list */
    }  RESOURCES ;                                          

typedef union
    {
    WORD            *bptr;  /* base pointer for single TM */
    MC_LIST_MEMBER  *mlst;  /* multicast list for multiple TM */
    } TM_DEV_BASE_T;



struct dev_ent
    {
    WORD                tmid;
    TBOOL               here;          /* hardware present? */
    TBOOL               loaded;        /* driver loaded? */
    TBOOL               tc_based;      /* TC based driver? */
    TBOOL               multiple;      /* multiple TM? */
    WORD                use_socket;    /* comm uses socket such as for digital driver (vx) */
    WORD                bank;          /* bank assignment (for multiple TM's) */   
    DEV_CKDISP_FCT_PTR  ckdisp;        /* cookie dispatcher routine */
    DEV_APDISP_FCT_PTR  apdisp;        /* action packet dispatcher routine */
    DEV_GETDAT_FCT_PTR  get_data;      /* read data routine (TC drvr only) */
    DEV_INIT_FCT_PTR    init;          /* init routine (TC drvr only) */
    DEV_RD_ALS_FCT_PTR  rd_alarms;     /* read alarm routine (TC drvr only) */
    TM_DEV_BASE_T       base;          /* TM reg base address info  */
    BYTE                *data_space;   /* entry dependent TM data (mostly for TC based TMs */
    WORD                *order;        /* read order (mult TM only) */
    DEV_ENT             *next;         /* next TM (mult TM only) */
    LWORD               flt_code;      /* last TM fault code */
    TM_ARCH_DATA	tmArchData;
    DEV_ENT             *first;        /* first TM in a multiple TM chain */

    } ;                   

#endif /* RRT_H */
