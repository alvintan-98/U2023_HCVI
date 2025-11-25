/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_conf_rules_binary_lex.c : A yylex() module that reads from a binary
 *                               file.
 *
 * This file replaces inv_conf_rules.l, which is a lex specification that
 * tokenized an ASCII file.  Now, inv_conf_rules_compiler.l does that and
 * writes a binary file, which this yylex() reads in at configurator runtime.
 * 
 * Revision History:
 * 96-11-07  tbuswell  Created.
 */
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include "inv_hash.h"
#include "inv_conf_util_range.h"
#include "inv_conf_bdb.h"
#include "inv_conf_rules.h"
#include "inv_conf_rules.tab.h"      /* From YACC */
#include "inv_conf_rules_library.h"  /* For routines to deal with the format
                                      * of the binary file.
                                      */

static INT token_number = 0;        /* A running count of how many tokens
                                      * we've processed.
                                      */

static RULES_RECORD mydata;         /* The structure that we continuously
                                      * read into.
                                      */

/*-h- INT yylex(VOID) 
 * 
 * This is a replacement for the yylex() routine that lex will generate.
 * This yylex() reads tokens from a file and returns what it finds, setting
 * yylval appropriately.
 */
INT yylex(VOID)
    {
    /* If there are any tokens left in the file */
    if( inv_conf_rules_get_record( &mydata ) )
        {
        /* Take care of tokens that have data associated with them.
         */
        switch( mydata.token_type )
            {
            case INTEGER:
                yylval.integer = *((INT *)mydata.data);
                /* The storage is allocated in get_record() */
                free( mydata.data );
                break;
            case IDENTIFIER:
                yylval.string = str2inv( (TEXT *) mydata.data, NULL );
                /* The storage is allocated in get_record() */
                free( mydata.data );
                break;
            }

        token_number ++;
        return mydata.token_type;
        }
    else
        return 0; /* The file is of no interest */
    }

static TEXT *fname; /* The name of the file -- used in some debug messages */
/*-h- VOID lex_restart(TEXT *name) 
 * 
 *       *name - The name of the file to read from.
 *
 * Open up the file containing the tokens to be read in and initialize some
 * global variables.
 */
VOID lex_restart(TEXT *name)
    {
    /* Open up the file.  Do we want to write to the file? NO
     */
    inv_conf_rules_initialize( name, NO );
    token_number = 1;
    fname = name;
    }

/*-h- VOID yyerror(TEXT *str) 
 * 
 *       *str - The error message.
 *
 * This function is called when yyparse() has a problem with the token
 * we returned.  Display an error message saying what token we tried
 * to send back.
 */
void yyerror(const TEXT *str)
    {
    INT x;
    
    fprintf(stderr, "File: %s  Token Number: %d Message: %s\n",
            fname, token_number, str );
    fprintf(stderr, "TOKEN  : %d\n", mydata.token_type );
    fprintf(stderr, "DATACNT: %d\n", mydata.data_size );
    for( x=0; x < mydata.data_size; x++)
        fprintf(stderr, "DATA[%d]  : 0x%04x\n", x,
                (INT) ((INT *)mydata.data)[x] );
    }

