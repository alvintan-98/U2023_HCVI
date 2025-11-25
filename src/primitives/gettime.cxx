
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: gettime.c

	Created: Ivy Chow  9/26/89

	Purpose: to get current time string

	Example: 
            printf("current time is %s\n",gettime());

	Performance: 

	Bugs:	

	Limitations & Side effects: 

	Coding and Maintenance Information: 

	History: Modified to build under C++  09/16/93 -Neela
	

 ***************************************************************************/
#include <time.h>
#include <sys/timeb.h>
#include <string.h>
#include <stdio.h>
#define TIMELEN 50


const char *tr_gettime()
{
    time_t currenttime;
    char *p;
    static char q[TIMELEN];
    char tb[32];

    memset(q, 0, sizeof(q));
    currenttime = time((time_t *)0);
    p = ctime_r(&currenttime, tb);
    snprintf(q, sizeof(q), "%s", p);
    char *endl = strchr(q, '\n'); /* last character is '\n' */
    if (endl) *endl='\0';

    return(q);
}

