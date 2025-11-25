/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_conf_rules_library.c : Functions to get() and put() tokens in a
 *                            binary file.  The rules_compiler.l uses
 *                            put_record() to create the binary file, and
 *                            the configurator yylex() routine uses
 *                            get_record() to read from the binary file
 *                            at runtime.
 *
 * Revision History:
 * 96-11-07  tbuswell  Created.
 */
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include "inv_conf_rules_library.h"
#include "inv_conf_util_range.h"
#include "inv_conf_bdb.h"
#include "inv_conf_rules.h"
#include "inv_conf_rules.tab.h"      /* From YACC */

static FILE *rules_file = NULL;  /* The file that we read/write.  Assigned in 
                                   * _initialize()
                                   */

extern BOOL false_condition;

static BOOL inv_conf_rules_skip_false_condition_records(RULES_RECORD *rec );

/*-h- VOID inv_conf_rules_display_record( RULES_RECORD *rec ) 
 * 
 *       *rec - The record to display.
 *
 * Display 'rec' on stdout.
 */
VOID inv_conf_rules_display_record( RULES_RECORD *rec )
    {
    INT x;
    
    printf("TOKEN  : %d\n", rec->token_type);
    printf("DATACNT: %d\n", rec->data_size );
    for(x=0; x < rec->data_size; x++ )
        printf("DATA[%d]: 0x%04x ('%c')\n", x, ((TEXT *)rec->data)[x],
               ((TEXT *)rec->data)[x]);
    }

/*-h- BOOL inv_conf_rules_initialize(TEXT *fname, BOOL write) 
 * 
 *       *fname - The name of the file to open
 *       write  - Open it for writing?
 *
 * Open the file 'fname' for input if write==NO, output if write==YES.
 * The file handle is assigned to the global 'rules_file'.
 *
 * Returns yes if it could open the file, no otherwise.
 */
BOOL inv_conf_rules_initialize(TEXT *fname, BOOL write)
    {
    if( rules_file )
        fclose( rules_file );

    rules_file = ltxhome_fopen( fname, (write)? "wb" : "rb" );

    if( ! rules_file )
        {
        perror(fname);
        return NO;
        }
    else
        {
        return YES;
        }
    }

/* close the inv rules file to prevent unnecessary file open */
VOID inv_conf_rules_end()
    {
    if (rules_file)
        {
        fclose(rules_file);
        rules_file = NULL;
        }
    }

/*-h- BOOL inv_conf_rules_get_record(RULES_RECORD *rec) 
 * 
 *       *rec - Where to put the stuff we found in the file.
 *
 * Read from the file and place the info we find into rec.
 * Returns YES if a valid record was found, NO otherwise.
 */
BOOL inv_conf_rules_get_record(RULES_RECORD *rec)
    {
    if( ! rules_file )
        return NO;

    //skip false condition records
    if (false_condition)
        {
        return inv_conf_rules_skip_false_condition_records(rec);
        //this function leaves the #ENDIF untouched so it satisfy the if-block requirement in
        //inv_conf_rules.y
        //now rec has the #ELSE or #ENDIF token
        }
    
    if( !fread( &(rec->token_type), sizeof( rec->token_type ), 1, rules_file))
        return NO;

    //test
    //if (rec->token_type == KEYWORD_IF ||
    //    rec->token_type == KEYWORD_ELSE ||
    //    rec->token_type == KEYWORD_ENDIF)
    //    {
    //    printf("Got if-else-endif: %d\n", rec->token_type);
    //    }
    
    if( rec->token_type & TOKEN_DATA_PRESENT_FLAG )
        {
        rec->token_type &= ~ TOKEN_DATA_PRESENT_FLAG;
    
        if( !fread( &(rec->data_size),sizeof( rec->data_size ),1,rules_file ))
            return NO;
        }
    else
        rec->data_size = 0;

    //free old memory is done in yylex (only integer and identifier has data)
    
    if( rec->data_size > 0 )
        {
        rec->data = (VOID *) malloc( rec->data_size );
        if( ! rec->data )
            return NO;
    
        if( !fread( rec->data, rec->data_size, 1, rules_file ))
            return NO;
        }
    else
        rec->data = (VOID *) NULL;

#ifdef MESSAGES
    inv_conf_rules_display_record( rec );
#endif
    return YES;
    }

/*-h- BOOL inv_conf_rules_put_record(RULES_RECORD *rec) 
 * 
 *       *rec - The information to put into the file.
 *
 * Add 'rec' to the file.
 * Returns YES if the operation was successful, NO otherwise.
 */
BOOL inv_conf_rules_put_record(RULES_RECORD *rec)
    {
    if( ! rules_file )
        return NO;

    if( rec->data_size > 0 )
        rec->token_type |= TOKEN_DATA_PRESENT_FLAG;
    
    if( !fwrite( &(rec->token_type),sizeof( rec->token_type ), 1, rules_file))
        return NO;

    if( rec->data_size > 0 )
        {
        if( !fwrite(&(rec->data_size),sizeof( rec->data_size ),1,rules_file ))
            return NO;
        if( !fwrite( rec->data, rec->data_size, 1, rules_file ))
            return NO;
        }

    /* Clear the MSB, since it might have been modified when we wrote
     * it to file.
     */
    rec->token_type &= ~ TOKEN_DATA_PRESENT_FLAG;
    
#ifdef MESSAGES
    inv_conf_rules_display_record( rec );
#endif
    return YES;
    }

/*-h- VOID inv_conf_rules_skip_false_condition_records()
 *
 * This function skips those records in the condigurator rule file that
 * has a "false" condition (i.e. the #IF keyword resolves to false condition
 */
static BOOL inv_conf_rules_skip_false_condition_records(RULES_RECORD *rec )
    {
    int recursive_depth = 0;

    while (1)
        {
        //read token type
        if( !fread( &(rec->token_type), sizeof( rec->token_type ), 1, rules_file))
            return NO;

        //the otherside or the end of this false IF condition
        if (rec->token_type == KEYWORD_ELSE || rec->token_type == KEYWORD_ENDIF)
            {
            //done if it's the first rec->rsion
            if (recursive_depth == 0)
                {
                //backup this token, let yylex handle it, satisfy the if-else-endif block syntax requirement
                //the caller of this function should get the last #ELSE or #ENDIF token
                //fseek (rules_file, 0 - sizeof( rec->token_type ), SEEK_CUR); 
                return YES;
                }
            //if internal rec->rsion, looks for END_IF (which matches the internal IF)
            else if (rec->token_type == KEYWORD_ENDIF)
                recursive_depth--; //decrease level before return
            }
        //else if condition is already false and we got if again, it has to be false
        //anyway, call this function rec->rsively
        else if (rec->token_type == KEYWORD_IF)
            {
            recursive_depth++; //we're going into deeper rec->rsion
            }
                    
        //otherwise check data size and skip data
        else if( rec->token_type & TOKEN_DATA_PRESENT_FLAG )
            {
            if( !fread( &(rec->data_size),sizeof( rec->data_size ),1,rules_file ))
                return NO;
            //skip data, here we should make sure this does not exceed the file limit
            //but given a good inventory rule file, that should not happen
            fseek (rules_file, rec->data_size, SEEK_CUR);
            }
        else
            {
            //other types of keywords, just ignored
            }
        }
    }
