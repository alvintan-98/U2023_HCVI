/* plot_subs.h  - header for plot_subs.c
 */
/*
 *      Copyright 1987 - 1991, LTX Corporation
 */
/*  Revision History:
 *
 *      97-03-11    sgorin  SPR 9189: removed prototypes for impossible-to-use
 *                          action routines in plot_mouse.c.
 *      96-11-06   alam    added prototype for get_all_graph_points, get_all_graph_data
 *      13-Mar-95   alb     added prototype for plot_calc_shmoo_step
 *      29-Sep-94   alb     added prototype for plot_set_more_defaults
 *      24-Aug-94   alb     added prototypes for plot_is_unshareable and
 *                          plot_number_graph_types
 *      22-Aug-94   alb     added BOOL parameter to plot_set_graph_type
 *      20-Aug-94   alb     added prototype for plot_new_graph
 *      18-Aug-94   alb     added prototypes for plot_get_panic_message and
 *                          plot_clear_panic_message
 *      17-Aug-94   alb     moved prototype for plot_set_stats from plot_info.h
 *                          to here, plot_get_graph_type from plot_graph.h
 *      12-Aug-94   alb     added prototype for led_send
 *      08/09/94    alam    moved prototype for tkn_units() from sd_parser.c since
 *                            plotter also needs it.
 *      05/23/94    alam    added prototype for dlist()
 *      05/16/94    alb     put dplot prototypes here rather than inline
 *      05/16/94    alam    modified definition of cmd_parser for dplot (added TEXT *line)
 *      04/15/94    alb     moved prototype for do_begin_data from plot_cmds.h
 *                          to here
 *      04/14/94    alb     added prototype for plot_number_graphs
 *      04/13/94    alb     added prototype for init_external_errmgr, moved
 *                          prototype for plot_set_name from 
 *                          plot/plot_info.h to here
 *      04/08/94    alb     moved prototype for do_begin_plot from plot_cmds.h
 *                          to here
 *      04/06/94    alb     moved prototypes for Scroll_Left, etc. from
 *                          plot_mouse.h to here
 *      14-mar-94   alb     added prototype for plotter_command
 *      07-mar-94   alb     added some prototypes moved from local includes
 *      07-mar-94   sherryl Added set_topLevel () prototype.
 *      02-mar-94   sherryl Original version pushed into 5.0 DSEE src_lib.
 *      03/11/92    REC     - Changed typedef of IN_HNDLR to pass pointers to data
 *                            instead of pass by value.
 *      05/09/91    REC     - Converted to Ansi.
 *      05/06/91    REC     - Changed all single precision float data in plot_ainfo (axis info);
 *                            to double precision
 *      08/22/90    JFS     - Corrected PLOT_MAX_FLOAT
 *      06/09/89    MJ      - moved real_estate here to handle multiple plots
 *      05/08/89    MJ      - added zapped field to PLOT_VALS
 *                          - added zapped point type POINT_Z
 *      04/17/89    JRH     - add step, spectrum and pattern defines.
 *      02/20/89    JRH     - add defines for max and min floats.
 *      09/01/87    Dick    - original
 */


#ifndef PLOT_SUBS_H
#define PLOT_SUBS_H 

#include <util/ltx_trans_path.h>
#include "include/sts.hxx"

/* required for C++ v2.0 */

#ifdef _LTX_CXX
        extern "C" {
#endif


#include <X11/Xlib.h>
#include "include/plot.h"
#include "include/token.h" 
                   
#ifdef _LTX_PROTOTYPES

extern VOID fpe_handler (INT sig);
extern BOOL check_double (DOUBLE num);
extern PLOT_ID plotter_open ();
extern REAL_ESTATE_PTR plot_get_real_estate (PLOT_ID pid);
extern VOID real_estate_init (PLOT_ID pid);
extern PLOT_ID plot_open (PLOT_ID plotter_id, TEXT *name, TEXT *stack = NULL);
extern VOID plot_close (PLOT_ID id);
extern PLOT_IDLIST *plot_get_idlist (PLOT_ID id);
extern PLOT_AINFO *plot_get_axis_info (PLOT_ID id, WORD axis);
extern OVERFLOW_BINS *plot_get_overflow_bins (PLOT_ID id, COUNT graph);
extern STATS_INFO *plot_get_statistics (PLOT_ID id);
extern VOID plot_add_data (PLOT_ID id, COUNT graph, DOUBLE x, DOUBLE y, DOUBLE z, DOUBLE w, DOUBLE x_dim = 0);
extern VOID plot_data_complete (PLOT_ID id, COUNT graph);
extern VOID plot_add_point (PLOT_ID id, COUNT graph, DOUBLE x, DOUBLE y, DOUBLE z, DOUBLE w);
extern VOID plot_free_data (PLOT_ID id, COUNT graph);
extern PLOT_VALS *plot_get_data (PLOT_ID id, COUNT graph);
extern PLOT_VALS *get_clipped_data (PLOT_ID id, COUNT graph);
extern PLOT_VALS *get_pattern_data (PLOT_ID id, COUNT graph);
extern LCOUNT plot_get_points (PLOT_ID id, COUNT graph);
extern LCOUNT get_clipped_points (PLOT_ID id, COUNT graph);
extern LCOUNT get_all_graph_points(PLOT_ID id);
extern PLOT_VALS *get_all_graph_data(PLOT_ID id);  
extern DOUBLE plot_get_min_clipped (PLOT_ID id, COUNT graph, WORD axis);
extern DOUBLE plot_get_max_clipped (PLOT_ID id, COUNT graph, WORD axis);
extern DOUBLE plot_get_min_data (PLOT_ID id, COUNT graph, WORD axis);
extern DOUBLE plot_get_max_data (PLOT_ID id, COUNT graph, WORD axis);
extern DOUBLE plot_get_units_val (PLOT_ID id, WORD axis);
extern DOUBLE plot_get_zoom_min (PLOT_ID id, WORD axis);
extern DOUBLE plot_get_zoom_max (PLOT_ID id, WORD axis);
extern VOID init_data_extremes (PLOT_DINFO *dinfo);
extern VOID update_data_extremes (PLOT_DINFO *dinfo, DOUBLE x, DOUBLE y, DOUBLE z, DOUBLE w);
extern PLOT_ID plot_find_plotter_id (TEXT *pathname);
extern PLOT_ID plot_find_plot_id (PLOT_ID plotter_id, TEXT *name);
extern PLOT_AINFO *get_ainfo (PLOT_ID id, WORD axis);
extern LABEL_IN *get_label_in (PLOT_ID id, WORD axis);
extern MIN_MAX *get_plot_min_max (PLOT_ID id, WORD axis);
extern PLOT_VALS *calloc_plot_vals (VOID);
extern VOID free_plot_vals (PLOT_VALS *vals);

// from plot_cmds.c
extern VOID set_topLevel ( Widget w); 
extern VOID cmd_parser (COUNT cmd, TEXT *line);
extern VOID cmd_dispatch (TEXT *line); 
extern BOOL plotter_command (BOOL valid, TEXT *cmd_str, TOK_LINE *cmd_line,
                             TOK_TAB *disallowed, INT dtabsize, STS &sts); 
extern VOID do_begin_plot (TEXT *name, BOOL, TEXT *stack );
extern VOID do_begin_data (COUNT dim, LCOUNT graph, TEXT *plot);
extern VOID do_begin_graph (LCOUNT graph);

// from plot_info.c
extern VOID plot_set_title (PLOT_ID id, const char *title);
extern VOID plot_set_subtitle (PLOT_ID id, const char *subtitle);
extern VOID plot_set_label (PLOT_ID id, WORD axis, const char *label);
extern VOID plot_set_grid (PLOT_ID  id,BOOL grid);   
extern VOID plot_set_units (PLOT_ID id, WORD axis, const char *units);  
extern TEXT *plot_get_title (PLOT_ID id);
extern VOID plot_set_zoom (PLOT_ID id, WORD axis, DOUBLE zoom);
extern VOID plot_set_defaults (PLOT_ID id); 
extern VOID plot_set_name (PLOT_ID  id, TEXT *name);
extern VOID plot_set_stats (PLOT_ID id, COUNT graph, WORD axis, BOOL type);
extern VOID plot_set_more_defaults (PLOT_ID id); 
extern VOID plot_set_class_bound (PLOT_ID id, WORD type, DOUBLE val);
extern VOID plot_set_class_width (PLOT_ID id, DOUBLE val);
extern BOOL plot_get_auto_bound (PLOT_ID id, WORD type);
extern BOOL plot_get_auto_class (PLOT_ID id);

// from plot_graph.c
extern VOID plot_set_graph_type (PLOT_ID id, COUNT graph, WORD type, 
                                 BOOL new_type);
extern VOID plot_set_data_type (PLOT_ID id, COUNT graph, WORD type);
extern VOID plot_set_width (PLOT_ID id, COUNT graph, COUNT width);
extern VOID plot_free_graph (PLOT_ID id, COUNT graph);
extern COUNT plot_get_next_graph (PLOT_ID id); 
extern COUNT plot_number_graphs (PLOT_ID plot_id); 
extern BOOL  plot_no_graphs (PLOT_ID pid);
extern BOOL  bad_gnum (PLOT_ID pid, COUNT graph);
extern WORD plot_get_graph_type (PLOT_ID id, COUNT graph); 
extern BOOL plot_new_graph (PLOT_ID id, COUNT graph);
extern BOOL plot_is_unshareable (WORD graph_type);
extern COUNT plot_number_graph_types (PLOT_ID id, COUNT *unshareables);

// from plot_error.c
extern VOID init_external_errmgr (Widget wTopLevel, const char *appname); 
extern TEXT *plot_get_panic_message ();
extern VOID plot_clear_panic_message ();  
extern VOID plot_panic_dialog_off (); 

// from plot_calc.c
extern VOID plot_calc_shmoo_step (PLOT_ID pid, DOUBLE max, DOUBLE min, WORD axis);

// from dplot.cxx
extern void open_dlog_file(TEXT *line);
extern void process();
extern void qfilter(TEXT *line);
extern void eqfilter(TEXT *line);
extern void options(TEXT *line);
extern void dlist(TEXT *line);

// from sd_parser.c
extern DOUBLE tkn_units (TEXT *txt, TEXT *unit_txt); 

// from editor/rcl.c

extern VOID led_send (TEXT *command);

#endif /* _LTX_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

// from plot_draw_rtns.c
extern VOID redraw_plot ();
extern VOID redraw_plot (Widget w);
extern VOID redraw_plot (PLOT_ID pid, OFFSET offset, OFFSET size); 

              
#endif              

