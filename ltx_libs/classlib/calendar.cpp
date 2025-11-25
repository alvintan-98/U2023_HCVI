////////////////////////////////////////////////////////////////////////////////
///// CALENDAR.CXX // Class to facilitate reading time on the system.
////////////////////
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//   02-Jan-95    dano      Made functions that return the year return the real year,
//                              not the number of years since 1900.
//   22-Sep-94    dano      Made functions that return the month return numbers
//                              in the range [1-12] instead of [0-11].
//   ??-???-??    alski     Created.
////////////////////////////////////////////////////////////////////////////////
#include <string.h>

#include "include/calendar.hxx"

/*-h-
 *
 *  (VOID)
 *
 */
 Calendar::Calendar (VOID)
{
	set ();
}


/*-h-
 *
 *  (VOID)
 *
 */
 Calendar::~Calendar (VOID)
{
}


/*-h-
 *
 * set (VOID) - set the time that the class members use to pass information
 *              back with. The time set is the current time.
 *
 */
BOOL Calendar::set (VOID)
{
	time (&currentTime);
	localtime_r (&currentTime, &tmTime);
	times (&tmsTime);

	return (YES);
}


/*-h-
 *
 * get_month (VOID) - returns the month. (1 - 12)
 *
 */
COUNT Calendar::get_month (VOID)
{
	return (COUNT) (tmTime.tm_mon+1);
}


/*-h-
 *
 * get_day (VOID) - returns the day of the month. (1 - 31)
 *
 */
COUNT Calendar::get_day (VOID)
{
	return (COUNT) (tmTime.tm_mday);
}


/*-h-
 *
 * get_year (VOID) - returns the year since 0 AD.
 *
 */
COUNT Calendar::get_year (VOID)
{
	return(COUNT)  (tmTime.tm_year+1900);
}


/*-h-
 *
 * get_hour (VOID) - returns the hour. (0 - 23)
 *
 */
COUNT Calendar::get_hour (VOID)
{
	return (COUNT) (tmTime.tm_hour);
}


/*-h-
 *
 * get_minute (VOID) - returns the minute. (0 - 59)
 *
 */
COUNT Calendar::get_minute (VOID)
{
	return (COUNT) (tmTime.tm_min);
}


/*-h-
 *
 * get_second (VOID) - returns the second (0 - 61 (allows for 2 leap seconds))
 *
 */
COUNT Calendar::get_second (VOID)
{
	return (COUNT) (tmTime.tm_sec);
}


/*-h-
 *
 * get_sting (const char *szFormat) - returns the date string formated by strftime()
 *                              using the specified format.
 *
 */
const char *Calendar::get_string(const char *szFormat)
{
	strftime (szString, sizeof (szString), szFormat, &tmTime);

	return (szString);
}

/*-h-
 *
 * get_gmt_string (TEXT *szFormat) - returns the date string formated by strftime()
 *                              using the specified format.
 *
 */
TEXT *Calendar::get_gmt_string(const char *szFormat)
{
  struct tm tmp_;
  struct tm *tmp = & tmp_;
  strftime(szString, sizeof (szString), szFormat, gmtime_r(&currentTime, tmp));

  return (szString);

}

/*-h-
 *
 * get_csting () - returns the date string formated by ctime() (the calendar
 *                 string.
 *
 */
TEXT *Calendar::get_cstring (VOID)
{
    static char tb[32];
	return (ctime_r (&currentTime, tb));
}
