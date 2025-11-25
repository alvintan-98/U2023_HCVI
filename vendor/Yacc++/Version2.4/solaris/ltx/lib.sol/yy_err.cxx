
//////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) 1990-2003, Compiler Resources, Inc.
//
//  FILENAME:             yy_err
//
//  FILE DESCRIPTION:     error and error message object support 
//
//  MODIFICATION HISTORY:
//
//   03/16/04    rrvt     Replace external function declarations with include
//                        file ErrorMgmt.hxx.  Modified interface to enVision
//                        error reporting as required.
//  03/25/03	cc	added yy_in_lol_.
//    02/10/00   cc       moved yy_int_val_buf into yy_err_gen_obj.
//    11/29/99   cc	  replaced calls to abort with return of
//			  yy_err_num_abort_.  Some users want the application
//			  to never abort.  Although most of the places where
//			  the code is about to abort are because the system
//			  is about to fall over anyway.  This allows them to
//			  continue in case the system might continue working.
//			  The downside is that if errors and assertions are
//			  both turned off, the system might silently start
//			  doing the wrong thing and trash something.
//    06/14/99   cc	  yy_err_report(-n, ...) doesn't print location,
//			  severity, or error number.  This allows display
//			  expected to have messages that can be translated
//			  but don't look like "errors" otherwise.
//    04/05/94   bz/cc    yy_err_printf(), yy_err_report(), and yy_err_exit()
//                        are no longer friend functions.
//    10/20/93   bz/cc    removed yy_err.tbl inclusion -- it is now passed
//                        into the constructor.  Also, merged syntax assists
//                        into error objects.
//    04/05/93   bz/cc    native C++ rewrite of the error and error message
//                        object.  
//    10/30/92   bz       removed setjmp header.
//    08/07/92   bz       removed macros and #ifdefs in C++ only version.
//    02/08/92   bz       removed yy_err_dmp.
//    03/30/90   bz/cc    coding and review completed.
//
//////////////////////////////////////////////////////////////////////////////

#ifndef yy_err_c_
#define yy_err_c_ 1
#endif /* yy_err_c_ */

#ifndef yy_in_lol_
#define yy_in_lol_ 1
#endif /* yy_in_lol_ */

#include "yy_ansi.h"
#include "yy_err.h"
#include "yy_asrt.h"
#include "yy_stdio.h"
#include "yy_stdlb.h"

// D. Snitily, 3/2000, LTXun09237
#ifdef BUILD_FOR_ENVISION
#include <ErrorMgmt.hxx>
#endif

//////////////////////////////////////////////////////////////////////////////
//
//  STATIC FIELD INITIALIZATIONS:
//
//  yy_err_failsafe    static initialized to NULL to allow the first 
//                     yy_err_gen_obj created to be the "failsafe" 
//                     error object. 
//
//  yy_err_int_val_buf  declared so that it would exist.
//
//////////////////////////////////////////////////////////////////////////////

yy_err_gen_ptr yy_far yy_err_gen_obj::yy_err_failsafe = NULL;

char yy_err_gen_obj::yy_int_val_buf[yy_err_number_string_len_] = "";


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_err_obj::~yy_err_obj()
//
//  This is the destructor for the abstract error object.
//
//////////////////////////////////////////////////////////////////////////////

yy_err_obj::~yy_err_obj()
{
}   // destructor for yy_err_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_err_gen_ptr yy_err_failsafe_obj(void)
//
//  yy_err_failsafe_obj() returns the failsafe error object.  If a failsafe
//  error object doesn't exist, it creates one which discards all errors
//  to be displayed.
//
//////////////////////////////////////////////////////////////////////////////

yy_err_gen_ptr yy_err_failsafe_obj()
{

    if (yy_err_gen_obj::yy_err_failsafe == NULL) {
        yy_err_gen_obj::yy_err_failsafe = new yy_err_gen_obj;
        }

    assert(yy_err_gen_obj::yy_err_failsafe != NULL);

    return(yy_err_gen_obj::yy_err_failsafe);

}   // yy_err_failsafe_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_err_gen_obj::yy_err_gen_obj()
//
//  This is the constructor for the generic error object.
//
//////////////////////////////////////////////////////////////////////////////

yy_err_gen_obj::yy_err_gen_obj(
        yy_errmsg_dflt_ptr    yy_new_err_tbl,
        int                   yy_new_err_tbl_max,
        yy_synamsg_dflt_ptr   yy_new_syna_tbl,
        int                   yy_new_syna_tbl_max
    ) :
    yy_err_max_errors(yy_err_max_errors_),
    yy_err_max_warnings(yy_err_max_warnings_),
    yy_err_min_display(yy_err_min_display_),
    yy_err_min_fail(yy_err_min_fail_),
    yy_err_severity(0),
    yy_err_total_errors(0),
    yy_err_total_warnings(0),
    yy_err_tbl_max(yy_new_err_tbl_max),
    yy_err_syna_tbl_max(yy_new_syna_tbl_max),
    yy_err_syna_assists(yy_true),
    yy_err_syna_prefix(NULL),
    yy_err_tbl(yy_new_err_tbl),
    yy_err_syna_tbl(yy_new_syna_tbl),
    yy_err_loc_stack(new yy_loc_stack_obj)
{

    if (yy_err_failsafe == NULL) {
        yy_err_failsafe = this;
        }

}   // constructor for yy_err_gen_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_err_gen_obj::~yy_err_gen_obj()
//
//  This is the destructor for the generic implementation error object.
//
//  If this is the "failsafe" error object, the failsafe error object is
//  reset to NULL.
//
//  Deletes the location stack associated with this error object.
//
//  Deletes the syntax assist prefix associated with this error object.
//
//////////////////////////////////////////////////////////////////////////////

yy_err_gen_obj::~yy_err_gen_obj()
{

    if (yy_err_failsafe == this) {
        yy_err_failsafe = NULL;
        }

    if (yy_err_loc_stack != NULL) {
        delete yy_err_loc_stack;
        yy_err_loc_stack = NULL;
        }

    if (yy_err_syna_prefix != NULL) {
        delete [] yy_err_syna_prefix;
        yy_err_syna_prefix = NULL;
        }

}   // destructor for yy_err_gen_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_err_exit(void)
//
//  yy_err_exit() displays the summary of how many times yy_err_report()
//  was called for warnings and/or errors and exits after displaying the 
//  summary.  This generic version does not terminate the program.
//
//  yy_err_exit() displays a "special" error summary message, which informs 
//  the user of the number of warnings and errors.  Since this is an 
//  information message and not really an error, the severity of the summary
//  message is not relevant.  However, since the message comes from the
//  error message table, it has one, which we now ignore.  When displaying
//  this message, location information, such as the file name and line number
//  when processing a file, is not displayed.
//
//  After displaying this final message, versions in derived classes should
//  terminate the program.
//
//////////////////////////////////////////////////////////////////////////////

void yy_err_gen_obj::yy_err_exit()    
{
    yy_errmsg_ptr     yy_cur_errmsg;

//  display it
#ifdef BUILD_FOR_ENVISION
if (ErrorMgmt::isOn()) {
#endif

//  lookup the special error message

    yy_cur_errmsg = yy_err_lookup_msg(yy_err_num_exit_msg_);

    if (yy_cur_errmsg != NULL) {
	char yy_total_errors[yy_err_number_string_len_];
	char yy_total_warnings[yy_err_number_string_len_];
	char yy_severity[yy_err_number_string_len_];
	
	yy_err_number_string(yy_total_errors, yy_err_total_errors);
	yy_err_number_string(yy_total_warnings, yy_err_total_warnings);
	yy_err_number_string(yy_severity, yy_err_severity);
	
        yy_err_printf(yy_cur_errmsg -> yy_errmsg_format(), 
            yy_total_errors, yy_total_warnings, yy_severity);
        }

#ifdef BUILD_FOR_ENVISION
}
#endif

//  if the highest severity is less than the min fail threshhold, 
//  do not return it as the program status code.

    if (yy_err_severity < yy_err_min_fail) {
        yy_err_severity = 0;
        }

}   // yy_err_exit


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_err_exit(void)
//
//  yy_err_exit() displays the summary of how many times yy_err_report()
//  was called for warnings and/or errors and exits after displaying the 
//  summary.   This function does not have an error object of its own so 
//  it uses the failsafe error object.
//
//////////////////////////////////////////////////////////////////////////////

void yy_err_exit()    
{

//  if there is a failsafe error object, use it.  Otherwise we have no
//  error information, so give up and do nothing.

    if (yy_err_failsafe_obj() != NULL) {
        yy_err_failsafe_obj() -> yy_err_exit();
        }

}   // yy_err_exit


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_errmsg_ptr yy_err_lookup_msg(yy_err_num)
//
//  yy_err_lookup_msg() is called to retrieve an error message by number
//  in the error message table.  It returns a pointer to the error message
//  which was found or NULL if the error message was not found.      
//
//////////////////////////////////////////////////////////////////////////////

yy_errmsg_ptr yy_err_gen_obj::yy_err_lookup_msg(int yy_err_num)
{
    int         hi, lo, mid;

//  if there is no error table, the search fails

    if (yy_err_tbl == NULL) {
        return(NULL);
        }

//  we use a binary search when looking up messages in the error table

    lo = 0;
    hi = yy_err_tbl_max;
    mid = (lo + hi) >> 1;

    while (lo <= hi) {
        if (yy_err_num < yy_err_tbl[mid].yy_errmsg_number()) hi = mid-1;
        else if (yy_err_tbl[mid].yy_errmsg_number() < yy_err_num) lo = mid+1;
        else break;
        mid = (lo + hi) >> 1;
        }

//  error message out of table range -- return NULL
            
    if (mid < 0 || yy_err_tbl_max < mid) {
        return(NULL);
        }

//  located the error message -- return pointer to it

    if (yy_err_num == yy_err_tbl[mid].yy_errmsg_number()) {
        return(&yy_err_tbl[mid]);
        }

//  error message not within table -- return NULL

    return(NULL);

}   // yy_err_lookup_msg


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_synamsg_ptr yy_err_lookup_syna_msg(yy_syna_num)
//
//  yy_err_lookup_syna_msg() is called to retrieve a syntax assist by number
//  in the synatx assist table.  It returns a pointer to the synax assist
//  which was found or NULL if the syntax assist was not found.      
//
//////////////////////////////////////////////////////////////////////////////

yy_synamsg_ptr yy_err_gen_obj::yy_err_lookup_syna_msg(int yy_syna_num)
{
    int         hi, lo, mid;

//  if there is no syntax assist table, the search fails

    if (yy_err_syna_tbl == NULL) {
        return(NULL);
        }

//  we use a binary search when looking up messages in the syntax assist table

    lo = 0;
    hi = yy_err_syna_tbl_max;
    mid = (lo + hi) >> 1;

    while (lo <= hi) {
        if (yy_syna_num < yy_err_syna_tbl[mid].yy_synamsg_number()) hi = mid-1;
        else if (yy_err_syna_tbl[mid].yy_synamsg_number() < yy_syna_num) lo = mid+1;
        else break;
        mid = (lo + hi) >> 1;
        }

//  error message out of table range -- return NULL
            
    if (mid < 0 || yy_err_syna_tbl_max < mid) {
        return(NULL);
        }

//  located the error message -- return pointer to it

    if (yy_syna_num == yy_err_syna_tbl[mid].yy_synamsg_number()) {
        return(&yy_err_syna_tbl[mid]);
        }

//  error message not within table -- return NULL

    return(NULL);

}   // yy_err_lookup_syna_msg


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_err_pop_location()
//
//  yy_err_pop_location pops the top location object from the stack, unless
//  this would make the stack empty.  The bottom location element on the 
//  stack always remains.  
//
//  Note that yy_err_pop_location() is called from the input object 
//  destructor to keep track of locations within the text being parsed.
//
//////////////////////////////////////////////////////////////////////////////

void yy_err_gen_obj::yy_err_pop_location()
{ 

    yy_err_loc_stack -> yy_loc_stack_pop(); 

}   // yy_err_pop_location

//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_printf(yy_err_fmt, ...)
//
//  yy_err_printf() formats and displays text by sending its arguments onto
//  yy_err_vprintf().   
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_obj::yy_err_printf(
        const char *yy_err_fmt,
        ...
        )
{
    va_list     yy_var_args;
    int         yy_return_value;

//  gather up the variable number of arguments for this format

    va_start(yy_var_args, yy_err_fmt);

//  pass them on for processing

    yy_return_value = yy_err_vprintf(yy_err_fmt, yy_var_args);

//  cleanup variable argument processing

    va_end(yy_var_args);

//  pass along return code -- 0 if nothing was displayed

    return(yy_return_value);

}   // yy_err_printf


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_printf(yy_err_fmt, ...)
//
//  yy_err_printf() formats and displays text by sending its arguments onto
//  yy_err_vprintf().   This function does not have an error object of its 
//  own so it uses the failsafe error object.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_printf(
        const char *yy_err_fmt,
        ...
        )
{
    va_list     yy_var_args;
    int         yy_return_value;

//  gather up the variable number of arguments for this format

    va_start(yy_var_args, yy_err_fmt);

//  if there is a failsafe error object, use it.  Otherwise we have no
//  information on where to display this error so give up and do nothing.

    if (yy_err_failsafe_obj() != NULL) {
        yy_return_value = 
            yy_err_failsafe_obj() -> yy_err_vprintf(yy_err_fmt, yy_var_args);
        }
    else {
        yy_return_value = 0;
        }

//  cleanup variable argument processing

    va_end(yy_var_args);

//  pass along return code -- 0 if nothing was displayed

    return(yy_return_value);

}   // yy_err_printf


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   void yy_err_push_location()
//
//  yy_err_push_location pushes a new location object onto the top of the 
//  stack.
//
//  Note that yy_err_push_location() is called from the input object 
//  destructor to keep track of locations within the text being parsed.
//
//////////////////////////////////////////////////////////////////////////////

void yy_err_gen_obj::yy_err_push_location(yy_loc_ptr yy_loc) 
{

    yy_err_loc_stack -> yy_loc_stack_push(yy_loc); 

}


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_puts(yy_text)
//
//  yy_err_puts() would normally display a string onto the output stream.
//  However in this generic class, no display actually occurs.  This 
//  function is merely a placeholder to be overridden in implementation 
//  classes derived from this generic error class.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_gen_obj::yy_err_puts(
    const char *)
{
    return(0);

}   // yy_err_puts


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_report(yy_err_num, ...)
//
//  yy_err_report() looks up an error message in the error table and then
//  displays it by calling yy_err_vreport().
//
//  Note: in this generic class, no display actually occurs.  The display
//  functions in the generic class perform all the steps up to displaying 
//  the actual text.  They lookup an error message and format the text
//  and then call yy_err_puts() to do the actual display of the error.  
//  The display function yy_err_puts() does nothing in the generic
//  error class.  This class design enables the classes which actually do 
//  display text, to simply override the yy_err_puts() function, but to
//  inherit all other functionality.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_obj::yy_err_report(
    int     yy_err_num,
    ...)
{
    va_list     yy_var_args;
    int         yy_return_value;

//  gather up the variable number of arguments for this format

    va_start(yy_var_args, yy_err_num);

//  pass them on for processing

    yy_return_value = yy_err_vreport(yy_err_num, yy_var_args);

//  cleanup variable argument processing

    va_end(yy_var_args);

//  pass along return code -- 0 if nothing was displayed

    return(yy_return_value);

}   // yy_err_report


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_syntax_assist(yy_syna_num)
//
//  yy_err_syntax_assist() looks up a syntax assist in the synax assist table
//  and then displays it by calling yy_err_puts().
//  
//  Note: in this generic class, no display actually occurs.  The display
//  functions in the generic class perform all the steps up to displaying 
//  the actual text.  They lookup a syntax assist message and format the text
//  and then call yy_err_puts() to do the actual display of the error.  
//  The display function yy_err_puts() does nothing in the generic
//  error class.  This class design enables the classes which actually do 
//  display text, to simply override the yy_err_puts() function, but to
//  inherit all other functionality.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_gen_obj::yy_err_syntax_assist(
    int     yy_syna_num)
{
    yy_synamsg_ptr      yy_cur_synamsg;

//  get the desired syntax assist message

    yy_cur_synamsg = yy_err_lookup_syna_msg(yy_syna_num);

//  if we couldn't get the syntax assist, return a zero (0) to the caller
//  to let them know that no message was displayed

    if (yy_cur_synamsg == NULL) {
	yy_err_report(yy_err_num_no_syna_, yy_err_number_string(yy_syna_num));
        return(0);
        }

//  initialize the syntax assist prefix if not done already

    if (yy_err_syna_prefix == NULL) {
	yy_errmsg_ptr yy_syna_prefix_errmsg;
	yy_syna_prefix_errmsg = yy_err_lookup_msg(yy_err_num_syna_prefix_);
	if (yy_syna_prefix_errmsg == NULL) {
	    yy_err_syna_display_prefix("  -->  ");
	    }
	else {
	    yy_err_syna_display_prefix(
		yy_syna_prefix_errmsg->yy_errmsg_format());
	    }
	}
    
//  if we can't print out the prefix, return a zero (0) to the caller
//  to let them know that no message was displayed

    if ((yy_err_syna_prefix != NULL) &&
	(yy_err_puts(yy_err_syna_prefix) == 0)) {
        return(0);
        }

//  print out the syntax assist itself, returning the result code to the
//  caller to let them know whether a message was displayed or not
    
    return(yy_err_puts(yy_cur_synamsg->yy_synamsg_message()));

}   // yy_err_syntax_assist


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_report(int yy_err_num, ...)
//
//  yy_err_report() looks up an error message in the error table and then
//  displays it by calling yy_err_vreport().   This function does not have 
//  an error object of its own so it uses the failsafe error object.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_report(
    int                 yy_err_num,
    ...)
{
    va_list     yy_var_args;
    int         yy_return_value;

//  gather up the variable number of arguments for this format

    va_start(yy_var_args, yy_err_num);

//  if there is a failsafe error object, use it.  Otherwise we have no
//  information on where to display this error so give up and do nothing.

    if (yy_err_failsafe_obj() != NULL) {
        yy_return_value = 
            yy_err_failsafe_obj() -> yy_err_vreport(yy_err_num, yy_var_args);
        }
    else {
        yy_return_value = 0;
        }

//  cleanup variable argument processing

    va_end(yy_var_args);

//  pass along return code -- 0 if nothing was displayed

    return(yy_return_value);

}   // yy_err_report


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_vprintf(yy_err_fmt, yy_var_args)
//
//  yy_err_vprintf() formats and displays text by passing the formatted
//  text onto yy_err_puts().
//
//  Note: in this generic class, no display actually occurs.  All of the
//  display functions merely perform all of the steps upto displaying the
//  actual text, and for that step call yy_err_puts which does nothing.
//  This allows the classes which actually do display text, to override only
//  the yy_err_puts function.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_gen_obj::yy_err_vprintf(
    const char *yy_err_fmt,
    va_list yy_var_args)
{
// D. Snitily, 3/2000, LTXun09237: send message to envision
#ifdef BUILD_FOR_ENVISION
    if (ErrorMgmt::isOn()) {
      ErrorMgmt::vStore(yy_err_fmt, yy_var_args);
      return 1;
    }
    else
      return 0;
#else

    char        yy_text[yy_err_msg_max_];
    int         yy_return_value;

//  format the text

    yy_return_value = (int)vsprintf(yy_text, yy_err_fmt, yy_var_args);

//  if unsuccessful, leave without displaying

    if (yy_return_value == 0) {
        return(0);
        }

//  display the text

    return(yy_err_puts(yy_text));

#endif

}   // yy_err_vprintf


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_err_vreport(yy_err_num, yy_var_args)
//
//  yy_err_vreport() formats and displays text onto the error output stream
//  given an error number and a va_list as returned from the va_start macro.
//
//////////////////////////////////////////////////////////////////////////////

int yy_err_gen_obj::yy_err_vreport(
    int     yy_err_num,
    va_list yy_var_args)
{
    yy_errmsg_ptr   yy_cur_errmsg;
    yy_errmsg_ptr   yy_severity_errmsg;
    int             yy_return_value, yy_errmsg_severity;

// D. Snitily, 3/2000, LTXun09237: notify envision
#ifdef BUILD_FOR_ENVISION
    yy_return_value = 1;
    if (ErrorMgmt::isOn()) {

    // Don't increment the error count if this is a pseudo-error (an
    // error with a negative error number).
    if (0 <= yy_err_num)
	ErrorMgmt::inc();
#endif
    
//  get the desired error message

    yy_cur_errmsg = yy_err_lookup_msg(yy_err_num);

//  if we couldn't get the error message, return a zero (0) to the caller
//  to let them know that no message was displayed

    if (yy_cur_errmsg == NULL) {
        return(0);
        }

//  determine the severity of the message

    yy_errmsg_severity = yy_cur_errmsg -> yy_errmsg_severity();

//  if we don't need to display the error message because the severity is less
//  than the minimum display value, return a zero (0) to the caller to let 
//  them know that no message was displayed.

    if (yy_errmsg_severity < yy_err_min_display) {
        return(0);
        }

//  don't worry about the severity of pseudo-errors (error messages with
//  negative error numbers) aside from the min-display check above

    if (yy_err_num < 0) {
	}
    
//  the severity message is normally determined by the severity of the error

    else if (1 < yy_errmsg_severity) {

//  if the severity is too high, the severity message is always "fatal error"

        if (yy_err_severity_max_ < yy_errmsg_severity) {
            yy_errmsg_severity = yy_err_severity_max_;
            }

//  if this is the highest severity message displayed, update the global 
//  maximum severity value 

        if (yy_err_severity < yy_errmsg_severity) {
            yy_err_severity = yy_errmsg_severity;
            }

// if maximum number of errors reached, clean up and abort

        ++yy_err_total_errors;

        if (yy_err_total_errors == yy_err_max_errors + 1) {
            yy_err_report(yy_err_num_max_errs_, 
			  yy_err_number_string(yy_err_max_errors));
            yy_err_exit();

	    // D. Snitily, 3/2000, LTXun09237: envision doesn't exit
#ifdef BUILD_FOR_ENVISION
	    return (1);
#else
            yy_abort("yy_err_exit() did not abort the program");
            return(yy_err_num_abort_);
#endif
            }
        }

    else if (yy_errmsg_severity == 1) {

//  if this is the highest severity message displayed, update the global 
//  maximum severity value 

        if (yy_err_severity < yy_errmsg_severity) {
            yy_err_severity = yy_errmsg_severity;
            }

//  if maximum number of warnings reached, clean up and abort

        ++yy_err_total_warnings;
        if (yy_err_total_warnings == yy_err_max_warnings + 1) {
            yy_err_report(yy_err_num_max_warns_, 
			  yy_err_number_string(yy_err_max_warnings));
            yy_err_exit();

	    // D. Snitily, 3/2000, LTXun09237: envision doesn't exit
#ifdef BUILD_FOR_ENVISION
	    return (1);
#else
            yy_abort("yy_err_exit() did not abort the program");
            return(yy_err_num_abort_);
#endif
            }
        }

//  if the severity is too low, the severity message is always "note"

    else {
        yy_errmsg_severity = 0;
        }

//  skip the location and severity output for negative error numbers
//  these are for pseudo-error messages

    if (0 <= yy_err_num) {
	
//  the first part of the error message is obtained from the top location 
//  object on the stack, which knows what to display for the location.  
//  For example, an input file object may display the file name and line 
//  number, but an interactive input object may not display any location.

	if (yy_err_loc_stack != NULL) {
	    if (yy_err_loc_stack -> yy_loc_stack_top() != NULL) {
		yy_err_loc_stack -> yy_loc_stack_top() -> yy_loc_print_self(this);
		}
	    }

//  the second part of the error message is the severity message and error
//  number.  For example, a severity 3 will display "fatal error".  The
//  error severities are given the 1st n negative error message numbers.
//  Thus notes (level 0) become message -1 and severity 5 become message -6.
//  Each error severity is a format used to print the error number.  If the
//  severity does not have a corresponding message, use the array
//  yy_err_severity_msg as a backup source for the format.

	yy_severity_errmsg = yy_err_lookup_msg((-yy_errmsg_severity) - 1);
	
	if (yy_severity_errmsg == NULL) {
	    yy_err_printf(yy_err_severity_msg[yy_errmsg_severity],
			  yy_err_number_string(yy_err_num));
	    }
	else {
	    yy_err_printf(yy_severity_errmsg -> yy_errmsg_format(), 
			  yy_err_number_string(yy_err_num));
	    }
	
	}

//  the last part is the actual error message and the additional arguments 

    yy_return_value = yy_err_vprintf(yy_cur_errmsg -> yy_errmsg_format(), 
        yy_var_args);
    va_end(yy_var_args);

//  "real" error messages get their own line, but pseudo-error messages
//  with negative error numbers don't

    if (0 <= yy_err_num) {
#if !defined(BUILD_FOR_ENVISION)
	// All error messages have a \n at the end of them, hence this results
	// in a blank line which separates the following expected values from
	// the error message.  So... take it out of EnVision for easier reading.
	yy_err_puts("\n");
#endif
	}

//  if we need to immediately exit, do so

    if (yy_err_severity_immed_exit_ <= yy_errmsg_severity) { 
        yy_err_exit();

	// D. Snitily, 3/2000, LTXun09237: envision doesn't exit
#ifdef BUILD_FOR_ENVISION
	return (yy_return_value);
#else
	yy_abort("yy_err_exit() did not abort the program");
	return(yy_err_num_abort_);
#endif
        }

//  if we need to abort, clean up and abort

    if (yy_err_severity_abort_ <= yy_errmsg_severity) {
        yy_err_report(yy_err_num_abort_);     // aborting
        yy_err_exit();
	
	// D. Snitily, 3/2000, LTXun09237: envision doesn't exit
#ifdef BUILD_FOR_ENVISION
	return (yy_return_value);
#else
	yy_abort("yy_err_exit() did not abort the program");
	return(yy_err_num_abort_);
#endif
        }

#ifdef BUILD_FOR_ENVISION
} // closing brace for "if (ErrorMgmt::isOn())"
#endif

//  if we displayed an error message, and didn't exit, return a one (1) to 
//  the caller to let them know that an error was displayed

    return(yy_return_value);

}   // yy_err_vreport


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_errmsg_obj::~yy_errmsg_obj()
//
//  This is the destructor for the abstract error message object.
//
//////////////////////////////////////////////////////////////////////////////

yy_errmsg_obj::~yy_errmsg_obj()
{
}   // destructor for yy_errmsg_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_errmsg_dflt_obj::yy_errmsg_dflt_obj()
//
//  This is the no argument constructor for the default error message object.
//
//////////////////////////////////////////////////////////////////////////////

yy_errmsg_dflt_obj::yy_errmsg_dflt_obj() :
    yy_errmsg_num(0),
    yy_errmsg_sev(0),
    yy_errmsg_fmt(NULL)
{
}   // constructor for yy_errmsg_dflt_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_errmsg_dflt_obj::yy_errmsg_dflt_obj(...)
//
//  This is the constructor for the default implementation error message
//  object whose parameter list corresponds to the fields in the error
//  message object.
//
//////////////////////////////////////////////////////////////////////////////

yy_errmsg_dflt_obj::yy_errmsg_dflt_obj(
        int   yy_new_errmsg_num, 
        int   yy_new_errmsg_sev, 
        const char  *yy_new_errmsg_fmt
    ) :
    yy_errmsg_num(yy_new_errmsg_num),
    yy_errmsg_sev(yy_new_errmsg_sev),
    yy_errmsg_fmt((char *)yy_new_errmsg_fmt)
{
}   // constructor for yy_errmsg_dflt_obj


/////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_errmsg_dflt_obj::~yy_errmsg_dflt_obj()
//
//  This is the destructor for the default implementation error message
//  object.
//
//////////////////////////////////////////////////////////////////////////////

yy_errmsg_dflt_obj::~yy_errmsg_dflt_obj()
{
}   // destructor for yy_errmsg_dflt_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   const char *yy_errmsg_format()
//
//  yy_errmsg_format is called to get the format of an error message. 
//  This format is used with the variable arguments to yy_err_report to 
//  display the actual text of the error message.
//
//////////////////////////////////////////////////////////////////////////////

const char *yy_errmsg_dflt_obj::yy_errmsg_format() const
{

    return(yy_errmsg_fmt); 

}   // yy_errmsg_format


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   int yy_errmsg_severity()
//
//  yy_errmsg_severity is called to get the severity of an error message. 
//
//////////////////////////////////////////////////////////////////////////////

int yy_errmsg_dflt_obj::yy_errmsg_severity() const
{

    return(yy_errmsg_sev); 

}   // yy_errmsg_severity


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_synamsg_obj::~yy_synamsg_obj()
//
//  This is the destructor for the abstract syntax assist message object.
//
//////////////////////////////////////////////////////////////////////////////

yy_synamsg_obj::~yy_synamsg_obj()
{
}   // destructor for yy_synamsg_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_synamsg_dflt_obj::yy_synamsg_dflt_obj()
//
//  This is the no argument constructor for the default syntax assist object.
//
//////////////////////////////////////////////////////////////////////////////

yy_synamsg_dflt_obj::yy_synamsg_dflt_obj() :
    yy_synamsg_num(0),
    yy_synamsg_msg(NULL)
{
}   // constructor for yy_synamsg_dflt_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_synamsg_dflt_obj::yy_synamsg_dflt_obj(...)
//
//  This is the constructor for the default implementation syntax assist
//  object whose parameter list corresponds to the fields in the error
//  message object.
//
//////////////////////////////////////////////////////////////////////////////

yy_synamsg_dflt_obj::yy_synamsg_dflt_obj(
        int   yy_new_synamsg_num, 
        const char  *yy_new_synamsg_msg
    ) :
    yy_synamsg_num(yy_new_synamsg_num),
    yy_synamsg_msg((char *)yy_new_synamsg_msg)
{
}   // constructor for yy_synamsg_dflt_obj


/////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   yy_synamsg_dflt_obj::~yy_synamsg_dflt_obj()
//
//  This is the destructor for the default implementation syntax assist
//  object.
//
//////////////////////////////////////////////////////////////////////////////

yy_synamsg_dflt_obj::~yy_synamsg_dflt_obj()
{
}   // destructor for yy_synamsg_dflt_obj


//////////////////////////////////////////////////////////////////////////////
//
//  FUNCTION:   const char *yy_synamsg_message()
//
//  yy_synamsg_message  is called to get the message of a syntax assist. 
//  This message is the actual text of the syntax assist.  It is not further
//  processed.
//
//////////////////////////////////////////////////////////////////////////////

const char *yy_synamsg_dflt_obj::yy_synamsg_message() const
{

    return(yy_synamsg_msg); 

}   // yy_synamsg_message


