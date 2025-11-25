////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// DT pin object ( circular )  12/4/89 VG
// DT_SQUARE  pin object   12/11/89 VG
// SGO object 12/20/89 VG                    
// object object for test tool 1/15/90 VG 
// modified for bgo_base 5/24/90 jrw
// modified to object.cxx 5/31/90 jrw
// modified to bgo_icon.cxx 7/23/90 jrw
// USES GCS[3]
// 7/8/91   VG   Gcm enhancement project 

#include "bgo_icon.hxx"


///////////////////////////////////////////////

void bgo_icon::display (int x_entry, int y_entry )    // final displayer in chain
{
    if (identity[BGO_SELECT_DISABLE] != 0)								// 11/20/90 JRW
        XSetFillStyle ( Gcmo->get_display(),  (GC)Gcmo->get_GC(3), FillStippled  );

    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]);
    Rect[0].height = Cso->sY(identity[BGO_EY]);         // calculate extents at this scale

    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(3), 0, 0, Rect, 1, Unsorted );

    if ( identity[BGO_SELECT] > 0  )   // perform select function too.... 10/23/89 VG
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(select_color) ); // select color 
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), Rect, 1 );   // blast select color rectangle
    }
    else
    {
        if ( Gcmo->get_planes() == 1 ) // mono stuff
        {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color( identity[BGO_BG] ) ); //  fill color 
            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), Rect, 1 );   // blast select color rectangle
        }
        else // color
        {
            XClearArea (Gcmo->get_display(), Cso->swid, x_entry, y_entry, 
            Rect[0].width, Rect[0].height, False );  // blast to bkgnd NO gfx expose
        }
    }
    if (ph)   // draw evo_icon if it exists
        if ( ph->get_pixmap() != 0 )
            XCopyArea( Gcmo->get_display(), ph->get_pixmap(), Cso->swid, (GC)Gcmo->get_GC(3), 
                0, 0, ph->get_pwidth(), ph->get_pheight(), x_entry+5, y_entry+5 );  // do icon

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(border_color) ); // select color for text
    XDrawRectangle(Gcmo->get_display(),Cso->swid,(GC)Gcmo->get_GC(3), Rect[0].x, Rect[0].y, Rect[0].width-1, Rect[0].height-1);

    if (BGOName)
    {
        if ( Gcmo->get_planes() == 1 ) // mono stuff
        {         
            if (  identity[BGO_SELECT] > 0  )
                XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(  identity[BGO_BG] ) );
            else
                XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(text_color) );
        }
        else   // color stuff...
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(3), Gcmo->get_color(text_color) ); // select color for text

        Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_3 );  // change font in GC3 to whatever
        /* if BGO_ICON_SPEC: draw string at right hand side
        otherwise draw string at bottom */

        if (identity[BGO_TYPE] == BGO_ICON_SPEC)
            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3), // X params
                    x_entry + 62 , y_entry + 20 ,       // position
                    BGOName, strlen(BGOName) );                     // text
        else
            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(3),
                    x_entry + 5 , y_entry + Rect[0].height-5,       // position
                    BGOName, strlen(BGOName) );                     // text
            
    }
    if (identity[BGO_SELECT_DISABLE] != 0)								// 11/20/90 JRW
        XSetFillStyle ( Gcmo->get_display(),  (GC)Gcmo->get_GC(3), FillSolid  );
}   
  




