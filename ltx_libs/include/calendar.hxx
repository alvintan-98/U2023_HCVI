#ifndef _CALENDAR_HXX_
#define _CALENDAR_HXX_

#ifdef CLASS_DOC

NAME

	Calendar

DESCRIPTION

	Calendar, upon creation, stores the time. Member functions called
	return information about the time that the class was created. The
	set() member can be used to reset the stored time.

	Values are POSIX values, as seen below:

		month    : 0 - 11
		day      : 1 - 31
		year     : years since 1900

		24 hour  : 0 - 23
        12 hour  : 1 - 12
		min      : 0 - 59
		sec      : 0 - 61 (allows for two leap seconds).

		cpu time : user CPU time. Convert to seconds by dividing by CLK_TCK.

REVISION

    01-04-93 Alski Added the set(time_t), set(struct tm*), and get_cstring()
                   members.
	12-28-93 Alski Added cpu_time() and elapsed_time().

#endif // CLASS_DOC

#include <time.h>
#include <sys/times.h>

#include "stdlib.h"
#include "ltx_std.h"

const INT MAX_CALENDAR_STRING = 1024;

class Calendar
{
public:

	// Class Members
	Calendar (VOID);
	~Calendar (VOID);

	// Time Setting Members
	BOOL set (VOID);
		// Sets the time from the current time.

	// Date Members
	COUNT get_month (VOID);
	COUNT get_day (VOID);
	COUNT get_year (VOID);

	// Time Members
		// Gets the time in 24 hour format.
	COUNT get_hour (VOID);
		// Gets the hour in 24 hour format (0-23).
	COUNT get_minute (VOID);
	COUNT get_second (VOID);

	// String Formatting Members
	const char *get_string(const char *szFormat);
		// Uses the format specified and returns the call to strftime().
	TEXT *get_cstring (VOID);
		// Returns the call to ctime() with the set time.
	TEXT *get_gmt_string(const char *szFormat);
                // Same as get_string, only using GMT (universal time)


private:

	time_t currentTime;
	struct tm tmTime;
	struct tms tmsTime;

	char szString[MAX_CALENDAR_STRING];
};

#endif // _CALENDAR_HXX_
