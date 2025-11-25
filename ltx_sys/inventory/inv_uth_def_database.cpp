/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1984, LTX Corporation, Westwood, MA.
 */

/*
 *  inv_uth_def_database.c - Routines to read in user testhead card definitions 
 *                           files.
 * 
 *  Revision History: 
 *  
 *  97-09-11 gjr   - Created
 */

/* THE UTH DEFINITION DATABASE : DESIGN
 *
 * The uth definition database allows the user to add user boards to the
 * tester without making changes to the OS by adding file entries.  More
 * info can be found on the 'whys' of this database in the inventory
 * functional spec.
 *
 * This database is designed for the following:
 *     1) Fast read-in of data from the database
 *     2) Fast searching for data in the database
 *     3) Ability to handle superset boards
 *     4) The ability to store and serve information
 *        relevant to the board and IU databases.
 *     5) Keep as much of its operations private as possible.
 *
 * These goals are met with the structures and layout of the file.
 * Each database (there are two) is a non-flat arrangement that consists
 * of an array of linked lists of board entries.  The index of the array
 * is a hash of the name of the board.  The hash allows for speedy
 * lookup of a board, provided one knows its name.
 *
 * Each entry consists of a pointer to the next entry, and a linked list
 * of functional boards.  These functional boards are boards which are
 * of equal or lesser ability to the actual board.  This list is what
 * makes the supersetting possible.
 */


#include  <setjmp.h>
#include  <stdio.h>  
#include  <stdlib.h>  
#include  <string.h>  

#include  "include/mathfct.h"
#include  "include/tkn.h"
#include  "include/inv_uth_def_database.h"
#include  "inv_hash.h"               /* |- These support the general tools */
#include  "inv_uth_def_database_private.h"
#include  "include/pwrup.h"
#include  "include/pr_libs.hxx"
#include  "include/proc_args.hxx"

#define TKN_INVALID_LINE         10
#define TKN_BAD_BOARD_NAME       11
#define TKN_BAD_HEAD_TYPE        12
#define TKN_BAD_PART_NUMBER      13
#define TKN_BAD_TOKEN            14
#define TKN_BAD_SET_MEMBER       15
#define TKN_BAD_SET_VALUE        16
#define TKN_ACTUAL_BD_UNDEFINED  17
#define TKN_BD_ALREADY_DEFINED   18
#define TKN_INV_PN_PFX           19
#define UTH_DEF_PN_PFX           865

static TEXT output_str[256];


#define NUM_LEGAL_HD_NAMES 4
static const char *hd_names[NUM_LEGAL_HD_NAMES] = { "th_ht", "th_ac", "th_hit", "th_cs" };

/* Functional board list stuff */
enum
    {
    NEW_UTH_TAB_ENTRY,    /* This is a new entry with new data */
    UTH_FUNCTIONAL_BD    /* This is the same entry, with a new functional board */
    };

/* Set Stuff */
enum
    {
    INV_COMMA = TKN_MAX_TYP + 1,     /* ,  */
    INV_DOTDOT,                      /* .. */
    INV_LBRACK,                      /* [  */
    INV_RBRACK                      /* ]  */
    };

/* Database stuff */
#define DB_ENTRY_INCREMENT 20  /* How many entries to allocate at one time */
#define NUM_ENTRY_LISTS    37  /* Must be odd */
#define GET_HASH_BUCKET(bd_name) ((WORD) ( (uintptr_t) (bd_name)  % NUM_ENTRY_LISTS ))
typedef struct 
    {
    WORD            num_entries;
    UTH_TAB_ENTRY   *first_entry[NUM_ENTRY_LISTS]; /* The array of entry lists */
    TEXT            file_name[MAX_PNAME];  /* The file_name of the file being read */
    } UTH_DEF_TAB;



static UTH_DEF_TAB uth_static_table[NUM_UTH_DEF_TABS];

/* static PROTOTYPES */
static VOID uth_tab_destruct ( UTH_DEF_TAB *tab ) ;
static BOOL uth_tab_construct ( UTH_DEF_TAB *tab );
static FUNC_BD_LIST *add_func_board ( TEXT *bd_name, UTH_TAB_ENTRY *entry );
static BOOL read_uth_def_file (UTH_DEF_TAB *uth_tab);
static VOID get_set_entry ( CHAN_SET *input_set ) ;
static VOID add_inv_set ( INT start, INT end, CHAN_SET *input_set ) ;
static BOOL move_to_uth_def_table ( UTH_TAB_ENTRY *uth_tab_entry,
                                     UTH_DEF_TAB *uth_tab );
static UTH_TAB_ENTRY *find_uth_entry ( TEXT *actual_board, UTH_DEF_TAB *uth_tab );
static VOID dump_uth_header ( FILE *filevar, UTH_DEF_TAB *uth_tab ) ;
static VOID dump_uth_entry ( FILE *filevar, UTH_TAB_ENTRY *entry ) ;
extern "C" {
    static const char *inv_err_msg (COUNT  errnum );
           }
static INT  get_actual_func_bds ( TEXT **actual_board, TEXT **func_board );
static VOID get_the_rest_of_the_line ( TEXT *board, UTH_TAB_ENTRY *uth_tab_entry, LWORD cur_line );
static COUNT get_uth_pn_pfx ( UTH_TAB_ENTRY *entry );

/*
#define OUTPUT_SET(x) { if ( (x) ) { printf ( "\nLine %d, UTH_ENTRY = ", __LINE__ ); dump_uth_entry ( stdout, (x) );} }
*/


/*-h- BOOL uth_tab_entry_construct ( UTH_TAB_ENTRY *entry ) 
 * 
 *       *entry - self explanatory
 *
 *  This function serves the same function as a C++ constructor.
 *  It initializes the necessary fields, and calls any lower constructors.
 *  We are assuming here that the UTH_TAB_ENTRY is already allocated.
 *  True is returned if it is successful.
 */
BOOL uth_tab_entry_construct ( UTH_TAB_ENTRY *entry )
    {
    if ( ! entry ) return FALSE;
    if ( ! cs_init ( &(entry->variation), FALSE ) )  return FALSE;
    entry->next = NULL;
    entry->line_num = 0;
    entry->id = 0;
    entry->func_bd_list = NULL;
    entry->actual_board = NULL;
    entry->hd_type = NULL;
    return TRUE;
    }

/*-h- VOID uth_tab_entry_destruct ( UTH_TAB_ENTRY *entry ) 
 * 
 *       *entry - self explanatory
 *
 *  This function serves the same function as a C++ destructor.
 *  It calls any lower destructors.  We are assuming that the 
 *  UTH_TAB_ENTRY is freed after this.
 */
VOID uth_tab_entry_destruct ( UTH_TAB_ENTRY *entry )
    {
    FUNC_BD_LIST *save;
    FUNC_BD_LIST *link;
    
    if ( ! entry ) return;
    cs_setptr_destroy ( &(entry->variation) );
    entry->next = NULL;
    entry->line_num = 0;
    entry->id = 0;
    entry->actual_board = NULL;
    entry->hd_type = NULL;

    /* Free the linked list of functional boards */
    if ( entry->func_bd_list )
        {
        for (link = entry->func_bd_list; link != NULL; link = save )
            {
            save = link->next;
            free ( link );
            }
        }
    entry->func_bd_list = NULL;
    
    return;
    }

/*-h- static FUNC_BD_LIST *add_func_board ( TEXT *bd_name, UTH_TAB_ENTRY *entry ) 
 * 
 *       *bd_name - The name of the functional board to add to the list
 *       *entry   - The UTH_TAB_ENTRY to add to the list
 *
 *  This function adds a functional board to the head of the list for the 
 *  specific entry.  It returns the pointer to the new board, or NULL if there
 *  is a problem.
 */
static FUNC_BD_LIST *add_func_board ( TEXT *bd_name, UTH_TAB_ENTRY *entry )
    {
    FUNC_BD_LIST *link;
    FUNC_BD_LIST *cur;

    if ( ( ! bd_name ) || ( ! entry ) )  return NULL;

    cur = entry->func_bd_list;

    link = (FUNC_BD_LIST *) calloc ( 1, sizeof ( FUNC_BD_LIST ) );
    if ( ! link ) return NULL;

    entry->func_bd_list = link;
    link->next = cur;
    link->func_board = str2inv ( bd_name, NULL );

    return ( link ) ;
    }
    

/*-h- BOOL uth_tab_entry_copy ( UTH_TAB_ENTRY *copy ,
 *                                     UTH_TAB_ENTRY *orig ) 
 * 
 *    copy - The new uth_tab_entry to copy to
 *    orig - The existing one to copy from
 *
 *   This function copies one UTH_TAB_ENTRY to another.
 *   This includes a copy of any other allocated memory.
 *   It is assumed that both UTH_TAB_ENTRY's have already
 *   been constructed.  True is returned if all is ok.
 */
BOOL uth_tab_entry_copy ( UTH_TAB_ENTRY *copy ,
                                 UTH_TAB_ENTRY *orig )
    {
    WORD i;
    WORD setlen;
    FUNC_BD_LIST  *link;
    
    if ( ( ! copy ) || ( ! orig ) ) return FALSE;

    
    /* Clear the copy before writing to it */
    uth_tab_entry_destruct ( copy );
    uth_tab_entry_construct ( copy );
    
    
    copy->line_num = orig->line_num;
    copy->pn_pfx   = orig->pn_pfx;
    copy->id       = orig->id;
    copy->actual_board = str2inv (orig->actual_board, NULL );
#ifdef USE_UTH_HEAD_ARG
    copy->hd_type      = str2inv (orig->hd_type, NULL );
#endif
    /* Copy the func_board list to here */
    copy->func_bd_list = NULL;
    if ( orig->func_bd_list )
        {
        for ( link = orig->func_bd_list; link != NULL; link = link->next )
            {
            if ( ! add_func_board ( link->func_board, copy ) )  return FALSE;
            }
        }
    
    /* Now copy the channel set data from the orig to the copy */
    setlen = cs_size ( &(orig->variation) );
    for ( i = 1; i <= setlen; i++ )
        {
        if ( cs_isset ( &(orig->variation), i ) )
            {
    
            cs_set ( &(copy->variation), i );
    
            }
        }

    return TRUE;
    }


/*-h- static BOOL uth_tab_construct ( UTH_DEF_TAB *tab ) 
 * 
 *       *tab - the table to construct
 * 
 *  This function serves the same function as a C++ constructor.
 *  It initializes the necessary fields, and calls any lower constructors.
 *  We are assuming here that the UTH_DEF_TAB is already allocated.
 *  True is returned if it is successful.
 */
static BOOL uth_tab_construct ( UTH_DEF_TAB *tab )
    {
    INT i;
    
    if ( ! tab )   return FALSE;

    for ( i = 0; i < NUM_ENTRY_LISTS; i++ )
        {
        tab->first_entry [ i ] = NULL;
        }
    tab->num_entries = 0;
    tab->file_name[0] = '\0';
    return TRUE;
    }

/*-h- static VOID uth_tab_destruct ( UTH_DEF_TAB *tab ) 
 * 
 *       *tab - the uth_definitions table to destroy
 *
 *  This function serves the same function as a C++ destructor.
 *  It calls any lower destructors.  We are assuming that the 
 *  UTH_DEF_TAB is freed after this.
 */
static VOID uth_tab_destruct ( UTH_DEF_TAB *tab )
    {
    INT i;
    UTH_TAB_ENTRY *entry;
    UTH_TAB_ENTRY *link;
    UTH_TAB_ENTRY *save;

    if ( ! tab || tab->num_entries == 0) return;
    
    /* Free each entry in each linked list of entries */
    for ( i = 0; i < NUM_ENTRY_LISTS; i++ )
        {
        entry = tab->first_entry [ i ];
        if ( ! entry )  continue;

        for ( link = entry; link != NULL; link = save )
            {
            save = link->next;
            uth_tab_entry_destruct ( link );
            free ( link );
            }
        entry = NULL;
        }
    tab->num_entries = 0;
    tab->file_name[0] = '\0';
    return;
    }
    
/*-h- UTH_TAB_ENTRY *get_uth_entry_ptr ( INT which_db, WORD index )
 * 
 *       which_db - The uth_table database that is specified
 *       index    - The index of the entry in the entry array
 * 
 *  This function returns the address of the UTH entry given the
 *  uth database handle and the link number.  Since this is a non-flat
 *  database, we will just walk the list until we reach the end.
 *
 *  If something goes wrong,
 *  or if the end of the table is reached, NULL is returned.
 */
UTH_TAB_ENTRY *get_uth_entry_ptr ( INT which_db, WORD index )
    {
    UTH_DEF_TAB *this_uth_tab = NULL;
    WORD ct;
    WORD list;
    UTH_TAB_ENTRY *entry;
    UTH_TAB_ENTRY *link;
    

    if ( ( which_db >= NUM_UTH_DEF_TABS ) ||
         ( which_db < 0 ) )
        {
        return NULL;
        }
    this_uth_tab = &uth_static_table[which_db];

    if ( this_uth_tab->num_entries < index )  return NULL;
    
    /* Walk every list until we reach the ct'th element */
    ct = 0;
    for ( list = 0; list < NUM_ENTRY_LISTS; list++ )
        {
        entry = this_uth_tab->first_entry[list];
        for ( link = entry; link != NULL; link = link->next )
            {
            if ( ct == index )   return link;
            ct++;
            }
        }
    return NULL;
    }
    
/*-h- BOOL make_uth_database ( TEXT *file_name, INT which_db ) 
 * 
 *  *file_name  - The file to be read in and stored
 *  which_db   - Is this the LTX or user UTH table?
 *
 *  This function creates the uth_static_table by reading in
 *  the specified user testhead card definition table and storing
 *  it.  It returns TRUE if successful, and FALSE if not.
 */
BOOL make_uth_database ( TEXT *file_name, INT which_db )
    {
    BOOL         all_is_ok;
    UTH_DEF_TAB  *uth_tab = NULL;

    if ( ( which_db >= NUM_UTH_DEF_TABS ) ||
         ( which_db < 0 ) )
        {
        return FALSE;
        }

    /* If the table has any entries, free them & initialize the struct */
    uth_tab = &(uth_static_table[which_db] );
    if ( uth_tab->num_entries )
        {
        uth_tab_destruct ( uth_tab );
        }

    /* Call the constructor to initialize the table */
    if ( ! uth_tab_construct ( uth_tab ) )  return FALSE;
    
    /* Add the file_name to the struct */
    strncpy ( uth_tab->file_name, file_name, MAX_PNAME );

    all_is_ok = read_uth_def_file ( uth_tab );
    return all_is_ok;
    }
    


/*-h- static BOOL read_uth_def_file (UTH_DEF_TAB *uth_tab)
 *
 *  uth_tab       - The table to hold user testhead file entries.
 *  uth_def_file  - The complete path/file_name for the uth_definitions file.
 *
 *  Reads in the user user testhead definitions file and creates a table in
 *  the TCIF which holds it.
 *
 *  This routine will be used probably twice, one for LTX user test
 *  head cards, and one for customers' cards.
 */
static BOOL read_uth_def_file ( UTH_DEF_TAB *uth_tab)
    {
    FILE             *filevar = NULL ;
    TEXT             *str  = NULL;
    TEXT             buffer[MAX_LINE_SIZE] ;
    jmp_buf          err_buf ;
    INT              err ;
    BOOL             is_ok ;
    UTH_TAB_ENTRY    uth_tab_entry;
    UTH_TAB_ENTRY    *entry;
    TEXT             *uth_def_file = NULL;
    LWORD            cur_line = 1;
    INT              entry_type;
    TEXT             *actual_board;
    TEXT             *func_board  ;
    
    if ( ! uth_tab_entry_construct ( &uth_tab_entry ) ) return FALSE;
    
    uth_def_file = uth_tab->file_name;
    
    if ( debug_inventory )
        {
        pr ( P_BTUP | P_MSG,  ".. Reading uth_def file: %s\n", uth_def_file ) ;
        }
    
    /* Open uth_definition file.  */
    if ( !(filevar = fopen ( uth_def_file, "r" )) )
        {
        //yux: free uth_tab_entry
        uth_tab_entry_destruct(&uth_tab_entry);
        return ( NO ) ;
        }

    /* Set delimiters and initialize crate table pointer.  */   
    tkn_push ( TKN_CURRENT_VALS ) ;
    tkn_set_delims ( ", .. [ ]", INV_COMMA, INV_DOTDOT, INV_LBRACK, INV_RBRACK );
    tkn_set_errors ( inv_err_msg ) ;

    /* If there are no errors, this will remain YES */
    is_ok          = YES ;
    for (;;)
        {
        /* If an error is found, print out the line and the error found. */
        err = setjmp ( err_buf );
        if ( err )
            {
            pr ( P_BTUP | P_ERROR | P_IO, "ERROR - in file %s, Line %d: %s\n     -- %s\n", 
                      uth_def_file, cur_line, str, tkn_err_msg ) ;
            is_ok = NO ;   /* Register that there's an error */
            continue ;
            }
        tkn_set_longjmp ( err_buf ) ;

        /* Read in line from the uth_definition file and set it up as the
         * line to be tokenized.  If we hit the end of the file, move the
         * current uth_tab_entry to the table.
         */
        str = fgets (buffer, MAX_LINE_SIZE, filevar );
        if ( str )
            {
            buffer[strlen(buffer)-1] = '\0';
            }
        else
            {
            buffer[0] = '\0';
            break;
            }

        tkn_set_line ( str ) ;
        cur_line++;  /* Count the lines of the file */
        
        /* Process the line. */
        switch ( tkn_get () )
            {
            case TKN_ID:
                entry_type = get_actual_func_bds ( &actual_board, &func_board );
                if (  entry_type == NEW_UTH_TAB_ENTRY )
                    {
                    uth_tab_entry_destruct ( &uth_tab_entry );
                    if ( ! uth_tab_entry_construct ( &uth_tab_entry ) )
                        {
                        return FALSE;
                        }
                    if ( find_uth_entry ( actual_board, uth_tab ) )
                        {
                        tkn_error ( TKN_BD_ALREADY_DEFINED, tkn_cur_tok.str ) ;
                        }
                    get_the_rest_of_the_line ( actual_board, &uth_tab_entry, cur_line );
                    move_to_uth_def_table ( &uth_tab_entry, uth_tab );
                    }
                else   /* entry_type == UTH_FUNCTIONAL_BD */
                    {
                    entry = find_uth_entry ( actual_board, uth_tab );
                    /* We can't do a superset board if there is no main entry */
                    if ( ! entry )
                        {
                        tkn_error ( TKN_ACTUAL_BD_UNDEFINED, tkn_cur_tok.str ) ;
                        //free mem
                        uth_tab_entry_destruct(&uth_tab_entry);
                        return FALSE;
                        }
                    /* This appends functional boards to the specified entry */
                    if ( ! add_func_board ( func_board, entry ) )
                        {
                        //free mem
                        uth_tab_entry_destruct(&uth_tab_entry);
                        return FALSE;
                        }
                    }
                break ;
         
            case TKN_COMM:
            case TKN_EOL:
                break ;
         
            default:
                tkn_error ( TKN_INVALID_LINE, tkn_cur_tok.str ) ;
                break ;
            }
        }

    /* Close uth_definition file and return. */        
    fclose ( filevar ) ;
    tkn_pop () ;
    //free mem
    uth_tab_entry_destruct(&uth_tab_entry);
    return ( is_ok ) ;
    }


/*-h- static INT get_actual_func_bds ( TEXT **actual_board, TEXT **func_board ); 
 * 
 *       *actual_board - The first  entry on a line of the input file
 *       *func_board   - The second entry on a line of the input file
 *
 *  This function reads in the first two string entries.  It returns
 *  whether the two strings are equivalent ( NEW_UTH_TAB_ENTRY ) or
 *  not ( UTH_FUNCTIONAL_BD )
 */
static INT  get_actual_func_bds ( TEXT **actual_board, TEXT **func_board )
    {
    /* Copy in the actual name of the board */
    *actual_board = str2inv ( tkn_cur_tok.str, NULL );

   /* Copy in the the specified name of the board that this board
    *  can function as (superset board)
    */
    if ( tkn_get () != TKN_ID )
        {
        tkn_error ( TKN_BAD_BOARD_NAME, tkn_cur_tok.str ) ;
        }

    /* Copy in the actual name of the board */
    *func_board = str2inv ( tkn_cur_tok.str, NULL );

    /* If the boards have different names.  This means it is a functional board for
     * the same entry. 
     */
    if ( *actual_board != *func_board )  return UTH_FUNCTIONAL_BD;
    return NEW_UTH_TAB_ENTRY;
    }

    
/*-h- static VOID get_the_rest_of_the_line ( TEXT *board, UTH_TAB_ENTRY *entry,
 *                                            LWORD cur_line )
 * 
 *       board      - The board name to add
 *       *entry     - The entry we are adding to
 *       cur_line   - The current line number
 * 
 *  This file gets table entries from the file and fills in the
 *  uth_tab_entry structure.
 */
static VOID get_the_rest_of_the_line ( TEXT *board, UTH_TAB_ENTRY *entry,
                                        LWORD cur_line )
    {
#ifdef USE_UTH_HEAD_ARG
    COUNT          i;
#endif
    BOOL           is_legal_hd = FALSE;

    /* Copy in the actual and functional names of the boards.
    *  We've already checked that they are equal, so no need to check */
    entry->actual_board = str2inv ( board, NULL );

#ifdef USE_UTH_HEAD_ARG
    /* Copy in the head type */
    if ( tkn_get () != TKN_ID )
        {
        tkn_error ( TKN_BAD_HEAD_TYPE, tkn_cur_tok.str ) ;
        }

    /* Determine if the read-in head is a legal name for a head */
    for ( i = 0; i < NUM_LEGAL_HD_NAMES; i++ )
        {
        if ( ! strcmp ( tkn_cur_tok.str, hd_names[i] ) )
            {
            is_legal_hd = TRUE;
            break;
            }
        }
    if ( ! is_legal_hd )
        {
        tkn_error ( TKN_BAD_HEAD_TYPE, tkn_cur_tok.str ) ;
        }

    /* Copy in the head type */
    entry->hd_type = str2inv ( tkn_cur_tok.str, NULL );
#endif
    
    /* Now get the part number of the board */
    if ( tkn_get () != TKN_INT )
        {
        tkn_error ( TKN_BAD_PART_NUMBER, tkn_cur_tok.str ) ;
        }
    entry->id = (WORD) tkn_cur_tok.vals.intval;

    /* add part number prefix to the entry */
//     /* this is the version if the uth_definitions files will contain  part number prefixes
//     if ( tkn_get () != TKN_INT )
//         {
//         tkn_error ( TKN_INV_PN_PFX, tkn_cur_tok.str );
//         }
//     entry->pn_pfx = (WORD) tkn_cur_tok.vals.intval;
    
    /* this is the version without modifying uth_definitions files */
    entry->pn_pfx = get_uth_pn_pfx ( entry );

    /* Now get the set of legal variations of the board 
     *  Issues:
     *     1) What is the form that the inventory database takes sets
     *     2) Is there a different set input method.
     */
    get_set_entry ( &(entry->variation) );

    /* Store the line number if there is a runtime error */
    entry->line_num = cur_line;

    return;
    }

/*-h- static COUNT get_uth_pn_pfx ( UTH_TAB_ENTRY *entry )
 *
 * This routine returns the part number prefix for the uth entry
 */
static COUNT get_uth_pn_pfx ( UTH_TAB_ENTRY *entry )
    {
    switch( entry-> id )
        {
        case TYPE_AC_TH_TIME_ANA:
        case TYPE_UTH_VREF:
        case TYPE_UTH_VREF_SERVO:
        case TYPE_UTH_SERVO_CMP:
        case TYPE_UTH_SAMPVM:
        case TYPE_UTH_QDCL:
        case TYPE_UTH_HSDR:
        case TYPE_UTH_FILTER:
        case TYPE_TH_SM_UTH_FILT_AC_1:
        case TYPE_TH_SM_UTH_FILT_AC_2:
        case TYPE_UTH_TRIM_LOAD:
        case TYPE_UTH_ATTEN_GAIN:
        case TYPE_TH_SM_ATTEN_GAIN:
        case TYPE_UTH_HT_VMS_MUX:
            return UTH_DEF_PN_PFX;
        default:
            return 0;
        }
    }
 
    
/*-h- static VOID get_set_entry ( CHAN_SET *input_set ) 
 * 
 *   entry - The address of the current entry
 *
 *  This routine reads in and adds a set to the entry.
 */
static VOID get_set_entry( CHAN_SET *input_set )
    {
    INT   set_start;
    INT   set_end;
    COUNT tkn_type;
    BOOL  stay_in_loop = TRUE;
    
    /* Get the first bracket */
    if ( tkn_get () != INV_LBRACK )
        {
        tkn_error ( TKN_BAD_TOKEN, tkn_cur_tok.str ) ;
        }

    for ( ; stay_in_loop ; )
        {
        /* Get the first integer or end of expr */
        if ( tkn_get() != TKN_INT )
            {
            tkn_error ( TKN_BAD_SET_MEMBER, tkn_cur_tok.str ) ;
            }

        set_start = (INT) CONVERT_SET_ELEM ( tkn_cur_tok.vals.intval );
        
        /* Get either a ','  a '..', or a ']' */
        tkn_type = tkn_get();

        switch ( tkn_type )
            {
            case INV_RBRACK :
                add_inv_set ( set_start, set_start, input_set );
                stay_in_loop = FALSE;
                break;

            case INV_COMMA :
                add_inv_set ( set_start, set_start, input_set );
                break;

            case INV_DOTDOT :
                if ( tkn_get () != TKN_INT )
                    {
                    tkn_error ( TKN_BAD_SET_MEMBER, tkn_cur_tok.str ) ;
                    }
                set_end = (INT) CONVERT_SET_ELEM ( tkn_cur_tok.vals.intval );
                
                add_inv_set ( set_start, set_end, input_set );

                tkn_type = tkn_get();
                switch ( tkn_type )
                    {
                    case INV_RBRACK :
                        stay_in_loop = FALSE;
                    case INV_COMMA :             /* Fallthrough */
                        break;

                    default :
                        tkn_error ( TKN_BAD_SET_MEMBER, tkn_cur_tok.str ) ;
                        break;
                    }
                break;

            default :
                tkn_error ( TKN_BAD_SET_MEMBER, tkn_cur_tok.str ) ;
                break;
            }  /* end switch */
        }      /* end for */
    }  
                
                
/*-h- static VOID add_inv_set ( INT start, INT end, CHAN_SET *input_set ) 
 *
 *    start     - The starting bit to set
 *    end       - The last bit to set
 *    input_set - The set to put the range into
 *
 *  This routine adds a range of bits to the specified set
 */
static VOID add_inv_set ( INT start, INT end, CHAN_SET *input_set )
    {
    WORD i;

    /* End must be greater than start */
    if ( end < start )
        {
        tkn_error ( TKN_BAD_SET_VALUE, tkn_cur_tok.str ) ;
        }

    /* Add the new set elements */
    for ( i = (WORD)start; i <= (WORD)end; i++ )
        {
        cs_set ( input_set, i );
        }
    }



/*-h- BOOL is_a_uth_entry ( INT which_db, TEXT *board, WORD id, WORD var );
 * 
 *       which_db - The database to search, user or ltx
 *       *board   - The actual board name
 *       id       - The board id number
 *       var      - The board variation
 *
 *  This function returns a boolean indicating if the specified
 *  board is represented in the uth_definitions table.  
 */
BOOL is_a_uth_entry ( INT which_db, TEXT *board, WORD id, WORD var )
    {
    UTH_TAB_ENTRY *entry;

    /* Some unlikely combinations which vars are usually initialized to */
    if ( ( id == 0 ) && ( var == 0 ) )  return FALSE;
    if ( ( ! board ) || ( board[0] == '\0' ) ) return FALSE;
    
    entry = find_uth_entry ( board, &(uth_static_table[which_db]) );
    if ( ! entry )
        {
        return FALSE;
        }

    if ( ( id == ANY_OLD_ID ) || ( id == entry->id ) )
        {
        if ( ( var == ANY_OLD_VAR ) ||
             ( cs_isset ( &(entry->variation), CONVERT_SET_ELEM(var) ) ) )
            {
            return TRUE;
            }
        }
    return FALSE;
    }
    
/*-h- UTH_TAB_ENTRY *get_uth_entry ( INT which_db, TEXT *board ) 
 * 
 *       which_db - The database to search, user or ltx
 *       *board   - The actual board name
 *
 *  This function is a front end to the find_uth_entry() function.
 *  Null is returned if the board is not found.  The entry is returned if
 *  it is found.
 */
UTH_TAB_ENTRY *get_uth_entry ( INT which_db, TEXT *board )
    {
    return ( find_uth_entry ( board, &(uth_static_table[which_db]) ) );
    }


/*-h- static UTH_TAB_ENTRY *find_uth_entry ( TEXT *actual_board, UTH_DEF_TAB *uth_tab ) 
 * 
 *   *actual_board - The board entry to search for
 *   *uth_tab      - The uth table to look in
 *
 *  This function finds a uth entry in a uth table given it's actual_board name.
 *  It returns the address of the matching entry, or NULL if nothing was found.
 */
static UTH_TAB_ENTRY *find_uth_entry ( TEXT *actual_board, UTH_DEF_TAB *uth_tab )
    {
    WORD hash_index;
    UTH_TAB_ENTRY *link;
    TEXT *hash_str;
    
    /* Find out where to look in the uth_tab */
    hash_str = str2inv ( actual_board, NULL );
    hash_index = GET_HASH_BUCKET( hash_str );

    /* Loop to see if we found it */
    for ( link = uth_tab->first_entry[hash_index]; link != NULL; link = link->next )
        {
        //if all strings are hashed, we can just compare the hashed address
        if ( link->actual_board == hash_str )   return link;
        }
    return NULL;
    }

/*-h- static BOOL move_to_uth_def_table ( UTH_TAB_ENTRY *uth_tab_entry, UTH_DEF_TAB *uth_tab ); 
 * 
 *       uth_tab_entry - table entry to store in the table
 *       uth_tab       - pointer to the actual table
 *
 *   This function adds entries to the specified uth table.  It returns TRUE
 *   if successful.
 */
static BOOL move_to_uth_def_table ( UTH_TAB_ENTRY *uth_tab_entry, UTH_DEF_TAB *uth_tab )
    {
    WORD hash_index;
    TEXT str[MAX_PNAME];
    UTH_TAB_ENTRY *new_entry;
    UTH_TAB_ENTRY *first_entry;

    if ( ! uth_tab )  return FALSE;

    /* Create a new entry and copy the information to it */
    new_entry = (UTH_TAB_ENTRY *) calloc ( 1, sizeof ( UTH_TAB_ENTRY ) );
    if ( ! new_entry )  return FALSE;
    uth_tab_entry_copy ( new_entry, uth_tab_entry );
    uth_tab->num_entries++;

    /* Locate where it should go, and add the entry to the uth database
     *  by making it the head node of the list
     */
    hash_index = GET_HASH_BUCKET( new_entry->actual_board );
    first_entry = uth_tab->first_entry[hash_index];
    new_entry->next = first_entry;
    uth_tab->first_entry[hash_index] = new_entry;

    if ( debug_inventory )
        {
        pr ( P_BTUP | P_MSG,
             "\nLine = %d, pn_pfx=%d, id = %d, Actual bd = %s, Func bd list = %lx, Hd = %s, Chan set = %s" ,
             new_entry->line_num,
             new_entry->pn_pfx,
             new_entry->id,
             new_entry->actual_board,
             new_entry->func_bd_list,
             "N/A",
             cs_settoa ( str, MAX_PNAME, &(new_entry->variation) )
             ) ;
        }            

    return TRUE;
    }


/*-h- VOID dump_uth_db ( FILE *filevar, INT which_db ) 
 * 
 *   filevar  - Where to print it out
 *   which_db - Which db to print out
 *
 *   This function prints the uth_db out to the specified filevar.
 *   It assumes that the file is already open for writing
 */
VOID dump_uth_db ( FILE *filevar, INT which_db )
    {
    UTH_DEF_TAB   *uth_tab = NULL;
    UTH_TAB_ENTRY *entry = NULL;
    UTH_TAB_ENTRY *link;
    WORD list;
    
    uth_tab = &(uth_static_table[ which_db ]);

    dump_uth_header ( filevar, uth_tab );

    /* For every hash index, walk the linked list until we are done */
    for ( list = 0; list < NUM_ENTRY_LISTS; list++ )
        {
        entry = uth_tab->first_entry[list];
        for ( link = entry; link != NULL; link = link->next )
            {
            dump_uth_entry ( filevar, link );
            }
        }
    }



/*-h- static VOID dump_uth_header ( FILE *filevar, UTH_DEF_TAB *uth_tab ) 
 * 
 *   filevar  - Where to print it
 *   uth_tab  - Which table to print
 *
 *  This function prints out the header of the specified uth_def_table
 */ 
static VOID dump_uth_header ( FILE *filevar, UTH_DEF_TAB *uth_tab )
    {
    fprintf ( filevar, "\n");
    fprintf ( filevar, "UTH DATABASE FILE : %s\n", uth_tab->file_name );
    fprintf ( filevar, "-----------------------------------------------\n" );
    fprintf ( filevar, "  Number of entries = %6d\n", uth_tab->num_entries );
    fprintf ( filevar, "  Address of table  = %x\n", uth_tab->first_entry );
    fprintf ( filevar, "  NOTE: SETS WILL BE OFFSET BY 1 BECAUSE WE USE 0 AS THE %s\n",
                          "VALUE OF THE FIRST SET BIT" );
    fprintf ( filevar, "\n");
    fprintf ( filevar, "%32s %32s %10s %6s %6s %s\n",
              "Actual Board Name",
              "Functional Board Name",
              "Hd Type",
              "ID#",
              "Line #",
              "Variation Set");
    
    fprintf ( filevar, "%32s %32s %10s %6s %6s %s\n",
              "-----------------",
              "---------------------",
              "-------",
              "---",
              "------",
              "-------------");
    }
    

/*-h- static VOID dump_uth_entry ( FILE *filevar, UTH_TAB_ENTRY *entry ) 
 * 
 *  filevar  - Where to print it 
 *  entry    - Which entry to print
 *
 *  This function prints out a single entry in a uth_def_table
 */
static VOID dump_uth_entry ( FILE *filevar, UTH_TAB_ENTRY *entry )
    {
    FUNC_BD_LIST  *link;   /* a link in the linked list */
    TEXT          set_string[MAX_PNAME];

    /* Loop until we hit the end of the linked list of functional boards */
    for ( link = entry->func_bd_list; link != NULL; link = link->next )
        {
        if ( ! strcmp ( entry->actual_board, link->func_board ) )
            {
            fprintf ( filevar, "%32s %32s %10s %6d %6ld " ,
                      entry->actual_board ,    
                      link->func_board    ,    
                      "N/A"               ,    
                      entry->id           ,    
                      entry->line_num     );
        
            /* Get the string expressing the set */
            cs_settoa ( set_string, MAX_PNAME, &(entry->variation) );
        
            fprintf ( filevar, "%s\n", set_string );
            }
        else
            {
            fprintf ( filevar, "%32s %32s\n" ,
                      entry->actual_board ,
                      link->func_board );
            }
        }
    }
    
/*-h- static TEXT *inv_err_msg (COUNT  errnum )
 *
 *  Returns the error message associated with the error number.
 *  Returns NULL if error number undefined.
 *.....................................................................
 */
extern "C" {
static const char *inv_err_msg(COUNT errnum)
    {             
    switch ( errnum )
        {
        case TKN_INVALID_LINE:        return ( "Unknown identifier: %s" ) ;
        case TKN_BAD_BOARD_NAME:      return ( "Bad board name: %s" );
        case TKN_BAD_HEAD_TYPE:       return ( "Bad head type: %s" );
        case TKN_BAD_PART_NUMBER:     return ( "Bad part number: %s" );
        case TKN_BAD_TOKEN:           return ( "Bad token: %s" );
        case TKN_BAD_SET_MEMBER:      return ( "Bad set member: %s" );
        case TKN_BAD_SET_VALUE:       return ( "Bad set value: %s" );
        case TKN_ACTUAL_BD_UNDEFINED: return ( "Superset board not defined: %s" );
        case TKN_BD_ALREADY_DEFINED:  return ( "Board is already defined: %s" );
        case TKN_INV_PN_PFX:          return ( "Invalid part number prefix: %s" );
        
        default:                      return ( NULL ) ;
        }
    }

           }//end extern "C"
