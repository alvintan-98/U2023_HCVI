//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// EVXA_Structs.hxx  --
//
// Important Notice:  Some structures defined here are also defined
//     in tester_access.h and mtplib/access.cxx.  If you modify a
//     structure here, be sure to do the same in the aforementioned
//     files.
// Revision History
// Date       Who     What
// 05-08-02   phu     Remove ALIGN_WORD and ALIGN_BYTE from struct defs.
// 
//////////////////////////////////////////////////////////////////////
#ifndef EVXA_STRUCTS_HXX
#define EVXA_STRUCTS_HXX

#include "include/ltx_lib.h"
#include "include/ltx_std.h"

// Structs for Cadence dlog/dlist.
#define DL_MAX_EXPR_LEN 258

/* Structure to hold command file names for use with ta_status_cmdf() */
#define MAX_CMDF_LEN 256
typedef struct struct_CMDF_STATUS {
    char sys_pwr_up[MAX_CMDF_LEN];
    char sys_reboot[MAX_CMDF_LEN];
    char user_pwr_up[MAX_CMDF_LEN];
    char user_reboot[MAX_CMDF_LEN];
    } CMDF_STATUS;

/* Structure used to query debug state of the TC. Note that we allocate an extra
 * element so we can access the array by the head number 1..n, instead of 0..(n-1).
 * Element [0] of the arrays is unused.  Used with ta_status_debug().
 */
#define MAX_HEADS 2
/* MAX_PATH_LEN is defined in ltx_lib.h */
typedef struct struct_DEBUG_STATUS {
    int             debug_session;
    char            debug_tp[MAX_PATH_LEN];
    unsigned short  debug_id;
    } DEBUG_STATUS;


/* Constant to be used with ta_printer() to set the current printer to be the
 * same as the the default site printer.
 */
#define DEFAULT_SITE_PRINTER "default_site_printer"

/* Structure to hold tester printer status, for use with ta_status_printer() */
#define MAX_PRINTER_LEN 255
typedef struct struct_PRINTER_STATUS {
    char tester[MAX_PRINTER_LEN+1];
    char site[MAX_PRINTER_LEN+1];
    } PRINTER_STATUS;

/* Structures used when querying the free memory in the tester with ta_mem_stats() */
typedef struct struct_TC_MEM_BLOCK {
    EVXA_ULONG start_address;
    EVXA_ULONG end_address;
    } TC_MEM_BLOCK;

typedef struct struct_TC_MEM_STATS {
    EVXA_LONG block_size;
    EVXA_ULONG ltx_os_usage_size;
    EVXA_ULONG free_mem;
    EVXA_ULONG largest_free_block_size;
    TC_MEM_BLOCK *physical_blocks;
    TC_MEM_BLOCK *free_blocks;
    short         physical_block_count;
    short         free_block_count;
    } TC_MEM_STATS;

typedef struct{
    INT    type;      /* type of the partial powerup (e.g. POWER_HDWR_CRATE, POWER_HDWR_TH) */
    BOOL   inv;       /* whether to redo inventory */
    WORD   crate_num; /* crate to powerup if individual crate is selected */
}POWER_HDWR;


#endif

