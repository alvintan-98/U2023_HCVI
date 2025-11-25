//
//                    diagloginfo.cxx 
//  class that holds the contents of the diagnostics log file
//
//          Copyright 1994-5, LTX Corporation, Westwood, MA
//                      All rights reserved.
//
// REVISION HISTORY
//
// 01-04-13    ming    LTXun16359: "execute" state added for util checkers.
// 97-06-05    shm     Changed the default value of dresult to be same as
//                     status and changed printString to print only the result
//                     and not date or time when the result is:"NOT IN LOG FILE
// 97-03-14    shm     Added comments.
// 97-02-04    shm     Copied this into 5.5.
// 96-11-15    shm     Lots of changes due to 5.4 new tif. 


#include <X11/Intrinsic.h>

#include <time.h>
#include "diagloginfo.hxx"


// Define static defaults to store when lines don't contain all info
const char *defaultColor = unknownColor;
const char *defaultStatus= "NOT IN LOG FILE";
const char *defaultTime= "00:00";
const char *defaultDate= "--- 00";



//-h-   DIAG_LOG_INFO::DIAG_LOG_INFO( char *name, char *color, 
//                                               char *status, 
//                                               char *result, 
//                                               int max_hours_in) 
//
//      char *name       - cal or checker name to store
//      char *color      - status color to store
//      char *status     - pass/fail and date/time stamp to store
//      int max_hours_in  - number of hours after which checker is out of date
//
//  Constructor that sets values to those passed in.
//
 DIAG_LOG_INFO::DIAG_LOG_INFO( char *name, const char *color,
                      const char *status, const char *result,
                      int  maxHours)
    {
    // In each case, if NULL passed in store the empty string
    dname = (name ? name : "" );
    dcolor = (*color != '\0' ? color : unknownColor);
    dstatus = (*status != '\0' ? status : defaultStatus);
    ddate = (*status != '\0' ? status : defaultDate);
    dtime = (*status != '\0' ? status : defaultTime); 
    dresult = (*result != '\0' ? result : defaultStatus);
    
    max_hours = maxHours;
    month = day = year = hour = minute = second = 0;
    fails = passes = marginals = halts = executes = 0;
    }

//-h-   DIAG_LOG_INFO::DIAG_LOG_INFO ( char *line, STS &sts)
//
//      char *line  - line to break into name, color, status components
//                    for storage
//      STS &sts    - return status can be:
//           STS_OK_STS - line parsed successfully
//           DIAG_MALFORMED_LINE_ERR - there is a serious error on the line 
//               (there is a file name but it is not followed by white space) 
//           DIAG_BLANK_LINE_ERR - the line consists entirely of blanks and
//               tabs (note that this error may be ignored)
//           DIAG_NO_LINE_ERR - no line was passed
//          
//      In all error cases, a new element is not created.
//
//  This version of the constructor takes a line in the format described in 
//  diagloginfo.hxx (ex:  /ltx/diagnostics/ap_ck.eva P 05-18-94 08:01:00)
//  and breaks it into it's component parts while checking for the errors.
//
 DIAG_LOG_INFO::DIAG_LOG_INFO ( char *line, STS &sts)
    {
    dname = dcolor = dstatus = dtime = ddate = dresult = "";
    month = day = year = hour = minute = second = max_hours = 0;
    fails = passes = marginals = halts = executes = 0;
    
    sts.clear();

    // Make sure a line was passed in
    if (strlen(line) == 0)
        {
        sts.error (DIAG_NO_LINE_ERR, "Blank diag_log line");
        return;
        }

    // Make sure this is not a blank line
    if (!strlen(line))
        {
        sts.error (DIAG_BLANK_LINE_ERR, "Blank diag_log line");
        return;
        }

    // Make sure this is not a line of spaces and tabs
    int i;
    for ( i = 0; i < (int)strlen(line) ; i++ )
        {
        if ( line[i] != ' ' && line[i] != '\t' )
            break;
        }

    if ( i == (int)strlen(line) )
        {
        sts.error (DIAG_BLANK_LINE_ERR, "Blank diag_log line");
        return;
        }

    char pathname[1024];
 
    // find the end of the pathname by finding the first white space
    // character (' ' or '\t'). Begin the line with the first none whitespace
    // character (&line[i] from above)
    strcpy ( pathname, &line[i] );
    char *space = strpbrk (pathname, " \t");
    if ( !space )
        {
        sts.error (DIAG_MALFORMED_LINE_ERR, "Malformed diag_log line: '%s'",
           line);
        return;
        }

    // Terminate the pathname string at the space and save the position for
    // the status field
    *space = '\0';        
    char *status = space + 1;

    // Now get just the leaf name without the full path name or .eva extension
    char *slash = strrchr (pathname, '/');
    // If the name does not contain a slash use the whole name
    if ( !slash )
        slash = pathname;
    else
        slash++; // we want the first character AFTER the slash

    char *dot = strrchr (pathname, '.');
    // If the name does contain a dot terminate the name there
    if ( dot )
        *dot = '\0';

    dname = slash;
    // Now get the P/M/F/H letter, we skip all white space
    while ( *status == ' ' || *status == '\t' )
        status++;

    setResultColor(status);
    while ( *status == ' ' || *status == '\t' )
        status++;    

    convert_time(status);
    
    if (dcolor == "")
        dcolor = defaultColor;

    if (dstatus == "")
        dstatus = defaultStatus;

    if (ddate == "")
        ddate = defaultDate;
    
    if (dtime == "")
        dtime = defaultTime;

    if (dresult == "")
        dresult = defaultStatus;

    return;
    }

//-h-   DIAG_LOG_INFO::~DIAG_LOG_INFO()
//
//  Delete space allocated in the constructors
//
 DIAG_LOG_INFO::~DIAG_LOG_INFO()
    {}

//-h- Boolean DIAG_LOG_INFO::get_summary(char *summary)
//
//   It places the total number of times the program has run, the number of
//   times it passed, the number of times it failed, and the number of times
//   it halted in the "summary" string that was passed as argument.
//   It returns True if the total was greater than zero; otherwise, it
//   returns False.
//
Boolean DIAG_LOG_INFO::get_summary(char *summary)
    {
    char  fullName[1024];
    int total = halts + passes + marginals + fails + executes;
    
    if (total)
        {
        sprintf(fullName, "%s", (const char *)dname);
        
        sprintf(summary, "%-20s %6d %6d %10d %6d %6d %9d\n",
        fullName, total, passes, marginals, fails, halts, executes);
    return True;
    }
    else
    return False;
    }

//-h- VOID DIAG_LOG_INFO::updateResultSummary()
//
//   Updates the value of passes, marginals, halts, or fails member based on the
//   result of the last run.
//
VOID DIAG_LOG_INFO::updateResultSummary()
    {
    if (dresult == "passed")
    passes++;
    else
    if (dresult == "failed")
    fails++;
    else
    if (dresult == "marginal")
    marginals++;
    else
    if (dresult == "halted")
    halts++;
    else
    if (dresult == "executed")
    executes++;

    }



//-h- VOID DIAG_LOG_INFO::setResultColor(char *status)
//
//   Sets the value of dresult and dcolor members based on the status given
//   by the "status" string.
//
VOID DIAG_LOG_INFO::setResultColor(char *status)
    {
    switch ( *status )
        {
        case 'P' :
        case 'p' :
            dcolor = passColor;
            dresult =  "passed";
            break;
        case 'M' :
        case 'm' :
            dcolor = marginalColor;
            dresult = "marginal";
            break;
        case 'F' :
        case 'f' :
            dcolor = failColor;
            dresult = "failed";
            break;
        case 'H' :
        case 'h' :
            dcolor = haltColor;
            dresult = "halted";
            break;
        case 'X' :
        case 'x' :
            dcolor = executeColor;
            dresult = "executed";
            break;
        case 'I' :
        case 'i' :
            dcolor = unknownColor;
            dresult = "NO P/F info";
            break;
        default  :
            dcolor = unknownColor;
            dresult = defaultStatus;
            break;
        }
    }


//-h- DIAG_LOG_INFO& DIAG_LOG_INFO::operator= (const DIAG_LOG_INFO& diag_info)
//
//  Assignes all of the diag_info data member to this instance data members
//
DIAG_LOG_INFO& DIAG_LOG_INFO::operator= (const DIAG_LOG_INFO &diag_info)
    {
    dcolor = diag_info.dcolor;
    dstatus = diag_info.dstatus;
    ddate = diag_info.ddate;
    dtime = diag_info.dtime;
    dresult = diag_info.dresult;
    month = diag_info.month;
    day = diag_info.day;
    year = diag_info.year;
    hour = diag_info.hour;
    minute = diag_info.minute; 
    second = diag_info.second;
    halts = fails = passes = marginals = executes = 0;
    return *this;
    }

//-h- VOID DIAG_LOG_INFO::updateInfo(char *state)
//
//   the state is a string of the following format:
//       status mm-dd-yy  HH:MM:SS
//   where status is one of the following:
//       P, p, H, h, M, m, F, f, I, i
//   After it is parsed, the dresult, dtime, and ddate members
//   will have the following format.
//      dresult { passed, marginal, failed, halted, NO P/F info, UNKNOWN}
//      dtime   HH:MM
//      ddate   mm  dd
//
VOID DIAG_LOG_INFO::updateInfo(char *state)
    {
    char *ptr = strchr(state,' ');
    if (ptr)
    {
        convert_time(ptr++);
        *ptr = '\0';
    }
    //send the first part of the string 
    setResultColor(state);
    set_out_of_date();
    updateResultSummary();
    }




//-h- VOID DIAG_LOG_INFO::printString(char *view, char *text)
//
//  It places the internal data of this instance in the "text" argument,
//  based on the value of "view" (all, date, time, result, date_time,
//  date_result, time_result, or name).
//
VOID DIAG_LOG_INFO::printString(char *view, char *text)
    {
    if (!strcmp(view, "all"))
    {
    if (!strcmp (dresult,defaultStatus))
        sprintf(text, "%s %s", (const char *)dname, (const char *)dresult);
    else
    sprintf(text, "%s %s %s %s", (const char *)dname,
        (const char *)dresult, (const char *)ddate, (const char *)dtime);
    }
    else
    if (!strcmp(view, "date"))
        sprintf(text, "%s %s", (const char *)dname, (const char *)ddate);
    else
    if (!strcmp(view, "time"))
        sprintf(text, "%s %s", (const char *)dname, (const char *)dtime);
    else
    if (!strcmp(view, "result"))
    sprintf(text, "%s %s", (const char *)dname, (const char *)dresult);
    else
    if (!strcmp(view, "date_time"))
        sprintf(text, "%s %s %s", (const char *)dname,(const char *)ddate,
        (const char *)dtime);
    else
    if (!strcmp(view, "date_result"))
        sprintf(text, "%s %s %s", (const char *)dname, (const char *)ddate,
        (const char *)dresult);
    else
    if (!strcmp(view, "time_result"))
        sprintf(text, "%s %s %s", (const char *)dname, (const char *)dtime,
        (const char *)dresult);
    else
    if (!strcmp(view, "name"))
    strcpy(text, dname);
    else
    {
        printf("Not an acceptable option for view, displaying only the program name\n");
        strcpy(text, dname);
        }

    }
      
//-h- int DIAG_LOG_INFO::check_select(char *select)
//
//   It checks to see if the value of dresult member of this instance is
//   the same as the value passed in "select" argument. It returns True
//   if they the same and False otherwise.
//
int DIAG_LOG_INFO::check_select(char *select)
    {
    if (!strcmp (select, "all"))
     return True;
    else
    if (!strcmp (select, "fail_only"))
    {
    if (!strcmp (dresult, "failed"))
        return True;
        else
        return False;
    }
    else
    if (!strcmp (select, "marginal_only"))
    {
    if (!strcmp (dresult, "marginal"))
        return True;
        else
        return False;
    }
    else
    if (!strcmp (select, "pass_only"))
    {
    if (!strcmp (dresult, "passed"))
        return True;
    else
        return False;
    }
    else
    if (!strcmp(select, "out_date"))
    {
    if (!strcmp (dstatus, "out_of_date"))
        return True;
        else
        return False;
        }
    else
    if (!strcmp(select, "halt_only"))
    {
    if (!strcmp (dresult, "halted"))
        return True;
    else
        return False;
    }
    else
    if (!strcmp(select, "execute_only"))
    {
    if (!strcmp (dresult, "executed"))
        return True;
    else
        return False;
    }
    else
        {
    printf ("%s is not an acceptable option for select, program is selected.\n",select);
    return True;
    }
    }   

    
//-h-  char *DIAG_LOG_INFO::convert_time (char *time)
//
//  char *time - time string to be converted, ex: "5-18-94 08:01:00"
//
//  Converts the time passed in to the format:
//       MMM DD HH:MM
//  where MMM is a 3 letter month name, DD is two digit day number, HH is two
//  digit hour number and MM is two digit minute number.
//
VOID DIAG_LOG_INFO::convert_time (char *time)
    {
    char  temp_ddate[1024];
    char  temp_dtime[1024] = "";
    // From the next white space on is the status text
    char *dt = strpbrk (time, " \t");

    // Now that we are not returning status, the above line is taken out and
    // the following if is added
    if (dt)
    {
    //  we skip all white space
    while ( *dt == ' ' || *dt == '\t' )
        dt++;
        // We expect the date/time in the format 'mm-dd-yyyy hh:mm:ss',
    //anything else causes X's to be substituted for values, set initial
    //unreasonable values

    // Text for months
    const char *months[] = { "INV", "JAN", "FEB", "MAR","APR", "MAY", "JUN",
               "JUL", "AUG", "SEP", "OCT", "NOV", "DEC" };

    sscanf( dt, "%2d-%2d-%4d %2d:%2d:%2d",
        &month, &day, &year, &hour, &minute, &second);

    // The 3 character month
    if ( month >= 1 && month <= 12 )
        {
        strcpy (temp_ddate, months[month]);
        }
    else
        {
        strcpy (temp_ddate, "XXX");
        }

    // Separate by a space
    strcat (temp_ddate, " ");
    
    char hold[3];

    // The 2 digit day
    if (day >= 1 && day <= 31 )
        {
        sprintf(hold, "%02d", day);
        strcat (temp_ddate, hold);
        }
    else
        {
        strcat (temp_ddate, "XX");
        }

    ddate = temp_ddate;

    // We don't need the year

    // The two digit hour
    if (hour >= 0 && hour <= 24 )
        {
        sprintf(hold, "%02d", hour);
        strcpy (temp_dtime, hold);
        }
    else
        {
        strcat (temp_dtime, "XX");
        }

        strcat (temp_dtime, ":");

    // The two digit minute
    if (minute >= 0 && minute <= 59 )
        {
        sprintf(hold, "%02d", minute);
        strcat (temp_dtime, hold);
        }
    else
        {
        strcat (temp_dtime, "XX");
        }
        }//end if (dt)

    dtime = temp_dtime;
    
    }

//-h- VOID DIAG_LOG_INFO::set_maxhour(DIAG_LOG_INFO *loginfo)
//
//  Assignes the max_hours member of loginfo to max_hours member of this
//  instance and calls set_out_of_date() to set the dstatus value if the
//  program run has expired.
//
VOID DIAG_LOG_INFO::set_maxhour(DIAG_LOG_INFO *loginfo)
    {
    max_hours = loginfo->max_hours;
    set_out_of_date();
    }



//-h-  VOID DIAG_LOG_INFO::set_out_of_date()
//
//  Calculate whether the result is out of date.
//  Internal data members are set to indicate this state.
//
VOID DIAG_LOG_INFO::set_out_of_date()
    {
    // Only tests that passed can be out of date and only if maxHours
    // is greater than 0
    if ((max_hours <= 0) || strcmp(dresult, "passed") )
       return;

    struct tm time_str;
    //This code needs to be refined before year 2000
    time_str.tm_year       = year - 1900;
    time_str.tm_mon        = month - 1;
    time_str.tm_mday       = day;
    time_str.tm_hour       = hour;
    time_str.tm_min        = minute;
    time_str.tm_sec        = 0; // disregard seconds so don't have to check
    time_str.tm_isdst      = -1;

    time_t runtime = mktime( &time_str);

    time_t now = time (NULL);

    time_t hour_secs = 60 * 60; // number of seconds in an hour

    // If originally passed but more than the allowed amount of time has 
    // elapsed set the color to out of date
    if (!strcmp(dresult, "passed") && ((now - runtime) > hour_secs*max_hours))
        {
    dcolor = outOfDateColor;
    dstatus = "out_of_date";
        }

    }

//-h-  VOID DIAG_LOG_INFO::out_of_date_text()
//
//  Formats a string that contains the program name followed by the number of
//  hours after which it becomes out of date.  If it never becomes out of date
//  the string NEVER is printed
//
char *DIAG_LOG_INFO::out_of_date_text()
    {
    static char buf[1024];
    sprintf(buf, "%32s    %5d hours", (const char *)dname, max_hours);
    return (buf);
    }


// OLD REVISION HISTORY
//
//  15-mar-95   sherryl took out of date calculation out of constructor
//                      made new method
//                      Added set_out_of_date() and out_of_date_text() methods.
//  28-dec-94   sherryl only those that passed can be out of date
//                      (failed stays failed)
//  22-dec-94   sherryl added DIAG_RESULT result to class
//  19-dec-94   sherryl created
