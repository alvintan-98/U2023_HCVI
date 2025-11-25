/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/*  dbg_cmds.h  - header file which defines all debugger related commands and 
 *                their corresponding data structures.
 * Assumes:
 *          "include/tp.h"
 *          "include/cmds.h"
 *
 *  Revision History:
 *
 *  08-23-02    phu     Alignment proj: modified code to use program counter class.
 *  04-11-02    phu     Removed ALIGN_WORD from struct defs.
 *  97-04-03    rice    Added pif_eopgm field to TC_BRKPT_REPLY_T to specify when 
 *			tcif should send PIF_CLR_EOPGM to pifcomm.
 *  07-22-94    JEC     On 8-bit elements, replaced ALIGN_WORD with ALIGN_BYTE
 *  03-29-94    alski   Added ALIGN_WORD to structs.
 *  12-04-91    FLB     Changed fields of struct DEBUG_CONTEXT as follows:
 *                              tos, bos and pc
 *                          became
 *                              cur_tos, cur_bos and cur_pc
 *                          respectively in order to eliminate symbol definition
 *                          collisions when accessing this record from assembly code.
 *  12-03-91    FLB     Added conditional for ASM_H to allow building and assembly
 *                          header from this file.
 *  04-18-91    AMM     Added field last_su_pcd to DEBUG_CONTEXT for tracking
 *                          which on_?* procedure was last set up.
 *  02-06-90    Ken     Added adr to pnum and pnum to adr commands and strcts
 *  09-18-89    FLB     Added field pgm_no to struct TC_GROW_DATA_SEG_T so that the
 *                          TC would not have to figure out which program from the
 *                          head_set in the command.
 */

#ifndef DBG_CMDS_H
#define DBG_CMDS_H


#define FIRST_DEBUGGER_CMD      (DBG_CMDS + 0x001)
                                           
#define TC_R_DEBUG_START        (DBG_CMDS + 0x006)

#define TC_GET_LOCAL            (DBG_CMDS + 0x017)
#define TC_R_GET_LOCAL          (DBG_CMDS + 0x018)

#define TC_MOD_RETURN           (DBG_CMDS + 0x021)
#define TC_R_MOD_RETURN         (DBG_CMDS + 0x022)

/* gap */

#define TC_ADR_TO_PNUM          (DBG_CMDS + 0x02b)
#define TC_R_ADR_TO_PNUM        (DBG_CMDS + 0x02c)

#define TC_PNUM_TO_ADR          (DBG_CMDS + 0x02d)
#define TC_R_PNUM_TO_ADR        (DBG_CMDS + 0x02e)

/* gap */

#define TC_RPL_MVTAB            (DBG_CMDS + 0x033)
#define TC_R_RPL_MVTAB          (DBG_CMDS + 0x034)

#ifdef UNUSED_CADENCE
#define TC_GET_SELECTED_SITE_LIST    (DBG_CMDS + 0x035)
#define TC_R_GET_SELECTED_SITE_LIST  (DBG_CMDS + 0x036)

#define TC_GET_ACTIVE_SITE_LIST    (DBG_CMDS + 0x037)
#define TC_R_GET_ACTIVE_SITE_LIST  (DBG_CMDS + 0x038)

#define TC_RPL_CLSTAB           (DBG_CMDS + 0x039)
#define TC_R_RPL_CLSTAB         (DBG_CMDS + 0x03a)
#endif // UNUSED_CADENCE

#define LAST_DEBUGGER_CMD       (DBG_CMDS + 0x3ff)


/*
 * This one is for breakpoints in the debugger
 */                         
typedef struct
    {
    COUNT  proc_num /*ALIGN_WORD*/;     /* which procedure  */
    LWORD  *location /*ALIGN_WORD*/;    /* absolute pc      */
    LWORD  old_opcode /*ALIGN_WORD*/;   /* opcode replaced by Trap instruction */
    } TC_BRKPT; 
            
#ifdef UNUSED_CADENCE
typedef struct
    {
    BOOL    force /*ALIGN_WORD*/;         
    } TC_DEBUG_END_T;

/* defines codes for storage classes (dclass) */

#define D_DATA               1
#define D_GLOBAL             D_DATA
#define D_STATIC             D_DATA
#define D_CONST              D_DATA             
#define D_LOCAL              2
#define D_PARM_BY_REF        3
#define D_ABSOLUTE           4
#define D_ARRAY_REF          5
#define D_CLASS              6
#define D_CLASS_PARM_BY_REF  7
#define D_CLASS_ARRAY_REF    8

typedef struct
    {
    WORD    dclass /*ALIGN_WORD*/;                 /* Local, Global, AP ?      */
    LCOUNT  doffset /*ALIGN_WORD*/;                /* where, relative to seg   */
    LWORD   dsize /*ALIGN_WORD*/;                  /* How many bytes           */
    LCOUNT  dindex /*ALIGN_WORD*/;                 /* array index if array ref */
    } TC_EXAM_DATA_T;

typedef struct
    {               
    LCOUNT          entries /*ALIGN_WORD*/;        /* how many entries to exam  */
    TC_EXAM_DATA_T  data1 /*ALIGN_WORD*/;          /* first instance to examine */
    } TC_EXAM_LIST_T;
                      
typedef struct
    {
    LWORD   len /*ALIGN_WORD*/;                    /* length of data asked for  */
    WORD    data /*ALIGN_WORD*/;                   /* first word of data        */
    } TC_R_EXAM_DATA_T;
        
#define MAX_SET_DBUF (MAX_MBUF - sizeof(WORD) - sizeof(LCOUNT))
typedef struct
    {
    WORD    dclass /*ALIGN_WORD*/;                 /* Local, Global, AP ?      */
    LCOUNT  doffset /*ALIGN_WORD*/;                /* where, relative to seg   */
    LWORD   dsize /*ALIGN_WORD*/;                  /* How many bytes per elem  */
    LCOUNT  dindex /*ALIGN_WORD*/;                 /* array index if array ref */
    } TC_SET_DATA_T;
         
typedef struct
    {
    WORD    dclass /*ALIGN_WORD*/;
    LCOUNT  doffset /*ALIGN_WORD*/;
    LWORD   dsize /*ALIGN_WORD*/;
    } TC_SET_DATA_HDR;

typedef struct
    {               
    COUNT           entries /*ALIGN_WORD*/;        /* how many entries to set   */
    TC_SET_DATA_T   data1;          /* first instance to set     */
    } TC_SET_LIST_T;
                          
typedef struct
    {
    LCOUNT  data_size /*ALIGN_WORD*/;
    COUNT   pgm_no /*ALIGN_WORD*/;
    } TC_GROW_DATA_SEG_T;
                       
typedef struct
    {
    LCOUNT  rel_pc /*ALIGN_WORD*/;
    } TC_MOD_RETURN_T;
#endif // UNUSED_CADENCE

/* for the GO_UNTIL debugger command, up to MAX_BREAKPOINTS separate
 * breakpoints can be set with one command.
 */ 

#define MAX_BREAKPOINTS 32

#ifdef UNUSED_CADENCE
typedef struct
    {
    COUNT  pcd_no /*ALIGN_WORD*/;
    LCOUNT rel_pc /*ALIGN_WORD*/;
    LWORD       ln /*ALIGN_WORD*/;
    } TC_BP_T;  

            
typedef struct
    {
    COUNT   pgm_no /*ALIGN_WORD*/;                 /* which program             */
    COUNT   pcd_no /*ALIGN_WORD*/;                 /* which procedure to resume */
    LCOUNT  rel_pc /*ALIGN_WORD*/;                 /* where to resume           */
    COUNT   bp_cnt /*ALIGN_WORD*/;                 /* how many breakpoints here */
    TC_BP_T bp_1;                   /* the first breakpoint set  */
    } TC_GO_UNTIL_T; 



typedef struct
    {
    LWORD  addr /*ALIGN_WORD*/;
    LWORD  type /*ALIGN_WORD*/;
    LWORD  igen /*ALIGN_WORD*/;
    LWORD  pnum /*ALIGN_WORD*/;
    LWORD  ld_adr /*ALIGN_WORD*/;
    } TC_ADR_TO_PNUM_T;

#define PNUM_TO_ADR_IGEN1    1
#define PNUM_TO_ADR_IGEN2    2


typedef struct
    {
    LWORD  pnum /*ALIGN_WORD*/;
    LWORD  type /*ALIGN_WORD*/;
    LWORD  ld_adr1 /*ALIGN_WORD*/;
    LWORD  ld_adr2 /*ALIGN_WORD*/;
    LWORD  flag /*ALIGN_WORD*/;            
    }TC_PNUM_TO_ADR_T;


typedef struct
    {
    COUNT  pgm_no /*ALIGN_WORD*/;
    LCOUNT tab_size /*ALIGN_WORD*/;
    } TC_RPL_TAB_T;               /* Used for both TC_RPL_CLSTAB and TC_RPL_MVTAB */ 
#endif // UNUSED_CADENCE

#endif /* DBG_CMDS_H */
