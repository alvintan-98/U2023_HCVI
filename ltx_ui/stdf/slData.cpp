/*
 *  slData.c  --  STDF file lister data tables
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  99-10-18    lembo    LTXun07084 - Modified to support data stored in Nibbles.
 *  96-03-04    lembo    SPR 6231 - Modified to work with STDF version 3 and 4
 *  95-06-22    nonny    Added #include <stdarg.h> - needed for Apollo 6.9
 *                       and Sun gcc compilers
 *  20-Jun-91   JCC     Created
 */

#include <stdio.h>
#include <stdarg.h>

#include "slDefs.h"

DataType    Cxn =	{ "C*n",    "Var Len Ascii",	    ScanString,	  0 };
DataType    Cx1 =	{ "C*1",    "Fixed Len Ascii",	    ScanString,	  1 };
DataType    Cx3 =	{ "C*3",    "Fixed Len Ascii",	    ScanString,	  3 };
DataType    Cx7 =	{ "C*7",    "Fixed Len Ascii",	    ScanString,	  7 };
DataType    Bxn =	{ "B*n",    "Var Len Binary",	    ScanBinary,	  0 };
DataType    Bx1 =	{ "B*1",    "Fixed Len Binary",     ScanBinary,	  1 };
DataType    Ix1 =	{ "I*1",    "Signed Char",	        ScanChar,	  1 };
DataType    Ix2 =	{ "I*2",    "Signed Short",	        ScanShort,    2 };
DataType    Ix4 =	{ "I*4",    "Signed Long",	        ScanLong,	  4 };
DataType    Ux1 =	{ "U*1",    "Unsigned Char",        ScanUChar,    1 };
DataType    Ux2 =	{ "U*2",    "Unsigned Short",       ScanUShort,   2 };
DataType    Ux4 =	{ "U*4",    "Unsigned Long",        ScanULong,    4 };
DataType    Ux8 =	{ "U*8",    "Unsigned Long Long",   ScanQLong,    8 };
DataType    Rx4 =	{ "R*4",    "Float",                ScanFloat,    4 };
DataType    Rx8 =	{ "R*8",    "Double",               ScanDouble,   8 };
DataType    Nx1 =	{ "N*1",    "Unsigned Char",        ScanNibble,   1 };
DataType    Dxn =	{ "D*n",    "Var Len Binary",	    ScanBef,      0 };


/*================================================================

                    STDF Version 3 and 4 Records

================================================================*/

FieldType   FARfields [] =
    {
    {	"CPU_TYPE", &Ux1,   0, "" },
    {	"STDF_VER", &Ux1,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   WCRfields [] =
    {
    {	"WAFR_SIZ", &Rx4,   0, "" },
    {	"DIE_HT",   &Rx4,   0, "" },
    {	"DIE_WID",  &Rx4,   0, "" },
    {	"WF_UNITS", &Ux1,   0, "" },
    {	"WF_FLAT",  &Cx1,   0, "" },
    {	"CENTER_X", &Ix2,   0, "" },
    {	"CENTER_Y", &Ix2,   0, "" },
    {	"POS_X",    &Cx1,   0, "" },
    {	"POS_Y",    &Cx1,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   BPSfields [] =
    {
    {	"SEQ_NAME", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   EPSfields [] =
    {
    {   NULL, NULL, 0, NULL    }
    };

FieldType   GDRfields [] =
    {
    {	"FLD_CNT",  &Ux2,   0, "" },
#if 0
    {	"GEN_DATA", &Vxn,   0, "" },
#endif
    {   NULL, NULL, 0, NULL    }
    };

FieldType   DTRfields [] =
    {
    {	"TEXT_DAT", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

/*================================================================

                    STDF Version 3 Records

================================================================*/

FieldType   MIRfields [] =
    {
    {	"CPU_TYPE", &Ux1,   0, "" },
    {	"STDF_VER", &Ux1,   0, "" },
    {	"MODE_COD", &Cx1,   0, "" },
    {	"STAT_NUM", &Ux1,   0, "" },
    {	"TEST_COD", &Cx3,   0, "" },
    {	"RTST_COD", &Cx1,   0, "" },
    {	"PROT_COD", &Cx1,   0, "" },
    {	"CMOD_COD", &Cx1,   0, "" },
    {	"SETUP_T",  &Ux4,   0, "" },
    {	"START_T",  &Ux4,   0, "" },
    {	"LOT_ID",   &Cxn,   0, "" },
    {	"PART_TYP", &Cxn,   0, "" },
    {	"JOB_NAM",  &Cxn,   0, "" },
    {	"OPER_NAM", &Cxn,   0, "" },
    {	"NODE_NAM", &Cxn,   0, "" },
    {	"TSTR_TYP", &Cxn,   0, "" },
    {	"EXEC_TYP", &Cxn,   0, "" },
    {	"SUPR_NAM", &Cxn,   0, "" },
    {	"HAND_ID",  &Cxn,   0, "" },
    {	"SBLOT_ID", &Cxn,   0, "" },
    {	"JOB_REV",  &Cxn,   0, "" },
    {	"PROC_ID",  &Cxn,   0, "" },
    {	"PRB_CARD", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   MRRfields [] =
    {
    {	"FINISH_T", &Ux4,   0, "" },
    {	"PART_CNT", &Ux4,   0, "" },
    {	"RTST_CNT", &Ix4,   0, "" },
    {	"ABRT_CNT", &Ix4,   0, "" },
    {	"GOOD_CNT", &Ix4,   0, "" },
    {	"FUNC_CNT", &Ix4,   0, "" },
    {	"DISP_COD", &Cx1,   0, "" },
    {	"USR_DESC", &Cxn,   0, "" },
    {	"EXC_DESC", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   HBRfields [] =
    {
    {	"HBIN_NUM", &Ux2,   0, "" },
    {	"HBIN_CNT", &Ux4,   0, "" },
    {	"HBIN_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   SBRfields [] =
    {
    {	"SBIN_NUM", &Ux2,   0, "" },
    {	"SBIN_CNT", &Ux4,   0, "" },
    {	"SBIN_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PMRfields [] =
    {
    {	"CHAN_CNT", &Ux2,   0, "" },
    {	"NAME_CNT", &Ux2,   0, "" },
#if 0
    {	"CHAN_NUM", &Ux2,   0, "" },
    {	"PIN_NAME", &Cxn,   0, "" },
#endif
    {   NULL, NULL, 0, NULL    }
    };

FieldType   WIRfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"PAD_BYTE", &Bx1,   0, "" },
    {	"START_T",  &Ux4,   0, "" },
    {	"WAFER_ID", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   WRRfields [] =
    {
    {	"FINISH_T", &Ux4,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"PAD_BYTE", &Bx1,   0, "" },
    {	"PART_CNT", &Ux4,   0, "" },
    {	"RTST_CNT", &Ix4,   0, "" },
    {	"ABRT_CNT", &Ix4,   0, "" },
    {	"GOOD_CNT", &Ix4,   0, "" },
    {	"FUNC_CNT", &Ix4,   0, "" },
    {	"WAFER_ID", &Cxn,   0, "" },
    {	"HAND_ID",  &Cxn,   0, "" },
    {	"PRB_CARD", &Cxn,   0, "" },
    {	"USR_DESC", &Cxn,   0, "" },
    {	"EXC_DESC", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PIRfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"X_COORD",  &Ix2,   0, "" },
    {	"Y_COORD",  &Ix2,   0, "" },
    {	"PART_ID",  &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PRRfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"NUM_TEST", &Ux2,   0, "" },
    {	"HARD_BIN", &Ux2,   0, "" },
    {	"SOFT_BIN", &Ux2,   0, "" },
    {	"PART_FLG", &Bx1,   0, "" },
    {	"PAD_BYTE", &Bx1,   0, "" },
    {	"X_COORD",  &Ix2,   0, "" },
    {	"Y_COORD",  &Ix2,   0, "" },
    {	"PART_ID",  &Cxn,   0, "" },
    {	"PART_TXT", &Cxn,   0, "" },
    {	"PART_FIX", &Bxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PDRfields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"DESC_FLG", &Bx1,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"RES_SCAL", &Ix1,   0, "" },
    {	"UNITS",    &Cx7,   0, "" },
    {	"RES_LDIG", &Ux1,   0, "" },
    {	"RES_RDIG", &Ux1,   0, "" },
    {	"LLM_SCAL", &Ix1,   0, "" },
    {	"HLM_SCAL", &Ix1,   0, "" },
    {	"LLM_LDIG", &Ux1,   0, "" },
    {	"LLM_RDIG", &Ux1,   0, "" },
    {	"HLM_LDIG", &Ux1,   0, "" },
    {	"HLM_RDIG", &Ux1,   0, "" },
    {	"LO_LIMIT", &Rx4,   0, "" },
    {	"HI_LIMIT", &Rx4,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   FDRfields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"DESC_FLG", &Bx1,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   TSRfields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"EXEC_CNT", &Ix4,   0, "" },
    {	"FAIL_CNT", &Ix4,   0, "" },
    {	"ALRM_CNT", &Ix4,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"PAD_BYTE", &Bx1,   0, "" },
    {	"TEST_MIN", &Rx4,   0, "" },
    {	"TEST_MAX", &Rx4,   0, "" },
    {	"TST_MEAN", &Rx4,   0, "" },
    {	"TST_SDEV", &Rx4,   0, "" },
    {	"TST_SUMS", &Rx4,   0, "" },
    {	"TST_SQRS", &Rx4,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PTRfields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_FLG", &Bx1,   0, "" },
    {	"PARM_FLG", &Bx1,   0, "" },
    {	"RESULT",   &Rx4,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"RES_SCAL", &Ix1,   0, "" },
    {	"RES_LDIG", &Ux1,   0, "" },
    {	"RES_RDIG", &Ux1,   0, "" },
    {	"DESC_FLG", &Bx1,   0, "" },
    {	"UNITS",    &Cx7,   0, "" },
    {	"LLM_SCAL", &Ix1,   0, "" },
    {	"HLM_SCAL", &Ix1,   0, "" },
    {	"LLM_LDIG", &Ux1,   0, "" },
    {	"LLM_RDIG", &Ux1,   0, "" },
    {	"HLM_LDIG", &Ux1,   0, "" },
    {	"HLM_RDIG", &Ux1,   0, "" },
    {	"LO_LIMIT", &Rx4,   0, "" },
    {	"HI_LIMIT", &Rx4,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {	"TEST_TXT", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   FTRfields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_FLG", &Bx1,   0, "" },
    {	"DESC_FLG", &Bx1,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"TIME_SET", &Ux1,   0, "" },
    {	"VECT_ADR", &Ux4,   0, "" },
    {	"CYCL_CNT", &Ux4,   0, "" },
    {	"REPT_CNT", &Ux2,   0, "" },
    {	"PCP_ADDR", &Ux2,   0, "" },
    {	"NUM_FAIL", &Ux4,   0, "" },
    {	"FAIL_PIN", &Bxn,   0, "" },
    {	"VECT_DAT", &Bxn,   0, "" },
    {	"DEV_DAT",  &Bxn,   0, "" },
    {	"RPIN_MAP", &Bxn,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {	"TEST_TXT", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   SHBfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"HBIN_NUM", &Ux2,   0, "" },
    {	"HBIN_CNT", &Ux4,   0, "" },
    {	"HBIN_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   SSBfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"SBIN_NUM", &Ux2,   0, "" },
    {	"SBIN_CNT", &Ux4,   0, "" },
    {	"SBIN_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   STSfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"EXEC_CNT", &Ix4,   0, "" },
    {	"FAIL_CNT", &Ix4,   0, "" },
    {	"ALRM_CNT", &Ix4,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"PAD_BYTE", &Bx1,   0, "" },
    {	"TEST_MIN", &Rx4,   0, "" },
    {	"TEST_MAX", &Rx4,   0, "" },
    {	"TST_MEAN", &Rx4,   0, "" },
    {	"TST_SDEV", &Rx4,   0, "" },
    {	"TST_SUMS", &Rx4,   0, "" },
    {	"TST_SQRS", &Rx4,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {	"TEST_LBL", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   SCRfields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"FINISH_T", &Ux4,   0, "" },
    {	"PART_CNT", &Ux4,   0, "" },
    {	"RTST_CNT", &Ix4,   0, "" },
    {	"ABRT_CNT", &Ix4,   0, "" },
    {	"GOOD_CNT", &Ix4,   0, "" },
    {	"FUNC_CNT", &Ix4,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

RecordType  Ver3RecTable [] =
    {
    { "FAR", 0, 10,  FARfields, 2,  MAX_STDF_REC},
    { "MIR", 1, 10,  MIRfields, 17, MAX_STDF_REC},
    { "MRR", 1, 20,  MRRfields, 2,  MAX_STDF_REC},
    { "HBR", 1, 40,  HBRfields, 2,  MAX_STDF_REC},
    { "SBR", 1, 50,  SBRfields, 2,  MAX_STDF_REC},
    { "PMR", 1, 60,  PMRfields, 2,  MAX_STDF_REC},
    { "WIR", 2, 10,  WIRfields, 3,  MAX_STDF_REC},
    { "WRR", 2, 20,  WRRfields, 4,  MAX_STDF_REC},
    { "WCR", 2, 30,  WCRfields, 0,  MAX_STDF_REC},
    { "PIR", 5, 10,  PIRfields, 2,  MAX_STDF_REC},
    { "PRR", 5, 20,  PRRfields, 6,  MAX_STDF_REC},
    { "PDR", 10, 10, PDRfields, 5,  MAX_STDF_REC},
    { "FDR", 10, 20, FDRfields, 1,  MAX_STDF_REC},
    { "TSR", 10, 30, TSRfields, 1,  MAX_STDF_REC},
    { "PTR", 15, 10, PTRfields, 6,  MAX_STDF_REC},
    { "FTR", 15, 20, FTRfields, 4,  MAX_STDF_REC},
    { "BPS", 20, 10, BPSfields, 0,  MAX_STDF_REC},
    { "EPS", 20, 20, EPSfields, 0,  MAX_STDF_REC},
    { "SHB", 25, 10, SHBfields, 4,  MAX_STDF_REC},
    { "SSB", 25, 20, SSBfields, 4,  MAX_STDF_REC},
    { "STS", 25, 30, STSfields, 3,  MAX_STDF_REC},
    { "SCR", 25, 40, SCRfields, 4,  MAX_STDF_REC},
    { "GDR", 50, 10, GDRfields, 1,  MAX_STDF_REC},
    { "DTR", 50, 30, DTRfields, 1,  MAX_STDF_REC},
    { NULL, 0, 0, NULL, 0, MAX_STDF_REC}
    };

/*================================================================

                    STDF Version 4 Records

================================================================*/


FieldType   ATR4fields [] =
    {
    {   "MOD_TIM",  &Ux4,   0, "" },
    {   "CMD_LINE", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   MIR4fields [] =
    {
    {	"SETUP_T",  &Ux4,   0, "" },
    {	"START_T",  &Ux4,   0, "" },
    {	"STAT_NUM", &Ux1,   0, "" },
    {	"MODE_COD", &Cx1,   0, "" },
    {	"RTST_COD", &Cx1,   0, "" },
    {	"PROT_COD", &Cx1,   0, "" },
    {   "BURN_TIM", &Ux2,   0, "" },
    {	"CMOD_COD", &Cx1,   0, "" },
    {	"LOT_ID",   &Cxn,   0, "" },
    {	"PART_TYP", &Cxn,   0, "" },
    {	"NODE_NAM", &Cxn,   0, "" },
    {	"TSTR_TYP", &Cxn,   0, "" },
    {	"JOB_NAM",  &Cxn,   0, "" },
    {	"JOB_REV",  &Cxn,   0, "" },
    {   "SBLOT_ID", &Cxn,   0, "" },
    {	"OPER_NAM", &Cxn,   0, "" },
    {	"EXEC_TYP", &Cxn,   0, "" },
    {	"EXEC_VER", &Cxn,   0, "" },
    {	"TEST_COD", &Cxn,   0, "" },
    {	"TST_TEMP", &Cxn,   0, "" },
    {	"USER_TXT", &Cxn,   0, "" },
    {	"AUX_FILE", &Cxn,   0, "" },
    {	"PKG_TYP",  &Cxn,   0, "" },
    {   "FAMLY_ID", &Cxn,   0, "" },
    {   "DATE_COD", &Cxn,   0, "" },
    {   "FACIL_ID", &Cxn,   0, "" },
    {   "FLOOR_ID", &Cxn,   0, "" },
    {	"PROC_ID",  &Cxn,   0, "" },
    {	"OPER_FRQ", &Cxn,   0, "" },
    {	"SPEC_NAM", &Cxn,   0, "" },
    {	"SPEC_VER", &Cxn,   0, "" },
    {	"FLOW_ID",  &Cxn,   0, "" },
    {	"SETUP_ID", &Cxn,   0, "" },
    {	"DSGN_REV", &Cxn,   0, "" },
    {	"ENG_ID",   &Cxn,   0, "" },
    {	"ROM_COD",  &Cxn,   0, "" },
    {	"SERL_NUM", &Cxn,   0, "" },
    {	"SUPR_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   MRR4fields [] =
    {
    {	"FINISH_T", &Ux4,   0, "" },
    {	"DISP_COD", &Cx1,   0, "" },
    {	"USR_DESC", &Cxn,   0, "" },
    {	"EXC_DESC", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PCR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"PART_CNT", &Ux4,   0, "" },
    {	"RTST_CNT", &Ux4,   0, "" },
    {	"ABRT_CNT", &Ux4,   0, "" },
    {	"GOOD_CNT", &Ux4,   0, "" },
    {	"FUNC_CNT", &Ux4,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   HBR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"HBIN_NUM", &Ux2,   0, "" },
    {	"HBIN_CNT", &Ux4,   0, "" },
    {	"HBIN_PF",  &Cx1,   0, "" },
    {	"HBIN_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   SBR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"SBIN_NUM", &Ux2,   0, "" },
    {	"SBIN_CNT", &Ux4,   0, "" },
    {	"HSIN_PF",  &Cx1,   0, "" },
    {	"SBIN_NAM", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PMR4fields [] =
    {
    {	"PMR_INDX", &Ux2,   0, "" },
    {	"CHAN_TYP", &Ux2,   0, "" },
    {	"CHAN_NAM", &Cxn,   0, "" },
    {	"PHY_NAM",  &Cxn,   0, "" },
    {	"LOG_NAM",  &Cxn,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PGR4fields [] =
    {
    {	"GRP_INDX", &Ux2,   0, "" },
    {	"GRP_NAM",  &Cxn,   0, "" },
    {	"INDX_CNT", &Ux2,   1, "" },
    {	"PMR_INDX", &Ux2,   2, "INDX_CNT" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PLR4fields [] =
    {
    {	"GRP_CNT",  &Ux2,   1, "" },
    {	"GRP_INDX", &Ux2,   2, "GRP_CNT" },
    {	"GRP_MODE", &Ux2,   2, "GRP_CNT" },
    {	"GRP_RADX", &Ux1,   2, "GRP_CNT" },
    {	"PGM_CHAR", &Cxn,   2, "GRP_CNT" },
    {	"RTN_CHAR", &Cxn,   2, "GRP_CNT" },
    {	"PGM_CHAL", &Cxn,   2, "GRP_CNT" },
    {	"RTN_CHAL", &Cxn,   2, "GRP_CNT" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   RDR4fields [] =
    {
    {	"NUM_BINS", &Ux2,   1, "" },
    {	"RTST_BIN", &Ux2,   2, "NUM_BINS" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   SDR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_GRP", &Ux1,   0, "" },
    {	"SITE_CNT", &Ux1,   1, "" },
    {	"SITE_NUM", &Ux1,   2, "SITE_CNT" },
    {	"HAND_TYP", &Cxn,   0, "" },
    {	"HAND_ID",  &Cxn,   0, "" },
    {	"CARD_TYP", &Cxn,   0, "" },
    {	"CARD_ID",  &Cxn,   0, "" },
    {	"LOAD_TYP", &Cxn,   0, "" },
    {	"LOAD_ID",  &Cxn,   0, "" },
    {	"DIB_TYP",  &Cxn,   0, "" },
    {	"DIB_ID",   &Cxn,   0, "" },
    {	"CABL_TYP", &Cxn,   0, "" },
    {	"CABL_ID",  &Cxn,   0, "" },
    {	"CONT_TYP", &Cxn,   0, "" },
    {	"CONT_ID",  &Cxn,   0, "" },
    {	"LASR_TYP", &Cxn,   0, "" },
    {	"LASR_ID",  &Cxn,   0, "" },
    {	"EXTR_TYP", &Cxn,   0, "" },
    {	"EXTR_ID",  &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   WIR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_GRP", &Ux1,   0, "" },
    {	"START_T",  &Ux4,   0, "" },
    {	"WAFER_ID", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   WRR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_GRP", &Ux1,   0, "" },
    {	"FINISH_T", &Ux4,   0, "" },
    {	"PART_CNT", &Ux4,   0, "" },
    {	"RTST_CNT", &Ux4,   0, "" },
    {	"ABRT_CNT", &Ux4,   0, "" },
    {	"GOOD_CNT", &Ux4,   0, "" },
    {	"FUNC_CNT", &Ux4,   0, "" },
    {	"WAFER_ID", &Cxn,   0, "" },
    {	"FABWF_ID", &Cxn,   0, "" },
    {	"FRAME_ID", &Cxn,   0, "" },
    {	"MASK_ID",  &Cxn,   0, "" },
    {	"USR_DESC", &Cxn,   0, "" },
    {	"EXC_DESC", &Cxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PIR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PRR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"PART_FLG", &Bx1,   0, "" },
    {	"NUM_TEST", &Ux2,   0, "" },
    {	"HARD_BIN", &Ux2,   0, "" },
    {	"SOFT_BIN", &Ux2,   0, "" },
    {	"X_COORD",  &Ix2,   0, "" },
    {	"Y_COORD",  &Ix2,   0, "" },
    {	"TEST_T",   &Ux4,   0, "" },
    {	"PART_ID",  &Cxn,   0, "" },
    {	"PART_TXT", &Cxn,   0, "" },
    {	"PART_FIX", &Bxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   TSR4fields [] =
    {
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_TYP", &Cx1,   0, "" },
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"EXEC_CNT", &Ux4,   0, "" },
    {	"FAIL_CNT", &Ux4,   0, "" },
    {	"ALRM_CNT", &Ux4,   0, "" },
    {	"TEST_NAM", &Cxn,   0, "" },
    {	"SEQ_NAME", &Cxn,   0, "" },
    {	"TEST_LBL", &Cxn,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"TEST_TIM", &Rx4,   0, "" },
    {	"TEST_MIN", &Rx4,   0, "" },
    {	"TEST_MAX", &Rx4,   0, "" },
    {	"TST_SUMS", &Rx4,   0, "" },
    {	"TST_SQRS", &Rx4,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PTR4fields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_FLG", &Bx1,   0, "" },
    {	"PARM_FLG", &Bx1,   0, "" },
    {	"RESULT",   &Rx4,   0, "" },
    {	"TEST_TXT", &Cxn,   0, "" },
    {	"ALARM_ID", &Cxn,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"RES_SCAL", &Ix1,   0, "" },
    {	"LLM_SCAL", &Ix1,   0, "" },
    {	"HLM_SCAL", &Ix1,   0, "" },
    {	"LO_LIMIT", &Rx4,   0, "" },
    {	"HI_LIMIT", &Rx4,   0, "" },
    {	"UNITS",    &Cxn,   0, "" },
    {	"C_RESFMT", &Cxn,   0, "" },
    {	"C_LLMFMT", &Cxn,   0, "" },
    {	"C_HLMFMT", &Cxn,   0, "" },
    {	"LO_SPEC",  &Rx4,   0, "" },
    {	"HI_SPEC",  &Rx4,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   MPR4fields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_FLG", &Bx1,   0, "" },
    {	"PARM_FLG", &Bx1,   0, "" },
    {	"RTN_ICNT", &Ux2,   1, "" },
    {	"RSLT_CNT", &Ux2,   1, "" },
    {	"RTN_STAT", &Nx1,   2, "RTN_ICNT" },
    {	"RTN_RSLT", &Rx4,   2, "RSLT_CNT" },
    {	"TEST_TXT", &Cxn,   0, "" },
    {	"ALARM_ID", &Cxn,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },    
    {	"RES_SCAL", &Ix1,   0, "" },
    {	"LLM_SCAL", &Ix1,   0, "" },
    {	"HLM_SCAL", &Ix1,   0, "" },
    {	"LO_LIMIT", &Rx4,   0, "" },
    {	"HI_LIMIT", &Rx4,   0, "" },
    {	"START_IN", &Rx4,   0, "" },
    {	"INCR_IN",  &Rx4,   0, "" },
    {	"RTN_INDX", &Ux2,   2, "RTN_ICNT" },
    {	"UNITS",    &Cxn,   0, "" },
    {	"UNITS_IN", &Cxn,   0, "" },
    {	"C_RESFMT", &Cxn,   0, "" },
    {	"C_LLMFMT", &Cxn,   0, "" },
    {	"C_HLMFMT", &Cxn,   0, "" },
    {	"LO_SPEC",  &Rx4,   0, "" },
    {	"HI_SPEC",  &Rx4,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   FTR4fields [] =
    {
    {	"TEST_NUM", &Ux4,   0, "" },
    {	"HEAD_NUM", &Ux1,   0, "" },
    {	"SITE_NUM", &Ux1,   0, "" },
    {	"TEST_FLG", &Bx1,   0, "" },
    {	"OPT_FLAG", &Bx1,   0, "" },
    {	"CYCL_CNT", &Ux4,   0, "" },
    {	"REL_VADR", &Ux4,   0, "" },
    {	"REPT_CNT", &Ux4,   0, "" },
    {	"NUM_FAIL", &Ux4,   0, "" },
    {	"XFAIL_AD", &Ix4,   0, "" },
    {	"YFAIL_AD", &Ix4,   0, "" },
    {	"VECT_OFF", &Ix2,   0, "" },
    {	"RTN_ICNT", &Ux2,   1, "" },
    {	"PGM_ICNT", &Ux2,   1, "" },
    {	"RTN_INDX", &Ux2,   2, "RTN_ICNT" },
    {	"RTN_STAT", &Nx1,   2, "RTN_ICNT" },
    {	"PGM_INDX", &Ux2,   2, "PGM_ICNT" },
    {	"PGM_STAT", &Nx1,   2, "PGM_ICNT" },
    {	"FAIL_PIN", &Dxn,   0, "" },
    {	"VECT_NAM", &Cxn,   0, "" },
    {	"TIME_SET", &Cxn,   0, "" },
    {	"OP_CODE",  &Cxn,   0, "" },
    {	"TEST_TXT", &Cxn,   0, "" },
    {	"ALARM_ID", &Cxn,   0, "" },
    {	"PROG_TXT", &Cxn,   0, "" },
    {	"RSLT_TXT", &Cxn,   0, "" },
    {	"PATG_NUM", &Ux1,   0, "" },
    {	"SPIN_MAP", &Dxn,   0, "" },
    {   NULL, NULL, 0, NULL    }
    };

/*================================================================

                    STDF Version 4 Scan.2007.1 Records

================================================================*/


FieldType   VUR4fields [] =
    {
    {   "UPD_CNT",  &Ux1,   1, "" },
    {   "UPD_NAM",  &Cxn,   2, "UPD_CNT" },
    {   NULL, NULL, 0, NULL    }
    };

FieldType   PSR4fields [] =
    {
    {  "CONT_FLG",  &Bx1,   0, "" },
    {  "PSR_INDX",  &Ux2,   0, "" },
    {  "PSR_NAME",  &Cxn,   0, "" },
    {   "OPT_FLG",  &Bx1,   0, "" },
    {  "TOTP_CNT",  &Ux2,   0, "" },
    {  "LOCP_CNT",  &Ux2,   1, "" },
    {   "PAT_BGN",  &Ux8,   2, "LOCP_CNT" },
    {   "PAT_END",  &Ux8,   2, "LOCP_CNT" },
    {  "PAT_FILE",  &Cxn,   2, "LOCP_CNT" },
    {   "PAT_LBL",  &Cxn,   2, "LOCP_CNT" },
    {  "FILE_UID",  &Cxn,   2, "LOCP_CNT" },
    {  "ATPG_DSC",  &Cxn,   2, "LOCP_CNT" },
    {    "SRC_ID",  &Cxn,   2, "LOCP_CNT" },
    };
FieldType   STR4fields [] =
    {
    {  "CONT_FLG",  &Bx1,   0, "" },
    {  "TEST_NUM",  &Ux4,   0, "" },
    {  "HEAD_NUM",  &Ux1,   0, "" },
    {  "SITE_NUM",  &Ux1,   0, "" },
    {   "PSR_REF",  &Ux2,   0, "" },
    {  "TEST_FLG",  &Bx1,   0, "" },
    {   "LOG_TYP",  &Cxn,   0, "" },
    {  "TEST_TXT",  &Cxn,   0, "" },
    {  "ALARM_ID",  &Cxn,   0, "" },
    {  "PROG_TXT",  &Cxn,   0, "" },
    {  "RSLT_TXT",  &Cxn,   0, "" },
    {     "Z_VAL",  &Ux1,   0, "" },
    {   "FMU_FLG",  &Bx1,   0, "" },
    {  "MASK_MAP",  &Dxn,   0, "" },
    {   "FAL_MAP",  &Dxn,   0, "" },
    {   "CYC_CNT",  &Ux8,   0, "" },
    {  "TOTF_CNT",  &Ux4,   0, "" },
    {  "TOTL_CNT",  &Ux4,   0, "" },
    {  "CYC_BASE",  &Ux8,   0, "" },
    {  "BIT_BASE",  &Ux4,   0, "" },
    {  "COND_CNT",  &Ux2,   1, "" },
    {   "LIM_CNT",  &Ux2,   1, "" },
    {  "CYC_SIZE",  &Ux1,   0, "" },
    {  "PMR_SIZE",  &Ux1,   0, "" },
    {  "CHN_SIZE",  &Ux1,   0, "" },
    {  "PAT_SIZE",  &Ux1,   0, "" },
    {  "BIT_SIZE",  &Ux1,   0, "" },
    {   "U1_SIZE",  &Ux1,   0, "" },
    {   "U2_SIZE",  &Ux1,   0, "" },
    {   "U3_SIZE",  &Ux1,   0, "" },
    {  "UTX_SIZE",  &Ux1,   0, "" },
    {   "CAP_BGN",  &Ux2,   0, "" },
    {  "LIM_INDX",  &Ux2,   2, "LIM_CNT" },
    {  "LIM_SPEC",  &Ux4,   2, "LIM_CNT" },
    {  "COND_LST",  &Cxn,   2, "COND_CNT" },
    {  "CYCO_CNT",  &Ux2,   1, "" },
    {  "CYC_OFST",  &Ux8,   2, "CYCO_CNT" },
    {   "PMR_CNT",  &Ux2,   1, "" },
    {  "PMR_INDX",  &Ux2,   2, "PMR_CNT" },
    {   "CHN_CNT",  &Ux2,   1, "" },
    {   "CHN_NUM",  &Ux4,   2, "CHN_CNT" },
    {   "EXP_CNT",  &Ux2,   1, "" },
    {  "EXP_DATA",  &Ux1,   2, "EXP_CNT" },
    {   "CAP_CNT",  &Ux2,   1, "" },
    {  "CAP_DATA",  &Ux1,   2, "CAP_CNT" },
    {   "NEW_CNT",  &Ux2,   1, "" },
    {  "NEW_DATA",  &Ux1,   2, "NEW_CNT" },
    {   "PAT_CNT",  &Ux2,   1, "" },
    {   "PAT_NUM",  &Ux2,   2, "PAT_CNT" },
    {  "BPOS_CNT",  &Ux2,   1, "" },
    {   "BIT_POS",  &Ux4,   2, "BPOS_CNT" },
    {  "USR1_CNT",  &Ux2,   1, "" },
    {      "USR1",  &Ux4,   2, "USR1_CNT" },
    {  "USR2_CNT",  &Ux2,   1, "" },
    {      "USR2",  &Ux2,   2, "USR2_CNT" },
    {  "USR3_CNT",  &Ux2,   1, "" },
    {      "USR3",  &Ux1,   2, "USR3_CNT" },
    {   "TXT_CNT",  &Ux2,   1, "" },
    {  "USER_TXT",  &Cxn,   2, "TXT_CNT" },
    };

RecordType  Ver4RecTable [] =
    {
    { "FAR", 0, 10,  FARfields,  2,  FAR_REC},
    { "ATR", 0, 20,  ATR4fields, 2,  ATR_REC},
    { "VUR", 0, 30,  VUR4fields, 2,  VUR_REC},
    { "MIR", 1, 10,  MIR4fields, 13, MIR_REC},
    { "MRR", 1, 20,  MRR4fields, 1,  MRR_REC},
    { "PCR", 1, 30,  PCR4fields, 3,  PCR_REC},
    { "HBR", 1, 40,  HBR4fields, 4,  HBR_REC},
    { "SBR", 1, 50,  SBR4fields, 4,  SBR_REC},
    { "PMR", 1, 60,  PMR4fields, 1,  PMR_REC},
    { "PGR", 1, 62,  PGR4fields, 1,  PGR_REC},
    { "PLR", 1, 63,  PLR4fields, 1,  PLR_REC},
    { "RDR", 1, 70,  RDR4fields, 1,  RDR_REC},
    { "SDR", 1, 80,  SDR4fields, 4,  SDR_REC},
    { "PSR", 1, 90,  PSR4fields, 4,  RPS_REC},
    { "WIR", 2, 10,  WIR4fields, 3,  WIR_REC},
    { "WRR", 2, 20,  WRR4fields, 4,  WRR_REC},
    { "WCR", 2, 30,  WCRfields,  0,  WCR_REC},
    { "PIR", 5, 10,  PIR4fields, 2,  PIR_REC},
    { "PRR", 5, 20,  PRR4fields, 5,  PRR_REC},
    { "TSR", 10, 30, TSR4fields, 4,  TSR_REC},
    { "PTR", 15, 10, PTR4fields, 6,  PTR_REC},
    { "MPR", 15, 15, MPR4fields, 5,  MPR_REC},
    { "FTR", 15, 20, FTR4fields, 4,  FTR_REC},
    { "STR", 15, 30, STR4fields, 4,  STR_REC},
    { "BPS", 20, 10, BPSfields,  0,  BPS_REC},
    { "EPS", 20, 20, EPSfields,  0,  EPS_REC},
    { "GDR", 50, 10, GDRfields,  1,  GDR_REC},
    { "DTR", 50, 30, DTRfields,  1,  DTR_REC},
    { NULL, 0, 0, NULL, 0, MAX_STDF_REC }
    };

RecordType *LookUpTable = NULL;
