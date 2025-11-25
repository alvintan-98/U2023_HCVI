////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// utilites to render waveforms 7-20-93 VG, 3-4-94 VG
#define PROFILER_ACTIVE 1
#define MINIMUM_TEXT_DISPLAY 44
#define MINIMUM_HEADER_DISPLAY 2
#define PROFILE_TEXT_OFFSET 4
#include "tool_globals.hxx"
#include "4gl_tools/wf_capture_motif/wfdlog_matrix.hxx"
extern int evnt_name, evnt_desc, evnt_file, evnt_line; // 1-13-97 VG
extern int evnt_period, evnt_frame; // 10-17-02 VG

void draw_arrow ( capture_bgo *bgo, int X1, int Y1, int dir );
void draw_transition ( capture_bgo *bgo, UTL_StateType before, UTL_StateType after, int center_x, int hi, int tri, int lo );
void draw_state ( capture_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color ); 
void init_trans_map();

static int init_done = 0;

#define GO_UP 0
#define GO_DOWN 1

#define MAX_TRANS_VALUE UTL_LAST_STATE
#define HAS_N  0
#define HAS_H  0x1
#define HAS_L  0x2
#define HAS_T  0x4
char trans_map[MAX_TRANS_VALUE];

#define DATALINE 3
#define COMPARELINE 2
static int transroom = 0; 
extern int reh_mode; // 4-16-94 VG


void set_transition_slope ( int value )  // 4-14-94 VG
{
   transroom = value; 
}

void draw_arrow ( capture_bgo *bgo, int X1, int Y1, int dir )
{
   int h = DATALINE;
   int h2 = h * 2;
   int color = 0;
   if ( dir == GO_UP ) // point up
   {
      bgo->add_line ( color, False, X1+h2, Y1+h, X1+h2+h2, Y1+h ); // bottom
      bgo->add_line ( color, False, X1+h2, Y1+h, X1+h2+h, Y1-h2 ); // left
      bgo->add_line ( color, False, X1+h2+h, Y1-h2, X1+h2+h2, Y1+h ); // right
   }
   else // get down !
   {
      bgo->add_line ( color, False, X1+h2, Y1-h, X1+h2+h2, Y1-h ); // top
      bgo->add_line ( color, False, X1+h2, Y1-h, X1+h2+h, Y1+h2 ); // left
      bgo->add_line ( color, False, X1+h2+h, Y1+h2, X1+h2+h2, Y1-h ); // right
   }
}

void draw_ptext ( capture_bgo *bgo, UTL_StateType xstate, int handle_desc, int handle_file, int handle_line, 
                       int color, int y1, int minx, int x1, int x2 )
{ // 1-10-97 VG
    if ( !evnt_desc && !evnt_file && !evnt_line ) return;
    if ( handle_desc == -1 && handle_file == -1 && handle_line == -1 ) return; // we dont need to process this

    if ( x2 < MINIMUM_TEXT_DISPLAY ) return; 

    char buff[8086];
    if (  xstate != UTL_CP_CLOSE_D ) // display only if the event duration
    {   // which works only for windows, single events always display text, if any.
        // void add_text ( char* text, int abs_x, int abs_y, int abs_color, int clip_duration = 32000 );
        EVW_WFDataLog *dlog = (EVW_WFDataLog*)datalog_holder->get_object();
        buff[0]='\0';
        {
            char *xtext = NULL;
            SharedMemory::lock shmLock;
            if (evnt_desc) if (handle_desc != -1 )
            {
                   xtext = ( char*)dlog->profiler_str (handle_desc);
                   if ( xtext )
                      strcat ( buff, dlog->profiler_str (handle_desc) );
            }
            if (evnt_file) if (handle_file != -1 ) 
            {
                   xtext = ( char*)dlog->profiler_str (handle_file);
                   if ( xtext )
                      strcat ( buff, dlog->profiler_str (handle_file) );
            }
            if (evnt_line) if (handle_line != -1 ) 
            {
	      char number[10];
	      sprintf (number,":%d", handle_line);
	      strcat ( buff, number );
            }
        }
        TR_DEBUG7 ( LWF_TOOL, BIT_18, 0, "draw_ptext() %s = hes = %d,%d,%d, xes = %d,%d,%d", 
         buff, handle_desc, handle_file, handle_line, x1, x2, minx );
        if ( x1 < minx ) bgo->add_text ( buff, minx, y1+PROFILE_TEXT_OFFSET, color, x2 );
        else bgo->add_text ( buff, x1, y1+PROFILE_TEXT_OFFSET, color, x2 ); 
    }
}

void draw_pstate ( capture_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color  ) 
{
    int tscale = transroom;
    if ( (x2-x1) < transroom ) tscale = x2-x1;  // 4-17-94 VG
    int X1 = x1 + tscale;  // make room for the transitions 7-22-93 VG
    int X2 = x2 - tscale;
    int C1 = x1 + COMPARELINE;  // keep compare thingies 4-16-94 VG
    int C2 = x1 - COMPARELINE;
    init_trans_map();  // tag physical characteristics of the states in order to create transition zone
    switch ( state & 0x3f )
    {
      case UTL_XCARE:
        bgo->add_line ( color, True, X1, Hi,  X2, Hi ); 
        bgo->add_line ( color, True, X1, Tri, X2, Tri );
        bgo->add_line ( color, True, X1, Lo,  X2, Lo );  break;
      case UTL_DR_V: /* drive a specific voltage level - currently unimplimented */
        draw_arrow ( bgo, X1, Tri, GO_DOWN ); break;
      case UTL_NO_STATE: break;  // draw ... nothing ! we can do that.
        
        /* Snapshot compares (single event - not a window) */
        
      case UTL_CP_D: /* profiler singe event */
        bgo->add_line ( color, False, x1, Hi, x1, Lo );  // vert
        break; 
        
        /* Window compares (for duration between open and close) */
        
      case UTL_CP_OPEN_D: /* profiler range event. */
        // void add_frect( int color, int dash, int x1, int y1, int x2, int y2 );
        if ( x2 == x1 )
        {
            //  x2 = x1 + 1; // dont compress down to nothing!
            bgo->add_line ( color, False, x1, Hi+2, x2, Lo-2 ); // now make them lines 3-28-97 VG
        }
        else
        {
           if ( x1 < -1 ) x1 = -1;
           if ( x2 > 2000 ) x2 = 2000;
            bgo->add_frect( color, False, x1, Hi+2, x2, Lo-2 );
        }
        break; 
        
      case UTL_CP_CLOSE_D: /* profiler close range. */
        //  bgo->add_line ( color, False, x1, Hi,   x1, Lo );  break;   // vert
        
      default : break;
    }
    
    if ( state & UTL_EDGE_MARK )  
        bgo->add_line ( color, True, X1, Hi, X1, Lo ); 
    
    if ( state & UTL_PERIOD_MARK )  
    {
        if ( reh_mode )
        {
            bgo->add_line ( 13, True, x1, Hi-5, x1, Lo+5 ); 
        }
        else
        {
            bgo->add_line ( color, False, x1, Hi-3, x1, Hi-5 ); 
            bgo->add_line ( color, False, x1, Lo+3, x1, Lo+5 ); 
        }
    }
}

int draw_htext ( capture_bgo *bgo, char *text, int color, int y1, int minx, int x1, int x2 ) // header text 9-19-02 VG
{ // 1-10-97 VG
    TR_DEBUG4 ( LWF_TOOL, BIT_18, 0, "draw_htext() = %s, xes = %d, %d, %d", 
         text == NULL ? "NULL" : text, x1, x2, minx );
    if ( text == NULL ) return 0;
    if ( x2 < MINIMUM_HEADER_DISPLAY ) return 0;  // we'll do something different for headers 
    bgo->add_text ( text, ( x1 < minx ) ? minx : x1, y1+PROFILE_TEXT_OFFSET, color, x2 ); 
    return ( XTextWidth ( gcm->get_font(GCM_FONT_1), text, strlen(text) ) ); // text width
}


void draw_text ( capture_bgo *bgo, UTL_StateType, const char *text, int color, int y1, int minx, int x1, int x2 )
{ // 1-10-97 VG
    TR_DEBUG4 ( LWF_TOOL, BIT_18, 0, "draw_text() = %s, xes = %d, %d, %d", 
         text == NULL ? "NULL" : text, x1, x2, minx );
    if ( !evnt_name ) return;  // from the dialog box enable 
  //  if ( x1 < minx ) return;
    if ( text == NULL ) return;
    if ( x2 < MINIMUM_TEXT_DISPLAY ) return;  // 3-28-97 VG
    
    bgo->add_text ( text, ( x1 < minx ) ? minx : x1, y1+PROFILE_TEXT_OFFSET, color, x2 ); 
}

void draw_hperiod ( capture_bgo *bgo, int x1, int , int Hi, int , int Lo, int color  ) 
{
  if ( !evnt_period ) return;
  if ( reh_mode )
    {
      bgo->add_line ( color, True, x1, Hi-5, x1, Lo+5 ); 
    }
  else
    {
      bgo->add_line ( color, False, x1, Hi-3, x1, Hi-5 ); 
      bgo->add_line ( color, False, x1, Lo+3, x1, Lo+5 ); 
    }
}

void draw_hbar ( capture_bgo *bgo, int x1, int x2, int Hi, int color  ) 
{
  bgo->add_line ( color, False, x1, Hi, x2, Hi ); 
  bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 ); 
  bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 ); 
}

void draw_state ( capture_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color  ) 
{
  int tscale = transroom;
  if ( (x2-x1) < transroom ) tscale = x2-x1;  // 4-17-94 VG
  int X1 = x1 + tscale;  // make room for the transitions 7-22-93 VG
  int X2 = x2 - tscale;
  int C1 = x1 + COMPARELINE;  // keep compare thingies 4-16-94 VG
  int C2 = x1 - COMPARELINE;
  init_trans_map();  // tag physical characteristics of the states in order to create transition zone
  switch ( state & 0x3f )
  {
    case UTL_DR_H:           /* drive high #WFC# */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); break;
    case UTL_DR_H_IF1:       /* drive high if the pattern data is a one */
         draw_arrow ( bgo, X1, Hi, GO_UP );
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_H_IFON:      /* drive high if the driver is on */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, True, X1, Tri, X2, Tri ); break;
    case UTL_DR_H_IFON_IF1:  /* drive high if the driver is on and the pattern data is a one */
         draw_arrow ( bgo, X1, Hi, GO_UP );
         bgo->add_line ( color, False, X1, Lo, X2,  Lo ); 
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Hi, X2,  Hi );  break;
    case UTL_DR_L:           /* drive low #WFC# */
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_L_IF0:       /* drive low if the pattern data is a zero */
         draw_arrow ( bgo, X1, Lo, GO_DOWN );
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_L_IFON:      /* drive low if the driver is on */
         bgo->add_line ( color, False, X1, Lo, X2,  Lo ); 
         bgo->add_line ( color, True, X1, Tri, X2, Tri ); break;
    case UTL_DR_L_IFON_IF0:  /* drive low if the driver is on and the pattern data is a zero */
         draw_arrow ( bgo, X1, Hi, GO_DOWN );
         bgo->add_line ( color, False, X1, Lo, X2,  Lo ); 
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Hi, X2,  Hi );  break;
    case UTL_DR_D:           /* drive pattern data 0 */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, False, X1, Hi+DATALINE, X2, Hi+DATALINE );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_D_IFON:      /* drive pattern data if the driver is on */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, False, X1, Hi+DATALINE, X2, Hi+DATALINE );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_DNOT:        /* drive inverted pattern data 0 */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, False, X1, Lo-DATALINE, X2, Lo-DATALINE );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_DNOT_IFON:   /* drive inverted pattern data if the driver is on */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, False, X1, Lo-DATALINE, X2, Lo-DATALINE );
         bgo->add_line ( color, False, X1, Lo, X2, Lo ); break;
    case UTL_DR_OFF:         /* driver off - tristate #WFC# */
         bgo->add_line ( color, True, X1, Tri, X2, Tri ); break;
    case UTL_DR_P:           /* drive data from previous cycle */
         bgo->add_line ( color, False, X1, Hi, X2, Hi ); 
         bgo->add_line ( color, False, X1, Lo, X2, Lo );  break;
    case UTL_XCARE :
         bgo->add_line ( color, True, X1, Hi,  X2, Hi ); 
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Lo,  X2, Lo );  break;
    case UTL_DR_V:           /* drive a specific voltage level - currently unimplimented */
         draw_arrow ( bgo, X1, Tri, GO_DOWN ); break;
    case UTL_DR_SET_H:       /* set driver to high even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Hi,  X2, Hi ); break;
    case UTL_DR_SET_H_IF1:   /* set driver to high if the pattern data is a one even though the driver is off - a latent state */
         draw_arrow ( bgo, X1, Hi, GO_UP );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Hi,  X2, Hi ); break;
    case UTL_DR_SET_L:       /* set driver to low even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Lo,  X2, Lo ); break;
    case UTL_DR_SET_L_IF0:   /* set driver to low if the pattern data is a zero even though the driver is off - a latent state */
         draw_arrow ( bgo, X1, Lo, GO_DOWN );
         bgo->add_line ( color, True, X1, Tri, X2, Tri );
         bgo->add_line ( color, True, X1, Lo,  X2, Lo ); break;
    case UTL_DR_SET_D:       /* set driver to pattern data even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Lo,   X2, Lo );
         bgo->add_line ( color, True, X1, Tri,  X2, Tri );
         bgo->add_line ( color, True, X1, Hi,   X2, Hi ); 
         bgo->add_line ( color, True, X1, Hi+DATALINE, X2, Hi+DATALINE ); break;
    case UTL_DR_SET_DNOT:    /* set driver to inverted pattern data even though the driver is off - a latent state */
         bgo->add_line ( color, True, X1, Tri,  X2, Tri );
         bgo->add_line ( color, True, X1, Hi,   X2, Hi ); 
         bgo->add_line ( color, True, X1, Lo-DATALINE, X2, Lo-DATALINE );
         bgo->add_line ( color, True, X1, Lo,   X2, Lo ); break;

    case UTL_NO_STATE : break;  // draw ... nothing ! we can do that.

        /* Snapshot compares (single event - not a window) */

    case UTL_CP_D :                       /* compare for pattern data */
         bgo->add_line ( color, False, C1, Hi,   C2, Hi ); 
         bgo->add_line ( color, False, C1, Hi+DATALINE, C2, Hi+DATALINE ); // 2hi bars
         bgo->add_line ( color, False, x1, Hi+DATALINE, x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar
    case UTL_CP_D_HOLD :                  /* compare for pattern data hold */
         bgo->add_line ( color, False, C1, Hi,   C2, Hi ); 
         bgo->add_line ( color, False, C1, Hi+DATALINE, C2, Hi+DATALINE ); // 2hi bars
         bgo->add_line ( color, False, x1, Hi+DATALINE, x1, Lo );   // vert
         bgo->add_line ( color, False, C2-1, Hi+DATALINE, C2-1, Lo );   // vert2
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar
    case UTL_CP_DNOT :                    /* compare for inverted pattern data */
         bgo->add_line ( color, False, C1, Hi,   C2, Hi );   // hi bar
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo );   // lo bar
         bgo->add_line ( color, False, C1, Lo-DATALINE, C2, Lo-DATALINE ); break;  // lo bar
    case UTL_CP_H_IF1 :                   /* compare for a high if the pattern data is a one */
         draw_arrow ( bgo, x1-6, Hi, GO_UP );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Hi,   C2, Hi ); break;  // hi bar
         /*case EVW_CP_H_IF0 :                   // compare for a high if the pattern data is a zero
         draw_arrow ( bgo, x1-6, Lo, GO_UP );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Hi,   C2, Hi ); break;  // hi bar */
    case UTL_CP_L_IF0 :                   /* compare for a low if the pattern data is a zero */
         draw_arrow ( bgo, x1-6, Lo, GO_DOWN );
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar
         /*case EVW_CP_L_IF1 :                   // compare for a low if the pattern data is a one
         draw_arrow (bgo, x1-6, Hi, GO_DOWN );
         bgo->add_line ( color, False, x1,   Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, C1, Lo,   C2, Lo ); break;  // lo bar */
    case UTL_CP_F :                       /* compare for float #WFC# */
         if ( reh_mode )
         {
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   // bgo->add_line ( color, False, x1, Tri-1, x1, Tri+1 );
	   //bgo->add_line ( color, False, x1, Tri-3, x1, Tri+3 ); // make head&tail longer
	   bgo->add_line ( color, False, x1, Tri-1, x1, Tri+1 ); // make head&tail longer
	   bgo->add_line ( color, False, x1-1, Tri-1, x1-1, Tri+1 );
	   bgo->add_line ( color, False, x1+1, Tri-1, x1+1, Tri+1 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
           bgo->add_line ( color, False, C1, Tri,  C2, Tri );  // mid bar
         }
         break;
    case UTL_CP_FNOT :                    /* compare for not float - high or low regardless of pattern data #WFC# */
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x1, Hi+3 );
            bgo->add_line ( color, False, x1-1, Hi, x1-1, Hi+3 );
            bgo->add_line ( color, False, x1+1, Hi, x1+1, Hi+3 );
            bgo->add_line ( color, False, x1, Lo, x1, Lo-3 );
            bgo->add_line ( color, False, x1-1, Lo, x1-1, Lo-3 );
            bgo->add_line ( color, False, x1+1, Lo, x1+1, Lo-3 );
         } else
         {
           bgo->add_line ( color, False, C1, Hi,   C2, Hi );   // hi bar
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
           bgo->add_line ( color, False, C1, Lo,   C2, Lo );  // lo bar
         }
         break;


   // missing states 4-16-94 VG

    case UTL_CP_H :                   /* compare for a high 4-16-94 VG */
         if ( reh_mode )
         {
	   // bgo->add_line ( color, False, x1, Hi, x1, Hi+3 );
	   // bgo->add_line ( color, False, x1-1, Hi, x1-1, Hi+3 );
	   // bgo->add_line ( color, False, x1+1, Hi, x1+1, Hi+3 );
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   bgo->add_line ( color, False, x1, Hi, x1-1, Hi+2 );
	   bgo->add_line ( color, False, x1, Hi, x1+1, Hi+2 );
	   bgo->add_line ( color, False, x1, Hi, x1, Tri );   // fix tail 9-4-03 VG
	   bgo->add_line ( color, False, x1, Hi-2, x1-2, Hi+3 ); // double up head lines
	   bgo->add_line ( color, False, x1, Hi-2, x1+2, Hi+3 );
	   
         } 
	 else
         {
            bgo->add_line ( color, False, x1, Hi, x1, Lo );   // vert
            bgo->add_line ( color, False, C1, Hi, C2, Hi );
         }
         break;  // hi bar
    case UTL_CP_H_HOLD :              /* compare for a high hold */
         if ( reh_mode )
         {
	   // bgo->add_line ( color, False, x1, Hi, x1, Hi+3 );
	   // bgo->add_line ( color, False, x1-1, Hi, x1-1, Hi+3 );
	   // bgo->add_line ( color, False, x1+1, Hi, x1+1, Hi+3 );
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   bgo->add_line ( color, False, x1, Hi, x1-1, Hi+2 );
	   bgo->add_line ( color, False, x1, Hi, x1+1, Hi+2 );
	   bgo->add_line ( color, False, x1, Hi, x1, Tri );   // fix tail 9-4-03 VG
	   bgo->add_line ( color, False, x1+2, Hi+3, x1+2, Tri );   // double tail
	   bgo->add_line ( color, False, x1, Hi-2, x1-2, Hi+3 ); // double up head lines
	   bgo->add_line ( color, False, x1, Hi-2, x1+2, Hi+3 );
	   
         } 
	 else
         {
            bgo->add_line ( color, False, x1, Hi, x1, Lo );   // vert
            bgo->add_line ( color, False, C2-1, Hi, C2-1, Lo );   // vert2
            bgo->add_line ( color, False, C1, Hi, C2, Hi );
            bgo->add_line ( color, False, x1, Lo, C2-1, Lo );
         }
         break;  // hi bar
    case UTL_CP_L:                   /* compare for a low */
         if ( reh_mode )
         {
	   // bgo->add_line ( color, False, x1, Lo, x1, Lo-3 );
	   // bgo->add_line ( color, False, x1-1, Lo, x1-1, Lo-3 );
	   // bgo->add_line ( color, False, x1+1, Lo, x1+1, Lo-3 );
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   bgo->add_line ( color, False, x1, Lo, x1-1, Lo-2 );
	   bgo->add_line ( color, False, x1, Lo, x1+1, Lo-2 );
           bgo->add_line ( color, False, x1, Tri, x1, Lo ); // fix tail 9-4-03 VG  
	   bgo->add_line ( color, False, x1, Lo+2, x1-2, Lo-3 ); // double up head lines
	   bgo->add_line ( color, False, x1, Lo+2, x1+2, Lo-3 );
         }
	 else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );   // vert
           bgo->add_line ( color, False, C1, Lo, C2, Lo );
         }
         break;  // lo bar
    case UTL_CP_L_HOLD:              /* compare for a low */
         if ( reh_mode )
         {
	   // bgo->add_line ( color, False, x1, Lo, x1, Lo-3 );
	   // bgo->add_line ( color, False, x1-1, Lo, x1-1, Lo-3 );
	   // bgo->add_line ( color, False, x1+1, Lo, x1+1, Lo-3 );
	   // LTXun25493 71101 craptureTool compare hi lo drawing changes 8-19-03 VG
	   bgo->add_line ( color, False, x1, Lo, x1-1, Lo-2 );
	   bgo->add_line ( color, False, x1, Lo, x1+1, Lo-2 );
           bgo->add_line ( color, False, x1, Tri, x1, Lo ); // fix tail 9-4-03 VG  
	   bgo->add_line ( color, False, x1+2, Hi+3, x1+2, Tri );   // double tail
	   bgo->add_line ( color, False, x1, Lo+2, x1-2, Lo-3 ); // double up head lines
	   bgo->add_line ( color, False, x1, Lo+2, x1+2, Lo-3 );
         }
	 else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );   // vert
            bgo->add_line ( color, False, C2-1, Hi, C2-1, Lo );   // vert2
           bgo->add_line ( color, False, C1, Lo, C2, Lo );
         }
         break;  // lo bar
    case UTL_CP_OPEN_L:     // 	"CompareOpenLow",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
           bgo->add_line ( color, False, x1, Lo, x2, Lo );
         }
         break;
    case UTL_CP_CLOSE_L:    // 	"CompareCloseLow",
         if ( ! reh_mode )
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
         break;
    case UTL_CP_OPEN_H :    //	"CompareOpenHigh",    
         /// test mode 1-13-96 VG
         ///   bgo->add_frect ( color, False, x1, Hi, x2, Lo );
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi, x1, Lo );
           bgo->add_line ( color, False, x1, Hi, x2, Hi );
         }
         break;
    case UTL_CP_CLOSE_H :   //	"CompareCloseHigh",
         if ( ! reh_mode )
            bgo->add_line ( color, False, x1, Hi, x1, Lo );
         break;
    case UTL_CP_CONT_H :    //	"CompareContinueHigh",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
         } else
           bgo->add_line ( color, False, x1, Hi, x2, Hi );
         break;
    case UTL_CP_CONT_L :    // 	"CompareContinueLow",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
           bgo->add_line ( color, False, x1, Lo, x2, Lo );
         break;
    case UTL_CP_CONT_FNOT : // 	"CompareContinueNotFloat",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
         {
           bgo->add_line ( color, False, x1, Hi, x2, Hi );
           bgo->add_line ( color, False, x1, Lo, x2, Lo );
         }
         break;
    case UTL_CP_CONT_F :    // 	"CompareContinueFloat",
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Tri, x2, Tri );
            bgo->add_line ( color, False, x1, Tri-1, x2, Tri-1 );
            bgo->add_line ( color, False, x1, Tri+1, x2, Tri+1 );
         } else
           bgo->add_line ( color, False, x1, Tri, x2, Tri );
         break;

    /* Window compares (for duration between open and close) */
    case UTL_CP_OPEN_F :                  /* open a window and compare for float #WFC# */
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Tri,   x2, Tri );
            bgo->add_line ( color, False, x1, Tri-1, x2, Tri-1 );
            bgo->add_line ( color, False, x1, Tri+1, x2, Tri+1 );
         } else
         {
           bgo->add_line ( color, False, x1, Tri,  x2, Tri ); // mid line
           bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         }
          break; 
    case UTL_CP_CLOSE_F :                 /* close a float window #WFC# */
         if ( ! reh_mode )
           bgo->add_line ( color, False, x1, Hi, x1, Lo ); 
         break;   // vert
    case UTL_CP_OPEN_FNOT :               /* open a window and compare for not float - high or low regardless of pattern data #WFC# */
         if ( reh_mode )
         {
            bgo->add_line ( color, False, x1, Hi, x2, Hi );
            bgo->add_line ( color, False, x1, Hi+1, x2, Hi+1 );
            bgo->add_line ( color, False, x1, Hi+2, x2, Hi+2 );
            bgo->add_line ( color, False, x1, Lo, x2, Lo );
            bgo->add_line ( color, False, x1, Lo-1, x2, Lo-1 );
            bgo->add_line ( color, False, x1, Lo-2, x2, Lo-2 );
         } else
         {
            bgo->add_line ( color, False, x1, Hi,   x2, Hi ); // hi bar
            bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
            bgo->add_line ( color, False, x1, Lo,   x2, Lo );   // lo bar
         }
         break; 
    case UTL_CP_CLOSE_FNOT :              /* close a not float window #WFC# */
         if ( ! reh_mode )
           bgo->add_line ( color, False, x1, Hi,   x1, Lo ); 
         break;   // vert

    case UTL_CP_OPEN_D :                  /* open a window and compare for pattern data */
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, x1, Hi,   x2, Hi ); 
         bgo->add_line ( color, False, x1, Hi+DATALINE, x2, Hi+DATALINE ); // 2hi bars
         bgo->add_line ( color, False, x1, Lo,   x2, Lo ); 
         
         break;  // lo bar
         
    case UTL_CP_CLOSE_D :                 /* close a pattern data window */
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );  break;   // vert
         /*case EVW_CP_OPEN_DNOT :               // open a window and compare for inverted pattern data
         bgo->add_line ( color, False, x1, Hi,   x2, Hi ); 
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );   // vert
         bgo->add_line ( color, False, x1, Lo,   x2, Lo );   // lo bar
         bgo->add_line ( color, False, x1, Lo-DATALINE, x2, Lo-DATALINE ); break;  // lo bar
         case EVW_CP_CLOSE_DNOT :              // close an inverted pattern data window 
         bgo->add_line ( color, False, x1, Hi,   x1, Lo );  break;   // vert*/
    default : break;
  }

  if ( state & UTL_EDGE_MARK )  
         bgo->add_line ( color, True, X1, Hi, X1, Lo ); 

  if ( state & UTL_PERIOD_MARK )  
  {
     if ( !evnt_period ) return;
     if ( reh_mode )
     {
       bgo->add_line ( 13, True, x1, Hi-5, x1, Lo+5 ); 
     }
     else
     {
//      bgo->add_line ( color, False, x1, Hi-3, x1, Hi+2 ); 
//      bgo->add_line ( color, False, x1, Lo, x1, Lo+4 ); 
        bgo->add_line ( color, False, x1, Hi-3, x1, Hi-5 ); 
        bgo->add_line ( color, False, x1, Lo+3, x1, Lo+5 ); 
     }
  }

}

void draw_transition ( capture_bgo *bgo, UTL_StateType before, UTL_StateType after, int center_x,
     int hi, int tri, int lo, int color, int trans_width  )
{
   int tscale = transroom;

   if ( trans_width < transroom )  // 4-17-94 VG
      tscale = trans_width;

   int left = center_x - tscale;   // key X locations 
   int right = center_x + tscale;
   int mid = center_x;
   if ( trans_map[ before & 0x3f ] == HAS_N ) return;  // bail early, avoid the rush
   // To make a series of DriveOns not show transitions 9-14-05 VG
   if (((before & 0x3f) == UTL_DR_P) && ((after & 0x3f) == UTL_DR_P))  
   {
       bgo->add_line ( color, False, left, hi, right, hi );
       bgo->add_line ( color, False, left, lo, right, lo ); 
       return;
   }
   switch ( trans_map[before & 0x3f ] ) 
   {
      case 1 : // H before state
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, hi, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
         }
         break;
      case 2 : // L before state
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, lo, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, lo, mid, tri );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
         }
         break;
      case 3 : // HL before state
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, False, left, lo, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, hi, right, lo ); 
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri );
             bgo->add_line ( color, False, left, lo, mid, tri ); 
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, lo );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi );
             bgo->add_line ( color, True, mid, tri, right, tri ); break;
         }
         break;
      case 4 : // T before state
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, mid, tri, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, mid, tri, right, lo ); 
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
           case 4 :  // T
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
           case 6 : // LT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, mid, tri, right, lo ); break;
           case 7 : // HLT
             bgo->add_line ( color, True, left, tri, right, tri ); 
             bgo->add_line ( color, False, mid, tri, right, lo );
             bgo->add_line ( color, False, mid, tri, right, hi ); break;
         }
         break;
      case 5 : // HT before state
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, mid, tri, right, hi );
             bgo->add_line ( color, False, left, hi, right, hi ); break;
           case 2 : // L
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, hi, right, hi ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, hi, right, hi );
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, True, left, tri, right, tri );
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 7 : // HLT
             bgo->add_line ( color, False, left, hi, right, hi ); 
             bgo->add_line ( color, False, left, hi, right, lo ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
         }
         break;
      case 6 : // LT before state
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, True, left, tri, mid, tri ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, tri, mid, lo ); 
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, False, left, lo, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, True, left, tri, right, tri ); 
             bgo->add_line ( color, False, left, lo, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, lo, right, lo ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, True, left, tri, right, tri ); 
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, False, left, lo, right, lo ); break;
         }
         break;
      case 7 : // HLT
         switch ( trans_map[after & 0x3f ] ) 
         {
           case HAS_N : return;
           case 1 : // H
             bgo->add_line ( color, False, left, hi, right, hi ); 
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, True, left, tri, mid, tri ); break;
           case 2 : // L
             bgo->add_line ( color, False, left, lo, right, lo ); 
             bgo->add_line ( color, False, left, hi, right, lo ); 
             bgo->add_line ( color, True, left, tri, mid, tri ); break;
           case 3 : // HL
             bgo->add_line ( color, True, left, tri, mid, tri ); 
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, False, left, hi, right, lo ); break;
           case 4 : // T
             bgo->add_line ( color, False, left, hi, mid, tri ); 
             bgo->add_line ( color, False, left, lo, mid, tri ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 5 : // HT
             bgo->add_line ( color, False, left, hi, right, hi ); 
             bgo->add_line ( color, False, left, lo, right, hi ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 6 : // LT
             bgo->add_line ( color, False, left, lo, right, lo ); 
             bgo->add_line ( color, False, left, hi, right, lo ); 
             bgo->add_line ( color, True, left, tri, right, tri ); break;
           case 7 : // HLT
             bgo->add_line ( color, True, left, tri, right, tri ); 
             bgo->add_line ( color, False, left, hi, right, lo );
             bgo->add_line ( color, False, left, lo, right, hi ); break;
         }
         break;
   }
}

void init_trans_map()  // tag physical characteristics of the states in order to create transition zone
{
   if ( init_done == 1 ) return;
   trans_map[UTL_FIRST_STATE ] = HAS_N;
   trans_map[UTL_DR_H ] = HAS_H;
   trans_map[UTL_DR_H_IF1 ] = HAS_H + HAS_L;
   trans_map[UTL_DR_H_IFON ] = HAS_H + HAS_T;
   trans_map[UTL_DR_H_IFON_IF1 ] = HAS_H + HAS_T + HAS_L;
   trans_map[UTL_DR_L ] = HAS_L;
   trans_map[UTL_DR_L_IF0 ] = HAS_L + HAS_H;
   trans_map[UTL_DR_L_IFON ] = HAS_L + HAS_T;
   trans_map[UTL_DR_L_IFON_IF0 ] = HAS_L + HAS_T + HAS_H;
   trans_map[UTL_DR_D ] = HAS_H + HAS_L;
   trans_map[UTL_DR_D_IFON ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_DR_DNOT ] = HAS_H + HAS_L;
   trans_map[UTL_DR_DNOT_IFON ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_DR_OFF ] = HAS_T;
   trans_map[UTL_DR_P ] = HAS_H + HAS_L;
   trans_map[UTL_DR_V ] = HAS_N;
   trans_map[UTL_DR_SET_H ] = HAS_H + HAS_T;
   trans_map[UTL_DR_SET_H_IF1 ] = HAS_H + HAS_T;
   trans_map[UTL_DR_SET_L ] = HAS_L + HAS_T;
   trans_map[UTL_DR_SET_L_IF0 ] = HAS_L + HAS_T;
   trans_map[UTL_DR_SET_D ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_DR_SET_DNOT ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_CP_D ] = HAS_N;
   trans_map[UTL_CP_D_HOLD ] = HAS_N;
   trans_map[UTL_CP_DNOT ] = HAS_N;
   trans_map[UTL_CP_H_IF1 ] = HAS_N;
   //trans_map[EVW_CP_H_IF0 ] = HAS_N;
   trans_map[UTL_CP_L_IF0 ] = HAS_N;
   //trans_map[EVW_CP_L_IF1 ] = HAS_N;
   trans_map[UTL_CP_F ] = HAS_N;
   trans_map[UTL_CP_FNOT ] = HAS_N;
   trans_map[UTL_CP_OPEN_D ] = HAS_N;
   trans_map[UTL_CP_CLOSE_D ] = HAS_N;
   //trans_map[EVW_CP_OPEN_DNOT ] = HAS_N;
   //trans_map[EVW_CP_CLOSE_DNOT ] = HAS_N;
   trans_map[UTL_CP_OPEN_F ] = HAS_N;
   trans_map[UTL_CP_CLOSE_F ] = HAS_N;
   trans_map[UTL_CP_OPEN_FNOT ] = HAS_N;
   trans_map[UTL_CP_CLOSE_FNOT ] = HAS_N;
   trans_map[UTL_XCARE ] = HAS_H + HAS_L + HAS_T;
   trans_map[UTL_NO_STATE ] = HAS_N;
   trans_map[UTL_ECP_OPEN_L ] = HAS_N;
   trans_map[UTL_ECP_OPEN_D ] = HAS_N;
   trans_map[UTL_ECP_OPEN_H ] = HAS_N;
   trans_map[UTL_ECP_CLOSE ] = HAS_N;
   trans_map[UTL_CP_H ] = HAS_N;
   trans_map[UTL_CP_L ] = HAS_N;
   trans_map[UTL_CP_H_HOLD ] = HAS_N;
   trans_map[UTL_CP_L_HOLD ] = HAS_N;
   trans_map[UTL_CP_OPEN_H ] = HAS_N;
   trans_map[UTL_CP_CLOSE_H ] = HAS_N;
   trans_map[UTL_CP_OPEN_L ] = HAS_N;
   trans_map[UTL_CP_CLOSE_L ] = HAS_N;
   trans_map[UTL_CP_CONT_H ] = HAS_N;
   trans_map[UTL_CP_CONT_L ] = HAS_N;
   trans_map[UTL_CP_CONT_F ] = HAS_N;
   trans_map[UTL_CP_CONT_FNOT ] = HAS_N;
   trans_map[UTL_RESP_XCARE ] = HAS_N;

   trans_map[UTL_EDGE_MARK ] = HAS_N;
   trans_map[UTL_PERIOD_MARK ] = HAS_N;
   trans_map[UTL_CONTINUE ] = HAS_N;
   init_done = 1;
}



