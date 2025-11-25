////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright 1989 by LTX/Trillium,           //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// graphics context manager methods  12/20/89 VG
//
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//
// EXPANDED INITIALIZATION TO ALL 8 GC's 7/12/90 jrw
// added stipples and tr_debug support under the UI_SUPPORT label
// BIT_20 for initialization, and BIT_21 for runtime changes 12/4/90 VG
// start program_resource_object retro-fit of colors and fonts
// added bitmap resources 6-28-91 VG
// added Cursors 1-16-93 VG

#ifndef _gcm_enh_hxx_
#include <gcm_enh.hxx>
#endif

Gcm::Gcm() // constructor
   : Planes( 0 ),
     dP( NULL ),
     screen( 0 )
{
   memset( &cmap, 0, sizeof( cmap ));
   memset( GCS, 0, ( sizeof( GC* ) * GCM_MAX_GCS ));
   memset( gc_font, 0, ( sizeof( font_resource* ) * GCM_MAX_FONTS ));
   memset( gc_fontlist, 0, ( sizeof(XmFontList) * GCM_MAX_FONTS )); // init 10-19-00 VG
   memset( gc_color, 0, ( sizeof( color_resource* ) * GCM_MAX_COLORS ));
   memset( gc_bitmap, 0, ( sizeof( bitmap_resource* ) * GCM_MAX_BITMAPS ));
   memset( gcfont_TOC, 0, sizeof( gcfont_TOC ));
   memset( gc_cursor, 0, sizeof( gc_cursor ));

   TR_DEBUG0 ( UI_SUPPORT, BIT_15, 0, "Gcm::Gcm()" );
}

void Gcm::unload_gcm() // free components ( colors,fonts,gcs) of this Gcm
{
    int i = 0;
     TR_DEBUG0 ( UI_SUPPORT, BIT_15, 0, "Gcm::unload_gcm()" );

     for (i=0; i<GCM_MAX_COLORS; i++ )
      if ( gc_color[i] )
      {
        delete gc_color[i];
      }

     for (i=0; i<GCM_MAX_FONTS; i++ )
       {
	 if ( gc_font[i] != NULL )
	   {
	     delete gc_font[i];
	   }
	 if ( gc_fontlist [i] != NULL )
	   {
	     XmFontListFree ( gc_fontlist [i] );
	     gc_fontlist[i] = NULL;
	   }
       }
     for (i=0; i<GCM_MAX_BITMAPS; i++ )
      if ( gc_bitmap[i] != NULL )
      {
        delete gc_bitmap[i];
      }

     for (i=0; i<GCM_MAX_CURSORS; i++ )
      if ( gc_cursor[i] != None )
      {
        XFreeCursor ( dP, gc_cursor[i] );
      }

     for (i=0; i<GCM_MAX_GCS; i++ )
      if ( GCS[i] )
      {
          XFreeGC ( dP, (GC)GCS[i] );
      }
}

GC *Gcm::get_GC ( int wanted_gc )
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_GC (%d)",  wanted_gc );

  if ( wanted_gc >= 0 &&  wanted_gc < GCM_MAX_GCS )
   return ( GCS[wanted_gc]);
  else
   return ( NULL );
}

font_resource *Gcm::get_font_resource( int wanted_font )    // new access methods
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_font_resource(%d)", wanted_font );
  if ( wanted_font >=0 &&  wanted_font < GCM_MAX_FONTS )
   return ( gc_font[wanted_font] );
  else
   return ( NULL );
}

color_resource *Gcm::get_color_resource( int wanted_color )
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_color_resource(%d)", wanted_color );
  if ( wanted_color >=0 &&  wanted_color < GCM_MAX_COLORS )
   return ( gc_color[wanted_color] );
  else
   return ( NULL );
}


void Gcm::color_init ()  // this is what we do when we find Planes > 1 ( color ! )
{  // NOTE: what color_lut these are initialized does not matter since they will be redefined by the objects that use them.

    TR_DEBUG0 ( UI_SUPPORT, BIT_15, 0, "Gcm::color_init()" );
    init_color( GCM_BLACK, get_display(), get_cmap(), "black", "gcmBlack", "Gcm", GCM_BLACK );
    init_color( GCM_WHITE, get_display(), get_cmap(), "white", "gcmWhite", "Gcm", GCM_WHITE );

    if ( GCS[GCM_0] ) XSetState ( dP, (GC)GCS[GCM_0], get_color(4), get_color(3), GXcopy, get_color(4)^get_color(3) );
    if ( GCS[GCM_1] ) XSetState ( dP, (GC)GCS[GCM_1], get_color(1), get_color(0), GXcopy, AllPlanes );
    if ( GCS[GCM_2] ) XSetState ( dP, (GC)GCS[GCM_2], get_color(1), get_color(0), GXcopy, AllPlanes );
    if ( GCS[GCM_3] ) XSetState ( dP, (GC)GCS[GCM_3], get_color(1), get_color(0), GXcopy, AllPlanes );
    if ( GCS[GCM_4] ) XSetState ( dP, (GC)GCS[GCM_4], get_color(1), get_color(0), GXcopy, AllPlanes );
    if ( GCS[GCM_5] ) XSetState ( dP, (GC)GCS[GCM_5], get_color(1), get_color(0), GXxor,  AllPlanes );
    if ( GCS[GCM_6] ) XSetState ( dP, (GC)GCS[GCM_6], get_color(1), get_color(0), GXcopy, AllPlanes );
    if ( GCS[GCM_7] ) XSetState ( dP, (GC)GCS[GCM_7], get_color(1), get_color(0), GXcopy, AllPlanes );

    for (int i = 0; i < GCM_MAX_GCS; i++)
     if ( GCS[i] ) XSetFillStyle ( dP, (GC)GCS[i], FillSolid );
}

void Gcm::mono_init ()  // this is what we do when we find Planes == 1
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_15, 0, "Gcm::mono_init()" );

   init_color( GCM_BLACK, get_display(), get_cmap(),
    "black", "gcmBlack", "Gcm", GCM_BLACK );

   init_color( GCM_WHITE, get_display(), get_cmap(),
    "white", "gcmWhite", "Gcm", GCM_WHITE );

   for (int i = 0; i < GCM_MAX_GCS; i++)
   if ( GCS[i] )
   {
      XSetState ( dP, (GC)GCS[i],
	get_color(GCM_WHITE),
	get_color(GCM_BLACK),
	GXcopy, get_color(GCM_WHITE)^get_color(GCM_BLACK) );
      XSetFillStyle ( dP, (GC)GCS[i], FillSolid );
   }

    if ( GCS[5] )
    {
      XSetState ( dP, (GC)GCS[5],
        get_color(GCM_WHITE),
        get_color(GCM_BLACK),
        GXxor,
        get_color(GCM_WHITE)^get_color(GCM_BLACK)  );
      XSetFillStyle ( dP, (GC)GCS[5], FillSolid );
    }
}

int Gcm::init_color (
 int index,                             // which location
 Display*  displayP,                    // display_pointer
 Colormap  local_cmap,                  // a colormap
 const char      *named_color,                // what you want
 const char      *xdef_name,                  // what to search for
 const char      * FOR_DEBUG( tool_name ),    // what tool
 int       mono_color                   // what mono color should it be ( GCM_WHITE | GCM_BLACK )
)
{
  static int seen_this = 0;
  TR_DEBUG7 ( UI_SUPPORT, BIT_15, 0, "Gcm::init_color( %d, %X, %X, %s, %s, %s, %d)",
	      index, displayP, local_cmap,
	      EV_NS(named_color), EV_NS(xdef_name), EV_NS(tool_name), mono_color );

  int ret = seen_this;

  if ( index >=0 && index < GCM_MAX_COLORS )
  {
     if ( gc_color[index] == NULL )  // create color_resource and initialize it
     {
        gc_color[index] = new color_resource ( GCM_COLOR, xdef_name, named_color, named_color );
        if ( gc_color[index] )
        {
           gc_color[index]->SetGcmIndex(index);
           if(! gc_color[index]->initialize ( displayP, local_cmap, mono_color ) )   // additional initialization
	   {
		if (!seen_this) { seen_this = 1; return 0; }
		//	else fprintf(stderr,"Error allocating color %s\n",EV_NS(xdef_name));
		// Hey, lets NOT write out to stderr...
	   }
        }
     }
     return 1;
  }   // else index range error
  return ( 0 );
}

// initialize the common set of cell colors
// BB 11/96
void Gcm::init_tool_colors(
	const char      *tool_name    // what tool
)
{
  init_color( GCM_CELL_FG, get_display(), get_cmap(),
	      "black", "cellForeground", tool_name, GCM_BLACK );
  init_color( GCM_CELL_BORDER, get_display(), get_cmap(),
	      "black", "cellBorder", tool_name, GCM_BLACK );
  init_color( GCM_CELL_TITLE, get_display(), get_cmap(),
	      "#DDFFDD", "cellTitle", tool_name, GCM_BLACK );
  init_color( GCM_CELL_READONLY, get_display(), get_cmap(),
	      "#EEEEEE", "cellReadOnly", tool_name, GCM_BLACK );
  init_color( GCM_CELL_SELECT, get_display(), get_cmap(),
	      "#F3E4C5", "cellSelect", tool_name, GCM_BLACK );
  init_color( GCM_CELL_ERROR, get_display(), get_cmap(),
	      "#FFD4D4", "cellError", tool_name, GCM_BLACK );
  init_color( GCM_CELL_HEADER, get_display(), get_cmap(),
	      "#DBECFC", "headingBackground", tool_name, GCM_BLACK ); // was cellHeader
  init_color( TOP_SHADOW, get_display(), get_cmap(),
	      "white", "topShadow", tool_name, GCM_WHITE );
  init_color( BOTTOM_SHADOW, get_display(), get_cmap(),
	      "black", "bottomShadow", tool_name, GCM_BLACK );
}

void Gcm::init_bin_colors( int start_index, const char *tool_name )
{
  init_color( start_index++, get_display(), get_cmap(), "#00FF00", "binColor0", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#FFFF00", "binColor1", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#FF0000", "binColor2", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#0000FF", "binColor3", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#B9B200", "binColor4", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#B6273A", "binColor5", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#1F4987", "binColor6", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#009300", "binColor7", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#FF00B6", "binColor8", tool_name, GCM_WHITE );
  init_color( start_index++, get_display(), get_cmap(), "#3A97C1", "binColor9", tool_name, GCM_WHITE );
}

signed int Gcm::get_color ( int which_index ) // new access method
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_color(%d)", which_index );
   if ( which_index >=0 && which_index < GCM_MAX_COLORS )
   {
     if ( gc_color[which_index] != NULL )  // create color_resource and initialize it
        return ( gc_color[which_index]->GetValue() );
   }
   return (0); // fallthru error
}

int Gcm::init_font
(
   int index,                          // which location
   Display*  displayP,                 // display_pointer
   const char      *named_font,              // what you want
   const char      *xdef_name,               // what to search for
   const char      * FOR_DEBUG( tool_name )  // what tool
)
{
   TR_DEBUG5 ( UI_SUPPORT, BIT_15, 0, "Gcm::init_font( %d, %X, %s, %s, %s)",
       index, displayP, EV_NS(named_font),  EV_NS(xdef_name),  EV_NS(tool_name) );

  if ( index >=0 && index < GCM_MAX_FONTS )
  {
     if ( gc_font[index] == NULL )  // create font_resource and initialize it
     {
        gc_font[index] = new font_resource ( GCM_FONT, xdef_name, named_font, named_font );
        if ( gc_font[index] )
        {
           gc_font[index]->SetGcmIndex(index);
           return ( gc_font[index]->initialize ( displayP ) );   // additional initialization
        }
     }
  }   // else index range error
  return ( False );
}

// init the common tool fonts		-BB 11/96
void Gcm::init_tool_fonts( const char *tool_name )
{
  init_font ( GCM_XDEF_FONT, get_display(),
	      "variable", "xdefFont", tool_name );
  init_font ( GCM_CELL_FONT, get_display(),
	      "variable", "cellFont", tool_name );
  init_font ( GCM_TITLE_FONT, get_display(),
	      "variable", "titleFont", tool_name );
  init_font ( GCM_TEXT_FONT, get_display(),
	      "variable", "textFont", tool_name );
}


int Gcm::init_standard_cursor  // creates a cursor  1-16-93
(
     int index,                        // which location
     Display*  FOR_DEBUG( displayP ),  // display_pointer
     Window    FOR_DEBUG( Swid ),      // any valid window ID
     unsigned int shape                // from file X11/cursorfont.h
)
{
   TR_DEBUG4 ( UI_SUPPORT, BIT_15, 0, "Gcm::init_standard_cursor( %d, %X, %X, %d)",
       index, displayP, Swid, shape );

   if ( index >= GCM_CURSOR_0 && index < GCM_MAX_CURSORS ) // qualify it for entry
   {
       if ( gc_cursor[index] != None ) // If cursor exists, dump it !
          XFreeCursor ( dP,  gc_cursor[index] );
       gc_cursor[index] = XCreateFontCursor( dP, shape );  // new cursor
       return ( True );
   } else
   return ( False );
}

void Gcm::init_gc  // creates and initializes a GC
(
     int which,                // which slot to alocate 0-5 or -1 for all GCs.
     signed int window_id,           // any (sub)window id
     int font_number,          // default font number ( 0 - GCM_MAX_FONTS )
     int gfx_expose            // 0 = no, !0 = get graphics_expose events
)
{
   TR_DEBUG4 ( UI_SUPPORT, BIT_15, 0, "Gcm::init_gc(%d, %X, %d, %d)",
       which, window_id, font_number, gfx_expose );

   if ( which == -1 )
   {
      for (int i=0; i < GCM_MAX_GCS; i++ )
      {
	  GCS[i] = (GC*) XCreateGC ( dP, window_id, 0, NULL );
	  change_font_in_gc ( font_number, i );
	  if ( gfx_expose != 0 ) XSetGraphicsExposures ( dP, (GC)GCS[i], True );
	  if ( GCS[GCM_5] ) // LTXtr14224, phase initialization 1-16-97 VG
	    {
	     XSetState ( dP, (GC)GCS[GCM_5], get_color(0), get_color(1), GXxor, AllPlanes );
	     XSetForeground ( dP, (GC)GCS[GCM_5], get_color(1) ); // default 1-19-98 VG
	    }
      }
   }
   else
   {
     if ( which > GCM_MAX_GCS ) return;
     GCS[which] = (GC*) XCreateGC ( dP, window_id, 0, NULL );
     change_font_in_gc ( font_number, which );
     if ( gfx_expose != 0 )
	 XSetGraphicsExposures ( dP, (GC)GCS[which], True );
   }
}

void Gcm::change_font_in_gc ( int which_font, int which_gc )
{
  GC targetGC = None;
  XFontStruct *targetFont = NULL;
  char buffer [132];
  TR_DEBUG2 ( UI_SUPPORT, BIT_15, 0, "Gcm::change_font_in_gc(%d, %d)", which_font, which_gc );

  if ( ( which_font >= 0 ) && ( which_font < GCM_MAX_FONTS ))
    targetFont = gc_font[which_font]->GetFont();
   else
    {
     sprintf ( buffer, "The requested font index %d, is outside", which_font );
     tr_error_handler(ADVISORY,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, buffer,
      "of the valid range in the Gcm object (0 - GCM_MAX_FONTS), no action taken.");
   }
 if (( which_gc  >= 0 ) && ( which_gc < GCM_MAX_GCS ))
    targetGC = (GC)GCS[which_gc];
   else
   {
     sprintf ( buffer, "The requested gc index %d, is outside", which_gc );
     tr_error_handler(ADVISORY,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, buffer,
      "of the valid range in the Gcm object (0 - GCM_MAX_GCS), no action taken.");
   }

  if (( targetGC ) && ( targetFont ))
  {
      TR_DEBUG2 ( UI_SUPPORT, BIT_15, 0, "Gcm::change_font_in_gc() %X, %X", targetGC, targetFont );
      gcfont_TOC[which_gc] = which_font;   // font table of contents
      XSetFont ( dP, targetGC, targetFont->fid );
  }
  else
  {
    if ( targetGC )
    {
       tr_error_handler(ADVISORY,UI_SUPPORT,TR,"ERROR_1_STR",0,__FILE__,__LINE__,
         "The Gcm object attempted to assign an unallocated font to a GC, no action taken.");
    }
    else
    {
       tr_error_handler(ADVISORY,UI_SUPPORT,TR,"ERROR_1_STR",0,__FILE__,__LINE__,
         "The Gcm object attempted to assign a font to an unallocated GC, no action taken.");
    }
  }
}

int Gcm::change_color  // changes a color at a specific index
(
  int which_color,
  char *new_color
)
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_15, 0, "Gcm::change_color(%d, %s)", which_color, EV_NS(new_color) );
  if ( which_color >=0 && which_color < GCM_MAX_COLORS )
     if ( gc_color[which_color] != NULL )  // create color_resource and initialize it
        return ( gc_color[which_color]->SetCurrentValue ( new_color ) );
  return ( False );
}

XFontStruct *Gcm::get_font ( int which_font ) // new access method 6-12-91 VG
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_font(%d)", which_font );

   if ( which_font >=0 && which_font < GCM_MAX_FONTS )
   {
      if ( gc_font[which_font] != NULL )  // create color_resource and initialize it
      {
        return ( gc_font[which_font]->GetFont() );
      }
   }
   else
   {
    char buffer[132];
     sprintf ( buffer, "The requested font index %d, is outside", which_font );
     tr_error_handler(ADVISORY,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, buffer,
      "of the valid range in the Gcm object(0 - GCM_MAX_FONTS), no action taken.");
   }

   return ( NULL );  // nobody home
}


void Gcm::scan_Xdefaults    // next generation scanner
(
   const char *tool_name          // what tool is calling this method.
)
{
  int i = 0;
  char *option = NULL;

  TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::scan_Xdefaults(%s)", EV_NS(tool_name) );

   for (i=0; i<GCM_MAX_COLORS; i++)
   {
      if ( gc_color[i] != NULL )
      {
          option = gc_color[i]->ProcessXdefaults( dP, tool_name );  // check X resource database
          if ( option )
            gc_color[i]->SetCurrentValue( option ); // capture xdefault value
      }
   }

   for (i=0; i<GCM_MAX_FONTS; i++)
   {
      if ( gc_font[i] != NULL )
      {
          option = gc_font[i]->ProcessXdefaults( dP, tool_name );  // check X resource database
          if ( option )
            gc_font[i]->SetCurrentValue( option ); // capture xdefault value
      }
   }

   for (i=0; i<GCM_MAX_BITMAPS; i++)
   {
      if ( gc_bitmap[i] != NULL )
      {
          option = gc_bitmap[i]->ProcessXdefaults( dP, tool_name );  // check X resource database
          if ( option )
            gc_bitmap[i]->SetCurrentValue( option ); // capture xdefault value
      }
   }
}

int Gcm::get_font_height ( int which_font )  // returns font height in pixels
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_font_height(%d)", which_font );
   if ( which_font >=0 && which_font < GCM_MAX_FONTS )
   {
      if ( gc_font[which_font] != NULL )  // create color_resource and initialize it
        return ( gc_font[which_font]->GetFontHeight() );
   }
   return ( 0 );  // nobody home
}

int Gcm::get_font_descent ( int which_font )  // returns font descent in pixels
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_font_descent(%d)", which_font );
   if ( which_font >=0 && which_font < GCM_MAX_FONTS )
   {
      if ( gc_font[which_font] != NULL )  // create color_resource and initialize it
        return ( gc_font[which_font]->GetFontDecent() );
   }
   return ( 0 );  // nobody home
}

Pixmap Gcm::get_bitmap
(
  int which_bitmap
)
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_15, 0, "Gcm::get_bitmap(%d)", which_bitmap );
  if ( which_bitmap >=0 && which_bitmap < GCM_MAX_BITMAPS )
     if ( gc_bitmap[which_bitmap] != NULL )  // create bitmap_resource and initialize it
        return ( (Pixmap)gc_bitmap[which_bitmap]->GetValue() );
  return ( None );
}


void Gcm::change_window_cursor ( Window window_id, int gcm_cursor_number ) // cursor methods  1-16-93 VG
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_15, 0, "Gcm::change_window_cursor ( window = 0x%X, cursor =%d )",
     window_id, gcm_cursor_number );
  if ( gcm_cursor_number >=GCM_CURSOR_0 && gcm_cursor_number < GCM_MAX_CURSORS )
  {
     if ( gc_cursor[gcm_cursor_number] != None )  // make sure the one we are going to install exists.
     {
        XUndefineCursor( dP, window_id );   // remove old cursor
        XDefineCursor( dP, window_id, gc_cursor[gcm_cursor_number] );  // install new
     }
  }
}
