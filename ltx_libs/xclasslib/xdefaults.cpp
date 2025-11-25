// This file contains the two objects that make up the xdefaults
// dialog box contents

#ifndef  XDEFAULTS_HXX
#include  <xdefaults.hxx> 
#endif

// static char *SCCS = "%Z% %G% %I% %M% LTX";

l_node :: l_node(void) {

  make_singular(); /* l_node is not in list, must call this now. */
}


l_node :: ~l_node(void) {

  if (!singular()) {
    remove();
  }
  /* Now its O.K. to kill off. The end of a l_node... */
}


int l_node :: singular(void) {
       
  return((get_next()==this)&&(get_prev()==this)); 
}

void  l_node :: make_singular(void) {

  /* this will make a l_node singular regardless if it is in a list or not!! I.E. IT CAN RIP A LIST APART!!! so watch it.. */
  set_next(this);
  set_prev(this);
}


void l_node :: insert_at(l_node* place) {

  /* Always adds before, if you want to add after move the pointer. */
  if (place) {
    l_node* the_prev = (*place).get_prev();
    set_next(place);
    set_prev(the_prev);
    (*the_prev).set_next(this);
    (*place).set_prev(this);
  }
}


void l_node :: insert_before(l_node* place) {

  insert_at(place);
}


void l_node :: insert_after(l_node* place) {

  place = place->get_next();
  insert_at(place);
}


void l_node :: remove(void) { 

  if (!singular()) {
    l_node* mr_prev = get_prev();
    l_node* mr_next = get_next();
    (*mr_prev).set_next(mr_next);
    (*mr_next).set_prev(mr_prev);
  }
  make_singular(); /* l_node is no longer in list must call this now. */
}


void l_node :: swap_with(l_node* other_l_node) {

  if (other_l_node&&(this!=other_l_node)) {
    l_node* temp = new l_node;
    temp->insert_at(other_l_node);
    other_l_node->remove();
    other_l_node->insert_at(this);
    this->remove();
    insert_at(temp);
    temp->remove();
    delete temp;
  }
}


l_node* l_node :: get_prev(void) {

  return(prev);
}


l_node* l_node :: get_next(void) {

  return(next);
}


void l_node :: set_prev(l_node* new_ptr) {

  prev = new_ptr;
}


void l_node :: set_next(l_node* new_ptr) {

  next = new_ptr;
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
// 4/24/90 Bgo_matrix subclass 
//  7/8/91   VG   Gcm enhancement project  
// static char *SCCS = "%Z% %G% %I% %M% LTX";
//
//  ***Note***  Bgos use GC[5] as an XOR GC and GC[1] as normal drawing GC
//

void Bgo_matrix::xorBox ( int fx, int fy, int ax, int ay )  // Xor box 
{ 
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy, fx+ax, fy );       // top              
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy, fx+ax, fy+ay ); // left             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx+ax, fy+ay, fx, fy+ay ); // bottom             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(5), fx, fy+ay, fx, fy );       // right             
}

void Bgo_matrix::Box ( int fx, int fy, int ax, int ay  )  // box 
{ 
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy, fx+ax, fy );       // top              
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy, fx+ax, fy+ay ); // left             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx+ax, fy+ay, fx, fy+ay ); // bottom             
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), fx, fy+ay, fx, fy );       // right             
}      

int Bgo_matrix::show ( int ox, int oy, int fx, int fy  )  // VP display routine
{
  if ( identity[BGO_RBFLAG] > 0 ) return(0);  // dont redraw object when its suppose to be ruberbanding                                            // also needed for graphics expose handling !!!
  if ( area_check (ox,oy,fx,fy) == 1 )  // is obj in a area ?
  {
     display( Cso->sX(identity[BGO_X]-Cso->tX()), Cso->sY(identity[BGO_Y]-Cso->tY()) ); // WORLD COORD TRANSLATION
     return (1);
  }
  return (0);
}   

void Bgo_matrix::display ( int x_entry, int y_entry ) // Default Bgo display
{               
  Rect[0].x = (short) x_entry;
  Rect[0].y = (short) y_entry;
  Rect[0].width = (short) Cso->sX(identity[BGO_EX]); 
  Rect[0].height = (short) Cso->sY(identity[BGO_EY]);

  if ( identity[BGO_SELECT]  == 0 )
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) ); // set fg color
    XFillRectangle( Gcmo->get_display(),		 // fill rect
					Cso->swid,
					(GC)Gcmo->get_GC(1), 
					Rect[0].x, 
					Rect[0].y, 
					Rect[0].width, 
					Rect[0].height);

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_FG] ) ); // restore color
//    XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) ); // restore color
    if ( BGOName )  // text string
    {
       XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(1),    // X params
       x_entry + 6, y_entry + Rect[0].height - 6,  BGOName, strlen(BGOName) ); 
    }
  }
  else // add a select look 7-31-92 VG
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_FG] ) ); // set fg color
    XFillRectangle( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(1), 
					Rect[0].x, Rect[0].y, Rect[0].width, Rect[0].height);
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(1), Gcmo->get_color( identity[BGO_BG] ) ); // restore color
    if ( BGOName )  // text string
    {
       XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(1),    // X params
       x_entry + 6, y_entry + Rect[0].height - 6,  BGOName, strlen(BGOName) ); 
    }
  }

  Box ( x_entry, y_entry, Rect[0].width, Rect[0].height );
} 
                                                                             
void Bgo_matrix::rubberInit ( int x_entry, int y_entry, int exist, int snap_x, int snap_y ) // start RB process (dummy)
{ 
  int xx,yy;
 
      identity[BGO_RBFLAG] = 1;  // turn on rubberband flag !!! -- "show" will not happen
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

void Bgo_matrix::rubberBand ( int x_entry, int y_entry, int snap_x, int snap_y )  // RBing  
{                                                                 
      xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );           // Xor away old box 
      int xx = Cso->dTX( Cso->sTX( (x_entry-boy) / snap_x * snap_x ) );     // convert to WC & snap it !!
      int yy = Cso->dTY( Cso->sTY( (y_entry-boy) / snap_y * snap_y ) );     // the convert it to viewport coords !?!
      xorBox (  xx, yy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );             // Xor in new box
      RBx = xx;                                                  // save last position coords
      RBy = yy;                                     
}

void Bgo_matrix::rubberEnd  (  int x_entry, int y_entry, int snap_x, int snap_y ) // complete RB process  (dummy)
{
      xorBox ( RBx, RBy, Cso->sX(identity[BGO_EX]), Cso->sY(identity[BGO_EY])  );       // Xor away old box 
      int xx = Cso->dTX ( Cso->sTX( (x_entry-boy) / snap_x  * snap_x ) );     // convert to WC & snap it !!
      int yy = Cso->dTY ( Cso->sTY( (y_entry-boy) / snap_y  * snap_y ) );     // the convert it to viewport coords !?!
      setWCXY( Cso->dTX(xx), Cso->dTY(yy) );         // set screen to world coordinate position
      identity[BGO_RBFLAG] = 0;                                            // turn off flag !!!
      show();                                           // display it
}  

void Bgo_matrix::setWCXY( int wcx, int wcy )                       // set world coordinate position
{
   if ( wcx != BGO_QUERY )
   {
      identity[BGO_X] = wcx;
      identity[BGO_DIRTY] = 1;
   }                                                

   if ( wcy != BGO_QUERY )
   {
     identity[BGO_Y] = wcy;
     identity[BGO_DIRTY] = 1;
   }                                              
}

int Bgo_matrix::setSelect( int sel )       // set/return select
{
	if (identity[BGO_SELECT_DISABLE] == 0)	// ONLY ALLOW SELECTIONS IF NOT SELECT_DISABLE
	{
   		if ( sel != BGO_QUERY )
   		{ 
      		identity[BGO_SELECT] = sel; 
      		identity[BGO_DIRTY] = 1;
   		}
   		return ( identity[BGO_SELECT] );                                            
	}
	else
		return (-1);	// return -1 if BGO_SELECT_DISABLE 7/2/90 jrw
}

void Bgo_matrix::setName ( char *name )   // assign a text string to BGO 
{
  if ( name )
  {
     int len = strlen ( name );
     if ( len > 0 ) 
     {
       if ( BGOName != NULL ) free ( BGOName );
       BGOName = (char*) malloc ( (sizeof(char) * len ) + 1 );
       strcpy ( BGOName, name );
       identity[BGO_DIRTY] = 1;
     }
     else // bugs 260, 269, why test col titles wont clear 7-31-92 VG
     {
       if ( BGOName != NULL ) free ( BGOName );
       BGOName = NULL;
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

char* Bgo_matrix::getName() // returns BgoName string
{
   return ( BGOName );
}

void Bgo_matrix::setIdentity ( int index, int value )  // blasts in this BGOs identity array
{
     if ((index >= 0) && (index < SIZE_OF_IDENTITY)) 
        identity[index] = value;
}

int Bgo_matrix::getIdentity ( int index ) // spits out this BGOs identity array
{ 
    if ((index >= 0) && (index < SIZE_OF_IDENTITY))
        return ( identity[index] );
    else
    {
        fprintf (stderr,
				 "D A N G E R: IN Bgo_matrix::getIdentity: INVALID index = %d, return = -1 \n",
				 index);
        return (-1);
    }

}

void Bgo_matrix::SetMaxExtents ( int width, int height )  // sets the row and column indicies.
{
  if ( width != BGO_QUERY )  
  {  
    identity[BGO_MAX_WIDTH] = width;
    identity[BGO_DIRTY] = 1;
  }

  if ( height != BGO_QUERY )  
  {  
    identity[BGO_MAX_HEIGHT] = height;
    identity[BGO_DIRTY] = 1;
  }
}

int Bgo_matrix::GetMaxWidth() // returns how wide it should be
{
   return ( identity[BGO_MAX_WIDTH] ); 
}

int Bgo_matrix::GetMaxHeight()
{
   return ( identity[BGO_MAX_HEIGHT] ); 
}


void Bgo_matrix::SetRc ( int row, int col )  // sets the row and column indicies.
{
  if ( row != BGO_QUERY )  
  {  
    identity[BGO_ROW] = row;
    identity[BGO_DIRTY] = 1;
  }

  if ( col != BGO_QUERY )  
  {  
    identity[BGO_COL] = col;
    identity[BGO_DIRTY] = 1;
  }
}


int Bgo_matrix::GetRow()  // returns the row index - rows are across from 0 to n.
{
   return ( identity[BGO_ROW] ); 
}

int Bgo_matrix::GetCol()  // returns the col index - cols are down from 0 to n.
{
   return ( identity[BGO_COL] ); 
}


void Bgo_matrix::ResetRc () // Resets the row and column indicies to -1.
{
  identity[BGO_ROW] = -1;
  identity[BGO_COL] = -1;
  identity[BGO_DIRTY] = 1;
}




////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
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
//  Module:   xdef_bgo.cxx   -     xcolor_cell class methods file                 //
//                                                                                // 
//  Created:  Bala Kulasekaran    Sept 04, 1990                                   //
//                                                                                // 
//  Purpose:  This class (color_cell) implements color selection for              //
//            Xdefault items.                                                     //
//                                                                                // 
//  History:  Rev   Date   Intls  Comments                                        //
//            ---   ------ -----  ----------------------------------------------  //
//            1.0   9/04/90  BK   Initial Implementation                          //
//            2.0   6/21/91  VG   Complete rewrite for Program Resource Objects   //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// static char *SCCS = "@(#) 8.2 8/16/93 xdef_bgo.cxx LTX";

void xdef_bgo::display ( int x_entry, int y_entry)   // display object
{
   XRectangle csize[1];
   int font_height;

   Rect[0].x       = (short) x_entry;
   Rect[0].y       = (short) y_entry;
   Rect[0].width   = (short) Cso->sX(identity[BGO_EX]);
   Rect[0].height  = (short) Cso->sY(identity[BGO_EY]);

   XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), 0, 0, Rect, 1, Unsorted );

   XClearArea ( Gcmo->get_display(), Cso->swid,
                  x_entry, y_entry, Rect[0].width-1, Rect[0].height-1, False );

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), Gcmo->get_color(GCM_WHITE) );
   XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_2),
      Rect[0].x, Rect[0].y, Rect[0].width, Rect[0].height );

   if ( identity[BGO_SELECT] > 0 )          //  it is selected
   {                 // Cell "Shadow out mode"
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), Gcmo->get_color(GCM_BLACK) );
      //  top shadow
      XDrawLine (Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(GCM_2),       //left side
         Rect[0].x+2, Rect[0].y+2,
         Rect[0].x+2, Rect[0].y+Rect[0].height-1);
      XDrawLine( Gcmo->get_display(),Cso->swid, (GC)Gcmo->get_GC(GCM_2),       //top side
         Rect[0].x+2, Rect[0].y+2,
         Rect[0].x+Rect[0].width - 1, Rect[0].y + 2);
      // bottom shadow
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2),    // Right side
         Rect[0].x+Rect[0].width-2, Rect[0].y+1,
         Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2),    // Right side
         Rect[0].x+Rect[0].width-3, Rect[0].y+2,
         Rect[0].x+Rect[0].width-3, Rect[0].y+Rect[0].height-3 );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2),    // bottom side
         Rect[0].x+3, Rect[0].y+Rect[0].height-3,
         Rect[0].x+Rect[0].width-3,Rect[0].y+Rect[0].height-3 );
      XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2),    // bottom side
         Rect[0].x+2, Rect[0].y+Rect[0].height-2,
         Rect[0].x+Rect[0].width-2,Rect[0].y+Rect[0].height-2 );
   }

   if ( !holder ) return;

   if ( GetXdefaultString() )  // draw in current value string 
   {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), Gcmo->get_color( GCM_BLACK ) );
      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_2 );  // change font in GC4 to  "variable"
      font_height = Gcmo->get_font_height ( identity[BGO_FONT] );
      XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2), // X params
          x_entry + 6, y_entry + (Rect[0].height + font_height)/2,
          GetXdefaultString(), strlen(GetXdefaultString()) );  // text
   }
   csize[0].width   = short ( Rect[0].width * .25);
   csize[0].height  = short  (Rect[0].height * .50 );
   csize[0].x       = (short) (Rect[0].x + int ( Rect[0].width * .75 ));
   csize[0].y       = (short) (Rect[0].y + int ( Rect[0].height * .25 ));
   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2),  Gcmo->get_color( GCM_BLACK ) );
   XDrawRectangle (Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_2),
      csize[0].x-1, csize[0].y-1, csize[0].width - 4, csize[0].height+1 ); 
   switch ( holder->GetType() )
   {
      case PRO_BITMAP_CLASS : 
         {
         bitmap_resource *bitmap_holder = (bitmap_resource*) holder;
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), GCM_BLACK );
         XSetBackground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), GCM_WHITE );
         XSetStipple ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), 
           bitmap_holder->GetValue() );
         XSetFillStyle ( Gcmo->get_display(),(GC)Gcmo->get_GC(GCM_2), FillOpaqueStippled ); 
         XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_2),
            csize[0].x, csize[0].y, csize[0].width - 5, csize[0].height ); 
         XSetFillStyle ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), FillSolid ); 
         }
         break;

      case PRO_COLOR_CLASS : 
         {
         color_resource *color_holder = (color_resource*) holder;
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), color_holder->GetValue() );
         XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_2),
            csize[0].x, csize[0].y, csize[0].width - 5, csize[0].height ); 
         }
      break;

      case PRO_FONT_CLASS :
         {
         font_resource *font_holder = (font_resource*) holder;
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), Gcmo->get_color( GCM_BLACK ) );
         Gcmo->change_font_in_gc ( font_holder->GetGcmIndex(), GCM_2 );  // change font in GC4 to lut_index 
         font_height = Gcmo->get_font_height (identity[BGO_FONT]);
         if ( getCurrentString() != NULL ) 
         {
            XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2), // X params
              x_entry + 6 + int(Rect[0].width * .75) , y_entry + (Rect[0].height + font_height)/2,
              getCurrentString(), strlen ( getCurrentString() ) );  // text
         }
         }
      break;

      case PRO_INT_CLASS :   
      case PRO_STRING_CLASS :
      case PRO_DOUBLE_CLASS :
      default:
         XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2),Gcmo->get_color( GCM_BLACK ) );
         Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_2 );  // change font in GC4 to  "variable"
         font_height = Gcmo->get_font_height ( identity[BGO_FONT] );
         if ( getCurrentString() != NULL ) 
         {
            XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2), // X params
            x_entry + 6 + int ( Rect[0].width * .75) , y_entry + (Rect[0].height + font_height)/2,
            getCurrentString(), strlen ( getCurrentString() ) );  // text
         }
      break;
   }
   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_2), Gcmo->get_color( GCM_BLACK ) );
   XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2),    // bottom side
      Rect[0].x, Rect[0].y+Rect[0].height-1,
      Rect[0].x+Rect[0].width-1,Rect[0].y+Rect[0].height-1 );
   XDrawLine ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(GCM_2),    // Right side
      Rect[0].x+Rect[0].width-1, Rect[0].y,
      Rect[0].x+Rect[0].width-1, Rect[0].y+Rect[0].height-1 );
}
                          
void  xdef_bgo::assign_holder ( base_program_resource_object *value )
{ 
   holder = value;
}                            

base_program_resource_object *xdef_bgo::get_holder() // get the PRO object
{ 
   return ( holder );
}

void xdef_bgo::setResourceType ( int value )
{
  if ( holder )
    holder->SetType ( value );
}

int xdef_bgo::getResourceType ()
{
  if ( holder )
  {
    return ( holder->GetType() );
  }
  else return ( -1 );
}

char *xdef_bgo::GetXdefaultString()
{
  if ( holder )
  {
    return ( holder->GetXdefaultString() );
  }
  else return ( NULL );
}

int xdef_bgo::setCurrentString( char *value )
{
  if ( holder )
   return (  holder->SetCurrentValue( value ) );
  else return ( False );
}

char *xdef_bgo::getCurrentString()
{
  if ( holder )
  {
    return ( holder->GetCurrentValue() ); 
  }
  else return ( NULL );
}

void  xdef_bgo::revert_to_default()
{
  if ( holder )
    holder->RestoreDefaultValue(); // go back to initial value
}


////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:   xdef_list.cxx  -   methods for list processing objects            //
//                                                                                //
//  Created:  Val Greene          Jan  02, 1991                                   //
//                &                                                               //
//            Bala Kulasekaran                                                    //
//                                                                                //
//  Purpose:  methods for simple list mgmt upon objects.                          //
//                                                                                //
//  History:  Rev   Date     Intls   Comments                                     //
//            ---   ------   -----   -------------------------------------------  //
//            1.0   01/02/91 BK, VG  Initial Implementation                       //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// static char *xdef_list_cxx_ SCCS = "%Z% %G% %I% %M%";

void xdef_list :: empty_out(void) 
{
  while(!empty()) delete header_node->get_next();
}

int  xdef_list :: empty(void) 
{
  return( header_node->singular() );
}

void xdef_list::draw_list( int vpw, int vph ) // draw entire viewport
{ 
   pr_node* temp = header_node->get_next();
   
   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->get_bgo() != NULL )
         temp->get_bgo()->show( 0, 0, vpw, vph );
     temp = temp->get_next();
   }
}

void xdef_list::redraw_list( int rect, int recl, int recb, int recr ) // redraw after an expose event
{
   pr_node* temp = header_node->get_next();
   
   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->get_bgo() != NULL )
         temp->get_bgo()->show( rect, recl, recb, recr );
     temp = temp->get_next();
   }
}


xdef_bgo* xdef_list::find_object(int findx, int findy ) // finds first object that contains findx,findy
{                                                       // reverse direction of search 4/4/90 VG
  pr_node* temp = header_node->get_prev(); // now has to search ENTIRE list, but is more intelligent.

  while (temp!=header_node)
  {
    if ( temp->get_bgo() != NULL )
      if ( temp->get_bgo()->pt_check( findx,findy ) == 1 )
         return ( temp->get_bgo() ); 
    temp = temp->get_prev();
  }
  return ( NULL );  // no takers
}

void xdef_list::geoManager() 
{
  pr_node* temp = header_node->get_next();
  int i=0;
  int height = 40;
  int width = 250;
  int max_width = 0; 
  if ( cc ) width = cc->vpW(); // make it look good ...
  else 
  { 
     while (temp!=header_node)  // scan max_widths
     {
       if ( temp->get_bgo() != NULL )
       {
         if (  max_width < temp->get_bgo()->GetMaxWidth() )
           max_width = temp->get_bgo()->GetMaxWidth();
       }
       temp = temp->get_next();
     }     
  if (  max_width > 0 ) width = max_width; // fallback
  }

  temp = header_node->get_next();
  while (temp!=header_node)  // do sizing...
  {
    if ( temp->get_bgo() != NULL )
    {
       temp->get_bgo()->setSize( width, height );
       temp->get_bgo()->setWCXY( 0,  (i * height));
       i++;
    }
    temp = temp->get_next();
  }     
}

void  xdef_list::view_initialize(COORD *the_coord, Gcm *the_gcm )  // 1st exposure of graphics, link resources to xdef_bgos
{
  // TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0, " xdef_list::view_initialize(0x%X, 0x%X)", the_coord, the_gcm );
   pr_node* temp = header_node->get_next();
   cc = the_coord;
   gg = the_gcm;
   if ( gg && cc )
   {
      while (temp!=header_node)
      {
        if ( temp->get_res() != NULL ) // have resource object
        {
           if ( temp->get_bgo() != NULL )  // create xdef bgo for it
           {
              xdef_bgo *xb = temp->get_bgo();
              temp->set_bgo (NULL);
              delete xb;
              xb = NULL;
           }
           xdef_bgo *xb = new xdef_bgo ( cc, gg );
           xb->assign_holder ( temp->get_res() ); // link up resource
           xb->setResourceType ( temp->get_res()->GetType() );  // housekeep
           temp->set_bgo( xb );  // assign to pr_node, ready for display
        }
        temp = temp->get_next();
      }     
   }
}

int xdef_list::element_count()  // number of nodes in the list 
{
  int i = 0;
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp != NULL ) i++; // just count the damn things !!!! 6-16-92 VG
    temp = temp->get_next();
  }
  return (i);
}  

xdef_bgo* xdef_list::get_xdef_bgo( int count )  // number of nodes in the list 
{
  int i = 0;
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp->get_bgo() != NULL )
    {
      if ( i == count ) return ( temp->get_bgo() );
      i++;
    }
    temp = temp->get_next();
  }
  return (NULL);
}  

base_program_resource_object* xdef_list::get_resource( int count )  // number of nodes in the list 
{
  int i = 0;
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp->get_res() != NULL )
    {
      if ( i == count ) return ( temp->get_res() );
      i++;
    }
    temp = temp->get_next();
  }
  return (NULL);
}  
void xdef_list::insert_resource ( base_program_resource_object *resource )  // stuff a resource in 6-1-92 VG 
{
   if ( resource ) // exists ??
   {
      if ( find_resource ( resource->GetXdefaultString() ) == NULL )
      {
         pr_node *trace = new pr_node;  // create new linked list node ...
         if ( trace )
         {
           trace->set_res ( resource );       // assign data
           if ( gg && cc )  // attempt xdef_bgo linkage if visable ?
           {
              if ( trace->get_bgo() == NULL ) // create xdef bgo for it
              {
                xdef_bgo *xb = new xdef_bgo ( cc, gg );
                xb->assign_holder ( resource ); // link up resource
                xb->setResourceType ( resource->GetType() );  // housekeep
                trace->set_bgo( xb );  // assign to pr_node, ready for display
              }
          }
          trace->insert_after( header_node ); // insert in list
        }
     }
   }
}

void* xdef_list:: find_resource ( char* resource_xdefault_name )// returns a resource pointer
{					// the basis for the rest of the resource access methods
  pr_node* temp = header_node->get_next();
  while (temp!=header_node)
  {
    if ( temp->get_res() != NULL )
    {
      if ( strcmp ( resource_xdefault_name, temp->get_res()->GetXdefaultString() ) == 0 )
 	return ( temp->get_res() );
    }
    temp = temp->get_next();
  }
  return (NULL); // no founders
}
