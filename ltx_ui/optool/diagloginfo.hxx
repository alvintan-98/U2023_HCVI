#ifndef DIAGLOGINFO_HXX
#define DIAGLOGINFO_HXX

// diaglist.hxx -   class that holds the contents of the diagnostics log file
//
//          Copyright 1994-5, LTX Corporation, Westwood, MA
//                      All rights reserved.
//

#include "X11/Intrinsic.h"

#ifdef CLASS_DOC
NAME 
    DIAG_LOG_INFO - class that contains log info for one cal/ck program


SYNOPSIS
     DIAG_LOG_INFO () 
     DIAG_LOG_INFO (char *name, char *color, char *status,
                DIAG_RESULT result) ;
     DIAG_LOG_INFO (char *line, STS & ) ;
    virtual  ~DIAG_LOG_INFO ();
    DIAG_LOG_INFO& operator= (const DIAG_LOG_INFO& diag_info);
    const char *get_color (); 
    const char *get_status();
    const char *get_name();
    const char *get_time();
    const char *get_date();
    const char *get_result();
    void        clear_results();
    int         cmpResult(char *res);
    int         cmp (char *diag_name);
    int         cmp(DIAG_LOG_INFO *diag_log);
    void        set_maxhour(DIAG_LOG_INFO *loginfo);    
    int         get_maxhour();    
    Boolean     get_summary(char *summary);
    void        print ();    
    void        printString(char *view, char *text); 
    void        set_out_of_date ();
    char       *out_of_date_text();
    int         check_select(char *select);
    void        setState();
    void        updateInfo(char *state);

DESCRIPTION
    Class that holds the information found in each line of the diagnostics
    log file, typically
                       /ltx/testers/<tester>/user_data/diag_log_<h>
    (where <h> is head number).
    For example:
                /ltx/testers/mutt/user_data/diag_log_1
  
METHODS
     DIAG_LOG_INFO () 
        Initializes all members to NULL;

     DIAG_LOG_INFO ( char *name, char *color,
                char *status, char *result,
                int maxHours) ;
        Intializes  members to what you pass in.

     DIAG_LOG_INFO (char *line, STS & ) ;
        This is a "massive" constructor in that it takes a raw line and parses
    it to get the component parts (name, color, status).  The format of
    the line should be:

                name S mm-dd-yyyy hh:mm:ss
  
        Where:
           -name is the full pathname of the cal or checker
               -S is a letter indicating the status:
                   P - pass
                   M - marginal
                   F - fail
                   H - halted
                   U - unknown (any letter other than P,F or H is considered U)
               - mm-dd-yyyy is the date in Month-Day-Year format
               - hh:mm:ss   is the time in Hour:Minute:Second format
            
        As an example:
                /ltx/diagnostics/ap_ck.vti  P  12-06-1994  11:13:58
                /ltx/diagnostics/dps_ck.vti  P  12-06-1994  11:17:23
                /ltx/diagnostics/ms_ck.vti  F  12-06-1994  11:17:23
                /ltx/diagnostics/tmu_ck.vti  H  12-06-1994  11:17:23
                /ltx/diagnostics/tmu_cal.vti  U  12-06-1994  11:17:23

        The STS status will be bad ONLY if the line was malformed, blank lines
    are not considered errors.  In the case of a bad status the
    DIAG_LOG_INFO element should be deleted immediately, as it is
    worthless.
        
     ~DIAG_LOG_INFO ();
        Deletes all allocated space.

    DIAG_LOG_INFO& operator= (const DIAG_LOG_INFO& diag_info);
        Assignes all of the diag_info data member to this
        instance data members
    
    const char       *get_color () 
        Returns the assigned color.
        This never returns NULL, the default unknownColor (white)
    may be returned.

    const char       *get_status () 
        Returns the assigned status string. This is maily used to find out
    whether the checker run is out of date or not.
        This never returns NULL, an empty string may be returned.

    const char       *get_name () 
        Returns the assigned checker name.
        This never returns NULL, an empty string may be returned.

    const char       *get_date()
        Returns the date of the last run. Date does not include the year.
        This never returns NULL, an empty string may be returned.   

    const char       *get_time()
        Returns the time of the last run. Time does not include the seconds.
    This never returns NULL, an empty string may be returned.

    const char       *get_result()      
    Returns the result of the last run. The result value may be one of,
    passed, failed, halted, No P/F info, or UNKNOWN. If the checker does
    not have a checker_result mode variable, then the result will be
    "NO P/F INFO". If the value of checker_result mode variable was 
    none of P, F, or H, then the result value will be UNKOWN.

    void        clear_results();
        Sets all the internal summary variables to zero.

    int         cmpResult(char *res);
        Compares the dresult member with res. Returns 0 if they are the same,
    and nonzero otherwise.

    int         cmp (char *diag_name);
        Compares the argument (diag_name) with the name of this instance.
    Returns 0 if the names are the same, and non-zero otherwise.
    
    int         cmp(DIAG_LOG_INFO *diag_log);
        Compares the name of the instance passed as argument (diag_log) with
    this instance name. Returns 0 if the names are the same, and non-zero
    otherwise.

    void        set_maxhour(DIAG_LOG_INFO *loginfo);
        Assignes the max_hours member of loginfo to max_hours member of this
    instance.

    Boolean     get_summary(char *summary);
        It places the total number of times the program has run, the number of
    times it passed, the number of times it failed, and the number of times
    it halted in the "summary" string that was passed as argument.
    It returns True if the total was greater than zero; otherwise, it
    returns False.

    void        print ();
        Prints all the information about this instance to stdout. 

    void        printString(char *view, char *text);
        It places the internal data of this instance in the "text" argument,
    based on the value of "view" (all, date, time, result, date_time,
    date_result, time_result, or name).
    
    void        set_out_of_date(int maxHours)
        Calculate whether the result is out of date.  Internal data members
    are set to indicate this state.

    char        *out_of_date_text();
        Returns a pointer to a text string in the format:
            checker_name    NN hours
        where NN is the number of hours after which the checker is out of date.
        The string is kept in a static buffer and will change each time this
    is called.

    int         check_select(char *select);
        It checks to see if the value of dresult member of this instance is
    the same as the value passed in "select" argument. It returns True
    if they the same and False otherwise.

    void        setState();
        It resets all the members to their default (or zero) values.

    void        updateInfo(char *state);
        It parses the "state" argument and sets soem of the internal members.
        The format of the "state" string is as follows:
               status  mm-dd-yy  HH:MM:SS
        where status is one of the following:
               P, p, H, h, M, m, F, f, I, i
        When parsing is done, the dresult, dtime, and ddate members
        will have the following format.
               dresult { passed, marginal, failed, halted, NO P/F info, UNKNOWN}
               dtime   HH:MM
               ddate   mm  dd
           

static METHODS:
    
    char        *convert_time (char *status);
        Converts the time string passed in to the format:
                 MMM DD HH:MM
        where MMM is a 3 letter month name, DD is two digit day number,
    HH is two digit hour number and MM is two digit minute number.
        For instance: '03-12-97 08:01:00' to 'MAY 18 08:01'.

    void        updateResultSummary(); 
        Updates the value of passes, marginals, halts, or fails member
    based on the result of the last run.

    void        setResultColor(char *status);
        Sets the value of dresult and dcolor members based on the status given
    by the "status" string.

    
ERROR CODES
    
    DIAG_MALFORMED_LINE_ERR - there is a serious error on the line (there is 
               a file name but it is not followed by white space) 
    DIAG_BLANK_LINE_ERR - the line consists entirely of blanks and tabs (note 
               that this error may be ignored)
    DIAG_NO_LINE_ERR - no line was passed



REVISION HISTORY
    
    97-03-14    shm     Updated the documentation.  
    97-02-04    shm     Copied this into 5.5. So 5.4 version actually did not change.
    96-11-15    shm     This class was drastically changed in 5.4.  
    15-mar-95   sherryl Took out of date calculation out of constructor made new method
                        Added set_out_of_date() and out_of_date_text() methods.
    22-dec-94   sherryl added DIAG_RESULT result to class
    19-dec-94   sherryl created

#endif
        
#include "classlib/hstring.hxx"
        
// Internal Error Codes
const LWORD DIAG_MALFORMED_LINE_ERR = 1;
const LWORD DIAG_BLANK_LINE_ERR = 2;
const LWORD DIAG_NO_LINE_ERR = 3;

#define passColor "green"
#define marginalColor "yellow"
#define failColor "red"
#define haltColor "LightBlue"
#define outOfDateColor "yellow"
#define executeColor "gray"
#define unknownColor "white"

// These must match the values set in the Cadence checker_stdf.mod module
//
#define CHECKER_PASS 1      // corresponds to sw_bin # 1
#define CHECKER_EXEC 2      // corresponds to sw_bin # 2
#define CHECKER_MARGINAL 3  // corresponds to sw_bin # 3
#define CHECKER_FAIL 10     // corresponds to sw_bin # 10
#define CHECKER_HALT 0      // corresponds to sw_bin # 0
#define CHECKER_ALARM 5     // corresponds to sw_bin # 5, treated as Fail

class DIAG_LOG_INFO
    {
  private:
    HString dname;
    HString dcolor;
    HString dstatus;
    HString ddate;
    HString dtime;
    HString dresult;
    int month;
    int day;
    int year;
    int hour;
    int minute;
    int second;
    int max_hours;
    int halts;
    int passes;
    int marginals;
    int fails;
    int executes;    

    void   convert_time (char *status);
    void   updateResultSummary();
    void   setResultColor(char *status);
    
        
  public:
     DIAG_LOG_INFO (char *name, const char *color, const char *status,
                   const char *result, int maxHours = 0);
     DIAG_LOG_INFO (char *line, STS & );

     ~DIAG_LOG_INFO ();

    DIAG_LOG_INFO& operator= (const DIAG_LOG_INFO&);
    
    const char       *get_color()          { return dcolor; }
    const char       *get_status()         { return dstatus; }
    const char       *get_name()           { return dname; }
    const char       *get_date()           { return ddate; }
    const char       *get_time()           { return dtime; }
    const char       *get_result()         { return dresult; }
    void        clear_results()            { passes = marginals = fails = halts = executes = 0;}
    int         cmpResult(char *res)       { return ( strcmp (dresult, res)); }
    int         cmp(char *diag_name)
                    { return ( strcmp (diag_name, dname) ); }
    int         cmp(DIAG_LOG_INFO *diag_log)
                    { return ( strcmp (diag_log->dname, dname) ); }
    
    void        set_maxhour(DIAG_LOG_INFO *loginfo);    
    Boolean     get_summary(char *summary);
    void        printString(char *view, char *text); 
    void        set_out_of_date ();
    char       *out_of_date_text();
    int         check_select(char *select);
    void        updateInfo(char *state);
    };

#endif

// end of file
