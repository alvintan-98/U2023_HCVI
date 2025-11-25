////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//  put into common code tree for use in all programs 11/10/89 VG
//  file of function prototypes
//  7/8/91  VG    gcm enhancement project
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//


#ifndef _common_code_hxx_
#define _common_code_hxx_

#include <stdio.h>
#include <ctype.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/cursorfont.h>
#include <math.h>
#include <xdef_list.hxx>

#define EV_X_FATAL_ERROR_SIGNAL -1
 
 float line_slope ( int x1, int y1, int x2, int y2 ); // return slope of line
 void subline ( XSegment ln, float radius1, float radius2, XSegment *outln ); // calculates a
 int imin ( int a, int b ); // integer min function
 int imax (int a, int b ); // integer max function
 int cosu ( int x, int y, int xmin, int ymin, int xmax, int ymax ); // cohen-sutherland clipping
 char* cosu_to_string ( int cosu_value ); // returns name of direction entered
 int optimum_number ( int size, int lo_limit, int hi_limit ); // divides up space
 float scale_factor (int extent, int min, int max );

// in tm_icon_loader.cxx   // added 11/1/90 jrw

 void EV_load_TM_icons ();   // added 11/1/90 jrw
 void EV_load_4gl_icons();

// in ev_x_error.cxx 11-14-90 VG
 int non_fatal_X11_errors ( Display *dP, XErrorEvent *x_error );
 int fatal_X11_errors ( Display *dP );
 void ev_setup_X11_error_handlers();
 void evSetupX11ErrorHandlers( void * non_fatal_X_func, void * fatal_X_func);
 void ev_reset_X11_error_handlers();
 void change_cursor ( Display *dp, Window subwindow, int shape );

void save_window_position
  ( char *program_name, Display *dpy, Window main_window, int xoff, int yoff ) ; // 6-16-92, 6-30-92 VG tool_state


void set_xdef_list ( xdef_list* list ) ; // 6-7-92 VG for tool state project

void xdef_list_redisplay ();

void fill_rgb_txt_list ();

iCOORD *get_xdef_coord ();

int get_xdef_cell_width ();

int get_xdef_cell_height ();

void xdefault_cleanup ();

void restore_default_font (); // warps back to default value

void restore_default_value (); // warps back to default value

void xdef_sel_events ();

void restore_default_color (); // warps back to default value

void fill_color_menu (
         xdef_bgo *xdefbgo,
          base_program_resource_object *data,
          int xposition,
          int width,
          int height
          );

void setup_xdefaults (
    void (*init_function)(),
    void (*update_function)(),
    int number_color_xdefs,
    int number_font_xdefs,
    int number_xdefs,
    Gcm *xdef_gcm,
    char *program
   );

void ev_save_xdef_cancel_proc ();
void ev_save_xdef_dir_proc ();
void ev_save_xdef_dir_text_proc ();
void ev_save_xdef_default_proc ();
void ev_save_xdef_name_proc ();
void ev_save_xdef_map_proc ();
void ev_save_xdef_ok_proc ();
void over_write_xdef_yes ();

// in 4gl/primitives/utility.cxx
// print_ps is used in a dlg callback which is compiled as a C file

void print_dialog_map ();

void ev_save_print_xwd_cancel_proc ();
void ev_save_print_xwd_dir_proc ();
void ev_save_print_xwd_dir_text_proc ();
void ev_save_print_xwd_default_proc ();
void ev_save_print_xwd_name_proc ();
void ev_save_print_xwd_map_proc ();
void ev_save_print_xwd_ok_proc ();
void ev_save_print_xwd_warn_yes ();
void ev_save_print_xwd_warn_no ();
void ev_save_print_ps_cancel_proc ();
void ev_save_print_ps_dir_proc ();
void ev_save_print_ps_dir_text_proc ();
void ev_save_print_ps_default_proc ();
void ev_save_print_ps_name_proc ();
void ev_save_print_ps_map_proc ();
void ev_save_print_ps_ok_proc ();
void ev_save_print_ps_warn_yes ();
void ev_save_print_ps_warn_no ();

void   ev_find_pingroup_list ();
void   ev_display_pg_pin_list ( char *name );

#endif

