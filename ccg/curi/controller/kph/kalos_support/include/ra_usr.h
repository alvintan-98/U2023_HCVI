/*
 * ra_usr.h -- data types for Redundancy Analyzer
 *
 */
 
#ifndef _RA_USR_H
#define _RA_USR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h >
#include <string.h >
#include <stdlib.h >
#include "ktypes.h"


/*
 * size restrictions of RA algorithm
 */
#define MAX_ROW_PER_DUT         65536
#define MAX_COL_PER_DUT         65536
#define MAX_DOMAIN_PER_SEG      64
#define MAX_SEG_PER_DUT         64
#define MAX_DOMAIN_PER_DUT      64
#define MAX_DOMAIN_LIMIT_PER_DUT  4
#ifdef KALOS48
#define MAX_DUT_WIDTH           18
#endif
#ifdef KALOS96
#define MAX_DUT_WIDTH           36
#endif
#define MAX_COMPRESS_BITSEL     16
#define MAX_SPARES_PER_DOMAIN   8
#define MAX_COUPLING_MATCH      1024   /*max 1024 columns */
#define MAX_UNREPAIRABLE_PER_DOMAIN 8
/* used to abort the column scan when software io compression is conducted */
#define MAX_IO_COMPRESS_ROW_FCNT    10
#define MAX_IO_COMPRESS_COL_FCNT    10


/*
 * segment description 
 */

typedef struct _ra_segment {
  UINT16 first_row;
  UINT16 last_row;
  UINT16 first_col;
  UINT16 last_col;
  UINT   bit_mask;
  UINT16 domain[MAX_DOMAIN_PER_SEG+1];
}RA_SEGMENT;


/*
 * domain description
 */
enum row_col {
  ROW_DIM = 1,
  COL_DIM = 2,
};

enum link_directive {
 RA_LINK_NO,
 RA_LINK_EXCLUSIVE,
 RA_LINK_INCLUSIVE,
 RA_LINK_FULL
};

typedef struct _ra_domain {
  UINT16 row_col;
  UINT16 num_spares;
  UINT16 coupling;
  UINT16 limchk[MAX_DOMAIN_LIMIT_PER_DUT+1];
  UINT16 cost;
  UINT16 link_directive;
  UINT16 must_fcnt;
  UINT16 unrepair[MAX_UNREPAIRABLE_PER_DOMAIN+1]; /*unrepairable row or column */
  UINT16 coupling_shift;						  /*row or column shift for coupling */
  UINT16 unrepair_mask;                         /*can not repair any column or row */
												/*whose col or row mask value is equal to that */
												/*of already repaired column or row mask value */
}RA_DOMAIN;


/*
 * RA description
 */
enum usr_pref {
 RA_PREF_ROW,
 RA_PREF_COL
};

enum must_steer {
  RA_MUST_PREF,   /* perform must repair in the prefered dimension */
  RA_MUST_BOTH,   /* perform must repair in both dimensions        */
};

enum most_steer {
  RA_MOST_PREF,   /* perform most repair in the prefered dimension */
  RA_MOST_IF,     /* perform most repair in the prefered dimension
                     first, then orthogonal if fails still remain  */
  RA_MOST_BOTH,   /* perform most repair in both dimensions        */
};

enum sparse_repair {
  RA_SPARSE_MOST,
  RA_SPARSE_BEST
};

typedef struct _ra {
  UINT16 dut_wdth;                                /* width of the DUT         */
  UINT num_rows;                                  /* number of rows           */
  UINT num_cols;                                  /* number of columns        */
  UINT16 num_segs;                                /* number of segments       */
  RA_SEGMENT segment[MAX_SEG_PER_DUT];               /* DUT segments list     */
  UINT16 num_domains;                             /* number of domains        */
  RA_DOMAIN domain[MAX_DOMAIN_PER_DUT];              /* DUT domain list       */
  UINT16 num_domain_limchks;                      /* number of domain limchk  */
  UINT16 domain_limchk[MAX_DOMAIN_LIMIT_PER_DUT]; /* DUT limit check list     */
  UINT16 io_limchk;                                 /* max io fails at one loc  */
  UINT16 usr_pref;                                /* row/column preference    */
  UINT16 sparse_repair;                           /* sparse repair algorithm  */
  UINT16 must_steer;                              /* steering for must repair */
  UINT16 most_steer;                              /* steering for most repair */
  BOOL   io_compress;                             /* enable i/o compression   */
  UINT16 row_match_bits;                          /* row coupling match bits  */
  UINT16 row_group_limit;                         /* row group limit for overlapping coupling  */
  UINT16 bits_compress;							  /* bits compress for software i/o compress */
  BOOL compress;                                  /* enable software comaress */
  BOOL scramble;                                  /* enable scramble          */
} RA;


/*
 * RA result 
 */
enum status {
  RA_OK = 0,
  RA_ERROR = 1
};

enum reason {
  RA_REASON_IO_LIMIT,
  RA_REASON_SCREEN_ABORT,
  RA_REASON_RESCREEN_ABORT,
  RA_REASON_BUF_OVERFLOW,
  RA_REASON_MUST_UN_REPAIR,
  RA_REASON_MOST_UN_REPAIR,
  RA_REASON_BEST_UN_REPAIR,
  RA_REASON_REACH_MAX_FAIL,
  RA_REASON_ROW_NOT_MATCH,
  RA_REASON_UN_REPAIR_LOC,
  RA_REASON_NO_GROUP_COUPLING,
  RA_REASON_UNREPAIR_MASK
};

typedef struct _repair_rec {
  UINT16 row_col;  /* ROW_DIM or COL_DIM               */
  UINT16 domain;   /* the sparse domain number         */
  UINT16 segment;  /* the segment it falls into        */
  UINT16 coord;    /* row or column coordinate         */
  UINT16 bit;      /* the I/O column                   */
#ifdef DEBUG_RA
  UINT16 sequence; /* the sequence of repair conducted */
#endif
} RA_REPAIR_REC;

typedef struct _sparse_rec {
  UINT16 segment;  /* the segment it falls into        */
  UINT16 row;      /* row coordinate                   */
  UINT16 col;      /* column coordinate                */
  UINT16 bit;      /* the I/O column                   */
} RA_SPARSE_REC;

typedef struct _fcnt_rec {
  UINT16 row_col;  /* ROW_DIM or COL_DIM               */
  UINT16 segment;  /* the segment it falls into        */
  UINT16 coord;    /* row or column coordinate         */
  UINT16 bit;      /* the I/O column (COL_DIM only)    */
  UINT   fcnt;     /* fail count for this row/column   */
} RA_FCNT_REC;


typedef struct _ra_result {
  UINT16 status;    /* RA_OK or RA_ERROR */
  UINT16 reason;
  UINT num_record;
  BYTE * record_buf;
  double time;        /* RA time in uS     */
} RA_RESULT;
  
typedef struct _match_rec {
  UINT16 coord;     /* row or column coordinate                */
  UINT   fword;    /* the fail word                    */
} RA_MATCH_REC;
/* 
 * software compression description
 */
enum compress_directive {
  COMPRESS_OFF,
  COMPRESS_FOLD,
  COMPRESS_BITSEL,
  COMPRESS_OVERLAY,
};

typedef struct _compress {
  union compress {
    UINT16 fold;
    UINT16 bitsel[MAX_COMPRESS_BITSEL+1];
    UINT16 overlay;
  };
  UINT16 row_directive;
  UINT16 col_directive;
  union compress row_compress;
  union compress col_compress;
} COMPRESS;


/*
 * RA globals
 */
extern RA        g_ra;           /* RA struct     */
extern RA_RESULT g_ra_result;    /* RA output     */
extern COMPRESS  g_ra_compress;  /* RA compress   */
extern UINT16	 BAD_SPARE[MAX_DOMAIN_PER_DUT]; /* device bad_spare # */
extern UINT16    USED_SPARE[MAX_DOMAIN_PER_DUT];/* used spare number */
extern int		 g_ra_init_flag;
/* 
 * function prototypes 
 */
enum which_ra {
  K_RA0,
  K_RA1,
};

enum task_mask {
  RA_TASK_INIT,
  RA_TASK_TOTFCNT,
  RA_TASK_RFCNT,
  RA_TASK_CFCNT,
  RA_TASK_SPARSE,
  RA_TASK_SCREEN,
  RA_TASK_MUST,
  RA_TASK_MOST,
  RA_TASK_BEST,
  RA_TASK_REPORT_FCNT,
  RA_TASK_REPORT_REPAIR,
  RA_TASK_COLUMN_IO_LIMIT,
  RA_TASK_MUST_IO_LIMIT,
  RA_TASK_INIT_USED_REPAIR,
  RA_TASK_UPDATE_USED_REPAIR,
  RA_TASK_END
};

extern void ra_buf_create();
extern void ra_buf_reset();
extern void ra_buf_destroy();
extern void ra_buf_write(UINT val);
extern UINT ra_buf_read();
extern BOOL ra_buf_is_full();
extern BOOL ra_buf_is_empty();
extern BOOL ra_buf_is_overflow();

extern void ra_reg_totalizer(UINT bit_mask, UINT row_start, UINT row_end, UINT col_start, UINT col_end);
extern void ra_row_scan(UINT bit_mask, UINT row, UINT col_start, UINT col_end);
extern void ra_col_scan(UINT bit_mask, UINT col, UINT row_start, UINT row_end);
extern void ra_row_scan_multi_segment(UINT bit_mask, UINT row, UINT col_start, UINT col_end, UINT cols_per_seg);
extern void ra_col_scan_multi_segment(UINT bit_mask, UINT col, UINT row_start, UINT row_end, UINT rows_per_seg);
extern void ra_row_clear(UINT bit_mask, UINT row, UINT col_start, UINT col_end);
extern void ra_col_clear(UINT bit_mask, UINT col, UINT row_start, UINT row_end);
extern void ra_sparse_clear(UINT bit_mask, UINT row, UINT col);
extern void ra_row_sparse(UINT bit_mask, UINT row, UINT col_start, UINT col_end);
extern void ra_col_sparse(UINT bit_mask, UINT col, UINT row_start, UINT row_end);
extern int ra_col_sparse_io_limit(UINT bit_mask, UINT col, UINT row_start, UINT row_end);
extern int ra_row_sparse_column_io_error(UINT bit_mask, UINT row, UINT col_start, UINT col_end);
extern void set_col_must_repair_failbits(UINT16 seg,UINT16 failbits);
extern void set_row_must_repair_failbits(UINT16 seg,UINT16 failbits);
extern int ra_row_scan_fast(UINT bit_mask, UINT row, UINT col_start, UINT col_end);
extern int ra_row_scan_only_fail(UINT bit_mask, UINT row, UINT col_start, UINT col_end);

extern int ra_init(UINT which_ra);
extern void ra_clear();
extern void ra_start(REAL timeout);
extern void ra_start_task(UINT *task_mask, REAL timeout);

extern void ra_task_init();
extern void ra_task_screen();
extern void ra_task_column_io_limit();
extern void ra_task_must_repair();
extern void ra_task_must_repair_io_limit();
extern void ra_task_most_repair();
extern void ra_task_best_repair();
extern void ra_task_totfcnt();
extern void ra_task_rowfcnt();
extern void ra_task_colfcnt();
extern void ra_task_sparse();
extern void ra_task_output_repair();
extern void ra_task_output_fcnt();
extern void ra_task_init_used_repair(void);
extern void ra_task_update_used_repair(void);
extern void ra_task_must_row_match();

extern int TPEWriteBitMapFile(TPE_PG tpe_pg,UINT dut_wdth,UINT num_rows,UINT num_cols,FILE* fp, const char* blockname);
extern int TPEWriteBitMapDataToFile(TPE_PG tpe_pg,UINT dut_wdth,UINT num_rows,UINT num_cols,FILE* fp, const char* blockname);
extern BOOL TPEFormFileHeader(FILE* fp, UINT EOW); 


#ifdef __cplusplus
}
#endif

#endif