// mpad.cxx -- a general purpose X11/Motif message pad described in
//             include/mpad.hxx



/* Revision History
 *  96-10-11    tomb    Resolve APOLLO-specific compiler warning message.
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 *  96-04-04    inna    SPR 8587 - fixed compiler's warning message.
 *  95-11-02    jfs     Fixed unused variable warning for SPR 7726.
 *  10-Nov-94   dano    Fixed bug I saw in code.
 *  26-Oct-94   dano    Changed spawn mechanism from popen() to fork() and
 *                          exec().  Added provisions for saving the original
 *                          stdout and stderr before redirection so they can
 *                          be restored when mpad dies.  Changed pid_file to
 *                          lines_file as pid is no longer written there (we
 *                          don't need to read it not, either).
 *  21-Sep-94   alb     Mpad::terminate - fixed problem when nothing written
 *                      to message pad.
 *  31-Aug-94   alb     Created
 */


#include <stdio.h> 
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h> 
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <X11/Intrinsic.h>
#include "include/mpad.hxx" 
#include "include/filename.hxx"

#define MAXARGS 15 // Arbitrary maximum arguments.

/*-h-    Mpad (title, bind, filename)
 *      TEXT *title     -- title of message pad window (optional: can be NULL)
 *      Boolean bind    -- binds stdout and stderr to message_pad input stream
 *                         if True (default True).
 *      TEXT *filename  -- file to read into message pad (optional: default NULL)
 *      STS &sts        -- Status return.
 *  Launches a message pad and if filename is non-NULL and not the empty string, 
 *  displays the contents of the named file in the message pad window.  If the
 *  filename is the empty string, connects to message pad via a pipe.
 *  Otherwise, creates a pipe to message pad. If 
 */

Mpad::Mpad (const char *title, const char *filename, Boolean bind)
    {  
    int mpad_pipe[2];
    char *args[MAXARGS] = { (char *) "message_pad", (char *)0 };
    int arg_count=1;
//    FILENAME fn;
    char file[MAX_PNAME];
            
    if (bind)
        setbuf(stdout, NULL);  // Eliminate buffering of stdout.
    
// using_file, nmessages, total_bytes, write_bytes, _active are members

    using_file = False;
    nmessages = 0; 
    _active = False;
    _streams_redirected=False;
    
    copyArg(args, "-title", &arg_count);
    
    if (title && *title)
        copyArg(args, title, &arg_count);
    else
        copyArg(args, "message_pad", &arg_count);

    if (filename && *filename) 
        {
        copyArg(args, "-f", &arg_count);
        copyArg(args, filename, &arg_count);
        using_file = True;
        }   
            
    // create temp file name
    strcpy (lines_file, "/tmp/MpadXXXXXX");
    mkstemp(lines_file);
    unlink(lines_file);

    copyArg(args, "-s", &arg_count);
    copyArg(args, lines_file, &arg_count);

    STS sts;
    uicFile("message_pad", file, sts);
    if (!sts.ok())
        return;
    
    pipe(mpad_pipe);

    switch (mpad_pid=fork())
        { 
        case -1:                               // Error
            sts.error(UNIX_STS, "Forking child in Mpad::Mpad."); 
            return;
            // break;
        case 0:                                 // Child
            close(mpad_pipe[1]);  // Close the write end of the pipe.
            close(STDIN_FILENO);      // Close stdin. 
            dup(mpad_pipe[0]);  // Set stdin to read end of pipe.

            execv(file, args);
            exit(1);  // Only if error 'exec'ing, child should die.
            //break;
        default:
            close(mpad_pipe[0]);  // Close the read end of the pipe.
            break;
        }
    
    _active = True;

    if (!using_file && bind)
        {
        old_stderr=dup(STDERR_FILENO);
        close(STDERR_FILENO);
        dup(mpad_pipe[1]);  // Set stderr to write end of pipe.
        old_stdout=dup(STDOUT_FILENO);
        close(STDOUT_FILENO);
        dup(mpad_pipe[1]);  // Set stdout to write end of pipe.
        _streams_redirected=True;
        }

    }
    

Mpad::~Mpad()
    { 
    FILENAME fn;
    fn = lines_file;
    if (fn.exists())
        {
        STS sts;
        fn.delf(sts);
        }
    } 
    
void Mpad::copyArg (char *args[], const char *source, int *count)
    { 

    if ((args[*count] = (char *)malloc(strlen(source)+1)) == NULL)
        exit(1);
    
    strcpy(args[*count],source);

    (*count)++;

    args[*count]=(char *)0;
    }
