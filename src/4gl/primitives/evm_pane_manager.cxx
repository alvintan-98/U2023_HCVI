////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2006
// Author: Val Greene
// Created: 9-16-2006

#ifndef EVM_PANE_MANAGER_HXX
#include <evm_pane_manager.hxx>
#endif


evm_pane::evm_pane( Widget child, int orient, int percent, int showsash ) // ctor
  :  Parent(NULL),
     UserWidget(child),
     PaneSash(NULL),
     PaneCursor(),
     childPercentage(percent),
     isPane0(False),
     suppress_sashes (showsash)
{
  if ( child )
    {
      Parent = XtParent (child);
      XmString mess = XmStringCreateSimple ( (char*)"" );  // swat the visible string
      if (orient == EVM_PANE_VERTICAL)
	PaneSash = XtVaCreateManagedWidget("paneChildPane", xmPushButtonWidgetClass,
					   Parent,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_NONE,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment,XmATTACH_FORM,
					   XmNwidth, EVM_PANE_SIZE,
					   XmNborderWidth, 0,
					   XmNhighlightThickness, 0,
					   XmNlabelString, mess,
					   NULL );
      else if (orient == EVM_PANE_HORIZONTAL)
	PaneSash = XtVaCreateManagedWidget("paneChildPane", xmPushButtonWidgetClass,
					   Parent,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment,XmATTACH_NONE,
					   XmNheight, EVM_PANE_SIZE,
					   XmNborderWidth, 0,
					   XmNhighlightThickness, 0,
					   XmNlabelString, mess,
					   NULL );
      XmStringFree ( mess );
      // create PaneCursor -- need to know orientation
      if (XtWindow(PaneSash) > 0 )
	{
	  if (orient == EVM_PANE_VERTICAL)
	    PaneCursor = XCreateFontCursor( XtDisplay(PaneSash), XC_sb_h_double_arrow );
	  else if (orient == EVM_PANE_HORIZONTAL)
	    PaneCursor = XCreateFontCursor( XtDisplay(PaneSash), XC_sb_v_double_arrow );
	}
      XDefineCursor( XtDisplay(PaneSash),XtWindow(PaneSash), PaneCursor );
      if ((suppress_sashes > 0) && PaneSash )
	XtUnmanageChild(PaneSash);
    }
}


evm_pane::~evm_pane()  // dtor
{
  // dealloc cursor
  XUndefineCursor( XtDisplay(PaneSash), XtWindow(PaneSash) );
  XFreeCursor ( XtDisplay(PaneSash), PaneCursor );

  // destroy widgets
  if ( PaneSash )
    {
      XtUnrealizeWidget ( PaneSash );
      XtDestroyWidget ( PaneSash );
    }

  //  UserWidget
  UserWidget = NULL;

}

void evm_pane::set_child ( Widget child ) // changes child content
{
  // assign the widget
  if ( child )
    {
      UserWidget = child;
      //depend of pane_math() to affix attachments into the paneform
    }
}

void evm_pane::set_pane0 (int value ) // is this pane the 1st visible?
{
  isPane0 = value;
  if (value) // hide paner, move child left offset
    {
      if ( XtIsManaged(PaneSash) )
	XtUnmanageChild (PaneSash);
    }
  else // show paner, move child over
    {
      if ( !XtIsManaged(PaneSash) && (suppress_sashes == 0) )
	XtManageChild (PaneSash);
    }
}

Widget evm_pane::get_child()  // returns child content
{
  return UserWidget;
}

Widget evm_pane::get_sash() // returns sash widget
{
  return PaneSash;
}

void evm_pane::set_percentage(int value)
{
  childPercentage = value;
}

int evm_pane::get_percentage()
{
  return childPercentage;
}

int evm_pane::get_sensitive() // returns sensitivity of the child content widget
{
  if (UserWidget)
    return XtIsSensitive (UserWidget);
  else return False;
}

int evm_pane::get_managed() // returns the child form managed state
{
  if (UserWidget)
    return XtIsManaged (UserWidget);
  else return False;
}

void evm_pane::DebugDump()
{
  // 32_to_64_porting
  fprintf ( stderr, "0x%tX, %s, %s, %s, pc=%d, is0=%s, vis=%s, sen=%s, sashes=%s\n",
	    (uintptr_t)this,
	    Parent? XtName(Parent) : "NULL", // pane manager form widget
	    UserWidget ?  XtName(UserWidget) : "NULL", // form the child lives in, not the actual child
	    PaneSash ?  XtName(PaneSash) : "NULL", // "sash" widget
	    childPercentage, // preferred size/percentage of child (1-99)
	    isPane0? "T":"F",   // pane 0 hides the paner
	    get_managed()?"T":"F",
	    get_sensitive()?"T":"F",
	    suppress_sashes == 0 ?"F":"T");
}

//============================================================================================
//
//============================================================================================

evm_pane_manager::evm_pane_manager( Widget parent, int orient, int sash_supress )
  :  Parent (parent),
     PaneForm(NULL),
     Orientation(orient),
     BrowserOffset(-1),
     limit_lo_pixel(-1), // for interaction, the low limit cap
     limit_hi_pixel(-1), // for interaction, the high limit cap
     pane_adjust(-1),    // value to gate interaction, -1 = not, 1-n = which pane
     last_pixel(-1),     // last pixel value while interacting, for xor drawing
     suppress_sashes(sash_supress), // supress sash display (and resize ability)
     panes()
{
  // we had better be stuffing this into a form...
  PaneForm = XtVaCreateManagedWidget("paneForm", xmFormWidgetClass, Parent,
				     // XmNtopAttachment, XmATTACH_FORM,
				     // XmNrightAttachment, XmATTACH_FORM,
				     // XmNleftAttachment, XmATTACH_FORM,
				     // XmNbottomAttachment, XmATTACH_FORM,
				     XmNborderWidth, 0,
				     NULL);
}

evm_pane_manager::~evm_pane_manager()
{
  // remove children
  panes.remove_all_pointers(); // was panes.clear();

  if ( PaneForm ) // and remove manager
    {
      XtUnrealizeWidget ( PaneForm );
      XtDestroyWidget ( PaneForm );
      PaneForm = NULL;
    }
}

int evm_pane_manager::num_panes()
{
  //if (panes.empty()) return 0;
//return panes.size();
    return panes.total_pointer_address();
}

int evm_pane_manager::get_orientation()
{
  return Orientation;
}

void evm_pane_manager::DebugDump()
{
  // 32_to_64_porting
  fprintf ( stderr, "\nevm_pane_manager 0x%tX, o=%s, bo=%d, sashes=%s\n",
	    (uintptr_t)this,
	    Orientation==EVM_PANE_VERTICAL?"V":"H",
	    BrowserOffset,
	    suppress_sashes == 0 ?"T":"F" );

  int end = num_panes();
  for(int ii = 0; ii < end; ii++)
  {
      evm_pane * panex = get_pane(ii);
      fprintf ( stderr, "evm_pane[%d] = ", ii );
      if (panex) panex->DebugDump();
  }
}


void evm_pane_manager::pane_math() // a size request has come in, fix it.
{ // we will use the form's native position attachment feature to do sizing.
  int count = 0, nn=0, *lookup = NULL;
  evm_pane *panex = NULL, *pane0 = NULL;
  int pcent = 0, ncent = 0;
  Dimension width=0, height=0;

  // in place of vector
  int pane_size = panes.total_pointer_address();
  lookup = new int [ pane_size+1 ];

  XtVaGetValues ( PaneForm, XmNwidth, &width, XmNheight, &height, NULL ); // get width of main form
  // Heeeeeey width is not coming back right sometimes... why - its not set in
  // its parent yet - genius. Any way to fix that?

  for ( nn=0; nn< pane_size; nn++) lookup[nn] = -1; // clear array

  // assess who is managed or not
  // stl hint ... dont index past .size() or meet your new friend, mr.core
  for ( nn=0; nn< pane_size; nn++)
    if ( get_pane_child (nn) > reinterpret_cast<void*>(0) )  // return pane content form
      if ( get_pane_visible(nn) ) // can we see it?
	lookup[count++] = nn; // log this pane

  if (lookup[0] > -1 ) // we have a pane 0
    {
      pane0 = get_pane(lookup[0]);
      if( pane0)
	{
	  pane0->set_pane0(True); // hid its slider if its pane zero
	  //check if 1st pane is a browser, and give it a fixed priority pixel size.
	  if ( get_browser_offset() > 0 ) // browser exception
	    {
	      if ( Orientation == EVM_PANE_VERTICAL )
		{
		  XtVaSetValues ( pane0->get_child(),
				  XmNtopAttachment, XmATTACH_FORM,  // attach top to form
				  XmNbottomAttachment, XmATTACH_FORM,  // attach bottom to form
				  XmNleftAttachment, XmATTACH_FORM,  // attach left to form
				  XmNrightAttachment, XmATTACH_NONE, // attach right to none
				  XmNwidth, get_browser_offset(), // and fix its size
				  NULL );
		}
	      else if ( Orientation == EVM_PANE_HORIZONTAL )
		{
		  XtVaSetValues ( pane0->get_child(),
				  XmNtopAttachment, XmATTACH_FORM,  // attach top to form
				  XmNbottomAttachment, XmATTACH_NONE,  // attach bottom to form
				  XmNleftAttachment, XmATTACH_FORM,  // attach left to form
				  XmNrightAttachment, XmATTACH_FORM, // attach right to none
				  XmNheight, get_browser_offset(), // and fix its size
				  NULL );
		}
	      // calculate this, its needed for the rest of the pane calcs.
	   pcent = (int)((float)get_browser_offset() / get_percent_pixel() );
	      // pane0->set_percentage(pcent); // and assign it back.
	    }
	  else // pane0 lives by percentage
	    {
	      pcent = pane0->get_percentage();
	      if ( pcent < 1 || pcent > 100 ) pcent = 20; // trap unreasonable values

	      if ( Orientation == EVM_PANE_VERTICAL )
		XtVaSetValues ( pane0->get_child(),
				XmNtopAttachment, XmATTACH_FORM,  // attach top to form
				XmNbottomAttachment, XmATTACH_FORM,  // attach bottom to form
				XmNleftAttachment, XmATTACH_FORM,  // attach left to form
				XmNrightAttachment, XmATTACH_POSITION, // attach right to position
				XmNrightPosition, pcent, // and fix its position
				NULL );
	      else if ( Orientation == EVM_PANE_HORIZONTAL )
		XtVaSetValues ( pane0->get_child(),
				XmNtopAttachment, XmATTACH_FORM,  // attach top to form
				XmNleftAttachment, XmATTACH_FORM,  // attach left to form
				XmNrightAttachment, XmATTACH_FORM, // attach right to position
				XmNbottomAttachment, XmATTACH_POSITION,  // attach bottom to form
				XmNbottomPosition, pcent, // and fix its position
				NULL );
	    }
	}
    }

  // assess children percentage requirements
  for ( nn=1; nn<count; nn++)
    {
      panex = get_pane(lookup[nn]);
      if( panex)
	{
	  panex->set_pane0(False); // show sash
	  pane0 = get_pane(lookup[nn-1]); // previous pane

	  //blend requirements into reality
	  ncent = pcent + panex->get_percentage();
	  if ( ncent > 100 )
	    ncent = 100;
	  if ( nn == count-1 && ncent < 100 ) // make something up...
	    ncent = 100;

	  // fprintf ( stderr, "walk pane[%d] ncent = %d pcent = %d\n", lookup[nn], ncent, pcent );

	      if ( Orientation == EVM_PANE_VERTICAL )
		{
		  XtVaSetValues ( panex->get_sash(),
				  XmNtopAttachment, XmATTACH_FORM,  // attach top to form
				  XmNbottomAttachment, XmATTACH_FORM,  // attach bottom to form
				  XmNleftAttachment, XmATTACH_WIDGET,  // attach left to form
				  XmNleftWidget, pane0->get_child(),  // attach to previous child
				  XmNleftOffset, 1,
				  XmNrightAttachment, XmATTACH_NONE, // attach right to position
				  NULL );
		  XtVaSetValues ( panex->get_child(),
				  XmNtopAttachment, XmATTACH_FORM,  // attach top to form
				  XmNbottomAttachment, XmATTACH_FORM,  // attach bottom to form
				  XmNleftAttachment, XmATTACH_WIDGET,  // attach left to form
				  XmNleftWidget, pane0->get_child(),  // attach to previous child
 				  XmNleftOffset, suppress_sashes==0? EVM_PANE_SIZE+1:0,
				  XmNrightAttachment, (ncent== 100) ? XmATTACH_FORM
				            : XmATTACH_POSITION, // attach right to position
				  XmNrightPosition, ncent,
				  NULL );
		}
	      else if ( Orientation == EVM_PANE_HORIZONTAL )
		{
		  XtVaSetValues ( panex->get_sash(),
				  XmNrightAttachment, XmATTACH_FORM, // attach right to position
				  XmNleftAttachment, XmATTACH_FORM,  // attach left to form
				  XmNbottomAttachment, XmATTACH_NONE,  // attach bottom to form
				  XmNtopAttachment, XmATTACH_WIDGET,  // attach top to form
				  XmNtopWidget, pane0->get_child(),  // attach to previous child
				  XmNtopOffset, 1,
				  NULL );
		  XtVaSetValues ( panex->get_child(),
				  XmNleftAttachment, XmATTACH_FORM,  // attach top to form
				  XmNrightAttachment, XmATTACH_FORM,  // attach top to form
				  XmNtopAttachment, XmATTACH_WIDGET,  // attach left to form
				  XmNtopWidget, pane0->get_child(),  // attach to previous child
				  XmNtopOffset, suppress_sashes==0?EVM_PANE_SIZE+1:0,
				  XmNbottomAttachment, (ncent== 100) ? XmATTACH_FORM
				              : XmATTACH_POSITION, // attach right to position
				  XmNbottomPosition, ncent,
				  NULL );
		}
	  pcent += panex->get_percentage();
	}
    }
  delete [] lookup;
}

void evm_pane_manager::set_pane_child (int nn, Widget widget, int percent ) // insert content into pane form
{
    evm_pane *child = get_pane(nn);  // return pane data structure
  if ( child )  // replace existing child
    {
      // trash current contents ?
      child->set_child( widget ); //set in new widget
      if (percent > EVM_PANE_AUTO) // we wont autosize on a replacement
	child->set_percentage ( percent);

#if 0 // vector replacement

      //don't know why this is here. if the child is already in the'
      //array, then why put it back. for PointerKeeper I have more work
      //to do - ASK VAL

      (panes)[nn] = child; // blast away!
#endif
    }
  else // new child
    {
      /// check to see if there is room to add another pane
      int maxv = 0;

      int end = num_panes();
      for(int ii = 0; ii < end; ii++)
      {
          evm_pane * panex = get_pane(ii);
          if (panex) maxv += panex->get_percentage();
      }

      if ( maxv + percent > 100 ) // we have to do something! eek
	{
	  // take the last pane, and chop its declared percentage in half,
	  // and give the new guy as much as there is left...

      if(end >= 0)
      {
          evm_pane * panex = get_pane(end);
          if(panex)
          {
              maxv = panex->get_percentage();
              maxv = maxv/2;
              panex->set_percentage( maxv );
          }
      }

	}
      else maxv = percent;

      evm_pane *p1 = new evm_pane ( widget, Orientation, maxv, suppress_sashes ); // percent
      if ( p1 ) // install pushbutton callbacks and event handler
	{
	  Widget sash = p1->get_sash();
	  XtAddCallback ( sash, XmNarmCallback, (XtCallbackProc)evm_pane_arm, (XtPointer)this);
       panes.insert_pointer_address(nn, p1);
	}
    }
  pane_math(); // update the display
}

void evm_pane_manager::set_pane_percentage (int nn, int value )
{
  evm_pane *child = get_pane(nn);  // return pane data structure
  if ( child )
    {
      child->set_percentage (value);
      pane_math(); // fix the display
    }
}


void evm_pane_manager::set_browser_offset (int value)  // sets preferred browser (pane 0) size
{
  BrowserOffset = value;
  pane_math(); // fix the display
}

// get attr access

Widget evm_pane_manager::get_pane_child (int nn)  // return pane content form
{
  evm_pane *child = get_pane(nn);  // return pane data structure
  if ( child )
    return child->get_child();
  return NULL;
}

int evm_pane_manager::get_pane_visible(int nn) // return managed state
{
  evm_pane *child = get_pane(nn);  // return pane data structure
  if ( child )
    return child->get_managed();
  return 0;
}

int evm_pane_manager::get_pane_percentage(int nn) // return pane size in percentage
{
  evm_pane *child = get_pane(nn);  // return pane data structure
  if ( child )
    return child->get_percentage();
  return 0;
}

int evm_pane_manager::get_browser_offset() // gets preferred browser (pane 0) size
{
  return BrowserOffset;
}

// raw access
evm_pane *evm_pane_manager::get_pane(int nn)  // return pane data structure
{
  return panes.get_pointer_address(nn);
}

/// returns pane number from sash widget
int evm_pane_manager::get_num_sash ( Widget widget )
{
  int count = 0;
  int end = num_panes();
  for(int ii = 0; ii < end; ii++)
  {
      evm_pane * px= get_pane(ii);
      if(px)
      {
          if (px->get_managed()) // only check managed panes
          {
              if ( px->get_sash() == widget )  // and check the sash widget
                  return count;
          }
      }

      count++;
    }
  return -1;  // didnt find a sash.
}

/// return the absolute percentage for the starting position for pane
int evm_pane_manager::get_abs_percentage ( int vispane )
{
  int count = 0;
  int acs_perc = 0;

  int end = num_panes();
  for(int ii = 0; ii < end; ii++)
  {
      evm_pane * px= get_pane(ii);
      if(px)
      {
          if (px->get_managed()) // only check managed panes
          {
              if ( count == vispane ) return acs_perc;
              acs_perc += px->get_percentage();
              count++;
          }
      }
  }
  return 100;  // didnt find squat.

}

/// set the right/bottom pane number that is being adjusted, -1 = off
void evm_pane_manager::set_adjust_pane( int value )
{
  pane_adjust = value;  // value to gate interaction, -1 = not, 1-n = which pane
  if (pane_adjust > -1 )
    {
      // fix limits?
      int tl_start_pos = get_abs_percentage ( value-1 );
      int br_end_pos = get_abs_percentage ( value+1 );
      set_lo_limit((int)((float)tl_start_pos * get_percent_pixel()));
      set_hi_limit((int)((float)br_end_pos * get_percent_pixel()));
      set_last_pixel (-1);
    }
  else
    {
      set_lo_limit(0);
      set_hi_limit(100);
      set_last_pixel (-1);
    }
}

/// clears the pane adjust value
void evm_pane_manager::reset_adjust_pane()
{
  pane_adjust = -1;
}

/// return which right/bottom pane number that is being adjusted
int evm_pane_manager::get_pane_adjust()
{
  return pane_adjust;
}

/// returns the pixel value for a percentage
float evm_pane_manager::get_percent_pixel()
{
  Dimension width=0, height=0;
  XtVaGetValues ( PaneForm, XmNwidth, &width, XmNheight, &height, NULL ); // get width of main form
  if ( get_orientation() == EVM_PANE_VERTICAL )
    return ((float) width / 100.0);
  else // if ( epm->get_orientation() == EVM_PANE_HORIZONTAL )
    return  ((float)height / 100.0);
}

/// used while adjusting pane
void evm_pane_manager::set_last_pixel( int value )
{
  last_pixel = value;
}

int evm_pane_manager::get_last_pixel()
{
  return last_pixel;
}

/// used to limit adjustment range in pixels
void evm_pane_manager::set_lo_limit (int value)
{
   limit_lo_pixel = value; // for interaction, the low limit cap
}

void evm_pane_manager::set_hi_limit(int value)
{
  limit_hi_pixel = value; // for interaction, the high limit cap
}

int evm_pane_manager::get_lo_limit()
{
  return limit_lo_pixel;
}

int evm_pane_manager::get_hi_limit()
{
  return limit_hi_pixel;
}

/// there are some differences in the behavior of this code between linux and solaris.
/// if you make changes, be sure to test on both OSs.
void evm_pane_manager::evm_pane_arm (Widget widget, XtPointer client, XtPointer )
{
  evm_pane_manager *epm = (evm_pane_manager*)client;

  // find out which right/bottom pane called this callback
  int caller = epm->get_num_sash(widget);
  epm->set_adjust_pane(caller);

  Display *dp = XtDisplay(widget);
  Widget paren = XtParent(widget);
  Window rW=0, cW = 0;
  int xx=0, yy=0, rx=0, ry=0, rval=0, inval=0, mover = 0;
  unsigned int mask=Button1Mask; // 117743 2007-12-05

  XQueryPointer(dp, XtWindow(paren),
		&rW,&cW,&rx,&ry,&xx,&yy,&mask); //get initial setting to calc base offset

  while ( mask & Button1Mask ) // 117743 2007-12-05 while the button is down,
    {
      XQueryPointer(dp, XtWindow(paren),
		    &rW, // root_return
		    &cW, // child_return
		    &rx, // root_x_return
		    &ry, // root_y_return
		    &xx,  // win_x_return
		    &yy,  // win_y_return
		    &mask); // mask_return

      if ( epm->get_orientation() == EVM_PANE_VERTICAL )
	mover = xx;
      else if ( epm->get_orientation() == EVM_PANE_HORIZONTAL )
	mover = yy;

      epm->XorLine (widget, epm->check_mouse_value(mover) );
    }

  epm->XorLine (widget, epm->check_mouse_value(mover));

  epm->fix_pane_sizing ( epm->check_mouse_value(mover) );

  XmUpdateDisplay(paren);
}

/// used by interaction to adjust the pane percentages
void evm_pane_manager::fix_pane_sizing ( int new_pixel_value )
{
  int rightbot = get_pane_adjust(); // which right or bottom pane we are fixing

  // magic goes here
  // get [1] left/top pane start position (and pixel?)
  int tl_start_pos = get_abs_percentage ( rightbot-1 );
  // get [2] left/top pane end position (and pixel?)
  int tl_end_pos = get_abs_percentage ( rightbot );
  // get [3] right/bottom pane end position
  int br_end_pos = get_abs_percentage ( rightbot+1 );

  int range = br_end_pos - tl_start_pos; // how much space the two panes occupy

  // use new_pixel_value to calculate an absolute position
  int abs_position =(int)((float)new_pixel_value / get_percent_pixel() );

  int new_ltp = abs_position - tl_start_pos;

  int new_brp = range - new_ltp;


  evm_pane *child = get_pane( rightbot-1 );  // return pane data structure
  if ( child )
    {
      child->set_percentage ( new_ltp);
    }

  child = get_pane( rightbot );  // return pane data structure
  if ( child )
    child->set_percentage ( new_brp );

  /// and clean up
  reset_adjust_pane();

  // fix the world.
  if ( rightbot-1 == 0 && get_browser_offset() > 0  )
    { // set the browser offset, but also calculate the percentage.
      set_browser_offset (new_pixel_value);
    }
  else
    pane_math();
}


/// check where the interactive movement goes to,
/// it should take into account the range of the current
/// pane
int evm_pane_manager::check_mouse_value( int value )
{
  if ( value < get_lo_limit()+EVM_PANE_SIZE+(EVM_PANE_SIZE/2) )
    return get_lo_limit()+EVM_PANE_SIZE+(EVM_PANE_SIZE/2);
  if ( value > get_hi_limit()-(EVM_PANE_SIZE/2) ) return get_hi_limit()-(EVM_PANE_SIZE/2);
  return value;
}

/// draw xor on evm_pane_manager, with limiting to pane form
void evm_pane_manager::XorLine ( Widget widget, int nn )
{
  if ( nn == -1 ) return; /// the drawing mode is off
    if (nn == get_last_pixel() ) return; /// no movement, ignore it

  GC gcx = 0;
  XGCValues gcv;
  Dimension width=0, height=0;
  Pixel fg = 0, bg = 0;
  Display *dpy = XtDisplay(widget );
  Window win = XtWindow(XtParent(widget));
  unsigned int valuemask = GCForeground | GCSubwindowMode | GCFunction | GCLineWidth;

  XtVaGetValues (XtParent(widget),  // fish some values out of the parent
		 XmNwidth, &width, XmNheight, &height,    // extents
		 XmNforeground, &fg,  XmNbackground, &bg, // colors
		 NULL );

  gcv.function = GXxor;                 // configuration for the GC
  gcv.foreground = bg^fg;
  gcv.line_width = 0; //EVM_PANE_SIZE;
  gcv.subwindow_mode = IncludeInferiors;
  gcx = XCreateGC(dpy, win, valuemask, &gcv );

  if ( get_last_pixel() > -1) // xor erase old line
    {
      if ( Orientation == EVM_PANE_VERTICAL )
	XDrawLine(dpy, win, gcx, get_last_pixel(), 0, get_last_pixel(), height);
      else if ( Orientation == EVM_PANE_HORIZONTAL )
	XDrawLine(dpy, win, gcx, 0, get_last_pixel(), width, get_last_pixel() );
    }
  if ( nn > -1)  // xor draw new line
    {
      if ( Orientation == EVM_PANE_VERTICAL )
	XDrawLine(dpy, win, gcx, nn,  0,  nn, height);
      else if ( Orientation == EVM_PANE_HORIZONTAL )
	XDrawLine(dpy, win, gcx, 0, nn, width, nn );
    }
  set_last_pixel(nn); // prepare for next time thru

  XFreeGC( dpy, gcx);  // clean up GC
}

