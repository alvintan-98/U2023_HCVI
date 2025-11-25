// mpad.hxx  -- general purpose X11/Motif message pad

#ifndef MPAD_HXX
#define MPAD_HXX

#ifdef CLASSDOC

NAME
    Mpad

BASE CLASS
    None

DESCRIPTION
    Mpad creates a Message Pad consisting of a main window widget containing
a non-editable, scrollable text widget for use in displaying messages.  The
messages are read from stdin which can be read from a socket or can display
the contents of a specified file.  In the first case  (socket)
all strings written to stdout or stderr are sent to the message pad window.
Strings should terminate in carriage returns.  If not displaying a file,
strings can also be written with Mpad::write described below.

COMPANION PROCESS
    Mpad invokes message_pad, an executable, which creates the message pad
    window.

METHODS

  Mpad (TEXT *title = (TEXT *)"", TEXT *filename = NULL, Boolean bind = True)

    'title' is an optional title for the message pad window (default "")
    'filename' is the name of a file whose contents will be displayed in
               the message pad window (default NULL)
    'bind'  binds stderr and stdout to message_pad input stream if True
            and filename is not NULL (default True)

                                       
  Boolean terminateInput()
    Closes the message pad input stream but does not kill the message_pad.
    Has no effect if reading from a file.
    Returns 'True' if the message pad actually was killed (i.e.
    no longer on screen), 'False' if it is still on the screen.

  Boolean terminate (LCOUNT num)
    Terminates the message pad after closing its input stream, thus removing 
    the window from the screen.  Will not remove the window if greater than
    num strings terminating in newlines  were written to the message_pad.  
    The default for num is 0 meaning that with no argument, any string
    written to the message_pad will prevent killing the window.
    Returns 'True' if the message pad actually was killed (i.e.
    no longer on screen), 'False' if it is still on the screen.
    
  Boolean usingFile()
    Returns True if message_pad is asked to display a file.

  Boolean write (TEXT *format, ...)
    Writes a printf-style string to message_pad.  Returns True if successful
    and False if not. 

  LCOUNT numMessages()
    Returns number of strings written to message_pad with Mpad::write.  Cannot
    count strings written with printf or fprintf (stderr, ) Does not count
    blank lines.  A "string" is a string of bytes ending in a newline. 

  Boolean active()
    Returns True if the message_pad is up and receiving input.

REVISION HISTORY
    26-Oct-94   dano    Added copyArg() function.  Removed stream_id.  Added
                          mpad_pid, old_stderr and old_stdout.
    31-Aug-94   alb     Created.

#endif // CLASSDOC 

#include <Xm/Xm.h>
#include "include/ltx_std.h"

class Mpad
    {
    Boolean using_file;
    LCOUNT nmessages;
    Boolean _active, _streams_redirected; 
    int mpad_pid,  // Store pid of spawned message pad.
        old_stderr, old_stdout; // Save old descriptors.
    TEXT lines_file[MAX_PNAME]; 
    
    void copyArg(char *args[], const char *source, int *count);
    public:

        Mpad (const char *title = "", const char *filename = NULL, Boolean bind = True);

        ~Mpad();

        Boolean usingFile()
            { return using_file; } 

        LCOUNT numMessages()
            { return nmessages; }  

        Boolean active()
            { return _active; }

   };

#endif // MPAD_HXX
