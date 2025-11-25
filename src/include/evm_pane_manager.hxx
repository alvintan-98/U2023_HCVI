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

#ifndef EVM_PANE_MANAGER_HXX
#define EVM_PANE_MANAGER_HXX

#include <X11/cursorfont.h>
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmComboBox_h
#include <Xm/ComboBox.h>
#endif
#ifndef _SSpinB_h
#include <Xm/SSpinB.h>
#endif
#ifndef _XmTextF_h
#include <Xm/TextF.h>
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
#include <pointer_base.hxx>
#endif

/*** evm_pane_manager
     features
     1. horizontal & vertical operation
     2. Must be able to have variable number of panes
     3. Panes must have sensitivity controls
     4. Panes must have visibility controls
     5. Must be able to set/control the size of panes in a deterministic manner.

     problems
     -Needs methods to query panes and visible panes.
     -Resizing the 0/1 pane after a window resize causes some changes in the
     1/2 position.
     -There is something weird going on when many panes are inserted at the end
     in auto mode, its almost like the last pane index is wrong.
     -change the handling of the pane sashes so that they (maybe) can be
     at consecuitive positions?
     -problem when changing window size in browser mode, if you make
     it a lot smaller, the 1st pane that is locked to a position can
     cover up the browser.
*/




// If you need more than 6 panes, then you are doing
// something ... odd. Find a better way.
// define MAX_EVM_PANES 6  // obselete - now handled dynamically

/**
   Define for the width (or height) of the pane sash
*/
#define EVM_PANE_SIZE 6 //8

/**
   Defines for pane orientation
*/
#define EVM_PANE_VERTICAL    0
#define EVM_PANE_HORIZONTAL  1


/**
   Define for auto insert pane percentage calculation
*/
#define EVM_PANE_AUTO -1



/// evm_pane a class that keeps track of stuff the
/// consumer puts in the evm_pane_manager
class evm_pane
{
 private:
  Widget Parent;      // pane manager form widget
  Widget UserWidget;  // form the child lives in, not the actual child
  Widget PaneSash;    // "sash" widget
  Cursor PaneCursor;  // cursor for sash
  int childPercentage; // preferred size/percentage of child (1-99)
  int isPane0;        // pane 0 hides the paner
  int suppress_sashes; // dont show sash resizers

 public:
  /** evm_pane constructor
   * @param child this is a user supplied widget.
   * @param orient orientation used to supply correct resize cursors
   * @param percent default percentage in the pane manager
   * @param showsash 0 = show sashes, 1 = hide all sashes between panes
   */
  evm_pane( Widget child, int orient, int percent, int showsash=0 );
  /** evm_pane destructor */
  virtual ~evm_pane();

  /// returns child content
  Widget get_child();
  /// returns evm_pane created sash widget
  Widget get_sash();
  /// set or replace user widget
  void set_child( Widget new_child );
  /// sets the default percentage this pane should occupy of the main form.
  void set_percentage( int );
  /// is this pane the 1st visible?
  void set_pane0 (int);

  /// returns sensitivity of the child content widget
  int get_sensitive();
  /// returns the child form managed state
  int get_managed();
  /// return preferred size/percentage of child pane
  int get_percentage();
  /// is this the 1st visible pane?
  int get_pane0();


  void DebugDump();
};


/** evm_pane_manager
 the evm_pane_manager is an object that contains panes
 of windows with sashes in between which allow interactive
 sizing. The 1st visible pane does not display the sash.
 the setting browser_offset is the enable of browser mode. In
 this mode, the 1st pane does not participate in the
 pane_math when panes are added/removed, hidden or other-
 wise resized. It stays the size of the browser_offset value.
 Adjusting pane 1 will change this value. Setting
 browser_offset to -1 turns off the mode.

 The pane widget heirarchy is : there
    PaneForm             (form of the pane manger )
     |
     +- UserChild0
     +- PaneSash[1..n-1] ( evm_pane_manager controlled )
     +- UserChild[1-n]   ( user supplied widgets )
*/
class evm_pane_manager
{
 private:
  int Orientation; /// horizontal or vertical
  Widget Parent;   /// the managers parent widget
  Widget PaneForm; /// Pane manager form widget
  int BrowserOffset; /// 0==not a browser application, 1-n == size of 1st pane

  int limit_lo_pixel; // for interaction, the low limit cap
  int limit_hi_pixel; // for interaction, the high limit cap
  int pane_adjust;    // value to gate interaction, -1 = not, 1-n = which pane
  int last_pixel;     // last pixel value while interacting, for xor drawing
  int suppress_sashes; // dont show sash resizers

  PointerKeeper < evm_pane> panes;

 protected:

  /** A protected method that computes the widget
    positioning and sizes when conditions change
   in the evm_pane_manager.
  */
  void pane_math();

  /** A protected method to return widgets
   *   by index.  For internal use.
   *
   * @param index
   *
   * @return
   *
   */
  Widget get_widget (int index);  // returns pane form widget

  /// used to limit adjustment range in pixels
  void set_lo_limit (int);
  void set_hi_limit(int);
  int get_lo_limit();
  int get_hi_limit();

  /// used while adjusting pane
  void set_last_pixel( int );
  int get_last_pixel();

  /// returns the pixel value for a percentage
  float get_percent_pixel();

   /// return the absolute percentage for the
  ///  starting position for a visible pane
  int get_abs_percentage ( int vispane );

  void DebugDump();


 public:
  /** evm_pane_manager Constructor
   * @param parent parent used for creation of the pane managers internal widgets
   * @param orient orientation of the panes EVM_PANE_VERTICAL or EVM_PANE_HORIZONTAL
   * @param sash_supress - setting this to 1 will remove all sashes between panes.
   */
  evm_pane_manager( Widget parent, int orient, int sash_supress=0 );

  /** evm_pane_manager Destructor
   */
  virtual ~evm_pane_manager();

  /** get_pane returns the form widget that the evm_pane_manager controls.
   * @return
   */
  Widget get_pane() { return PaneForm; }
  /** get_pane_parent returns the parent widget for the evm_pane_manager
   * @return
   */
  Widget get_pane_parent() {return Parent; }
  /** num_panes returns the current number of panes
   * @return
   */
  int num_panes();

  /// add/remove methods

  /** Inserts a Widget into the evm_pane_manager
   * Arguments are
   * @param index position in the evm_pane_manager
   * @param widget the widget to place at the position
   * @param percent the default precentage of area the widget should
   *           occupy in the evm_pane_manager. The default setting
   *           is EVM_AUTO_PANE, which will divide the last widgets space.
   */
  void set_pane_child ( int index, Widget widget, int percent = EVM_PANE_AUTO );
  // set attr access

  /// sets the default precentage of area the widget should
  /// occupy in the evm_pane_manager.
  void set_pane_percentage (int, int );
  /// sets preferred browser (pane 0) size
  void set_browser_offset (int);

  // get attr access

  /// returns the user supplied pane content widget
  Widget get_pane_child (int);
  /// return managed state
  int get_pane_visible(int);
  /// return pane size in percentage
  int get_pane_percentage(int);
  /// returns preferred browser (pane 0) size
  int get_browser_offset();
  /// returns orientations
  int get_orientation();
  /// return pane data structure
  evm_pane *get_pane(int);
  /// returns pane number from sash widget
  int get_num_sash ( Widget );

  /// Actions, these methods are used by the pane
  /// resizing function ans should not be used by
  // the developer.

  /// used by interaction to adjust the pane percentages
  void fix_pane_sizing ( int new_pixel_value );

  /// set the right/bottom pane number that is being adjusted, -1 = off
  void set_adjust_pane( int );
  /// clears the pane adjust value
  void reset_adjust_pane();
  /// return which right/bottom pane number that is being adjusted
  int get_pane_adjust();

  int check_mouse_value(int); // check where the movement goes to

  void XorLine ( Widget, int );  // draw xor on root, with auto limit to pane form

  // add resizer handlers
  static void evm_pane_arm (Widget, XtPointer, XtPointer );

};


#endif
