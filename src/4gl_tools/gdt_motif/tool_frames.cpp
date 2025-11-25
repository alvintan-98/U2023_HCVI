////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2006 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#define DIAGRAMM 1

// started 2-9-95 VG

#define HEADER_ROW 1
#define VIEW_HEADER_ROW -1
#define FROZEN_MESSAGE "The Gdt is read only, press Start to continue operation." //123169

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _XtintrinsicP_h
#include <X11/IntrinsicP.h>
#endif
#ifndef _tool_frames_hxx_
#endif
#ifndef GHOST_EXEC_HXX
#include <GhostExec.hxx>
#endif
#ifndef DEVICE_HXX
#include <Device.hxx>
#endif
#ifndef _TOOLBARS_HXX_
#endif
#ifndef EVM_TAB_MANAGER_HXX
#endif
#include <unistd.h>  // for sleep()

// 117084 2007-11-20 MEM for the 2D sheet control
#ifndef _SHEET_FRAMES_HXX_
#include <sheet_frames.hxx>
#include "include/SciPlot.h"
#endif
#ifndef EVX_TYPES_HXX
#endif

#include <string>
#include <algorithm>

Widget spreadsheet = NULL, hscrollBar = NULL, vscrollBar = NULL,
  scrolledWindow = NULL, gdtbase = NULL, setupForm = NULL, formulaText = NULL;

// 114828 2007-09-06 MEM flag that tells us to automatically switch to the diagram
Boolean autoGoToDiagram = False;

// 125609 do unison session type changes
extern EVX_SESSION_TYPE SessionType;

// strings for enum display and conversions
const char *gstyle_values[] = {  "Solid", "Dotted","Transparent" };
const char *family_values[] = { "Default", "Decorative", "Roman", "Script", "Swiss", "Modern", "Teletype" };
const char *xfont_values[] = { "helvetica", "gothic", "new century schoolbook", "lucida", "helvetica", "courier", "times" };
const char *dia_values[] = { "Instrument", "Pinmap", "History", "Revision" };
const char *con_values[] = { "Type","Id","Name","X", "Y", "Width", "Height", "ToolTip", "CWidth", "Strings" };
const char *pic_values[] = { "Name", "XOffest", "YOffset" };
const char *elm_values[] = { "Type", "Visible", "Color", "Style", "Width", "Fill", "Family", "Points", "String",
			     "X", "Y", "XX", "YY", "Tag", "XOffest", "YOffset" };
const char *ucolor_values[] = { "Default", "Color1", "Color2", "Color3", "Color4", "Color5" };
const char *fgshade_values[] = { "Default", "Uniform", "Stored" };
const char *bgshade_values[] = { "Default", "Color1", "Color2", "Color3", "Color4", "Color5",
				 "ReadOnly", "Uniform", "Apply", "Error", "Stored" };
const char *ctype_values[] = { "PushButton", "CheckButton", "Choice", "ComboBox", "List",
			       "SpinBox", "SpinText", "Text", "Custom", "Label", "Led", "Plot", "Table" };
const char *etype_values[] = { "Point", "Line", "Circle", "Box", "Text", "Dot" };


void SetSensitive(Widget w, int bSet);
void UpdateStatus ( const char* string );  //86643 5/12/2004 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
int load_sheet_xml ( const char *, block_document * );
void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer pEvent);
void do_decoupled_load_instrument(); // 8-30-06 VG
void do_decoupled_apply();
void evm_gdt_events ( Widget widget, XtPointer clientdata, XEvent *event ); // in callbacks.cxx
void manage_findpingroup( const char *, int context );
void tb_showinstr( Widget, XtPointer, XtPointer ); // 111559

void edit_cut_cb( Widget, XtPointer, XtPointer);
void edit_copy_cb( Widget, XtPointer, XtPointer);
void edit_paste_cb( Widget, XtPointer, XtPointer);

//  #####  ######  #######
// #     # #     #    #
// #       #     #    #
// #  #### #     #    #
// #     # #     #    #
// #     # #     #    #
//  #####  ######     #   gdt panel source code in hardwareTool 1/31/06 VG

Pixel evm_color_bg = 0;  // native background color
Pixel evm_color_fg = 0;  // native foreground color
Pixel evm_color1 = 0;
Pixel evm_color2 = 0;
Pixel evm_color3 = 0;
Pixel evm_color4 = 0;
Pixel evm_color5 = 0;
Pixel evm_color_ro = 0;  // read only gray
Pixel evm_color_uni = 0; // un-uniform color
Pixel evm_color_app = 0; // un-applied color
Pixel evm_color_err = 0; // input error color
Pixel evm_color_sts = 0; // is in stored state
Pixel evm_color_select = 0;
Pixel evm_color_dsel = 0; // deselected site color
Pixel evm_color_unlod = 0; // unloaded site color
Pixel evm_color_alien = 0; // alien instrument color
Pixel evm_color_active = 0; // active color

Boolean IsInstrument(EVD_GDT_TYPE gtype)
{
  if ( gtype == GDT_TESTER
       ||  gtype == GDT_SBA
       ||  gtype == EVD_GDT_EXAMPLE
       ||  gtype == EVD_GDT_EXAMPLE1
       ) return true;
  return false;
}


x11font::x11font( Display *dpx )
  : font_family(0),
    font_points(8),
    actual_font(NULL),
    cached_dp ( dpx )
{
}

x11font::~x11font()
{
  if ( cached_dp == NULL ) return;
  if ( actual_font != NULL ) XFreeFont ( cached_dp, actual_font );
  actual_font = NULL;
  cached_dp = NULL;
}

void x11font::alloc_font ( int fam, int pt )
{
  char ffam[80];
  char fst[20];
  char string[1024];

  font_family = fam;
  font_points = pt;

  if ( fam >= FONTFAMILY_DECORATIVE && fam < FONTFAMILY_TELETYPE+1 )
    sprintf ( ffam, "%s", xfont_values[fam] );
  else // fall back
    sprintf ( ffam, "%s", "helvetica" );

  // sprintf ( fst, "%s", "*" );
  sprintf ( fst, "%s", "r" );

  sprintf ( string, "-*-%s-*-%s-*-*-%d-*-*-*-*-*-*-*", ffam, fst, pt );

  TR_DEBUG3( OPERATOR_TOOL, BIT_5,0,"x11font::alloc_font(%d,%d) = %s",
	     fam, pt, EV_NS(string)  );

  if (cached_dp)
    actual_font = XLoadQueryFont ( cached_dp, string );
}

int x11font::am_i ( int fam, int pnt  )
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_5,0,"x11font::am_i(%d,%d)",
	     fam, pnt );
  if ( font_family == fam && font_points == pnt && actual_font ) return 1;
  return 0;
}

XFontStruct* x11font::get_font()
{
  return actual_font;
}

x11font_list::x11font_list() : pointer_base ()
{
}

x11font_list::~x11font_list ()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

x11font *x11font_list::alloc_node (Display *dpx)
{
  return new x11font (dpx);
}

void x11font_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      x11font* temp = (x11font *)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

x11font *x11font_list::get_font ( int fa, int pt )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_6,0," x11font_list::get_font ( %d,%d) %d avaliable",
	     fa, pt, void_ptr_length );
  int nn = 0;
  x11font *myfont = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      myfont = (x11font *)void_ptr[nn];
      if (myfont)
	if ( myfont->am_i( fa, pt ) == 1 )
	  return myfont;
    }
  return NULL;
}

XFontStruct* x11font_list::obtain_fontstruct (Display *dpx, int fa, int pt )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_6,0," x11font_list::obtain_fontstruct (0x%X,%d,%d)",
	     dpx, fa, pt);

  x11font *myfont = get_font ( fa, pt );
  if ( myfont )
    return myfont->get_font();
  else
    {
      myfont = alloc_node ( dpx );
      if ( myfont )
	{
	  myfont->alloc_font ( fa, pt );
	  insert_index ( get_last(), (void*) myfont );
	  calculate_internals();
	  return myfont->get_font();
	}
    }
  return NULL;
}


// our super drawing framework to create block
// diagrams 6-25-05 VG



// #####    ####           ######  #       ######  #    #
// #    #  #    #          #       #       #       ##  ##
// #    #  #               #####   #       #####   # ## #
// #    #  #               #       #       #       #    #
// #    #  #    #          #       #       #       #    #
// #####    ####  #######  ######  ######  ######  #    #


dc_elem::dc_elem() :
  color(0),
  style(SHAPE_SOLID),
  width(0),
  fill(0),
  family(FONTFAMILY_DEFAULT),
  points(12),
  string(NULL),
  elem(dc_elem_point),
  x1(0),
  y1(0),
  x2(0),
  y2(0),
  offx(0),
  offy(0),
  visible (0),
  tag (NULL)
{
}

dc_elem::dc_elem( char_list *clist ) :
  color(0),
  style(SHAPE_SOLID),
  width(0),
  fill(0),
  family(FONTFAMILY_DEFAULT),
  points(12),
  string(NULL),
  elem( dc_elem_point ),
  x1(0),
  y1(0),
  x2(0),
  y2(0),
  offx(0),
  offy(0),
  visible(0),
  tag(NULL)
{
  if (clist->get_entry (ELM_TYPE))
    elem = str_to_type ( clist->get_entry (ELM_TYPE));
  if (clist->get_entry (ELM_VISIBLE))
    visible = atoi ( clist->get_entry (ELM_VISIBLE) );
  if (clist->get_entry (ELM_COLOR))
    color = atoi ( clist->get_entry (ELM_COLOR) );
  if (clist->get_entry (ELM_STYLE))
   style = str_to_style ( clist->get_entry (ELM_STYLE));
  if (clist->get_entry (ELM_WIDTH))
    width = atoi ( clist->get_entry (ELM_WIDTH));
  if (clist->get_entry (ELM_FILL))
    fill= atoi (clist->get_entry (ELM_FILL));
  if (clist->get_entry (ELM_FAMILY))
    family = str_to_family( clist->get_entry (ELM_FAMILY));
  if (clist->get_entry (ELM_POINTS))
    points = atoi (clist->get_entry (ELM_POINTS));
  if (clist->get_entry (ELM_STRING) && strlen (clist->get_entry (ELM_STRING)) > 0 )
    set_string ( clist->get_entry (ELM_STRING) );
  if (clist->get_entry (ELM_X1))
    x1= atoi (clist->get_entry (ELM_X1));
  if (clist->get_entry (ELM_Y1))
    y1= atoi (clist->get_entry (ELM_Y1));
  if (clist->get_entry (ELM_X2))
    x2= atoi (clist->get_entry (ELM_X2));
  if (clist->get_entry (ELM_Y2))
    y2= atoi (clist->get_entry (ELM_Y2));
  if (clist->get_entry (ELM_OFFX))
    offx= atoi (clist->get_entry (ELM_OFFX));
  if (clist->get_entry (ELM_OFFY))
    offy= atoi (clist->get_entry (ELM_OFFY));
  if (clist->get_entry (ELM_TAG) && strlen (clist->get_entry (ELM_TAG)) > 0 )
    set_tag ( clist->get_entry (ELM_TAG) );
}



dc_elem::~dc_elem()
{
  if (string)
    delete [] string;
  string = NULL;
  if (tag)
    delete [] tag;
  tag = NULL;
}

void dc_elem::set_string ( const char *str )
{
  if (string)
    {
      delete [] string;
      string = NULL;
    }
  if ( str )
    {
      string = new char [strlen(str) +1 ];
      strcpy ( string, str );
    }
}

void dc_elem::set_tag ( const char *str )
{
  if (tag)
    {
      delete [] tag;
      tag = NULL;
    }
  if ( str )
    {
      tag = new char [strlen(str) +1 ];
      strcpy ( tag, str );
    }
}

void dc_elem::set_visible ( int value) { visible = value; }

const char *dc_elem::get_group_tag()
{
  return tag;
}


dc_elem::dc_elem( const dc_elem &fred ) // copy constructor
{
  visible = fred.visible;
  color = fred.color;
  style = fred.style;
  fill= fred.fill;
  width= fred.width;
  family= fred.family;
  points= fred.points;
  elem= fred.elem;
  x1= fred.x1;
  y1= fred.y1;
  x2= fred.x2;
  y2= fred.y2;
  offx= fred.offx;
  offy= fred.offy;
  set_string ( fred.string );
  set_tag ( fred.tag );
}

void dc_elem::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0;

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<dc_elem>\n" );

      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<type>%s</type>\n", type_to_str(elem) );

      if ( visible != 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<visible>%d</visible>\n", visible );
	}
      if ( string && strlen (string) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<string>%s</string>\n", string );
	}
      if (width != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<width>%d</width>\n", width );
	}
      if (style != 0 && style_to_str(style) != NULL )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<style>%s</style>\n", style_to_str(style) );
	}
      if (color != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<color>%d</color>\n", color );
	}
      if (fill != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<fill>%d</fill>\n", fill );
	}
      if (family != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<family>%d</family>\n", family );
	}
      if (points != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<points>%d</points>\n", points );
	}
//       if (offx != 0)
// 	{
// 	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
// 	  fprintf ( fp, "<offx>%d</offx>\n", offx );
// 	}
//       if (offy != 0)
// 	{
// 	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
// 	  fprintf ( fp, "<offy>%d</offy>\n", offy );
// 	}

      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<x1>%d</x1> <y1>%d</y1> <x2>%d</x2> <y2>%d</y2>\n",
	        x1, y1, x2, y2 );

      if ( tag && strlen (tag) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<tag>%s</tag>\n", tag );
	}

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</dc_elem>\n" );
    }
}

void dc_elem::set_offsets ( int xx, int yy )
{
   offx = xx;
   offy = yy;
}

void dc_elem::set_color ( int idx )
{
  if ( idx >= USR_COLORD && idx < USR_COLOR5+1 )
    color = idx;
}


// may need a better pen/brush management system.
void dc_elem::render ( Widget widget, x11font_list *fl )
{
  if ( visible < 1 ) // is it allowed to display
    {
      Display *dpy = XtDisplay ( widget );
      Drawable window = XtWindow ( widget );
      XGCValues gcv;
      Pixel wfg = 1, wts = 1;
      GC gcx;

      XtVaGetValues(widget, XmNforeground, &wfg, XmNtopShadowColor, &wts, NULL);
      gcv.foreground = wfg;
      gcx = XCreateGC(dpy, RootWindowOfScreen(XtScreen(widget)), GCForeground, &gcv);

      switch ( color )
	{
	case USR_COLOR1: XSetForeground(dpy, gcx, evm_color1 ); break;
	case USR_COLOR2: XSetForeground(dpy, gcx, evm_color2 ); break;
	case USR_COLOR3: XSetForeground(dpy, gcx, evm_color3 ); break;
	case USR_COLOR4: XSetForeground(dpy, gcx, evm_color4 ); break;
	case USR_COLOR5: XSetForeground(dpy, gcx, evm_color5 ); break;
	default :
	  XSetForeground(dpy, gcx, wfg);
	  break;
	}
      XSetLineAttributes( dpy,gcx, width, style==SHAPE_DOT?LineOnOffDash:LineSolid, CapButt, JoinMiter);

      switch (elem)
	{
	case dc_elem_point:
	  {
	    XDrawPoint (dpy,window,gcx,  x1+offx,y1+offy );
	  }
	  break;
	case dc_elem_dot:
	  {
	    XSetLineAttributes( dpy,gcx, 0, LineSolid, CapButt, JoinMiter); // fix attrs
	    XFillArc(dpy,window,gcx, (x1-3)+offx, (y1-3)+offy, 6, 6, 0, 360*64  );
	    XDrawArc(dpy,window,gcx, (x1-3)+offx,(y1-3)+offy, 6, 6, 0, 360*64  );
 	  }
	  break;
	case dc_elem_line:
	  {
	    XDrawLine(dpy,window,gcx,   x1+offx,y1+offy, x2+offx, y2+offy );
	  }
	  break;
	case dc_elem_circle:
	  {
	    if ( fill > 0 )
	      {
		XFillArc(dpy,window,gcx, x1+offx,y1+offy, x2, y2, 0, 360*64  );
		XSetLineAttributes( dpy,gcx, 0, LineSolid, CapButt, JoinMiter);
		XDrawArc(dpy,window,gcx, x1+offx,y1+offy, x2, y2, 0, 360*64  );
	      }
	    else
	      XDrawArc(dpy,window,gcx, x1+offx,y1+offy, x2, y2, 0, 360*64  );
	  }
	  break;
	case dc_elem_rect:
	  {
	    if ( fill > 0 )
	      {
		XFillRectangle(dpy,window,gcx,  x1+offx,y1+offy, x2, y2 );
		XSetLineAttributes( dpy,gcx, 0, LineSolid, CapButt, JoinMiter);
		XDrawRectangle(dpy,window,gcx,  x1+offx,y1+offy, x2, y2 );
	      }
	    else
	      XDrawRectangle(dpy,window,gcx,  x1+offx,y1+offy, x2, y2 );
	  }
	  break;
	case dc_elem_text:
	  {
	    if ( string )
	      {
		if ( family==0 && points==0  ) // install default font
		  {
		    XFontStruct *targetFont = fl->obtain_fontstruct (dpy, FONTFAMILY_DEFAULT, 12 );
		    if (targetFont)
		      XSetFont ( dpy,gcx, targetFont->fid );
		  }

		if ( !(family==0 && points==0) && fl )
		  {
		    XFontStruct *targetFont = fl->obtain_fontstruct (dpy,family,points);
		    if (targetFont)
		      XSetFont ( dpy,gcx, targetFont->fid );
		  }
		XDrawString(dpy,window,gcx,  x1+offx,y1+offy, string, strlen(string) );
	      }
	  }
	  break;
	case dc_elem_last: break;
	}
      XFreeGC (dpy, gcx ); // clean up gc
    }
}

const char* dc_elem::type_to_str ( dc_elem_type tn )  // enum type conversion
{
  if ( tn >= dc_elem_point && tn < dc_elem_last )
    return etype_values[(int)tn];
  return NULL;
}

dc_elem_type dc_elem::str_to_type ( const char *strn )
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = (int)dc_elem_point; nn < (int)dc_elem_last; nn++ )
	if ( strcasecmp ( strn, etype_values[nn]) == 0 ) return (dc_elem_type)nn;
    }
  return dc_elem_last;
}

const char* dc_elem::style_to_str ( int gn )  // graphics style conversions
{
  if ( gn >= SHAPE_SOLID && gn < SHAPE_TRANSPARENT+1 )
    return gstyle_values[gn];
  return NULL;
}

int dc_elem::str_to_style ( const char *strn )
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = SHAPE_SOLID; nn < SHAPE_TRANSPARENT+1; nn++ )
	if ( strcasecmp ( strn, gstyle_values[nn]) == 0 ) return nn;
    }
  return -1;
}


int dc_elem::str_to_family ( const char *strn )
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = FONTFAMILY_DEFAULT; nn < FONTFAMILY_TELETYPE+1; nn++ )
	if ( strcasecmp ( strn, family_values[nn]) == 0 ) return nn;
    }
  return FONTFAMILY_DEFAULT;
}


void elem_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      dc_elem* temp = (dc_elem*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

elem_list::elem_list(): pointer_base ()
{
  last_add = 0;
  set_grow_size ( 5 ); // sets grow_by sizing
}

elem_list::~elem_list()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  last_add = 0;
}

dc_elem* elem_list::get_elem ( int nn )
{
  if  ( nn >= 0 && nn<void_ptr_length )
    {
      return ((dc_elem *)void_ptr[nn] );
    }
  return ( (dc_elem *)NULL );
}


void elem_list::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0, ii=0;
      dc_elem *ex = NULL;

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<elements>\n" );

      for ( ii=0; ii<void_ptr_length; ii++ )
	{
	  ex = get_elem(ii);
	  if ( ex )
	    {
	      ex->output_xml ( fp, ilevel+1 );
	    }
	}

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</elements>\n" );
    }
}

void elem_list::change_group_color ( const char *tag, int color_index )
{
  if ( tag == NULL) return;

  int nn=0;
  dc_elem *ex = NULL;
  const char *elmtag = NULL;

  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      ex = get_elem(nn);
      if ( ex )
	{
	 elmtag = ex->get_group_tag();
	 if ( elmtag && tag )
	   {
	     if ( strcmp ( elmtag, tag ) ==  0 )
	       ex->set_color ( color_index );
	   }
	}
    }
}

void elem_list::change_group_visible ( const char *tag, int vis )
{
  if ( tag == NULL) return;

  int nn=0;
  dc_elem *ex = NULL;
  const char *elmtag = NULL;

  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      ex = get_elem(nn);
      if ( ex )
	{
	 elmtag = ex->get_group_tag();
	 if ( elmtag && tag )
	   {
	     if ( strcmp ( elmtag, tag ) ==  0 )
	       ex->set_visible ( vis );
	   }
	}
    }
}

dc_picture::dc_picture( const char *pname ) :
                        offsetx(0),
                        offsety(0),
                        name ( NULL ),
                        igraphics(NULL),
			drawit(1),
			fonts (NULL)
{
    igraphics = new elem_list;
    fonts = new x11font_list;
    if ( pname)
      {
	name = new char [strlen(pname) +1 ];
	strcpy ( name, pname );
      }
}

dc_picture::dc_picture( char_list *clist ) :
  name(NULL),
  offsetx(0),
  offsety(0),
  igraphics(NULL),
  drawit(1),
  fonts (NULL)
{
  igraphics = new elem_list;
  fonts = new x11font_list;
  if (clist->get_entry(PIC_NAME))
    set_name ( clist->get_entry(PIC_NAME) );
  if (clist->get_entry(PIC_OFFX))
    offsetx = atoi (clist->get_entry(PIC_OFFX));
  if (clist->get_entry(PIC_OFFY))
    offsety = atoi (clist->get_entry(PIC_OFFY));
}

void dc_picture::set_data( char_list *clist )
{
  if (clist->get_entry(PIC_NAME))
    set_name ( clist->get_entry(PIC_NAME) );
  if (clist->get_entry(PIC_OFFX))
    offsetx = atoi (clist->get_entry(PIC_OFFX));
  if (clist->get_entry(PIC_OFFY))
    offsety = atoi (clist->get_entry(PIC_OFFY));
}

dc_picture::~dc_picture()
{
  delete igraphics; igraphics = NULL;
  delete fonts; fonts = NULL;
  delete [] name; name = NULL;
}

const char *dc_picture::get_name()
{
   return name;
}

void dc_picture::set_name( const char *namex )
{
  delete [] name;
  if ( namex )
    {
      name = new char [strlen(namex ) +1 ];
      strcpy ( name, namex );
    }
}

int dc_picture::get_num()
{
  if (igraphics)
    return igraphics->get_last()+1;
  return 0;
}

void dc_picture::add_elem( dc_elem *elemx )
{
  if (igraphics)
    igraphics->insert_index( igraphics->get_last(), (void*)elemx );
}

void dc_picture::change_group_color ( const char *tag, int color_index )
{
  if (igraphics)
    igraphics->change_group_color ( tag, color_index );
}

void dc_picture::change_group_visible ( const char *tag, int vis )
{
  if (igraphics)
    igraphics->change_group_visible ( tag, vis );
}

void dc_picture::render ( Widget widx )
{
  if (drawit == 0 ) return;

  int nn = 0;
  dc_elem *elemx = NULL;
  if (igraphics)
  for (nn = 0; nn<get_num()+1; nn++)
    {
      elemx = igraphics->get_elem(nn);
      if ( elemx )
	{
	  elemx->set_offsets (offsetx, offsety );
	  elemx->render( widx, fonts );
	}
    }
}


void dc_picture::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0;

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<dc_picture>\n" );

      if ( get_name() )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<name>%s</name>\n", get_name() );
	}

      if (offsetx != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<offx>%d</offx>\n", offsetx );
	}

      if (offsety != 0)
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<offy>%d</offy>\n", offsety );
	}

      igraphics->output_xml ( fp, ilevel+1 );

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</dc_picture>\n" );
    }

}


void picture_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      dc_picture* temp = (dc_picture*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

picture_list::picture_list(): pointer_base ()
{
  last_add = 0;
  set_grow_size ( 5 ); // sets grow_by sizing
}

picture_list::~picture_list()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  last_add = 0;
}

void picture_list::Zap()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
  last_add = 0;
}

dc_picture* picture_list::get_picture ( int nn )
{
   if ( nn >= 0 && nn < void_ptr_length )
    {
      return ((dc_picture *)void_ptr[nn] );
    }
  return ( (dc_picture *)NULL );
}


int picture_list::add_picture( dc_picture* px )
{
  set_index ( last_add, (void*)px );
  calculate_internals();
  last_add++;
  return last_add;
}


void picture_list::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0, ii=0;
      dc_picture* px = NULL;

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<pictures>\n" );

      for ( ii=0; ii<void_ptr_length; ii++ )
	{
	  px = get_picture(ii);
	  if ( px )
	    {
	      px->output_xml ( fp, ilevel+1 );
	    }
	}

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</pictures>\n" );
    }
}


// wrapper around wxWidget controls for xml loading
control::control() :
                   controlx (NULL),
                   itype(ct_last),
                   iid(-1),
                   ix1(0),
                   iy1(0),
                   ix2(0),
                   iy2(0),
                   iname(NULL),
		   ivalue(NULL),
		   custom_content(NULL),
		   custom_state(0),
		   shade_fg(0),
		   shade_bg(0),
		   itip(NULL),
		   cwidth(0),
		   simstr(NULL)
                  {
                  }

control::control(char_list *clist ) :
  controlx (NULL),
  itype(ct_last),
  iid(-1),
  ix1(0),
  iy1(0),
  ix2(0),
  iy2(0),
  iname(NULL),
  ivalue(NULL),
  custom_content(NULL),
  custom_state(0),
  shade_fg(0),
  shade_bg(0),
  itip(NULL),
  cwidth(0),
  simstr(NULL)
{
  if (clist->get_entry (CON_NAME))
    set_name ( clist->get_entry (CON_NAME) );
  if (clist->get_entry (CON_X1))
    ix1= atoi (clist->get_entry (CON_X1));
  if (clist->get_entry (CON_Y1))
    iy1= atoi (clist->get_entry (CON_Y1));
  if (clist->get_entry (CON_X2))
    ix2= atoi (clist->get_entry (CON_X2));
  if (clist->get_entry (CON_Y2))
    iy2= atoi (clist->get_entry (CON_Y2));
  if (clist->get_entry (CON_ID))
    iid= atoi (clist->get_entry (CON_ID));
  if (clist->get_entry (CON_TYPE))
    itype = control::str_to_type (clist->get_entry (CON_TYPE));
  if (clist->get_entry (CON_CWIDTH))
    cwidth= atoi (clist->get_entry (CON_CWIDTH));
  if (clist->get_entry (CON_TOOLTIP))
    set_tooltip ( clist->get_entry (CON_TOOLTIP) );
  if (clist->get_entry (CON_STRINGS))
    set_simstr ( clist->get_entry (CON_STRINGS) );
}

void control::set_data(char_list *clist )
{
  if (clist->get_entry (CON_NAME))
    set_name ( clist->get_entry (CON_NAME) );
  if (clist->get_entry (CON_X1))
    ix1= atoi (clist->get_entry (CON_X1));
  if (clist->get_entry (CON_Y1))
    iy1= atoi (clist->get_entry (CON_Y1));
  if (clist->get_entry (CON_X2))
    ix2= atoi (clist->get_entry (CON_X2));
  if (clist->get_entry (CON_Y2))
    iy2= atoi (clist->get_entry (CON_Y2));
  if (clist->get_entry (CON_ID))
    iid= atoi (clist->get_entry (CON_ID));
  if (clist->get_entry (CON_TYPE))
    itype = control::str_to_type (clist->get_entry (CON_TYPE));
  if (clist->get_entry (CON_CWIDTH))
    cwidth= atoi (clist->get_entry (CON_CWIDTH));
  if (clist->get_entry (CON_TOOLTIP))
    set_tooltip ( clist->get_entry (CON_TOOLTIP) );
  if (clist->get_entry (CON_STRINGS))
    set_simstr ( clist->get_entry (CON_STRINGS) );
}

control::~control()
{
  if (iname) delete [] iname; iname = NULL;
  if (ivalue) delete [] ivalue; ivalue = NULL;
  if (itip) delete [] itip; itip = NULL;
  if (simstr) delete [] simstr; simstr = NULL;
  if ( controlx )
    {
     //in an effort to stop random crashes...
      // lets make it insensitive too!  123560
      XtSetSensitive( controlx,  false);
      // try to fix the phase 2 destroy crash... 123560
      XtUnmanageChild(controlx); //this helps!

      if (itype == ct_pushbutton || itype == ct_text || itype == ct_custom )
	XtRemoveAllCallbacks(controlx, XmNactivateCallback );
      if (itype == ct_checkbutton || itype == ct_spinbox || itype == ct_spintext )
	XtRemoveAllCallbacks(controlx, XmNvalueChangedCallback );
      if (itype == ct_combo || itype == ct_choice  )
	XtRemoveAllCallbacks(controlx, XmNselectionCallback );
      if ( itype == ct_list )
	XtRemoveAllCallbacks(controlx, XmNbrowseSelectionCallback );
      if (itype == ct_custom || itype == ct_led )
	XtRemoveAllCallbacks(controlx, XmNexposeCallback ); // blank the callbacks
      if (itype == ct_table )
      {
          // 2007-12-06 117084  MEM
         // currently, there are no externally added callbacks everything is handled internally to the ss widget
      }
      XtDestroyWidget (controlx);
      controlx = NULL; // just deref, let 2 phase motif/xt destroy work
    }

  if (custom_content)
    {
      delete custom_content;
      custom_content = NULL;
    }

 }

void control::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0;

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<control>\n" );

      if (get_name())
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<name>%s</name>\n", get_name() );
	}

      if (get_id() > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<id>%d</id>\n", get_id() );		// 32_to_64_porting
	}

      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<type>%s</type>\n", type_to_str (get_type()) );

      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<x1>%d</x1> <y1>%d</y1> <x2>%d</x2> <y2>%d</y2>\n",
	     get_x1(), get_y1(), get_x2(), get_y2() );

      if ( get_type() == ct_custom )
	{
	  custom_content->output_xml ( fp, ilevel+1 );
	}

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</control>\n" );
    }

}

void control::set_control ( Widget wxc )
{
  controlx = wxc;
}

Widget control::get_control()
{
  return controlx;
}


control_type control::get_type()
{
  return itype;
}

const char *control::get_name()
{
  if ( iname == NULL && controlx)
    return (const char *) XtName (controlx);
  return iname;
}

const char *control::get_tooltip()
{
  return itip;
}

signed int control::get_id()
{
  return iid;
}

void control::set_name(const char *namex)
{
  delete [] iname;
  if ( namex )
    {
      iname  = new char [strlen(namex) +1 ];
      strcpy ( iname, namex );
    }
}

void control::set_tooltip(const char *namex)
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_10, 0," control::set_tooltip %s (%s) old value = %s",
	     EV_NS(get_name()), EV_NS(namex), EV_NS(itip) );
  if (itip)
    delete [] itip;
  if ( namex )
    {
      itip = new char [strlen(namex) +1 ];
      strcpy ( itip, namex );
    }
}

void control::set_simstr(const char *namex)
{
  if (simstr)
    delete [] simstr;
  if ( namex )
    {
      simstr = new char [strlen(namex) +1 ];
      strcpy ( simstr, namex );
    }
}


void control::set_value(const char *valuex, int update, int custom_exception )
{
  TR_DEBUG4( OPERATOR_TOOL, BIT_9,0," control::set_value(%s,%d,%d) old value = %s",
	     EV_NS(valuex), update, custom_exception, EV_NS(ivalue) );

  delete [] ivalue;
  ivalue = NULL;
  if ( valuex )
    {
      ivalue = new char [strlen(valuex) +1 ];
      strcpy ( ivalue, valuex );
    }
   if ( update > 0 )
    {
      if ( controlx )
	{
	  int state = True;
	  switch ( itype )
	    {
	    case ct_pushbutton : break; // cant set its value
	    case ct_label : // can only display values
	      change_motif_label ( controlx, ivalue?ivalue:"" );
	      break;
	    case ct_checkbutton :
	      {
		state = True;
 		if ( ivalue == NULL ) state = False;
		else if ( strcmp ( ivalue, "0" ) == 0 ) state = False;
		else if ( strcmp ( ivalue, "off" ) == 0 ) state = False;
		else if ( strcasecmp ( ivalue, "false" ) == 0 ) state = False;
		XmToggleButtonSetState ( controlx, state, False);
	      }
	      break;
	    case ct_custom :  // is it being driven by a boolean/int/enum?
	      {
		if (custom_exception != -1 )  // need an exception to pass in
		  {                           // the desired state instead of
		    state = custom_exception; // evaluating valuex
		  }
		else
		  {
		    state = 1;
		    if ( ivalue == NULL ) state = 0;
		    else if ( strcmp ( ivalue, "0" ) == 0 ) state = 0;
		    else if ( strcmp ( ivalue, "off" ) == 0 ) state = 0;
		    else if ( strcasecmp ( ivalue, "false" ) == 0 ) state = 0;
		  }
		set_custom_state ( state );
		evm_draw_custom ( controlx, this );
	      }
	    break;
 	    case ct_list :
	      {
		// convert string to selection?
		XmString lista = XmStringCreateLtoR( ivalue ? ivalue : (char *)"", XmSTRING_DEFAULT_CHARSET);
		XmListSelectItem ( controlx, lista, False );
		if ( lista ) XmStringFree (lista);
 	      }
	    break;
	    case ct_choice :
	    case ct_combo :
	      {
		Widget ctext = XtNameToWidget( controlx, "Text");
		if ( ctext )
		  XmTextFieldSetString ( ctext, ivalue ? ivalue : (char *)"" );
	      }
	    break;
 	    case ct_spintext :
	    case ct_spinbox :
	      {
		XmString spina = XmStringCreateLtoR( ivalue ? ivalue : (char *)"", XmSTRING_DEFAULT_CHARSET);
		XmSimpleSpinBoxSetItem( controlx, spina );
		if ( spina ) XmStringFree (spina);
	      }
	    break;
	    case ct_text :
	      XmTextFieldSetString ( controlx, ivalue?ivalue:(char *)"" );
	      break;
	    case ct_led :
	      {
		state = 1;
		if ( ivalue == NULL ) state = 0;
		else if ( strcmp ( ivalue, "0" ) == 0 ) state = 0;
		else if ( strcmp ( ivalue, "off" ) == 0 ) state = 0;
		else if ( strcasecmp ( ivalue, "false" ) == 0 ) state = 0;
		evm_set_led_value ( controlx, state );
		evm_draw_led ( controlx );
	      }
	    break;
          case ct_table: break; // 2007-12-06 117084  MEM
 	    case ct_last : break;
	    }
	}
    }
}

const char* control::get_value()
{
  return (const char*) ivalue;
}


void control::set_geo ( int x1, int y1, int x2, int y2 )
{
  if ( x1 >= 0 )
    ix1 = x1;
  if ( y1 >= 0 )
    iy1 = y1;
  if ( x2 >= 0 )
    ix2 = x2;
  if ( y2 >= 0 )
    iy2 = y2;

  if ( controlx ) // interactive control
    {
      Dimension borderwidth = 0;
      XtVaGetValues ( controlx, XmNborderWidth, &borderwidth, NULL );
      XtConfigureWidget( controlx, ix1,iy1,ix2,iy2, borderwidth );
    }
}

int control::get_x1() { return ix1; }
int control::get_y1() { return iy1; }
int control::get_x2() { return ix2; }
int control::get_y2() { return iy2; }


picture_list *control::get_custom_pictures()  // custom content
{
  if ( custom_content == NULL )
    {
      custom_content = new picture_list;
    }
  return custom_content;
}

int control::get_custom_state()
{
  return custom_state;
}

void control::set_custom_state ( int value )
{
   int num_states = 0;
  picture_list *pixs = get_custom_pictures(); // how many drawings do we have?
  if (pixs) num_states = pixs->get_last();

  TR_DEBUG4( OPERATOR_TOOL, BIT_9,0,
	     "control::set_custom_state (%d) was %d, valid range is %d to %d",
	     value, custom_state, 0, num_states );

  if (value >= 0 && value < num_states+1 )
    custom_state = value;
}

void control::inc_custom_state ()
{
  int num_states = 0;
  picture_list *pixs = get_custom_pictures(); // how many drawings do we have?
  if (pixs)
    num_states = pixs->get_last();

  custom_state++; // increment the custom_state

  if ( custom_state > num_states ) // overflow check
   custom_state = 0; // and reaction

  TR_DEBUG1( OPERATOR_TOOL, BIT_9,0," control::inc_custom_state() state = %d",
	    custom_state );
}

void control::set_shade ( int fg_value, int bg_value )
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_9,0," control::set_shade (%d,%d)",
	     fg_value,bg_value );
  shade_fg = fg_value;
  shade_bg = bg_value;
  if ( controlx ) // if valid apply shading
    {

      switch( shade_fg )  // ie usally the text color ...
	{
  	case 1 : // un-uniform color
  	  XtVaSetValues(controlx, XmNforeground, evm_color_uni, NULL ); break;
  	case 2 : // in stored state color
  	  XtVaSetValues(controlx, XmNforeground, evm_color_sts, NULL ); break;
	default : // default fg color
	  XtVaSetValues(controlx, XmNforeground, evm_color_fg, NULL );
	  break;
	}

      switch( shade_bg ) // usally the background color
	{
	case 1 : // color index 1
	  XtVaSetValues(controlx, XmNbackground, evm_color1, NULL ); break;
	case 2 : // color index 2
	  XtVaSetValues(controlx, XmNbackground, evm_color2, NULL ); break;
	case 3 : // color index 3
	  XtVaSetValues(controlx, XmNbackground, evm_color3, NULL ); break;
	case 4 : // color index 4
	  XtVaSetValues(controlx, XmNbackground, evm_color4, NULL ); break;
	case 5 : // color index 5
	  XtVaSetValues(controlx, XmNbackground, evm_color5, NULL ); break;

	case 6 : // ro
	  XtVaSetValues(controlx, XmNbackground, evm_color_ro, NULL ); break;
	case 7 : // uniform
	  XtVaSetValues(controlx, XmNbackground, evm_color_uni, NULL ); break;
	case 8 : // applied
	  XtVaSetValues(controlx, XmNbackground, evm_color_app, NULL ); break;
	case 9 : // error
	  XtVaSetValues(controlx, XmNbackground, evm_color_err, NULL ); break;
	case 10 : // stored state
	  XtVaSetValues(controlx, XmNbackground, evm_color_sts, NULL ); break;
	default : // set to parent background color
	  XtVaSetValues(controlx, XmNbackground, evm_color_bg, NULL ); break;
	}
    }
}

int control::get_shade( int fbg )
{
  if ( fbg == 0 )
    return shade_fg;
  return shade_bg;
}


const char* control::type_to_str ( control_type cn )  // enum type conversion
{
  if ( cn >= ct_pushbutton && cn < ct_last )
    return ctype_values[cn];
  return NULL;
}

control_type control::str_to_type ( const char *strn )
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = ct_pushbutton; nn <ct_last; nn++ )
	if ( strcasecmp ( strn, ctype_values[nn]) == 0 ) return (control_type)nn;
    }
  return  ct_last;
}

void control::manifest_control ( Widget parent, XtPointer data, XtCallbackProc callback )
{
  Arg wargs[24];
  int num_args = 0;
  char local_name[800];
  Widget entry = NULL;
  void *local_info_pointer = NULL;

  // generate widget name as menuname_entryN
  if ( iname == NULL )
    sprintf ( local_name, "%s_control", XtName(parent)?XtName(parent) :"GDT"  );
  else
    sprintf ( local_name, "%s", iname?iname :"unnamed" );

  TR_DEBUG2( OPERATOR_TOOL, BIT_9,0, "control::manifest_control(%s) %s",
	     EV_NS(XtName(parent)), EV_NS(local_name) );

  XtSetArg ( wargs[num_args], XmNx, ix1 ); num_args++;
  XtSetArg ( wargs[num_args], XmNy, iy1 ); num_args++;
  XtSetArg ( wargs[num_args], XmNwidth, ix2 ); num_args++;
  XtSetArg ( wargs[num_args], XmNheight, iy2 ); num_args++;
  switch ( itype )
    {
    case ct_label : //  XmTITLE:
      {
	XmString booya = XmStringCreateLtoR( (char *)"", XmSTRING_DEFAULT_CHARSET);
	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
	XtSetArg ( wargs[num_args], XmNlabelString, booya ); num_args++;
	// 111565 XtSetArg ( wargs[num_args], XmNborderWidth, 1 ); num_args++;
	entry = XmCreateLabel( parent, local_name, wargs, num_args );
	if ( booya ) XmStringFree (booya);
      }
    break;
    case ct_pushbutton : // XmPUSHBUTTON:
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      entry = XmCreatePushButton ( parent, local_name, wargs, num_args);
      XtAddCallback ( entry, XmNactivateCallback, (XtCallbackProc)callback, (XtPointer)data );
      break;
    case ct_checkbutton : // XmCHECKBUTTON:
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNindicatorType, XmN_OF_MANY );  num_args++;
      entry = XmCreateToggleButton ( parent, local_name,  wargs, num_args );
      XtAddCallback ( entry, XmNvalueChangedCallback,
		      (XtCallbackProc)callback, (XtPointer)data );
      break;
    case ct_text : // XmValTEXTFIELD:
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      entry = XmCreateTextField( parent, local_name, wargs, num_args );
//       XtAddCallback( entry, XmNvalueChangedCallback, // ken crazy issue
// 		     (XtCallbackProc)callback, (XtPointer)data );
      XtAddCallback( entry, XmNactivateCallback,
		     (XtCallbackProc)callback, (XtPointer)data );
// make it accept the entered value if you leave the widget
//       XtAddCallback( entry, XmNlosingFocusCallback,
// 		     (XtCallbackProc)callback, (XtPointer)data );
      break;
    case ct_combo : // XmValCOMBOBOX:
      XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
      XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_COMBO_BOX); num_args++;
      //  XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
      XtSetArg (wargs[num_args], XmNitems, NULL ); num_args++;
      XtSetArg (wargs[num_args], XmNitemCount, 0 ); num_args++;
      if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
	{
	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
	  num_args++;
	}
      entry = XmCreateComboBox ( parent, local_name, wargs, num_args );
      XtAddCallback( entry, XmNselectionCallback,
		     (XtCallbackProc)callback, (XtPointer)data );
      break;
    case ct_choice : // XmValCOMBOLIST:
      XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
      XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_LIST ); num_args++;
      //XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
      XtSetArg (wargs[num_args], XmNitems, NULL ); num_args++;
      XtSetArg (wargs[num_args], XmNitemCount, 0 ); num_args++;
      if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
	{
	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
	  num_args++;
	}
      entry = XmCreateComboBox ( parent, local_name, wargs, num_args );
      XtAddCallback( entry, XmNselectionCallback,
		     (XtCallbackProc)callback, (XtPointer)data );
      break;
    case ct_spinbox : // spin numbers
      {
	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
	XtSetArg ( wargs[num_args], XmNspinBoxChildType, XmNUMERIC ); num_args++;
  	XtSetArg ( wargs[num_args], XmNminimumValue, 0 ); num_args++;
	XtSetArg ( wargs[num_args], XmNmaximumValue, 10); num_args++;
	if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
	{
	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
	  num_args++;
	}
	entry = XmCreateSimpleSpinBox ( parent, local_name, wargs, num_args );
	XtAddCallback( entry, XmNvalueChangedCallback,
		     (XtCallbackProc)callback, (XtPointer)data );
	// now this part is ROYALLY STUPID! make the user add parts to it! cheeze. - using simple instead
      }
    break;
    case ct_spintext : // spin list of text
      {
	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
	XtSetArg ( wargs[num_args], XmNspinBoxChildType, XmSTRING ); num_args++;
	if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
	{
	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
	  num_args++;
	}
	entry = XmCreateSimpleSpinBox ( parent, local_name, wargs, num_args );
	XtAddCallback( entry, XmNvalueChangedCallback,
		     (XtCallbackProc)callback, (XtPointer)data );
	// now this part is ROYALLY STUPID! make the user add parts to it! cheeze. - using simple instead
      }
    break;
      case ct_table: // spreadsheet widget 2007-11-30 MEM
          {
              char * name = NULL;
              int local_name_len = strlen(local_name);
              if(local_name_len)
              {
                  name = new char[local_name_len + 25];
                  memset(name, 0, sizeof(char)*(local_name_len + 25));
                  sprintf(name, "%s_sw", local_name);
              }

              // first set up the container scrolled window
              entry  = XtVaCreateManagedWidget(name?name:"sw1",
					       xmScrolledWindowWidgetClass, parent,
                                               XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					       XmNrefigureMode, True,
                                               XmNallowResize, True,
					       XmNx, ix1,
					       XmNy, iy1,
					       XmNwidth, ix2,
					       XmNheight, iy2,
					       NULL);

              if(name)
              {
                  sprintf(name, "%s_hs", local_name);
              }
              Widget hscrollBar = XtVaCreateManagedWidget (name?name:"hs",xmScrollBarWidgetClass, entry,
                                XmNorientation, XmHORIZONTAL,XmNheight, 16,NULL );
              if(name)
              {
                  sprintf(name, "%s_vs", local_name);
              }
              Widget vscrollBar = XtVaCreateManagedWidget (name?name:"vs",xmScrollBarWidgetClass, entry,
                                XmNorientation, XmVERTICAL,XmNwidth, 16,NULL );
              if(name)
              {
                 delete [] name;
                 name = NULL;
             }
             // we want the contained spreadsheet widget to live a 0,0 in the scrolled window, but we
             // want the widget to be the passed in width and height.
             num_args = 0;
             XtSetArg ( wargs[num_args], XmNx, 0 ); num_args++;
             XtSetArg ( wargs[num_args], XmNy, 0 ); num_args++;
             XtSetArg ( wargs[num_args], XmNwidth, ix2 ); num_args++;
             XtSetArg ( wargs[num_args], XmNheight, iy2 ); num_args++;
             XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
             Widget sheetWidget = XtCreateManagedWidget( local_name,
                                                         spreadsheetWidgetClass, entry, wargs, num_args );

             XmScrolledWindowSetAreas( entry, hscrollBar, vscrollBar, sheetWidget );

             // give us a simple interface
             GdtSheetControl * grid = new GdtSheetControl(gcm);
             XtVaSetValues ( sheetWidget, spreadsheetNinterface, grid,
                             spreadsheetNhScrollBar, hscrollBar, spreadsheetNvScrollBar, vscrollBar, NULL );

          }
         break;
    case ct_list :
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNlistSizePolicy, XmCONSTANT ); num_args++;
      entry = XmCreateScrolledList( parent, local_name, wargs, num_args );
      // XtAddCallback( entry, XmNsingleSelectionCallback, (XtCallbackProc)callback, (XtPointer)this);
      XtAddCallback( entry, XmNbrowseSelectionCallback, (XtCallbackProc)callback, (XtPointer)data);
      // XtAddCallback( entry, XmNdefaultActionCallback, (XtCallbackProc)callback, (XtPointer)this);
      break;
    case ct_led :
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNhighlightThickness, 0 ); num_args++;
      entry = XmCreateDrawnButton( parent, local_name, wargs, num_args );
      XtAddCallback ( entry, XmNexposeCallback, (XtCallbackProc)evm_led_expose, NULL);
      XtVaSetValues( entry, XtVaTypedArg, XmNhighlightColor, XtRString, "red", strlen("red") + 1, NULL);
      evm_set_led_value ( entry, 0 );  //fake it
      break;
    case ct_custom : // drawn button with an array of dc_pictures in it(a dc_picture per state).
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNpushButtonEnabled, False); num_args++;
      entry = XmCreateDrawnButton( parent, local_name, wargs, num_args );
      XtAddCallback ( entry, XmNactivateCallback, (XtCallbackProc)callback, (XtPointer)data );
      XtAddCallback ( entry, XmNexposeCallback, (XtCallbackProc)evm_custom_expose, (XtPointer)this );
      break;
    case ct_plot: // sciplot widget for waveforms 9-8-06 VG
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], (String)XtNplotTitle, local_name ); num_args++;
      XtSetArg ( wargs[num_args], (String)XtNshowLegend, False ); num_args++;
      XtSetArg ( wargs[num_args], (String)XtNshowXLabel, False ); num_args++;
      XtSetArg ( wargs[num_args], (String)XtNshowYLabel, False ); num_args++;
      XtSetArg ( wargs[num_args], (String)XtNdrawMinor, False ); num_args++;
      XtSetArg ( wargs[num_args], (String)XtNtitleFont, XtFONT_HELVETICA|14 ); num_args++;
      entry = XtCreateManagedWidget( local_name, sciplotWidgetClass, parent, wargs, num_args );
      // need to hookup plot data container to property... (use simstr for demo?)
      break;
    default:  // 6-10-99 VG
      entry = XmCreateLabel( parent, (String)"N.A.", wargs, num_args );
      break;
    }
  if ( entry != NULL )
    {
      XtSetSensitive ( entry, True );  // apply sensitivity
      XtManageChild ( entry );
      set_control ( entry );
      set_shade(0,0); //mark them as normal
      // this is the only way tool tips can get assigned to a operation
      // or link pushbutton. For all other controls, they get their
      // tooltips (re)programmed in refresh_controls().
      if (get_tooltip() && strlen(get_tooltip()) > 0 )
       	AddGdtTip ( entry, get_tooltip() );
      else
       	AddGdtTip ( entry, local_name ); // warm and fuzzy it.

      if (simstr) // 126603 strings for enums
	{
	  char buffer[1024]; // is this what is limiting Son?
	  char* temp = &simstr[0];
	  int nn=0, ecount =0;
	  char_list *l1 = new char_list( 1, OBJECT_NAME_LENGTH );
	  strcpy(buffer, simstr);

	  if(strchr( simstr, ','))  // there are strings
	    {
          char* l;
	      temp = strtok_r(buffer, ",", &l);
	      while(temp)
		{
		  l1->set_entry (ecount, temp);
		  ecount++;
		  temp = strtok_r(NULL, ",", &l);
		}
	    }
	  set_strings (l1);
	  delete l1;
	}
    }
}


int control::get_cwidth()
{
  return cwidth;
}
// 2007-12-06 117084  MEM
void control::set_table(gdt_tree_house *gdttree, int index, int propnum, int num_rows, int num_cols)
{
    if(controlx && get_type() == ct_table)
    {
      TR_DEBUG4( OPERATOR_TOOL, BIT_12,0, "control::set_table (%d,%d,%d,%d )",
		 index, propnum, num_rows, num_cols );

        Widget sheetWidget = NULL;
        XtVaGetValues(controlx, XmNworkWindow, &sheetWidget, NULL);
        if(sheetWidget && XtClass(sheetWidget) == spreadsheetWidgetClass)
        {
            GdtSheetControl * sheet = NULL;
            XtVaGetValues(sheetWidget, spreadsheetNinterface, &sheet, NULL);
            if(sheet)
            {
                sheet->SetObject(gdttree, index, propnum, num_rows, num_cols);
            }
        }
    }
}

void control::set_strings ( int num, const char **strings ) // for list variants
{
  if ( controlx && strings )
    {
      TR_DEBUG3( OPERATOR_TOOL, BIT_12,0, "control::set_strings(%d,%X) widget %s",
		 num, strings, XtName(controlx) );

      Widget wcombolist = NULL;
      int nn=0, listnum = 0;
      char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
      for ( nn = 0; nn<num; nn++)
	Items->set_entry ( nn, strings[nn] );

      if ( TR_DEBUG ( OPERATOR_TOOL, BIT_12, 0 ) )
	Items->DebugDump();

      XmStringTable table = Items->create_string_table();

      if ( get_type() == ct_choice )
	{
	  wcombolist = XtNameToWidget( controlx, "*List");
	  if (wcombolist)
	    {
	      XmListDeselectAllItems ( wcombolist );
	      XmListDeleteAllItems ( wcombolist );
	      XmListAddItems ( wcombolist, table, Items->list_length(), 1 );
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( wcombolist, XmNvisibleItemCount, listnum,  NULL );
	      XmComboBoxUpdate( controlx );
	    }
 	}
      else if ( get_type() == ct_combo )
	{
	  wcombolist = XtNameToWidget( controlx, "*List");
	  if (wcombolist )
	    {
	      XmListDeselectAllItems ( wcombolist );
	      XmListDeleteAllItems ( wcombolist );
	      XmListAddItems ( wcombolist, table, Items->list_length(), 1 );
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( wcombolist, XmNvisibleItemCount, listnum,  NULL );
	      XmComboBoxUpdate( controlx );
	    }
	}
      else if ( get_type() == ct_list )
	{
	  XmListDeleteAllItems ( controlx );
	  XmListAddItems ( controlx, table, Items->list_length(), 1 );
	}
      else if ( get_type() == ct_spintext )
	{
	  XtVaSetValues( controlx, XmNnumValues, Items->list_length(), XmNvalues, table, NULL );
	}
      delete Items; // destroy transport data structures
    }
}


// update for 126603 unision/enVision mode enum string format
void control::set_strings ( char_list *listx )  // for list variants
{
  if ( controlx && listx)
    {
      Widget wcombolist = NULL;
      char_list_xt *Items = new char_list_xt ( listx->list_length(), OBJECT_NAME_LENGTH );
      int nn=0, listnum = 0, number = -1;
      char buffe[128], numstr[128];

      for ( nn = 0; nn<listx->list_length(); nn++)
	{
	  number = -1;
	  sprintf ( buffe, "%s", listx->get_entry(nn) );

	  int ii = 0, ilen = 0, irub = false;
	  ilen = strlen (buffe);
	  for (ii=0; ii<ilen; ii++)
	    {
	      if ( buffe[ii] == ENUM_DELIMITER )
		{
		  irub = true; // found delimiter
		  number = atoi( &buffe[ii+1] ); // extract the number
		}
	      if ( irub ) buffe[ii] = '\0'; // rubout from delimiter to old end of string
	    }
	  if (number == -1) number = nn; // auto number if necessary
	  Items->set_entry ( nn, buffe );

	  // printf ( "control %s enum[%d]= %s=%d\n", get_name(), nn, buffe, number);
	  // add_enum(buffe, number);  // fill the local enum for conversion purposes
	}

      // printf ( "control %s ", get_name() );
      // m_enum.dump();

      XmStringTable table = Items->create_string_table();

      if ( get_type() == ct_choice )
	{
	  wcombolist = XtNameToWidget( controlx, "*List");
	  if (wcombolist )
	    {
	      XmListDeselectAllItems ( wcombolist );
	      XmListDeleteAllItems ( wcombolist );
	      XmListAddItems ( wcombolist, table, Items->list_length(), 1 );
	      XmComboBoxUpdate( controlx );
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( wcombolist, XmNvisibleItemCount, listnum,  NULL );
	    }
 	}
      else if ( get_type() == ct_combo )
	{
	  wcombolist = XtNameToWidget( controlx, "*List");
	  if (wcombolist )
	    {
	      XmListDeselectAllItems ( wcombolist );
	      XmListDeleteAllItems ( wcombolist );
	      XmListAddItems ( wcombolist, table, Items->list_length(), 1 );
	      XmComboBoxUpdate( controlx );
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( wcombolist, XmNvisibleItemCount, listnum,  NULL );
	    }
	}
      else if ( get_type() == ct_list )
	{
	  XmListDeleteAllItems ( controlx );
	  XmListAddItems ( controlx, table, Items->list_length(), 1 );
	}
      else if ( get_type() == ct_spintext )
	{
	  XtVaSetValues( controlx, XmNnumValues, Items->list_length(), XmNvalues, table, NULL );
	}
      delete Items; // destroy transport data structures
    }
}

void control_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      control* temp = (control*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

control_list::control_list(): pointer_base ()
{
  last_add = 0;
  set_grow_size ( 5 ); // sets grow_by sizing
}

control_list::~control_list()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  last_add = 0;
}


void control_list::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0, ii=0;
      control* cx = NULL;

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<controls>\n" );

      for ( ii=0; ii<void_ptr_length; ii++ )
	{
	  cx = get_control(ii);
	  if ( cx )
	    {
	      cx->output_xml ( fp, ilevel+1 );
	    }
	}

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</controls>\n" );
    }
}

void control_list::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
  last_add = 0;
}

control* control_list::get_control ( int nn )
{
  if ( nn >= 0 && nn<void_ptr_length )
    {
      return ((control *)void_ptr[nn] );
    }
  return ( (control *)NULL );
}


control* control_list::find_control ( Widget widget )
{
  int nn = 0;
  control* cx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      cx = get_control(nn);
      if ( cx )
	if ( cx->get_control() == widget )
	  return cx;
    }
  return NULL;
}

control* control_list::find_control ( const char *local_name )
{
  int nn = 0;
  control* cx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      cx = get_control(nn);
      if ( cx )
	if ( cx->get_name() && local_name )
	  if ( strcmp ( cx->get_name(), local_name ) == 0 )
	    return cx;
    }
  return NULL;
}


int control_list::add_control( control *cx )
{
  set_index ( last_add, (void*)cx  );
  calculate_internals();
  last_add++;
  return last_add;
}

/* the function that implements the LED display in the DrawnButton. */
void evm_draw_led ( Widget myled )
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_12,0, "evm_draw_led( %s )",
	     EV_NS(XtName(myled ))  );
  if ( myled == (Widget)NULL ) return;

  if ( !XtIsRealized(myled) )  return;

  Display *dpy = XtDisplay(myled);
  if ( dpy == ( Display*)NULL ) return;

  Window win = XtWindow(myled);
  if ( win == 0 ) return;

  GC gcnorm = 0;
  XGCValues gcv;

  gcv.function = GXcopy;
  gcnorm = XCreateGC(dpy, win, GCFunction, &gcv );

  Dimension width=0, height=0;
  int nn = 0;
  int64_t userData = 0;
  Pixel fg = 0, bg = 0, hilite = 0, bot = 0;
  XtVaGetValues ( myled,  /* collect widget values to use */
		  XmNwidth, &width,
		  XmNheight, &height,
		  // XmNshadowThickness, &stk,
		  XmNforeground, &fg,
		  // XmNbackground, &bg,
		  XmNhighlightColor, &hilite,
		  XmNbottomShadowColor, &bot,
		  XmNuserData, &userData,
		  NULL );

  XtVaGetValues ( XtParent(myled), // the widget will be grayed out
		  XmNbackground, &bg,
		  NULL );

  XSetForeground (dpy, gcnorm, bg ); // clear background
  XFillRectangle( dpy, win, gcnorm, 0, 0, width, height  );

  width--;
  height--;
  if ( userData > 0 )
    {
      XSetForeground (dpy, gcnorm, hilite ); // draw color
      XFillArc ( dpy, win, gcnorm,  0, 0,  width, height,  0, 360 * 64 );
      XSetForeground (dpy, gcnorm, fg ); // draw outline
      XDrawArc ( dpy, win, gcnorm,  0, 0,  width, height,  0, 360 * 64 );
      // draw pseudo shadows
      for ( nn=1; nn<6; nn++ )
 	XDrawArc ( dpy, win, gcnorm,  1, 1, width-nn, height-nn,  (135+(nn*4))*64, (315-(nn*4))*64 );

    }
  else
    {
      XSetForeground (dpy, gcnorm, bot ); // draw off
      XFillArc ( dpy, win, gcnorm,  0, 0,  width, height,  0, 360 * 64 );
      XSetForeground (dpy, gcnorm, fg ); // draw outline
      XDrawArc ( dpy, win, gcnorm,  0, 0,  width, height,  0, 360 * 64 );
      for ( nn=1; nn<4; nn++ ) // draw pseudo shadows
 	XDrawArc ( dpy, win, gcnorm,  1, 1, width-nn, height-nn,  (135+(nn*4))*64, (315-(nn*4))*64 );
    }

  XFreeGC( dpy, gcnorm);
  XmUpdateDisplay( myled );
}

/* sets a new integer state value, redraws the widget */
void evm_set_led_value ( Widget myled, int value )
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_12,0, "evm_draw_led( %s, %d )",
	     EV_NS(XtName(myled )), value  );
  XtVaSetValues( myled, XmNuserData, value, NULL );
  evm_draw_led (myled);
}

/* handle expose events to the led widget */
void evm_led_expose ( Widget myled, XtPointer, XtPointer )
{
  evm_draw_led (myled);
}

void evm_draw_custom ( Widget widget, control *controlx )
{
   if ( widget && controlx )
    {
      int state = controlx->get_custom_state();
      picture_list *pixs = controlx->get_custom_pictures(); // custom content
      TR_DEBUG3( OPERATOR_TOOL, BIT_12,0, "evm_draw_custom (%s, 0x%X) state = %d",
		 EV_NS(XtName( widget )), controlx,  state );
      if (pixs)
	{
	  dc_picture *px = pixs->get_picture ( state );
	  if ( px )
	    {
	      XClearWindow( XtDisplay(widget), XtWindow (widget) );
	      px->render ( widget );
	    }
	}
    }
}

void evm_custom_expose ( Widget widget, XtPointer clientdata, XtPointer call )
{
  XmDrawnButtonCallbackStruct *cbs = (XmDrawnButtonCallbackStruct *)call;
  if ( cbs )
    {
      if ( cbs->reason == XmCR_EXPOSE )
	{
	  control *mycontrol = (control*)clientdata;
	  evm_draw_custom ( widget, mycontrol);
	}
    }
}


block_document::block_document ( Widget savnac ) :
  controls (NULL),
  pictures(NULL),
  data (NULL),
  canvas (savnac),
  instrument(NULL),
  link_number(-1),
  m_diagram_gdt_type(0),
  m_filename(NULL),
  m_hwtype(-1)
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_13,0, "block_document::block_document  ( %s )",
	     savnac ?  EV_NS(XtName(savnac)) : "NULL" );
  controls = new control_list;
  pictures = new picture_list;
  data = new char_list( DIA_REVISION+1,132 );
}


int block_document::num_controls() // 126603
{
  return controls->get_last()+1;
}

int block_document::num_pictures() // 126603
{
 return pictures->get_last()+1;
}

const char *block_document::to_string()
{
  static char b_string[666];
  memset( b_string, 0, sizeof(b_string));
  sprintf ( b_string, "BD { g%d h%d l%d c0x%tX }", m_diagram_gdt_type,m_hwtype, link_number, reinterpret_cast<std::intptr_t>(canvas) );
  return (const char *)b_string;
}

// lookup helper
int block_document::am_i ( int gdttype, int hwtype, int linknum )
{
  if ( gdttype == m_diagram_gdt_type  // generic driver
       && linknum == link_number      // nth panel
       && hwtype == m_hwtype )        // physical driver
    return true;
  return false;
}

void block_document::output_xml ( FILE *fp, int ilevel )
{
  if ( fp )
    {
      int nn=0;
      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<blockdiagram>\n" );
      if ( data->get_entry (DIA_INSTRUMENT) && strlen(data->get_entry (DIA_INSTRUMENT)) > 0  )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<instrument>%s</instrument>\n", data->get_entry (DIA_INSTRUMENT) );
	}
      if ( data->get_entry (DIA_PINMAP) && strlen(data->get_entry (DIA_PINMAP)) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<pinmap>%s</pinmap>\n", data->get_entry (DIA_PINMAP) );
	}
      if ( data->get_entry (DIA_HISTORY) && strlen(data->get_entry (DIA_HISTORY)) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<history>%s</history>\n", data->get_entry (DIA_HISTORY) );
	}
      if ( data->get_entry (DIA_REVISION) && strlen(data->get_entry (DIA_REVISION)) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<revision>%s</revision>\n", data->get_entry (DIA_REVISION) );
	}

      controls->output_xml (fp, ilevel+1 );

      pictures->output_xml (fp, ilevel+1 );

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</blockdiagram>\n" );
    }
}

block_document::~block_document ()
{
  // Zap();

  if (controls) delete controls; controls = NULL;
  if (pictures) delete pictures; pictures = NULL;
  if (data) delete data; data = NULL;
  if (m_filename) delete [] m_filename;  m_filename = NULL; // 7-16-08 VG

  // remove the event handler
  if (canvas)
    XtRemoveEventHandler ( canvas, // Widget w;
			   ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
			   | ButtonReleaseMask | KeyPressMask | ExposureMask
			   | StructureNotifyMask | OwnerGrabButtonMask, // EventMask event_mask;
			   False, // Boolean nonmaskable;
			   (XtEventHandler) evm_gdt_events, //XtEventHandler proc;
			   (XtPointer)this ); // XtPointer client_data;

  instrument = NULL;
  m_diagram_gdt_type = 0;
  if (canvas)
    XtDestroyWidget(canvas);
  canvas = NULL;
  m_hwtype = -1;
}

int block_document::get_link()
{
  return link_number;
}

int block_document::get_hwtype () const  // 126603
{
  return m_hwtype;
}

bool block_document::has_property ( const char *pname ) // 126603
{
  if ( controls )
    {
      control *c1 = controls->find_control ( pname );
      if (c1)
	return true;
    }
  return false;
}

void block_document::set_instrument ( generic_instrument *insx, int linkpage, int hwtype )
{
  instrument = insx;
  link_number = linkpage;
  m_hwtype = hwtype;
  TR_DEBUG3( OPERATOR_TOOL, BIT_13,0, "block_document::set_instrument (0x%X,%d,%d)",
	     insx,linkpage, hwtype );
}

void block_document::load_diagram ( EV_GDTCore *core, int linkpage, int hwtype )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_13, 0, "block_document::load_diagram(0x%X,%d,%d)",
	     core, linkpage, hwtype );
  link_number = linkpage;
  m_hwtype = hwtype;
  if (core)
    {
      SharedMemory::lock shmLock; // get semaphore

      // load in the block diagram
      const char *load_file = NULL;
      if ( SessionType == EVX_UNISON_SESSION_TYPE )
	{ // assume a pathname instead directory relative name 125609
	  load_file = core->GetLinkDisplay(link_number);
	}
      else
	{
	  load_file = tr_find_file ( getenv ("GDT_PATH"), core->GetLinkDisplay(link_number) );
	}

      TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
		 "block_document:: block_document (0x%X) diagram file = %s from %s",
		 core, EV_NS(load_file ), EV_NS(core->GetLinkDisplay(0)) );

      TR_DEBUG5( OPERATOR_TOOL, BIT_18,0,
		 "block_document:: block_document (0x%X,%d,%d) diagram file[%d] = %s",
		 core, linkpage, hwtype, core->GetLinkHwtype(linkpage), EV_NS(core->GetLinkDisplay(linkpage))  );
      if (load_file)
	{
	  load_sheet_xml ( load_file, this );

	  // 126603 figure out the property exists mapping by tagging the non existing
	  // control names with the hwtype number.

	  int nn = 0, num = core->NumProperties();
	  bool exists = false;
	  GDTPropertyRef *prop = NULL;
	  TR_DEBUG1( OPERATOR_TOOL, BIT_13,0, "block_document::load_diagram() property list has %d properties", num );
	  for ( nn = 0; nn<num; nn++ )
	    {
	      prop = core->GetProperty (nn);
	      if (prop)
		{
		  exists = has_property ( prop->GetName() );
		  if (exists)
		    prop->SetPropertyExists( get_hwtype(), exists );
		  TR_DEBUG4( OPERATOR_TOOL, BIT_13,0,
			     "block_document::load_diagram() property[%d] `%s` hwtype %d = %s",
			       nn, prop->GetName(), get_hwtype (), exists?"true":"false");
		}
	    }

 	  control *ctrl = NULL;
	  num = controls->get_last()+1;
	  TR_DEBUG1( OPERATOR_TOOL, BIT_13,0, "block_document::load_diagram() control list has %d controls", num );
	  for ( nn = 0; nn<num; nn++ )
	    {
	      ctrl = controls->get_control(nn);
	      if ( ctrl )
		{
		  TR_DEBUG2( OPERATOR_TOOL, BIT_13,0,
			     "block_document::load_diagram()  control[%d] = `%s`",
			      nn, ctrl->get_name() );
		}

	    }
	  // 126603 figure out the property exists mapping

	  set_filename( core->GetLinkDisplay(linkpage) ); // 7-16-08 VG
	  m_diagram_gdt_type = (int)core->GetType();
	  redraw_graphics();

      TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
		 "block_document:: block_document() %s has %d controls, %d pictures",
		 load_file, controls->get_last()+1, pictures->get_last()+1 );

	}

    }
}

int block_document::get_gdt_type() { return m_diagram_gdt_type; }

generic_instrument *block_document::get_instrument() { return instrument; }

control_list *block_document::get_controls()
{
  return controls;
}

picture_list *block_document::get_pictures()
{
  return pictures;
}

void block_document::set_data ( char_list *clist )
{
  data->set_entry ( DIA_INSTRUMENT, clist->get_entry (DIA_INSTRUMENT));
  data->set_entry ( DIA_PINMAP, clist->get_entry (DIA_PINMAP));
  data->set_entry ( DIA_HISTORY, clist->get_entry (DIA_HISTORY));
  data->set_entry ( DIA_REVISION, clist-> get_entry(DIA_REVISION));
}

char_list *block_document::get_data()
{
  return data;
}

Widget block_document::get_canvas()
{
  return canvas;
}

void block_document::set_canvas ( Widget widget )
{
  canvas = widget;
}

void block_document::manifest_controls()
{
  int nn = 0, maxc = 0;
  control_list *cxl = get_controls();
  control* cx = NULL;

  if ( cxl )
    {
      maxc = cxl->get_last() + 1;
      for ( nn=0; nn<maxc; nn++)
	{
	 cx = cxl->get_control(nn);
	 if (cx)
	   {
	     cx->manifest_control ( get_canvas(), (XtPointer)this, block_document::widget_callback );
	   }
	}
    }
  refresh_controls();
}


// the BIG callback for all the motif controls
void block_document::widget_callback(Widget widget, XtPointer data, XtPointer call )
{
  block_document *bdoc = (block_document *) data;
  char value_string[1024];
  memset( value_string, 0, sizeof(value_string) );
  if (bdoc)
    {
      generic_instrument *instr = bdoc->get_instrument();
      if (instr)
	{
	  if ( instr->get_frozen() ) // 123169 check for freeze
	    {
	      AlertStatus ( FROZEN_MESSAGE );
	      return;
	    }

	  gdt_tree_house *gdttree = instr->get_gdtobject(); // get flattened core-pin database
	  if ( gdttree )
	    {
	      TR_DEBUG4( OPERATOR_TOOL, BIT_13,0,
		     "block_document::widget_callback (%s) blockdoc=0x%X, inst=0x%X, tree=0x%X",
			 widget?XtName(widget):"NULL",  bdoc, instr, gdttree );

	      EVO_GDT *parent = NULL;
	      EV_GDTCore *core = NULL;
 	      int property_number = -1, target_guid = -1;
	      int iindex = -1;
	      int coren = -1;
	      GDTPinId *pinid = NULL; // to tell if its a pingroup, pin or psr/instrument
	      VIntArray wr_handles (INVALID_GUID);  // array of guids to write to, if pin or pingroup
	      SharedMemory::lock shmLock; // get semaphore

	      parent = gdttree->get_object();
	      if ( parent )
		{
		  target_guid = parent->get_diagram_pin();
		  coren = parent->get_diagram_core();
		  core = parent->GetGDT ( coren ); // get the row which is selected
		  iindex = gdttree->guid_to_iindex (target_guid, core);
		  TR_DEBUG4( OPERATOR_TOOL, BIT_13,0,
			     "block_document::widget_callback() guid%d, iindex=%d, gstr=%s, istr=%s",
			     target_guid,
			     iindex,
			     core->GuidToString (target_guid),
			     core->GuidToString ( gdttree->iindex_to_guid(iindex))  );
		  pinid = core->GuidToPin( target_guid ); // convert to pinid
		  if (pinid)
		    {
		      if( pinid->IsGroup() || pinid->IsPin())
			{
			  if( instr->get_all_sites() || pinid->IsInstrument() )
			    core->GetActiveGuids( target_guid, wr_handles );
			  else  // only do visible sites
			    core->GetShownGuids( target_guid, wr_handles );
			}
		      else // just encode the target as the only guid to write
			wr_handles[0] = target_guid;
		    }
		  else  // conversion failed? just do the right thing.
		    wr_handles[0] = target_guid;

		}

	      control_list *clx = bdoc->get_controls();

	      TR_DEBUG6( OPERATOR_TOOL, BIT_13,0,
		     "block_document::widget_callback (%s) guid%d, iindex=%d core=0x%X clist=0x%X, widget=%X",
			 widget?XtName(widget):"NULL", target_guid, iindex, core, clx, widget );

	      if ( clx && core && iindex > -1 )
		{
		  control *mycontrol = clx->find_control ( widget ); // what row
		  if (mycontrol)
		    {
		      property_number = core->GetPropertyIndex ( mycontrol->get_name() );

		      TR_DEBUG5( OPERATOR_TOOL, BIT_23, 0,
				 "block_document::widget_callback (%s) guid%d iindex=%d prop[%d] %s ",
				 widget?XtName(widget):"NULL", target_guid, iindex, property_number,
				 EV_NS(mycontrol->get_name()) );

		      if ( mycontrol->get_type() == ct_pushbutton ) // only supports activate
			{
			  /// How do we tell if its an operation or link? -- by name, do a search
			  /// to see which (if any) it matches. if it matches an operation, do the call to invoke
			  /// it. If it matches a link, then it may cause the block diagram to change,
			  /// or possibly a new gdt to be loaded into the tool
			  /// moved here for 123426 so operations can work.
			  TR_DEBUG4( OPERATOR_TOOL, BIT_23, 0,
				     "block_document::widget_callback (%s) %s %d %d",
				     widget?XtName(widget):"NULL", mycontrol->get_name(), parent->get_diagram_core(),
				     parent->get_diagram_pin() );

		          if ( instr->do_pushbutton( mycontrol->get_name(), parent->get_diagram_core() ) == 1 )
			    return; // get out FAST - we whack EVERYTH1NG!
			}

		      if ( property_number < 0 ) // dont crash if the GDT has a control without a property
			{                        // behind it. 121041
			  TR_DEBUG2( OPERATOR_TOOL, BIT_23, 0,
				     "block_document::widget_callback (%s) property_number = %d, no action",
				     widget?XtName(widget):"NULL",property_number );
			  return;
			}

		      if ( mycontrol->get_type() == ct_label ) // read only, but still needs updating
			{
			  XmString labelString;
			  XtVaGetValues( widget, XmNlabelString, &labelString, NULL);
			  char *string = NULL;
			  if ( XmStringGetLtoR(labelString, XmFONTLIST_DEFAULT_TAG, &string) )
			    {
			      mycontrol->set_value ( string ); // update known state
			      //gdttree->write_string ( iindex, property_number, (const char *)string );
			      gdttree->write_strings ( wr_handles, coren, property_number, (const char *)string );
			    }
			}
		      else if ( mycontrol->get_type() == ct_custom ) // increment to next state
			{
			  TR_DEBUG4( OPERATOR_TOOL, BIT_23, 0,
				     "block_document::widget_callback (%s) guid%d iindex=%d ct_custom state = %d",
				     widget?XtName(widget):"NULL", target_guid, iindex, mycontrol->get_custom_state() );

			  // check what kind of property is driving this control,
			  // and calc the custom state accordingly?
			  mycontrol->inc_custom_state(); // this is ok

			  GDTPropertyRef *cxp = core->GetProperty (property_number); // get property so we can get type
			  if (cxp) // got property
			    {
			      switch ( cxp->GetType() ) // handle more property types
				{
				case GDT_PROPERTY_TYPE_BOOLEAN:
				case GDT_PROPERTY_TYPE_CHAR:
				case GDT_PROPERTY_TYPE_UCHAR:
				case GDT_PROPERTY_TYPE_SHORT:
				case GDT_PROPERTY_TYPE_USHORT:
				case GDT_PROPERTY_TYPE_INT:
				  sprintf ( value_string, "%d", mycontrol->get_custom_state() );
				  break;
				case GDT_PROPERTY_TYPE_UINT:
				  sprintf ( value_string, "%u", (unsigned int)mycontrol->get_custom_state() );
				  break;
				case GDT_PROPERTY_TYPE_ENUM : // convert custom state to corresponding enum string
				  sprintf ( value_string, "%s", EV_NS(cxp->getEnumElement(mycontrol->get_custom_state())));
				  break;
				case GDT_PROPERTY_TYPE_FLOAT:  // dont know how to handle these....
				case GDT_PROPERTY_TYPE_DOUBLE:
				case GDT_PROPERTY_TYPE_STRING:
				  sprintf ( value_string, "%s", "" );
				  break;
				}
			    }
			  else // failed getting property - thats REAL bad.
			    sprintf ( value_string, "%d", mycontrol->get_custom_state() );

			  //value checker ... 111565
			  const char * there = gdttree->read_string( iindex, property_number );
			  if (there)
			    {
			      if (strcmp(there, value_string ) == 0)
				{
				  return; // no change, leave it alone!
				}
			    }
			  // and send the string into the object (proxy)

			  TR_DEBUG4( OPERATOR_TOOL, BIT_23, 0,
				     "block_document::widget_callback (%s) guid%d iindex=%d ct_custom str = %s",
				     widget?XtName(widget):"NULL", target_guid, iindex, value_string );


			  // gdttree->write_string( iindex, property_number, (const char *)value_string );
			  gdttree->write_strings ( wr_handles, coren, property_number, (const char *)value_string );
			}
		      else if ( mycontrol->get_type() == ct_checkbutton ) // change state
			{
			  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
			  if ( acs->set )
			    sprintf ( value_string, "%s", "on" );
			  else
			    sprintf ( value_string, "%s", "off" );
			  //value checker ... 111565
			  const char * there = gdttree->read_string( iindex, property_number );
			  if (there)
			    {
			      if (strcmp(there, value_string ) == 0)
				{
				  return; // no change, leave it alone!
				}
			    }
			  mycontrol->set_value ( value_string ); // update known state
			  // set value in the object proxy
			  // gdttree->write_string( iindex, property_number, (const char *)value_string  );
			  gdttree->write_strings ( wr_handles, coren, property_number, (const char *)value_string );
			}
		      else if ( mycontrol->get_type() == ct_choice )
			{
			  XmComboBoxCallbackStruct *chc = (XmComboBoxCallbackStruct *)call;
			  char *citem = NULL;
			  if ( XmStringGetLtoR ( chc->item_or_text, XmSTRING_DEFAULT_CHARSET, &citem ) )
			    {
			      sprintf ( value_string, "%s", citem );

			      //value checker ... 111565
			      const char * there = gdttree->read_string( iindex, property_number);
			      if (there)
				{
				  if (strcmp(there, value_string ) == 0)
				    {
				      if (citem) XtFree(citem);
				      return; // no change, leave it alone!
				    }
				}
			      mycontrol->set_value ( value_string ); // update known state
			      //  gdttree->write_string( iindex, property_number, (const char *)value_string );
			      gdttree->write_strings ( wr_handles, coren, property_number, (const char *)value_string );
			    }
			  if (citem) XtFree(citem);
			}
		      else if ( mycontrol->get_type() == ct_combo )
			{
			  XmComboBoxCallbackStruct *cbc = (XmComboBoxCallbackStruct *)call;
			  char *ditem = NULL;
			  if ( XmStringGetLtoR ( cbc->item_or_text, XmSTRING_DEFAULT_CHARSET, &ditem ) )
			    {
			      sprintf ( value_string, "%s", ditem );

			      //value checker ... 111565
			      const char * there = gdttree->read_string( iindex, property_number);
			      if (there)
				{
				  if (strcmp(there, value_string ) == 0)
				    {
				      if (ditem) XtFree(ditem);
				      return; // no change, leave it alone!
				    }
				}
			      mycontrol->set_value ( value_string ); // update known state
			      //  gdttree->write_string( iindex, property_number, (const char *)value_string );
			      gdttree->write_strings ( wr_handles, coren, property_number, (const char *)value_string );
			    }
			  if (ditem) XtFree(ditem);
			}
		      else if ( mycontrol->get_type() == ct_list )
			{
			  XmListCallbackStruct *lcb = (XmListCallbackStruct *)call;
			  char *item = NULL;
			  if ( XmStringGetLtoR ( lcb->item, XmSTRING_DEFAULT_CHARSET, &item ) )
			    {
			      sprintf ( value_string, "%s", item );
			      //value checker ... 111565
			      const char * there = gdttree->read_string( iindex, property_number);
			      if (there)
				{
				  if (strcmp(there, value_string ) == 0)
				    {
				      if (item) XtFree(item);
				      return; // no change, leave it alone!
				    }
				}
			      mycontrol->set_value ( value_string ); // update known state
			      // gdttree->write_string( iindex, property_number, (const char *)value_string );
			      gdttree->write_strings ( wr_handles, coren, property_number, (const char *)value_string );
			    }
			  if (item) XtFree(item);
			}
		      else if ( mycontrol->get_type() == ct_spinbox || mycontrol->get_type() == ct_spintext )
			{
			  XmSpinBoxCallbackStruct *sbcb = (XmSpinBoxCallbackStruct*)call;
			  char *string = NULL;
			  if ( XmStringGetLtoR ( sbcb->value, XmSTRING_DEFAULT_CHARSET, &string ) )
			    {
			      sprintf ( value_string, "%s", string );
			      //value checker ... 111565
			      const char * there = gdttree->read_string( iindex, property_number);
			      if (there)
				{
				  if (strcmp(there, value_string ) == 0)
				    {
				      if (string) XtFree(string);
				      return; // no change, leave it alone!
				    }
				}
			      mycontrol->set_value ( value_string ); // update known state
			      //  gdttree->write_string( iindex, property_number, (const char *)value_string );
			      gdttree->write_strings ( wr_handles, coren, property_number, (const char *)value_string );
			    }
			  if (string) XtFree ( string );
			}
		      else if ( mycontrol->get_type() == ct_text ) // XmTextField
			{
			  XmAnyCallbackStruct *tcb = ( XmAnyCallbackStruct*)call;
			  char *text = XmTextFieldGetString(widget);
			  //value checker ... 111565
			  const char * there = gdttree->read_string( iindex, property_number);
			  if (there && text)
			    {
			      if (strcmp(there, text ) == 0)
				{
				  if (text) XtFree(text);
				  return; // no change, leave it alone!
				}
			    }
			  mycontrol->set_value ( text ); // update known state
			  //  gdttree->write_string( iindex, property_number, (const char *)text );
			  gdttree->write_strings ( wr_handles, coren, property_number, (const char *)text );
			  if (text) XtFree (text);
			}
		    }
		}

	      // property check it too, genius
	      GDTPropertyRef *cxp = core->GetProperty ( property_number );
	      if( cxp && cxp->getChecked())
		{
		  cxp->change_property_check( target_guid ); // tag guid for TEH property as changed
		  EVO_GDT *gdtn =(EVO_GDT *)core->GetParent();
		  if(gdtn)
		    {
		      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
				 "block_document::widget_callback (%s) doing property check ... guid%d, dirty=%s ",
				 widget?XtName(widget):"NULL", target_guid, cxp->getDirty()?"T":"F" );

		      gdtn->set_execute_command( GDT_EXEC_CHECK_PROPERTY, target_guid, 0 );
		      EV_Command ( EXEC_GDTTOOL, *gdtn ); // 3rd

		      instr->update_gdt_display(); // recache_gdt(); // Boom, boom, out go the lights.
		    }
		}
	    }

	  // do immediate apply mode
	  if( instr->get_apply_immediate() > 0 )
	    do_decoupled_apply();

	}
      bdoc->refresh_controls();
    }
}

// assume conditions in the GDTPropertySet have
// changed, go figure out what it is.
void block_document::refresh_controls( int check_for_change ) // check_for_change
{
    TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
               "block_document::refresh_controls (%d) instrument = 0x%X, c = %x",
               check_for_change, instrument, controls );
    gdt_tree_house *gdttree = NULL;
    EVO_GDT *parent = NULL;
    EV_GDTCore *core = NULL;
    int target_guid = -1, iindex = -1;
    //  gdt_tree_node *tn = NULL;

    if( instrument ) // get the selected diagram context information
    {
        gdttree = instrument->get_gdtobject(); // get flattened core-pin database
        if( gdttree )
        {
            SharedMemory::lock shmLock; // get semaphore
            parent = gdttree->get_object();
            if( parent ) // get the row which is selected ...
            {
                target_guid = parent->get_diagram_pin();
                core = parent->GetGDT ( parent->get_diagram_core() ); // get the row which is selected
                iindex = gdttree->guid_to_iindex (target_guid, core); // identify tree iindex (used to read strings)
                TR_DEBUG7( OPERATOR_TOOL, BIT_13,0,
                           "block_document::refresh_controls() diagram(guid%d,core%d) guid%d, iindex=%d, gstr=%s, istr=%s, core=%s",
			   target_guid, parent->get_diagram_core(),
                           target_guid,
                           iindex,
                           core?core->GuidToString (target_guid):"NULL",
                           core?core->GuidToString ( gdttree->iindex_to_guid(iindex)):"NULL",
			   core?core->GetTypeName():"NULL" );
                // tn = gdttree->find_core_element ( core, target_guid );
            }
        }
    }

    if(core) // do block diagram tag actions 111565
    {
        GDTGTagRef* taggie = NULL;
        int nn=0, numtags = core->NumGtags(), do_render = 0;
        TR_DEBUG2( OPERATOR_TOOL, BIT_13,0,
                   "block_document::refresh_controls (%d) numtags = %d",
                   check_for_change, numtags );
        if( numtags > 0 ) // go to work...
        {
            picture_list *pxl = get_pictures();
            dc_picture* px = NULL;
            int mm = 0, maxp = 0 ;
            if(pxl)  maxp = pxl->get_last()+1;
            for( nn=0; nn<numtags; nn++)
            {
                taggie = core->GetGtag (nn);
                if( taggie && pxl )
                {
                    for( mm=0; mm<maxp; mm++)
                    {
                        px = pxl->get_picture(mm);
                        if( px )
                        {
                            do_render = 0;
                            if(taggie->get_color() > -1 )
                            {
                                px->change_group_color ( taggie->get_name(), taggie->get_color() );
                                do_render = 1;
                            }
                            if(taggie->get_visible() > -1 )
                            {
                                px->change_group_visible (taggie->get_name(), taggie->get_visible() );
                                if(taggie->get_visible() == 0 ) do_render |=2;
                                do_render = 1;
                            }
                        }
                    }
                }
            }
// 	  if ( (do_render & 2) &&  get_canvas() )
// 	    XClearWindow ( XtDisplay(get_canvas()), XtWindow(get_canvas()));
// 	  if (do_render)
// 	    redraw_graphics();
            if( get_canvas() ) // 111980 - thinking too much, just do it.
            {
                XClearWindow ( XtDisplay(get_canvas()), XtWindow(get_canvas()));
                redraw_graphics();
            }
        }
    }

    if( gdttree && core && controls && controls->get_last() >= 0 )
    {
        SharedMemory::lock shmLock; // get semaphore

        int sentinel = target_guid; // sentinal is the one pinid

        // that is selected to receive the data from the block diagram.
        // it is calculated by the offset from the target_guid - header row
        // for this core...

        TR_DEBUG5( OPERATOR_TOOL, BIT_23, 0,
                   "block_document::refresh_controls (%d) for iindex %d, guid%d %s in %s",
                   check_for_change, iindex, target_guid, core->GuidToString(target_guid), core->GetTypeName() );

        control *conx = NULL;
        int propn=0, nump = core->NumProperties();
        int custome = -1;

        for( propn=0; propn<nump; propn++)
        {
            GDTPropertyRef *cxp = core->GetProperty (propn);
            if( cxp )
            {
                //fprintf ( stderr, "CXProperty[%d] %s ", propn, cxp->GetName() );
                conx = controls->find_control ( cxp->GetName() );
		TR_DEBUG3( OPERATOR_TOOL, BIT_10, 0,
			   "block_document::refresh_controls() view property[%d] `%s` control `%s`",
			   propn, EV_NS(cxp->GetName()), conx? EV_NS(conx->get_name()) : "NULL"  );
                if(conx)
                {
                    /** 112919 implement tooltip behavior...
                       1. Set the tooltip given in the xml if the EVD_GDTProperty
                       constructor is passed a NULL tooltip.
                       2. If the EVD_GDTProperty constructor is passed a non-NULL
                       tooltip, use the passed tooltip.
                       3.	If the EVD_GDTProperty constructor is passed a NULL tooltip
                       and there is no tooltip in the xml file, use the property name.
                       4. Note for operation and link pushbuttons, these can only get
                       tooltips from the name of the operation/link or from the
                       block diagram, they are not dynamically adjustable from the GDT.
                    */
                    if( cxp->GetToolTip() && strlen(cxp->GetToolTip()) > 0 ) // gdt provides tooltip
                    {
                        AddGdtTip ( conx->get_control(), cxp->GetToolTip() );
                        TR_DEBUG3( OPERATOR_TOOL, BIT_10, 0,
                                   "block_document::refresh_controls() property `%s` control `%s` gets tip `%s` from GDT",
                                   EV_NS(cxp->GetName()), EV_NS(conx->get_name()),  EV_NS(cxp->GetToolTip()) );
                    }
                    else if( conx->get_tooltip() && strlen( conx->get_tooltip() ) > 0 ) // else xml provides tooltip
                    {
                        AddGdtTip ( conx->get_control(), conx->get_tooltip() );
                        TR_DEBUG3( OPERATOR_TOOL, BIT_10, 0,
                                   "block_document::refresh_controls() property `%s` control `%s` gets tip `%s` from DIAGRAM",
                                   EV_NS(cxp->GetName()), EV_NS(conx->get_name()),  EV_NS(conx->get_tooltip()) );
                    }
                    else
                    {
                        AddGdtTip ( conx->get_control(), cxp->GetName() ); // else it is the property name
                        TR_DEBUG3( OPERATOR_TOOL, BIT_10, 0,
                                   "block_document::refresh_controls() property `%s` control `%s` uses `%s` NAME",
                                   EV_NS(cxp->GetName()), EV_NS(conx->get_name()),  EV_NS(cxp->GetName()) );
                    }
                    
                    char string[1024];
                    memset( string, 0, sizeof(string));
                    int oldfshade = EVM_FGSHADE_DEFAULT, oldbshade = EVM_BGSHADE_DEFAULT;
                    int fshade = EVM_FGSHADE_DEFAULT, bshade = EVM_BGSHADE_DEFAULT;
                    oldfshade = conx->get_shade(0);
                    oldbshade = conx->get_shade(1);

		    TR_DEBUG8( OPERATOR_TOOL, BIT_4, 0,
 "block_document::refresh_controls() property[%d] `%s` control `%s` editable[%s] frozen[%s] guid%d oldshades[%d,%d]",
			       propn, EV_NS(cxp->GetName()), EV_NS(conx->get_name()),
			       cxp->getEditable()? "true":"false",
			       instrument->get_frozen()? "true":"false",
			       target_guid, oldfshade, oldbshade );

                    if( !cxp->getEditable() || instrument->get_frozen() ) // is it read only? OR frozen123169
                        bshade = EVM_BGSHADE_READONLY;
                    else
                    {
		      GDTPinId *corepin = core->GuidToPin(target_guid);
		      if (corepin) //126603 fix crash in refresh_controls?
			{
			  if( core->GuidToPin(target_guid)->IsGroup()
			      || core->GuidToPin(target_guid)->IsPin() ) //if its a group or pin, check the leaves
			    {
			      int num = 0;
			      VIntArray ahandles (INVALID_GUID); // array of guids to process
			      core->GetEditableGuids( target_guid, ahandles );
			      if( cxp->get_any_applies ( ahandles, &num ) )
                                bshade = EVM_BGSHADE_APPLY;

 // if there is a v1..v2 string, flag it as non-uniform, hack for now... needs a real api because the hack is expensive
 // ask ian if this is the correct coloring behavior.
			      if( gdttree->read_string(iindex, propn) && strstr(gdttree->read_string(iindex, propn), ".." ))
                                fshade = EVM_FGSHADE_UNIFORM;

			      // can these have errors ?

			    }
			  else
			    { // its a psr or instrument these beahe different...
			      if( cxp->get_property_applied(target_guid) > 0 )  // are we applied to HW?
                                bshade = EVM_BGSHADE_APPLY;

			      if( core->SiteDataUniform(target_guid, propn ) == False ) // site data same?
                                fshade = EVM_FGSHADE_UNIFORM;
			      // else if ( !cxp->IsStoredInState () ) // different than stored state?
			      //   fshade = EVM_FGSHADE_STORED;

			      if( cxp->get_property_valid(target_guid) == 0 ) // bad edit value
                                bshade = EVM_BGSHADE_ERROR;
			      // not handling these yet
			      // else if ( !cxp->IsSetable() ) // only returns values
			      //   bshade = EVM_BGSHADE_READONLY;
			    }
			}
                    }

                    if( check_for_change )
                    {
                        if( oldfshade != fshade || oldbshade != bshade )
                            conx->set_shade ( fshade, bshade );
                    }
                    else conx->set_shade ( fshade, bshade );

                    GDT_PROPERTY_TYPE rtype = cxp->GetType();
                    switch(rtype)
                    {
                        case GDT_PROPERTY_TYPE_CHAR :
                        case GDT_PROPERTY_TYPE_UCHAR :
                        case GDT_PROPERTY_TYPE_SHORT :
                        case GDT_PROPERTY_TYPE_USHORT :
                        case GDT_PROPERTY_TYPE_INT :
                        case GDT_PROPERTY_TYPE_UINT :
                            // sprintf ( string, "%s", cxp->get_any_string(target_guid)
                            //     ?cxp->get_any_string(target_guid):"");
                            sprintf ( string, "%s", gdttree->read_string(iindex, propn) //117084 get realer strings
                                      ? gdttree->read_string(iindex, propn) :"");

                            if(conx->get_type() == ct_custom )
                            { // we need to fix the custom_state value
//HELP if its a pin or pingroup, take the 1st if v1..v2 ?
                                custome = atoi(string);
                            }
                            else custome = -1;

                            if( check_for_change )
                            {
                                if( strcmp ( string, conx->get_value()?conx->get_value():"" ) != 0 )
                                    conx->set_value ( string, 1, custome );
                            }
                            else conx->set_value ( string, 1, custome );
                            TR_DEBUG3( OPERATOR_TOOL, BIT_23, 0,
                                       "block_document::refresh_controls () guid%d, prop[%d] string = %s",
                                       target_guid, propn, string );
                            break;
                        case GDT_PROPERTY_TYPE_FLOAT :    // do unit string and feng precision processing
                        case GDT_PROPERTY_TYPE_DOUBLE :
                            // sprintf ( string, "%s %s",
                            //    cxp->get_any_string(target_guid)
                            //    ?cxp->get_any_string(target_guid):"",
                            //    cxp->GetUnitString()?cxp->GetUnitString(): "" );

			  sprintf ( string, "%s", // %s",  127039 fix duplicate unit string in diagram
				    gdttree->read_string(iindex, propn)
				    ? gdttree->read_string(iindex, propn) :"" ); //,
			  // cxp->GetUnitString()?cxp->GetUnitString(): "" );

                            if( check_for_change )
                            {
                                if( strcmp ( string, conx->get_value()?conx->get_value():"" ) != 0 )
                                    conx->set_value ( string, 1 );
                            }
                            else conx->set_value ( string, 1 );
                            TR_DEBUG3( OPERATOR_TOOL, BIT_23, 0,
                                       "block_document::refresh_controls () guid%d, prop[%d] DF string = %s",
                                       target_guid, propn, string );
                            break;
                        case GDT_PROPERTY_TYPE_BOOLEAN :
                            if(gdttree->read_string(iindex, propn) )
                            {
                                TR_DEBUG3( OPERATOR_TOOL, BIT_23, 0,
                                           "block_document::refresh_controls () guid%d, prop[%d] start B string = %s",
                                           target_guid, propn, gdttree->read_string(iindex, propn) );
                                if( strcasecmp( gdttree->read_string(iindex, propn), "0" ) == 0 )
                                    sprintf ( string, "%s", "off" );
                                else if( strcasecmp( gdttree->read_string(iindex, propn),"false" ) == 0 )
                                    sprintf ( string, "%s", "off" );
                                else if( strcasecmp( gdttree->read_string(iindex, propn),"off" ) == 0 )
                                    sprintf ( string, "%s", "off" );
                                else
//HELP if its a pingroup,pin, look for v1..v2 and make it tristated
// if there is a v1..v2 string, flag it as non-uniform, hack for now... needs a real api because the hack is expensive
                                    if( strstr( gdttree->read_string(iindex, propn), ".." ) )
                                {
                                    sprintf ( string, "%s", "tri" );
                                }
                                else
                                    sprintf ( string, "%s", "on" );
                            }
                            else sprintf ( string, "%s", "off" );
                            if( check_for_change )
                            {
                                if( strcmp ( string, conx->get_value()?conx->get_value():"" ) != 0 )
                                    conx->set_value ( string, 1 );
                            }
                            else conx->set_value ( string, 1 );
                            TR_DEBUG3( OPERATOR_TOOL, BIT_23, 0,
                                       "block_document::refresh_controls () guid%d, prop[%d] B string = %s",
                                       target_guid, propn, string );
                            break;
                        case GDT_PROPERTY_TYPE_ENUM :
                            {
                                // get combocache ....
                                int which = gdttree->get_comboindex ( core->GetType(), propn, target_guid );
                                TR_DEBUG5( OPERATOR_TOOL, BIT_23, 0,
                                           "block_document::refresh_controls (%d) target = %d, sentinal = %d, prop = %d, enum lookup %d ",
                                           check_for_change, target_guid, sentinel, propn, which );
                                if( which > -1 )
                                {
                                    conx->set_strings ( gdttree->num_combolist(which),
                                                        gdttree->get_combolist(which) );
                                }

                                if(conx->get_type() == ct_custom )
                                { // we need to fix the custom_state value

                                  // find the index in the enum for the visible string
                                  // and tell me Val why the property cant provide
                                  // this service???
                                    int en = 0, emax = gdttree->num_combolist(which);
                                    for( en=0; en<emax; en++ )
                                    {
                                        if(gdttree->get_comboentry (which, en) && cxp->get_any_string(target_guid) ) // no crash code please
                                            if( strcmp ( gdttree->get_comboentry (which, en), cxp->get_any_string(target_guid) ) == 0 )
                                                custome = en;
                                    }
                                }
                                else custome = -1;
                                conx->set_value ( gdttree->read_string(iindex, propn), 1, custome );
                                TR_DEBUG3( OPERATOR_TOOL, BIT_23, 0,
                                           "block_document::refresh_controls () guid%d, prop[%d] E string = %s",
                                           target_guid, propn, gdttree->read_string(iindex, propn) );
                            }
                            break;
                        case GDT_PROPERTY_TYPE_STRING :
                            conx->set_value ( gdttree->read_string(iindex, propn), 1 );
                            TR_DEBUG3( OPERATOR_TOOL, BIT_23, 0,
                                       "block_document::refresh_controls () guid%d, prop[%d] S string = %s",
                                       target_guid, propn, gdttree->read_string(iindex, propn) );
                            break;
                        case GDT_PROPERTY_TYPE_TABLE: // 2007-12-06 117084  MEM
                            {
			        if(conx->get_type() == ct_table)
                                {
                                    int num_cols = cxp->get_table_cols(target_guid);
                                    int num_rows = cxp->get_table_rows(target_guid);

                                    conx->set_table(gdttree, iindex, propn, num_rows, num_cols);
				    TR_DEBUG4( OPERATOR_TOOL, BIT_23, 0,
					       "block_document::refresh_controls () guid%d, prop[%d] table = %dx%x",
					       target_guid, propn, num_rows, num_cols );
                                }
                            }
                            break;
                    }

                }
            }
        }
    }
}


void block_document::redraw_graphics()
{
  int nn = 0, maxp = 0;
  picture_list *pxl = get_pictures();
  dc_picture* px = NULL;
  if ( pxl )
    {
      maxp = pxl->get_last()+1;
      for ( nn=0; nn<maxp; nn++)
	{
	  px = pxl->get_picture(nn);
	  if ( px )
	    px->render ( get_canvas() );
	}
    }
}

void block_document::set_filename ( const char *str )  // 7-16-08 VG
{
  if (m_filename)
    delete [] m_filename;
  m_filename = NULL;
  if (str)
    {
      int len = strlen (str);
      m_filename = new char[len+1];
      strcpy ( m_filename, str );
    }
}

int block_document::compare_name ( const char *str )  // 7-16-08 VG
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_14,0, "block_document::compare_name (%s) with %s",
	     EV_NS(str), EV_NS(m_filename) );
  if ( m_filename == NULL ) return false;
  if ( str == NULL ) return false;
  if ( strcmp (m_filename, str) == 0 ) return true;
  return false;
}

void block_document::Zap()   // clear out all data and sit there.
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_13,0, "block_document::Zap()" );

  //  instrument = NULL; // everything goes! well, almost...

  m_diagram_gdt_type = 0; // erase gdt type

  if (controls)
      controls->Zap();

  if (pictures)
    {
      pictures->Zap();
      if ( canvas &&  XtWindow(canvas) )
	XClearWindow ( XtDisplay(canvas), XtWindow(canvas) );
    }
  if ( data )
    {
      delete data;
      data = new char_list( DIA_REVISION+1,132 );
    }
}




// Warning!
// because of the games we had to play with the column headers, be
// warned that the row indexes are off by 1 relative to the object indexes.
cSheet::cSheet()
  : SpreadsheetInterface(),
    instrument(NULL),
    m_orientation (XmHORIZONTAL),
    m_column_view(NULL),
    m_row_view(NULL),
    num_column_view(0),
    m_cache_table(NULL),
    m_cache_pins(NULL),  // wrapper to abstract pin/group/psr/instrument/headers into a lut.
    m_popup_menu(NULL),
    m_treeindex(0)
{
  SetDimensions ( 1, 20 ); // seed with a "fullish" row
  SetRowHeading( SH_NO_HEADING ); //SH_NUMBERED
  SetColHeading( SH_NO_HEADING );
  SetUndoList(&sheetUndoList);
  SetScrollRow(1); // lock 1st row and col
  SetScrollCol(2); //2= scroll at radio buttons

  m_column_view = new int[2]; // seed column view
  //  m_row_view = new int[2]; // seed column view
  num_column_view = 2;
  m_column_view[0]= 200;
  m_column_view[1]= 22;
//   m_row_view[0]=130;
//   m_row_view[1]=22;

  SetColMinWidth( m_column_view[0], True, 0, 0 );
  SetColMinWidth( m_column_view[1], True, 1, 1 );
  //  SetRowMinWidth( m_column_view[1], True, 1, 1 );

  sheetUndoList.RegisterUndoMenuItem(undoButton);
  sheetUndoList.RegisterRedoMenuItem(redoButton);

  /// need some mentoring to do these
  // m_cache_table = new CacheTable(COL_ORIENTATION);
  //m_cache_pins = new guidrow_list;

  TR_DEBUG0( OPERATOR_TOOL, BIT_16, 0, "cSheet::cSheet()" );
}

cSheet::~cSheet()
{
  sheetUndoList.Clear(); // clear undo list
  instrument = NULL;
  if (m_column_view) delete [] m_column_view;
  // if (m_row_view) delete [] m_row_view;
  m_column_view = NULL;
  num_column_view = 0;
  if (m_popup_menu )
    {
      delete m_popup_menu;
      m_popup_menu  = NULL;
    }
  if (m_cache_table)
    {
      delete m_cache_table;
      m_cache_table = NULL;
    }
  if (m_cache_pins)
    {
      delete m_cache_pins;
      m_cache_pins = NULL;
    }
}

// this is unusual, but row 0 is locked for scroll, and under
// this condition, it will not update normally.
void cSheet::scroll_updater( Widget, XtPointer client, XtPointer )
{
  cSheet *mysheet = (cSheet *)client;
  // tell it to redraw row 0.
  mysheet->RedrawCells( 0, 0, 0, mysheet->NCols() );
}

void cSheet::add_row0_updater()
{
  Widget v_scrollBar = NULL;
  XtVaGetValues ( GetWidget(), spreadsheetNvScrollBar, &v_scrollBar, NULL );
  if (v_scrollBar)
    {
      XtAddCallback(v_scrollBar, XmNdragCallback, scroll_updater, this);
      XtAddCallback(v_scrollBar, XmNvalueChangedCallback, scroll_updater, this);
      XtAddCallback(v_scrollBar, XmNpageIncrementCallback, scroll_updater, this);
      XtAddCallback(v_scrollBar, XmNpageDecrementCallback, scroll_updater, this);
    }
  //  fprintf ( stderr, "cSheet::GetWidget() = 0x%X v_scrollBar = 0x%X\n", GetWidget(), v_scrollBar );
}


void cSheet::clear_undo_list()
{
  sheetUndoList.Clear(); // clear undo list
}

void cSheet::Zap()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_16,0, "cSheet::Zap()" );
  clear_undo_list();

  capture_view(); // 112615 (done in 112919) cols resize to defaults

    //   int wanted_cols = 2, wanted_rows = 1, ss_rows = NRows(), ss_cols = NCols();
    //   if (wanted_rows > ss_rows) InsertRows(wanted_rows - ss_rows, 0, False);
    //   else if (ss_rows > wanted_rows)
    //     DeleteRows(ss_rows - wanted_rows, 0, False);
    //   if (wanted_cols > ss_cols) InsertCols(wanted_cols - ss_cols, 2, False);
    //   else if (ss_cols > wanted_cols)
    //     DeleteCols(ss_cols - wanted_cols, 2, False);
}


void cSheet::capture_view()   // 112919 manage column view
{
  int nn = 0, ss_cols = NCols();
  int *curColWidths = new int[ss_cols];

  GetColWidths( curColWidths, 0, ss_cols );

//   fprintf ( stderr, "ccv current[0,%d]=[", ss_cols );
//   for ( nn=0; nn<ss_cols; nn++)
//     fprintf ( stderr, "%d,", curColWidths[nn] );
//   fprintf ( stderr, "]\n" );

  // cache them in the column_view, num_column_view
  // which will only grow to save the largest number of
  // columns encountered.
  if ( ss_cols >= num_column_view ) // resize the view
    {
      int *tempcols = new int[ss_cols];
      for ( nn=0; nn<ss_cols; nn++)
	{
	  if (m_column_view) // we have old data
	    {
	      if (nn < num_column_view ) // copy range
		tempcols[nn] = m_column_view[nn];
	      else tempcols[nn] = 0; // else init
	    }
	  else tempcols[nn] = 0;
	}
      delete [] m_column_view;
      m_column_view = tempcols;
      num_column_view = ss_cols;
    }

  // overlay curColWidths
  //  fprintf ( stderr, "ccv copy=[" );
  for ( nn=0; nn<ss_cols; nn++)
    {
      // fprintf ( stderr, "%d<%d,", column_view[nn], curColWidths[nn] );
      m_column_view[nn] = curColWidths[nn];
    }
  //  fprintf ( stderr, "]\n" );
  delete [] curColWidths;
}

void cSheet::replay_view()
{
  int nn = 0, ss_cols = NCols();
  for ( nn=0; nn<num_column_view; nn++ )
    {
      if (m_column_view)
	{
	  if (nn < ss_cols)
	    SetColMinWidth( m_column_view[nn], True, nn, nn );
	}
    }
}

void cSheet::set_orientation (int orient )
{
  m_orientation = orient;
  resync_size();
}

int cSheet::get_orientation()
{
  return m_orientation;
}

// 144015 MEM helper function to return the treenode othat is currently
// selected in the tree
gdt_tree_node * cSheet::get_currently_set()
{
  if(instrument)
  {
    gdt_tree_house *gdttree = instrument->get_gdtobject();
    if ( gdttree )
    {
      return (gdt_tree_node*)gdttree->get_visible(m_treeindex);
    }
  }
  return NULL;
}

/*
 * FUNCTION:    ss2ds
 * PURPOSE:     Because the sheet has a tree and display radiobutton, we need to remove
 *              the extra rows (colums) to deal with it. This function allows us to make that
 *              conversion in one place.
 */
int cSheet::ss2ds( int ss_row )
{
    return ss_row-2;
}

/*
 * FUNCTION:    ds2ss
 * PURPOSE:     Because the sheet has a tree and display radiobutton, we need to add
 *              the extra row to deal with it. This function allows us to make that
 *              conversion in one place.
 */
int cSheet::ds2ss( int ds_row )
{
    return ds_row+2;
}


/*
 * FUNCTION:    resync_size
 * PURPOSE:     This function synchronizes the sizes of the column.
 */
void cSheet::resync_size()
{
  int ss_rows = 0, ss_cols = 0;

  if ( instrument)
    {
      int m_row_height = 0;
      int m_widget_height = 0;
      XtVaGetValues(GetWidget(), XmNheight, &m_widget_height, NULL );

      gdt_tree_house *gdttree = instrument->get_gdtobject();  // get flattened gdt object container
      if ( gdttree )
	{
	  gdttree->rebuild_visible();

	  int nn = 0;
	  int wanted_cols = 0; // add pin col and diagran select col
	  int wanted_rows = 0;

	  wanted_cols = GetNumOfDisplayCols(); // add pin col and diagran select col
	  wanted_rows = GetNumOfDisplayRows(); //get_max_visible();
	  ss_rows = NRows();
	  ss_cols = NCols(); // get the number of rows currently in the spreadsheet

	  TR_DEBUG6( OPERATOR_TOOL, BIT_13,0,
		     "cSheet::resync_size (0x%X) orient = %d, want = %d,%d, have = %d,%d",
		     instrument, m_orientation, wanted_rows, wanted_cols, ss_rows, ss_cols );

	  if ( wanted_rows > ss_rows )
	    {
	      InsertRows(wanted_rows - ss_rows, NRows()-1,
			 False, 0, NULL, True); // ad them at the end.
	      // fprintf(stderr, "insert %d \n", visible_rows - ss2ds(ss_rows));
	    }
	  // we have less visible rows than the number in the spreadsheet, so reduce
	  // the number of rows in the spreadsheet
	  else if ( ss_rows > wanted_rows )
	    {
	      if ( wanted_rows != 0 )
		{
		  DeleteRows( ss_rows - wanted_rows, 0, False, 0, NULL, True); // remove them from row 0?
		  // fprintf(stderr, "delete %d \n", ss2ds(ss_rows) - visible_rows);
		}
	    }

	  if ( wanted_cols > ss_cols )
	    {
	      InsertCols( wanted_cols - ss_cols, NCols()-1, False, 0, NULL, True );
	    }
	    else if ( ss_cols > wanted_cols )
	    {
	      if (wanted_cols != 0)
		DeleteCols( ss_cols - wanted_cols, 0, False, 0, NULL, True );
	    }

	  // do this here in phase 2?
	  //   if ( ss_rows > wanted_rows ) // if you have less pins than before, reset the
	  //     ScrollVertically (0); // vertical scroll position. 113011 ( done in 112919)

	  // make sure that we are at least as wide as the pane size
	  // -- gdt tree doesnt do this
	  //         if ( m_pane_width > m_text_length ) m_min_col_width = m_pane_width;
	  //         SetColMinWidth(m_min_col_width, False, 0, INT_MAX, True, True);
	}
    }

  ss_rows = NRows();
  ss_cols = NCols(); // get the number of rows currently in the spreadsheet
  TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
	     "cSheet::resync_size (0x%X) end have = %d,%d",
	     instrument, ss_rows, ss_cols );
}

int cSheet::get_scrolled_row()  // return row scroll position
{  // from  vobs/src/4gl_tools/utest_motif/tool_frames.cxx

  Widget v_scrollBar = NULL; // get vertical sb, ask it where it is
  if( m_orientation == XmHORIZONTAL)
    {
      XtVaGetValues ( GetWidget(), spreadsheetNvScrollBar, &v_scrollBar, NULL );
      if (v_scrollBar)// up/down
	{
	  int vs = 0;
	  XtVaGetValues ( v_scrollBar, XmNvalue, &vs, NULL);
	  return vs;
	}
    }
  else // vertical orientation
    {
      XtVaGetValues ( GetWidget(), spreadsheetNhScrollBar, &v_scrollBar, NULL );
      if (v_scrollBar)// up/down
	{
	  int vs = 0;
	  XtVaGetValues ( v_scrollBar, XmNvalue, &vs, NULL);
	  return vs;
	}
    }
  return 0;
}

int cSheet::get_guid_row ( guid wanted ) // returns a row that contains the offending guid
{
  if ( instrument ) // col should == sentinal resource, not just 1
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  int nn = 0;
	  gdt_tree_node *tn = NULL;
	  for ( nn=0; nn<gdttree->num_visible(); nn++)
	    {
	      tn = (gdt_tree_node *)gdttree->get_visible(nn);
	      if( tn && tn->get_handle() == wanted ) return nn;
	    }
	}
    }
  return -1; // not found
}

void cSheet::set_instrument ( generic_instrument *insx )
{
  instrument = insx;
  TR_DEBUG1( OPERATOR_TOOL, BIT_16,0, "cSheet::set_instrument (0x%X)", insx );
  if (instrument)
    {
      ///    make_table(); // wipe out cache table and recreate in a lazy way

      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  capture_view();  // this saves the current column widths (historically)
// 	  SetColMinWidth( 22, True, 1, 1 );
// 	  SetColMinWidth( 130, True, 2, NCols() );
	  resync_size();

	  replay_view(); // this puts back the column(or row, depending on orientation) size settings.
	  // if ( m_orientation == XmHORIZONTAL ) // properties go across, pins go down
	  // {
	  //   if ( ss_rows > wanted_rows ) // if you have less pins than before, reset the
	  //     ScrollVertically (0); // vertical scroll position. 113011 ( done in 112919)
	  // }

	  clear_undo_list();
	//  m_treeindex = -1; // recache on object load  // 144015 MEM
	}
      RedrawAll();
    }
}

// const char* cSheet::to_sheet_check ( const char *str ) // converts "0","1", other strings to "on", "off"
// {
//   TR_DEBUG1( OPERATOR_TOOL, BIT_16,0, "cSheet::to_sheet_check (%s)", EV_NS(str) );
//   if ( str == NULL ) return "off";
//   else if ( strlen(str) == 1 && strcmp( "0", str ) == 0 ) return "off";
//   else if ( strlen(str) == 1 && strcmp( "1", str ) == 0 ) return "on";
//   else if ( strlen(str) > 1 && strstr( "1", str ) != NULL ) return "on";
//   else return "on";
// }

Boolean cSheet::StoreCellText(int ss_row, int ss_col, const char *str, Boolean, SHUndoEvent* undoEvent)
{
  TR_DEBUG4( OPERATOR_TOOL, BIT_16,0, "cSheet::StoreCellText (%d,%d,%s) instrument=0x%X",
	     ss_row, ss_col, EV_NS(str), instrument );
  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }

  if ( instrument ) // col should == sentinal resource, not just 1
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
 	  gdt_tree_node *tn = (gdt_tree_node *)gdttree->get_visible(dim0);
	  TR_DEBUG5( OPERATOR_TOOL, BIT_18,0,  "cSheet::StoreCellText(%d,%d) tn 0x%X core 0x%X guid%d ",
		     dim0, dim1, tn, tn ? tn->get_core() : 0, tn ? tn->get_handle() : -1 );
	  if(tn)
	    {
	      int nn = 0;
	      int propnum = dim1-2; // get property number
	      EVO_GDT *gdt = instrument->get_gdt();
	      EV_GDTCore *core = tn->get_core();
	      GDTPinId *pinid = tn->get_pinid();
	      if (gdt && pinid && core )
		{
		  int coren = gdt->WhichGDT(core);
		  int current_core = gdt->get_diagram_core();
		  if(propnum == -2)
		    {
		      // 115015 2007-08-31 MEM if we're replacing a pin, then
		      // find the core and row associated w/ the selected cell.
		      int row = tn->get_row();
		      if (gdt)
			{
 			  guid current_guid = gdt->get_diagram_pin();
			  if(str && *str)
			    {
			      TR_DEBUG6( OPERATOR_TOOL, BIT_18,0,  "cSheet::StoreCellText(%d,%d) %s guid%d, cref %d row %d",
					 dim0, dim1, str, tn->get_handle(), coren, row  );
			      if (row > -1) // its not a PSR
				{
				  instrument->set_pingroup( str, coren, row);

				  // we cannot allow an undo or redo record to be created for this
				  // command. That is because the record will be deleted when update_gdt_display
				  // clears the undo list. Unfortunately, during an undo, we will running the
				  // record's Apply member and we don't recover well from deleting ourselves.
				  if(undoEvent)
				    {
				      undoEvent->SetDone(True);
				    }
				  // we need to recache the gdt tree before we can determine
				  // what is the currently set diagram row.
				  instrument->update_gdt_display();

				  // if we are on the same core and we can no longer find our pin,
				  // then go to the next
				  if (current_core == coren &&
				      gdttree->find_indexed( core, (int)current_guid ) < 0)
				    {
				      next_diagram();
				    }
				}
			    }
			  else
			    {
			        if( row != -1 )
			        {
			            // Delete pingroup
			            core->DeleteRow(row);
			        }
			        else
			        {
			            // Remove pin from pingroup 127530 2010-01-22

			            // Get pin name to remove
			            char* text = FetchCellText( ss_row, ss_col, true, true );
			            int pinRemNameLen = strlen( text );
			            char* pinRemName = new char[pinRemNameLen+1];
			            strcpy( pinRemName, text );

			            // Get pin's pingroup name
			            int parRow = ss_row-1;
			            while( parRow )
			            {
			                gdt_tree_node *tnp = (gdt_tree_node *)gdttree->get_visible( parRow );
			                if( tnp->get_row() != -1 )
			                    break;

			                parRow--;
			            }
			            text = FetchCellText( parRow, ss_col, true, true );

			            // Construct new pingroup name without pin to remove
			            int pinGrpNameLen = strlen( text );
			            char* pinGrpName = new char[pinGrpNameLen+pinRemNameLen+2];
			            strcpy( pinGrpName, text );
			            pinGrpName[pinGrpNameLen] = '-';
			            strcpy( pinGrpName + pinGrpNameLen + 1, pinRemName );

			            // Replace old pingroup with new one
			            StoreCellText( parRow, ss_col, pinGrpName, true, undoEvent);

			            delete[] pinRemName;
			            delete[] pinGrpName;
			        }
			      // we cannot allow an undo or redo record to be created for this
			      // command. That is because the record will be deleted when update_gdt_display
			      // clears the undo list. Unfortunately, during an undo, we will running the
			      // record's Apply member and we don't recover well from deleting ourselves.
			      if(undoEvent)
				{
				  undoEvent->SetDone(True);
				}
			      instrument->update_gdt_display();

			      // we've wiped this out so move on.
			      if (coren == current_core)
				{
				  next_diagram();
				}
			    }

			  // do immediate apply mode
			  if( instrument->get_apply_immediate() > 0 )
                            do_decoupled_apply(); // instrument->do_apply();
			}
		    }
		  else if ( propnum >= 0 ) // we are writing to a valid property
		    {
		      SharedMemory::lock shmLock; // get semaphore

		      // collect the guids to write to, we get this information from tm + all sites button
		      VIntArray wr_handles (INVALID_GUID);  // array of guids to write to
		      if( instrument->get_all_sites()  // do all sites
			  || tn->get_pinid()->IsInstrument() )// or instruments 116296
			core->GetActiveGuids( tn->get_handle(), wr_handles ); //116394 GetEditableGuids
		      else  // only do displayable site
			core->GetShownGuids( tn->get_handle(), wr_handles ); //116394 GetSiteGuids, EV_CURTP->GetDisplayableSite() );

		      if (wr_handles.LargestDefined() == -1 ) // thats bad...
			{
			  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
				     "cSheet::StoreCellText(%d,%d) *** NO WRITE HANDLES for guid%d *** ",
				     dim0, dim1, tn->get_handle() );
			}
		      else // report whats we got, if BIT_18 is on...
			{
			  for( nn=0; nn<wr_handles.LargestDefined()+1; nn++ )
			    TR_DEBUG5( OPERATOR_TOOL, BIT_18,0,
				       "cSheet::StoreCellText %s wr_handles[%d] = guid%d %s for string `%s`",
				       instrument->get_all_sites()?"ALL sites":"DISPLAYABLE site",
				       nn, wr_handles[nn], core->GuidToString(wr_handles[nn]), str );
			}

		      gdttree->write_strings ( wr_handles, coren, propnum, str );

		      GDTPropertyRef *cxp = tn->get_core()->GetProperty (propnum);
		      if( cxp && cxp->getChecked())
			{
			  cxp->change_property_check( tn->get_handle() ); // tag guid for TEH property as changed
			  EVO_GDT *gdtn =(EVO_GDT *)core->GetParent();
			  if(gdtn)
			    {
			      TR_DEBUG5( OPERATOR_TOOL, BIT_29,0,
					 "gdt_proxy_data::set_cell_strings(%d,%d)=%s ... doing property check ... guid%d, dirty=%s",
					 dim0, dim1, EV_NS(str), tn->get_handle(), cxp->getDirty()?"T":"F" );
			      // apply_interlock++;  // dont allow an apply to happen here...
			      gdtn->set_execute_command( GDT_EXEC_CHECK_PROPERTY, tn->get_handle(), 0 );
			      EV_Command ( EXEC_GDTTOOL, *gdtn ); // 3rd

			      // we cannot allow an undo or redo record to be created for this
			      // command. That is because the record will be deleted when update_gdt_display
			      // clears the undo list. Unfortunately, during an undo, we will running the
			      // record's Apply member and we don't recover well from deleting ourselves.
			      if(undoEvent)
				{
				  undoEvent->SetDone(True);
				}
			      instrument->update_gdt_display(); // recache_gdt(); // Boom, boom, out go the lights.
			    }
			}

		      RedrawCells( 0, ss_col, NRows(), ss_col );

		      // do immediate apply mode
		      if( instrument->get_apply_immediate() > 0 )
			do_decoupled_apply(); // instrument->do_apply();

		    }
		}
	    }
	}
    }
  return True;
}

char *cSheet::FetchCellText(int ss_row, int ss_col, Boolean , Boolean )
{
  int sr = get_scrolled_row();
  TR_DEBUG4( OPERATOR_TOOL, BIT_16,0, "cSheet::FetchCellText (%d,%d) instrument=0x%X, scrollrow = %d",
	     ss_row, ss_col, instrument, sr );

  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }
  if ( instrument )
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  gdt_tree_node *tn=NULL;

	  // handle the row 0 header echo feature ahead of the
	  // proxy string extraction, sinc the proxy dont care
	  // if the sheet is scrolled or not.
	  if ( sr > 0 && dim0 == 0 && dim1 > 1 )
	    {
	      // find the core at the scrolled row
	      tn = (gdt_tree_node *)gdttree->get_visible(sr);
	      if (tn && tn->get_core() )
		{  // get the property names for the columns
		  SharedMemory::lock shmLock; // get semaphore
		  return SHStrDup( tn->get_core()->GetPropertyName(dim1-2));
		}
	    }
	  // else fall thru

 	  tn = (gdt_tree_node *)gdttree->get_visible(dim0);
	  return SHStrDup( gdttree->read_string ( tn, dim1-2 ) ); // read from proxy
	}
    }
  return SHStrDup( "" );
}

void cSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_17,0, "cSheet::FetchCellStyle (%d,%d) instrument=0x%X ",
	     ss_row, ss_col, instrument);

  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }

  if ( dim0 < 0 || dim1 < 0 )  // core avoidance
    return;

  gdt_tree_house *gdttree = NULL;
  gdt_tree_node *tn = NULL;
  guid handle = INVALID_GUID;
  if ( instrument )
    {
      gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  tn = (gdt_tree_node *)gdttree->get_visible(dim0);
	  if(tn)
	    handle = tn->get_handle();
	}
    }

  if ( dim0 == 0 )  // dim0 is the guid (pin) dimension, dim1 is the property dimension
    {
      if ( dim1 == 0 ) // make the m radio buttons for pgs, pins and PRS
	{
	  //  style->baseStyle = SH_STY_GRAPHIC;
	  style->baseStyle = SH_STY_MIXED;
	  style->changeTextLocation( LEVEL_QUANTA + LEVEL_QUANTA + 6, 0, 0, 0);
	  return;
	}
      else
      if ( get_scrolled_row() > 0 ) // get the scroll position ... not dim0 1 (apparently)
	style->baseStyle = SH_STY_COL_HEADING;

      // style->changeBaseStyle(SH_STY_READ_ONLY);
      // style->changeBackground(evm_color_ro);

      ////RedrawCells( 0, 0, 1, NCols() );  // force a redraw of the 1st 2 rows ohhh no, feedback loop...

      return;
    }

 if ( dim1 == 0 )  // make the tree
    {
      if ( instrument && gdttree && tn )
	{
	  if ( handle == INVALID_GUID ) // this is a heading row
	    {
	      style->baseStyle = SH_STY_COL_HEADING;
	      style->changeTextLocation( LEVEL_QUANTA + ( LEVEL_QUANTA * tn->get_level()) + 6 /* left */,
					 0 /* top */, 0 /* right */, 0 /* bottom */);
	      return;
	    }
	  if ( tn->get_row() < 0 ) // this is part of the tree branches
	    {
	      // style->changeBaseStyle(SH_STY_READ_ONLY);
	      style->changeBackground(evm_color_ro);
	    }
	  style->baseStyle = SH_STY_MIXED;
	  style->changeTextLocation( LEVEL_QUANTA + ( LEVEL_QUANTA * tn->get_level()) + 6 /* left */,
				     0 /* top */, 0 /* right */, 0 /* bottom */);
	  return;
	}

    }

 if ( dim1 == 1 ) // make the m radio buttons for pgs, pins and PRS
   {
     if ( instrument && gdttree && tn )
       {
	 if ( handle == INVALID_GUID )
	   {
	     style->baseStyle = SH_STY_COL_HEADING;
	     return;
	   }
	 else  // this turns off the diagram select buttons for groups and pins
 	   if ( tn->get_pinid() && ( // tn->get_pinid()->IsGroup()
 				     // || tn->get_pinid()->IsPin()
 				     // ||
				     tn->get_pinid()->IsAlien()))
	     {
	       style->changeBaseStyle(SH_STY_READ_ONLY);
	       return;
	     }
       }
     style->baseStyle = SH_STY_GRAPHIC;
     return;
   }

 if ( instrument && gdttree && tn )
   {
     // compute the gdt_tree_node for this R,C position
     EV_GDTCore *core = tn->get_core();
     GDTPinId *pinid = NULL;
     int propnum = dim1 - 2;               // return orientation sensitive property number
     GDT_PROPERTY_TYPE rtype = GDT_PROPERTY_TYPE_NULL;
     GDTPropertyRef *cxp = NULL;

     if ( core && propnum >= 0 )
       {
	 SharedMemory::lock shmLock; // get semaphore
	 cxp = core->GetProperty (propnum);
	 if (cxp)
	   rtype = cxp->GetType();

	 pinid = core->GuidToPin( handle );
	 if (pinid)
	   {
	     if ( pinid->IsAlien() ) // exception for alien pins, ie mixed resources on a pin
	       {
		 style->changeBaseStyle(SH_STY_READ_ONLY);
		 style->changeBackground(evm_color_alien );
		 return;
	       }
	     else if ( pinid->GetSiteStatus() >= GDT_SITE_UNLOADED ) // unloaded, other
	       {
		 style->changeBaseStyle(SH_STY_READ_ONLY);
		 style->changeBackground( evm_color_ro );
		 return;
	       }
	     else if ( pinid->GetSiteStatus() == GDT_SITE_DESELECTED ) // deselected site
	       {
		 style->changeBaseStyle(SH_STY_READ_ONLY);
		 style->changeBackground( evm_color_dsel );
		 return;
	       }
	     else if ( pinid->GetSiteStatus() == GDT_SITE_DEACTIVATED ) // deactivated
	       {
		 style->changeBaseStyle(SH_STY_READ_ONLY);
		 style->changeBackground(evm_color_unlod );
		 return;
	       }
	   }
       }

     if ( rtype == GDT_PROPERTY_TYPE_NULL
	  || handle == INVALID_GUID )
       {
	 style->baseStyle = SH_STY_COL_HEADING;
       }

      // && gdttree->get_cell_enum(dim0, dim1) >= 0 ) // array handling as a combobox
     else if ( rtype == GDT_PROPERTY_TYPE_ENUM )
       {
	 style->changeBaseStyle(SH_STY_COMBO_BOX);

	 int which = gdttree->get_comboindex ( tn->get_gdttype(), propnum, handle );
	 if ( which > -1 )
	   {
	     int cnum = gdttree->num_combolist(which); // how many elements
	     const char **clist = gdttree->get_combolist(which); // get the strings


	     TR_DEBUG5( OPERATOR_TOOL, BIT_16,0,
			"cSheet::FetchCellStyle (%d,%d) combo = %d, num%d, 0x%X ",
			dim0, dim1, which, cnum, clist );
	     style->changeChoiceList( clist, cnum, False ); // insert in spreadsheet
	   }


       }
     else if ( rtype == GDT_PROPERTY_TYPE_BOOLEAN )
       {
	 style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
       }

     // 	     else if ( rtype == GDT_PROPERTY_TYPE_ENUM )
     // 	       {
     // 		 style->changeBaseStyle(SH_STY_COMBO_BOX);
     // 		 int which = -1000; // gdttree->get_cell_enum(dim0, dim1); // which list of enums are we talking to
     // 		 TR_DEBUG3( OPERATOR_TOOL, BIT_16,0,
     // 			    "cSheet::FetchCellStyle (%d,%d) GDT_PROPERTY_TYPE_ENUM enum lookup = %d",
     // 			    dim0, dim1, which );
     // 		 if ( which > -1 )
     // 		   {
     // 		     int cnum = gdttree->num_combolist(which); // how many elements
     // 		     const char **clist = gdttree->get_combolist(which); // get the strings
     // 		     style->changeChoiceList( clist, cnum, False ); // insert in spreadsheet
     // 		   }
     // 	       }

     //  fprintf ( stderr, "cSheet::FetchCellStyle(%d,%d) core = 0x%x icol = %d\n",
     // 	   dim0, dim1,core, dim1-2  );

     if ( core && (handle > INVALID_GUID) && (dim1 >= 2) ) // if its not a title
       {
	 SharedMemory::lock shmLock; // get semaphore
	 if ( EV_CURTP->GetViewableSites().NumberOfSites() == 0 ) // 116394 display
	   {                           // for no shown sites is empty and read only.
	     style->changeBaseStyle(SH_STY_READ_ONLY);
	     style->changeBackground(evm_color_ro);
	   }
	 else
	   {
	     cxp = core->GetProperty (propnum);
	     if (cxp)
	       {
		 // fix cell foreground and background colors
		 if ( !cxp->IsEditable()|| instrument->get_frozen() ) // is it read only? or frozen 123169
		   style->changeBackground(evm_color_ro);
		 else
		   {
		     //if its a group or pin, check the leaves
		     if( pinid->IsGroup() || pinid->IsPin())
		       {
			 int num = 0;
			 VIntArray ahandles (INVALID_GUID); // array of guids to process
			 core->GetEditableGuids( handle, ahandles );
			 if ( cxp->get_any_applies ( ahandles, &num ) )
			   style->changeBackground(evm_color_app);
		       }
		     else
		       if ( cxp->get_property_applied(handle) > 0 ) // are we applied to HW?
			 style->changeBackground(evm_color_app);

		     if ( core->SiteDataUniform( handle, dim1-2 ) == False ) // site data same?
		       style->changeForeground(evm_color_uni);
		     // else if ( !cxp->IsStoredInState () ) // different than stored state?
		     //   style->changeForeground(evm_color_sts);

		     if ( cxp->get_property_valid(handle) == 0 ) // && dim1 == 1 ) // entry error dim1 should == sentinal column
		       ; ///@bug always set for groups,pins :( style->changeBackground(evm_color_err);
		       }
	       }
	     else // read only
	       {
		 style->changeBaseStyle(SH_STY_READ_ONLY);
		 style->changeBackground(evm_color_ro);
	       }
	   }
       }
   }
}

void cSheet::free_table()
{
  if (m_cache_table)
    {
      delete m_cache_table;
      m_cache_table = NULL;
    }
}

CacheTable *cSheet::make_table()
{
  free_table();
  m_cache_table = new CacheTable(COL_ORIENTATION);
  return m_cache_table;
}

CacheTable *cSheet::zap_table() // free then make the cache table
{
  if (m_cache_table)
    {
      m_cache_table->Zap();
    }
  return m_cache_table;
}

void cSheet::makeCell( int , int cellpropnum ) // create cells on demand
{
  if( instrument && m_cache_table && m_cache_pins)
    {
      CacheCellBuilder builder;
      const char *str = NULL;

      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
      guid myguid = INVALID_GUID;

gdt_tree_node *node = NULL;

      SharedMemory::lock shmLock;
      if (node) // build something valid
	{
	  myguid = node->get_handle();

	  // builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));
	  if ( myguid == INVALID_GUID ) // header -- do titles, etc
	    {

	      // stuff these into the m_header_table, which is indexed
	      // by gdt_type for dim0s and property numbers for columns
	      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));

	      int gdttype = (int) node->get_core()->GetType();

	      switch ( cellpropnum )
		{
		case 0 : // gdt type name
		  if ( node->get_core())
		    {
		      str = node->get_core()->GetTypeName();
		      builder.SetAttribute(ATTR_DISPLAY_STRING,
					   new StringAData( SHStrDup(str)));
		    }
		  break;
		case 1 : // radio button
		  str = "Diagram";
		  builder.SetAttribute(ATTR_DISPLAY_STRING,
				       new StringAData(SHStrDup("Diagram")));
		  break;
		default : // property names
		  str = node->get_core()->GetPropertyName(cellpropnum-2);
		  builder.SetAttribute(ATTR_DISPLAY_STRING,
				       new StringAData(SHStrDup(str)));
		  break;
		}

	      CacheCell *hcell = builder.MakeCacheCell();
	      if ( hcell )
		{
		  TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
			     "cSheet::MakeCell (%d,%d) cache string `%s`",
			      gdttype, cellpropnum, str?str:"NULL" );
		  if ( gdttype>= 0 && cellpropnum >= 0)
		    m_cache_table->SetCell( hcell, gdttype, cellpropnum);

		  return;
		}

	    }
	  else // get pin data this goes into the m_cachetable
	    {
	      switch ( cellpropnum )
		{
		case 0 : // pin name
		  if (node->get_core())
		    {
		      str = node->get_core()->GuidToString(myguid);
		      builder.SetAttribute(ATTR_DISPLAY_STRING,
					   new StringAData(SHStrDup(str)));
		    }
		  break;
		case 1 : // radio data
		  str = "0";
		  builder.SetAttribute(ATTR_DISPLAY_STRING,
				       new StringAData(SHStrDup("0")));
		  break;
		default : // property data
		  {
		    GDTPropertyRef *pref = node->get_core()->GetProperty(cellpropnum-2);
		    TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
			       "cSheet::MakeCell (%X,%d) pref = %X",
			       node, cellpropnum-2, pref );
		    if (pref)
		      {
			str = pref->get_any_string(myguid);
			builder.SetAttribute(ATTR_DISPLAY_STRING,
					     new StringAData(SHStrDup(str)));
		      }
		  }
		  break;
		}
	    }
	}
      else // headings and empties ?
	{
	  TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
		     "cSheet::MakeCell (%X,%d) unhandled ctab=%X",
		     node, cellpropnum,m_cache_table );
	}

      CacheCell *cell = builder.MakeCacheCell();
      if ( cell )
	{
	  TR_DEBUG3( OPERATOR_TOOL, BIT_13,0,
		     "cSheet::MakeCell (%d,%d) cache string `%s`",
		     myguid, cellpropnum, str?str:"NULL" );
	  if ( myguid >= 0 && cellpropnum >= 0)
	    m_cache_table->SetCell( cell, myguid, cellpropnum);
	}
    }
}

int cSheet::GetNumOfDisplayCols()
{
  if (instrument)
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();  // get flattened gdt object container
      if (gdttree)
 	{
 	  if ( m_orientation == XmHORIZONTAL ) // properties go across, pins go down
  	    return gdttree->get_max_properties()+2; // add pin col and diagran select col
 	  else
 	    return gdttree-> num_visible(); //get_max_visible();
  	}
    }
  return 0;
}

int cSheet::GetNumOfDisplayRows()
{
  if (instrument)
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();  // get flattened gdt object container
      if (gdttree)
	{
 	  if ( m_orientation == XmHORIZONTAL ) // properties go across, pins go down
 	    return gdttree->num_visible(); //get_max_visible();
 	  else
 	    return gdttree->get_max_properties()+2; // add pin col and diagran select col
   	}
    }
  return 0;
}

void cSheet::DrawCell(int ss_row, int ss_col)
{
  // if (ss_col != 0) return;
  TR_DEBUG2( OPERATOR_TOOL, BIT_16,0,
	     "cSheet::DrawCell (%d,%d)", ss_row,  ss_col );

  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }

  Widget wid = GetWidget();
  Display *display = XtDisplay(wid);
  Window window = XtWindow(wid);
  GC gc = GetGC(dim0, dim1, False);
  int /*width = 0,*/ height = 0;
  int left= 0, top=0, right=0, bottom=0, ox=0, oy = 0;

  if ( window == 0 ) return; // added to get rid of the BadWindow error messages -- didn't work

  Pixel bg=0, fg=0, ctlTop=0, ctlBottom=0;
  XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,
		spreadsheetNforegroundColor, &fg,
		spreadsheetNcontrolTopShadowColor, &ctlTop,
		spreadsheetNcontrolBottomShadowColor, &ctlBottom,
		NULL);

  if (dim1 == 0) // draw tree cells
    {
      GetCellLocation(dim0, dim1, left, top, right, bottom);
      //width = right - left;
      height = bottom - top;

      int what = TF_TREE_FOLDER_CLOSED;  // file, open folder, closed folder
      int level = 1; // level folder depth
      int h2 = 3, fd = -1; // font height, decent statistics, should get them somewhere...
      if (instrument)
	{
	  XSetLineAttributes ( display, gc, 0, LineSolid, CapProjecting, JoinMiter );

	  gdt_tree_house *gdttree = instrument->get_gdtobject();  // get flattened gdt object container
	  if ( gdttree )
	    {  // Get the tree node, genius...
	      tree_node *tnx = gdttree->get_visible( dim0 );
	      if ( tnx )
		{
		  level = tnx->get_level();
		  what = tnx->get_state();
		}
	      switch ( what )
		{ // folder marker selections
		case TF_TREE_FOLDER_NONE :  // ie - FILE
		  XSetForeground(display, gc, fg );
		  XDrawString(display, window, gc,
			      left + 4 + ( LEVEL_QUANTA * level ),
			      top + height - fd - 5,
			      ".", strlen("."));
		  break;
		case TF_TREE_FOLDER_CLOSED :  // folder closed
		  XSetForeground(display, gc, fg );
		  XDrawRectangle( display, window, gc,
				  left + (LEVEL_QUANTA * level) + 1,
				  bottom - LEVEL_QUANTA + h2,
				  LEVEL_QUANTA-2,
				  LEVEL_QUANTA-3 );
		  XDrawString( display, window, gc,
			       left + 4 + (LEVEL_QUANTA * level),
			       top + height - fd - 2,
			       "+", strlen("+"));
		  XDrawString( display, window, gc, //115106
			       left + 4 + (LEVEL_QUANTA * level)-1,
			       top + height - fd - 2,
			       "+", strlen("+"));
		  break;
		case TF_TREE_FOLDER_OPENED :  // folder open
		  XSetForeground(display, gc, fg );
		  XDrawRectangle( display, window, gc,
				  left + (LEVEL_QUANTA * level) + 1,
				  bottom - LEVEL_QUANTA + h2,
				  LEVEL_QUANTA-2,
				  LEVEL_QUANTA-3 );
		  XDrawString( display, window, gc,
			       left + 4 + (LEVEL_QUANTA * level),
			       top + height - fd - 2,
			       "-", strlen("-"));
		  break;
		default :
		  break;
		}
	    }
	}
    }

  if ( dim1 == 1 ) // draw radio button
    {
      if (!GetCellClipping(dim0, dim1, left, top, right, bottom)) return;

      // erase what's there -- doesnt take into account if its is selected...
      XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter );
      XSetForeground(display, gc, bg);
      XFillRectangle(display, window, gc, left, top, (right-left), (bottom-top));

      int start = 35;
      int end = 170;
      int radius = 7;

      // Drawing circles means to start at the top left corner.
      // so that we can be at the middle vertically, find the middle point
      // of the cell and then put the subtract radius of the circle so that
      // the middle of our circle will be at the middle of the cell.
      int adjusted_top = top + (bottom-top)/2 - radius;
      adjusted_top = adjusted_top < top ? top : adjusted_top;

      int cellvalue = 0;
      char *fct = FetchCellText ( dim0, dim1, False, False); // get copy of text value
      if ( fct )
	{
	  cellvalue = atoi ( fct );  // convert it to integer
	  delete [] fct;
	}

      if ( cellvalue > 0 )  //  if (pdd && modeMatch(mylene_mode, dim0))
	{
	  XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);

	  XSetForeground (display, gc, ctlTop ); // draw the full bottom
	  XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
		     adjusted_top,  radius*2, radius*2,  0, 360 * 64 );

	  XSetForeground (display, gc, ctlBottom ); // draw the upper hilite
	  XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
		     adjusted_top,  radius*2, radius*2, start* 64, end * 64 );

	  XSetForeground (display, gc, bg ); // draw the inner portion
	  XFillArc ( display, window, gc,  left + (right-left)/2 - 7,
		     adjusted_top+1,  11, 11,  0, 360 * 64 );

	  XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) ); // draw dot
	  XFillArc ( display, window, gc,  left + (right-left)/2-5,
		     adjusted_top+3,  8, 8,  0, 360 * 64 );
	}
      else
	{
	  XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);
	  XSetForeground (display, gc, ctlBottom ); // draw color
	  XFillArc ( display, window, gc,  left + (right-left)/2 - 8 ,
		     adjusted_top, radius*2, radius*2,  0, 360 * 64 );

	  XSetForeground (display, gc, ctlTop ); // draw outline
	  XFillArc ( display, window, gc,  left + (right-left)/2 - 8,
		     adjusted_top,  radius*2, radius*2, start* 64, end * 64 );

	  XSetForeground (display, gc, bg ); // draw outline
	  XFillArc ( display, window, gc,  left + (right-left)/2 - 7,
		     adjusted_top+1,  11, 11,  0, 360 * 64 );
	}
    }
}

void cSheet::fix_tab_names ( evm_tab_manager *nbook1, EV_GDTCore *next_core )
{
  if ( nbook1 )
    {
      int tab = 0;
      char dname[1024];
      memset( dname, 0, sizeof(dname));
      for( tab=1; tab< nbook1->num_tabs(); tab++)  // instrument tabs start at 1 ( 2 once the syntax tab comes along )
	{
	  // get the target row's core name
	  if (next_core)
	    {
	      SharedMemory::lock shmLock; // get semaphore

	      EVO_GDT *obj = (EVO_GDT *)next_core->GetParent();

	      if (tab > 1)  // 115248 name tabs, non primary only get gdt string
		{
		  if (next_core->GetLinkTab(tab-1))
		    sprintf ( dname, "%s", EV_NS( next_core->GetLinkTab(tab-1)) );
		  else // fallback, wasnt programmed
		    {
		      sprintf  ( dname, "%s", EV_NS( next_core->GetTypeName() ) );
		    }
		}
	      else
		{
		  // put pin on left
		  GDTPinId *pinx = next_core->GuidToPin( (guid)obj->get_diagram_pin() ); // 111933 GetPin
		  if ( pinx )
		    {
		      sprintf ( dname, "%s ", next_core->GuidToString( next_core->PinToGuid(pinx) ) );
		    }

		  // followed by the description
		  if (next_core->GetLinkTab(tab-1) )
		    strcat ( dname, next_core->GetLinkTab(tab-1) );
		  else //fallback, wasnt programmed
		    strcat ( dname, EV_NS( next_core->GetTypeName() ) );
		}
	    }
	  else // null object, prolly an error
	    sprintf ( dname, "%s  %d", "Block Diagram", tab );  //SPR 161389
	  nbook1->set_tab_name ( tab, dname );
	}
    }
}


Boolean cSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_16,0,
	     "cSheet::MouseEvent (%d,%d)", ss_row, ss_col);
  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }

  // have to deal with the setting of the radio buttons here
  switch ( event->type )
    {
    case ButtonPress:
      if ( event->xbutton.button == 1 )
	{
	  if (instrument)
	    {
	      gdt_tree_house *gdttree = instrument->get_gdtobject();  // get flattened gdt object container
	      if (gdttree)
		{
		  if ( dim1 == 0 ) // tree column
		    {
		      int left = 0, top = 0, right = 0, bottom = 0;
		      GetCellLocation( dim0, dim1, left, top, right, bottom );

		      if ( dim0 == 0 && dim1 == 0 ) // dont close the head of the tree
			{
			  // ensure that the folder is open ?
			  if ( gdttree->get_root_node() ) // root is always open!
			    {
			      gdttree->get_root_node()->set_state (TF_TREE_FOLDER_OPENED );
			    }
			}
		      else
			{
			  int didit = toggle_folder_state( dim0, left, event );
			  if ( didit >= 0 ) // do something profound?
			    {
			    }
			}
		      RedrawAll();
		    }

		  if ( dim1 == 1 ) // radio button column
		    {
		      // get the tree node.
		      gdt_tree_node *tn = (gdt_tree_node *)gdttree->get_visible(dim0);
		      if ( tn )
			{
			  EVO_GDT *obj = gdttree->get_object();
			  EV_GDTCore *current_core = obj->GetGDT( obj->get_diagram_core() );
			  guid current_guid = obj->get_diagram_pin();
			  EV_GDTCore *next_core = tn->get_core();

			  // in unison world, we always change diagrams
			  //if (current_core != next_core
			  //    || instrument->diagrams_changed() )  // we'll need to chage the diagram(s)
			  //  {
			  //      instrument->install_diagrams(next_core);
			  //  }

 			  m_treeindex = dim0; // fix shortcut in indexed node terms (row)?
			  instrument->set_view_row( obj->WhichGDT(next_core), tn->get_handle() );
			  instrument->install_diagrams( next_core );

			  //fix tab names
			  evm_tab_manager *nbook1 = instrument->get_notebook();
			  fix_tab_names ( nbook1, next_core );

			  RedrawAll();

              // 114828 2007-09-06 MEM regardless as to which was pushed, switch to diagram if auto switch to diagram is enabled.
			  if (nbook1 && autoGoToDiagram)
			  {
			     nbook1->select_tab(1);
			  }

			}
		    }
		}
	    }
	}
      break;
    }
  return True;
}

/**   Toggle the state of the folder if user clicks on it.
      @param row  the spreadsheet row this occured in
      @param bgox  the x location that was clicked
      @param event  the clicking x event passed thru
      @return  -1 if just selected, 0 if toggle, 1 if spawn
 */
int cSheet::toggle_folder_state ( int ss_row, int bgox, XEvent* event )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_16,0,
	     "cSheet:: toggle_folder_state (%d,%d,0x%X)", ss_row, bgox, event );
  Time lastClick;   // time for the double click
  int clickRow;     // last row clicked for double click
  //  int clickCol;     // last col clicked for double click
  int what_happened = -1; // we just selected
  int level = -1;
  int xpos = event->xbutton.x;

  int dim0 = 0/*, dim1 = 0*/;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; //dim1 = -1;
    }
  else
    {
      dim0 = -1; //dim1 = ss_row;
    }

  if (instrument)
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();  // get flattened gdt object container
      if ( gdttree )
	{
	  tree_node *tn = gdttree->get_visible(dim0);
	  if ( tn )
	    {
	      // get the correct level depending upon whether the instance needs to
	      //  update the level the item appears
	      level = get_nodeLevel(tn);
	      if ( xpos > ( LEVEL_QUANTA * (level) ) + bgox && xpos < ( LEVEL_QUANTA * (level + 1)) + bgox )
		{ // in the box ???
		  if ( is_folder(tn) )
		    {
		      if ( tn->get_state() == TF_TREE_FOLDER_CLOSED )
			{
			  tn->set_state (TF_TREE_FOLDER_OPENED);
			}
		      else
			{
			  tn->set_state (TF_TREE_FOLDER_CLOSED);
			}
		      resync_size();
		      what_happened = 0; // we toggled!
		    }
		  else
		    {
		      // its a 'file', just toggle it if it is not a thread type node
		      // we only spawn the child tools on double click
		      if ( tn->get_sel() == TF_SELECT_YES )
			{
			  tn->set_sel(TF_SELECT_NO);
			}
		      else
			{
			  tn->set_sel(TF_SELECT_YES);
			}

		      //no--gdt graybox * gb = (graybox *)tn->get_data();   // LTXun26320 04-28-03 MEM
		      what_happened = -1; // in case this isn't a double click, so don't spawn
		      int system_click_time = 2 * XtGetMultiClickTime(XtDisplay(GetWidget()));

		      if ( event->xbutton.time <= (lastClick + system_click_time) )
			{
			  // find out if we clicked in the same cell before (we only
			  // get this call if it was a mixed cell) we do the double
			  // click spawn
			  if ( clickRow == dim0 )
			    {
			      what_happened = 1; // tell it to spawn!
			      lastClick = 0; // prevent a triple click!
			      clickRow = -1;
			    }
			  else
			    {
			      lastClick = event->xbutton.time;
			      clickRow = dim0;
			    }
			}
// 		      else if ( gb && gb->GetType() == gbt_graphics )
// 			{     // LTXun26320 04-28-03 MEM
// 			  what_happened = 1;  // tell it to "spawn"!
// 			  lastClick = 0;      // prevent a triple click!
// 			  clickRow = -1;
// 			}
		      else
			{
			  lastClick = event->xbutton.time;
			  clickRow = dim0;
			}
		    }
		}
	      else
		{ // select toggle
		  if ( !is_folder(tn) )
		    {
		      what_happened = -1; // so that we will not spawn
		    }
		  if ( tn->get_sel() == TF_SELECT_YES )
                    tn->set_sel(TF_SELECT_NO);
		  else
                    tn->set_sel(TF_SELECT_YES);
		}
	    }
	}
    }
  return( what_happened );
}


int cSheet::is_folder ( tree_node *target )
{
  if ( target )
    if ( target->get_type() != TF_TREE_FILE ) return True;
  return False;
}

int cSheet::is_folder_open ( tree_node *target )
{
  if ( target )
    if ( target->get_type() == TF_TREE_FOLDER )
      if ( target->get_state() == TF_TREE_FOLDER_OPENED ) return True;
  return False;
}

int cSheet::is_selected ( tree_node *target )
{
  if ( target )
    if ( target->get_sel() == TF_SELECT_YES ) return True;
  return False;
}


void cSheet::do_menu1( Widget wid, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
  cSheet *page = (cSheet*)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  int move_diagram = false;

  TR_DEBUG3( OPERATOR_TOOL, BIT_17,0, "cSheet::do_menu1(%X,%X) item %d",
	     wid, client_data, item_no);

  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  switch ( item_no )
    {
    case 0: // "Operations" title
    case 1: // SEPARATOR
      break;
      case 2: // "Find Pins..." );
          {
              const char * pinstring = page->FetchCellText(select_row, 0, False, False);
              manage_findpingroup( pinstring, PIN_FINDER_REPLACE );
              if(pinstring)
              {
                  delete [] pinstring;
                  pinstring = NULL;
              }
          }
      break;
    case 3: // "Find Instruments..." );
      tb_showinstr( wid, NULL, NULL ); // 111559
      break;
//     case 4: // "Insert Pins..." );
//       manage_findpingroup( NULL );
//       break;
//     case 5: // "Insert Instruments..." );
//       tb_showinstr( wid, NULL, NULL ); // 111559
//       break;
    case 4: // "Delete" Row
      {
	generic_instrument *instrumentx = page->get_instrument();
	if( instrumentx )
	  {
	    gdt_tree_house *gdttree = instrumentx->get_gdtobject();
	    if ( gdttree )
	      {
		gdt_tree_node *tn = (gdt_tree_node *)gdttree->get_visible(select_row); // get G/P/I/PSR
		if ( tn )
		  {
		    EV_GDTCore *core = tn->get_core();
		    if (core)
		      {
			core->DeleteRow(tn->get_row());
			instrumentx->update_gdt_display(true );

			// if the selected diagram is in this core, flag and do something
			EVO_GDT *objgdt = gdttree->get_object();
			if ( objgdt )
			  {
			    if (objgdt->WhichGDT(core) == objgdt->get_diagram_core() )
			      move_diagram = true;
			  }
		      }
		    page->RedrawAll();
		  }
	      }
	  }
      }
      break;
         // 127530 Add Cut, Copy, Paste
         case 6: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 7: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         case 8: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;
    default:
      break;
    }

  if (move_diagram) // we deleted in the block the selected diagram was in
    {               // fix the display with current conditions
      page->next_diagram();
    }
}


void cSheet::do_menu2( Widget wid, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
  cSheet *page = (cSheet*)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  TR_DEBUG2( OPERATOR_TOOL, BIT_17,0, "cSheet::do_menu2(%X,%X)", wid, client_data );

  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  switch ( item_no )
    {
    case 0: // "Operations" title
    case 1: // SEPARATOR
      break;
    case 2: // "Find Pins..." );
      manage_findpingroup( NULL, PIN_FINDER_REPLACE );
      break;
    case 3: // "Find Instruments..." );
      tb_showinstr( wid, NULL, NULL ); // 111559
      break;
         case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         case 7: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;
    default :
      break;
    }
}

void cSheet::do_menu3( Widget wid, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
  cSheet *page = (cSheet*)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  TR_DEBUG2( OPERATOR_TOOL, BIT_17,0, "cSheet::do_menu3(%X,%X)", wid, client_data );

  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }
}

evm_multimenu *cSheet::createSheetMenu()
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_17,0, "cSheet::createSheetMenu() m_popup_menu=%X, instrument=%X",
	     m_popup_menu, get_instrument() );

  evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 5 );
  menu_control->set_info_pointer ( (XtPointer)this );
  menu_control->add_menu( 0, "RowOperations", (XtCallbackProc) cSheet::do_menu1 );
  menu_control->add_menu( 1, "Operations", (XtCallbackProc) cSheet::do_menu2 );
  menu_control->add_menu( 2, "Spare3", (XtCallbackProc) cSheet::do_menu3 );

  menu_control->add_menu_entry( 0, XmTITLE, True, False, -1, 0, "Row Operations" ); // Operations
  menu_control->add_menu_entry( 0, XmSEPARATOR );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Pins..." );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Add Instruments..." );
  //  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Insert Pins..." );
  // menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Insert Instruments..." );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Delete Row" );  // Delete Row
  menu_control->add_menu_entry( 0, XmSEPARATOR ); // 127530 Add Cut, Copy, Paste
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, True, -1, 0, "Paste" );

  menu_control->add_menu_entry( 1, XmTITLE, True, False, -1, 0, "Operations" ); // Operations
  menu_control->add_menu_entry( 1, XmSEPARATOR );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "New Pins..." );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Add Instruments..." );
  menu_control->add_menu_entry( 1, XmSEPARATOR );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Cut" );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Copy" );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON, True, True, -1, 0, "Paste" );

  menu_control->add_menu_entry( 2, XmTITLE, True, False, -1, 0, "Spare3" ); // Operations
  menu_control->add_menu_entry( 2, XmSEPARATOR );

  return menu_control;
}

void cSheet::PostBGMenu(int ss_row, int ss_col, XEvent *event )
{
  TR_DEBUG5( OPERATOR_TOOL, BIT_17,0, "cSheet::PostBGMenu (%d,%d,%X) m=%X, I=%X",
	     ss_row, ss_col, event, m_popup_menu, instrument );

  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }

  if (m_popup_menu == NULL) // build on demand, after sheet widget initialization
    m_popup_menu = createSheetMenu();

  if( m_popup_menu && instrument )
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  gdt_tree_node *tn = (gdt_tree_node *)gdttree->get_visible(dim0); // get G/P/I/PSR
	  if ( tn && tn->get_row() > -1 ) // 127530 Use menu 1 for all columns of pingroup row
	    {
	      TR_DEBUG1( OPERATOR_TOOL, BIT_17,0, "cSheet::PostBGMenu() tn row=%d", tn->get_row() );
              // 115015 2007-08-31 MEM update the menu before showing it. instruments shouldn't be able to spawn the pin finder
              if (IsInstrument(tn->get_gdttype()))
              {
                      m_popup_menu->disable_menu_entry(0, 2);
              }
              else
              {
                      m_popup_menu->enable_menu_entry(0, 2);
              }

              // 127530 disable Cut, Copy, Paste on column 0 (the name column)
              if (dim1 == 0)
              {
                  m_popup_menu->disable_menu_entry(0, 6);
                  m_popup_menu->disable_menu_entry(0, 7);
                  m_popup_menu->disable_menu_entry(0, 8);
              }
              else
              {
                  m_popup_menu->enable_menu_entry(0, 6);
                  m_popup_menu->enable_menu_entry(0, 7);
                  m_popup_menu->enable_menu_entry(0, 8);
              }

	      m_popup_menu->popup_menu( 0, (XButtonPressedEvent*)event );
	    }
	  else if ( ss_row == 0 && ss_col == 0 )
	    {
	      m_popup_menu->popup_menu( 1, (XButtonPressedEvent*)event );
	    }
	  //  else m_popup_menu->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
	  else
        {
              // 127530 disable Cut, Copy, Paste on column 0 (the name column)
              if (dim1 == 0)
              {
                  m_popup_menu->disable_menu_entry(1, 5);
                  m_popup_menu->disable_menu_entry(1, 6);
                  m_popup_menu->disable_menu_entry(1, 7);
              }
              else
              {
                  m_popup_menu->enable_menu_entry(1, 5);
                  m_popup_menu->enable_menu_entry(1, 6);
                  m_popup_menu->enable_menu_entry(1, 7);
              }

              m_popup_menu->popup_menu( 1, (XButtonPressedEvent*)event );
        }
	}
        else m_popup_menu->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

int cSheet::next_block()  // 115135 returns 0 if not at end, 1 if at end
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_18,0, "cSheet::next_block()" );
  int nn = 0;
  int is_last = 0; // 0 = not last row, 1= last row
  int tree_gotoindex = -1; // next location
  gdt_tree_node *next_node = NULL;
  if( instrument )
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  EVO_GDT *obj = gdttree->get_object();
	  if (obj)
	    {
	      SharedMemory::lock shmLock; // get semaphore

	      if ( obj->NumGdt() < 2 ) return 1;   // dont do squatish

	      EV_GDTCore *current_core = obj->GetGDT( obj->get_diagram_core() );
	      guid current_guid = obj->get_diagram_pin();
	      int old_core_num = obj->get_diagram_core(); // if we get back to here, bail.

	      int isgood = false;                         // is the prospective core good
	      int core_num = old_core_num; // current core number

	      while ( !isgood )
		{
		  // find the current diagram core # and increment it (maybe wrap)
		  core_num++;

		  if ( core_num == obj->NumGdt()-1 ) // will wrap
		    {
		      is_last = 1; // make the noise
		    }
		  if ( core_num == obj->NumGdt() ) // wrap
		    {
		      core_num = 0;
		    }
		  // else can inc w/o wrapping

		  EV_GDTCore *next_core = obj->GetGDT(core_num);
		  if ( next_core ) // does this core have properties ?
		    {
		      unsigned pnum = 0;
		      if (next_core->GetProperty (pnum) != NULL ) // try any property num... 123560
			{
			  isgood = true;
			}
		    }
		  if ( core_num == old_core_num ) break; // we failed
		}


	      // returns the 1st geographical guid in a core
	      int guid1 = gdttree->first_indexed ( obj->GetGDT(core_num) );
	      tree_gotoindex = gdttree->find_indexed (obj->GetGDT(core_num), guid1 ); // lookup index
	      next_node = gdttree->get_indexed( tree_gotoindex ); // lookup treenode
	      if (next_node )
		{
		  TR_DEBUG4( OPERATOR_TOOL, BIT_18,0,
			     "cSheet::next_block() results core%d guid%d tree_gotoindex %d %x",
			     core_num, guid1, tree_gotoindex, next_node  );
		  m_treeindex = updating_diagram_view ( tree_gotoindex, next_node, instrument->get_notebook() );


		}

	      TR_DEBUG4( OPERATOR_TOOL, BIT_18,0,
			 "cSheet::next_block() results core%d guid%d tree_gotoindex %d %x",
			 core_num, guid1, tree_gotoindex, next_node );

		  if(next_node != NULL)
			m_treeindex = updating_diagram_view ( tree_gotoindex, next_node, instrument->get_notebook() );
	    }
	}
    }
  return is_last;
}

int cSheet::prev_block()  // returns 0 if not at end, 1 if at end:
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_18,0, "cSheet::prev_block()" );

  int nn = 0;
  int is_last = 0; // 0 = not last row, 1= last row
  int tree_gotoindex = -1; // next location
  gdt_tree_node *next_node = NULL;

  if( instrument )
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  EVO_GDT *obj = gdttree->get_object();
	  if (obj)
	    {
	      SharedMemory::lock shmLock; // get semaphore

	      if (obj->NumGdt() < 2 ) return 1;   // dont do squatish

	      EV_GDTCore *current_core = obj->GetGDT( obj->get_diagram_core() ); // the current gdt displayed
	      guid current_guid = obj->get_diagram_pin();                        // the current gdt displayed
	      int old_core_num = obj->get_diagram_core(); // if we get back to here, bail.
	      int isgood = false;                         // is the prospective core good
	      int core_num = old_core_num; // current core number

	      while ( !isgood ) // do a search instead of just a single decrement 123560
		{
		  // find the current diagram core # and increment it (maybe wrap)
		  core_num--;
		  if ( core_num == 0 ) // wrap
		    {
		      is_last = 1; // make the noise
		    }
		  if ( core_num < 0 ) // wrap
		    {
		      core_num = obj->NumGdt() - 1;
		    }
		  //else can dec w/o wrapping

		  EV_GDTCore *next_core = obj->GetGDT(core_num);
		  if ( next_core ) // does this core have properties ?
		    {
		      unsigned pnum = 0;
		      if (next_core->GetProperty (pnum) != NULL ) // try any property num... 123560
			{
			  isgood = true;
			}
		    }
		  if ( core_num == old_core_num ) break; // we failed
		}

	      int guid1 = gdttree->first_indexed ( obj->GetGDT(core_num) );// returns the 1st geographical guid in core
	      tree_gotoindex = gdttree->find_indexed (obj->GetGDT(core_num), guid1 ); // lookup core+handle in list
	      next_node = gdttree->get_indexed( tree_gotoindex ); // lookup treenode by index
	      if (next_node )
		{
		  TR_DEBUG4( OPERATOR_TOOL, BIT_18,0,
			     "cSheet::prev_block() results core%d guid%d tree_gotoindex %d %x ",
			     core_num, guid1, tree_gotoindex, next_node  );

		  m_treeindex = updating_diagram_view ( tree_gotoindex, next_node, instrument->get_notebook() );
		}
	    }
	}
    }
  return is_last;
}

// 144015 MEM helper function
void cSheet::go_to_diagram(int result_index, gdt_tree_node * node,  evm_tab_manager *nbook1)
{
  m_treeindex = updating_diagram_view ( result_index, node, nbook1 );
}

// 112722 (done in 112919) returns 0 if not at end, 1 if at end
// cSheet m_treeindex is a shortcut to keep track of diagram selection

int cSheet::next_diagram()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_17,0, "cSheet::next_diagram()" );

  int nn = 0;
  int is_last = 0; // 0 = not last row, 1= last row
  int tree_gotoindex = -1; // next location

  if( instrument )
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  EVO_GDT *obj = gdttree->get_object();
	  if (obj)
	    {
	      SharedMemory::lock shmLock; // get semaphore
	      EV_GDTCore *current_core = obj->GetGDT( obj->get_diagram_core() );  // get objects view of
	      guid current_guid = obj->get_diagram_pin();                         // current diagram location

	      // Warning : this action may result in a diagram selection that is
	      // not visible in the sheet due to folders being closed.
	      // it should also work properly (finding no next diagram) if
	      // there are no diagrams present...

	      TR_DEBUG4( OPERATOR_TOOL, BIT_17,0,
			 "cSheet::next_diagram() input conditions obj %d,%d, m_treeindex %d of %d",
			 obj->get_diagram_core(), obj->get_diagram_pin(), m_treeindex,
			 gdttree->num_indexed() );

	      // do obj diagram core,guid and cached tree indexed number agree???
	      gdt_tree_node *current_node = gdttree->get_indexed( m_treeindex );
	      if (current_node)
		{
		  if ( !current_node->is_match ( current_core, (int)current_guid ) )
		    // they dont agree - we'll have to assume the cached m_treeindex is wrong
		    {  // and get a real value for it. May be subject to jumping, due to multiple same resources.
		      if (m_treeindex == -1)
		      m_treeindex = gdttree->find_indexed( current_core, (int)current_guid );
		    } // else the two agree, these are the driods we want, we can continue.
		}
	      else // there IS no current node. we'll need to get one
		{
		  m_treeindex = gdttree->find_indexed( current_core, (int)current_guid );
		}

	      TR_DEBUG3( OPERATOR_TOOL, BIT_17,0,
			 "cSheet::next_diagram() fixed conditions obj %d,%d, m_treeindex %d ",
			 obj->get_diagram_core(), obj->get_diagram_pin(), m_treeindex );

	      gdt_tree_node *next_node = NULL;
	      const GDTPinId *pinid = NULL;

		{
 		  for (nn=m_treeindex+1; nn<gdttree->num_indexed(); nn++) // seek forward
		    {
		      next_node = gdttree->get_indexed( nn ); // how about this one?
		      if (next_node)
			{
			  unsigned pnum = 0;
			  EV_GDTCore *mcore = next_node->get_core();
			  pinid = next_node->get_pinid(); // get the real data for it
			  if (pinid && mcore)
			    {
			      if ( (pinid->IsPSR() || pinid->IsPin() || pinid->IsGroup() || pinid->IsInstrument())  // right type
				   && !pinid->IsAlien()  // not a non-type inst
				   && pinid->GetSiteStatus() < GDT_SITE_DESELECTED // site stat ok
				   && mcore->GetProperty (pnum) != NULL ) // 123560 core has properties
				{
				  tree_gotoindex = nn;
				  break;
				}
			    }
			}
		    }

 		  if (tree_gotoindex == -1) // wrap
		    {
		      is_last = 1; // were wrapping
		      for (nn = 0; nn<m_treeindex; nn++) // seek forward to current location
			{
			  next_node = gdttree->get_indexed( nn ); // how about this one?
			  if (next_node)
			    {
			      unsigned pnum = 0;
			      EV_GDTCore *ncore = next_node->get_core();
			      pinid = next_node->get_pinid(); // get the real data for it
			      if (pinid && ncore )
				{
				  if ( (pinid->IsPSR() || pinid->IsPin() || pinid->IsGroup() || pinid->IsInstrument()) // right type
				       && !pinid->IsAlien()  // not a non-type inst
				       && pinid->GetSiteStatus() < GDT_SITE_DESELECTED // site stat ok
				       && ncore->GetProperty (pnum) != NULL ) // 123560 core has properties
				    {
				      tree_gotoindex = nn;
				      break;
				    }
				}
			    }
			}
		    }
		}

	      next_node = gdttree->get_indexed( tree_gotoindex ); // new locale

	      TR_DEBUG2( OPERATOR_TOOL, BIT_17,0,
			 "cSheet::next_diagram() results tree_gotoindex %d %x",
			 tree_gotoindex, next_node );

	      m_treeindex = updating_diagram_view ( tree_gotoindex, next_node, instrument->get_notebook() );

	    }
	}
    }

   // if its the last row, return 1, else return 0.
   return is_last;
}

#define RADIO_COLUMN 1

int cSheet::prev_diagram() // returns 0 if not at end, 1 if at end
{

  TR_DEBUG0( OPERATOR_TOOL, BIT_17,0, "cSheet::prev_diagram()" );

  int nn = 0;
  int is_last = 0; // 0 = not last row, 1= last row
  int tree_gotoindex = -1; // next location

  if( instrument )
    {
      gdt_tree_house *gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  EVO_GDT *obj = gdttree->get_object();
	  if (obj)
	    {
	      SharedMemory::lock shmLock; // get semaphore
	      EV_GDTCore *current_core = obj->GetGDT( obj->get_diagram_core() );
	      guid current_guid = obj->get_diagram_pin();

	      // Warning : this action may result in a diagram selection that is
	      // not visible in the sheet due to folders being closed.
	      TR_DEBUG4( OPERATOR_TOOL, BIT_17,0,
			 "cSheet::prev_diagram() input conditions obj %d,%d, m_treeindex %d of %d ",
			 obj->get_diagram_core(), obj->get_diagram_pin(), m_treeindex,
			 gdttree->num_indexed() );

	      // do obj diagram core,guid and cached tree indexed number agree???
	      gdt_tree_node *current_node = gdttree->get_indexed( m_treeindex );
	      if (current_node)
		{
		  if ( !current_node->is_match ( current_core, (int)current_guid ) )
		    // they dont agree - maybe we'll have to assume the cached m_treeindex is wrong
		    {  // and get a real value for it. if its uninitialized.
		      if (m_treeindex == -1 ) // May be subject to jumping, due to multiple same resources.
			m_treeindex = gdttree->find_indexed( current_core, (int)current_guid );
		    } // else the two agree, these are the driods we want, we can continue.
		}
	      else // there IS no current node. we'll need to get one
		{
		  m_treeindex = gdttree->find_indexed( current_core, (int)current_guid );
		}

	      TR_DEBUG3( OPERATOR_TOOL, BIT_17,0,
			 "cSheet::prev_diagram() fixed conditions obj %d,%d, m_treeindex %d ",
			 obj->get_diagram_core(), obj->get_diagram_pin(), m_treeindex );

	      gdt_tree_node *next_node = NULL;
	      const GDTPinId *pinid = NULL;

		{
 		  for (nn=m_treeindex-1; nn>=0; nn--) // seek backward
		    {
		      next_node = gdttree->get_indexed( nn ); // how about this one?
		      if (next_node)
			{
			  unsigned pnum = 0;
			  EV_GDTCore *mcore = next_node->get_core();
			  pinid = next_node->get_pinid(); // get the real data for it
			  if (pinid && mcore)
			    {
			      if ( (pinid->IsPSR() || pinid->IsPin() || pinid->IsGroup() || pinid->IsInstrument())  // right type
				   && !pinid->IsAlien()  // not a non-type inst
				   && pinid->GetSiteStatus() < GDT_SITE_DESELECTED // site stat ok
				   && mcore->GetProperty(pnum) != NULL ) // 123560 core has properties
				{
				  tree_gotoindex = nn;
				  break;
				}
			    }
			}
		    }
 		  if (tree_gotoindex == -1) // wrap
		    {
		      is_last = 1; // were wrapping
		      for (nn = gdttree->num_indexed(); nn>m_treeindex; nn--) // seek forward to current location
			{
			  next_node = gdttree->get_indexed( nn ); // how about this one?
			  if (next_node)
			    {
			      unsigned pnum = 0;
			      EV_GDTCore *ncore = next_node->get_core();
			      pinid = next_node->get_pinid(); // get the real data for it
			      if (pinid && ncore)
				{
				  if ( (pinid->IsPSR() || pinid->IsPin() || pinid->IsGroup() || pinid->IsInstrument()) // right type
				       && !pinid->IsAlien()
				       && pinid->GetSiteStatus() < GDT_SITE_DESELECTED  // site stat ok
				       && ncore->GetProperty (pnum) != NULL ) // 123560 core has properties
				    {
				      tree_gotoindex = nn;
				      break;
				    }
				}
			    }
			}
		    }
		}
	      next_node = gdttree->get_indexed( tree_gotoindex ); // new locale

	      TR_DEBUG2( OPERATOR_TOOL, BIT_17,0,
			 "cSheet::prev_diagram() results tree_gotoindex %d %x",
			 tree_gotoindex, next_node );

	      m_treeindex = updating_diagram_view ( tree_gotoindex, next_node, instrument->get_notebook() );

	    }
	}
    }

   // if its the last row, return 1, else return 0.
   return is_last;
}


// be aware that resultindex may be -1 and resultnode = NULL
int cSheet::updating_diagram_view ( int resultindex, gdt_tree_node *resultnode, evm_tab_manager *nbook1 )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_18, 0, "cSheet::updating_diagram_view (%d,%X,%X)",
	     resultindex, resultnode, nbook1 );

  int was_tab = 0; // what tab is up?

  if(instrument == NULL) // 144015 MEM
  {
    return -1; // not ready yet
  }
  if (nbook1)
    was_tab = nbook1->selected_tab(); // what tab is up?

  if ( resultindex > -1 && resultnode && nbook1 && instrument) // we are making a change in diagram // 144015 MEM
    {
      TR_DEBUG4( OPERATOR_TOOL, BIT_18,0, "cSheet::updating_diagram_view (%d,%X,%X) was_tab = %d ",
		 resultindex, resultnode, nbook1, was_tab );

      EV_GDTCore *next_core = resultnode->get_core();
      if (next_core)
	{
	  EVO_GDT *obj = (EVO_GDT *)next_core->GetParent();
	  if (obj)
	    {
	      EV_GDTCore *current_core = obj->GetGDT( obj->get_diagram_core() );

	      TR_DEBUG6( OPERATOR_TOOL, BIT_18,0,
			 "cSheet::updating_diagram_view (%d,%X,%X) nc %X, o %X, cc %X ",
			 resultindex, resultnode, nbook1, next_core, obj, current_core );

	      instrument->set_view_row( obj->WhichGDT(next_core), resultnode->get_handle() ); //used to be below install_diagrams call...

	      // we always change the diagram now ...126603
	      //      if (current_core != next_core
	      //	  || instrument->diagrams_changed())  // we'll need to chage the diagram(s)
	      {
		instrument->install_diagrams(next_core);
	      }
 	    }
	}

      fix_tab_names ( nbook1, next_core );  //fix tab names

      TR_DEBUG6( OPERATOR_TOOL, BIT_18,0,
		 "cSheet::updating_diagram_view (%d,%X,%X) was_tab = %d, ntab %d, stab %d ",
		 resultindex, resultnode, nbook1, was_tab, nbook1->num_tabs(), nbook1->selected_tab());

      if ( was_tab > nbook1->num_tabs()-1 ) // we were a a page num that is gone
	{
	  instrument->set_view_tab(1); // revector to tab 1
	  TR_DEBUG6( OPERATOR_TOOL, BIT_18,0,
		     "cSheet::updating_diagram_view (%d,%X,%X) was_tab = %d, ntab %d, vtab %d ",
		     resultindex, resultnode, nbook1, was_tab, nbook1->num_tabs(),instrument->get_view_tab() );
	}

      if (nbook1->selected_tab() != instrument->get_view_tab() )
	nbook1->select_tab ( instrument->get_view_tab(), True );  //fiX0r it

      if ( instrument->get_view_tab() == 0 )
	RedrawAll();
      else // a diagram is up
	instrument->refresh_diagrams(true);

      return resultindex; // assign value
    }
  else //  resultindex was -1 or resultnode = NULL, either one means no tabs
    {
      EVO_GDT *gdt = (EVO_GDT *) instrument->get_gdt();
      if ( gdt)
	{
	  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
		     "cSheet::updating_diagram_view (%d,%X,%X) results invalid, resetting.",
		     resultindex, resultnode, nbook1 );
 	  instrument->set_view_row( -1,-1 );
	  instrument->set_view_tab(0);
	  instrument->install_diagrams(NULL);
	  if (nbook1)
	    nbook1->select_tab ( instrument->get_view_tab(), True );  //fiX0r it
	}
    }

  return -1; // failed
}


Boolean cSheet::export_html ( const char *new_filename )   //112919 export methods
{
  // the table can be gen'ed with knowledge from the matrix_sheet
  // strings at an x,y location are know, also, some bg/fg colors
  // and other attrs are known and can be rendered into html.

  int ss_rows = NRows(), ss_cols = NCols();
  int row = 0, col = 0;
  FILE *fp = NULL;
  SHStyleData mystyle;

  if ( fp = fopen ( new_filename, "w" ) )
    {
      time_t the_time = time(NULL);
      tm t;
      struct tm *clock= localtime_r (&the_time, &t);
      char acb[32];
      char *atm = asctime_r( clock, acb );
      atm[ strlen(atm)-1 ] = '\0'; // swat newline...

      fprintf ( fp, "<HTML>\n" );
      fprintf ( fp, "<HEAD>\n" );
      fprintf ( fp, "<TITLE>GDT Spreadsheet Data</TITLE>\n" );
      fprintf ( fp, "<!--generated by LTX corporation -->\n" );
      fprintf ( fp, "<!--at %s  -->\n", atm );
      fprintf ( fp, "</HEAD>\n" );
      fprintf ( fp, "<BODY>\n" );
      fprintf ( fp, "<P>\n" );
      fprintf ( fp, "<table BGCOLOR=\"#66FFFF\">\n" );
      fprintf ( fp, "<table border=2 width=100%%>\n" );  //SPR 161389
      for ( row = 0; row < ss_rows; row++)
	{
	  fprintf ( fp, "<tr>\n" );
	  for ( col= 0; col < ss_cols; col++)
	    {
	      char *fct = FetchCellText ( row, col, False, False); // get copy of text value
	      FetchCellStyle( row, col, &mystyle );
	      if (mystyle.baseStyle == SH_STY_COL_HEADING )
  		fprintf ( fp, "\t<th BGCOLOR=\"#888888\" >%s</th>\n", fct );
  	      else
		fprintf ( fp, "\t<td>%s</td>\n", fct );

	      if ( fct ) delete [] fct;
	    }
	  fprintf ( fp, "</tr>\n" );
	}

      fprintf ( fp, "</table>\n" );
      fprintf ( fp, "<p>\n" );
      fprintf ( fp, "</BODY>\n" );
      fprintf ( fp, "</HTML>\n" );
      fclose( fp );
      return True;
    }
  char buff[2048];
  memset(buff, 0, sizeof(buff));
  sprintf ( buff, "Error Can not open file %s", new_filename );
  AlertStatus ( buff );
  return False; // didnt generate file :(
}

// (really) simp csv output 112919 export methods
Boolean cSheet::export_csv ( const char *new_filename )
{
  int ss_rows = NRows(), ss_cols = NCols();
  int row = 0, col = 0;
  FILE *fp = NULL;
  if ( fp = fopen ( new_filename, "w" ) )
    {
      for ( row = 0; row < ss_rows; row++)
	{
	  for ( col= 0; col < ss_cols; col++)
	    {
	      char *fct = FetchCellText ( row, col, False, False); // get copy of text value
	      if (col != ss_cols-1 )
		{
		  if (strlen(fct) == 0 ) // no contents
		    fprintf ( fp, ",");
		  else fprintf ( fp, "\"%s\",", fct );
		}
	      else
		{
		  if (strlen(fct) == 0 ) // no contents
		    fprintf ( fp, "\n");
		  else fprintf ( fp, "\"%s\"\n", fct );
		}
	      if ( fct ) delete [] fct;
	    }
	}
      fclose( fp );
      return True;
    }
  char buff[2048];
  memset(buff, 0, sizeof(buff));
  sprintf ( buff, "Error Can not open file %s", new_filename );
  AlertStatus ( buff );
  return False; // didnt generate file :(
}


generic_instrument::generic_instrument ()
  : gdtobject (NULL),
    spreadsheet_view (NULL),
    formula_view(NULL),
    //   diagram_view(NULL),
    all_pins(False),
    all_sites(False),
    apply_immediate(False),
    view_site(1),
    //    diagram_name(NULL),
    error_str (NULL),
    error_dirty (False),
    apply_interlock(0),
    solo_index(-1),
    m_view_core(-1),
    m_view_guid(-1),
    m_view_tab(0),
    m_last_core(-1),
    m_last_guid(-1),
    m_frozen(false),
    _sitebar(NULL),
    m_diagrams(),
    m_format_num(3) //127039 --default to auto setting
{
  gdtobject = new gdt_tree_house (this);
  TR_DEBUG0( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::generic_instrument()" );

}

generic_instrument::~generic_instrument ()
{
  if (spreadsheet_view)
    spreadsheet_view->set_instrument(NULL);
  spreadsheet_view = NULL;

  if (nbook)
    {
      delete nbook;
      nbook = NULL;
    }

  int nn=0;

  m_diagrams.clear();

  _sitebar = NULL;

  if (gdtobject)
    delete gdtobject;
  gdtobject = NULL;

  if (error_str)
    delete [] error_str;
}

const char* generic_instrument::get_object_name()
{
  if (gdtobject)
    {
      EVO_GDT *obj = gdtobject->get_object();
      if (obj)
	{
	  SharedMemory::lock shmLock; // get semaphore
	  return obj->GetName();
	}
    }
  return NULL;
}

void generic_instrument::check_instrument_errors() // 111930 check for pending objects
{
  EVO_GDT *parent = get_gdt();
  if ( parent ) // dispense errors 111980
    {
      SharedMemory::lock shmLock; // get semaphore
      int nn = 0, ern = parent->NumErrorStrings();
      for ( nn=0; nn<ern; nn++ )
	set_error_str ( parent->GetErrorString(nn) );
      if ( ern > 0 ) parent->ClearErrorStrings();
    }
}

const char *generic_instrument::get_error_str()
{
  return (const char *)error_str;
}

int generic_instrument::get_error_state()
{
  return error_dirty;
}

void generic_instrument::clear_error_state()
{
  error_dirty = False;
}

void generic_instrument::set_error_str (const char *namex )
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::generic_instrument (%s)", EV_NS(namex) );
  AlertStatus ( namex );
}

void generic_instrument::set_site_view (int sitex )
{
   view_site = sitex;
}

int generic_instrument::get_site_view()
{
   return view_site;
}

void generic_instrument::set_sheet_view ( cSheet *sheetx )
{
  spreadsheet_view = sheetx;
}

void generic_instrument::set_sheet_formula ( Widget fbar )
{
  formula_view = fbar;
}

// stuffs legacy diagram_view array so you can tell which tab
// held which block diagram, no longer needed?
void generic_instrument::set_diagram_view ( int vnum, block_document *docx )
{
#if 0
  if ( vnum >= 0 && vnum < MAX_DIAGRAMS )
    ;
#if DIAGRAMM
    diagram_view[vnum] = docx;
#endif
#endif

}

gdt_tree_house *generic_instrument::get_gdtobject()
{
  return gdtobject;
}

EVO_GDT *generic_instrument::get_gdt()
{
  if (gdtobject)
      return gdtobject->get_object();
  return NULL;
}

cSheet *generic_instrument::get_sheet_view()
{
  return spreadsheet_view;
}

Widget generic_instrument::get_sheet_formula()
{
  return formula_view;
}

// returns which block diagram for which tab???
// we'll need to know more info to make this work
// the unison system, or change the system and
// obselete it...
block_document *generic_instrument::get_diagram_view(int vnum)
{
  return get_diagram(vnum);
}

void generic_instrument::set_apply_immediate ( int value )
{
  apply_immediate = value;
}

int generic_instrument::get_apply_immediate ()
{
  return apply_immediate;
}

void generic_instrument::set_all_pins ( int value )
{
  all_pins = value;
}

int generic_instrument::get_all_pins()
{
  return all_pins;
}

// what core/diagram the generic instrument is currently viewing
int generic_instrument::get_view_core()
{
  return m_view_core;
}

// what guid/diagram the generic instrument is currently viewing
int generic_instrument::get_view_guid()
{
  return m_view_guid;
}

// what tab the generic instrument is currently viewing
int generic_instrument::get_view_tab()
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_18,0, "generic_instrument::get_view_tab() = %d", m_view_tab );
  return m_view_tab;
}

// sets core number for current diagram view
void generic_instrument::set_view_core( int corenum )
{
  m_view_core = corenum;
}

// sets guid for current diagram view
void generic_instrument::set_view_guid(int guidnum)
{
  m_view_guid = guidnum;
}

// sets tab for current view
void generic_instrument::set_view_tab(int tabnum)
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0, "generic_instrument::set_view_tab(%d) it was = %d",
	     tabnum, m_view_tab );
  m_view_tab = tabnum;
}


void generic_instrument::set_all_sites ( int value )
{
   TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::set_all_sites (%s)", value?"TRUE":"FALSE"  );
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      gdt->SetSiteOverlay ( value);
      all_sites = value;
    }
}

int generic_instrument::get_all_sites()
{
  return all_sites;
}

// load scenerios
void generic_instrument::set_gdt ( const char *name )  // load in main GDT object
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::set_gdt(%s)", EV_NS(name ) );
  EVO_GDT* xgdt = NULL;
  if ( name )
    {
      SharedMemory::lock shmLock; // get semaphore
      xgdt =(EVO_GDT*)TR_FindSymbol( name, EV_GDT );
      if ( xgdt == NULL )
	{
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

	  xgdt = new (BASE_SHMINFO) EVO_GDT ( name );

    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we want the flow tool
                                                        // to reread the subflow when this message is recieved
    XFlush(gcm->get_display());            // now flush that message out quickly

	}
    }
  set_gdt ( xgdt );
}

void generic_instrument::reset_gui()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::reset_gui()"  );
  if (gdtobject) gdtobject->Zap();  // clear the tree
  //  set_diagram_name ( NULL );
  // delete the diagram tabs

  // if (diagram_view[0]) diagram_view[0]->Zap();
  if (spreadsheet_view)
    {
      // spreadsheet_view->capture_view(); // 112615 (done in 112919) cols resize to defaults
      spreadsheet_view->Zap();
    }
  set_view_core(-1);
  set_view_guid(-1);

  set_view_tab(0);
  nbook->select_tab (get_view_tab());  // when new object loads, switch back to sheet.
}

/// load in GDT object, it may be NULL.
void generic_instrument::set_gdt ( EVO_GDT *gdtx )
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::set_gdt(0x%X) current 0x%X",
	     gdtx, gdtobject->get_object() );

  if ( gdtobject->get_object() == gdtx ) // hey, its the same object.
    {
      update_gdt_display(); // just freshen up a bit.
    }
  else // setup everything
    {
      SharedMemory::lock shmLock; // get semaphore
      reset_last_viewed(); // clear diagram decider stuff.
      reset_gui(); // cleanup sheet, dump unused tabs/diagrams
	  // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
      gdtobject->set_object(gdtx, this); // tell the tree there is a new object
      if (gdtobject) // got a live one
	{
	  // load_instrument(); //attempt to install existing sm instrument
	  do_decoupled_load_instrument(); // run decoupled to get out of
	}                                 // a motif callback.
      if ( gdtx == NULL )
	if (get_sheet_view())
	  get_sheet_view()->RedrawAll();
    }
}

const char* generic_instrument::get_pingroup()
{
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      return gdt->GetPinGroupStr();
    }
  return NULL;
}

Expr* generic_instrument::get_pingroupexpr()
{
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      return gdt->GetPinGroupExprPtr();
    }
  return NULL;
}

/// given the index (ss row), get the core index and the row index for this row.
int generic_instrument::get_position(int index, int &core, int& row)
{
  // 115015 2007-08-31 MEM
  TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::get_position (%d)", index );

  EVO_GDT *gdt = get_gdt();
  gdt_tree_house *thouse = get_gdtobject(); ///< get flattened gdt object container
  if (thouse && gdt)
    {
          gdt_tree_node * tnode = (gdt_tree_node*)thouse->get_visible(index);
          if(tnode)
          {
                  SharedMemory::lock shmLock; // get semaphore
                  EV_GDTCore * gdt_core = tnode->get_core();
                  core = gdt->WhichGDT(gdt_core);
                  row = tnode->get_row();
                  return 0;
          }
    }
  return 1;

}


int generic_instrument::set_pingroup(const char *str, int core, int row)
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::set_pingroup (%s, %d, %d)", EV_NS(str), core, row );
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      int ret = 0;
      SharedMemory::lock shmLock; // get semaphore
      gdt->AddPinGroup(core, row, str);

      // mmirzoya - SPR 144834 commented unnecessary refreshing.
      //do_refresh(); // now needs to talk to gdt
      return 0;
    }
  return 1;
}



int generic_instrument::set_instruments(const char *str)
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::set_instruments (%s)", EV_NS(str) );
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      int ret = 0;
      SharedMemory::lock shmLock; // get semaphore
      gdt->AddPinGroup(GDT_ANY_CORE, GDT_ANY_ROW, str); //ChangeInstrumentNames(str);
      do_refresh(); // now needs to talk to gdt
      return 0;
    }
  return 1;
}

const char* generic_instrument::get_instruments()
{
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      return gdt->GetInstrumentNames();
    }
  return NULL;
}

int generic_instrument::get_apply_interlock() // 10/19/06 VG
{
  return apply_interlock;
}


void generic_instrument::add_diagram ( block_document *dia ) // 126603 refactor diagrams database
{
  m_diagrams.push_back ( dia );
}

block_document *generic_instrument::get_diagram (int indx ) // by index
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_26,0, "generic_instrument::::get_diagram ( %d )", indx );
  return ((block_document*)m_diagrams.at(indx) );
}

block_document *generic_instrument::get_diagram (Widget tabwidget)  // by tab widget
{
  std::intptr_t tabWidgetCast = reinterpret_cast<std::intptr_t>(tabwidget);
  TR_DEBUG2( OPERATOR_TOOL, BIT_26,0, "generic_instrument::::get_diagram ( 0x%X %s )", tabWidgetCast, EV_NS(XtName(tabwidget)) );
  int nn = 0;
  for ( std::vector<block_document*>::iterator it = m_diagrams.begin();
	it != m_diagrams.end(); it++)
    {
     if (((block_document*)*it)->get_canvas() == tabwidget )
	{
	  TR_DEBUG2( OPERATOR_TOOL, BIT_26,0, "generic_instrument::::get_diagram ( 0x%X ) matched at %d", tabWidgetCast, nn );
	  return ((block_document*)m_diagrams[nn] );
	}
      nn++;
    }
  return NULL;
}

block_document *generic_instrument::get_diagram (int gdttype, int hwtype, int linknum)
{
  int nn = 0;
  TR_DEBUG3( OPERATOR_TOOL, BIT_26,0, "generic_instrument::::get_diagram (%d,%d,%d )", gdttype, hwtype, linknum  );
  for ( std::vector<block_document*>::iterator it = m_diagrams.begin();
	it != m_diagrams.end(); it++)
    {
      if (((block_document*)*it)->am_i (gdttype, hwtype,linknum ) )
	{
	  TR_DEBUG1( OPERATOR_TOOL, BIT_26,0, "generic_instrument::::get_diagram () found at %d", nn );
	  do_refresh();
	  
	  return ((block_document*)m_diagrams[nn] );
	}
      nn++;
    }
  return NULL;
}

int generic_instrument::num_diagrams() const // num of
{
  return m_diagrams.size();
}

// determine if the diagram names in the core match the shown diagrams 7-16-08 VG
int generic_instrument::diagrams_changed()
{
  int diagram_change = false; // no changes by default
#if 0
  EV_GDTCore *dcore = NULL;
  EVO_GDT *gdt = NULL;

  gdt = get_gdt(); // returns the currently loaded EVO_GDT
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      dcore = gdt->GetGDT ( get_view_core() );  // use the current view core
      if (dcore) // now check diagram filenames vs what is in the core
	{
	  int dd=0;
	  for (dd=0; dd<MAX_DIAGRAMS; dd++)
	    {
#if DIAGRAMM
	      TR_DEBUG2( OPERATOR_TOOL, BIT_16,0,
			 "generic_instrument::diagrams_changed () compare diagram[%d] = 0x%X",
			 dd,  diagram_view[dd] );
	      if ( diagram_view[dd] ) // diagram page exists
		{
		  TR_DEBUG3( OPERATOR_TOOL, BIT_16,0,
			     "generic_instrument::diagrams_changed() compare[%d] %s = %s",
			     dd, EV_NS(dcore->GetLinkDisplay(dd)),
			     diagram_view[dd]->compare_name ( dcore->GetLinkDisplay(dd))?"true":"false" );

		  if ( diagram_view[dd]->compare_name ( dcore->GetLinkDisplay(dd) ) == false )
		    diagram_change = true;
		}
#endif
	    }
	}
    }

#else

  diagram_change = true; // 126603

#endif
  return diagram_change;
}

/// sets the diagram views -- use unison methodology
void generic_instrument::install_diagrams( EV_GDTCore *core )
{
  EV_GDTCore *dcore = NULL;
  EVO_GDT *gdt = NULL;
  GDTPinId *mypin = NULL;
  guid current_guid = 0;
  int ct = 0, dt = 0, hwt = -1;

  { // do sem stuff
    SharedMemory::lock shmLock; // get semaphore
    gdt = get_gdt(); // returns the currently loaded EVO_GDT
    if (gdt)
      {   // get the current state of sm information
	current_guid = gdt->get_diagram_pin(); // cache this for getting the HW TYPE
	EV_GDTCore *corex= gdt->GetGDT (gdt->get_diagram_core()); // get current core
	mypin = corex->GuidToPin(current_guid);  // find the current guid
	dcore = gdt->GetGDT ( get_view_core() );
	TR_DEBUG5( OPERATOR_TOOL, BIT_18,0,
		   "generic_instrument::install_diagrams (0x%X) dcore[%d] = 0x%X %s vs %s",
		   core, gdt->get_diagram_core(),
		   dcore, dcore ?dcore->GetTypeName():"NOTYPE", core ?core->GetTypeName():"NOTYPE" );
	if (core) ct = (int)core->GetType();
	//	UTL_RESOURCE_MANAGER *tempManager = UTL_RESOURCE_MANAGER::instance();
	if ( mypin)
	  {
	    TR_DEBUG1( OPERATOR_TOOL, BIT_18,0,
		       "generic_instrument::install_diagrams() pin %s",
		       mypin->get_name() );
		       // EV_NS(tempManager->GetHardwareTypeName (pin_hw_type ))  );
	  }
      }

  }

  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::install_diagrams (0x%X) building %s",
	     core, core?core->GetTypeName():"NULL"  );

  block_document *blockd = NULL;
  int nn = 0;
  while ( nbook->num_tabs() > 1 ) // whack a mole pages
    {
      nbook->delete_tab(1);
    }

  if (core)
    {
      int diagram_count = 0, links = core->NumLinks();  // find the number of links in the core
      for ( nn=0; nn<links; nn++) // search the links for hwtype
	{
	  TR_DEBUG6( OPERATOR_TOOL, BIT_18,0,
		     "generic_instrument::install_diagrams(%d) link[%d] = %s, %s, %s, hwtype = %d",
		     links, nn,
		     EV_NS(core->GetLinkName(nn)),
		     EV_NS(core->GetLinkDisplay(nn)),
		     EV_NS(core->GetLinkTab(nn)),
		     core->GetLinkHwtype(nn) );

	  hwt = core->GetLinkHwtype(nn);  // get the link hwtype
            // create the new pages, titles
            blockd = DiagramFactory ( nbook->get_manager(), ct, hwt, nn );
            TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
                       "generic_instrument::install_diagrams() blockd=0x%X, hwt=%d",
                       reinterpret_cast<std::intptr_t>(blockd), (int)hwt  );
            if (blockd)
            {
                TR_DEBUG2( OPERATOR_TOOL, BIT_18,0, "generic_instrument::install_diagrams()[%d] %s",
                           diagram_count, blockd->to_string() );
                // blockd->set_instrument(this, nn, hwt );
                // blockd->load_diagram( core, nn, hwt );  // do we need to do this??
                char dname[1024];
                memset( dname, 0, sizeof(dname));
                sprintf ( dname, "%s", EV_NS( core->GetTypeName()));
                TR_DEBUG2( OPERATOR_TOOL, BIT_18,0, "generic_instrument::install_diagrams()[%d] name %s",
                           diagram_count, dname );
                // -- note these tabs will be renamed downstream ...
                // insert a new tab name, child

                TR_DEBUG3( OPERATOR_TOOL, BIT_18,0, "generic_instrument::install_diagrams()[%d] canvas 0x%x %s",
                           diagram_count, reinterpret_cast<std::intptr_t>(blockd->get_canvas()), XtName(blockd->get_canvas()) );

                Widget p1 = XtParent(blockd->get_canvas());
                TR_DEBUG3( OPERATOR_TOOL, BIT_18,0, "generic_instrument::install_diagrams()[%d] parent1 0x%x %s",
                           diagram_count, reinterpret_cast<std::intptr_t>(p1), XtName(p1) );

                Widget p2 = XtParent(p1);
                TR_DEBUG3( OPERATOR_TOOL, BIT_18,0, "generic_instrument::install_diagrams()[%d] parent2 0x%x %s",
                           diagram_count, reinterpret_cast<std::intptr_t>(p2), XtName(p2) );

                nbook->insert_tab( diagram_count+1, dname, p2 );

                // try this to update the diagrams...126603
                blockd->refresh_controls();


                diagram_count++;
            }
            // set_diagram_view( nn, blockd );
	}
    }
}

int generic_instrument::load_instrument() // instrument and resource select is complete
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::load_instrument() interlock = %d gdt=0x%X",
	     apply_interlock, get_gdt() );

  apply_interlock++;  // dont allow an apply to happen here...

  SharedMemory::lock shmLock; // get semaphore

  //step 1 : got site ? ( we cant fail this test...)
  // note: we should be looking to see if the site is locked
  // from the sites dialog box ... ev_NoSite = (ev_MaxSite + 2);

  int site = EV_CURTP->GetDisplayableSite(); // get the resource for the pin at the display site,
                                             // this is the way the debug tools do it.
  set_site_view (site);
  TR_DEBUG1( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::load_instrument() disp site = %d", site );

  // step 2 : got an object ?
  if ( get_gdt() == NULL )
    {
      AlertStatus ( "There is no GDT object loaded." );
      return False;
    }

//   // step 3: pingroup
//   if ( get_pingroup() == NULL && get_instruments() == NULL )
//     {
//       //dont annoy the users...  AlertStatus ( "There are no pingroups or instruments defined." );
//       return False;
//     }

   //step 4: if we got here, continue loading
  EVO_GDT *loading_gdt = get_gdt();
  TR_DEBUG1( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::load_instrument() gdt = 0x%X", loading_gdt );

  // check that all the gdts are initialized
  if (loading_gdt)
    {
      int coren = 0;
      for ( coren=0; coren< loading_gdt->NumGdt(); coren++)  // walk thru cores
      {      // get number of properties for this gdt
	  if ( loading_gdt->GetGDT (coren)
	       && loading_gdt->GetGDT(coren)->NumProperties() == 0
	       && loading_gdt->GetGDT(coren)->IsInitFailed() == GDT_INIT_CTOR )
          {
              loading_gdt->DecomposePins(); // do an execute discovery to wake up the cores...
              break;
          }
      }
      do_refresh();
      //always poll, look at selected sites, and states of the sites
      loading_gdt->CheckSiteCapabilities();
    }

  if ( loading_gdt )
    {
      loading_gdt->SetControlNumber( get_fmtnum() ); // 127039

      // set row,col scroll position == 0
      if (spreadsheet_view)
	{
	  spreadsheet_view->ScrollVertically(0);
	  spreadsheet_view->ScrollHorizontally(0);
	}


      TR_DEBUG1( OPERATOR_TOOL, BIT_18,0, "generic_instrument::load_instrument() walk %d cores",
		 loading_gdt->NumGdt() );

      // walk thru cores, cache(create) diagrams -- use the unison methodology
      int ct = -1, pins = 0, hwt = -1, nn = 0, links = 0, coren = 0;
      EV_GDTCore *corex= NULL;
      GDTPinId *ipinx = NULL;
      for ( coren=0; coren< loading_gdt->NumGdt(); coren++)
	{
	  corex = loading_gdt->GetGDT (coren); // get current core
	  if (corex)
	    {
 	      ct = (int)corex->GetType();
	      links = corex->NumLinks();  // find the number of links in the core
      TR_DEBUG4( OPERATOR_TOOL, BIT_18,0, "generic_instrument::load_instrument() core[%d] %d = 0x%X, nl=%d ",
			 coren, ct, reinterpret_cast<std::intptr_t>(corex),  links );
	      for ( nn=0; nn<links; nn++) // search the links for hwtype
		{
		  hwt = corex->GetLinkHwtype(nn); // should be -1 for legacy
		  // check to see if we already have it
		  if ( get_diagram (ct, hwt, nn ) == NULL ) // gdttype, hwtype, linknum
		    {
		      block_document *blockd = DiagramFactory ( nbook->get_manager(), ct, hwt, nn );
		      if (blockd)
			{
			  blockd->load_diagram( corex, nn, hwt );
			  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
			    "generic_instrument::load_instrument() loaded diagram %s, ctrls=%d, pics=%d",
				     blockd->to_string(), blockd->num_controls(), blockd->num_pictures() );
			}
		    }
		}
	    }
	}

      TR_DEBUG1( OPERATOR_TOOL, BIT_18,0, "generic_instrument::load_instrument() GDT loaded %d diagrams.",
			   num_diagrams() );
      int nm=0, nmax= num_diagrams();
      for ( nm=0; nm<nmax; nm++ )
	{
	  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
		     "generic_instrument::num_diagrams() diagram[%d] = 0x%X, %s",
		     nm, get_diagram(nm), get_diagram(nm)->to_string() );
	}

      // this is the ALL SITES check
      all_sites = loading_gdt->GetSiteOverlay(); // 111933
      loading_gdt->SetSiteMaster ( site );
      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
		 "generic_instrument::load_instrument() overlay = %d, master site = %d", all_sites, site );

      // sync object info into local caches
      gdtobject->recache_gdt(this); // transfer to object heirarchy to internal cache
      TR_DEBUG0( OPERATOR_TOOL, BIT_18,0,
		 "generic_instrument::load_instrument() done with recache_gdt" );

      // diagram core,row - establish a good initial value if it doenst have one

      int dcore = loading_gdt->get_diagram_core();
      int dguid = loading_gdt->get_diagram_pin();
      EV_GDTCore *core1 = loading_gdt->GetGDT (dcore);

      TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
      	 "generic_instrument::load_instrument() initial diagram decider(tm) guid%d, core[%d] = 0x%X",
		 dguid, dcore, core1 );

      // is this diagram spec viable ?
      if (gdtobject->find_indexed(core1, dguid) == -1 ) // not currently visualized...
	{
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::load_instrument() diagram decider(tm) guid%d, core%d not indexed",
		     dguid, dcore );

	  // on a lark - lets see what the last valid setting was..
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::load_instrument() diagram decider(tm) last valid = core%d guid%d",
		     get_last_core(), get_last_guid() );

	  if ( get_last_core() > -1
	       && get_last_guid() > 0
	       && gdtobject->find_indexed(loading_gdt->GetGDT(get_last_core()), get_last_guid()) > -1
	       && ( dcore != get_last_core() || dguid != get_last_guid() )
	       && dcore > -1
	       && dguid > 0 )  // we can do this!
	    {
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
			 "generic_instrument::load_instrument() diagram decider(tm)retro, picks %d, guid%d",
			 get_last_core(), get_last_guid() );
	      set_view_row (get_last_core(), get_last_guid() );
	    }
	  else if ( EV_CURTP->GetViewableSites().NumberOfSites() == 0 ) // 116394 display exception
	    {
	      set_view_row (get_last_core(), get_last_guid() ); // 120263 05-20-2008 AE (was -1, -1)
	      core1 = NULL;           // bang!
	      nbook->select_tab(0);   // oops
	      TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
   "generic_instrument::load_instrument() diagram decider(tm) viewable sites is 0 ... %d %d %d - eob",
			 get_view_core(), get_view_guid(), get_view_tab() );
	    }
	  else if (gdtobject->num_indexed() == 0 ) // no contents
	    {
	      set_view_row ( -1,-1 ); // boom.
	      core1 = NULL;           // bang!
	      nbook->select_tab(0);   // oops
	      TR_DEBUG0( OPERATOR_TOOL, BIT_18,0,
		   "generic_instrument::load_instrument() diagram decider(tm), no indexes - eob" );
	    }
	  else // should be something alive, find it
	    {
	      // try the 1st guid in a core ...
	      int firstocore = gdtobject->first_indexed (core1);
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
       "generic_instrument::load_instrument() diagram decider(tm), core%d firstindex guid%d, working...",
			 dcore, firstocore);
	      if ( firstocore < INVALID_GUID ) // nope, nutin there in that core
		{
		  // try the 1st core maybe that will work
		  firstocore = gdtobject->first_indexed ( loading_gdt->GetGDT(0) );
		  if ( firstocore > INVALID_GUID )
		    {
		      set_view_row ( 0, firstocore );
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
       "generic_instrument::load_instrument() diagram decider(tm)1, picks %d, guid%d",
			0,  firstocore );
		    }
		  // else we dont set anything...
		}
	      else // yes, that will work.
		{
		  set_view_row ( dcore, firstocore );
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
       "generic_instrument::load_instrument() diagram decider(tm)2, picks %d, guid%d",
		  dcore, firstocore );
		}
	    }
	}
      else if (dcore == -1) // not set, try 1st core
	{
	  int first = gdtobject->first_indexed ( loading_gdt->GetGDT(0) );
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
   "generic_instrument::load_instrument() diagram decider(tm), core%d first core 0 index = %d",
		     dcore, first );
	  if ( first > INVALID_GUID )
	    {
	      set_view_row ( 0, first  );
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
       "generic_instrument::load_instrument() diagram decider(tm)3, picks %d, guid%d",
		   0, first );
	    }
	}
      else // its ok. set it
	{
	  set_view_row ( dcore, dguid );
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
       "generic_instrument::load_instrument() diagram decider(tm)4, picks %d, guid%d",
			  dcore, dguid );
	}

      // done with diagram decisions here

      // get the diagram row and load up that cores diagrams.
      install_diagrams ( core1 );

      if (spreadsheet_view)
	spreadsheet_view->fix_tab_names ( nbook, core1 );  // fix the tab names

      update_gdt_display(); // update the screen a little

      apply_interlock = 0;  // allow an apply to occur after this point

      return True;
    }

  apply_interlock = 0;  // allow an apply

  AlertStatus ( "Did not load GDT." );
  return False;
}

void generic_instrument::update_gdt_display( int reload_inst ) // 10-16-06 VG
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument::update_gdt_display(%s)", reload_inst?"true":"false"  );

  gdtobject->recache_gdt(this); // re-fetch combobox information from shared memory 111561

  if (reload_inst)
    {
      /// gdtobject->recache_gdt(); // transfer to gui

      // tell views about the current core set
      if (spreadsheet_view)
	spreadsheet_view->set_instrument ( (generic_instrument*)this );
    }


  // 142224 check to see if the formerly set diagram is still valid
  {
    EVO_GDT *my_gdt = get_gdt();
    if( my_gdt)
    {
      int tree_index = -1;
      int dcore = my_gdt->get_diagram_core();
      int dguid = my_gdt->get_diagram_pin();
      EV_GDTCore *core1 = my_gdt->GetGDT (dcore);

      // 144015 MEM changed to try and keep the selected pin selected
      if(gdtobject->find_indexed(core1, dguid) == -1 ) // not currently visualized...
      {
        bool okToAdvance = true;
        gdt_tree_node *node = NULL;
        if(spreadsheet_view)
        {
          node = spreadsheet_view->get_currently_set( );
          if(node && node->get_core() != core1)
          {
            node = NULL;
          }
          else if(node && node->get_type() == TF_TREE_FILE)
          {
            okToAdvance = false;
          }
        }
        if(node == NULL)
        {
          // see if we can move up to the parent.
          node = gdtobject->find_core_header (core1); // starting point
          if(node)
          {
            node = (gdt_tree_node*)node->get_next();
            if(node && node->get_core() != core1)
            {
              node = NULL;
            }
          }
        }
        if(node)
        {
          EV_GDTCore *next_core = node->get_core();
          set_view_row( my_gdt->WhichGDT(next_core), node->get_handle() );
          dguid = my_gdt->get_diagram_pin();
          install_diagrams( next_core );
          if(spreadsheet_view)
          {
            spreadsheet_view->fix_tab_names ( nbook, core1 );  // fix the tab names
            spreadsheet_view->RedrawAll();
          }
        }

        // This is a 3 step block: 1) try to get the new tree_index, 2) if not found or
        // 3) node is NULL then do the next_diagram as was previously done.
        tree_index = gdtobject->find_indexed(core1, dguid);
        // go there if we can
        if (tree_index != -1 && node && spreadsheet_view) // find a new place, use an existing call
          spreadsheet_view->go_to_diagram(tree_index, node, nbook);

        // now go to the one we can find
        TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
                   "generic_instrument::update_gdt_display(%s) cant find core[%d] pin[%d] doing next_diagram",
                   reload_inst?"true":"false", dcore, dguid );
        if(spreadsheet_view && okToAdvance) // find a new place, use an existing call
          spreadsheet_view->next_diagram();

      }
    }
  }

  // only do the visible one?

  if (nbook) // now - reset tab back to what it used to be.
    {
      int tabx = nbook->selected_tab();
      TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
		 "generic_instrument::update_gdt_display(%s) get_view_tab = %d current tab = %d",
		 reload_inst?"true":"false",  get_view_tab(), tabx );

      if ( tabx != get_view_tab() )
	nbook->select_tab ( get_view_tab() );
    }

  // ask tabby for for the selected page ...
  int page = nbook->selected_tab();

  if (page == 0)
    {
      refresh_diagrams( False ); // 127039 new for changes in the diagram system
      if (spreadsheet_view)
	{
	  spreadsheet_view->resync_size();  // make it fill out
	  spreadsheet_view->RedrawAll();
	}
    }
  else if ( page > 0 )
    {
      refresh_diagrams( True );
      // it needs this to be done also...
      spreadsheet_view->resync_size();  // make it fill out
      spreadsheet_view->RedrawAll();
    }

  check_instrument_errors(); // 111930 check for pending objects

  hide_unused_cols(); // 163915 add this function to hide all columns which not used from any loaded pins
}

void generic_instrument::refresh_diagrams( int visible_only )
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "generic_instrument:: refresh_diagrams(%s) nbook=0x%X ",visible_only?"true":"false", nbook );
  if (nbook)
    {
      if (visible_only)
	{
	  int page = nbook->selected_tab();
	  if ( page > 0 )
	    {

	      Widget canvas = NULL, tabw = nbook->get_tab_widget (page); // gets scrolled win for this page number...
	      XtVaGetValues( tabw, XmNworkWindow, &canvas, NULL); //127039 extract canvas from scrolled window
	      block_document *bd = get_diagram (canvas); // by tab widget
	      if (bd)
		bd->refresh_controls();
	    }
	}
      else
	{
	  for ( std::vector<block_document*>::iterator it = m_diagrams.begin();
		it != m_diagrams.end(); it++)
	    {
	      ((block_document*)*it)->refresh_controls(true); // added true...
	    }
	}
    }
}


void generic_instrument::do_reference()
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::do_reference(), sem=%d ",
	     SharedMemory::Locked() );

  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      if (gdt)
	{
	  SharedMemory::lock shmLock; // get semaphore
	  // gdttreeata->ExecStoredToHardware();
	  gdt->set_execute_command( GDT_EXEC_STORED_TO_PROPERTY, 0,0 );
	  EV_Command ( EXEC_GDTTOOL, *gdt );
	  // EV_Command ( EXEC_OBJECT, *gdtobject );
	  // EV_Command ( EXEC_HWTOOL, *gdtobject );
	}

      if (spreadsheet_view)
	spreadsheet_view->RedrawAll();
      refresh_diagrams();
    }
}

void generic_instrument::do_recall()
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::do_recall(), sem=%d ",
	     SharedMemory::Locked());
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      ///// gdttreeata->StoredToEdit();
      AlertStatus ( "Not Implemented!" );
    }

  if (spreadsheet_view)
    spreadsheet_view->RedrawAll();
  refresh_diagrams();

}

#define GDT_APPLY_TO 25

void generic_instrument::do_apply()
{
   TR_DEBUG3( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::do_apply() interlock=%d, sem=%d, toolfrozen=%d",
	     apply_interlock, SharedMemory::Locked(), get_frozen() );

  if ( get_frozen() ) // 123169 check for freeze
    {
      AlertStatus ( FROZEN_MESSAGE );
      return;
    }

  int spin_counter = 0;
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      apply_interlock++;  // dont allow an apply to happen here...
      struct timespec stime = {0, 100000000}; // 0.1 second
      GDT_EXEC_COMMAND current_cmd = GDT_EXEC_NONE;

      {
	  SharedMemory::lock shmLock; // get semaphore
	  current_cmd = gdt->get_execute_command(); // what is it now?
      }

      while ( current_cmd  != GDT_EXEC_NONE
	      && spin_counter < GDT_APPLY_TO ) // whoa! its doing a command!
	{                            // wait until its done or bail!
 	  nanosleep(&stime, 0);      // spin wheels!
	  spin_counter++;
	  TR_DEBUG4( OPERATOR_TOOL, BIT_11,0,
	     "SPIN generic_instrument::do_apply() interlock=%d, imm mode=%d, spincount=%d cmd=%s",
		     apply_interlock, get_apply_immediate(), spin_counter, GdtExecCommandName( gdt->get_execute_command()) );
	  SharedMemory::lock shmLock; // get semaphore
	  current_cmd = gdt->get_execute_command(); // what is it now?
	}

      if ( current_cmd == GDT_EXEC_NONE ) // we are clear to continue
	{
	  SharedMemory::lock shmLock; // get semaphore
	  gdt->set_execute_command( GDT_EXEC_APPLY_TO_PROPERTY, 0,0 );
	  boolean gotc = EV_Command ( EXEC_GDTTOOL, *gdt ); // 3rd

	  TR_DEBUG3( OPERATOR_TOOL, BIT_11,0,
		     "generic_instrument::do_apply() interlock=%d, imm mode=%d, cmd=%d",
		     apply_interlock, get_apply_immediate(), gotc );

          UpdateStatus (""); // clear any error from the dashboard
	  update_gdt_display(False); // 10-16-06 VG
	}
      else
	{
	  AlertStatus ( "Apply command timed out - a command is still in progress." );
	}
    }
  apply_interlock = 0;  // allow an apply
  TR_DEBUG0( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::do_apply() end" );
}

void generic_instrument::do_refresh()
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::do_refresh () interlock=%d, sem=%d, toolfrozen=%d",
	     apply_interlock,SharedMemory::Locked(), get_frozen());

  if ( get_frozen() ) // 123169 check for freeze
    {
      AlertStatus ( FROZEN_MESSAGE );
      return;
    }

  apply_interlock++;  // dont allow an apply to happen here...
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      gdt->set_execute_command( GDT_EXEC_PROPERTY_TO_APPLY, 0,0 );
      EV_Command ( EXEC_GDTTOOL, *gdt );
    }

  // UpdateStatus ( "Refreshed tool data.");


  UpdateStatus (""); // clear any error from the dashboard
  update_gdt_display(False); // 10-16-06 VG
  apply_interlock = 0;  // allow an apply
}

int generic_instrument::do_pushbutton ( const char *button_name, int coren )
{
  TR_DEBUG5( OPERATOR_TOOL, BIT_17,0,
	     "generic_instrument::do_pushbutton (%s, %d )interlock = %d, sem=%d, toolfrozen=%d",
	     EV_NS(button_name),
	     coren,
	     apply_interlock,
	     SharedMemory::Locked(),
	     get_frozen());

  if ( get_frozen() ) // 123169 check for freeze
    {
      AlertStatus ( FROZEN_MESSAGE );
      return 0;
    }

  apply_interlock++;  // dont allow an apply to happen here...
  EVO_GDT *gdt = get_gdt();
  if (gdt)
    {
      SharedMemory::lock shmLock; // get semaphore
      EV_GDTCore *core = NULL;
      int myop = -1;

      core = gdt->GetGDT ( coren ); // returns editable GDT
      if ( core ) // look thru the cores for a name match ...
	{
	  myop = core->GetOperationIndex ( button_name ); // genuis, can't tell if we got a bad one.
	  if (myop != -1 )
	    {
	      gdt->set_execute_command( GDT_EXEC_DO_OPERATION, myop, coren );
	      if ( EV_Command ( EXEC_GDTTOOL, *gdt ) )
		; // UpdateStatus ( "Executed operation" );

	      if (spreadsheet_view)
		spreadsheet_view->RedrawAll();
	      refresh_diagrams();
	      apply_interlock = 0;
	      return 1;
	    }

	  // it wasnt an operation, check the links
	  myop = core->GetLinkIndex( button_name );
	  if ( myop != -1 ) // found one, try to load it
	    {
	      // tell the notebook to swtich to that page plus 1 (for the spreadsheet tab)
	        nbook->select_tab (myop+1); // select this tab, optional tab redraw

	      // fini
		  apply_interlock = 0;  // allow an apply
		  return 1; // we did ok.
	    }
	}
    }
  apply_interlock = 0;  // allow an apply
  return 0; // failed
}

#define GDT_CHECK_TO 30

void generic_instrument::do_propertycheck ( int, int )  // property check
{
}

void generic_instrument::create_notebook( Widget Parent )
{
  XmString tab_button_string = NULL;
  Widget nb_page = NULL;
  cSheet *theSheet = NULL;
  block_document *theDiagram = NULL;

  theSheet = new cSheet; // always create the spreadsheet as page 0 of the tabby

  // notebook
  //  nbook = new evm_tab_manager ( Parent, EVM_TAB_BOTTOM, 7 );
  nbook = new gdt_tab_manager ( Parent, EVM_TAB_TOP, 7 ); // evm_tab_manager

  nbook->set_call_data(this); // need this for page change callback

  nbook->add_page_change ( page_change_callback );  // user callback when pages are changed
  nbook->delete_page  ( page_delete_callback );  // user callback when pages are changed

  Widget nbook_parent = nbook->get_manager(); // get the parent for creating page widgets

  // make a form
  setupForm = XtVaCreateManagedWidget("setupform",
					    xmFormWidgetClass, nbook_parent,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNrefigureMode, True,
					    XmNallowResize, True,
					    NULL );
  // make the page 0 spreadsheet assembly
  scrolledWindow = XtVaCreateManagedWidget("sheetScrolledWindow",
					   xmScrolledWindowWidgetClass, setupForm,
					   XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					   XmNrefigureMode, True,
					   XmNallowResize, True,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_FORM,
					   NULL );
  hscrollBar = XtVaCreateManagedWidget ("sheetHScroll",
					xmScrollBarWidgetClass, scrolledWindow,
					XmNorientation, XmHORIZONTAL,
					XmNheight, 16,
					NULL );
  vscrollBar  = XtVaCreateManagedWidget ("sheetVScroll",
					 xmScrollBarWidgetClass, scrolledWindow,
					 XmNorientation, XmVERTICAL,
					 XmNwidth, 16,
					 NULL );
  spreadsheet = XtVaCreateManagedWidget("spreadsheet",
					spreadsheetWidgetClass, scrolledWindow,
					//   XmNheight, 175,
					NULL);
  XmScrolledWindowSetAreas( scrolledWindow, hscrollBar, vscrollBar, spreadsheet );

  XtVaSetValues (  spreadsheet, spreadsheetNinterface, theSheet,
		   spreadsheetNhScrollBar, hscrollBar,
		   spreadsheetNvScrollBar, vscrollBar,
		   NULL );

  // add our radical row 0 updater
  theSheet->add_row0_updater();

  // make a formulabar...
  formulaText = XtVaCreateManagedWidget("formulaText",
					xmTextWidgetClass, setupForm,
					XmNtopAttachment, XmATTACH_FORM,
					XmNrightAttachment, XmATTACH_FORM,
					XmNleftAttachment, XmATTACH_FORM,
					XmNbottomAttachment, XmATTACH_NONE,
					NULL );

  XtUnmanageChild (formulaText); // decide later if it is to be shown

  nbook->insert_tab( 0, "Spreadsheet View", setupForm ); // insert a new tab name, child

  set_sheet_view ( theSheet );  // sets the sheet view
  set_sheet_formula ( formulaText );  // sets the sheet view
}


// grow table hack  1/15/08 VG
// this will lock the table bottom and right sides to the edge of the diagram.
// all controls that may be present in this area may be inoperable.
void try_resize_handler ( Widget, XtPointer clientdata, XEvent *event )
{
  block_document *blocdoc = (block_document *)clientdata;
  switch ( event->type )
    {
    case ConfigureNotify :
      {
	if (blocdoc)
	  {
	    control_list *ctrls = blocdoc->get_controls();
	    if (ctrls)
	      {
		control *ctrl = NULL;
		int nn=0, num = ctrls->get_last() + 1;
		for ( nn=0; nn<num; nn++)
		  {
		    ctrl = ctrls->get_control ( nn );
		    if (ctrl && ctrl->get_type() == ct_table )
		      {
  			if ( event->xconfigure.width > (ctrl->get_x1() + 10) // resize table assembly
  			     && event->xconfigure.height > (ctrl->get_y1() + 10) )
			  ctrl->set_geo ( ctrl->get_x1(),
					  ctrl->get_y1(),
					  (event->xconfigure.width - ctrl->get_x1() - 5),
					  (event->xconfigure.height - ctrl->get_y1() - 5) );
			else // weve gone wrong -- just restore stuff
			  ctrl->set_geo ( ctrl->get_x1(), ctrl->get_y1(), ctrl->get_x2(), ctrl->get_y2() );
		      }
		  }
 	      }
	  }
      }
      break;
    default: break;
    }
}


block_document *generic_instrument::DiagramFactory( Widget parent, int gdttype, int hwtype, int lnknum )
{
  // 126603 look to see if weve already created this thing, and if so, just return it.
  block_document *wtf = get_diagram ( gdttype, hwtype, lnknum );

  TR_DEBUG5( OPERATOR_TOOL, BIT_7, 0, "generic_instrument::DiagramFactory (%s,%d,%d,%d) = 0x%X ",
	     EV_NS(XtName(parent)), gdttype, hwtype, lnknum, reinterpret_cast<std::intptr_t>(wtf) );


  if (wtf) return wtf;

  // else construct it ...

  char xname[32];
  memset ( xname, 0, sizeof(xname));
  sprintf ( xname, "Sw%d-%d-%d", gdttype, hwtype, lnknum );
  //make a gdt block scrolled window...
  Widget sw2 = XtVaCreateManagedWidget(xname, xmScrolledWindowWidgetClass, parent,
				       XmNscrollingPolicy, XmAUTOMATIC,
				       NULL );
  //make a gdt block diagram window...
  Widget canvas = XtVaCreateManagedWidget("GdtDrawingArea",
					  xmDrawingAreaWidgetClass, sw2,
					  XmNresizePolicy, XmRESIZE_NONE,
					  XmNheight, YLIMIT,  // 115496 was 600+50,
					  XmNwidth, XLIMIT,   // 115496 was 800+50,
					  NULL);

  XmScrolledWindowSetAreas( sw2, NULL, NULL, canvas );

  block_document *adiagram = new block_document ( canvas );
  if (adiagram)
    {
      XtAddEventHandler ( canvas, ButtonPressMask |  MotionNotify  // add event handler
			  | Button1MotionMask | Button2MotionMask
			  | ButtonReleaseMask // | LeaveWindowMask
			  | KeyPressMask  | ExposureMask
			  | StructureNotifyMask | OwnerGrabButtonMask,
			  False, (XtEventHandler) evm_gdt_events, (XtPointer)adiagram );

      // grow table attempt 1/15/08 VG
      XtAddEventHandler ( XtParent(canvas), StructureNotifyMask, False,
			  (XtEventHandler)try_resize_handler, (XtPointer)adiagram );


      XtUnmanageChild (sw2); // flash reduction

      // 126603 and cache it.
      adiagram->set_instrument( this, lnknum, hwtype );

      add_diagram ( adiagram );
    }

  return adiagram;
}


/**  page_notify_callback is a report after tabby have completed a page change,
     here to insure freshness of data, may be overdoing it ...
     @param widget  the page widget that is now visible
     @param page    the current page number
     @param tabby   pointer to the tab_manager
*/
void generic_instrument::page_change_callback(Widget, XtPointer page, XtPointer notebook )
{
  std::intptr_t pageCast = reinterpret_cast<std::intptr_t>(page);
  TR_DEBUG1( AXIS_TOOL, BIT_7, 0, "page_change_callback() page = %d", pageCast );
  evm_tab_manager *localbook = (evm_tab_manager*)notebook;
  if (localbook)
    {
      generic_instrument *localinst = (generic_instrument*)localbook->get_call_data();
      if ( localinst )
  	{
	  localinst->set_view_tab (pageCast); // log user changing tab...
	  if ( pageCast == 0 )
	    {
	      cSheet *sheet = localinst->get_sheet_view(); // update spreadsheet
	      if ( sheet )
		sheet->RedrawAll();
	    }
	  else
	    localinst->refresh_diagrams(true);
   	}
    }
}

/**  page_delete_callback is a report after tabby before(during)is deleting a page
     @param widget  the page widget that is going away/gone
     @param page    the page number this is being deleted
     @param tabby   pointer to the tab_manager
*/
void generic_instrument::page_delete_callback(Widget, XtPointer /*page*/, XtPointer /*notebook*/ )
{
  TR_DEBUG0( AXIS_TOOL, BIT_18, 0, "page_delete_callback" );
  // architecture changed with multiple tabs, no longer required
//   TR_DEBUG1( AXIS_TOOL, BIT_7, 0, "page_change_callback() page = %d", (int)page );
//   evm_tab_manager *localbook = (evm_tab_manager*)notebook;
//   if (localbook)
//     {
//       generic_instrument *localinst = (generic_instrument*)localbook->get_call_data();
//       if ( localinst )
//   	{
// 	  int real_page = (int)page;
// 	  block_document *diax = localinst->get_diagram_view( real_page-2 );
// 	  if (diax)
// 	    diax->Zap(); // clear out contents for reuse.
//    	}
//     }
}

int generic_instrument::get_active_page() // returns active notebook page
{
  if (nbook)
    return nbook->selected_tab(); // returns the currently selected tab number
  return -1;
}

// 148063 2014-01-29 MEM  removed get_site_toggle

/**
   initializes site toggle array (ported from the prototype).
   Does not require semaphore to add a value.
*  @param index is the index number for the SiteInfo in the
*               SiteInfo array
   @param togg is the created SiteInfo to insert into the SiteInfo array
*/
void generic_instrument::init_site_toggle ( SiteBarMotif* sitebar )
{
  _sitebar = sitebar;
}

/**
   method for determining if a site should be visualized in the
   spreadsheet view. It is a complex and sometimes mysterious problem,
   but it boils down to this : if the site is visible and active, it
   is shown in the tool. If solo is on, only the soloed site is
   shown. A site can only be soloed if it is visible and active.
   Does not require semaphore to return a value.
   @param sitenum is the site number of interest
   @return returns true if the site should be shown, false if not.
*/
Boolean generic_instrument::is_site_shown ( int sitenum )
{
  return _sitebar->IsShown(sitenum);
}

// 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control

/**
   transfer active site state into SitesDataSource. Requires semaphore
   for operation.
   @param suppressRedraw when true will not redraw the site toggle
   buttons. If false, will draw buttons with accurate state information.
   This is defaulted to true.
*/
void generic_instrument::sync_active_sites( Boolean suppressRedraw )
{
  SharedMemory::lock shmLock;

  // 148063 2014-01-29 MEM Updated for the Site Control.
  SitesDataSource *site_data = _sitebar->GetDataSource();
  if (site_data)
  {
	// get the larger of the test active sites or the active sites on the adapterboard.
    int maxsites = EV_CURTP->GetActiveSites().GetMaxSite();

	// get the larger of the test active sites or the active sites on the adapterboard.
    Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
    if (lb && lb->GetMaxSite() > maxsites )
      maxsites = lb->GetMaxSite();

	site_data->SyncSites(maxsites, EV_CURTP->GetActiveSites());

  }
}

/// sets gdt->set_diagram_row and housekeeps.
void generic_instrument::set_view_row ( int diagram_core, int diagram_guid )
{
  TR_DEBUG4( AXIS_TOOL, BIT_18, 0, "generic_instrument::set_view_row(core%d,guid%d) last = core%d, guid%d",
	     diagram_core, diagram_guid, m_last_core, m_last_guid  );
  SharedMemory::lock shmLock;
  if (get_gdt())
    get_gdt()->set_diagram_row ( diagram_core,diagram_guid );
  set_view_core(diagram_core);
  set_view_guid(diagram_guid);
  if (diagram_guid > -1) m_last_guid = diagram_guid;
  if (diagram_core > -1) m_last_core = diagram_core;
}

int generic_instrument::get_last_guid()
{
  return m_last_guid;
}

int generic_instrument::get_last_core()
{
  return m_last_core;
}

void generic_instrument::reset_last_viewed()
{
  m_last_guid = -1;
  m_last_core = -1;
}



void generic_instrument::set_frozen (int value) ///< 123169 is the gdt object frozen
{
  TR_DEBUG2( AXIS_TOOL, BIT_18, 0, "generic_instrument::set_frozen(%d) is %d",
	     value, m_frozen );
  // if we are setting it to true,
  // do some gui greying, if setting to false
  // ungray some stuff.
  SetSensitive (mainWindowForm, !value );
  //SetSensitive( toolbar, value ); // this doesnt do SQUAT

  // go thru the menubar (rowcolumn) menus, except the file menu
  WidgetList items = NULL; // do not free
  int nn = 0, nItems = 0;
  XtVaGetValues( menuBar, XmNchildren, &items, XmNnumChildren, &nItems, NULL);	// 32_to_64_porting
  for(nn=2; nn<nItems; nn++) // skip file,edit menus...
    {
      SetSensitive ( items[nn], !value );
    }

  m_frozen = value;
}

int generic_instrument::get_frozen () ///< 123169 is the gdt object frozen
{
  return m_frozen;
}

int generic_instrument::unfreeze_attampt() ///< 123169 try to thaw a gdt object frozen
{
  TR_DEBUG1( AXIS_TOOL, BIT_18, 0, "generic_instrument::unfreeze_attampt () is %d",
	      m_frozen );
  if ( m_frozen == true )  // thaw only if we have to...
    {
      int frosty = 0;
      // find the gdt pointer, call unfreeze if necessary
      SharedMemory::lock shmLock;
      if ( get_gdt() && get_gdt()->GetFreeze() == 1 )
	{
	  frosty = get_gdt()->Unfreeze(); // request to unfreeze the GDT if the adapterboard is resolved
	  if (frosty == 0 ) // if the gdt is unfrozen, then unfreeze the gui too,
	    {
	      set_frozen(false); // its spring.
	    }
	}
    }
  // otherwise let it stay frozen
  return m_frozen;
}

void generic_instrument::set_fmtnum( int value ) // 127039 add global format string
{
  m_format_num = value;
}

int generic_instrument::get_fmtnum() // 127039 add global format string
{
  return m_format_num;
}

void generic_instrument::hide_unused_cols() // 163915 add this function to hide all columns which not used from any loaded pins
{
   spreadsheet_view->ShowAllHidden();
   std::list<int> unused_cols;
   int colCount = spreadsheet_view->GetNumOfDisplayCols() - 2;
   for(int i = 0; i < colCount; ++i)
   {
      unused_cols.push_back(i + 2);
   }
   gdt_tree_node *tn = (gdt_tree_node*)(gdtobject->get_root_node());
   if(tn)
   {
      tn = (gdt_tree_node*)(tn->get_child());
   }
   while(tn)
   {
      if((tn->get_handle() == 0) && (tn->get_core()))
      {
         for (int i = 0; i < colCount; ++i)
         {
            if(tn->get_core()->GetPropertyName(i))
            {
               unused_cols.remove(i + 2);
            }
         }
      }
      tn = (gdt_tree_node*)(tn->get_next());
   }
   std::list<int>::iterator it = unused_cols.begin();
   std::list<int>::iterator itEnd = unused_cols.end();
   for(; it != itEnd; ++it)
   {
      spreadsheet_view->HideCols(*it, *it);
   }
}

//=================================================================
// list of guid_cacherows, the big lut for the cachetable "pin"
// dimension.
//=================================================================

guidrow_list::~guidrow_list()
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_28,0, "guidrow_list::~guidrow_list() this = %x",this );
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}


void guidrow_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      guid_cacherow * temp = (guid_cacherow *)get_index ( at_index );
      delete temp;
      temp = NULL;
    }
}

//=================================================================
//   derived tree node to contain gdt contents and organization
//=================================================================
//
// usable ctor ?
gdt_tree_node::gdt_tree_node( char ntype, void* ndata )
  : tree_node( ntype, ndata ),
    m_core(NULL),
    m_handle(-1),
    m_row(-1),
    m_parentrow(-1)
{
}

gdt_tree_node::gdt_tree_node( char arg1, EV_GDTCore *arg2, int arg3, int arg4, int arg5 )
  : tree_node( arg1, NULL),
    m_core(arg2),
    m_handle(arg3),
    m_row(arg4),
    m_parentrow(arg5)
{
}

gdt_tree_node& gdt_tree_node::operator = (const gdt_tree_node &other )  // for elist copy
{
  // copy tree_node items
  style_set = other.style_set;
  node_type = other.node_type;       // is it a folder or leaf
  folder_state = other.folder_state;    // if a folder - open or closed?
  selection = other.selection;       // is it known to be selected?
  level = other.level;            // level depth of a folder
  next = NULL;   //   tree_node *next;      // pointer to next link
  parent = NULL; //   tree_node *parent;    // pointer to parent
  child = NULL;  //   tree_node *child;     // pointer to 1st child if a folder?
  data = NULL;   //   void *data;           // pointer to real data ( hidden from tree )
  // copy derived
  m_core = NULL; //   EV_GDTCore *m_core; ///< pointer to core
  m_handle = other.m_handle;      // handle to core guid, (0=header?)
  m_row = other.m_row;          // core row number, -1 if its not a row
  m_parentrow = other.m_parentrow; // parent node row number
  return *this;
}

gdt_tree_node::~gdt_tree_node()
{
  m_core = NULL;
  m_handle = -1;
  m_row = -1;
  m_parentrow = -1;
}

void gdt_tree_node::set_core( EV_GDTCore *arg1 )
{
  m_core = arg1;
}

void gdt_tree_node::set_handle( EV_GDTCore *arg1, int arg2 )
{
  m_core = arg1;
  m_handle = arg2;
}

void gdt_tree_node::set_row( int arg1 )
{
  m_row = arg1;
}

void gdt_tree_node::set ( EV_GDTCore *arg1, int arg2, int arg3, int arg4 )
{
  m_core = arg1;
  m_handle = arg2;
  m_row = arg3;
  m_parentrow = arg4;
}

int gdt_tree_node::get_handle() const { return m_handle; }
int gdt_tree_node::get_row() const { return m_row; }
const EV_GDTCore *gdt_tree_node::get_core() const { return m_core; }
EV_GDTCore *gdt_tree_node::get_core() { return m_core; }
EVD_GDT_TYPE gdt_tree_node::get_gdttype() const
{
  if (m_core)
    {
      SharedMemory::lock shmLock;        // get semaphore
      return m_core->GetType();
    }
  return EVD_GDT_FIRST_INSTRUMENT;
}

const GDTPinId *gdt_tree_node::get_pinid() const
{
  if (m_core)
    {
      SharedMemory::lock shmLock;        // get semaphore
      return m_core->GuidToPin(m_handle);
    }
  return NULL;
}

GDTPinId *gdt_tree_node::get_pinid()
{
  if (m_core)
    {
      SharedMemory::lock shmLock;        // get semaphore
      return m_core->GuidToPin(m_handle);
    }
  return NULL;
}

void gdt_tree_node::set_parent_row_number( int num )
{
  m_parentrow = num;
}

int gdt_tree_node::get_parent_row_number() const
{
  return m_parentrow;
}

// matching method
int gdt_tree_node::is_match ( EV_GDTCore *corex, int handlex )
{
  if (corex == NULL) return false;
  if (handlex == -1) return false;
  if (handlex == INVALID_GUID ) return false;

  if (corex == m_core && handlex == m_handle)
    return true;

  return false;
}

// is it a psr or instrument?
int gdt_tree_node::is_clickable()
{
  // 144015 2012-10-09 MEM Removed the requirement that clickable be in a file type
  // node. The ability to click the floders weas added a few months ago and this
  // function wasn't updated.
  SharedMemory::lock shmLock; // get semaphore
  if(get_pinid())         // no aliens!
  {
    if(get_pinid()->IsAlien() ) return(false); // 144015 MEM so that folders can be clickable too
    return(true);
  }
  return false;
}

void gdt_tree_node::report()
{
  fprintf ( stderr, "Type %s, Level%d, State%d Select%d this=0x%tX,",
	    (node_type == TF_TREE_FILE) ? "file  " : "Folder",
	    level,
	    folder_state,
	    selection, (uintptr_t)this );	// 32_to_64_porting

  if ( parent ) fprintf ( stderr, "Parent=0x%tX, ", (uintptr_t)parent );
  else  fprintf ( stderr, "Parent=NULL, " );
  if ( next )   fprintf ( stderr, "Next=0x%tX, ", (uintptr_t)next );
  else  fprintf ( stderr, "Next=NULL, " );
  if ( child )  fprintf ( stderr, "Child=0x%tX", (uintptr_t)child );
  else  fprintf ( stderr, "Child=NULL" );

  fprintf ( stderr, " core 0x%tX,", (uintptr_t)get_core() );
  fprintf ( stderr, " row %d,", get_row() );
  fprintf ( stderr, " handle %d,", get_handle() );
  fprintf ( stderr, " parenrow %d,", get_parent_row_number() );
  if ( get_core() ) // 142224 add active state reporting
    {
      const GDTPinId *px = get_core()->GuidToPin( get_handle() ); // lookup by guid
      if ( px )
	fprintf ( stderr, " isActive %s", px->IsActive()?"T":"f" );
    }
  fprintf ( stderr, "\n" );
}

const char* gdt_tree_node::tostring()
{
  static char buff1[80];
  sprintf ( buff1, "%s, S:%d L%d { G%d R%d guid%d }",
	    (node_type == TF_TREE_FILE) ? "File" : "Fold",
	    folder_state,
	    level,
	    (int)get_gdttype(),
	    get_row(),
 	    get_handle() );

  return (const char*)buff1;
}


//=================================================================
// derived ev_tree container
//=================================================================


// gdt -> tree building
tree_node *gdt_tree_house::create_root ( const char *name ) // creates the top level folder.
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_19,0, "gdt_tree_house::create_root(%s) ",
	     name?name:"NULL" );
  if ( root_name )
    {
      delete root_name;
      root_name = NULL;
    }
  if ( name )
    {
      int ilen = strlen ( name );
      root_name = new char [ ilen + 1 ];
      strcpy ( root_name, name );
    }
  builder = NULL;
  if ( head ) delete head;
  head = (tree_node *) new gdt_tree_node( TF_TREE_FOLDER, NULL );
  return head;
}

// add a leaf for a core header
gdt_tree_node *gdt_tree_house::add_core_header ( EV_GDTCore *corex )
{
  gdt_tree_node *header = new gdt_tree_node( TF_TREE_FILE, corex, 0, -1 );
  into_folder_last (header, get_root_node() );
  return header;
}

// add leaf for an instrument
gdt_tree_node *gdt_tree_house::add_row_instrument ( int row, EV_GDTCore *corex, int hand )
{
  gdt_tree_node *inst = new gdt_tree_node( TF_TREE_FILE, corex, hand, row );
  into_folder_last ( inst, get_root_node() );
  return inst;
}

// add folder for a pingroup
gdt_tree_node *gdt_tree_house::add_row_pingroup ( int row, EV_GDTCore *corex, int hand )
{
  gdt_tree_node *group = new gdt_tree_node( TF_TREE_FOLDER, corex, hand, row );
  into_folder_last (group, get_root_node());
  return group;
}

// add folder for a pingroup
gdt_tree_node *gdt_tree_house::add_row_pin ( int row, EV_GDTCore *corex, int hand )
{
  gdt_tree_node *root = ( gdt_tree_node *)get_root_node();
  gdt_tree_node *pin = new gdt_tree_node( TF_TREE_FOLDER, corex, hand, row, root->get_row() );
  into_folder_last (pin, root );
  return pin;
}

// add file for a psr relative to a pin, row pin
gdt_tree_node *gdt_tree_house::add_PSR ( gdt_tree_node *parent, int hand )
{
  if (parent == NULL) return NULL;
  gdt_tree_node *psr = new gdt_tree_node( TF_TREE_FILE, parent->get_core(), hand, -1, parent->get_row() );
  into_folder_last (psr, parent);
  return psr;
}

// add folder for a pin relative to a group
gdt_tree_node *gdt_tree_house::add_pin ( gdt_tree_node *parent, int hand )
{
  if (parent == NULL) return NULL;
  gdt_tree_node *pin = new gdt_tree_node( TF_TREE_FOLDER, parent->get_core(), hand,  -1, parent->get_row() );
  into_folder_last (pin, parent);
  return pin;
}

gdt_tree_house::gdt_tree_house(generic_instrument *parent)
  : tree_house(),
    m_gdt(NULL),
    m_propertymax(0),
    m_combostrings (NULL),
    prev_folders(NULL),
    indexed_list(NULL), // flat array of nodes - used for the indexing.
    indexed_length(0),
    indexed_last(0), // lengths of the index_list.
    m_parent (parent) // 126603 make it smarterer, access to global combos
{
  m_combostrings = new combo_list();
  prev_folders = new dr_list;

  indexed_list = new gdt_tree_node *[GROW_BY_SIZE]; // make the flattened container structure
  for ( indexed_length=0; indexed_length < GROW_BY_SIZE; indexed_length++ )
    indexed_list [ indexed_length ] = NULL;
  indexed_length = GROW_BY_SIZE;
}

gdt_tree_house::~gdt_tree_house()
{
  m_gdt = NULL;
  m_parent = NULL;

  Zap();

  if ( head ) delete head;
  head = NULL;

  if (m_combostrings) { delete m_combostrings;  m_combostrings = NULL; }
  if (prev_folders)
    {
      int nn, nmax = prev_folders->get_array_length();
      gdt_tree_node *tn = NULL;
      for (nn=0; nn<nmax; nn++ )
	{
	  tn = (gdt_tree_node *)prev_folders->get_widget(nn);
	  if ( tn )
	    {
#if 0
  //segv on exit, guess we'll leak it...
	      delete tn;
#endif

	      prev_folders->null_out_index(nn);
	    }
	}
      delete prev_folders;
      prev_folders = NULL;
    }

  if (indexed_list)
    {
      delete [] indexed_list;
      indexed_list = NULL;
      indexed_length = 0;
      indexed_last = 0;
    }
}

void gdt_tree_house::Zap()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_19,0, "gdt_tree_house::Zap()"  );
  int nn, nmax = prev_folders->get_array_length();
  gdt_tree_node *tn = NULL, *next = NULL;

  // copy elist contents into prev_folders, to restore folder states later
  // leak =  prev_folders->Zap(); // clear old, old data
  // so, manually remove gdt_tree_nodes
  if (nmax > 0)
    for (nn=1; nn<nmax; nn++ ) // dont remove node 0, its the root, and we NEED that one...
      {
	tn = (gdt_tree_node *)prev_folders->get_widget(nn);
	TR_DEBUG2( OPERATOR_TOOL, BIT_20,0, "gdt_tree_house::Zap() pnode[%d] = %X", nn, tn  );
	if (tn)
	  {
	    delete tn;
	    prev_folders->null_out_index(nn);
	  }
      }
  prev_folders->Zap();

  extract_folders ( (gdt_tree_node *)get_root_node(), prev_folders );
  prev_folders->housekeep_list();

  zap_visible(); //just dref nodes, they are copies of what's in the tree
  builder = NULL;
  nmax = elist->get_array_length();

  for ( nn=0; nn<nmax; nn++ )
    {
      tn = (gdt_tree_node *)elist->get_widget (nn);
      if ( tn )
	tn = (gdt_tree_node *)tn->get_child();
      while ( tn != NULL )
	{
	  next = (gdt_tree_node *)tn->get_next();
	  if ( tn->get_type() == TF_TREE_FILE )
	    {
	      delete tn;
	      tn = NULL;
	    } // folders will be dumped after
	  tn = next;
	}
    }

  for ( nn=0; nn<nmax; nn++ )
    {
      tn = (gdt_tree_node *)elist->get_widget (nn);
      if ( tn )
	{
	  delete tn;
	  tn = NULL;
	} // folder will be dumped now
    }

  clear_bs_cache();
  elist->Zap();
  if ( head ) delete head;
  head = NULL;
  if ( root_name) delete [] root_name;
  root_name = NULL;

  create_root ( "Graphical Debug Modules" ); // auto create the root
}

void gdt_tree_house::unreport(tree_node *what)
{
  gdt_tree_node *paren = (gdt_tree_node *)get_parent_folder (what);
  while ( what != NULL )
    {
      what->report();
      if ( what->get_type() == TF_TREE_FOLDER ) // walk into children
	{
	  gdt_tree_node *ch = (gdt_tree_node *)what->get_child();
	  if ( ch != NULL ) unreport ( ch );
	}
      what = (gdt_tree_node *)what->get_next();
    }
}

const EVO_GDT *gdt_tree_house::get_object() const
{
  return m_gdt;
}

EVO_GDT *gdt_tree_house::get_object()
{
  return m_gdt;
}

void gdt_tree_house::set_object (EVO_GDT *gdt, generic_instrument *gin)
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_19,0, "gdt_tree_house::set_object(%X) ", gdt  );
  m_gdt = gdt;
  recache_gdt(gin);
}

void gdt_tree_house::recache_gdt( generic_instrument *gin ) // clear all rows, rebuild the list
{
  int real_row_counter = 0;

  TR_DEBUG1( OPERATOR_TOOL, BIT_20,0,
	     "gdt_tree_house::recache_gdt()enter prev_folders = %d",
	     prev_folders->get_array_length() );

  Zap(); // clear out old data

  m_propertymax = 1; // preset

  if ( m_gdt ) // if there is something there, unpack it
    {
      SharedMemory::lock shmLock; // get semaphore
      EV_GDTCore *core = NULL;
      GDTPinId *pin = NULL, *pinchild1 = NULL, *pinchild2 = NULL;
      int coren= 0, cmax = 0, rvp = 0, vpmax = 0, prs = 0;
      GDTPropertyRef* cxp = NULL; // the property
      int xx = 0, ex = -1, ee=0, emax = 0, ppmax = 0, propn= 0;
      int parray = 0, ppenum = 0, nenum = 0;
      guid slot_guid = INVALID_GUID; //111933 convert view row index into prop data index
      int row = 0, nrows = 0;
      int child1 = 0, children1 = 0;
      int child2 = 0, children2 = 0;
      gdt_tree_node *row_node = NULL, *working_node = NULL;

      cmax = m_gdt->NumGdt();
      TR_DEBUG1( OPERATOR_TOOL, BIT_19, 0,
		 "gdt_tree_house::recache_gdt()1 %d cores, unpack...", cmax );

      for ( coren=0; coren<cmax; coren++)  // walk thru cores
	{
	  core = m_gdt->GetGDT (coren); // returns editable GDT
	  if ( core )
	    {
	      ppmax = core->NumProperties(); // number of properties for this gdt
	      if ( ppmax==0 )
		{
		  m_gdt->DecomposePins(); // do an execute discovery to wake up the cores...
		  ppmax = core->NumProperties(); // number of properties
		}

	      if ( ppmax > m_propertymax ) // max colunm check
		m_propertymax = ppmax; // increases the max num of columns

	      nrows = core->NumRows();  // get num rows
	      TR_DEBUG5( OPERATOR_TOOL, BIT_19,0,
			 "gdt_tree_house::recache_gdt()2 core[%d] = 0x%X %s has %d rows, %d properties",
			 coren, core, core?EV_NS(core->GetTypeName()):"", nrows, ppmax );

	      if ( nrows == 0 ) // if there are no rows in this core to display
		continue;      // we will just continue and not draw the header

	      working_node = add_core_header ( core ); // compose header for core, dont collect enum stats
	      //  append_row ( core, coren, VIEW_HEADER_ROW );  // insert header row manually,
	      real_row_counter++;  // number of rows in the spreadsheet

	      for ( row=0; row<nrows; row++ ) // unpack the row, it may have a pingroup or pin content
		{
		  TR_DEBUG5( OPERATOR_TOOL, BIT_19,0,
			     "gdt_tree_house::recache_gdt()3 core[%d] of %d = 0x%x at row %d of %d",
			     coren, cmax, core, row, nrows);

		  pin = core->GetRow(row); // return the row content
		  if ( pin && pin->IsActive() )
		    {
		      TR_DEBUG9( OPERATOR_TOOL, BIT_18,0,
				 "gdt_tree_house::recache_gdt()3b row[%d] %s, GDTPinId[%d] type=%s%s%s%s, num=%d, %s",
				 real_row_counter, //row,
				 pin->get_name(),
				 pin->get_guid() ,
				 pin->IsGroup()?"Grp":"",
				 pin->IsPin()?"Pin":"",
				 pin->IsInstrument()?"Ins":"",
				 pin->IsPSR()?"Res":"",
				 pin->NumPins(),
				 pin->IsActive() ?"Active":"x" );

		      if ( pin->IsGroup() ) // add group folder
			{
			  row_node = add_row_pingroup (row, core, pin->get_guid() );
			}
		      else if ( pin->IsPin() )  // add pin folder
			{
			  if (  pin->IsActive() )
			    {
			      row_node = add_row_pin ( row, core, pin->get_guid() );
			    }
			  else row_node = NULL;

			}
		      else if ( pin->IsInstrument() ) // add instrument file
			{
			  row_node = add_row_instrument ( row, core, pin->get_guid());
			}
		      // else -- there shouldt be a psr here...
		      children1 = pin->NumPins();  // extract subpins and psrs
 		      for ( child1 = 0; child1 <children1; child1++)
			{
			  pinchild1 = core->GuidToPin( pin->GetGuid(child1) );
			  if (pinchild1 && pinchild1->IsActive())  // because of the heirarchy, you can have pins in rows or pingroups
			    {           // if its a pingroup, ill need to extract down another level...
			      if ( pinchild1->get_resource() == GDT_PIN_RESOURCE )
				{
				  working_node = add_pin ( row_node, pinchild1->get_guid() );
				  children2 = pinchild1->NumPins();  // extract subpins and psrs
				  for ( child2 = 0; child2 <children2; child2++)
				    {
				      pinchild2 = core->GuidToPin( pinchild1->GetGuid(child2) );
				      if (pinchild2)
					{
 					  if ( gin->is_site_shown(pinchild2->get_site()) // is shown ...
					       && pinchild2->IsActive()) // 142224 and active
					    add_PSR ( working_node, pinchild2->get_guid() );
					}
				    }
				}
			      else // add PSR file to pin folder
				{
				  if ( gin->is_site_shown(pinchild1->get_site()) // is shown
				       && pinchild1->IsActive()) //142224 and active
				    add_PSR ( row_node, pinchild1->get_guid() );
				}
			    }
			}
		      real_row_counter++;
		    }
		}
	    }
	}
    }

  // now attempt to make sense of the previous folder states
  // compared to the new state by matching up the treenode contents
  rebuild_visible(); // fix the "leveling" of the tree nodes
  resync_folders ( ( gdt_tree_node *) get_root_node(), prev_folders ); // and restore folder states, if possible

  // wade thru the tree and collect combo, 1d array data
  zap_combolists();
  fetch_combolists();

  // report();

  TR_DEBUG2( OPERATOR_TOOL, BIT_19 | BIT_21, 0,
	     "gdt_tree_house::recache_gdt()9 completed with %d rows. this=%x", real_row_counter, this );
}

void gdt_tree_house::resync_folders( gdt_tree_node *what, dr_list *storage ) // fetch folders, stuff a dr_list
{
  while ( what != NULL )
    {
      if ( what->get_type() == TF_TREE_FOLDER ) // stuff, the list, walk into children
	{
	  if ( what->get_level() == 0 )
	    {
	      what->set_state( TF_TREE_FOLDER_OPENED ); // open the root folder ...
	    }
	  else
	  if(storage)
	    {
	      gdt_tree_node *tnp = NULL;
	      int nn =0, plen = prev_folders->get_array_length();
	      for (nn=0; nn<plen; nn++ )
		{
		  tnp = (gdt_tree_node *)prev_folders->get_widget (nn);
		  if (tnp) // are the contents a match?
		    {
		      if ( what->get_level() == tnp->get_level()
			   && what->get_row() == tnp->get_row()
			   && what->get_handle() == tnp->get_handle()
			   && what->get_parent_row_number() == tnp->get_parent_row_number() )
			{
			  // TR_DEBUG2( OPERATOR_TOOL, BIT_20,0,
			  // "gdt_tree_house::resync_folders() - matched - prev[%d] %s",nn,tnp->tostring() );
			  what->set_state( tnp->get_state() ); // set the folder state
			}
		    }
		}
	    }
	  gdt_tree_node *ch = (gdt_tree_node *)what->get_child();
	  if ( ch != NULL ) resync_folders ( ch, storage );
	}
      what = (gdt_tree_node *)what->get_next();
    }
}

void gdt_tree_house::restate_folders(gdt_tree_node *what, int wanted_state )   // for expand/collapse 115038
{                    // the open_all_folders() and close_all_folders() dont work because of drlist issues :(
  while ( what != NULL )
    {
      if ( what->get_type() == TF_TREE_FOLDER ) // see if we can match node, resync state, walk into children
	{
	  if (what == get_root_node() ) // root is always open!
	    {
	       what->set_state (TF_TREE_FOLDER_OPENED );
	    }
	  else if ( what->get_state() != wanted_state )
	    what->set_state (wanted_state);

 	  gdt_tree_node *ch = (gdt_tree_node *)what->get_child();
	  if ( ch != NULL ) restate_folders ( ch, wanted_state );
	}
      what = (gdt_tree_node *)what->get_next();
    }
}

void gdt_tree_house::extract_folders(gdt_tree_node *what, dr_list *storage ) // fetch folders, stuff a dr_list
{
  while ( what != NULL )
    {
      if ( what->get_type() == TF_TREE_FOLDER ) // see if we can match node, resync state, walk into children
	{
	  if(storage)
	    {
	      gdt_tree_node *tncopy = new gdt_tree_node (0,NULL); // make a new one, this one will be deleted
	      *tncopy = *what; // copy the data
	      storage->add_er ( (tree_node*)tncopy, NULL ); // and cache, rinse, repeat
	    }
	  gdt_tree_node *ch = (gdt_tree_node *)what->get_child();
	  if ( ch != NULL ) extract_folders ( ch, storage );
	}
      what = (gdt_tree_node *)what->get_next();
    }
}



int gdt_tree_house::get_max_properties() const ///< returns max contained property index
{
   return m_propertymax;
}

// finds tree node for core row
gdt_tree_node *gdt_tree_house::find_core_row ( EV_GDTCore *corex, int row )
{
  guid row_guid = INVALID_GUID;
  {
    SharedMemory::lock shmLock; // get semaphore
    if (corex) // have core ptr
      {
	row_guid = corex->GetRowGuid(row);
      }
  }
  if (row_guid != INVALID_GUID)
    {
      gdt_tree_node *header = find_core_header (corex); // starting point
      return find_guid (header, row_guid);
    }
  return NULL;
}

gdt_tree_node *gdt_tree_house::find_core_header ( EV_GDTCore *corex )  // finds tree node for core row
{
  gdt_tree_node *walk = NULL;
  gdt_tree_node *parent = (gdt_tree_node *)get_root_node();

  if ( parent == NULL || corex == NULL ) return NULL;

  walk = (gdt_tree_node *)parent->get_child();
  while ( walk )
    {
      if ( walk->get_core() == corex     // core ptrs match
	   && walk->get_handle() == 0 )  // is it a header?
	{
	  return (walk);  // yes, return tree_node
	}
      walk = (gdt_tree_node *)walk->get_next();
    }
  return NULL;
}

// finds guid from starting locale
gdt_tree_node *gdt_tree_house::find_guid ( gdt_tree_node *starting_from, guid handle )
{
  gdt_tree_node *walk = NULL, *park = NULL;

  if (starting_from == NULL || handle == INVALID_GUID ) return NULL;

  walk = (gdt_tree_node *)starting_from->get_child();
  while ( walk )
    {
      if ( walk->get_handle() == handle )  // is it a header?
	{
	  return (walk);
	}
      park = (gdt_tree_node *)walk->get_child(); // does the child have children??
      while (park)
	{
	  if (park->get_handle() == handle )  // is it a header?
	    {
	      return (park);
	    }
	  park = (gdt_tree_node *)park->get_next();
	}
      walk = (gdt_tree_node *)walk->get_next();
    }
  return NULL;
}


void gdt_tree_house::Dump()
{
  report();
}

// delagate for sheet
// changes have been made, folders opened/closed, rebuild what is visible.
void gdt_tree_house::rebuild_visible()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_19, 0,
	     "gdt_tree_house::rebuild_visible() " );
  zap_visible();
  if (head)
    {
      head->set_level(0);
      unravel ( head );  // start at head and work on down....
    }

   rebuild_indexed(); // rebuild the indexed array too.
}


// indexed array for diagram walking
//   tree_node **indexed_list; // flat array of nodes - used for the indexing.
//   int indexed_length;        // length of the index_list.

// returns a node in indexed array
gdt_tree_node *gdt_tree_house::get_indexed( int num )
{
  if ( num >= 0 && num < indexed_length && indexed_list )
    return ( indexed_list[num] );
  return NULL;
}

// rebuild the indexed array.
void gdt_tree_house::rebuild_indexed()
{
  zap_indexed();
  if (head)
    index_node ( (gdt_tree_node *)head );  // start at head and work on down....
}

// (way) clears the indexed list.
void gdt_tree_house::zap_indexed()
{
  int nn=0;
  for ( nn=0; nn< indexed_length; nn++ )
    indexed_list[nn] = NULL;

  indexed_last = 0;
}

// number of nodes in indexed list.
int gdt_tree_house::num_indexed()
{
  return indexed_last;
}

// appends a file|folder to list of viewables
void gdt_tree_house::append_indexed ( gdt_tree_node *what )
{
  if (indexed_last == indexed_length-1 ) // grow it
    grow_indexed(indexed_length+GROW_BY_SIZE ); // do it
  if (indexed_list)
    indexed_list[indexed_last] = what; // and append anyway.
  indexed_last++;
}

// internal method to grow indexed array length
void gdt_tree_house::grow_indexed ( int limit )
{
  if ( limit+GROW_BY_SIZE > indexed_length ) // ABW in progress!
    {
      gdt_tree_node **txlist = new gdt_tree_node *[limit+GROW_BY_SIZE];
      int nn;
      for ( nn=0; nn< limit+GROW_BY_SIZE; nn++ ) txlist[nn] = NULL;
      if (indexed_list)
	{
	  for ( nn=0; nn< indexed_length; nn++ )
	    {
	      txlist[nn] = indexed_list[nn]; // copy content
	      indexed_list[nn] = NULL;       // and zap
	    }
	  delete [] indexed_list;
	}
       indexed_list = txlist;
       indexed_length = limit+GROW_BY_SIZE;
    }
}

// utility : walks the tree data structure
void gdt_tree_house::index_node ( gdt_tree_node *what )
{
  while ( what != NULL )
    {
      append_indexed (what);
      gdt_tree_node *ch = (gdt_tree_node *)what->get_child();
      if ( ch != NULL )
	index_node ( ch );
      what = (gdt_tree_node *)what->get_next();
    }
}

// find index for core+handle in indexed list.
int gdt_tree_house::find_indexed(EV_GDTCore *corex, int handle )
{
  int nn = 0, nmax = num_indexed();
  for ( nn=0; nn<nmax; nn++)
    {
      // TR_DEBUG5( OPERATOR_TOOL, BIT_17, 0,
      //   "gdt_tree_house::find_indexed(%x,%d) = [%d] %x %s",
      //   corex, handle, nn, get_indexed(nn),
      //   get_indexed(nn) ? (get_indexed(nn)->is_match(corex, handle)?"T":"F") : "nada" );
      if ( get_indexed(nn)
	   && get_indexed(nn)->is_match(corex, handle)
	   && get_indexed(nn)->get_handle() > INVALID_GUID
	   && get_indexed(nn)->is_clickable() )
	return nn;
    }
  return -1; // not found
}

// returns the 1st geographical guid in a core
int gdt_tree_house::first_indexed (EV_GDTCore *corex )
{
  int nn = 0, nmax = num_indexed();
  for ( nn=0; nn<nmax; nn++)
    {
      if ( get_indexed(nn)
	   && get_indexed(nn)->get_core() == corex
	   && get_indexed(nn)->get_handle() > INVALID_GUID
	   && get_indexed(nn)->is_clickable() )
	return get_indexed(nn)->get_handle();
    }
  return -1; // didnt find anything
}

/// convert guid to the 1st iindex
int gdt_tree_house::guid_to_iindex ( int guidx, EV_GDTCore *corex )
{
  if ( corex == NULL ) return -1;
  int nn = 0, nmax = num_indexed();
  for ( nn=0; nn<nmax; nn++)
    {
      if ( get_indexed(nn) && get_indexed(nn)->get_handle() == guidx && get_indexed(nn)->get_core() == corex )
	{
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::guid_to_iindex (guid%d,%X)=%d",
		     guidx,corex,nn );
	  return nn;
	}
    }
  return -1;
}

// convert iindex to a guid
int gdt_tree_house::iindex_to_guid( int iiindex )
{
  if ( get_indexed(iiindex) )
    {
      TR_DEBUG2( OPERATOR_TOOL, BIT_29,0,
		 "gdt_tree_house::iindex_to_guid(%d)=guid%d",
		 iiindex, get_indexed(iiindex)->get_handle());
      return get_indexed(iiindex)->get_handle();
    }
  return INVALID_GUID;
}

// write string to array of guids, returns true on success, false on failure
int gdt_tree_house::write_strings ( VIntArray wr_handles, int corenum, int pcol, const char *str, int rr, int cc )
{
  SharedMemory::lock shmLock; // get semaphore

  if ( get_object() == NULL ) return false;

  EV_GDTCore *core = get_object()->GetGDT ( corenum );

  int nn=0, num = wr_handles.LargestDefined();
  if ( num > 0 )
    for ( nn=0; nn<=num; nn++)
      {
	TR_DEBUG7( OPERATOR_TOOL, BIT_30,0,
		   "gdt_tree_house::write_strings ([%d] guid%d, %d,`%s`,%d,%d) %s",
		   nn, wr_handles[nn], pcol, EV_NS(str), rr, cc, core?core->GetTypeName():"NO CORE" );
      }

  if ( core == NULL ) return false;

  GDTPropertyRef *cxp = core->GetProperty (pcol);
  if(cxp)
    {
      // convert string to prop num datatype
      char cdata = 0;
      unsigned char ucdata = 0;
      short sdata = 0;
      unsigned short usdata = 0;
      int idata = 0;
      unsigned int uidata = 0;
      float fdata = 0.0;
      double ddata =  0.0;
      switch( cxp->GetType() )
	{
	case GDT_PROPERTY_TYPE_BOOLEAN: // char data
	  {
	    int value = 0;
	    if( strcmp ( str, "on") == 0 )
	      value = 1;
	    else if( strcmp ( str, "1") == 0 )
	      value = 1;

	    cxp->change_property_boolean ( wr_handles, value );
	    TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		       "gdt_tree_house::write_strings b (%d,%d)=%d", wr_handles[0], pcol, value );
	  }
	  break;
	case GDT_PROPERTY_TYPE_CHAR: // char data
	  cdata = (char)atoi(str);
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings c(%d,%d)=%d", wr_handles[0], pcol, cdata );
	  cxp->change_property_char ( wr_handles, cdata );
	  break;
	case GDT_PROPERTY_TYPE_UCHAR: // unsigned char data
	  ucdata = (unsigned char)atoi(str);
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings uc(%d,%d)=%d", wr_handles[0], pcol, ucdata );
	  cxp->change_property_uchar ( wr_handles, ucdata );
	  break;
	case GDT_PROPERTY_TYPE_SHORT: // short data
	  sdata = (short)atoi(str);
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings s(%d,%d)=%d", wr_handles[0], pcol, sdata);
	  cxp->change_property_short ( wr_handles, sdata );
	  break;
	case GDT_PROPERTY_TYPE_USHORT: // unsigned short data
	  usdata = (unsigned short)atoi(str);
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings us(%d,%d)=%d", wr_handles[0], pcol, usdata);
	  cxp->change_property_ushort ( wr_handles, usdata );
	  break;
	case GDT_PROPERTY_TYPE_INT: // integer data
	  idata = (int)atoi(str);
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings i(%d,%d)=%d", wr_handles[0], pcol, idata);
	  cxp->change_property_int ( wr_handles, idata);
	  break;
	case GDT_PROPERTY_TYPE_UINT: // unsigned data
	  uidata = (unsigned int)atoi(str);
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings ui(%d,%d)=%u", wr_handles[0], pcol, uidata);
	  cxp-> change_property_uint ( wr_handles,uidata );
	  break;
	case GDT_PROPERTY_TYPE_FLOAT: // float data
	  {
	    // 127039 remove whitespace, if any, in case there is a space
	    // between the number and units, the InstantExpr can then parse it.
	    std::string moo = str;
	    std::remove(moo.begin(), moo.end(), ' '); // swat ALL whitespace

	    // use InstantExpr 127039
	    double temp_val;
	    if (InstantExpr ( moo.c_str(), EXPR_ANY, temp_val))
	      fdata = temp_val;

	    // fdata = (float)atof(str);
	    TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		       "gdt_tree_house::write_strings f(%d,%d)=%f", wr_handles[0], pcol, fdata);
	    cxp->change_property_float ( wr_handles, fdata );
	  }
	  break;
	case GDT_PROPERTY_TYPE_DOUBLE: // double data
	  {
	    // 127039 remove whitespace, if any, in case there is a space
	    // between the number and units, the InstantExpr can then parse it.
	    std::string boo = str;
	    std::remove(boo.begin(), boo.end(), ' '); // swat ALL whitespace
	    // use InstantExpr 127039
	    double temp_d;
	    if (InstantExpr ( boo.c_str(), EXPR_ANY, temp_d))
	      ddata = temp_d;
	    // ddata = atof(str);
	    TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		       "gdt_tree_house::write_strings d(%d,%d)=%f", wr_handles[0], pcol, ddata);
	    cxp->change_property_double ( wr_handles, ddata );
	  }
	  break;
	case GDT_PROPERTY_TYPE_ENUM: // enumeration data, only enumeration strings are handled.
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings e(%d,%d)=%s",
		     wr_handles[0], pcol, EV_NS(str));
	  cxp->change_property_enum ( wr_handles, str );
	  break;
	case GDT_PROPERTY_TYPE_STRING: // string data
	  TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings s(%d,%d)=%s",
		     wr_handles[0], pcol, EV_NS(str));
	  cxp->change_property_string ( wr_handles, str );
	  break;
	case GDT_PROPERTY_TYPE_TABLE: // table data
	  TR_DEBUG5( OPERATOR_TOOL, BIT_29,0,
		     "gdt_tree_house::write_strings t(%d,%d,%d,%d)=%s",
		     wr_handles[0], pcol,rr,cc, EV_NS(str));
	  cxp->change_property_table ( wr_handles, str, rr,cc );
	  break;
	}

//       if( cxp->getChecked()) //HELP this should be done for each guid ?
// 	{
// 	  cxp->change_property_check( wr_handles[0] ); // tag guid for TEH property as changed  HELP
// 	  EVO_GDT *gdtn = get_object();
// 	  if( gdtn)
// 	    {
// 	      TR_DEBUG5( OPERATOR_TOOL, BIT_29,0,
// 			 "gdt_tree_house::write_strings (%d,%d)=%s ... doing property check ... guid%d, dirty=%s",
// 			 wr_handles[0], pcol, EV_NS(str), wr_handles[0], cxp->getDirty()?"T":"F" );
// 	      gdtn->set_execute_command( GDT_EXEC_CHECK_PROPERTY, wr_handles[0], 0 );
// 	      EV_Command ( EXEC_GDTTOOL, *gdtn ); // 3rd
// 	    }
// 	}
    }
  return true;
}

// write string to a tree index, returns true on success, false on failure
// pcol has property indexes 0..max, the diagram select col == -1, the pin col is == -2
// iindex is the indexed_array relative index and will resolve to a guid.
int gdt_tree_house::write_string ( int iindex, int pcol, const char *str, int rr, int cc )
{
  gdt_tree_node *tn = get_indexed ( iindex );

  TR_DEBUG6( OPERATOR_TOOL, BIT_29 | BIT_30, 0,
	     "gdt_tree_house::write_string (i%d, p%d, `%s`, %d, %d ) tn=%x",
	     iindex, pcol, str?str:"NULL",tn, rr, cc );

  if (tn == NULL ) return false;

  if ( pcol == -2 ) // name column
    {
      if(str && *str) // string has value, program pingroup.
	{
	  SharedMemory::lock shmLock; // get semaphore
 	  int corenum = get_object()->WhichGDT( tn->get_core() );
	  get_object()->AddPinGroup( corenum, tn->get_row(), str);
	}
      else //empty string == remove row operation
	{
	  SharedMemory::lock shmLock; // get semaphore
	  tn->get_core()->DeleteRow( tn->get_row() );
	}
    }
  else if (pcol == -1 ) // diagram select column
    {
      // convert iindex to tn
      // set the tn values into the gdt diagram core, guid
    }
  else // property 0..max column
    {
      SharedMemory::lock shmLock; // get semaphore
      // convert iindex to tn

      VIntArray wr_handle;

      wr_handle[0] = tn->get_handle(); // only write one guid

      GDTPropertyRef *cxp = tn->get_core()->GetProperty (pcol);
      if(cxp)
	{
	  // convert string to prop num datatype
	  char cdata = 0;
	  unsigned char ucdata = 0;
	  short sdata = 0;
	  unsigned short usdata = 0;
	  int idata = 0;
	  unsigned int uidata = 0;
	  float fdata = 0.0;
	  double ddata =  0.0;
	  switch( cxp->GetType() )
	    {
	    case GDT_PROPERTY_TYPE_BOOLEAN:       // char data
	      {
		int value = 0;
		if( strcmp ( str, "on") == 0 )
		  value = 1;
		else if( strcmp ( str, "1") == 0 )
		  value = 1;

		cxp->change_property_boolean ( wr_handle, value );
		TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			   "gdt_tree_house::write_string b (%d,%d)=%d", iindex, pcol, value );
	      }
	      break;
	    case GDT_PROPERTY_TYPE_CHAR:       // char data
	      cdata = (char)atoi(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string c(%d,%d)=%d", iindex, pcol, cdata );
	      cxp->change_property_char ( wr_handle, cdata );
	      break;
	    case GDT_PROPERTY_TYPE_UCHAR:      // unsigned char data
	      ucdata = (unsigned char)atoi(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string uc(%d,%d)=%d", iindex, pcol, ucdata );
	      cxp->change_property_uchar ( wr_handle, ucdata );
	      break;
	    case GDT_PROPERTY_TYPE_SHORT:      // short data
	      sdata = (short)atoi(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string s(%d,%d)=%d", iindex, pcol, sdata);
	      cxp->change_property_short ( wr_handle, sdata );
	      break;
	    case GDT_PROPERTY_TYPE_USHORT:     // unsigned short data
	      usdata = (unsigned short)atoi(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string us(%d,%d)=%d", iindex, pcol, usdata);
	      cxp->change_property_ushort ( wr_handle, usdata );
	      break;
	    case GDT_PROPERTY_TYPE_INT:        // integer data
	      idata = (int)atoi(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string i(%d,%d)=%d", iindex, pcol, idata);
	      cxp->change_property_int ( wr_handle, idata);
	      break;
	    case GDT_PROPERTY_TYPE_UINT:       // unsigned data
	      uidata = (unsigned int)atoi(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string ui(%d,%d)=%u", iindex, pcol, uidata);
	      cxp-> change_property_uint ( wr_handle,uidata );
	      break;
	    case GDT_PROPERTY_TYPE_FLOAT:      // float data
	      fdata = (float)atof(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string f(%d,%d)=%f", iindex, pcol, fdata);
	      cxp->change_property_float ( wr_handle, fdata );
	      break;
	    case GDT_PROPERTY_TYPE_DOUBLE:     // double data
	      ddata = atof(str);
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string d(%d,%d)=%f", iindex, pcol, ddata);
	      cxp->change_property_double ( wr_handle, ddata );
	      break;
	    case GDT_PROPERTY_TYPE_ENUM: // enumeration data, only enumeration strings are handled.
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string e(%d,%d)=%s",
			 iindex, pcol, EV_NS(str));
	      cxp->change_property_enum ( wr_handle, str );
	      break;
	    case GDT_PROPERTY_TYPE_STRING:      // string data
	      TR_DEBUG3( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string s(%d,%d)= `%s`",
			 iindex, pcol, EV_NS(str));
	      cxp->change_property_string ( wr_handle, str );
	      break;
	    case GDT_PROPERTY_TYPE_TABLE:      // table data
	      TR_DEBUG5( OPERATOR_TOOL, BIT_29,0,
			 "gdt_tree_house::write_string t(%d,%d,%d,%d)= `%s`",
			 iindex, pcol,rr,cc, EV_NS(str));
	      cxp->change_property_table ( wr_handle, str, rr, cc );
	      break;
	    }

	  if( cxp->getChecked())
	    {
	      cxp->change_property_check( tn->get_handle() ); // tag guid for TEH property as changed
	      EVO_GDT *gdtn = get_object();
	      if( gdtn)
		{
		  TR_DEBUG5( OPERATOR_TOOL, BIT_29,0,
         "gdt_tree_house::write_string (%d,%d)=%s ... doing property check ... guid%d, dirty=%s",
			     iindex, pcol, EV_NS(str), tn->get_handle(), cxp->getDirty()?"T":"F" );
		  // apply_interlock++;  // dont allow an apply to happen here...
		  gdtn->set_execute_command( GDT_EXEC_CHECK_PROPERTY, tn->get_handle(), 0 );
		  EV_Command ( EXEC_GDTTOOL, *gdtn ); // 3rd
		}
	    }
	}
    }
  return true;
}


// read string from tree index
const char *gdt_tree_house::read_string ( int iindex, int pcol, int rr, int cc )
{
  gdt_tree_node *tn = get_indexed ( iindex );
  if (tn == NULL ) return NULL;
  return read_string ( tn, pcol, rr, cc );
}

// read string from tree node
const char *gdt_tree_house::read_string ( gdt_tree_node *tn, int pcol, int rr, int cc )
{
  if (tn == NULL ) return NULL;

  TR_DEBUG5( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X, p%d, rr%d, cc%d) guid%d",
	     tn,
	     pcol, rr,cc,
	     tn->get_handle() );

  int hwt = -1; // get link[0] to get the hw type, and swat non-existing property values
  int handle = tn->get_handle(); // get the guid
  int propnum = pcol; // get property number
  GDTPropertyRef *pref = NULL;
  int gdttype = -1;

  if ( handle < INVALID_GUID ) // ---its the top row.
    {
      if (pcol == -2)
	{
	  if (get_object())
	    {
	      SharedMemory::lock shmLock; // get semaphore
	      return get_object()->GetName();
	    }
	  else
	    return NULL;
	}
      else
	return NULL;
    }
  if ( handle == INVALID_GUID && tn->get_core() ) // ---its a header
    {
      if ( pcol == -2 ) return tn->get_core()->GetTypeName(); // return gdt type name
      else if (pcol == -1 ) return "Diagram";  // return diagram name
      else
	{
	  if ( propnum >= 0 )
	    return tn->get_core()->GetPropertyName(propnum); // return property name
	}
    }
  else // -- its gdt data
    {
      if ( pcol == -2 ) return tn->get_core()->GuidToString(handle); //get gdt pin name
      else if ( pcol == -1 )  // get diagram state
	{
	  SharedMemory::lock shmLock; // get semaphore
	  EVO_GDT *gdt = get_object();

	  if (gdt
	      && gdt->get_diagram_pin() == tn->get_handle()
	      && gdt->get_diagram_core() == gdt->WhichGDT(tn->get_core()) )
	    return "1";  // diagram state
	  else // swat text in un-radioed cells for groups,pins, aliens
	    if ( tn->get_pinid() && ( tn->get_pinid()->IsGroup()
				      || tn->get_pinid()->IsPin()
				      || tn->get_pinid()->IsAlien() ))
	      return "";
	  return "0";  // diagram state
	}
      else // ============================== get property number data
	{
	  if ( EV_CURTP->GetViewableSites().NumberOfSites() == 0 ) // 116394  display
	    return "";   // for no shown sites is empty and read only.

	  hwt = tn->get_core()->GetLinkHwtype(0);  // hack-ish to get core hwtype 127039

	  if ( propnum >= 0 ) // get the property
	    pref = tn->get_core()->GetProperty(propnum);

	  if (pref) // a property was found.
	    {
	      if (pref->GetPropertyExists( hwt ) == false ) return ""; // swat string 127039

	      int nump = 0;
	      if ( tn->get_row() < 0 ) //if the row is -1, its a PSR, pin or instrument
		{

		  if ( tn->get_core()->IsGuidPin(handle) ) // its a pin, get range string
		    {
		      VIntArray phandles (INVALID_GUID); // array of guids to process
		      tn->get_core()->GetEditableGuids( handle, phandles );
		      if ( pref->GetType() == GDT_PROPERTY_TYPE_TABLE )
			{
			  const char *tablstr = pref->get_table_strings (phandles,rr,cc,&nump);
			  TR_DEBUG6( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X,p%d,%d,%d)1, %s = %s",
				     tn, pcol,rr,cc,
				     tn->get_core()->GuidToString(phandles[0]),
				     tablstr);
			  return tablstr;
			}
		      else
			{
			  const char *pinstr = pref->get_any_strings(phandles,0,&nump);
			  TR_DEBUG4( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X,p%d)2, %s = %s",
				     tn, pcol,
				     tn->get_core()->GuidToString(phandles[0]),
				     pinstr);

			  if( pref->GetType() == GDT_PROPERTY_TYPE_BOOLEAN ) // exception for checkbuttons
			    return to_sheet_check(pinstr);
			  return pinstr;
			}
		    }
		  else // its a PSR or instrument, it only has a single value
		    {
		      if ( pref->GetType() == GDT_PROPERTY_TYPE_TABLE )
			{
			  const char *tabstr = pref->get_property_table (handle,rr,cc);
			  TR_DEBUG6( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X,p%d,%d,%d)3, %s = %s",
				     tn, pcol,rr,cc,
				     tn->get_core()->GuidToString(handle),
				     tabstr);
			  return tabstr;
			}
		      else
			{
			  const char *psri = pref->get_any_string(handle);
			  TR_DEBUG4( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X,p%d)4, %s = %s",
				     tn, pcol,
				     tn->get_core()->GuidToString(handle),
				     psri );

			  if( pref->GetType() == GDT_PROPERTY_TYPE_BOOLEAN ) // exception for checkbuttons
			    return to_sheet_check(psri);

			  return psri;
			}
		    }
		}
	      else // row >= 0, its a pingroup, so go after its guid to find its children
		{  // and get a range string ( v1..v2 if multiple values )
		  VIntArray ghandles (INVALID_GUID); // array of guids to process
		  tn->get_core()->GetEditableGuids( handle, ghandles );
		  if ( pref->GetType() == GDT_PROPERTY_TYPE_TABLE )
		    {
		      const char *tablgrp = pref->get_table_strings (ghandles,rr,cc,&nump);
		      TR_DEBUG6( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X,p%d,%d,%d)5, %s = %s",
				 tn, pcol,rr,cc,
				 tn->get_core()->GuidToString(ghandles[0]),
				 tablgrp);
		      return tablgrp;
		    }
		  else
		    {
		      const char *groupstr = pref->get_any_strings(ghandles,0,&nump);
		      TR_DEBUG4( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_string(%X,p%d)6, %s = %s",
				 tn, pcol,
				 tn->get_core()->GuidToString(ghandles[0] ),
				 groupstr );

		      if( pref->GetType() == GDT_PROPERTY_TYPE_BOOLEAN ) // exception for checkbuttons
			return to_sheet_check(groupstr);

		      return groupstr;
		    }
		}
	    }
	}
    }
  return NULL;
}

int gdt_tree_house::read_attr (int iindex, int pcol, int rr, int cc )  ///< read table attrs from tree index
{
  gdt_tree_node *tn = get_indexed ( iindex );  // convert iindex to tree node
  if (tn == NULL ) return 0; // index is not in tree, bail
  int handle = tn->get_handle(); // get the guid
  int propnum = pcol; // get property number
  int nump = 0; // number of pin resources processed
  GDTPropertyRef *pref = NULL; // the property being accessed

  TR_DEBUG4( OPERATOR_TOOL, BIT_16,0, "gdt_tree_house::read_attr(%d,%d,%d,%d )",
	     iindex, pcol, rr, cc );

  if ( handle > INVALID_GUID && tn->get_core() ) // so far, were talking to valid data
    {
      if ( EV_CURTP->GetViewableSites().NumberOfSites() == 0 ) // 116394 display
	return 0;   // for no shown sites is empty and read only.

      if ( propnum >= 0 ) // get the property
	pref = tn->get_core()->GetProperty(propnum);

      if (pref && pref->GetType() == GDT_PROPERTY_TYPE_TABLE ) // a property is found.
	{
	  if ( tn->get_row() < 0 ) //if the row is -1, its a PSR, pin or instrument
	    {
	      if ( tn->get_core()->IsGuidPin(handle) ) // its a pin, get range string
		{
		  VIntArray phandles (INVALID_GUID); // array of guids to process
		  tn->get_core()->GetEditableGuids( handle, phandles );
		  return pref->get_table_attrs (phandles,rr,cc,&nump);
		}
	      else // its a (individual) PSR or instrument row
		{
		  return pref->get_property_tableattr ( handle, rr,cc);
		}
	    }
	  else // row >= 0, its a pingroup, so go after its guid to find its children
	    {  // and get a range string ( v1..v2 if multiple values )
	      VIntArray ghandles (INVALID_GUID); // array of guids to process
	      tn->get_core()->GetEditableGuids( handle, ghandles );
	      return pref->get_table_attrs (ghandles,rr,cc,&nump);
	    }
	}
    }
  return 0;
}

// read property from tree index
GDTPropertyRef *gdt_tree_house::read_property( int iindex, int pcol )
{
  gdt_tree_node *tn = get_indexed ( iindex );
  if (tn == NULL) return NULL;
  EV_GDTCore *core = tn->get_core();
  if (core == NULL )return NULL;
  SharedMemory::lock shmLock; // get semaphore
  GDTPropertyRef *prop = core->GetProperty(pcol);
  return prop;
}

// read core from tree index
EV_GDTCore *gdt_tree_house::read_core( int iindex )
{
  gdt_tree_node *tn = get_indexed ( iindex );
  if (tn == NULL) return NULL;

  return tn->get_core();
}

// read pinid from tree index
GDTPinId *gdt_tree_house::read_pinid( int iindex )
{
  gdt_tree_node *tn = get_indexed ( iindex );
  if (tn == NULL) return NULL;
  return tn->get_pinid();
}


const char* gdt_tree_house::to_sheet_check ( const char *str ) // converts "0","1", other strings to "on", "off"
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_23,0, "gdt_tree_house::to_sheet_check (%s)", EV_NS(str) );
  if ( str == NULL ) return "off";
  else if ( strlen(str) == 1 && strcmp( "0", str ) == 0 ) return "off";
  else if ( strlen(str) == 1 && strcmp( "1", str ) == 0 ) return "on";
  else if ( strlen(str) > 1 && strstr( "..", str ) != NULL ) return "tri";  // oh! tristate!
  else if ( strlen(str) > 1 && strstr( "1", str ) != NULL ) return "on";
  else return "on";
}













// tool specific class to control memory leaks
gdt_tab_manager::gdt_tab_manager ( Widget parent, int orientation, int slope )
  : evm_tab_manager (parent,orientation, slope)
{
}

gdt_tab_manager::~gdt_tab_manager()
{
  page_notify_callback = NULL;
  doubleclick_callback= NULL;
  delete_notification_callback= NULL;  // stop talking!
  tooltip_change_callback = NULL;
  post_popup_callback = NULL;

  _appCallData = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  if (icon_cache)
    delete icon_cache;
  icon_cache = NULL;
}

// tool specific delete behavior
int gdt_tab_manager::delete_tab( int atpos )
{
  evm_tab *tabx = get_tab(atpos);
  if (tabx)
    {
      // just hide, report the widget in gdt-land, instead of a destroy,
      // and let the delete callback do the blockdiagram->Zap()
      Boolean send_page_changed_notify = False;
      Widget goner = tabx->get_widget();
      XtUnmanageChild (goner); // hide the offending widget though...
      if ( delete_notification_callback ) // report that this widget is history.
	delete_notification_callback( goner, reinterpret_cast<XtPointer>(atpos), (XtPointer)this );
      tabx->set_widget (NULL);

      //       Boolean send_page_changed_notify = False;
      //       Widget goner = tabx->get_widget();
      //       if ( goner )
      // 	{
      // 	  if ( delete_notification_callback ) // report that this widget is history.
      // 	    delete_notification_callback( goner, (XtPointer)atpos, (XtPointer)this );
      // 	  tabx->set_widget(NULL);
      // 	  XtUnmanageChild(goner);
      // 	  XtDestroyWidget(goner);
      // 	  goner = NULL;
      // 	}

     remove_index (atpos);
      compress_array();
      calculate_internals();
      if (  selected == 0 && atpos== 0 && get_last() == 0 ) // snuff the last tab
	{
          selected = -1;
          send_page_changed_notify = True;
	}
      if( selected >= atpos)
	{
          selected--; // 09-11-2006 MEM adjust the selected b/c we've changed the
                      // indexing here, but this isn't really a page change so no notify
                      // you'll be interested in the delete_notification above
	}
      if (send_page_changed_notify && page_notify_callback)
	{
          Widget child = selected_child();
          // we added the first page. report after we have completed the change
          page_notify_callback( child, reinterpret_cast<XtPointer>(selected), (XtPointer)this );
	}

      render();
      return 1;
    }
  if ( selected == 0 && get_last() == 0 )
    {
      selected = -1;
    }

  return 0;
}

#define THEIGHT 23  // height of the default tab drawn button

// insert a new tab name, child.
int gdt_tab_manager::insert_tab( int atpos, const char *name, Widget child, EW_Editor * )
{
  if ( name )
    {
      Boolean send_page_changed_notify = False;
      if ( child )
 	{
 	  if ( atpos != selected ) XtUnmanageChild (child);
 	  else XtManageChild (child);
 	}

      if ( selected == -1 && get_last() == 0 )
	{
          selected = 0;
          send_page_changed_notify = True;
	}

      evm_tab *tabx = alloc_node (name, child, 0);
      insert_index( atpos, (void*)tabx ); // tabs.insert_pointer_address (atpos, tabx);

      if ( child )
	XtVaSetValues ( child,
			XmNtopAttachment, XmATTACH_FORM,
			XmNtopOffset, tab_orientation==EVM_TAB_BOTTOM?0:THEIGHT,
			XmNrightAttachment, XmATTACH_FORM,
			XmNleftAttachment, XmATTACH_FORM,
			XmNbottomAttachment, XmATTACH_FORM,
			XmNbottomOffset, tab_orientation==EVM_TAB_BOTTOM?THEIGHT:0,
			NULL );

      if ( atpos == selected && child ) XtManageChild (child);

      if ( tabx && send_page_changed_notify && page_notify_callback)
	{
          // we added the first page. report after we have completed the change
	  page_notify_callback( tabx->get_widget(), reinterpret_cast<XtPointer>(selected), (XtPointer)this );
	}

      render();
      return 0;
    }
  return 1;
}



//  #    #   #####  #                  #    #    #   ####    #####  #####   #    #
//  #    #     #    #                  #    ##   #  #          #    #    #  #    #
//  #    #     #    #                  #    # #  #   ####      #    #    #  #    #
//  #    #     #    #                  #    #  # #       #     #    #####   #    #
//  #    #     #    #                  #    #   ##  #    #     #    #   #   #    #
//   ####      #    ###### #######     #    #    #   ####      #    #    #   ####

utl_instrument::utl_instrument() :
  generic_instrument()
{
}

utl_instrument::~utl_instrument ()
{
}

// load scenerio
int utl_instrument::load_instrument() // instrument and resource select is complete
{
  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "utl_instrument::load_instrument() interlock = %d gdt=0x%X",
	     apply_interlock, get_gdt() );

  apply_interlock++;  // dont allow an apply to happen here...

  SharedMemory::lock shmLock; // get semaphore

  //step 1 : got site ? ( we cant fail this test...)
  // note: we should be looking to see if the site is locked
  // from the sites dialog box ... ev_NoSite = (ev_MaxSite + 2);

  int site = EV_CURTP->GetDisplayableSite(); // get the resource for the pin at the display site,
                                             // this is the way the debug tools do it.
  set_site_view (site);
  TR_DEBUG1( OPERATOR_TOOL, BIT_18,0,
	     "utl_instrument::load_instrument() disp site = %d", site );

  // step 2 : got an object ?
  if ( get_gdt() == NULL )
    {
      AlertStatus ( "There is no GDT object loaded." );
      return False;
    }

  //   // step 3: pingroup
  //   if ( get_pingroup() == NULL && get_instruments() == NULL )
  //     {
  //       //dont annoy the users...  AlertStatus ( "There are no pingroups or instruments defined." );
  //       return False;
  //     }

  //step 4: if we got here, continue loading
  EVO_GDT *loading_gdt = get_gdt();
  TR_DEBUG1( OPERATOR_TOOL, BIT_18,0,
	     "utl_instrument::load_instrument() gdt = 0x%X", loading_gdt );

  // check that all the gdts are initialized
  if (loading_gdt)
    {
      int coren = 0;
      for ( coren=0; coren< loading_gdt->NumGdt(); coren++)  // walk thru cores
	{      // get number of properties for this gdt
	  if ( loading_gdt->GetGDT (coren)
	       && loading_gdt->GetGDT(coren)->NumProperties() == 0
	       && loading_gdt->GetGDT(coren)->IsInitFailed() == GDT_INIT_CTOR )
          {
	      loading_gdt->DecomposePins(); // do an execute discovery to wake up the cores...
              break;
          }

          }
      do_refresh();
      //always poll, look at selected sites, and states of the sites
      loading_gdt->CheckSiteCapabilities();




    }

  if ( loading_gdt )
    {
      loading_gdt->SetControlNumber( get_fmtnum() ); // 127039

      // set row,col scroll position == 0
      if (spreadsheet_view)
	{
	  spreadsheet_view->ScrollVertically(0);
	  spreadsheet_view->ScrollHorizontally(0);
	}

      TR_DEBUG1( OPERATOR_TOOL, BIT_18,0, "utl_instrument::load_instrument() walk %d cores",
		 loading_gdt->NumGdt() );

      // walk thru cores, cache(create) diagrams
      int ct = -1, pins = 0, hwt = -1, nn = 0, links = 0, coren = 0;
      EV_GDTCore *corex= NULL;
      GDTPinId *ipinx = NULL;
      for ( coren=0; coren< loading_gdt->NumGdt(); coren++)
	{
	  corex = loading_gdt->GetGDT (coren); // get current core
	  if (corex)
	    {
 	      ct = corex->GetType();
	      links = corex->NumLinks();  // find the number of links in the core
	      TR_DEBUG4( OPERATOR_TOOL, BIT_18,0, "utl_instrument::load_instrument() core[%d] %d = 0x%X, nl=%d ",
			 coren, ct, reinterpret_cast<std::intptr_t>(corex),  links );
	      for ( nn=0; nn<links; nn++) // search the links for hwtype
		{
		  hwt = corex->GetLinkHwtype(nn);

#if 0

		  //
		  // experiment to move xml parsing into GDT_Instrument 10-14-09
		  //

		  utlgdtHandler *m_handler = new utlgdtHandler();
		  // Create and initialise an instance of the parser.
		  XMLParser parser(m_handler);
		  if (!parser.Create( NULL, NULL ) ) // yo! this wasn't in the help! create parser here... VG
		    {
		      return 0;
		    }
		  parser.EnableElementHandler();
		  parser.EnableCharacterDataHandler();
		  m_handler->SetParser ( parser.XML_GetParser() ); // so we can call some parser methods in the handler

		  FILE* fh = fopen( corex->GetLinkDisplay(nn), "r");  // Load the XML file.
		  if ( fh )
		    {
		      printf ( "XMLParser Opened %s\n", corex->GetLinkDisplay(nn) ); // some on the spot reporting
		      char *readstr = NULL;
		      bool atEnd = false;
		      size_t nRead = 0;
		      char line[LINE_MAX];
		      while (!atEnd)
			{
			  readstr = fgets (line, LINE_MAX, fh); // read line by line
			  atEnd = feof(fh);
			  if (readstr) nRead = strlen(line);
			  else nRead = 0;
			  parser.Parse( line, nRead, atEnd );
			}
		      fclose(fh);
		    }
		  m_handler->DebugDump(); // output somethin
 		  delete m_handler;
		  m_handler = NULL;
#endif

		  // check to see if we already have it
		  if ( get_diagram (ct, hwt, nn ) == NULL ) // gdttype, hwtype, linknum
		    {
		      block_document *blockd = DiagramFactory ( nbook->get_manager(), ct, hwt, nn );
		      if (blockd)
			{
			  blockd->load_diagram( corex, nn, hwt );
			  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
				     "utl_instrument::load_instrument() loaded diagram %s, ctrls=%d, pics=%d",
				     blockd->to_string(), blockd->num_controls(), blockd->num_pictures() );
			}
		    }
		}
	    }
	}

      TR_DEBUG1( OPERATOR_TOOL, BIT_18,0, "utl_instrument::load_instrument() GDT loaded %d diagrams.",
			   num_diagrams() );
      int nm=0, nmax= num_diagrams();
      for ( nm=0; nm<nmax; nm++ )
	{
	  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
		     "generic_instrument::num_diagrams() diagram[%d] = 0x%X, %s",
		     nm, get_diagram(nm), get_diagram(nm)->to_string() );
	}

      // this is the ALL SITES check
      all_sites = loading_gdt->GetSiteOverlay(); // 111933
      loading_gdt->SetSiteMaster ( site );
      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
		 "utl_instrument::load_instrument() overlay = %d, master site = %d", all_sites, site );

      // sync object info into local caches
      gdtobject->recache_gdt(this); // transfer to object heirarchy to internal cache
      TR_DEBUG0( OPERATOR_TOOL, BIT_18,0,
		 "utl_instrument::load_instrument() done with recache_gdt" );

      // diagram core,row - establish a good initial value if it doenst have one

      int dcore = loading_gdt->get_diagram_core();
      int dguid = loading_gdt->get_diagram_pin();
      EV_GDTCore *core1 = loading_gdt->GetGDT (dcore);

      TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
		 "utl_instrument::load_instrument() initial diagram decider(tm) guid%d, core[%d] = 0x%X",
		 dguid, dcore, core1 );

      // is this diagram spec viable ?
      if (gdtobject->find_indexed(core1, dguid) == -1 ) // not currently visualized...
	{
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
		     "utl_instrument::load_instrument() diagram decider(tm) guid%d, core%d not indexed",
		     dguid, dcore );

	  // on a lark - lets see what the last valid setting was..
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
		     "utl_instrument::load_instrument() diagram decider(tm) last valid = core%d guid%d",
		     get_last_core(), get_last_guid() );

	  if ( get_last_core() > -1
	       && get_last_guid() > 0
	       && gdtobject->find_indexed(loading_gdt->GetGDT(get_last_core()), get_last_guid()) > -1
	       && ( dcore != get_last_core() || dguid != get_last_guid() )
	       && dcore > -1
	       && dguid > 0 )  // we can do this!
	    {
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
			 "utl_instrument::load_instrument() diagram decider(tm)retro, picks %d, guid%d",
			 get_last_core(), get_last_guid() );
	      set_view_row (get_last_core(), get_last_guid() );
	    }
	  else if ( EV_CURTP->GetViewableSites().NumberOfSites() == 0 ) // 116394 display exception
	    {
	      set_view_row (get_last_core(), get_last_guid() ); // 120263 05-20-2008 AE (was -1, -1)
	      core1 = NULL;           // bang!
	      nbook->select_tab(0);   // oops
	      TR_DEBUG3( OPERATOR_TOOL, BIT_18,0,
			 "utl_instrument::load_instrument() diagram decider(tm) viewable sites is 0 ... %d %d %d - eob",
			 get_view_core(), get_view_guid(), get_view_tab() );
	    }
	  else if (gdtobject->num_indexed() == 0 ) // no contents
	    {
	      set_view_row ( -1,-1 ); // boom.
	      core1 = NULL;           // bang!
	      nbook->select_tab(0);   // oops
	      TR_DEBUG0( OPERATOR_TOOL, BIT_18,0,
	      "utl_instrument::load_instrument() diagram decider(tm), no indexes - eob" );
	    }
	  else // should be something alive, find it
	    {
	      // try the 1st guid in a core ...
	      int firstocore = gdtobject->first_indexed (core1);
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	      "utl_instrument::load_instrument() diagram decider(tm), core%d firstindex guid%d, working...",
			 dcore, firstocore);
	      if ( firstocore < INVALID_GUID ) // nope, nutin there in that core
		{
		  // try the 1st core maybe that will work
		  firstocore = gdtobject->first_indexed ( loading_gdt->GetGDT(0) );
		  if ( firstocore > INVALID_GUID )
		    {
		      set_view_row ( 0, firstocore );
		      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
		      "utl_instrument::load_instrument() diagram decider(tm)1, picks %d, guid%d",
				 0,  firstocore );
		    }
		  // else we dont set anything...
		}
	      else // yes, that will work.
		{
		  set_view_row ( dcore, firstocore );
		  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
                  "utl_instrument::load_instrument() diagram decider(tm)2, picks %d, guid%d",
		      dcore, firstocore );
		}
	    }
	}
      else if (dcore == -1) // not set, try 1st core
	{
	  int first = gdtobject->first_indexed ( loading_gdt->GetGDT(0) );
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
          "utl_instrument::load_instrument() diagram decider(tm), core%d first core 0 index = %d",
		     dcore, first );
	  if ( first > INVALID_GUID )
	    {
	      set_view_row ( 0, first  );
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	      "utl_instrument::load_instrument() diagram decider(tm)3, picks %d, guid%d",
		   0, first );
	    }
	}
      else // its ok. set it
	{
	  set_view_row ( dcore, dguid );
	  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
          "utl_instrument::load_instrument() diagram decider(tm)4, picks %d, guid%d",
			  dcore, dguid );
	} // done with diagram decisions here

      // get the diagram row and load up that cores diagrams.
      install_diagrams ( core1 );

      if (spreadsheet_view)
	spreadsheet_view->fix_tab_names ( nbook, core1 );  // fix the tab names

      update_gdt_display(); // update the screen a little

      apply_interlock = 0;  // allow an apply to occur after this point

      return True;
    }

  apply_interlock = 0;  // allow an apply

  AlertStatus ( "Did not load GDT." );
  return False;
}

/// sets gdt->set_diagram_row and housekeeps.
void utl_instrument::set_view_row ( int diagram_core, int diagram_guid )
{
  TR_DEBUG4( AXIS_TOOL, BIT_18, 0, "utl_instrument::set_view_row(core%d,guid%d) last = core%d, guid%d",
	     diagram_core, diagram_guid, m_last_core, m_last_guid );
  {
    SharedMemory::lock shmLock;
    if (get_gdt())
      get_gdt()->set_diagram_row ( diagram_core,diagram_guid );
  }

  set_view_core(diagram_core);
  set_view_guid(diagram_guid);
  if (diagram_guid > -1) m_last_guid = diagram_guid;
  if (diagram_core > -1) m_last_core = diagram_core;
}


/// sets the diagram views -- now it uses the displayed
// pins gdttype and hwtype to set up the topology of the
// tabs -- now the core only tells you the gdttype
void utl_instrument::install_diagrams( EV_GDTCore *core )
{
  EV_GDTCore *dcore = NULL;
  EVO_GDT *gdt = NULL;
  //GDTPinId *mypin = NULL;
  //guid current_guid = 0;
  int ct = 0, dt = 0, hwt = -1;

  { // do sem stuff
    SharedMemory::lock shmLock; // get semaphore
    gdt = get_gdt(); // returns the currently loaded EVO_GDT
    if (gdt)
      {   // get the current state of sm information
	/*current_guid =*/ gdt->get_diagram_pin(); // cache this for getting the HW TYPE
	EV_GDTCore *corex= gdt->GetGDT (gdt->get_diagram_core()); // get current core
	//mypin = (corex) ? corex->GuidToPin(current_guid) : NULL;  // find the current guid
	dcore = gdt->GetGDT ( get_view_core() );
        TR_DEBUG5( OPERATOR_TOOL, BIT_18,0,
		   "utl_instrument::install_diagrams (0x%X) dcore[%d] = 0x%X %s vs %s",
		   core, gdt->get_diagram_core(),
		   dcore, dcore ?dcore->GetTypeName():"NOTYPE", core ?core->GetTypeName():"NOTYPE" );
        if (core) ct = (int)core->GetType();
      }

  }

  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
	     "utl_instrument::install_diagrams (0x%X) building %s",
	     core, core?core->GetTypeName():"NULL"  );

  block_document *blockd = NULL;
  int nn = 0;
  while ( nbook->num_tabs() > 1 ) // whack a mole pages
    {
      nbook->delete_tab(1);
    }

  if (core)
    {
      int diagram_count = 0, links = core->NumLinks();  // find the number of links in the core
      for ( nn=0; nn<links; nn++) // search the links for hwtype
	{
	  TR_DEBUG6( OPERATOR_TOOL, BIT_18,0,
		     "utl_instrument::install_diagrams(%d) link[%d] = %s, %s, %s, hwtype = %d",
		     links, nn,
		     EV_NS(core->GetLinkName(nn)),
		     EV_NS(core->GetLinkDisplay(nn)),
		     EV_NS(core->GetLinkTab(nn)),
		     core->GetLinkHwtype(nn) );

          hwt = core->GetLinkHwtype(nn);  // get the link hwtype
	      // create the new pages, titles
	      blockd = DiagramFactory ( nbook->get_manager(), ct, hwt, nn );
          std::intptr_t blockedPtr = reinterpret_cast<std::intptr_t>(blockd);
	      TR_DEBUG2( OPERATOR_TOOL, BIT_18,0,
			 "utl_instrument::install_diagrams() blockd=0x%X, hwt=%d",
			 blockedPtr, (int)hwt  );
	      if (blockd)
		{
		  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0, "utl_instrument::install_diagrams()[%d] %s",
			     diagram_count, blockd->to_string() );
		  // blockd->set_instrument(this, nn, hwt );
		  // blockd->load_diagram( core, nn, hwt );  // do we need to do this??
		  char dname[1024];
		  memset( dname, 0, sizeof(dname));
		  sprintf ( dname, "%s", EV_NS( core->GetTypeName()));
		  TR_DEBUG2( OPERATOR_TOOL, BIT_18,0, "utl_instrument::install_diagrams()[%d] name %s",
			     diagram_count, dname );
		  // -- note these tabs will be renamed downstream ...
		  // insert a new tab name, child

		  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0, "utl_instrument::install_diagrams()[%d] canvas 0x%x %s",
			     diagram_count, reinterpret_cast<std::intptr_t>(blockd->get_canvas()), XtName(blockd->get_canvas()) );

		  Widget p1 = XtParent(blockd->get_canvas());
		  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0, "utl_instrument::install_diagrams()[%d] parent1 0x%x %s",
			     diagram_count, reinterpret_cast<std::intptr_t>(p1), XtName(p1) );

		  Widget p2 = XtParent(p1);
		  TR_DEBUG3( OPERATOR_TOOL, BIT_18,0, "utl_instrument::install_diagrams()[%d] parent2 0x%x %s",
			     diagram_count, reinterpret_cast<std::intptr_t>(p2), XtName(p2) );

		  nbook->insert_tab( diagram_count+1, dname, p2 );

		  // try this to update the diagrams...126603
		  blockd->refresh_controls();


		  diagram_count++;
		}
	      // set_diagram_view( nn, blockd );
	}
    }
}

void utl_instrument::create_notebook( Widget Parent )
{
  XmString tab_button_string = NULL;
  Widget nb_page = NULL;
  cSheet *theSheet = NULL;
  block_document *theDiagram = NULL;

  theSheet = new uSheet; // always create the spreadsheet as page 0 of the tabby

  // notebook
  //  nbook = new evm_tab_manager ( Parent, EVM_TAB_BOTTOM, 7 );
  nbook = new gdt_tab_manager ( Parent, EVM_TAB_TOP, 7 ); // evm_tab_manager

  nbook->set_call_data(this); // need this for page change callback

  nbook->add_page_change ( page_change_callback );  // user callback when pages are changed
  nbook->delete_page  ( page_delete_callback );  // user callback when pages are changed

  Widget nbook_parent = nbook->get_manager(); // get the parent for creating page widgets

  // make a form
  setupForm = XtVaCreateManagedWidget("setupform",
					    xmFormWidgetClass, nbook_parent,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNrefigureMode, True,
					    XmNallowResize, True,
					    NULL );
  // make the page 0 spreadsheet assembly
  scrolledWindow = XtVaCreateManagedWidget("sheetScrolledWindow",
					   xmScrolledWindowWidgetClass, setupForm,
					   XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					   XmNrefigureMode, True,
					   XmNallowResize, True,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_FORM,
					   NULL );
  hscrollBar = XtVaCreateManagedWidget ("sheetHScroll",
					xmScrollBarWidgetClass, scrolledWindow,
					XmNorientation, XmHORIZONTAL,
					XmNheight, 16,
					NULL );
  vscrollBar  = XtVaCreateManagedWidget ("sheetVScroll",
					 xmScrollBarWidgetClass, scrolledWindow,
					 XmNorientation, XmVERTICAL,
					 XmNwidth, 16,
					 NULL );
  spreadsheet = XtVaCreateManagedWidget("spreadsheet",
					spreadsheetWidgetClass, scrolledWindow,
					//   XmNheight, 175,
					NULL);
  XmScrolledWindowSetAreas( scrolledWindow, hscrollBar, vscrollBar, spreadsheet );

  XtVaSetValues (  spreadsheet, spreadsheetNinterface, theSheet,
		   spreadsheetNhScrollBar, hscrollBar,
		   spreadsheetNvScrollBar, vscrollBar,
		   NULL );

  // add our radical row 0 updater
  theSheet->add_row0_updater();

  // make a formulabar...
  formulaText = XtVaCreateManagedWidget("formulaText",
					xmTextWidgetClass, setupForm,
					XmNtopAttachment, XmATTACH_FORM,
					XmNrightAttachment, XmATTACH_FORM,
					XmNleftAttachment, XmATTACH_FORM,
					XmNbottomAttachment, XmATTACH_NONE,
					NULL );

  XtUnmanageChild (formulaText); // decide later if it is to be shown

  nbook->insert_tab( 0, "Spreadsheet View", setupForm ); // insert a new tab name, child

  set_sheet_view ( theSheet );  // sets the sheet view
  set_sheet_formula ( formulaText );  // sets the sheet view
}



uSheet::uSheet()
  : cSheet()
{
}

uSheet::~uSheet()
{
}


// in unison, the tab name is related to the diagram_core and
// diagram_pin hwtype. 126603
void uSheet::fix_tab_names ( evm_tab_manager *nbook1, EV_GDTCore *mycore )
{
  if ( nbook1 )
    {
      int nn=0, tab = 0;
      char dname[1024];
      memset( dname, 0, sizeof(dname));
      EVO_GDT *parent = NULL;
      EV_GDTCore *diagram_core = NULL;
      GDTPinId *diagram_pin = NULL;
      int link_count = 0;

      if (mycore) // get the shared mem objects
	{
	  SharedMemory::lock shmLock; // get semaphore
	  parent = (EVO_GDT *)mycore->GetParent();
	  if (parent)
	    {
	      diagram_core = parent->GetGDT ( parent->get_diagram_core() );
	      if (diagram_core)
		diagram_pin = diagram_core->GuidToPin( (guid)parent->get_diagram_pin() );
	      if (diagram_pin)
		{
		  //  UTL_RESOURCE_MANAGER *tempManager = UTL_RESOURCE_MANAGER::instance();
		  //if (tempManager)
		  // gen tab 1 name
		  for ( nn=0; nn<diagram_core->NumLinks(); nn++)
		    {
                      link_count = nn; // where in the list we found this
                      sprintf ( dname, "%s ", diagram_core->GuidToString(diagram_core->PinToGuid(diagram_pin)));
                      if (mycore->GetLinkTab(nn) )
                          strcat ( dname,  diagram_core->GetLinkTab(nn) );
                      else //fallback, wasnt programmed
                          strcat ( dname, EV_NS( diagram_core->GetTypeName() ) );
                      break;
		    }
		}

	    }
	}

      // instrument tabs start at 1 ( 2 once the syntax tab comes along )
      // look for the links that match the hwtype of the diagram pin
      for( tab=1; tab< nbook1->num_tabs(); tab++)
	{
	  // get the target row's core name
	  if ( diagram_core && parent )
	    {
	      SharedMemory::lock shmLock; // get semaphore
	      if ( tab > 1 )  // 115248 name tabs, non primary only get gdt string
		{
		  for ( nn=0; nn<diagram_core->NumLinks(); nn++)
		    {
		      if ( nn > link_count )
			{
			  if ( mycore->GetLinkTab(tab-1))
			    sprintf ( dname, "%s", EV_NS( mycore->GetLinkTab(tab-1)) );
			  else // fallback, wasnt programmed
			    sprintf  ( dname, "%s", EV_NS( mycore->GetTypeName() ) );
			}
		    }
		}
	      else // tab 1 gets the full treatment of identifying the pin stats and gdt name
		{
		  nbook1->set_tab_name ( tab, dname );
		}
	    }
	  else // null object, prolly an error
	    sprintf ( dname, "%s %d", "Block Diagram", tab );  //SPR 161389
	  nbook1->set_tab_name ( tab, dname );
	}
    }
}

void uSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style )
{
  TR_DEBUG3( OPERATOR_TOOL, BIT_17,0, "uSheet::FetchCellStyle (%d,%d) instrument=0x%X ",
	     ss_row, ss_col, instrument);

  int dim0 = 0, dim1 = 0;
  if( m_orientation == XmHORIZONTAL) // sheet rotator
    {
      dim0 = ss_row; dim1 = ss_col;
    }
  else
    {
      dim0 = ss_col; dim1 = ss_row;
    }

  if ( dim0 < 0 || dim1 < 0 )  // core avoidance
    return;

  gdt_tree_house *gdttree = NULL;
  gdt_tree_node *tn = NULL;
  guid handle = INVALID_GUID;
  if ( instrument )
    {
      gdttree = instrument->get_gdtobject();
      if ( gdttree )
	{
	  tn = (gdt_tree_node *)gdttree->get_visible(dim0);
	  if(tn)
	    handle = tn->get_handle();
	}
    }

  if ( dim0 == 0 )  // dim0 is the guid (pin) dimension, dim1 is the property dimension
    {
      if ( dim1 == 0 ) // make the m radio buttons for pgs, pins and PRS
	{
	  //  style->baseStyle = SH_STY_GRAPHIC;
	  style->baseStyle = SH_STY_MIXED;
	  style->changeTextLocation( LEVEL_QUANTA + LEVEL_QUANTA + 6, 0, 0, 0);
	  return;
	}
      else
	if ( get_scrolled_row() > 0 ) // get the scroll position ... not dim0 1 (apparently)
	  style->baseStyle = SH_STY_COL_HEADING;

      // style->changeBaseStyle(SH_STY_READ_ONLY);
      // style->changeBackground(evm_color_ro);

      ////RedrawCells( 0, 0, 1, NCols() );  // force a redraw of the 1st 2 rows ohhh no, feedback loop...

      return;
    }

  if ( dim1 == 0 )  // make the tree
    {
      if ( instrument && gdttree && tn )
	{
	  if ( handle == INVALID_GUID ) // this is a heading row
	    {
	      style->baseStyle = SH_STY_COL_HEADING;
	      style->changeTextLocation( LEVEL_QUANTA + ( LEVEL_QUANTA * tn->get_level()) + 6 /* left */,
					 0 /* top */, 0 /* right */, 0 /* bottom */);
	      return;
	    }
	  if ( tn->get_row() < 0 ) // this is part of the tree branches
	    {
	      // style->changeBaseStyle(SH_STY_READ_ONLY);
	      style->changeBackground(evm_color_ro);
	    }
	  style->baseStyle = SH_STY_MIXED;
	  style->changeTextLocation( LEVEL_QUANTA + ( LEVEL_QUANTA * tn->get_level()) + 6 /* left */,
				     0 /* top */, 0 /* right */, 0 /* bottom */);
	  return;
	}

    }

  if ( dim1 == 1 ) // make the m radio buttons for pgs, pins and PRS
    {
      if ( instrument && gdttree && tn )
	{
	  if ( handle == INVALID_GUID )
	    {
	      style->baseStyle = SH_STY_COL_HEADING;
	      return;
	    }
	  else  // this turns off the diagram select buttons for groups and pins for unison
	    {
	      if ( tn->get_pinid() && tn->get_pinid()->IsAlien()) // no button on aliens
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  return;
		}
	    }
	}
      style->baseStyle = SH_STY_GRAPHIC;
      return;
    }

  if ( instrument && gdttree && tn )
    {
      // compute the gdt_tree_node for this R,C position
      EV_GDTCore *core = tn->get_core();
      GDTPinId *pinid = NULL;
      int propnum = dim1 - 2;               // return orientation sensitive property number
      GDT_PROPERTY_TYPE rtype = GDT_PROPERTY_TYPE_NULL;
      GDTPropertyRef *cxp = NULL;
      int hwt = -1; // get link[0] to get the hw type, and swat non-existing property values

      if ( core && propnum >= 0 )
	{
	  SharedMemory::lock shmLock; // get semaphore
	  cxp = core->GetProperty (propnum);
	  if (cxp)
	    rtype = cxp->GetType();

	  hwt = tn->get_core()->GetLinkHwtype(0);  // hack-ish to get core hwtype 127039

	  pinid = core->GuidToPin( handle );
	  if (pinid)
	    {
	      if ( pinid->IsAlien() ) // exception for alien pins, ie mixed resources on a pin
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  style->changeBackground(evm_color_alien );
		  return;
		}
	      else if ( pinid->GetSiteStatus() >= GDT_SITE_UNLOADED ) // unloaded, other
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  style->changeBackground( evm_color_ro );
		  return;
		}
	      else if ( pinid->GetSiteStatus() == GDT_SITE_DESELECTED ) // deselected site
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  style->changeBackground( evm_color_dsel );
		  return;
		}
	      else if ( pinid->GetSiteStatus() == GDT_SITE_DEACTIVATED ) // deactivated
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  style->changeBackground(evm_color_unlod );
		  return;
		}
	    }
	}

      if ( rtype == GDT_PROPERTY_TYPE_NULL
	   || handle == INVALID_GUID )
	{
	  style->baseStyle = SH_STY_COL_HEADING;
	}

      // && gdttree->get_cell_enum(dim0, dim1) >= 0 ) // array handling as a combobox
      else if ( rtype == GDT_PROPERTY_TYPE_ENUM )
	{
	  style->changeBaseStyle(SH_STY_COMBO_BOX);

	  int which = gdttree->get_comboindex ( tn->get_gdttype(), propnum, handle );
	  if ( which > -1 )
	    {
	      int cnum = gdttree->num_combolist(which); // how many elements
	      const char **clist = gdttree->get_combolist(which); // get the strings


	      TR_DEBUG5( OPERATOR_TOOL, BIT_16,0,
			 "uSheet::FetchCellStyle (%d,%d) combo = %d, num%d, 0x%X ",
			 dim0, dim1, which, cnum, clist );
	      style->changeChoiceList( clist, cnum, False ); // insert in spreadsheet
	    }


	}
      else if ( rtype == GDT_PROPERTY_TYPE_BOOLEAN )
	{
	  style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
	}

      //  fprintf ( stderr, "cSheet::FetchCellStyle(%d,%d) core = 0x%x icol = %d\n",
      // 	   dim0, dim1,core, dim1-2  );

      if ( core && (handle > INVALID_GUID) && (dim1 >= 2) ) // if its not a title
	{
	  SharedMemory::lock shmLock; // get semaphore
	  if ( EV_CURTP->GetViewableSites().NumberOfSites() == 0 ) // 116394 display
	    {                           // for no shown sites is empty and read only.
	      style->changeBaseStyle(SH_STY_READ_ONLY);
	      style->changeBackground(evm_color_ro);
	    }
	  else
	    {
	      cxp = core->GetProperty (propnum);
	      if (cxp)
		{
		  // fix cell foreground and background colors
		  if ( !cxp->IsEditable() // is it read only?
		       || instrument->get_frozen() // or frozen 123169
		       || cxp->GetPropertyExists(hwt) == false )    // or property doenst exist
		    style->changeBackground(evm_color_ro);
		  else
		    {
		      //if its a group or pin, check the leaves
		      if( pinid->IsGroup() || pinid->IsPin())
			{
			  int num = 0;
			  VIntArray ahandles (INVALID_GUID); // array of guids to process
			  core->GetEditableGuids( handle, ahandles );
			  if ( cxp->get_any_applies ( ahandles, &num ) )
			    style->changeBackground(evm_color_app);
			}
		      else
			if ( cxp->get_property_applied(handle) > 0 ) // are we applied to HW?
			  style->changeBackground(evm_color_app);

		      if ( core->SiteDataUniform( handle, dim1-2 ) == False ) // site data same?
			style->changeForeground(evm_color_uni);
		      // else if ( !cxp->IsStoredInState () ) // different than stored state?
		      //   style->changeForeground(evm_color_sts);

		      if ( cxp->get_property_valid(handle) == 0 ) // && dim1 == 1 ) // entry error dim1 should == sentinal column
			; ///@bug always set for groups,pins :( style->changeBackground(evm_color_err);
			}
		}
	      else // read only
		{
		  style->changeBaseStyle(SH_STY_READ_ONLY);
		  style->changeBackground(evm_color_ro);
		}
	    }
	}
    }
}

