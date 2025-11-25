/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  name_filter_compiler.c - Compiler for the name_filter list
 *
 *  Revision History:                                                   
 *
 *  96-11-08    gjr     created
 */

#include <util/ltx_trans_path.h>
#include <ctype.h>

#include "include/pwrup_structs.h"

#define MAX_LINE_LENGTH 256

INT output_binfile ( FILE *binfile, FILE *ascfile ) ;
INT output_ascfile ( FILE *binfile, FILE *ascfile ) ;
VOID usage ( VOID );

/*-h- INT main ( INT argc, TEXT *argv[] )
 *
 * This program converts back and forth between an ascii board_name_filter
 * list a binary one.  It returns 1 if the operation was unsuccessful, and
 * 0 if successful.
 */
#define NUM_ARGS 4

int main ( INT argc, TEXT *argv[] )
    {
    FILE *binfile = NULL;
    FILE *ascfile = NULL;
    INT  i, n;
    BOOL bin2asc = FALSE;
    BOOL asc2bin = FALSE;
    TEXT first_file_name  [MAX_LINE_LENGTH];
    TEXT second_file_name [MAX_LINE_LENGTH];

    first_file_name  [0] = '\0';
    second_file_name [0] = '\0';
    
    if ( argc != NUM_ARGS ) 
        {
        usage ();
        return 1;
        }

    for ( n = 1; n < NUM_ARGS ; n++ )
        {
        if      ( ! strncmp ( "-b2a", argv[n], 4 ) )    bin2asc = TRUE;
        else if ( ! strncmp ( "-a2b", argv[n], 4 ) )    asc2bin = TRUE;
        else if ( '\0' == first_file_name [0] )
            {
            ( strncpy ( first_file_name, argv[n] , MAX_LINE_LENGTH ) );
            }
        else
            {
            ( strncpy ( second_file_name, argv[n] , MAX_LINE_LENGTH ) );
            }
        }

    if ( ( bin2asc == asc2bin           ) ||
         ( '\0' == first_file_name  [0] ) ||
         ( '\0' == second_file_name [0] ) )
        {
        printf ( "\nBad command line choices: \n\n" );
        printf ( "  First file name is : %s\n", first_file_name);
        printf ( "  Second file name is : %s\n", second_file_name);
        usage ();
        return 1;
        }
        
    if ( bin2asc )
        {
        binfile = fopen ( first_file_name , "rb" );
        ascfile = fopen ( second_file_name, "w" );

        if ( NULL == binfile ) 
            {
            printf ( "\nError: Can\'t open file for reading %s\n", first_file_name );
            return 1;
            }

        if  ( NULL == ascfile )
            {
            printf ( "\nError: Can\'t open file for writing %s\n", second_file_name );
            return 1;
            }

        i = output_ascfile ( binfile, ascfile ) ;

        }

    if ( asc2bin )           
        {
        ascfile = fopen ( first_file_name , "r" );
        binfile = fopen ( second_file_name, "wb" );

        if ( NULL == ascfile ) 
            {
            printf ( "\nError: Can\'t open file for reading %s\n", first_file_name );
            return 1;
            }

        if ( NULL == binfile )
            {
            printf ( "\nError: Can\'t open file for writing %s\n", second_file_name );
            return 1;
            }

        i = output_binfile ( binfile, ascfile ) ;
        }

    fclose ( binfile );
    fclose ( ascfile );

    if ( ! i )
        {
        return 1;
        }

    return 0;
    }    

   
/*-h- VOID usage ( VOID )
 *
 *  This function prints out usage information, then exits
 */
VOID usage ( VOID )
    {
    printf ("\n");
    printf ("This program takes one of the following forms:\n");
    printf ("     <program_name> < -a2b > <ascii_file > <binary_file> \n");
    printf ("     <program_name> < -b2a > <binary_file> <ascii_file > \n");
    printf ("\n");
    printf ("This program converts a binary name_filter list and an ascii one back and\n");
    printf ("forth to each other.  The following flags indicate the mode:\n");
    printf ("     -a2b  - Ascii to binary conversion \n");
    printf ("     -b2a  - Binary to ascii conversion \n");
    printf ("\n");
    }    

/*-h- BOOL str_to_num_ltx(char *tkn, WORD *value) 
 * 
 *       *tkn - The string passed in
 *       *val - The value passed out
 *
 *  Turns a string into a WORD value.  Returns FALSE if there
 *  is a problem.
 */
BOOL str_to_num_ltx(char *tkn, WORD *val)
    {
    WORD i, digits;
    char *ptr;
    char* l;
    ptr = strtok_r (tkn, " ,\t", &l );
    digits = strlen(ptr);
    *val = 0;
    for (i = 0; i < digits; i++)
        {
        if ('\n' == ptr[i]) break;
        if (! isdigit(ptr[i]) )  return FALSE;
        *val *= 10;
        *val += (WORD)ptr[i] - (WORD)'0';
        }
    return TRUE;
    }


typedef enum
    {
    BD_NAME_TOK = 0,
    FILTER_TOK     ,
    PREFIX_TOK     ,
    IDNUM_TOK      ,
    VAR_MIN_TOK    ,
    VAR_MAX_TOK    ,
    NUM_BD_NAME_TOK
    } BD_NAME_TOK_TYP;

/*-h- INT output_binfile ( FILE *binfile, FILE *ascfile ) 
 *   
 *  *binfile  - the file pointer to output to
 * 
 *  This function writes the entire name_filter database to a binary
 *  file.  Input is on standard in.  Output is to the file named.  If
 *  there is an error, return 0.  Otherwise, return 1.
 */
INT output_binfile ( FILE *binfile, FILE *ascfile ) 
    {
    NAME_FILTER_ENTRY  buffer;
    TEXT               line     [MAX_LINE_LENGTH + 1];
    TEXT               errline  [MAX_LINE_LENGTH + 1];
    TEXT               cpyline  [MAX_LINE_LENGTH + 1];
    TEXT               *token[NUM_BD_NAME_TOK];
    COUNT              lines     = 0;
    COUNT              bad_lines = 0;
    TEXT               *ptr;
    WORD               cur_tok;
    const char               *delims = " ,\t";
    WORD               tok_sts;
    WORD               tok_sts_ok = 999;
    WORD               i,spcidx;
    char*	       l;
    
    /* For each line in the file, look for a comment.  If the line is not
     * a comment, read in the values and store them in the name_filter database
     */
    while ( NULL != fgets ( (char *) line, MAX_LINE_LENGTH, ascfile ) )
        {
        lines++;
        line[MAX_LINE_LENGTH] = '\0';  /* Just to be sure */

        /* Get rid of any newlines */
        ptr = strstr( line, "\n" );
        if (NULL != ptr) *ptr = '\0';

        /* Get rid of any leading spaces */
        for (spcidx = 0; spcidx < strlen(line); spcidx++) if (' ' != line[spcidx]) break;

        /* Copy the line for processing */
        strncpy ( errline, &line[spcidx], MAX_LINE_LENGTH );
        strncpy ( cpyline, &line[spcidx], MAX_LINE_LENGTH );
        cpyline[MAX_LINE_LENGTH] = '\0';

        /* Get rid of any comments */
        ptr = strstr( cpyline, "--" );
        if (NULL != ptr) *ptr = '\0';

        /* Get rid of any newlines */
        ptr = strstr( cpyline, "\n" );
        if (NULL != ptr) *ptr = '\0';

        /* Check for blank line and skip */
        token[0] = strtok_r( cpyline, delims, &l );
        if (NULL == token[0]) continue;
        
        /* tokenize the rest of the line  */
        tok_sts = tok_sts_ok;
        for (cur_tok = 1; cur_tok < (WORD)NUM_BD_NAME_TOK; cur_tok++)
            {
            token[cur_tok] = strtok_r( NULL, delims, &l );
            if ( NULL == token[cur_tok] )
                {
                tok_sts = cur_tok;
                break;
                }
            }

        /* If a problem was found, report it and on to the next line */
        if ( tok_sts_ok == tok_sts )
            {
            buffer.name      = token[BD_NAME_TOK];
            buffer.namelen   = 1 + strlen(buffer.name);
            buffer.filter    = token[FILTER_TOK];
            buffer.filterlen = 1 + strlen(buffer.filter);
            if ( FALSE == str_to_num_ltx(token[PREFIX_TOK], &buffer.pn_pfx))
                { tok_sts = (WORD)PREFIX_TOK; }
            else if ( FALSE == str_to_num_ltx(token[IDNUM_TOK], &buffer.id))
                {tok_sts = (WORD)IDNUM_TOK;}
            else if ( FALSE == str_to_num_ltx(token[VAR_MIN_TOK], &buffer.var_min))
                {tok_sts = (WORD)VAR_MIN_TOK;}
            else if ( FALSE == str_to_num_ltx(token[VAR_MAX_TOK], &buffer.var_max))
                {tok_sts = (WORD)VAR_MAX_TOK;}
            }                   
                
        if ( tok_sts_ok != tok_sts )
            {
            bad_lines++;
            printf ( "Problem with line %d token %d\n", lines, tok_sts+1 );
            printf ( "  Format should be: 'string' 'string' 'number' 'number' 'number' 'number'\n" );
            printf ( "  Input Line      : %s\n", errline );
            printf ( "  Parsed          : " );
            for ( i = 0; i < tok_sts; i++ ) printf("%s  ", token[i]);
            printf ("??? \n\n");
            continue;
            }

        if ( ( !fwrite ( &buffer.namelen  , sizeof ( WORD ) , 1, binfile ) ) || 
             ( !fwrite ( buffer.name      , buffer.namelen  , 1, binfile ) ) ||
             ( !fwrite ( &buffer.filterlen, sizeof ( WORD ) , 1, binfile ) ) ||   
             ( !fwrite ( buffer.filter    , buffer.filterlen, 1, binfile ) ) ||   
             ( !fwrite ( &buffer.pn_pfx   , sizeof ( WORD ) , 1, binfile ) ) ||   
             ( !fwrite ( &buffer.id       , sizeof ( WORD ) , 1, binfile ) ) ||   
             ( !fwrite ( &buffer.var_min  , sizeof ( WORD ) , 1, binfile ) ) ||   
             ( !fwrite ( &buffer.var_max  , sizeof ( WORD ) , 1, binfile ) ) )
            {
            printf ( "File write error!!!!\n" );
            return 0;
            }
#ifdef JUST_TESTING
        else
            {
            printf ( "%32s %16s %8d %8d %8d %8d\n",
                     buffer.name,
                     buffer.filter    ,
                     buffer.pn_pfx   ,
                     buffer.id       ,
                     buffer.var_min  ,
                     buffer.var_max  );
            }
#endif  
        }
    
    if ( bad_lines > 0 )
        {
        printf ( "File had %d syntax error(s)\n", bad_lines );
        return 0;
        }
    printf ("No Errors\n");
    return 1;
    }



/*-h- INT output_ascfile ( FILE *binfile, FILE *ascfile ) 
 *   
 *  *binfile  - the file pointer to take input from
 * 
 *  This function writes the entire name_filter database to a binary
 *  file.  Input is on binfile.  Output is to the file ascfile.  If
 *  there is an error, return 0.  Otherwise, return 1.
 */
INT output_ascfile ( FILE *binfile, FILE *ascfile ) 
    {
    NAME_FILTER_ENTRY  buffer;
    TEXT               bd_name [MAX_LINE_LENGTH + 1] = "";
    TEXT               filter  [MAX_LINE_LENGTH + 1] = "";
    COUNT              count;

    for ( count = 0;  !feof ( binfile ); count++ )
        {
        buffer.name    = bd_name ;
        buffer.namelen = 1 + strlen ( bd_name );
        
        buffer.filter =  filter ;
        buffer.filterlen = 1 + strlen ( filter );
        
        if ( !fread ( &buffer.namelen  , sizeof ( WORD ) , 1, binfile ) )  return 0;
        if ( !fread ( buffer.name      , buffer.namelen  , 1, binfile ) )  return 0;
        if ( !fread ( &buffer.filterlen, sizeof ( WORD ) , 1, binfile ) )  return 0;
        if ( !fread ( buffer.filter    , buffer.filterlen, 1, binfile ) )  return 0;
        if ( !fread ( &buffer.pn_pfx   , sizeof ( WORD ) , 1, binfile ) )  return 0;
        if ( !fread ( &buffer.id       , sizeof ( WORD ) , 1, binfile ) )  return 0;
        if ( !fread ( &buffer.var_min  , sizeof ( WORD ) , 1, binfile ) )  return 0;
        if ( !fread ( &buffer.var_max  , sizeof ( WORD ) , 1, binfile ) )  return 0;

        fprintf ( ascfile, "%40s %20s %10d %10d %10d %10d\n", buffer.name ,
                                                         buffer.filter,
                                                         buffer.pn_pfx,
                                                         buffer.id,
                                                         buffer.var_min ,
                                                         buffer.var_max );

        }

    return count;

    }
