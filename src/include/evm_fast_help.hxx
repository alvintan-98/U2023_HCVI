//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: evm_fast_help.hxx
// Created: Mar 02, 2005
// Description: Can display messages in the output medium of
//   choice when a widget is entered.
//

#ifndef EVM_FAST_HELP_HXX
#define EVM_FAST_HELP_HXX

#include <X11/Intrinsic.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/XmStrDefs.h>
#include <Xm/RowColumn.h>

//#include <SaUi_Containers.hxx>
#include <pointer_base.hxx>
enum {
	FH_NONE = 0,
	FH_POPUP = 1,
	FH_STATUS = 2,
	FH_POPUP_STATUS = FH_POPUP | FH_STATUS
};

class fast_help_item
{
private:
  Widget help_widget;
  char *help_string;
  int duration;
  int where;

public:
  fast_help_item ( Widget, const char *, int, int);
  ~fast_help_item();
  void set_string ( const char* );
  void set_where ( int w) {where = w;}

  Widget get_widget();
  const char *get_string();
  int get_duration();
  int get_where(){ return where;}
};

class fast_help : public pointer_base
{
protected:
  XtCallbackProc enter_notify_callback; // persistant callback
  fast_help_item *alloc_node ( Widget, const char*, int, int ); // pointer base allicator
  void dealloc_node ( int at_index ); // pointer base deallocator
  int enabled;  // enable the fast_help system to function

  Widget popUpShell;
  Widget tipLabel;
  Widget currentWid; // needed to properly display the tooltip
  int pop_delay; // delay before we show the popup

public:
  fast_help(Widget w = NULL, int delay = 500);
  virtual ~fast_help();
  virtual void add_help ( Widget widget = NULL, const char *str = NULL,
	                  int wh = FH_NONE, int dur = 2000 );
  virtual void change_help ( Widget widget, const char *str = NULL ); // 109143
  virtual int lookup_widget ( Widget );
  virtual const char *get_help_string( Widget );
  virtual int get_help_duration( Widget );
  virtual int get_help_where( Widget );
  virtual void set_output_callback ( XtCallbackProc callback );
  virtual int get_enabled();
  virtual void set_enabled( int );

  Boolean IsPopupChild(Widget w);
  virtual void set_popup(const char *str);
  virtual Widget get_popup_shell() {return popUpShell;}
  virtual void set_current_widget(Widget wid) {currentWid = wid;}
  virtual Widget get_current_widget() {return currentWid;}
  virtual int get_popup_delay() {return pop_delay;}
};




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

