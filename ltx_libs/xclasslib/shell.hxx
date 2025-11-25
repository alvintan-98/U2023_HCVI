#ifndef SHELL_HXX
#define SHELL_HXX

#include <Xm/Xm.h>

// shell size control codes
const int ShellMinWidth  = (1<<0);
const int ShellMaxWidth  = (1<<1);
const int ShellMinHeight = (1<<2);
const int ShellMaxHeight = (1<<3);

/**
 * Prevent the top level window from being resized in the
 * dimensions specified by control_code.
 * 
 * ShellMinWidth  do not allow the shell be made narrower
 *                than its current width
 * 
 * 
 * ShellMaxWidth  do not allow the shell to be made wider
 *                than its current size
 * 
 * ShellMinHeight  do not allow the shell to be made shorter
 *                 than its current height
 * 
 * ShellMaxHeight  do not allow the shell to be made taller
 *                 than its current height
 * 
 * @param w   Target widget.  Routine will traverse widget
 *            heirarchy until the top level window is found
 * 
 * @param control_code   Specifies dimensions in which to
 *                       constrain the window.   Codes may be
 *                       OR'd together to achive the desired
 *                       effect.
 */
void constrainShellSize(Widget w, int control_code);
Widget CreateDialogShell(Widget parent, XEvent * event, const char *shell_title);


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

