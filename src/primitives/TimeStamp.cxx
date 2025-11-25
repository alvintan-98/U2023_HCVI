/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: TimeStamp.cxx -  A class to help with performance analysis

	Created: Don Organ  July 29, 1992

 ***************************************************************************/


#include <sys/time.h>
#include <sys/resource.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pwd.h>
#include <TimeStamp.hxx>
#include <TestProg.hxx>
#include <errno.h>

/*  Static member initialization for C++3.0  Neela  */
rusage ev_TimeStamp::rusage_struct = {{0}};

#define TIME_STAMP_TABLE_SIZE 10000

extern "C" int getpagesize (void);

inline const char *
Indent (int indent)
{
    return BaseSymbol::Indent (indent);

};				       /* Indent() */


/***************************************************************************
			ev_TimeStamp
 ***************************************************************************/


/*-------------------------------------------
	ev_TimeStamp::ev_TimeStamp()
  -------------------------------------------*/
ev_TimeStamp::
ev_TimeStamp ():
file_name (NULL),
description (NULL),
line (0),
indent (-1),
system_time (0.0),
interval_time (0.0)
{
};				       /* ev_TimeStamp constructor */

/*-------------------------------------------
	ev_TimeStamp::ev_TimeStamp()
  -------------------------------------------*/
ev_TimeStamp::
ev_TimeStamp (const char *subroutine_name, const char *file, int line_num):
file_name (file),
description (subroutine_name),
line (line_num),
indent (nest_level),
system_time (ev_GetTime ()),
interval_time (0.0)
{
    Submit (subroutine_name, file, line_num);
    nest_level++;
};				       /* ev_TimeStamp constructor */


/*-------------------------------------------
	ev_TimeStamp::~ev_TimeStamp()
  -------------------------------------------*/
ev_TimeStamp::
~ev_TimeStamp ()
{
    if ((indent >= 0) && (file_name != NULL)) {
	if ((table_index + 1) < TIME_STAMP_TABLE_SIZE) {
	    ev_TimeStamp *ptr = &table[table_index++];
	    ptr -> file_name = file_name;
	    ptr -> description = description;
	    ptr -> line = 0;
	    ptr -> indent = --nest_level;
	    ptr -> system_time = ev_GetTime ();
	    ptr -> interval_time = ptr -> system_time - system_time;
	}
	else {
	    fprintf (stderr, "%s %d: ev_TimeStamp::~ev_TimeStamp() Exceeded table size (Table size=%d)\n", EV_NS(__FILE__), __LINE__, TIME_STAMP_TABLE_SIZE);
	}
    }
};				       /* ~ev_TimeStamp */


/*-------------------------------------------
	ev_TimeStamp::Submit()
  -------------------------------------------*/
void ev_TimeStamp::
Submit (const char *descript, const char *file, int line_no, boolean do_strobe)
{
    if ((table_index + 1) < TIME_STAMP_TABLE_SIZE) {
	ev_TimeStamp *ptr = &table[table_index++];
	ptr -> file_name = file;
	ptr -> description = descript;
	ptr -> line = line_no;
	ptr -> indent = nest_level;
	ptr -> system_time = ev_GetTime ();
	if (do_strobe)
	    STROBE (TIME_STAMP, table_index - 1 - master_index);
	ptr -> interval_time = 0.0;
    }
    else {
	fprintf (stderr, "%s %d: ev_TimeStamp::Submit(%s,%s,%d) Exceeded table size (Table size=%d)\n", 
		EV_NS(__FILE__),
		__LINE__,
		EV_NS(descript),
		EV_NS(file),
		line_no,
		TIME_STAMP_TABLE_SIZE);
    }
};				       /* Submit() */


//
// Local Variables:
// c-file-style: "envision"
// End:
//
