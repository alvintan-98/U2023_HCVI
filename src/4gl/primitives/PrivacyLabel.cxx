#include <Xm/Label.h>
#include <stdlib.h>         // for getenv
#include "primitives.h"
#include "ev_motif_common.hxx"

void MotifCommon::SetPrivacyLabel(Widget w, bool isPrivate)
{
    Pixel bg = 0, fg = 0;
    char bm_file[132];
    Arg args[20];
    int ac = 0;
    Pixmap pix;

    if (isPrivate)
    {
        char *pixfile = (char *)tr_find_file( getenv( "BITMAP_PATH"), (char *)"padlock.bm" ); 
        if (!pixfile)
            return;
        XtVaGetValues ( w, XmNbackground, &bg, XmNforeground, &fg, NULL );
        pix = XmGetPixmap ( XtScreen(w), pixfile, fg, bg );
        
        if ( pix == None )
            return;

        XtMapWidget(w);
        XtVaSetValues(w, XmNwidth, 24, XmNlabelType, XmPIXMAP, XmNlabelPixmap, pix, XmNrecomputeSize, True, NULL);
        XtVaSetValues(w, XmNtopOffset, 6, XmNleftOffset, 3, NULL);
    }
    else
    {
        XtVaSetValues( w, XmNrecomputeSize, False, XmNwidth, 1, NULL);
        XtVaSetValues (w, XmNleftOffset, 0, NULL);
        XtUnmapWidget(w);
        // XtUnmanageChild(w);
    }
    return;
}