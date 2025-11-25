#ifdef CLASS_DOC 
 
NAME    - pattern object file records types (obj_record_type.h)

REVISION HISTORY 
    
    07-20-93    Ken     Added ssd record types
    09-Mar-92   JHP     Added incremental load records
    10-Sep-91   EYM     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */                       

#ifndef OBJ_REC_TYP_H
#define OBJ_REC_TYP_H 


/*                                             */
/* Each possible object file record type;       */
/* (see object file formats in object_file.hxx) */
/*                                              */

enum OBJ_REC_TYPE  
    { 
    NO_OBJ = 0,                  /*  0  no type  */
    OBJ_STRING_TYPE_REC,         /*  1  string   */
    MOD_HDR_TYPE_REC,            /*  2  module header */
    DATE_STAMP_TYPE_REC,         /*  3  modules & program date stamp */
    PAT_OFFSET_TYPE_REC,         /*  4  record with a pattern header offset */
    PAT_HDR_TYPE_REC,            /*  5  pattern header */
    CHAN_LIST_TYPE_REC,          /*  6  list of channels */
    UCODE_LIST_TYPE_REC,         /*  7  ucode list */
    WCM_TBL_TYPE_REC,            /*  8  wcm table  */
    ACM_TBL_TYPE_REC,            /*  9  wcm table  */
    CPM_DATA_TYPE_REC,           /*  A  cpm data A or B */
    DPM_DATA_TYPE_REC,           /*  B  dpm data A or B */
    CPM_MCODE_TYPE_REC,          /*  C  cpm microcode   */
    DPM_MCODE_TYPE_REC,          /*  D  dpm microcode   */
    LBL_TBL_TYPE_REC,            /*  E  label table */
    EXPR_TBL_TYPE_REC,           /*  F  expression table */
    VMS20_OBLK_TBL_TYPE_REC,     /* 10  vms20 output block table */
    VMS20_IBLK_TBL_TYPE_REC,     /* 11  vms20 input block table */
    VMS20_MCODE_TYPE_REC,        /* 12  vms20 microcode  */
    VMS8_OBLK_TBL_TYPE_REC,      /* 13  vms8 output block table  */
    VMS8_IBLK_TBL_TYPE_REC,      /* 14  vms8 input block table  */
    VMS8_MSR_BLK_TYPE_REC,       /* 15  vms8 input block table  */
    VMS8_MCODE_TYPE_REC,         /* 16  vms20 microcode  */
    SPGS_MCODE_TYPE_REC,         /* 17  spgs microcode           */
    SPGR_MCODE_TYPE_REC,         /* 18  spgr microcode           */
    MOD_SYM_TYPE_REC,            /* 19  module symbol table  */
    MOD_FMT_TYPE_REC,            /* 1A  module format table  */
    PAT_SYM_TYPE_REC,            /* 1B  pattern symbol table */
    PAT_FMT_TYPE_REC,            /* 1C  pattern format table */
    MOD_TEXT_TYPE_REC,           /* 1D  module stmts  */
    PAT_TEXT_TYPE_REC,           /* 1E  pattern stmts */
    SPGS_OBLK_TBL_TYPE_REC,      /* 1F  spgs output block table */
    SPGR_OBLK_TBL_TYPE_REC,      /* 20  spgr output block table */
    WCM_ITBL_TYPE_REC,           /* 21  WCM table - incremental load */
    ACM_ITBL_TYPE_REC,           /* 22  ACM table - incremental load */
    CPM_IDATA_TYPE_REC,          /* 23  CPM data - incremental load */
    CPM_IMCODE_TYPE_REC,         /* 24  CPM microcode - incremental load */
    DPM_IDATA_TYPE_REC,          /* 25  DPM data - incremental load */
    DPM_IMCODE_TYPE_REC,         /* 26  DPM microcode - incremental load */
    SSD_DRV_TYPE_REC,            /* 27  SSD Drive data                   */
    SSD_CMP_TYPE_REC,            /* 28  SSD Compare data                 */
    SSD_REC_TYPE_REC,            /* 29  SSD Record data                  */
    SSD_IDRV_TYPE_REC,           /* 2A  SSD Drive data - incremental load */
    SSD_ICMP_TYPE_REC,           /* 2B  SSD Compare data - incremental load */
    SSD_IREC_TYPE_REC,           /* 2C  SSD Record data - incremental load */
    SSD_BLK_TYPE_REC             /* 2D  SSD Learn Block */
    };                                          

#endif /* OBJ_REC_TYP_H */
