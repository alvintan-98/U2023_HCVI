//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: evm_fast_help.cxx
// Created: Mar 02, 2005
// Description:
//

#ifndef EVM_FAST_HELP_HXX
#include <evm_fast_help.hxx>
#endif

#include <Xm/Xm.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <X11/Intrinsic.h>
#include <X11/IntrinsicP.h>
#include <X11/StringDefs.h>
#include <Xm/MenuShell.h>

fast_help_item::fast_help_item ( Widget widget, const char *str, int wh, int dur )
  : help_widget(widget),
    help_string(NULL),
    where(wh),
    duration(dur)
{
  set_string(str);
}

fast_help_item::~fast_help_item()
{
  help_widget = NULL;
  if (help_string)
    delete [] help_string;
  help_string = NULL;
}

void fast_help_item::set_string ( const char* str )
{
  if (help_string)
    {
      delete [] help_string;
      help_string = NULL;
    }
  if ( str )
    {
      int len = strlen(str);
      if ( len > 0 )
	{
	  help_string = new char[len+1];
	  strcpy ( help_string, str );
	}
    }
}

Widget fast_help_item::get_widget() { return help_widget; }
const char *fast_help_item::get_string() { return help_string; }
int fast_help_item::get_duration() { return duration; }


fast_help_item *fast_help::alloc_node ( Widget widget, const char *str, int wh, int dur ) // pointer base allocator
{
  return new fast_help_item( widget, str, wh, dur);
}

void fast_help::dealloc_node ( int at_index ) // pointer base deallocator
{
  fast_help_item *fhi = (fast_help_item *) get_index ( at_index );
  if (fhi)
    delete  fhi;
  fhi = NULL;
  clear_index ( at_index );
}

Boolean fast_help::IsPopupChild(Widget w)
{
  Boolean is_popup_child = False;
  if (w)
  {
    if (XmIsMenuShell(w))
    {
	is_popup_child = True;
    }
    else
    {
        is_popup_child = IsPopupChild(XtParent(w));
    }
  }
  return is_popup_child;
}

fast_help::fast_help(Widget w, int delay) : pointer_base (), enter_notify_callback(NULL), enabled(True),
popUpShell(NULL), tipLabel(NULL), currentWid(NULL), pop_delay(delay)
{
    if (w)
    {
        Cardinal ac = 0;
        Arg      args[20];

        // create a transient window contain a label
        ac = 0;
        XtSetArg(args[ac], XmNmwmDecorations, 0); ac++;
        XtSetArg(args[ac], XmNsaveUnder, True); ac++;
        XtSetArg(args[ac], XmNinput, False); ac++;
        XtSetArg(args[ac], XmNallowShellResize, True); ac++;

        popUpShell = XtCreatePopupShell("popupShell",
                                        transientShellWidgetClass,
                                        w,
                                        args, ac);

        ac = 0;
        XtSetArg(args[ac], XmNtraversalOn, False); ac++;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
        Widget popUpForm = XtCreateManagedWidget( "popUpForm",
                                                  xmFormWidgetClass,
                                                  popUpShell,
                                                  args, ac);

        XColor colorDef, exact;
        XAllocNamedColor( XtDisplay(w),
                  DefaultColormapOfScreen(XtScreen(w)),
                  "Light Yellow",&colorDef, &exact);

        ac = 0;
        XtSetArg(args[ac], XmNbackground, colorDef.pixel); ac++;
        XtSetArg(args[ac], XmNresizeWidth, True); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;

        tipLabel = XtCreateManagedWidget( "tipLabel",
                                          xmLabelWidgetClass,
                                          popUpForm,
                                          args, ac);
    }
}

void fast_help::set_popup(const char *message)
{
    if (tipLabel && message && *message)
    {
        static XmFontList font_list = NULL;

    	XmString tip = XmStringCreateLtoR((char*)message, XmSTRING_DEFAULT_CHARSET);

        if (font_list == NULL)
        {
            XtVaGetValues(tipLabel, XmNfontList, &font_list, NULL);
        }

        Dimension str_height = 0, str_width = 0;
	XmStringExtent(font_list, tip, &str_width, &str_height);

    	XtVaSetValues(tipLabel, XmNlabelString, tip,
		      XmNalignment, XmALIGNMENT_BEGINNING,
		      XmNwidth, str_width+6,
		      XmNheight, str_height+4,
		      NULL);

        XmStringFree(tip);

        Widget widget = get_current_widget();
        if (widget)
        {

            // 06-01-2005 MEM
            // Get the pointer position (x, y)
            Window root, child;
            int root_x, root_y, widX, widY;
            unsigned int mask;
	    Position wid_width = 0, wid_height = 0, global_x = 0, global_y = 0;

	    XtVaGetValues( widget, XmNwidth, &wid_width,
                           XmNheight, &wid_height, NULL );
	    // offset from the widget itself... doesn't work well for large widgets.
	    // so determine if we're at a large widget.... sort of arbitrary
	    if (wid_width < 400 && wid_height < 100)
	    {
		XtTranslateCoords( widget, wid_width/2, wid_height+2,
                                   &global_x, &global_y );
		XtVaSetValues( popUpShell, XmNx, global_x, XmNy, global_y, NULL );
	    }
	    else
	    {
		XQueryPointer(XtDisplay(widget), XtWindow(widget), &root, &child,
			      &root_x, &root_y, &widX, &widY, &mask);
		XtVaSetValues( popUpShell, XmNx, root_x+8, XmNy, root_y+5, NULL );
	    }
        }
    }
}

fast_help::~fast_help()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

void fast_help::add_help ( Widget widget, const char *str, int wh, int dur )
{
  if ( widget && str )
    {
       if (enter_notify_callback)
	{
	  // check to see if we already have instrumented this widget
	  if ( lookup_widget(widget) == -1 )
	    {
	      if ((wh & FH_POPUP) && IsPopupChild(widget)) wh = FH_STATUS;
	      insert_index ( get_non_null(), (void*)alloc_node (widget, str, wh,dur) ); //save the string
	      XtAddEventHandler ( widget, EnterWindowMask|LeaveWindowMask|FocusChangeMask, False, // 12-6-04 VG
                      (XtEventHandler) enter_notify_callback, (XtPointer)this ); // add the mechanism
	    }
	  else // Widget is already instrumented, but now we won't punish the unsuspecting
	    {  // engineer and actually change the string. 109143 9/11/06 VG
	      change_help ( widget, str );
 	    }
	}
      else
	fprintf ( stderr, "Can not install fast help, no display callback is assigned.\n" );
    }
}

void fast_help::change_help ( Widget widget, const char *str ) // 109143 9/11/06 VG
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi)
	if ( fhi->get_widget() == widget )
	  {
	    fhi->set_string (str);
	  }
    }
}

int fast_help::lookup_widget ( Widget widget )
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi)
	if ( fhi->get_widget() == widget )
	  return ii;
    }
  return -1;
}

const char *fast_help::get_help_string( Widget widget )
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi)
	if ( fhi->get_widget() == widget )
	  return fhi->get_string();
    }
  return NULL;
}


int fast_help::get_help_where( Widget widget )
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi)
	if ( fhi->get_widget() == widget )
	  return fhi->get_where();
    }
  return FH_NONE;
}

int fast_help::get_help_duration( Widget widget )
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi)
	if ( fhi->get_widget() == widget )
	  return fhi->get_duration();
    }
  return 1000;
}

void fast_help::set_output_callback ( XtCallbackProc callback )
{
  enter_notify_callback = callback;
}

int fast_help::get_enabled()
{
  return enabled;
}

void fast_help::set_enabled( int value )
{
  enabled = value;
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
