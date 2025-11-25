/* dynhlp.c  - utilities for reading dynamic help files 
 */
/*
 *           Copyright 2000, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  00-04-14    wbm     Created
 *  02-04-03    phud    Added CAST_OK to a bunch of pointer conversions.
 */

#include "include/filename.hxx"
#include "util/cad_find_file.h"
#include "include/dynhlp.h"
#include <limits.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <alloca.h>
 
/*
 * Internal data bases and structures
 */

typedef struct dynhlp_link_proto
    {
    struct dynhlp_link_proto *next;
    TEXT             *key;
    TEXT             *comment;
    } DYNHLP_LINK;

DYNHLP_LINK *link_descriptors[] =
    { 
    (CAST_OK DYNHLP_LINK *) 0xffffffff,   
    (CAST_OK DYNHLP_LINK *) 0xffffffff,
    (CAST_OK DYNHLP_LINK *) 0x0
    };

/* -h- INT find_max_descriptor ( void )
 *
 * Returns the number of the maximum descriptor
 */

static INT find_max_descriptor ( VOID )
    {
    FAST INT    i;

    for (i=0; link_descriptors[i] != (CAST_OK DYNHLP_LINK *) 0x0; i++);
    return i;

    }

/* -h- INT dynhlp_open( Program, InternalObjectName )
 *
 * TEXT *Program The name of the program using the comment
 * TEXT *InternalObjectName The name of an envision object
 *
 * returns a discriptor that defines further accesses
 */

INT dynhlp_open (TEXT *Program, TEXT *InternalObjectName )
    {
    FAST INT   i;
    FILE       *textfile; 
    TEXT       buffer[COMMENT_SIZE];
    BOOL       object_defined = FALSE, a_comment_defined = FALSE; 
    
    for (i=0; (link_descriptors[i] != (DYNHLP_LINK *) NULL) && 
        (link_descriptors[i] != (CAST_OK DYNHLP_LINK *) 0xffffffff); i++)
        {
        }

    if (link_descriptors[i] != (DYNHLP_LINK *) NULL)
        {
            TEXT         complete_name[PATH_MAX];
            char         assembled_full_path[PATH_MAX];
            DYNHLP_LINK  *a_new_link;

            sprintf(complete_name,"Tools/%s-%s-dyn.hlp",
                Program, InternalObjectName);

            cad_find_file(assembled_full_path, 
                complete_name,  getenv("HELPDOC_PATH"));

            if (assembled_full_path != (TEXT *) NULL)
            {
            if ((textfile = fopen(assembled_full_path, "r")) != (FILE *) NULL)
                {
                char* l;
                while(fgets(buffer, sizeof(buffer), textfile) != (char *) NULL)
                    {
                        switch(buffer[0])
                            {

                            case '\n':
                            case '/':
                                continue;

                            case '*':
                                {
                                strtok_r(buffer, "\n", &l);
                                if (link_descriptors[i] == (CAST_OK DYNHLP_LINK *) 0xffffffff)
                                    {
                                    if ((link_descriptors[i] = 
                                       (DYNHLP_LINK *) malloc( sizeof( DYNHLP_LINK )))
                                           == (DYNHLP_LINK *) NULL)
                                        {
                                        break;
                                        }

                                    link_descriptors[i]-> next = (DYNHLP_LINK *) NULL;

                                    }

                                link_descriptors[i] -> key = strdup(InternalObjectName);
                                link_descriptors[i] -> comment = strdup(&buffer[1]);
                                object_defined = TRUE;

                                break;
                                }

                            default:
                                {
                                char *token = strtok_r(buffer, " \n", &l);

                                if ((!token) || (*token == 0))
                                    break;

                                strtok_r(buffer, "\n", &l);
                                if (link_descriptors[i] == (CAST_OK DYNHLP_LINK *) 0xffffffff)
                                    {
                                    if ((link_descriptors[i] = 
                                       (DYNHLP_LINK *) malloc( sizeof( DYNHLP_LINK )))
                                           == (DYNHLP_LINK *) NULL)
                                        {
                                        break;
                                        }

                                    link_descriptors[i]-> next = (DYNHLP_LINK *) NULL;

                                    }

                                if ((a_new_link = (DYNHLP_LINK *) malloc(sizeof(DYNHLP_LINK)))
                                    == (DYNHLP_LINK *) NULL)
                                    {
                                    break;
                                    }

                                a_new_link -> next = link_descriptors[i] -> next;
                                link_descriptors[i] -> next = a_new_link;
                                a_new_link -> key = strdup(token);
                                a_new_link -> comment = strdup(&buffer[strlen(buffer) + 1]);

                                a_comment_defined = TRUE;
                                break;
                                }
                            }
                    }


                if ((object_defined == TRUE) && (a_comment_defined == TRUE))
                    {
                    return i;
                    }
                }
            } 
        
        }

    return -1;

    }

/* -h- INT dynhlp_reopen( InternalObjectName )
 *
 * TEXT *InternalObjectName The name of an envision object
 *
 * returns the descriptor belonging to InternalObjectName
 * without rereading the corresponding file 
 */

INT dynhlp_reopen (TEXT *InternalObjectName )
    {
    FAST INT  i = 0;

    while(link_descriptors[i] != (DYNHLP_LINK *) NULL)
        {

        if (link_descriptors[i] != (CAST_OK DYNHLP_LINK *) 0xffffffff)
            {
            if (strcmp((char *) InternalObjectName,
               (char *) link_descriptors[i]->key) == 0)
                   return i;
            }

        i++;

        }

    return -1;

    }


/* -h- TEXT *dynhlp_object(  descriptor )
 *
 * INT descriptor the descriptor returned by dynhlp open
 * 
 * returns a pointer to the comment for the object of 
 *         descriptor 
 */

const char *dynhlp_object(INT descriptor)
    {

    if (descriptor < find_max_descriptor ())
        {

        if (link_descriptors[descriptor] != (CAST_OK DYNHLP_LINK *)  0xffffffff)
            {
            return link_descriptors[descriptor]->comment; 
            }

        }

    return "";

    }


/*
 * -h- TEXT *dynhlp_expression ( descriptor, expression )
 *
 * INT descriptor the descriptor returned by dynhlp open
 * 
 * TEXT * expression The expression's comment
 *
 * returns a pointer to the comment for the object of 
 *         descriptor 
 */

const char *dynhlp_expression(INT descriptor, TEXT *expression)
   {

    FAST DYNHLP_LINK  *expr;

    if (descriptor < find_max_descriptor ())
        {

        if (link_descriptors[descriptor] != (CAST_OK DYNHLP_LINK *)  0xffffffff)
            {
            expr = link_descriptors[descriptor];
            expr = expr -> next;

            while (expr != (DYNHLP_LINK *) NULL)
                {
                if (strcmp(expr->key, expression) == 0)
                    {
                    return expr->comment;
                    } 
                expr = expr->next;
                }

            return "";

            }

        }

    return "";

   }


/* -h- INT dynhlp_get_formatted_object(  object_name, 
 *         final_string, max_str_len )
 *
 * char *object_name 
 * char *final_string
 * int  max str len
 * 
 * formats a line containg object name and associated comment
 *
 */

char *dynhlp_get_formatted_object(char *object_name,
    char *final_string, int max_str_len)
    {
    int    handle = dynhlp_reopen((TEXT *) object_name);
    int    total_len = max_str_len - 3;

    *final_string = 0;

    if (handle != -1)
        {
        char *comment = (char *) dynhlp_object( handle );

        if (comment != (TEXT *) NULL)
            {
            char *trunc_comment = (char *) alloca(total_len); 

            strncpy(trunc_comment, comment, total_len);
            trunc_comment[total_len] = 0;
            char* l;
            strtok_r(trunc_comment, "\n", &l);
            sprintf(final_string," ->%s", trunc_comment); 
            }
        }

    return final_string; 

    }

/* -h- INT dynhlp_get_formatted_expression( handle, expression_name, 
 *         final_string, max_str_len )
 *
 * int handle
 * char *expression_name 
 * char *final_string
 * int  max str len
 * 
 * formats a line containg expression name and associated comment
 * for the object associated with handle
 *
 */

char *dynhlp_get_formatted_expression(int handle, char *expression_name,
    char *final_string, int max_str_len)
    {

    *final_string = 0;

    if (handle  != -1)
        {
        char *comment = (char *) dynhlp_expression( handle, (TEXT *) expression_name );
        int total_len = max_str_len - strlen(expression_name) - 3;

        if (*comment != 0)
            {
            char *trunc_comment = (char *) alloca(total_len); 

            strncpy(trunc_comment, comment, total_len);
            char* l;
            strtok_r(trunc_comment, "\n", &l);
            trunc_comment[total_len] = 0;
            sprintf(final_string,"->%s", trunc_comment); 
            }
        }

    return final_string; 

    }
