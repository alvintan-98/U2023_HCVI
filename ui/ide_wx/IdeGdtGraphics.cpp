/////////////////////////////////////////////////////////////////////////////
// Name:        IdeGdt.cpp
// Purpose:     GDT diagram and sheet panels
// Author:      Val Greene
// Licence:	wxWindows Licence
// Date:        Apr 6, 2007
/////////////////////////////////////////////////////////////////////////////
#ifndef IDEGDT_H
#include "IdeGdt.h"
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif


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
const char *fgm_shade_values[] = { "Default", "Uniform", "Stored" };
const char *bgm_shade_values[] = { "Default", "Color1", "Color2", "Color3", "Color4", "Color5",
				 "ReadOnly", "Uniform", "Apply", "Error", "Stored" };
const char *ctype_values[] = { "PushButton", "CheckButton", "Choice", "ComboBox", "List",
			       "SpinBox", "SpinText", "Text", "Custom", "Label",
			       "Led", "Plot", "Sheet" };
const char *etype_values[] = { "Point", "Line", "Circle", "Box", "Text", "Dot" };

// MEM 2009-04-17 125276 rearranged includes b/c removed IdeProject
/** Remove the white space (blanks and tabs) from a string
 from /vobs/src/4gl_tools/pattern_motif/patData.cxx, modified
 to also remove newline characters
*/
void removeWhiteSpace(char *string)
{
	char *outPtr = string;
	while(TRUE) {
		if(*string == 0) {
			*outPtr = 0;
			return;
		}
		else if(*string != ' ' && *string != '\t' && *string != '\n')
			*(outPtr++) = *(string++);
		else
			string++;
	}
}

void dumpArrayString ( const wxArrayString &array, const wxString arrname )
{
	fprintf ( stderr, "wxArrayString %s (%zu items) = \n\t", arrname.c_str(), array.GetCount() );
	int nn=0, nmax = array.GetCount();
	for ( nn=0; nn<nmax; nn++)
		fprintf ( stderr, "[%d] `%s`, ", nn, array[nn].c_str() );
	fprintf ( stderr, "\n" );
}


// #####    ####           ######  #       ######  #    #
// #    #  #    #          #       #       #       ##  ##
// #    #  #               #####   #       #####   # ## #
// #    #  #               #       #       #       #    #
// #    #  #    #          #       #       #       #    #
// #####    ####  #######  ######  ######  ######  #    #


dc_elem::dc_elem() : 
  elem( dc_elem_point ),
  visible(0),
  color(0),
  style(SHAPE_SOLID),
  width(1),
  fill(0),
  font_family(FONTFAMILY_DEFAULT),
  font_points(12),
  font_style(wxFONTSTYLE_NORMAL),
  rotate(0),
  string(), 
  tag(),
  x1(0),
  y1(0), 
  x2(0),
  y2(0),
  offx(0),
  offy(0)	
{
}

dc_elem::dc_elem(wxstring_list *clist  ) : 
  elem( dc_elem_point ),
  visible(0),
  color(0),
  style(SHAPE_SOLID),
  width(1),
  fill(0),
  font_family( FONTFAMILY_DEFAULT),
  font_points(12),
  font_style(wxFONTSTYLE_NORMAL),
  rotate(0),
  string(), 
  tag(),
  x1(0),
  y1(0), 
  x2(0),
  y2(0),
  offx(0),
  offy(0)	
{
  if (clist  )
    { 
      if (  clist->get_len(ELM_TYPE) > 0  )
	elem = str_to_type ( clist->get_str(ELM_TYPE) );
      if (  clist->get_len(ELM_VISIBLE ) > 0  )
	visible = atoi ( clist->get_str(ELM_VISIBLE) );
      if (   clist->get_len( ELM_COLOR) > 0  )
	color = atoi (  clist->get_str(ELM_COLOR)  );
      if (   clist->get_len( ELM_FILL) > 0  )
	fill = atoi ( clist->get_str(ELM_FILL)  );
      if (   clist->get_len(ELM_WIDTH ) > 0  )
	width = atoi ( clist->get_str(ELM_WIDTH)  );
      if (   clist->get_len(ELM_FAMILY ) > 0 )
	font_family = str_to_family( clist->get_str(ELM_FAMILY)   ); 
      if (   clist->get_len( ELM_STYLE) > 0 )
	style = str_to_style( clist->get_str(ELM_STYLE)  ); 
      if (   clist->get_len(ELM_POINTS ) > 0 )
	font_points = atoi ( clist->get_str(ELM_POINTS) );
      if (   clist->get_len( ELM_STRING) > 0  )
	string = clist->get_str(ELM_STRING) ;
      if (    clist->get_len( ELM_X1) > 0 )
	x1= atoi ( clist->get_str(ELM_X1) );
      if (    clist->get_len( ELM_Y1) > 0 )
	y1= atoi (clist->get_str(ELM_Y1)  );
      if (   clist->get_len( ELM_X2) > 0  )
	x2= atoi ( clist->get_str(ELM_X2) );
      if (   clist->get_len( ELM_Y2) > 0  )
	y2= atoi (clist->get_str(ELM_Y2)  );
      if (  clist->get_len( ELM_OFFX) > 0   )
	offx= atoi (clist->get_str(ELM_OFFX)  );
      if (   clist->get_len( ELM_OFFY) > 0  )
	offy= atoi ( clist->get_str(ELM_OFFY) ); 
      if (   clist->get_len( ELM_TAG) > 0  )
	tag =clist->get_str(ELM_TAG);  
    //  clist->DebugDump();
    }
}




dc_elem::~dc_elem()
{
}

void dc_elem::set_offsets ( int xx, int yy )
{
   offx = xx;
   offy = yy;
}


// may need a better pen/brush management system.
void dc_elem::render ( wxDC *dc )
{
// fprintf ( stderr, "dc_elem::render (0x%X) %s vis=%d\n", (int)dc,  type_to_str(elem), visible );
  int fill_brush = wxSOLID; 
  if ( visible < 1 ) // is it allowed to display
    {
	if ( fill > 0 )   fill_brush = wxSOLID;
	else fill_brush = wxTRANSPARENT;

      switch (elem)
	{
	case dc_elem_point:
	  {
	    wxPen p1( *wxBLACK, (int)width, (int)to_brush_style(style) );
	    if ( color == 1 ) p1.SetColour ( *wxWHITE );	
	    if ( color == 2 ) p1.SetColour ( *wxRED );	
	    if ( color == 3 ) p1.SetColour ( *wxBLUE );	
	    if ( color == 4 ) p1.SetColour ( *wxGREEN );	
	    if ( color == 5 ) p1.SetColour ( *wxCYAN );	
	    if ( color == 6 ) p1.SetColour ( *wxLIGHT_GREY );	
	    dc->SetPen ( p1 ); // set dc pen
	    dc->DrawPoint ( x1+offx,y1+offy );
	  }
	  break;
	case dc_elem_dot:
	  {
	    wxPen p1( *wxBLACK, (int)width, (int)to_brush_style(style) );
	    if ( color == 1 ) p1.SetColour ( *wxWHITE );	
	    if ( color == 2 ) p1.SetColour ( *wxRED );	
	    if ( color == 3 ) p1.SetColour ( *wxBLUE );	
	    if ( color == 4 ) p1.SetColour ( *wxGREEN );	
	    if ( color == 5 ) p1.SetColour ( *wxCYAN );	
	    if ( color == 6 ) p1.SetColour ( *wxLIGHT_GREY );		    
	    dc->SetPen ( p1 ); // set dc pen
	    dc->DrawPoint ( x1+offx,y1+offy );
	    dc->DrawPoint ( x1+offx+1,y1+offy );
	    dc->DrawPoint ( x1+offx,y1+offy+1 );
	    dc->DrawPoint ( x1+offx-1,y1+offy );
	    dc->DrawPoint ( x1+offx,y1+offy-1 );
	  }
	  break;
	case dc_elem_line:
	  {
	    wxPen p2( *wxBLACK, (int)width, (int)to_brush_style(style) );
	    if ( color == 1 ) p2.SetColour ( *wxWHITE );	
	    if ( color == 2 ) p2.SetColour ( *wxRED );	
	    if ( color == 3 ) p2.SetColour ( *wxBLUE );	
	    if ( color == 4 ) p2.SetColour ( *wxGREEN );	
	    if ( color == 5 ) p2.SetColour ( *wxCYAN );	
	    if ( color == 6 ) p2.SetColour ( *wxLIGHT_GREY );	
	    dc->SetPen (p2 ); // set dc pen
	    dc->DrawLine( x1+offx,y1+offy, x2+offx, y2+offy );
	  }
	  break;
	case dc_elem_circle:
	  { 
	    wxPen p4( *wxBLACK, (int)width, (int)to_brush_style(style) );
	    if ( color == 1 ) p4.SetColour ( *wxWHITE );	
	    if ( color == 2 ) p4.SetColour ( *wxRED );	
	    if ( color == 3 ) p4.SetColour ( *wxBLUE );	
	    if ( color == 4 ) p4.SetColour ( *wxGREEN );	
	    if ( color == 5 ) p4.SetColour ( *wxCYAN );	
	    if ( color == 6 ) p4.SetColour ( *wxLIGHT_GREY );	
	    dc->SetPen ( p4); // set dc pen
	    wxBrush b1 ( *wxBLACK, fill_brush ); // to_brush_style(style) );
	    if ( color == 1 ) b1.SetColour ( *wxWHITE );	
	    if ( color == 2 ) b1.SetColour ( *wxRED );	
	    if ( color == 3 ) b1.SetColour ( *wxBLUE );	
	    if ( color == 4 ) b1.SetColour ( *wxGREEN );	
	    if ( color == 5 ) b1.SetColour ( *wxCYAN );	
	    if ( color == 6 ) b1.SetColour ( *wxLIGHT_GREY );	
	    dc->SetBrush ( b1 ); // set dc pen
	    // circle wants center xy and radius 
	    // whereas, we give it X11 like coords x,y and w,h -- fix'm
           // <x1>x</x1> <y1>y</y1> <x2>w</x2> <y2>h</y2> shoot, just use an ellispe, it has the same api.
	    dc->DrawEllipse( x1+offx,y1+offy, x2+offx, y2+offy );
	  }
	  break;	
	case dc_elem_rect:
	  { 
	    wxPen p6( *wxBLACK, (int)width, (int)to_brush_style(style) );
	    if ( color == 1 ) p6.SetColour ( *wxWHITE );	
	    if ( color == 2 ) p6.SetColour ( *wxRED );	
	    if ( color == 3 ) p6.SetColour ( *wxBLUE );	
	    if ( color == 4 ) p6.SetColour ( *wxGREEN );	
	    if ( color == 5 ) p6.SetColour ( *wxCYAN );	
	    if ( color == 6 ) p6.SetColour ( *wxLIGHT_GREY );	
	    dc->SetPen ( p6 ); // set dc pen
	    wxBrush b3 ( *wxBLACK, fill_brush ); // to_brush_style(style) );
	    if ( color == 1 ) b3.SetColour ( *wxWHITE );	
	    if ( color == 2 ) b3.SetColour ( *wxRED );	
	    if ( color == 3 ) b3.SetColour ( *wxBLUE );	
	    if ( color == 4 ) b3.SetColour ( *wxGREEN );	
	    if ( color == 5 ) b3.SetColour ( *wxCYAN );	
	    if ( color == 6 ) b3.SetColour ( *wxLIGHT_GREY );	
	    dc->SetBrush ( b3 ); // set dc pen
	    dc->DrawRectangle( x1+offx,y1+offy, x2+offx, y2+offy );
	  }
	  break;	
	case dc_elem_text:
	  { 
	    wxPen p8( *wxBLACK, (int)1,(int)wxSOLID );
	    if ( color == 1 ) p8.SetColour ( *wxWHITE );	
	    if ( color == 2 ) p8.SetColour ( *wxRED );	
	    if ( color == 3 ) p8.SetColour ( *wxBLUE );	
	    if ( color == 4 ) p8.SetColour ( *wxGREEN );	
	    if ( color == 5 ) p8.SetColour ( *wxCYAN );	
	    if ( color == 6 ) p8.SetColour ( *wxLIGHT_GREY );	
	    dc->SetPen (p8);
		// need to subtract 2 points for wx font size vs motif sizes...
	    wxFont f1 ( font_points-2, (wxFontFamily)font_family, to_font_style(font_style),
			wxFONTWEIGHT_NORMAL, false, "", wxFONTENCODING_DEFAULT );
	    if ( !f1.Ok() )
	      fprintf ( stderr, "Error wxFont not set up correctly %d,%d,%d,%d\n",
			font_points, font_family, font_style, wxFONTWEIGHT_NORMAL); 
	    dc->SetFont (f1);
	    wxSize fsize = dc->GetTextExtent( string ); // need to fix it relative to motif version
	    dc->DrawRotatedText ( string, x1+offx, y1+offy-(int)( (double)fsize.GetHeight() * .86 ), (double)rotate );

 //wxLogMessage( wxT(" drawtext (%s)  %d,%d, off %d,%d fsize %d,%d"),  string.c_str(), x1, y1, offx, offy, fsize.GetWidth(), fsize.GetHeight()   );

	  }
	  break;	
	default : break;
	}	
    }
}

dc_elem::dc_elem( const dc_elem &fred ) // copy constructor
{
  visible = fred.visible;
  color = fred.color;
  style = fred.style; 
  fill = fred.fill; 
  width= fred.width;
  font_family= fred.font_family;
  font_style= fred.font_style;
  font_points= fred.font_points;
  elem = fred.elem;
  x1= fred.x1;
  y1= fred.y1;
  x2= fred.x2;
  y2= fred.y2;
  offx= fred.offx;
  offy= fred.offy;
  string = fred.string;
  tag = fred.tag;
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
  if ( gn >= SHAPE_SOLID && gn <  SHAPE_TRANSPARENT+1 )
    return gstyle_values[gn];
  return "unknown style";  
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
      if ( !string.IsEmpty() )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<string>%s</string>\n", string.c_str() );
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
      if (font_family != 0) 
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<family>%d</family>\n", font_family );
	}
      if (font_points != 0) 
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<points>%d</points>\n", font_points );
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
      
      if ( !tag.IsEmpty() )
	{
	  for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
	  fprintf ( fp, "<tag>%s</tag>\n", tag.c_str() );
	}
      
      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</dc_elem>\n" );
    }
}

void dc_elem::set_visible ( int value) { visible = value; }

const char *dc_elem::get_group_tag()
{ 
  return tag.c_str();
}


void dc_elem::set_color ( int idx ) 
{
  if ( idx >= USR_COLORD && idx < USR_COLOR5+1 )
    color = idx;
}


int dc_elem::to_brush_style( int pstyle )
{
	switch ( pstyle )
	{
		case SHAPE_SOLID : return wxSOLID;
		case SHAPE_DOT  : return wxDOT;
		case SHAPE_TRANSPARENT: return wxTRANSPARENT;
		default : return wxSOLID;
	}
}

int dc_elem::to_font_style( int fstyle ) 
{
	switch ( fstyle )
	{
	case FONTFAMILY_DEFAULT  : return wxDEFAULT;
	case FONTFAMILY_DECORATIVE : return wxDECORATIVE; 
	case FONTFAMILY_ROMAN : return wxROMAN; 
	case FONTFAMILY_SCRIPT : return wxSCRIPT; 
	case FONTFAMILY_SWISS : return wxSWISS;  
	case FONTFAMILY_MODERN : return wxMODERN; 
	case FONTFAMILY_TELETYPE : return wxTELETYPE;
	default : return wxDEFAULT;
	}
}

//
// expandable array of dc_elems
//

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

elem_list::elem_list(): pointer_base (),  last_add (0)
{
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


dc_picture::dc_picture( const char *pname ) :
  igraphics(NULL), offsetx(0), offsety(0), name ( pname ), drawit(1)
{
    igraphics = new elem_list;
}

dc_picture::dc_picture( wxstring_list *clist ) :
  igraphics(NULL), offsetx(0), offsety(0), name (), drawit(1)
{
  igraphics = new elem_list;
  if (clist )
    { 
      if (clist->get_len(PIC_NAME) > 0 )
	set_name ( clist->get_str(PIC_NAME) );
      if ( clist->get_len(PIC_OFFX) > 0 )
	offsetx = atoi (clist->get_str(PIC_OFFX) );
      if (clist->get_len(PIC_OFFY) > 0 )
	offsety = atoi (clist->get_str(PIC_OFFY) );
    }
}



dc_picture::~dc_picture()
{
}

const char *dc_picture::get_name()
{
   return name.c_str();
}

void dc_picture::set_name( const char *namex )
{
     name = namex;
}

//void dc_picture::add(const dc_elem& x )
//{
//   igraphics.push_back (x);
//}
    

void dc_picture::render ( wxDC *dc )
{
// fprintf ( stderr, "dc_picture::render (0x%X) has %d elems drawit=%d\n", (int)dc, get_num(),  drawit );

  if (drawit == 0 ) return;

  int nn = 0;	
  dc_elem *elemx = NULL;
  if (igraphics)
  for (nn = 0; nn<igraphics->get_last()+1; nn++)
    {     
      elemx = igraphics->get_elem(nn);
      if ( elemx )
	{
	  elemx->set_offsets (offsetx, offsety );
	  elemx->render( dc );
	}		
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

void dc_picture::render_elem ( wxDC *dc, int nn )
{
  if (drawit == 0 ) return;
  
  dc_elem *elemx = NULL;
  if (igraphics)
    {     
      elemx = igraphics->get_elem(nn);
      if ( elemx )
	{
	  elemx->set_offsets (offsetx, offsety );
	  elemx->render( dc );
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



void dc_picture::set_data (wxstring_list*clist ) 
{
  if (clist )
    { 
      if (clist->get_len(PIC_NAME) > 0 )
	set_name ( clist->get_str(PIC_NAME) );
      if ( clist->get_len(PIC_OFFX) > 0 )
	offsetx = atoi (clist->get_str(PIC_OFFX) );
      if (clist->get_len(PIC_OFFY) > 0 )
	offsety = atoi (clist->get_str(PIC_OFFY) );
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

picture_list::picture_list(): pointer_base (), last_add(0)
{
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

int picture_list::get_num()
{
    return get_last()+1;
}





// wrapper around wxWidget controls for xml loading
control::control() : 
                   m_control (NULL), 
                   m_type(ct_last), 
                   m_name(),
		   m_value(),
                   m_id(-1), 
                   m_x1(0), 
                   m_y1(0), 
                   m_x2(0), 
                   m_y2(0),
		   m_custom_content(NULL),
		   m_custom_state(0),
		   m_shade_fg(0),
		   m_shade_bg(0),
		   m_tip()
                  { 
 // wxLogMessage( wxT("control::control() name %s"),  m_name.c_str() );
                  }

 
control::control(wxstring_list*clist ) : 
  m_control (NULL), 
  m_type(ct_last), 
  m_name(),
  m_value(),
  m_id(-1), 
  m_x1(0), 
  m_y1(0), 
  m_x2(0), 
  m_y2(0),
  m_custom_content(NULL),
  m_custom_state(0),
  m_shade_fg(0),
  m_shade_bg(0),
  m_tip(),
  m_half(false)
{ 
  if ( clist ) 
    {
      if (clist->get_len(CON_NAME) > 0 )
	m_name = clist->get_str(CON_NAME);
      if (clist->get_len(CON_X1) > 0 )
	m_x1= atoi ( clist->get_str(CON_X1) );
      if (clist->get_len(CON_Y1) > 0 )
	m_y1= atoi (clist->get_str(CON_Y1));
      if ( clist->get_len(CON_X2) > 0 )
	m_x2= atoi (clist->get_str(CON_X2));
      if (clist->get_len(CON_Y2) > 0 )
	m_y2= atoi (clist->get_str(CON_Y2));
      if ( clist->get_len(CON_ID) > 0 )
	m_id= atoi (clist->get_str(CON_ID));
      if ( clist->get_len(CON_TYPE) > 0 )
	m_type = control::str_to_type (clist->get_str(CON_TYPE)); 
      if ( clist->get_len(CON_TOOLTIP) > 0 )
	m_tip = clist->get_str(CON_TOOLTIP);
      // if (clist[CON_STRINGS])
      //  ;
// wxLogMessage( wxT("control::control(clist&) name %s cln=%d"),  m_name.c_str(),  clist->get_num() );
    }
}
 
void control::set_data( wxstring_list*clist ) 
{ 
  if ( clist ) 
    {
      if (clist->get_len(CON_NAME) > 0 )
	m_name = clist->get_str(CON_NAME);
      if (clist->get_len(CON_X1) > 0 )
	m_x1= atoi ( clist->get_str(CON_X1) );
      if (clist->get_len(CON_Y1) > 0 )
	m_y1= atoi (clist->get_str(CON_Y1));
      if ( clist->get_len(CON_X2) > 0 )
	m_x2= atoi (clist->get_str(CON_X2));
      if (clist->get_len(CON_Y2) > 0 )
	m_y2= atoi (clist->get_str(CON_Y2));
      if ( clist->get_len(CON_ID) > 0 )
	m_id= atoi (clist->get_str(CON_ID));
      if ( clist->get_len(CON_TYPE) > 0 )
	m_type = control::str_to_type (clist->get_str(CON_TYPE)); 
      if ( clist->get_len(CON_TOOLTIP) > 0 )
	m_tip = clist->get_str(CON_TOOLTIP);
      // if (clist[CON_STRINGS])
      //  ;
 // wxLogMessage( wxT("control::set_data(clist) name %s cln=%d"),  m_name.c_str(),  clist->get_num() );
    }
}

control::~control()
{
  if (m_custom_content)
    {
      delete m_custom_content; 
      m_custom_content = NULL;
    }    
  if ( m_control ) 
    {
        m_control = NULL; // just deref, let 2 phase motif/xt destroy work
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

      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<type>%s</type>\n", (type_to_str (get_type()) ?: "") );
      
      for (nn=0; nn<ilevel+1; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "<x1>%d</x1> <y1>%d</y1> <x2>%d</x2> <y2>%d</y2>\n",
	     get_x1(), get_y1(), get_x2(), get_y2() );
       
      if ( get_type() == ct_custom )
	{
	  m_custom_content->output_xml ( fp, ilevel+1 );
	}

      for (nn=0; nn<ilevel; nn++ ) fprintf ( fp, "\t" );  // indent it
      fprintf ( fp, "</control>\n" );
    }

}

void control::set_control ( wxWindow*wxc )
{
  m_control = wxc; 
}

wxWindow* control::get_control() 
{
  return m_control; 
}


control_type control::get_type()
{
  return m_type; 
}

const char *control::get_name()
{
  return m_name.c_str();
}

const char *control::get_tooltip()
{
  return m_tip.c_str();
}

signed int control::get_id()
{  
  return m_id;
}

void control::set_name(const char *namex)
{
      m_name  =  namex;
} 

void control::set_tooltip(const char *namex)
{
      m_tip  =  namex;
} 

void control::set_value(const char *valuex, int update, int custom_exception )
{
   m_value =  valuex;
   if ( update > 0 )
    {
      if ( m_control )
	{
	  int state = true;
	  switch ( m_type )
	    {
	    case ct_pushbutton : break; // cant set its value  
	    case ct_label : // can only display values  
		{
		wxStaticText *label = (wxStaticText*)m_control;
		if ( label && label->IsKindOf(CLASSINFO( wxStaticText) ) )
			label->SetLabel ( m_value  );
		}
	      break; 
	    case ct_checkbutton :
	      {  
		state = true;
 		if ( m_value.IsEmpty() ) state = false;
		else if ( m_value.Cmp("0" ) == 0 ) state = false;
		else if ( m_value.Cmp("off" ) == 0 ) state = false;
		else if ( m_value.CmpNoCase("false" ) == 0 ) state = false;
		 wxCheckBox *check= ( wxCheckBox*)m_control;
		if ( check &&  check->IsKindOf(CLASSINFO( wxCheckBox ) ))
			check->SetValue  ( (bool)state  );  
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
		    if ( m_value.IsEmpty() ) state = 0;
		    else if ( m_value.Cmp( "0" ) == 0 ) state = 0;
		    else if ( m_value.Cmp( "off" ) == 0 ) state = 0;
		    else if ( m_value.CmpNoCase( "false" ) == 0 ) state = 0;
		  }
		set_custom_state ( state );
//		evm_draw_custom ( m_control, this );
	      }
	    break;
 	    case ct_list : 
	      {
		// convert string to selection?
//		XmString lista = XmStringCreateLtoR( m_value ? m_value : "", XmSTRING_DEFAULT_CHARSET);
//		XmListSelectItem ( m_control, lista, False );
//		if ( lista ) XmStringFree (lista);
 	      }
	    break;
	    case ct_choice :  
	    case ct_combo : 
	      {
//		Widget ctext = XtNameToWidget( m_control, "Text");
//		if ( ctext )
//		  XmTextFieldSetString ( ctext, m_value ? m_value : "" );
	      }
	    break;
 	    case ct_spintext : 
	    case ct_spinbox :
	      {
//		XmString spina = XmStringCreateLtoR( m_value ? m_value : "", XmSTRING_DEFAULT_CHARSET);
//		XmSimpleSpinBoxSetItem( m_control, spina );
//		if ( spina ) XmStringFree (spina);
	      }
	    break;
	    case ct_text :  
		{
			wxTextCtrl* txt = ( wxTextCtrl*)m_control;
			if (  txt &&  txt->IsKindOf(CLASSINFO( wxTextCtrl ) ) )
				txt->SetValue  ( m_value  );
		}
	      break;
	    case ct_led : 
	      {
//		state = 0;
//		if (m_value == NULL ) state = 0;
//		else state = atoi(m_value);
//		evm_set_led_value ( m_control, state ); 
//		evm_draw_led ( m_control );
	      }
	    break;	    
 	    case ct_last : break; 
	    default : break;
	    }
	}
    }
} 

const char* control::get_value()
{
  return (const char*) m_value;
}


void control::set_geo ( int x1, int y1, int x2, int y2 )
{
  if ( x1 >= 0 )
    m_x1 = x1;
  if ( y1 >= 0 )
    m_y1 = y1;
  if ( x2 >= 0 )
    m_x2 = x2;
  if ( y2 >= 0 )
    m_y2 = y2;
  
  if ( m_control ) // interactive control
    {
      // m_control->SetSize( m_x1,m_y1,m_x2,m_y2 );
		if (m_half) 
		{
			m_control->SetSize( m_x1/2,m_y1/2,m_x2/2,m_y2/2, wxSIZE_FORCE);
		}
		else
		{
			m_control->SetSize( m_x1,m_y1,m_x2,m_y2, wxSIZE_FORCE );
		}
    }
}


int control::get_x1() { return m_x1; }
int control::get_y1() { return m_y1; }
int control::get_x2() { return m_x2; }
int control::get_y2() { return m_y2; }


picture_list *control::get_custom_pictures()  // custom content
{
  if ( m_custom_content == NULL )
    {
      m_custom_content = new picture_list;
    }
  return m_custom_content;
}

int control::get_custom_state()
{
  return m_custom_state;
}

void control::set_custom_state ( int value ) 
{
   int num_states = 0;
  picture_list *pixs = get_custom_pictures(); // how many drawings do we have?
  if (pixs) num_states = pixs->get_last();

//  TR_DEBUG4( OPERATOR_TOOL, BIT_9,0,
//	     "control::set_m_custom_state (%d) was %d, valid range is %d to %d",
//	     value, m_custom_state, 0, num_states );

  if (value >= 0 && value < num_states+1 )
    m_custom_state = value;
}

void control::inc_custom_state () 
{
  int num_states = 0;
  picture_list *pixs = get_custom_pictures(); // how many drawings do we have?
  if (pixs)
    num_states = pixs->get_last();
   
  m_custom_state++; // increment the m_custom_state 

  if ( m_custom_state > num_states ) // overflow check 
   m_custom_state = 0; // and reaction

//  TR_DEBUG1( OPERATOR_TOOL, BIT_9,0," control::inc_m_custom_state() state = %d",
//	    m_custom_state );
}

void control::set_shade ( int fg_value, int bg_value )
{
//  TR_DEBUG2( OPERATOR_TOOL, BIT_9,0," control::set_shade (%d,%d)",
//	     fg_value,bg_value );
  m_shade_fg = fg_value;
  m_shade_bg = bg_value;
  if ( m_control ) // if valid apply shading
    {
      switch( m_shade_fg )  // ie usally the text color ...
	{
  	case 1 : // un-uniform color
  	  m_control->SetForegroundColour(  wxTheColourDatabase->Find("FIREBRICK")   ); break; //evm_color_uni
  	case 2 : // in stored state color
  	  m_control->SetForegroundColour(  wxTheColourDatabase->Find("DODGER BLUE") ); break; // evm_color_sts
	default : // default fg color
	  m_control->SetForegroundColour( m_control->GetParent()->GetForegroundColour() ); // evm_color_fg
	  break;
	}

      switch( m_shade_bg ) // usally the background color
	{
	case 1 : // color index 1
	   m_control->SetBackgroundColour(  wxTheColourDatabase->Find("TAN") ); break; //evm_color1
	case 2 : // color index 2
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("YELLOW")); break; //evm_color2
	case 3 : // color index 3
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("RED")); break; //evm_color3
	case 4 : // color index 4
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("GREEN")); break; //evm_color4
	case 5 : // color index 5
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("NAVY")); break; //evm_color5
	case 6 : // ro
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("GRAY") ); break; //evm_color_ro
	case 7 : // uniform
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("FIREBRICK") ); break; //evm_color_uni
	case 8 : // applied
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("PALE GOLDENROD") ); break; //evm_color_app
	case 9 : // error
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("MAGENTA")); break; //evm_color_err
	case 10 : // stored state
	  m_control->SetBackgroundColour( wxTheColourDatabase->Find("DODGER BLUE") ); break; //evm_color_sts
	default : // set to parent background color
	  m_control->SetBackgroundColour(  m_control->GetParent()->GetBackgroundColour()  ); break; //evm_color_bg
	}
    }
}

int control::get_shade( int fbg )
{
  if ( fbg == 0 )
    return m_shade_fg;  
  return m_shade_bg;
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

void control::manifest_control ( wxWindow* parent, void* , void*  ) 
{
//  Arg wargs[24];
//  int num_args = 0;
  char local_name[800];
//  wxWindow *entry = NULL;
//  void *local_info_pointer = NULL;
  
  // generate widget name as menuname_entryN
  if ( parent && m_name.IsEmpty() )
    sprintf ( local_name, "%s_control", parent->GetName().c_str()  );
  else
    sprintf ( local_name, "%s", m_name.c_str()  );
  
//  TR_DEBUG2( OPERATOR_TOOL, BIT_9,0, "control::manifest_control(%s) %s",
//	     EV_NS(XtName(parent)), EV_NS(local_name) );

 //wxLogMessage( wxT("control::manifest_control (%X) name %s"),(int)parent, m_name.c_str() );


//  XtSetArg ( wargs[num_args], XmNx, m_x1 ); num_args++;
//  XtSetArg ( wargs[num_args], XmNy, m_y1 ); num_args++;
//  XtSetArg ( wargs[num_args], XmNwidth, m_x2 ); num_args++;
//  XtSetArg ( wargs[num_args], XmNheight, m_y2 ); num_args++;
  switch ( m_type )
    {
    case ct_label : //  XmTITLE:
      {
//	XmString booya = XmStringCreateLtoR( "", XmSTRING_DEFAULT_CHARSET);
//	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//	XtSetArg ( wargs[num_args], XmNlabelString, booya ); num_args++;
//	// 111565 XtSetArg ( wargs[num_args], XmNborderWidth, 1 ); num_args++;
//	entry = XmCreateLabel( parent, local_name, wargs, num_args );
//	if ( booya ) XmStringFree (booya);
	m_control = new wxStaticText( parent,  wxID_ANY, "Label String", 
                         wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
                         0, local_name );


      }
    break;
    case ct_pushbutton : // XmPUSHBUTTON: 
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      entry = XmCreatePushButton ( parent, local_name, wargs, num_args); 
//      XtAddCallback ( entry, XmNactivateCallback, (XtCallbackProc)callback, (XtPointer)data );
        m_control = new wxButton(parent,  wxID_ANY, local_name,
                           wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
                         0, wxDefaultValidator, local_name);
      break;
    case ct_checkbutton : // XmCHECKBUTTON:
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      XtSetArg ( wargs[num_args], XmNindicatorType, XmN_OF_MANY );  num_args++;
//      entry = XmCreateToggleButton ( parent, local_name,  wargs, num_args ); 
//      XtAddCallback ( entry, XmNvalueChangedCallback,
//		      (XtCallbackProc)callback, (XtPointer)data );
     m_control = new wxCheckBox( parent,  wxID_ANY, local_name,
                         wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
                         0, wxDefaultValidator, "factory_checkbox");
      break;
    case ct_text : // XmValTEXTFIELD:
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      entry = XmCreateTextField( parent, local_name, wargs, num_args );
////       XtAddCallback( entry, XmNvalueChangedCallback, // ken crazy issue
//// 		     (XtCallbackProc)callback, (XtPointer)data );
//      XtAddCallback( entry, XmNactivateCallback, 
//		     (XtCallbackProc)callback, (XtPointer)data );
//// make it accept the entered value if you leave the widget
////       XtAddCallback( entry, XmNlosingFocusCallback,  
//// 		     (XtCallbackProc)callback, (XtPointer)data );
        m_control = new wxTextCtrl(  parent,  wxID_ANY, local_name,
                          wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
                         0, wxDefaultValidator, local_name);
 
      break;
    case ct_combo : // XmValCOMBOBOX:
//      XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
//      XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_COMBO_BOX); num_args++;
//      //  XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
//      XtSetArg (wargs[num_args], XmNitems, NULL ); num_args++;
//      XtSetArg (wargs[num_args], XmNitemCount, 0 ); num_args++; 
//      if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
//	{
//	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
//	  num_args++; 
//	}
//      entry = XmCreateComboBox ( parent, local_name, wargs, num_args ); 
//      XtAddCallback( entry, XmNselectionCallback, 
//		     (XtCallbackProc)callback, (XtPointer)data );
	{
		wxString guess1[] = { "None", "guess1", };
		m_control = new wxComboBox(parent,  wxID_ANY,  "", // def value
			wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
			2, guess1, 
			0, wxDefaultValidator, local_name);
	}

      break;
    case ct_choice : // XmValCOMBOLIST:
//      XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
//      XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_LIST ); num_args++;
//      //XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
//      XtSetArg (wargs[num_args], XmNitems, NULL ); num_args++;
//      XtSetArg (wargs[num_args], XmNitemCount, 0 ); num_args++; 
//      if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
//	{
//	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
//	  num_args++; 
//	}
//      entry = XmCreateComboBox ( parent, local_name, wargs, num_args ); 
//      XtAddCallback( entry, XmNselectionCallback, 
//		     (XtCallbackProc)callback, (XtPointer)data );
	{
		wxString guess1[] = { "None", "guess1", };
		m_control = new wxChoice(parent,  wxID_ANY,   
			wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
			2, guess1, 
			0, wxDefaultValidator, local_name);
	}
      break;
    case ct_spinbox : // spin numbers
//      {
//	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//	XtSetArg ( wargs[num_args], XmNspinBoxChildType, XmNUMERIC ); num_args++;
//  	XtSetArg ( wargs[num_args], XmNminimumValue, 0 ); num_args++;
//	XtSetArg ( wargs[num_args], XmNmaximumValue, 10); num_args++;
//	if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
//	{
//	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
//	  num_args++; 
//	}
//	entry = XmCreateSimpleSpinBox ( parent, local_name, wargs, num_args ); 
//	XtAddCallback( entry, XmNvalueChangedCallback, 
//		     (XtCallbackProc)callback, (XtPointer)data );
//	// now this part is ROYALLY STUPID! make the user add parts to it! cheeze. - using simple instead
//      }
 //   break;
    case ct_spintext : // spin list of text
      {
//	XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//	XtSetArg ( wargs[num_args], XmNspinBoxChildType, XmSTRING ); num_args++;
//	if ( get_cwidth() > 0 ) // to control some sizing aspects of this dang widget
//	{
//	  XtSetArg (wargs[num_args], XmNcolumns, get_cwidth() ); // 0809/06 VG
//	  num_args++; 
//	}
//	entry = XmCreateSimpleSpinBox ( parent, local_name, wargs, num_args ); 
//	XtAddCallback( entry, XmNvalueChangedCallback, 
//		     (XtCallbackProc)callback, (XtPointer)data );
//	// now this part is ROYALLY STUPID! make the user add parts to it! cheeze. - using simple instead
     signed int imin=0,imax=10,idef=0;
      m_control = new wxSpinCtrl( parent,  wxID_ANY,  wxEmptyString, // default value
                        wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
                           wxSP_ARROW_KEYS,
                           imin, imax, idef,
                           local_name ); 
     }
    break;
    case ct_list :  
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      XtSetArg ( wargs[num_args], XmNlistSizePolicy, XmCONSTANT ); num_args++;
//      entry = XmCreateScrolledList( parent, local_name, wargs, num_args );
//      // XtAddCallback( entry, XmNsingleSelectionCallback, (XtCallbackProc)callback, (XtPointer)this);
//      XtAddCallback( entry, XmNbrowseSelectionCallback, (XtCallbackProc)callback, (XtPointer)data);
//      // XtAddCallback( entry, XmNdefaultActionCallback, (XtCallbackProc)callback, (XtPointer)this);
      break;
    case ct_led :   
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      XtSetArg ( wargs[num_args], XmNhighlightThickness, 0 ); num_args++;
//      entry = XmCreateDrawnButton( parent, local_name, wargs, num_args );
//      XtAddCallback ( entry, XmNexposeCallback, (XtCallbackProc)evm_led_expose, NULL);
//      XtVaSetValues( entry, XtVaTypedArg, XmNhighlightColor, XtRString, "red", strlen("red") + 1, NULL); 
//      evm_set_led_value ( entry, 0 );  //fake it
      break;
    case ct_custom : // drawn button with an array of dc_pictures in it(a dc_picture per state).
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      XtSetArg ( wargs[num_args], XmNpushButtonEnabled, False); num_args++;
//      entry = XmCreateDrawnButton( parent, local_name, wargs, num_args );
//      XtAddCallback ( entry, XmNactivateCallback, (XtCallbackProc)callback, (XtPointer)data );
//      XtAddCallback ( entry, XmNexposeCallback, (XtCallbackProc)evm_custom_expose, (XtPointer)this );
	m_control =  new customToggle( parent,  wxID_ANY, 
                        wxEmptyString, // label (unused currently)
                        wxPoint(m_x1,m_y1),wxSize(m_x2,m_y2),
                        wxNO_BORDER, //0,   // style
                        wxDefaultValidator); // validator 
	((customToggle *)m_control)->SetPictures ( get_custom_pictures() );
      break;
    case ct_plot: // sciplot widget for waveforms 9-8-06 VG
//      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
//      XtSetArg ( wargs[num_args], XtNplotTitle, local_name ); num_args++;
//      XtSetArg ( wargs[num_args], XtNshowLegend, False ); num_args++;
//      XtSetArg ( wargs[num_args], XtNshowXLabel, False ); num_args++;
//      XtSetArg ( wargs[num_args], XtNshowYLabel, False ); num_args++; 
//      XtSetArg ( wargs[num_args], XtNdrawMinor, False ); num_args++; 
//      XtSetArg ( wargs[num_args], XtNtitleFont, XtFONT_HELVETICA|14 ); num_args++; 
//      entry = XtCreateManagedWidget( local_name, sciplotWidgetClass, parent, wargs, num_args );
//      // need to hookup plot data container to property... (use simstr for demo?)
      break;
    case ct_sheet :
      {
      m_control = new wxGrid( parent,
			      wxID_ANY, 
			      wxPoint(m_x1,m_y1),
			      wxSize(m_x2,m_y2) 
			      ); 
      // Then we call CreateGrid to set the dimensions of the grid   
      // (100 rows and 16 columns in this example) 
      ((wxGrid*)m_control)->CreateGrid( 100, 16 );   
      }
    default:  // 6-10-99 VG 
//      entry = XmCreateLabel( parent, "N.A.", wargs, num_args );
      break;
    } 
  if ( m_control != NULL )
    {
      m_control->Enable( true );  // apply sensitivity
      set_control (  m_control  ); // doh
      set_shade(0,0); //mark them as normal
     if (!m_tip.IsEmpty() ) 
 	m_control->SetToolTip( m_tip ); 
     else 
	m_control->SetToolTip( local_name );  //AddToolTip ( entry, local_name ); // warm and fuzzy it.
    }
}
  
 #if 0
void control::set_strings ( int  , const char **  ) // for list variants
{ 

 if ( m_control && strings )
    {
//      TR_DEBUG3( OPERATOR_TOOL, BIT_12,0, "control::set_strings(%d,%X) widget %s",
//		 num, strings, XtName(m_control) );
      
      Widget wcombolist = NULL;
      int nn=0, listnum = 0;
      char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
      for ( nn = 0; nn<num; nn++) 
	Items->set_entry ( nn, (char*)strings[nn] );

      if ( TR_DEBUG ( OPERATOR_TOOL, BIT_12, 0 ) ) 
	Items->DebugDump();

      XmStringTable table = Items->create_string_table();
      
      if ( get_type() == ct_choice )
	{
	  wcombolist = XtNameToWidget( m_control, "*List");
	  if (wcombolist)
	    {
	      XmListDeselectAllItems ( wcombolist );
	      XmListDeleteAllItems ( wcombolist );
	      XmListAddItems ( wcombolist, table, Items->list_length(), 1 ); 
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( wcombolist, XmNvisibleItemCount, listnum,  NULL );
	      XmComboBoxUpdate( m_control );
	    }
 	}
      else if ( get_type() == ct_combo )
	{
	  wcombolist = XtNameToWidget( m_control, "*List");
	  if (wcombolist )
	    {
	      XmListDeselectAllItems ( wcombolist );
	      XmListDeleteAllItems ( wcombolist );
	      XmListAddItems ( wcombolist, table, Items->list_length(), 1 ); 
	      listnum = Items->list_length(); // make the combo list act right...
	      if (listnum > 8 ) listnum = 8;
	      XtVaSetValues( wcombolist, XmNvisibleItemCount, listnum,  NULL );
	      XmComboBoxUpdate( m_control );
	    }
	}
      else if ( get_type() == ct_list )
	{
	  XmListDeleteAllItems ( m_control );
	  XmListAddItems ( m_control, table, Items->list_length(), 1 ); 
	}
      else if ( get_type() == ct_spintext )
	{
	  XtVaSetValues( m_control, XmNnumValues, Items->list_length(), XmNvalues, table, NULL );
	}
      delete Items; // destroy transport data structures
    }
}
#endif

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


//
//  wxstring_list implementation 
//

wxString *wxstring_list::alloc_node ()
{
	return new wxString;
}

void wxstring_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      wxString* temp = (wxString*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}
wxstring_list::wxstring_list() : pointer_base() 
{
 set_string (0,"" );
}

wxstring_list::~wxstring_list()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

void wxstring_list::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
}

wxString* wxstring_list::get_wxstring ( int nn )
{
  if ( nn >= 0 && nn<void_ptr_length )
    {
      return ((wxString *)void_ptr[nn] );
    }
  return ( (wxString *)NULL );
}

const char *wxstring_list::get_str( int nn )
{
  if ( nn >= 0 && nn<void_ptr_length )
    {
      return ((wxString*)void_ptr[nn])->c_str();
    }
  return ( (const char *)NULL );
}

int wxstring_list::get_len( int nn )
{
   wxString*mystr = NULL;
  if ( nn >= 0 && nn<void_ptr_length )
    {
        mystr = (wxString*)void_ptr[nn];
	if ( mystr )
		return mystr->Len();
    }
  return 0;
}

void wxstring_list::set_string( int nn, const char*str )
{
	wxString *wxstr = get_wxstring(nn);
	if ( wxstr == NULL ) 
	{
		set_index ( nn, alloc_node() );
		calculate_internals();
		wxstr = get_wxstring(nn);
	}
	*wxstr = str;
}


void wxstring_list::DebugDump() const
{
  fprintf ( stderr, "wxstring_list::DebugDump(), vp=%p, vplen=%d, last_used=%d\n", void_ptr, void_ptr_length, get_last() );
  wxString*mystr = NULL;
  for ( int i=0; i<void_ptr_length; i++ )
  {
       mystr = (wxString*)void_ptr[i];
	if (mystr) 
		fprintf ( stderr, "\tvoid_ptr[%3d] = %p %s\n", i, void_ptr[i] , mystr->c_str() );
	else
		fprintf ( stderr, "\tvoid_ptr[%3d] = NULL\n", i );
  }
  fprintf ( stderr, "\n" );
}  


//
//   customToggle implementation
//  

// ==========================================================================
// event table (the events customToggle ** RECEIVES **)
// ==========================================================================

BEGIN_EVENT_TABLE(customToggle,wxControl)
	EVT_PAINT(customToggle::OnPaint)
	EVT_LEFT_DOWN(customToggle::OnLeftClick)
END_EVENT_TABLE()
	// note that "LEFT_DOWN" isn't really the same as a left click
	// (a LEFT_DOWN followed by a LEFT_UP with the mouse over the
	// control for both events). That said, unless the control must
	// process double click and/or drag events, treating "down" as
	// a "click" is usually sufficient (and much eaisier).

// ==========================================================================
// implemetation
// ==========================================================================

IMPLEMENT_DYNAMIC_CLASS(customToggle,wxControl)

//------------------------------------------------------------------------
// public functions
//------------------------------------------------------------------------
customToggle::customToggle()
	: wxControl(),
	m_drawing_number(0),
	m_down(0),
	m_maxstates(1),
	m_pictures(NULL)	
{
	// Default constructor.
	Init();
}

//------------------------------------------------------------------------
customToggle::customToggle(wxWindow* parent,
		wxWindowID id,
		const wxString& label,
		const wxPoint& pos,
		const wxSize& size,
		signed int style,
		const wxValidator& val)
	: wxControl(),
	m_drawing_number(0),
	m_down(0),
	m_maxstates(1),
	m_pictures(NULL)	
{
	// Constructor, creating and showing a toggle.
	Init();
	Create(parent,id,label,pos,size,style,val);
}

//------------------------------------------------------------------------
customToggle::~customToggle()
{
	//Destructor, destroying the toggle. Nothing needed in this case.
	if ( m_pictures) m_pictures = NULL;
}

//------------------------------------------------------------------------
bool customToggle::Create(wxWindow* parent,
		wxWindowID id,
		const wxString& label,
		const wxPoint& pos,
		const wxSize& size,
		signed int style,
		const wxValidator& val)
{
// Creates the toggle for two-step construction.

	style |= wxNO_BORDER;
		// wxMSW will add a simple border otherwise
		// not required for wxGTK

	wxControl::Create(parent,id,pos,size,style,val );
		// note that the wxControl (but not the wxWindow) has already
		// been constructed by one of the two constructors above
		// *prior* to this call (otherwise, this fuction
		// (wxControl::Create()) wouldn't exist to be called!).
		
	SetLabel(label);
		// SetLabel() from the wxControl class
		// in wxMSW, wxControl re-uses the wxWindow label variable
		// while wxGTK actually stores a second variable directly
		// in wxControl. As a result, calling this before the
		// wxControl::Create() call in wxMSW has no effect and
		// the label will *NOT* be set until a subsequent
		// SetLabel() call is issued!
	
	if (size == wxDefaultSize) SetSize(DoGetBestSize());
		// SetSize() from the wxWindow class
		// since the DoGetBestSize() routine uses the label
		// to determine the size, need to call this manually
		// after SetLabel() is called.
	
	SetBackgroundColour(parent->GetBackgroundColour());
	SetForegroundColour(parent->GetForegroundColour());
	SetFont(parent->GetFont());
		// in wxMSW the default yields a white background and black
		// foreground while wxGTK follows the parent's settings. Of
		// course, one really shouldn't assume any particular
		// behavior constructing a "custom" control, but rather,
		// should explicitly set things as desired. In this case,
		// these characteristics are set equal to the parent's.
	
	return (TRUE);
}

	
void customToggle::SetPictures ( picture_list *mpic )
{
	m_pictures = mpic;
}
//------------------------------------------------------------------------
void customToggle::OnLeftClick(wxMouseEvent& WXUNUSED(event))
{
       // Changes the state of the toggle and repaints the window.
       // Then, sends out the wxEVT_COMMAND_CUSTOM_TOGGLED event.

	m_down++;

        // do state limiting here
	if ( m_down > m_maxstates ) m_down = 0;

	Refresh(); // Refresh() from the wxWindow class

	wxCommandEvent eventOut(wxEVT_COMMAND_CUSTOM_TOGGLED,GetId());
		// GetId() from the wxWindow class
	
	if (m_down>0) eventOut.SetInt(wxCUSTOM_TOGGLE_IS_DOWN);
	else eventOut.SetInt(wxCUSTOM_TOGGLE_IS_UP);
		// For more complex event handling, you can derive a class from
		// wxCommandEvent and provide the additional functionality needed.
		// As is, wxCommandEvent provides set & get functions for int,
		// wxString, and void * types (as well as some internal types
		// used in the stock wxWindows controls (wxCheckBox, etc)).
	
	ProcessEvent(eventOut);			
		// ProcessEvent() from the wxEvtHandler class
		// this call will actually send out the event
}

//------------------------------------------------------------------------	
void customToggle::OnPaint(wxPaintEvent& WXUNUSED(event))
{
   // Actually draws the toggle - a "minimal" 3D button in the raised
   // or sunken state. The text (label) is "greyed" if the control is
   // disabled.

	wxPaintDC dc((wxWindow *) this);
	int w, h;

	GetSize(&w,&h); // GetSize() from the wxWindow class
	wxBrush brush(GetBackgroundColour(),wxSOLID); // GetBackgroundColour() from the wxWindow class
	
   // set the DC's brushes, font, and text background colour
	dc.SetBackground(brush); // brush for dc.Clear()
	dc.SetBrush(brush);
	dc.SetFont(GetFont()); 	// GetFont() from the wxWindow class
	dc.SetTextBackground(GetBackgroundColour()); 	// GetBackgroundColour() from the wxWindow class
	
   // calculate the position for the text (label) = centered on the toggle
	int x, y;
	dc.GetTextExtent(GetLabel(),&x,&y);  	// GetLabel() from the wxControl class
	x = (w - x) / 2;	// yes, x and/or y can be negative and then the text will
	y = (h - y) / 2; 	// get clipped at both ends by the DC
	 
//	dc.BeginDrawing();  // start the actual drawing
	 
	dc.Clear(); // erase the window area, clear the window to brush colour

// if the style == !wxNO_BORDER
#if 0	 // we %&^%# said NO BORDER!
	if (m_down > 0) // draw the border
	{	    // draw sunken border
		dc.SetPen(*wxGREY_PEN);
			dc.DrawLine(0,h-1,0,0);		dc.DrawLine(0,0,w,0);
		dc.SetPen(*wxWHITE_PEN);
			dc.DrawLine(w-1,1,w-1,h-1);	dc.DrawLine(w-1,h-1,0,h-1);
		dc.SetPen(*wxBLACK_PEN);
			dc.DrawLine(1,h-2,1,1);		dc.DrawLine(1,1,w-1,1);
	}
	else  // draw raised border
	{ 
		dc.SetPen(*wxWHITE_PEN);
		dc.DrawLine(0,h-2,0,0); 
		dc.DrawLine(0,0,w-1,0);
		dc.SetPen(*wxBLACK_PEN);
		dc.DrawLine(w-1,0,w-1,h-1);
		dc.DrawLine(w-1,h-1,-1,h-1);
		dc.SetPen(*wxGREY_PEN);
		dc.DrawLine(2,h-2,w-2,h-2);
		dc.DrawLine(w-2,h-2,w-2,1);
	}
#endif
	
 
	if (IsEnabled()) // draw the text (label)
	{	// IsEnabled() from the wxWindow class
		dc.SetTextForeground(GetForegroundColour());
		// GetForegroundColour() from the wxWindow clas
	}
	else
	{	
		dc.SetTextForeground(wxGREY_PEN->GetColour());
	}

	if (m_pictures)
	{
		dc_picture *pic =  m_pictures->get_picture ( m_down  );
		if (pic) 
			pic->render(&dc);	// do drawing for state	
	}

//	dc.EndDrawing(); // end of drawing
}


//------------------------------------------------------------------------
// protected functions
//------------------------------------------------------------------------
wxSize customToggle::DoGetBestSize() const
{
// overrided wxControl::DoGetBestSize()
// calculates the "minimum" window size depending on the toggle's label

	int w,h;
	wxClientDC dc((wxWindow *) this);
	
	dc.SetFont(GetFont()); // GetFont() from wxWindow class
	dc.GetTextExtent(GetLabel(),&w,&h); // GetLabel() from the wxControl class
	w += 16; 
	h += 8; // some padding around the text + 4 for the button borders	
	
	return (wxSize(w,h));	
}

//------------------------------------------------------------------------
// private functions
//------------------------------------------------------------------------
void customToggle::Init()
{
    // "standard" Init() function

}











//
// XML tag definitions
//
#define BLOCKDIAGRAM_TAG "blockdiagram"
#define CWIDTH_TAG "chars"  // combo/choice/spin characters displayed
#define COLOR_TAG "color"
#define CONTROLS_TAG "controls"
#define CONTROL_TAG "control" 
#define ELEMENTS_TAG "elements"
#define ELEMENT_TAG "dc_elem"
#define FAMILY_TAG "family"
#define FILL_TAG "fill"
#define HISTORY_TAG "history"
#define ID_TAG "id"
#define INSTRUMENT_TAG "instrument"
#define MAX_TAG "max"
#define MIN_TAG "min"
#define NAME_TAG "name"
#define PICTURES_TAG "pictures"
#define PICTURE_TAG "dc_picture"
#define PINMAP_TAG "pinmap"
#define POINTS_TAG "points"
#define REVISION_TAG "revision"
#define STRINGS_TAG "strings"
#define STRING_TAG "string"
#define STYLE_TAG "style"
#define TAG_TAG "tag"
#define TYPE_TAG "type"
#define VISIBLE_TAG "visible"
#define WIDTH_TAG "width"
#define X1_TAG "x1"
#define X2_TAG "x2"
#define XOFF_TAG "offx"
#define Y1_TAG "y1"
#define Y2_TAG "y2"
#define YOFF_TAG "offy"
#define TOOLTIP_TAG "tooltip"

expat_gdt_parser::expat_gdt_parser(GdtDiagram *gdoc) :XMLEvtHandler(), m_element(),
   src(gdoc), 
   read_context(elem_last),
   read_data(DO_NOTHING), // what are we doing NOW?
   dia(NULL),
   dia_n(0),
   dia_con(NULL),
   dia_con_n(0),
   dia_con_pic(NULL),
   dia_con_pic_n(0),
   dia_con_pic_elem(NULL),
   dia_con_pic_elem_n(0),
   dia_pic(NULL),
   dia_pic_n(0),
   dia_pic_elem(NULL),
   dia_pic_elem_n(0)
{
	 dia = new wxstring_list;
	 dia_con = new wxstring_list;
	 dia_con_pic = new wxstring_list;
	 dia_con_pic_elem = new wxstring_list;
	 dia_pic = new wxstring_list;
	 dia_pic_elem = new wxstring_list;
}
	
expat_gdt_parser::~expat_gdt_parser()
{
	if (dia) delete dia;
	if (dia_con) delete dia_con;
	if (dia_con_pic) delete dia_con_pic;
	if (dia_con_pic_elem) delete dia_con_pic_elem;
	if (dia_pic) delete dia_pic;
	if (dia_pic_elem) delete dia_pic_elem;
}
  
/** Called when a start element is encountered. `name' contains name of
      the element, and `attrs' element's attributes. `attrs' is an array
      of strings, each a pair with the attribute name first, with its
      value in the element following.
*/
void expat_gdt_parser::OnStartElement(const XML_Char *name, const XML_Char** ) 
{  
  SetElement ( name ); // capture name
  // fprintf ( stderr, "expat_gdt_parser::OnStartElement( `%s` ) \n", name?name:"NULL"  );
  if ( strcmp ( name, BLOCKDIAGRAM_TAG ) == 0 )
    {
      read_context |= elem_diagram;
      if ( dia )  dia->Zap();
      read_data = DO_NOTHING; 
    }
  else if ( strcmp ( name, CONTROL_TAG ) == 0 )
    {
      read_context |= elem_control; // tag it
      if ( dia_con )  dia_con->Zap();
      dia_con_pic_n = 0;
      dia_con_pic_elem_n = 0;
      read_data = DO_NOTHING; 
      // pre-create in case its a custom with graphics
      control_list *cxl = src->get_controls();
      if (cxl)
	{
	  control *myctrl = cxl->get_control ( dia_con_n ); // created?
	  if (myctrl == NULL)
	    cxl->add_control ( new control (dia_con) );
	}
    }
  else if ( strcmp ( name, PICTURE_TAG ) == 0 ) 
    {
      read_context |= elem_picture;
      if ( read_context & elem_control )
	{
	  if ( dia_con_pic ) dia_con_pic->Zap();
	  dia_con_pic_elem_n = 0;

	  // pre-create in case its a custom with graphics
	  control_list *cxl = src->get_controls();
	  if (cxl)
	    {
	      control *myctrl = cxl->get_control ( dia_con_n ); // created?
	      if (myctrl == NULL)
		cxl->add_control ( new control (dia_con) );
 
	      myctrl = cxl->get_control ( dia_con_n );
	      if (myctrl)
		{
		  myctrl->get_custom_pictures(); // force creation
		}
	    }
	}
      else
	{
	  if ( dia_pic ) dia_pic->Zap();
	  dia_pic_elem_n = 0;
	}
      read_data = DO_NOTHING; 
    }
  else if ( strcmp ( name, ELEMENT_TAG ) == 0 )
    {
      read_context |= elem_element;
      if ( read_context & elem_control )
	{
	  if ( dia_con_pic_elem )  dia_con_pic_elem->Zap();
	}
      else
	{
	  if ( dia_pic_elem )  dia_pic_elem->Zap();
	}
      read_data = DO_NOTHING; 
    }
  else if ( strcmp ( name, COLOR_TAG ) == 0 ) read_data = ELM_COLOR;
  else if ( strcmp ( name, VISIBLE_TAG ) == 0 ) read_data = ELM_VISIBLE;
  else if ( strcmp ( name, STYLE_TAG ) == 0 ) read_data = ELM_STYLE;
  else if ( strcmp ( name, WIDTH_TAG ) == 0 ) read_data = ELM_WIDTH;
  else if ( strcmp ( name, FILL_TAG ) == 0 ) read_data = ELM_FILL;
  else if ( strcmp ( name, FAMILY_TAG ) == 0 ) read_data = ELM_FAMILY;
  else if ( strcmp ( name, POINTS_TAG ) == 0 ) read_data = ELM_POINTS;
  else if ( strcmp ( name, STRING_TAG ) == 0 ) read_data = ELM_STRING;
  else if ( strcmp ( name, TAG_TAG ) == 0 ) read_data = ELM_TAG;
  else if ( strcmp ( name, ID_TAG ) == 0 ) read_data = CON_ID;
  else if ( strcmp ( name, STRINGS_TAG ) == 0 ) read_data = CON_STRINGS;
  else if ( strcmp ( name, TOOLTIP_TAG ) == 0 ) read_data = CON_TOOLTIP;
  else if ( strcmp ( name, CWIDTH_TAG ) == 0 ) read_data =  CON_CWIDTH;
  //       else if ( strcmp ( name, MIN_TAG ) == 0 ) read_data =  CON_MIN;
  //       else if ( strcmp ( name, MAX_TAG ) == 0 ) read_data = CON_MAX;  
  else if ( strcmp ( name, INSTRUMENT_TAG ) == 0 ) read_data = DIA_INSTRUMENT;
  else if ( strcmp ( name, PINMAP_TAG ) == 0 )  read_data = DIA_PINMAP;
  else if ( strcmp ( name, HISTORY_TAG ) == 0 ) read_data = DIA_HISTORY; 
  else if ( strcmp ( name, REVISION_TAG ) == 0 ) read_data = DIA_REVISION;
  else if ( strcmp ( name, PICTURES_TAG ) == 0 ) read_data = DO_NOTHING;
  else if ( strcmp ( name, CONTROLS_TAG ) == 0 ) read_data = DO_NOTHING;
  else if ( strcmp ( name, ELEMENTS_TAG ) == 0 ) read_data = DO_NOTHING; 
  else if ( strcmp ( name, TYPE_TAG ) == 0 ) 
    {
      if ( read_context & elem_element ) read_data = ELM_TYPE;
      else read_data = CON_TYPE;
    }
  else if ( strcmp ( name, X1_TAG ) == 0 )
    {
      if ( read_context & elem_element ) read_data = ELM_X1;
      else  read_data = CON_X1;
    }
  else if ( strcmp ( name, Y1_TAG ) == 0 ) 
    {
      if ( read_context & elem_element ) read_data = ELM_Y1;
      else  read_data = CON_Y1;
    }
  else if ( strcmp ( name, X2_TAG ) == 0 )
    {
      if ( read_context & elem_element ) read_data = ELM_X2;
      else  read_data = CON_X2;
    }
  else if ( strcmp ( name, Y2_TAG ) == 0 )
    {
      if ( read_context & elem_element ) read_data = ELM_Y2;
      else  read_data = CON_Y2;
    }
  else if ( strcmp ( name, XOFF_TAG ) == 0 ) 
    {
      if ( read_context & elem_element ) read_data = ELM_OFFX;
      else read_data = PIC_OFFX;
    }
  else if ( strcmp ( name, YOFF_TAG ) == 0 )  
    {
      if ( read_context & elem_element ) read_data = ELM_OFFY;
      else read_data = PIC_OFFY;
    }
  else if ( strcmp ( name, NAME_TAG ) == 0 )  
    {
      if ( read_context & elem_picture ) read_data = PIC_NAME;
      else read_data = CON_NAME;
    }
  // fprintf ( stderr, "start_element_tp `%s` context = 0x0%X, data = %d\n", name, read_context, read_data );
}

/** Called when an end element is encountered. See above.
*/
void expat_gdt_parser::OnEndElement(const XML_Char *name )
{
 // fprintf ( stderr, "expat_gdt_parser::OnEndElement( `%s` )\n", name?name:"NULL"  );
  if ( strcmp (name, BLOCKDIAGRAM_TAG ) == 0 )
    {
//       fprintf ( stderr, "end_element_tp blockdiagram [%d]   dc=%d\n", dia_n, dia.GetCount() );
      if ( dia )
	{
	  // dia->DebugDump();
	  src->set_data ( dia ); 
	  src->manifest_controls(); // create the controls and finish up the stuff
         //  XtCallCallbacks ( src->get_canvas(), XmNexposeCallback, NULL );

	///src->output_xml ( stderr , 0 );

 	}
 //wxLogMessage( wxT(" expat_gdt_parser::OnEndElement (%s)  dia = 0x%X src= 0x%X"),  name, dia, src  );
      dia_n++;
      read_context = read_context & ~elem_diagram; // remove 
      read_context = read_context & ~elem_control; // remove 
      read_context = read_context & ~elem_picture; // remove 
      read_context = read_context & ~elem_element; // remove 
    }
  else if ( strcmp (name, CONTROL_TAG ) == 0 ) 
    {
      //  fprintf ( stderr, "end_element_tp control [%d] dcc=%d\n", dia_con_n, dia_con.GetCount() );
     if ( dia_con)
	{	      
	  // dia_con->DebugDump();
	  control_list *cxl = src->get_controls();
	  if (cxl)
	    {
	      control *myctrl = cxl->get_control ( dia_con_n ); // created?
	      if (myctrl)
		myctrl->set_data (dia_con);
	      else //otherwise, make it so! w/o pictures
		cxl->add_control ( new control (dia_con) );
	    }
	  dia_con_n++;
	}
      read_context = read_context & ~elem_control; // remove 
      read_context = read_context & ~elem_picture; // remove 
      read_context = read_context & ~elem_element; // remove 
    }
  else if ( strcmp (name, PICTURE_TAG ) == 0 )
    {
      //  fprintf ( stderr, "end_element_tp dc_picture [%d, %d] dcpc = %d\n", dia_con_pic_n, dia_pic_n, dia_con_pic.GetCount() );
     if (dia_con_pic && (read_context & elem_control) )
	{
	  control_list *cxl = src->get_controls(); // lookup the context
	  if (cxl)
	    {
	      control *cx = cxl->get_control ( dia_con_n ); // current control number
	      if (cx )
		{
		  picture_list *pxl = cx->get_custom_pictures(); // custom content
		  if ( pxl )
		    {
		      dc_picture *px = pxl->get_picture ( dia_con_pic_n );
		      if (px)
			px->set_data( dia_con_pic);
		      else 
			pxl->add_picture( new dc_picture( dia_con_pic) );
		    }
		}
	    }
	  // dia_con_pic->DebugDump();
	  dia_con_pic_n++; // on to next picture
	  dia_con_pic_elem_n = 0; // but reset elem counter
	}
      if (dia_pic && ((read_context & elem_control) == 0 ))
	{
	  // dia_pic->DebugDump();
	  //     fprintf ( stderr, "end_element_tp dc_picture [%d, %d] dpc = %d\n", dia_con_pic_n, dia_pic_n, dia_pic.GetCount() );
	  dc_picture *px = NULL;
	  picture_list *pxl = src->get_pictures();
	  if (pxl)
	    {
	      px = pxl->get_picture( dia_pic_n ); // see if we had to create it already...
	      if ( px )
		px->set_data (dia_pic); // overlay data
	      else // just add it at the end
		pxl->add_picture( new dc_picture(dia_pic) );
	    }
	  dia_pic_n++;
	  dia_pic_elem_n = 0; // reset elem counter
	}
      read_context = read_context & ~elem_picture; // remove 
      read_context = read_context & ~elem_element; // remove 
    }
  else if ( strcmp (name, ELEMENT_TAG ) == 0 )
    {
      //  fprintf ( stderr, "end_element_tp dc_elem [%d, %d] dcpec=%d\n", dia_con_pic_elem_n, dia_pic_elem_n, dia_con_pic_elem.GetCount() );
       if ( dia_con_pic_elem && (read_context & elem_control))
	{
	  control_list *cxl = src->get_controls(); // lookup the context
	  if (cxl)
	    {
	      control *cx = cxl->get_control ( dia_con_n ); // current control number
	      if (cx )
		{
		  picture_list *pxl = cx->get_custom_pictures(); // custom content
		  if ( pxl )
		    {
		      dc_picture *px = pxl->get_picture ( dia_con_pic_n );
		      if (px)
			px->set_data( dia_con_pic);
		      else 
			{
			  pxl->add_picture( new dc_picture( dia_con_pic ) );
			  px = pxl->get_picture ( dia_con_pic_n );
			}
		      if ( px )
			{
			  px->add_elem( new dc_elem (dia_con_pic_elem) );
			}
		    }
		}
	    }
//dia_con_pic_elem->DebugDump();
	  dia_con_pic_elem_n++;
	}
     if (dia_pic_elem && ((read_context & elem_control) == 0 ))
	{
//dia_pic_elem->DebugDump();

	  // check to see if the dc_picture is created before dumping in the dc_elem
	  dc_picture *my_picture = NULL;
	  if (dia_pic)
	    {
	      picture_list *pxl = src->get_pictures();
	      if (pxl)
		{
		  my_picture = pxl->get_picture( dia_pic_n );
		  if ( my_picture == NULL )
		    {
		      pxl->add_picture( new dc_picture(dia_pic) ); // create it
		      my_picture = pxl->get_picture( dia_pic_n ); // and get it
		    }
		}
	    }
	  if (my_picture) // put in elem
	    {
	      my_picture->add_elem( new dc_elem (dia_pic_elem) );
	    }
	      
	  dia_pic_elem_n++;
	}
      read_context = read_context & ~elem_element; // remove 
    }
  else if ( strcmp (name, TYPE_TAG ) == 0 ) read_data = DO_NOTHING; 
  else if ( strcmp (name, VISIBLE_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, COLOR_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, STYLE_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, WIDTH_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, FILL_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, FAMILY_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, POINTS_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, STRING_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, TAG_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, X1_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, Y1_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, X2_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, Y2_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, XOFF_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, YOFF_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, NAME_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, ELEMENTS_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, ID_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, STRING_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, TOOLTIP_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, CWIDTH_TAG ) == 0 )read_data = DO_NOTHING;
  //       else if ( strcmp (name, MIN_TAG ) == 0 )read_data = DO_NOTHING;
  //       else if ( strcmp (name, MAX_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, INSTRUMENT_TAG ) == 0 ) read_data = DO_NOTHING;
  else if ( strcmp (name, PINMAP_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, HISTORY_TAG ) == 0 )read_data = DO_NOTHING;
  else if ( strcmp (name, REVISION_TAG ) == 0 )read_data = DO_NOTHING; 
  else if ( strcmp (name, PICTURES_TAG ) == 0 ) read_data = DO_NOTHING;
  else if ( strcmp (name, CONTROLS_TAG ) == 0 )read_data = DO_NOTHING;
  else read_data = DO_NOTHING; // bad xml...

  SetElement (""); // clear the element name
}

/**  A block of plain text. -- note, it will need white space removed */
void expat_gdt_parser::OnCharacterData(const XML_Char* data, int len ) 
{
  int nn = 0;
  char *tbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
  strncpy (tbuff, data, len); // capture the data
  
  removeWhiteSpace (tbuff); // remove what we dont need ...
  
  if (strlen (tbuff) == 0 ) 
    {
      delete [] tbuff;
      return;
    }
  
// fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` \n", 
//      tbuff?tbuff:"NULL", GetElement().c_str() );
  
  if ( read_context == elem_diagram ) // an element value
    {
        if (dia)
		dia->set_string(  read_data, tbuff );
// fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` insert dia[%d] c=%d rc=%d\n", 
// 	  tbuff?tbuff:"NULL", GetElement().c_str(), read_data, dia.GetCount(), read_context );
    }
  else
  if ( read_context == elem_diagram + elem_picture+ elem_element ) // an element value
    {
       if (dia_pic_elem )
		dia_pic_elem->set_string(  read_data, tbuff );


// fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` insert  dia_pic_elem[%d] c=%d rc=%d\n", 
//	  tbuff?tbuff:"NULL", GetElement().c_str(), read_data,  dia_pic_elem->get_num(), read_context );
    }
  else
  if ( read_context == elem_diagram + elem_picture ) // might be
    {
       if (dia_pic )
		dia_pic->set_string(  read_data,  tbuff  );
// fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` insert dia_pic[%d] c=%d rc=%d\n", 
// 	  tbuff?tbuff:"NULL", GetElement().c_str(), read_data, dia_pic.GetCount(), read_context );
    }
  else
  if ( read_context == elem_diagram + elem_control  ) // should be
    {
       if (dia_con)
		dia_con->set_string(  read_data, tbuff  );
// fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` insert dia_con[%d] c=%d rc=%d\n", 
// 	  tbuff?tbuff:"NULL", GetElement().c_str(), read_data, dia_con.GetCount(), read_context );
    }
  else
  if ( read_context == elem_diagram +elem_picture+elem_control ) // should be
    {
       if (dia_con_pic)
		dia_con_pic->set_string(  read_data,  tbuff  );
// fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` insert dia_con_pic[%d] c=%d rc=%d\n", 
// 	  tbuff?tbuff:"NULL", GetElement().c_str(), read_data, dia_con_pic.GetCount(), read_context );
    }
  else  
  if ( read_context == elem_diagram + elem_picture+ elem_control+ elem_element ) // an element value
    {
      if (dia_con_pic_elem)
	{
	dia_con_pic_elem->set_string(  read_data,  tbuff  );
	//dia_pic_elem->DebugDump();
	}
//  fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` insert dia_con_pic_elem[%d] c=%d rc=%d\n", 
// 	  tbuff?tbuff:"NULL", GetElement().c_str(), read_data, dia_con_pic_elem->get_num(), read_context );
    }
  else  
    {
fprintf ( stderr, "expat_gdt_parser::OnCharacterData( `%s` ) for element `%s` rc=%d is unhandled\n", 
	  tbuff?tbuff:"NULL", GetElement().c_str(), read_context );
    }
  
  delete [] tbuff;
  tbuff = NULL;
}

/** collect the element name for use in OnCharacterData() */
const wxString &expat_gdt_parser::GetElement() const { return m_element; }

/** retrieve the name of the current element name */
void expat_gdt_parser::SetElement( const char *str ) { m_element = str; }
 





 
