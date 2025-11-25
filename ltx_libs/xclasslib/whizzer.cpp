/////////////////////////////////////////////////////////////////

//
// Revision History
//
// 18-Sep-95  dano  Big Bang.
//
/////////////////////////////////////////////////////////////////

#include "include/whizzer.hxx"
#include "xclasslib/whizzer_cursor_bitmap.h"
#include "xclasslib/whizzer_label_bitmap.h"

//-h-    Whizzer::Whizzer(Widget widget)
//
//    'w' is a required widget that is passed to the cursor change
//        routines.  The cursor change will only be in effect in
//        the windows associated with that widget and its children.
//
//    Creating an instance of a Whizzer will not immediately change
//    the mouse cursor.  Before the first call to spinWhizzer(), the
//    cursor will be whatever it normally is.
//

Whizzer::Whizzer(Widget widget, Boolean for_cursor)
    {
    XColor blue_def,white_def;
    Pixmap whizzer_mask;
    Pixel fg, bg;
    int depth;

    w = widget; // Store widget value.
    using_cursor = for_cursor;
    direction = True;
    frame = 0;
    display = XtDisplay(widget);
    while (!(window = XtWindow(widget)))
        widget = XtParent(widget);

    if (using_cursor)
        {
        fg = 1;
        bg = 0;
        depth = 1;
        Colormap colmap = DefaultColormap(display, XDefaultScreen(display));
        XParseColor(display, colmap, "blue", &blue_def);
        XParseColor(display, colmap, "white", &white_def);
        whizzer_mask = XCreatePixmapFromBitmapData(display, window,
                                                   whizzer_mask_bits,
                                                   whizzer_mask_width,
                                                   whizzer_mask_height,
                                                   fg, bg, depth);
        for (int j=0; j<whizzer_cursor_stages; j++)
            {
            Pixmap pixmap1 = XCreatePixmapFromBitmapData(display, window,
                                                        whizzer_cursor_bits[j],
                                                        whizzer_cursor_width,
                                                        whizzer_cursor_height,
                                                        fg, bg, depth);
            cursor[j] = XCreatePixmapCursor(display, pixmap1, whizzer_mask,
                                            &blue_def, &white_def,
                                            whizzer_x_hot, whizzer_y_hot);
            XFreePixmap(display, pixmap1);
            }
        XFreePixmap(display, whizzer_mask);
        }
    else
        {
        XtVaGetValues(w,
                      XmNforeground, &fg,
                      XmNbackground, &bg,
                      XmNdepth, &depth,
                      NULL);

        for (int j=0; j<whizzer_label_stages; j++)
            {
            pixmap[j] = XCreatePixmapFromBitmapData(display, window,
                                                    whizzer_label_bits[j],
                                                    whizzer_label_width,
                                                    whizzer_label_height,
                                                    fg, bg, depth);
            }
        XtVaSetValues(w,
                      XmNlabelPixmap, pixmap[frame],
                      NULL);
        XtVaSetValues(w,
                      XmNlabelType, XmPIXMAP,
                      NULL);

       }
    }

//-h-    Whizzer::~Whizzer()
//
//     Goodbye!
//

Whizzer::~Whizzer()
    {
    int stages = (using_cursor) ? whizzer_cursor_stages : whizzer_label_stages;

    for (int j = 0; j < stages; j++)
        {
        if (using_cursor)
            XFreeCursor(display, cursor[j]);
        else
            XFreePixmap(display, pixmap[j]);
        }
    }

//-h-    void Whizzer::spinWhizzer()
//
//     Calling this function rotates the whizzer by one frame.  Busy
//     applications should call it often enough so the user will not be
//     worried that the application is locked up.  It should also be tied
//     to a real interval and not a timer.  The goal is to have the whizzer
//     frame increments represent some 'minor' interval in the context of
//     what the process is busy doing.  For example, during Cadence compiles,
//     the Debugger calls spinWhizzer() every time it hits a function or
//     procedure call.

void Whizzer::spinWhizzer()
    {
    int stages = (using_cursor) ? whizzer_cursor_stages : whizzer_label_stages;

    if (direction)
        {
        if ((++frame) >= stages)
            frame=0;
        }
    else
        {
        if ((--frame) < 0)
            frame = (stages-1);
        }

    if (using_cursor)
        {
        XDefineCursor(display, window, cursor[frame]);
        XFlush(display);
        }
    else
        {
        XtVaSetValues(w,
                      XmNlabelPixmap, pixmap[frame],
                      NULL);
        XmUpdateDisplay(w); // Update expose events.

        // Now process all configureNotify events for the window.  These are
        // generated when the pixmap is changed.
        XEvent event;
        while (XCheckTypedWindowEvent(display,
                                      window,
                                      ConfigureNotify,
                                      &event))
            XtDispatchEvent(&event);
        }
    }
