////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 11-5-96 VG

#ifndef _tool_frames_hxx_
#define  _tool_frames_hxx_
#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#include <evm_multimenu.hxx>
#include <X11/cursorfont.h>
#include <ev_motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>

#define SELECT_COLOR BGO_19
#define RO_COLOR BGO_20

#define USER_HEIGHT 27
#define NO_OBJECT_ROWS 20
#define SELECT_NOWHERE -2

#ifndef EXPR_HXX
#endif

class ev_ExprTransport_duh : public ev_ExprTransport
{
public:
  ev_ExprTransport_duh();
  ~ev_ExprTransport_duh ();

  void set_button ( const char *text );
  char *get_button();

private:
  char button[128];
};



class array_frame : public matrix_frame  // 1-15-93 VG, Go mighty groin Niners!
{
  protected:
    Widget commandLine;        // id of command line widget
    Widget vScroll;            // id of vertical scrollbar widget
    Widget hScroll;            // id of horizontal scrollbar widget
    Widget dArea;              // id of drawing area widget
    char *holder;         // xrt-native data source
    evm_multimenu *menu_control; // 1-15-93 VG
    Expr *expr_context;        // 5-16-97 VG

  int epoints;  // LTXtr13171 better view of array expr data
  float index_quanta, index_offset;
  char xunit[40], yunit[40];

  public:
    array_frame ( Gcm *lgcm=NULL, Widget da=NULL, Widget vsb=NULL, Widget hsb=NULL, Widget cmd=NULL );
    ~array_frame();  // destructor
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return local_coord; }
    void clearWindow();
    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void simpleConnect();
    const char *get_string( int row, int col, int sub = 0 );
    void set_string( int row, int col, const char *str, int sub = 0 );
    void set_dataset ( char *data_holder = NULL ); // 1-15-94 VG
    void update_scrollbars();
    Gcm *get_gcm();
    void set_expr ( Expr *expr ); // 5-16-97 VG
    static void x_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
    static void scroll_horz(Widget sbh, XtPointer lframe, XmScrollBarCallbackStruct *acs );
    static void scroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
    static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * ); // 5-16-97 VG
};

class expr_frame : public matrix_frame  // r5.7.LTXtr11261, 5-15-97 VG
{
  protected:
    Widget commandLine;        // id of command line widget
    Widget vScroll;            // id of vertical scrollbar widget
    Widget hScroll;            // id of horizontal scrollbar widget
    Widget dArea;              // id of drawing area widget
    char_list *buttons;        // persistant datasources
    char_list *expressions;
    evm_multimenu *menu_control;

  public:
    expr_frame ( Gcm *lgcm=NULL, Widget da=NULL, Widget vsb=NULL, Widget hsb=NULL, Widget cmd=NULL );
    ~expr_frame();  // destructor
    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Widget getCmd() { return commandLine; }
    iCOORD *get_coord() { return local_coord; }
    int num_entries();
    Gcm *get_gcm();
    void clearWindow();
    void setWindowExtents ( int width, int height, int update_on_shrink = True );
    void simpleConnect();
    const char *get_string( int row, int col  );
    void set_string( int row, int col, const char *str );
    static void x_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
    static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );
    static void scroll_horz(Widget sbh, XtPointer lframe, XmScrollBarCallbackStruct *acs );
    static void scroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
    int DragStart ( int xpos, int ypos, int modifier_key );
    void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
    void stopDragArea( int current_x, int current_y, int modifier_key = 0 );
};

#endif

