//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: evm_tab_manager.cxx
// Created: Apr 24, 2006
// Description:
//

#include <X11/cursorfont.h>
#ifndef EVM_TAB_MANAGER_HXX
#include <evm_tab_manager.hxx>
#endif

#define THEIGHT 23  // height of the default tab drawn button
#define FUDGE 20    // fudge factor to add to the width of text
#define BOTTOMOFF 2 // bottom offset in bottom orientation
#define TOPOFF 1    // top offset in top orientation

// for the background color, if it is 0, then the tab will be drawn in the parents 
// backgroupd color. If the color is > 0 the defined color will be used.

evm_tab::evm_tab ( const char* istr, Widget iwid, int isize, EW_Editor *ed, Pixel bgc ) 
  : tabString(NULL),
    childWidget(iwid),
    width(isize),
    xpos(0),
    sensitive(True),
toolTip(NULL),
    icon_handle(-1),
editor(ed),
    m_bgcolor(bgc)
{
  set_str (istr);
}

evm_tab::~evm_tab()
{
    if(tabString)
    {
      delete [] tabString;
      tabString = NULL;
    }
    if(toolTip)
    {
      delete [] toolTip;
      toolTip = NULL;
    }
    if( childWidget )
    childWidget = NULL;

    if( editor)
    {
        //HELP delete it here???
        editor = NULL;
    }
}

void evm_tab::set_editor ( EW_Editor *ed )
{
    editor = ed;
}
EW_Editor *evm_tab::get_editor()
{
    return(editor);
}

Pixel evm_tab::get_bg()   // // 152038 add ability to color tabs 
{
  return m_bgcolor;
}

void evm_tab::set_bg ( Pixel px ) // 152038 add ability to color tabs 
{
  m_bgcolor = px;
}

void evm_tab::set_str ( const char* str )
{
    if(tabString)
    {
      delete [] tabString;
      tabString = NULL;
    }
    if( str )
    {
      tabString = new char [ strlen(str) + 1 ];
      strcpy ( tabString, str );
    }
}

void evm_tab::set_tooltip ( const char* str )
{
    if(toolTip)
    {
      delete [] toolTip;
      toolTip = NULL;
    }
    if( str )
    {
      toolTip = new char [ strlen(str) + 1 ];
      strcpy ( toolTip, str );
    }
}


evm_tab_manager::evm_tab_manager ( Widget parent, int orientation, int slope )
  :
  pointer_base (),
  parent_widget(parent),
  tabManager(NULL),
  leftForm(NULL),
  rightForm(NULL),
  tabArea(NULL),
TitlebarWidget(NULL),
ResizerWidget(NULL),
_appCallData(NULL),
icon_cache(NULL),
  selected(-1),
  posted(-1),
edge_slope(slope),
tab_orientation(orientation),  
closer_service(0),
  move_service(0),
  copy_service(0),
  upper_height(THEIGHT), // tab area height
  m_scroll_tab(0),  // what tab are we scrolled to 152653
  m_scroll_pos(0)   // number of pixels to scroll 152653
{
  page_notify_callback = NULL;
  doubleclick_callback = NULL;
  delete_notification_callback = NULL;
  tooltip_change_callback = NULL;
  post_popup_callback = NULL;
  resize_callback = NULL;

  icon_cache = new pm_cache ( parent_widget );

  // we had better be stuffing this into a form...
  tabManager = XtVaCreateManagedWidget("tabManager", xmFormWidgetClass, parent_widget,
				       XmNtopAttachment, XmATTACH_FORM,
				       XmNrightAttachment, XmATTACH_FORM,
				       XmNleftAttachment, XmATTACH_FORM,
				       XmNbottomAttachment, XmATTACH_FORM,
				       XmNborderWidth, 0, 
				       NULL);

    upper_height = THEIGHT; // +20;  // tab + titlebar height
    XmString messt = XmStringCreateSimple ( (char*)"Tabby Titlebar" );  // swat the visible string
    TitlebarWidget = XtVaCreateManagedWidget("EditorTitle", xmDrawnButtonWidgetClass,
                                             tabManager,
                                             XmNlabelString, messt,
                                             XmNborderWidth, 0,
                                             XmNhighlightThickness, 0,
                                             XmNrightAttachment, XmATTACH_FORM,
                                             XmNleftAttachment, XmATTACH_FORM, 
                                             XmNtopAttachment, XmATTACH_FORM, 
                                             XmNbottomAttachment, XmATTACH_NONE,
                                             XmNheight, 20,
                                             NULL );
    XmStringFree ( messt );
    XtUnmanageChild(TitlebarWidget); // may turn it on later
  // tab_orientation, true = bottom, false = top
  leftForm = XtVaCreateManagedWidget("leftForm", xmFormWidgetClass, tabManager,
				     XmNtopAttachment, 
				     tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
				     XmNrightAttachment, XmATTACH_NONE,
				     XmNleftAttachment, XmATTACH_FORM,
				     XmNbottomAttachment, 
				     tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_NONE,
                                       //  XmNtopOffset,
                                       //  tab_orientation==EVM_TAB_BOTTOM?0:20, // for titlebar
                                       //  XmNbottomOffset, 
                                       //  tab_orientation== EVM_TAB_BOTTOM?5:0, // for resizer
				     NULL );
  rightForm = XtVaCreateManagedWidget("rightForm", xmFormWidgetClass, tabManager,
				      XmNtopAttachment,
				      tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
				      XmNrightAttachment, XmATTACH_FORM,
				      XmNleftAttachment, XmATTACH_NONE,
				      XmNbottomAttachment,
				      tab_orientation == EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_FORM,
                                        //   XmNtopOffset,
                                        //   tab_orientation==EVM_TAB_BOTTOM?0:20, // for titlebar
                                        //   XmNbottomOffset, 
                                        //  tab_orientation== EVM_TAB_BOTTOM?5:0, // for resizer
				      NULL );
  // must be a drawnbutton instead of a drawing area, as to get access to the fonts in the widget
  tabArea = XtVaCreateManagedWidget("tabArea", xmDrawnButtonWidgetClass, tabManager,
				    XmNtopAttachment, 
				    tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_WIDGET,
				    XmNrightWidget, rightForm,
				    XmNleftAttachment, XmATTACH_WIDGET,
				    XmNleftWidget, leftForm,
				    XmNbottomAttachment,
				    tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_NONE,
                                      //  XmNbottomOffset, 
                                      //  tab_orientation== EVM_TAB_BOTTOM?5:0, // for resizer
				    XmNheight, THEIGHT-1,
				    XmNborderWidth, 0, // drawn button only
				    XmNhighlightThickness, 0, // drawn button only
                                      //  XmNtopOffset, 
                                      //  tab_orientation==EVM_TAB_TOP?20:0, // for titlebar
                                      NULL );

    XmString messr = XmStringCreateSimple ( (char*)"" );  // swat the visible string


    ResizerWidget = XtVaCreateManagedWidget("EditorReziser", xmPushButtonWidgetClass,
                                            tabManager,
                                            XmNborderWidth, 0,
                                            XmNhighlightThickness, 0,
                                            XmNlabelString, messr,
                                            XmNrightAttachment, XmATTACH_FORM,
                                            XmNleftAttachment, XmATTACH_FORM, 
                                            XmNtopAttachment, XmATTACH_NONE, 
                                            XmNbottomAttachment, XmATTACH_FORM,
                                            XmNheight, 5,
                                            NULL ); 
    XmStringFree ( messr );

  XtAddEventHandler ( tabArea, ButtonPressMask | PointerMotionMask | Button1MotionMask| Button2MotionMask
		      | ButtonReleaseMask| LeaveWindowMask
		      | KeyPressMask  | ExposureMask
		      | StructureNotifyMask | OwnerGrabButtonMask,
		      False, (XtEventHandler) evm_tab_manager_events, this ); 

/* see SPR 129818 - just commenting this out so we get the tabs back. I found no evidence that 
    anything is using the resizer. If this code is left in, the we don't get the tabs. I'm not going the
    extra mile on this since nothing uses it and we will be moving away from motif, there is little 
    expected ROI. --- if you're in this code, then I was wrong.
    
    // make sure we don't get a bad window for the XDefineCursor call. everything above us
    // must have called XtRealizeWidget or we'll hurl.
    XtRealizeWidget(tabArea);

    Cursor PaneCursor = XCreateFontCursor( XtDisplay(ResizerWidget), XC_sb_v_double_arrow ); 
    XDefineCursor( XtDisplay(ResizerWidget),XtWindow(ResizerWidget), PaneCursor );
 */
    XtUnmanageChild(ResizerWidget);
    
}

evm_tab_manager::~evm_tab_manager()
{
  page_notify_callback = NULL;
  doubleclick_callback= NULL;
  delete_notification_callback= NULL;  // stop talking!
  tooltip_change_callback = NULL;
  post_popup_callback = NULL;
  resize_callback = NULL;

  _appCallData = NULL;
    for( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
    if(icon_cache)
    delete icon_cache;
  icon_cache = NULL;
}

evm_tab *evm_tab_manager::alloc_node (const char *iname, Widget ichild, int iwidth, EW_Editor *ed, Pixel bgc )
{
  return(new evm_tab(iname, ichild, iwidth,ed, bgc));
} 

void evm_tab_manager::dealloc_node ( int at_index ) 
{
    if( get_index ( at_index ) != NULL )
    {
        evm_tab* temp = ( evm_tab*)get_index ( at_index );

        EW_Editor * ed = temp->get_editor();
        if(ed)
        {
            delete ed;
            ed = NULL;
        }

        delete temp;
        temp = NULL;
        clear_index ( at_index );
    }
}
int evm_tab_manager::get_sensitive(int tab_index)
{
    evm_tab *tabx = get_tab(tab_index);
    if( tabx )
    {
        return tabx->get_sensitive();
    }
    return 0;
}


Boolean evm_tab_manager::get_tab_coords(int tab_index, int& left, int& top, int& right, int& bottom)
{
    Widget ta = get_tabs();
    evm_tab *tabx = get_tab(tab_index);
    if(ta && tabx && XtIsManaged(ta))
    {
        Dimension height = 0;
        XtVaGetValues(ta, XmNx, &left, XmNy, &top, XmNheight, &height, NULL);

        left += tabx->get_xpos();
        right = left + tabx->get_width();
        bottom = top + (int)height;
        return True;
    }
    return False;
}

Pixmap evm_tab_manager::get_pm_at(int slot)
{
    if(icon_cache) return icon_cache->get_pm_at(slot);
    return None;
}
void evm_tab_manager::set_icon ( int slot, const char **pixmap_data ) // load in the icon data 
{
    if(icon_cache)
    icon_cache->load_xpm_data( (char **)pixmap_data, slot );
}

Widget evm_tab_manager::get_manager()
{
    return(tabManager);
}
Widget evm_tab_manager::get_embed_left()
{
    return(leftForm);
}
Widget evm_tab_manager::get_embed_right()
{
    return(rightForm);
}
Widget evm_tab_manager::get_tabs()
{
    return(tabArea);
}
int evm_tab_manager::get_slope()
{
    return(edge_slope);
}
int evm_tab_manager::get_orientation()
{
    return(tab_orientation);
}

int evm_tab_manager::num_tabs() // returns the number of tabs
{
    if(get_last() == 0 && get_tab(0) == NULL)
    {
        return(0);
    }
    return(get_last()+1);
}

evm_tab* evm_tab_manager::get_tab(int num )
{
    return(evm_tab*)get_index ( num );
} 

const char *evm_tab_manager::get_tab_name ( unsigned nn ) // returns string in the tab
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_str());
    return(NULL);
}
EW_Editor *evm_tab_manager::get_tab_editor ( unsigned nn ) // returns editor in the tab
{
    evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_editor());
    return(NULL);
}

const char *evm_tab_manager::get_tab_tooltip ( unsigned nn ) // returns string in the tab
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_tooltip());
    return(NULL);
}

Widget evm_tab_manager::get_tab_widget ( unsigned nn ) // returns the controlled widget
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_widget());
    return(NULL);  
}

int evm_tab_manager::get_tab_width ( unsigned nn ) // returns the tab width
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_width());
    return(0);  
}

int evm_tab_manager::get_tab_xpos ( unsigned nn ) // returns the tab xposition
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_xpos());
    return(0);  
}

int evm_tab_manager::get_tab_height() // returns the tab height
{
    return(upper_height-2); //THEIGHT-2;  // all tabs are the same height
}

void evm_tab_manager::set_tab_width (unsigned nn, int value, int xpos )  // sets the pixel width of the tab
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
    tabx->set_xw ( xpos, value );
}
 
void evm_tab_manager::set_tab_name ( unsigned nn, const char *str ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
    {
      int do_render = 1;
      if ( tabx->get_str() && str ) // are they both non-null, otherwise we render
	if ( strcmp (tabx->get_str(), str) == 0 ) // dont render they are the same
	  do_render = 0;

      tabx->set_str(str);
      
      // 111929 do render after setting new tab string.
      if (do_render > 0)
	{ 
	  if ( tabx->get_widget() ) // 153158 if there are child widgets,
	    render(true);           // render and refresh all event queues
	  else render(false);       // otherwise, just update the tab widget
	}
    }
}

void evm_tab_manager::set_tab_sensitive ( unsigned nn, int state ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
    {
      int do_render = 1;
      if ( tabx->get_sensitive() == state ) // dont render they are the same
	  do_render = 0;

      tabx->set_sensitive(state);

      // 111929 do render after setting new tab sensitive.
      if (do_render > 0)
	{
	  if ( tabx->get_widget() ) // 153158 if there are child widgets,
	    render(true);           // render and refresh all event queues
	  else render(false);       // otherwise, just update the tab widget
	}
    }
}

int evm_tab_manager::get_tab_sensitive ( unsigned nn ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_sensitive());
    return(False);
}

void evm_tab_manager::set_tab_icon ( unsigned nn, int handle ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
    tabx->set_icon_handle(handle);
}

int evm_tab_manager::get_tab_icon ( unsigned nn ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
        return(tabx->get_icon_handle());
    return(-1);
}

Pixel evm_tab_manager::get_tab_color(unsigned nn) // 152038 add ability to color tabs
{
  evm_tab *tabx = get_tab(nn);
  if(tabx)
    return(tabx->get_bg());
  return(0);
}

void evm_tab_manager::set_tab_tooltip ( unsigned nn, const char *str ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
    tabx->set_tooltip(str);
}

void evm_tab_manager::set_tab_widget ( unsigned nn, Widget child, int clear, EW_Editor *ed, Pixel bgc ) 
{
  evm_tab *tabx = get_tab(nn);
    if(tabx)
    {
        if( clear )
	{
	  Widget goner = tabx->get_widget();
            if( goner )
	    {
	      tabx->set_widget(NULL);
	      XtUnmanageChild(goner);
	      XtDestroyWidget(goner);
	    }
	}

        tabx->set_widget(child, ed); // controlled widget
        if( child )
        {
            int titleoffset=0;
            int resizoffset=0;
            if(ed)
            {
                if(ed->HasTitle())
                {
                    titleoffset = 20;
                    upper_height = THEIGHT + titleoffset;
                    XtManageChild (TitlebarWidget);
                }
                else
                {
                    XtUnmanageChild(TitlebarWidget );
                    upper_height = THEIGHT;
                }

                if(ed->HasResize())
                {
                    resizoffset = 5;
                    XtManageChild(ResizerWidget);
                }
                else

                    XtUnmanageChild(ResizerWidget);
            }

            XtVaSetValues ( child,              
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNtopOffset, tab_orientation==EVM_TAB_BOTTOM?0:upper_height, //THEIGHT,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            XmNbottomOffset, tab_orientation==EVM_TAB_BOTTOM?upper_height+resizoffset:resizoffset, // THEIGHT:0,
			NULL );
           if(nn == selected)
           {
               // we need to draw this like a select_tab               	
               XtManageChild ( child );
           }
           else 
           {
               XtUnmanageChild( child );
           }
      }
    }
}

void evm_tab_manager::set_slope ( int value )
{
  edge_slope = value;
  render();
}

void evm_tab_manager::set_orientation ( int value )
{
  tab_orientation = value;
  // move internal widgets around
  int nn =0, num = num_tabs();
  evm_tab *tabx = NULL;
  
    for( nn =0; nn<num; nn++)
    {
      tabx = get_tab(nn);
        if(tabx && tabx->get_widget() )
	XtVaSetValues ( tabx->get_widget(), 				
			XmNtopAttachment, XmATTACH_FORM,
                            XmNtopOffset, tab_orientation==EVM_TAB_BOTTOM?0:upper_height,//THEIGHT,
			XmNrightAttachment, XmATTACH_FORM,
			XmNleftAttachment, XmATTACH_FORM,
			XmNbottomAttachment, XmATTACH_FORM,
                            XmNbottomOffset, tab_orientation==EVM_TAB_BOTTOM?upper_height:0, //THEIGHT:0,
			NULL );
    }
    if(leftForm)
    XtVaSetValues ( leftForm, 				
		    XmNtopAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_NONE,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNbottomAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_NONE,
		    NULL );
    if(rightForm )
    XtVaSetValues ( rightForm, 				
		    XmNtopAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNleftAttachment, XmATTACH_NONE,
		    XmNbottomAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_FORM,
		    NULL );
  
    if( tabArea )
    XtVaSetValues ( tabArea, 				
		    XmNtopAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_WIDGET,
		    XmNrightWidget, rightForm,
		    XmNleftAttachment, XmATTACH_WIDGET,
		    XmNleftWidget, leftForm,
		    XmNbottomAttachment,tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_FORM,
		    NULL );
}

int evm_tab_manager::get_post_tab() // tab last used to bringup m3 popup menu
{
    return(posted);
}

void evm_tab_manager::set_post_tab( int value ) // tab last used to bringup m3 popup menu
{
  posted = value;
}

// selected tab
int evm_tab_manager::select_tab (int pos, int and_render, int and_callback ) // select this tab, my incur some scroll changes
{
    if( pos >= 0 && pos < num_tabs() && pos != selected )
    {
      evm_tab *tab1 = get_tab(selected);
      evm_tab *tab2 = get_tab(pos);
        if(tab1 && tab2)
	{
            if( tab1->get_widget() != tab2->get_widget() ) // copies will flash
                if( tab1->get_widget() )
	      XtUnmanageChild (tab1->get_widget() );
	  
	  selected = pos;
	  
	  tab2 = get_tab(selected);
            if( tab2 && tab2->get_widget() )
	    XtManageChild ( tab2->get_widget() );
	  
            if( and_render == True )
	      {                                                 // 153158
		if ( tab1->get_widget() && tab2->get_widget() ) // if there are child widgets,
		  render(true);                                 // render and refresh all event queues
		else render(false);                             // otherwise, just update the tab widget
	      }
	  
            if( page_notify_callback && and_callback ) // report after we have completed the change
	    page_notify_callback( tab2->get_widget(), reinterpret_cast<XtPointer>(selected), (XtPointer)this );
	}
    }
    return(selected);
}

int evm_tab_manager::selected_tab() // returns the currently selected tab number
{
    return(selected);
}

Widget evm_tab_manager::selected_child() // returns the currently selected tabs child widget 
{
  evm_tab *tabx = get_tab(selected);
    if(tabx) return(tabx->get_widget());
    return(NULL);
}

void evm_tab_manager::set_move_service ( int value )
{
    move_service = value;
}
int evm_tab_manager::get_move_service ()
{
    return(move_service);
}
void evm_tab_manager::set_copy_service ( int value )
{
    copy_service = value;
}
int evm_tab_manager::get_copy_service ()
{
    return(copy_service);
}

// tab management
int evm_tab_manager::insert_tab( int atpos, const char *name, Widget child, EW_Editor *ed, Pixel bgc ) 
{             // insert a new tab name, child, ew_editor
    if( name )
    {
      Boolean send_page_changed_notify = False;
        if( child )
	{
            if( atpos != selected ) XtUnmanageChild (child);
	  else XtManageChild (child);
	}
      if ( selected == -1 && num_tabs() == 0 ) 
      {
          selected = 0;
          send_page_changed_notify = True;
      }
      evm_tab *tabx = alloc_node (name,child,0, ed, bgc);
      insert_index( atpos, (void*)tabx ); // tabs.insert_pointer_address (atpos, tabx);
        if( child )
	XtVaSetValues ( child, 				
			XmNtopAttachment, XmATTACH_FORM,
                            XmNtopOffset, tab_orientation==EVM_TAB_BOTTOM?0:upper_height, //THEIGHT,
			XmNrightAttachment, XmATTACH_FORM,
			XmNleftAttachment, XmATTACH_FORM,
			XmNbottomAttachment, XmATTACH_FORM,
                            XmNbottomOffset, tab_orientation==EVM_TAB_BOTTOM?upper_height:0, //THEIGHT:0,
			NULL );
        if( atpos == selected && child ) XtManageChild (child);
        if(tabx && send_page_changed_notify && page_notify_callback)
      {
          // we added the first page. report after we have completed the change
            page_notify_callback( tabx->get_widget(), reinterpret_cast<XtPointer>(selected), (XtPointer)this );
      }
      if (tabx && tabx->get_widget() ) // 153158 if there are child widgets,
	render(true);           // render and refresh all event queues
      else render(false);       // otherwise, just update the tab widget
      
      return(0);
    }
    return(1);
}

int evm_tab_manager::delete_tab( int atpos ) // delete the tab, destroy the child?
{
  evm_tab *tabx = get_tab(atpos);
    if(tabx)
    {
      Boolean send_page_changed_notify = False;

      Widget goner = tabx->get_widget();
        EW_Editor * ed = tabx->get_editor();

        if( goner )
        {
            if( delete_notification_callback ) // report that this widget is history.
	    delete_notification_callback( goner, reinterpret_cast<XtPointer>(atpos), (XtPointer)this );
	  tabx->set_widget(NULL);
        }

        if(goner)
        {
            XtUnmanageChild(goner);
            XtDestroyWidget(goner);
        }
        if(ed)
        {
            delete ed;
            ed = NULL;
        }
	  goner = NULL;

        // if the tabx contains an Editor, this is where it is deleted.
      remove_index (atpos);
      compress_array();
      calculate_internals();

        // special case of the last one going
      if (  selected == 0 && atpos==0 && num_tabs() == 0 ) // snuff the last tab
	  {
          selected = -1;
          send_page_changed_notify = True;
	  }
        else if(selected >= atpos)
	  {
          selected--; // 09-11-2006 MEM adjust the selected b/c we've changed the
                      // indexing here, but this isn't really a page change so no notify
                      // you'll be interested in the delete_notification above
                        // 

        }
        if(send_page_changed_notify && page_notify_callback)
      {
          Widget child = selected_child();

          // we added the first page. report after we have completed the change
          page_notify_callback( child, reinterpret_cast<XtPointer>(selected), (XtPointer)this );
      }

      render(false); //153158  just update the tab widget

      return(1);
    }
    if (  selected == 0 && num_tabs() == 0 )
    {
      selected = -1;
    }
      
    return(0);
}

int evm_tab_manager::move_tab( int tab, int topos )  // simple swap
{
    if(get_move_service ())
        if( tab >= 0 && topos >= 0 && tab != topos )
      {
            if( tab < topos )
	  {
	    move_index ( tab, topos+1 );
	  }
	else 
	  {
	    move_index ( tab, topos );
	  }
            return(0);
        }
    return(1);
}


// WARNING: the copy_tab doesn't properly account for the EW_Editor. If you
// actually use this function, you may need to fix this properly.
int evm_tab_manager::copy_tab( int tab, int topos )  // simple clone
{
    if(get_copy_service())
        if( tab >= 0 )
      {
	evm_tab *tabx = get_tab(tab);
            if(tabx)
	  {
                if( topos>= 0 )
	      {
		evm_tab *mytab = alloc_node ( tabx->get_str(), tabx->get_widget(), 0, tabx->get_editor(), tabx->get_bg() );
                    if(mytab)
		  {
		    insert_tab(topos, mytab->get_str(), mytab->get_widget() );
		    delete mytab;
		    mytab= NULL;
                        return(0);
		  }
	      }
                else return(append_tab ( tabx->get_str(), tabx->get_widget() ));
	  }
      }
    return(1);
}

int evm_tab_manager::append_tab( const char *name, Widget child, EW_Editor *ed, Pixel bgc, int force_select )  // simple clone
{
  selected = force_select; // 152038 this is to avoid the page_select_cb when tearing down and rebiulding the tab contents
  return ( insert_tab( num_tabs(), name, child, ed, bgc));
}

void evm_tab_manager::set_close_service(int value) // tab closer service
{
  closer_service = value; // set the state
  render();  // and draw it...
}

int evm_tab_manager::get_close_service()
{
    return(closer_service);
}

// drawing
void evm_tab_manager::render( Boolean hard )  // draws the tab assembly, 153158 add hard arg
{
    if( tabManager == (Widget)NULL ) return;
  
    if( !XtIsRealized(tabManager)) return;
  
  Display *dpy = XtDisplay(tabArea);
    if( dpy == ( Display*)NULL ) return;
  
  Window wid = XtWindow(tabArea);
    if( wid == 0 ) return;
  
  GC gcnorm = 0;
  XGCValues gcv; 
  int nn = 0;
  XmString xstr = NULL;
  XmFontList fontlist = NULL; /* do not free */ 
  Dimension width=0, height=0;
  Pixel fg = 0, bg = 0, ts =0, bs = 0; 
  
  gcv.function = GXcopy; 
  gcnorm = XCreateGC(dpy, wid, GCFunction, &gcv );
  
  XtVaGetValues ( tabArea,  /* collect widget values to use */
		  XmNwidth, &width, 
		  XmNheight, &height,  
		  XmNtopShadowColor, &ts,  
		  XmNbottomShadowColor, &bs,  
		  XmNforeground, &fg,
		  XmNbackground, &bg,
		  XmNfontList, &fontlist,
		  NULL );
  
  XSetForeground (dpy, gcnorm, bg );  // clear area
  XFillRectangle( dpy, wid, gcnorm, 0, 0,  width, height ); 
   
  int num = num_tabs();
  int cwidth = 0; // the current width of the tab assembly
  int twidth = 0; // the pixel width of the text string
  int iwidth = 0; // icon width (+ some margin )			       
  int ihandle = -1; // icon handle for tab
  XPoint poly[5]; 
  evm_tab* tabx = NULL;
    if( selected > -1 && num > 0 )  // draw unselected tabs foward
    {
        for( nn=get_scroll_tab(); nn<num; nn++ ) // draw the unselected tabs
	{
	  xstr = XmStringCreateSimple ((char*)get_tab_name(nn) ); /* make xmstring */
	  twidth = XmStringWidth (fontlist, xstr)+FUDGE; 
	  ihandle = get_tab_icon(nn); // look up icon handle number
	  if ( ihandle > -1 && icon_cache->get_pm_at(ihandle) != None )
	    iwidth = icon_cache->get_pm_width(ihandle) + 5; // real width + some
	  else iwidth = 0;
            if( nn != selected ) // if no selected
	    {
                if( tab_orientation==EVM_TAB_BOTTOM )
		{
		  poly[0].x = poly[4].x = cwidth;
		  poly[0].y = poly[4].y = 0;
		  poly[1].x = cwidth+edge_slope;
		  poly[1].y = height-BOTTOMOFF;
		  poly[2].x = cwidth+twidth+edge_slope+iwidth; 
		  poly[2].y = height-BOTTOMOFF;
		  poly[3].x = cwidth+twidth+edge_slope+edge_slope+iwidth;
		  poly[3].y = 0;
		  if ( get_tab_color(nn) != 0 ) 
		    XSetForeground (dpy, gcnorm, get_tab_color(nn)  );
		  else
		    XSetForeground (dpy, gcnorm, bg );
		  XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
		  XSetForeground (dpy, gcnorm, bs );
		  XDrawLines (dpy, wid, gcnorm, poly, 5, CoordModeOrigin );
		  if ( ihandle > -1 && icon_cache->get_pm_at(ihandle) != None )
		    {
		      XCopyArea( dpy, 
				 icon_cache->get_pm_at(ihandle),
				 wid, gcnorm,
				 0, 0,
				 icon_cache->get_pm_width(ihandle),
				 icon_cache->get_pm_height(ihandle),
				 cwidth+edge_slope+2,
				 BOTTOMOFF+1 );  // do icon
		    }
                    if( get_tab_sensitive(nn) )
		    XSetForeground (dpy, gcnorm, fg );
		  else 
		    XSetForeground (dpy, gcnorm, bs );
		  XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
				 cwidth+2,
				 ((height - 21)/2) + 4 - BOTTOMOFF, /* assumes normal geometry fonts */
				 twidth+edge_slope+edge_slope+iwidth,
				 XmALIGNMENT_CENTER,
				 XmSTRING_DIRECTION_L_TO_R,
				 NULL );
		}
	      else // tabs on top 
		{
		  poly[0].x = poly[4].x = cwidth;
		  poly[0].y = poly[4].y = height-TOPOFF;
		  poly[1].x = cwidth+edge_slope;
		  poly[1].y = TOPOFF;
		  poly[2].x = cwidth+twidth+edge_slope+iwidth; 
		  poly[2].y = TOPOFF;
		  poly[3].x = cwidth+twidth+edge_slope+edge_slope+iwidth;
		  poly[3].y = height-TOPOFF;
		  if ( get_tab_color(nn) != 0 ) 
		    XSetForeground (dpy, gcnorm, get_tab_color(nn)  );
		  else
		    XSetForeground (dpy, gcnorm, bg );
		  XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
		  XSetForeground (dpy, gcnorm, bs );  
		  XDrawLines (dpy, wid, gcnorm, poly, 5, CoordModeOrigin );
		  if ( ihandle > -1 && icon_cache->get_pm_at(ihandle) != None )
		    {
		      XCopyArea( dpy, 
				 icon_cache->get_pm_at(ihandle),
				 wid, gcnorm,
				 0, 0,
				 icon_cache->get_pm_width(ihandle),
				 icon_cache->get_pm_height(ihandle),
				 cwidth+edge_slope+2,
				 BOTTOMOFF+1 );  // do icon
		    }
                    if( get_tab_sensitive(nn) )
		    XSetForeground (dpy, gcnorm, fg );
		  else 
		    XSetForeground (dpy, gcnorm, bs );
		  XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
				 cwidth+2,
				 ((height - 21)/2) + 4, /* assumes normal geometry fonts */
				 twidth+edge_slope+edge_slope+iwidth,
				 XmALIGNMENT_CENTER,
				 XmSTRING_DIRECTION_L_TO_R,
				 NULL );
		}
	    }
	  XmStringFree(xstr); /* clean up */
	  cwidth += (twidth+edge_slope+iwidth); 
	}
      
      // draw selected tab
      cwidth = 0;
        for( nn=get_scroll_tab(); nn<num; nn++ ) // walk thru the tabs
	{
	  xstr = XmStringCreateSimple ((char*) get_tab_name(nn) ); /* make xmstring */
	  twidth = XmStringWidth ( fontlist, xstr )+FUDGE;
	  ihandle = get_tab_icon(nn); // look up icon handle number
	  if ( ihandle > -1 && icon_cache->get_pm_at(ihandle) != None )
	    iwidth = icon_cache->get_pm_width(ihandle) + 5; // real width + some
	  else iwidth = 0;
	  set_tab_width(nn, twidth+iwidth, cwidth );
            if( nn == selected )
	    {	
                if( tab_orientation==EVM_TAB_BOTTOM )
		{
		  poly[0].x = poly[4].x = cwidth;
		  poly[0].y = poly[4].y = 0;
		  poly[1].x = cwidth+edge_slope;
		  poly[1].y = height-BOTTOMOFF;
		  poly[2].x = cwidth+twidth+edge_slope+iwidth; 
		  poly[2].y = height-BOTTOMOFF;
		  poly[3].x = cwidth+twidth+edge_slope+edge_slope+iwidth;
		  poly[3].y = 0;
		  XSetForeground (dpy, gcnorm, ts );
		  XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
		  XSetForeground (dpy, gcnorm, fg );
		  XDrawLines (dpy, wid, gcnorm, poly, 4, CoordModeOrigin );
		  if ( ihandle > -1 && icon_cache->get_pm_at(ihandle) != None )
		    {
		      XCopyArea( dpy, 
				 icon_cache->get_pm_at(ihandle),
				 wid, gcnorm,
				 0, 0,
				 icon_cache->get_pm_width(ihandle),
				 icon_cache->get_pm_height(ihandle),
				 cwidth+edge_slope+2,
				 BOTTOMOFF+1 );  // do icon
		    }
		  XSetForeground (dpy, gcnorm, fg );
		  XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
				 cwidth+2,
				 ((height - 21)/2) + 4 - BOTTOMOFF, /* assumes normal geometry fonts */
				 twidth+edge_slope+edge_slope+iwidth,
				 XmALIGNMENT_CENTER,
				 XmSTRING_DIRECTION_L_TO_R,
				 NULL );
		}
	      else
		{
		  poly[0].x = poly[4].x = cwidth;
		  poly[0].y = poly[4].y = height;
		  poly[1].x = cwidth+edge_slope;
		  poly[1].y = TOPOFF;
		  poly[2].x = cwidth+twidth+edge_slope+iwidth; 
		  poly[2].y = TOPOFF;
		  poly[3].x = cwidth+twidth+edge_slope+edge_slope+iwidth;
		  poly[3].y = height;
		  XSetForeground (dpy, gcnorm, ts );
		  XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
		  XSetForeground (dpy, gcnorm, fg );
		  XDrawLines (dpy, wid, gcnorm, poly, 4, CoordModeOrigin );
		  if ( ihandle > -1 && icon_cache->get_pm_at(ihandle) != None )
		    {
		      XCopyArea( dpy, 
				 icon_cache->get_pm_at(ihandle),
				 wid, gcnorm,
				 0, 0,
				 icon_cache->get_pm_width(ihandle),
				 icon_cache->get_pm_height(ihandle),
				 cwidth+edge_slope+2,
				 BOTTOMOFF+1 );  // do icon
		    }
                    if( get_tab_sensitive(nn) )
		    XSetForeground (dpy, gcnorm, fg );
		  else 
		    XSetForeground (dpy, gcnorm, bs );
		  XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
				 cwidth+2,
				 ((height - 21)/2) + 4, /* assumes normal geometry fonts */
				 twidth+edge_slope+edge_slope+iwidth,
				 XmALIGNMENT_CENTER,
				 XmSTRING_DIRECTION_L_TO_R,
				 NULL );
		}
	    }
	  XmStringFree(xstr); /* clean up */
	  cwidth += (twidth+edge_slope+iwidth); 
	}
	// draw last line
	XSetForeground (dpy, gcnorm, bs ); /* draw fg bar */
	if( tab_orientation==EVM_TAB_BOTTOM )
	  XDrawLine (dpy, wid, gcnorm, cwidth+edge_slope, 0, width, 0 );
	else
	  XDrawLine (dpy, wid, gcnorm, cwidth+edge_slope, height-TOPOFF, width, height-TOPOFF );

	if(get_close_service() ) //  closer area width-16
	{
	  XSetForeground (dpy, gcnorm, bg );// clear the rightmost region
	  XFillRectangle( dpy, wid, gcnorm, width-18, 0, 18, height );
	  XSetForeground (dpy, gcnorm, ts );  // draw ts  
	  XFillRectangle( dpy, wid, gcnorm, width-16, 3, 15, 15 );
	  XSetForeground (dpy, gcnorm, bs );  // draw bs lines
	  XDrawLine (dpy, wid, gcnorm, width-15, height-3, width-1, height-3 );
	  XDrawLine (dpy, wid, gcnorm, width-1, height-3, width-1, 4 );
	  XSetForeground (dpy, gcnorm, fg );  // draw 'X'
	  XDrawString(dpy,wid,gcnorm, width-10, height-6, "X", strlen("X") );
	  XDrawString(dpy,wid,gcnorm, width-11, height-6, "X", strlen("X") );
	} 
    }
  
  XFreeGC( dpy, gcnorm);
  if ( hard ) // 153158
    XmUpdateDisplay( tabArea );
  else XtManageChild( tabArea );
}

// widget embedding
void evm_tab_manager::add_form_left ( Widget incoming )
{
    if( incoming && XtParent(incoming) == leftForm )
    XtVaSetValues ( incoming, 				
		    XmNtopAttachment, XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNbottomAttachment, XmATTACH_FORM,
		    NULL );
}
void evm_tab_manager::add_form_right ( Widget incoming )
{
    if( incoming && XtParent(incoming) == rightForm )
    XtVaSetValues ( incoming, 				
		    XmNtopAttachment, XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNbottomAttachment, XmATTACH_FORM,
		    NULL );
}

// changed page callback
void evm_tab_manager::add_page_change ( XtCallbackProc callback )
{ 
  page_notify_callback = callback;
}

void evm_tab_manager::add_doubleclick ( XtCallbackProc callback )
{ 
  doubleclick_callback = callback;
}

void evm_tab_manager::delete_page ( XtCallbackProc callback )
{ 
   delete_notification_callback = callback;
}

void evm_tab_manager::add_post_callback ( XtCallbackProc callback ) 
{
  post_popup_callback = callback;
}

XtCallbackProc evm_tab_manager::get_tooltip_callback() 
{
    return(tooltip_change_callback);
}

XtCallbackProc evm_tab_manager::get_doubleclick_callback()
{
    return(doubleclick_callback);
} 

XtCallbackProc evm_tab_manager::get_post_callback() 
{
    return(post_popup_callback);
}

void evm_tab_manager::add_resize_callback ( XtCallbackProc callback ) 
{
  resize_callback = callback;
}

XtCallbackProc evm_tab_manager::get_resize_callback() 
{
    return(resize_callback);
}

int evm_tab_manager::get_scroll_tab () const // what tab are we scrolled to? 152653
{
   return  m_scroll_tab;  // what tab are we scrolled to 152653
}

int evm_tab_manager::get_scroll_pos () const // what pixel are we scrolled to? 152653
{
   return m_scroll_pos;  // number of pixels to scroll 152653
}

void evm_tab_manager::set_scroll_tab ( int tabx, Boolean and_update ) //scroll to specified tab 152653
{
  m_scroll_tab = tabx;
  m_scroll_pos = 0;
  // calc the scroll_pos based on the widths of the before widgets
  int nn = 0, to_tab = tabx;
  if (tabx > num_tabs()-1 ) to_tab = num_tabs()-1; // for those who are bad at math...
  for( nn=0; nn<to_tab-1; nn++)
    {
      m_scroll_pos += get_tab_width(nn);
    }

   // and update if wanted
  if (and_update) 
    render (false);
}

// with a given widget relative x position, which tab is it?
int evm_tab_manager::XYtoTab ( int pixelx, int ack_sensitive )  
{
  int iselect = -1; // decode position to tab number or tab scrollers
  int nn = 0, div1 = 0;
    for( nn=get_scroll_tab (); nn< num_tabs(); nn++)
    {
        if( pixelx >= div1 && pixelx < div1 + get_tab_width(nn) + get_slope() )
	{
            if(ack_sensitive) // do we acknowledge the sensitive state ?
            {
                if( get_tab_sensitive(nn) ) // dont select greyed tab
		iselect = nn;
	    }
	  else
	    iselect = nn;
	}
      div1 = div1 + get_tab_width(nn) + get_slope();
    }
    return(iselect);
}

#define DBLCLK_MS 210


void evm_tab_manager::evm_tab_manager_events ( Widget widget, XtPointer client, XtPointer data )  
{
  evm_tab_manager *etm = (evm_tab_manager*)client;
  XEvent *event = (XEvent *) data;

  static int cache_start_select = -1;
  static Cursor x_cursor = None;
  Dimension width = 0;
  static int was_tab = -1;
  static Time oldtime;

    if(etm == NULL || event == NULL || widget == NULL ) return; // not in context

    if( etm->get_close_service() )
    XtVaGetValues(widget, XmNwidth, &width, NULL );
  
    switch( event->type )
    {
    case Expose :
      do 
            if( etm )
	    {
	      etm->render(false);  
	    }
            while( XCheckWindowEvent( XtDisplay(widget), XtWindow(widget), ExposureMask, event) );
      break;
      
    case ConfigureNotify:
            if( etm && etm->get_resize_callback() )  // 152653
	    {
	       ( etm->get_resize_callback())( widget, (XtPointer)event, (XtPointer)etm ); 
	    }
      break;
      
    case ButtonPress:

            if( event->xbutton.button == 1 )
	{
	  int iselect = -1; // decode position to tab number or tab scrollers
      iselect = etm->XYtoTab ( event->xbutton.x, True );
	  
                if( (event->xbutton.state & ShiftMask) && etm->get_move_service() ) //  shift == move 
	    {
	      cache_start_select = iselect;
                    if(x_cursor != None)
		{
		  XUndefineCursor( XtDisplay(widget), XtWindow(widget) ); 
		  XFreeCursor ( XtDisplay(widget), x_cursor );
		}
	      x_cursor = XCreateFontCursor( XtDisplay(widget), XC_dotbox ); 
	      XDefineCursor( XtDisplay(widget),XtWindow(widget), x_cursor ); 
	    }
                else if( (event->xbutton.state & ControlMask) && etm->get_copy_service() ) //  ctrl == copy
	    {
	      cache_start_select = iselect;
                    if(x_cursor != None)
		{
		  XUndefineCursor( XtDisplay(widget), XtWindow(widget) ); 
		  XFreeCursor ( XtDisplay(widget), x_cursor );
		}
	      x_cursor = XCreateFontCursor( XtDisplay(widget), XC_icon );  
	      XDefineCursor( XtDisplay(widget),XtWindow(widget), x_cursor ); 
	    }
	  else // normal select action 
	    {
	      etm->select_tab ( iselect );
	      etm->render(false); // 153158 just update the tab widget
	      //double click detection
                    if( etm->get_doubleclick_callback() )
                        if( event->xbutton.time-oldtime < DBLCLK_MS )
		  {
		    ( etm->get_doubleclick_callback())( widget, reinterpret_cast<XtPointer>(iselect), (XtPointer)etm); 
		  }
	    }
	}
            else if( event->xbutton.button == 3 )
	{
	  etm->set_post_tab ( etm->XYtoTab ( event->xbutton.x, False ) );
                if( etm->get_post_callback() )
                {
	    ( etm->get_post_callback())( widget, (XtPointer)event, (XtPointer)etm ); 
                }
	  else // no garb of deth... 
	    XUngrabPointer( XtDisplay(widget), CurrentTime);
	}

      oldtime = event->xbutton.time;  // collect double click info.
      break;
      
    case LeaveNotify: // handle leaving the window gracefully
      {
	// if we are in the middle of a move, copy, cancel the 
	// operation and remove the special cursor
	cache_start_select = -1;
                if(x_cursor != None)
	  {
	    XUndefineCursor( XtDisplay(widget), XtWindow(widget) ); 
	    XFreeCursor ( XtDisplay(widget), x_cursor );
	    x_cursor = None;  
	  }
      }
      break;
      
    case ButtonRelease: // complete click
        if( event->xbutton.button == 1)
	{
	  int irelease = -1; // decode position to tab number or tab scrollers
            if( etm->get_close_service() && event->xbutton.x > width-18 ) //  in closer area
	    {
	      int tabx = etm->selected_tab(); // find the current tab.
                if(etm->num_tabs() > 0 ) // find new tab to select
		{
                    if( tabx-1 >= 0 ) etm->select_tab ( tabx-1, False );
		  else etm->select_tab ( tabx+1, False );
		}
	      etm->delete_tab( tabx ); // and delete it.
	      etm->render(false); // and redraw
	    }
	  else // convert to tab number
      {
        irelease = etm->XYtoTab ( event->xbutton.x, True ); // normalized click value
      }

            if( event->xbutton.state & ShiftMask && etm->get_move_service() ) // holding down shift == move?
	    {
	      etm->move_tab ( cache_start_select, irelease );
	      etm->select_tab ( irelease == -1 ? cache_start_select: irelease );
	      etm->render();
	    }
            else if( event->xbutton.state & ControlMask && etm->get_copy_service() ) // holding down ctrl == copy
	    {
	      etm->copy_tab ( cache_start_select, irelease );
	      etm->select_tab ( irelease == -1 ? cache_start_select: irelease );
	      etm->render();  
	    }
            if( was_tab != irelease &&  etm->get_tooltip_callback() ) // if we changed tabs, update the tooltip
	    {
	      was_tab = irelease;
                if( etm->get_tooltip_callback() ) // report that this widget is history.
		(etm->get_tooltip_callback()) ( widget, reinterpret_cast<XtPointer>(was_tab), (XtPointer)etm );
	    }
	  cache_start_select = -1;
            if(x_cursor != None)
	    {
	      XUndefineCursor( XtDisplay(widget), XtWindow(widget) ); 
	      XFreeCursor ( XtDisplay(widget), x_cursor );
	      x_cursor = None; 
	    } 
	}
      break;
      
    case MotionNotify: // move stuff
      {             
                if( ( event->xmotion.state & Button1Mask ) > 0 )
	  {
	  }
                if( etm->get_tooltip_callback() ) // change tooltip if callback is defined
	  {
	    int inow = -1; // decode current position to tab number    
	    inow = etm->XYtoTab ( event->xmotion.x, False );	    
	    
                    if( was_tab != inow ) // if we changed tabs, update the tooltip
	      {
		was_tab = inow;
                        if( etm->get_tooltip_callback() ) // report that this widget is history.
		  (etm->get_tooltip_callback()) ( widget, reinterpret_cast<XtPointer>(was_tab), (XtPointer)etm );
 	      }
	  }
      }
      break;
      
    default :
      break;
    }
}


