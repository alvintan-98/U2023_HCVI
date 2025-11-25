
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module:  logTool.h

        Created: Mon Aug  9 13:22:26 PDT 1993  Bob Quinn

        Purpose: This is an include file for callbacks-c.cxx and
                 enVisionInit.cxx

        Coding and Maintenance Information:
            See tr_error.doc

        History:
            bq 8/9/93 initial version under motif.
 ***************************************************************************/

#ifndef LOGTOOL_H
#define LOGTOOL_H

#include <X11/Intrinsic.h>

void setup_ltx_logo_bitmap();
void enVisionInit(Widget w, Widget shell, XtAppContext context);
void enVision_print_utility ( Widget parent, Window window_to_print, char* program );
void help_ontool();
void help_index();
void help_version();
void SetIconTitle(Widget w, char *prog_name, int tcid_number, int test_number);

#endif
