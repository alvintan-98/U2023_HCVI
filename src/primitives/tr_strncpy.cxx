
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tr_strncpy.c

	Created: Ivy Chow   1/2/90 

	Purpose: tr_strncpy() is a routine to make n-1 length charactor copy from
                 string 2 to string 1, and guaranttee that NULL terminates string 1.
                 Caller should make sure that n is not larger than the buffer size
                 of string 1.

	Example: tr_strncpy(char *str1, char *str2, int n);

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History: Modified to build under C++ 09/16/93 -Neela
            10/18/93 -mpb- Moved memory.h include in front of string.h.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>

int tr_strncpy(char* str1, const char* str2,int n)
{
    char *s1;
    const char *s2;
    int i;

    if (str1 == NULL) return 1;
    else if (str2 == NULL) {
       str1[0] = '\0';
       return 1;
    }
    memset(str1,0,n); 
    s1 = str1;
    s2 = str2;
    i = 0;
    while ((*s2 != 0) && (i++ < (n-1)))  
        *s1++ = *s2++;
    *s1 = 0; 
    return 1;
}
