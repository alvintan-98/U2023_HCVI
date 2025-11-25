/* dynhlp.h  - Header files for dynamic help utilities 
 */
/*
 *           Copyright 2000, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  00-04-18    wbm     Created 
 */

#ifndef DYNHLP_DEFINED
#define DYNHLP_DEFINED

#include "include/ltx_std.h"
 
#define COMMENT_SIZE    80

/* -h- INT dynhlp_open( Program, InternalObjectName )
 *
 * TEXT *Program The name of the program using the comment
 * TEXT *InternalObjectName The name of an envision object
 *
 * returns a discriptor that defines further accesses
 */

INT dynhlp_open (TEXT *Program, TEXT *InternalObjectName );

/* -h- INT dynhlp_reopen( InternalObjectName )
 *
 * TEXT *InternalObjectName The name of an envision object
 *
 * returns the descriptor belonging to InternalObjectName
 * without rereading the corresponding file 
 */

INT dynhlp_reopen (TEXT *InternalObjectName );


/* -h- TEXT *dynhlp_object(  descriptor )
 *
 * INT descriptor the descriptor returned by dynhlp open
 * 
 * returns the comment for object for descriptor 
 */

const char *dynhlp_object(INT descriptor);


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

const char *dynhlp_expression(INT descriptor, TEXT *expression);


/* -h- INT dynhlp_get_formatted_object(  object_name ,
 *         final_string, max_str_len )
 *
 * char *object_name 
 * char *final_string
 * int  max_str_len
 * 
 * formats a line containg object name and associated comment
 *
 */

char *dynhlp_get_formatted_object(char *object_name,
    char *final_string, int max_str_len);

/* -h- INT dynhlp_get_formatted_expression( handle, expression_name,
 *         final_string, max_str_len )
 *
 * int handle
 * char *expression_name 
 * char *final_string
 * int  max_str_len
 * 
 * formats a line containg expression name and associated comment
 * for the object associated with handle
 *
 */

char *dynhlp_get_formatted_expression(int handle, char *expression_name,
    char *final_string, int max_str_len);
#endif /* H file qualifier */
