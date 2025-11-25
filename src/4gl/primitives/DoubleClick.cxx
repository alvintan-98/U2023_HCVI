// This file contains routines that support double-click actions using mouse button 1


#include <stdlib.h>
#include "DoubleClick.hxx"

/////////////////////////////////////////////////////////////////////
Time LoadDoubleClickDefault( Display *DisplayP, const char *program_name)
{
    char *option = NULL;
	Time delta_click;

    delta_click = DEFAULT_CLICK_TIME;  // Set default
    if (option = XGetDefault(DisplayP, program_name, "DoubleClickTime" ))
    {
        int temp = atoi(option);    // convert string to integer
        if ((temp >MIN_CLICK_TIME) && (temp <MAX_CLICK_TIME))
            delta_click = temp;
    }
	return (delta_click);
}

/////////////////////////////////////////////////////////////////////
boolean DoubleClickAction (Time newtime, Time oldtime, Time delta_click)
{
	Time diff = newtime - oldtime;
	if (diff < delta_click)
		return TRUE;
	else
		return FALSE;
}
