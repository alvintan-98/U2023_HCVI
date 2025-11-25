#ifndef _motif_common_hxx_
#define _motif_common_hxx_

// This file is for motif utility functions that DONT include
// any enVision product files.
// started 12-14-92 VG


#include <X11/Intrinsic.h>


extern Display* DisplayP;
extern Window WindowID;

// Envif was opening a new DisplayP every time it spawned a tool, but never
// closing the old one.  Eventually (after spawning roughly 50 tools)
// XOpenDisplay() always returned NULL, and tr_error_handler() failed because
// it could no longer open the tr_err_msg.txt file.
// This hopefully takes care of it.  2003-04-22, jhj

// Opens the specified display name.  If successful, it closes the existing
// DisplayP, updates DisplayP and WindowID with the new values, and returns
// TRUE.  If it fails to open the specified display name, the existing DisplayP
// and WindowID are left unmodified, and a FALSE is returned.
int EVM_reopen_display( const char *display_name );

// This function configures a motif scrollbar. It is to be used
// when the max value changes and everything else needs to get
// adjusted accordingly. There is a motif convience function that
// closely resembles this, but lacks the max size but programs the
// position( value). It is called
// XmScrollBarSetValues ( Widget, value, slider, inc, page_inc )
// 12-14-92 VG

void EVM_configure_scrollbar (
   Widget scrollbar,  // widget ID of target scrollbar
   int maximum,       // maximum value of the scrollbar
   int slider_size,   // slider size of the scrollbar
   int step_size,     // step size ( arrow clicked size )
   int page_size      // page increment size of scrollbar
);

// This function sets the position of amotif scrollbar. It can
// also be programmed to "fire" the value_changed callback.
// 12-14-92 VG

void EVM_position_scrollbar (
    Widget scrollbar,  // widget ID of target scrollbar
    int position,      // where the slider goes to
    int fire_callback  // True if you want to, False if not.
);
// will allocate the XmString, put it in the label ( or pushbutton, togglebutton )
// and then cleanup the XmString.
void change_motif_label ( Widget label_widget, const char *string ); // 4-15-93 VG

 // safe call to replace the contents of a text widget. 4-15-93 VG
void set_motif_text ( Widget text_widget, const char* string );

void dump_selection_box_items (  Widget selection_box, // selection dialog to process
  unsigned char item1 = 0,   // parts of the selection derived dialog box
  unsigned char item2 = 0,   // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3 = 0,   // see page 744 in the blue book ( X, volume 6 )
  unsigned char item4 = 0 ); // 7-30-93 VG, for use with builderXcessory.

void dump_message_box_items (  Widget message_box, // message dialog to process
  unsigned char item1 = 0,   // parts of the message derived dialog box
  unsigned char item2 = 0,   // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3 = 0,   // see page 740 in the blue book ( X, volume 6 )
  unsigned char item4 = 0 ); // 8-4-93 VG, for use with builderXcessory.


// This convience function is used to set a toggle in a motif radio box.
// It walks the entire radio box and sets each toggles state, and if you
// want nothing selected, give it a value that will not match a buttons
// index.
void EVM_set_radio ( Widget radiobox, int selected_child = 0 );

// This convience function is used to get the index of the toggle button
// selected in a motif radio box. -1 is returned when nothing is selected.
int EVM_get_radio ( Widget radiobox );

// This convience function is used to set entry in a motif option menu button.
// If an invalid entry index is given, the button will ignore you.
void EVM_set_option ( Widget option_menu_button, int option_number = 0 );

// This convience function is used to get the index of which entry
// is selected in a motif option menu button. -1 is returned when
// an error of unknown nature occurs.
int EVM_get_option ( Widget option_menu_button );

// these functions attempt to determine the widget that has the
// motif focus, and then see it is can copy something to/from the clipboard.
void evm_copy ( Widget mainw_widget );
void evm_cut ( Widget mainw_widget );
void evm_paste ( Widget mainw_widget );
void SetBackground(Widget parent, Widget w);


//140398 add support for popping tools on linux
// these are defined in motif_common.cpp
// They are needed for centos 5.x implementing focus stealing prevention
// by intercepting XRaiseWindow and XRaiseMapped() calls and allowing
// the window managers to NOT raise the windows to the top of the stack.
// As we require this to happen, we will now query the os,kernal,desktop
// and install fsp countermeasures when and where necessary.
extern int session_k_maj, session_k_min;  // kernal maj.min.num version
extern bool session_fsp;  // does the session os support focus stealing prevention
extern bool session_fix_fsp; // if a os that does fsp, have we installed countermeasures?
extern int session_desktop;  // what type of user desktop 0=unknown, 1=gnome, 2=kde, 3=...

void query_session_os_kernel_desktop();  // fill the os and kernel versions.
void check_for_fsp();  // quick check of session capabilities.
void fix_user_fps(); // fix files in user account to turn off focus stealing prevention.
void UnisonRaiseTool ( Display*, Window ); // for tool instances.
void UnisonRaiseDialog ( Display*, Window ); // for dialog box instances.


#endif
