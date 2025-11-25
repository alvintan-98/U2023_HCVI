/*  pr_hw_rtns.h
 *
 *  Defines constants for the print hardware routines.
 *
 *             Copyright 1984, LTX Corporation, Westwood, MA
 *
 *  Revision:
 *      02-05-16    ming    Changed P_LIST to use LL. -- ALIGNMENT project
 *      98-05-07    cheil   Added pr_mclk_src().
 *      97-03-13    rtp     HSDP added pr_dp_clk_hs_source ()
 *      Aug-12-94   jfs     Completed structure and type defs for gdb
 *      07/14/93    alb     Changed return type of append_val to BOOL
 *      93-Jan-14   RTP     Added TYP_FLOAT_S format %f.1, TYP_FLOAT_A format %f
 *      02/12/92    wendy   Deleted all references to dp_chan_tmarks_ref status page it will not
 *                          be implemented.
 *      01/20/92    Wendy   Added prototypes for spg
 *      09/24/91    REC     fixed prototypes relating to hardware pin
 *                          lists, as this was broken when editor was
 *                          ansified.
 *      02/01/91    Ruth    modified for ansi and c++
 *      07/13/89    ajb - original
 */
#ifndef PR_HW_RTNS_H
#define PR_HW_RTNS_H
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define TYP_NONE    0
#define TYP_BYTE    1
#define TYP_WORD    2
#define TYP_INT     3
#define TYP_LWORD   4
#define TYP_FLOAT   5
#define TYP_DOUBLE  6
#define TYP_TEXT    7
#define TYP_ENUM    8
#define TYP_BYTE_H  9
#define TYP_WORD_H  10
#define TYP_LWORD_H 11
#define TYP_BOOL    12
#define TYP_FLOAT_S 13
#define TYP_FLOAT_A 14

typedef union _pr_typ_union
  {
    BYTE    b;
    WORD    w;
    INT     i;
    LWORD   l;
    FLOAT   f;
    DOUBLE  d;
    const char *t;
  } PR_TYP_UNION;

typedef struct _pr_typ {
    PR_TYP_UNION typ;
    } PR_TYP;

typedef struct _text_tab {
    const char *str;
    } TEXT_TAB;

typedef struct _unit_entry {
    TEXT    mod;
    DOUBLE  scale;
    } UNIT_ENTRY;

#ifdef _LTX_PROTOTYPES
extern VOID        append_title(const char *string, const char *string2, COUNT size);
extern VOID        new_title_line (void);
extern BOOL        append_val (PR_TYP val, COUNT type, COUNT size, const char *unit, RNGS *range, TEXT_TAB *tab);
extern VOID        new_value_line (void);
extern VOID        out_of_range (COUNT size);
extern VOID        scale_fp (PR_TYP *val, COUNT type, const char *unit, TEXT *ret_unit);
extern COUNT       pr_dp_chan_tmarks_val (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_chan_rails (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_chan_connect (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_chan_mode (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_spg_send (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_spg_recv (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_spg_flag (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_ipg (COUNT cur_row, COUNT col, P_LIST_LL *plst);
extern COUNT       pr_dp_clk_hs_source (COUNT cur_row, COUNT col);
extern COUNT       pr_dp_clk_master (COUNT cur_row, COUNT col);
extern COUNT       pr_dp_clk_pll (COUNT cur_row, COUNT col);
extern COUNT       pr_dp_clk_sync (COUNT cur_row, COUNT col);
extern COUNT       pr_dp_clk_ipg (COUNT cur_row, COUNT col);
extern COUNT       pr_pm_events (COUNT cur_row, COUNT col);
extern COUNT       pr_pm_clocks (COUNT cur_row, COUNT col);
extern COUNT       pr_pm_lines (COUNT cur_row, COUNT col);
extern COUNT       pr_pm_clk_gen (COUNT cur_row, COUNT col);
extern COUNT       pr_laser_beam (COUNT cur_row, COUNT col);
extern COUNT       pr_laser_cond (COUNT cur_row, COUNT col);
extern COUNT       pr_laser_data (COUNT cur_row, COUNT col);
extern COUNT       pr_laser_manual (COUNT cur_row, COUNT col);
extern COUNT       pr_mclk_src(COUNT source, COUNT cur_row, COUNT col);


#else /* not_LTX_PROTOTYPES */ 
extern VOID        append_title ();
extern VOID        new_title_line ();
extern BOOL        append_val ();
extern VOID        new_value_line ();
extern VOID        out_of_range ();
extern VOID        scale_fp ();
extern COUNT       pr_dp_chan_tmarks_val ();
extern COUNT       pr_dp_chan_rails ();
extern COUNT       pr_dp_chan_connect ();
extern COUNT       pr_dp_chan_mode ();
extern COUNT       pr_dp_spg_send ();
extern COUNT       pr_dp_spg_recv ();
extern COUNT       pr_dp_spg_flag ();
extern COUNT       pr_dp_ipg ();
extern COUNT       pr_dp_clk_hs_source ();
extern COUNT       pr_dp_clk_master ();
extern COUNT       pr_dp_clk_pll ();
extern COUNT       pr_dp_clk_sync ();
extern COUNT       pr_dp_clk_ipg ();
extern COUNT       pr_pm_events ();
extern COUNT       pr_pm_clocks ();
extern COUNT       pr_pm_lines ();
extern COUNT       pr_pm_clk_gen ();
extern COUNT       pr_laser_beam ();
extern COUNT       pr_laser_cond ();
extern COUNT       pr_laser_data ();
extern COUNT       pr_laser_manual ();
extern COUNT       pr_mclk_src();

#endif  
extern UNIT_ENTRY  units_tab[];
extern UNIT_ENTRY *utab;
      
#ifdef  _LTX_CXX
    }
#endif          

#endif
