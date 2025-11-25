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
//  viewport operations 11/13/89 VG
//  protected setLimits workspace max values 2/28/90 VG 
//  setViewportOrigin changed to allow -1 for no change of origin 4/6/90 VG
//  added clearWindow method 3/16/93 VG
//  7-31-93 VG added dCOORD for upcoming projects
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//
// static char *SCCS = "@(#) 9/20/93 8.3 coord.cxx";

#ifndef X_UTILITY_HXX
#include  <x_utility.hxx> 
#endif
#include <signal.h>
#include <stdlib.h>
#include <cstdint>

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
//  Module:  ProgRes.cxx, Program resource objects                                //
//                                                                                //
//  Created:  Val Greene, May 28, 1991                                            //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   5/28/91   VG    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// The Base class and simple data type program resource objects.
// 5-28-91 VG               

void base_program_resource_object::SetType ( int resource_type )
{
    program_resource_type = resource_type;
}

int  base_program_resource_object::GetType () 
{
    return program_resource_type;
}                              

void base_program_resource_object::SetXdefaultString ( const char *string )
{ 
    int len = 0;
    const char *real_value = NULL;
    
    if ( string != NULL )
        if ( strlen ( string ) > 0 )
        {
            real_value = string; // these are the only conditions which transfer the string
            len = strlen ( real_value ); 
        }
    
    if ( real_value == NULL )  // clear out string value
    {
        if ( xdefault_string ) 
            free ( xdefault_string ); 
        xdefault_string = NULL; 
    }
    else // we just want to change it ...
    {
        if ( xdefault_string == NULL ) // no value currently...
        {
            xdefault_string = (char*)malloc ( len + 1  );
            if ( xdefault_string ) 
                strcpy ( xdefault_string, real_value );
        } 
        else // attempt to realloc ...
        {
            xdefault_string = (char*) realloc ( xdefault_string, len+1 );
            if ( xdefault_string ) 
                strcpy ( xdefault_string, real_value );
        }
    }
}

char *base_program_resource_object::GetXdefaultString ()             
{ 
    return ( xdefault_string );
}                            

void base_program_resource_object::SetDefaultValue( const char *string )
{ 
    int len = 0;
    const char *real_value = NULL;
    
    
    if ( string != NULL )
        if ( strlen ( string ) > 0 )
        {
            real_value = string; // these are the only conditions which transfer the string
            len = strlen ( real_value ); 
        }
    
    if ( real_value == NULL )  // clear out string value
    {
        if ( default_value ) 
            free ( default_value ); 
        default_value = NULL; 
    }
    else // we just want to change it ...
    {
        if ( default_value == NULL ) // no value currently...
        {
            default_value = (char*)malloc ( len + 1  );
            if ( default_value ) 
                strcpy ( default_value, real_value );
        } 
        else // attempt to realloc ...
        {
            default_value = (char*) realloc ( default_value, len+1 );
            if ( default_value ) 
                strcpy ( default_value, real_value );
        }
    }
}

char *base_program_resource_object::GetDefaultValue ()               
{
    return ( default_value );
}

int base_program_resource_object::SetCurrentValue( const char *string )
{ 
    int len = 0;
    const char *real_value = NULL;
    
    if ( string != NULL )
        if ( strlen ( string ) > 0 )
        {
            real_value = string; // these are the only conditions which transfer the string
            len = strlen ( real_value ); 
        }
    
    if ( real_value == NULL )  // clear out string value
    {
        if ( current_value ) 
            free ( current_value ); 
        current_value = NULL; 
    }
    else // we just want to change it ...
    {
        if ( current_value == NULL ) // no value currently...
        {
            current_value = (char*)malloc ( len + 1  );
            if ( current_value ) 
                strcpy ( current_value, real_value );
        } 
        else // attempt to realloc ...
        {
            current_value = (char*) realloc ( current_value, len+1 );
            if ( current_value ) 
                strcpy ( current_value, real_value );
        }
    }
    
    set_value_delta (False); // 6-8-92 VG
    
    if ( UpdateData() ) return (True);
    else
        return ( False );  // update internal data structures.
}

char *base_program_resource_object::GetCurrentValue ()              
{
    return ( current_value );
}

char *base_program_resource_object::ProcessXdefaults( Display *dP, const char* program_name )  // check X resource database
{  
    if ( dP )
        if ( program_name )
            if ( GetXdefaultString() ) // sanity checks...
                return ( XGetDefault ( dP, program_name, GetXdefaultString() ) );
    
    return ( NULL );  // fall thru error
}

int base_program_resource_object::RestoreDefaultValue ()
{ 
    return ( SetCurrentValue( GetDefaultValue() ) ); // transfer value
}

void base_program_resource_object::assign_app_update ( void (*app_function)() )
{
    app_update = app_function;  // function pointer for application update
}

int base_program_resource_object::UpdateData() // update data in derived class
{
    // nothing here in the base class...
    return ( True );
}


void base_program_resource_object::change_xrdb_state ( char *prg_name )  // 6-8-92 VG
{
    char buffer [1023];
    if ( get_value_delta() == False ) // write out value change
    {
        char *cv = GetCurrentValue();
        if ( cv == NULL ) cv = (char *) "";
        if ( GetXdefaultString() != NULL )
        {
            sprintf (buffer, "echo '" );
            strcat ( buffer, prg_name );
            strcat ( buffer, "*" );
            strcat ( buffer, GetXdefaultString() );
            strcat ( buffer, ": " );
            strcat ( buffer, cv );
            strcat ( buffer, "\n" );
            strcat ( buffer, "' | xrdb -merge" ); // finish buffer string
 
            system( buffer ); // run command
        }
    }
}

void base_program_resource_object::set_value_delta ( int value ) // 6-8-92 VG
{
    value_delta = value;
}

int base_program_resource_object::get_value_delta ()  // 6-8-92 VG
{
    return ( value_delta );
}

void base_program_resource_object::set_change_status ( int value ) // 6-15-92 VG
{
    change_status = value;
}

int base_program_resource_object::get_change_status ()  // 6-15-92 VG
{
    return ( change_status );
}

int int_resource::GetValue() // returns current int value
{ 
    return ( actual_value );
}

void int_resource::SetValue ( int current_value1 ) // jam in value, backfill string
{
    actual_value = current_value1;           // assign new value
    char buffer[132];
    sprintf ( buffer, "%d", actual_value );
    SetCurrentValue( buffer );              // transfer value to string
}

int int_resource::UpdateData()      // update data in derived class
{                        // this is done after the string is changed
   if (  GetCurrentValue() != NULL )
       actual_value = atoi ( GetCurrentValue() );  // convert to int
   else 
       actual_value = 0;  // make assignment
   
   if ( get_enable_app_update () == True )
       (*app_update)(); // function pointer for application update
   return ( True );
}

double double_resource::GetValue() // returns current int value
{ 
    return (actual_value);
}

int double_resource::UpdateData()      // update data in derived class
{
    double value = atof ( base_program_resource_object::GetCurrentValue() );  // convert to double 
    actual_value = double( value );  // make assignment
    if ( get_enable_app_update () == True )
        (*app_update)(); // function pointer for application update
    return ( True );
}

char* string_resource::GetValue() // returns current char* value
{             
    return ( GetCurrentValue() );
}

int string_resource::UpdateData() // update data in derived class
{
    if ( get_enable_app_update () == True )
        (*app_update)(); // function pointer for application update
    return ( True );
}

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
//static char *SCCS =  "@(#) 7/3/95 8.3 ProgXRes.cxx  LTX";

         /////////////////////////////////////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
////////////////////////////      COLOR  RESOURCE       //////////////////////////////////////////
    ///////////////////////////                      /////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////

int color_resource::UpdateData()      // update data in derived class
{                        // this is done after the string is changed
    XColor colorc;   // for local color allocation 
    
    if ( dp == NULL )
    {
        return ( False );
    }
    
    if ( GetCurrentValue() != NULL )
    {
        if ( actual_color >= 0 ) release_color();  // deallocs x color from cmap.
        
        if ( XParseColor( dp, cmap, GetCurrentValue(), &colorc ) == 0 )
        {
    ///        x_ErrorLog ( GetCurrentValue(), "can not be parsed, color not changed (Color Map full ?)." );
            return ( False );
        } 
        else 
        {
            if ( XAllocColor( dp, cmap, &colorc ) == 0 )
            {
    ////            x_ErrorLog (   GetCurrentValue(), "can not be allocated, color not changed (Color Map full ?)." );
                return ( False );
            }  
            else
            {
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
    dp = display;
    cmap = colormap;
    black_white_mode = mono_preference;   // error ! default return = black
    return ( UpdateData() );
}

void color_resource::release_color()  // deallocs x color from cmap.
{                                 
    unsigned long pixels[2];
    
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
    if ( actual_color == -1 ) return ( black_white_mode );  // dont let errors take you down !
    else return ( actual_color );
}

void color_resource::SetGcmIndex( int value )
{ 
    Gcm_index = value;
}


/////////////////////////////////////////////////////////////////////////
///////////////////////////                      /////////////////////////////////////
////////////////////////////         FONT RESOURCE      //////////////////////////////////////////
///////////////////////////                      /////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

void font_resource::SetGcmIndex( int value )
{ 
    Gcm_index = value;
}

int  font_resource::GetGcmIndex()
{
    return ( Gcm_index );
}

XFontStruct* font_resource::GetFont() // returns actual font 
{                  
    if ( actual_font )
        return ( actual_font );
    else 
        return ( NULL );
}

int font_resource::GetFontHeight() 
{
    if ( actual_font )
        return ( font_height );
    else 
        return ( -1 );
}

int font_resource::GetFontDecent()
{
    if ( actual_font )
        return ( font_decent  );
    else 
        return ( -1 );
}

int font_resource::initialize ( Display *display )   // additional initialization
{ 
    dp = display;
    return ( UpdateData() );
}

int font_resource::UpdateData()      // update data in derived class
{                 
    XFontStruct* loader_font = NULL;  // font to load
    XCharStruct d;
    int a,b,c;
    
    if ( dp == NULL ) return ( False );  // is no display bail.
    
    if ( GetCurrentValue() == NULL ) // nothing specified, load fixed
    {                                // should we do this or just return ?
        SetCurrentValue ( const_cast<char*>("fixed") );  // recurse this mother ...
        return ( False );
    } 
    
    // attempt to load in current value name
    loader_font = XLoadQueryFont ( dp,  GetCurrentValue() );
    
    if ( loader_font )  // we can, and did load this font.
    { 
        if ( actual_font != NULL ) release_font();  // dump old font if it exists
        actual_font = loader_font;                  // transfer loaded font to actual font
    }
    else // we can not process this font
    {
        
        if ( actual_font == NULL )
            actual_font = XLoadQueryFont ( dp, "fixed" ); // attempt to load in a "standard" font 
        if ( actual_font ) // fill up other important fields, for whatever font we got
        {
            XTextExtents( actual_font, "Mj", 2, &a, &b, &c, &d );    
            font_height = b;
            font_decent = c; 
            total_height = b+c;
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
        return ( True );                            // set load status to true
    }  
    
    //    if ( app_update ) (*app_update)();        // function pointer for application update
    
    return ( False );
}

void font_resource::release_font() // deallocs x font
{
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

Pixmap bitmap_resource::GetValue()
{
    return ( actual_bitmap );
}

int bitmap_resource::UpdateData()  // update data in derived class
{                                  // this is done after the string is changed
    int status;
    int hx, hy;
    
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
    if ( dp )
        if ( actual_bitmap )
        {
            XFreePixmap ( dp, actual_bitmap );
            actual_bitmap = None;
            actual_width = 0;
            actual_height = 0; 
        } 
}



//
//  base coordinate system methods
//
//
void COORD::DebugDump()  // 9-20-93 VG
{
   // 32_to_64_porting
   fprintf ( stderr, "COORD::DebugDump() size = %zd bytes, address = 0x%tX, Window = 0x%X\n", sizeof ( COORD ), (uintptr_t)this, (unsigned int)swid );
   fprintf ( stderr, "   workspace origin x = %d, y = %d,  workspace extents w = %d, h = %d\n",  wsx, wsy,  wsw,  wsh );  // workspace 
   fprintf ( stderr, "   viewport origin  x = %d, y = %d , viewport extents w = %d, h= %d\n", translatex, translatey , vpw, vph ); // viewport 
   fprintf ( stderr, "   scale factor x = %3.3f, y = %3.3f\n", scalex, scaley  ); 
}

void COORD::clearWindow( Display *display_pointer ) // clears "swid" window, and flushes 3-16-93 VG
{
    if ( display_pointer == 0 || swid == 0 ) return; // error rejection
    XClearWindow( display_pointer, swid ); // clear window
    XFlush( display_pointer );  // and process pending x events
}

void COORD::setLimits ( int xorigin, int yorigin, int xextent, int yextent ) // define limits 
{
    wsx = xorigin;
    wsy = yorigin;
    if ( xextent > 0 ) wsw = xextent;
    if ( yextent > 0 )  wsh = yextent;      // coordinate origin, extents
}

void COORD::setViewportExtents ( int vmin, int vmax ) // define limits 
{
    vpw = vmin;
    vph = vmax;  // viewport extent 
}

void COORD::setViewportOrigin ( int transx, int transy ) // viewport origin
{ 
  if ( transx != -1 )
	{
	   if ( transx < wsx ) 
		{
			translatex = wsx;
		}
     	else if ( transx > wsw ){ translatex = wsw;}
       else {translatex = transx;}
	}
  if ( transy != -1 )
    {
if ( transy < wsy ) {translatey = wsy;}
     else if ( transy > wsh ) {translatey = wsh;}
       else {translatey = transy;}                 // translated viewport origin
}
}               

int COORD::tX() // returns current translateX
{ 
  return ( translatex );
}                 

int COORD::tY() // returns current translateY
{ 
  return ( translatey );
}                                          

int COORD::vpW() // returns viewport X extent
{ 
  return ( vpw  );
}                 

int COORD::vpH() // returns viewport Y extent
{ 
  return ( vph );
}                                          

int COORD::wsW() // returns workspace X extent
{ 
  return ( wsw );
}                 

int COORD::wsH() // returns workspace Y extent
{ 
  return ( wsh );
}                                          

void COORD::setScaling( float xscale, float yscale )  // define scaling factors 
{
  scalex = xscale;
  scaley = yscale;   // scale factor to apply
}          

float COORD::sfX() // returns current X scaling factor 
{ 
   return ( scalex );
}

float COORD::sfY() // returns current Y scaling factor 
{
   return ( scaley );
}

#ifdef __cplusplus
double rint(double);	/* In the SunOS math library - NOT ANSI, POSIX or SVID! */
#endif

int COORD::sX ( int valueX ) // return scaled X coordinate
{
  if ( scalex == 1.0 ) return(valueX);
   else
   return ( int ( (float)valueX * scalex ) );
}

int COORD::sY ( int valueY ) // return scaled Y coordinate
{
  if ( scaley == 1.0 ) return(valueY);
   else
   return ( int ( (float)valueY * scaley ) );
}

int COORD::dX ( int valueX ) // return unscaled X coordinate
{
  if ( scalex == 1.0 ) return(valueX);
   else
   return ( int ( (float)valueX / scalex ) );
}

int COORD::dY ( int valueY ) // return unscaled Y coordinate
{
  if ( scaley == 1.0 ) return(valueY);
   else
   return ( int ( (float)valueY / scaley ) );
} 

int COORD::sTX ( int valueX ) // return scaled X coordinate - offset
{
  if ( scalex == 1.0 ) return(valueX-translatex);
   else
   return ( int ( (float)(valueX-translatex) * scalex ) );
}

int COORD::sTY ( int valueY ) // return scaled Y coordinate - offset
{
  if ( scaley == 1.0 ) return(valueY-translatey);
   else
   return ( int ( (float)(valueY-translatey) * scaley ) );
}
                                                                      
int COORD::dTX ( int valueX ) // return unscaled X coordinate + offset
{
  if ( scalex == 1.0 ) return(valueX + translatex);
   else
   return ( int ( (float)valueX / scalex ) +translatex );
}

int COORD::dTY ( int valueY ) // return unscaled Y coordinate + offset
{
  if ( scaley == 1.0 ) return(valueY+translatey);
   else
   return ( int ( (float)valueY / scaley ) + translatey );
} 


//
//  integer scaling coordinate system methods
//
//
void iCOORD::DebugDump()  // 9-20-93 VG
{
   // 32_to_64_porting
   fprintf ( stderr, "iCOORD::DebugDump() size = %zd bytes, address = 0x%tX, Window = 0x%X\n", sizeof ( COORD ), (uintptr_t) this, (unsigned int)swid );
   fprintf ( stderr, "   workspace origin x = %d, y = %d,  workspace extents w = %d, h = %d\n",  wsx, wsy,  wsw,  wsh );  // workspace 
   fprintf ( stderr, "   viewport origin  x = %d, y = %d , viewport extents w = %d, h= %d\n", translatex, translatey , vpw, vph ); // viewport 
   fprintf ( stderr, "   scale factor x = %3.3f, y = %3.3f, int scale factor x = %d, y = %d\n", scalex, scaley , iscaleX,  iscaleY ); 
}

void iCOORD::setScaling( float xscale, float yscale )  // define scaling factors 
{
  iscaleX =(int) int ( xscale );
  iscaleY =(int) int ( yscale );   // scale factor to apply
}          

float iCOORD::sfX() // returns current X scaling factor 
{ 
   return ( (float) iscaleX );
}

float iCOORD::sfY() // returns current Y scaling factor 
{
   return ( (float) iscaleY );
}

int iCOORD::sX ( int valueX ) // return scaled X coordinate
{
  if ( iscaleX == 1 ) return(valueX);
   else
   return ( int ( valueX * iscaleX ) );
}

int iCOORD::sY ( int valueY ) // return scaled Y coordinate
{
  if ( iscaleY == 1 ) return(valueY);
   else
   return ( int ( valueY * iscaleY ) );
}

int iCOORD::dX ( int valueX ) // return unscaled X coordinate
{
  if ( iscaleX == 1 ) return(valueX);
   else
   return ( int ( valueX / iscaleX ) );
}

int iCOORD::dY ( int valueY ) // return unscaled Y coordinate
{
  if ( iscaleY == 1 ) return(valueY);
   else
   return ( int ( valueY / iscaleY ) );
} 

int iCOORD::sTX ( int valueX ) // return scaled X coordinate - offset
{
  if ( iscaleX == 1 ) return(valueX-translatex);
   else
   return ( int ( (valueX-translatex) * iscaleX ) );
}

int iCOORD::sTY ( int valueY ) // return scaled Y coordinate - offset
{
  if ( iscaleY == 1 ) return(valueY-translatey);
   else
   return ( int ( (valueY-translatey) * iscaleY ) );
}
                                                                      
int iCOORD::dTX ( int valueX ) // return unscaled X coordinate + offset
{
  if ( iscaleX == 1 ) return(valueX + translatex);
   else
   return ( int ( valueX / iscaleX ) +translatex  );
}

int iCOORD::dTY ( int valueY ) // return unscaled Y coordinate + offset
{
  if ( iscaleY == 1 ) return(valueY+translatey);
   else
   return ( int ( valueY / iscaleY ) + translatey  );
} 

////////////////////////////////////////////////////////////////////////////////////
//     Confidential and Proprietary.  Copyright 1989 by LTX/Trillium,             //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//   modification or the distribution of such software programs and associated    //
//   documentation.                                                               //
////////////////////////////////////////////////////////////////////////////////////
// photo - the next generation  6-4-90 VG
// Stipple class 7-11-90 VG
// static char *SCCS = "%Z% %G% %I% %M% LTX";

Stipple::Stipple (char *disk_file, Display *displayP, Window swid ) /* constructor */
{          
   if ( !disk_file ) return;   /* just instance a Photo object ... load later */
   if ( disk_file && ( strlen (disk_file) == 0 ) ) return; 
   load ( disk_file, displayP, swid );  
}  

Stipple::~Stipple () /* destructor */
{                       
  if ( dP )
    if ( stipple_pixmap )                     
      XFreePixmap ( dP, stipple_pixmap );  // dump bitmap 
  stipple_pixmap = None;
}  

int Stipple::load (char *disk_file, Display *displayP, Window swid ) /* parse spawner */
{
   int ret;
   int hotx, hoty;

   dP = displayP;
   const char *real_disk_file = x_find_file ( getenv ( "BITMAP_PATH" ), disk_file );
   if ( real_disk_file == NULL )  
   {
      fprintf ( stderr, "Stipple::load() cant find file %s ...do you have a BITMAP_PATH set ?\n",
          disk_file );
      return ( False ); 
   }

   ret = XReadBitmapFile ( dP, swid, real_disk_file,
     &stipple_w, &stipple_h, &stipple_pixmap,  &hotx, & hoty );

   if ( ret != BitmapSuccess )
   {
      fprintf ( stderr, "Stipple::load(%s) had loading errors\n", disk_file );
      return ( False ); 
   }  
   else 
   {
      return ( True ); 
   }
}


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
// added stipples and // // TR_DEBug support under the UI_SUPPORT label
// BIT_20 for initialization, and BIT_21 for runtime changes 12/4/90 VG
// start program_resource_object retro-fit of colors and fonts
// added bitmap resources 6-28-91 VG
// added Cursors 1-16-93 VG
// static char *SCCS = "@(#) 2/8/94 8.3 gcm_enh.cxx  LTX";

     
Gcm::Gcm() // constructor 
{      
   int i;       

   for (i=0; i<GCM_MAX_COLORS; i++) gc_color[i] = NULL;
   for (i=0; i<GCM_MAX_FONTS; i++) gc_font[i] = NULL;
   for (i=0; i<GCM_MAX_BITMAPS; i++) gc_bitmap[i] = NULL;
   for (i=0; i<GCM_MAX_GCS; i++)
   {
     GCS[i] = NULL;
     gcfont_TOC[i] = 0;
   }         
   for (i=0; i<GCM_MAX_CURSORS; i++) gc_cursor[i] = None;
}

void Gcm::unload_gcm() // free components ( colors,fonts,gcs) of this Gcm
{
    int i;      

     for (i=0; i<GCM_MAX_COLORS; i++ )
      if ( gc_color[i] ) 
      { 
        delete gc_color[i];
      }

     for (i=0; i<GCM_MAX_FONTS; i++ )
      if ( gc_font[i] != NULL ) 
      {
        delete gc_font[i]; 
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
  if ( wanted_gc >= 0 &&  wanted_gc < GCM_MAX_GCS )
   return ( GCS[wanted_gc]);
  else
   return ( NULL );
}

font_resource *Gcm::get_font_resource( int wanted_font )    // new access methods
{  
  if ( wanted_font >=0 &&  wanted_font < GCM_MAX_FONTS )
   return ( gc_font[wanted_font] );
  else
   return ( NULL );
}

color_resource *Gcm::get_color_resource( int wanted_color )
{  
  if ( wanted_color >=0 &&  wanted_color < GCM_MAX_COLORS )
   return ( gc_color[wanted_color] );
  else
   return ( NULL );
}

void Gcm::color_init ()  // this is what we do when we find Planes > 1 ( color ! )
{  // NOTE: what color_lut these are initialized does not matter since they will be redefined by the objects that use them.
  init_color( GCM_BLACK, get_display(), get_cmap(), "black", "gcmBlack", "Gcm", GCM_BLACK );
  init_color( GCM_WHITE, get_display(), get_cmap(), "white", "gcmWhite", "Gcm", GCM_WHITE );
  int guess = 0;
  unsigned long guess1 = AllPlanes; // 0xffff; // or AllPlanes
  
  if ( guess == 0 )
    {
      if ( GCS[GCM_0] ) XSetState ( dP, (GC)GCS[GCM_0], get_color(4), get_color(3), GXcopy, get_color(4)^get_color(3) );
      if ( GCS[GCM_1] ) XSetState ( dP, (GC)GCS[GCM_1], get_color(0), get_color(1), GXcopy, guess1 );
      if ( GCS[GCM_2] ) XSetState ( dP, (GC)GCS[GCM_2], get_color(0), get_color(1), GXcopy, guess1 );
      if ( GCS[GCM_3] ) XSetState ( dP, (GC)GCS[GCM_3], get_color(0), get_color(1), GXcopy, guess1 );
      if ( GCS[GCM_4] ) XSetState ( dP, (GC)GCS[GCM_4], get_color(0), get_color(1), GXcopy, guess1 );
      if ( GCS[GCM_5] ) XSetState ( dP, (GC)GCS[GCM_5], get_color(0), get_color(1), GXxor,  guess1 );
      if ( GCS[GCM_6] ) XSetState ( dP, (GC)GCS[GCM_6], get_color(0), get_color(1), GXcopy, guess1 );
      if ( GCS[GCM_7] ) XSetState ( dP, (GC)GCS[GCM_7], get_color(0), get_color(1), GXcopy, guess1 );
    }
  if ( guess == 1 )
    {
      if ( GCS[GCM_0] ) XSetFunction ( dP, (GC)GCS[GCM_0], GXcopy );
      if ( GCS[GCM_1] ) XSetFunction ( dP, (GC)GCS[GCM_1], GXcopy );
      if ( GCS[GCM_2] ) XSetFunction ( dP, (GC)GCS[GCM_2], GXcopy );
      if ( GCS[GCM_3] ) XSetFunction ( dP, (GC)GCS[GCM_3], GXcopy );
      if ( GCS[GCM_4] ) XSetFunction ( dP, (GC)GCS[GCM_4], GXcopy );
      if ( GCS[GCM_5] ) XSetFunction ( dP, (GC)GCS[GCM_5], GXxor );
      if ( GCS[GCM_6] ) XSetFunction ( dP, (GC)GCS[GCM_6], GXcopy );
      if ( GCS[GCM_7] ) XSetFunction ( dP, (GC)GCS[GCM_7], GXcopy );
    }
  for (int i = 0; i < GCM_MAX_GCS; i++)
    if ( GCS[i] ) XSetFillStyle ( dP, (GC)GCS[i], FillSolid );
}

void Gcm::mono_init ()  // this is what we do when we find Planes == 1
{ 
  // if ( !init_color( GCM_BLACK, get_display(), get_cmap(), 
  //  "black", "gcmBlack", "Gcm", GCM_BLACK ))
  //    tr_error_handler ( ERR_EVERROR, UI_SUPPORT, ERR_TR,"ERROR_1_STR",0, __FILE__, __LINE__,
  //     "the Gcm Object failed to initialize color gcmBlack");

  // if ( !init_color( GCM_WHITE, get_display(), get_cmap(), 
  //  "white", "gcmWhite", "Gcm", GCM_WHITE ))
  //    tr_error_handler ( ERR_EVERROR, UI_SUPPORT, ERR_TR,"ERROR_1_STR",0, __FILE__, __LINE__,
  //     "the Gcm Object failed to initialize color gcmWhite");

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
 int index,               // which location
 Display*  displayP,      // display_pointer
 Colormap  cmapx,          // a colormap 
 const char *named_color,  // what you want
 const char *xdef_name,    // what to search for
 const char *,    // what tool
 int       mono_color     // what mono color should it be ( GCM_WHITE | GCM_BLACK )
)
{
  if ( index >=0 && index < GCM_MAX_COLORS )
  {
     if ( gc_color[index] == NULL )  // create color_resource and initialize it
     {
        gc_color[index] = new color_resource ( GCM_COLOR, xdef_name, named_color, named_color );
        if ( gc_color[index] )
        { 
           gc_color[index]->SetGcmIndex(index);
           return ( gc_color[index]->initialize ( displayP, cmapx, mono_color ) );   // additional initialization
        }
     }
  }   // else index range error 
  return ( False );
}

signed int Gcm::get_color ( int which_index ) // new access method 
{
   if ( which_index >=0 && which_index < GCM_MAX_COLORS )
   {
     if ( gc_color[which_index] != NULL )  // create color_resource and initialize it
       {
	 return ( gc_color[which_index]->GetValue() );
       }
   } 
   return (0); // fallthru error
}  
                        
int Gcm::init_font 
(
   int index,               // which location
   Display*  displayP,      // display_pointer
   const char      *named_font,  // what you want
   const char      *xdef_name,    // what to search for
   const char      *     // what tool
)
{
  if ( index >=0 && index < GCM_MAX_FONTS )
  {
     if ( gc_font[index] == NULL )  // create color_resource and initialize it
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

int Gcm::init_standard_cursor  // creates a cursor  1-16-93
(
     int index,               // which location
     Display*  displayP,      // display_pointer
     Window,          // any valid window ID
     unsigned int shape       // from file X11/cursorfont.h
)
{
   if ( index >= GCM_CURSOR_0 && index < GCM_MAX_CURSORS ) // qualify it for entry
   {
       if ( gc_cursor[index] != None ) // If cursor exists, dump it !
          XFreeCursor ( displayP,  gc_cursor[index] );
       gc_cursor[index] = XCreateFontCursor( displayP, shape );  // new cursor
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
	     XSetForeground ( dP, (GC)GCS[GCM_5], get_color(0) ); // default 1-19-98 VG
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
  //  char buffer [132];

  if ( ( which_font >= 0 ) && ( which_font < GCM_MAX_FONTS ))
    targetFont = gc_font[which_font]->GetFont();
   else 
    {
     fprintf ( stderr, "The requested font index %d, is outside\n", which_font );  
   }
 if (( which_gc  >= 0 ) && ( which_gc < GCM_MAX_GCS ))
    targetGC = (GC)GCS[which_gc]; 
   else 
   {
     fprintf ( stderr, "The requested gc index %d, is outside\n", which_gc );  
   }
                             
  if (( targetGC ) && ( targetFont ))
  {
      gcfont_TOC[which_gc] = which_font;   // font table of contents
      XSetFont ( dP, targetGC, targetFont->fid );
  }
  else
  {          
    if ( targetGC )   
    {
      fprintf ( stderr, "The Gcm object attempted to assign an unallocated font to a GC, no action taken.\n");
    }
    else
    {
      fprintf ( stderr, "The Gcm object attempted to assign a font to an unallocated GC, no action taken.\n");
    }
  }
}
           
int Gcm::change_color  // changes a color at a specific index
(
  int which_color,
  char *new_color 
)
{            
  if ( which_color >=0 && which_color < GCM_MAX_COLORS )
     if ( gc_color[which_color] != NULL )  // create color_resource and initialize it
        return ( gc_color[which_color]->SetCurrentValue ( new_color ) );
  return ( False );
}

XFontStruct *Gcm::get_font ( int which_font ) // new access method 6-12-91 VG
{
   if ( which_font >=0 && which_font < GCM_MAX_FONTS )
   {
      if ( gc_font[which_font] != NULL )  // create color_resource and initialize it
      {
        return ( gc_font[which_font]->GetFont() ); 
      }
   }    
   else 
   {
     fprintf ( stderr, "The requested font index %d, is outside\nof the valid range in the Gcm object( 0 - GCM_MAX_FONTS), no action taken.", which_font );   
   }

   return ( NULL );  // nobody home
}

void Gcm::scan_Xdefaults    // next generation scanner
(
   const char *tool_name          // what tool is calling this method.
)
{ 
  int i;
  char *option = NULL;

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
   if ( which_font >=0 && which_font < GCM_MAX_FONTS )
   {
      if ( gc_font[which_font] != NULL )  // create color_resource and initialize it
        return ( gc_font[which_font]->GetFontHeight() ); 
   }    
   return ( 0 );  // nobody home
}

int Gcm::get_font_descent ( int which_font )  // returns font descent in pixels
{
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
  if ( which_bitmap >=0 && which_bitmap < GCM_MAX_BITMAPS )
     if ( gc_bitmap[which_bitmap] != NULL )  // create bitmap_resource and initialize it
        return ( (Pixmap)gc_bitmap[which_bitmap]->GetValue() );
  return ( None );
}

void Gcm::change_window_cursor ( Window window_id, int gcm_cursor_number ) // cursor methods  1-16-93 VG
{
  if ( gcm_cursor_number >=GCM_CURSOR_0 && gcm_cursor_number < GCM_MAX_CURSORS )
  {
     if ( gc_cursor[gcm_cursor_number] != None )  // make sure the one we are going to install exists.
     {
        XUndefineCursor( dP, window_id );   // remove old cursor
        XDefineCursor( dP, window_id, gc_cursor[gcm_cursor_number] );  // install new
     }
  }
}
