/*
**   This source file is the property of LTX Corporation.
**             Copyright 1990-1994, LTX Corporation
**
** pm_data.h    -- file which defines the data space requirements for the PaceMaker
** 
**  assumes:
**          "include/head_util.h"
**          "include/pm_defs.h"
**          "include/pm_status_page.h"
**          "include/tc_tm_ss.h"
**
** Revision History:
**
**  02-05-02    phu     Disabled ALIGN_WORD/BYTE from structure defs.
**  98-08-07    cheil   Added "register_value" to PM_READBACK_DATA_UNION.
**  98-03-25    cheil   Added field "hardware" to PM_DATA_SPACE so that the driver
**                      can find out the PM hardware configuration in the tester.
**  96-08-07    rtp     SPR#8519 Added field active to PM_SSTATE_TYPE so that we can
**                          flag active stored states
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  12-10-91    FLB     Added multiple inclusion protection.
**  09-20-90    FLB     Added type PM_STATE_TYPE so that stored states can be
**                          defined.
**                      Added field ss_table_ptr to PM_SHADOW_TYPE so 
**                          that each head can find its table of stored states.
**                      Replaced fields pm_image and gate_status in PM_SHADOW_TYPE
**                          with cur_state so that there would be space which matches
**                          the stored state records.
**                      Added field initial_state to PM_DATA_SPACE so that an initial
**                          state would be available when the state table is created.
**  09-17-90    FLB     Added field dut_mux_base to the PM_SHADOW_TYPE so that the
**                          dut_mux driver can be merged with that of the PM.
**  01-31-90    FLB     Original file.
*/
#ifndef PM_DATA_H
#define PM_DATA_H

#include "include/ltx_std.h"
#include "include/pm_defs.h"
#include "include/tc_tm_ss.h"
#include "include/pm_status_page.h"
#include "include/head_util.h"

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
//this strucutre has DOUBLE, we need to make it LWORD packed


/* The bi-directional clock lines must be controlled such that it is known which
 * crate controls the driving of the clock line.
 */
typedef union
    {
    LCOUNT  tm_ident       ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                COUNT   id         ALIGN_WORD,
                WORD    cctm       ALIGN_WORD
                )
        }   sw_tm             ALIGN_WORD;
    struct
        {
               COUNT   id         ALIGN_WORD;
               WORD    cctm       ALIGN_WORD;
        }   hw_tm             ALIGN_WORD;
    } TM_IDENT_TYPE ;

typedef struct
    {
    TM_IDENT_TYPE   driving_tm  ALIGN_WORD;
    COUNT           crate_num   ALIGN_WORD;
    WORD            tm_sys      ALIGN_WORD;
    WORD            tm_sys_src  ALIGN_WORD;
    } BIDIR_CONN_TYPE ;

typedef struct
    {
    BIDIR_CONN_TYPE  conns[MAX_BIDIR_CONNECTIONS] ALIGN_WORD;
    } BIDIR_CLK_DATA_TYPE ;

/*  Since the PM_CLK_GEN_STAT has been moved into the PM_READBACK_DATA_UNION, a location
 *  to store the last measurements must be created.  This is why the CLK_GEN_MEAS_STORE
 *  has been created and added to the PM_SHADOW_TYPE.
 */
typedef struct
    {
    WORD    meas_source ALIGN_WORD;
    LWORD   meas_cycles ALIGN_WORD;
    LWORD   meas_count  ALIGN_WORD;
    LWORD   fgate       ALIGN_WORD;         /* number of gate cycles used for measurement */
    DOUBLE  meas_freq   ALIGN_WORD;
    } CLK_GEN_MEAS_STORE ;

/*
 * The following definitions are meant to handle the requirements imposed upon the
 * driver by the test's 'reserve' statements.
 */
typedef enum 
    { 
        NO_CONN_ALLOT, MULT_CONN_ALLOT, SHARED_CONN_ALLOT, UNSHARED_CONN_ALLOT
    } ALLOTMENT_STS_TYPE ;

typedef struct
    {
    ALLOTMENT_STS_TYPE  conn_status ALIGN_WORD;
    WORD                connection ALIGN_WORD;
    } ALLOTMENT_CONN_TYPE ;

/*  Note that originally the state of the PaceMaker was kept in two structures
 *  called pm_image and gate_status.  The PM_SSTATE_TYPE captures all the information
 *  needed to handle the state of the PaceMaker.
 */
typedef struct
    {
    BIDIR_CLK_DATA_TYPE bidir_clk_data[4] ALIGN_WORD; /* there are 4 bi-directional clock lines */
    PM_IMAGE_STR        pm_image ALIGN_WORD;
    GATE_STAT           gate_status ALIGN_WORD;
    WORD                dut_mux_shadow ALIGN_WORD;
    OLD_BOOL                active ALIGN_WORD;
    } PM_SSTATE_TYPE ;
/*
 *  The PM_SHADOW_TYPE has been created to identify shadow information to allow for 
 *  future expansion to support multiple heads.
 *  
 *  Please note that resources may contain BiDirectional lines even though the
 *  counter board is not in the system.  Previously, a global 'config' variable was
 *  kept and checked by most opcode routines to determine if the counter board 
 *  existed.  Since these must also check against allotted resources, the conditional
 *  used to create the mask depending upon 'config' can now be eliminated.
 *  Although a PM_ALLOT_UNION is used to handle resources, the allotted connections
 *  are not stored in these fields because the field cannot contain all the information
 *  which will be needed at run time; that is the purpose of the ALLOT_CONN_TYPE.
 */
typedef struct
    {
    WORD                start_addr ALIGN_WORD;        /* addr to load first timeline */
    WORD                load_addr ALIGN_WORD;         /* addr to load next timeline */
    WORD                last_addr ALIGN_WORD;         /* last addr available for timeline code */
    PM_ALLOT_UNION      unshared_resources ALIGN_WORD;/* resources not being shared */
    PM_ALLOT_UNION      allotted_resources ALIGN_WORD;/* resources which have been allotted */
    ALLOTMENT_CONN_TYPE cg_ref_conn ALIGN_WORD;       /* alloted connection for CG Ref */
    ALLOTMENT_CONN_TYPE dds_ref_conn ALIGN_WORD;      /* alloted connection for DDS Ref */
    OLD_BOOL                listen_to_events ALIGN_WORD;
    CLK_GEN_MEAS_STORE  clk_gen_meas ALIGN_WORD;
    PM_SSTATE_TYPE      cur_state ALIGN_WORD;         /* current hardware state */
    WORD               *dut_mux_base ALIGN_WORD;      /* base addr of dut_mux hardware on ph */
    TC_TM_SS_T         *ss_table_ptr ALIGN_WORD;      /* pointer to stored state table */
    } PM_SHADOW_TYPE ;

typedef union
    {
    WORD            clock_val[8] ALIGN_WORD;        /* value(s) held in counter of clock(s) */
    LWORD           count ALIGN_WORD;               /* count read back from clock gen board */
    DOUBLE          freq ALIGN_WORD;                /* frequency read back from clock gen board */
    PM_EVENT_STAT   pm_event ALIGN_WORD;            /* status page info for both events */
    PM_CLOCK_STAT   pm_clocks ALIGN_WORD;           /* status page info for clocks */
    PM_LINE_STAT    pm_lines ALIGN_WORD;            /* status page info for BiDir lines */
    PM_CLK_GEN_STAT clk_gen ALIGN_WORD;             /* status page info for clock generators */
    LWORD           label_id[MAX_LABEL] ALIGN_WORD; /* array of timeline entry label ids */
    WORD            register_value      ALIGN_WORD; /* PM register value */
    } PM_READBACK_DATA_UNION ;

/* The TC requires that the length preceed the data when data is read back from a TM
 * so thie following structure is needed.
 */
typedef struct
    {
    LWORD                   size ALIGN_WORD;
    PM_READBACK_DATA_UNION  data ALIGN_WORD;
    } PM_READBACK_DATA_TYPE ;

typedef struct
    {
    HEAD_ID_TYPE            cur_head ALIGN_WORD;
    HEAD_ID_TYPE            prev_head ALIGN_WORD;
    PM_ALLOT_UNION          available_resources ALIGN_WORD; /* resources available for use */
    WORD                    timeline_mem_start ALIGN_WORD;  /* start of avail timeline memory */
    WORD                    timeline_mem_end ALIGN_WORD;    /* end of avail timeline memory  */
    WORD                    timeline_mem_used ALIGN_WORD;   /* amount of timeline memory in use */
    WORD                    hardware ALIGN_WORD;            /* PM hardware configuration */
    PM_SHADOW_TYPE          unshared_shadow_data ALIGN_WORD;/* shadow for unshared resources */
    PM_SHADOW_TYPE         *shadow_ptr ALIGN_WORD;
    PM_SHADOW_TYPE          shadow_data[MAX_HEAD_NUM] ALIGN_WORD;
    PM_READBACK_DATA_TYPE  *readback_ptr ALIGN_WORD;
    PM_READBACK_DATA_TYPE   readback_data[MAX_HEAD_NUM] ALIGN_WORD;
    PM_SSTATE_TYPE          initial_state ALIGN_WORD;
    } PM_DATA_SPACE_TYPE ;



#define Line_Is_Unshared(us,ln)     ((us) & (1 << ((ln)-1)))
#define DDS_Is_Unshared(us, dds)    ((us) & (1 << ((dds)+7)))
#define PLL_Is_Unshared(us)         ((us) & (1 << 10))
#define CTR_BD_Resources_Avail(res) (((res) & PM_CTR_LINES_MASK) == PM_CTR_LINES_MASK)

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* PM_DATA_H */

