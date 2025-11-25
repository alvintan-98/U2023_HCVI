#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <unistd.h>
#include "include/calendar.hxx"

int main ()
{
	Calendar	c;
	TEXT		*szFmt = "%a %b %d @ %H:%M:%S";
	
	printf ("Date: %02i/%02i/%4i\n",
			c.get_month () + 1,
			c.get_day (),
			c.get_year () + 1900);
	
	printf ("Time (24 Hour): %02i:%02i:%02i\n",
			c.get_hour (), c.get_minute (), c.get_second ());
	
	printf ("Time (12 Hour): %2i:%02i:%02i %s %s\n",
			c.get_12hour (), c.get_minute (), c.get_second (),
			(c.is_am () ? "AM" : "PM"),
			(c.is_daylight_savings () ? "(Daylight Savings)" : "(Standard Time)"));

	printf ("10 Second Sleep Stop Watch: Start: %s ... \n", c.get_string (szFmt));
	sleep (10);
	c.set ();
	printf ("                            Stop : %s\n", c.get_string (szFmt));
}
