// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: evm_tab_manager.hxx
// Created: Apr 24, 2006
// Description:
//    Get rid of the stupid motif tabs! Boi they are annoying.
//    Unbelievably, you cant remove an XmNotebook tab! Creating
//    the tabs has to be done in a specific order, or else bizzare
//    things happen!
//  Make one closer to Win, having these abilities...
//  x-1. Insert tab 
//  x-2. Delete tab
//  x-3. rename tab
//  x-4. move tab (odd selection problems need to be cleared up)
//  x-5. copy tab
//  6. color tab
//  x-7. select tab
//     x- there is always a selected tab
//     - selected tab should always be visible?
//     x- there is a tab selected "callback"
//     x- there is a programmatic tab change method. ( doesnt update visuals )
//  8. integrated tab scroller
//     - scrolls by tab
//  x-9. adjustable slope value for tab sides
//  x-10. top or bottom tabs - no side tabs
//  x-11. embed widgets ( tested for well behaved widgets...)
//  x-12. tab renderer autosizes to text length
//  x-13. popup menu? needs "tab under mouse" function.  XYtoTab
// x- 14. add tab close service -- still crashes, bad management of selected?
// x-15. add double click in tab(s) callback
// x-16. add per-tab tooltip (needs help with implementation)
// x-17. add ability to set new widget contents at an index, optionally destroying
//    old widget.
// x-18. make tab form names unique. - it dont work that way...
// x-19. add method that returns the currently selected tabs child widget
// x-20. Icons! 
// - 21. get tab coords

#ifndef EVM_TAB_MANAGER_HXX
#define EVM_TAB_MANAGER_HXX

#ifndef _STDIO_H
#include <stdio.h>
#endif
#ifndef _STDLIB_H
#include <stdlib.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmForm_h
#include <Xm/Form.h>
#endif
#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif
#ifndef _XmDButton_h
#include <Xm/DrawnB.h>
#endif
#ifndef _POINTER_BASE_
#endif
#ifndef PM_CACHE_HXX
#include <pm_cache.hxx>
#endif
#ifndef EDITOR_WORKS_HXX
#include <Editorworks.hxx>
#include "include/evm_multimenu.hxx"
#endif

// tab position defines
#define EVM_TAB_BOTTOM 0 
#define EVM_TAB_TOP    1

class evm_tab
{
protected:
  char *tabString;    // string in the tab
  Widget childWidget; // controlled widget
  int sensitive;      // grey out tabs 7/30/06 VG
  int xpos, width;    // xposition, width = graphical string length + slope + slope
  char *toolTip;      // per tab tooltip 8/9/06
  int icon_handle;    // which pixmap to draw for an icon 9/15/06 VG
  EW_Editor *editor;  // for EW framework
  Pixel m_bgcolor;    // 152038 add ability to color tabs

public:
  evm_tab ( const char*, Widget, int, EW_Editor *ed=NULL, Pixel bgc=0 );
  virtual ~evm_tab();
  virtual void set_str ( const char* );
  virtual void set_widget (Widget value, EW_Editor *ed = NULL)
  {
    childWidget = value; 
    editor = ed;
  }
  virtual void set_width (int value ) { width = value; }
  virtual void set_xpos (int value ) { xpos = value; }
  virtual void set_xw (int xx, int wx ) { xpos = xx; width = wx; }
  virtual const char * get_str() { return (const char *)tabString; }
  virtual Widget get_widget()  { return childWidget; }
  virtual int get_width() { return width; } 
  virtual int get_xpos() { return xpos; } 
  virtual void set_sensitive (int value) { sensitive = value; }
  virtual int get_sensitive() { return sensitive; }
  virtual void set_tooltip ( const char* );
  virtual const char* get_tooltip() { return toolTip; }
  virtual void set_icon_handle( int nn ) { icon_handle = nn; }
  virtual int get_icon_handle() { return icon_handle; }
  virtual void set_editor ( EW_Editor * );
  virtual EW_Editor *get_editor();
  virtual Pixel get_bg();   // // 152038 add ability to color tabs 
  virtual void set_bg ( Pixel px ); 
};

class evm_tab_manager : public pointer_base
{
private :
protected:
  Widget parent_widget; // the parent widget, used in creation
  Widget tabManager; // form widget that holds everything
  Widget leftForm; // for user embedded widgets
  Widget rightForm; // for user embedded widgets
  Widget tabArea; // drawing area containing the tab graphics
  Widget  TitlebarWidget,ResizerWidget; // EW 

  void * _appCallData; // 09-11-2006 MEM sent w/ app callbacks as the call_data
                       // data belongs to app so don't delete
  pm_cache *icon_cache; // add pictures...

  int selected; // selected tab, one must always be selected.
  int posted; // which tab m3 was last brought up on
  int edge_slope; // how steep the slope is, on the sides of the tabs
  int tab_orientation; // top or bottom.

  int closer_service; // tab closer control 8-10-06, default = off
  int move_service; // allow user to move tabs interactively, default = off
  int copy_service; // allow user to copy tabs interactively, default = off
  int upper_height;
  int m_scroll_tab;  // what tab are we scrolled to 152653
  int m_scroll_pos;  // number of pixels to scroll 152653
  
  evm_tab *alloc_node (const char *iname, Widget ichild, int iwidth, EW_Editor *ed =NULL, Pixel bgc=0 );
  void dealloc_node ( int at_index );
  evm_tab* get_tab(int);

  // app callbacks
  XtCallbackProc page_notify_callback; // persistant callback 
  XtCallbackProc doubleclick_callback; // persistant callback 
  XtCallbackProc delete_notification_callback; // persistant callback 
  XtCallbackProc tooltip_change_callback; // persistant callback 
  XtCallbackProc post_popup_callback; // persistant callback 
  XtCallbackProc resize_callback; //152653 persistant callback 

public:
  evm_tab_manager ( Widget parent, int orientation=EVM_TAB_BOTTOM, int slope=8 );
  virtual ~evm_tab_manager();
  
  virtual Widget get_manager(); // the widget that contains this assembly, use
                        // this widget to parent user tab children
  virtual Widget get_tabs();  // the drawn button that contains the tabs
  virtual int get_slope();  // returns the slope value for the sides of the tabs
  virtual int get_orientation(); // returns tab orientation should be EVM_TAB_BOTTOM or EVM_TAB_TOP
  virtual void set_slope ( int ); // sets the slope on the sides of the tabs
  virtual void set_orientation ( int ); // sets the tab orientation, should be EVM_TAB_BOTTOM or EVM_TAB_TOP
  virtual void set_icon ( int, const char ** ); // load in the icon data 

  virtual int num_tabs(); // returns the number of tabs
  virtual const char *get_tab_name ( unsigned ); // returns string in the tab
  virtual void set_tab_name ( unsigned, const char* ); // changes the sting in the tab
  virtual Widget get_tab_widget (unsigned); // returns the controlled widget
  virtual int get_tab_width (unsigned); // returns the pixel width of the tab
  virtual int get_tab_xpos (unsigned); // returns the pixel x position of the tab
  virtual int get_tab_height (); // returns the pixel height of the tab
  virtual void set_tab_width (unsigned, int widx, int xpos = 0 ); // sets the pixel width, xpos of the tab
  virtual void set_tab_sensitive ( unsigned, int ); // sets the tab sensitive state.
  virtual int get_tab_sensitive ( unsigned ); // returns the tab sensitive state.
  virtual const char *get_tab_tooltip ( unsigned ); // returns tooltip for the tab
  virtual void set_tab_tooltip ( unsigned, const char* ); // changes the tooltip for the tab
  virtual void set_tab_icon ( unsigned, int ); // sets the icon handle for the tab
  virtual int get_tab_icon ( unsigned  ); // returns the icon handle for the tab
  virtual EW_Editor *get_tab_editor(unsigned); // ew support 
  Pixmap get_pm_at(int slot); // return the pixmap loaded in the icon_cache
  virtual Pixel get_tab_color(unsigned); // 152038 add ability to color tabs
   
  // selected tab
  virtual int select_tab (int pos, int and_render=True, int and_callback=true ); // select this tab, optional tab redraw, options callback 
  virtual int selected_tab(); // returns the currently selected tab number
  virtual Widget selected_child(); // returns the currently selected tabs child widget
  
  // tab management
  virtual void set_tab_widget ( unsigned, Widget, int, EW_Editor *ed=NULL, Pixel bgc=0); // sets the child widget, optional clear old
  virtual int insert_tab( int atpos, const char *name, Widget child, EW_Editor *ed=NULL, Pixel bgc=0 ); // insert a new tab name, child.
                // The child widget has the (correct) form attachments done automatically.
  virtual int append_tab( const char *name, Widget child, EW_Editor *ed=NULL, Pixel bgc=0, int force_select=0 ); // append a new tab name, child   
  virtual int delete_tab( int atpos ); // delete the tab, destroys the child widget
   


  // drawing
  virtual void render(Boolean hard = true); // draws the tab assembly, 153158 add hard arg
  
  // widget embedding
  virtual Widget get_embed_left(); // if embedding widgets, use this widget as the parent for the left area.
  virtual Widget get_embed_right();// if embedding widgets, use this widget as the parent for the right area.
  virtual void add_form_left ( Widget ); // adds correctly parented widget to the left form area, the 
  // form attachments are done inside this function
  virtual void add_form_right ( Widget );// adds correctly parented widget to the right form area
     
  // tab services
  virtual void set_move_service ( int ); // move service, move tabs with Shift+M1
  virtual int get_move_service ();
  virtual void set_copy_service ( int ); // copy service, copy tabs with Ctrl+M1
  virtual int get_copy_service ();
  virtual void set_close_service(int value); // tab closer service
  virtual int get_close_service();

  // move, copy tabs
  virtual int move_tab( int tab, int topos ); // simple swap
  virtual int copy_tab( int tab, int topos ); // note - does shallow copy for child widget

  // user changed page callback
  void * get_call_data() {return _appCallData;}
  void   set_call_data(void*data) { _appCallData = data;}
  void add_page_change ( XtCallbackProc callback ); 
  void add_doubleclick ( XtCallbackProc callback ); 
  void delete_page ( XtCallbackProc callback ); 
  XtCallbackProc get_tooltip_callback(); 
  XtCallbackProc get_doubleclick_callback(); 

  // tab popup handling
  virtual void set_post_tab( int); // tab used to bringup m3 popup menu
  virtual int get_post_tab(); // tab last used to bringup m3 popup menu
  void add_post_callback ( XtCallbackProc callback );  // user PostBGMenu function
  XtCallbackProc get_post_callback(); // returns user function pointer
  virtual int XYtoTab ( int pixelx, int ack_sensitive ); // with a given (widget relative) x
                                                         // position, which tab is it?
  // simp tab scroller
  virtual int get_scroll_tab () const; // what tab are we scrolled to? 152653
  virtual int get_scroll_pos () const; // what pixel are we scrolled to? 152653
  virtual void set_scroll_tab ( int tabx, Boolean and_update = true ); //scroll to specified tab 152653
  void add_resize_callback ( XtCallbackProc callback ); // 152653
  XtCallbackProc get_resize_callback(); 

  // returns True tabArea is managed else False
  virtual Boolean get_tab_coords(int tab_index, int& left, int& top, int& right, int& bottom);
  virtual int     get_sensitive(int tab_index);

  // internal tab callback
  static void evm_tab_manager_events (Widget, XtPointer, XtPointer ); 
};


#endif // EVM_TAB_MANAGER_HXX
