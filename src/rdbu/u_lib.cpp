/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: u_lib.c

    Created:  Ed McLaughlin,  Date: 1-89

    Purpose:  1. time_str(): return a pointer.
              2. path_name(): return a pointer.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-19-90 .MED. Fixed lint errors.

   ***************************************************************************** */
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <reg_dat.h>
#include <tzfile.h>
#include <sys/types.h>

static const char *mon_name[]={"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};

char *time_str()
{
  char *the_char=NULL;  
  time_t tp;
  char tb[32];
  tp=time(0);
  the_char=ctime_r(&tp, tb);
  tp=strlen(the_char);
  *(the_char+tp-1)='\0';
  return(the_char);
}

void time_prt()
{
  struct tm *tm;
  time_t tp;

 tp=time(0); 
 struct tm t1;
 tm=localtime_r(&tp, &t1); 
 fprintf(device,"%s %2d, %4d", EV_NS(mon_name[tm->tm_mon]),tm->tm_mday,(tm->tm_year + TM_YEAR_BASE));
}
