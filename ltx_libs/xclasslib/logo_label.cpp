//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Steve Gorin
// logo_label.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <logo_label.hxx>
#include <logo.bm>


Widget logoLabel(Widget parent)
{
    Pixel bg, fg;

    Display *display = XtDisplay(parent);
    unsigned int depth = DefaultDepthOfScreen(XtScreen(parent));
    XtVaGetValues(parent,
                  XmNbackground, &bg,
                  XmNforeground, &fg,
                  NULL );
    Pixmap pixmap = XCreatePixmapFromBitmapData(display,
                                                DefaultRootWindow(display),
                                                logo_bits,
                                                logo_width,
                                                logo_height,
                                                fg,
                                                bg,
                                                depth);

    Widget label = XtVaCreateManagedWidget("LogoLabel",
                                           xmLabelWidgetClass, parent,
                                           XmNlabelType, XmPIXMAP,
                                           XmNlabelPixmap, pixmap,
                                           NULL);
    return label;
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

