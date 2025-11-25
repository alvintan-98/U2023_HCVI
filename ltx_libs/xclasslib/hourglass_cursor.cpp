//   hourglass_cursor.cxx

//  This provides routines to change the cursor type to hourglass
//  type and back to normal type.



// Revision History
//
//  96-11-22    sgorin  Make cursor once
//  95-11-02    jfs     Replaced includes deleted from hourglass_cursor.hxx
//                         while fixing SPR 7726.
//  02-07-95    shm     created



#include <stdio.h>
#include <X11/Xlib.h>
#include <X11/Intrinsic.h>
#include <X11/cursorfont.h>

#include  "include/hourglass.h"
#include  "include/hourglass_mask.h"

static Cursor cursor;

void put_hourglass(Widget widget)
    {
    Display *disp = XtDisplay(widget);
    Window window = XtWindow(widget);

    if (!cursor)
        {
        XColor magenta_def, bviolet_def;

        Colormap colmap = DefaultColormap(disp, XDefaultScreen(disp));

        Pixmap shape = XCreatePixmapFromBitmapData(disp, window,
                                                   hour32_bits,
                                                   hour32_width,hour32_height,
                                                   1,0,1);
        Pixmap mask = XCreatePixmapFromBitmapData(disp, window,
                                                  hour32m_bits,
                                                  hour32m_width,hour32m_height,
                                                  1,0,1);
        XParseColor(disp, colmap, "magenta", &magenta_def);
        XParseColor(disp, colmap, "BlueViolet", &bviolet_def);

        cursor = XCreatePixmapCursor(disp, shape,mask, &magenta_def,
                                     &bviolet_def, hour32_x_hot, hour32_y_hot);
        }

    XDefineCursor(disp, window, cursor);
    }


void take_hourglass(Widget widget)
    {
    XUndefineCursor(XtDisplay(widget), XtWindow(widget));
    }
