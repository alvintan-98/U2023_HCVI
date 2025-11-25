/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_configurator.c : The entry point to the configurator.
 *
 *
 * Revision History:
 * 97-05-09  gjr       Changed configurator dump so that it no longer requires
 *                     head 1 to be present to dump head 2.
 * 97-04-17  gjr       Converted configurator_dump to public, and
 *                     added the file name argument.
 * 97-02-28  tbuswell  Moved code to output to iu_data into inv_top_manager.c
 * 97-02-28  tbuswell  Outputs <testername>/user_data/iu_data
 * 96-11-07  tbuswell  Changed configurator to accept a file name instead
 *                     of a file handle.  This is because know the lexical
 *                     analyzer will be in charge of opening the file.
 * 96-11-01  tbuswell  Created.
 *
 */
#include <stdio.h>
#include "inv_conf_rules.h"
#include "inv_conf_util_iu_data.h"
#include "inv_conf_rules_library.h"

#include "include/proc_args.hxx"
/*-h- VOID configurator_dump( FILE *output ) 
 * 
 * Dump some information about what the configurator found.
 */
VOID configurator_dump( FILE *output )
    {
    IUDB_HANDLE db;
    INT head_num;

    dump_board_database (output);

    //print a header to make it more beautiful (readable)
    fprintf(output, "\n***********************************************");
    fprintf(output, "\n*          Tester IU Database Summary         *");
    fprintf(output, "\n***********************************************\n");
    iudb_summary( output );
    
        {        
        db = get_iu_database();
        if ( db )
            {
            //print a header to make it more beautiful (readable)
            fprintf(output, "\n***********************************************");
            fprintf(output, "\n*          Tester IU Database Detail          *");
            fprintf(output, "\n***********************************************\n");
            iudb_dump( output, db );
            }
        }
    }


/*-h- VOID configurator(TEXT *fname) 
 * 
 *       *fname - The name of the file to use.
 *
 * This function is the entry point to the configurator.  The configurator
 * builds the IU databases for both heads (this is controlled by the
 * rules file, however).
 */
VOID configurator(TEXT *fname)
    {

/*    TEXT output_file[MAX_PNAME];
    FILE *output;
*/

    lex_restart( fname );
    /* All the magic happens in the parser */
    yyparse();
    //close the file
    inv_conf_rules_end();
    
    if( debug_inventory )
        configurator_dump( stdout );
    }
