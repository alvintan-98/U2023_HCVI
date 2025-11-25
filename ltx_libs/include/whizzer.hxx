// WHIZZER.hxx  -- Facility to give apps a 'busy' cursor

#ifndef WHIZZER_HXX
#define WHIZZER_HXX

#ifdef CLASSDOC

NAME
    Whizzer

BASE CLASS
    None

DESCRIPTION
    Whizzer allows an appliction to change its mouse cursor or a label widget
    to indicate that it is processing data or performing I/O and will not be
    responding to user input.

METHODS

  Whizzer (Widget w, Boolean for_cursor = True)

    'w' is a required widget that is passed to the cursor or label change
        routines.  The cursor change will only be in effect in
        the windows associated with that widget and its children.

    Creating an instance of a Whizzer will not immediately change
    the mouse cursor or label.  Before the first call to spinWhizzer(), the
    cursor or label will be whatever it normally is.

  void spinWhizzer()

    Calling this function rotates the whizzer by one frame.  Busy
    applications should call it often enough so the user will not be
    worried that the application is locked up.  It should also be tied
    to a real interval and not a timer.  The goal is to have the whizzer
    frame increments represent some 'minor' interval in the context of
    what the process is busy doing.  For example, during Cadence compiles,
    the Debugger calls spinWhizzer() every time it hits a function or
    procedure call.

  void reverseWhizzer()

    Calling this function will reverse the direction of whizzer rotation.
    This is to let the user know that a 'major' interval in the context
    of the busy application has been reached. For example, during Cadence
    compiles, the Debugger calls reverseWhizzer() every time it enters a
    new module.

  void killWhizzer()

    This function removes the whizzer cursor and replaces it with whatever
    shape of cursor was there previously.  You may call spinWhizzer() now
    to start the whole process again.

REVISION HISTORY
    18-Sep-95   dano     Big Bang.

#endif // CLASSDOC

#include <Xm/Xm.h>

#define whizzer_cursor_stages 10
#define whizzer_label_stages 20 // 125945 enVision rebranding, 127447

class Whizzer
    {
    Boolean direction;
    Boolean using_cursor;
    Widget w;
    int frame;
    Cursor cursor[whizzer_cursor_stages];
    Pixmap pixmap[whizzer_label_stages];
    Display *display;
    Window window;

public:

    Whizzer(Widget widget, Boolean for_cursor = True);

    ~Whizzer();

    void spinWhizzer();

    void reverseWhizzer()
        { direction = (!direction); }
   };

#endif // WHIZZER_HXX
