/*******************************************************************************
 *             Copyright 1997, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * tc_inventory_iudb.c  --  Database and routines for IU information
 * 
 *******************************************************************************
 *
 *  Revisions:
 *
 *  99-09-20    gjr     Added calls to TMs to add/destroy iu databases.
 *  98-08-31    ll      Memory leak in the tc_iu_db_destroy() corrected
 */

/* THE TC IU DATABASE : DESIGN
 *
 * The tc iu database is a local cache in the TC of a small
 * subset of the information stored in the TCIF iu database.  This was
 * created because the lookup on these iu's had to occur very quickly.
 *
 * This database is designed for the following:
 *     1) Read-in of data from the TCIF
 *     2) Fast searching for data in the database
 *     3) The ability to store and serve channel information on IU's
 *     4) Keep as much of its operations private as possible.
 *
 * These goals are met with the structures and layout of the file.
 * The database is a non-flat arrangement that consists, per head,
 * of an array of linked lists of IU entries.  The index of the array
 * is a hash of the name of the board.  The hash allows for speedy
 * lookup of a board, provided one knows its name.
 *
 * Each entry consists of an iu name and the set of complete channels.
 * This code can be optionally expanded to include the boards as well,
 * but that would take a lot of memory.
 */
#include <stdio.h>  
#include <stdlib.h>  
#include <string.h>  
        
#include "include/status.h"
#include "include/inventory_sts.h"
#include "include/tc_bif_structs.h"
#include <sys/types.h>

/* Database stuff */
#define MAX_CHARS_IN_SET   60
#define NUM_ENTRY_LISTS    37  /* Must be odd, should be prime */
#define GET_HASH_BUCKET(iu_char_sum) ( (iu_char_sum) % NUM_ENTRY_LISTS )

#define MAKE_EVEN(x) (((x)&1)?((x)+1):(x))

extern BOOL using_sim;

typedef struct _tc_iu_entry
    {
    struct _tc_iu_entry  *next;
    TEXT                 iu_name[MAX_BD_NAME_LEN];
    TC_STACK_SET         iu_set;
    } TC_IU_ENTRY;

typedef struct
    {
    TC_IU_ENTRY *first_entry[NUM_ENTRY_LISTS];
    WORD        num_entries;
    } TC_IU_DATABASE;

/* One database for each head.  Leave database[0] blank, so we can call them
 * out as database[head].
 */
static TC_IU_DATABASE *tc_iudb = { NULL};

/************** static PROTOTYPES ****************/
static TC_IU_ENTRY *find_iudb_entry_in_db(const char *iu_name);
static WORD inv_iu_hash(const char *in_string);
/************ IUDB ENTRY CREATION/DESTRUCTION COMMANDS **********************/

/*-h- static TC_IU_ENTRY *tc_iu_entry_create ( TEXT *iu_name, TC_STACK_SET in_set ) 
 * 
 *       *iu_name - The iu name
 *       in_set   - The set of complete channels
 *
 *  This function creates and initializes a new iu entry.
 */



/************ IUDB CREATION/DESTRUCTION COMMANDS **********************/


    

/************ IUDB ENTRY ADDITION COMMANDS **********************/
            
/*-h- static TC_IU_ENTRY *find_iudb_entry_in_db ( TEXT *iu_name) 
 * 
 *       *iu_name     - The name of the IU
 *
 *  This function walks a linked list of database entries until it finds
 *  a match.  If no match is found, NULL is returned.
 */
static TC_IU_ENTRY *find_iudb_entry_in_db(const char *iu_name)
    {
    TC_IU_ENTRY *link;
    WORD        h_index;
    TC_IU_ENTRY *first_entry;

    if ( ( ! iu_name ) || ( iu_name [0] == '\0' ) )  return NULL;
    
    if(tc_iudb == NULL)
        return NULL;
    /* Find the head of the list, and see if the iu_name has an entry */
    h_index = inv_iu_hash ( iu_name );
    first_entry = tc_iudb->first_entry[h_index];

    /* Walk the list until we find either a match, or the end of the list */
    for ( link = first_entry; link != NULL; link = link->next )
        {
        if ( ! strcmp ( iu_name, link->iu_name ) )  return link;
        }

    return NULL;
    }


/*-h- static WORD inv_iu_hash ( TEXT *in_string ) 
 * 
 *       *in_string - The string to generate a hash for
 *
 *  This function hashes the input string by adding the
 *  chars in the string (up to 6 chars) and mod'ing it
 *  by some prime.
 */
static WORD inv_iu_hash(const char *in_string)
    {
    WORD i;
    WORD sum_char = 0;

    for ( i = 0; in_string[i] != '\0'; i++ )
        {
        sum_char += (WORD) in_string[i];
        }

    return ( GET_HASH_BUCKET( sum_char ) );
    }


/************ IUDB QUERY COMMANDS **********************/

/*-h- TC_STACK_SET *tc_inv_iu_all_chans ( TEXT *iu_name,
 *                                               LWORD *status )
 * 
 *       *iu_name - The name of the IU
 *       *status  - The status returned.
 *
 *  This function returns the address of the channel set that is associated
 *  with the specified IU/head.  It returns NULL if the IU is not found.
 */
TC_STACK_SET *tc_inv_iu_all_chans(const char *iu_name, LWORD *status)
    {
    TC_IU_ENTRY *entry;

    if ( ! iu_name )   
        {
        if ( status )     *status = INVENTORY_BAD_IU_NAME;
        return NULL;
        }


    entry = find_iudb_entry_in_db ( iu_name);
    if ( entry )
        {
        return ( &(entry->iu_set) );
        }
    return NULL;
    }




/************ IUDB DUMP COMMANDS ***********************/

