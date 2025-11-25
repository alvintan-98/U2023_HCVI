#ifdef CLASS_DOC 
 
NAME
    USE_STS     - class that remembers the last use() error for the pattern 
                  compiler (use_.hxx)  
 
BASE CLASS 
    none

SYNOPSIS 
    USE_STS USE_STS() 
             ~USE_STS()
            VOID        clear() 
            VOID        set (STS &sts) 
            VOID        get_err (STS &sts) 
            BOOL        operator()() 
            TEXT        *msg()

DATA TYPES 
    STS             - status code and error message

DESCRIPTION
    USE_STS is used by PAT_DATA derivations in the pattern compiler to keep 
    track of errors that occur during the use() method.  Since use() cannot 
    be called again to regenerate the error message, the error (if any) is 
    stored in USE_STS each time use is called.  The use_err() method of PAT_DATA 
    is used to retrieve the message.

    use_sts should be cleared at the beginning at each call to use and set if 
    there are any errors encountered in the use.  It should not be cleared in 
    parse() because parse can be called under circumstances where use() will 
    not be called (such as regenerating error messages).

METHODS 
    USE_STS() 
 
        Initializes the error to no error. 

    VOID clear() 
 
        Clears the current error (if any).  Should be called at the beginning 
        of parse() and use()

    VOID set (STS &sts) 
 
        Sets the use status to the specified status

    VOID get_err (STS &sts) 
 
        Returns the bad status in sts.  If there is no current error sts is 
        cleared (set to no error)
     
    BOOL operator()() 
 
        Returns YES if there is a current use sts, NO otherwise (ie, no error in 
        use)

    TEXT *msg() 
 
        Returns the text of the error message or NULL if there is no error

EXAMPLES 
    The following code fragement is an example use() routine.  Assume that 
    'use_sts' is a class variable of type USE_STS

            {  
            use_sts.clear();
            dsp_data.use_vms_fct(dim, sts);  
            if (!sts.ok()) 
                use_sts.set (sts); 
            }


SEE ALSO 
    lman sts

KEYWORDS 
    USE_STS              - use error message status 
 
REVISION HISTORY 
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
   01-Feb-94   judd    Created body (use_sts.cxx) and moved get_err code to 
                       body in order to get around HP compiler problem.
   17-Oct-91   JHP     Created 

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef USE_STSHXX 
#define USE_STSHXX

#include <util/ltx_trans_path.h>
#include "include/sts.hxx" 
 
class USE_STS { 
    STS     *use_sts; 
public: 
    USE_STS() 
                    { 
                    use_sts = (STS *)NULL; 
                    } 
     ~USE_STS() 
                    { 
                    delete (use_sts); 
                    }
    VOID        clear() 
                    { 
                    delete (use_sts); 
                    use_sts = (STS *)NULL; 
                    } 
    VOID        set (STS &sts) 
                    { 
                    delete (use_sts); 
                    use_sts = new STS (sts); 
                    } 
    VOID        get_err (STS &sts); /* Moved code to use_sts.cxx. */
    BOOL        operator()() 
                    { 
                    return (use_sts ? !use_sts->ok() : NO); 
                    } 
    const TEXT  *msg() 
                    { 
                    return (use_sts ? use_sts->msg() : (const TEXT *)NULL); 
                    }
}; 
                    
 
#endif
