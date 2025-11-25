#ifndef HELP_HXX
#define HELP_HXX

#include "X11/Intrinsic.h"

extern void about_this_tester();
extern void release_memory_for_about_this_tester();

extern void check_tester_config(Widget parent, XEvent* event);
extern void release_memory_for_check_tester_config();

extern void ShowHelpFile(Widget parent, const char *help_file, XEvent * event);

extern const char* selected_tester;

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

