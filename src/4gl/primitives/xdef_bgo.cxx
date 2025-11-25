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
         

#include "xdef_bgo.hxx"


void xdef_bgo::display ( int x_entry, int y_entry)   // display object
{
   XRectangle csize[1];
   int font_height = 0;

   TR_DEBUG0 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::display() " );

   Rect[0].x       = x_entry;
   Rect[0].y       = y_entry;
   Rect[0].width   = Cso->sX(identity[BGO_EX]);
   Rect[0].height  = Cso->sY(identity[BGO_EY]);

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

   csize[0].width   = int ( Rect[0].width * .25);
   csize[0].height  = int  (Rect[0].height * .50 );
   csize[0].x       = Rect[0].x + int ( Rect[0].width * .75 );
   csize[0].y       = Rect[0].y + int ( Rect[0].height * .25 );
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
   TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::assign_holder(%X)", value );
   holder = value;
}                            

base_program_resource_object *xdef_bgo::get_holder() // get the PRO object
{ 
   TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::get_holder() = %X", holder );
   return ( holder );
}

void xdef_bgo::setResourceType ( int value )
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::setResourceType(%X) holder = %X", value, holder );
  if ( holder )
    holder->SetType ( value );
}

int xdef_bgo::getResourceType ()
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::getResourceType() holder = %x", holder );
  if ( holder )
  {
    TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::getResourceType() =%X",  holder->GetType() );
    return ( holder->GetType() );
  }
  else return ( -1 );
}

char *xdef_bgo::GetXdefaultString()
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::GetXdefaultString() holder = %x", holder );
  if ( holder )
  {
    TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::GetXdefaultString() = %s", 
       holder->GetXdefaultString() );
    return ( holder->GetXdefaultString() );
  }
  else return ( NULL );
}

int xdef_bgo::setCurrentString( char *value )
{
  TR_DEBUG2 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::setCurrentString(%s) holder = %d", 
     value,  holder);
  if ( holder )
   return (  holder->SetCurrentValue( value ) );
  else return ( False );
}

char *xdef_bgo::getCurrentString()
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::getCurrentString()  holder = %x", holder); 
  if ( holder )
  {
    TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::getCurrentString() = %s", 
      holder->GetCurrentValue() );
    return ( holder->GetCurrentValue() ); 
  }
  else return ( NULL );
}

void  xdef_bgo::revert_to_default()
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_17, 0, "xdef_bgo::revert_to_default() holder = %x", holder );
  if ( holder )
    holder->RestoreDefaultValue(); // go back to initial value
}





