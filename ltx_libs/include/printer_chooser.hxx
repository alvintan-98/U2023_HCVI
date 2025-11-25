#ifndef _PRINTER_CHOOSER_HXX_
#define _PRINTER_CHOOSER_HXX_

// Revision History
// 96-11-23    sgorin  Created


#include <util/ltx_trans_path.h>
#include <Xm/Xm.h>

typedef void (*PrinterChosenProc)(void *, char *);


void printer_chooser(Widget parent, XEvent *event, const char *shell_title,
                     PrinterChosenProc print,
                     void *data, Boolean show_options = True);

#endif
