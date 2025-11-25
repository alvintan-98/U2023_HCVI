/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_conf_rules.h : Interface to the parser that does all the work for
 *                    the configurator.
 *
 * Revision History:
 * 96-11-07  tbuswell  Lexical analysis now consists of yylex() and
 *                     lex_restart().  lex_restart() is in charge of
 *                     opening 'filename'  
 * 96-11-06  tbuswell  Created.
 */
#ifndef _INV_CONF_RULES_H
#define _INV_CONF_RULES_H

#include "inv_iu_database.h"

typedef struct _db_info
    {
    IUDB_HANDLE database;   /* If we are to use a specific DB, this is it */
    BOOL all;               /* Use all head DB's, or just a specific one */
    TEXT * name;           /* The name of the IU we are {get,put}ting */
    } DB_INFO;

INT  yyparse(VOID);        /* Yacc: continuously calls yylex()   */

/* Without the extern "C", g++ will not link these functions */
#ifdef __cplusplus
extern "C" {
#endif    
INT  yylex(VOID);          /* Lex: breaks a string into tokens   */
void yyerror(const TEXT *str);  /* When the YACC module has an error   */
#ifdef __cplusplus
}
#endif    

VOID lex_restart(TEXT *filename);  /* Setup lex to read from filename */
VOID error(const char *, ...);     /* Configurator error routine. */

#endif



