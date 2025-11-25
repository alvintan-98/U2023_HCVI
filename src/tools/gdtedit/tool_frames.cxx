////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2001
// Author: Val Greene
// Created: May 4, 2001


#ifndef TOOL_FRAMES_HXX
#include <tool_frames.hxx>
#endif
#include <motif_common.hxx>
#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#endif


// strings for enum display and conversions
const char *gstyle_values[] = {  "Solid", "Dotted","Transparent" };
const char *family_values[] = { "Default", "Decorative", "Roman", "Script", "Swiss", "Modern", "Teletype" };
const char *xfont_values[] = { "helvetica", "gothic", "new century schoolbook", "lucida", "helvetica", "courier", "times" }; 
const char *dia_values[] = { "Instrument", "Pinmap", "History", "Revision" };
const char *con_values[] = { "Type","Id","Name","X", "Y", "Width", "Height", "Strings", "Min", "Max", "ToolTip" };
const char *pic_values[] = { "Name", "XOffest", "YOffset" };
const char *elm_values[] = { "Element Type", "Visible", "Color", "Line Style", "Line Width", "Polygon Fill", 
			     "Font Family", "Font Points", "String",
			     "X", "Y", "X2", "Y2", "Tag","XOffest", "YOffset" };
const char *ucolor_values[] = { "Default", "Color1", "Color2", "Color3", "Color4", "Color5" };
const char *fgshade_values[] = { "Default", "Uniform", "Stored" };
const char *bgshade_values[] = { "Default", "Color1", "Color2", "Color3", "Color4", "Color5",
				 "ReadOnly", "Uniform", "Apply", "Error", "Stored" };
const char *ctype_values[] = { "PushButton", "CheckButton", "Choice", "ComboBox", "List",
			       "SpinBox", "SpinText", "Text", "Custom", "Label", "Led",
			       "plot", "Table"  };
const char *etype_values[] = { "Point", "Line", "Circle", "Box", "Text", "Dot" };

int sorting_mode = SORT_TOMMIE; // channels as per spr.1339, if == 1, do alphasort(old mode) 6-8-94 VG
int sorting_site = 1;  // if not set always sort by using site 1, 02-11-98 JT   
int sort_reverse = 0; // 0 = little to big, 1 = big to little

void SetSensitive(Widget w, int bSet);
void UpdateStatus ( char* string );  //86643 5/12/2004 VG 
void AlertStatus ( char* string ); //86643 5/12/2004 VG
int load_sheet_xml ( char *, block_document * );
void fast_help_callback ( Widget widget, XtPointer cdata, XtPointer pEvent);
void show_interactive_data ( const char *str );

extern app_globals globals;


/******************************************************************/
/* This routine simply finds the 1st digit of a number at the     */
/* end of a string, like : ValBoy123 and inserts 0's to make the  */
/* number have MAXDIG digits, so ValBoy123 becomes ValBoy00123 if */
/* MAXDIG is defined as 5.                                        */

#define MAXDIG 5  /* This is the Maximum number of digits for sort*/
void AddZerosBeforeNumber(char *s)
{
    int len = 0,ix = 0,jx = 0,dig = 0;
    char *left = NULL, *num = NULL;
    left = (char *)malloc(strlen(s)+MAXDIG+1);
    if ( left == NULL )
    {
        fprintf(stderr,"Malloc failed !! out of memory\n"); 
        return; 
    }
    num = (char *)malloc(strlen(s)+MAXDIG+1);
    if ( num == NULL )
    {
        free(left);
        fprintf(stderr,"Malloc failed !! out of memory\n"); 
        return; 
    }
    len=strlen(s);
    ix=len-1;
    while ( (ix>=0) && (s[ix]>='0') && (s[ix]<='9') )
    {
        ix = ix-1;
    }
    ix = ix+1; /* ix points to the 1st digit of number on end of string */
    dig=len-ix; /* number of digits in number */

    //7-30-02 VG allow this condition // if (ix == 0) { return;} /* no change if string is all digits */
    if ( dig >=MAXDIG )
    {
        free(left);
        free(num);
        return;
    } /*only change string if number of digits>MAX*/
    if ( dig == 0 )
    {
        free(left);
        free(num);
        return;
    } /*no digits on end of string, no change*/
    strcpy(num,&s[ix]);
    s[ix]='\0';
    strcpy(left,s);  /* rebuild the new string */
    for ( jx=0; jx < (MAXDIG-dig); jx++ )
    {
        strcat(left,"0");
    }
    strcat(left,num);
    strcpy(s,left);   /* s should have room because it was expanded before */
    if ( left )
    {
        free(left); left = NULL;
    } /* free up this leak */
    if ( num )
    {
        free(num); num = NULL;
    }
    return;
}


//  #####  ######  #######
// #     # #     #    #
// #       #     #    #
// #  #### #     #    #
// #     # #     #    #
// #     # #     #    #
//  #####  ######     #   gdt panel source code in hardwareTool 1/31/06 VG


Pixel name_to_pixel ( const char *name ) 
{
  XColor colorDef, exact;
  XAllocNamedColor( XtDisplay(mainWindow), 
		    DefaultColormapOfScreen(XtScreen(mainWindow)),
		    name,
		    &colorDef, 
		    &exact);
  return colorDef.pixel;
}
            
int distance ( int x1,int y1,int x2,int y2 ) // calculates the distance between two points
{
   int xdif = x1-x2;
   int xdsq = xdif * xdif;
   int ydif = y1-y2;
   int ydsq = ydif * ydif;
   double xysum = (double) (xdsq + ydsq);
   return ( (int)(sqrt(xysum)) );
}                                               


x11font::x11font( Display *dpx )
  : font_family(0), 
    font_points(8), 
    actual_font(NULL),
    cached_dp ( dpx )
{
}

x11font::x11font ( const x11font &other )
  : font_family(0), 
    font_points(8), 
    actual_font(NULL),
    cached_dp (NULL)
{
  font_family = other.font_family;
  font_points = other.font_points;
  cached_dp = other.cached_dp;
  actual_font = NULL;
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
  if (cached_dp)
    actual_font = XLoadQueryFont ( cached_dp, string );
}

int x11font::am_i ( int fam, int pnt )
{
  if ( font_family == fam && font_points == pnt && actual_font != NULL ) return 1;
  return 0;  
}

XFontStruct* x11font::get_font() 
{
  return actual_font;
}

x11font_list::x11font_list() : pointer_base ()
{
}

x11font_list::x11font_list( const x11font_list &other ) : pointer_base ()
{
  int nn = 0; 
  int nmax = other.get_last()+1;
  const x11font  *myelem = NULL;
  for ( nn=0; nn<nmax; nn++ ) // walk and clone.
    {
      myelem = other.get_font (nn);
      if (myelem)
	{
	  set_index ( nn, new x11font (*myelem) );
	  calculate_internals();
	}
    }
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

void x11font_list::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
}

x11font *x11font_list::get_font ( int fa, int pt )
{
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

const x11font *x11font_list::get_font ( int nn ) const
{
  return ( (x11font *)get_index ( nn ));
}

XFontStruct* x11font_list::obtain_fontstruct (Display *dpx, int fa, int pt )
{  
  x11font *myfont = get_font ( fa, pt );
  if ( myfont )
    {
      return myfont->get_font();
    }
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
  visible (0), hider(0),
  tag (NULL),
  m_selected(false)
{
}

dc_elem::dc_elem( const dc_elem &other ) : 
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
  visible (0), hider(0),
  tag (NULL),
  m_selected(false) 
{
  color = other.color;
  style = other.style;
  width = other.width;
  fill = other.fill;
  family = other.family; 
  points = other.points;
  elem = other.elem;
  x1 = other.x1;
  y1 = other.y1;
  x2 = other.x2;
  y2 = other.y2;
  offx = other.offx;
  offy = other.offy;
  visible = other.visible;
  set_string( other.string); 
  set_tag (other.tag);
}

const dc_elem& dc_elem::operator= (const dc_elem &other ) // assign operator 
{
  // Check for self-assignment!
  if (this == &other) // Same object?
    return *this;     // Yes, so skip assignment, and just return *this.
  
  // Deallocate, allocate new space, copy values...
  elem = other.elem;
  color = other.color;
  style = other.style;
  width = other.width;
  fill = other.fill;
  family = other.family; 
  points = other.points;
  x1 = other.x1;
  y1 = other.y1;
  x2 = other.x2;
  y2 = other.y2;
  offx = other.offx;
  offy = other.offy;
  visible = other.visible;
  set_string( other.string); 
  set_tag (other.tag);
  return *this;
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
  visible(0), hider(0),
  tag(NULL),
  m_selected(false)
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
    }
  string = NULL;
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
    }
  tag = NULL;
  if ( str )
    {
      tag = new char [strlen(str) +1 ];
      strcpy ( tag, str );
    }
}

void dc_elem::set_visible ( int value) { visible = value; }
int dc_elem::get_visible() { return visible; }
void dc_elem::set_group_tag( const char *value ) 
{
  set_tag ( value );
}

const char *dc_elem::get_group_tag()
{ 
  return tag;
}

void dc_elem::set_data( char_list *clist )
{
  if (clist->get_entry (ELM_TYPE))
    elem = str_to_type ( clist->get_entry (ELM_TYPE));
  if (clist->get_entry (ELM_VISIBLE))
    visible = atoi ( clist->get_entry (ELM_VISIBLE) );
  if (clist->get_entry (ELM_COLOR))
    color = atoi ( clist->get_entry (ELM_COLOR) );
  if (clist->get_entry (ELM_FILL))
    fill = atoi ( clist->get_entry (ELM_FILL));
  if (clist->get_entry (ELM_WIDTH))
    width = atoi ( clist->get_entry (ELM_WIDTH));
  if (clist->get_entry (ELM_FAMILY))
    family = str_to_family( clist->get_entry (ELM_FAMILY )); 
  if (clist->get_entry (ELM_STYLE))
    style = str_to_style( clist->get_entry (ELM_STYLE)); 
  if (clist->get_entry (ELM_POINTS))
    points = atoi (clist->get_entry (ELM_POINTS));
  if (clist->get_entry (ELM_STRING) &&  strlen (clist->get_entry (ELM_STRING)) > 0 )
    set_string (clist->get_entry (ELM_STRING) );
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
  if (clist->get_entry (ELM_TAG) &&  strlen (clist->get_entry (ELM_TAG)) > 0 )
    set_tag (clist->get_entry (ELM_TAG) );
}


void dc_elem::from_string ( int num, const char *str ) 
{
  switch ( num )
    {
    case ELM_TYPE : elem = str_to_type ( str ); break;
    case ELM_VISIBLE : visible = atoi (str); break;
    case ELM_COLOR : color = str_to_color (str); break;
    case ELM_STYLE : style = str_to_style (str); break;
    case ELM_FILL : fill = atoi ( str ); break;
    case ELM_WIDTH : width = atoi ( str ); break;
    case ELM_FAMILY : family = str_to_family( str); break; 
    case ELM_POINTS : points = atoi (str); break;
    case ELM_STRING : set_string (str ); break;
    case ELM_X1 : x1= atoi (str); break;
    case ELM_Y1 : y1= atoi (str); break;
    case ELM_X2 : x2= atoi (str); break;
    case ELM_Y2 : y2= atoi (str); break;
    case ELM_OFFX : offx= atoi (str); break;
    case ELM_OFFY : offy= atoi (str);  break;
    case ELM_TAG : set_tag (str ); break;
    }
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
//       if (offx != 0 || offy != 0 ) 
// 	{
// 	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
// 	  fprintf ( fp, "<offx>%d</offx> <offy>%d</offy>\n", offx, offy );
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

 
const char* dc_elem::to_string ( int num )
{
  static char number_str[64];
  switch ( num )
    {
    case ELM_TYPE : return type_to_str (elem);
    case ELM_VISIBLE :
      sprintf ( number_str, "%d", visible );
      return number_str;
    case ELM_COLOR :
      if (color >= 0 && color < 6 ) return ucolor_values[color];
      else return "NotSet";
    case ELM_STYLE :
      return style_to_str(style);
    case ELM_FAMILY :
      return family_to_str(family);
    case ELM_STRING : return string;
    case ELM_FILL :
      sprintf ( number_str, "%d", fill );
      return number_str;
    case ELM_POINTS :
      sprintf ( number_str, "%d", points );
      return number_str;
    case ELM_WIDTH :
      sprintf ( number_str, "%d", width);
      return number_str;
    case ELM_X1 :
      sprintf ( number_str, "%d", x1);
      return number_str;
    case ELM_Y1 :
      sprintf ( number_str, "%d", y1);
      return number_str;
    case ELM_X2 :
      sprintf ( number_str, "%d", x2);
      return number_str;
    case ELM_Y2 :
      sprintf ( number_str, "%d", y2);
      return number_str;
    case ELM_OFFX :
      sprintf ( number_str, "%d", offx);
      return number_str;
    case ELM_OFFY :
      sprintf ( number_str, "%d", offy);
      return number_str;
    case ELM_TAG :
      return tag;
    }
}

void dc_elem::set_attr ( int lwidth, int pfill, int lstyle ) 
{
  width = lwidth;
  style = lstyle;
  fill = pfill;
}


void dc_elem::set_offsets ( int xx, int yy )
{
   offx = xx;
   offy = yy;
}

void dc_elem::set_brush ( int colorn, int stylen )
{
  color = colorn;
  style = stylen;
}

void dc_elem::set_pen ( int colorn, int stylen, int widthn )
{
  color = colorn;
  width = widthn;
  style = stylen;
}

void dc_elem::set_font ( int colorn, int familyn, int pointsn )
{
  family = familyn;
  points = pointsn;
  color = colorn;
}

void dc_elem::make_text ( int xx, int yy, const char *str )
{
   elem = dc_elem_text;
   x1 = xx; y1 = yy;
   set_string (str);
}

void dc_elem::make_dot ( int xx, int yy  )
{
   elem = dc_elem_dot;
   x1 = xx; y1 = yy;
}

void dc_elem::make_point ( int xx, int yy )
{
   elem = dc_elem_point;
   x1 = xx; y1 = yy;
}

void dc_elem::make_line ( int xx, int yy, int xp, int yp)
{
   elem = dc_elem_line;
   x1 = xx; y1 = yy;
   x2 = xp; y2 = yp;			
}

void dc_elem::make_circle ( int xx, int yy, int xp, int yp )
{
   elem = dc_elem_circle;
   x1 = xx; y1 = yy;
   x2 = xp; y2 = yp;			
}

void dc_elem::make_rect ( int xx, int yy, int xp, int yp )
{
   elem = dc_elem_rect;
   x1 = xx; y1 = yy;
   x2 = xp; y2 = yp;			
}

void dc_elem::set_color ( int idx ) 
{
  if ( idx >= USR_COLORD && idx < USR_COLOR5+1 )
    color = idx;
}

int dc_elem::get_color()
{
  return color;
}

// may need a better pen/brush management system.
void dc_elem::render ( Widget widget, x11font_list *fl )
{
  if ( hider > 0 ) return; // gr support

  if ( visible < 1 ) // is it allowed to display
    {
      Display *dpy = XtDisplay ( widget );
      Drawable window = XtWindow ( widget );
      XGCValues gcv;
      Pixel wfg = 1, wts = 1;
      GC gcx;
      
      if (fl== NULL)
	{
	  x11font_list *fonts = NULL; 
	  XtVaGetValues( widget, XmNuserData, &fonts, NULL );
	  fl = fonts;
	}
      
      XtVaGetValues(widget, XmNforeground, &wfg, XmNtopShadowColor, &wts, NULL);  
      gcv.foreground = wfg;
      gcx = XCreateGC(dpy, RootWindowOfScreen(XtScreen(widget)), GCForeground, &gcv);
      
      switch ( color )
	{
	case USR_COLOR1: XSetForeground(dpy, gcx, globals.evm_color1 ); break; 
	case USR_COLOR2: XSetForeground(dpy, gcx, globals.evm_color2 ); break; 
	case USR_COLOR3: XSetForeground(dpy, gcx, globals.evm_color3 ); break; 
	case USR_COLOR4: XSetForeground(dpy, gcx, globals.evm_color4 ); break; 
	case USR_COLOR5: XSetForeground(dpy, gcx, globals.evm_color5 ); break;
	default :
	  XSetForeground(dpy, gcx, wfg); 
	  break;
	}
      XSetLineAttributes( dpy,gcx, width, style==SHAPE_DOT?LineOnOffDash:LineSolid, CapButt, JoinMiter);
      
      if ( m_selected ) // 126497 override color
	XSetForeground(dpy, gcx, globals.evm_color_select ); 
	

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
 	    XDrawLine(dpy,window,gcx, x1+offx,y1+offy, x2+offx, y2+offy );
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
	    if ( string && fl )
	      {
		XFontStruct *targetFont = NULL;
		if ( family==0 && points==0 ) // install default font
		  targetFont = fl->obtain_fontstruct (dpy, FONTFAMILY_DEFAULT, 12 );
		else
		  targetFont = fl->obtain_fontstruct (dpy,family,points);
		
		if (targetFont)
		  XSetFont ( dpy,gcx,targetFont->fid );
		
		XDrawString(dpy,window,gcx,x1+offx,y1+offy, string, strlen(string) );
	      }
	  }
	  break;
	case dc_elem_last: break;	
	}	
      XFreeGC (dpy, gcx ); // clean up gc  
    }
 }

XFontStruct *dc_elem::get_font(Widget widget)
{
  if ( elem == dc_elem_text && widget )
    { 
      x11font_list *fonts = NULL; 
      XtVaGetValues( widget, XmNuserData, &fonts, NULL );
      if (fonts)
	{
	  if ( family == 0 && points == 0 ) 
	    return fonts->obtain_fontstruct ( XtDisplay(widget), FONTFAMILY_DEFAULT, 12 );
	  else 
	    return fonts->obtain_fontstruct ( XtDisplay(widget), family, points );
	}
    }
  return NULL;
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

const char* dc_elem::family_to_str ( int fn )  // font family conversion
{
  if ( fn >= FONTFAMILY_DEFAULT && fn < FONTFAMILY_TELETYPE+1 )
    return family_values[fn];
  return NULL;  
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

const char* dc_elem::index_to_str ( int idx )  // index conversion
{
  if ( idx >= ELM_TYPE && idx < ELM_OFFY+1 )
    return elm_values[idx];
  return NULL;
}

int dc_elem::str_to_index ( const char *strn ) 
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = ELM_TYPE; nn < ELM_OFFY +1; nn++ )
	if ( strcasecmp ( strn, elm_values[nn]) == 0 ) return nn;
    }
  return -1;
}

const char* dc_elem::color_to_str ( int idx )  // user color conversion
{
  if ( idx >= USR_COLORD && idx < USR_COLOR5+1 )
    return ucolor_values[idx];
  return NULL;
}

int dc_elem::str_to_color( const char *strn ) 
{
  if (strn)
    {
      static int nn = 0;
      for ( nn =  USR_COLORD; nn <  USR_COLOR5 +1; nn++ )
	if ( strcasecmp ( strn, ucolor_values[nn]) == 0 ) return nn;
    }
  return -1;
}


//  ######  #       ######  #    #          #          #     ####    #####
//  #       #       #       ##  ##          #          #    #          #
//  #####   #       #####   # ## #          #          #     ####      #
//  #       #       #       #    #          #          #         #     #
//  #       #       #       #    #          #          #    #    #     #
//  ######  ######  ######  #    # #######  ######     #     ####      #


// expandable array of dc_elems
dc_elem *elem_list::alloc_node ()
{
  return new dc_elem;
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

elem_list::elem_list(): pointer_base (), last_add(0)
{
  set_grow_size ( 5 ); // sets grow_by sizing
} 

elem_list::elem_list( const elem_list &other ) : pointer_base (), last_add(0)
{
  int nn = 0; 
  int nmax = other.get_last()+1;
  const dc_elem *myelem = NULL;
  for ( nn=0; nn<nmax; nn++ ) // walk and clone.
    {
      myelem = other.get_elem (nn);
      if ( myelem )
	add_elem ( new dc_elem ( *myelem) );
    }
  set_grow_size ( 5 ); // sets grow_by sizing
} 

elem_list::~elem_list() 
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  last_add = 0;
}

void elem_list::Zap()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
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

const dc_elem* elem_list::get_elem ( int nn ) const
{ 
  if  ( nn >= 0 && nn<void_ptr_length )
    {
      return ((dc_elem *)void_ptr[nn] );
    }
  return ( (dc_elem *)NULL );
}

int elem_list::append_elem()
{ 
  set_index ( get_last()+1, (void*)alloc_node() );
  calculate_internals();
  last_add++;
  return last_add;
}

int elem_list::add_elem( dc_elem *ex )
{ 
  set_index ( last_add, (void*)ex );
  calculate_internals();
  last_add++;
  return last_add;
}

void elem_list::remove_elem( int nn )
{
  remove_index (nn);
  calculate_internals();
  last_add--;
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
	 if ( elmtag )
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
	 if ( elmtag )
	   {
	     if ( strcmp ( elmtag, tag ) ==  0 )
	       ex->set_visible ( vis );
	   }
	}
    }
}

void elem_list::move_rows ( int fromRow, int toRow, int targetRow ) // 8-25-06 VG
{
  int from = fromRow;
  int to = toRow;
  int target = targetRow;
  int nn = 0, numrows = 0; 
 
  if ( from < to ) numrows = to - from;
  else numrows = from - to;

  numrows++;

  if ( from == to ) // simp case
    {
      if ( from != target) // dont insert on self genius.
	move_index ( from, target );
    }
  else // mult-row move
    {
      if ( target >= from && target < to ) // bozo - RIGHT IN THE MIDDLE!
	{
	  ; // do nothing, your user is confused.
	}
      else
	{
	  pointer_base *rows = sub_array ( from, to+1 ); // returns a copy of rows

	  if (rows)
	    merge_array ( rows, 0, numrows, target ); 	  

	  if ( target > from ) // moved info down
	    {
	      for ( nn=0; nn<numrows; nn++ )
		{
		  remove_index ( from ); // chop! this removes the index & data and compresses
		}
	    }
	  else // move it up, calc new position of old data
	    {
	      for ( nn=0; nn<numrows; nn++ )
		{
		  remove_index ( from+numrows ); // chop!
		}
	    }
	  delete rows;
	  rows = NULL;
	}
    }
}


static int next_close = 0; // counter to get to the next equally close element!

// interactive editor support
// what element is close to this point on the screen
int elem_list::close_to ( int xx, int yy, int *dx )
{
  int nn=0;  
  dc_elem *ex = NULL;
  int cld = 10000; // closest distance 
  int i1=0;
  static int cln = -1; // closest elem index
  int num_close = 0; // is there more than one close ?
  
  *dx = 10000;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      ex = get_elem(nn);
      if ( ex )
	{
	  switch ( ex->get_type() ) // each object has a different methodology
	    {
	    case dc_elem_point: break;
	    case dc_elem_line: // check the two end points
	      i1 = distance ( xx,yy, ex->get_x1(), ex->get_y1() ); 
	      if ( i1 < cld ) 
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      i1 = distance ( xx,yy, ex->get_x2(), ex->get_y2() ); 
	      if ( i1 < cld )
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      break;	
	    case dc_elem_circle : // check 4 corners
	    case dc_elem_rect :
	      i1= distance ( xx,yy, ex->get_x1(), ex->get_y1() ); // tl corner 
	      if ( i1 < cld ) 
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      i1= distance ( xx,yy, ex->get_x1(), ex->get_y1()+ex->get_y2() ); // tl corner
	      if ( i1 < cld ) 
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      i1= distance ( xx,yy, ex->get_x1()+ex->get_x2(), ex->get_y1() ); //bl corner
	      if ( i1 < cld ) 
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      i1= distance ( xx,yy, ex->get_x1()+ex->get_x2(), ex->get_y1()+ex->get_y2() ); // br corner 
	      if ( i1 < cld ) 
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      break;
	    case dc_elem_dot :  // check origin
	    case dc_elem_text : // check origin
	      i1= distance ( xx,yy, ex->get_x1(), ex->get_y1() ); 
	      if ( i1 < cld ) 
		{
		  cld = i1;
		  cln = nn;
		}
	      else if (i1 == cld ) // some element has the same coord...
		{
		  num_close++; // count it
		  if ( next_close == num_close )
		    cln = nn; // capture the nth
		}
	      break;
	    }
	}
    }
  if ( num_close == 0) // reset the counter we dont need it right now...
    next_close = 0;
  else // inc to the next elem
    {
      next_close ++; // go to the net one
      if ( next_close > num_close ) // wrap it.
	next_close = 0; // and restart.
    }

  *dx = cld; 
  return cln;
}

void elem_list::clear_selects()  // 126497 clears select on internal objects
{
  int nn=0;  
  dc_elem *ex = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      ex = get_elem(nn);
      if ( ex ) ex->set_unselect(); 
    }
}


static int elemtype_sort (const void *n1, const void *n2, void* sort)
{
  int* iSort_reverse = (int*)sort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->type_to_str (gb1->get_type());  
  if ( gb2 )
    s2 = gb2->type_to_str (gb2->get_type());   
  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

static int elemstring_sort (const void *n1, const void *n2, void* sort)
{
  int* iSort_reverse = (int*)sort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->get_string();  
  if ( gb2 )
    s2 = gb2->get_string();  
  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

static int elemtag_sort (const void *n1, const void *n2, void* sort)
{
  int* iSort_reverse = (int*)sort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->get_group_tag();  
  if ( gb2 )
    s2 = gb2->get_group_tag();  
  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

static int emelx_sort (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_x1();
  if ( gb2 )
    i2 = gb2->get_x1();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int emelx2_sort (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_x2();
  if ( gb2 )
    i2 = gb2->get_x2();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int emely_sort (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_y1();
  if ( gb2 )
    i2 = gb2->get_y1();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int emely2_sort (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_elem *gb1 = *( dc_elem **)n1;
  dc_elem *gb2 = *( dc_elem **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_y2();
  if ( gb2 )
    i2 = gb2->get_y2();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}
 

void elem_list::sortit( sort_column sort_type ) // 126497
{
  int iSort_reverse = sort_reverse;
  int compare_params[2];
  compare_params[0] = sort_reverse;
  compare_params[1] = sorting_mode;

  if (sort_type == graphics_type ) do_sort(elemtype_sort, &iSort_reverse);    // string
  else if (sort_type == graphics_string ) do_sort(elemstring_sort, &iSort_reverse); // string
  else if (sort_type == graphics_x ) do_sort(emelx_sort, &compare_params);       // int
  else if (sort_type == graphics_y ) do_sort(emely_sort, &compare_params);       // int
  else if (sort_type == graphics_x2 ) do_sort(emelx2_sort, &compare_params);      // int
  else if (sort_type == graphics_y2 ) do_sort(emely2_sort, &compare_params);      // int
  else if (sort_type == graphics_tag ) do_sort(elemtag_sort, &iSort_reverse);     // int
  else
    {
      XBell( DisplayP, 100 ); // cant sort this column
    }
}

//  #####    ####           #####      #     ####    #####  #    #  #####   ######
//  #    #  #    #          #    #     #    #    #     #    #    #  #    #  #
//  #    #  #               #    #     #    #          #    #    #  #    #  #####
//  #    #  #               #####      #    #          #    #    #  #####   #
//  #    #  #    #          #          #    #    #     #    #    #  #   #   #
//  #####    ####  #######  #          #     ####      #     ####   #    #  ######
 
dc_picture::dc_picture( const char *pname ) :
                        offsetx(0), 
                        offsety(0), 
                        name ( NULL ),
                        igraphics(NULL),
			drawit(1),
			//	fonts (NULL),
			ex(0),
			ey(0),
			m_selected(false)
{
    igraphics = new elem_list;
    // fonts = new x11font_list;
    if ( pname)
      {
	name = new char [strlen(pname) +1 ];
	strcpy ( name, pname );
      }
}

dc_picture::dc_picture( const dc_picture &other ) :
                        offsetx(0), 
                        offsety(0), 
                        name ( NULL ),
                        igraphics(NULL),
			drawit(1),
			//	fonts (NULL),
			ex(0),
			ey(0),
			m_selected(false)
{
  offsetx = other.offsetx; 
  offsety = other.offsety;
  drawit = other.drawit; 
  ex = other.ex;
  ey = other.ey;
  set_name ( other.name );
  igraphics = new elem_list (*other.igraphics);
  // fonts = new x11font_list(*other.fonts);  
}

const dc_picture& dc_picture::operator= (const dc_picture &other ) // assign operator 
{
  // Check for self-assignment!
  if (this == &other) // Same object?
    return *this;     // Yes, so skip assignment, and just return *this.
  
  offsetx = other.offsetx; 
  offsety = other.offsety;
  drawit = other.drawit; 
  ex = other.ex;
  ey = other.ey;
  set_name ( other.name );
  if (igraphics) delete igraphics;
  igraphics = new elem_list (*other.igraphics);
  //  if (fonts) delete fonts;
  //  fonts = new x11font_list(*other.fonts);  
  return *this; 
}

dc_picture::dc_picture( char_list *clist ) :
  name(NULL),
  offsetx(0), 
  offsety(0), 
  igraphics(NULL),
  drawit(1),
  // fonts (NULL),
  ex(0),
  ey(0),
  m_selected(false)
{
  igraphics = new elem_list;
  //  fonts = new x11font_list;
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
  // delete fonts; fonts = NULL;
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
  if (elemx) // find the extents
    {
      if ( elemx->get_x1() > ex ) ex = elemx->get_x1();
      if ( elemx->get_y1() > ey ) ey = elemx->get_y1(); 
      if ( elemx->get_x2() > ex ) ex = elemx->get_x2(); 
      if ( elemx->get_y2() > ey ) ey = elemx->get_y2();  
    }
  if (igraphics)
    igraphics->insert_index( igraphics->get_last(), (void*)elemx );
}

// fixes insert point compared to add_elem()
void dc_picture::append_elem( dc_elem *elemx ) 
{
  if (elemx) // find the extents
    {
      if ( elemx->get_x1() > ex ) ex = elemx->get_x1();
      if ( elemx->get_y1() > ey ) ey = elemx->get_y1(); 
      if ( elemx->get_x2() > ex ) ex = elemx->get_x2(); 
      if ( elemx->get_y2() > ey ) ey = elemx->get_y2();  
    }
  if (igraphics)
    igraphics->insert_index( igraphics->get_last()+1, (void*)elemx );
}

int dc_picture::get_ex()  // extents of contained graphics
{
  return ex;
}

int dc_picture::get_ey() 
{
  return ey;
}

void dc_picture::remove_elem ( int nn ) 
{
  if (igraphics)
    igraphics->remove_elem ( nn );
}

dc_elem* dc_picture::get_elem ( int num ) 
{
  if (igraphics)
    return ( igraphics->get_elem ( num ) );
  return NULL;
}

void dc_picture::set_offsets ( int xx, int yy )
{
  offsetx = xx;
  offsety = yy;
  int nn = 0;
  dc_elem *elemx = NULL;
  if (igraphics)
    for (nn = 0; nn<get_num(); nn++)
      {
	elemx = igraphics->get_elem(nn);
	if ( elemx )
	  elemx->set_offsets ( xx, yy );
      }	
}

void dc_picture::set_draw_enable (int value)
{
  drawit = value;
}

int dc_picture::get_draw_enable()
{
  return drawit;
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
	    // elemx->render( widx, fonts );
	    elemx->render( widx, NULL ); // anti-lag
	  }		
      }
}

void dc_picture::render_elem ( Widget widx, int nn )
{
  if (drawit == 0 ) return;
  
  dc_elem *elemx = NULL;
  if (igraphics)
    {     
      elemx = igraphics->get_elem(nn);
      if ( elemx )
	{
	  elemx->set_offsets (offsetx, offsety );
	  // elemx->render( widx, fonts );
	  elemx->render( widx, NULL ); //antilag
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

const char* dc_picture::index_to_str ( int idx )  // index conversion
{
  if ( idx >= PIC_NAME && idx < PIC_OFFY+1 )
    return pic_values [idx];
  return NULL;
}

int dc_picture::str_to_index ( const char*strn ) 
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = PIC_NAME; nn < PIC_OFFY+1; nn++ )
	if ( strcasecmp ( strn, pic_values[nn]) == 0 ) return nn;
    }
  return -1;
}

void dc_picture::set_select()  // 126497 select supports 
{
  m_selected = true; // object selected
  
  int nn = 0;	 // select elements in list
  dc_elem *elemx = NULL;
  if (igraphics)
    for (nn = 0; nn<get_num()+1; nn++)
      {     
	elemx = igraphics->get_elem(nn);
	if ( elemx )
	  elemx->set_select(); 	
      }
} 

void dc_picture::set_unselect()  // 126497 select supports 
{
  m_selected = false; // object unselected
  
  int nn = 0;	 // unselect elements in list
  dc_elem *elemx = NULL;
  if (igraphics)
    for (nn = 0; nn<get_num()+1; nn++)
      {     
	elemx = igraphics->get_elem(nn);
	if ( elemx )
	  elemx->set_unselect(); 	
      } 
} 

void dc_picture::clear_selects() // 126497 clears select on internal elem_list 
{
  int nn = 0;	
  dc_elem *elemx = NULL;
  if (igraphics)
    for (nn = 0; nn<get_num()+1; nn++)
      {     
	elemx = igraphics->get_elem(nn);
	if ( elemx )
	  elemx->set_unselect();	
      }
}


//  #####      #     ####    #####  #    #  #####   ######          #          #
//  #    #     #    #    #     #    #    #  #    #  #               #          #
//  #    #     #    #          #    #    #  #    #  #####           #          #
//  #####      #    #          #    #    #  #####   #               #          #
//  #          #    #    #     #    #    #  #   #   #               #          #
//  #          #     ####      #     ####   #    #  ###### #######  ######     #

// expandable array of dc_pictures
dc_picture *picture_list::alloc_node ()
{
  return new dc_picture;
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
  
picture_list::picture_list(): pointer_base (), last_add (0)
{
  set_grow_size ( 5 ); // sets grow_by sizing
} 

picture_list::picture_list( const picture_list &other ) : pointer_base (), last_add (0)
{
  int nn = 0; 
  int nmax = other.get_last()+1;
  const dc_picture *myelem = NULL;
  for ( nn=0; nn<nmax; nn++ ) // walk and clone.
    {
      myelem = other.get_picture (nn);
      if (myelem)
	add_picture ( new dc_picture (*myelem) );
    }  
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

void picture_list::remove_picture( int nn )
{
  dealloc_node (nn); // get the picture and remove it
  remove_index (nn); // take care of the hole
  calculate_internals(); // update stats 
  last_add--;
}

dc_picture* picture_list::get_picture ( int nn )
{
   if ( nn >= 0 && nn < void_ptr_length )
    {
      return ((dc_picture *)void_ptr[nn] );
    }
  return ( (dc_picture *)NULL );
}

const dc_picture* picture_list::get_picture ( int nn ) const
{
   if ( nn >= 0 && nn < void_ptr_length )
    {
      return ((dc_picture *)void_ptr[nn] );
    }
  return ( (dc_picture *)NULL );
}

// interactive editor support
// what picture is close to this point on the screen
int picture_list::close_to ( int xx, int yy, int *dx )
{
  int nn=0;  
  dc_picture *ex = NULL;
  int cld = 10000; // closest distance 
  int i1=0;
  static int cln = -1; // closest elem index
  *dx = 10000;
  for ( nn=1; nn<void_ptr_length; nn++ )
    {
      ex = get_picture(nn);
      if ( ex )
	{
	  i1 = distance ( xx,yy, ex->get_offx(), ex->get_offy() ); 
	  if ( i1 < cld ) 
	    {
	      cld = i1;
	      cln = nn;
	    }
	}
    }
  *dx = cld;
  return cln;
}	  


dc_picture* picture_list::find_picture( const char *local_name )
{
  int nn = 0;
  dc_picture* px = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      px = get_picture(nn);
      if ( px )
	if ( px->get_name() && local_name )
	  if ( strcmp ( px->get_name(), local_name ) == 0 )
	    return px;
    }    
  return NULL;
}

void picture_list::render( Widget widget, int drawit )
{
  if ( drawit && widget )
    {
      XClearWindow( XtDisplay(widget), XtWindow (widget) );
      int nn = 0;
      dc_picture* px = NULL;
      for ( nn=0; nn<void_ptr_length; nn++ )
	{
	  px = get_picture(nn);
	  if ( px )
	    px->render ( widget);
	}    
    }
}

void picture_list::render_pic_elem ( Widget widget, int pic, int elm )
{
  if ( widget )
    {
      //   XClearWindow( XtDisplay(widget), XtWindow (widget) );
      dc_picture* px = get_picture(pic);
      if ( px )
	px->render_elem ( widget, elm );
    }
}

void picture_list::clear_selects() // 126497 clears select on internal elem_list 
{
  int nn = 0;
  dc_picture* px = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      px = get_picture(nn);
      if ( px ) px->clear_selects();
    }
}

int picture_list::append_picture()
{ 
  set_index ( last_add, (void*)alloc_node() );
  //  set_index ( get_last()+1, (void*)alloc_node() );
  calculate_internals();
  last_add++;
  return last_add;
}

int picture_list::add_picture( dc_picture* px )
{ 
  set_index ( last_add, (void*)px );
  //set_index ( get_last()+1, (void*)px );
  calculate_internals();
  last_add++;
  return last_add;
}

// must not allow the moving of row 0
void picture_list::move_rows ( int fromRow, int toRow, int targetRow) // 8-25-06 VG
{
  // fprintf ( stderr, "picture_list::move_rows (%d,%d,%d)\n", fromRow,toRow,targetRow );
  int from = fromRow;
  int to = toRow;
  int target = targetRow;
  int nn = 0, numrows = 0; 
 
  if ( from < to ) numrows = to - from;
  else numrows = from - to;

  numrows++;

  if ( from == to ) // simp case
    {
      if ( from != target) // dont insert on self genius.
	move_index ( from, target );
    }
  else // mult-row move
    {
      if ( target >= from && target < to ) // bozo - RIGHT IN THE MIDDLE!
	{
	  ; // do nothing, your user is confused.
	}
      else
	{
	  pointer_base *rows = sub_array ( from, to+1 ); // returns a copy of rows

	  if (rows)
	    merge_array ( rows, 0, numrows, target ); 	  

	  if ( target > from ) // moved info down
	    {
	      for ( nn=0; nn<numrows; nn++ )
		{
		  remove_index ( from ); // chop! this removes the index & data and compresses
		}
	    }
	  else // move it up, calc new position of old data
	    {
	      for ( nn=0; nn<numrows; nn++ )
		{
		  remove_index ( from+numrows ); // chop!
		}
	    }
	  delete rows;
	  rows = NULL;
	}
    }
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


static int picname_sort (const void *n1, const void *n2, void* sort)
{
  int* iSort_reverse = (int*)sort;
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_picture *gb1 = *( dc_picture **)n1;
  dc_picture *gb2 = *( dc_picture **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->get_name();  
  if ( gb2 )
    s2 = gb2->get_name();  
  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

static int picx_sort (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_picture *gb1 = *( dc_picture **)n1;
  dc_picture *gb2 = *( dc_picture **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_offx();
  if ( gb2 )
    i2 = gb2->get_offx();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int picy_sort (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  dc_picture *gb1 = *( dc_picture **)n1;
  dc_picture *gb2 = *( dc_picture **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_offy();
  if ( gb2 )
    i2 = gb2->get_offy();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

void picture_list::fixit()  // used to find diagram after the sort and move it back to 0.
{
  int nn = 0, diagramat = -1;
  dc_picture* px = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      px = get_picture(nn);
      if ( px && px->get_name() )
	if ( strcmp ( px->get_name(), "diagram" ) == 0 )
	  diagramat = nn;
    }    
  
  if ( diagramat > 0 )
    {
      move_index ( diagramat, 0 );
    } 
}

void picture_list::sortit( sort_column sort_type )  // 126497
{
  int iSort_reverse = sort_reverse;
  int compare_params[2];
  compare_params[0] = sort_reverse;
  compare_params[1] = sorting_mode;
  if (sort_type == components_name )
    {
      do_sort (picname_sort, &iSort_reverse); 
      fixit(); // move "diagram" back to index 0.
    }
  else if (sort_type == components_x )
    {
      do_sort (picx_sort, &compare_params);  
      fixit(); // move "diagram" back to index 0.
    }
  else if (sort_type == components_y )
    {
      do_sort (picy_sort, &compare_params);
      fixit(); // move "diagram" back to index 0.
    }
  else
    {
      XBell( DisplayP, 100 ); // cant sort this column
    }
}

//   ####    ####   #    #   #####  #####    ####   #
//  #    #  #    #  ##   #     #    #    #  #    #  #
//  #       #    #  # #  #     #    #    #  #    #  #
//  #       #    #  #  # #     #    #####   #    #  #
//  #    #  #    #  #   ##     #    #   #   #    #  #
//   ####    ####   #    #     #    #    #   ####   ######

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
		   itip(NULL),
		   custom_content(NULL),
		   custom_state(0),
		   cwidth(0),
		   shade_fg(0),
		   shade_bg(0),
		   simstr(NULL),
		   m_selected(false)
                  { 
                  }

control::control( const control &other )  : 
                   controlx (NULL), 
                   itype(ct_last), 
                   iid(-1), 
                   ix1(0), 
                   iy1(0), 
                   ix2(0), 
                   iy2(0),
		   cwidth(0),
                   iname(NULL),
		   ivalue(NULL),
		   itip(NULL),
		   custom_content(NULL),
		   custom_state(0),
		   shade_fg(0),
		   shade_bg(0),
		   simstr(NULL),
		   m_selected(false)
{
  itype = other.itype;
  iid = other.iid; 
  ix1 = other.ix1;
  iy1 = other.iy1;
  ix2 = other.ix2;
  iy2 = other.iy2;
  cwidth = other.cwidth;
  custom_state = other.custom_state;
  shade_fg = other.shade_fg;
  shade_bg = other.shade_bg;
  set_name( other.iname );
  set_value( other.ivalue );
  set_tooltip ( other.itip);
  set_simstr(other.simstr);
  custom_content = new picture_list (*other.custom_content);
  controlx = NULL; // assigned in void control::manifest_control () 
}

const control& control::operator= (const control &other )  // assign operator 
{
  // Check for self-assignment!
  if (this == &other) // Same object?
    return *this;     // Yes, so skip assignment, and just return *this.

  itype = other.itype;
  iid = other.iid; 
  ix1 = other.ix1;
  iy1 = other.iy1;
  ix2 = other.ix2;
  iy2 = other.iy2;
  cwidth = other.cwidth;
  custom_state = other.custom_state;
  shade_fg = other.shade_fg;
  shade_bg = other.shade_bg;
  set_name( other.iname );
  set_value( other.ivalue );
  set_tooltip ( other.itip);
  set_simstr(other.simstr);
  if (custom_content) delete custom_content;
  custom_content = new picture_list (*other.custom_content);
  controlx = NULL; // assigned in void control::manifest_control () 
  return *this;
}

control::control(char_list *clist ) : 
  controlx (NULL), 
  itype(ct_last), 
  iid(-1), 
  ix1(0), 
  iy1(0), 
  ix2(0), 
  iy2(0),
  cwidth(0),
  iname(NULL),
  ivalue(NULL),
  itip(NULL),
  custom_content(NULL),
  custom_state(0),
  shade_fg(0),
  shade_bg(0),
  simstr(NULL),
  m_selected(false)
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
  if (clist->get_entry (CON_CWIDTH))
    cwidth= atoi (clist->get_entry (CON_CWIDTH));
  if (clist->get_entry (CON_TYPE))
    itype = control::str_to_type (clist->get_entry (CON_TYPE)); 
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
  if (clist->get_entry (CON_CWIDTH))
    cwidth= atoi (clist->get_entry (CON_CWIDTH));
  if (clist->get_entry (CON_TYPE))
    itype = control::str_to_type (clist->get_entry (CON_TYPE)); 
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
      if (itype == ct_pushbutton || itype == ct_text || itype == ct_custom )
	XtRemoveAllCallbacks(controlx, XmNactivateCallback ); 
      if (itype == ct_checkbutton || itype == ct_spinbox || itype == ct_spintext )
	XtRemoveAllCallbacks(controlx, XmNvalueChangedCallback ); 
      if (itype == ct_combo || itype == ct_choice  )
	XtRemoveAllCallbacks(controlx, XmNselectionCallback ); 
      if ( itype == ct_list )
      {
          Widget listWid = NULL;
          XtVaGetValues( controlx, XmNworkWindow, &listWid, NULL);
          if(listWid)
          {
              XtRemoveAllCallbacks(listWid, XmNbrowseSelectionCallback );
          }
      }
      if (itype == ct_custom || itype == ct_led )
	XtRemoveAllCallbacks(controlx, XmNexposeCallback ); // blank the callbacks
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
	  fprintf ( fp, "<id>%d</id>\n", get_id() );
	}
      if (get_cwidth() > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<chars>%d</chars>\n", get_cwidth() );
	}

      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<type>%s</type>\n", type_to_str (get_type()) );
      
      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<x1>%d</x1> <y1>%d</y1> <x2>%d</x2> <y2>%d</y2>\n",
	     get_x1(), get_y1(), get_x2(), get_y2() );
       
      if (get_tooltip() && strlen (get_tooltip()) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<tooltip>%s</tooltip>\n", get_tooltip() );
	}
      if (get_simstr() && strlen (get_simstr()) > 0 )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<strings>%s</strings>\n", get_simstr() );
	}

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

void control::set_type ( control_type tn )
{ 
  itype = tn;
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

long control::get_id()
{  
  return iid;
}

void control::set_name(const char *namex)
{
  if ( iname )
    delete [] iname;
  if ( namex )
    {
      iname  = new char [strlen(namex) +1 ];
      strcpy ( iname, namex );
    }
} 

void control::set_tooltip(const char *namex)
{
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

const char* control::get_simstr()
{
  return simstr;
}

void control::set_value(const char *valuex, int update )
{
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
	    case ct_custom :  
	      {
		state = 1;
		if ( ivalue == NULL ) state = 0;
		else if ( strcmp ( ivalue, "0" ) == 0 ) state = 0;
		else if ( strcmp ( ivalue, "off" ) == 0 ) state = 0;
		else if ( strcasecmp ( ivalue, "false" ) == 0 ) state = 0;
		set_custom_state ( state );
		evm_draw_custom ( controlx, this );
	      }
	    break;
 	    case ct_list : 
	      {
		// convert string to selection?
              Widget listWid = NULL;
              XtVaGetValues( controlx, XmNworkWindow, &listWid, NULL);
              if(listWid)
              {
        		XmString lista = XmStringCreateLtoR( ivalue ? ivalue : (char*)"", XmSTRING_DEFAULT_CHARSET);
        		XmListSelectItem ( listWid, lista, False );
        		if ( lista ) XmStringFree (lista);
              }
 	      }
	    break;
	    case ct_choice :  
	    case ct_combo : 
	      {
		Widget ctext = XtNameToWidget( controlx, "Text");
		if ( ctext )
		  XmTextFieldSetString ( ctext, ivalue ? ivalue : (char*)"" );
	      }
	    break;
 	    case ct_spintext : 
	    case ct_spinbox :
	      {
		XmString spina = XmStringCreateLtoR( ivalue ? ivalue : (char*)"", XmSTRING_DEFAULT_CHARSET);
		XmSimpleSpinBoxSetItem( controlx, spina );
		if ( spina ) XmStringFree (spina);
	      }
	    break;
	    case ct_text :  
	      XmTextFieldSetString ( controlx, ivalue?ivalue:(char*)"" );
	      break;
	    case ct_led : 
	      {
		state = 0;
		if (ivalue == NULL ) state = 0;
		else state = atoi(ivalue);
		set_custom_state ( state );
		evm_set_led_value ( controlx, state ); 
		evm_draw_led ( controlx );
	      }
	    break;	    
 	    case ct_last : break; 
	    }
	}
    }
} 

const char* control::get_value()
{
  return (const char*) ivalue;
}

void control::set_id( long idx ) 
{
  iid = idx; 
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

const char *control::get_type_string()
{
  if ( controlx)
    {
      switch ( itype )
	{
	case ct_pushbutton : return ( "pushbutton" );  
	case ct_checkbutton : return ( "check" ); 
	case ct_choice : return ( "choice" ); 
	case ct_combo : return ( "combo" ); 
	case ct_list : return ( "list" );  
	case ct_spinbox : return ( "spin" ); 
	case ct_text : return ( "text" );  
	case ct_label : return ( "label" ); 
	case ct_custom : return ( "custom" ); 
	case ct_led : return ( "led" ); 
    case ct_plot : return ( "plot" ); 
    case ct_table : return ( "table" ); 
	case ct_last : break; 
	}
    }
  return NULL;
}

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
}

void control::set_shade ( int fg_value, int bg_value )
{
  shade_fg = fg_value;
  shade_bg = bg_value;
  if ( controlx ) // if valid apply shading
    {
      
      switch( shade_fg )  // ie usally the text color ...
	{
  	case 1 : // un-uniform color
  	  XtVaSetValues(controlx, XmNforeground, globals.evm_color_uni, NULL ); break;
  	case 2 : // in stored state color
  	  XtVaSetValues(controlx, XmNforeground, globals.evm_color_sts, NULL ); break;
	default : // default fg color
	  XtVaSetValues(controlx, XmNforeground, globals.evm_color_fg, NULL );
	  break;
	}

      switch( shade_bg ) // usally the background color
	{
	case 1 : // color index 1
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color1, NULL ); break;
	case 2 : // color index 2
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color2, NULL ); break;
	case 3 : // color index 3
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color3, NULL ); break;
	case 4 : // color index 4
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color4, NULL ); break;
	case 5 : // color index 5
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color5, NULL ); break;

	case 6 : // ro
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_ro, NULL ); break;
	case 7 : // uniform
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_uni, NULL ); break;
	case 8 : // applied
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_app, NULL ); break;
	case 9 : // error
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_err, NULL ); break;
	case 10 : // stored state
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_sts, NULL ); break;
	case 11 : // select -- new!
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_select, NULL ); break;
	default : // set to parent background color
	  XtVaSetValues(controlx, XmNbackground, globals.evm_color_bg, NULL ); break;
	}
    }
}

int control::get_shade( int fbg )
{
  if ( fbg == 0 )
    return shade_fg;  
  return shade_bg;
}

const char* control::index_to_str ( int idx )  // index conversion
{
  if ( idx >= CON_TYPE && idx < CON_STRINGS+1 )
    return con_values[idx];
  return NULL;
}

int control::str_to_index ( const char*strn ) 
{
  if (strn)
    {
      static int nn = 0;
      for ( nn = CON_TYPE; nn < CON_STRINGS+1; nn++ )
	if ( strcasecmp ( strn, con_values[nn]) == 0 ) return nn;
    }
  return -1;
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


int led_on_off = 0;

void control::manifest_control ( Widget parent, XtPointer data, XtCallbackProc callback ) 
{
  Arg wargs[24];
  int num_args = 0;
  char local_name[800];
  Widget entry = NULL;
  void *local_info_pointer = NULL;
  
  if ( parent == NULL ) return; // dont crash out!

  // generate widget name as menuname_entryN
  if ( iname == NULL )
    sprintf ( local_name, "%s_control", XtName(parent)?XtName(parent) :"GDT"  );
  else
    sprintf ( local_name, "%s", iname?iname :"unnamed" );
  
  XtSetArg ( wargs[num_args], XmNx, ix1 ); num_args++;
  XtSetArg ( wargs[num_args], XmNy, iy1 ); num_args++;
  XtSetArg ( wargs[num_args], XmNwidth, ix2 ); num_args++;
  XtSetArg ( wargs[num_args], XmNheight, iy2 ); num_args++;
  switch ( itype )
    {
    case ct_label : //  XmTITLE:
      {
	XmString booya = XmStringCreateLtoR( (char*)"", XmSTRING_DEFAULT_CHARSET);
	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
	XtSetArg ( wargs[num_args], XmNlabelString, booya ); num_args++;
	XtSetArg ( wargs[num_args], XmNborderWidth, 1 ); num_args++;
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
      XtAddCallback( entry, XmNactivateCallback, 
		     (XtCallbackProc)callback, (XtPointer)data );
      // make it accept the entered value if you leave the widget
      //       XtAddCallback( entry, XmNlosingFocusCallback,  
      // 		     (XtCallbackProc)callback, (XtPointer)data );
      break;
    case ct_combo : // XmValCOMBOBOX:
      XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
      XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_COMBO_BOX); num_args++;
      ///    XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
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
      ///     XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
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
    case ct_list :  
      {
          XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
          XtSetArg ( wargs[num_args], XmNlistSizePolicy, XmCONSTANT ); num_args++;
          Widget listWid = XmCreateScrolledList( parent, local_name, wargs, num_args );
         
          // XtAddCallback( entry, XmNsingleSelectionCallback, (XtCallbackProc)callback, (XtPointer)this);
          XtAddCallback( listWid, XmNbrowseSelectionCallback, (XtCallbackProc)callback, (XtPointer)data);
          XtVaSetValues(listWid, XmNuserData, local_info_pointer, NULL);
          // XtAddCallback( entry, XmNdefaultActionCallback, (XtCallbackProc)callback, (XtPointer)this);
          XtManageChild(listWid);
          entry = XtParent(listWid); // XmCreateScrolledList returns the list id, not the container.
      }
      break;
    case ct_led :   
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNhighlightThickness, 0 ); num_args++;
      entry = XmCreateDrawnButton( parent, local_name, wargs, num_args );
      XtAddCallback ( entry, XmNexposeCallback, (XtCallbackProc)evm_led_expose, NULL);
      XtVaSetValues( entry, XtVaTypedArg, XmNhighlightColor, XtRString, "red", strlen("red") + 1, NULL); 
      set_custom_state(1); // default the leds to being on, overriding the default value
      evm_set_led_value ( entry, get_custom_state() ); // evm_set_led_value ( entry, 1 );  //fake it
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
      XtSetArg ( wargs[num_args], (char*)XtNplotTitle, local_name ); num_args++;
      XtSetArg ( wargs[num_args], (char*)XtNshowLegend, False ); num_args++;
      XtSetArg ( wargs[num_args], (char*)XtNshowXLabel, False ); num_args++;
      XtSetArg ( wargs[num_args], (char*)XtNshowYLabel, False ); num_args++; 
      XtSetArg ( wargs[num_args], (char*)XtNdrawMinor, False ); num_args++; 
      XtSetArg ( wargs[num_args], (char*)XtNtitleFont, XtFONT_HELVETICA|14 ); num_args++; 
      entry = XtCreateManagedWidget( local_name, sciplotWidgetClass, parent, wargs, num_args );
      // need to hookup plot data container to property... (use simstr for demo?)
      break;

      case ct_table: // spreadsheet widget 10-29-2007 MEM
          {
              char * name = NULL;
              int local_name_len = local_name?strlen(local_name):0;
              if(local_name_len)
              {
                  name = new char[local_name_len + 25];
                  memset(name, 0, local_name_len + 25);
                  sprintf(name, "%s_sw", local_name);
              }

              // first set up the container scrolled window
              XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
              entry  = XtVaCreateManagedWidget(name?name:"sw1", xmScrolledWindowWidgetClass, parent,
                                               XmNscrollingPolicy, XmAPPLICATION_DEFINED, XmNrefigureMode, True,
                                               XmNallowResize, True, NULL );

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
             Widget sheetWidget = XtCreateManagedWidget( local_name?local_name:"table", 
                                                         spreadsheetWidgetClass, entry, wargs, num_args );
    
             XmScrolledWindowSetAreas( entry, hscrollBar, vscrollBar, sheetWidget );  

             // give us a simple interface
             BareInterface * grid = new BareInterface();
             XtVaSetValues ( sheetWidget, spreadsheetNinterface, grid,
                             spreadsheetNhScrollBar, hscrollBar, spreadsheetNvScrollBar, vscrollBar, NULL );

          }
         break;

    default:  // 6-10-99 VG 
      entry = XmCreateLabel( parent, (char*)"N.A.", wargs, num_args );
      break;
    } 
  if ( entry != NULL )
    {
      XtSetSensitive ( entry, True );  // apply sensitivity
      XtManageChild ( entry );
      set_control ( entry );
      set_shade(0,0); //mark them as normal
      set_geo (ix1,iy1,ix2,iy2 );
      if (get_tooltip()) 
	AddToolTip ( entry, get_tooltip() ); 
      else 
	AddToolTip ( entry, local_name ); // warm and fuzzy it.
      
      if (simstr) // simulate strings for enums
	{
	  char buffer[1024]; /// is this what is limiting Son?
	  char* temp = &simstr[0];
	  int nn=0, ecount =0;
	  char_list *l1 = new char_list( 1, LOCAL_STORE );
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

	  if (itype == ct_plot) // convert data
	    {
	      if (ecount > 0 )
		{
		  double *x_array = new double[ecount];
		  double *y_array = new double[ecount];  //SCIPLOT data collection
		  for ( nn=0; nn<ecount; nn++)
		    {
		      y_array[nn] = atof ( l1->get_entry(nn) );
		      x_array[nn] = (double)nn;
		    }
		  int dsnum = SciPlotListCreateDouble( entry, ecount,
						       x_array,
						       y_array,
						       (char*)"" ); 

		  SciPlotListSetStyle( entry, dsnum, 1, XtMARKER_NONE, 1, XtLINE_SOLID );
		  SciPlotUpdate( entry ); 
		  delete [] x_array;
		  delete [] y_array;
		}
	    }
	  
	  set_strings (l1);
	  delete l1;
	}
    }
}

void control::set_cwidth (int value) 
{
  cwidth= value;
}

int control::get_cwidth()
{
  return cwidth;
}

void control::set_strings ( int num, const char **strings ) // for list variants
{ 
  if ( controlx && strings )
    {
      Widget combolist = NULL;
      int nn=0, listnum = 0;
      char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
      for ( nn = 0; nn<num; nn++) 
	Items->set_entry ( nn, (char*)strings[nn] );
      
      XmStringTable table = Items->create_string_table();
      
      if ( get_type() == ct_choice )
	{
	  combolist = XtNameToWidget( controlx, "*List");
	  if (combolist)
	    {
	      XmListDeselectAllItems ( combolist );
	      XmListDeleteAllItems ( combolist );
	      XmListAddItems ( combolist, table, Items->list_length(), 1 ); 
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( combolist, XmNvisibleItemCount, listnum,  NULL );
	      XmComboBoxUpdate( controlx );
	    }
 	}
      else if ( get_type() == ct_combo )
	{
	  combolist = XtNameToWidget( controlx, "*List");
	  if (combolist )
	    {
	      XmListDeselectAllItems ( combolist );
	      XmListDeleteAllItems ( combolist );
	      XmListAddItems ( combolist, table, Items->list_length(), 1 ); 
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( combolist, XmNvisibleItemCount, listnum,  NULL );
	      XmComboBoxUpdate( controlx );
	    }
	}
      else if ( get_type() == ct_list )
	{
          Widget listWid = NULL;
          XtVaGetValues( controlx, XmNworkWindow, &listWid, NULL);
          if(listWid)
          {
              XmListDeleteAllItems ( listWid );
              XmListAddItems ( listWid, table, Items->list_length(), 1 ); 
          }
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
      Widget combolist = NULL;
      char_list_xt *Items = new char_list_xt ( listx->list_length(), OBJECT_NAME_LENGTH );
      int nn=0, listnum = 0;
      char buffe[128];

      for ( nn = 0; nn<listx->list_length(); nn++) 
	{
	  sprintf ( buffe, "%s", listx->get_entry(nn) );
	  {
	    int ii = 0, ilen = 0, irub = false;
	    ilen = strlen (buffe);
	    for (ii=0; ii<ilen; ii++)
	      {
		if ( buffe[ii] == ENUM_DELIMITER ) irub = true; // found delimiter
		if ( irub )  buffe[ii] = '\0'; // rubout from delimiter to old end of string
	      }
	  }
	  Items->set_entry ( nn, buffe );
	}

      XmStringTable table = Items->create_string_table();
      
      if ( get_type() == ct_choice )
	{
	  combolist = XtNameToWidget( controlx, "*List");
	  if (combolist)
	    {
	      XmListDeselectAllItems ( combolist );
	      XmListDeleteAllItems ( combolist );
	      XmListAddItems ( combolist, table, Items->list_length(), 1 ); 
	      XmComboBoxUpdate( controlx );
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( combolist, XmNvisibleItemCount, listnum,  NULL );
	    }
	  if (controlx && get_cwidth() > 0 )
	    {  // ooo this works! wooohooo 7-7-06 VG
	      XtVaSetValues( controlx, XmNcolumns, get_cwidth(), NULL ); 
	    }
     	}
      else if ( get_type() == ct_combo )
	{
	  combolist = XtNameToWidget( controlx, "*List");
	  if (combolist )
	    {
	      XmListDeselectAllItems ( combolist );
	      XmListDeleteAllItems ( combolist );
	      XmListAddItems ( combolist, table, Items->list_length(), 1 ); 
	      XmComboBoxUpdate( controlx );
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( combolist, XmNvisibleItemCount, listnum,  NULL );
	    }
	  if (controlx && get_cwidth() > 0 )
	    {  // ooo this works! wooohooo 7-7-06 VG
	      XtVaSetValues( controlx, XmNcolumns, get_cwidth(), NULL ); 
	    }
	}
      else if ( get_type() == ct_list )
	{
          Widget listWid = NULL;
          XtVaGetValues( controlx, XmNworkWindow, &listWid, NULL);
          if(listWid)
          {
        	  XmListDeleteAllItems ( listWid );
        	  XmListAddItems ( listWid, table, Items->list_length(), 1 ); 
          }
	}
      else if ( get_type() == ct_spintext )
	{
	  XtVaSetValues( controlx, XmNnumValues, Items->list_length(), XmNvalues, table, NULL );
	}
      delete Items; // destroy transport data structures
    }
}

void control::update_simstr()  //126603 make enum changes happen on change 
{
  if (simstr) // simulate strings for enums
    {
      char buffer[1024]; // is this what is limiting Son?
      char* temp = &simstr[0];
      int nn=0, ecount =0;
      char_list *l1 = new char_list( 1, LOCAL_STORE );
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


//   ####    ####   #    #   #####  #####    ####   #               #          #
//  #    #  #    #  ##   #     #    #    #  #    #  #               #          #
//  #       #    #  # #  #     #    #    #  #    #  #               #          #
//  #       #    #  #  # #     #    #####   #    #  #               #          #
//  #    #  #    #  #   ##     #    #   #   #    #  #               #          #
//   ####    ####   #    #     #    #    #   ####   ###### #######  ######     #

// expandable array of controls
control *control_list::alloc_node ()
{
  return new control;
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

control_list::control_list(): pointer_base (), last_add(0)
{
  set_grow_size ( 5 ); // sets grow_by sizing
}
 
control_list::control_list( const control_list &other ): pointer_base (), last_add(0)
{
  int nn = 0; 
  int nmax = other.get_last()+1;
  const control *myelem = NULL;
  for ( nn=0; nn<nmax; nn++ ) // walk and clone.
    {
      myelem = other.get_control (nn);
      if (myelem)
	add_control ( new control (*myelem) );
    }    
  // still need to manifest the controls...
  set_grow_size ( 5 ); // sets grow_by sizing
} 

control_list::~control_list() 
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  last_add = 0;
}
 
void control_list::manage_all ( int state )
{
  int nn=0, ii=0;
  control* cx = NULL;
  for ( ii=0; ii<void_ptr_length; ii++ )
    {
      cx = get_control(ii);
      if ( cx )
	{
	  if ( cx->get_control() )
	    {
	      if ( state ) XtManageChild ( cx->get_control() );
	      else XtUnmanageChild ( cx->get_control() );
	    }
	}
    }
}

void control_list::clear_selects() // 126497 clears select on internal objects 
{
  int nn=0;
  control* cx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      cx = get_control(nn);
      if ( cx ) cx ->set_unselect();
    }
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

void control_list::redo_widgets()
{
  int nn = 0;
  control* ctrl = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      ctrl = get_control (nn);
      if (ctrl)
	{
	  if (ctrl->get_select() ) 
	    {
	      //XtVaSetValues ( ctrl->get_control(), XmNbackground,  globals.evm_color_select, NULL );
	      ctrl->set_shade ( -1, 11);
	    }
	  else // restore to background color
	    {
	      // XtVaSetValues ( ctrl->get_control(), XmNbackground, &globals.evm_color_bg, NULL );
	      ctrl->set_shade ( -1, 12);
	    }
	}
    }

}

void control_list::remove_control( int nn )
{
  dealloc_node (nn); // get the picture and remove it
  remove_index (nn); // take care of the hole
  calculate_internals(); // update stats 
  last_add--;
}

control* control_list::get_control ( int nn )
{ 
  if ( nn >= 0 && nn<void_ptr_length )
    {
      return ((control *)void_ptr[nn] );
    }
  return ( (control *)NULL );
}

const control* control_list::get_control ( int nn ) const
{ 
  if ( nn >= 0 && nn<void_ptr_length )
    {
      return ((control *)void_ptr[nn] );
    }
  return ( (control *)NULL );
}

control* control_list::find_control ( int local_id )
{
  int nn = 0;
  control* cx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      cx = get_control(nn);
      if ( cx )
	if ( cx->get_id() == local_id )
	  return cx;
    }    
  return NULL;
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

int control_list::append_control()
{ 
  set_index ( last_add, (void*)alloc_node() );
  //set_index ( get_last()+1, (void*)alloc_node() );
  calculate_internals();
  last_add++;
  return last_add;
}

int control_list::add_control( control *cx )
{ 
  set_index ( last_add, (void*)cx  );
  //set_index ( get_last()+1, (void*)cx  );
  calculate_internals();
  last_add++;
  return last_add;
}

void control_list::move_rows ( int fromRow, int toRow, int targetRow) // 8-25-06 VG
{
  int from = fromRow;
  int to = toRow;
  int target = targetRow;
  int nn = 0, numrows = 0; 
 
  if ( from < to ) numrows = to - from;
  else numrows = from - to;

  numrows++;

  if ( from == to ) // simp case
    {
      if ( from != target) // dont insert on self genius.
	move_index ( from, target );
    }
  else // mult-row move
    {
      if ( target >= from && target < to ) // bozo - RIGHT IN THE MIDDLE!
	{
	  ; // do nothing, your user is confused.
	}
      else
	{
	  pointer_base *rows = sub_array ( from, to+1 ); // returns a copy of rows

	  if (rows)
	    merge_array ( rows, 0, numrows, target ); 	  

	  if ( target > from ) // moved info down
	    {
	      for ( nn=0; nn<numrows; nn++ )
		{
		  remove_index ( from ); // chop! this removes the index & data and compresses
		}
	    }
	  else // move it up, calc new position of old data
	    {
	      for ( nn=0; nn<numrows; nn++ )
		{
		  remove_index ( from+numrows ); // chop!
		}
	    }
	  delete rows;
	  rows = NULL;
	}
    }
}

// interactive editor support
// what control is close to this point on the screen
int control_list::close_to ( int xx, int yy, int *dx )
{
  int nn=0;  
  control *ex = NULL;
  int cld = 10000; // closest distance 
  int i1=0;
  static int cln = -1; // closest elem index
  *dx = 10000;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      ex = get_control(nn);
      if ( ex )
	{
	  i1= distance ( xx,yy, ex->get_x1(), ex->get_y1() ); // tl corner 
	  if ( i1 < cld ) 
	    {
	      cld = i1;
	      cln = nn;
	    }
	  i1= distance ( xx,yy, ex->get_x1(), ex->get_y1()+ex->get_y2() ); // tl corner
	  if ( i1 < cld ) 
	    {
	      cld = i1;
	      cln = nn;
	    }
	  i1= distance ( xx,yy, ex->get_x1()+ex->get_x2(), ex->get_y1() ); //bl corner
	  if ( i1 < cld ) 
	    {
	      cld = i1;
	      cln = nn;
	    }
	  i1= distance ( xx,yy, ex->get_x1()+ex->get_x2(), ex->get_y1()+ex->get_y2() ); // br corner 
	  if ( i1 < cld ) 
	    {
	      cld = i1;
	      cln = nn;
	    }
	}
    }
  *dx = cld;
  return cln;
}

static int ctrlname_sort (const void *n1, const void *n2, void* sort)
{
  int* iSort_reverse = (int*)sort;

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->get_name();  
  if ( gb2 )
    s2 = gb2->get_name();  
  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

static int ctrltype_sort (const void *n1, const void *n2, void* sort)
{
  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->type_to_str (gb1->get_type());  
  if ( gb2 )
    s2 = gb2->type_to_str (gb2->get_type());  
  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

static int ctrlname_x (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_x1();
  if ( gb2 )
    i2 = gb2->get_x1();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int ctrlname_y (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_y1();
  if ( gb2 )
    i2 = gb2->get_y1();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int ctrlname_x2 (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_x2();
  if ( gb2 )
    i2 = gb2->get_x2();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int ctrlname_y2 (const void *n1, const void *n2, void* sort)
{
  int* compare_params[2];
  int* iSort_reverse = &((int*)sort)[0];
  int* iSorting_mode = &((int*)sort)[1];

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  
  int i1 = 0, i2 = 0;
  if ( gb1 )
    i1 = gb1->get_y2();
  if ( gb2 )
    i2 = gb2->get_y2();
  
  if ( (*iSorting_mode) == SORT_NATIVE )  // INTEGER ) // do numeric sort
    { 
      return( (*iSort_reverse)==0 ? i1 - i2 : i2 - i1 );
    }
  
  // do alpa-numeric sorts et al LTXun06108, 10-7-99 VG
  
  char s1[32]; sprintf ( s1, "%d", i1 );  // make string form
  char s2[32]; sprintf ( s2, "%d", i2 );  // make string form
  
  if ( (*iSorting_mode) == SORT_STRING ) // NO we dont have strings, tyvm.
    {
      return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }
  
  if ( (*iSorting_mode) == SORT_TOMMIE )
    {
      
      /* These lines need added in place of the returns */
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return(-1); /* don't crash if no length */
      if ( Len_s2==0 ) return(1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
	  strcpy(Ls1,s1);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
	  strcpy(Ls2,s2);
        }
      else
        {
	  fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
      /* The malloc errors above should be handled better  */
      
      /* change the strings, add enough 0s to make the number MAXDIG long*/
      AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);
      
      int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
      /* do standard strcmp on local strings */
      if ( Ls1 )
        {
	  free(Ls1); Ls1 = NULL;
        } /* Free these babies */
      if ( Ls2 )
        {
	  free(Ls2); Ls2 = NULL;
        }
      return(return_int); /* return standard strcmp on local strings */
    }
  return((int)0);
}

static int ctrlenum_sort (const void *n1, const void *n2, void* sort)
{
  int* iSort_reverse = (int*)sort;

  if ( n1 == NULL && n2 == NULL ) return 0;
  if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  control *gb1 = *(control **)n1;
  control *gb2 = *(control **)n2;
  if ( gb1 == NULL && gb2 == NULL ) return 0;
  if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties 
  if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
  const char *s1 = NULL;
  const char *s2 = NULL;
  if ( gb1 )
    s1 = gb1->get_simstr();
  if ( gb2 )
    s2 = gb2->get_simstr();

  if ( s1 == NULL && s2 == NULL ) return 0;
  if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
  if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
  if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
  if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
  if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
  return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}


void control_list::sortit( sort_column sort_type)  // 126497
{
  int iSort_reverse = sort_reverse;
  int compare_params[2];
  compare_params[0] = sort_reverse;
  compare_params[1] = sorting_mode;

  if (sort_type == controls_name ) do_sort(ctrlname_sort, &iSort_reverse);      // string name of control
  else if (sort_type == controls_type ) do_sort(ctrltype_sort, &iSort_reverse); // string
  else if (sort_type == controls_x ) do_sort(ctrlname_x, &compare_params);       // int
  else if (sort_type == controls_y ) do_sort(ctrlname_y, &compare_params);       // int
  else if (sort_type == controls_width ) do_sort(ctrlname_x2, &compare_params);  // int
  else if (sort_type == controls_height ) do_sort(ctrlname_y2, &compare_params); // int
  else if (sort_type == controls_simenum ) do_sort(ctrlenum_sort, &iSort_reverse); // string
  else
    {
      XBell( DisplayP, 100 ); // cant sort this column
    }
}


/* the function that implements the LED display in the DrawnButton. */
void evm_draw_led ( Widget myled )
{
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
  int nn = 0, userData = 0;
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
  XtVaSetValues( myled, XmNuserData, value, NULL ); 
  evm_draw_led (myled); 
}

/* handle expose events to the led widget */
void evm_led_expose ( Widget myled, XtPointer, XtPointer )
{
  evm_draw_led (myled); 
}

void evm_draw_custom ( Widget widget, control *controlx)
{
  if ( widget && controlx )
    {
      int state = controlx->get_custom_state();
      picture_list *pixs = controlx->get_custom_pictures(); // custom content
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

//  #####   #        ####    ####   #    #          #####    ####    ####   #    #
//  #    #  #       #    #  #    #  #   #           #    #  #    #  #    #  #    #
//  #####   #       #    #  #       ####            #    #  #    #  #       #    #
//  #    #  #       #    #  #       #  #            #    #  #    #  #       #    #
//  #    #  #       #    #  #    #  #   #           #    #  #    #  #    #  #    #
//  #####   ######   ####    ####   #    # #######  #####    ####    ####    ####

block_document::block_document ( Widget savnac ) :
  controls (NULL),
  pictures(NULL),
  data (NULL),
  fonts (NULL),
  canvas (savnac)
{
  controls = new control_list;
  pictures = new picture_list;
  fonts = new x11font_list; 
  data = new char_list( DIA_REVISION+1,LOCAL_STORE );

  if (savnac) // attach font pointer to user data
    {         // so that they dont all alloc the same font and lag.
      XtVaSetValues( savnac, XmNuserData, (XtPointer)fonts, NULL );
    }
}

block_document::block_document ( const block_document &other ) :
  controls (NULL),
  pictures(NULL),
  data (NULL),
  fonts (NULL),
  canvas (NULL) 
{
  controls = new control_list ( *other.controls );
  pictures = new picture_list ( *other.pictures );
  fonts = new x11font_list; 
  data = new char_list( DIA_REVISION+1,LOCAL_STORE );
  //  set_data ( other.get_data() );
  canvas = other.canvas;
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
  if (controls) delete controls;  controls = NULL; 
  if (pictures) delete pictures; pictures = NULL;
  if (data) delete data; data = NULL;
  if (fonts) delete fonts; fonts = NULL;
}

control_list *block_document::get_controls()
{ 
  return controls;
}

picture_list *block_document::get_pictures() 
{ 
  return pictures;
}

const control* block_document::copy_control ( int nn ) const
{
  if (controls)
    return controls->get_control (nn);
  return NULL; 
}

const dc_picture* block_document::copy_picture ( int nn ) const
{
  if (pictures )
    return  pictures->get_picture (nn);
  return NULL; 
}

void block_document::paste_control ( const control &other ) 
{
  if (controls)
    {
      control *newcontrol = new control (other);
      controls->add_control( newcontrol );
      newcontrol->manifest_control ( get_canvas(), (XtPointer)this, block_document::widget_callback );
    }
}

void block_document::paste_picture ( const dc_picture &other ) 
{
  if (pictures )
    {
      dc_picture *newpic = new dc_picture ( other );
      pictures->add_picture(newpic);
    }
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
  if (canvas ) // attach font pointer to user data
    {         // so that they dont all alloc the same font and lag.
      XtVaSetValues( canvas, XmNuserData, (XtPointer)fonts, NULL );
    }
}

void block_document::set_show_controls ( int doit ) 
{
  control_list *clx = get_controls();
  if (clx)
    clx->manage_all ( doit );
}

void block_document::set_show_components ( int doit ) 
{
  picture_list *pl = get_pictures();
  if ( pl )
    {
      dc_picture *p0 = NULL;
      int nn=0, nmax = pl->get_last()+1;
      for ( nn= 1; nn<nmax; nn++)
	{
	  p0 = pl->get_picture (nn); 
	  if ( p0 )
	    p0->set_draw_enable (doit); 
	}
    }
}

void block_document::set_show_graphics ( int doit ) 
{
  picture_list *pl = get_pictures();
  if ( pl )
    {
      dc_picture *p0 = pl->get_picture (0); // the main cache of drawings for a diagram
      if ( p0 )
	{
	  p0->set_draw_enable (doit);
	}
    }  
}  

void block_document::clear_selects()  // 126497 clears select on internal lists
{
  control_list *clx = get_controls();
  if (clx) clx->clear_selects();
  picture_list *pl = get_pictures();
  if ( pl ) pl->clear_selects();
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
  block_document *blockdoc = (block_document *) data;
  char value_string[1024];
  char buff[1024];
  if (blockdoc)
    {
      int row = 0;
      control_list *clx = blockdoc->get_controls();
      if (clx )
	{
	  control *mycontrol = clx->find_control ( widget ); // what row 
	  if (mycontrol)	
	    { 

 // intercept selection here for gr support

	      ////   row = props->GetPropertyIndex ( mycontrol->get_name() );

	      if ( mycontrol->get_type() == ct_label ) // read only, but still needs updating
		{
		  XmString labelString;
		  XtVaGetValues( widget, XmNlabelString, &labelString, NULL);
		  char *string = NULL;
		  if ( XmStringGetLtoR(labelString, XmFONTLIST_DEFAULT_TAG, &string) )
		    {
		      mycontrol->set_value ( string ); // update known state
		      ////    sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)string, False, NULL );
		    }
		} 
	      else if ( mycontrol->get_type() == ct_led ) //  led
		{
 		  sprintf ( value_string, "Led %s", mycontrol->get_custom_state() ? "On" : "Off" );
  		  evm_draw_led ( widget );
		  show_interactive_data ( buff );
		} 
	      else if ( mycontrol->get_type() == ct_custom ) // increment to next state
		{
		  mycontrol->inc_custom_state();
 		  sprintf ( value_string, "%d", mycontrol->get_custom_state() );
		  //// sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)value_string, False, NULL );
 		  sprintf ( buff, "Custom control state %d", mycontrol->get_custom_state() );
		  show_interactive_data ( buff );

		  //update control visuals in editor 08/09/06 VG
		  evm_draw_custom ( widget, mycontrol );

		  // update control spreadsheet 9/11/09 VG
		  if (globals.cedit) 
		    globals.cedit->RedrawAll();
  
		} 
	      else if ( mycontrol->get_type() == ct_pushbutton ) // only supports activate 
		{		  

/// How do we tell if its an operation or link? -- by name, do a search
/// to see which (if any) it matches. if it matches an operation, do the call to invoke
/// it. If it matches a link, then it may cause the block diagram to change,
/// or possibly a new gdt to be loaded into the tool
		  
		  //////  if ( instr->do_pushbutton( mycontrol->get_name() ) == 1 )
 		  sprintf ( buff, "Pressed %s", mycontrol->get_name() );
		  show_interactive_data ( buff );
		    return; // get out FAST - we whack EVERYTH1NG!
		}
	      else if ( mycontrol->get_type() == ct_checkbutton ) // change state
		{
		  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
		  if ( acs->set )
		    sprintf ( value_string, "%s", "on" );
		  else
		    sprintf ( value_string, "%s", "off" );
		  mycontrol->set_value ( value_string ); // update known state
		  // set value in the spreadsheet, required so undo will function, since its implemented there.
		  ////	  sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)value_string, False, NULL );
 		  sprintf ( buff, "%s = %s", mycontrol->get_name(), value_string );
		  show_interactive_data ( buff );
		}
	      else if ( mycontrol->get_type() == ct_choice )
		{
		  XmComboBoxCallbackStruct *chc = (XmComboBoxCallbackStruct *)call;
		  char *citem = NULL;
		  if ( XmStringGetLtoR ( chc->item_or_text, XmSTRING_DEFAULT_CHARSET, &citem ) )
		    {
		      sprintf ( value_string, "%s", citem );
		      mycontrol->set_value ( value_string ); // update known state
		      ////   sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)value_string, False, NULL );
		    }
		  if (citem) XtFree(citem);

 		  sprintf ( buff, "%s = %s", mycontrol->get_name(), value_string );
		  show_interactive_data ( buff );
		}
	      else if ( mycontrol->get_type() == ct_combo )
		{
		  XmComboBoxCallbackStruct *cbc = (XmComboBoxCallbackStruct *)call;
		  char *ditem = NULL;
		  if ( XmStringGetLtoR ( cbc->item_or_text, XmSTRING_DEFAULT_CHARSET, &ditem ) )
		    {
		      sprintf ( value_string, "%s", ditem );
		      mycontrol->set_value ( value_string ); // update known state
		      ////  sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)value_string, False, NULL );
		    }
		  if (ditem) XtFree(ditem);

 		  sprintf ( buff, "%s = %s", mycontrol->get_name(), value_string );
		  show_interactive_data ( buff );
		}
	      else if ( mycontrol->get_type() == ct_list )
		{
		  XmListCallbackStruct *lcb = (XmListCallbackStruct *)call;	  
		  char *item = NULL;
		  if ( XmStringGetLtoR ( lcb->item, XmSTRING_DEFAULT_CHARSET, &item ) )
		    {
		      sprintf ( value_string, "%s", item );
		      mycontrol->set_value ( value_string ); // update known state
		      ////   sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)value_string, False, NULL );
		    }
		  if (item) XtFree(item);

 		  sprintf ( buff, "%s = %s", mycontrol->get_name(), value_string );
		  show_interactive_data ( buff );
		}
	      else if ( mycontrol->get_type() == ct_spinbox || mycontrol->get_type() == ct_spintext )
		{
		  XmSpinBoxCallbackStruct *sbcb = (XmSpinBoxCallbackStruct*)call;
		  char *string = NULL;
		  if ( XmStringGetLtoR ( sbcb->value, XmSTRING_DEFAULT_CHARSET, &string ) )
		    {
		      sprintf ( value_string, "%s", string );
		      mycontrol->set_value ( value_string ); // update known state
		      ////  sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)value_string, False, NULL );
		      sprintf ( buff, "%s = %s", mycontrol->get_name(), value_string );
		      show_interactive_data ( buff );
		    }
		  if (string) XtFree ( string );
		}
	      else if ( mycontrol->get_type() == ct_text ) // XmTextField
		{
		  XmAnyCallbackStruct *tcb = ( XmAnyCallbackStruct*)call; 
		  char *text = XmTextFieldGetString(widget);
		  mycontrol->set_value ( text ); // update known state
 		  sprintf ( buff, "%s = %s", mycontrol->get_name(), text );
		  show_interactive_data ( buff );
		  ////  sheet->StoreCellText( row+HEADER_ROW, 1, (const char *)text, False, NULL );
		  if (text) XtFree (text);
 		}
	    }
 	}
      blockdoc->refresh_controls();
    }
}

// assume conditions in the GDTPropertySet have 
// changed, go figure out what it is.
void block_document::refresh_controls( int check_for_change ) 
{
#ifdef NOPROPS
  if (  controls )
    {
  	  control *conx = NULL;
	  int nn=0, nump = model->NumProperties();
	  for ( nn=0; nn<nump; nn++)
	    {
	      GDTPropertyRef *cxp = model->GetProperty (nn);
	      if ( cxp )
		{
		  //fprintf ( stderr, "CXProperty[%d] %s ", nn, cxp->GetName() );
		  conx = controls->find_control ( cxp->GetName() ); 
		  if (conx)
		    {
		      AddToolTip ( conx->get_control(), // freshen up tooltip 
				   ( cxp->GetToolTip()?cxp->GetToolTip(): cxp->GetName()) ); 

		      char string[1024];
		      int oldfshade = EVM_FGSHADE_DEFAULT, oldbshade = EVM_BGSHADE_DEFAULT;
		      int fshade = EVM_FGSHADE_DEFAULT, bshade = EVM_BGSHADE_DEFAULT;
		      oldfshade = conx->get_shade(0);
		      oldbshade = conx->get_shade(1);
		      if ( !cxp->getEditable() ) // is it read only?
			bshade = EVM_BGSHADE_READONLY;
 		      else
			{
			  if ( cxp->getApplied() ) // are we applied to HW?
			    bshade = EVM_BGSHADE_APPLY;
// not handling these yet		      
//			  if ( !cxp->getUniform() ) // are all sites the same
//			    fshade = EVM_FGSHADE_UNIFORM;
//			  else if ( !cxp->IsStoredInState () ) // different than stored state?
//			    fshade = EVM_FGSHADE_STORED;
			  
			  if ( !cxp->getValid() ) // bad edit value 
			    bshade = EVM_BGSHADE_ERROR;
// not handling these yet		      
//			  else if ( !cxp->IsSetable() ) // only returns values
//			    bshade = EVM_BGSHADE_READONLY;
			}

		      if ( check_for_change )
			{
			  if ( oldfshade != fshade || oldbshade != bshade )
			     conx->set_shade ( fshade, bshade );
			}
			else conx->set_shade ( fshade, bshade );

		      int sentinel = model->getSentinel(); // sentinal is the one pinid   
		      // that is selected to receive the data from  the block diagram.
		      GDT_PROPERTY_TYPE rtype = cxp->GetType();
		      switch (rtype)
			{
			case GDT_PROPERTY_TYPE_DOUBLE : 
			case GDT_PROPERTY_TYPE_INT :  
			  sprintf ( string, "%s", cxp->get_any_string(sentinel)?cxp->get_any_string(sentinel):"");
			  if ( check_for_change )
			    {
			      if ( strcmp ( string, conx->get_value()?conx->get_value():"" ) != 0 )
				conx->set_value ( string, 1 );
			    }
			  else conx->set_value ( string, 1 );
			  break;
			case GDT_PROPERTY_TYPE_BOOLEAN :
			  if( cxp->get_any_string(sentinel) )
			    {
			      if ( strcasecmp(cxp->get_any_string(sentinel),"0" ) == 0 )
				sprintf ( string, "%s", "off" );
			      else if ( strcasecmp(cxp->get_any_string(sentinel),"false" ) == 0 )
				sprintf ( string, "%s", "off" );
			      else if ( strcasecmp(cxp->get_any_string(sentinel),"off" ) == 0 )
				sprintf ( string, "%s", "off" );
			      else if ( strcasecmp(cxp->get_any_string(sentinel),"true" ) == 0 )
				sprintf ( string, "%s", "on" );
			      else if ( strcasecmp(cxp->get_any_string(sentinel),"on" ) == 0 )
				sprintf ( string, "%s", "on" );
			      else if ( strcasecmp(cxp->get_any_string(sentinel),"1" ) == 0 )
				sprintf ( string, "%s", "on" );
			    }
			  else sprintf ( string, "%s", "on" );
			  if ( check_for_change )
			    {
			      if ( strcmp ( string, conx->get_value()?conx->get_value():"" ) != 0 )
				conx->set_value ( string, 1 );
			    }
			  else conx->set_value ( string, 1 );
			  break;
			case GDT_PROPERTY_TYPE_ENUM :
			  {
			    int which = cxp->getEnumIndex ();
			    if( which > -1 )
			      {
// 				conx->set_strings ( instrument->num_combolist(which),
// 						    instrument->get_combolist(which) );
			      }
			    conx->set_value ( cxp->get_any_string(sentinel), 1 );
			  }
			break;
			case GDT_PROPERTY_TYPE_STRING : 
			  conx->set_value ( cxp->get_any_string(sentinel), 1 );
			  break;
			}
		    }
		}
 
	}
    }
#endif

}

void block_document::Zap()   // clear out all data and sit there.
{
  if (controls) controls->Zap();
  if (pictures)
    {
      pictures->Zap();
      if ( canvas )
	XClearWindow ( XtDisplay(canvas), XtWindow(canvas) );
    }
  if ( data ) 
    {
      delete data;
      data = new char_list( DIA_REVISION+1,LOCAL_STORE );
    }
}



//   ####    ####   #    #  #####    ####   #####     ##     #####    ##
//  #    #  #    #  ##  ##  #    #  #    #  #    #   #  #      #     #  #
//  #       #    #  # ## #  #####   #    #  #    #  #    #     #    #    #
//  #       #    #  #    #  #    #  #    #  #    #  ######     #    ######
//  #    #  #    #  #    #  #    #  #    #  #    #  #    #     #    #    #
//   ####    ####   #    #  #####    ####   #####   #    #     #    #    #

combodata::combodata() : combolist(NULL), numlist(0)
{
}

combodata::~combodata()
{
  if (combolist)
    {
      int nn = 0;
      for ( nn=0; nn<numlist; nn++)
	{
	  delete [] combolist[nn];
	  combolist[nn] = NULL;
	}
      delete [] combolist;
      combolist = NULL;
      numlist = 0;
    }
}

void combodata::create_list ( int num )
{
  int nn = 0;

  if ( combolist != NULL )
    {
      for ( nn=0; nn<numlist; nn++)
 	{
 	  if (combolist[nn])
 	    delete [] combolist[nn];
 	}
      delete [] combolist;
      combolist = NULL;
    }  

  numlist = num;
  
   if ( numlist > 0 )
    {
       combolist = new char *[numlist];
      for ( nn=0; nn<numlist; nn++)
	combolist[nn] = NULL;
    }
}

void combodata::set_entry ( int num, const char *str )
{
  if ( num >= 0 && num < numlist && str && combolist )
    {
      int len = strlen (str );
      if ( combolist[num] )  // compare or blast?
	{
	  delete [] combolist[num];
	  combolist[num] = NULL;
	}
      combolist[num] = new char [len+1];
      strcpy ( combolist[num], str ); 
    }
}

const char *combodata::get_entry ( int num ) 
{
  if ( num >= 0 && num < numlist && combolist )
    return combolist[num];
  return NULL;
}

const char **combodata::get_list()
{
  return (const char **)combolist;
}

int combodata::entry_to_index ( const char *str)
{
  static int nn = 0;
  if (combolist && str )
    {
      for ( nn=0; nn<numlist; nn++)
	if ( strcmp ( combolist[nn], str ) == 0 )
	  return nn;
    }  
  return -1;
}

int combodata::get_length()
{
  return numlist;
}  

void combodata::Dump()
{
  fprintf ( stderr, "combodata 0x%X\n", this );
  int nn=0;
  if (combolist)
    for ( nn=0; nn<numlist; nn++ )
      fprintf ( stderr, "[%d of %d] = %s\n", nn, numlist, combolist[nn]?combolist[nn]:"NULL" );
  fprintf ( stderr, "\n", this );
}


//   ####    ####   #    #  #####    ####           #          #     ####    #####
//  #    #  #    #  ##  ##  #    #  #    #          #          #    #          #
//  #       #    #  # ## #  #####   #    #          #          #     ####      #
//  #       #    #  #    #  #    #  #    #          #          #         #     #
//  #    #  #    #  #    #  #    #  #    #          #          #    #    #     #
//   ####    ####   #    #  #####    ####  #######  ######     #     ####      #
// expandable array of combodatas
combo_list::combo_list() : pointer_base ()
{
}

combo_list::~combo_list()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

combodata *combo_list::alloc_node ()
{
  return new combodata;
}

void combo_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      combodata* temp = (combodata*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

void combo_list::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
}

combodata* combo_list::get_combodata ( int nn )
{
  if ( nn >= 0 && nn < void_ptr_length )
    {
      return ((combodata *)void_ptr[nn] );
    }
  return ( (combodata *)NULL );
}

int combo_list::set_combodata (int nn, combodata *live_object )
{
  if ( get_index ( nn ) != NULL )
    {
      combodata* temp = get_combodata ( nn );
      delete temp;
      temp=NULL;
    }
  set_index( nn, live_object); // note set_index() appaers to NOT function - find out why
  //insert_index (nn, live_object );
  return 0;
}

void combo_list::create_list ( int nn, int mm ) // convience routines
{
  combodata *cl = get_combodata ( nn );
  if ( cl == NULL )
    {
      cl = alloc_node();
      set_index( nn, cl);  //  insert_index( nn, cl); 
    }
  cl->create_list ( mm );
}

int combo_list::get_length (int nn)
{
  combodata *cl = get_combodata ( nn );
  if ( cl)
    return cl->get_length();
  return 0;
}

void combo_list::set_entry ( int nn, int mm, const char *str )
{
  combodata *cl = get_combodata ( nn );
  if (cl)
    cl->set_entry( mm, str );
}

const char* combo_list::get_entry ( int nn, int mm )
{
  combodata *cl = get_combodata ( nn );
  if ( cl)
    return cl->get_entry( mm ); 
  return NULL;
}

const char **combo_list::get_list (int nn) 
{
  combodata *cl = get_combodata ( nn ) ;
  if ( cl)
    return cl->get_list();
  return NULL;
}

int combo_list::entry_to_index ( int nn, const char *str)
{
  combodata *cl =  get_combodata ( nn ) ;
  if ( cl)
    return cl->entry_to_index ( str );
  return -1;
}

  
//                                          #####
//   ####   ######  #####      #     ##### #     #  #    #  ######  ######   #####
//  #    #  #       #    #     #       #   #        #    #  #       #          #
//  #       #####   #    #     #       #    #####   ######  #####   #####      #
//  #  ###  #       #    #     #       #         #  #    #  #       #          #
//  #    #  #       #    #     #       #   #     #  #    #  #       #          #
//   ####   ######  #####      #       #    #####   #    #  ######  ######     #

#define MAGIC_ROW 1


const char *gsheet_headings[] = 
{
  "Element Type*",
  "Invisible",
  "Color",
  "Line Style",
  "Line Width",
  "Fill Polygon",
  "Font Family",
  "Font Points",
  "String*",
  "X*",
  "Y*",
  "X2*",
  "Y2*",
  "Tag*"
};

int gsheet_widths[] = 
{
  80,  // Element Type
  40,  // Invisible
  90,  // Color
  80,  // Line Style
  30,  // Line Width
  30,  // Polygon Fill
  80,  // Font Family
  40,  // Font Points
  100, // String
  60,  //  X
  60,  // Y 
  60,  // X2
  60,  // Y2
  100  // Tag
};
 
// Warning!
// because of the games we had to play with the column headers, be 
// warned that the row indexes are off by 1 relative to the boject indexes.
geditSheet::geditSheet()
  : SpreadsheetInterface() 
{
  SetDimensions ( 2, sizeof (gsheet_headings) / sizeof(char*) );
  SetColHeading(SH_HEADING_STRING_LIST); // we will use generated strings for the header
  SetColHeadings((const char **)gsheet_headings);
  SetColMinWidths( gsheet_widths, True, 0, sizeof(gsheet_widths)/sizeof(int), True, True);

  SetRowHeading( SH_NUMBERED );
  SetUndoList(&sheetUndoList); 
  
  SetScrollRow(0); // lock 1st row and col
  SetScrollCol(1);
  EnableRowDragging(0); // 8-25-06 VG
  DisableResizeDragging( True, False ); // no row resize function
  
  //   sheetUndoList.RegisterUndoMenuItem(undoButton);
  //   sheetUndoList.RegisterRedoMenuItem(redoButton);
  resync_size();
}

geditSheet::~geditSheet()
{
}

void geditSheet::SelectionChange()
{
  int ns = HasSelection();
  int fr=0, tr=0, fc=0, tc=0;
  int nn = 0, nmax = 0, elemn = 0;
  dc_picture *p0 = NULL;
  picture_list *pl = NULL;
  block_document *bdoc = globals.blocdoc; 
  if ( bdoc )
    {
      pl = bdoc->get_pictures();
      if ( pl )
	{
	  p0 = pl->get_picture (0); // the main cache of drawings for a diagram
	}
    }
  
  if ( ns == SH_COL_SELECTION ) // columns are being selected -- for sorting only
    {
      p0->clear_selects();
      globals.sellist.remove_all_pointers(); // clear the SelList
      update_graphics();
    }
  else if ( ns == SH_ROW_SELECTION ) // rows are being selected
    {
      if ( SelectedCells( fr, fc, tr, tc) ) // get range [fr..tr]
	{
	  //  fprintf ( stderr, "geditSheet::SelectionChange() %d,%d..%d,%d\n", fr, fc, tr, tc );
	  // unselect graphic elems in list
 	  if (p0) p0->clear_selects();
	  globals.sellist.remove_all_pointers(); // clear the SelList
	  

	  // get the new Sel range
	  nmax = (tr - fr) + 1;  // is this right?
	  for ( nn=0; nn<nmax; nn++)
	    {
	      globals.sellist.add_pointer_address( new SelEntry ( SEL_GEDIT, (nn+fr) ) );
	    }
	  
	  // select graphic elems in list
	  if (p0)
	    {
	      nmax = globals.sellist.get_last()+1;
	      for ( nn=0; nn<nmax; nn++ )
		{
		  if (globals.sellist[nn])
		    {
		      elemn = globals.sellist[nn]->GetHandle();
		      //  fprintf ( stderr, "geditSheet::SelectionChange() select elem[%d]\n", elemn );
		      dc_elem *elem = p0->get_elem ( elemn );
		      if (elem) elem->set_select();
		    }
		}
	    }
	  
	  // update the field
	  update_graphics();
	}
    }
  else // cell selection -- remove graphics hilights
    {
      p0->clear_selects();
      globals.sellist.remove_all_pointers(); // clear the SelList
      update_graphics();
    }
  
}

void geditSheet::update_graphics()
{
  picture_list *pl = NULL;
  block_document *bdoc = globals.blocdoc; 
  if ( bdoc )
    {
      pl = bdoc->get_pictures();
    }
  if (bdoc && pl ) 
    {
      XClearWindow( XtDisplay(bdoc->get_canvas() ), XtWindow (bdoc->get_canvas() ) );
      pl->render( bdoc->get_canvas() );
    }
  
}


void geditSheet::clear_undo_list() 
{
  sheetUndoList.Clear(); // clear undo list
}

void geditSheet::resync_size()
{
  int obj_rows = 1;    
  
  block_document *model = globals.blocdoc;
  if ( model )
    { 
      picture_list *pix = model->get_pictures();
      if (pix)
	{
	  dc_picture* mypix = pix->get_picture ( 0 ); // pix 0 == main screen
	  if (mypix)
	    {
	      obj_rows = mypix->get_num() + MAGIC_ROW; 
	    }
	}
    }

  int ss_rows = NRows(); // get the number of rows 
  // currently in the spreadsheet
  
  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the 
  // new item entry row.
  int total_rows = obj_rows + 1; 
  
  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so             
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so             
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from
    // the beginning
  }
}

void geditSheet::set_instrument () 
{
  block_document *model = globals.blocdoc;
  if ( model )
    { 
      picture_list *pix = model->get_pictures();
      if (pix)
	{
	  dc_picture* mypix = pix->get_picture ( 0 ); // pix 0 == main screen
	  if (mypix)
	    {
	      resync_size();
 	      clear_undo_list();
	    }
	}
    } 
}

Boolean geditSheet::StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent*)
{
  if ( row > -1 )
    { // we are interested only in the block_document's picture_list[0] 
      block_document *bdoc = globals.blocdoc; 
      if ( bdoc )
	{
	  picture_list *pl = bdoc->get_pictures();
	  if ( pl )
	    {
	      dc_picture *p0 = pl->get_picture (0); // the main cache of drawings for a diagram
	      if ( p0 )
		{
		  if ( col == 0 && p0 && row >= p0->get_num() + HEADER_ROW ) // magic entry cell
		    {
		      append_graphic (str);
		    }
		  else
		    {
		      dc_elem *elem = p0->get_elem ( row  );
		      if (elem)
			{ 
			  elem->from_string ( col, str );
			}
		    }
		  XClearWindow( XtDisplay(bdoc->get_canvas() ), XtWindow (bdoc->get_canvas() ) );
		  pl->render( bdoc->get_canvas() );
		}
	    }
	}
    }
  return True;
}

char *geditSheet::FetchCellText(int row, int col, Boolean, Boolean )
{
  if (row > -1)
    { // we are interested only in the block_document's picture_list[0] 
      block_document *bdoc = globals.blocdoc;
      if ( bdoc )
	{
	  picture_list *pl = bdoc->get_pictures();
	  if ( pl )
	    {
	      dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
	      if ( p0 )
		{
		  dc_elem *elem = p0->get_elem ( row );
		  if (elem)
		    {
		      return SHStrDup( elem->to_string (col) );
		    }
		}
	    }
	}
    }
  return SHStrDup( "" );
}

void geditSheet::FetchCellStyle(int row, int col, SHStyleData *style  )
{  
  if ( row < 0 || col < 0 )  // core avoidance
    return;
  else 
    {
      if ( col == ELM_TYPE ) // type combo or creation only?
	{
	}
      else if ( col == ELM_COLOR ) // color combos
	{
	  style->changeBaseStyle(SH_STY_COMBO_BOX);
	  style->changeChoiceList(ucolor_values, sizeof(ucolor_values)/sizeof(const char*), False);
	}
      else if ( col == ELM_STYLE ) // style combo
	{
	  style->changeBaseStyle(SH_STY_COMBO_BOX);
	  style->changeChoiceList(gstyle_values, sizeof(gstyle_values)/sizeof(const char*), False);
	}
      else if ( col == ELM_FAMILY ) //font family combo
	{
	  style->changeBaseStyle(SH_STY_COMBO_BOX);
	  style->changeChoiceList(family_values, sizeof(family_values)/sizeof(const char*), False);
	}
      else // general entry
	{
	  style->baseStyle = SH_STY_PLAIN;
	}
    }
  
  // get by elem type and gray out the things that dont apply...
  block_document *bdoc = globals.blocdoc;
  if ( bdoc )
    {
      picture_list *pl = bdoc->get_pictures();
      if ( pl )
	{
	  dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
	  if ( p0 )
	    {
	      dc_elem *elem = p0->get_elem ( row );
	      if (elem)
		{
		  switch ( elem->get_type() ) // each object has a different methodology
		    {
		    case dc_elem_point: break;
		    case dc_elem_dot:
		      if ( col == 3 || col ==4 || col == 5 || col ==6 || col ==7 
			   || col == 8 || col == 11 || col == 12 )
			{
			  style->changeBaseStyle(SH_STY_READ_ONLY);
			  style->changeBackground(globals.evm_color_ro);
			}
		      break;
		    case dc_elem_line:
		      if ( col == 5 || col ==6 || col ==7 || col == 8 )
			{
			  style->changeBaseStyle(SH_STY_READ_ONLY);
			  style->changeBackground(globals.evm_color_ro);
			}
		      break;
		    case dc_elem_circle:
		      if (  col == 6 || col ==7 || col == 8 )
			{
			  style->changeBaseStyle(SH_STY_READ_ONLY);
			  style->changeBackground(globals.evm_color_ro);
			}
		      break;
		    case dc_elem_rect:
		      if ( col == 6 || col ==7 || col == 8 )
			{
			  style->changeBaseStyle(SH_STY_READ_ONLY);
			  style->changeBackground(globals.evm_color_ro);
			}
		      break;
		    case dc_elem_text: 
		      if ( col == 3 || col ==4 || col ==5 || col == 11 || col == 12 )
			{
			  style->changeBaseStyle(SH_STY_READ_ONLY);
			  style->changeBackground(globals.evm_color_ro);
			}
		      break;
		    }
		}
	    }
	}
    }
}

void geditSheet::move_selected_rows ( int xdir, int ydir )
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, cval = 0;
  char buff[20];
  char *dimn = NULL;

  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  for ( nn=fromRow; nn<toRow+1; nn++ )
	    {
	      if ( xdir != 0 ) // change this dimension
		{
		  dimn = GetCellText ( nn, ELM_X1 );
		  if (dimn)
		    {
		      cval = atoi(dimn);
		      cval+= xdir;
		      sprintf ( buff, "%d", cval );
		      StoreCellText( nn, ELM_X1, (const char *)buff, False, NULL );  // send it back to the sheet
		      //  RedrawCell ( nn,  ELM_X1 ); 
		      free (dimn); // free dimx ?
		    }
		  dimn = GetCellText ( nn, ELM_TYPE ); 
		  if (dimn)
		    {
		      if ( strcmp (dimn, "Line" ) == 0 ) 
			{
			  free (dimn); 
			  dimn = GetCellText ( nn, ELM_X2 );
			  if (dimn)
			    {
			      cval = atoi(dimn);
			      cval+= xdir;
			      sprintf ( buff, "%d", cval );
			      StoreCellText( nn, ELM_X2, (const char *)buff, False, NULL ); 
			      // RedrawCell ( nn,  ELM_X2 ); 
			      free (dimn); // free dimx ?
			    }
			}
		      else
			free (dimn); 
		    }
		}
	      else if ( ydir != 0 ) // change this dimension
		{
		  dimn = GetCellText ( nn, ELM_Y1 );
		  if (dimn)
		    {
		      cval = atoi(dimn);
		      cval+= ydir;
		      sprintf ( buff, "%d", cval );
		      StoreCellText( nn, ELM_Y1, (const char *)buff, False, NULL ); 
		      //   RedrawCell ( nn, ELM_Y1 ); 
		      free (dimn); // free dimx ?
		    }
		  dimn = GetCellText ( nn, ELM_TYPE ); 
		  if (dimn)
		    {
		      if ( strcmp (dimn, "Line" ) == 0 ) 
			{
			  free (dimn); 
			  dimn = GetCellText ( nn, ELM_Y2 );
			  if (dimn)
			    {
			      cval = atoi(dimn);
			      cval+= ydir;
			      sprintf ( buff, "%d", cval );
			      StoreCellText( nn, ELM_Y2, (const char *)buff, False, NULL ); 
			      //   RedrawCell ( nn, ELM_Y2 ); 
			      free (dimn); // free dimx ?
			    }
			}
		      else
			free (dimn); 
		    }
		}
	    }
	}
      RedrawAll(); // dont update cells one at at time! pleezzzzzz
    }
}

void geditSheet::align_selected_rows ( int top_or_left )
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, cval = 0;
  char buff[20];
  char *dimn = NULL;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  for ( nn=fromRow; nn<toRow+1; nn++ )
	    {
	      // take the fromRow's X (and/or Y) and put that value in the subsequent rows.
	      if ( top_or_left == 0 ) // top
		{
		  if ( nn== fromRow)
		    dimn = GetCellText ( nn, ELM_X1 );
		  else
		    {
		      StoreCellText( nn, ELM_X1, (const char *) dimn, False, NULL );  // send it back to the sheet
		    }
		}
	      else if ( top_or_left == 1 ) // left
		{
		  if ( nn == fromRow)
		    dimn = GetCellText ( nn, ELM_Y1 );
		  else
		    {
		      StoreCellText( nn, ELM_Y1, (const char *) dimn, False, NULL );  // send it back to the sheet
		    }
		}
	    }
	  if (dimn)
	    free (dimn); // free dimx ?
	}
    }
}

void geditSheet::delete_selected_rows ()
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, count = 0;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  count = toRow-fromRow;
	  Unselect(); // clear the selection to make it look better
 	  block_document *bdoc = globals.blocdoc;   
	  if ( bdoc )
	    {
	      picture_list *pl = bdoc->get_pictures();
	      if ( pl )
		{
		  dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
		  if ( p0 )
		    {
		      for ( nn=0; nn<count+1; nn++ )
			{  // remove same row n times, remember to subtract off header row...
			  p0->remove_elem ( fromRow  );
			}
		    }
		}
	    }
	  set_instrument ();
	  RedrawAll();
	}
    }
}


/// hey - this doesnt fire off for the column header...
//  is that because its non-editable?
void geditSheet::EntryCellChange( int row, int col )  // 126497 
{
  // fprintf ( stderr, "geditSheet::EntryCellChange( %d,%d )\n", row,   col );
  if ( row == 0 )
    {
      if ( col == ELM_TYPE || col == ELM_STRING || col == ELM_X1 
	   || col == ELM_Y1 || col == ELM_X2 || col == ELM_Y2 || col == ELM_TAG )
	{
	  sort_selected_col();
	}
      else
	{
	   globals.idashboard->SetMessage ( "Can not sort the selected column." ); 
	}
    }
}

void geditSheet::sort_selected_col()
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, count = 0;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_COL_SELECTION )
	{
	  count = fromCol;
	  Unselect(); // clear the selection to make it look better
 	  block_document *bdoc = globals.blocdoc;   
	  if ( bdoc )
	    {
	      picture_list *pl = bdoc->get_pictures();
	      if ( pl )
		{
		  dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
		  if ( p0 )
		    {
		      elem_list *el = p0->get_elems();
		      if (el && count == 0) el->sortit ( graphics_type );
		      else if (el && count == 8) el->sortit ( graphics_string );
		      else if (el && count == 9) el->sortit ( graphics_x); 
		      else if (el && count == 10) el->sortit ( graphics_y); 
		      else if (el && count == 11) el->sortit ( graphics_x2 );
		      else if (el && count == 12) el->sortit ( graphics_y2 );
		      else if (el && count == 13) el->sortit ( graphics_tag );
		      else globals.idashboard->SetMessage ( "Can not sort the selected column." ); 
 		    }
		}
	    }
	  set_instrument ();
	  RedrawAll();
	}
    }
}
 
void geditSheet::append_graphic ( const char *ename )
{
  // we are interested only in the block_document's picture_list[0] 
  block_document *bdoc =  globals.blocdoc; 
  if ( bdoc )
    {
      picture_list *pl = bdoc->get_pictures();
      if ( pl )
	{
	  dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
	  if ( p0 )
	    {
	      dc_elem *elem = NULL;
	      if ( strcasecmp ( ename, "Text" ) == 0 )
		{
		  elem = new dc_elem;
		  elem->make_text ( 10, 10, "Text" );
		}
	      else if ( strcasecmp ( ename, "Line" ) == 0 )
		{
		  elem = new dc_elem;
		  elem->make_line ( 10,10, 100, 10 );
		}
	      else if ( strcasecmp ( ename, "Circle" ) == 0 )
		{
		  elem = new dc_elem;
		  elem->make_circle ( 10, 10, 20, 20 );
		}
	      else if ( strcasecmp ( ename, "Box" ) == 0 )
		{
		  elem = new dc_elem;
		  elem->make_rect ( 10, 10, 20, 20 );
		}
	      else if ( strcasecmp ( ename, "Point" ) == 0 )
		{
		  elem = new dc_elem;
		  elem->make_point ( 10,10 );
		}
	      else return;
	      
	      if (elem)
		p0->append_elem(elem);
	      //fix ss
	      
 	      resync_size();

	      RedrawAll();
	    }
	}
    }
}

shDragResult geditSheet::ProcessRowDrag(int fromRow, int toRow, int targetRow) 
{
  block_document *bdoc = globals.blocdoc; 
  if ( bdoc )
    {
      picture_list *pl = bdoc->get_pictures();
      if ( pl )
	{
	  dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
	  if ( p0 )
	    {
	      elem_list *el = p0->get_elems();
	      if ( el  )
		{
		  el->move_rows ( fromRow, toRow, targetRow );
		}
	    }
	}
    }
  // if you return SH_DRAG_TYPICAL that means you want the sheet to 
  // move the text in rows, and things must be transmitted thru text.
  return SH_DRAG_CUSTOM_OK; //SH_DRAG_TYPICAL;
}

//                                          #####
//   ####   ######  #####      #     ##### #     #  #    #  ######  ######   #####
//  #    #  #       #    #     #       #   #        #    #  #       #          #
//  #       #####   #    #     #       #    #####   ######  #####   #####      #
//  #       #       #    #     #       #         #  #    #  #       #          #
//  #    #  #       #    #     #       #   #     #  #    #  #       #          #
//   ####   ######  #####      #       #    #####   #    #  ######  ######     #

const char *csheet_headings[] = 
{
  "Name*",
  "Type*",
  "Value",
  "X*",
  "Y*",
  "Width*",
  "Height*",
  "Custom State",
  "Tooltip",
  "Chars in Combobox",
  "Simulate Enums*"
};


ceditSheet::ceditSheet()
  : SpreadsheetInterface()
{
  SetDimensions ( 2, sizeof (csheet_headings) / sizeof(char*) );
  SetColHeading(SH_HEADING_STRING_LIST); // we will use generated strings for the header
  SetColHeadings((const char **)csheet_headings);
  SetRowHeading( SH_NUMBERED );
  SetUndoList(&sheetUndoList); 
  SetScrollRow(0); // lock 1st row  
  SetScrollCol(1); // and 3rd col
  EnableRowDragging(0); 
  DisableResizeDragging( True, False ); // no row resize function
  resync_size();
}

ceditSheet::~ceditSheet()
{
}

void ceditSheet::resync_size()
{
  int obj_rows = 1;    
  control_list *cl = NULL;
  block_document *model = globals.blocdoc;
  if ( model )
    { 
      cl = model->get_controls();
      if ( cl )
	{
	  obj_rows = cl->get_last() + MAGIC_ROW;
	}
    }
  
  int ss_rows = NRows(); // get the number of rows 
  // currently in the spreadsheet
  
  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the 
  // new item entry row.
  int total_rows = obj_rows + 1; 
  
  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so             
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) 
    {
      InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
    }
  // we have less visible rows than the number in the spreadsheet, so             
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) 
    {
      DeleteRows(ss_rows - total_rows, 0, False); // remove them from
      // the beginning
    }
}


void ceditSheet::SelectionChange() //126497
{
  int ns = HasSelection();
  int fr=0, tr=0, fc=0, tc=0;
  int nn = 0;
  control* ctrl = NULL; 
  block_document *bdoc = globals.blocdoc; 
  control_list *cl = NULL;

  if ( bdoc )
    {
      cl = bdoc->get_controls();
    }
  
  if ( ns == SH_COL_SELECTION )
    {
      if ( SelectedCells( fr, fc, tr, tc) ) // get range [fr..tr]
	{
	  // no actions on seleting rows here
	}
    }
  else if ( ns == SH_ROW_SELECTION )
    {
      if ( SelectedCells( fr, fc, tr, tc) ) // get range [fr..tr]
	{
	  // clear all selections
	  if (cl) cl->clear_selects();
	  
	  // now select the selected
	  for ( nn=fr; nn<=tr; nn++)
	    {
	      ctrl = cl->get_control (nn);
	      if (ctrl)
		ctrl->set_select();
	    }
	  
	  if (cl) cl->redo_widgets();
 	}
    }
  else
    {
      // clear everything
      if (cl)
	{
	  cl->clear_selects();
	  cl->redo_widgets();
	}
    }
}

void ceditSheet::clear_undo_list() 
{
  sheetUndoList.Clear(); // clear undo list
}

void ceditSheet::set_instrument() 
{
  // we are interested only in the block_document's control_list
  block_document *bdoc =  globals.blocdoc;  
  if ( bdoc )
    {
      resync_size();
      clear_undo_list();
    } 
}

Boolean ceditSheet::StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent*)
{
  // we are interested only in the block_document's control_list
  block_document *bdoc =  globals.blocdoc;  
  if ( bdoc )
    {
      control_list *cl = bdoc->get_controls();
      if ( cl )
	{
	  control *cx = cl->get_control ( row ); 
	  if (cx)
	    {
	      int istr = atoi(str);
	      
	      switch ( col ) 
		{
		case CEDIT_NAME:
		  cx->set_name(str);
		  break;
		case CEDIT_TYPE: // creation only edit
		  break;
		case CEDIT_VALUE: // always ro
		  break;
		  // always editable
		case CEDIT_X: cx->set_geo ( istr, -1, -1, -1 );  break;
		case CEDIT_Y: cx->set_geo ( -1, istr, -1, -1 );  break;
		case CEDIT_WIDTH: cx->set_geo ( -1, -1, istr, -1  );  break;
		case CEDIT_HEIGHT: cx->set_geo ( -1, -1, -1, istr );  break;
		case CEDIT_CSTATE: 
		  {
		    cx->set_custom_state( istr );
		    if ( cx->get_type() == ct_custom )
		      {
			evm_draw_custom ( cx->get_control(), cx );
		      }
		    if( cx->get_type() == ct_led )
		      {
			evm_set_led_value ( cx->get_control(), istr ); 
			evm_draw_led ( cx->get_control() );
		      }
		  }
		  break;
		case CEDIT_TOOLTIP: 
		  cx->set_tooltip(str);
		  break;
		case CEDIT_CWIDTH: 
		  cx->set_cwidth(istr);
		  break;
		case CEDIT_SIMSTR: 
		  cx->set_simstr(str);
		  cx->update_simstr(); //126603 make enum changes happen on change 
		  break;
		}
	    }
	}
    }
  return True;
}

char *ceditSheet::FetchCellText(int row, int col, Boolean, Boolean )
{
  // we are interested only in the block_document's control_list
  block_document *bdoc =  globals.blocdoc;  
  if ( bdoc )
    {
      control_list *cl = bdoc->get_controls();
      if ( cl )
	{
	  control *cx = cl->get_control ( row ); 
	  if (cx)
	    {
	      char tbuff[100];
	      switch ( col ) 
		{
		case CEDIT_NAME:
		  return SHStrDup( cx->get_name() );
		case CEDIT_TYPE:
		  return SHStrDup( cx->get_type_string() );
		case CEDIT_VALUE:
		  return SHStrDup( cx->get_value() );
		case CEDIT_X:
		  {
		    sprintf ( tbuff, "%d", cx->get_x1() );
		    return SHStrDup( tbuff );
		  }
		case CEDIT_Y:
		  {
		    sprintf ( tbuff, "%d", cx->get_y1() );
		    return SHStrDup( tbuff );
		  }
		case CEDIT_WIDTH:
		  {
		    sprintf ( tbuff, "%d", cx->get_x2() );
		    return SHStrDup( tbuff );
		  }
		case CEDIT_HEIGHT:
		  {
		    sprintf ( tbuff, "%d", cx->get_y2() );
		    return SHStrDup( tbuff );
		  }
		case CEDIT_CSTATE:
		  {
		    sprintf ( tbuff, "%d", cx->get_custom_state() );
		    return SHStrDup( tbuff );
		  }
		case CEDIT_TOOLTIP: return SHStrDup( cx->get_tooltip());
		case CEDIT_CWIDTH:
		  {
		    sprintf ( tbuff, "%d", cx->get_cwidth() );
		    return SHStrDup( tbuff );
		  }
		case CEDIT_SIMSTR: return SHStrDup( cx->get_simstr());
		default : break;
		}
	    }
	}
    }
  return SHStrDup( "" );
}

void ceditSheet::FetchCellStyle(int row, int col, SHStyleData *style )
{  
  if ( row < 0 || col < 0 )  // core avoidance
    return;
  else if ( row < NRows() )
    {
      // we are interested only in the block_document's control_list
      block_document *bdoc =  globals.blocdoc;   
      if ( bdoc )
	{
	  control_list *cl = bdoc->get_controls();
	  if ( cl )
	    {
	      control *cx = cl->get_control ( row ); 
	      if (cx)
		{
		  switch ( col ) 
		    {
		    case CEDIT_NAME:
		    case CEDIT_TOOLTIP:
		    case CEDIT_SIMSTR:
		      style->baseStyle = SH_STY_PLAIN;
		      break;
		    case CEDIT_TYPE:
		    case CEDIT_VALUE:
		      style->changeBaseStyle(SH_STY_READ_ONLY);
		      style->changeBackground(globals.evm_color_ro);
		      break;
		    case CEDIT_X:
		    case CEDIT_Y:
		    case CEDIT_WIDTH:
		    case CEDIT_HEIGHT:
		    case CEDIT_CWIDTH:
		      style->baseStyle = SH_STY_PLAIN;
		      break;
		    case CEDIT_CSTATE:
		      {
			if ( cx->get_type() == ct_custom
			     || cx->get_type() == ct_led )
			  style->baseStyle = SH_STY_PLAIN;
			else
			  {
			    style->changeBaseStyle(SH_STY_READ_ONLY);
			    style->changeBackground(globals.evm_color_ro);
			  }
		      }
		      break;
		    }
		}
	    }
	}
    }
  else // magic add row 
    {
      if ( col> CEDIT_NAME )
	{
	  style->changeBaseStyle(SH_STY_READ_ONLY);
	  style->changeBackground(globals.evm_color_ro);
	}
    }
}

shDragResult ceditSheet::ProcessRowDrag(int fromRow, int toRow, int targetRow) 
{
  block_document *bdoc =  globals.blocdoc; 
  if ( bdoc )
    {
      control_list *cl = bdoc->get_controls();
      if ( cl )
	{
	  cl->move_rows ( fromRow, toRow, targetRow );
	  Unselect(); // clear the selection to make it look better
	}
    }
  // if you return SH_DRAG_TYPICAL that means you want the sheet to 
  // move the text in rows, and things must be transmitted thru text.
  return SH_DRAG_CUSTOM_OK; //SH_DRAG_TYPICAL;
}



void ceditSheet::move_selected_rows ( int xdir, int ydir ) 
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, cval = 0;
  char buff[20];
  char *dimn = NULL;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  for ( nn=fromRow; nn<toRow+1; nn++ )
	    {
	      if (xdir != 0 ) // change this dimension
		{
		  dimn = GetCellText ( nn, CEDIT_X );
		  if (dimn)
		    {
		      cval = atoi(dimn);
		      cval+= xdir;
		      sprintf ( buff, "%d", cval );
		      StoreCellText( nn, CEDIT_X, (const char *)buff, False, NULL );  // send it back to the sheet
		      // RedrawCell ( nn, CEDIT_X ); 
		      free (dimn); // free dimx ?
		    }
		}
	      else if ( ydir != 0 ) // change this dimension
		{
		  dimn = GetCellText ( nn, CEDIT_Y );
		  if (dimn)
		    {
		      cval = atoi(dimn);
		      cval+= ydir;
		      sprintf ( buff, "%d", cval );
		      StoreCellText( nn, CEDIT_Y, (const char *)buff, False, NULL );  // send it back to the sheet
		      // RedrawCell ( nn, CEDIT_Y ); 
		      free (dimn); // free dimx ?
		    }
		}
	    }
	}
      RedrawAll(); // dont redraw cells one at a time!
    }
}

void ceditSheet::align_selected_rows ( int top_or_left )
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, cval = 0;
  char buff[20];
  char *dimn = NULL;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  for ( nn=fromRow; nn<toRow+1; nn++ )
	    {
	      // take the fromRow's X (and/or Y) and put that value in the subsequent rows.
	      if ( top_or_left == 0 ) // top
		{
		  if ( nn== fromRow)
		    dimn = GetCellText ( nn, CEDIT_X );
		  else
		    {
		      StoreCellText( nn, CEDIT_X, (const char *) dimn, False, NULL );  // send it back to the sheet
		    }
		}
	      else if ( top_or_left == 1 ) // left
		{
		  if ( nn == fromRow)
		    dimn = GetCellText ( nn, CEDIT_Y );
		  else
		    {
		      StoreCellText( nn, CEDIT_Y, (const char *) dimn, False, NULL );  // send it back to the sheet
		    }
		}
	    }
	  if (dimn)
	    free (dimn); // free dimx ?
	}
    }
}

void ceditSheet::delete_selected_rows ()
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, count = 0;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  count = toRow-fromRow;
	  Unselect(); // clear the selection to make it look better
	  block_document *bdoc =  globals.blocdoc;   
	  if ( bdoc )
	    {
	      control_list *cl = bdoc->get_controls();
	      if ( cl )
		{
		  for ( nn=0; nn<count+1; nn++ )
		    {  // remove same row n times, remember to subtract off header row...
		      cl->remove_control ( fromRow );
		    }
		}
	    }
	  set_instrument ();
	  RedrawAll();
	}
    }
}

void ceditSheet::sort_selected_col()
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, count = 0;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_COL_SELECTION )
	{
	  count =  fromCol;
	  Unselect(); // clear the selection to make it look better
	  block_document *bdoc =  globals.blocdoc;   
	  if ( bdoc )
	    {
	      control_list *cl = bdoc->get_controls();
	      if ( cl )
		{
		  if (count == 0) cl->sortit ( controls_name );
		  else if (count == 1) cl->sortit ( controls_type );
		  else if (count == 3) cl->sortit ( controls_x ); 
		  else if (count == 4) cl->sortit ( controls_y );
		  else if (count == 5) cl->sortit ( controls_width );
		  else if (count == 6) cl->sortit ( controls_height );
		  else if (count == 10) cl->sortit ( controls_simenum  );
		  else globals.idashboard->SetMessage ( "Can not sort the selected column." ); 
		}
	    }
	  set_instrument ();
	  RedrawAll();
	}
    }
}


//                                          #####
//  #####   ######  #####      #     ##### #     #  #    #  ######  ######   #####
//  #    #  #       #    #     #       #   #        #    #  #       #          #
//  #    #  #####   #    #     #       #    #####   ######  #####   #####      #
//  #####   #       #    #     #       #         #  #    #  #       #          #
//  #       #       #    #     #       #   #     #  #    #  #       #          #
//  #       ######  #####      #       #    #####   #    #  ######  ######     #


const char *psheet_headings[] = 
{
  "Name*",
  "X*",
  "Y*"
};


peditSheet::peditSheet()
  : SpreadsheetInterface()
{
  SetDimensions ( 2, sizeof (psheet_headings) / sizeof(char*) );
  SetColHeading(SH_HEADING_STRING_LIST); // we will use generated strings for the header
  SetColHeadings((const char **)psheet_headings);
  SetRowHeading( SH_NUMBERED );
  SetUndoList(&sheetUndoList); 
  SetScrollRow(0); // lock 1st row  
  SetScrollCol(1); // and 3rd col
  EnableRowDragging(1); //the 1st row is special...
  DisableResizeDragging( True, False ); // no row resize function
  resync_size(); 

//   sheetUndoList.RegisterUndoMenuItem(undoButton);
//   sheetUndoList.RegisterRedoMenuItem(redoButton);
}

peditSheet::~peditSheet()
{
}

void peditSheet::resync_size()
{
  int obj_rows = 1;    
  picture_list *pl = NULL;
  block_document *model = globals.blocdoc;
  if ( model )
    { 
      pl = model->get_pictures();
      if ( pl )
	{
	  obj_rows = pl->get_last() + MAGIC_ROW;
	}
    }
  
  int ss_rows = NRows(); // get the number of rows 
  // currently in the spreadsheet
  
  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the 
  // new item entry row.
  int total_rows = obj_rows + 1; 
  
  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so             
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) 
    {
      InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
    }
  // we have less visible rows than the number in the spreadsheet, so             
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) 
    {
      DeleteRows(ss_rows - total_rows, 0, False); // remove them from
      // the beginning
    }
}


void peditSheet::SelectionChange() //126497
{
  int ns = HasSelection();
  int fr=0,tr=0, fc=0, tc=0;
  int nn = 0, nmax = 0, elemn = 0;
  dc_picture *p0 = NULL;
  picture_list *pl = NULL;
  block_document *bdoc = globals.blocdoc; 

  if ( bdoc )
    {
      pl = bdoc->get_pictures();
    }
  
  if ( ns == SH_COL_SELECTION )
    {
      // no row select actions here
    }
  else if ( ns == SH_ROW_SELECTION )
    {
      if ( SelectedCells( fr, fc, tr, tc) ) // get range [fr..tr]
	{
	  // clear all selections
	  if (pl) pl->clear_selects();
	  
	  // now select the selected
	  for ( nn=fr; nn<=tr; nn++)
	    {
	      p0 = pl->get_picture (nn); // the main cache of drawings for a diagram
	      if (p0) p0->set_select();
	    }
	  if (pl) pl->render( bdoc->get_canvas() );
	}
    }
  else
    {
      // clear everything
      if (pl)
	{
	  pl->clear_selects();
	  pl->render( bdoc->get_canvas() );
	}
    }
}

void peditSheet::clear_undo_list() 
{
  sheetUndoList.Clear(); // clear undo list
}

void peditSheet::set_instrument () 
{
  block_document *model = globals.blocdoc;
  if ( model )
    { 
      resync_size();
      clear_undo_list();
    } 
}

Boolean peditSheet::StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent*)
{
  if (  row > 0 )
    { // we are interested only in the block_document's picture_list[0] 
      block_document *bdoc = globals.blocdoc; 
      if ( bdoc )
	{
	  picture_list *pl = bdoc->get_pictures();
	  if ( pl )
	    {
	      dc_picture *p0 = pl->get_picture (row); // the main cache of drawings for a diagram
	      if ( p0 )
		{
		  if ( col == 0 && p0 && row >= p0->get_num() + HEADER_ROW ) // magic entry cell
		    {
		      // can only add/delete from col 0 where the name is
		    }
		  else
		    {
		      if ( col == 1 ) // change offsets
			p0->set_offsets ( atoi(str), p0->get_offy() );
		      if ( col == 2 ) // change offsets
			p0->set_offsets ( p0->get_offx(), atoi(str) );
		    }
		  XClearWindow( XtDisplay(bdoc->get_canvas() ), XtWindow (bdoc->get_canvas() ) );
		}
	      pl->render( bdoc->get_canvas() );
	    }
	}
    }
  return True;
}

char *peditSheet::FetchCellText(int row, int col, Boolean, Boolean )
{
  if ( row > -1)
    { // we are interested only in the block_document's picture_list[0] 
      block_document *bdoc = globals.blocdoc;
      if ( bdoc )
	{
	  picture_list *pl = bdoc->get_pictures();
	  if ( pl )
	    {
	      char buff[32];
	      dc_picture *p0 = pl->get_picture ( row ); // the main cache of drawings for a diagram
	      if ( p0 )
		{
		  if ( col == 0 ) return SHStrDup( p0->get_name() );
		  else if ( col == 1 )
		    {
		      sprintf( buff, "%d", p0->get_offx() ); 
		      return SHStrDup( buff );
		    }
		  else if ( col == 2 )
		    {
		      sprintf( buff, "%d", p0->get_offy() ); 
		      return SHStrDup(buff);
		    }
		}
	    }
	}
    }
  return SHStrDup( "" );
}

shDragResult peditSheet::ProcessRowDrag(int fromRow, int toRow, int targetRow) 
{
   block_document *bdoc =  globals.blocdoc; 
  if ( bdoc )
    {
      picture_list *pl = bdoc->get_pictures();
      if ( pl )
	{
	  pl->move_rows ( fromRow, toRow, targetRow );
	  Unselect(); // clear the selection to make it look better
	}
    }
  return SH_DRAG_CUSTOM_OK; // SH_DRAG_TYPICAL;
}

void peditSheet::FetchCellStyle(int row, int col, SHStyleData *style  )
{  
  if ( row < 0 || col < 0 )  // core avoidance
    return;
  else  
    {
      if ( row == 0 ) // the block diagrams graphics
	{
	  style->changeBaseStyle(SH_STY_READ_ONLY);
	  style->changeBackground(globals.evm_color_ro);
	}
      else
	style->baseStyle = SH_STY_PLAIN;
    }
}

void peditSheet::move_selected_rows ( int xdir, int ydir )
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, cval = 0;
  char buff[20];
  char *dimn = NULL;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  for ( nn=fromRow; nn<toRow+1; nn++ )
	    {
	      if (xdir != 0 ) // change this dimension
		{
		  dimn = GetCellText ( nn, 1 );
		  if (dimn)
		    {
		      cval = atoi(dimn);
		      cval+= xdir;
		      sprintf ( buff, "%d", cval );
		      StoreCellText( nn, 1, (const char *)buff, False, NULL );  // send it back to the sheet
		      //  RedrawCell ( nn,  ELM_X1 ); 
		      free (dimn); // free dimx ?
		    }
		}
	      else if ( ydir != 0 ) // change this dimension
		{
		  dimn = GetCellText ( nn, 2 );
		  if (dimn)
		    {
		      cval = atoi(dimn);
		      cval+= ydir;
		      sprintf ( buff, "%d", cval );
		      StoreCellText( nn, 2, (const char *)buff, False, NULL ); 
		      //   RedrawCell ( nn, ELM_Y1 ); 
		      free (dimn); // free dimx ?
		    }
		}
	    }
	}
      RedrawAll(); // dont update cells one at at time! pleezzzzzz
    }
}

void peditSheet::align_selected_rows ( int top_or_left )
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, cval = 0;
  char buff[20];
  char *dimn = NULL;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  for ( nn=fromRow; nn<toRow+1; nn++ )
	    {
	      // take the fromRow's X (and/or Y) and put that value in the subsequent rows.
	      if ( top_or_left == 0 ) // top
		{
		  if ( nn== fromRow)
		    dimn = GetCellText ( nn, 1 );
		  else
		    {
		      StoreCellText( nn, 1, (const char *) dimn, False, NULL );  // send it back to the sheet
		    }
		}
	      else if ( top_or_left == 1 ) // left
		{
		  if ( nn == fromRow)
		    dimn = GetCellText ( nn, 2 );
		  else
		    {
		      StoreCellText( nn, 2, (const char *) dimn, False, NULL );  // send it back to the sheet
		    }
		}
	    }
	  if (dimn)
	    free (dimn); // free dimx ?
	}
    }
}

void peditSheet::delete_selected_rows ()
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, count = 0;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_ROW_SELECTION )
	{
	  count = toRow-fromRow;
	  Unselect(); // clear the selection to make it look better
	  block_document *bdoc = globals.blocdoc;   
	  if ( bdoc )
	    {
	      picture_list *cl = bdoc->get_pictures ();
	      if ( cl )
		{
		  for ( nn=0; nn<count+1; nn++ )
		    { // remove same row n times, remember to subtract off header row...
		      cl->remove_picture ( fromRow );
		    }
		}
	    }
	  set_instrument ();
	  RedrawAll();
	}
    }
}

void peditSheet::sort_selected_col()
{
  int fromRow=-1, fromCol=-1, toRow=-1, toCol=-1;
  int nn=0, count = 0;
  if (SelectedCells(fromRow, fromCol, toRow, toCol)) 
    {
      if ( HasSelection() == SH_COL_SELECTION )
	{
	  count = fromCol;
	  Unselect(); // clear the selection to make it look better
	  block_document *bdoc = globals.blocdoc;   
	  if ( bdoc )
	    {
	      picture_list *cl = bdoc->get_pictures ();
	      if ( cl )
		{
		  if (count== 0) cl->sortit ( components_name );
		  else if (count== 1) cl->sortit ( components_x );
		  else if (count== 2) cl->sortit ( components_y );
		  else globals.idashboard->SetMessage ( "Can not sort the selected column." ); 
		}
	    }
	  set_instrument ();
	  RedrawAll();
	}
    }
}

void peditSheet::append_pictures ( const char *ename )
{
  // we are interested only in the block_document's picture_list[0] 
  block_document *bdoc =  globals.blocdoc; 
  if ( bdoc )
    {
      picture_list *pl = bdoc->get_pictures();
      if ( pl )
	{
	  dc_picture *p0 = pl->get_picture ( 0 ); // the main cache of drawings for a diagram
	  if ( p0 )
	    {
	      RedrawAll();
	    }
	}
    } 
}



BareInterface::BareInterface()
{
    SetDimensions(100, 100);
}
