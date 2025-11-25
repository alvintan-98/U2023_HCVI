#ifndef WIDGET_H
#define WIDGET_H

#include <Xm/Xm.h>

#define DefineArgs(size)     Arg args[size]; int n = 0;
#define NoArgs()             n = 0;
#define FrstArg(name, value) { n = 0; XtSetArg (args[n], name, (value)); n++; }
#define NextArg(name, value) { XtSetArg (args[n], name, (value)); n++; }
#define SetArg(name, value)  { XtSetArg (args[n], name, (value)); n++; }
#define SetValues(name)      { XtSetValues (name, args, n); }
#define GetValues(name)      { XtGetValues (name, args, n); }

void get_position (Widget w, XEvent * event);

#endif /* WIDGET_H */
