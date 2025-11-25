/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	enum_names - Provide routines to convert from enumeration values
		to their name (in string form), and vice versa. These
		routines are supplied for the enumerations in the
		Trillium system software.

	Created: Don Organ, November 30, 1988

	Purpose: Provide for easy usage of the enumerations for user
		and similar software. Allows the enumerations to be
		displayed as their names (which is meaningful) vs.
		as their values (which is not meaningful).

	Example:
		printf("%s", statement_id_to_name ( LEVELS ) );

		char statement_name[80];
		statement_id id;
		scanf("%s", statement_name );
		id = name_to_statement_id( statement_name );

	Performance:
		Not considered critical. Conversions are done by either
		table lookups (fast) or table searches (slow).

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:
		The conversions are table driven, and will work only
		when the enumerations have successive values. These data
		tables must be updated whenever the enumerations are changed.

	History:
		2-16-90 .MED. Removed TR_WRITE_TO_HW, TR_READ_FROM_HW,
				TR_WRITE_B_NC, and TR_READ_B_NC.
		2-22-90 .MED. Removed calls to tr_write_handler and tr_read_handler.
		3-12-90 .MED. Added some primitive RTLS and RTTS calls.
		3-30-90 .MED. Changed CPMU to PMU and ADCU to ADC.
                1-22-91  CEM  Added SUPER_PAT and PATTERN
                9-16-93  Neela Modified for C++ 
  
        Catagories listed below:
        -----------------------
                miscellaneous high-level functions
                run-time language support (rtls) 
                run-time tester support (rtts)
                misc support functions called by rtts functions
                hardware primitives             
                run_time language support/tester support test functions 
                4GL modules

 ***************************************************************************/

#include <stdio.h>

#ifdef __cplusplus
#include <stdarg.h>
#endif

#include <string.h>
#include <assert.h>
#include "primitives.h"
#include "fifo.h"

/*-------------------------------------------
	Global Data
  -------------------------------------------*/



#if !defined (STAND_ALONE)
#endif // !defined (STAND_ALONE)


/**********************************************************************************************/
/*				statement_id                                                  */
/**********************************************************************************************/

/*-------------------------------------------
	statement_ids data table
  -------------------------------------------*/
 /* This data structure supplies certain information for each statement_id. This table will be
	compiled for both the TC and the TPA. The software in the TC and TPA have different needs
	and therefore the data structure may be different for each. This done via SELECT macro #define'd
	below, which picks only the appropriate fields from the source code for compilation.
*/
typedef char* (*select_func_type)(...);


#if !defined (STAND_ALONE)
#if PHASE_EV_LIB
#define SELECT(a,b,c,d,e,f)	{a,b,c},
#endif
#ifdef PHASE_TPA
#define SELECT(a,b,c,d,e,f)	{a,b,e},
#endif
#ifndef SELECT
#define SELECT(a,b,c,d,e,f)	{a,b},
#endif

#else
#define SELECT(a,b,c,d,e,f)	{a,b},
#endif // !defined (STAND_ALONE)

static struct {
    const char *name;
    statement_id id;		       /* to allow verification that the name matches its index */
#if PHASE_EV_LIB
    boolean valid_rtls;			/* flag to identify rtls to Trigger Tool */
#endif
#ifdef TPA
    int (*ptr_to_handler)(void *, fifo_ptr); /* The RPC handler routine. */
#endif
} statement_ids[LAST_ID + 1] = {
#include "select_statements_Stage1_2.h"
};


#if !defined (STAND_ALONE)
/*-------------------------------------------
	is_pattern()
  -------------------------------------------*/

static int
is_pattern(const char *str)
{
    for(;*str != '\0'; str++) {
        if (*str == '*') {
            return(1);
        }
    }
    return(0);
}
#endif

/*-------------------------------------------
	statement_id_to_name()
  -------------------------------------------*/
const char *
statement_id_to_name (statement_id id)
{
    if ((id >= FIRST_ID) && (id <= LAST_ID))
	return (statement_ids[id - FIRST_ID].name);
    else
	return (statement_ids[LAST_ID].name);
}				       /* statement_id_to_name */

/*-------------------------------------------
	name_to_statement_id()
  -------------------------------------------*/
statement_id
name_to_statement_id (const char *name)
{
    int id;
    const char *statement_name = NULL;

    for (id = FIRST_ID; id <= LAST_ID; id++)
    {
        statement_name = statement_ids[id].name;  /* 9-14-93 VG */ 
        if ( statement_name == NULL ) statement_name = ""; 
	if (strcmp (name, statement_name) == 0)
	    return statement_id(id);
    }
    return (FIRST_ID);
}				       /* name_to_statement_id */


#if !defined (STAND_ALONE)

boolean
match_name_to_statement_id ( const char *pattern, statement_id *id)
{
    const char *statement_name = NULL;

    if (is_pattern(pattern)) {
        if (!*id) {
            *id = FIRST_ID;
        }

        for (int ii = int(*id); ii <= LAST_ID; ii++) {
            statement_name = statement_ids[ii].name;  /* 9-14-93 VG */ 
            if ( statement_name == NULL )
               statement_name = ""; 
            if (ev_string_match (pattern, statement_name))
            {
               *id = statement_id(ii); 
               return (TRUE);
            }
        }
	return (FALSE);
    } else {
        *id = name_to_statement_id (pattern);
        return(FALSE);
    }
}                                      /* name_to_statement_id */




/*-------------------------------------------
	statement_id_to_function()
  -------------------------------------------*/
//extern "C" {
char *(*statement_id_to_function (statement_id )) (...)
{
	return NULL;
}				       /* statement_id_to_function */
//}

/*-------------------------------------------
	chk_statement_ids()
  -------------------------------------------*/

static int tested = 0;
int
chk_statement_ids (boolean flag)
{
    int id;
    int fail_cnt = 0;

    if (flag)
	printf ("chk_statement_ids: __FILE__ = %s\n", EV_NS(__FILE__));

    for (id = FIRST_ID; id <= LAST_ID; id++) {
	if (statement_ids[id - FIRST_ID].id != id - FIRST_ID) {
	    fprintf (stderr, "ERROR in chk_statement_ids(%s: %d): statement_id[%d]=%d\n", 
		     EV_NS(__FILE__), __LINE__, (int) (id - FIRST_ID), statement_ids[id - FIRST_ID].id);
	    fail_cnt++;
	}
	tested++;

	if (name_to_statement_id (statement_id_to_name (statement_id(id))) != id) {
	    fprintf (stderr, "ERROR in chk_statement_ids(%s: %d): name_to_statement_id(%s)=%d, id=%d\n", 
		     EV_NS(__FILE__), __LINE__, EV_NS(statement_id_to_name (statement_id(id))), name_to_statement_id (statement_id_to_name (statement_id(id))), statement_id(id));
	    fail_cnt++;
	}
	tested++;
    }				       /* for id */

    return (fail_cnt);

}				       /* chk_statement_ids */

/**********************************************************************************************/
/*				magic number                                                  */
/**********************************************************************************************/

/*-------------------------------------------
	magic_numbers data table
  -------------------------------------------*/
static struct {
    const char *name;
    magic_number magic;
} magic_numbers[] = {

    {"TR_FIRST_MAGIC", TR_FIRST_MAGIC},
    {"TR_FIFO_MAGIC", TR_FIFO_MAGIC},
    {"TR_PACKET_MAGIC", TR_PACKET_MAGIC},
    {"TR_LOG_RTLS_MAGIC", TR_LOG_RTLS_MAGIC},
    {"TR_VERILOG_MAGIC", TR_VERILOG_MAGIC},
    {"TP_REC_T_MAGIC", TP_REC_T_MAGIC},
    {"TPA_CXT_MAGIC", TPA_CXT_MAGIC},
    {"TPA_DPR_MAGIC", TPA_DPR_MAGIC},
    {"EV_SS_HEAD_MAGIC", EV_SS_HEAD_MAGIC},
    {"EV_SB_MAGIC", EV_SB_MAGIC},

    {"TR_LAST_MAGIC", TR_LAST_MAGIC},
    {"Unknown magic number",(magic_number)  -1}
};				       /* magic_numbers */


/*-------------------------------------------
	magic_number_to_name()
  -------------------------------------------*/
const char *
magic_number_to_name (magic_number magic)
{
    if ((magic >= TR_FIRST_MAGIC) && (magic <= TR_LAST_MAGIC))
	return (magic_numbers[magic - TR_FIRST_MAGIC].name);
    else
	return (magic_numbers[TR_LAST_MAGIC + 1].name);
}				       /* magic_number_to_name */

/*-------------------------------------------
	name_to_magic_number()
  -------------------------------------------*/
magic_number
name_to_magic_number (const char *name)
{
    int magic;

    for (magic = TR_FIRST_MAGIC; magic <= TR_LAST_MAGIC; magic++)
	if (strcmp (name, magic_numbers[magic - TR_FIRST_MAGIC].name) == 0)
	    return magic_number(magic);
    return (TR_FIRST_MAGIC);
}				       /* name_to_magic_number */



/*-------------------------------------------
	chk_magic_num()
  -------------------------------------------*/
int
chk_magic_num (boolean flag)
{
    int magic;
    int fail_cnt = 0;

    if (flag)
	printf ("chk_magic_num: __FILE__ = %s\n", EV_NS(__FILE__));


    for (magic = TR_FIRST_MAGIC; magic <= TR_LAST_MAGIC; magic++) {
	if (magic_numbers[magic - TR_FIRST_MAGIC].magic != (magic - TR_FIRST_MAGIC)) {
	    fprintf (stderr, "ERROR in chk_magic_num(%s: %d): magic_numbers[%d]=%d (should be %d)\n", 
	       EV_NS(__FILE__), __LINE__, magic - TR_FIRST_MAGIC, magic_numbers[magic - TR_FIRST_MAGIC].magic, magic_number(magic));
	    fail_cnt++;
	}
	tested++;
	if (name_to_magic_number (magic_number_to_name (magic_number(magic))) != magic) {
	    fprintf (stderr, "ERROR in chk_magic_num(%s: %d): name_to_magic_number(%s)=%d, magic=%d\n", 
		     EV_NS(__FILE__), __LINE__, EV_NS(magic_number_to_name (magic_number(magic))), name_to_magic_number (magic_number_to_name (magic_number(magic))), magic_number(magic));
	    fail_cnt++;
	}
	tested++;
    }				       /* for magic */

    return (fail_cnt);

}				       /* chk_magic_num */

#endif // !defined (STAND_ALONE)

#ifdef TEST
/*************************************************
		Self Tests
 *************************************************/
#include <sys/types.h>
#include <time.h>

/*-------------------------------------------
	Global Data
  -------------------------------------------*/
#define MAX_FAILS 20		       /* stop diagnostics if this many errors have been found */
int verbose;			       /* flag, when set show results of all tests (not just
				          failures) */


/*-------------------------------------------
	main()
  -------------------------------------------*/
/* Controls the testing, prints summary message. */
main (argc, argv)
    int argc;
    char *argv[];

{
    char hostname[80];
    time_t clock;
    int fail_count = 0;		       /* number of failures that have been detected */

    tested = 0;

    /* Generate a header message, identifying everything that should be logged. */
    gethostname (hostname, sizeof (hostname));
    if (hostname == NULL)
	strcpy (hostname, "NULL");

    char tb[32];
    clock = time ((time_t *) 0);
    fprintf (stderr,
	     "\nProgram: %s, Source: %s, Host: %s, Run-time: %s__FILE__: %s\n", 
	     EV_NS(argv[0]), EV_NS(__FILE__), EV_NS(hostname), EV_NS(ctime_r (&clock, tb)), EV_NS(__FILE__));

    fail_count += chk_statement_ids (1);
    fail_count += chk_magic_num (1);

    /* Print out summary (to standard output) */
    if (fail_count)
	printf ("FAILED: %s %s: Failed %d of %d tests.\n", 
		EV_NS(argv[0]), EV_NS(__FILE__), fail_count, tested);
    else
	printf ("\t %s %s: Passed all %d tests.\n", 
		EV_NS(argv[0]), EV_NS(__FILE__), tested);

    return (fail_count);
}				       /* main */


#endif				       /* TEST */

