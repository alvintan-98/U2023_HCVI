/* for sd_plotter.
 *  02-05-21    ming    Changed SYMBOL_LIST to use LL. -- ALIGNMENT project
 *  00-11-01    yam     Added "add/del -tmlocal sms/dpro support" LTXun11457
 *  13-Oct-94   alb     Added prototype for sd_free_this_graph
 *  05-mar-94   alb     Modified for R5.0.
 *  12/17/92    judd    Changed 'sd_plot_move' prototype to include an initial PLOT_ID
 *                          parameter and changed second parameter to be 'EVENTS *'.
 *                          This fixes an ANSI-fication error.
 *  09/09/92    alb     spr 3117: add prototype for set_default_title
 *  11/12/91    Ruth    ANSI TASK FORCE
 *  02/04/91    Ruth    created for ansi and c++
*/



#ifndef SD_PLOTTER_H 
#define SD_PLOTTER_H 

#include <util/ltx_trans_path.h>
//#include "include/gri.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern BOOL         is_user_title_set ();
extern VOID         clear_old_sd_plot();
extern BOOL         get_grid();
extern VOID         free_var_info_list();
extern VOID         add_to_var_info_list(const char* name, int gnum, const char* index, PLOT_ID pid);
extern VOID         apply_default_title(PLOT_ID id);
extern VOID         print_plot (SYMBOL_LIST_HEAD *list_head, BOOL tml = 0);
extern VOID         get_array_element (SYMBOL_LIST *item_ptr, BYTE **array_ptr, DOUBLE dim_hi=0);
extern VOID         get_array_item (SYMBOL_LIST *item_ptr);
extern VOID         get_entire_array (SYMBOL_LIST *item_ptr, DIM_LIST *dim, BYTE **array_ptr, DOUBLE hi_dim=0);
extern VOID         add_array_element_to_plot (SYMBOL_LIST *item_ptr, TYPE_LIST *inp, DOUBLE dim_hi=0);
extern VOID         init_sd_plotter (void);
extern VOID         draw_sd_plot (BOOL any_vars, SDBUF *grp);
extern VOID         set_sd_title (SYMBOL_LIST *cur_ptr);
extern VOID         free_sd_plot (SDBUF *grp);
extern BOOL         sd_plot_overflow (void);
extern VOID         free_loc_var_graphs (SYMBOL_LIST_LL *loc_head);
extern VOID         free_all_var_graphs (HEAD* head_list);
extern VOID         sd_free_one_graph (COUNT graph_num);
extern VOID         sd_free_this_graph (COUNT graph_num, PLOT_ID pid, SDPLOT *plotbuf); 
extern VOID         display_dummy_text (void);
extern VOID         sd_zoom_in (void);
extern VOID         sd_zoom_out (void);
extern VOID         sd_reset_zoom (void);
extern VOID         set_title (TEXT *title);
extern VOID         set_subtitle (TEXT *subtitle);
extern VOID         set_xaxis (TEXT *xaxis);
extern VOID         set_yaxis (TEXT *yaxis);
extern VOID         set_grid (BOOL on);
extern VOID         set_scale (DOUBLE mult, DOUBLE offset);
extern VOID         set_units (TEXT *x_axis, TEXT *y_axis);
//extern VOID         sd_plot_move (PLOT_ID, EVENTS *event_type, TEXT *event_data, gpr_$position_t *position);
//extern VOID         sd_handle_p_input (COUNT gid, COUNT pid, DOUBLE new_x, DOUBLE new_y);
extern SYMBOL_LIST *find_graph_var (SYMBOL_LIST_HEAD *head, COUNT gid);
extern VOID         gen_array_syntax (SYMBOL_LIST *ptr, COUNT pid, DOUBLE new_num);
extern VOID         sd_tearoff (void);
extern VOID         sd_tearoff_delete (TEXT*); 
extern VOID    sd_zoom (VOID);
extern COUNT   sd_get_pixel_height (VOID);
extern VOID    sd_print (TEXT *);
extern COUNT   get_next_graph (SDPLOT *);
extern VOID    available_graph (SDPLOT *, COUNT);
//extern BOOL     led_gri_dp_rbrbnd (GRI_WID wid, GRI_RB_DATA *data, GRI_POS *end_pos,  
//                        DP_TASK_ID *dp_task, DP_EVENT_ID *dp_event);

// T M L o c a l    P r o j e c t
// Merged TML_print_plot into print plot, theres 1 line difference
//extern VOID TML_print_plot (SYMBOL_LIST_HEAD *head_ptr) ;
extern VOID TML_get_array_item (SYMBOL_LIST *item_ptr) ;
extern VOID TML_get_entire_array (SYMBOL_LIST *item_ptr) ;
extern VOID TML_get_array_element (SYMBOL_LIST *item_ptr, TYPE_LIST *val ) ;


    
#else /* not_LTX_PROTOTYPES */ 
extern VOID         set_default_title ();
extern VOID         print_plot ();
extern VOID         get_array_element ();
extern VOID         get_array_item ();
extern VOID         get_entire_array ();
extern VOID         add_array_element_to_plot ();
extern VOID         init_sd_plotter ();
extern VOID         draw_sd_plot ();
extern VOID         set_sd_title ();
extern VOID         free_sd_plot ();
extern BOOL         sd_plot_overflow ();
extern VOID         free_loc_var_graphs ();
extern VOID         sd_free_one_graph ();
extern VOID         display_dummy_text ();
extern VOID         sd_zoom_in ();
extern VOID         sd_zoom_out ();
extern VOID         sd_reset_zoom ();
extern VOID         set_title ();
extern VOID         set_subtitle ();
extern VOID         set_xaxis ();
extern VOID         set_yaxis ();
extern VOID         set_grid ();
extern VOID         set_scale ();
extern VOID         set_units ();
extern VOID         sd_plot_move ();
extern VOID         sd_handle_p_input ();
extern SYMBOL_LIST *find_graph_var ();
extern VOID         gen_array_syntax ();
extern VOID         sd_tearoff ();
extern VOID         sd_tearoff_delete (); 
extern VOID    sd_zoom ();
extern COUNT   sd_get_pixel_height ();
extern VOID    sd_print ();
extern COUNT   get_next_graph ();
extern VOID    available_graph ();


#endif  

#ifdef  _LTX_CXX
    }
#endif 


#endif
