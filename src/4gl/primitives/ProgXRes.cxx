////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1991 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:  ProgXRes.cxx, X program resource objects                             //
//                                                                                //
//  Created:  Val Greene, June 13, 1991                                           //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   6/28/91   VG    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// the x compatible program resource objects
// 6-13-91 VG               
//

#include "ProgRes.hxx"

         /////////////////////////////////////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
////////////////////////////      COLOR  RESOURCE       //////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////

// seek close color. Heres the scenerio : you have up every damn color
// hungry app in the world, then you bring up enVision. Bam, youre out of colors,
// the errorTool is in your face, and it wont get out. So now what we are gonna
// do is search the color map for a reasonably close match to the color request,
// then alloc that!  1-23-98 VG, happy birthday Roger.
signed int giveup_alloc_close ( Display *dpy, Colormap cmap, XColor target )
{
  static signed int pass = 0;
  int ii = 0, rx = 0;
  const int ncolors = 255;
  unsigned short tolerence = (unsigned short)(0xffff * 0.09 );
  XColor tcolor = { 0, 0, 0, 0, '\0', '\0' };
  XColor colors[ncolors];                         // make'm
  char new_color[40];
  
  TR_DEBUG3( UI_SUPPORT, BIT_12, 0, "giveup_alloc_close ( color target = %04X4%04X4%04X )",
	     target.red, target.green, target.blue );
  
  for (ii=0; ii<ncolors; ii++) colors[ii].pixel = ii;   // prime'm
  XQueryColors(dpy, cmap, colors, ncolors );            // get'm
  for (ii=0; ii<ncolors; ii++) colors[ii].pad = 0;      // condition'm
  
  // now seek the closest color
  
  // do 1 pass with tight tolerences (9%), we might get lucky :)
  for ( ii=0; ii<128; ii++) // start at beginning AND middle ...
    {
      pass = ii;
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue; 
	  rx = XAllocColor (  dpy, cmap, &tcolor ); 
	  if ( rx != 0 )
	    {
	      TR_DEBUG1( UI_SUPPORT, BIT_12, 0, "giveup_alloc_close() t1>>> got cell %d",  tcolor.pixel );	
	      return ( tcolor.pixel );
	    }
	  else colors[pass].pad = 0xff; // tag as unusable
	}
      pass = ii+127;
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue; 
	  rx = XAllocColor ( dpy, cmap, &tcolor ); 
	  if ( rx != 0 )
	    {
	      TR_DEBUG1( UI_SUPPORT, BIT_12, 0, "giveup_alloc_close() t1>>> got cell %d",  tcolor.pixel );	
	      return ( tcolor.pixel );
	    }
	  else colors[pass].pad = 0xff; // tag as unusable
	}
    }
  
  tolerence = (unsigned short)(0xffff * 0.25 ); //loosen tolerences (25%) do it again
  for ( ii=0; ii<128; ii++) // start at beginning and middle ...
    {
      pass = ii;
      if ( colors[pass].pad == 0 ) // assume these are private color cells, unshareable
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue; 
	  rx = XAllocColor (  dpy, cmap, &tcolor ); 
	  if ( rx != 0 )
	    {
	      TR_DEBUG1( UI_SUPPORT, BIT_12, 0, "giveup_alloc_close() t2>>> got cell %d",  tcolor.pixel );	
	      return ( tcolor.pixel );
	    }
	}
      pass = ii+127;
      if ( colors[pass].pad == 0 )// assume these are private color cells, unshareable
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue; 
	  rx = XAllocColor (  dpy, cmap, &tcolor ); 
	  if ( rx != 0 )
	    {
	      TR_DEBUG1( UI_SUPPORT, BIT_12, 0, "giveup_alloc_close () t2>>> got cell %d",  tcolor.pixel );	
	      return ( tcolor.pixel );
	    }
	}
    }
  
  sprintf ( new_color, "#%04X%04X%04X", colors[pass].red, colors[pass].green, colors[pass].blue );
  XParseColor( dpy, cmap, new_color, &tcolor ); // re-ask for it
  TR_DEBUG2( UI_SUPPORT, BIT_12, 0, "giveup_alloc_close FAILED returning %s in cell %d", new_color, tcolor.pixel );
  pass = tcolor.pixel;
  return ( pass );
}


color_resource::color_resource ( int resource_type, // set resource type ?
          const char *XdefaultString,  // set xdefault resource match string
          const char *DefaultString,   // otherwise default value
          const char *CurrentString    // the objects current value.
          ) : base_program_resource_object( resource_type, XdefaultString,
                  DefaultString, CurrentString  )
{
           SetType ( PRO_COLOR_CLASS );
           dp = NULL;
           actual_color = -1;
           black_white_mode = -1;
           Gcm_index = -1;
}


int color_resource::UpdateData()      // update data in derived class
{                        // this is done after the string is changed
  XColor colorc;   // for local color allocation 
  memset( &colorc, 0, sizeof( colorc ));
  
  TR_DEBUG1( UI_SUPPORT, BIT_12, 0, "color_resource::UpdateData() dp = %X", dp );
  
  if ( dp == NULL )
    {
      return ( False );
    }
  
  if ( GetCurrentValue() != NULL )
    {
      if ( actual_color >= 0 ) release_color();  // deallocs x color from cmap.
      
      if ( XParseColor( dp, cmap, GetCurrentValue(), &colorc ) == 0 )
	{
//           tr_error_handler( ADVISORY,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, // downgraded 7-3-95 VG
// 			    GetCurrentValue(), "Can not be parsed, color not changed (Color Map full ?)." );
//   	      return ( False );
	  actual_color =  giveup_alloc_close (  dp, cmap, colorc ); // 1-23-98 VG
	  return ( True );
	} 
      else 
	{
	  if ( XAllocColor( dp, cmap, &colorc ) == 0 ) 
	    {
	      
// 	      tr_error_handler( ADVISORY,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, // downgraded 7-3-95 VG
// 				GetCurrentValue(), "can not be allocated, color not changed (Color Map full ?)." );
// 	      return ( False );
	      actual_color =  giveup_alloc_close (  dp, cmap, colorc ); // 1-23-98 VG
	      return ( True );
	    }
	  else
	    {
	      TR_DEBUG2( UI_SUPPORT, BIT_12, 0, "color_resource::UpdateData() old color = %d, actual_color = %d",
			 actual_color, colorc.pixel );
	      actual_color = colorc.pixel;
	      return ( True );
	    }
	}  
    } 
  
  //   if ( app_update ) (*app_update)();        // function pointer for application update
  return ( False );
}

int color_resource::initialize ( Display *display, Colormap colormap, int mono_preference )   // additional initialization
{
  TR_DEBUG3 ( UI_SUPPORT, BIT_12, 0, "color_resource::initialize ( %X, %X, %d)",
      display, colormap, mono_preference  );
  dp = display;
  cmap = colormap;
  black_white_mode = mono_preference;   // error ! default return = black
  return ( UpdateData() );
}

void color_resource::release_color()  // deallocs x color from cmap.
{                                 
  unsigned long pixels[2];

   TR_DEBUG1( UI_SUPPORT, BIT_12, 0, "color_resource::release_color() index = %d", actual_color );

   if ( dp == NULL ) return;        

   if ( actual_color > -1 )  // 0, 1 are black and white, dont free them !?
   {                      
     //  if is it mono, you can deallocate colors
     if ( XDisplayPlanes ( dp, DefaultScreen(dp) ) > 1 )
     {
        pixels[0] = actual_color;                // assign color to array
        XFreeColors ( dp, cmap, pixels, 1, 0 );  // dump colors
        actual_color = -1;                       // make invalid
     }
   }
}

signed int color_resource::GetValue() // returns current int value, if invalid, it returns the specified
{                               // mono preference color until a real color is able to be installed.
   TR_DEBUG1 ( UI_SUPPORT, BIT_12, 0, "color_resource::GetValue() = %d", actual_color );
   if ( actual_color == -1 ) return ( black_white_mode );  // dont let errors take you down !
   else return ( actual_color );
}
void color_resource::SetGcmIndex( int value )
{ 
   TR_DEBUG1 ( UI_SUPPORT, BIT_12, 0, "color_resource::SetGcmIndex(%d)", value );
   Gcm_index = value;
}

         /////////////////////////////////////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
////////////////////////////         FONT RESOURCE      //////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////

font_resource::font_resource ( int resource_type, // set resource type ?
          const char *XdefaultString,  // set xdefault resource match string
          const char *DefaultString,   // otherwise default value
          const char *CurrentString    // the objects current value.
          ) : base_program_resource_object( resource_type,
                  XdefaultString, DefaultString, CurrentString  )
{
          SetType ( PRO_FONT_CLASS );
          dp = NULL;
          actual_font = NULL;
          font_height = 0;
          font_decent = 0;
          total_height = 0;
          Gcm_index = -1;
}


void font_resource::SetGcmIndex( int value )
{ 
   TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::SetGcmIndex(%d)", value );
   Gcm_index = value;
}

int  font_resource::GetGcmIndex()
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetGcmIndex() = %d", Gcm_index );
   return ( Gcm_index );
}

XFontStruct* font_resource::GetFont() // returns actual font 
{                  
  if ( actual_font )
  {
     TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetFont() = %X", actual_font  );
     return ( actual_font );
  }
  else 
  {
    TR_DEBUG0 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetFont() = No Font initialized" );
     return ( NULL );
  }
}

int font_resource::GetFontHeight() 
{
  if ( actual_font )
  {
    TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetFontHeight() = %d", font_height  );
    return ( font_height );
  }
  else 
  {
    TR_DEBUG0 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetFontHeight() = No Font initialized" );
    return ( -1 );
  }
}

int font_resource::GetFontDecent()
{
  if ( actual_font )
  {
     TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetFontDecent() = %d", font_decent  );
     return ( font_decent  );
  }
  else 
  {
    TR_DEBUG0 ( UI_SUPPORT, BIT_13, 0, "font_resource::GetFontDecent() = No Font initialized" );
    return ( -1 );
  }
}

int font_resource::initialize ( Display *display )   // additional initialization
{ 
    TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::initialize (%X)", display );
    dp = display;
    return ( UpdateData() );
}

int font_resource::UpdateData()      // update data in derived class
{                 
    XFontStruct* loader_font = NULL;  // font to load
    XCharStruct d;
    int a = 0,b = 0,c = 0;

    TR_DEBUG1 ( UI_SUPPORT, BIT_12, 0, "font_resource::UpdateData() dp = %X", dp );

    if ( dp == NULL ) return ( False );  // is no display bail.

    if ( GetCurrentValue() == NULL ) // nothing specified, load fixed
    {                                // should we do this or just return ?
       SetCurrentValue ( "fixed" );  // recurse this mother ...
       TR_DEBUG0( UI_SUPPORT, BIT_12, 0, 
        "font_resource::UpdateData() current value == NULL, setting fixed as font name "  );
       return ( False );
    } 

    // attempt to load in current value name
    loader_font = XLoadQueryFont ( dp,  GetCurrentValue() );

    if ( loader_font )  // we can, and did load this font.
    { 
       if ( actual_font != NULL ) release_font();  // dump old font if it exists
       TR_DEBUG1( UI_SUPPORT, BIT_12, 0, 
        "font_resource::UpdateData() releasing current font to load %s", GetCurrentValue()  );
       actual_font = loader_font;                  // transfer loaded font to actual font
    }
    else // we can not process this font
    {
       tr_error_handler(EVERROR,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, 
           GetCurrentValue(), "can not be allocated, attempting to load fixed font" );
       if ( actual_font == NULL )
           actual_font = XLoadQueryFont ( dp, "fixed" ); // attempt to load in a "standard" font 
       if ( actual_font ) // fill up other important fields, for whatever font we got
       {
          XTextExtents( actual_font, "Mj", 2, &a, &b, &c, &d );    
          font_height = b;
          font_decent = c; 
          total_height = b+c;
          TR_DEBUG1( UI_SUPPORT, BIT_12, 0, 
           "font_resource::UpdateData() loaded %s, got stats, returning", GetCurrentValue() );
          return ( False );  // set load status to false
       }  
       return ( False );  // set load status to false
    } 

    if ( actual_font ) // fill up other important fields, for whatever font we got
    {
       XTextExtents( actual_font, "Mj", 2, &a, &b, &c, &d );    
       font_height = b;
       font_decent = c; 
       total_height = b+c;
       TR_DEBUG1( UI_SUPPORT, BIT_12, 0, 
         "font_resource::UpdateData() loaded %s, got stats, returning", GetCurrentValue() );
       return ( True );                            // set load status to true
    }  

//    if ( app_update ) (*app_update)();        // function pointer for application update

    return ( False );
}

void font_resource::release_font() // deallocs x font
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_13, 0, "font_resource::release_font() dp = %X", dp );
   if ( dp == NULL ) return;
   if ( actual_font != NULL ) XFreeFont ( dp, actual_font );
   actual_font = NULL;
   font_height = -1;
   font_decent = -1; 
   total_height = -1;
}


         /////////////////////////////////////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
////////////////////////////      BITMAP  RESOURCE       //////////////////////////////////////////
    ///////////////////////////      6-28-91         /////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////

bitmap_resource::bitmap_resource ( int resource_type, // set resource type ?
                char *XdefaultString,  // set xdefault resource match string
                char *DefaultString,   // otherwise default value
                char *CurrentString    // the objects current value.
          ) : base_program_resource_object( resource_type,
                   XdefaultString, DefaultString, CurrentString  )
{
           SetType ( PRO_BITMAP_CLASS );
           actual_bitmap = None;
           dp = NULL;
           wn = None;
           Gcm_index = -1;
           actual_width = 0;
           actual_height = 0;
}


Pixmap bitmap_resource::GetValue()
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_14, 0, "bitmap_resource::GetValue() = %X", actual_bitmap );
   return ( actual_bitmap );
}

int bitmap_resource::UpdateData()  // update data in derived class
{                                  // this is done after the string is changed
   int status = 0;
   int hx = 0, hy = 0;

   TR_DEBUG0 ( UI_SUPPORT, BIT_14, 0, "bitmap_resource::UpdateData()" );

   if ( (dp == NULL) || (wn == None) )
   {
      return ( False );
   }

   if ( GetCurrentValue() != NULL )  // attempt to load bitmap
   {
      status = XReadBitmapFile ( dp, wn, GetCurrentValue(),
        &actual_width, &actual_height, &actual_bitmap, &hx, &hy );

      if ( status != BitmapSuccess ) return ( False );
        else return ( True );
   }

//   if ( app_update ) (*app_update)();        // function pointer for application update

   return ( False );
}

void bitmap_resource::release_bitmap()     
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_14, 0, "bitmap_resource::release_bitmap()" );
  if ( dp )
   if ( actual_bitmap )
   {
     XFreePixmap ( dp, actual_bitmap );
     actual_bitmap = None;
     actual_width = 0;
     actual_height = 0; 
   } 
}
