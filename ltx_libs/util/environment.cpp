/*******************************************************************************
 *             Copyright 2005, LTX Corporation, Westwood, MA
 *
 * Author: David Phu
 * environment.c  --  
 * 
 *******************************************************************************
 */

#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "environment.h"
#include <stdio.h>


BOOL isIncludedInStr(const char *target_str, const char *test_str, BOOL exact_match)
    {
    if (!target_str || !test_str || strlen(target_str) == 0 || strlen(test_str) == 0)
        return FALSE;

    // if target_str is greater than MAX_ENV_LEN, the result might not be correct
    char *buf = new char[strlen(target_str) + 1];
    strcpy(buf, target_str); // strtok_r will modify the buffer, so need to back up
    BOOL ret_val = FALSE;

    //fprintf(stderr, "\ntarget_str = %s\ntest_str = %s\n", buf, test_str);
    
    const char *res = NULL;
    // loose match
    if (!exact_match)
        {
        ret_val = (strstr(buf, test_str)) ? TRUE : FALSE;
        }        
    else
        { // exact match
        // tokonize the target_str by ':'
        ret_val = FALSE;
        char* l;
        char *token = strtok_r(buf, ":", &l);
        while (token) // keep process util end of string
            {
            if (strcmp(token, test_str) == 0)
                {
                ret_val = TRUE;
                break;
                }
            else
                token = strtok_r(NULL, ":", &l);
            }
        }

    //fprintf(stderr, "Result: %s\n", ret_val == TRUE ? "true" : "false");
    delete [] buf;
    return ret_val;
    }



/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */

