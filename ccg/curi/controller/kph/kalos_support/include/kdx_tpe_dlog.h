#ifndef _KDX_TPE_DLOG_H_INCLUDED


typedef unsigned int        UINT;
typedef int                 INT;
typedef unsigned long       ULONG;
typedef int                 BOOL;
typedef unsigned char       BYTE;




//#include "utility.h"  // Will define the N_CHNL & N_O_IO_PINS for K96 seperatly.
// Use the correct upto date header files from the Kalos Source Tree.
#ifdef KALOS96
#undef KALOS96
#endif

#ifdef KALOSXW
#undef KALOSXW
#endif

#ifndef KALOS48 // Make sure we are on K48, we will using dynamic sizing to get the
#define KALOS48 TRUE // Other machines identified correctly.
#endif

#include <tpe_dlog.h>

// The following will allow for a small form of forward compatibility.
// If the user defines some extra msgs that the data engine does not
// know about at compile time, at least 20 will be handled without
// runtime issues.
//
#define EXTRA_UMSG_SPACE    20
#define NUM_UMSG_ALLOWED    ((UMSG_LAST - UMSG_FIRST) + EXTRA_UMSG_SPACE)



typedef struct base_header_msg_ {
  int size;                       /* size of this struct */
  int type;                       /*  */
  int x;                          /* x-y prober positions */
  int y;
  int module_num;                 /* test module number */
  int site_num;                   /* test site number */
} BASE_HEADER_MSG;


//
// Now add the extra entries for the K96 which are controled by the
// define KALOS48/KALOS96 so the same data_engine can handle both machine
// types.
//

#define K96_N_CHAN			96
#define K96_N_O_IO_PINS		36



/*
 * logic test result
 */
typedef struct k96_dlog_pvm_msg_ {
  int size;                 /* size of this struct */
  int type;                 /* MSG_DLOG_PVM */
  unsigned int dlogtype;    /* one of #define DLOG_ in netdefs.h; e.g DLOG_PARA | DLOG_FUNC */
  char test_txt[SYMBOL_LEN];
  unsigned int test_num;    /* test number */
  int module_num;           /* module number */
  int site_num;             /* site number */
  RESULT result;            /* PASS | FAIL */
  int fail_dpins[1+K96_N_CHAN]; /* #of failing dpins, list of failing dpins */
  int dut_list[K96_N_CHAN];     /* corresponding dut: [0-3] */
  int phys_dut;             /* physical dut */
} K96_DLOG_PVM_MSG;


/*
 * PINGROUP's info
 */
typedef struct k96_pingroup_msg_ {
  int size;             /* size of this struct */
  int type;             /* MSG_PINGROUP */
  char name[SYMBOL_LEN];
  int vplist[1+K96_N_CHAN]; /* num channels then channel list: [2, 1, 48] */
} K96_PINGROUP_MSG;

/*
 * memory test result
 */
typedef struct k96_dlog_norm_read_msg_ {
  int size;               /* size of this struct */
  int type;					      /* MSG_DLOG_NORM_READ */
  unsigned int dlogtype;	/* struct datalog type,*/
  unsigned int test_num;	/* Test number */
  int module_num;			    /* Test module number */
  int site_num;				    /* Test site number */
  RESULT PassFail;			  /* Test flags (fail, pass, etc.) */
  char test_txt[SYMBOL_LEN];	 	  /* Descriptive text or label */
  int xcnt[3];				    /* X value for counter group A,B,& C */
  int ycnt[3];				    /* Y value for counter group A,B,& C */
  int zcnt[3];				    /* Z value for counter group A,B,& C */
  int cyc_cnt;	          /* use cyc_cnt for erase or program pulse cnt etc */
  int phys_dut;           /* physical dut */
  UINT vplist[K96_N_O_IO_PINS+1]; /* Output + IO channel list, vplist[0]=total # of O & IO channels */
  UINT Olist[K96_N_O_IO_PINS+1];  /* Olist[0]: number of OUTPUT_PIN, Olist[i]: 0-31 */
  UINT IOlist[K96_N_O_IO_PINS+1]; /* IOlist[0]: number of IO_PIN, IOlist[i]: 0-31 */
  UINT T1Flatch[K96_N_O_IO_PINS]; /* T1 fail latch register value corresponding to vplist channel */ 
  UINT T2Flatch[K96_N_O_IO_PINS]; /* T2 fail latch register value corresponding to vplist channel */ 
  UINT failcnt[K96_N_O_IO_PINS];  /* Fail count value corresponding to vplist channel*/
  char pattern[SYMBOL_LEN];   /* KTL's PATTERN name */
} K96_DLOG_NORM_READ_MSG;


typedef struct k96_dlog_fail_vector_msg_ {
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
  char fmt[K96_N_CHAN];         /* v's format in ASCII */
  int fcnt[K96_N_CHAN];         /* fail-counts corresponding to fmt[] */
  int phys_dut;             /* physical dut */
} K96_DLOG_FAIL_VECTOR_MSG;


union all_msgs {
	void					*buf;
	BASE_MSG				*bm;
	BASE_HEADER_MSG			*bhm;

	DLOG_HEADER_MSG			*dh;
	PTR_HEADER_MSG			*ph;
	MEM_FTR_HEADER_MSG		*mfh;
	DLOG_VLOG_MSG			*dv;
	DLOG_PRINTF_MSG			*dpr;

	DLOG_PVM_MSG			*dpv;
	K96_DLOG_PVM_MSG		*k96_dpv;

	DLOG_PTR_MSG			*dptr;

	DLOG_NORM_READ_MSG		*dn;
	K96_DLOG_NORM_READ_MSG	*k96_dn;

	DLOG_MEM_WRITE_MSG		*dmw;
	DLOG_MEM_FTR_MSG		*dmf;
	GENERAL_INFO_MSG		*gi;
	RESULT_MSG				*r;
	START_TEST_MSG			*st;
    ENDLOT_MSG              *el;
    ENDWAFER_MSG            *ew;
    DPIN                    *dpn;
    SOCKETTABLE_MSG         *stbl;

    PINGROUP_MSG            *pg;
	K96_PINGROUP_MSG		*k96_pg;

    START_WAFER_MSG         *sw;
    BINTABLE_MSG            *bt;
    BINTABLE_ENTRY_MSG      *btm;

    DLOG_FAIL_VECTOR_MSG    *fvm;
    K96_DLOG_FAIL_VECTOR_MSG *k96_fvm;

    FLOW_MSG                *fm;
    FLOW_ENTRY_MSG          *fem;
    SELECT_FLOW_MSG         *sfm;

    LOAD_DEVICE_LIB_MSG     *ldlm;

    CLEAR_SUMMARY_MSG       *csm;
    PARTIAL_SUMMARY_MSG     *psm;
    DLOG_JUDGE_RESULT_MSG   *djrm;

    AUTO_DECREMENT_UMSG     *ad;
    STATIC_LOOKUP_UMSG      *usl;
    SETTINGS_FILE_UMSG      *usf;
    SITE_MAP_UMSG           *smf;
    XY_MAP_SITE_OFFSET_UMSG *xyo;
};

#define K48_PVM_SIZE		(sizeof(dlog_pvm_msg_))
#define K96_PVM_SIZE		(sizeof(k96_dlog_pvm_msg_))

#define K48_PINGROUP_SIZE	(sizeof(pingroup_msg_))
#define K96_PINGROUP_SIZE	(sizeof(k96_pingroup_msg_))

#define K48_NORM_READ_SIZE	(sizeof(dlog_norm_read_msg_))
#define K96_NORM_READ_SIZE	(sizeof(k96_dlog_norm_read_msg_))

#define K48_DLOG_FAIL_VECTOR_SIZE (sizeof(dlog_fail_vector_msg_))
#define K96_DLOG_FAIL_VECTOR_SIZE (sizeof(k96_dlog_fail_vector_msg_))

#define LAST_MSG_ENTRY		(MSG_JUDGE_RESULT + 1)
#define MSG_START_LOT		(LAST_MSG_ENTRY + 20)


#define MAX_DLOG_PINS		(K96_N_CHAN * 2) // (MAX_DLOG_MODS * 128)  // To be sure

#define _KDX_TPE_DLOG_H_INCLUDED
#endif // _KDX_TPE_DLOG_H_INCLUDED
