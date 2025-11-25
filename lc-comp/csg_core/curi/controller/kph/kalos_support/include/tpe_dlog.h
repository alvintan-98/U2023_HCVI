/* Copyright (c) 2000, Credence Memory Systems -*- C -*-
 *
 * type_dlog.h -- datalog messages. See other user-defined datalog messages in dlogex_types.h
 *
 */

#ifndef TPE_DLOG_H
#define TPE_DLOG_H

#include "kspec.h"
#include "ktypes.h"
#include "nettypes_exp.h"
#include "deviceif.h"

#define WRITE_TIMEOUTms    5000         /* INFINITY: -1 */

#define MAX_DLOG_STRING_LEN 512         /* DLOG_STRING_LEN in include\kconfig.h */
#define MAX_USER_STRING 128

/*
 * Datalog message types - See other user-defined message types in dlogex_types.h
 */
typedef enum msg_datalog_ {
  MSG_EMPTY = 0,
  MSG_DLOG_HEADER,
  MSG_PTR_HEADER,
  MSG_MEM_FTR_HEADER,
  MSG_DLOG_VLOG,        /* value log info */
  MSG_DLOG_PRINTF,      /* TPEDatalogPrintf */
  MSG_DLOG_PVM,         /* logic test */
  MSG_DLOG_PTR,
  MSG_DLOG_NORM_READ,   /* memory test result */
  MSG_DLOG_MEM_WRITE,
  MSG_DLOG_MEM_FTR,
  MSG_GENERAL_INFO,     /* load new test program */
  MSG_RESULT,           /* test flow ends */
  MSG_START_TEST,       /* test flow starts */
  MSG_ENDWAFER,         /* end of wafer */
  MSG_ENDLOT,           /* end of lot */
  MSG_SOCKETTABLE,      /* sent when after loading new test program */
  MSG_PINGROUP,         /* pingroup info */
  MSG_START_WAFER,      /* start wafer */
  MSG_DPIN,             /* channel info */
  MSG_BINTABLE,         /* bintable info */
  MSG_BINTABLE_ENTRY,   /* content of a bintable entry */
  MSG_DLOG_FAIL_VECTOR, /* debug-info for logic pattern */
  MSG_FLOW,             /* flow info */
  MSG_FLOW_ENTRY,       /* content of a flow entry */
  MSG_SELECT_FLOW,      /* select new test flow */
  MSG_LOAD_DEVICE_LIB,  /* load new device lib */
  MSG_CLEAR_SUMMARY,    /* clear summary */
  MSG_PARTIAL_SUMMARY,  /* select Summary->Partial button in FrntPanel */
  MSG_JUDGE_RESULT      /* TPEJudgeResult */
} MSG_DATALOG;


/*
 * Datalog message declarations. See other user-defined messages in dlogex_types.h
 */
typedef struct dlog_header_msg_ {
  int size;                       /* size of this struct */
  int type;                       /* MSG_DLOG_HEADER */
  int testno;
  char display[128];              /* test description */
  char test_txt[SYMBOL_LEN];      /* test name */
  int module_num;                 /* test module number */
  int site_num;                   /* test site number */
  int phys_dut;                   /* physical dut */
  int x;                          /* x-y prober positions */
  int y;
} DLOG_HEADER_MSG;


typedef struct ptr_header_msg_ {
  int size;                       /* size of this struct */
  int type;                       /* MSG_MEM_PTR_HEADER */
  int x;                          /* x-y prober positions */
  int y;
  int module_num;                 /* test module number */
  int site_num;                   /* test site number */
} PTR_HEADER_MSG;


typedef struct mem_ftr_header_msg_ {
  int size;                       /* size of this struct */
  int type;                       /* MSG_MEM_FTR_HEADER */
  int x;                          /* x-y prober positions */
  int y;
  int module_num;                 /* test module number */
  int site_num;                   /* test site number */
} MEM_FTR_HEADER_MSG;


typedef struct dlog_vlog_msg_ {
  int size;              /* size of this struct */
  INT type;              /* MSG_DLOG_VLOG */
  UINT dlogtype;         /* struct datalog type */
  INT vlog_type;         /* SCAN_VLOG_1D_LSEARCH (SWEEP) | SCAN_VLOG_1D_BINARY (SEARCH) */
  UINT test_num;         /* test number */
  INT module_num;        /* test module number */
  INT site_num;          /* test site number - default = 0 */
  char test_txt[SYMBOL_LEN]; /* test name */
  char str[SYMBOL_LEN];  /* XAXIS's description */
  ELEC resolution;       /* search's resolution */
  BOOL transition_flag;  /* TRUE: exist PASS/FAIL transition */
  ELEC mete_ulimit;      /* mete's upper limit */
  ELEC mete_llimit;      /* mete's lower limit */
  ELEC result;           /* value of the PASS transition */
  RESULT PassFail;       /* result compared to mete's upper & lower limits */
  int phys_dut;          /* physcial dut */
} DLOG_VLOG_MSG;


/*
 * output of TPEDatalogPrintf()
 */
typedef struct dlog_printf_msg_ {
  int size;                       /* size of this struct */
  int type;                       /* MSG_DLOG_PRINTF */
  int testno;
  char test_txt[SYMBOL_LEN];      /* Test name */
  int  module_num;                /* Test module number */
  char string[MAX_DLOG_STRING_LEN];
} DLOG_PRINTF_MSG;


/*
 * logic test result
 */
typedef struct dlog_pvm_msg_ {
  int size;                 /* size of this struct */
  int type;                 /* MSG_DLOG_PVM */
  unsigned int dlogtype;    /* one of #define DLOG_ in netdefs.h; e.g DLOG_PARA | DLOG_FUNC */
  char test_txt[SYMBOL_LEN];
  unsigned int test_num;    /* test number */
  int module_num;           /* module number */
  int site_num;             /* site number */
  RESULT result;            /* PASS | FAIL */
  int fail_dpins[1+N_CHNL]; /* #of failing dpins, list of failing dpins */
  int dut_list[N_CHNL];     /* corresponding dut: [0-3] */
  int phys_dut;             /* physical dut */
} DLOG_PVM_MSG;


/*
 * Parametric Test Result Struct
 */
typedef struct dlog_ptr_msg_ {
  int size;                       /* size of this struct */
  INT type;                       /* MSG_DLOG_PTR */
  UINT dlogtype;                  /* struct datalog type */
  UINT test_num;                  /* Test number */
  INT module_num;                 /* Test module number */
  INT site_num;                   /* Test site number */
  RESULT PassFail;                /* Test flags (fail, pass, etc.) */
  char test_txt[SYMBOL_LEN];      /* Test description*/
  char pingroup[SYMBOL_LEN];      /* test pin group name*/
  ELEC meas_value;                /* Test result */
  ELEC meas_range;
  LIMIT lo_limit;                 /* Test low limit */
  LIMIT hi_limit;                 /* Test high limit */
  ELEC  frc_value ;
  ELEC  frc_range;
  int phys_dut;                   /* Physical dut */
} DLOG_PTR_MSG;


/*
 * memory test result
 */
typedef struct dlog_norm_read_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_DLOG_NORM_READ */
  unsigned int dlogtype;  /* struct datalog type,*/
  unsigned int test_num;  /* Test number */
  int module_num;         /* Test module number */
  int site_num;           /* Test site number */
  RESULT PassFail;        /* Test flags (fail, pass, etc.) */
  char test_txt[SYMBOL_LEN];  /* Test name */
  int xcnt[3];            /* X value for counter group A,B,& C */
  int ycnt[3];            /* Y value for counter group A,B,& C */
  int zcnt[3];            /* Z value for counter group A,B,& C */
  int cyc_cnt;            /* use cyc_cnt for erase or program pulse cnt etc */
  int phys_dut;           /* physical dut */
  UINT vplist[N_O_IO_PINS+1]; /* Output + IO channel list, vplist[0]=total # of O & IO channels */
  UINT Olist[N_O_IO_PINS+1];  /* Olist[0]: number of OUTPUT_PIN, Olist[i]: 0-31 */
  UINT IOlist[N_O_IO_PINS+1]; /* IOlist[0]: number of IO_PIN, IOlist[i]: 0-31 */
  UINT T1Flatch[N_O_IO_PINS]; /* T1 fail latch register value corresponding to vplist channel */ 
  UINT T2Flatch[N_O_IO_PINS]; /* T2 fail latch register value corresponding to vplist channel */ 
  UINT failcnt[N_O_IO_PINS];  /* Fail count value corresponding to vplist channel*/
  char pattern[SYMBOL_LEN];   /* KTL's PATTERN name */
} DLOG_NORM_READ_MSG;


/*
 * Memory write functional test datalog struct
 */
typedef struct  dlog_mem_write_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_DLOG_MEM_WRITE */
  unsigned int dlogtype;  /* struct datalog type,*/
  unsigned int test_num;  /* Test number */
  int module_num;         /* Test module number */
  int site_num;           /* Test site number */
  RESULT PassFail;        /* Test flags (fail, pass, etc.) */
  char test_txt[SYMBOL_LEN];      /* Test name */
  int xcnt[3];            /* X value for counter group A,B,& C */
  int ycnt[3];            /* Y value for counter group A,B,& C */
  int zcnt[3];            /* Z value for counter group A,B,& C */
  int cyc_cnt;            /* use cyc_cnt for erase or program pulse cnt etc */
  int phys_dut;           /* physical dut */
} DLOG_MEM_WRITE_MSG;


typedef struct  dlog_mem_ftr_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_DLOG_MEM_FTR, */
  unsigned int dlogtype;  /* struct datalog type,*/
  unsigned int test_num;  /* Test number */
  int module_num;         /* Test module number */
  int site_num;           /* Test site number */
  RESULT PassFail;        /* Test flags (fail, pass, etc.) */
  char test_txt[SYMBOL_LEN];      /* Test name */
  int xfail_ad;           /* X mem device failure address */
  int yfail_ad;           /* Y mem device failure address */
  int pulse_cnt;          /* Erase or program  pulse cnt etc */
  ELEC Dtime;             /* Duration of erase or program time */
  int ExpData;
  int ActData;
  int phys_dut;           /* Physical dut */
} DLOG_MEM_FTR_MSG;


typedef struct  general_info_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_GENERAL_INFO */
  char program_name[SYMBOL_LEN];
  char device[SYMBOL_LEN];
  char operator_name[MAX_USER_STRING];
  char comment[MAX_USER_STRING];
  char user_comment[MAX_USER_STRING];
} GENERAL_INFO_MSG;


/*
 * result packet passed from target
 */
typedef struct result_msg_ {
  int size;       /* size of this struct */
  int type;       /* MSG_RESULT */
  int dutNum;
  int moduleId;
  RESULT result;
  int softbin;
  int hardbin;
  int x;          /* x and y prober positions */
  int y;
} RESULT_MSG;


typedef struct start_test_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_START_TEST */
  int module_num;         /* module number */
} START_TEST_MSG;


typedef struct endlot_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_ENDLOT */

} ENDLOT_MSG;


typedef struct endwafer_msg_ {
  int size;               /* size of this struct */
  int type;               /* MSG_ENDWAFER */

} ENDWAFER_MSG;


/*
 * pin's info
 */
typedef struct _dpin_entry {
  int size;                 /* size of this struct */
  int type;                 /* MSG_DPIN */
  int dpin;
  char name[SYMBOL_LEN];
  int pintype;
  int assign;
  int chan[MAX_DUTS+1];
  int pintype_exp;          /* expanded cycle */
  int assign_exp;
} DPIN;


/*
 * sent every time users load a test program
 */
typedef struct sockettable_msg_ {
  int size;         /* size of this struct */
  int type;         /* MSG_SOCKETTABLE */
  int duts;         /* number of duts per module */
  int len;          /* number of dpin followed */
} SOCKETTABLE_MSG;


/*
 * PINGROUP's info
 */
typedef struct pingroup_msg_ {
  int size;             /* size of this struct */
  int type;             /* MSG_PINGROUP */
  char name[SYMBOL_LEN];
  int vplist[1+N_CHNL]; /* num channels then channel list: [2, 1, 48] */
} PINGROUP_MSG;


/*
 * sent @ the start wafer
 */
typedef struct start_wafer_msg_ {
  int size;             /* size of this struct */
  int type;             /* MSG_START_WAFER */
  int currentWafer;
  char waferID[MAX_USER_STRING];
  char lotID[MAX_USER_STRING];
} START_WAFER_MSG;


/*
 * the first structure of every sending message
 */
typedef struct _base_msg_ {
  int size;     /* size of the message */
  int type;     /* type of the message */
} BASE_MSG;


/*
 * BINTABLE's info: sent every user load a test program
 */
typedef struct _bintable_entry_msg {
  int size;             /* size of this struct */
  int type;             /* MSG_BINTABLE */
  char name[SYMBOL_LEN];
  int hardbin;
  int softbin;
  int result;           /* 0: PASS, 1: FAIL, other: ERROR */
} BINTABLE_ENTRY_MSG;


typedef struct _bintable_msg {
  int size;             /* size of this struct */
  int type;             /* MSG_BINTABLE_ENTRY */
  char name[SYMBOL_LEN];
  int len;              /* number of BINTABLE_ENTRY_MSGs */
} BINTABLE_MSG;


typedef struct dlog_fail_vector_msg_ {
  int size;                 /* size of this struct */
  int type;                 /* MSG_DLOG_FAIL_VECTOR */
  unsigned int dlogtype;    /* one of #define DLOG_ in netdefs.h; e.g DLOG_PARA | DLOG_FUNC */
  char test_txt[SYMBOL_LEN];/* test name */
  unsigned int test_num;    /* test number */
  int module_num;           /* module number */
  int site_num;             /* site number */
  int v;                    /* 0: 1st vector; -1: fail-data not available */
  int rept;                 /* repeat value of vector v */
  int tsetp;                /* tset value of vector v */
  int num_dpins;            /* number of dut-pins programmed by vector v */
  char fmt[N_CHNL];         /* v's format in ASCII */
  int fcnt[N_CHNL];         /* fail-counts corresponding to fmt[] */
  int phys_dut;             /* physical dut */
} DLOG_FAIL_VECTOR_MSG;


typedef struct _flow_msg {
  int size;             /* size of this struct */
  int type;             /* MSG_FLOW */
  char name[SYMBOL_LEN];
  int len;              /* number of FLOW_ENTRY_MSG */
} FLOW_MSG;


typedef struct _flow_entry_msg {
  int size;             /* size of this struct */
  int type;             /* MSG_FLOW_ENTRY */
  char test[SYMBOL_LEN];
  char pass[SYMBOL_LEN];
  char fail[SYMBOL_LEN];
} FLOW_ENTRY_MSG;



/*
 * send whenever users select a new flow
 */
typedef struct _select_flow_ {
  int size;                     /* size of this struct */
  int type;                     /* MSG_SELECT_FLOW */
  char name[SYMBOL_LEN];        /* flow name */
} SELECT_FLOW_MSG;


/*
 * send whenever users load a new device lib
 */
typedef struct _load_device_lib_msg_ {
  int size;                   /* size of this struct */
  int type;                   /* MSG_LOAD_DEVICE_LIB */
  DI_DEVICE_INFO dev_info;
} LOAD_DEVICE_LIB_MSG;


/*
 * send whenever users select Summary->Final button in FrntPanel
 */
typedef struct _summary_msg_ {
  int size;                   /* size of this struct */
  int type;                   /* MSG_CLEAR_SUMMARY */
} CLEAR_SUMMARY_MSG;


/*
 * send whenever users select Summary->Partial button in FrntPanel
 */
typedef struct _partial_summary_msg_ {
  int size;                   /* size of this struct */
  int type;                   /* MSG_PARTIAL_SUMMARY */
} PARTIAL_SUMMARY_MSG;


/*
 * datalog message for TPEJudgeResult
 */
typedef struct _dlog_judge_result_msg_ {
  int size;                   /* size of this struct */
  int type;                   /* MSG_JUDGE_RESULT */
  UINT dlogtype;              /* datalogMode */
  UINT test_num;              /* test number */
  UINT module_num;            /* module number */
  UINT site_num;              /* site number - default = 0 */
  RESULT PassFail;            /* PASS/FAIL/etc */
  char test_txt[SYMBOL_LEN];  /* test name */
  ELEC value;                 /* compare value */
  LIMIT llimit;               /* lower limit value */
  LIMIT ulimit;               /* upper limit value */
} DLOG_JUDGE_RESULT_MSG;


/*
 * Export functions
 */
#ifndef _NO_DLOGSERVER_DLL
#define dll_preDef extern "C" __declspec(dllimport)
#else
#define dll_preDef
#endif /* _NO_DLOGSERVER_DLL */

dll_preDef int KOpenDatalogPort();          /* return 0 if succeeds */
dll_preDef int KCloseDatalogPort();         /* return 0 if succeeds */
dll_preDef int KReadDatalogPort(void *buf, UINT sizeOfBuf = 4096); /* return 0 if succeeds */

#endif /* TPE_DLOG_H */