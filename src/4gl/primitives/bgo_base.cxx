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

#include "bgo_base.hxx" 


////////////////////////////////////////////////////////////////////////////////////
//  base graphics objects class methods that can be redefined in derived classes  //
////////////////////////////////////////////////////////////////////////////////////
//
//  ***Note***  Bgos use GC[5] as an XOR GC and GC[1] as normal drawing GC
//

Bgo::Bgo( COORD *system, Gcm *GCm  )  // constructor
       : RBx( 0 ),
         RBy( 0 ),
         RBflag( 0 ),
         box( 0 ),
         boy( 0 ),
         BGOName( NULL ),
         Cso( NULL ),
         Gcmo( NULL ),
         cxc_name( NULL ),
         cxc_mode( 0 )
{       
    identity[BGO_TYPE]   = BGO_base_object; // default BGO type
    identity[BGO_SELECT] = 0;  // unselected
    identity[BGO_X]      = 0;
    identity[BGO_Y]      = 0;
    identity[BGO_EX]     = 50;
    identity[BGO_EY]     = 50;
    identity[BGO_FG]     = 4;      // semi-reasonalbe defaults
    identity[BGO_BG]     = 3;
    identity[BGO_KEY]    = 0;
    identity[BGO_RBFLAG] = 0;  // not rubberbanding 
    identity[BGO_FONT]   = GCM_FONT_0;
    identity[BGO_I10]    = 0;
    identity[BGO_I11]    = 0;
    identity[BGO_I12]    = 0;
    identity[BGO_I13]    = 0;
    identity[BGO_RBFLAG] = 0;
    identity[BGO_DIRTY]  = 0;
    identity[BGO_16]     = 0;
    identity[BGO_17]     = 0;
    identity[BGO_SELECT_DISABLE] = 0; // NOT DISABLED 7/2/90 jrw
    identity[BGO_19]     = 0;
    identity[BGO_20]     = 0;
    identity[BGO_21]     = 0;
    identity[BGO_22]     = 0;
    identity[BGO_23]     = 0;

    assign_coord ( system );   // assign a coord keeper 
    assign_gcm( GCm );         // assign a graphics context keeper 
}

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
   XClearArea ( Gcmo->get_display(), Cso->swid, Cso->sX(identity[BGO_X]-Cso->tX()), Cso->sY(identity[BGO_Y]-Cso->tY()),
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
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]); 
  Rect[0].height = Cso->sY(identity[BGO_EY]);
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
  int xx = 0,yy = 0;
 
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

void Bgo::setName ( const char *name )   // assign a text string to BGO 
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
     tr_assert ((index >= 0) && (index < SIZE_OF_IDENTITY)); 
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
  int len = 0;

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
	set_cxc_name( (char *)NULL );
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
   fprintf ( stderr, "Bgo::DebugDump() size = %lu bytes, address = 0x%tX, coord = 0x%tX, gcm = 0x%tX\n", sizeof ( Bgo ), (uintptr_t)this, (uintptr_t)Cso, (uintptr_t)Gcmo );
   fprintf ( stderr, "  BGOName = %s, cxc_name = %s, cxc_mode = %d, RBflag = %d\n", EV_NS(BGOName), EV_NS(cxc_name), cxc_mode, RBflag );
   fprintf ( stderr, "  identity[%d] array values = [\n", SIZE_OF_IDENTITY );
   for ( int i = 0; i<SIZE_OF_IDENTITY; i++)
   {
      fprintf ( stderr, "%10d", identity[i] );
      if ( i % 8 == 0 ) fprintf ( stderr, "\n  " );
   }
   fprintf ( stderr, "\n" );
}
