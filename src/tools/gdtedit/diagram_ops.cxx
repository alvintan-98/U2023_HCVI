//  block diagram editor stuff  1-26-06 VG

#include <stdlib.h>
#include <strings.h>
#include <X11/Intrinsic.h>
#include <X11/IntrinsicP.h>
#ifdef sun
#include <X11/ObjectP.h>
#endif
#include <X11/keysym.h>
#include <Xm/Xm.h>
#include <Xm/Form.h>
#include <Xm/Text.h>
#include <Xm/List.h>
#include <Xm/MessageB.h>
#include <Xm/RowColumn.h>
#include <Xm/SelectioB.h>
#include <Xm/ToggleB.h>
#include <Xm/PushB.h>
#include <Xm/MainW.h>
#include <X11/cursorfont.h>
#include <Xm/DragDrop.h>
#include <Xm/AtomMgr.h>
#include <tool_frames.hxx>
#include <evm_fast_help.hxx>
#include <evm_dashboard.hxx>
#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif

#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#endif

#include <globalWid.hxx>


#define PROXY_NONE      -1
#define PROXY_LINE       0
#define PROXY_BOX        1
#define PROXY_TEXT       2
#define PROXY_DOT        3
#define PROXY_COMPONENT  4


#define DRAG_TOL        8 // how many pixels to move to decide were doing a drag operation
#define DRAG_DISARMED  -1
#define DRAG_ARMED      0
#define DRAG_INPROGRESS 1

extern Display* DisplayP;
extern Window WindowID;
extern app_globals globals;
extern int dodebug; // 126497

static int widget_create_counter = 0;
static int grabx = 0, graby = 0;

void draw_grid ( Widget myw, int doit );
void vis_line ( Widget widget, int x1, int y1, int x2, int y2 );
void draw_funky_box ( Widget widget, int anchorx, int anchory, int movex, int movey );
int distance ( int x1,int y1,int x2,int y2 ); // calculates the distance between two points
void show_interactive_data ( const char *str );
void clean_up_grobject(Widget widget, int sx, int sy );
void apply_grobject( int clearit );
void SetSensitive(Widget w, int bSet);
void render_proxy (Widget widget );

// ===================================================================
// debug functions 126497
// ===================================================================

void dump_gr_object ( const gr_object &grobj )
{
  printf ( "gr_object [\n");
  printf ( "\tgr_index = %d, ", grobj.gr_index); // index of the active elem,pix,control
  printf ( "gr_proxy = %d, ", grobj.gr_proxy); //proxy graphics 0=line, 1=box.
  printf ( "gr_elem = 0x%X, ", grobj.gr_elem); // pointer for the active element
  printf ( "gr_pix = 0x%X, ", grobj.gr_pix); // pointer for the active element
  printf ( "gr_control = 0x%X\n", grobj.gr_control); // pointer for the active element
  printf ( "\tgr_x1,gr_y1 = %d,%d, ", grobj.gr_x1, grobj.gr_y1); // geometry for interactive controls
  printf ( "gr_x2,gr_y2 = %d, ", grobj.gr_x2,  grobj.gr_y2);
  printf ( "gr_action = %d, ", grobj.gr_action); // -1 = off, 0=move, 1=resize_tl, 2=resize_tr, 3=rezise_bl, 4=resize_br 
  printf ( "gr_string = %s\n", grobj.gr_string?grobj.gr_string:"NULL") ; // for text moving
  //  printf ( "\tgr_font  = 0x%X\n", grobj.gr_font); // for text display
  printf ( "]\n");  
}

void dump_app_globals()
{
  printf ( "app_globals dump, input_file = `%s`\n", globals.input_file ); 
  //Widget gdtbase;  // widgets that are useful
  //Widget ceditWidget;
  //Widget geditWidget;
  //Widget peditWidget;
  //Pixel evm_color_bg; // predefined x colors
  //Pixel evm_color_fg;
  //Pixel evm_color1;
  //Pixel evm_color2;
  //Pixel evm_color3;
  //Pixel evm_color4;
  //Pixel evm_color5;
  //Pixel evm_color_ro;
  //Pixel evm_color_uni;
  //Pixel evm_color_app;
  //Pixel evm_color_err;
  //Pixel evm_color_sts;
  //Pixel evm_color_select; 
  
  //fast_help *fasthelper;     // live objects
  //evm_dashboard *idashboard;
  //evm_toolbar *toolbarx; // toolbar object
  printf ( "blocdoc = 0x%X, ", globals.blocdoc);
  printf ( "palettedoc = 0x%X, ", globals.palettedoc);
  printf ( "ceditSheet = 0x%X, ", globals.cedit);
  printf ( "geditSheet = 0x%X, ", globals.gedit);
  printf ( "peditSheet = 0x%X\n", globals.pedit);
  //evm_tab_manager *tman;

  printf ( "editmode = %d, ", globals.editmode); // 0=work, 1=edit
  printf ( "lock_h = %d, ", globals.lock_h);
  printf ( "lock_v = %d, ", globals.lock_v); // for drawing lines, locks a dimension
  printf ( "snappy = %d, ", globals.snappy); 
  printf ( "snap_size = %d, ", globals.snap_size);
  printf ( "grid_size = %d\n", globals.grid_size);
  printf ( "set_color = %d, ", globals.set_color);
  printf ( "set_family = %d, ", globals.set_family);
  printf ( "set_points = %d, ", globals.set_points);
  printf ( "set_linewidth = %d\n", globals.set_linewidth);

  printf ( "active_elem = 0x%X, ", globals.active_elem);
  printf ( "active_pix = 0x%X, ", globals.active_pix);
  printf ( "active_control = 0x%X\n", globals.active_control);

  printf ( "show_grid = %d, ", globals.show_grid );
  printf ( "show_graphics = %d, ", globals.show_graphics );
  printf ( "show_components = %d, ", globals.show_components );
  printf ( "show_controls = %d, ", globals.show_controls );
  printf ( "show_tooltips = %d\n", globals.show_tooltips );

  dump_gr_object( globals.gr_sel );
  // dump_gr_object( globals.gr_undo ); // single undo
  // dump_gr_object( globals.gr_redo ); // single redo
};





int snp ( int value ) // snap to grid function 
{
  if ( globals.snap_size > 1 && globals.snappy )
    {
      int nv = 0,vv = value;
      int vx = vv % globals.snap_size;
      if (vx < globals.snap_size/2) nv = vv-vx;
      else nv = vv+(globals.snap_size-vx); 
      return nv;
    }
  return value;  
}



// ===================================================================
// Block diagram graphics handling
// ===================================================================

static int an_x = 0, an_y = 0, la_x = 0, la_y = 0, dragon = 0; // for box drag ops
static int anchorX_local=0, anchorY_local=0, lastX=0, lastY=0; // for RB functions
static int gcinit = 0;
static GC gcx;


// stock control detect
control_type control_creator ()
{
  if ( XmToggleButtonGetState(cpbButton) ) return ct_pushbutton;   // generic pushbutton
  if ( XmToggleButtonGetState(ccbButton) ) return ct_checkbutton;  // generic checkbox
  if ( XmToggleButtonGetState(cchButton) ) return ct_choice;      // option menu
  if ( XmToggleButtonGetState(ccbxButton) ) return ct_combo;        // combo box
  if ( XmToggleButtonGetState(clsButton) ) return ct_list;        // listbox
  if ( XmToggleButtonGetState(cspButton) ) return ct_spintext;     // spinbox list
  if ( XmToggleButtonGetState(ctxButton) ) return ct_text;        // text 
  if ( XmToggleButtonGetState(cldButton) ) return ct_led;         // boolean LED type status display ?
  if ( XmToggleButtonGetState(cplButton) ) return ct_plot;        // plot widget (sciplot) 
  if ( XmToggleButtonGetState(clbButton) ) return ct_label;       // label 
                                                                  
  if ( XmToggleButtonGetState(ctblButton) ) return ct_table;       // table 

  
  Widget *children = NULL;               // check the custom varaints
  int nn, number = 0, setx = False;
  XtVaGetValues ( customMenu, XmNchildren, &children, XmNnumChildren, &number, NULL );
  for ( nn=0; nn<number; nn++) 
    if ( XmToggleButtonGetState( children[nn] )) // we have a setter....
      setx = True;  
  if ( setx ) return ct_custom;      // drawnbutton + graphics
  return ct_last;
}

// custom control detect
int custom_creator ()
{
  Widget *children = NULL;               // check the custom varaints
  int nn, number = 0;
  XtVaGetValues ( customMenu, XmNchildren, &children, XmNnumChildren, &number, NULL );
  for ( nn=0; nn<number; nn++) 
    if ( XmToggleButtonGetState( children[nn] )) // we have a setter....
      return nn;  
  return -1;
}

// graphics detect
dc_elem_type graphic_creator()
{
  if ( XmToggleButtonGetState(glButton)) return dc_elem_line; 
  if ( XmToggleButtonGetState(gcButton)) return dc_elem_circle;
  if ( XmToggleButtonGetState(gbButton)) return dc_elem_rect; 
  if ( XmToggleButtonGetState(gtButton)) return dc_elem_text; 
  if ( XmToggleButtonGetState(gdButton)) return dc_elem_dot; 
  Widget *children = NULL;               // check the custom varaints
  int nn, number = 0, setx = False;
  XtVaGetValues ( componentMenu, XmNchildren, &children, XmNnumChildren, &number, NULL );
  for ( nn=0; nn<number; nn++) 
    if ( XmToggleButtonGetState( children[nn] )) // we have a setter....
      setx = True;  
  if ( setx ) return dc_elem_point; // a component (hack)
  return dc_elem_last;
}

int component_creator()
{
  Widget *children = NULL;
  int nn, number = 0;
  XtVaGetValues ( componentMenu, XmNchildren, &children, XmNnumChildren, &number, NULL );
  for ( nn=0; nn<number; nn++) 
    if ( XmToggleButtonGetState( children[nn] )) // we have a setter....
      return nn;
  return -1; 
}

int color_creator()
{
  if ( XmToggleButtonGetState(colordButton)) return 0; 
  if ( XmToggleButtonGetState(color1Button)) return 1;
  if ( XmToggleButtonGetState(color2Button)) return 2;
  if ( XmToggleButtonGetState(color3Button)) return 3;
  if ( XmToggleButtonGetState(color4Button)) return 4;
  if ( XmToggleButtonGetState(color5Button)) return 5;
  return 0;
}

int family_creator()
{
  if ( XmToggleButtonGetState(font1Button)) return 0; 
  if ( XmToggleButtonGetState(font2Button)) return 1;
  if ( XmToggleButtonGetState(font3Button)) return 2;
  if ( XmToggleButtonGetState(font4Button)) return 3;
  if ( XmToggleButtonGetState(font5Button)) return 4;
  if ( XmToggleButtonGetState(font6Button)) return 5;
  if ( XmToggleButtonGetState(font7Button)) return 6;
  return 0;
}

int linestyle_creator()
{
  if ( XmToggleButtonGetState(style1Button)) return 0; 
  if ( XmToggleButtonGetState(style2Button)) return 1;
  if ( XmToggleButtonGetState(style3Button)) return 2;
  return 0;
}

///====================================================================

void init_gc (Widget widget)
{
  XGCValues gcv; // graphics drawing stuff 
  Pixel fg = 0, bg = 1; // graphics drawing stuff 
  XRectangle Rect[1];
  XtVaGetValues ( widget, XmNforeground, &fg, XmNbackground, &bg, NULL );
  gcv.function = GXxor;
  gcv.foreground = bg;
  gcx = XCreateGC(XtDisplay(widget), XtWindow(widget), (GCFunction | GCForeground ), &gcv );
  // XSetState ( XtDisplay(widget), gcx, bg,fg, GXxor, AllPlanes  ); // set the color, and draw, label the grads
  Rect[0].x = 0;
  Rect[0].y = 0;
  Rect[0].width = 32000;
  Rect[0].height = 32000;
  XSetClipRectangles( XtDisplay(widget), gcx, 0, 0, Rect, 1, Unsorted );
  // XtVaSetValues ( widget, XmNforeground, fg, XmNbackground, bg, NULL );  
  gcinit = 1;
}

// ========= selection primitives


void vis_line ( Widget widget, int x1, int y1, int x2, int y2 )
{
  if (gcinit == 0) init_gc (widget);
  XDrawLine ( XtDisplay(widget), XtWindow(widget), gcx, snp(x1), snp(y1), snp(x2), snp(y2) );
}
 
// this function will draw an xor box relative to the anchor point 2-5-03 VG
void draw_funky_box ( Widget widget, int anchorx, int anchory, int movex, int movey )
{
  if (gcinit == 0) init_gc (widget);

  XRectangle Rc[1];
  //  Rc[0].x = Rc[0].y = 0; Rc[0].width = Rc[0].height = 32000; // allow drawing everywhere
  //  XSetClipRectangles(XtDisplay(widget), (GC)gcx, 0, 0, Rc, 1, Unsorted ); 

  Rc[0].x = snp(anchorx);
  if ( movex < anchorx ) Rc[0].x = snp(movex);  // find the lowest value for origin of X rectangle
  Rc[0].y = snp(anchory);
  if ( movey < anchory ) Rc[0].y = snp(movey);// find the lowest value for origin of X rectangle
  Rc[0].width = snp( abs (movex - anchorx));  // find abs sizes
  Rc[0].height = snp(abs (movey - anchory));   
  //  XFillRectangles(XtDisplay(widget), XtWindow(widget), (GC)gcx, Rc, 1 ); // do it.
  XDrawRectangles(XtDisplay(widget), XtWindow(widget), (GC)gcx, Rc, 1 ); // do it.
}

// this function will draw an xor box relative to the anchor point 2-5-03 VG
void draw_box ( Widget widget, int anchorx, int anchory, int movex, int movey )
{
  if (gcinit == 0) init_gc (widget);

  XRectangle Rc[1];
  
  Rc[0].x = anchorx;
  if ( movex < anchorx ) Rc[0].x = movex;  // find the lowest value for origin of X rectangle
  Rc[0].y = anchory;
  if ( movey < anchory ) Rc[0].y = movey;// find the lowest value for origin of X rectangle
  Rc[0].width = abs (movex - anchorx) ;  // find abs sizes
  Rc[0].height = abs (movey - anchory);    
  XDrawRectangles(XtDisplay(widget), XtWindow(widget), (GC)gcx, Rc, 1 ); // do it.
}

void draw_line ( Widget widget, int x1, int y1, int x2, int y2 )
{
  if (gcinit == 0) init_gc (widget);
  XDrawLine ( XtDisplay(widget), XtWindow(widget), gcx, x1, y1, x2, y2);
}

void draw_dot ( Widget widget, int anchorx, int anchory )
{
  if (gcinit == 0) init_gc (widget);
  XRectangle Rc[1];
  Rc[0].x = anchorx-2;
  Rc[0].y = anchory-2;
  Rc[0].width = 5;  // find abs sizes
  Rc[0].height = 5;   
  XFillRectangles(XtDisplay(widget), XtWindow(widget), (GC)gcx, Rc, 1 ); // do it.
}

void draw_spot ( Widget widget, int anchorx, int anchory ) // for dc_elem_dot
{
  if (gcinit == 0) init_gc (widget);
  XRectangle Rc[1];
  Rc[0].x = anchorx-2;
  Rc[0].y = anchory-2;
  Rc[0].width = 6;  // find abs sizes
  Rc[0].height = 6;   
  XFillRectangles(XtDisplay(widget), XtWindow(widget), (GC)gcx, Rc, 1 ); // do it.
}

void draw_string ( Widget widget, int x1, int y1 )
{
  if (gcinit == 0) init_gc (widget);
  if (globals.gr_sel.gr_string)
    {
      if (globals.gr_sel.gr_font)
	XSetFont ( XtDisplay(widget),gcx, globals.gr_sel.gr_font->fid );
      XDrawString( XtDisplay(widget), XtWindow(widget), gcx, x1,y1, globals.gr_sel.gr_string,
		   strlen(globals.gr_sel.gr_string ) );
    }
}


void change_color_grobject(int colorv )
{
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if ( pxl )
	    {
	      globals.gr_sel.gr_elem->set_color (colorv);
 	      pxl->render ( globals.blocdoc->get_canvas() ); 
	      draw_grid ( globals.blocdoc->get_canvas(), globals.show_grid );
	      render_proxy ( globals.blocdoc->get_canvas() );
	    }
	}
    }
}

void change_style_grobject(int vv )
{
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if ( pxl )
	    {
	      globals.gr_sel.gr_elem->set_style (vv);
 	      pxl->render ( globals.blocdoc->get_canvas() );  
	      draw_grid ( globals.blocdoc->get_canvas(), globals.show_grid );
	      render_proxy ( globals.blocdoc->get_canvas() );
	    }
	}
    }
}

void change_fill_grobject(int vv )
{
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if ( pxl )
	    {
	      globals.gr_sel.gr_elem->set_fill (vv);
 	      pxl->render ( globals.blocdoc->get_canvas() );  
	      draw_grid (  globals.blocdoc->get_canvas(), globals.show_grid );
	      render_proxy ( globals.blocdoc->get_canvas() );
	    }
	}
    }
}

void change_lwidth_grobject(int vv )
{
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if ( pxl )
	    {
	      globals.gr_sel.gr_elem->set_lwidth (vv);
	      pxl->render ( globals.blocdoc->get_canvas() );  
	      draw_grid ( globals.blocdoc->get_canvas(), globals.show_grid );
	      render_proxy ( globals.blocdoc->get_canvas() );
	    }
	}
    }
}

void change_family_grobject(int vv )
{
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if ( pxl )
	    {
	      globals.gr_sel.gr_elem->set_family (vv);
	      globals.gr_undo.gr_font = globals.gr_sel.gr_elem->get_font(globals.blocdoc->get_canvas() );
  	      pxl->render ( globals.blocdoc->get_canvas() );  
	      draw_grid (  globals.blocdoc->get_canvas(), globals.show_grid );
	      render_proxy ( globals.blocdoc->get_canvas() );
	    }
	}
    }
}

void change_points_grobject(int vv )
{
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if ( pxl )
	    {
	      globals.gr_sel.gr_elem->set_points (vv);
	      globals.gr_undo.gr_font = globals.gr_sel.gr_elem->get_font(globals.blocdoc->get_canvas());
 	      pxl->render ( globals.blocdoc->get_canvas() );  
	      draw_grid (  globals.blocdoc->get_canvas(), globals.show_grid );
	      render_proxy ( globals.blocdoc->get_canvas() );
	    }
	}
    }
}

void undo_gredit()
{
  // grey out button until either another action or redo happens

  //capture current state in redo
  globals.gr_redo.gr_proxy = globals.gr_sel.gr_proxy;
  globals.gr_redo.gr_index =globals.gr_sel.gr_index;
  globals.gr_redo.gr_elem =  globals.gr_sel.gr_elem;
  globals.gr_redo.gr_pix = globals.gr_sel.gr_pix;
  globals.gr_redo.gr_control =globals.gr_sel.gr_control;
  globals.gr_redo.gr_x1 =  globals.gr_sel.gr_x1;
  globals.gr_redo.gr_y1 =globals.gr_sel.gr_y1;
  globals.gr_redo.gr_x2 = globals.gr_sel.gr_x2;
  globals.gr_redo.gr_y2 = globals.gr_sel.gr_y2;
  globals.gr_redo.gr_font =  globals.gr_sel.gr_font;
  globals.gr_redo.gr_action = globals.gr_sel.gr_action;
  
  //send undo into current state
  globals.gr_sel.gr_proxy = globals.gr_undo.gr_proxy;
  globals.gr_sel.gr_index =globals.gr_undo.gr_index;
  globals.gr_sel.gr_elem = globals.gr_undo.gr_elem;
  globals.gr_sel.gr_pix = globals.gr_undo.gr_pix;
  globals.gr_sel.gr_control = globals.gr_undo.gr_control;
  globals.gr_sel.gr_x1 = globals.gr_undo.gr_x1;
  globals.gr_sel.gr_y1 = globals.gr_undo.gr_y1;
  globals.gr_sel.gr_x2 = globals.gr_undo.gr_x2;
  globals.gr_sel.gr_y2 = globals.gr_undo.gr_y2;
  globals.gr_sel.gr_font =  globals.gr_undo.gr_font;
  globals.gr_sel.gr_action = globals.gr_undo.gr_action;

  // and put current state into the database
  apply_grobject(False);

  SetSensitive(undoButton, False );
  SetSensitive(redoButton, True ); 
}

void redo_gredit()
{
  //capture current state in undo
  globals.gr_undo.gr_proxy = globals.gr_sel.gr_proxy;
  globals.gr_undo.gr_index =globals.gr_sel.gr_index;
  globals.gr_undo.gr_elem =  globals.gr_sel.gr_elem;
  globals.gr_undo.gr_pix = globals.gr_sel.gr_pix;
  globals.gr_undo.gr_control = globals.gr_sel.gr_control;
  globals.gr_undo.gr_x1 =  globals.gr_sel.gr_x1;
  globals.gr_undo.gr_y1 =globals.gr_sel.gr_y1;
  globals.gr_undo.gr_x2 = globals.gr_sel.gr_x2;
  globals.gr_undo.gr_y2 = globals.gr_sel.gr_y2;
  globals.gr_undo.gr_font = globals.gr_sel.gr_font;
  globals.gr_undo.gr_action = globals.gr_sel.gr_action;
  
  //send redo into current state
  globals.gr_sel.gr_proxy = globals.gr_redo.gr_proxy;
  globals.gr_sel.gr_index =globals.gr_redo.gr_index;
  globals.gr_sel.gr_elem = globals.gr_redo.gr_elem;
  globals.gr_sel.gr_pix = globals.gr_redo.gr_pix;
  globals.gr_sel.gr_control =globals.gr_redo.gr_control;
  globals.gr_sel.gr_x1 = globals.gr_redo.gr_x1;
  globals.gr_sel.gr_y1 = globals.gr_redo.gr_y1;
  globals.gr_sel.gr_x2 = globals.gr_redo.gr_x2;
  globals.gr_sel.gr_y2 = globals.gr_redo.gr_y2;
  globals.gr_sel.gr_font =globals.gr_redo.gr_font;
  globals.gr_sel.gr_action = globals.gr_redo.gr_action;

  // and put current state into the database
  apply_grobject(False);
  SetSensitive(undoButton, True );
  SetSensitive(redoButton, False );
}


void delete_selected_grobject()
{
  Widget widget = globals.gdtbase;
  
  if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  dc_picture* p0 = NULL;
	  if ( pxl )
	    {
	      p0 = pxl->get_picture(0);
	      if ( p0 ) // interrogate elements
		p0->remove_elem (globals.gr_sel.gr_index);
	    }
	}
    }
  else if ( globals.gr_sel.gr_pix ) // clean up picture
    {
      if (globals.blocdoc)
	{     
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if (pxl)
	    pxl->remove_picture ( globals.gr_sel.gr_index);  // interrogate components
	}
    }
  else if ( globals.gr_sel.gr_control ) // clean up control 
    {
      if ( globals.blocdoc )
	{
	  control_list *clx = globals.blocdoc->get_controls();
	  if (clx)
	    clx->remove_control ( globals.gr_sel.gr_index);  // interrogate components
	} 
    }
    // and blank it
   globals.gr_sel.gr_proxy = PROXY_NONE;
   globals.gr_sel.gr_index = -1;
   globals.gr_sel.gr_elem = NULL;
   globals.gr_sel.gr_pix = NULL;
   globals.gr_sel.gr_control =NULL;
   globals.gr_sel.gr_x1 = -1;
   globals.gr_sel.gr_y1 = -1;
   globals.gr_sel.gr_x2 = -1;
   globals.gr_sel.gr_y2 = -1;
   globals.gr_sel.gr_font = NULL;
   globals.gr_sel.gr_action = -1;
   
   if (globals.gr_sel.gr_string)
     {
       free (globals.gr_sel.gr_string);
       globals.gr_sel.gr_string = NULL;
     }

   if ( globals.blocdoc )
     {
       picture_list *pxl = globals.blocdoc->get_pictures();
       if ( pxl )
	 pxl->render ( globals.blocdoc->get_canvas() );  
       draw_grid ( widget, globals.show_grid );
     }
}


void apply_grobject( int clearit )
{
   if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  dc_picture* px = NULL;
	  dc_elem *elm = NULL;
	  if ( pxl )
	    {
	      px = pxl->get_picture(0);
	      if ( px ) // interrogate elements
		{
		  elem_list *elx = px->get_elems();
		  if (elx)
		    {
		      elm = elx->get_elem (globals.gr_sel.gr_index);
		      if (elm)
			{
			  elm->set_hider(0);
 			  if (elm->get_type() == dc_elem_line ) 
			    {
			      elm->set_coords( globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y1,
					       globals.gr_sel.gr_x2,
					       globals.gr_sel.gr_y2 );
			    }
			  else if (elm->get_type() == dc_elem_text || elm->get_type() == dc_elem_dot)
			    {
			      elm->set_coords( globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y1,
					       -1,
					       -1 );
			    }
			  else // box stuff
			    {
			      int swap = 0;
			      if (globals.gr_sel.gr_x1 > globals.gr_sel.gr_x2 )
				{
				  swap = globals.gr_sel.gr_x2;
				  globals.gr_sel.gr_x2 = globals.gr_sel.gr_x1;
				  globals.gr_sel.gr_x1 = swap;
				}
			      if (globals.gr_sel.gr_y1 > globals.gr_sel.gr_y2 )
				{
				  swap = globals.gr_sel.gr_y2;
				  globals.gr_sel.gr_y2 = globals.gr_sel.gr_y1;
				  globals.gr_sel.gr_y1 = swap;
				}
			      elm->set_coords( globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y1,
					       globals.gr_sel.gr_x2-globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y2-globals.gr_sel.gr_y1 );
			    }
			}
		    }
		}
	    }
	}
    }
  else if ( globals.gr_sel.gr_pix ) // clean up picture
    {
      if (globals.blocdoc)
	{     
	  dc_picture* px = NULL;
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if (pxl)
	    px = pxl->get_picture(globals.gr_sel.gr_index);  // interrogate components
	  if (px)
	    {
	      px->set_draw_enable(1);
	      px->set_offsets ( globals.gr_sel.gr_x1,
				globals.gr_sel.gr_y1 );
	    }
	}
    }
  else if ( globals.gr_sel.gr_control ) // clean up control 
    {
      if ( globals.blocdoc )
	{
	  control *cx = NULL;
	  control_list *clx = globals.blocdoc->get_controls();
	  if (clx)
	    cx = clx->get_control(globals.gr_sel.gr_index);  // interrogate components
	  if (cx)
	    {
	      int swap =0;
	      if (globals.gr_sel.gr_x1 > globals.gr_sel.gr_x2)
		{
		  swap = globals.gr_sel.gr_x2;
		  globals.gr_sel.gr_x2 = globals.gr_sel.gr_x1;
		  globals.gr_sel.gr_x1 = swap;
		}
	      if (globals.gr_sel.gr_y1 > globals.gr_sel.gr_y2)
		{
		  swap = globals.gr_sel.gr_y2;
		  globals.gr_sel.gr_y2 = globals.gr_sel.gr_y1;
		  globals.gr_sel.gr_y1 = swap;
		}
	      cx->set_geo (globals.gr_sel.gr_x1,
			   globals.gr_sel.gr_y1,
			   globals.gr_sel.gr_x2-globals.gr_sel.gr_x1,
			   globals.gr_sel.gr_y2-globals.gr_sel.gr_y1 );
	      Widget wid = cx->get_control();
	      if ( wid )
		XtManageChild(wid);
	    }
	} 
    }

   if ( clearit)
     {       
       // and blank it
       globals.gr_sel.gr_proxy = PROXY_NONE;
       globals.gr_sel.gr_index = -1;
       globals.gr_sel.gr_elem = NULL;
       globals.gr_sel.gr_pix = NULL;
       globals.gr_sel.gr_control =NULL;
       globals.gr_sel.gr_x1 = -1;
       globals.gr_sel.gr_y1 = -1;
       globals.gr_sel.gr_x2 = -1;
       globals.gr_sel.gr_y2 = -1;
       globals.gr_sel.gr_font = NULL;
       globals.gr_sel.gr_action = -1;
       
       if (globals.gr_sel.gr_string)
	 {
	   free (globals.gr_sel.gr_string);
	   globals.gr_sel.gr_string = NULL;
	 }
     }
   
   if ( globals.blocdoc )
     {
       picture_list *pxl = globals.blocdoc->get_pictures();
       if ( pxl )
	 pxl->render ( globals.blocdoc->get_canvas() );  
       draw_grid ( globals.blocdoc->get_canvas(), globals.show_grid );
     }
}

void clean_up_grobject(Widget widget, int sx, int sy )
{
   if ( globals.gr_sel.gr_elem ) // clean up element
    {
      if (globals.blocdoc)
	{
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  dc_picture* px = NULL;
	  dc_elem *elm = NULL;
	  if ( pxl )
	    {
	      px = pxl->get_picture(0);
	      if ( px ) // interrogate elements
		{
		  elem_list *elx = px->get_elems();
		  if (elx)
		    {
		      elm = elx->get_elem (globals.gr_sel.gr_index);
		      if (elm)
			{
			  elm->set_hider(0);
 			  if (elm->get_type() == dc_elem_line ) 
			    {
			      elm->set_coords( globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y1,
					       globals.gr_sel.gr_x2,
					       globals.gr_sel.gr_y2 );
			    }
			  else if (elm->get_type() == dc_elem_text || elm->get_type() == dc_elem_dot )
			    {
			      elm->set_coords( globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y1,
					       -1,
					       -1 );
			    }
			  else // box stuff
			    {
			      int swap =0;
			      if (globals.gr_sel.gr_x1 > globals.gr_sel.gr_x2)
				{
				  swap = globals.gr_sel.gr_x2;
				  globals.gr_sel.gr_x2 = globals.gr_sel.gr_x1;
				  globals.gr_sel.gr_x1 = swap;
				}
			      if (globals.gr_sel.gr_y1 > globals.gr_sel.gr_y2)
				{
				  swap = globals.gr_sel.gr_y2;
				  globals.gr_sel.gr_y2 = globals.gr_sel.gr_y1;
				  globals.gr_sel.gr_y1 = swap;
				}
			      elm->set_coords( globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y1,
					       globals.gr_sel.gr_x2-globals.gr_sel.gr_x1,
					       globals.gr_sel.gr_y2-globals.gr_sel.gr_y1 );
			    }
			}
		    }
		}
	    }
	}
    }
  else if ( globals.gr_sel.gr_pix ) // clean up picture
    {
      if (globals.blocdoc)
	{     
	  dc_picture* px = NULL;
	  picture_list *pxl = globals.blocdoc->get_pictures();
	  if (pxl)
	    px = pxl->get_picture(globals.gr_sel.gr_index);  // interrogate components
	  if (px)
	    {
	      px->set_draw_enable(1);
	      px->set_offsets ( globals.gr_sel.gr_x1,
				globals.gr_sel.gr_y1 );
	    }
	}
    }
  else if ( globals.gr_sel.gr_control ) // clean up control 
    {
      if ( globals.blocdoc )
	{
	  control *cx = NULL;
	  control_list *clx = globals.blocdoc->get_controls();
	  if (clx)
	    cx = clx->get_control(globals.gr_sel.gr_index);  // interrogate components
	  if (cx)
	    {
	      int swap =0;
	      if (globals.gr_sel.gr_x1 > globals.gr_sel.gr_x2)
		{
		  swap = globals.gr_sel.gr_x2;
		  globals.gr_sel.gr_x2 = globals.gr_sel.gr_x1;
		  globals.gr_sel.gr_x1 = swap;
		}
	      if (globals.gr_sel.gr_y1 > globals.gr_sel.gr_y2)
		{
		  swap = globals.gr_sel.gr_y2;
		  globals.gr_sel.gr_y2 = globals.gr_sel.gr_y1;
		  globals.gr_sel.gr_y1 = swap;
		}
	       cx->set_geo (globals.gr_sel.gr_x1,
			    globals.gr_sel.gr_y1,
			    globals.gr_sel.gr_x2-globals.gr_sel.gr_x1,
			    globals.gr_sel.gr_y2-globals.gr_sel.gr_y1 );
	      Widget wid = cx->get_control();
	      if ( wid )
		XtManageChild(wid);
	    }
	} 
    }

   // and blank it
   globals.gr_sel.gr_proxy = PROXY_NONE;
   globals.gr_sel.gr_index = -1;
   globals.gr_sel.gr_elem = NULL;
   globals.gr_sel.gr_pix = NULL;
   globals.gr_sel.gr_control =NULL;
   globals.gr_sel.gr_x1 = -1;
   globals.gr_sel.gr_y1 = -1;
   globals.gr_sel.gr_x2 = -1;
   globals.gr_sel.gr_y2 = -1;
   globals.gr_sel.gr_font = NULL;
   globals.gr_sel.gr_action = -1;
   
   if (globals.gr_sel.gr_string)
     {
       free (globals.gr_sel.gr_string);
       globals.gr_sel.gr_string = NULL;
     }
   
   if ( globals.blocdoc )
     {
       picture_list *pxl = globals.blocdoc->get_pictures();
       if ( pxl )
	 pxl->render ( globals.blocdoc->get_canvas() );  
       draw_grid ( widget, globals.show_grid );
     }   
}


void select_proxy (Widget widget, int en, int pn, int cn ) 
{
  if ( dodebug )
    {
      printf ( "select_proxy() selected object = \n" );
      dump_gr_object ( globals.gr_sel );
    }

  globals.gr_sel.gr_action = -1; 
  draw_grid ( widget, globals.show_grid );
  if ( en > -1 && globals.blocdoc )
    {
      picture_list *pxl = globals.blocdoc->get_pictures();
      dc_picture* px = NULL;
      if ( pxl )
	{
	  px = pxl->get_picture(0);
	  if ( px ) // interrogate elements
	    {
	      elem_list *elx = px->get_elems();
	      if (elx)
		globals.gr_sel.gr_elem = elx->get_elem (en);
	    }
	}
      globals.gr_sel.gr_index = en;
      globals.gr_undo.gr_index = en; //undo state
      globals.gr_undo.gr_elem = globals.gr_sel.gr_elem;
      if (globals.gr_sel.gr_elem ) // figure out type to determine proxy
	{
	  globals.gr_sel.gr_elem->set_hider(1); // hide the real deal
	  if (globals.gr_sel.gr_elem->get_type() == dc_elem_line )
	    {
	      globals.gr_sel.gr_proxy = PROXY_LINE; // do a line
	      globals.gr_undo.gr_proxy = PROXY_LINE; // do a line
	      globals.gr_sel.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record coords
	      globals.gr_sel.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_sel.gr_x2 = globals.gr_sel.gr_elem->get_x2();
	      globals.gr_sel.gr_y2 = globals.gr_sel.gr_elem->get_y2();
	      globals.gr_undo.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record undo
	      globals.gr_undo.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_undo.gr_x2 = globals.gr_sel.gr_elem->get_x2();
	      globals.gr_undo.gr_y2 = globals.gr_sel.gr_elem->get_y2();
	      render_proxy ( widget ); // draw it
 	      draw_line (widget, 
			globals.gr_sel.gr_elem->get_x1(),
			globals.gr_sel.gr_elem->get_y1(),
			globals.gr_sel.gr_elem->get_x2(),
 			globals.gr_sel.gr_elem->get_y2() ); // make the proxy

	    }
	  else if (globals.gr_sel.gr_elem->get_type() == dc_elem_text )
	    {
	      globals.gr_sel.gr_proxy = PROXY_TEXT; // do a dot
	      globals.gr_undo.gr_proxy = PROXY_TEXT; // undo state
	      
	      if (globals.gr_sel.gr_elem->get_type() == dc_elem_text)
		{
		  if (globals.gr_sel.gr_string)
		    {
		      free (globals.gr_sel.gr_string);
		      globals.gr_sel.gr_string = NULL;
		    }
		  globals.gr_sel.gr_string = strdup ( globals.gr_sel.gr_elem->get_string() 
						      ? globals.gr_sel.gr_elem->get_string(): " " );
		  
		  globals.gr_sel.gr_font = globals.gr_sel.gr_elem->get_font(widget);
		  
		  if (globals.gr_undo.gr_string) // undo state
		    {
		      free (globals.gr_undo.gr_string);
		      globals.gr_undo.gr_string = NULL;
		    }
		  globals.gr_undo.gr_string = strdup ( globals.gr_sel.gr_elem->get_string() 
						       ? globals.gr_sel.gr_elem->get_string(): " " );
		  globals.gr_undo.gr_font = globals.gr_sel.gr_elem->get_font(widget);	      
		}
	      globals.gr_sel.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record coords
	      globals.gr_sel.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_sel.gr_x2 = -1;
	      globals.gr_sel.gr_y2 = -1;
	      globals.gr_undo.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record undo
	      globals.gr_undo.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_undo.gr_x2 = -1;
	      globals.gr_undo.gr_y2 = -1;
	      render_proxy ( widget ); // draw it
	      if (globals.gr_sel.gr_elem->get_type() == dc_elem_text)
		draw_string ( widget, globals.gr_sel.gr_elem->get_x1(),
			      globals.gr_sel.gr_elem->get_y1() );
	    }
	  else if (globals.gr_sel.gr_elem->get_type() == dc_elem_dot )
	    {
	      globals.gr_sel.gr_proxy = PROXY_DOT; // do a dot
	      globals.gr_undo.gr_proxy = PROXY_DOT; // undo state	      
	      globals.gr_sel.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record coords
	      globals.gr_sel.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_sel.gr_x2 = -1;
	      globals.gr_sel.gr_y2 = -1;
	      globals.gr_undo.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record undo
	      globals.gr_undo.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_undo.gr_x2 = -1;
	      globals.gr_undo.gr_y2 = -1;
	      render_proxy ( widget ); // draw it
	    }
	  else
	    {
	      globals.gr_sel.gr_proxy = PROXY_BOX; // do a box
	      globals.gr_undo.gr_proxy = PROXY_BOX; // undo state

	      globals.gr_sel.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record coords
	      globals.gr_sel.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_sel.gr_x2 = globals.gr_sel.gr_elem->get_x2()+globals.gr_sel.gr_elem->get_x1();
	      globals.gr_sel.gr_y2 = globals.gr_sel.gr_elem->get_y2()+globals.gr_sel.gr_elem->get_y1();
	      globals.gr_undo.gr_x1 = globals.gr_sel.gr_elem->get_x1(); // record undo
	      globals.gr_undo.gr_y1 = globals.gr_sel.gr_elem->get_y1();
	      globals.gr_undo.gr_x2 = globals.gr_sel.gr_elem->get_x2()+globals.gr_sel.gr_elem->get_x1();
	      globals.gr_undo.gr_y2 = globals.gr_sel.gr_elem->get_y2()+globals.gr_sel.gr_elem->get_y1();
	      render_proxy ( widget ); // draw it
 	      draw_box ( widget, // make the proxy
 			       globals.gr_sel.gr_elem->get_x1(),
			       globals.gr_sel.gr_elem->get_y1(),
 			       globals.gr_sel.gr_elem->get_x2()+globals.gr_sel.gr_elem->get_x1(),
 			       globals.gr_sel.gr_elem->get_y2()+globals.gr_sel.gr_elem->get_y1() ); 
	      SetSensitive(undoButton, True );
	      SetSensitive(redoButton, False );
	    }
	}
    }
  if ( pn > -1 && globals.blocdoc )
    {     
      picture_list *pxl = globals.blocdoc->get_pictures();
      if (pxl)
	globals.gr_sel.gr_pix = pxl->get_picture(pn);  // interrogate components

      if (globals.gr_sel.gr_pix)
	{
	  globals.gr_sel.gr_proxy = PROXY_COMPONENT;  // do a box
	  globals.gr_sel.gr_index = pn;
	  globals.gr_undo.gr_proxy = PROXY_COMPONENT;  // undo state
	  globals.gr_undo.gr_index = pn;
	  globals.gr_undo.gr_pix = globals.gr_sel.gr_pix;

	  globals.gr_sel.gr_pix->set_draw_enable(0);
	  globals.gr_sel.gr_x1 = globals.gr_sel.gr_pix->get_offx(); // record coords
	  globals.gr_sel.gr_y1 = globals.gr_sel.gr_pix->get_offy();
	  globals.gr_sel.gr_x2 = globals.gr_sel.gr_pix->get_offx()+globals.gr_sel.gr_pix->get_ex();
	  globals.gr_sel.gr_y2 = globals.gr_sel.gr_pix->get_offy()+globals.gr_sel.gr_pix->get_ey();
	  globals.gr_undo.gr_x1 = globals.gr_sel.gr_pix->get_offx(); // record undo
	  globals.gr_undo.gr_y1 = globals.gr_sel.gr_pix->get_offy();
	  globals.gr_undo.gr_x2 = globals.gr_sel.gr_pix->get_offx()+globals.gr_sel.gr_pix->get_ex();
	  globals.gr_undo.gr_y2 = globals.gr_sel.gr_pix->get_offy()+globals.gr_sel.gr_pix->get_ey();
	  render_proxy ( widget ); // draw it
	  SetSensitive(undoButton, True );
	  SetSensitive(redoButton, False );
	}
    }

  if ( cn > -1 && globals.blocdoc )
    {
      control_list *clx = globals.blocdoc->get_controls();
      if (clx)
	globals.gr_sel.gr_control = clx->get_control(cn);  // interrogate components

      if (globals.gr_sel.gr_control)
	{
	  globals.gr_sel.gr_proxy = PROXY_BOX; // do a box
	  globals.gr_sel.gr_index = cn;
	  globals.gr_undo.gr_proxy = PROXY_BOX; //undo state
	  globals.gr_undo.gr_index = cn;
	  globals.gr_undo.gr_control = globals.gr_sel.gr_control;

	  Widget wid = globals.gr_sel.gr_control->get_control();
	  if ( wid )
	    XtUnmanageChild(wid);
	  globals.gr_sel.gr_x1 = globals.gr_sel.gr_control->get_x1(); // record coords
	  globals.gr_sel.gr_y1 = globals.gr_sel.gr_control->get_y1();
	  globals.gr_sel.gr_x2 = globals.gr_sel.gr_control->get_x2()+globals.gr_sel.gr_control->get_x1();
	  globals.gr_sel.gr_y2 = globals.gr_sel.gr_control->get_y2()+globals.gr_sel.gr_control->get_y1();
	  globals.gr_undo.gr_x1 = globals.gr_sel.gr_control->get_x1(); // record undo
	  globals.gr_undo.gr_y1 = globals.gr_sel.gr_control->get_y1();
	  globals.gr_undo.gr_x2 = globals.gr_sel.gr_control->get_x2()+globals.gr_sel.gr_control->get_x1();
	  globals.gr_undo.gr_y2 = globals.gr_sel.gr_control->get_y2()+globals.gr_sel.gr_control->get_y1();
	  render_proxy ( widget ); // draw it
	  SetSensitive(undoButton, True );
	  SetSensitive(redoButton, False );
	} 
    }
 XmUpdateDisplay( mainWindow );
}


void resize_proxy ( Widget widget, int sx, int sy, int erase_only ) 
{
  if ( dodebug )
    {
      printf ( "resize_proxy() selected object = \n" );
      dump_gr_object ( globals.gr_sel );
    }

  if (globals.gr_sel.gr_action > 0 ) // we are active
    {
      char buff[128];
      if ( globals.gr_sel.gr_proxy == PROXY_BOX) // proxy box 
	{
	  render_proxy ( widget ); // draw it

	  if (globals.gr_sel.gr_action == 1) // tl  
	    {
	      globals.gr_sel.gr_x1 = snp(sx);  // change value
	      globals.gr_sel.gr_y1 = snp(sy); 
	    }
	  else if (globals.gr_sel.gr_action == 2) // tr  
	    {
	      globals.gr_sel.gr_x1 = snp(sx);  // change value
	      globals.gr_sel.gr_y2 = snp(sy); 
	    }
	  else if (globals.gr_sel.gr_action == 3) // bl  
	    {
	      globals.gr_sel.gr_x2 = snp(sx);  // change value
	      globals.gr_sel.gr_y1 = snp(sy); 
	    }
	  else if (globals.gr_sel.gr_action == 4) // br 
	    {
	      globals.gr_sel.gr_x2 = snp(sx);  // change value
	      globals.gr_sel.gr_y2 = snp(sy); 
	    }

	  render_proxy ( widget ); // draw it

	  sprintf(buff ,"Resizing %d,%dx%d,%d",
		  globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y1,
		  globals.gr_sel.gr_x2-globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y2-globals.gr_sel.gr_y1);
	  show_interactive_data ( buff );

	}
      else if ( globals.gr_sel.gr_proxy == PROXY_LINE) // proxy line
	{  
	  render_proxy ( widget ); // draw it
	  if (globals.gr_sel.gr_action == 1)  
	    {
	      globals.gr_sel.gr_x1 = snp(sx);  // change value
	      globals.gr_sel.gr_y1 = snp(sy); 
	    }
	  else
	    {
	      globals.gr_sel.gr_x2 = snp(sx);  // change value
	      globals.gr_sel.gr_y2 = snp(sy); 
	    }
	  
	  render_proxy ( widget ); // draw it

	  sprintf(buff ,"Resizing %d,%d and %d,%d",
		  globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y1,
		  globals.gr_sel.gr_x2,
		  globals.gr_sel.gr_y2 );
	  show_interactive_data ( buff );
	}
    }

  if (erase_only) // reset action
    globals.gr_sel.gr_action = -1;    
}

#define CDIST 7 // capture distance
 
void move_proxy (Widget widget, int sx, int sy, int erase_only ) 
{
  if ( sx == globals.gr_sel.gr_x1 && sy == globals.gr_sel.gr_y1 ) return; // not moving!

  char buff[128];

  if ( globals.gr_sel.gr_index > -1 ) // we have an object selected... lets play a game.
    {
       if (globals.gr_sel.gr_action == -1 ) // determine what we are going to do!
	{  // our options are :  0=move, 1=resize_tl, 2=resize_tr, 3=rezise_bl, 4=resize_br 
	  // to figure it out, look at the proxy and see if we are near the dots, if not, we move
	  grabx=0; // offset from gr_x1,gr_y1 to sx,sy
	  graby=0;
	  if ( globals.gr_sel.gr_proxy == PROXY_BOX ) // proxy box, we can do it all
	    {
	      // dot detect...
	      if ( distance (sx,sy, globals.gr_sel.gr_x1, globals.gr_sel.gr_y1) < CDIST )
		globals.gr_sel.gr_action = 1; //resize_tl 
	      else if ( distance (sx,sy, globals.gr_sel.gr_x1, globals.gr_sel.gr_y2) < CDIST )
		globals.gr_sel.gr_action = 2; //resize_tr 
	      else if ( distance (sx,sy, globals.gr_sel.gr_x2, globals.gr_sel.gr_y1) < CDIST )
		globals.gr_sel.gr_action = 3; // rezise_bl 
	      else if ( distance (sx,sy, globals.gr_sel.gr_x2, globals.gr_sel.gr_y2) < CDIST )
		globals.gr_sel.gr_action = 4; // resize_br 
	      else // move operation is wanted, need offsets
		{
		  globals.gr_sel.gr_action = 0;
		  grabx = globals.gr_sel.gr_x1 - sx;
		  graby = globals.gr_sel.gr_y1 - sy;
		}
	    }
	  else if ( globals.gr_sel.gr_proxy == PROXY_LINE ) // proxy line, we can move, do 2 points
	    {  // dot detect
	      int d1=10000, d2 = 10000;
	      d1= distance (sx,sy,globals.gr_sel.gr_x1, globals.gr_sel.gr_y1); 
	      d2 = distance (sx,sy, globals.gr_sel.gr_x2, globals.gr_sel.gr_y2);
	      if ( d1 < CDIST )
		globals.gr_sel.gr_action = 1; //resize_tl (xy1)
	      else if ( d2 < CDIST )
		globals.gr_sel.gr_action = 2; //resize_tr (xy2)
	      else // move operation is wanted, need offsets
		{
		  globals.gr_sel.gr_action = 0;
		  grabx = globals.gr_sel.gr_x1 - sx;
		  graby = globals.gr_sel.gr_y1 - sy;
		}
 	    }
	  else if ( globals.gr_sel.gr_proxy == PROXY_TEXT ) // text,dot -- move only
	    {
	      globals.gr_sel.gr_action = 0;
	      grabx = globals.gr_sel.gr_x1 - sx;
	      graby = globals.gr_sel.gr_y1 - sy;
	    }
	  else if ( globals.gr_sel.gr_proxy == PROXY_DOT ) //  dot -- move only
	    {
	      globals.gr_sel.gr_action = 0;
	      grabx = globals.gr_sel.gr_x1 - sx;
	      graby = globals.gr_sel.gr_y1 - sy;
	    }
	  else if ( globals.gr_sel.gr_proxy == PROXY_COMPONENT ) // COMPONENT -- move only
	    {
	      globals.gr_sel.gr_action = 0;
	      grabx = globals.gr_sel.gr_x1 - sx;
	      graby = globals.gr_sel.gr_y1 - sy;
	    }
	}
      
      if (globals.gr_sel.gr_action > 0 ) // we'll farm out the resize to another function
	{
	  resize_proxy (widget,sx,sy,erase_only ); 
	  return;
	}

      // if ( globals.gr_sel.gr_proxy ==  PROXY_BOX ) // erase box
      // else if ( globals.gr_sel.gr_proxy == PROXY_LINE ) // erase line
      // else if( globals.gr_sel.gr_proxy == PROXY_TEXT ) // do a dot for text
      render_proxy ( widget ); // draw it	}
      
      if (erase_only) 
	{
	  render_proxy ( widget ); // draw it again...
	  return;
	}

      // adjust points, only snap the x1,y1 location, leave the extent alone!

      int ssx = snp(sx);
      int ssy = snp(sy);

      int xdiff = globals.gr_sel.gr_x2 - globals.gr_sel.gr_x1; 
      int ydiff = globals.gr_sel.gr_y2 - globals.gr_sel.gr_y1;

      globals.gr_sel.gr_x1 = ssx + grabx; // and add the grab offsets
      globals.gr_sel.gr_y1 = ssy + graby; 
      globals.gr_sel.gr_x2 = globals.gr_sel.gr_x1 + xdiff;
      globals.gr_sel.gr_y2 = globals.gr_sel.gr_y1 + ydiff;
 
      if ( globals.gr_sel.gr_proxy == PROXY_BOX  // draw box
       || globals.gr_sel.gr_proxy == PROXY_COMPONENT )  
	{
	  sprintf(buff ,"Moving %d,%dx%d,%d",
		  globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y1,
		  globals.gr_sel.gr_x2-globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y2-globals.gr_sel.gr_y1);
	  show_interactive_data ( buff );
	  render_proxy ( widget ); // draw it
	}
      else if ( globals.gr_sel.gr_proxy == PROXY_LINE ) // draw line
	{
	  sprintf(buff ,"Moving %d,%d and %d,%d",
		  globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y1,
		  globals.gr_sel.gr_x2,
		  globals.gr_sel.gr_y2 );
	  show_interactive_data ( buff );
	  render_proxy ( widget ); // draw it
	}
      else if( globals.gr_sel.gr_proxy == PROXY_TEXT ) // draw dot for text
	{
	  sprintf(buff ,"Moving %d,%d",
		  globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y1 );
	  show_interactive_data ( buff );
	  render_proxy ( widget ); // draw it
	}
      else if( globals.gr_sel.gr_proxy == PROXY_DOT ) // draw spot for dot
	{
	  sprintf(buff ,"Moving %d,%d",
		  globals.gr_sel.gr_x1,
		  globals.gr_sel.gr_y1 );
	  show_interactive_data ( buff );
	  render_proxy ( widget ); // draw it
	}
    }
}

void render_proxy (Widget widget ) 
{
  if ( globals.gr_sel.gr_proxy == PROXY_LINE ) //   line
    {
      draw_line (widget, 
		 globals.gr_sel.gr_x1,
		 globals.gr_sel.gr_y1,
		 globals.gr_sel.gr_x2,
		 globals.gr_sel.gr_y2); // make line
      draw_dot( widget, // draw pdots
		globals.gr_sel.gr_x1,
		globals.gr_sel.gr_y1);
      draw_dot( widget, // draw pdots
		globals.gr_sel.gr_x2,
		globals.gr_sel.gr_y2);
    }
  else if ( globals.gr_sel.gr_proxy == PROXY_BOX ) // erase box
    {
      draw_box ( widget,// make the box
		 globals.gr_sel.gr_x1,
		 globals.gr_sel.gr_y1,
		 globals.gr_sel.gr_x2,
		 globals.gr_sel.gr_y2 );
      draw_dot( widget, 
		globals.gr_sel.gr_x1,
		globals.gr_sel.gr_y1 );
      draw_dot( widget, 
		globals.gr_sel.gr_x2,
		globals.gr_sel.gr_y1 );
      draw_dot( widget, 
		globals.gr_sel.gr_x1,
		globals.gr_sel.gr_y2);
      draw_dot( widget, 
		globals.gr_sel.gr_x2,
		globals.gr_sel.gr_y2 );
    }
  else if ( globals.gr_sel.gr_proxy == PROXY_COMPONENT ) // erase box
    {
      draw_box ( widget,// make the box
		 globals.gr_sel.gr_x1,
		 globals.gr_sel.gr_y1,
		 globals.gr_sel.gr_x2,
		 globals.gr_sel.gr_y2 );
    }
  else if( globals.gr_sel.gr_proxy == PROXY_TEXT ) // do a dot,text
    {
      draw_string ( widget, globals.gr_sel.gr_x1,
		    globals.gr_sel.gr_y1 );
      draw_dot( widget, 
		globals.gr_sel.gr_x1,
		globals.gr_sel.gr_y1);
    }
  else if( globals.gr_sel.gr_proxy == PROXY_DOT ) // do a spot for dot
    {
       draw_spot( widget, 
		globals.gr_sel.gr_x1,
		globals.gr_sel.gr_y1);
    }
}



#define COBJ 50 // capture range for an object point

void start_grselect ( Widget widget, int sx, int sy ) 
{
  // find out what we are close to, and "decorate" it
  int edx = 10000;
  int pdx = 10000;
  int cdx = 10000;
  int eindex = -1;
  int pindex = -1;
  int cindex = -1;
  char buff[128];

  if ( globals.blocdoc )
    {
      draw_grid ( widget, globals.show_grid );

      int nn = 0, maxp = 0;
      picture_list *pxl = globals.blocdoc->get_pictures();
      dc_picture* px = NULL;
      if ( pxl )
	{
	  px = pxl->get_picture(0);
	  if ( px ) // interrogate elements
	    {
	      elem_list *elx = px->get_elems();
	      if (elx)
		eindex = elx->close_to (sx,sy,&edx );
	    }
	  pindex = pxl->close_to (sx,sy, &pdx );  // interrogate components
	}
      control_list *clx = globals.blocdoc->get_controls();
      if (clx )
	cindex = clx->close_to ( sx,sy, &cdx );  // interrogate components

      if ( dodebug ) fprintf(stderr,"elem[%d]= %d,pix[%d]=%d,control[%d]=%d\n", eindex, edx, pindex, pdx, cindex, cdx );
      	  
      //  if ( edx == 10000 && pdx == 10000 && cdx == 10000 )
      if ( edx > COBJ && pdx > COBJ && cdx > COBJ ) // if they cant get closer than 60 pixels, wtf
	{
	  // fprintf(stderr,"nothing is selected\n" );
	  sprintf(buff,"Nothing selected.", cindex );
	  show_interactive_data ( buff );
	  clean_up_grobject(widget, sx, sy);	  
	}
      else if ( edx < pdx && edx < cdx )
	{
	  sprintf(buff ,"graphics element[%d] is selected.", eindex );
	  show_interactive_data ( buff );
	  clean_up_grobject(widget,sx, sy);
	  select_proxy(widget,eindex,-1,-1);
	}
      else if ( pdx < edx && pdx < cdx )
	{
	  sprintf(buff,"graphics component[%d] is selected.", pindex );
	  show_interactive_data ( buff );
	  clean_up_grobject(widget,sx, sy);
	  select_proxy(widget,-1, pindex,-1);
	}
      else if ( cdx < pdx && cdx < edx )
	{
	  sprintf(buff,"control[%d] is selected.", cindex );
	  show_interactive_data ( buff );
	  clean_up_grobject(widget,sx, sy);
	  select_proxy(widget,-1,-1,cindex);
	}
      else
	{
	  if ( dodebug ) fprintf(stderr,"start_grselect() cant tell what is selected...\n" );
	  clean_up_grobject(widget,sx, sy);
	}
    }
  if ( dodebug )
    {
      printf ( "start_grselect (%d,%d ) selected object = \n", sx, sy );
      dump_gr_object ( globals.gr_sel );
    }
}


// ========= selection primitives



 

void evm_gdt_events ( Widget widget, XtPointer, XEvent *event )  
{
  switch ( event->type ) 
    {
    case Expose :
      do 
	{
	  draw_grid ( widget, globals.show_grid );
	  if ( globals.blocdoc )
	    {
	      int nn = 0, maxp = 0;
	      picture_list *pxl = globals.blocdoc->get_pictures();
	      dc_picture* px = NULL;
	      if ( pxl )
		{
		  maxp = pxl->get_last()+1;
		  for ( nn=0; nn<maxp; nn++)
		    { 
		      px = pxl->get_picture(nn);
		      if ( px )
			px->render ( globals.blocdoc->get_canvas() );  
		    }
		} 
	    }
	}
      while ( XCheckWindowEvent( XtDisplay(widget), XtWindow(widget), ExposureMask, event) );
      break;

    case ConfigureNotify:
      break;
	
    case ButtonPress: // start it up

      if (dodebug)
	{
	  printf ( "ButtonPress start\n" );
	  dump_app_globals();
	  printf ( "\n\n" );
	}

      if ( event->xbutton.button == 1 && globals.editmode == 0 )
	start_grselect ( widget, event->xbutton.x, event->xbutton.y );

      if ( event->xbutton.button == 2 && globals.editmode == 0 )
	move_proxy ( widget, event->xbutton.x, event->xbutton.y, False );

      else if ( event->xbutton.button == 1 && globals.editmode == 1 ) // 0=work, 1=edit
	{     // do the  m1 + Shift | Control operation  
	  if ( (event->xbutton.state & ShiftMask) || (event->xbutton.state & ControlMask) ) 
	    {
	      if (event->xbutton.state & ControlMask ) globals.lock_v = 1;
	      if (event->xbutton.state & ShiftMask ) globals.lock_h = 1;
	      
	      if ( graphic_creator() == dc_elem_line )
		{
		  anchorX_local = snp(event->xbutton.x);   // save these ...
		  anchorY_local = snp(event->xbutton.y); 
		  lastX = snp(event->xbutton.x);  // save new coords as old coords
		  lastY = snp(event->xbutton.y);
		  vis_line ( widget, anchorX_local, anchorY_local, lastX, lastY );
		  dragon = DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
		}
 	    }
	  else // normal m1 operations - defer to bgos.
	    {
	      if (graphic_creator() == dc_elem_line )
		{
		  globals.lock_h = 0;
		  globals.lock_v = 0;
		  anchorX_local = snp(event->xbutton.x);   // save these ...
		  anchorY_local = snp(event->xbutton.y); 
		  lastX = snp(event->xbutton.x);  // save new coords as old coords
		  lastY = snp(event->xbutton.y);
		  vis_line ( widget, anchorX_local, anchorY_local, lastX, lastY );
		  dragon = DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
		}
	      else // do other things
		{
		  // start an operation
		  an_x = snp(event->xbutton.x);  // cache anchor point, etc
		  an_y = snp(event->xbutton.y);
		  la_x = snp(event->xbutton.x);   
		  la_y = snp(event->xbutton.y);
		  dragon = DRAG_ARMED; // armed for action on drag...
		}
	    }
	}
      break;
      
    case LeaveNotify:   // handle leaving the window gracefully
      {
      }
      break;
      
    case ButtonRelease: // finish it
      if (dodebug)
	{
	  printf ( "ButtonRelease start\n" );
	  dump_app_globals();
	  printf ( "\n\n" );
	}

      if ( event->xbutton.button == 2 && globals.editmode == 0 )
	move_proxy ( widget, event->xbutton.x, event->xbutton.y, True );

      if (event->xbutton.button == 1 && globals.editmode == 1 ) // 0=work, 1=edit
	{  // draw line and stuff it in p0
// 	  if ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ))
// 	    {
//  	    }
// 	  else // unconstrained m1 release == box mode
	    {    
	      if ( graphic_creator() == dc_elem_line )
		{
		  // stuff it in the blocdoc...
		  vis_line ( widget, anchorX_local, anchorY_local, lastX, lastY );
		  if ( globals.blocdoc )
		    {
		      int nn = 0, maxp = 0;
		      picture_list *pxl = globals.blocdoc->get_pictures();
		      dc_picture* px = NULL;
		      if ( pxl )
			{
			  px = pxl->get_picture(0);
			  if ( px )
			    {   // prevent 1 pixel lines 8/24/06
			      if ( distance (anchorX_local,anchorY_local, lastX, lastY ) > 2 )
				{
				  
				  dc_elem *ex = new dc_elem;
				  ex->make_line ( anchorX_local, anchorY_local, 
						  globals.lock_h==0?snp(event->xbutton.x):anchorX_local, 
						  globals.lock_v==0?snp(event->xbutton.y):anchorY_local );
				  ex->set_attr ( globals.set_linewidth, 0, linestyle_creator() );
				  ex->set_color ( color_creator());
				  px->append_elem( ex ); // px->add_elem( ex );
				   
				}
			      px->render ( globals.blocdoc->get_canvas() );  
			      if (globals.gedit)  // update sheet...
				globals.gedit->set_instrument ();
			    }
			}
		    }
		  globals.lock_h = 0;
		  globals.lock_v = 0;
		}
	      else
		{
		  if ( dragon == DRAG_INPROGRESS ) // a drag operation was in progress, stop it
		    {
		      draw_funky_box ( widget, an_x, an_y, la_x, la_y ); // undraw last
 		      if ( globals.blocdoc )  
			{
			  if ( control_creator() != ct_last ) // make a control
			    {
			      control_list *cxl = globals.blocdoc->get_controls();
			      if ( cxl )
				{
				  control* cx = NULL;
				  if (control_creator() != ct_custom ) // do stock controls
				    { 
				      cx = new control();
				      cx->set_type ( control_creator () );
				      cx->set_geo ( an_x,an_y, la_x-an_x, la_y-an_y  );
				    }
				  else if (custom_creator() != -1 ) // fish out a custom in the palletedoc
				    {
				      if ( globals.palettedoc)
					{
					  control_list *cxp = globals.palettedoc->get_controls();
					  if (cxl)
					    {
					      const control *cloneme = cxp->get_control (custom_creator());
					      if (cloneme)
						{
						   cx = new control( *cloneme );
						   cx->set_geo ( an_x, an_y, -1, -1);
						}
 					    } 
					}
				    }

				  char namebuff[132];
				  sprintf ( namebuff, "Control%d", widget_create_counter++ );
				  cx->set_name( namebuff );
				  cx->manifest_control ( widget, (XtPointer)globals.blocdoc, block_document::widget_callback );
				  
 				  cxl->add_control(cx);	
				  globals.active_control = cx;

				  globals.blocdoc->refresh_controls();
				  if (globals.cedit)  // update sheet...
				    globals.cedit->set_instrument ();
				  // solict name info with controlStringBox
				  if (!XtIsRealized(controlStringBox ))
				    XtUnmanageChild(XmSelectionBoxGetChild( controlStringBox, XmDIALOG_HELP_BUTTON));
				  XtManageChild (controlStringBox);
				}
			    }
			  else if ( graphic_creator() != dc_elem_last )
			    {
			      if ( component_creator() != -1 )
				{
				  if ( globals.palettedoc )
				    {
				      const dc_picture *cpx = NULL;  
				      dc_picture *px = NULL;  
				      picture_list *pxp = globals.palettedoc->get_pictures();
				      picture_list *pxl = globals.blocdoc->get_pictures();
				      if (pxl && pxp)
					{
					  cpx = pxp->get_picture ( component_creator());
					  if (cpx)
					    {
					      px = new dc_picture (*cpx); 
					      px->set_offsets ( an_x, an_y );
					      pxl->add_picture(px);
					      px->render ( globals.blocdoc->get_canvas() );  
					      if (globals.pedit)  // update sheet...
						globals.pedit->set_instrument ();
					    }	
 					}
				    }
				}
			      else // stock graphics
				{
				  int nn = 0, maxp = 0;
				  picture_list *pxl = globals.blocdoc->get_pictures();
				  dc_picture* px = NULL;
				  if ( pxl )
				    {
				      dc_elem *ex = NULL;
				      px = pxl->get_picture(0); // the diagram "picture"
				      if ( px )
					{
					  if (graphic_creator() == dc_elem_circle)
					    {
					      ex = new dc_elem;
					      ex->set_color ( color_creator());
					      ex->set_attr ( globals.set_linewidth, 
							     XmToggleButtonGetState(fillButton), linestyle_creator() );
					      ex->make_circle ( an_x, an_y, la_x-an_x, la_y-an_y );
					      px->append_elem( ex ); //px->add_elem( ex ); 
					    }
					  else if (graphic_creator() == dc_elem_rect )
					    {
					      ex = new dc_elem;
					      ex->set_color ( color_creator());
					      ex->set_attr ( globals.set_linewidth,  
							     XmToggleButtonGetState(fillButton), linestyle_creator() );
					      ex-> make_rect ( an_x, an_y, la_x-an_x, la_y-an_y );
					      px->append_elem( ex ); //px->add_elem( ex );
					    }
					  else if (graphic_creator() == dc_elem_text )
					    {
					      ex = new dc_elem;
					      ex->make_text ( an_x, la_y, "Graphic text" );
					      ex->set_font ( color_creator(), family_creator(), globals.set_points );
					      globals.active_elem = ex;
					      px->append_elem( ex ); //px->add_elem( ex );
					    }
					  else if (graphic_creator() == dc_elem_dot )
					    {
					      ex = new dc_elem;
					      ex->make_dot ( an_x, an_y );
					      globals.active_elem = ex;
					      px->append_elem( ex ); //px->add_elem( ex );
					    }
					  
					  if (globals.gedit)  // update sheet...
					    globals.gedit->set_instrument ();
					  
					  px->render ( globals.blocdoc->get_canvas() );  
					  
					  if (graphic_creator() == dc_elem_text)
					    {
					      // solict name info with controlStringBox
					      if (!XtIsRealized(fontStringBox ))
						XtUnmanageChild(XmSelectionBoxGetChild( fontStringBox, XmDIALOG_HELP_BUTTON));
					      XtManageChild (fontStringBox);
					    }
					}
				    }
				}
			    }
			}
		      an_x = 0;
		      an_y= 0; 
		      la_x= 0;
		      la_y= 0; // reset all values
		      dragon = DRAG_DISARMED; 
		    }
		}
	    }
	}
      break;
	
    case MotionNotify:   // move it    
      if ( ( event->xmotion.state & Button2Mask ) && globals.editmode == 0 )
	move_proxy ( widget, event->xmotion.x, event->xmotion.y, False );

      if (( event->xmotion.state & Button1Mask ) && globals.editmode == 1 ) // 0=work, 1=edit
	{ // shift and control == line mode
// 	  if ( (event->xmotion.state & ShiftMask ) || (event->xmotion.state & ControlMask) )
// 	    {
//  	    }
// 	  else // normal m1 operations - box mode
	    {
	      if ( graphic_creator() == dc_elem_line )
		{
		  vis_line ( widget, anchorX_local, anchorY_local, lastX, lastY ); // erase old
		  lastX = (globals.lock_h == 0) ? snp(event->xmotion.x) : anchorX_local;  // save new coords as old coords
		  lastY = (globals.lock_v == 0) ? snp(event->xmotion.y) : anchorY_local;
 		  vis_line ( widget, anchorX_local, anchorY_local, lastX, lastY ); // draw new
		}
	      else
		{
		  if ( dragon == DRAG_ARMED ) // check to see if we move more than tolerence
		    {
		      if ( abs ( an_x - event->xmotion.x ) > DRAG_TOL || abs ( an_y - event->xmotion.y ) > DRAG_TOL )
			{
			  dragon = DRAG_INPROGRESS; // we triggered it!
			  draw_funky_box (widget, an_x, an_y, la_x, la_y );
			  draw_funky_box (widget, an_x, an_y, snp(event->xmotion.x), snp(event->xmotion.y) );
			  la_x = snp(event->xmotion.x);
			  la_y = snp(event->xmotion.y);
			}
		    }
		  else if (dragon == DRAG_INPROGRESS )  // were in a drag situation, update it
		    {
		      if ( la_x != event->xmotion.x || la_y != event->xmotion.y ) // do it on deltas.
			{
			  draw_funky_box (widget, an_x, an_y, la_x, la_y );
			  draw_funky_box (widget, an_x, an_y, snp(event->xmotion.x), snp(event->xmotion.y) );
			  la_x = snp(event->xmotion.x);
			  la_y = snp(event->xmotion.y);
			}
		    }
		}
	    }
	}
      break;

    default :
      break;
    }
}

void evm_gdt_expose ( Widget mygdt, XtPointer, XtPointer )
{
  draw_grid ( mygdt, globals.show_grid );
  if ( globals.blocdoc )
    {
      int nn = 0, maxp = 0;
      picture_list *pxl = globals.blocdoc->get_pictures();
      if ( pxl )
	pxl->render ( globals.blocdoc->get_canvas() );  
      
    }
}


void draw_grid ( Widget widget, int doit )
{
  if ( doit && widget )
    {
      Display *dpy = XtDisplay ( widget );
      Drawable window = XtWindow ( widget );
      XGCValues gcv;
      Pixel wfg = 1, wts = 1;
      GC gcx;
      
      XtVaGetValues(widget, XmNforeground, &wfg, XmNtopShadowColor, &wts, NULL);  
      gcv.foreground = wfg;
      gcx = XCreateGC(dpy, RootWindowOfScreen(XtScreen(widget)), GCForeground, &gcv);
      XSetForeground(dpy, gcx, wfg ); 
      
      int xx=0, yy=0;
      for ( xx=0; xx<XLIMIT; xx+=globals.grid_size)
	for ( yy=0; yy<YLIMIT; yy+= globals.grid_size)
	  XDrawPoint (dpy,window,gcx,xx,yy );

      XFreeGC (dpy, gcx ); // clean up gc  
    }
}
