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
// 04/13/89 VG orginator, 10/06/89 icon palette object, 11/1/89 world coordinates
// 11/15/89 VG BGO ( base graphics object ) class
// 1/9/90 VG put into common_code directory
// 3/7/90 VG scaled beautify offset vars
// 3/14/90 VG - added method to check rubberbanding state
// 3/16/90 VG - added pack, unpack methods
// 4/5/90 VG submitted to SAD
// 4/32/90 changed some internals to make the object MORE flexible
// 7/8/91   VG   Gcm enhancement project            
// 8/23/93 MT added deep copy stuff and a new constructor
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//

#ifndef BGO_HXX
#include  <bgo_base.hxx>
#include <cstdint> 
#endif


////////////////////////////////////////////////////////////////////////////////////
//  base graphics objects class methods that can be redefined in derived classes  //
////////////////////////////////////////////////////////////////////////////////////
//
//  ***Note***  Bgos use GC[5] as an XOR GC and GC[1] as normal drawing GC
//

void Bgo::xorBox ( int fx, int fy, int ax, int ay )  // Xor box 
{ 
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, fx+ax, fy );       // top
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy, fx+ax, fy+ay ); // left
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy+ay, fx, fy+ay ); // bottom
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy+ay, fx, fy );       // right
}

void Bgo::Box ( int fx, int fy, int ax, int ay  )  // box 
{ 
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy, fx+ax, fy );       // top
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy, fx+ax, fy+ay ); // left
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy+ay, fx, fy+ay ); // bottom
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy+ay, fx, fy );       // right
}      

void Bgo::EraseALL () // blasts object space
{
  XClearArea ( Gcmo->get_display(), Cso->swid, Cso->sX(identity[BGO_X]-Cso->tX()),
	       Cso->sY(identity[BGO_Y]-Cso->tY()),
	       Cso->sX(identity[BGO_EX])+1, Cso->sY(identity[BGO_EY])+1, True );  // blast it,& cause GraphicsExpose event
}                                            

int Bgo::show ( int ox, int oy, int fx, int fy  )  // VP display routine
{
  if ( identity[BGO_RBFLAG] > 0 ) return(0);  // dont redraw object when its suppose to be ruberbanding                            
  // also needed for graphics expose handling !!!
  if ( area_check (ox,oy,fx,fy) == 1 )        // is obj in a area ?
    {  
      checkDirty (0); // reset the DIRTY bit. when it is validly shown.
      display( Cso->sX(identity[BGO_X]-Cso->tX()), Cso->sY(identity[BGO_Y]-Cso->tY()) ); // WORLD COORD TRANSLATION
      return(1);
    }
  return(0);
}   

void Bgo::display ( int x_entry, int y_entry ) // Default Bgo display
{               
  Rect[0].x = (short) x_entry;
  Rect[0].y = (short) y_entry;
  Rect[0].width = ( short) Cso->sX(identity[BGO_EX]); 
  Rect[0].height = (short) Cso->sY(identity[BGO_EY]);
  if ( identity[BGO_SELECT] != 0 )   // preform select function too.... 10/23/89 VG
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_SELECT] ) ); // select color
      XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_SELECT] ) ); // select color
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), Rect, 1 );   // blast select color rectangle
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_FG] ) );      // restore color
      XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) );      // restore color
    }  // else Erase(Cso->swid,x_entry,y_entry);
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_FG] )  );      // restore color
  XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) );      // restore color
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), x_entry, y_entry, x_entry+ Rect[0].width,y_entry+Rect[0].height );   // diagnl            
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), x_entry, y_entry+Rect[0].height,x_entry+Rect[0].width, y_entry  );   // diagnl             
  Box ( x_entry, y_entry, Rect[0].width, Rect[0].height );
    
} 

int Bgo::checkRB( int setflag ) // returns status of rubberbanding
{
  if ( setflag != BGO_QUERY )
    {
      identity[BGO_RBFLAG] = setflag;
      identity[BGO_DIRTY] = 1;
    }
    
  return ( identity[BGO_RBFLAG] );
}

int Bgo::checkDirty( int setDirty ) // requests for the dirty bit
{
  if ( setDirty != BGO_QUERY ) identity[BGO_DIRTY] = setDirty;
  return ( identity[BGO_DIRTY] );
}

void Bgo::rubberInit ( int x_entry, int y_entry, int exist, int snap_x, int snap_y ) // start RB process (dummy)
{ 
  int xx,yy;
    
  identity[BGO_RBFLAG] = 1;  // turn on rubberband flag !!! -- "show" will not happen
  identity[BGO_DIRTY] = 1;  // turn on dirty bit
  if ( exist == 1 )       // was it there already ??
    {
      EraseALL ();    // blasts object space
      box = Cso->sX( Cso->dTX(x_entry)-identity[BGO_X] ); 
      boy = Cso->sY( Cso->dTY(y_entry)-identity[BGO_Y] );  // scale'm 3/7/90
      xx = Cso->dTX( Cso->sTX( (x_entry-box) / snap_x  * snap_x ) );     // convert to WC & snap it !!
      yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y  * snap_y )  );     // make it sexy too.
    }
  else 
    {
      box = boy = 0;
      xx = Cso->dTX( Cso->sTX( (x_entry) / snap_x * snap_x )  );     // convert to WC & snap it !!
      yy = Cso->dTY( Cso->sTY( (y_entry) / snap_y * snap_y ) );     // the convert it to viewport coords !?!
    }
  xorBox ( xx, yy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY]) );  // Xor 1st box 
  RBx = xx;                                     // save last position coords
  RBy = yy;                                     
}

void Bgo::rubberBand ( int x_entry, int y_entry, int snap_x, int snap_y )  // RBing  
{                                                                 
  xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );           // Xor away old box 
  int xx = Cso->dTX( Cso->sTX( (x_entry-boy) / snap_x * snap_x ) );     // convert to WC & snap it !!
  int yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y * snap_y ) );     // the convert it to viewport coords !?!
  xorBox (  xx, yy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );             // Xor in new box
  RBx = xx;                                                  // save last position coords
  RBy = yy;                                     
}

void Bgo::rubberEnd  (  int x_entry, int y_entry, int snap_x, int snap_y ) // complete RB process  (dummy)
{
  xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );       // Xor away old box 
  int xx = Cso->dTX ( Cso->sTX( (x_entry-boy) / snap_x  * snap_x ) );     // convert to WC & snap it !!
  int yy = Cso->dTY ( Cso->sTY( (y_entry-boy) / snap_y  * snap_y ) );     // the convert it to viewport coords !?!
  setWCXY( Cso->dTX(xx), Cso->dTY(yy) );                                 // set screen to world coordinate position
  identity[BGO_RBFLAG] = 0;                                              // turn off flag !!!
  show();                                           // display it
}  

////////////////////////////////////////////////////////////////////////////////////
//  "generic" class methods                                                       //
////////////////////////////////////////////////////////////////////////////////////


//constructor

Bgo::Bgo( COORD *system, Gcm *GCm  )  // constructor
    {       
        identity[BGO_TYPE] = BGO_base_object; // default BGO type
        identity[BGO_SELECT] = 0;  // unselected
        identity[BGO_X] = 0;
        identity[BGO_Y] = 0;
        identity[BGO_EX] = 50;
        identity[BGO_EY] = 50;
        identity[BGO_FG] = 4;      // semi-reasonalbe defaults
        identity[BGO_BG] = 3;
        identity[BGO_RBFLAG] = 0;  // not rubberbanding 
        identity[BGO_SELECT_DISABLE] = 0; // NOT DISABLED 7/2/90 jrw
        identity[BGO_FONT] = GCM_FONT_0;
        assign_coord ( system );   // assign a coord keeper 
        assign_gcm( GCm );         // assign a graphics context keeper 
        BGOName = NULL;
        box = boy = 0;
        identity[BGO_DIRTY] = 0;
        cxc_mode = 0;                      // no char by char type mode
        cxc_name = NULL;                   // no char by char type mode
    }


int Bgo::xExt() { return ( identity[BGO_EX] ); }            // returns x extent 

int Bgo::yExt(){ return ( identity[BGO_EY] ); }             // returns y extent

int Bgo::xPos(){ return ( identity[BGO_X] ); }              // returns x position for name text

int Bgo::yPos(){ return ( identity[BGO_Y] ); }              // returns y position for name text

void Bgo::setWCXY( int wcx, int wcy )                       // set world coordinate position
{
  if ( wcx != BGO_QUERY )
    if (  identity[BGO_X] != wcx )
      {
	identity[BGO_DIRTY] = 1;
	identity[BGO_X] = wcx;
      }
    
  if ( wcy != BGO_QUERY )
    if (  identity[BGO_Y] != wcy )
      {
	identity[BGO_Y] = wcy;
	identity[BGO_DIRTY] = 1;
      }                                              
}

void Bgo::setColors( int fgc, int bgc )       // what color the blits/lines should be
{
  if ( fgc != BGO_QUERY )
    if (   identity[BGO_FG] != fgc ) 
      { 
	identity[BGO_FG] = fgc; 
	identity[BGO_DIRTY] = 1;
      }    
    
  if ( bgc != BGO_QUERY )
    if ( identity[BGO_BG] != bgc )
      {
	identity[BGO_BG] = bgc;
	identity[BGO_DIRTY] = 1;
      }                                              
}

void Bgo::setSize( int xs, int ys )       // change size of an object
{
  if ( xs != BGO_QUERY )
    if ( identity[BGO_EX] != xs ) 
      {
	identity[BGO_EX] = xs; 
	identity[BGO_DIRTY] = 1;
      }
    
  if ( ys != BGO_QUERY )
    if (  identity[BGO_EY] != ys )
      {
	identity[BGO_EY] = ys;
	identity[BGO_DIRTY] = 1;
      }                                              
}

int Bgo::setSelect( int sel )       // set/return select
{
  if (identity[BGO_SELECT_DISABLE] == 0)	// only allow select if NOT disabled 7/2/90 jrw
    {
      if ( sel != BGO_QUERY )
        {
	  if (  identity[BGO_SELECT] != sel ) 
            { 
	      identity[BGO_SELECT] = sel; 
	      identity[BGO_DIRTY] = 1;
            }
        }
      return ( identity[BGO_SELECT] );                                            
    }
  else
    return (-1);	// ALWAYS return -1 if SELECT is disabled 7/2/90 jrw
}

int Bgo::setType( int typ )       // set/return what type object this is ..
{
  if ( typ != BGO_QUERY ) { identity[BGO_TYPE] = typ;  identity[BGO_DIRTY] = 1; }
  return ( identity[BGO_TYPE] );                                            
}

int Bgo::pt_check(int px, int py ) // is point within BGO boundry
{                                  // if px and py were pre-computed then
  int rpx =  Cso->dX(px) + Cso->tX();  // every object wouldnt be forced to do 
  int rpy =  Cso->dY(py) + Cso->tY();  // this particular conversion ... think about it ...
    
  if (( rpx > identity[BGO_X] ) && ( rpx < identity[BGO_X]+identity[BGO_EX] ) &&
      ( rpy > identity[BGO_Y] ) && ( rpy < identity[BGO_Y]+identity[BGO_EY] ))  // found a match
    return (1);   
  else  return (0); 
}

int Bgo::area_check ( int ox, int oy, int fx, int fy  )  // is obj not in area ??
{                                                        // a Jim Ward Special.
  int Xin =  Cso->dX(ox) + Cso->tX(); 
  int Yin =  Cso->dY(oy) + Cso->tY(); 
  int EX = Cso->dX(fx) + Xin;
  int EY = Cso->dY(fy) + Yin;
    
  if ( (( identity[BGO_X] < Xin ) && ( identity[BGO_X]+identity[BGO_EX] < Xin )) 
       ||  ( identity[BGO_X] > EX ) 
       || (( identity[BGO_Y] < Yin ) && ( identity[BGO_Y]+identity[BGO_EY] < Yin )) 
       ||  ( identity[BGO_Y] > EY ))  return ( 0 );     // not in rect
  else return ( 1 );                   // in rect
}                                       

int Bgo::screen_check ( int x1, int y1, int x2, int y2  )  // is obj not in area ??
{                                                          // a Jim Ward Special.
  if ( (( identity[BGO_X] < x1 ) && ( identity[BGO_X]+identity[BGO_EX] < x1 )) 
       || ( identity[BGO_X] > x2 ) 
       || (( identity[BGO_Y] < y1 ) && ( identity[BGO_Y]+identity[BGO_EY] < y1 )) 
       || ( identity[BGO_Y] > y2 ))  return ( 0 );     // not in rect
  else return ( 1 );                   // in rect
}                                       

void Bgo::assign_coord ( COORD *csystem )   // assign a coord keeper 
{
  Cso = csystem;
} 

void Bgo::assign_gcm   ( Gcm *gfx )    // assign a graphics context keeper 
{ 
  Gcmo = gfx;                                
}

void Bgo::setName ( char *name )   // assign a text string to BGO 
{
  if ( name )
    {
      if ( BGOName != NULL ) // mem leak 6-16-94 VG
        {
	  free ( BGOName ); 
	  BGOName = NULL; 
        }
      int len = strlen ( name );
      if ( len > 0 ) 
        {
	  BGOName = (char*) malloc ( (sizeof(char) * len ) + 1 );
	  strcpy ( BGOName, name );
	  identity[BGO_DIRTY] = 1;
        }
    }
  else  // reset name to NULL !!
    {
      if ( BGOName != NULL )
        {
	  free ( BGOName );
	  BGOName = NULL;
	  identity[BGO_DIRTY] = 1;
        }
    } 
}

char* Bgo::getName() // returns BgoName string
{
  return ( BGOName );
}

void Bgo::setIdentity ( int index, int value )  // blasts in this BGOs identity array
{
  if ((index >= 0) && (index < SIZE_OF_IDENTITY))
    identity[index] = value;
}

int Bgo::getIdentity ( int index ) // spits out this BGOs identity array
{ 
  if ((index >= 0) && (index < SIZE_OF_IDENTITY)) 
    {
      return ( identity[index] );
    }	
  else 
    {
      return (-1);
    }
}

void Bgo::set_cxc_name ( char *cc_name )
{
  int len;
    
  if ( cxc_name != NULL ) free ( cxc_name );
    
  if ( ( cc_name ) && ( (len = strlen ( cc_name )) > 0 ) )
    {
      cxc_name = (char*) malloc ( (sizeof(char) * len ) + 1 );
      strcpy ( cxc_name, cc_name );
    }
  else  // reset name to NULL
    cxc_name = NULL;
}

void Bgo::set_cxc_mode ( int which )
{
  cxc_mode = which;
}

int Bgo::setFont ( int font_number )
{
  if ( font_number != BGO_QUERY )
    identity[BGO_FONT] = font_number;
    
  return ( identity[BGO_FONT] );
}

// deep copy operator
Bgo& Bgo::operator=(Bgo& src)
{
    
  if( this != &src ){  // avoid doing an identity copy
    for(int indx=0; indx<SIZE_OF_IDENTITY; indx++)
      setIdentity(indx, src.getIdentity( indx ) );
    setName( src.getName() ); // copies the BGOName
    cxc_mode = 0;
    box = boy = 0; // perhaps should be deeper...
    assign_coord( src.getCoord() );
    assign_gcm (src.getGcm() );
    set_cxc_name( NULL );
  }
  return *this;
}

// initializing constructor
Bgo::Bgo( Bgo& src)
{
    
  for(int indx=0; indx<SIZE_OF_IDENTITY; indx++)
    setIdentity(indx, src.getIdentity( indx ) );
  setName( src.getName() ); // copies the BGOName
  cxc_mode = 0;
    
  cxc_name = NULL; // shouldn\'t exist at this point anyway...
  box = boy = 0;
  assign_coord( src.getCoord() );
  assign_gcm( src.getGcm() );
}

void Bgo::DebugDump()   // debugging 'R' us, 9-20-93 VG
{
  // 32_to_64_porting
  fprintf ( stderr, "Bgo::DebugDump() size = %zd bytes, address = 0x%tX, coord = 0x%tX, gcm = 0x%tX\n", 
sizeof ( Bgo ),(uintptr_t) this, (uintptr_t)Cso, (uintptr_t)Gcmo );
  fprintf ( stderr, "  BGOName = %s, cxc_name = %s, cxc_mode = %d, RBflag = %d\n", BGOName, cxc_name, cxc_mode, RBflag );
  fprintf ( stderr, "  identity[%d] array values = [\n", SIZE_OF_IDENTITY );
  for ( int i = 0; i<SIZE_OF_IDENTITY; i++)
    {
      fprintf ( stderr, "%10d", identity[i] );
      if ( i % 8 == 0 ) fprintf ( stderr, "\n  " );
    }
  fprintf ( stderr, "\n" );
}


////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//static char *bgo_frame_SCCS = "@(#) 1/31/94 8.7 bgo_frame.cxx LTX";
// 4-3-93 VG
// 930823mft  added initializing constructor, deep copy operator=
// 9-13-93 VG added BGOName, cxc drawing support.
// 1-11-94 VG added qualifyDragSelection() for matrix_frame drag and drop
//


//moved constructor to eliminate warnings///

bgo_frame::bgo_frame( COORD *system, Gcm *GCm ) : Bgo ( system, GCm  ) 
{                                      
        setType ( BGO_FRAME_TYPE  ); 
        setFont ( GCM_FONT_0 );
        setColors( GCM_BLACK, GCM_WHITE );
        local_pixmap = None;
        buffer[0] = '\0';
        identity[BGO_SAFE] = False; // safe
        identity[BGO_VIEW_MODE] = 0; // expr-value flag
        identity[BGO_APP_COL] = -1; // app col
        identity[BGO_APP_ROW] = -1; // app row
        identity[BGO_ICON_WIDTH] = 48; // default 
        identity[BGO_ICON_HEIGHT] = 48; // default 
}    



bgo_frame& bgo_frame::operator=(bgo_frame& src)
{
    if( this != &src) {
	labelString( src.getLabelString() ); // copy the string across to buffer.
	setPixmap( src.getPixmap(), src.getIconWidth(), src.getIconHeight() );
    }
    return *this;
}

int bgo_frame::qualifyDragSelection( int x_pixel, int y_pixel ) // 1-11-94 VG 
{
    int x = Cso->sX( identity[BGO_X] - Cso->tX() );
    int y = Cso->sY( identity[BGO_Y] - Cso->tY() ); 
    int x1 = x + Cso->sX(identity[BGO_EX]); 
    int y1 = y + Cso->sY(identity[BGO_EY]);
    int zone = CAPTURE_ZONE_SIZE;
    
    if ( CAPTURE_ZONE_SIZE * 4 > yExt() ) // to help drag&drop 1-31-94 VG
        zone = CAPTURE_ZONE_SIZE / 4;      // if 1/2 the area isnt enought, well do 3/5ths
    
    if ( x_pixel > x + zone && x_pixel < x1 - zone 
         && y_pixel > y + zone && y_pixel < y1 - zone ) 
        return ( NO_RESIZE_ZONE );        // the middle of the bgo 
    else  return ( BOTTOM_RESIZE_ZONE );  // somewhere else, probably the bottom...
}

// returns 1 if near a vertical line; 2 if near a horizontal line; else 0
int bgo_frame::nearEdge(int x_pixel, int y_pixel)
{
    int x = Cso->sX(identity[BGO_X] - Cso->tX());  // WORLD COORD TRANSLATION
    int diff = x_pixel - x;
    if (diff < 0)
        diff = -diff;
    if (diff < 4)
        return 1;
    x += Cso->sX(identity[BGO_EX]);
    diff = x_pixel - x;
    if (diff < 0)
        diff = -diff;
    if (diff <= 2)
        return 1;

    int y = Cso->sY(identity[BGO_Y] - Cso->tY());
    diff = y_pixel - y;
    if (diff < 0)
        diff = -diff;
    if (diff <= 1)
        return 2;
    y += Cso->sX(identity[BGO_EY]);
    diff = y_pixel - y;
    if (diff < 0)
        diff = -diff;
    if (diff <= 1)
        return 2;

    return 0;
}

int bgo_frame::reportResizeZone ( int x_pixel, int y_pixel )  // reports which resize zone the cursor is in. 6-17-93 VG
{
    int x = Cso->sX( identity[BGO_X] - Cso->tX() );  // WORLD COORD TRANSLATION
    int y = Cso->sY( identity[BGO_Y] - Cso->tY() ); 
    int x1 = x + Cso->sX(identity[BGO_EX]); 
    //    int y1 = y + Cso->sY(identity[BGO_EY]);
    int halfy = y;
    
    if (  Cso->sY(identity[BGO_EY]) > 12 )  // to make grabbing the "bottom" easier in minimized rows. 
        halfy = y + ( Cso->sY(identity[BGO_EY]) / 2 );
    
    if ( x_pixel >= x1 - CAPTURE_ZONE_SIZE  && x_pixel < x1 ) // matched RIGHT_RESIZE_ZONE
        return ( RIGHT_RESIZE_ZONE );
    else if ( x_pixel >= x && x_pixel < x + CAPTURE_ZONE_SIZE ) // matched LEFT_RESIZE_ZONE
        return ( LEFT_RESIZE_ZONE );
    else if ( x_pixel > x + CAPTURE_ZONE_SIZE && x_pixel < x1 - CAPTURE_ZONE_SIZE && y_pixel > halfy ) // matched BOTTOM_RESIZE_ZONE
        return ( BOTTOM_RESIZE_ZONE );
    else  return ( TOP_RESIZE_ZONE );  // must be the bottom !
}

void bgo_frame::configureBgo ( int xpos, int ypos, int width, int height )
{
    setWCXY ( xpos, ypos );
    setSize ( width, height );
}

void bgo_frame::resizeBgo ( int width, int height )
{
    setSize ( width, height );
}

void bgo_frame::moveBgo ( int xpos, int ypos )
{
    setWCXY ( xpos, ypos );
}

void bgo_frame::labelString ( const char *string )
{
    if ( string == NULL ) buffer[0] = '\0';
    else
        {
        strncpy ( buffer, string, (BGO_LABEL_LENGTH - 1 < strlen(string)) ?
                  BGO_LABEL_LENGTH - 1 : strlen(string) );
        buffer[(BGO_LABEL_LENGTH - 1 < strlen(string)) ? BGO_LABEL_LENGTH - 1 : strlen(string)] = '\0'; 
        }
}

void bgo_frame::setPixmap ( Pixmap pixmap, int width, int height )
{
    local_pixmap = pixmap;
    identity[BGO_ICON_WIDTH] = width; 
    identity[BGO_ICON_HEIGHT] = height; 
}

char* bgo_frame::getLabelString() {  return (buffer); }
Pixmap bgo_frame::getPixmap() { return (local_pixmap); }
void bgo_frame::setValueExpr ( int mode ) { identity[BGO_VIEW_MODE] = mode; } // 4-11-93 VG
int bgo_frame::getValueExpr() { return ( identity[BGO_VIEW_MODE] ); } 
void bgo_frame::setAppRow( int row ) { identity[BGO_APP_ROW] = row; }
void bgo_frame::setAppCol( int column ) { identity[BGO_APP_COL] = column; }
int bgo_frame::getAppRow() { return ( identity[BGO_APP_ROW] ); }
int bgo_frame::getAppCol() { return (identity[BGO_APP_COL]  ); }
void bgo_frame::setSafe() { identity[BGO_SAFE] = True; }
int bgo_frame::getSafe() { return ( identity[BGO_SAFE] ); } 
int bgo_frame::getIconWidth() { return ( identity[BGO_ICON_WIDTH] ); } 
int bgo_frame::getIconHeight() { return ( identity[BGO_ICON_HEIGHT] ); } 

void bgo_frame::setAppCoord ( int row, int column )
{
    identity[BGO_APP_ROW] = row;
    identity[BGO_APP_COL] = column;
}

void bgo_frame::resetSafe() 
{
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;         // unselected
    labelString ( NULL );             // fast dump of string
}

void bgo_frame::display (int x_entry, int y_entry )    // final displayer in chain
{  
    if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
    Rect[0].x = (short) x_entry;
    Rect[0].y =( short)  y_entry;
    Rect[0].width =(short)  (Cso->sX(identity[BGO_EX]) + 1); 
    Rect[0].height = (short) (Cso->sY(identity[BGO_EY]) + 1);         // calculate extents at this scale
    
    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted ); 
    
    if ( identity[BGO_SELECT_DISABLE] > 0 )  // is selection ability turned off ?
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_SELECT] > 0 ) // is it selected ?
    { 
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else // just clear the cell to parent widget background color.
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
    
    if ( BGOName || cxc_name ) // is there anything in its label string ?
    {
        if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
        else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
        Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
        if ( cxc_mode != 0 )  // char by char mode
        {
            if ( cxc_name != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                                                  x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3, 
                                                  cxc_name, strlen(cxc_name) ); 
        }
        else  // just draw whatever is in there
        {
            if ( BGOName != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                                                 x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3, 
                                                 BGOName, strlen(BGOName) ); 
        }
    }
    if ( buffer[0] != '\0' ) // is there anything in its label string ?
    {
        if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
        else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
        Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                      x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3, 
                      buffer, strlen(buffer) ); 
    }
    else
    {
        if ( local_pixmap != None )
            XCopyArea( Gcmo->get_display(), local_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
                       0, 0, identity[BGO_ICON_WIDTH], identity[BGO_ICON_HEIGHT], x_entry+3, y_entry+3 );  // do icon
        //      else // icon not avaliable, draw something... 4-14-93 VG
        //      {
        //        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
        //        XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), x_entry+13, y_entry+3, Rect[0].height-5, Rect[0].height-5 );
        //      }
    }
    
    
    if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
    else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
    
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x, 
                Rect[0].y+Rect[0].height-2, 
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// bottom side
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x+Rect[0].width-2, 
                Rect[0].y, 
                Rect[0].x+Rect[0].width-2, 
                Rect[0].y+Rect[0].height-2 );// Right side 
}   



