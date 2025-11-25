/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Primitive: feng (floating to engineering conversion)

	Created: Don Organ, October 5, 1988

	Purpose: Formatting routine to convert a floating point value
		into a engineering notation string. Intended to be used
		to format voltage, timing, current, etc. values for
		output via a printf() function. Provides for optional
		significant digit limiting. This is a general purpose
		routine available to developers of all of Trillium's
		internal software.

	Example: printf("Value=%sV", feng( 0.01234, 0 ) );
		would generate: Value=12.34mV and
		printf("Value=%sV, feng 0.01234, 2 ) );
		would generate: Value=12mV.

	Performance: Measured an average of 630uS per call (1 million calls
		took 10 minutes and 30 seconds on an unloaded Sun4).
		Measurement was an average of 10 different parameter
		combinations repeated 100000 times.

	Bugs:	None known.

	Limitations & Side effects:
		feng() returns a pointer to an internal buffer which contains
		the desired string. feng() maintains several of these
		internal buffers so that the user does not need to copy this
		string before re-calling feng(). However, feng() will re-use
		this buffer after several calls, over-writting the previous
		contents. Therefore it is recommended that you copy this
		string to a separate buffer if you need this string later in
		your program.

	Coding and Maintenance Information:
		This file is in two sections. The top part is the useful
		code. The bottom part is a software diagnostic
		(regression tests) to verify the top half. Normally, this
		file is compiled into a .o which could be ar(1) into a
		library.

		To read the code: start at the function feng() (also, looking
		at the test cases under main() should help you see what it
		is trying to do). From feng() work backwards to its
		subordinate routines (which come before it in the source
		code).

		The algorithm is brute force, after determining which
		engineering unit to use (i.e micro, milli, Kilo, etc.),
		sprintf generates an ASCII string representation of the
		mantissa. This string is then examined and modified on a
		character by character basis to remove non-significant digits
		and trailing 0s (and possibly a trailing decimal point).
		This routine returns a pointer to a string. The string exists
		in memory allocated by this module. To avoid clobbering a
		previous string when this routine is called again, feng()
		maintains a small circular buffer of previous strings. Each
		string will be safe for at least several subsequent calls.
		This allows feng to be used as follows without compilere
		problems:

		printf("%sV %sV %sV", feng(v1,0), feng(v2,0), feng(v3,0) );

		When executing the diagnostic, there is 1 command line option,
		-v indicates verbose mode; all tests are reported, whether they
		pass or fail. Diagnostic message print to stderr. A final
		is printed to stdout.

	History:
		dvo 10/28/88 Fixed bugs and added comments resulting from
			1) code review, 2) running lint and 3) porting to
			the Apollo.
                09/16/93 Modified to build under C++ -Neela

 ***************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include "primitives.h"


/*-------------------------------------------
	Global Data
  -------------------------------------------*/


static const char suffix[] = {
    '<',			       /* e-21 Too small */
    'a',			       /* e-18 Atto */
    'f',			       /* e-15 Femto */
    'p',			       /* e-12 Pico */
    'n',			       /* e-9 Nano */
    'u',			       /* e-6 Micro */
    'm',			       /* e-3 Milli */
    '\0',			       /* e0 No suffix (unity) */
    'K',			       /* e3 Kilo */
    'M',			       /* e6 Mega */
    'G',			       /* e9 Giga */
    'T',			       /* e12 Tera */
    'P',			       /* e15 Peta */
    'E',			       /* e18 Exa */
    '>'				       /* e21 Too big */
};

#define SUFFIX_OFFSET 7		       /* position of e0 in suffix array */
#define MIN_SUFFIX -18		       /* minimum exponent that is in suffix table */
#define MAX_SUFFIX 18
#define OVERWRITE_MESSAGE "feng() buffer overwritten"

#define STR_LNGTH sizeof(OVERWRITE_MESSAGE)	/* maximum length of returned string (do not change below 12) */
#define MIN_VAL	 1e-17		       /* consider values less than this to be 0.0 */
#define NUM_BUFS 20		       /* size of circular buffer */
#define MAX_SIG_DIGITS 20	       /* limit for parameter checking */


static char buffer[NUM_BUFS][STR_LNGTH];	/* circular buffer */
static int buf_ptr = 0;		       /* current buffer being used */


// #ifndef LINUX
// #ifdef FORCE
// /* The MRI compiler doesn't have the isnan function in its library. */
// int isnan(double /*  d   */)
// {
// 	return 0;
// }
// #endif
// #endif

/*-------------------------------------------
	limit_sig_digits()
  -------------------------------------------*/
/* Modify the str, limit to the specified number of
   significant digits. Performs roundoff if necessary.
*/
static void
limit_sig_digits (char*str, int digits)
{
    int ii, kk;
    int found_point = FALSE;	       /* TRUE means "found" the decimal point (am to thr right of it) */
    int round_digit;		       /* value of digit the determines whether or not to round up */

    if (digits) {		       /* zap out extraneous digits (non-significant) */
	int dig_found = 0;	       /* number of significant digits found */

	/* count & step past the significant digits */
	for (ii = dig_found = 0; (ii < strlen (str)) && (dig_found < digits); ii++) {
	    if (isdigit (str[ii]))
		dig_found++;
	    if (str[ii] == '.')
		found_point = TRUE;
	}

	if ((dig_found < digits) || (str[ii] == '\0'))
	    /* string doesn't have enough significant digits */
	    return;		       /* not an error, just don't need to do anything else */

	if (str[ii] == '.') {
	    found_point = TRUE;
	    ii++;
	}

	/* ii now points to the first non-significant digit - will use this */
	/* to determine whether to round up or down */
	round_digit = str[ii] - '0';
	EV_ASSERT3 ((round_digit >= 0) && (round_digit <= 9),
		"feng: limit_sig_digits(%s,%d), illegal round_digit=%d",
		str,digits,round_digit);

	/* Now zap all non-significant digits */
	for (kk = ii; !found_point; kk++) {
	    if ((str[kk] >= '0') && (str[kk] <= '9'))
		str[kk] = '0';
	    if (str[kk] == '.')
		found_point = TRUE;
	    EV_ASSERT4 (kk < MAX_SIG_DIGITS,
		"feng: limit_sig_digits(%s,%d), kk=%d, MAX_SIG_DIGITS=%d",
		str,digits,kk,MAX_SIG_DIGITS);
	}
	str[kk] = '\0';

	/* Now determine if necessary to round up */
	if ((round_digit >= 5) && (round_digit <= 9)) {	/* round up */
	    int jj;		       /* pointer to digit being rounded up */
	    int done = FALSE;	       /* indicates whether rounding operation is complete */

	    for (jj = ii - 1; !done && (jj >= 0); jj--)
		switch (str[jj]) {
		case '.':
		case '-':
		    break;	       /* skip over non-digits */

		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':	       /* increment digits (then we are done) */
		    str[jj] += 1;
		    done = TRUE;
		    break;
		case '9':	       /* round up then carry */
		    str[jj] = '0';
		    /* not done (wrap around to perform carry on next digit) */
		    break;
		default:	       /* why are we here ??? */
		    fprintf (stderr,
			     "(%s %d) Error: str->%s<- str[%d]=%c (%02x)\n", 
			     EV_NS(__FILE__), __LINE__, EV_NS(str), jj, str[jj], str[jj]);
		    done = TRUE;
		    break;
		}		       /* switch */

	    if (!done) {
		/* still need to round up, by adding a		 */
		/* digit such as from 99 to 100 (or 999 to 1K)	 */
		/* Will change first digit from a 0 to a 1 and	 */
		/* move the decimal point 1 place to the right	 */

		int first_zero = 1;

		for (jj = 0; jj < strlen (str); jj++)
		    switch (str[jj]) {
		    case '-':
			break;
		    case '0':
			if (first_zero) {
			    first_zero = 0;
			    str[jj] = '1';
			}
			break;
		    case '.':
			str[jj++] = '0';
			str[jj++] = '.';
			str[jj++] = '\0';
			break;
		    case '9':
			str[jj] = '1';
			break;
		    case '\0':
			str[jj++] = '0';
			str[jj++] = '.';
			str[jj++] = '\0';
			break;
		    default:
			fprintf (stderr,
				 "(%s %d) Error: str[%d]=%c (%02x)\n", 
				 EV_NS(__FILE__), __LINE__, jj, str[jj], str[jj]);
			break;
		    }		       /* switch */
	    }			       /* if !done */
	}			       /* if round up */

    }				       /* if digits */


}				       /* limit_sig_digits */


/*-------------------------------------------
	eng_format()
  -------------------------------------------*/
static void
eng_format (double value, int exponent, int digits, char* bufferstr)
{
    int length;

    EV_ASSERT4 ((digits >= 0) && (digits < MAX_SIG_DIGITS),
	"feng: eng_format(%g,%d,%d), MAX_SIG_DIGITS=%d",
	value,exponent,digits,MAX_SIG_DIGITS);

    sprintf (bufferstr, "%0lf", value);

    if (digits)
	limit_sig_digits (bufferstr, digits);

    /* leave all significant digits (but zap trailing 0s) */
    length = strlen (bufferstr);
    while ((bufferstr[length - 1] == '0') && (length > 1))
	bufferstr[--length] = '\0';
    if (bufferstr[length - 1] == '.')
	bufferstr[--length] = '\0';

    /* Now see if formatting put it into the next */
    /* engineering unit (i.e rounding 999u to 1000u */
    /* should be displayed as 1m)			 */
    if ((strcmp (bufferstr, "1000") == 0) || (strcmp (bufferstr, "-1000") == 0)) {
	if (bufferstr[0] == '-')
	    strcpy (bufferstr, "-1");
	else
	    strcpy (bufferstr, "1");
	exponent += 3;
	length = strlen (bufferstr);
    }

    /* add engineering suffix */
    EV_ASSERT5 ((exponent >= MIN_SUFFIX) && (exponent <= MAX_SUFFIX),
	"feng: eng_format(%g,%d,%d), MIN/MAX_SUFFIX=%d/%d",
	value,exponent,digits,MIN_SUFFIX,MAX_SUFFIX);
    bufferstr[length] = suffix[exponent / 3 + SUFFIX_OFFSET];
    bufferstr[length + 1] = '\0';
}


inline double absoluteValue(double value)
{ return (value > 0.0) ? value : 0.0 - value; }


static EvEngPrefix scaleNumber(double &value)
{
  // This algorithm is obvious, but not very efficient, especially for smaller values
  // (a lot of time is wasted doing floating point comparisons). This should be 
  // recoded with something that examines the floating point format directly.
  
  double absolute_value = absoluteValue(value);

  EvEngPrefix engPrefix;
  
  if (absolute_value >= 1e21)
    engPrefix = EV_DEFAULT_PREFIX;
  else if (absolute_value >= 1e18)
    engPrefix = EV_EXA_PREFIX;
  else if (absolute_value >= 1e15)
    engPrefix = EV_PETA_PREFIX;
  else if (absolute_value >= 1e12)
    engPrefix = EV_TERA_PREFIX;
  else if (absolute_value >= 1e9)
    engPrefix = EV_GIGA_PREFIX;
  else if (absolute_value >= 1e6)
    engPrefix = EV_MEGA_PREFIX;
  else if (absolute_value >= 1e3)
    engPrefix = EV_KILO_PREFIX;
  else if (absolute_value >= 1e0)
    engPrefix = EV_NO_PREFIX;
  else if (absolute_value >= 1e-3)
    engPrefix = EV_MILLI_PREFIX;
  else if (absolute_value >= 1e-6)
    engPrefix = EV_MICRO_PREFIX;
  else if (absolute_value >= 1e-9)
    engPrefix = EV_NANO_PREFIX;
  else if (absolute_value >= 1e-12)
    engPrefix = EV_PICO_PREFIX;
  else if (absolute_value >= 1e-15)
    engPrefix = EV_FEMTO_PREFIX;
  else if (absolute_value >= 1e-18)
    engPrefix = EV_ATTO_PREFIX;
  // note - the old code use to have this case next
  //   else if (absolute_value > MIN_VAL)
  //     eng_format (0.0, 0, sig_digits, ptr);
  // hence it treated anyting that was too small as zero
  // but that is not necessary - when eng_format is called from feng
  // it is going to print 0 anyway for numbers that small and from the new code
  // if we are told to print enough significant digits then we want to see the
  // real value
  else
    engPrefix = EV_NO_PREFIX;


  if (engPrefix != EV_NO_PREFIX)
    value /= pow(10, double(engPrefix));
  
  return engPrefix;
}


const char* testForBadNumber(double real_value)
{
  if ( isnan(real_value) )
    return "NaN";

  if ( real_value == TR_NO_FLOAT )
    return EXPR_NO_VALUE_STRING;

  if ( real_value == TR_AUTO_RANGE )
    return "AUTO";

  if ( real_value == TR_MULTI_FLOAT )
    return "(...)";

  if ( real_value == BAD_FLOAT_NUMBER )
    return EXPR_BAD_VALUE_STRING;

  return NULL;
}


/*-------------------------------------------
	feng()
  -------------------------------------------*/
const char *feng (double real_value, int sig_digits)
{

    // diana, 9/2005 
    // 
    // 1. I moved the error handling that was here and the code below that figured
    // out what suffix to use and scaled the value to common functions that I could
    // call from the new f2eng
    // 
    // 2. I got rid of the asserts that were here...
    // The one for sig_digits is handled here by treating anything outside of the
    // original range as zero (it is really not necessary to check for the max
    // because eng_format never uses sig_digits to increase the number of digits, 
    // it only reduces the number of digits - but I included it just to make sure
    // that a large number wouldn't cause any problems)
    // Also, the check that was being done on buf_ptr is simply not needed
    const char *badValue = testForBadNumber(real_value);
    if (badValue != NULL)
      return badValue;

    if (sig_digits < 0 || sig_digits >= MAX_SIG_DIGITS)
      sig_digits = 0;

    sprintf (buffer[(buf_ptr + 1) % NUM_BUFS], OVERWRITE_MESSAGE);
    char* ptr = buffer[buf_ptr++ % NUM_BUFS];


    double scaled_value = real_value;
    EvEngPrefix engPrefix = scaleNumber(scaled_value);
    if (engPrefix == EV_DEFAULT_PREFIX)
      // in this context this suffix value is used to indicate the number is either
      // too big or too small to be scaled to the suffixes we handle 
      sprintf(ptr, "%e", real_value);
    else
      eng_format (scaled_value, engPrefix, sig_digits, ptr);

    return ptr;
}


/*-------------------------------------------------------------------------------*/
//	                     f2eng()
//
// diana, 9/2005
// This new version of feng
//   1) Handles the sig_digits argument correctly
//      The old version above uses it only to limit the number of significant digits,
//      i.e. it will never use it to produce more digits than the 'f' format default
//   2) Has a new argument so the user can specify the engineering prefix they want
//
// A word about suffix vs prefix...
// In all of the previously existing feng functions in this file, the engineering
// range modifier was called a "suffix" because it is appended to the end of the
// value. But in the bigger picture, it is really a prefix to the engineering
// unit. So the new enum and all the new functions associated with it refer to it as
// a "prefix".
//
/*--------------------------------------------------------------------------------*/
#include "stdlib.h"
#include "EV_StrBase.hxx"

static EV_String f2eng_buffer[NUM_BUFS];	/* circular buffer */
static int f2eng_buf_ptr = 0;		        /* current buffer being used */

char EvEngPrefixToChar(EvEngPrefix engPrefix)
{
  char prefix = '\0';
  if (engPrefix != EV_DEFAULT_PREFIX) {
    if (engPrefix == EV_NO_PREFIX)
      prefix = '=';
    else
      prefix = suffix[engPrefix / 3 + SUFFIX_OFFSET];
  }
  return prefix;
}


EvEngPrefix CharToEvEngPrefix(char prefix)
{
  if (prefix == '=')
    return EV_NO_PREFIX;
  
  int sufIndex = 1;
  for (; suffix[sufIndex] != prefix  &&  suffix[sufIndex] != '>'; sufIndex++);

  if (suffix[sufIndex] == '>')
    return EV_DEFAULT_PREFIX;
  
  return (EvEngPrefix)( (sufIndex - SUFFIX_OFFSET) * 3);
}


int NumberOfEvEngPrefix()
{
  static int numPrefix = 0;

  if (numPrefix == 0) {
    for (; suffix[numPrefix] != '>'; numPrefix++);

    // subtract one so that we do not include the '>'
    numPrefix = numPrefix - 1;
  }
  
  return numPrefix;
}


char GetEvEngPrefix(int pfx)
{
  if (pfx < 0  ||  pfx >= NumberOfEvEngPrefix())
    return '\0';

  // add one so that we do not include the '<' that is at index 0
  char prefix = suffix[pfx + 1];
  if (prefix == '\0')
    return '=';

  return prefix;
}




const char* f2eng(double real_value, int sig_digits, EvEngPrefix user_prefix,
                  EV_String *return_string)
{
    const char *badValue = testForBadNumber(real_value);
    if (badValue != NULL)
      return badValue;

    // there is no sense in printing more significant digits that a double will hold
    // that is 16 - but I'll give them the benefit of the doubt to 20 
    // (this is based on info from Mark D. that the IEEE double precision is the
    // number of digits in 2 to the 53rd which is 9,007,199,254,740,992)
    int MAX_DOUBLE_DIGITS = 20;
    if (sig_digits < 0)
      sig_digits = 0;
    if (sig_digits > MAX_DOUBLE_DIGITS)
      sig_digits = MAX_DOUBLE_DIGITS;

    // use return_string if we were given one, otherwise find next EV_String in
    // circular buffer
    EV_String *bufPtr = return_string;
    if (bufPtr == NULL) {
      bufPtr = &(f2eng_buffer[f2eng_buf_ptr]);
      f2eng_buf_ptr = (f2eng_buf_ptr + 1) % NUM_BUFS;
    }
    EV_String &buf = *bufPtr;

    // scale the value according to the prefix
    double scaled_value = real_value;
    EvEngPrefix engPrefix = user_prefix;
    if (engPrefix == EV_DEFAULT_PREFIX)
      engPrefix = scaleNumber(scaled_value);
    else if (engPrefix != EV_NO_PREFIX)
      scaled_value /= pow(10, double(user_prefix));

    // make sure there are at least enough significant digits to display all the
    // numbers to the left of the decimal point
    int whole_digits = 0;
    if (sig_digits != 0)
    {
        if (scaled_value == 0.0)
            whole_digits = 1;
        else
        {
            // Do these steps separately to avoid rounding
            // differences when running under valgrind.

            float digits = log10(absoluteValue(scaled_value));
            whole_digits = (int)(digits) + 1;

            if (sig_digits < whole_digits)
                sig_digits = whole_digits;
        }
    }
    
    // if we still have the default prefix, then it is because scaleNumber returned
    // it and in that context it means that the number is either too big or too small
    // to be scaled to the prefixes we handle -- using exponential notation for these
    // values is what feng does, so do that here too
    if (engPrefix == EV_DEFAULT_PREFIX)
      buf.sprintf("%e", real_value);
    else {
      int precision = 6;
      if (sig_digits != 0)
        precision = sig_digits - whole_digits;
      buf.sprintf("%.*f", precision, scaled_value);

      // get rid of trailing zeros unless the user specified the sig digits in which
      // case we will assume we should show all the digits requested
      if (sig_digits == 0) {
        int len = buf.length();
        int zeroPos = len;
        for (; zeroPos > 1  &&  buf[zeroPos-1] == '0'; zeroPos--);
        if (zeroPos != len  &&  buf[zeroPos-1] == '.') zeroPos--;
        if (zeroPos != len) buf.removeTail(len-zeroPos);
      }
      
      // add the prefix
      // FIXME - add operator+(char) and then fix this
      // ALSO maybe someone knows how to compute number of digits left of decimal
      char prefix[2];
      prefix[0] = suffix[engPrefix / 3 + SUFFIX_OFFSET];
      prefix[1] = '\0';
      buf += prefix;
      //buf += suffix[engPrefix / 3 + SUFFIX_OFFSET];
    }
    
    return buf.getString();
}

