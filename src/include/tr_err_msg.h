/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1988.  all rights reserved.
   Filename : tr_err_msg.h
              included in tr_error_handler.h tr_error_handler.c tr_error.cxx
              tr_error_uti.cxx and tr_error_cb.cxx
              Ivy Chow  9/29/89

   Coding and Maintenance Information:

            A Trillium software engineer uses tr_error_handler() to report his error.  
            The parameters are:
            
            #include "tr_error_handler.h"

            int tr_error_handler(severity,module,error_type,error_string,
                          uxerrno,sccs,lineno,...)
            Severity severity;
            statement_id module;
            err_type error_type;
            char * error_name;
            int uxerrno;    -- UNIX global variable 
            char * sccs;    -- sccs string
            int lineno;
            variable arguments ...  -- can be up to 7 parameters with any type.

            Examples:
            tr_error_handler(ERR_YES_NO,LOAD_DB,ERR_TR,"BADLINE",0,sccs,__LINE__,str);

            Module:
                A programmer uses module to identify where this error comes
                from.  Module is a statement_id type that the programmer will be
                able to find out the source of error easily from the error message.

            Error_type:
                Error_type defines four types of error.  They are UNIX system
                error (in this case, the programmer is required to pass UNIX
                global integer errno as a parameter to error_handler routine),
                RPC error, Trillium software error(ERR_TR), and X11 error. Most of 
                error will be ERR_TR type.

            Error_string:
                Error_string is used as an index by error_handler routine for TR type
                of error.
                Error_handler routine uses it to locate the real error message
                and print the message out.  The real error message is in tr_err_msg.txt
                file.  The format of the error message is:
 
                  !MSGNAME @5@   This is a error message.
                  !BADLINE    The line %s is bad.\nYou should enter a right line

                MSGNAME should be in capital and used in error_string.
                Multiple lines are allowed but constrained to be total
                of 256 bytes.
        
                @5@ means this message is of level 5. If the user's level is higher
                than this number, the message is not displayed, a value of 2 will
                be returned. A user can set the value from 0 to 9 through 
                the error processor.  Only the severity ERR_NO_LOG,ERR_ADVISORY,
                ERR_CONTINUE, and ERR_YES_NO are level sensitive.

            Uxerrno:
                For ERR_UNIX type of error, for example, if malloc failed, type

                tr_error_handler(ERR_FATAL,LOAD_TC,ERR_UNIX,"malloc",errno,sccs,__LINE__);

                Notice that you can use error_string to report which systemcall
                made the error.

            Lineno and sccs:
                sccs and lineno fields provide the programmer a handy way to
                spot which source file and which line produced that error.
                A lineno with -1 value means you don't wish to have lineno printed
                out. Line number field will be blank in this case.

            Return value:
                This routine returns 2,1,0 and -1 according to difference
                situration.  When an unknown severity, unknown error type,
                unknown error string passes in or can't find tr_err_msg.txt,
                a error message will be displayed and the reponse button
                is changed to continue button. software will return -1 after 
                the user pushes the continue button.  It returns 2 when
                the severity is ERR_NO_LOG,ERR_ADVISORY,ERR_CONTINUE or ERR_YES_NO and 
                the user's level is higher than the setup level value in tr_err_msg.txt.
                Usually, this routine returns 1 or 0 according to different
                severity and different buttons the user pushes.

            Severity:
                Following are the list of response types according to the different 
                severity setup.

            ERR_NO_LOG --------- Will be displayed in the message area, but not logged
                             to the errorlog.txt file. It has an advisory display
                             and always return 1.

            ERR_ADVISORY ------- Will be displayed in the message area and logged to the
                             errorlog.txt file. It has an advisory display and 
                             always return 1.
         
            ERR_EVERROR -------- Will be displayed in the status area,message area,logged
                             to errorlog.txt file. It has an error display with
                             red color. There is only one "continue" button,
                             It returns 1 after the user pushes the continue button.

            ERR_CONTINUE ------- Will be displayed in the status area,message area,logged
                             to errorlog.txt file and wait for the user pushing the
                             CONTINUE button, then return 1. It has a warning display.

            ERR_YES_NO --------- Will be displayed in the status area,message area,logged
                              to errorlog.txt file and wait for the user pushing the
                              YES or No button, then return 1 or 0 accordingly.
                              It has a warning display. 

            ERR_SEVERE --------- Will be displayed in the status area,message area,logged
                             to errorlog.txt file and wait for the user pushing the
                             RESET,CONTINUE, or ABORT button, then return 1 when CONTINUE
                             is chosen. RESET will cause a logjump to the program
                             reset point and never return. It has a severe display.

            ERR_XSEVERE -------- Will be displayed in the status area,message area,logged
                             to errorlog.txt file and wait for the user pushing the
                             RESET or ABORT button, then call a longjump to the program reset 
                             point and never return. It has a severe display.

            ERR_FATAL ---------- Will be displayed in the status area,message area,logged
                             to errorlog.txt file and wait for the user pushing the
                             ACK button, then call tr_cleanup(). it has a fatal display. 

            ERR_SILENT_FATAL --- Will not be displayed in the status area,
                             message area, logged to errorlog.txt, then call
                             tr_cleanup().
			     
	    ERR_FORCED_FATAL ---  This severity is created for the ART processes to distinguish
	    		      between FATAL "semaphore" errors and FATAL errors caused due to other 
			      reasons. In all respects this severity is similar to ERR_FATAL.

            All severities except NO_LOG and ADVISORY also have an ABORT button, when
            the user pushes this button, his test program will call tr_cleanup() and
            exit.
    History:
        ic 2/15/90 version 2 : major revision, will not be compatable with
                               version 1.
          07/21/98  RST  Adding ERR_SILENT_FATAL -- for exit the program without
                         showing the message and that the caller will get non zero

 ***************************************************************************************/


#ifndef TR_ERR_MSG_H
#define TR_ERR_MSG_H

#include <ev_error.hxx>

// The contents of this file has been moved to mtplib/error_msg_support.h
// This is so evxa can also use the contents.

#include <mtplib/error_msg_support.h>


#endif
