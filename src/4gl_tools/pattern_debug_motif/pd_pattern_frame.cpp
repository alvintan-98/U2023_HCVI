///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation. Yes, that means you.                                           //
//                                                                                //
// Furthermore, editing this file without express permission from the UI          //
//   department will invoke the Curse of the "Screen grab of Death" ;)            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 121194 make a vector view with same row heights in class vector_frame

#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#include "4gl_tools/pattern_debug_motif/pd_view.hxx"
#endif

#ifndef PD_VIEW_HXX
#endif
#include <DoubleClick.hxx>
Time delta_click2 = 200;

#define SMODE_MOVE 0          // m2 alone
#define SMODE_MOVE_MERGE 1    // Shift+m2
#define SMODE_COPY_MERGE 2    // Ctrl+m2

using namespace std;


static int draw_serial = 0;

extern Gcm *gcm;
const char* icolnames ( EVD_SetupColTypes );

// 117844 service to provide strings
const char *color_to_dspreg (int);

// 121194 make a pattern_frame or vector_frame
pattern_frame *frameFactory( int which )
{
  if (which == PDFACTORY_PATTERN ) // 121194
    return new pattern_frame();
  else if (which == PDFACTORY_VECTOR )
    return new vector_frame();

  return  new pattern_frame(); // fallback
}



//   ####    ####   #       #    #  ######    ##    #####           #####    ####
//  #    #  #    #  #       #    #  #        #  #   #    #          #    #  #    #
//  #       #    #  #       ######  #####   #    #  #    #          #####   #
//  #       #    #  #       #    #  #       ######  #    #          #    #  #  ###
//  #    #  #    #  #       #    #  #       #    #  #    #          #    #  #    #
//   ####    ####   ######  #    #  ######  #    #  #####  #######  #####    ####
// this is for the column tops in pattern mode.
// requirements are this:
// text is displayed vertically.
// for cells with a single text, they do "normal" cell things.
// for superheaders, they have embedded sub-cols that
//     will have a backround hilight and col text color,
//     a sub col single select policy?
//     must be scrollable (by char) and have a scrollbar when appropiate.

colhead_bgo::
colhead_bgo( COORD *system, Gcm *GCm, orientation_frame *framex )
           : bgo_frame ( system, GCm  ),
         num_str(0), object_row_index(-1), subValue (0),
         strings (NULL), row_vsid (0), parent_frame (framex)
{
  setType ( BGO_FRAME_TYPE + 236 );
  setFont ( GCM_FONT_1 );
}

colhead_bgo::~colhead_bgo()
{
  if (strings)
    delete [] strings;
  strings = NULL;
  num_str = 0;
}

orientation_frame *colhead_bgo::get_parent() { return parent_frame; }


void colhead_bgo::set_vsid (int value )
{
  row_vsid = value;
}

void colhead_bgo::set_scroll_value ( int value )  // subscroll
{
  subValue = value;
}

void colhead_bgo::alloc_num(int value )
{
  if (value > 0)
    {
      strings = new columnizer[value];
      num_str = value;
    }
}

void colhead_bgo::set_str( int slot, int key, const char *str, int color )
{
  if ( slot >= 0 && slot < num_str )
    {
      strings[slot].set_string(str);
      strings[slot].set_key(key);
      strings[slot].set_scolor(color);
    }
}

int colhead_bgo::get_num() { return num_str; }
columnizer *colhead_bgo::get_col(int slot)
{
  if ( slot >= 0 && slot < num_str )
    return &strings[slot];
  else return NULL;
}

void colhead_bgo::display ( int x_entry, int y_entry ) // display actual object
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else if ( identity[BGO_SELECT] > 0 ) // && get_num() == 1 ) //  normal display object if singular
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(G_CSELECT) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else // clear the cell-ish
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_SSHEAD ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),  Gcmo->get_color( G_SSHEAD ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
    }

  // draw cell-ish borders
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_BORDER ) );
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x, Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x+Rect[0].width-2, Rect[0].y,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

  if (Rect[0].width < 8 ) return; // too thin, no text. 5-27-03 VG

  // draw some vertical text
  if ( get_num() >= 1 )
    {
      int cols = 0, len = 0, up = 0;
      char *str = NULL;
      int rot_vsid = row_vsid % 6; // rotate segment colors 12-5-02 VG
      static char wcache[80];      // we need an array to draw the text UP.
      int chwidth = PCHAR_WIDTH;    // how wide sub-cells are
      int clwidth = Rect[0].width; // to the end of the col
      int left = Rect[0].x + 2;    // cache initial values
      int down = Rect[0].height-2; // cache initial values
      columnizer *cx = NULL;       // for subcell access

      // if we implement subscroll, it'll have to be here

      for ( cols=0; cols < get_num(); cols++)  // and render
    {
      if ( cols+subValue > get_num() ) break; //duh indexing!
      cx = get_col(cols+subValue); // subscroll!
      if (cx) // got it
        {
          // fix clip rectangle per internal column
          Rect[0].x = left + (chwidth*cols);
          // Rect[0].y = y_entry;
          Rect[0].width = chwidth;
          Rect[0].height = Cso->sY(identity[BGO_EY]) - 3;
          XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

          if ( (chwidth*cols)+chwidth > clwidth ) break; // overflow, stop drawing across

          //do rect if selected
          if ( cx->get_selected() > -1 )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                   Gcmo->get_color( rot_vsid+SEGP0_COLOR ) );
          XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                   Gcmo->get_color( G_HTEXT ) ); // setup for text drawing
        }
          else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                    Gcmo->get_color( rot_vsid+SEGP0_COLOR ) );

          // change char color if nec, like for a failing pin
          if ( cx->get_scolor() > -1 )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                   Gcmo->get_color( cx->get_scolor() ) );
        }

          // draw vert text.
          if (cx->get_string())
        {

          sprintf ( wcache, "%s", cx->get_string() ); // make it an array
          len = strlen( wcache );

          if ( get_num() == 1 )
            {
              Rect[0].x = x_entry;
              Rect[0].y = y_entry;
              Rect[0].width = Cso->sX(identity[BGO_EX]);
              Rect[0].height = Cso->sY(identity[BGO_EY]);
              XSetClipRectangles( Gcmo->get_display(),
                      (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

              XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6),
                    left,
                    down-3,
                    (const char*) wcache, len );
              return;
            }



          for ( up=0; up<len; up++)
            {
              if ( down - (up * PCHAR_HEIGHT)- 1 < 0 ) break; // top out
              XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6),
                    left + (cols * chwidth),
                    down - ( up * PCHAR_HEIGHT)-2,
                    (const char*)&wcache[len-up-1], 1 );
            }
        }
        }

    }
    }
}


void colhead_bgo::displayP ( int pos) // display actual object
{
  int x_entry = Cso->sX(identity[BGO_X]-Cso->tX());
  int y_entry = Cso->sY(identity[BGO_Y]-Cso->tY());

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
  }
//   else if ( identity[BGO_SELECT] > 0 )
//     {
//       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(G_CSELECT) );
//       XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
//     }
  else // clear the cell-ish
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_SSHEAD ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),  Gcmo->get_color( G_SSHEAD ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
  }

  // draw cell-ish borders
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_BORDER ) );
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x, Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x+Rect[0].width-2, Rect[0].y,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

  if (Rect[0].width < 8 ) return; // too thin, no text. 5-27-03 VG

  // draw some vertical text
  if ( get_num() >= 1 )
  {
    int cols = 0, len = 0, up = 0;
    char *str = NULL;
    int rot_vsid = row_vsid % 6; // rotate segment colors 12-5-02 VG
    static char wcache[80];      // we need an array to draw the text UP.
    int chwidth = PCHAR_WIDTH;    // how wide sub-cells are
    int clwidth = Rect[0].width; // to the end of the col
    int left = Rect[0].x + 2;    // cache initial values
    int down = Rect[0].height-2; // cache initial values
    columnizer *cx = NULL;       // for subcell access

    // if we implement subscroll, it'll have to be here

    for ( cols=0; cols < get_num(); cols++)  // and render
    {

      if ( cols+subValue > get_num() ) break; //duh indexing!
      cx = get_col(cols+subValue); // subscroll!
      if (cx) // got it
      {
        // fix clip rectangle per internal column
        Rect[0].x = left + (chwidth*cols) - 2;
        Rect[0].y = y_entry;
        Rect[0].width = chwidth;
        Rect[0].height = Cso->sY(identity[BGO_EY]);

        XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
        XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

        if ( (chwidth*cols)+chwidth > clwidth ) break; // overflow, stop drawing across

        //do rect if selected
        if (cols==pos)// cx->get_selected() > -1 )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                           Gcmo->get_color(G_CSELECT) );//Gcmo->get_color( rot_vsid+SEGP0_COLOR ) );
          XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                           Gcmo->get_color( G_HTEXT ) ); // setup for text drawing
        }
        else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                              Gcmo->get_color( rot_vsid+SEGP0_COLOR ) );

        // change char color if nec, like for a failing pin
        if ( cx->get_scolor() > -1 )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),
                           Gcmo->get_color( cx->get_scolor() ) );
        }

        // draw vert text.
        if (cx->get_string())
        {

          sprintf ( wcache, "%s", cx->get_string() ); // make it an array
          len = strlen( wcache );

          if ( get_num() == 1 )
          {
            Rect[0].x = x_entry;
            Rect[0].y = y_entry;
            Rect[0].width = Cso->sX(identity[BGO_EX]);
            Rect[0].height = Cso->sY(identity[BGO_EY]);
            XSetClipRectangles( Gcmo->get_display(),
                                (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6),
                          left,
                          down-3,
                          (const char*) wcache, len );
            return;
          }



          for ( up=0; up<len; up++)
          {
            if ( down - (up * PCHAR_HEIGHT)- 1 < 0 ) break; // top out
            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6),
                          left + (cols * chwidth),
                          down - ( up * PCHAR_HEIGHT)-2,
                          (const char*)&wcache[len-up-1], 1 );
          }
        }
      }

    }
  }
}



void colhead_bgo::resetSafe() // reset contents for re-use
{
  delete [] strings;                // dump arrays
  strings = NULL;
  object_row_index = -1;            // back pointer to object
  num_str = 0;                      // number of strs being handled
  row_vsid = 0;                     // revert to odd behavior
  identity[BGO_SAFE] = False;       // make bgo undisplayable
  identity[BGO_SELECT_DISABLE] = 0; // not disabled
  identity[BGO_SELECT] = 0;         // unselected
  labelString ( NULL );             // fast dump of string
}


int colhead_bgo::start_selection ( int butx, int buty, int butst )  //AA. void->int
{
  int raw_x_pixel = butx - xPos(); // minus start of bgo
  int raw_y_pixel = buty - yPos(); // minus row -1 height
  int raw_state = butst;  // modifier state at click time

  int ufpd_pos = raw_x_pixel / PCHAR_WIDTH;//AA.
  bool bPinsCol = false;//AA.
  bool bUpdateInfoByPin = false;//AA.

  orientation_frame *ofx = get_parent(); // get parent frame to look up stuff
  if (ofx) {
    pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
    if ( pmod ) {

      ufpd_pos += pmod->get_shd_scroll( getAppCol()); ; // apply column scroll position

      xselect *epoint = pmod->get_edit_point();  // get alias editing going
      if (epoint) {

        //<AA.>
        p_head *ph1 = NULL;
        if ( ofx->get_us_coltype(getAppCol()) == EVD_ShowPins ) {
          bPinsCol = true;
          unfolded_pindef *upx = pmod->get_fpindef ( getAppCol() );
          if ( upx ) {
            ph1 = upx->get_phead( ufpd_pos );

            if(ph1)
            {
              p_head& ph_last_sel = pmod->get_selected_pin_1();

              //int guiCycl =  defineGUICycles ( ph1, pmod);
              //cout << "guiCycles: " << guiCycl <<
              //  endl;
              //pmod->DispalyPinsInfo();
              ////////////////////////////

              bool bIsHeaderMustBeChanged = ph1->get_seg() != ph_last_sel.get_seg()||
                ((ph1->get_seg() == ph_last_sel.get_seg())
                 &&(ph1->get_index()!=ph_last_sel.get_index()) );
              if(bIsHeaderMustBeChanged)
              {
                pmod->set_selected_pin( ph1);//AA.
                bUpdateInfoByPin = true;
              }
            }
          }
        }
        //</AA.>

        // find out what column were gonna need to redraw...
        int old_col = epoint->colnumber();

        // get the setupdef col[num] to retrive seg, coltype
        EVD_SetupDef *usn = pmod->get_user_setup(); // get the user setup object
        if ( usn ) {
          int num = getAppCol();
          const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
          if (rd_cols) {
            int seg = rd_cols[num].Seg;

            // get time farm to retrieve row number?
            time_farm *tfn = pmod->get_seg_timefarm (ofx->myself(), seg );
            if (tfn ) {
              int iindex = tfn->in_subcell (raw_y_pixel);
              int count = 0; // were in the header! //  tfn->get_count (iindex);

              epoint->do_select ( num, seg, rd_cols[num].Type, count, 0,bPinsCol ?ufpd_pos:0,0 );

              // as usual, if its pins, do something unusual.
              pd_controller *ctx = ofx->get_controller();
              if (ctx)
                ctx ->update_view_rcs(old_col, num);

              setSelect(1);   // try to set this BGO to selected
              if( bPinsCol == false)//AA.
              {
                show();         // and process the real selected BGO
              }
            }
          }
        }

      }
    }
  }
  int info = 0x00;
  if(bPinsCol)
    info = 0x01;
  if(bUpdateInfoByPin)
    info = 0x11;

  return info;
}

void colhead_bgo::SelectPin(int butx)//AA.
{
  int raw_x_pixel = butx - xPos(); // minus start of bgo
  int ufpd_pos = raw_x_pixel / PCHAR_WIDTH;//AA.

  displayP(ufpd_pos);
}

/////////////////////////////////////////

void colhead_bgo::modify_selection ( int  , int  , int   )
{
  // continue tracking values
}

void colhead_bgo::end_selection ( int  , int  , int   )
{
  // end tracking
}


//  #####     ##     #####   #####  ######  #####   #    #   ####           #####
//  #    #   #  #      #       #    #       #    #  ##   #  #    #          #    #
//  #    #  #    #     #       #    #####   #    #  # #  #  #    #          #####
//  #####   ######     #       #    #       #####   #  # #  #    #          #    #
//  #       #    #     #       #    #       #   #   #   ##  #    #          #    #
//  #       #    #     #       #    ######  #    #  #    #   ####  #######  #####
// these are the cell-like bgos used for everything except for the vector data


patterno_bgo::
patterno_bgo( COORD *system, Gcm *GCm , orientation_frame *framex)
           : bgo_frame ( system, GCm ), object_row_index(0),
         bgo_text(NULL), graphics(NULL), parent_frame (framex)
{
  setType ( BGO_FRAME_TYPE + 238 );
  setFont ( GCM_FONT_1 );
}

patterno_bgo::~patterno_bgo()
{
  if (graphics) { delete graphics; graphics=NULL; }
  if (bgo_text) { delete bgo_text; bgo_text =NULL; }
}

orientation_frame *patterno_bgo::get_parent() { return parent_frame; }

void patterno_bgo::display ( int x_entry, int y_entry )   // display actual object
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[BGO_SELECT_DISABLE] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
//   else if ( identity[BGO_SELECT] > 0 )
//     {
//       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(G_CSELECT) );
//       XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
//     }
  else // clear the cell-ish
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_PBG ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),  Gcmo->get_color( G_PBG ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
    }

  // draw cell-ish borders
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_BORDER ) );
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x, Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x+Rect[0].width-2, Rect[0].y,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

  int num_streams = 0, stream_x = 0, events_x = 0;
  GC *gcv = NULL;

  if ( graphics )
    {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );
      num_streams = graphics->get_array_length();
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
    {
      events_x = graphics->n_rects( stream_x );
      if ( events_x > 0  )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                   Gcmo->get_color( graphics->n_color( stream_x ) ) );
          XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                graphics->i_rects( stream_x ), events_x );
        }
    }
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
    {
      events_x = graphics->n_lines( stream_x );
      if ( events_x > 0  )
        {
        if ( graphics->n_dash ( stream_x ) )
          gcv = Gcmo->get_GC(GCM_6);
        else
          gcv = Gcmo->get_GC(GCM_4);
          XSetForeground ( Gcmo->get_display(), (GC)gcv, Gcmo->get_color( graphics->n_color( stream_x ) ) );
          XDrawSegments ( Gcmo->get_display(), Cso->swid, (GC)gcv,
                  graphics->i_lines( stream_x ), events_x );
        }
    }
    }

  if (Rect[0].width < 8 ) return; // too thin, no text. 5-27-03 VG

  if ( bgo_text )
    {
      const char *str = NULL;
      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // change font in GC3
      num_streams = bgo_text->get_array_length();
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
    {
      str = bgo_text->get_string( stream_x );
      if ( str )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                   Gcmo->get_color( bgo_text->get_color(stream_x) ) );

          Rect[0].x =  bgo_text->get_x(stream_x);
          Rect[0].width = bgo_text->get_clip(stream_x)+1;
          XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );

          XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                bgo_text->get_x(stream_x), bgo_text->get_y(stream_x), str, strlen ( str ) );

          TR_DEBUG5 ( LWF_TOOL, BIT_18, 0, "string %d of %d = %s at %d, %d", stream_x, num_streams, str,
              bgo_text->get_x(stream_x), bgo_text->get_y(stream_x) );
        }
    }
    }
}

void patterno_bgo::resetSafe()
{
   identity[BGO_FG] = G_PTEXT;
   identity[BGO_BG] = G_PLINE;
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
   if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
   if ( graphics ) { delete graphics; graphics = NULL; }
   bgo_text = new char_pointer_xyc();
   graphics = new bulk_lines();
}

void patterno_bgo::add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration )
{
   if ( bgo_text )
     bgo_text->insert_string ( -1, text, abs_x+xPos(), abs_y+yPos(), abs_color, clip_duration );
}

int patterno_bgo::draw_hline( int color, int start_x_time, int end_x_time, int y_offset ) // for dividers
{
   if ( graphics )
     graphics->set_line ( color, True, start_x_time+xPos(),
            y_offset+yPos(), end_x_time+xPos(), y_offset+yPos()  );
   return (0);
}

int patterno_bgo::draw_fline( int color, int start_x_time, int end_x_time, int y_offset ) // for dividers
{
   if ( graphics )
     graphics->set_line ( color, False, start_x_time+xPos(),
            y_offset+yPos(), end_x_time+xPos(), y_offset+yPos()  );
   return (0);
}

int patterno_bgo::draw_vline ( int color, int x_time  ) // for period markers, time markers
{
   if ( graphics )
     graphics->set_line ( color, False, x_time+xPos(), 0+yPos(), x_time+xPos(),  Cso->sY(identity[BGO_EY]) );
   return (0);
}

int patterno_bgo::draw_rect ( int color, int start_x_time, int end_x_time ) // for failing cycles
{
   if ( graphics )
     graphics->set_rect ( color, False, start_x_time+xPos(), 0+yPos(),
          end_x_time,  Cso->sY(identity[BGO_EY]) );
   return (0);
}

char_pointer_xyc *patterno_bgo::get_bgo_text()
{
   return bgo_text;
}

bulk_lines *patterno_bgo::get_graphics()
{
   return graphics;
}

void patterno_bgo::add_line ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_line ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

void patterno_bgo::add_frect ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_frect ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

void patterno_bgo::start_selection ( int butx, int buty, int butst )
{
    char sel_report[2048], colcon [4096];
    sel_report[0] = ' '; sel_report[1] = '\0';//sel_report[0] = '\0';//AA.17.05.2013
    int raw_x_pixel = butx - xPos(); // minus start of bgo
    int raw_y_pixel = buty - yPos(); // minus row -1 height
    int raw_state = butst;  // modifier state at click time

    orientation_frame *ofx = get_parent(); // get parent frame to look up stuff
    if (ofx)
    {
        pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
        if ( pmod )
        {
            xselect *epoint = pmod->get_edit_point();  // get alias editing going
            if (epoint)
            {
                // find out what column were gonna need to redraw...
                int old_col = epoint->colnumber();
                // pmod->reset_edit_point(); // reset where we are

                // get the setupdef col[num] to retrive seg, coltype
                EVD_SetupDef *usn = pmod->get_user_setup(); // get the user setup object
                if ( usn )
                {
                    int num = getAppCol();
                    const EVD_SetupColumn_t *rd_cols = usn->GetColumns();
                    if (rd_cols)
                    {
                        int seg = rd_cols[num].Seg;
                        // get time farm to retrieve row number?
                        time_farm *tfn = pmod->get_seg_timefarm (ofx->myself(), seg );
                        if (tfn )
                        {
                            int iindex = tfn->in_subcell (raw_y_pixel);
                            if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
                            {
                                iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
                            }
                            int count = tfn->get_count (iindex);

                            if ( rd_cols[num].Type == EVD_ShowVector // uneditable columns
                               || rd_cols[num].Type == EVD_ShowPeriod
                               || rd_cols[num].Type == EVD_ShowCTime // 89294
                               || rd_cols[num].Type == EVD_ShowCount
                               || rd_cols[num].Type == EVD_ShowPatName
                               || rd_cols[num].Type == EVD_ShowEVOLine )
                                pmod->reset_edit_point(); // just clear it
                            else
                                epoint->do_select ( num, seg, rd_cols[num].Type, count, 0,0,0 );

                            EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine( ofx->myself() );
                            if ( eng0 ) // get an eng, this info is common to all
                            {
                                colcon[0] = '\0';
                                // get the column's string if any, else just say what col it is.
                                sprintf ( colcon, "%s[%s]", EV_NS(icolnames(rd_cols[num].Type)),
                                EV_NS(pmod->get_col_string ( ofx->myself(),
                                                 rd_cols[num].Type,
                                                 seg,
                                                 iindex)));

                                snprintf (sel_report, sizeof(sel_report), "Count[%d] %s%s%s",
                                   count, colcon,
                                   eng0->GetNumSlice() > 1 ? " Segment " : "",
                                   eng0->GetNumSlice() > 1
                                   ? (eng0->GetDomainName(seg)?eng0->GetDomainName(seg):"")
                                   : "" );
                            }
                            else
                                snprintf (sel_report, sizeof(sel_report), "Count[%d] Column[%s]", // 119017 04-16-2008 AE - was missing % before d
                                     count, EV_NS(icolnames(rd_cols[num].Type)));
                        }
                        UpdateStatus (sel_report);
                        // as usual, if its pins, do something unusual.
                        pd_controller *ctx = ofx->get_controller();
                        if (ctx)
                            ctx->update_view_rcs(old_col, num);
                    }
                }
            }
        }
    }
}

void patterno_bgo::modify_selection ( int  , int  , int   )
{
}

void patterno_bgo::end_selection ( int  , int  , int   )
{
}


//  #####     ##     #####   #####  ######  #####   #    #    ##            #####
//  #    #   #  #      #       #    #       #    #  ##   #   #  #           #    #
//  #    #  #    #     #       #    #####   #    #  # #  #  #    #          #####
//  #####   ######     #       #    #       #####   #  # #  ######          #    #
//  #       #    #     #       #    #       #   #   #   ##  #    #          #    #
//  #       #    #     #       #    ######  #    #  #    #  #    # #######  #####


patterna_bgo::
patterna_bgo( COORD *system, Gcm *GCm, orientation_frame *framex ) :
  bgo_frame ( system, GCm ),
  object_row_index(0),
  bgo_text(NULL),
  graphics(NULL),
  myScrollbar(NULL),
  subMax(0),
  parent_frame (framex)
{
  setType ( BGO_FRAME_TYPE + 237 );
  setFont ( GCM_FONT_1 );
}

patterna_bgo::~patterna_bgo()
{
  if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
  if ( graphics ) { delete graphics; graphics = NULL; }
  if ( myScrollbar )
    {
      XtDestroyWidget ( myScrollbar);
      myScrollbar = NULL;
    }
}

orientation_frame *patterna_bgo::get_parent()
{
  return parent_frame;
}

Widget patterna_bgo::getSb()
{
  return myScrollbar;
}

int patterna_bgo::get_smax()
{
  return subMax;
}

void patterna_bgo::scroll_vert(Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
  patterna_bgo *pab = ( patterna_bgo *)client;
  switch ( call->reason )
    {
    case XmCR_VALUE_CHANGED:
      {
    // tell it to the user_setup
    orientation_frame *ofn = pab->get_parent();
    if (ofn)
      {
        pd_model *pmod = ofn->get_model();
        if ( pmod )
          {
        pmod->shd_scroll ( pab->getAppCol(), call->value );
        ofn->update_rc ( pab->getAppCol() );

    // SPR 135236 MEM - now go onto sync up any scrollbars that are locked
    pd_controller *pcont = ofn->get_controller();
    Widget scrollbar = pab->get_scrollbar();
    if (pcont && scrollbar)
    {
      int max_scrollbar = 0;
      int slider_size = 0;
      // SPR 135236 MEM - getting a relative scroll value because the scale of the different frames can be significantly different
      XtVaGetValues ( scrollbar, XmNsliderSize, &slider_size, XmNmaximum, &max_scrollbar, NULL);
      double value = (double)call->value / (double)(max_scrollbar - slider_size);

      pcont->scroll_slaves(ofn->myself(), value);
    }
        // ofn->update(); // ((pattern_frame*)ofn)->stuff_bgo( pab);
        // ofn->draw_list();
          }
      }
      }
    break;
    }
}

void patterna_bgo::set_scroll_max( int value )
{
  subMax = value;
}

void patterna_bgo::check_for_sb()
{
  // if bgo width < numch * chwidth
  orientation_frame *ofn = get_parent();
  pd_model *pmod = NULL;
  EVD_SetupDef *us = NULL;

  if ( xExt() < (subMax * PCHAR_WIDTH) )
    {
      if ( myScrollbar == NULL ) // make sb if not already made - assign callback, this
    {
      int ac = 0;
      Arg args[12];
      XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
      // Widget paren = XtWindowToWidget ( Gcmo->get_display(), Cso->swid ); // who's your daddy widget ?
      Widget paren = ofn->get_view()->get_widget(VCW_DRAW); // who's your daddy widget ?
      myScrollbar = XmCreateScrollBar(paren, (String)"bgoSb", args, ac  ); // make vsb
      XtAddCallback ( myScrollbar, XmNvalueChangedCallback,  // hook up cb too!
              (XtCallbackProc)patterna_bgo::scroll_vert, (XtPointer)this );

      // xExt() / PCHAR_WIDTH = num chars visable
      int thumb = xExt() / PCHAR_WIDTH;
      thumb--;
      if ( thumb < 2 ) thumb = 2; // set some limits
      EVM_configure_scrollbar ( myScrollbar, subMax, thumb, 1, thumb-1 );
      XtManageChild (myScrollbar);
    }

      if (myScrollbar) // position it properly...
    {
      // get the position
      Dimension width = 0;
      int xx=0, yy=0;
      XtVaGetValues ( myScrollbar, XmNx, &xx, XmNy, &yy, XmNwidth, &width, NULL );

      // if it's different, change it
      if ( xx!=xPos()
           || yy+width-15 != yPos()+yExt()-15
           || width != xExt()- 2 )
        XtConfigureWidget( myScrollbar,      // widget
                   xPos(),           // xpos
                   yPos() + yExt() - 15, // ypos
                   xExt() - 2,       // width
                   14,               // height
                   1); // borderwidth
      if (ofn)
        {
          pmod = ofn->get_model();
          if ( pmod )
        {
          EVM_position_scrollbar ( myScrollbar, pmod->get_shd_scroll( getAppCol()), False );
        }
        }
    }
    }
  else // we can see it all, destroy SB
    {
      if ( myScrollbar )
    {
      XtDestroyWidget ( myScrollbar);
      myScrollbar = NULL;
    }
      if (ofn)
    {
      pmod = ofn->get_model();
      if ( pmod )
        {
          pmod->shd_scroll ( getAppCol(), 0 );
        }
    }
    }
}

void patterna_bgo::display ( int x_entry, int y_entry )   // display actual object
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[BGO_SELECT_DISABLE] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
//   else if ( identity[BGO_SELECT] > 0 )
//     {
//       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(G_CSELECT) );
//       XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
//     }
  else // clear the cell-ish
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_PBG ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),  Gcmo->get_color( G_PBG ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
    }

  // draw cell-ish borders
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_BORDER ) );
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x, Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x+Rect[0].width-2, Rect[0].y,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

  int num_streams = 0, stream_x = 0, events_x = 0;
  GC *gcv = NULL;
  if ( graphics )
    {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );
      num_streams = graphics->get_array_length();
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
    {
      events_x = graphics->n_rects( stream_x );
      if ( events_x > 0  )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                   Gcmo->get_color( graphics->n_color( stream_x ) ) );
          XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                graphics->i_rects( stream_x ), events_x );
        }
    }
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
    {
      events_x = graphics->n_lines( stream_x );
      if ( events_x > 0  )
        {
          if ( graphics->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
              else gcv = Gcmo->get_GC(GCM_4);
          XSetForeground ( Gcmo->get_display(), (GC)gcv,
                   Gcmo->get_color( graphics->n_color( stream_x ) ) );
          XDrawSegments ( Gcmo->get_display(), Cso->swid, (GC)gcv,
                  graphics->i_lines( stream_x ), events_x );
        }
    }
    }

  if (Rect[0].width < 8 ) return; // too thin, no text. 5-27-03 VG

  if ( bgo_text )
    {
      const char *str = NULL;
      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // change font in GC3
      num_streams = bgo_text->get_array_length();
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
    {
      str = bgo_text->get_string( stream_x );
      if ( str )
        {
          XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                   Gcmo->get_color( bgo_text->get_color(stream_x) ) );
          Rect[0].x = bgo_text->get_x(stream_x);
          Rect[0].width = bgo_text->get_clip(stream_x)+1;
          XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
          XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                bgo_text->get_x(stream_x), bgo_text->get_y(stream_x), str, strlen ( str ) );
          TR_DEBUG5 ( LWF_TOOL, BIT_18, 0, "string %d of %d = %s at %d, %d", stream_x, num_streams, str,
              bgo_text->get_x(stream_x), bgo_text->get_y(stream_x) );
        }
    }
    }
  check_for_sb();
}

void patterna_bgo::resetSafe()
{
   identity[BGO_FG] = G_PTEXT;
   identity[BGO_BG] = G_PLINE;
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
   if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
   if ( graphics ) { delete graphics; graphics = NULL; }
   bgo_text = new char_pointer_xyc();
   graphics = new bulk_lines();
}


void patterna_bgo::add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration )
{
   if ( bgo_text )
     bgo_text->insert_string ( -1, text, abs_x+xPos(), abs_y+yPos(), abs_color, clip_duration );
}

int patterna_bgo::draw_hline( int color, int start_x_time, int end_x_time, int y_offset ) // for dividers
{
   if ( graphics )
     graphics->set_line ( color,  True, start_x_time+xPos(),
            y_offset+yPos(), end_x_time+xPos(), y_offset+yPos()  );
   return (0);
}

int patterna_bgo::draw_fline( int color, int start_x_time, int end_x_time, int y_offset ) // for dividers
{
   if ( graphics )
     graphics->set_line ( color, False, start_x_time+xPos(),
            y_offset+yPos(), end_x_time+xPos(), y_offset+yPos()  );
   return (0);
}

int patterna_bgo::draw_vline ( int color, int x_time  ) // for period markers, time markers
{
   if ( graphics )
     graphics->set_line ( color, False, x_time+xPos(), 0+yPos(), x_time+xPos(),  Cso->sY(identity[BGO_EY]) );
   return (0);
}

int patterna_bgo::draw_rect ( int color, int start_x_time, int end_x_time ) // for failing cycles
{
   if ( graphics )
     graphics->set_rect ( color, False, start_x_time+xPos(), 0+yPos(),
          end_x_time,  Cso->sY(identity[BGO_EY]) );
 //  fprintf ( stderr, "patterna_bgo::draw_rect (%d,%d,%d)\n", color, start_x_time, end_x_time);
   return (0);
}

char_pointer_xyc *patterna_bgo::get_bgo_text()
{
   return bgo_text;
}

bulk_lines *patterna_bgo::get_graphics()
{
   return graphics;
}

void patterna_bgo::add_line ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_line ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

void patterna_bgo::add_frect ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_frect ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

// 121194 needs this fixed for mono height rows for vector_frame ONLY
// has an "orientation_frame *parent_frame;" member to know this...
void patterna_bgo::start_selection ( int butx, int buty, int butst )
{
  // calculate the character count, position pgid, the works.
  char sel_report[2048];
  int sb2 = 0;
  int raw_x_pixel = butx - xPos(); // minus start of bgo
  int raw_y_pixel = buty - yPos(); // minus row -1 height
  int raw_state = butst;  // modifier state at click time
  int ufpd_pos = raw_x_pixel / PCHAR_WIDTH; // get the raw character position
  orientation_frame *ofx = get_parent(); // get parent frame to look up stuff
  if (ofx)
  {
    /// check column scroll position ! genius.
    pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
    if ( pmod )
    {
      sb2 = pmod->get_shd_scroll( getAppCol()); // get scroll position
      ufpd_pos += sb2; // apply column scroll position
      xselect *epoint = pmod->get_edit_point();  // get alias editing going

      //   fprintf ( stderr, " patterna_bgo::start_selection ( %d,%d,%d ) getAppCol() = %d as %d \n",
      //        butx, buty, butst, getAppCol(), ofx->get_us_coltype(getAppCol()) );

      if (ofx->get_us_coltype(getAppCol()) == EVD_ShowEvent ) // MSC
      {
        if (epoint)
        {
          int colseg = ofx->get_us_colseg(getAppCol());
          int oldcol = epoint->colnumber();
          time_farm *tfn = pmod->get_seg_timefarm ( ofx->myself(), colseg );
          if (tfn)
          {
            int iindex = tfn->in_subcell (raw_y_pixel);
            if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
            {
              iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
            }

            int count = tfn->get_count (iindex);
            epoint->set_fail_event ( getAppCol(), // column
                    count,       // count
                    ufpd_pos,    // ufpd position ?? used for event?
                    ufpd_pos,    // pid .ne. actual trigger number
                    colseg );    // seg

            EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all
            if ( eng0 )
            {
              sprintf (sel_report, "Count[%d] Trigger[%s]",
                        count, pmod->get_triggerref_name (ufpd_pos) );
            }
            else
                sprintf (sel_report, "Count[%d] Trigger[%s]",
                        count, pmod->get_triggerref_name (ufpd_pos) );
            UpdateStatus( sel_report );
          }
          else
          {
              pmod->reset_edit_point();
          }
          pd_controller *ctx = ofx->get_controller();
          if (ctx)
              ctx ->update_view_rcs( oldcol, getAppCol() );
        }
      }

      if (ofx->get_us_coltype(getAppCol()) == EVD_ShowPinRefs ) // MSDI
      {
        if (epoint)
        {
          int colseg = ofx->get_us_colseg(getAppCol());
          int oldcol = epoint->colnumber();
          time_farm *tfn = pmod->get_seg_timefarm ( ofx->myself(), colseg );
          if (tfn)
          {
            int iindex = tfn->in_subcell (raw_y_pixel);
            if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
            {
                iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
            }
            int count = tfn->get_count (iindex);
            epoint->set_fail_dsp ( getAppCol(), // column
                        count,       // count
                       ufpd_pos,    // ufpd position ?? used for event?
                       ufpd_pos,    // pid .ne. actual trigger number
                       colseg );    // seg

            //EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all
            //if ( eng0 )
            //{
                sprintf (sel_report, "Count[%d] PinRef[%s]",
                        count, pmod->get_dspref_name (ufpd_pos) );
            //}
            //else
            //    sprintf (sel_report, "Count[%d] PinRef[%s]",
            //            count, pmod->get_dspref_name (ufpd_pos) );
            UpdateStatus( sel_report );
          }
          else
          {
            pmod->reset_edit_point();
          }
          pd_controller *ctx = ofx->get_controller();
          if (ctx)
              ctx ->update_view_rcs( oldcol, getAppCol() );
        }
      }
      // we can look up the pgid by the position in the unfolded_pindef column
      else if ( ofx->get_us_coltype(getAppCol()) == EVD_ShowPins ) // pins-vector
      {
          unfolded_pindef *upx = pmod->get_fpindef ( getAppCol() );
          if ( upx )
          {
              p_head *ph1 = upx->get_phead( ufpd_pos );  // look up pin stats
              if ( ph1 )
              {
                  if ( epoint ) // encode all info
                  {
                      int oldcol = epoint->colnumber();
                      if ( ph1->get_type() == 'p' || ph1->get_type() == 'b' )  // ph1->DebugDump();
                      {
                          // we know what col we are - can we determine the time frame used?
                          // if we know the timefarm, we can find the count by pixel value
                          time_farm *tfn = pmod->get_seg_timefarm ( ofx->myself(), ph1->get_seg() );
                          if (tfn )
                          {
                              int iindex = tfn->in_subcell (raw_y_pixel);
                              if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
                              {
                                  iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
                              }
                              int count = tfn->get_count (iindex);
                              // fprintf ( stderr, "patterna_bgo start_selection(%3d,%3d) = pgid %d at count %d, seg %d\n",
                              //    butx, buty, ph1->get_id(), count,  ph1->get_seg() );
                              EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all

                              // keyd by column/count/position/(pgid)/(seg)
                              if ( ph1->get_type() == 'p' )
                              {
                                  epoint->set_fail_ccpp ( getAppCol(),      // column
                                          count,            // count
                                          ufpd_pos,         // ufpd position
                                          ph1->get_pgid(),  // pid
                                          ph1->get_seg() ); // seg
                                  if ( eng0 )
                                  {
                                      int bgc = pmod->get_uc_bcolor( 0, getAppCol(), iindex, ufpd_pos );  // count is wrong?
                                      sprintf (sel_report, "Count[%d] Pin[%s]%s%s %s",
                                              count, pmod->pinname( ph1->get_pgid()),
                                              eng0->GetNumSlice() > 1 ? " Segment " : "",
                                              eng0->GetNumSlice() > 1
                                              ? (eng0->GetDomainName(ph1->get_seg())?eng0->GetDomainName(ph1->get_seg()):"")
                                              : "", color_to_dspreg(bgc) );
                                  }
                                  else
                                      sprintf (sel_report, "Count[%d] Pin[%s]",
                                              count, pmod->pinname( ph1->get_pgid()));
                              }
                              else if ( ph1->get_type() == 'b' )
                              {
                                  epoint->set_fail_ccpp ( getAppCol(),
                                            count,
                                            ufpd_pos,
                                            ph1->get_bus_pgid(0),
                                            ph1->get_seg() );
                                  if ( eng0 )
                                  {
                                      sprintf (sel_report, "Count[%d]%s%s",
                                         count,
                                         eng0->GetNumSlice() > 1 ? " Segment " : "",
                                         eng0->GetNumSlice() > 1
                                         ? (eng0->GetDomainName(ph1->get_seg())?eng0->GetDomainName(ph1->get_seg()):"")
                                         : "" );
                                  }
                                  else
                                      sprintf (sel_report, "Count[%d]",
                                          count );
                              }
                              else
                              {
                                pmod->reset_edit_point();
                                  *sel_report = '\0';
                              }
                              // epoint->DebugDump();
                                  UpdateStatus( sel_report );
                          }
                      }
                      else
                      {
                          pmod->reset_edit_point();
                      }
                      pd_controller *ctx = ofx->get_controller();
                      if (ctx)
                          ctx ->update_view_rcs( oldcol, getAppCol() );
                  }
              }
          }
      }
    }
  }
}

void patterna_bgo::start_selection_pin ( int butx, int buty, int butst )
{

  // calculate the character count, position pgid, the works.
  char sel_report[2048];
  int sb2 = 0;
  int raw_x_pixel = butx - xPos(); // minus start of bgo
  int raw_y_pixel = buty - yPos(); // minus row -1 height
  int raw_state = butst;  // modifier state at click time
  int ufpd_pos = raw_x_pixel / PCHAR_WIDTH; // get the raw character position
  orientation_frame *ofx = get_parent(); // get parent frame to look up stuff
  if (ofx)
  {
    /// check column scroll position ! genius.
    pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
    if ( pmod )
    {
      sb2 = pmod->get_shd_scroll( getAppCol()); // get scroll position

      ufpd_pos += sb2; // apply column scroll position
      xselect *epoint = pmod->get_edit_point();  // get alias editing going

//   fprintf ( stderr, " patterna_bgo::start_selection ( %d,%d,%d ) getAppCol() = %d as %d \n",
//        butx, buty, butst, getAppCol(), ofx->get_us_coltype(getAppCol()) );

      if (ofx->get_us_coltype(getAppCol()) == EVD_ShowEvent ) // MSC
      {
        if (epoint)
        {
          int colseg = ofx->get_us_colseg(getAppCol());
          int oldcol = epoint->colnumber();
          time_farm *tfn = pmod->get_seg_timefarm ( ofx->myself(), colseg );
          if (tfn)
          {
            int iindex = tfn->in_subcell (raw_y_pixel);
            if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
            {
              iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
            }

            int count = tfn->get_count (iindex);
            epoint->set_fail_event ( getAppCol(), // column
                                     count,       // count
                                     ufpd_pos,    // ufpd position ?? used for event?
                                     ufpd_pos,    // pid .ne. actual trigger number
                                     colseg );    // seg

            EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all
            if ( eng0 )
            {
              sprintf (sel_report, "Count[%d] Trigger[%s]",
                       count, pmod->get_triggerref_name (ufpd_pos) );
            }
            else
              sprintf (sel_report, "Count[%d] Trigger[%s]",
                       count, pmod->get_triggerref_name (ufpd_pos) );
            UpdateStatus( sel_report );
          }
          else
          {
            pmod->reset_edit_point();
          }
          pd_controller *ctx = ofx->get_controller();
          if (ctx)
            ctx ->update_view_rcs( oldcol, getAppCol() );
        }
      }

      if (ofx->get_us_coltype(getAppCol()) == EVD_ShowPinRefs ) // MSDI
      {
        if (epoint)
        {
          int colseg = ofx->get_us_colseg(getAppCol());
          int oldcol = epoint->colnumber();
          time_farm *tfn = pmod->get_seg_timefarm ( ofx->myself(), colseg );
          if (tfn)
          {
            int iindex = tfn->in_subcell (raw_y_pixel);
            if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
            {
              iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
            }
            int count = tfn->get_count (iindex);
            epoint->set_fail_dsp ( getAppCol(), // column
                                   count,       // count
                                   ufpd_pos,    // ufpd position ?? used for event?
                                   ufpd_pos,    // pid .ne. actual trigger number
                                   colseg );    // seg

            sprintf (sel_report, "Count[%d] PinRef[%s]",
                       count, pmod->get_dspref_name (ufpd_pos) );
            UpdateStatus( sel_report );
          }
          else
          {
            pmod->reset_edit_point();
          }
          pd_controller *ctx = ofx->get_controller();
          if (ctx)
            ctx ->update_view_rcs( oldcol, getAppCol() );
        }
      }
      // we can look up the pgid by the position in the unfolded_pindef column
      else if ( ofx->get_us_coltype(getAppCol()) == EVD_ShowPins ) // pins-vector
      {//AA.
        unfolded_pindef *upx = pmod->get_fpindef ( getAppCol() );
        if ( upx )
        {
          p_head *ph1 = upx->get_phead( ufpd_pos );  // look up pin stats
          if ( ph1 )
          {
            if ( epoint ) // encode all info
            {
              int oldcol = epoint->colnumber();
              if ( ph1->get_type() == 'p' || ph1->get_type() == 'b' )  // ph1->DebugDump();
              {
                // we know what col we are - can we determine the time frame used?
                // if we know the timefarm, we can find the count by pixel value
                time_farm *tfn = pmod->get_seg_timefarm ( ofx->myself(), ph1->get_seg() );
                if (tfn )
                {
                  int iindex = tfn->in_pin_subcell (ph1->get_index(), raw_y_pixel);
                  if ( ofx->get_orientation() == PDORIENT_VECTOR ) // 121194
                  {
                    iindex = raw_y_pixel/VECTOR_PIX_HEIGHT;
                  }
                  int count = tfn->get_pin_count (ph1->get_index(), iindex);
                  // fprintf ( stderr, "patterna_bgo start_selection(%3d,%3d) = pgid %d at count %d, seg %d\n",
                  //    butx, buty, ph1->get_id(), count,  ph1->get_seg() );
                  EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all

                  // keyd by column/count/position/(pgid)/(seg)
                  if ( ph1->get_type() == 'p' )
                  {
                    epoint->set_fail_ccpp ( getAppCol(),      // column
                                            count,            // count
                                            ufpd_pos,         // ufpd position
                                            ph1->get_pgid(),  // pid
                                            ph1->get_seg() ); // seg
                    if ( eng0 )
                    {
                      int bgc = pmod->get_uc_bcolor( 0, getAppCol(), iindex, ufpd_pos );  // count is wrong?
                      sprintf (sel_report, "Count[%d] Pin[%s]%s%s %s",
                               count, pmod->pinname( ph1->get_pgid()),
                               eng0->GetNumSlice() > 1 ? " Segment " : "",
                               eng0->GetNumSlice() > 1
                               ? (eng0->GetDomainName(ph1->get_seg())?eng0->GetDomainName(ph1->get_seg()):"")
                               : "", color_to_dspreg(bgc) );
                    }
                    else
                      sprintf (sel_report, "Count[%d] Pin[%s]",
                               count, pmod->pinname( ph1->get_pgid()));
                  }
                  else if ( ph1->get_type() == 'b' )
                  {
                    epoint->set_fail_ccpp ( getAppCol(),
                                            count,
                                            ufpd_pos,
                                            ph1->get_bus_pgid(0),
                                            ph1->get_seg() );
                    if ( eng0 )
                    {
                      sprintf (sel_report, "Count[%d]%s%s",
                               count,
                               eng0->GetNumSlice() > 1 ? " Segment " : "",
                               eng0->GetNumSlice() > 1
                               ? (eng0->GetDomainName(ph1->get_seg())?eng0->GetDomainName(ph1->get_seg()):"")
                               : "" );
                    }
                    else
                      sprintf (sel_report, "Count[%d]",
                               count );
                  }
                  else
                  {
                    pmod->reset_edit_point();
                    *sel_report = '\0';
                  }
                  // epoint->DebugDump();
                  //UpdateStatus( sel_report );
                }
              }
              else
              {
                pmod->reset_edit_point();
              }
              pd_controller *ctx = ofx->get_controller();
              if (ctx)
                ctx ->update_view_rcs( oldcol, getAppCol() );
            }
          }
        }
      }
    }
  }
}

void patterna_bgo::modify_selection ( int  , int  , int   )
{
}

void patterna_bgo::end_selection ( int  , int  , int   )
{
}

//  #####     ##     #####   #####  ######  #####   #    #          ######  #####
//  #    #   #  #      #       #    #       #    #  ##   #          #       #    #
//  #    #  #    #     #       #    #####   #    #  # #  #          #####   #    #
//  #####   ######     #       #    #       #####   #  # #          #       #####
//  #       #    #     #       #    #       #   #   #   ##          #       #   #
//  #       #    #     #       #    ######  #    #  #    # #######  #       #    #

// class pattern_frame:: public orientation_frame
// {
// protected :
//   evm_multimenu *menu_control;       // 4-12-94 VG


pattern_frame::pattern_frame ()
  : orientation_frame(),
    menu_control (NULL)
{
   app_rows = 1;   // max rows in app
   app_cols = 50;    // max cols in app
   local_rows = 1;
   local_cols = 50;
   setWidth ( -1, 1 );
   setHeight ( -1, 80 );
   update();
}

pattern_frame::~pattern_frame ()
{
  if (menu_control)
    {
      delete menu_control;
      menu_control = NULL;
    }

  if (local_coord)
    {
      delete local_coord;
      local_coord= NULL;
    }

//   if (dra)
//     { // remove event handler, because the other view will set its own.
//       XtRemoveEventHandler ( dra, XtAllEvents, True, (XtEventHandler)x_events, (XtPointer)this );
//       if ( blaster_pixmap != None )
//  {
//    XFreePixmap( XtDisplay(dra), blaster_pixmap );
//    blaster_pixmap = None;
//  }
//     }
}

void pattern_frame::set_pixel_time ( int64 value )
{
  if ( value < 0) return;

  sheet_view->set_pt( value ); // get new value
  // calc new start time ?? no its the same
  // calc new stop time
  int64 pix_hi = 10;
  if ( getWindowHeight() - getHeight(-1) > 0 )
    pix_hi = int64( getWindowHeight() - getHeight(-1) );
  sheet_view->set_set( sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt() ));

//   fprintf ( stderr, "pattern_frame::set_pixel_time(%lld) %lld %lld = %lld,  %d %d \n",
//          value, sheet_view->get_sst(), pix_hi,
//      sheet_view->get_set(), getWindowHeight(), getHeight(-1) );

  update_scrollbars(); // fix sb....
}

void pattern_frame::post_init()
{
  if (sheet_view)
    {
      // sheet_view->set_widgets ( da1, sb1, sb2 ); // d,v,h

      if ( local_coord == NULL )
    {
      local_coord = ( iCOORD* ) new ( iCOORD ); // make an integer COORD keeper

      Dimension width = 0, height = 0;
      XtVaGetValues ( sheet_view->get_widget(VCW_DRAW), XmNheight, &height, XmNwidth, &width, NULL );

      local_coord->swid = XtWindow( sheet_view->get_widget(VCW_DRAW) );
      //  fprintf ( stderr, "set_widgets () WID = 0x%X\n", local_coord->swid );
      local_coord->setLimits ( 0, 0, width, height );
      local_coord->setScaling ( 1.0, 1.0 );     // scaling
      local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
      local_coord->setViewportExtents ( width, height );

      setBgoPointers ( local_coord, gcm, None );
      setWindowExtents ( width, height );
      setHeight ( 0, height - getHeight(-1) ); // tricki

      resize_bpixmap ( width, height);
    }
   }
}

Gcm *pattern_frame::get_gcm()
{
  return ( local_gcm );
}

evm_multimenu *pattern_frame::get_menus()
{
  return menu_control;
}

iCOORD* pattern_frame::get_local_coord ()
{
  return local_coord;
}

void pattern_frame::clearWindow()
{
  if (sheet_view)
    if ( sheet_view->get_widget(VCW_DRAW) )
      XClearWindow ( XtDisplay(sheet_view->get_widget(VCW_DRAW)), XtWindow(sheet_view->get_widget(VCW_DRAW)) );
}

void pattern_frame::update()
{
  layoutMatrix();
  simpleConnect();
}

void pattern_frame::update_rc ( int num )  // for incremental updates
{
  // seek bgo's for this column, there should be 2, a header & data
  // the geometry hasnt changed, just the contents. refill, feel the joy.

  int arow = -1, acol = -1, count = 0;
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
    {
      if ( bgo_cache[count]->getSafe() == True )
        {
          arow = bgo_cache[count]->getAppRow();
          acol = bgo_cache[count]->getAppCol();
          if ( acol == num && arow <= 0 ) // just do the data row i.e. 0
        {
          // double buffer column draws now
          if ( get_blaster() == True && get_bpixmap() > 0 ) // prep the double buffer
            {
              local_coord->swid = get_bpixmap(); // reroute window id
              XRectangle clipit[1];
              clipit[0].x = bgo_cache[count]->xPos();   // clip area == bgo
              clipit[0].y = bgo_cache[count]->yPos();
              clipit[0].width = bgo_cache[count]->xExt();
              clipit[0].height = bgo_cache[count]->yExt();
              XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW) ),
                      (GC)gcm->get_GC(GCM_3),
                      0, 0, clipit, 1, Unsorted );
              XSetForeground ( XtDisplay(sheet_view->get_widget(VCW_DRAW)), (GC)gcm->get_GC(GCM_3), gcm->get_color(G_PBG) );
              XFillRectangle( XtDisplay(sheet_view->get_widget(VCW_DRAW)), get_bpixmap(),
                      (GC)gcm->get_GC(GCM_3),
                      clipit[0].x,     clipit[0].y,
                      clipit[0].width, clipit[0].height );
            }

          // do the actual drawing part...
          bgo_cache[count]->resetSafe();
          bgo_cache[count]->setSafe();
          stuff_bgo ( bgo_cache[count] ); // re-get contents
          bgo_cache[count]->show( 0,0,32000,32000 );  // dedisplay

          // and send it in.
          if ( get_blaster() == True && get_bpixmap() > 0 )
            {
              XRectangle clipit[1];
              clipit[0].x = bgo_cache[count]->xPos();   // clip area == bgo
              clipit[0].y = bgo_cache[count]->yPos();
              clipit[0].width = bgo_cache[count]->xExt();
              clipit[0].height = bgo_cache[count]->yExt();
              XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
                      (GC)gcm->get_GC(GCM_3),
                      0, 0, clipit, 1, Unsorted );
              XCopyArea( XtDisplay(sheet_view->get_widget(VCW_DRAW) ),
                 get_bpixmap(),
                 XtWindow(sheet_view->get_widget(VCW_DRAW)),
                 (GC)gcm->get_GC(GCM_3),
                 clipit[0].x, clipit[0].y,
                 clipit[0].width,clipit[0].height,
                 clipit[0].x, clipit[0].y );
              local_coord->swid = XtWindow(sheet_view->get_widget(VCW_DRAW) );
            }
        }
        }
    }
    }
  update_status_bar_after_rc_change(num); // 119017 05-02-2008 AE
}

void pattern_frame::DebugDump()
{
   fprintf ( stderr, "matrix_frame::DebugDump() size = %ld bytes, address = 0x%p\n",
         sizeof (matrix_frame), this );
   fprintf ( stderr, "local_rows = %d, local_cols = %d, app_rows = %d, app_cols = %d\n",
         local_rows, local_cols, app_rows, app_cols );
   fprintf ( stderr, "selected_row = %d, selected_col = %d, scroll_row = %d, scroll_col = %d\n",
         selected_row,selected_col,scroll_row, scroll_col);
   fprintf ( stderr, "window_width = %d, window_height = %d, expr_display = %d, move_dir = %d\n",
         window_width, window_height, expr_display, move_direction );
   fprintf ( stderr, "default_width = %d, default_height = %d, col0_width = %d, row0_height =%d\n",
         default_width, default_height, col0_width, row0_height);
   fprintf ( stderr, " created_rows = %d, created_cols = %d, drag_mode = %d\n",
         created_rows, created_cols, drag_mode );
   fprintf ( stderr, "local_gcm = 0x%p local_coord = 0x%p ", local_gcm, local_coord );
   if ( local_coord ) local_coord->DebugDump();
     else fprintf ( stderr, "\n");
   fprintf ( stderr, "bgo_cache = 0x%p, bgos = %d \n", bgo_cache, cache_length  );
   for ( int i=0; i<cache_length; i++ )
   {
      if ( bgo_cache[i] != NULL )
      {
          fprintf ( stderr, "    BGO %3d = ", i );
          bgo_cache[i]->DebugDump();
      } else
         fprintf ( stderr, "    BGO %3d 0x%p\n", i, bgo_cache[i] );
   }
   fprintf ( stderr, " user_widths =0x%p, widths_length = %d\n", user_widths, widths_length );
   if ( user_widths )
   {
      for ( int uw=0; uw<widths_length; uw++)
      {
         fprintf ( stderr, "%d  ", user_widths[uw]);
         if ( uw % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   }
   fprintf ( stderr, " user_heights = 0x%p, heights_length = %d\n", user_heights, heights_length );
   if ( user_heights )
   {
      for ( int uh=0; uh<heights_length; uh++)
      {
         fprintf ( stderr, "%d  ", user_heights[uh]);
         if ( uh % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   }
}

void pattern_frame::simpleConnect()
{
  int count = 0;
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
    if ( bgo_cache[count]->getSafe() == True )
      {
        stuff_bgo (bgo_cache[count] );
      }
    }
}

// SPR 135236 MEM - needed specific access to the patterna_bgo so we can get the sub scrollbar
patterna_bgo * pattern_frame::getAliasBgo()
{
  if (bgo_cache)
  {
    for ( int bgo_count=0; bgo_count < cache_length; bgo_count++ ) // safe the bgo_cache
    {
        if ( bgo_cache[bgo_count] != NULL  && bgo_cache[bgo_count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
        {
          return ( patterna_bgo*)bgo_cache[bgo_count];
        }
    }
  }
  return NULL;
}

void pattern_frame::layoutMatrix()
{
   int row = 0, column = 0, count = 0;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;
   const EVD_SetupColumn_t *cols = NULL;

   // get user_setup and setup the number of cols and the sizes
   pd_model *pmod = get_model(); // we get if from the model
   if (pmod)
     {
///unfolded_pindef *cupf = NULL;
       EVD_SetupDef *us = pmod->get_user_setup(); // get the user setup object
       if ( us )
     {
       app_cols = local_cols = us->NumColumns();    // get col num, the filtered version
       //      cols = us->GetColumns();             // get cols, the filtered set
       for (count=0; count < app_cols; count++ )    // collect col widths here too
         {
           setWidth ( count, pmod->get_gwidth(count) ); // copy in widths to use for columns
///cupf = pmod->get_fpindef (count); // what the unfolded EVD_SetupPinDef looks like
///if ( cupf )
///  {
///    fprintf ( stderr, "UFPD[%d] = ",count );
///    cupf->DebugDump();
///  }
         }
       setHeight ( -1, pmod->get_gheight() );              // get header height from setup
       setHeight ( 0, getWindowHeight() - getHeight(-1) ); // and recompute the rest of the height
     }
     }
   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   if (bgo_cache)
     for ( count=0; count < cache_length; count++ ) // safe the bgo_cache
       if ( bgo_cache[count] != NULL )
       {
     bgo_cache[count]->resetSafe();
     if ( bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
       {
         colhead_bgo *bgox = (colhead_bgo *)bgo_cache[count];
         delete bgox;
         bgox = NULL;
         bgo_cache[count] = NULL;
       }
     else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
       {
         patterna_bgo *bgoy = ( patterna_bgo*)bgo_cache[count];
         delete bgoy;
         bgoy = NULL;
         bgo_cache[count] = NULL;
       }
     else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
       {
         patterno_bgo *bgoz = ( patterno_bgo *)bgo_cache[count];
         delete bgoz;
         bgoz = NULL;
         bgo_cache[count] = NULL;
       }
       }

   local_bgo_counter = 0; // reset bgo_counter

   //// NOTE this frame has no column -1

   cumm_width = cumm_height = 0;
   row = -1;   // just do it (tm) we still need row -1, theroitecally
   column = 0; //  this has no column -1 anymore, we dont need it
   for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
     {
       getBgo( local_bgo_counter ); // makes sure the bgo_cache is big enough
       bgo_cache[local_bgo_counter] = (bgo_frame*)get_ch_bgo(); //this row only contains colheader bgos
       temp = bgo_cache[local_bgo_counter];
       if ( temp )
     {
       temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
       temp->setAppCoord ( row, column );
       temp->setSafe();
       local_bgo_counter++;
     }
       cumm_width += getWidth ( column );
       created_cols++;  // increment col count
       if ( cumm_width > window_width ) break;  // bail after we reach window edge
     }
   cumm_height += getHeight( row );
   for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
     {
       column = 0; //  -1; no col -1 anymore
       cumm_width = 0;
       for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
     {
       getBgo( local_bgo_counter );
       if ( get_us_coltype(column) == (int)EVD_ShowPins ) // something NORMALLY not done in layout...
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
       else if ( get_us_coltype(column) == (int)EVD_ShowEvent ) // something NORMALLY not done in layout...
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
       else if ( get_us_coltype(column) == (int)EVD_ShowPinRefs ) { // something NORMALLY not done in layout...
          bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
        }
       else
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_po_bgo(); // make a generic pat info bgo
       temp = bgo_cache[local_bgo_counter];
       if ( temp )
         {
           temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
           temp->setAppCoord ( row, column );
           temp->setSafe();
           if ( row == selected_row && column == selected_col )
         temp->setSelect(1);
           local_bgo_counter++;
         }
       cumm_width += getWidth ( column );
       if ( cumm_width > window_width ) break; // bail when whe reach window edge
     }
       cumm_width = 0;
       cumm_height += getHeight( row );
       created_rows++;  // increment row count
       if ( cumm_height > window_height ) break; // bail when whe reach window bottom
     }
   TR_DEBUG0 ( LWF_TOOL, BIT_23, 0,"EXIT capture_frame::layoutMatrix()");
}

void pattern_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
  //   int col_zero = getWidth ( -1 );
  //   setWidth ( 0, window_width - col_zero );  // change stop time too, VAL

  if ( window_width != width || window_height != height ) // change occured
    {
      resize_bpixmap ( width, height );
      if ( update_on_shrink )
    {
      draw_list_str("pf::setWindowExtents udos"); // DrawingAreas dont get expose on shrink 4-15-93
    }
    }
  if ( local_coord )
    {
      local_coord->setViewportExtents ( width, height );
      local_coord->setLimits ( 0, 0,  width+20, height+20 );// getMaxColPixel(), height+20 );
    }
  window_width = width;
  window_height = height;

  setHeight ( 0, window_height - getHeight(-1) ); // tricki

  update_scrollbars();

  // just redo the whole lot and be done with it...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if (pdc)
    {
      // pdc->link_scrolled ();
      pdc->time_scrollto ( myself(), sheet_view->get_sst() );
    }
}

void pattern_frame::draw_list_str ( const char *string )
{
  if ( string )
    {
      string = string;
      // fprintf ( stderr, "pf::draw_list_str(%s)\n", string );
    }
  draw_list();
}

void pattern_frame::draw_list()
{
  static int fing_busy = 0;
  Display *dpy = NULL;
  XRectangle clipit[1];

//   fprintf ( stderr, "pattern_frame::draw_list() serial %d, blaster = %d, lc = 0x%X\n", draw_serial++,  get_blaster(), local_coord);

  if ( get_local_coord() == NULL && get_view() != NULL )
    {
      post_init();
    }

  if ( fing_busy > 0 ) return;
  if ( local_coord == NULL ) return;
  if ( sheet_view == NULL ) return;

  fing_busy = 1;

  if ( get_blaster() == False
       || ( get_blaster() == True && get_bpixmap()< 0 ) )
    clearWindow();

  dpy = XtDisplay(sheet_view->get_widget(VCW_DRAW));

  if ( get_blaster() == True && get_bpixmap() > 0 )
    {       // prep the double buffer
      local_coord->swid = get_bpixmap(); // reroute window id
      // fprintf ( stderr, "pattern_frame::draw_list()p1, bl = %d local_coord->swid = 0x%X\n",
      //        sheet_view->get_blaster(), local_coord->swid );
      clipit[0].x = 0;
      clipit[0].y = 0;
      clipit[0].width =  getWindowWidth();
      clipit[0].height = getWindowHeight();
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_4), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_5), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_6), 0, 0, clipit, 1, Unsorted );

      XSetForeground (dpy, (GC)gcm->get_GC(GCM_3),  gcm->get_color(G_PBG) );
      XFillRectangle( dpy, get_bpixmap(),
              (GC)gcm->get_GC(GCM_3),
              0, 0,
              getWindowWidth(),
              getWindowHeight() );
    }

  int tempX = 0, largestX = 0;  // code to clear area where nothing is
  int tempY =0, largestY = 0;  // displayed... 8-2-93 VG
  for ( int row=0; row < cache_length; row++ )
    {
      if ( bgo_cache[row] != NULL )
    if (bgo_cache[row]->getSafe() == True )
      {
        bgo_cache[row]->show( 0,0,32000,32000 );
        tempX = bgo_cache[row]->xPos() + bgo_cache[row]->xExt();
        tempY = bgo_cache[row]->yPos() + bgo_cache[row]->yExt();
        if ( tempX > largestX ) largestX = tempX;
        if ( tempY > largestY ) largestY = tempY;
      }
    }

  if ( get_blaster() == True && get_bpixmap() > 0 )
    { // and send it in.
      clipit[0].x = 0;
      clipit[0].y = 0;
      clipit[0].width =  getWindowWidth();
      clipit[0].height = getWindowHeight();
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
      XCopyArea( dpy, get_bpixmap(),
         XtWindow(sheet_view->get_widget(VCW_DRAW)),
         (GC)gcm->get_GC(GCM_3),
         0, 0,
         getWindowWidth(),
         getWindowHeight(),
         0, 0 );
      local_coord->swid = XtWindow( sheet_view->get_widget(VCW_DRAW) );
//       fprintf ( stderr, "pattern_frame::draw_list()p2, bl = %d local_coord->swid = 0x%X, blaster = 0x%x, dims = %dx%d\n",
//      get_blaster(), local_coord->swid, get_bpixmap(),getWindowWidth(),
//       getWindowHeight() );
    }

  fing_busy = 0;
}

void pattern_frame::flush_bgo_cache()
{
  if( cache_length > 0 )
    {
      for(int indx=0; indx<cache_length; indx++)
        {
      bgo_cache[indx] = NULL;  // just unzip it in this class
        }
      cache_length = 0;
      delete bgo_cache;
      bgo_cache = NULL;
    }
}

bgo_frame* pattern_frame::userCreateBgo()
{
   return ( NULL );
}

bgo_frame* pattern_frame::getBgo ( int at_index )
{
  if ( at_index < 0 ) return ( NULL );
  if ( at_index >= cache_length )
      initCache ( at_index + 5 ); // expand array
  return ( bgo_cache[at_index] );
}

colhead_bgo *pattern_frame::get_ch_bgo()
{
  if ( local_coord == NULL ) return NULL;
  colhead_bgo *cbgo = new colhead_bgo ( local_coord, local_gcm, (orientation_frame *)this );
  if (cbgo)
    {
      cbgo->setPixmap ( local_icon );
      cbgo->setColors( G_TEXT, G_PLINE );
      cbgo->resetSafe();
    }
  return (cbgo);
}

patterna_bgo *pattern_frame::get_pa_bgo()
{
  if ( local_coord == NULL ) return NULL;
  patterna_bgo *pbgo = new patterna_bgo ( local_coord, local_gcm, (orientation_frame *)this );
  if (pbgo)
    {
      pbgo->setPixmap ( local_icon );
      pbgo->setColors( G_TEXT, G_PLINE );
      pbgo->resetSafe();
    }
  return (pbgo);
}

patterno_bgo *pattern_frame::get_po_bgo()
{
  if ( local_coord == NULL ) return NULL;
  patterno_bgo *pbgo = new patterno_bgo ( local_coord, local_gcm, (orientation_frame *)this );
  if (pbgo)
    {
      pbgo->setPixmap ( local_icon );
      pbgo->setColors( G_TEXT, G_PLINE );
      pbgo->resetSafe();
    }
  return (pbgo);
}

void pattern_frame::update_scrollbars()
{
  int64 maxt = 0;

  pd_model *pmod = get_model();
  if ( pmod )
    {
      local_view_data *lvd = pmod->get_local_engine( myself() );   // sheet/engine instance number
      if (lvd)
    {
      time_farm *tf = lvd->get_timefarm (0); // segmentnum ???
      if (tf)
        maxt = tf->get_max_time();
    }
    }

  int pix_hi = getWindowHeight() - getHeight(-1);
  int64 currentMax = maxt/sheet_view->get_pt() + pix_hi;

  // fprintf ( stderr, "pattern_frame::update_scrollbars() maxt=%lld, phi=%d, pt = %lld\n",
  //  maxt, pix_hi, sheet_view->get_pt() );

  if (( maxt > 0 ) && ( pix_hi>0 ) && sheet_view->get_pt() > 0 )  // max_time MUST be converted to pixels
  {
      int scrollbarMax = currentMax > SCROLL_MAX ? SCROLL_MAX : currentMax; // hnalband: SPR156546 - determine scroll bar maximum value.

      EVM_configure_scrollbar ( sheet_view->get_widget(VCW_SB1),
                                scrollbarMax, // max
                                pix_hi,   // slider
                                pix_hi/12,// step (arrow)
                                pix_hi    //  page (trench)
                                );
  }

  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB1), // refix start time
               (int)(sheet_view->get_sst()/sheet_view->get_pt()), False );

  EVD_SetupDef *us = get_user_setup(); // get the current user setup
  if ( us )
    {
      scroll_max = us->NumColumns();
      scroll_page = 2; // or some other fantasitc formulae
    }

  EVM_configure_scrollbar ( sheet_view->get_widget(VCW_SB2),
                scroll_max,
                scroll_page,
                1,
                scroll_page-1>0? scroll_page-1:1);  // fake it for the demo

  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB2), // refix column 7-7-04 VG
               getScrollCol(), False );

}

int pattern_frame::DragStart ( int xpos, int ypos, int modifier_key )
{
  setDropStatus( False );
  bgo_frame *selectedBgo = (bgo_frame*)findBgo ( xpos, ypos );
  if ( selectedBgo )
    {
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      if ( row == -1 )
    if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
      {
        if ( modifier_key & ControlMask )
          local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor );
        else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor );
        setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
        setDropStatus( True );
      }
    }
  return ( getDropStatus() );
}


void pattern_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key  )
{
  bgo_frame *selectedBgo = NULL;
  int mode = SMODE_MOVE; // move
  //   fprintf ( stderr, "capture_frame::DropSiteUpdate ( %d, %d ),
  //         getDropStatus() = %d\n", xpos,  ypos, getDropStatus() );
  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = (bgo_frame *)findBgo ( xpos, ypos );
      if ( selectedBgo )
    {
      SharedMemory::lock shmLock;
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      int udrag_row = getDragSource(EV_DRAG_ROW);
      int udrag_col = getDragSource(EV_DRAG_COL);
      if ( modifier_key & ControlMask ) mode = SMODE_COPY_MERGE;
      if ( modifier_key & ShiftMask ) mode = SMODE_MOVE_MERGE;

      // talk to the user_setup object to make the changes
        EVD_SetupDef  *us1 = get_user_setup();
        if ( mode == SMODE_MOVE_MERGE )
          {
        us1->MoveColumn ( udrag_col, col );
        us1->ProcessFilter(); // make the move visible
        pd_model *pmod = get_model();
        if (pmod)
          pmod->post_filter(us1);
          }
        else if ( mode == SMODE_COPY_MERGE )
          {
#ifdef WTF
          column_def *xcol = us1->get_col (udrag_col );
          if (xcol)
            {
               column_def *ycol = xcol;
               us1->insert ( col, ycol );
            }
#endif
          }
      // fprintf ( stderr, "drag = %d, %d,  Drop = %d, %d,   mode = %d\n",
      //   udrag_row, udrag_col, row, col, mode );
    }
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      //reload_data_source();  // number of rows may have changed
      update();
      //time_base->horz_scrollbar_to_current_stats();
      draw_list_str("pf::DropSiteUpdate");
    }
}

void pattern_frame::startDragArea( int at_x, int at_y, int modifier_key ) // for resizing r/c 6-16-93 VG
{
   drag_mode = NO_RESIZE_ZONE;
   bgo_frame *target = findBgo( at_x, at_y );  // look for the bgo under the cursor
   if ( target )
     {
       if ( modifier_key & ShiftMask )
     {
       drag_mode = NO_RESIZE_ZONE;  // reset mode
       return; // only has operations in other mode.
     }
       drag_mode = target->reportResizeZone( at_x, at_y );  // find orientation
       if ( drag_mode == RIGHT_RESIZE_ZONE )
     {
       local_gcm->change_window_cursor ( local_coord->swid, gcm_hresize_cursor ); // 1-11-94 VG
       old_drag_value = at_x;
       drag_origin_pixel = at_x;
       drag_origin_rc = target->getAppCol();
       XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               at_x, 0, at_x, window_height );  // draw 1st drag line
     }
       else if ( drag_mode == BOTTOM_RESIZE_ZONE ) // where going up and down...
     {
       local_gcm->change_window_cursor ( local_coord->swid, gcm_vresize_cursor );
       old_drag_value = at_y;
       drag_origin_pixel = at_y;
       drag_origin_rc = target->getAppRow();
       XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, at_y, window_width, at_y  );  // draw 1st drag line
     }
     }
}

void pattern_frame::mouse_double_click ( int, int )  // 89294
{
  xselect *epoint = NULL;
  pd_model *pmod = get_model();
  if (pmod)
    {
      epoint = pmod->get_edit_point();
      if (epoint)// find out what type column this is from the epoint
    {
      if ( epoint->selecttype() == SEL_PIN_DATA ) // its pat alias data
        {
        }
      if ( epoint->selecttype() == SEL_EVENT_DATA ) // its a triggerref
        {
        }
      if ( epoint->selecttype() == SEL_DSP_REFS_DATA ) // its a dspref
         {
         }
      else if ( epoint->selecttype() == SEL_RC_DATA ) // its possibly what we want
        {
          spawn_editor ( (EVD_SetupColTypes)epoint->coltype() );
        }
    }
    }
}

void pattern_frame::ox_events ( Widget dav, XtPointer lframe, XEvent *event )
{
  static int first_expose = False;
  pattern_frame* frame = ( pattern_frame*)lframe;
  bgo_frame *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  static Time oldtime; // 11-3-93 VG
  Gcm *igcm = frame->get_gcm();
  // XRectangle Rc[1];
  Dimension width = 0, height = 0;
  static int an_x = 0, an_y = 0, la_x = 0, la_y = 0, dragon = 0; // for drag ops
  colhead_bgo *bgo1 = NULL;
  patterno_bgo *bgo2 = NULL;
  patterna_bgo *bgo3 = NULL;
  static int64 start_time = 0, stop_time = 0; // for zooming, measuring

  switch ( event->type )
    {
    case Expose :
      if (  first_expose == False )
    {
      if ( frame->get_local_coord() == NULL && frame->get_view() )
        {
          frame->post_init();
          first_expose = True;
        }
    }

      do { ; } // to compress the expose events in the queue ??
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->draw_list_str("pf::expose");
      break;

    case ConfigureNotify :
      {
    int prev_h = frame->getWindowHeight();
    int prev_w = frame->getWindowWidth();
    if ( event->xconfigure.width < prev_w || event->xconfigure.height < prev_h )
      {
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
        frame->update();
        frame->draw_list_str("pf::cn");
      }
    else
      {
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
        frame->update();
      }
      }
    break;

    case ButtonPress:
      if ( event->xbutton.button == 1 )
    {
      if ( event->xbutton.x > frame->getWidth(PIN_COL)
           && ((event->xbutton.state & ShiftMask ) ||( event->xbutton.state & ControlMask ) )
           )
        {
          lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (lastTh )
        {
          lastTh->setSelect(0);
          lastTh->show();
          frame->setAppSelect( -2,-2);
        }

          // start measure or zoom operation
          // save the real time
          an_x = 0; // event->xbutton.x;  // cache anchor point, etc
          an_y = event->xbutton.y;
          la_x = frame->getWindowWidth(); // event->xbutton.x;
          la_y = event->xbutton.y;
          dragon = DRAG_ARMED; // armed for action on drag...
          pd_view_control *viewx = frame->get_view();
          if ( viewx )
        start_time = viewx->get_sst()+((event->xbutton.y-frame->getHeight(PIN_COL))* viewx->get_pt());
        }
      else // normal m1 operations - defer to bgos.
        {
          dragon =  DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
          selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
          if ( selectedBgo )  // see if we have a bgo to select, for a variety of reasons.
        {
          int iAppRow = selectedBgo->getAppRow();//AA.
          int iAppCol = selectedBgo->getAppCol();//AA.

          lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (lastTh )
            if ( lastTh != selectedBgo ) // if so, unselect it.
              {
            lastTh->setSelect(0);
            lastTh->show();
              }

          if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
            {
              bgo1 = (colhead_bgo*)selectedBgo;
            int info = bgo1->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );

            bool bUpdateInfoByPin = info&0x11;
            if(bUpdateInfoByPin)
            {
              UpdateHeader(info);
            }

            selectedBgo = findBgoCoord(iAppRow, iAppCol);
            bgo1 = (colhead_bgo*)selectedBgo;


            bool bPinsCol = info&0x01;
            if(bPinsCol)
            {
              bgo1->SelectPin(event->xbutton.x);
            }

            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              bgo3 = (patterna_bgo*)selectedBgo;
            //bgo3->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );//AA.
            bgo3->start_selection_pin ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
            {
              bgo2 = (patterno_bgo*)selectedBgo;
              bgo2->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }

          // selectedBgo->setSelect(1);   // try to set this BGO to selected
          // selectedBgo->show();         // and process the real selected BGO
          //frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());//AA.commented
          frame->setAppSelect( iAppRow, iAppCol);//AA.

          if ( DoubleClickAction(event->xbutton.time, oldtime, delta_click2) )  // simp edit 89294
                    {
            frame->mouse_double_click( iAppRow, iAppCol);//AA. //selectedBgo->getAppRow(), selectedBgo->getAppCol());
            }
        }
        }
      oldtime = event->xbutton.time;  // collect double click info.
    }

      if ( event->xbutton.button == 2 )
    { // DND support
      int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
      if ( is_wacked == False ) // else were resizing sumthin.
        {
          XRectangle Rbc[1];   // reset clipping rect so you can see the xor-line
          Rbc[0].x = Rbc[0].y = 0;
          Rbc[0].width = Rbc[0].height = 32000;
          XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rbc, 1, Unsorted );
          frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
    }
      break;

    case LeaveNotify :
      {
    frame->DragCancel();
    frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
    break;

    case ButtonRelease:
      if (event->xbutton.button == 1 )
    {
      if ( event->xbutton.x > frame->getWidth(PIN_COL)
           && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ) )
           )
        {
          if ( dragon == DRAG_INPROGRESS ) // a drag operation was in progress, stop it
        {
          frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y ); // undraw last
          an_x = 0;
          an_y= 0;
          la_x= 0;
          la_y= 0; // reset all values
          dragon = DRAG_DISARMED;
          // save current real time as stop time
        }
          pd_view_control *viewx = frame->get_view();
          if ( viewx )
        stop_time = viewx->get_sst()+((event->xbutton.y-frame->getHeight(PIN_COL))* viewx->get_pt());

          if ( event->xbutton.state & ShiftMask) // retro - measure report
        {
          static char buff_t[128];
          pd_model *pmod =frame->get_model();
          int64 tpp = frame->get_view()->get_pt();
          if (pmod)
            {
              EVO_PatternDebug *pdo = pmod->get_patterndebug();
              if (pdo)
            {
              if (start_time < stop_time )
                sprintf (buff_t, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                     feng ( pdo->TicksToTime ( start_time )),
                     feng ( pdo->TicksToTime ( stop_time )),
                     feng ( pdo->TicksToTime (stop_time - start_time)),
                     feng ( 1.0/fabs(pdo->TicksToTime (stop_time-start_time) )));
              else
                sprintf (buff_t, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                     feng ( pdo->TicksToTime ( stop_time )),
                     feng ( pdo->TicksToTime ( start_time )),
                     feng ( pdo->TicksToTime (start_time - stop_time) ),
                     feng ( 1.0/fabs( pdo->TicksToTime (start_time - stop_time) )) );
              UpdateStatus (buff_t);
            }
            }
        }
          else if ( event->xbutton.state & ControlMask ) // retro zoom
        {
          pd_controller *cx = frame->get_controller(); // get pointer to controller
          if (cx)
            cx->zoom_view ( frame->myself(), start_time, stop_time );
        }

          start_time = 0;
          stop_time = 0;

        }
      else
        {
          selectedBgo = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (selectedBgo)
        {
          if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
            {
              bgo1 = (colhead_bgo*)selectedBgo;
              bgo1->end_selection  ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              bgo3 = ( patterna_bgo*)selectedBgo;
              bgo3->end_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
            {
              bgo2 = ( patterno_bgo*)selectedBgo;
              bgo2->end_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
        }
        }
    }
      if ( event->xbutton.button == 2 )
        {
      frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
      frame->stopDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
      break;

    case MotionNotify:
      if ( event->xmotion.state & Button1Mask )  // see if we got the right button
    {
      if ( event->xbutton.x > frame->getWidth(PIN_COL)
           && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ) ) )
        {
          if ( dragon == DRAG_ARMED ) // check to see if we move more than tolerence
        {
          if ( abs ( an_x - event->xmotion.x ) > DRAG_TOL || abs ( an_y - event->xmotion.y ) > DRAG_TOL )
            {
              dragon = DRAG_INPROGRESS; // we triggered it!
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, event->xmotion.y );
              //la_x = event->xmotion.x;
              la_y = event->xmotion.y;
            }
        }
          else if (dragon == DRAG_INPROGRESS )  // were in a drag situation, update it
        {
          if ( la_x != event->xmotion.x || la_y != event->xmotion.y ) // do it on deltas.
            {
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, event->xmotion.y );
              // la_x = event->xmotion.x;
              la_y = event->xmotion.y;
            }
        }
          TR_DEBUG5 ( LWF_TOOL, BIT_16, 0, "pattern_frame::ox_events() MotionNotify d%d : %d,%d,%d,%d ",
              dragon, an_x, an_y, la_x,la_y );
        }
      else // normal m1 operations - defer to bgos.
        {
          selectedBgo = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (selectedBgo)
        {
          if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
            {
              bgo1 = (colhead_bgo*)selectedBgo;
              bgo1->modify_selection  (event->xmotion.x, event->xmotion.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              bgo3 = (patterna_bgo*)selectedBgo;
              bgo3->modify_selection ( event->xmotion.x, event->xmotion.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
            {
              bgo2 = (patterno_bgo*)selectedBgo;
              bgo2->modify_selection ( event->xmotion.x, event->xmotion.y, event->xbutton.state );
            }
        }
        }
    }
      if ( event->xmotion.state & Button2Mask )
        {
      frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
      break;
    case KeyPress :
      {
    pd_controller *pdc = frame->get_controller(); // get pointer to controller
    if ( pdc )
      {
        // Insert key-event characters at the cursor or selection
        // Complete the current entry and move the entry cell
        pdc->selfInsertAP( frame, event, NULL, 0 );
      }
      }
    break;
    }
}

colhead_bgo *pattern_frame::safe_ch_cast( bgo_frame *bgox )
{
  if (bgox)
    {
      if ( bgox->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
    return (colhead_bgo *)bgox;
    }
  return NULL;
}

patterna_bgo *pattern_frame::safe_pa_cast( bgo_frame *bgox )
{
  if (bgox)
    {
      if ( bgox->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
    return ( patterna_bgo *)bgox;
    }
  return NULL;
}

patterno_bgo *pattern_frame::safe_po_cast( bgo_frame *bgox )
{
  if (bgox)
    {
      if ( bgox->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
    return ( patterno_bgo *)bgox;
    }
  return NULL;
}

void pattern_frame::stuff_bgo ( bgo_frame *cellx )
{
  pd_model                  *pmod = NULL;
  colhead_bgo               *chb = NULL;
  time_farm                 *tfn = NULL;
  patterna_bgo              *pab = NULL;
  patterno_bgo              *pob = NULL;
  int                       base_color = G_BORDER;
  EVD_SetupDef              *us = NULL;
  const EVD_SetupColumn_t   *cdn = NULL;
  //const EVD_SetupPinrec_t   *pins= NULL;
  int mee = -1;


  if ( cellx )
  {
    pmod = get_model(); // we get if from the model
    if (pmod)
    {
      EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(myself());//AA.

      xselect *epoint = pmod->get_edit_point();
      us = pmod->get_user_setup(); // get the user setup object
      if ( us )
      {
        int arow = cellx->getAppRow(); // lookup cell location
        int acol = cellx->getAppCol();
        if ( arow == -1 ) // its a column header
        {               // lookup info from user_setup
          chb = safe_ch_cast( cellx ); // cast to the right kind of bgo
          if (chb)
          {
            if ( chb->get_parent() )
                mee = chb->get_parent()->myself(); // get engine instance number
            cdn = us->GetColumns(); // get the column def
            if (cdn)
            {
              chb->set_vsid ( cdn[acol].Seg ); // encode seg num, so its the right color
              if ( cdn[acol].Type != EVD_ShowPins && cdn[acol].Type != EVD_ShowEvent
                  && cdn[acol].Type !=EVD_ShowPinRefs) //a simple title (not pins, trigger, or dsp refs)
              {
                chb->alloc_num (1); // alloc slot
                chb->set_str( 0, 0, icolnames( cdn[acol].Type), -1 );
              }
              else if ( cdn[acol].Type == EVD_ShowEvent ) // its a triggerref data header
              {
                int nn=0, ntrig = pmod->num_triggerref_names ();
                if ( ntrig == 0 )
                {
                    chb->alloc_num (1); // alloc slot
                    chb->set_str( 0, 0, icolnames( cdn[acol].Type), -1 );
                }
                else
                {
                    int escroll = pmod->get_shd_scroll(acol); // what is the current scroll position ?
                    int slots = (ntrig+1)-escroll; // what do we have to display?
                    chb->alloc_num (slots); // alloc slots -- this need to be columns/char/trs
                    for ( nn=0; nn<slots; nn++) // draw triggerref names in header, scrolled.
                        chb->set_str( nn, -1, pmod->get_triggerref_name(nn+escroll), -1 );
                }
              } // done with event header
              /*
              else if ( cdn[acol].Type == EVD_ShowDspRefs ) // its a dsp data header
              {
                // DSP is not supported
                int nn=0, ndsp = pmod->num_dspref_names ();
                if ( ndsp == 0 )
                {
                  chb->alloc_num (1); // alloc slot
                  chb->set_str( 0, 0, icolnames( cdn[acol].Type), -1 );
                }
                else
                {
                  int escroll = pmod->get_shd_scroll(acol); // what is the current scroll position ?
                  int slots = ndsp-escroll; // what do we have to display?
                  chb->alloc_num (slots); // alloc slots -- this need to be columns/char/trs
                  for ( nn=0; nn<slots; nn++) // draw triggerref names in header, scrolled.
                      chb->set_str( nn, -1, pmod->get_dspref_name(nn+escroll), -1 );
                }


              } // done with dsp ref header
              */
              else if ( cdn[acol].Type == EVD_ShowPinRefs ) // its a dsp data header
              {
                // SPR 154965 pinRef header output
                // SPR 160572 in header pin ref names should be displayed per column
                std::vector<std::string> pinRefNameArr = pmod->findPinRefNameArr(eng0,cdn[acol].Seg );
                int pinRefNameSize = pinRefNameArr.size();
                if (pinRefNameSize)
                {
                  chb->alloc_num (pinRefNameSize);
                  for ( int i = 0; i < pinRefNameSize; ++i)
                  {
                    chb->set_str( i, -1, pinRefNameArr[i].c_str(), -1 );
                  }
                }
                else
                {
                  chb->alloc_num (1);
                  chb->set_str( 0, -1, icolnames( cdn[acol].Type), -1 );
                }
              }

              else if ( cdn[acol].Type == EVD_ShowPins ) // its a vector data header
              {
                int pp=0, pc = 0, /*pmax=0,*/ color = -1;
                //pins = cdn[acol].PinDef->GetPins();
                //pmax = cdn[acol].PinDef->NumPins(); ///NumColumns();

                // SharedMemory::lock shmLock; // for pgid getname
                // note : pp counts pins, pc counts slots

                unfolded_pindef *upc = pmod->get_fpindef ( acol );
                // fprintf ( stderr, " pmod->get_fpindef ( %d ) = %X\n", acol, upc );
                if ( upc )
                {
                  chb->alloc_num ( upc->end() ); // alloc slots -- this need to be columns
                  for ( pp=0; pp<upc->get_num(); pp++)
                  {
                    switch ( upc->get_type(pp) )
                    {
                      case 'b' : // bus, send name, ack fails
                        // if any pin in the bus fails, color the bus name red
                        if ( upc->get_bus_npins(pp) > 0 ) // only draw one title
                            chb->set_str( pp, -1,
                                cdn[acol].PinDef->BusName(upc->get_busid(pp)),
                                upc->get_fail(pp) > 0 ? G_FAIL : -1 );
                        break;
                      case 'p' : // pin, send name, ack fails
                        chb->set_str( pp, -1,
                            (char*) pmod->pinname(upc->get_pgid(pp)),
                            upc->get_fail(pp) > 0 ? G_FAIL : -1 );
                        break;
                      case 's' : // space - take up...
                        chb->set_str( pp, -1, "", -1 );
                        break;
                    } // if type
                  } // for pp
                } // if upc
                chb->set_scroll_value ( pmod->get_shd_scroll (acol) );
              } // done with pin header
            } // else fprintf ( stderr, "stuff_bgo[%d,%d] no cdn\n", arow, acol );
          } // else fprintf ( stderr, "stuff_bgo[%d,%d] no  chb\n", arow, acol );
        } // if row == -1
        else // arow == 0
        {
          cdn = us->GetColumns(); // get the column def
          if (cdn)
          {
            int tpix = 0, spix = 0, epix = 0, lcolor = G_BORDER, bcolor = 0;
            base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
            if ( cdn[acol].Type != EVD_ShowPins && cdn[acol].Type != EVD_ShowEvent
              && cdn[acol].Type != EVD_ShowPinRefs ) // simple data col
            {
              pob = safe_po_cast(cellx);
              if (pob) // unpack timefarm & strings
              {
                if ( pob->get_parent() )
                  mee = pob->get_parent()->myself(); // get engine instance number

                tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
                if (tfn) // unpack timefarm & strings
                {
                  /**/
                  p_head& phead_1 = pmod->get_selected_pin_1();
                  EVD_PinInfo* pin_info = NULL;
                  {
                    SharedMemory::lock shmLock;
                    pin_info = getPinInfo(&phead_1);//AA.
                    if(pin_info == NULL)
                    {
                      return;
                    }
                  }
                  // SPR 155421
                  int iRatio = 1;
                  //int iRatio = pin_info->GetPinDataRatio();
                                  //cout<<"stuff_bgo: selected pin ratio = "<<iRatio<<endl;
                  /**/

                  int ll = 0, numt = tfn->get_num();
                  int pin_num_cycles = numt * iRatio;//AA.
                  int pI = phead_1.get_index();//AA.//get_pgid()?
                  int epix_p, spix_p, tpix_p;//AA.

                  //cout<<"stuff_bgo: pin number = "<<pI<<endl;

                  for ( ll=0; ll <pin_num_cycles; ll++)//AA.
                  //for ( ll=0; ll <numt; ll++)//commented by AA
                  {
                    //tpix = tfn->get_text_pix(ll);
                    //spix = tfn->get_start_pix(ll);
                    //epix = tfn->get_stop_pix(ll);

                    int ll_1 = ll/iRatio;

                    // next three int iRatio is added
                    epix = tfn->get_stop_pin_pix (pI, ll, iRatio);//AA.
                    spix = tfn->get_start_pin_pix(pI, ll, iRatio);//AA.
                    tpix = tfn->get_text_pin_pix (pI, ll, iRatio);//AA.

                    if ( ll == 0 )
                        if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up

                    bcolor = 0;
                    lcolor = G_BORDER;

                    if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 ) lcolor = G_FRAME; // a frame line

                    if ( cdn[acol].Type == EVD_ShowVector // uneditable columns
                        || cdn[acol].Type == EVD_ShowPeriod
                        || cdn[acol].Type == EVD_ShowCTime // 89294
                        || cdn[acol].Type ==EVD_ShowCount
                        || cdn[acol].Type ==EVD_ShowPatName
                        || cdn[acol].Type ==EVD_ShowEVOLine )
                    {
                      bcolor = G_COLRO;
                    }
                    else if ( epoint ) // editable ones can be selected
                    {
                      if ( epoint->selecttype() == SEL_RC_DATA // not in pat alias
                          && epoint->colnumber() == acol      // do whole col selection
                          && epoint->segment() == cdn[acol].Seg
                          && epoint->start_count() ==  tfn->get_pin_count(pI, ll) )
                      bcolor = G_CSELECT;
                    }

                    if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT2 ) // failing count
                    {
                      if ( bcolor == G_CSELECT )
                        bcolor = G_SELFAIL;  //failed and selected!
                      else
                        bcolor =  G_FAIL; // else just failed
                    }

                    if ( bcolor > 0 )
                    {
                      pob->add_frect (bcolor,  // int color,
                          False,  // int dash,
                          0,      // int x1,
                          spix,   // int y1,
                          pob->xExt()-1, // int x2,
                          epix ); // int y2
                    }

                    // pob->draw_hline ( lcolor, 0, pob->xExt(), tfn->get_stop_pix(ll));
                    // iRatio is added
                    if ( tfn->get_pin_flag(pI,ll, iRatio) & CF_BIT0 ) //do frame line
                        pob->draw_fline ( lcolor, 0, pob->xExt(), spix );
                    else
                        pob->draw_hline ( lcolor, 0, pob->xExt(), spix );

                    if ( epix - spix > 14 ) // stop text if too small
                      switch (cdn[acol].Type )
                      {
                        case EVD_NoColumnType :
                          break;
                        case EVD_ShowPins  :
                          break;
                        case EVD_ShowVector : pob->add_text(pmod->get_tindex
                                                      (mee, cdn[acol].Seg, ll_1),
                                                      4, tpix, base_color, pob->xExt()-10 );
                          break;
                        case EVD_ShowPeriod : pob->add_text(pmod->get_tperiod_ratio//AA
                                                      (mee, cdn[acol].Seg, ll_1,iRatio),
                                                      4, tpix, base_color, pob->xExt()-10 );
                          break;
                        case EVD_ShowCTime : pob->add_text(pmod->get_ctime_pin
                                                      (mee, cdn[acol].Seg, pI, ll),
                                                      4, tpix, base_color, pob->xExt()-10 );
                          break;
                        case EVD_ShowLabel :
                          {
                            if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 )
                                base_color = G_RPT;
                                pob->add_text(pmod->get_label
                                            (mee, cdn[acol].Seg, ll_1),
                                            4, tpix, base_color, pob->xExt()-10 );
                                base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                          }
                          break;
                        case EVD_ShowWFTRef :
                          {
                            if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 )
                              base_color = G_RPT;
                              pob->add_text(pmod->get_wft
                                          (mee, cdn[acol].Seg, ll_1),
                                          4, tpix, base_color, pob->xExt()-10 );
                              base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                          }
                          break;
                        case EVD_ShowUInst :
                          {
                            if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 )
                              base_color = G_RPT;
                              pob->add_text(pmod->get_ucode
                                          (mee, cdn[acol].Seg, ll_1),
                                          4, tpix, base_color, pob->xExt()-10 );
                              base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                          }
                          break;
                        case EVD_ShowEvent :
                          {
                          if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 )
                              base_color = G_RPT;
                              pob->add_text(pmod->get_event
                                          (mee, cdn[acol].Seg, ll_1),
                                          4, tpix, base_color, pob->xExt()-10 );
                              base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                          }
                          break;
                        case EVD_ShowCount : pob->add_text(pmod->get_tcount_pin
                                                        (mee, cdn[acol].Seg, pI, ll),
                                                        4, tpix, base_color, pob->xExt()-10 );
                          break;
                        case EVD_ShowComment :
                          {
                            if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 )
                              base_color = G_RPT;
                            pob->add_text(pmod->get_comment
                                                  (mee, cdn[acol].Seg, ll_1),
                                                  4, tpix, base_color, pob->xExt()-10 );
                                                  base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                          }
                          break;
                        case EVD_ShowPatName : pob->add_text(pmod->get_patname
                                                        (mee, cdn[acol].Seg,ll_1),
                                                        4, tpix,  base_color, pob->xExt()-10 );
                          break;
                        case EVD_ShowEVOLine : pob->add_text(pmod->get_evonum
                                                        (mee, cdn[acol].Seg, ll_1),
                                                        4, tpix, base_color, pob->xExt()-10 );
                          break;
                        default: pob->add_text ( " ", 4, tpix, G_BORDER, pob->xExt()-10 );  break;
                      } // col type
                  } // for ll
                } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
              }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );
            }
            else if ( cdn[acol].Type == EVD_ShowEvent ) // its triggerrefs - do something truely special.
            {
              pab = safe_pa_cast(cellx);
              if (pab) // unpack timefarm & strings
              {
                if ( pab->get_parent() )
                    mee = pab->get_parent()->myself(); // get engine instance number

                tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
                if (tfn) // unpack timefarm & strings
                {
                  /**/
                  p_head& phead_1 = pmod->get_selected_pin_1();
                  EVD_PinInfo* pin_info = NULL;
                  {
                    SharedMemory::lock shmLock;
                    pin_info = getPinInfo(&phead_1);//AA.
                    if(pin_info == NULL)
                    {
                      return;
                    }
                  }
                  // SPR 155421
                  int iRatio = 1;
                  //int iRatio = pin_info->GetPinDataRatio();
                  //cout<<"stuff_bgo: selected pin ratio = "<<iRatio<<endl;
                  /**/

                  lcolor = G_PTEXT;
                  int ll = 0, numt = tfn->get_num();
                  /**/
                  int pin_num_cycles = numt * iRatio;//AA.
                  int pI = phead_1.get_index();//AA.//get_pgid()?
                  int epix_p, spix_p, tpix_p;//AA.

                  //cout<<"stuff_bgo: event: pin number = "<<pI<<endl;

                  for ( ll=0; ll <pin_num_cycles; ll++)//AA.
                  /**/
                  //for ( ll=0; ll <numt; ll++)
                  {
                    base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                    //epix = tfn->get_stop_pix(ll);
                    //spix = tfn->get_start_pix(ll);
                    //tpix = tfn->get_text_pix(ll);

                    int ll_1 = ll/iRatio;

                    // next three int iRatio is added
                    epix = tfn->get_stop_pin_pix(pI, ll, iRatio);//AA.
                    spix = tfn->get_start_pin_pix(pI, ll, iRatio);//AA.
                    tpix = tfn->get_text_pin_pix(pI, ll, iRatio);//AA.


                    if ( ll == 0 )
                      if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up

                    // iRatio is added
                    if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 )
                      lcolor = G_FRAME; // a frame line
                    else if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT2 )
                      lcolor = G_FAIL; // a fail count
                    else
                      lcolor = G_BORDER;
                    if (tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 ) // frame line
                        pab->draw_fline ( lcolor, 0, pab->xExt(), spix );
                    else
                        pab->draw_hline ( lcolor, 0, pab->xExt(), spix );
                    if ( epix - spix > 14 )  // stop text if too small
                    {
                      // from here, across is triggerRefIds(I guess)
                      // and down is the typical vector thingie.
                      EVO_PatternDebug *pdo = pmod->get_patterndebug();
                      if (pdo)
                      {
                        int ewhere = 0, eols = 0, emax = 0, escroll = 0;

                        emax = pmod->num_triggerref_names(); // how many total
                        if ( emax > 0 )
                          emax++; // add one if more than zero TriggerRerfs

                        if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 ) // are we on a ro count?
                          base_color = G_RPT;

                        pab->set_scroll_max(emax);  // fiX0r scrollbar, if any
                        escroll = pmod->get_shd_scroll(acol); // this was the old sb value

                        ////// shouldnt need the +1 below ...
                        for ( eols=0; eols<emax+1; eols++)  // and render trig cols
                        {
                          ewhere = eols+escroll; // local index
                          if ( (PCHAR_WIDTH *eols) + PCHAR_WIDTH > pab->xExt() )
                            break; // overflow, stop drawing across
                          if ( eols+escroll > emax )
                            break; //duh indexing!

                          lcolor = -1; // init color for rectange, default - none.
                          // iRatio is added
                          if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT2 ) // failing count
                          {
                            lcolor =  G_FAIL; // else just failed
                          }
                          if ( epoint ) // is this selected, has higher    //  precidence than fail, but blend'm
                          {
                            if ( epoint->selecttype() == SEL_EVENT_DATA
                              && epoint->colnumber() == acol
                                && epoint->segment() == cdn[acol].Seg
                                && epoint->start_char() == ewhere
                                  && epoint->get_fail_count() == tfn->get_pin_count(pI, ll))
                            {
                              if ( lcolor == G_FAIL )
                                lcolor = 25; //failed and selected!
                              else
                                lcolor = G_CSELECT; // just select
                            }
                          }

                          if (lcolor > 0) // background rect is required...
                          {
                            pab->add_frect ( lcolor, // int color,
                                False,  // int dash,
                                (eols * PCHAR_WIDTH), // cols... x1,
                                spix,   // int y1,
                                (eols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                epix ); // int y2
                          }
                          const char* evdat = pmod->get_uc_event (mee, cdn[acol].Seg, ll_1, ewhere );
                          pab->add_text ( evdat,
                              (eols * PCHAR_WIDTH)+2,
                              tpix,
                              base_color,
                              pab->xExt()-10 );
                        } // for
                      }// if pdo exists
                    } // if (epix - spix > 14) ie text is displayable
                  }// for num ll (timefarm rows)
                } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
              }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );

            }

            else if ( cdn[acol].Type == EVD_ShowPinRefs ) // its dsp refs - do something equally special.
            {
              pab = safe_pa_cast(cellx);
              if (pab) // unpack timefarm & strings
              {
                if ( pab->get_parent() )
                  mee = pab->get_parent()->myself(); // get engine instance number
                tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
                if (tfn) // unpack timefarm & strings
                {
                  /**/
                  p_head& phead_1 = pmod->get_selected_pin_1();
                  EVD_PinInfo* pin_info = NULL;
                  {
                    SharedMemory::lock shmLock;
                    pin_info = getPinInfo(&phead_1);//AA.
                    if(pin_info == NULL)
                    {
                      return;
                    }
                  }
                  // SPR 155421
                  int iRatio = 1;
                  //int iRatio = pin_info->GetPinDataRatio();
                  //cout << "stuff_bgo: selected pin ratio = "<< iRatio <<endl;
                  /**/

                  lcolor = G_PTEXT;
                  int ll = 0, numt = tfn->get_num();
                  /**/
                  int pin_num_cycles = numt * iRatio;//AA.
                  int pI = phead_1.get_index();//AA.//get_pgid()?
                  int epix_p, spix_p, tpix_p;//AA.

                  //int sCnt = eng0->GetNumSlice();
                  //cout<< "stuff_bgo: event: pin number = " << pI <<
                  //    " pin_num_cycles: " << pin_num_cycles <<
                  //    " sliceCnt: " << sCnt <<
                  //  endl;

                  for ( ll=0; ll <pin_num_cycles; ll++)//AA.
                  /**/
                  //for ( ll=0; ll <numt; ll++)
                  {
                    base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                    //epix = tfn->get_stop_pix(ll);
                    //spix = tfn->get_start_pix(ll);
                    //tpix = tfn->get_text_pix(ll);

                    int ll_1 = ll/iRatio;

                    // next three int iRatio is added
                    epix = tfn->get_stop_pin_pix (pI, ll, iRatio);//AA.
                    spix = tfn->get_start_pin_pix(pI, ll, iRatio);//AA.
                    tpix = tfn->get_text_pin_pix (pI, ll, iRatio);//AA.

                    if ( ll == 0 )
                      if ( tpix < 15 && epix > 15 )
                        tpix = 15; // make sub cycle text show up

                    // iRatio is added
                    if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 )
                      lcolor = G_FRAME; // a frame line
                    else if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT2 )
                      lcolor = G_FAIL; // a fail count
                    else
                      lcolor = G_BORDER;

                    if (tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 ) // frame line
                      pab->draw_fline ( lcolor, 0, pab->xExt(), spix );
                    else
                      pab->draw_hline ( lcolor, 0, pab->xExt(), spix );

                    if ( epix - spix > 14 )  // stop text if too small
                    {
                      // from here, across is triggerRefIds(I guess)
                      // and down is the typical vector thingie.
                      EVO_PatternDebug *pdo = pmod->get_patterndebug();
                      if (pdo)
                      {
                        int ewhere = 0, eols = 0, emax = 0, escroll = 0;
                        // SPR 160572 issue_3
                        //emax = pmod->num_dspref_names(); // how many total
                        std::vector<std::string> pinRefName = pmod->findPinRefNameArr(eng0, cdn[acol].Seg);
                        emax = pinRefName.size();
                        // SPR 154965  maybe emax should be = pinRefCnt
                        //EVD_SegInfo* segInfo = eng0->GetSegInfoPtr(cdn[acol].Seg);
                        //int pinRefCnt = segInfo->GetNumPinRefs();

                        if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 ) // are we on a ro count?
                            base_color = G_RPT;

                        pab->set_scroll_max(emax);  // fiX0r scrollbar, if any
                        escroll = pmod->get_shd_scroll(acol); // this was the old sb value

                        ////// shouldnt need the +1 below ...
                        for ( eols=0; eols<emax; eols++)  // and render dsp cols
                        {
                          ewhere = eols+escroll; // local index
                          if ( (PCHAR_WIDTH *eols) + PCHAR_WIDTH > pab->xExt() )
                            break; // overflow, stop drawing across
                          if ( eols+escroll > emax )
                            break; //duh indexing!

                          lcolor = -1; // init color for rectange, default - none.
                          // iRatio is added
                          if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT2 ) // failing count
                          {
                            lcolor =  G_FAIL; // else just failed
                          }

                          if ( epoint ) // is this selected, has higher
                          {    //  precidence than fail, but blend'm
                            if ( epoint->selecttype() == SEL_DSP_REFS_DATA
                                && epoint->colnumber() == acol
                                && epoint->segment() == cdn[acol].Seg
                                && epoint->start_char() == ewhere
                                && epoint->get_fail_count() == tfn->get_pin_count(pI, ll))
                            {
                              if ( lcolor == G_FAIL )
                                lcolor = 25; //failed and selected!
                              else
                                lcolor = G_CSELECT; // just select
                            }
                          }

                          if (lcolor > 0) // background rect is required...
                          {
                            pab->add_frect ( lcolor, // int color,
                                False,  // int dash,
                                (eols * PCHAR_WIDTH), // cols... x1,
                                spix,   // int y1,
                                (eols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                epix ); // int y2
                          }

                          // check SPR 154965
                          const char* evdat = pmod->get_uc_dsp (mee, cdn[acol].Seg, ll_1, ewhere );

                          //cout << "mee: " << mee <<
                          //  " cdn[acol].Seg: " << cdn[acol].Seg <<
                          //  " ll_1: " << ll_1 <<
                          //  " ewhere: " << ewhere <<
                          //  " pinRefName: " << pmod->findPinRefName(eng0, cdn[acol].Seg) <<
                          //  endl;

                          pab->add_text ( evdat,
                                  (eols * PCHAR_WIDTH)+2,
                                  tpix,
                                  base_color,
                                  pab->xExt()-10 );
                        } // for
                      }// if pdo exists
                    } // if (epix - spix > 14) ie text is displayable
                  }// for num ll (timefarm rows)
                } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
              }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );

            }
            else if ( cdn[acol].Type == EVD_ShowPins ) // its a vector row of data - do something special.
            {
                pab = safe_pa_cast(cellx);
                if (pab) // unpack timefarm & strings
                {
                  if ( pab->get_parent() )
                      mee = pab->get_parent()->myself(); // get engine instance number

                  unfolded_pindef *upc = pmod->get_fpindef ( acol );

                  tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );

                  if (tfn) // unpack timefarm & strings
                  {
                    lcolor = G_PTEXT;
                    int ll = 0, numt = tfn->get_num();

                    int SegId = cdn[acol].Seg;//AA.
                    EVD_SegInfo *segInfo = eng0->GetSegInfoPtr(SegId);

                    int num_pins = eng0->GetNumPins(SegId);//AA.

                    if (upc)
                        num_pins = upc->get_num();//AA.

                    int epix_p, spix_p, tpix_p;//AA.
                    char colType = 'p';
                    int colIdx = 0;
                    for(int pI = 0; pI< num_pins; ++pI)//AA.
                    {
                      EVD_PinInfo* pin_info = NULL;

                      int iRatio = 1;

                      int pgId = upc->get_pgid(pI);
                      colType = upc->get_type(pI);
                      const EVD_SetupPinrec_t* setupPinrec = NULL;
                      int busPins = 0;

                      switch ( colType )
                      {
                        case 'b' :
                          busPins = upc->get_bus_npins(pI);
                          if (busPins > 0)
                          {
                              setupPinrec = upc->get_bus_pins(pI);
                              pgId = setupPinrec[0].Pgid;
                              pin_info = segInfo->GetPinInfoPtr(pgId);
                              // SPR 155421
                              iRatio = 1;
                              //iRatio = pin_info->GetPinDataRatio();
                          }
                          break;

                        case 'p' :
                          pin_info = segInfo->GetPinInfoPtr(pI - colIdx);
                          if(pin_info != NULL)
                          {
                            // SPR 155421
                            iRatio = 1;
                            //iRatio = pin_info->GetPinDataRatio();
                          }
                          break;

                        default :
                          iRatio = 1;
                          ++colIdx;
                          break;
                      } // col type

                      int pin_num_cycles = numt * iRatio;

                      //cout<<"stuff_bgo, pin_num_cycles = "<<pin_num_cycles<<endl;
                      //cout<<"stuff_bgo, numt = "<<numt<<endl;

                      for ( ll=0; ll <pin_num_cycles; ll++)//AA.
                      //for ( ll=0; ll <numt; ll++)//commented by AA
                      {
                        int ll_1 = ll/iRatio;
                        //cout<<"ll="<<ll<<endl;

                        //base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                        base_color = ( SegId % 6) + G_PSEG0;
                        epix = tfn->get_stop_pix(ll);
                        spix = tfn->get_start_pix(ll);
                        tpix = tfn->get_text_pix(ll);

                        // next three int iRatio is added
                        if (colType == 's')
                        {
                          epix_p = tfn->get_stop_pin_pix (pI - colIdx + 1, ll, iRatio);//AA.
                          spix_p = tfn->get_start_pin_pix(pI - colIdx + 1, ll, iRatio);//AA.
                          tpix_p = tfn->get_text_pin_pix (pI - colIdx + 1, ll, iRatio);//AA.
                        }
                        else
                        {
                          epix_p = tfn->get_stop_pin_pix (pI - colIdx, ll, iRatio);//AA.
                          spix_p = tfn->get_start_pin_pix(pI - colIdx, ll, iRatio);//AA.
                          tpix_p = tfn->get_text_pin_pix (pI - colIdx, ll, iRatio);//AA.
                        }

                        if ( ll == 0 )
                        //if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up
                        if ( tpix_p < 15 && epix_p > 15 )
                          tpix_p = 15; // make sub cycle text show up

                        //if ( tfn->get_flag(ll) & CF_BIT0 ) lcolor = G_FRAME; // a frame line
                        int tmp1 = tfn->get_flag(ll);
                        // iRatio is added
                        if ( tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 )
                          lcolor = G_FRAME; // a frame line
                        else
                          if ( tfn->get_pin_flag(pI,ll, iRatio) & CF_BIT2 )
                            lcolor = G_FAIL; // a fail count
                          else
                            lcolor = G_BORDER;

                          // iRatio is added
                          if (tfn->get_pin_flag(pI, ll, iRatio) & CF_BIT0 ) // frame line
                              pab->draw_fline ( lcolor, 0, pab->xExt(), spix_p );
                          else
                              //pab->draw_hline ( lcolor, 0, pab->xExt(), spix_p );
                              pab->draw_hline ( lcolor, pI*PCHAR_WIDTH, (pI+1)*PCHAR_WIDTH, spix_p );

                          if ( epix_p - spix_p > 14 )  // stop text if too small
                          {
                            // case COLTY_VECTOR : Duh it can only be vector data
                            // with user definable busses, the width of a line of
                            // vector data will have to be determined by the
                            // unfolded_pindef, to take into account the bus compression
                            // ratio.

                            EVO_PatternDebug *pdo = pmod->get_patterndebug();
                            int cwhere = 0, cols = 0, cmax = 0, cscroll = 0;
                            char synth[2];

                            if ( upc )
                            {
                            synth[0] = '\0';
                            synth[1] = '\0';
                            if (upc)
                              cmax = upc->get_num();

                            if ( pmod->get_editable(mee, cdn[acol].Seg, ll_1) < 2 )
                              base_color = G_RPT; // base color is the repeat color

                            pab->set_scroll_max(cmax);
                            cscroll = pmod->get_shd_scroll(acol); // this was the old value...
                                              // may not be relevant with setup changes...

                            // fprintf ( stderr, "do char loop cmax = %d, upc = %X, vdn = %X\n", cmax, upc, vdn );

                            // scrolling done here ( semi-poorly )
                            //AA.//for ( cols=0; cols < cmax; cols++)  // and render unfolded_pindef cols
                            cols=pI ;
                            //{
                            cwhere = cols+cscroll; // local index

                            //if ( (PCHAR_WIDTH *cols) + PCHAR_WIDTH > pab->xExt() )
                            //  break; // overflow, stop drawing across
                            bool b1 = (PCHAR_WIDTH *cols) + PCHAR_WIDTH > pab->xExt();

                            //if ( cols+cscroll > cmax )
                            //  break; //duh indexing!
                            bool b2 = cols+cscroll > cmax;
                            if(!b1 && !b2)
                            {

                              // lcolor = -1; // init color for rectange, default - none.
                              lcolor = pmod->get_uc_bcolor (mee, acol, ll_1, cwhere );

                              // what about 's'pace? - shouldnt have to draw anything...
                              if ( upc->get_type(cwhere) == 's' )
                              {
                              }
                              else if ( upc->get_type(cwhere) == 'p' )  // a pin
                              {
                                int pgid = upc->get_pgid(cwhere); // lookup pgid
                                if ( pdo )
                                {
                                  const EVD_FailData *fd1 = pdo->GetFailData();
                                  if (fd1 )
                                      // error lut here...
                                    if ( fd1->UIFailsAtLocation(tfn->get_raw_start_time(ll), pgid) > 0 )
                                    {
                                      lcolor = G_FAIL;
                                    }
                                }
                                if ( epoint ) // is this selected, has higher
                                {    //  precidence than fail, but blend'm
                                  if ( epoint->selecttype() == SEL_PIN_DATA
                                      && epoint->colnumber() == acol
                                      && epoint->segment() == cdn[acol].Seg
                                      && epoint->start_char() == cwhere
                                      && epoint->get_fail_count() == tfn->get_pin_count(pI, ll))
                                  {
                                    if ( lcolor == G_FAIL )
                                      lcolor = G_SELFAIL; //failed and selected!
                                    else if ( lcolor == G_DSPSEND )
                                      lcolor = G_SELDSP;
                                    else if ( lcolor == G_REGSEND )
                                      lcolor = G_SELREG;
                                    else
                                      lcolor = G_CSELECT; // just select
                                  }
                                }

                                if (lcolor > 0) // background rect is required...
                                {
                                    pab->add_frect ( lcolor, // int color,
                                            False,  // int dash,
                                            (cols * PCHAR_WIDTH), // cols... x1,
                                            spix_p,   // int y1,
                                            (cols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                            epix_p ); // int y2

                                    //cout<<"pI="<<pI<<" ll="<<ll<<" add_frect ("<<(cols * PCHAR_WIDTH)<<","<<
                                    //               spix_p<<","<<
                                    //             (cols * PCHAR_WIDTH)+ PCHAR_WIDTH<<","<<
                                    //           epix_p<<")"<<endl;
                                }

                                // synth[0] = vdn[ upc->get_index(cwhere) ]; // scroll-o-matic

                                //const char* pidat = pmod->get_uc_vector (mee, acol, ll, cwhere );//commented AA.

                                const char* pidat = pmod->get_uc_vector (mee, acol, ll_1, cwhere ); //AA.
                                // get the RIGHT pin index here, genius.
                                pab->add_text ( pidat,
                                        (cols * PCHAR_WIDTH)+2,
                                        tpix_p,
                                        base_color,
                                        pab->xExt()-10 );
                                if(pI==1)
                                {
                                  //cout<<"ll_1="<<ll_1<<", cwhere="<<cwhere<<", pidat="<<pidat<<endl;
                                }
                                // if (cdn[acol].Seg == 0 )
                                //    fprintf ( stderr, "P = `%s` from %d to %d\n", synth, cwhere, cols );
                                //  synth[0] = '\0';
                              } // if unfolded_pindef is a pin
                              else if ( upc->get_type(cwhere) == 'b') // its a bus
                              {
                                //  if (cdn[acol].Seg == 0 )
                                //    fprintf ( stderr, "found Bus[%d] on count %d cscroll = %d\n", upc->get_busid(cwhere), tfn->get_count(ll), cscroll );

                                // go fish for the right stuff...
                                int zero_nibble = cwhere;  // which upd index is the 0 nibble of this bus
                                int nibble_number = 0; // what nibble are we on in the bus
                                int lenx = 0;

                                if ( upc->get_bus_npins(cwhere) == 0 ) // not the 1st nibble of bus
                                {   // seek backwards to zero
                                  while ( upc->get_bus_npins(zero_nibble) == 0 )
                                  {
                                    zero_nibble--; // decrement to find 1st pin
                                  }
                                }
                                nibble_number = cwhere - zero_nibble; // nibble index in bus

                                const EVD_FailData *fd1 = pdo->GetFailData();
                                if (fd1 ) // error lut here... for all pins in bus
                                {
                                  int pn=0, pnmax = upc->get_bus_npins(zero_nibble);
                                  const EVD_SetupPinrec_t* xpins = upc->get_bus_pins(zero_nibble);
                                  for (pn=0; pn<pnmax; pn++ )
                                  {
                                    if ( fd1->UIFailsAtLocation(tfn->get_raw_start_time(ll), xpins[pn].Pgid) > 0 )
                                    {
                                      lcolor = G_FAIL; // any pin failing will fail the bus 89294
                                    }
                                  }
                                }

                                if ( epoint ) // is this selected, blend in fail
                                {
                                  if ( epoint->selecttype() == SEL_PIN_DATA
                                      && epoint->colnumber() == acol
                                      && epoint->segment() == cdn[acol].Seg
                                      && epoint->start_char() == cwhere
                                      && epoint->start_count() == tfn->get_pin_count(pI, ll))
                                  {
                                    if ( lcolor == G_FAIL )
                                      lcolor = G_SELFAIL; //failed and selected!
                                    else
                                      lcolor = G_CSELECT;
                                  }
                                                      }

                                  if (lcolor > 0) // background rect is required...
                                  {
                                    pab->add_frect ( lcolor, // int color,
                                            False,  // int dash,
                                            (cols * PCHAR_WIDTH), // cols... x1,
                                            spix,   // int y1,
                                            (cols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                            epix ); // int y2
                                  }


                                  char *busya = pmod->get_bus ( mee, cdn[acol].Seg, ll,
                                  upc->get_bus_pins(zero_nibble ),
                                  upc->get_bus_npins(zero_nibble ) );
                                  if (busya) // get the goods from Brian
                                  {
                                    lenx = strlen(busya);
                                    if ( nibble_number < lenx )
                                    {
                                      synth[0] = busya[nibble_number];
                                      synth[1] = '\0';
                                      //    if (cdn[acol].Seg == 0 )
                                      //     fprintf ( stderr, "found Bus[%d] count=%d cscroll=%d zn=%d, nn=%d bstr=%s, chr=%s\n",
                                      //    upc->get_busid(cwhere), tfn->get_count(ll), cscroll, zero_nibble, nibble_number, busya, synth );

                                      pab->add_text ( synth,
                                              (cols * PCHAR_WIDTH)+2,
                                              tpix,
                                              base_color,
                                              pab->xExt()-10 );
                                      synth[0] = '\0';
                                    } // end bus nibble drawing
                                  } // if (busya)
                                                  }
                          } // do the cols in this row.
                        } //if pmod->get_vector() - got raw vector data for this row...
                      } // if (epix - spix > 14) ie text is displayable
                    }// for num ll (timefarm rows)
                  }//AA.pin
                } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
              }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );
            } ///// end  vector row of data
          }
        }
      } //else fprintf ( stderr, "stuff_bgo[%d,%d] no  us\n", arow, acol );
    } //else fprintf ( stderr, "stuff_bgo[%d,%d] no  pmod\n", arow, acol );
  } //if cellx
}

void pattern_frame::goto_itime ( int64 value )
{
  sheet_view->set_sst(value); // convert sb value to start_time
  int pix_hi = getWindowHeight() - getHeight(-1);
  sheet_view->set_set ( sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt()) ); // calc end time

  // fix the sb
  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB1), (int)( value / sheet_view->get_pt()), False ); // ????

  // tell the controller to fire...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
      pdc->time_scrolled( (orientation_frame*)this ); // ask the controller (nicely) to scroll me.
    }
}

// SPR 135236 MEM - take care of the pin dimension
void pattern_frame::goto_ipin ( int coln, int pos, int, int seg  )
{
  // tell the controller to fire...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
    // and scroll to the select point
    pdc->make_pgid_visible_in_setup (coln, pos, seg ); // util
     update_scrollbars();
    }
}

void pattern_frame::scroll_itime ( int value )
{
  sheet_view->set_sst( value * sheet_view->get_pt()); // convert sb value to start_time
  int pix_hi = getWindowHeight() - getHeight(-1);
  sheet_view->set_set ( sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt()) ); // calc end time
  // tell the controller to fire...

  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
      pdc->time_scrolled( (orientation_frame*)this ); // ask the controller (nicely) to scroll me.
    }
}

void pattern_frame::scroll_rc ( int value ) // scroll the non-time axis
{
  setScrollCol ( value );
}

int pattern_frame::get_scroll_rc () // get scroll value for the non-time axis
{
  return getScrollCol();
}

int pattern_frame::is_rc_visible( int rc_number ) // is the r/c on the screen? 7-7-04 VG
{ // in this case, we are asking about columns...

  int *cwidths = NULL;
  int nn = 0, cnum = getAppCols();

  cwidths = new int[cnum]; // make cummulative height array

  for ( nn=0; nn<cnum; nn++) // fill the array
    {
      if ( nn==0 )
    cwidths[nn] = getWidth(nn);
      else cwidths[nn] = getWidth(nn) + cwidths[nn-1];
    }

  // is real_rownum's start pixel on screen ???
  int strt_offset = cwidths[getScrollCol()] - getWidth(getScrollCol());
  int end_off = strt_offset + getWindowWidth();
  int target = cwidths[rc_number] - getWidth(rc_number);

  // calc a row that would put this on the screen. and find out which dir
  // we were going ?

  if ( target >= strt_offset
       && target < end_off
       && target + getWidth(rc_number) < end_off ) // its on screen
    {
      delete [] cwidths;
      return getScrollCol(); // dont need to scroll
    }
  else if ( target > strt_offset ) // its below us
    {
      int wanted_pix = cwidths[rc_number] + getWidth(rc_number) - getWindowWidth();
      for ( nn=0; nn<cnum; nn++) // fill the array
    {
      if ( cwidths[nn] > wanted_pix ) // scroll to this row...
        {
          delete [] cwidths;
          return nn;
        }
    }
    }
  else  // its above us ?? assume so.
    {
      delete [] cwidths;
      return rc_number;
    }

  delete [] cwidths;
  return 0;
}



void pattern_frame::oscroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct *call )
{
  pd_controller *ptb = get_controller();
  switch ( call->reason )
     {
     case XmCR_VALUE_CHANGED:
       ptb->scrollvalue_rc_view( myself(), call->value ); // set_link_scroll_value( call->value );
       break;
     default :
       break;
     }
}

void pattern_frame::odrag_horz( Widget,  XtPointer, XmScrollBarCallbackStruct *call)
{
  pd_controller *ptb = get_controller();
  switch ( call->reason )
    {
    case XmCR_DRAG:
      ptb->scrollvalue_rc_view( myself(), call->value ); //set_link_scroll_value( call->value );
      break;
    default :
      break;
    }
}

void pattern_frame::oscroll_vert(Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  pattern_frame *sfx = ( pattern_frame*)xptb;
  switch ( call->reason )
    {
    case XmCR_VALUE_CHANGED:
      sfx->scroll_itime ( call->value );
      break;
    default :
      break;
    }
}

void pattern_frame::odrag_vert(Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  pattern_frame *sfx = (pattern_frame*)xptb;
  switch ( call->reason )
    {
    case XmCR_DRAG :
      {
    char buffx[1024], buffc[66];
    // can we get the context for segments to calc time/counts
    pd_model *pmod = sfx->get_model();
    int64 tpp = sfx->get_view()->get_pt();
    if (pmod)
      {
        EVO_PatternDebug *pdo = pmod->get_patterndebug();
        if (pdo)
          {
        EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0);
        if ( eng0 )
          {
            SharedMemory::lock shmLock; // needed because DVM patterns call GetName
            int nn = 0, mseg = eng0->GetNumSlice();
            for ( nn=0; nn<1024; nn++) buffx[nn] = '\0';
            for ( nn=0; nn<66; nn++)buffc[nn] = '\0';
            sprintf (buffx, "Time[%sS]", feng ( pdo->TicksToTime ( call->value * tpp )) );
            EVD_SegInfo *esi = NULL;
            for ( nn=0; nn<mseg; nn++)
              {
            esi = eng0->GetSegInfoPtr(nn);
            if ( esi )
              {
                if ( eng0->GetNumCycles(nn) > 0 ) // lockup city if you dont check
                  {
                sprintf ( buffc," %s[%d] ",
                      eng0->GetDomainName(nn)?eng0->GetDomainName(nn):"",
                      esi->GetCycleNumber ( call->value * tpp )
                      );
                strcat ( buffx, buffc);
                  }
              }
              }
          }
        else
          {
            sprintf (buffx, "time = %sS", feng ( pdo->TicksToTime ( call->value * tpp )) );
          }
        UpdateStatus (buffx);
          }
      }
      }
    break;
    default :
      break;
    }
}





//to report col size changes to user setup
void pattern_frame::stopDragArea( int current_x, int current_y, int   )
{
  int target_size = 0, neighbor_size = 0;
  int peter_paul = False;
  pd_model *pmod = NULL;
  EVD_SetupDef *us = NULL;

  if (local_gcm == NULL ) return;
  if ( local_coord == NULL ) return;

  XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
  XFlush( local_gcm->get_display() );

  if ( drag_mode == RIGHT_RESIZE_ZONE )
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
      if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
    {
      target_size = getWidth( drag_origin_rc ) + (current_x - drag_origin_pixel);  // get current col size
      if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
        target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
      else if (current_x >= getWindowWidth())
        target_size = getWindowWidth() - 6; //don't allow the column to be bigger
      // than the displayed window
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

      pmod = get_model(); // update the ONE user_setup
      if ( pmod )
        {
          pmod->change_gwidth ( drag_origin_rc, target_size);
        }
      setWidth ( drag_origin_rc, target_size );  // change size
    }
      else  //  shrink left column, grow origin column
    {
      target_size = getWidth( drag_origin_rc ) - (drag_origin_pixel - current_x);  // get current col size
      if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
        target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
      else if (current_x >= getWindowWidth())
        target_size = getWindowWidth() - 6; //don't allow the column to be bigger
      // than the displayed window
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

      pmod = get_model(); // update the ONE user_setup
      if ( pmod )
        {
          pmod->change_gwidth ( drag_origin_rc, target_size);
        }
      setWidth ( drag_origin_rc, target_size );  // change size
    }
      update();
      draw_list_str("pf::stopDragArea");   // change screen
    }
  else if ( drag_mode == BOTTOM_RESIZE_ZONE )
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          0, old_drag_value, window_width, old_drag_value );  // draw old drag line

      if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
    {
      target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
      setHeight ( drag_origin_rc, target_size );  // change size
      if ( drag_origin_rc == -1 ) // if its the header ...
        {
          pmod = get_model(); // update the ONE user_setup
          if ( pmod )
          pmod->change_gheight ( target_size );
        }
      update();
      setWindowExtents ( getWindowWidth()+1, getWindowHeight() ); // make it fix itself
    }
      else  //  shrink left column, grow origin column
    {
      target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
      setHeight ( drag_origin_rc, target_size );  // change size
      if ( drag_origin_rc == -1 ) // if its the header ...
        {
          pmod = get_model(); // update the ONE user_setup
          if ( pmod )
          pmod->change_gheight ( target_size );
        }
      update();
      setWindowExtents ( getWindowWidth()+1, getWindowHeight() ); // make it fix itself
    }
//       update();
//       draw_list_str("pf::stopDragArea");  // change screen
    }
  else if ( drag_mode == LEFT_RESIZE_ZONE ) // unhandled resize op, just clean up
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
    }
  else if ( drag_mode == TOP_RESIZE_ZONE ) // unhandled resize op, just clean up
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
    }
  drag_mode = NO_RESIZE_ZONE;
  old_drag_value = 0;
  drag_origin_pixel = 0;
  drag_origin_rc = 0;
}



int pattern_frame::find_pgid ( int pgid_num, int *dim1, int *dim2, int *seg, int , int64 ) // 89294
{
  // lookup col from current setup object
  xselect *epoint = NULL;
  pd_model *pmod =get_model(); // get model for conversion data, select log
  if ( pmod )
    {
      EVD_SetupDef *setup = pmod->get_user_setup();
      if ( setup )
    {
      int colx = 0, cnum = setup->NumColumns(); // seach viewed cols
      int pp = 0, pmax = 0, nn = 0, nmax = 0;
      unfolded_pindef *upn = NULL;
      p_head *phx = NULL;
      for ( colx = 0; colx<cnum; colx++)
        {
          upn = pmod->get_fpindef ( colx );  // what the unfolded EVD_SetupPinDef looks like
          if ( upn ) // we will only have cols that are pin cols in this data structure
        {
          pmax = upn->get_num(); // how wide is the unfolded setup
          for ( pp=0; pp<pmax; pp++)
            {
              phx = upn->get_phead(pp); // get a position in the unfolded setup
              if (phx)
            {
              if ( phx->get_type() == 'p' ) // its a pin
                {
                  if ( phx->get_pgid() == pgid_num ) // is it our pgid
                {
                  *dim1 = colx;
                  *dim2 = pp; // phx->get_index(); << wrong
                  *seg = phx->get_seg();
                  return -1;
                }
                }
              else if ( phx->get_type() == 'b' ) // need to look into bus ?
                {
                  nmax = phx->get_bus_npins(); // a bus will have the pins inline
                  for ( nn=0; nn<nmax; nn++ )
                {
                  if ( phx->get_bus_pgid(nn) == pgid_num ) // our pgid
                    {
                      *dim1 = colx;
                      *dim2 = pp + (nn/4); // phx->get_index(); << wrong duh.
                      *seg = phx->get_seg();
                      return -1;
                    }
                }
                }
            }
            }
        }
        }
    }
    }

  *dim1 = -1;
  *dim2 = -1;
  *seg = -1;
  return pgid_num; // success, if bad, passes back the pgid it cant find
}

EVD_PinInfo* pattern_frame::getPinInfo(p_head *ph1 )//AA
{
  EVD_PinInfo* pInfo = NULL;
  pd_model *pmod = get_model();
  if( ph1 != NULL && pmod != NULL)
  {
    int mee = myself(); // get engine instance number
    EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(mee);//AA.
    if (eng0 != NULL)
    {
      int SegId = ph1->get_seg();
      EVD_SegInfo *segInfo = eng0->GetSegInfoPtr(SegId);
      if (segInfo != NULL)
      {
        EV_Pgid pgid = ph1->get_pgid();
        EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(pgid);
        pInfo = pin_info;
      }
    }
  }
  if(pInfo == NULL)
  {
    EVD_PinInfo * pin_info = pmod->get_pininfo (myself(), 0, 0);//temporary
    pInfo = pin_info;
  }
  return pInfo;
  /*int num_pins = eng0->GetNumPins(SegId);
  for (ii = 0; ii < num_pins; ii++)
  {

    EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(ii);
    if (pin_info)
    {

    }
  }*/


}

//=============================================================================
//=============================================================================
//
//
//
//
//
//   vector_frame  121194
//
//   The decision was to put in a special case for single-fraction patterns
//   (i.e. 99% of our usage) to disable the text view zooming and the row-height
//   per vector period feature, and just have one size for all vectors.  I told
//   him (Val) he could put in a control to revert to the old behaviour if he
//   could do it cleanly and easily.
//
//
//   121194 make a vector view with same row heights
//
//
//
//
//
//=============================================================================
//=============================================================================


vector_frame::vector_frame ()
  : pattern_frame()
{
   app_rows = 1;   // max rows in app
   app_cols = 50;    // max cols in app
   local_rows = 1;
   local_cols = 50;
   setWidth ( -1, 1 );
   setHeight ( -1, 80 );
   update();
}

vector_frame::~vector_frame ()
{
  if (menu_control)
    {
      delete menu_control;
      menu_control = NULL;
    }

  if (local_coord)
    {
      delete local_coord;
      local_coord= NULL;
    }
}


/**
   set_pixel_time
   calculates an ideal pixel height, which should still be
   a valid value in the mono height vector_frame
   @param value is ...?
*/
void vector_frame::set_pixel_time ( int64 value )
{
  if ( value < 0 ) return;

     sheet_view->set_pt( value ); // get new value
  // calc new start time ?? no its the same
  // calc new stop time
  int64 pix_hi = 10;
  if ( getWindowHeight() - getHeight(-1) > 0 )
    pix_hi = int64( getWindowHeight() - getHeight(-1) );

    sheet_view->set_set( pix_hi );

//   fprintf ( stderr, "vector_frame::set_pixel_time(%lld) %lld %lld = %lld,  %d %d \n",
//      value, sheet_view->get_sst(), pix_hi,
//      sheet_view->get_set(), getWindowHeight(), getHeight(-1) );

  update_scrollbars(); // fix sb....
}


void vector_frame::DebugDump()
{
   fprintf ( stderr, "vector_frame::DebugDump() size = %ld bytes, address = 0x%p\n",
         sizeof (matrix_frame), this );
   fprintf ( stderr, "local_rows = %d, local_cols = %d, app_rows = %d, app_cols = %d\n",
         local_rows, local_cols, app_rows, app_cols );
   fprintf ( stderr, "selected_row = %d, selected_col = %d, scroll_row = %d, scroll_col = %d\n",
         selected_row,selected_col,scroll_row, scroll_col);
   fprintf ( stderr, "window_width = %d, window_height = %d, expr_display = %d, move_dir = %d\n",
         window_width, window_height, expr_display, move_direction );
   fprintf ( stderr, "default_width = %d, default_height = %d, col0_width = %d, row0_height =%d\n",
         default_width, default_height, col0_width, row0_height);
   fprintf ( stderr, " created_rows = %d, created_cols = %d, drag_mode = %d\n",
         created_rows, created_cols, drag_mode );
   fprintf ( stderr, "local_gcm = 0x%p, local_coord = 0x%p ", local_gcm, local_coord );
   if ( local_coord ) local_coord->DebugDump();
     else fprintf ( stderr, "\n");
   fprintf ( stderr, "bgo_cache = 0x%pX, bgos = %d \n", bgo_cache, cache_length  );
   for ( int i=0; i<cache_length; i++ )
   {
      if ( bgo_cache[i] != NULL )
      {
          fprintf ( stderr, "    BGO %3d = ", i );
          bgo_cache[i]->DebugDump();
      } else
         fprintf ( stderr, "    BGO %3d 0x%p\n", i, bgo_cache[i] );
   }
   fprintf ( stderr, " user_widths =0x%p, widths_length = %d\n", user_widths, widths_length );
   if ( user_widths )
   {
      for ( int uw=0; uw<widths_length; uw++)
      {
         fprintf ( stderr, "%d  ", user_widths[uw]);
         if ( uw % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   }
   fprintf ( stderr, " user_heights = 0x%p, heights_length = %d\n", user_heights, heights_length );
   if ( user_heights )
   {
      for ( int uh=0; uh<heights_length; uh++)
      {
         fprintf ( stderr, "%d  ", user_heights[uh]);
         if ( uh % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   }
}


void vector_frame::layoutMatrix()
{
   int row = 0, column = 0, count = 0;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;
   const EVD_SetupColumn_t *cols = NULL;

   // get user_setup and setup the number of cols and the sizes
   pd_model *pmod = get_model(); // we get if from the model
   if (pmod)
     {
       EVD_SetupDef *us = pmod->get_user_setup(); // get the user setup object
       if ( us )
     {
       app_cols = local_cols = us->NumColumns();    // get col num, the filtered version
       //      cols = us->GetColumns();             // get cols, the filtered set
       for (count=0; count < app_cols; count++ )    // collect col widths here too
         {
           setWidth ( count, pmod->get_gwidth(count) ); // copy in widths to use for columns
         }
       setHeight ( -1, pmod->get_gheight() );              // get header height from setup
       setHeight ( 0, getWindowHeight() - getHeight(-1) ); // and recompute the rest of the height
     }
     }

   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   if (bgo_cache)
     for ( count=0; count < cache_length; count++ ) // safe the bgo_cache
       if ( bgo_cache[count] != NULL )
       {
     bgo_cache[count]->resetSafe();
     if ( bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
       {
         colhead_bgo *bgox = (colhead_bgo *)bgo_cache[count];
         delete bgox;
         bgox = NULL;
         bgo_cache[count] = NULL;
       }
     else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
       {
         patterna_bgo *bgoy = ( patterna_bgo*)bgo_cache[count];
         delete bgoy;
         bgoy = NULL;
         bgo_cache[count] = NULL;
       }
     else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
       {
         patterno_bgo *bgoz = ( patterno_bgo *)bgo_cache[count];
         delete bgoz;
         bgoz = NULL;
         bgo_cache[count] = NULL;
       }
       }

   local_bgo_counter = 0; // reset bgo_counter

   //// NOTE this frame has no column -1

   cumm_width = cumm_height = 0;
   row = -1;   // just do it (tm) we still need row -1, theroitecally
   column = 0; //  this has no column -1 anymore, we dont need it
   for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
     {
       getBgo( local_bgo_counter ); // makes sure the bgo_cache is big enough
       bgo_cache[local_bgo_counter] = (bgo_frame*)get_ch_bgo(); //this row only contains colheader bgos
       temp = bgo_cache[local_bgo_counter];
       if ( temp )
     {
       temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
       temp->setAppCoord ( row, column );
       temp->setSafe();
       local_bgo_counter++;
     }
       cumm_width += getWidth ( column );
       created_cols++;  // increment col count
       if ( cumm_width > window_width ) break;  // bail after we reach window edge
     }

   cumm_height += getHeight( row );

   for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
     {
       column = 0; //  -1; no col -1 anymore
       cumm_width = 0;
       for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
     {
       getBgo( local_bgo_counter );
       if ( get_us_coltype(column) == (int)EVD_ShowPins ) // something NORMALLY not done in layout...
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
       else if ( get_us_coltype(column) == (int)EVD_ShowEvent ) // something NORMALLY not done in layout...
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
       else if ( get_us_coltype(column) == (int)EVD_ShowPinRefs ) { // something NORMALLY not done in layout...
          bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
        }
       else
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_po_bgo(); // make a generic pat info bgo
       temp = bgo_cache[local_bgo_counter];
       if ( temp )
         {
           temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
           temp->setAppCoord ( row, column );
           temp->setSafe();
           if ( row == selected_row && column == selected_col )
         temp->setSelect(1);
           local_bgo_counter++;
         }
       cumm_width += getWidth ( column );
       if ( cumm_width > window_width ) break; // bail when whe reach window edge
     }

       cumm_width = 0;
       cumm_height += getHeight( row );
       created_rows++;  // increment row count
       if ( cumm_height > window_height ) break; // bail when whe reach window bottom

     }
   TR_DEBUG0 ( LWF_TOOL, BIT_23, 0,"EXIT capture_frame::layoutMatrix()");
}

void vector_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
  //   int col_zero = getWidth ( -1 );
  //   setWidth ( 0, window_width - col_zero );  // change stop time too, VAL

  if ( window_width != width || window_height != height ) // change occured
    {
      resize_bpixmap ( width, height );
      if ( update_on_shrink )
    {
      draw_list_str("pf::setWindowExtents udos"); // DrawingAreas dont get expose on shrink 4-15-93
    }
    }
  if ( local_coord )
    {
      local_coord->setViewportExtents ( width, height );
      local_coord->setLimits ( 0, 0,  width+20, height+20 );// getMaxColPixel(), height+20 );
    }
  window_width = width;
  window_height = height;

  setHeight ( 0, window_height - getHeight(-1) ); // tricki

  update_scrollbars();

  // just redo the whole lot and be done with it...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if (pdc)
    {
      // pdc->link_scrolled ();
      pdc->time_scrollto ( myself(), sheet_view->get_sst() );
    }
}


void vector_frame::draw_list()
{
  static int fing_busy = 0;
  Display *dpy = NULL;
  XRectangle clipit[1];

//   fprintf ( stderr, "vector_frame::draw_list() serial %d, blaster = %d, lc = 0x%X\n", draw_serial++,  get_blaster(), local_coord);

  if ( get_local_coord() == NULL && get_view() != NULL )
    {
      post_init();
    }

  if ( fing_busy > 0 ) return;
  if ( local_coord == NULL ) return;
  if ( sheet_view == NULL ) return;

  fing_busy = 1;

  if ( get_blaster() == False
       || ( get_blaster() == True && get_bpixmap()< 0 ) )
    clearWindow();

  dpy = XtDisplay(sheet_view->get_widget(VCW_DRAW));

  if ( get_blaster() == True && get_bpixmap() > 0 )
    {       // prep the double buffer
      local_coord->swid = get_bpixmap(); // reroute window id
      // fprintf ( stderr, "vector_frame::draw_list()p1, bl = %d local_coord->swid = 0x%X\n",
      //        sheet_view->get_blaster(), local_coord->swid );
      clipit[0].x = 0;
      clipit[0].y = 0;
      clipit[0].width =  getWindowWidth();
      clipit[0].height = getWindowHeight();
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_4), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_5), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_6), 0, 0, clipit, 1, Unsorted );

      XSetForeground (dpy, (GC)gcm->get_GC(GCM_3),  gcm->get_color(G_PBG) );
      XFillRectangle( dpy, get_bpixmap(),
              (GC)gcm->get_GC(GCM_3),
              0, 0,
              getWindowWidth(),
              getWindowHeight() );
    }

  int tempX = 0, largestX = 0;  // code to clear area where nothing is
  int tempY =0, largestY = 0;  // displayed... 8-2-93 VG
  for ( int row=0; row < cache_length; row++ )
    {
      if ( bgo_cache[row] != NULL )
    if (bgo_cache[row]->getSafe() == True )
      {
        bgo_cache[row]->show( 0,0,32000,32000 );
        tempX = bgo_cache[row]->xPos() + bgo_cache[row]->xExt();
        tempY = bgo_cache[row]->yPos() + bgo_cache[row]->yExt();
        if ( tempX > largestX ) largestX = tempX;
        if ( tempY > largestY ) largestY = tempY;
      }
    }

  if ( get_blaster() == True && get_bpixmap() > 0 )
    { // and send it in.
      clipit[0].x = 0;
      clipit[0].y = 0;
      clipit[0].width =  getWindowWidth();
      clipit[0].height = getWindowHeight();
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
      XCopyArea( dpy, get_bpixmap(),
         XtWindow(sheet_view->get_widget(VCW_DRAW)),
         (GC)gcm->get_GC(GCM_3),
         0, 0,
         getWindowWidth(),
         getWindowHeight(),
         0, 0 );
      local_coord->swid = XtWindow( sheet_view->get_widget(VCW_DRAW) );
//       fprintf ( stderr, "vector_frame::draw_list()p2, bl = %d local_coord->swid = 0x%X, blaster = 0x%x, dims = %dx%d\n",
//      get_blaster(), local_coord->swid, get_bpixmap(),getWindowWidth(),
//       getWindowHeight() );
    }

  fing_busy = 0;
}


/**
   in monoheight vector frame, the vertical scrollbar measures vector counts,
   instead of time.
 */
void vector_frame::update_scrollbars()
{
  int64 maxc = 0;
  int start_count = 0;
  int segid = FIRST_SEG;  // HARDCODE to 0
  pd_model *pmod = get_model();
  if ( pmod )
    {
      local_view_data *lvd = pmod->get_local_engine( myself() );   // sheet/engine instance number
      if (lvd)
    {
      time_farm *tf = lvd->get_timefarm (segid );
      if (tf)
        {
          maxc = tf->get_max_counts();   // max counts
        }
    }

      // get start count from current view start time....
      EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine( myself());
      if (eng0)
    {
      SharedMemory::lock shmLock; // needed because DVM patterns call GetName, grrrrr
      EVD_SegInfo *esi = eng0->GetSegInfoPtr(segid);
      if ( esi )
        {
          // reverse get the count for this time....
          start_count = esi->GetCycleNumber ( sheet_view->get_sst() );
        }
    }
      // fprintf ( stderr, "vector_frame::update_scrollbars() max[%lld] count[%d]\n", maxc, start_count );
    }

  int pix_hi = getWindowHeight() - getHeight(-1);  // calc display area height
  pix_hi /= VECTOR_PIX_HEIGHT;                     // div by constant vec height
  if ( pix_hi < 1 ) pix_hi = 1;                    // make sure we arent being bad...

  int sbmax = (int)maxc;
  int sbslider = pix_hi;
  int sbstep = 1;
  int sbpage = pix_hi - 1;

  if (sbmax < 1) sbmax = 1;
  if (sbslider < 1 ) sbslider = 1;
  if ( sbpage < 1 ) sbpage = 1;

  EVM_configure_scrollbar ( sheet_view->get_widget(VCW_SB1),
                sbmax, // max
                sbslider,   // slider
                sbstep, // step (arrow)
                sbpage //  page (trench)
                );

  // need to convert starting time of window to a count... its in the time farm, right?
  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB1),
               start_count, False ); // refix start count (from timefarm)
  // fprintf ( stderr, "vector_frame::update_scrollbars() EVM_position_scrollbar count[%d]\n", start_count );

  EVD_SetupDef *us = get_user_setup(); // get the current user setup
  if ( us )
    {
      scroll_max = us->NumColumns();
      scroll_page = 2; // or some other fantasitc formulae
    }

  EVM_configure_scrollbar ( sheet_view->get_widget(VCW_SB2),
                scroll_max,
                scroll_page,
                1,
                scroll_page-1>0? scroll_page-1:1);  // fake it for the demo

  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB2), // refix column 7-7-04 VG
               getScrollCol(), False );
}


int vector_frame::DragStart ( int xpos, int ypos, int modifier_key )
{
  setDropStatus( False );
  bgo_frame *selectedBgo = (bgo_frame*)findBgo ( xpos, ypos );
  if ( selectedBgo )
    {
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      if ( row == -1 )
    if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
      {
        if ( modifier_key & ControlMask )
          local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor );
        else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor );
        setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
        setDropStatus( True );
      }
    }
  return ( getDropStatus() );
}



void vector_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key  )
{
  bgo_frame *selectedBgo = NULL;
  int mode = SMODE_MOVE; // move
  //   fprintf ( stderr, "capture_frame::DropSiteUpdate ( %d, %d ),
  //         getDropStatus() = %d\n", xpos,  ypos, getDropStatus() );
  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = (bgo_frame *)findBgo ( xpos, ypos );
      if ( selectedBgo )
    {
      SharedMemory::lock shmLock;
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      int udrag_row = getDragSource(EV_DRAG_ROW);
      int udrag_col = getDragSource(EV_DRAG_COL);
      if ( modifier_key & ControlMask ) mode = SMODE_COPY_MERGE;
      if ( modifier_key & ShiftMask ) mode = SMODE_MOVE_MERGE;

      // talk to the user_setup object to make the changes
        EVD_SetupDef  *us1 = get_user_setup();
        if ( mode == SMODE_MOVE_MERGE )
          {
        us1->MoveColumn ( udrag_col, col );
        us1->ProcessFilter(); // make the move visible
        pd_model *pmod = get_model();
        if (pmod)
          pmod->post_filter(us1);
          }
        else if ( mode == SMODE_COPY_MERGE )
          {
#ifdef WTF
          column_def *xcol = us1->get_col (udrag_col );
          if (xcol)
            {
               column_def *ycol = xcol;
               us1->insert ( col, ycol );
            }
#endif
          }
      // fprintf ( stderr, "drag = %d, %d,  Drop = %d, %d,   mode = %d\n",
      //   udrag_row, udrag_col, row, col, mode );
    }
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      //reload_data_source();  // number of rows may have changed
      update();
      //time_base->horz_scrollbar_to_current_stats();
      draw_list_str("pf::DropSiteUpdate");
    }
}

void vector_frame::startDragArea( int at_x, int at_y, int modifier_key ) // for resizing r/c 6-16-93 VG
{
   drag_mode = NO_RESIZE_ZONE;
   bgo_frame *target = findBgo( at_x, at_y );  // look for the bgo under the cursor
   if ( target )
     {
       if ( modifier_key & ShiftMask )
     {
       drag_mode = NO_RESIZE_ZONE;  // reset mode
       return; // only has operations in other mode.
     }
       drag_mode = target->reportResizeZone( at_x, at_y );  // find orientation
       if ( drag_mode == RIGHT_RESIZE_ZONE )
     {
       local_gcm->change_window_cursor ( local_coord->swid, gcm_hresize_cursor ); // 1-11-94 VG
       old_drag_value = at_x;
       drag_origin_pixel = at_x;
       drag_origin_rc = target->getAppCol();
       XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               at_x, 0, at_x, window_height );  // draw 1st drag line
     }
       else if ( drag_mode == BOTTOM_RESIZE_ZONE ) // where going up and down...
     {
       local_gcm->change_window_cursor ( local_coord->swid, gcm_vresize_cursor );
       old_drag_value = at_y;
       drag_origin_pixel = at_y;
       drag_origin_rc = target->getAppRow();
       XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, at_y, window_width, at_y  );  // draw 1st drag line
     }
     }
}

/**
   mouse_double_click()
   only handles SEL_RC_DATA, and requires a valid epoint, which needs to
   be calculated on a monoheight framework.
 */
void vector_frame::mouse_double_click ( int, int )  // 89294
{
  xselect *epoint = NULL;
  pd_model *pmod = get_model();
  if (pmod)
    {
      epoint = pmod->get_edit_point();
      if (epoint)// find out what type column this is from the epoint
    {
      if ( epoint->selecttype() == SEL_PIN_DATA ) // its pat alias data
        {
        }
      if ( epoint->selecttype() == SEL_EVENT_DATA ) // its a triggerref
        {
        }
      if ( epoint->selecttype() == SEL_DSP_REFS_DATA ) // its a dspref
         {
         }
      else if ( epoint->selecttype() == SEL_RC_DATA ) // its possibly what we want
        {
          spawn_editor ( (EVD_SetupColTypes)epoint->coltype() );
        }
    }
    }
}

// convert a drawing area relative mouse position to
// a pattern relative time.
int64 vector_frame::screen_to_time( int, int yy )  // 121194
{
  int row = 0;
  //int count = 0;
  int64 srt_time = 0;
  pd_view_control *viewx = get_view();
  if ( viewx )
    {
      row = yy-getHeight(PIN_COL);
      row /= VECTOR_PIX_HEIGHT;

      //  fprintf ( stderr, "vector_frame::screen_to_time(%d,%d) = row %d\n", xx, yy, row );

      // get the count out of the time farm at the row index.
      pd_model *pmod = get_model(); // wheres the end ???
      if ( pmod )
    {
      local_view_data *lvd = pmod->get_local_engine( myself() );
      if (lvd)
        {
          time_farm *tf = lvd->get_timefarm (0); // segmentnum ???
          if (tf)
        {
          //count = tf->get_count (row);
          srt_time = tf->get_raw_start_time(row);
          //  fprintf ( stderr, "vector_frame::screen_to_time(%d,%d) count[%d] time[%lld]\n", xx, yy, count, srt_time );
        }
        }
    }
    }

  return srt_time;
}


void vector_frame::ox_events ( Widget dav, XtPointer lframe, XEvent *event )
{
  static int first_expose = False;
  vector_frame* frame = ( vector_frame*)lframe;
  bgo_frame *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  static Time oldtime; // 11-3-93 VG
  Gcm *igcm = frame->get_gcm();
  // XRectangle Rc[1];
  Dimension width = 0, height = 0;
  //static int an_x = 0, an_y = 0, la_x = 0, la_y = 0, dragon = 0; // for drag ops
  colhead_bgo *bgo1 = NULL;
  patterno_bgo *bgo2 = NULL;
  patterna_bgo *bgo3 = NULL;
  //static int64 start_time = 0, stop_time = 0; // for zooming, measuring

  switch ( event->type )
    {
    case Expose :
      if (  first_expose == False )
    {
      if ( frame->get_local_coord() == NULL && frame->get_view() )
        {
          frame->post_init();
          first_expose = True;
        }
    }

      do { ; } // to compress the expose events in the queue ??
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->draw_list_str("pf::expose");
      break;

    case ConfigureNotify :
      {
    int prev_h = frame->getWindowHeight();
    int prev_w = frame->getWindowWidth();
    if ( event->xconfigure.width < prev_w || event->xconfigure.height < prev_h )
      {
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
        frame->update();
        frame->draw_list_str("pf::cn");
      }
    else
      {
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
        frame->update();
      }
      }
    break;

    case ButtonPress:
      if ( event->xbutton.button == 1 )
    {
      if ( event->xbutton.x > frame->getWidth(PIN_COL)
           && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask )))
        {
          lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (lastTh )
        {
          lastTh->setSelect(0);
          lastTh->show();
          frame->setAppSelect( -2,-2);
        }

          // start measure or zoom operation  save the real time
          //an_x = 0; // event->xbutton.x;  // cache anchor point, etc
          //an_y = event->xbutton.y;
          //la_x = frame->getWindowWidth(); // event->xbutton.x;
          //la_y = event->xbutton.y;

#if 0
******WILL NOT BE VALID on monoheight.
          dragon = DRAG_ARMED; // armed for action on drag...
          pd_view_control *viewx = frame->get_view();
          if ( viewx )
        start_time = viewx->get_sst()+((event->xbutton.y-frame->getHeight(PIN_COL))* viewx->get_pt());
#else
          //start_time = frame->screen_to_time(event->xbutton.x, event->xbutton.y);
#endif

        }
      else // normal m1 operations - defer to bgos.
        {
          //dragon =  DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
          selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
          if ( selectedBgo )  // see if we have a bgo to select, for a variety of reasons.
        {
          lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (lastTh )
            if ( lastTh != selectedBgo ) // if so, unselect it.
              {
            lastTh->setSelect(0);
            lastTh->show();
              }

          if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
            {
              //fprintf ( stderr, "vector_frame::ox_events( 0x%X ) bgo 236 = 0x%X \n", lframe, selectedBgo );
              bgo1 = (colhead_bgo*)selectedBgo;
              bgo1->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              //fprintf ( stderr, "vector_frame::ox_events( 0x%X ) bgo 237 = 0x%X *** \n", lframe, selectedBgo );
              bgo3 = (patterna_bgo*)selectedBgo;
              bgo3->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
            {
              //fprintf ( stderr, "vector_frame::ox_events( 0x%X ) bgo 238 = 0x%X \n", lframe, selectedBgo );
              bgo2 = (patterno_bgo*)selectedBgo;
              bgo2->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }

          // selectedBgo->setSelect(1);   // try to set this BGO to selected
          // selectedBgo->show();         // and process the real selected BGO
          frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());

          if ( DoubleClickAction(event->xbutton.time, oldtime, delta_click2) )  // simp edit 89294
                    {
               frame->mouse_double_click( selectedBgo->getAppRow(), selectedBgo->getAppCol());
            }
        }
        }
      oldtime = event->xbutton.time;  // collect double click info.
    }

      if ( event->xbutton.button == 2 )
    { // DND support
      int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
      if ( is_wacked == False ) // else were resizing sumthin.
        {
          XRectangle Rbc[1];   // reset clipping rect so you can see the xor-line
          Rbc[0].x = Rbc[0].y = 0;
          Rbc[0].width = Rbc[0].height = 32000;
          XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rbc, 1, Unsorted );
          frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
    }
      break;

    case LeaveNotify :
      {
    frame->DragCancel();
    frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
    break;

    case ButtonRelease:
      if (event->xbutton.button == 1 )
    {
      if ( event->xbutton.x > frame->getWidth(PIN_COL)
           && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ) )
           )
        {

#if 0
///@BUG ******WILL NOT BE VALID on monoheight.
          if ( dragon == DRAG_INPROGRESS ) // a drag operation was in progress, stop it
        {
          frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y ); // undraw last
          an_x = 0;
          an_y= 0;
          la_x= 0;
          la_y= 0; // reset all values
          dragon = DRAG_DISARMED;
          // save current real time as stop time
        }
          pd_view_control *viewx = frame->get_view();
          if ( viewx )
        stop_time = viewx->get_sst()+((event->xbutton.y-frame->getHeight(PIN_COL))* viewx->get_pt());

          if ( event->xbutton.state & ShiftMask) // retro - measure report
        {
          static char buff_t[128];
          pd_model *pmod =frame->get_model();
          int64 tpp = frame->get_view()->get_pt();
          if (pmod)
            {
              EVO_PatternDebug *pdo = pmod->get_patterndebug();
              if (pdo)
            {
              if (start_time < stop_time )
                sprintf (buff_t, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                     feng ( pdo->TicksToTime ( start_time )),
                     feng ( pdo->TicksToTime ( stop_time )),
                     feng ( pdo->TicksToTime (stop_time - start_time)),
                     feng ( 1.0/fabs(pdo->TicksToTime (stop_time-start_time) )));
              else
                sprintf (buff_t, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                     feng ( pdo->TicksToTime ( stop_time )),
                     feng ( pdo->TicksToTime ( start_time )),
                     feng ( pdo->TicksToTime (start_time - stop_time) ),
                     feng ( 1.0/fabs( pdo->TicksToTime (start_time - stop_time) )) );
              UpdateStatus (buff_t);
            }
            }
        }
          else if ( event->xbutton.state & ControlMask ) // retro zoom
        {
          pd_controller *cx = frame->get_controller(); // get pointer to controller
          if (cx)
            cx->zoom_view ( frame->myself(), start_time, stop_time );
        }
#else
          //stop_time = frame->screen_to_time(event->xbutton.x, event->xbutton.y);
#endif

          //start_time = 0;
          //stop_time = 0;

        }
      else
        {
          selectedBgo = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (selectedBgo)
        {
          if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
            {
              bgo1 = (colhead_bgo*)selectedBgo;
              bgo1->end_selection  ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              bgo3 = ( patterna_bgo*)selectedBgo;
              bgo3->end_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
            {
              bgo2 = ( patterno_bgo*)selectedBgo;
              bgo2->end_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
        }
        }
    }
      if ( event->xbutton.button == 2 )
        {
      frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
      frame->stopDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
      break;

    case MotionNotify:
      if ( event->xmotion.state & Button1Mask )  // see if we got the right button
    {
      if ( event->xbutton.x > frame->getWidth(PIN_COL)
           && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ) ) )
        {
#if 0
///@BUG******WILL NOT BE VALID on monoheight.
          if ( dragon == DRAG_ARMED ) // check to see if we move more than tolerence
        {
          if ( abs ( an_x - event->xmotion.x ) > DRAG_TOL || abs ( an_y - event->xmotion.y ) > DRAG_TOL )
            {
              dragon = DRAG_INPROGRESS; // we triggered it!
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, event->xmotion.y );
              //la_x = event->xmotion.x;
              la_y = event->xmotion.y;
            }
        }
          else if (dragon == DRAG_INPROGRESS )  // were in a drag situation, update it
        {
          if ( la_x != event->xmotion.x || la_y != event->xmotion.y ) // do it on deltas.
            {
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
              frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, event->xmotion.y );
              // la_x = event->xmotion.x;
              la_y = event->xmotion.y;
            }
        }
          TR_DEBUG5 ( LWF_TOOL, BIT_16, 0, "vector_frame::ox_events() MotionNotify d%d : %d,%d,%d,%d ",
              dragon, an_x, an_y, la_x,la_y );
#endif
        }
      else // normal m1 operations - defer to bgos.
        {
          selectedBgo = frame->getSelectedBgo(); // find if a bgo was previously selected.
          if (selectedBgo)
        {
          if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
            {
              bgo1 = (colhead_bgo*)selectedBgo;
              bgo1->modify_selection  (event->xmotion.x, event->xmotion.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              bgo3 = (patterna_bgo*)selectedBgo;
              bgo3->modify_selection ( event->xmotion.x, event->xmotion.y, event->xbutton.state );
            }
          else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
            {
              bgo2 = (patterno_bgo*)selectedBgo;
              bgo2->modify_selection ( event->xmotion.x, event->xmotion.y, event->xbutton.state );
            }
        }
        }
    }
      if ( event->xmotion.state & Button2Mask )
        {
      frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
      break;
    case KeyPress :
      {
    pd_controller *pdc = frame->get_controller(); // get pointer to controller
    if ( pdc )
      {
        // Insert key-event characters at the cursor or selection
        // Complete the current entry and move the entry cell
        pdc->selfInsertAP( frame, event, NULL, 0 );
      }
      }
    break;
    }
}


void vector_frame::stuff_bgo ( bgo_frame *cellx )
{
  pd_model *pmod = NULL;
  colhead_bgo *chb = NULL;
  time_farm *tfn = NULL;
  patterna_bgo *pab = NULL;
  patterno_bgo *pob = NULL;
  int base_color = G_BORDER;
  EVD_SetupDef *us = NULL;
  const EVD_SetupColumn_t *cdn = NULL;
  //const EVD_SetupPinrec_t *pins= NULL;
  int mee = -1;

  if ( cellx )
  {
    pmod = get_model(); // we get if from the model
    if (pmod)
    {
      xselect *epoint = pmod->get_edit_point();
      us = pmod->get_user_setup(); // get the user setup object
      if ( us )
      {
        int arow = cellx->getAppRow(); // lookup cell location
        int acol = cellx->getAppCol();
        if ( arow == -1 ) // its a column header
        {               // lookup info from user_setup
          chb = safe_ch_cast( cellx ); // cast to the right kind of bgo
          if (chb)
          {
            if ( chb->get_parent() )
              mee = chb->get_parent()->myself(); // get engine instance number
            cdn = us->GetColumns(); // get the column def
            if (cdn)
            {
              chb->set_vsid ( cdn[acol].Seg ); // encode seg num, so its the right color
              if ( cdn[acol].Type != EVD_ShowPins
                   && cdn[acol].Type != EVD_ShowEvent
                   && cdn[acol].Type !=EVD_ShowPinRefs) // a simple title (not pins, trigger, or dsp refs)
                {
                  chb->alloc_num (1); // alloc slot
                  chb->set_str( 0, 0, (char*)icolnames( cdn[acol].Type), -1 );
                }
              else if ( cdn[acol].Type == EVD_ShowEvent ) // its a triggerref data header
              {
                int nn=0, ntrig = pmod->num_triggerref_names ();
                if ( ntrig == 0 )
                {
                  chb->alloc_num (1); // alloc slot
                  chb->set_str( 0, 0, (char*)icolnames( cdn[acol].Type), -1 );
                }
                else
                {
                  int escroll = pmod->get_shd_scroll(acol); // what is the current scroll position ?
                  int slots = (ntrig+1)-escroll; // what do we have to display?
                  chb->alloc_num (slots); // alloc slots -- this need to be columns/char/trs
                  for ( nn=0; nn<slots; nn++) // draw triggerref names in header, scrolled.
                      chb->set_str( nn, -1, (char*)pmod->get_triggerref_name(nn+escroll), -1 );
                }
              } // done with event header
              // DspRef is not supported
              /*
              else if ( cdn[acol].Type == EVD_ShowDspRefs ) // its a dsp data header
              {
                int nn=0, ndsp = pmod->num_dspref_names ();
                if ( ndsp == 0 )
                {
                  chb->alloc_num (1); // alloc slot
                  chb->set_str( 0, 0, (char*)icolnames( cdn[acol].Type), -1 );
                }
                else
                {
                  int escroll = pmod->get_shd_scroll(acol); // what is the current scroll position ?
                  int slots = ndsp-escroll; // what do we have to display?
                  chb->alloc_num (slots); // alloc slots -- this need to be columns/char/trs
                  for ( nn=0; nn<slots; nn++) // draw triggerref names in header, scrolled.
                      chb->set_str( nn, -1, (char*)pmod->get_dspref_name(nn+escroll), -1 );
                }
              } // done with dsp ref header
              */
              // SPR 154965
              else if ( cdn[acol].Type == EVD_ShowPinRefs ) // its a dsp data header
              {
                // SPR 154965 pinRef header output
                // SPR 160572 in header pin ref names should be displayed per column
                EVD_PatDebugDataSet* eng0 = pmod->get_pattern_engine();
                std::vector<std::string> pinRefNameArr = pmod->findPinRefNameArr(eng0,cdn[acol].Seg );
                int pinRefNameSize = pinRefNameArr.size();
                if (pinRefNameSize)
                {
                  chb->alloc_num (pinRefNameSize);
                  for ( int i = 0; i < pinRefNameSize; ++i)
                  {
                    chb->set_str( i, -1, pinRefNameArr[i].c_str(), -1 );
                  }
                }
                else
                {
                  chb->alloc_num (1);
                  chb->set_str( 0, -1, icolnames( cdn[acol].Type), -1 );
                }
              }
              else if ( cdn[acol].Type == EVD_ShowPins ) // its a vector data header
              {
                int pp=0, pc = 0, /*pmax=0,*/ color = -1;
                //pins = cdn[acol].PinDef->GetPins();
                //pmax = cdn[acol].PinDef->NumPins();
                unfolded_pindef *upc = pmod->get_fpindef ( acol );
                // fprintf ( stderr, " pmod->get_fpindef ( %d ) = %X\n", acol, upc );
                if ( upc )
                {
                  chb->alloc_num ( upc->end() ); // alloc slots -- this need to be columns
                  for ( pp=0; pp<upc->get_num(); pp++)
                  {
                    switch ( upc->get_type(pp) )
                    {
                      case 'b' : // bus, send name, ack fails
                        // if any pin in the bus fails, color the bus name red
                        if ( upc->get_bus_npins(pp) > 0 ) // only draw one title
                          chb->set_str( pp, -1,
                                (char*)cdn[acol].PinDef->BusName(upc->get_busid(pp)),
                                upc->get_fail(pp) > 0 ? G_FAIL : -1 );
                        break;
                      case 'p' : // pin, send name, ack fails
                        chb->set_str( pp, -1,
                              (char*) pmod->pinname(upc->get_pgid(pp)),
                              upc->get_fail(pp) > 0 ? G_FAIL : -1 );
                        break;
                      case 's' : // space - take up...
                        chb->set_str( pp, -1, "", -1 );
                        break;
                    } // if type
                  } // for pp
                } // if upc
                chb->set_scroll_value ( pmod->get_shd_scroll (acol) );
              } // done with pin header
          } // else fprintf ( stderr, "stuff_bgo[%d,%d] no cdn\n", arow, acol );
          } // else fprintf ( stderr, "stuff_bgo[%d,%d] no  chb\n", arow, acol );
      } // if row == -1
      else // arow == 0
      {
        cdn = us->GetColumns(); // get the column def
        if (cdn)
        {
          int tpix = 0, spix = 0, epix = 0, lcolor = G_BORDER, bcolor = 0;
          base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
          if ( cdn[acol].Type != EVD_ShowPins
           && cdn[acol].Type != EVD_ShowEvent
           && cdn[acol].Type != EVD_ShowPinRefs ) // simple data col
          {
            pob = safe_po_cast(cellx);
            if (pob) // unpack timefarm & strings
            {
              if ( pob->get_parent() )
                mee = pob->get_parent()->myself(); // get engine instance number
              tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
              if (tfn) // unpack timefarm & strings
              {
                int ll = 0, numt = tfn->get_num();
                for ( ll=0; ll <numt; ll++)
                {
                  tpix = tfn->get_count_text_pix(ll);
                  spix = tfn->get_count_start_pix(ll);
                  epix = tfn->get_count_stop_pix(ll);

                  if ( ll == 0 )
                    if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up

                  bcolor= 0;
                  lcolor = G_BORDER;
                  if ( tfn->get_flag(ll) & CF_BIT0 ) lcolor = G_FRAME; // a frame line

                  if ( cdn[acol].Type == EVD_ShowVector // uneditable columns
                   || cdn[acol].Type == EVD_ShowPeriod
                   || cdn[acol].Type == EVD_ShowCTime // 89294
                   || cdn[acol].Type ==EVD_ShowCount
                   || cdn[acol].Type ==EVD_ShowPatName
                   || cdn[acol].Type ==EVD_ShowEVOLine )
                  {
                    bcolor = G_COLRO;
                  }
                  else if ( epoint ) // editable ones can be selected
                  {
                    if ( epoint->selecttype() == SEL_RC_DATA // not in pat alias
                         && epoint->colnumber() == acol      // do whole col selection
                         && epoint->segment() == cdn[acol].Seg
                         && epoint->start_count() ==  tfn->get_count(ll) )
                      bcolor = G_CSELECT;
                  }

                  if ( tfn->get_flag(ll) & CF_BIT2 ) // failing count
                  {
                    if ( bcolor == G_CSELECT )
                      bcolor = G_SELFAIL;  //failed and selected!
                    else
                      bcolor = G_FAIL; // else just failed
                  }

                  if ( bcolor> 0 )
                  {
                    pob->add_frect (bcolor,  // int color,
                            False,  // int dash,
                            0,      // int x1,
                            spix,   // int y1,
                            pob->xExt()-1, // int x2,
                            epix ); // int y2
                  }

                  if ( tfn->get_flag(ll) & CF_BIT0 ) //do frame line
                    pob->draw_fline ( lcolor, 0, pob->xExt(), spix );
                  else pob->draw_hline ( lcolor, 0, pob->xExt(), spix );

                  if ( epix - spix > 14 ) // stop text if too small
                    switch (cdn[acol].Type )
                    {
                      case EVD_NoColumnType : break;
                      case EVD_ShowPins  : break;
                      case EVD_ShowVector : pob->add_text( (char*)pmod->get_tindex
                                           (mee, cdn[acol].Seg, ll),
                                           4, tpix, base_color, pob->xExt()-10 );
                        break;
                      case EVD_ShowPeriod : pob->add_text((char*)pmod->get_tperiod
                                          (mee, cdn[acol].Seg, ll),
                                          4, tpix, base_color, pob->xExt()-10 );
                        break;
                      case EVD_ShowCTime : pob->add_text((char*)pmod->get_vtime
                                          (mee, cdn[acol].Seg, ll),
                                          4, tpix, base_color, pob->xExt()-10 );
                        break;
                      case EVD_ShowLabel :
                        {
                          if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 )
                            base_color = G_RPT;
                          pob->add_text((char*)pmod->get_label
                                (mee, cdn[acol].Seg, ll),
                                4, tpix, base_color, pob->xExt()-10 );
                          base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                        }
                        break;
                      case EVD_ShowWFTRef :
                        {
                          if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 )
                            base_color = G_RPT;
                          pob->add_text((char*)pmod->get_wft
                                (mee, cdn[acol].Seg, ll),
                                4, tpix, base_color, pob->xExt()-10 );
                          base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                        }
                        break;
                      case EVD_ShowUInst :
                        {
                          if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 )
                            base_color = G_RPT;
                          pob->add_text((char*)pmod->get_ucode(mee, cdn[acol].Seg, ll),
                                4, tpix, base_color, pob->xExt()-10 );
                          base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                        }
                        break;
                      case EVD_ShowEvent :
                        {
                          if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 )
                            base_color = G_RPT;
                          pob->add_text((char*)pmod->get_event
                                (mee, cdn[acol].Seg, ll),
                                4, tpix, base_color, pob->xExt()-10 );
                          base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                        }
                        break;
                      case EVD_ShowCount : pob->add_text((char*)pmod->get_tcount
                                         (mee, cdn[acol].Seg, ll),
                                         4, tpix, base_color, pob->xExt()-10 );
                        break;
                      case EVD_ShowComment :
                        {
                          if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 )
                            base_color = G_RPT;
                          pob->add_text((char*)pmod->get_comment
                                (mee, cdn[acol].Seg, ll),
                                4, tpix, base_color, pob->xExt()-10 );
                          base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                        }
                        break;
                      case EVD_ShowPatName : pob->add_text((char*)pmod->get_patname
                                           (mee, cdn[acol].Seg,ll),
                                           4, tpix,  base_color, pob->xExt()-10 );
                        break;
                      case EVD_ShowEVOLine : pob->add_text((char*)pmod->get_evonum
                                           (mee, cdn[acol].Seg, ll),
                                           4, tpix, base_color, pob->xExt()-10 );
                        break;
                      default: pob->add_text ( " ", 4, tpix, G_BORDER, pob->xExt()-10 );  break;
                    } // col type
                  } // for ll
                } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
              }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );
          }
          else if ( cdn[acol].Type == EVD_ShowEvent ) // its triggerrefs - do something truely special.
          {
            pab = safe_pa_cast(cellx);
            if (pab) // unpack timefarm & strings
            {
              if ( pab->get_parent() )
                mee = pab->get_parent()->myself(); // get engine instance number
              tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
              if (tfn) // unpack timefarm & strings
              {
                lcolor = G_PTEXT;
                int ll = 0, numt = tfn->get_num();
                for ( ll=0; ll <numt; ll++)
                {
                    base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                    epix = tfn->get_count_stop_pix(ll);
                    spix = tfn->get_count_start_pix(ll);
                    tpix = tfn->get_count_text_pix(ll);

                  if ( ll == 0 )
                    if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up

                  if ( tfn->get_flag(ll) & CF_BIT0 ) lcolor = G_FRAME; // a frame line
                  else if ( tfn->get_flag(ll) & CF_BIT2 )lcolor = G_FAIL; // a fail count
                  else lcolor = G_BORDER;

                  if (tfn->get_flag(ll) & CF_BIT0 ) // frame line
                    pab->draw_fline ( lcolor, 0, pab->xExt(), spix );
                  else pab->draw_hline ( lcolor, 0, pab->xExt(), spix );

                  if ( epix - spix > 14 )  // stop text if too small
                  {
                    // from here, across is triggerRefIds(I guess)
                    // and down is the typical vector thingie.
                    EVO_PatternDebug *pdo = pmod->get_patterndebug();
                    if (pdo)
                    {
                        int ewhere = 0, eols = 0, emax = 0, escroll = 0;

                        emax = pmod->num_triggerref_names(); // how many total
                        if ( emax > 0 ) emax++; // add one if more than zero TriggerRerfs

                        if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 ) // are we on a ro count?
                          base_color = G_RPT;

                        pab->set_scroll_max(emax);  // fiX0r scrollbar, if any
                        escroll = pmod->get_shd_scroll(acol); // this was the old sb value

                        ////// shouldnt need the +1 below ...
                      for ( eols=0; eols<emax+1; eols++)  // and render trig cols
                      {
                        ewhere = eols+escroll; // local index
                        if ( (PCHAR_WIDTH *eols) + PCHAR_WIDTH > pab->xExt() )
                          break; // overflow, stop drawing across
                        if ( eols+escroll > emax )
                          break; //duh indexing!

                        lcolor = -1; // init color for rectange, default - none.
                        if( tfn->get_flag(ll) & CF_BIT2 ) // failing count
                        {
                            lcolor =  G_FAIL; // else just failed
                        }
                        if ( epoint ) // is this selected, has higher
                        {    //  precidence than fail, but blend'm
                            if ( epoint->selecttype() == SEL_EVENT_DATA
                             && epoint->colnumber() == acol
                             && epoint->segment() == cdn[acol].Seg
                             && epoint->start_char() == ewhere
                             && epoint->get_fail_count() == tfn->get_count(ll))
                          {
                            if ( lcolor == G_FAIL ) lcolor = 25; //failed and selected!
                            else
                              lcolor = G_CSELECT; // just select
                          }
                        }

                        if (lcolor > 0) // background rect is required...
                        {
                          pab->add_frect ( lcolor, // int color,
                                   False,  // int dash,
                                   (eols * PCHAR_WIDTH), // cols... x1,
                                   spix,   // int y1,
                                   (eols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                   epix ); // int y2
                        }
                        const char* evdat = pmod->get_uc_event (mee, cdn[acol].Seg, ll, ewhere );
                        pab->add_text ( (char*)evdat,
                                (eols * PCHAR_WIDTH)+2,
                                tpix,
                                base_color,
                                pab->xExt()-10 );
                      } // for
                    }// if pdo exists
                  } // if (epix - spix > 14) ie text is displayable
                }// for num ll (timefarm rows)
              } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
            }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );

          }
          else if ( cdn[acol].Type == EVD_ShowPinRefs ) // its dsp refs - do something equally special.
          {
            pab = safe_pa_cast(cellx);
            if (pab) // unpack timefarm & strings
            {
              if ( pab->get_parent() )
                mee = pab->get_parent()->myself(); // get engine instance number
              tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
              if (tfn) // unpack timefarm & strings
              {
                lcolor = G_PTEXT;
                int ll = 0, numt = tfn->get_num();
                for ( ll=0; ll <numt; ll++)
                {
                  base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                  epix = tfn->get_count_stop_pix(ll);
                  spix = tfn->get_count_start_pix(ll);
                  tpix = tfn->get_count_text_pix(ll);

                  if ( ll == 0 )
                    if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up

                  if ( tfn->get_flag(ll) & CF_BIT0 ) lcolor = G_FRAME; // a frame line
                  else if ( tfn->get_flag(ll) & CF_BIT2 )lcolor = G_FAIL; // a fail count
                  else lcolor = G_BORDER;

                  if (tfn->get_flag(ll) & CF_BIT0 ) // frame line
                    pab->draw_fline ( lcolor, 0, pab->xExt(), spix );
                  else pab->draw_hline ( lcolor, 0, pab->xExt(), spix );

                  if ( epix - spix > 14 )  // stop text if too small
                  {
                    // from here, across is triggerRefIds(I guess)
                    // and down is the typical vector thingie.
                    EVO_PatternDebug *pdo = pmod->get_patterndebug();
                    if (pdo)
                    {
                      int ewhere = 0, eols = 0, emax = 0, escroll = 0;
                      // SPR 160572 issue_3
                      //emax = pmod->num_dspref_names(); // how many total
                      std::vector<std::string> pinRefName = pmod->findPinRefNameArr(0, 0);
                      emax = pinRefName.size();

                      if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 ) // are we on a ro count?
                        base_color = G_RPT;

                      pab->set_scroll_max(emax);  // fiX0r scrollbar, if any
                      escroll = pmod->get_shd_scroll(acol); // this was the old sb value

                      ////// shouldnt need the +1 below ...
                      for ( eols=0; eols<emax; eols++)  // and render dsp cols
                      {
                        ewhere = eols+escroll; // local index
                        if ( (PCHAR_WIDTH *eols) + PCHAR_WIDTH > pab->xExt() )
                          break; // overflow, stop drawing across
                        if ( eols+escroll > emax )
                          break; //duh indexing!

                        lcolor = -1; // init color for rectange, default - none.
                        if( tfn->get_flag(ll) & CF_BIT2 ) // failing count
                        {
                            lcolor =  G_FAIL; // else just failed
                        }

                        if ( epoint ) // is this selected, has higher
                        {    //  precidence than fail, but blend'm
                          if ( epoint->selecttype() == SEL_DSP_REFS_DATA
                           && epoint->colnumber() == acol
                           && epoint->segment() == cdn[acol].Seg
                           && epoint->start_char() == ewhere
                           && epoint->get_fail_count() == tfn->get_count(ll))
                          {
                            if ( lcolor == G_FAIL ) lcolor = 25; //failed and selected!
                            else
                              lcolor = G_CSELECT; // just select
                          }
                        }

                      if (lcolor > 0) // background rect is required...
                      {
                          pab->add_frect ( lcolor, // int color,
                                   False,  // int dash,
                                   (eols * PCHAR_WIDTH), // cols... x1,
                                   spix,   // int y1,
                                   (eols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                   epix ); // int y2
                      }
                      const char* evdat = pmod->get_uc_dsp (mee, cdn[acol].Seg, ll, ewhere );
                      pab->add_text ( (char*)evdat,
                              (eols * PCHAR_WIDTH)+2,
                              tpix,
                              base_color,
                              pab->xExt()-10 );
                    } // for
                  }// if pdo exists
                  } // if (epix - spix > 14) ie text is displayable
                }// for num ll (timefarm rows)
              } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
            }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );

          }
          else if ( cdn[acol].Type == EVD_ShowPins ) // its a vector row of data - do something special.
          {
            pab = safe_pa_cast(cellx);
            if (pab) // unpack timefarm & strings
              {
                if ( pab->get_parent() )
              mee = pab->get_parent()->myself(); // get engine instance number
                unfolded_pindef *upc = pmod->get_fpindef ( acol );
                tfn = pmod->get_seg_timefarm (mee, cdn[acol].Seg );
                if (tfn) // unpack timefarm & strings
              {
                lcolor = G_PTEXT;
                int ll = 0, numt = tfn->get_num();
                for ( ll=0; ll <numt; ll++)
                {
                  base_color = ( cdn[acol].Seg % 6) + G_PSEG0;
                  epix = tfn->get_count_stop_pix(ll);
                  spix = tfn->get_count_start_pix(ll);
                  tpix = tfn->get_count_text_pix(ll);

                  if ( ll == 0 )
                    if ( tpix < 15 && epix > 15 ) tpix = 15; // make sub cycle text show up

                  if ( tfn->get_flag(ll) & CF_BIT0 ) lcolor = G_FRAME; // a frame line
                  else if ( tfn->get_flag(ll) & CF_BIT2 )lcolor = G_FAIL; // a fail count
                  else lcolor = G_BORDER;

                  if (tfn->get_flag(ll) & CF_BIT0 ) // frame line
                    pab->draw_fline ( lcolor, 0, pab->xExt(), spix );
                  else pab->draw_hline ( lcolor, 0, pab->xExt(), spix );

                  if ( epix - spix > 14 )  // stop text if too small
                  {
                    // case COLTY_VECTOR : Duh it can only be vector data
                    // with user definable busses, the width of a line of
                    // vector data will have to be determined by the
                    // unfolded_pindef, to take into account the bus compression
                    // ratio.

                    EVO_PatternDebug *pdo = pmod->get_patterndebug();
                    int cwhere = 0, cols = 0, cmax = 0, cscroll = 0;
                    char synth[2];

                    if ( upc )
                    {
                      synth[0] = '\0';
                      synth[1] = '\0';
                      if (upc) cmax = upc->get_num();


                      if ( pmod->get_editable(mee, cdn[acol].Seg, ll) < 2 )
                          base_color = G_RPT;

                      pab->set_scroll_max(cmax);
                      cscroll = pmod->get_shd_scroll(acol); // this was the old value...
                                          // may not be relevant with setup changes...

                      // fprintf ( stderr, "do char loop cmax = %d, upc = %X, vdn = %X\n", cmax, upc, vdn );

                      // scrolling done here ( semi-poorly )
                      for ( cols=0; cols < cmax; cols++)  // and render unfolded_pindef cols
                      {
                        cwhere = cols+cscroll; // local index

                        if ( (PCHAR_WIDTH *cols) + PCHAR_WIDTH > pab->xExt() )
                          break; // overflow, stop drawing across

                        if ( cols+cscroll > cmax )
                          break; //duh indexing!

                        // lcolor = -1; // init color for rectange, default - none.
                        lcolor = pmod->get_uc_bcolor (mee, acol, ll, cwhere );

                        // what about 's'pace? - shouldnt have to draw anything...
                        if ( upc->get_type(cwhere) == 's' )
                          {
                          }
                        else if ( upc->get_type(cwhere) == 'p' )  // a pin
                        {
                          int pgid = upc->get_pgid(cwhere); // lookup pgid
                          if ( pdo )
                          {
                            const EVD_FailData *fd1 = pdo->GetFailData();
                            if (fd1 )
                              // error lut here...
                              if ( fd1->UIFailsAtLocation(tfn->get_raw_start_time(ll), pgid) > 0 )
                              {
                                lcolor = G_FAIL;
                              }
                          }
                          if ( epoint ) // is this selected, has higher
                          {    //  precidence than fail, but blend'm
                            if ( epoint->selecttype() == SEL_PIN_DATA
                               && epoint->colnumber() == acol
                               && epoint->segment() == cdn[acol].Seg
                               && epoint->start_char() == cwhere
                               && epoint->get_fail_count() == tfn->get_count(ll))
                            {
                              if ( lcolor == G_FAIL ) lcolor = G_SELFAIL; //failed and selected!
                              else if ( lcolor == G_DSPSEND ) lcolor = G_SELDSP;
                              else if ( lcolor == G_REGSEND ) lcolor = G_SELREG;
                              else
                              lcolor = G_CSELECT; // just select
                            }
                          }

                          if (lcolor > 0) // background rect is required...
                          {
                            pab->add_frect ( lcolor, // int color,
                                   False,  // int dash,
                                   (cols * PCHAR_WIDTH), // cols... x1,
                                   spix,   // int y1,
                                   (cols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                   epix ); // int y2
                          }

                          // synth[0] = vdn[ upc->get_index(cwhere) ]; // scroll-o-matic

                          const char* pidat = pmod->get_uc_vector (mee, acol, ll, cwhere );
                          // get the RIGHT pin index here, genius.
                          pab->add_text ( ( char*)pidat,
                                  (cols * PCHAR_WIDTH)+2,
                                  tpix,
                                  base_color,
                                  pab->xExt()-10 );
                          // if (cdn[acol].Seg == 0 )
                          //    fprintf ( stderr, "P = `%s` from %d to %d\n", synth, cwhere, cols );
                          //  synth[0] = '\0';
                        } // if unfolded_pindef is a pin
                        else if ( upc->get_type(cwhere) == 'b') // its a bus
                        {
                          //  if (cdn[acol].Seg == 0 )
                          //    fprintf ( stderr, "found Bus[%d] on count %d cscroll = %d\n", upc->get_busid(cwhere), tfn->get_count(ll), cscroll );

                          // go fish for the right stuff...
                          int zero_nibble = cwhere;  // which upd index is the 0 nibble of this bus
                          int nibble_number = 0; // what nibble are we on in the bus
                          int lenx = 0;

                          if ( upc->get_bus_npins(cwhere) == 0 ) // not the 1st nibble of bus
                          {   // seek backwards to zero
                            while ( upc->get_bus_npins(zero_nibble) == 0 )
                            {
                              zero_nibble--; // decrement to find 1st pin
                            }
                          }
                          nibble_number = cwhere - zero_nibble; // nibble index in bus

                          const EVD_FailData *fd1 = pdo->GetFailData();
                          if (fd1 ) // error lut here... for all pins in bus
                          {
                          int pn=0, pnmax = upc->get_bus_npins(zero_nibble);
                          const EVD_SetupPinrec_t* xpins = upc->get_bus_pins(zero_nibble);
                          for (pn=0; pn<pnmax; pn++ )
                          {
                            if ( fd1->UIFailsAtLocation(tfn->get_raw_start_time(ll), xpins[pn].Pgid) > 0 )
                            {
                              lcolor = G_FAIL; // any pin failing will fail the bus 89294
                            }
                          }
                        }

                        if ( epoint ) // is this selected, blend in fail
                        {
                          if ( epoint->selecttype() == SEL_PIN_DATA
                               && epoint->colnumber() == acol
                               && epoint->segment() == cdn[acol].Seg
                               && epoint->start_char() == cwhere
                               && epoint->start_count() == tfn->get_count(ll))
                          {
                              if ( lcolor == G_FAIL ) lcolor = G_SELFAIL; //failed and selected!
                              else
                                lcolor = G_CSELECT;
                          }
                        }

                        if (lcolor > 0) // background rect is required...
                        {
                          pab->add_frect ( lcolor, // int color,
                                   False,  // int dash,
                                   (cols * PCHAR_WIDTH), // cols... x1,
                                   spix,   // int y1,
                                   (cols * PCHAR_WIDTH)+ PCHAR_WIDTH, // x2,
                                   epix ); // int y2
                        }


                        char *busya = pmod->get_bus ( mee, cdn[acol].Seg, ll,
                                        upc->get_bus_pins(zero_nibble ),
                                        upc->get_bus_npins(zero_nibble ) );
                        if (busya) // get the goods from Brian
                        {
                          lenx = strlen(busya);
                          if ( nibble_number < lenx )
                          {
                              synth[0] = busya[nibble_number];
                              synth[1] = '\0';
                              //    if (cdn[acol].Seg == 0 )
                              //     fprintf ( stderr, "found Bus[%d] count=%d cscroll=%d zn=%d, nn=%d bstr=%s, chr=%s\n",
                              //    upc->get_busid(cwhere), tfn->get_count(ll), cscroll, zero_nibble, nibble_number, busya, synth );

                              pab->add_text ( synth,
                                      (cols * PCHAR_WIDTH)+2,
                                      tpix,
                                      base_color,
                                      pab->xExt()-10 );
                              synth[0] = '\0';
                          } // end bus nibble drawing
                        } // if (busya)
                      }
                    } // do the cols in this row.
                  } //if pmod->get_vector() - got raw vector data for this row...
                } // if (epix - spix > 14) ie text is displayable
                }// for num ll (timefarm rows)
              } //else fprintf ( stderr, "stuff_bgo[%d,%d] no tfn \n", arow, acol );
              }// else fprintf ( stderr, "stuff_bgo[%d,%d] no pob \n", arow, acol );
          } ///// end  vector row of data
        }
      }
      } //else fprintf ( stderr, "stuff_bgo[%d,%d] no  us\n", arow, acol );
    } //else fprintf ( stderr, "stuff_bgo[%d,%d] no  pmod\n", arow, acol );
    } //if cellx
}

void vector_frame::goto_itime ( int64 value )
{
  /// fprintf ( stderr, "vector_frame::goto_itime ( %lld )\n ", value );

  sheet_view->set_sst(value); // convert sb value to start_time
  int pix_hi = getWindowHeight() - getHeight(-1);
  /// @HACK if its a vector_frame, double time in the set_set
  pix_hi *= 2;
  // the hack is ok, its going to fix itself, isnt it ?
  sheet_view->set_set ( sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt()) );

  int start_count = 0;
  int segid = FIRST_SEG;  // hardcode to 1st seg
  pd_model *pmod = get_model();
  if ( pmod )
    {
      EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine( myself());
      if (eng0)
    {
      SharedMemory::lock shmLock; // needed because DVM patterns call GetName, grrrrr
      EVD_SegInfo *esi = eng0->GetSegInfoPtr(segid);
      if ( esi )
        {
          // reverse get the count for this time....
          start_count = esi->GetCycleNumber ( value );
          /// fprintf ( stderr, "vector_frame::goto_itime ( %lld ) count[%d]\n ", value, start_count );
        }
    }
    }

  // fix the sb
  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB1), start_count, False );
  ///  fprintf ( stderr, "vector_frame::goto_itime ( %lld ) EVM_position_scrollbar count[%d]\n ", value, start_count );

  // tell the controller to fire...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
      pdc->time_scrolled( (orientation_frame*)this ); // ask the controller (nicely) to scroll me.
    }
}

// SPR 135236 MEM - take care of the pin dimension
void vector_frame::goto_ipin ( int coln, int pos, int, int seg  )
{
  // tell the controller to fire...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
    // and scroll to the select point
    pdc->make_pgid_visible_in_setup (coln, pos, seg ); // util
     update_scrollbars();
    }
}


void vector_frame::scroll_itime ( int value )
{
  ///fprintf ( stderr, "vector_frame::scroll_itime ( %d )\n", value );

  sheet_view->set_sst( value * sheet_view->get_pt()); // convert sb value to start_time
  int pix_hi = getWindowHeight() - getHeight(-1);

  /// @HACK if its a vector_frame, double the time in the set_set
  pix_hi *= 2;

  sheet_view->set_set ( sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt()) ); // calc end time
  // tell the controller to fire...

  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
      pdc->time_scrolled( (orientation_frame*)this ); // ask the controller (nicely) to scroll me.
    }
}

void vector_frame::scroll_rc ( int value ) // scroll the non-time axis
{
  setScrollCol ( value );
}

int vector_frame::get_scroll_rc () // get scroll value for the non-time axis
{
  return getScrollCol();
}

int vector_frame::is_rc_visible( int rc_number ) // is the r/c on the screen? 7-7-04 VG
{ // in this case, we are asking about columns...

  int *cwidths = NULL;
  int nn = 0, cnum = getAppCols();

  cwidths = new int[cnum]; // make cummulative height array

  for ( nn=0; nn<cnum; nn++) // fill the array
    {
      if ( nn==0 )
    cwidths[nn] = getWidth(nn);
      else cwidths[nn] = getWidth(nn) + cwidths[nn-1];
    }

  // is real_rownum's start pixel on screen ???
  int strt_offset = cwidths[getScrollCol()] - getWidth(getScrollCol());
  int end_off = strt_offset + getWindowWidth();
  int target = cwidths[rc_number] - getWidth(rc_number);

  // calc a row that would put this on the screen. and find out which dir
  // we were going ?

  if ( target >= strt_offset
       && target < end_off
       && target + getWidth(rc_number) < end_off ) // its on screen
    {
      delete [] cwidths;
      return getScrollCol(); // dont need to scroll
    }
  else if ( target > strt_offset ) // its below us
    {
      int wanted_pix = cwidths[rc_number] + getWidth(rc_number) - getWindowWidth();
      for ( nn=0; nn<cnum; nn++) // fill the array
    {
      if ( cwidths[nn] > wanted_pix ) // scroll to this row...
        {
          delete [] cwidths;
          return nn;
        }
    }
    }
  else  // its above us ?? assume so.
    {
      delete [] cwidths;
      return rc_number;
    }

  delete [] cwidths;
  return 0;
}

void vector_frame::oscroll_vert(Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  int64 mytime = 0;
  int segid = FIRST_SEG; // HARDCODE to 0
  int count = 0;

  if (call)
    {
      count = (int)call->value;
      count += 1; // counts start at 1, not 0.
//       fprintf ( stderr, "vector_frame::oscroll_vert(%d) count[%d] reason = %d entry \n",
//      call->value, count, call->reason );
    }

  vector_frame *sfx = (vector_frame*)xptb;
  if ( sfx )
    {
      // convert count call->value to time
      pd_model *pmod = sfx->get_model();
      if ( pmod )
    {
      EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(sfx->myself());
      if (eng0)
        {
          SharedMemory::lock shmLock; // needed because DVM patterns call GetName, grrrrr
          EVD_SegInfo *esi = eng0->GetSegInfoPtr(segid);
          if ( esi )
        {
          EVO_PatternDebug *pdo = pmod->get_patterndebug(); // get the main object
          mytime = esi->GetCycleTime(count);
//        fprintf ( stderr, "vector_frame::oscroll_vert(%d) count[%d] = time[%lld] %sS\n",
//              call->value, count, mytime, feng ( pdo->TicksToTime (mytime)) );
        }
        }
    }
    }

  switch ( call->reason )
    {
    case XmCR_VALUE_CHANGED:
      {
    // sfx->scroll_itime ( mytime );
    pd_controller *pdc = get_controller(); // get pointer to controller
    if ( pdc )
      {
        if ( mytime > -1 )
          pdc->time_scrollto ( sfx->myself(), mytime );
      }
      }
      break;
    default :
      break;
    }
}


/** vector_frame::odrag_vert
    Drag in this view need to show the count and maybe the time
    ( need to convert count to time ) for all segments?
*/

void vector_frame::odrag_vert(Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  vector_frame *vfx = (vector_frame*)xptb;
  switch ( call->reason )
    {
    case XmCR_DRAG :
      {
    int count = (int)call->value + 1;
    char buffx[1024], buffc[66];
    // can we get the context for segments to calc time/counts
    pd_model *pmod = vfx->get_model();  // get the model
    int64 tpp = vfx->get_view()->get_pt(); // get time per pixel, which is irrrelevent for this view...
    if (pmod)
      {
        EVO_PatternDebug *pdo = pmod->get_patterndebug(); // get the main object
        if (pdo)
          {
        EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine( vfx->myself() ); // get the engine for this view
        if ( eng0 )
          {
            SharedMemory::lock shmLock; // needed because DVM patterns call GetName
            int nn = 0, mseg = eng0->GetNumSlice(); // how many segments

            for ( nn=0; nn<1024; nn++) buffx[nn] = '\0';
            for ( nn=0; nn<66; nn++)buffc[nn] = '\0';
            //  int64 mytime = esi->GetCycleTime(call->value);
            // sprintf (buffx, "Time[%sS]", feng ( pdo->TicksToTime ( call->value * tpp )) );

            sprintf (buffc, "Count[%d] ", count ); // global for all segments
            strcat ( buffx, buffc );

            EVD_SegInfo *esi = NULL;  // segment pointer
            for ( nn=0; nn<mseg; nn++)
              {
            esi = eng0->GetSegInfoPtr(nn); // get all segments
            if ( esi )
              {
                if ( eng0->GetNumCycles(nn) > 0 ) // lockup city if you dont check
                  {
                int64 mytime = esi->GetCycleTime(count);
                sprintf (buffc, "Time[%sS] ", feng ( pdo->TicksToTime ( mytime )) );
                strcat ( buffx, buffc );
                  }
              }
              }
          }
        else
          {
            sprintf (buffx, "Count[%d]", count );
          }
        UpdateStatus (buffx);
          }
      }
      }
    break;
    default :
      break;
    }
}


//to report col size changes to user setup
void vector_frame::stopDragArea( int current_x, int current_y, int   )
{
  int target_size = 0, neighbor_size = 0;
  int peter_paul = False;
  pd_model *pmod = NULL;
  EVD_SetupDef *us = NULL;

  if (local_gcm == NULL ) return;
  if ( local_coord == NULL ) return;

  XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
  XFlush( local_gcm->get_display() );

  if ( drag_mode == RIGHT_RESIZE_ZONE )
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
      if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
    {
      target_size = getWidth( drag_origin_rc ) + (current_x - drag_origin_pixel);  // get current col size
      if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
        target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
      else if (current_x >= getWindowWidth())
        target_size = getWindowWidth() - 6; //don't allow the column to be bigger
      // than the displayed window
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

      pmod = get_model(); // update the ONE user_setup
      if ( pmod )
        {
          pmod->change_gwidth ( drag_origin_rc, target_size);
        }
      setWidth ( drag_origin_rc, target_size );  // change size
    }
      else  //  shrink left column, grow origin column
    {
      target_size = getWidth( drag_origin_rc ) - (drag_origin_pixel - current_x);  // get current col size
      if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
        target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
      else if (current_x >= getWindowWidth())
        target_size = getWindowWidth() - 6; //don't allow the column to be bigger
      // than the displayed window
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

      pmod = get_model(); // update the ONE user_setup
      if ( pmod )
        {
          pmod->change_gwidth ( drag_origin_rc, target_size);
        }
      setWidth ( drag_origin_rc, target_size );  // change size
    }
      update();
      draw_list_str("pf::stopDragArea");   // change screen
    }
  else if ( drag_mode == BOTTOM_RESIZE_ZONE )
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          0, old_drag_value, window_width, old_drag_value );  // draw old drag line

      if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
    {
      target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
      setHeight ( drag_origin_rc, target_size );  // change size
      if ( drag_origin_rc == -1 ) // if its the header ...
        {
          pmod = get_model(); // update the ONE user_setup
          if ( pmod )
          pmod->change_gheight ( target_size );
        }
      update();
      setWindowExtents ( getWindowWidth()+1, getWindowHeight() ); // make it fix itself
    }
      else  //  shrink left column, grow origin column
    {
      target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
      if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
      setHeight ( drag_origin_rc, target_size );  // change size
      if ( drag_origin_rc == -1 ) // if its the header ...
        {
          pmod = get_model(); // update the ONE user_setup
          if ( pmod )
          pmod->change_gheight ( target_size );
        }
      update();
      setWindowExtents ( getWindowWidth()+1, getWindowHeight() ); // make it fix itself
    }
//       update();
//       draw_list_str("pf::stopDragArea");  // change screen
    }
  else if ( drag_mode == LEFT_RESIZE_ZONE ) // unhandled resize op, just clean up
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
    }
  else if ( drag_mode == TOP_RESIZE_ZONE ) // unhandled resize op, just clean up
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
          0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
    }
  drag_mode = NO_RESIZE_ZONE;
  old_drag_value = 0;
  drag_origin_pixel = 0;
  drag_origin_rc = 0;
}


int vector_frame::find_pgid ( int pgid_num, int *dim1, int *dim2, int *seg, int , int64 ) // 89294
{
  // lookup col from current setup object
  xselect *epoint = NULL;
  pd_model *pmod =get_model(); // get model for conversion data, select log
  if ( pmod )
    {
      EVD_SetupDef *setup = pmod->get_user_setup();
      if ( setup )
    {
      int colx = 0, cnum = setup->NumColumns(); // seach viewed cols
      int pp = 0, pmax = 0, nn = 0, nmax = 0;
      unfolded_pindef *upn = NULL;
      p_head *phx = NULL;
      for ( colx = 0; colx<cnum; colx++)
        {
          upn = pmod->get_fpindef ( colx );  // what the unfolded EVD_SetupPinDef looks like
          if ( upn ) // we will only have cols that are pin cols in this data structure
        {
          pmax = upn->get_num(); // how wide is the unfolded setup
          for ( pp=0; pp<pmax; pp++)
            {
              phx = upn->get_phead(pp); // get a position in the unfolded setup
              if (phx)
            {
              if ( phx->get_type() == 'p' ) // its a pin
                {
                  if ( phx->get_pgid() == pgid_num ) // is it our pgid
                {
                  *dim1 = colx;
                  *dim2 = pp; // phx->get_index(); << wrong
                  *seg = phx->get_seg();
                  return -1;
                }
                }
              else if ( phx->get_type() == 'b' ) // need to look into bus ?
                {
                  nmax = phx->get_bus_npins(); // a bus will have the pins inline
                  for ( nn=0; nn<nmax; nn++ )
                {
                  if ( phx->get_bus_pgid(nn) == pgid_num ) // our pgid
                    {
                      *dim1 = colx;
                      *dim2 = pp + (nn/4); // phx->get_index(); << wrong duh.
                      *seg = phx->get_seg();
                      return -1;
                    }
                }
                }
            }
            }
        }
        }
    }
    }

  *dim1 = -1;
  *dim2 = -1;
  *seg = -1;
  return pgid_num; // success, if bad, passes back the pgid it cant find
}

void pattern_frame::ChangeHeader() //AA.
{
  //cout<<"pattern_frame::ChangeHeader. pin ="<<ph1->get_index()<<endl;
  {
    //SharedMemory::lock shmLock;
    //update();
    refresh_view(0);

    //update status
    pd_model *pmod = get_model();
    if(pmod)
    {
      p_head& ph1 = pmod->get_selected_pin_1();
      char sel_report[2048];
      sprintf (sel_report, "Count[0] Pin[%s]",  pmod->pinname(ph1.get_pgid()) );
      UpdateStatus(sel_report);
    }
  }
}

void pattern_frame::refresh_view( int nn )
{
  pd_view_control *viewx = get_view ();
  if (viewx
      && viewx->get_orientation() != PDORIENT_VECTOR )  // 121194 fixed to best size - no scaling
  {
    int64 str=0, stp=0, pd_tpp;

    pd_tpp = viewx->get_pt();
    str = viewx->get_sst();
    stp = viewx->get_set();

    pd_model *model = get_model();
    if ( model )
    {
      // send change to model
      model->pseudo_execute(nn, str, stp, pd_tpp );
      load_or_execute();
    }

    update();
    update_scrollbars();
    draw_list_str( "" );
  }
}


void pattern_frame::layoutMatrix_1()
{
  int row = 0, column = 0, count = 0;
  int cumm_width = 0;
  int cumm_height = 0;
  bgo_frame *temp = NULL;
  const EVD_SetupColumn_t *cols = NULL;

  // get user_setup and setup the number of cols and the sizes
  pd_model *pmod = get_model(); // we get if from the model
  if (pmod)
  {
///unfolded_pindef *cupf = NULL;
    EVD_SetupDef *us = pmod->get_user_setup(); // get the user setup object
    if ( us )
    {
      app_cols = local_cols = us->NumColumns();    // get col num, the filtered version
      //       cols = us->GetColumns();             // get cols, the filtered set
      for (count=0; count < app_cols; count++ )    // collect col widths here too
      {
        setWidth ( count, pmod->get_gwidth(count) ); // copy in widths to use for columns
      }
      setHeight ( -1, pmod->get_gheight() );              // get header height from setup
      setHeight ( 0, getWindowHeight() - getHeight(-1) ); // and recompute the rest of the height
    }
  }

  colhead_bgo **pColBgo = new colhead_bgo*[cache_length];//AA.
  int i=0;

  created_rows = 0;  // init these 7-18-93 VG
  created_cols = 0;
  if (bgo_cache)
    for ( count=0; count < cache_length; count++ ) // safe the bgo_cache
      if ( bgo_cache[count] != NULL )
      {
        bgo_cache[count]->resetSafe();
        if ( bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 236 )
        {
          colhead_bgo *bgox = (colhead_bgo *)bgo_cache[count];
          //delete bgox;//AA.commented
          pColBgo[i]=bgox;//AA.
          ++i;
          bgox = NULL;
          bgo_cache[count] = NULL;
        }
        else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 237 )
        {
          patterna_bgo *bgoy = ( patterna_bgo*)bgo_cache[count];
          delete bgoy;
          bgoy = NULL;
          bgo_cache[count] = NULL;
        }
        else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 238 )
        {
          patterno_bgo *bgoz = ( patterno_bgo *)bgo_cache[count];
          delete bgoz;
          bgoz = NULL;
          bgo_cache[count] = NULL;
        }
      }

  local_bgo_counter = 0; // reset bgo_counter

  //// NOTE this frame has no column -1

  cumm_width = cumm_height = 0;
  row = -1;   // just do it (tm) we still need row -1, theroitecally
  column = 0; //  this has no column -1 anymore, we dont need it
  /*for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
  {
    getBgo( local_bgo_counter ); // makes sure the bgo_cache is big enough
    bgo_cache[local_bgo_counter] = (bgo_frame*)get_ch_bgo(); //this row only contains colheader bgos
    temp = bgo_cache[local_bgo_counter];
    if ( temp )
    {
      temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
      temp->setAppCoord ( row, column );
      temp->setSafe();
      local_bgo_counter++;
    }
    cumm_width += getWidth ( column );
    created_cols++;  // increment col count
    if ( cumm_width > window_width ) break;  // bail after we reach window edge
  }*/
  for(int ind = 0; ind < i; ++ind)
  {
    bgo_cache[local_bgo_counter] = pColBgo[ind];

    temp = bgo_cache[local_bgo_counter];
    if (temp)
      {
        temp->setPixmap ( local_icon );
        temp->setColors( G_TEXT, G_PLINE );
        temp->resetSafe();
      }

    if ( temp )
    {
      temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
      temp->setAppCoord ( row, column );
      temp->setSafe();
      local_bgo_counter++;
    }
    cumm_width += getWidth ( column );
    created_cols++;  // increment col count

    //local_bgo_counter++;
  }
  delete []pColBgo;

  cumm_height += getHeight( row );
  for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
  {
    column = 0; //  -1; no col -1 anymore
    cumm_width = 0;
    for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
    {
      getBgo( local_bgo_counter );
      if ( get_us_coltype(column) == (int)EVD_ShowPins ) // something NORMALLY not done in layout...
        bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
      else if ( get_us_coltype(column) == (int)EVD_ShowEvent ) // something NORMALLY not done in layout...
        bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
      else if ( get_us_coltype(column) == (int)EVD_ShowPinRefs )  {// something NORMALLY not done in layout...
        bgo_cache[local_bgo_counter] = (bgo_frame*)get_pa_bgo(); // make a pattern alias bgo
      }
      else
        bgo_cache[local_bgo_counter] = (bgo_frame*)get_po_bgo(); // make a generic pat info bgo
      temp = bgo_cache[local_bgo_counter];
      if ( temp )
      {
        temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
        temp->setAppCoord ( row, column );
        temp->setSafe();
        if ( row == selected_row && column == selected_col )
          temp->setSelect(1);
        local_bgo_counter++;
      }
      cumm_width += getWidth ( column );
      if ( cumm_width > window_width ) break; // bail when whe reach window edge
    }
    cumm_width = 0;
    cumm_height += getHeight( row );
    created_rows++;  // increment row count
    if ( cumm_height > window_height ) break; // bail when whe reach window bottom
  }
  TR_DEBUG0 ( LWF_TOOL, BIT_23, 0,"EXIT capture_frame::layoutMatrix()");
}


bgo_frame* pattern_frame::findBgoCoord( int row_, int col_ )
{
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
         if ( bgo_cache[row]->getSafe() == True )
           if ( bgo_cache[row]->isInCoord( row_, col_) == true  )
             return ( bgo_cache[row] );
   }
   return ( NULL );
}

void pattern_frame::UpdateHeader(int info)
{
  bool bIsHeaderMustBeChanged = info & 0x10;
  if(bIsHeaderMustBeChanged == false)
    return;

  pd_model *pmod = get_model();
  if(pmod == NULL)
  return;


  //cout<<"Colhead_bgo::UpdateHeader"<<endl;
/*
  {
    SharedMemory::lock shmLock;
    if ( pmod)
    {
      //XmTextFieldSetString ( setupNameText, (char *)"" );
      pmod->delete_user_setup();
      EVD_SetupDef *us1 = pmod->generate_template_setup();
      pmod->set_user_setup( us1 );
      //if (hfx) hfx->set_object( us1 );
      //app_kickit(False);
    }
  }
  */
  ChangeHeader( );

}
