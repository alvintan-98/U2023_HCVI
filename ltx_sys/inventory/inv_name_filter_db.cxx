//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// inv_name_filter_db.cxx  --  
//
// Separated the management of name_filter_db database from inv_board_database
// into this file
//////////////////////////////////////////////////////////////////////

//standard include
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

//LTX standard include

//subsystem include
#include "include/pr_libs.hxx"
#include "include/tester_board_database.hxx"

#include "inv_hash.h"


#define MAX_NAME_FILTER_LEN     256
#define BIG_CUT_STRING          "_BC_"

#define NUM_ENTRY_LISTS 103  /* Prime */
#define GET_HASH_BUCKET(id)  ((id) % NUM_ENTRY_LISTS )


/* The name filter database consists of an array of linked lists of entries */
typedef struct
    {
    NAME_FILTER_ENTRY *table[NUM_ENTRY_LISTS];    /* The database itself */
    COUNT             ct;        /* The number of entries starting at 0 */ 
    } NAME_FILTER_DBASE;

/* The name_filter database */
static NAME_FILTER_DBASE name_filter_db;

extern BOOL debug_inventory;

/*-h- static NAME_FILTER_ENTRY *find_clashing_entry ( NAME_FILTER_ENTRY *entry ) 
 * 
 *       *entry - The entry to check
 *
 *  This function ensures that all the boards in the name-filter-list
 *  are uniquely identified by their part-var combination.  If there is
 *  a clash, return the clashing link.
 */
static NAME_FILTER_ENTRY *find_clashing_entry ( NAME_FILTER_ENTRY *entry )
    {
    WORD              hash_bucket;
    NAME_FILTER_ENTRY *link = NULL;

    hash_bucket = GET_HASH_BUCKET (entry->id);
    for ( link = name_filter_db.table [ hash_bucket ];
          link != NULL;
          link = link->next )
        {
        /* If it is the same id, and if the var ranges overlap */
        if ( (entry->id == link->id) && (entry->pn_pfx == link->pn_pfx) )
            {
            if ( ( entry->var_max < link->var_min ) ||
                 ( entry->var_min > link->var_max ) )
                 {
                 continue;
                 }
            else
                {
                return link;
                }
            }
        }
    return NULL;
    }


/*-h- NAME_FILTER_ENTRY *private_add_to_name_filter ( NAME_FILTER_ENTRY *entry_to_add,
 *                                                    VOID **err_queue ) 
 *
 *  entry_to_add - The name and filter to add to the name_filter table
 *  err_queue    - The error queue for powerup
 *
 *  This routine copies the name & filter information from the temporary buffer
 * 'entry_to_add' to the name_filter table storage area.  It returns the 
 *  pointer to the entered name_filter database entry.  
 */
static NAME_FILTER_ENTRY *private_add_to_name_filter ( NAME_FILTER_ENTRY *entry_to_add,
                                                        VOID **/*err_queue*/ ) 
    {
    NAME_FILTER_ENTRY *new_entry = NULL;
    NAME_FILTER_ENTRY *list_head = NULL;
    NAME_FILTER_ENTRY *clashing_entry = NULL;
    WORD              hash_bucket;

    /* If there is a clashing entry already in the name_filter list,
     * don't add the new entry (unless it is a big-cut crate)
     */
    clashing_entry = find_clashing_entry ( entry_to_add );
    if ( ( clashing_entry ) &&
         (entry_to_add->id != TYPE_TH_SMHT_48_CRATE ) &&
         (entry_to_add->id != TYPE_TH_AC_160_CRATE )  &&
         (entry_to_add->id != TYPE_TH_SM_CRATE      ) )
         {

         /*
         pr (P_BTUP | P_IO,
            "\nThe attempted entry %s clashes with \nexisting entry %s, part %d-%d\n%s",
            entry_to_add->name,
            clashing_entry->name,
            clashing_entry->pn_pfx,
            clashing_entry->id,
            "Entry not added\n"
            );
        pr_queue_add ( err_queue, P_BTUP,
            "The attempted entry %s clashes with \n*    existing entry %s, part %d-%d\n%s",
            entry_to_add->name,
            clashing_entry->name,
            clashing_entry->pn_pfx,
            clashing_entry->id,
            "*    Entry not added\n"
            );
        */
            
         return NULL;
        }

    /* Create the new entry and copy the contents of the input entry to it */
    new_entry = (NAME_FILTER_ENTRY *) calloc (1, sizeof( NAME_FILTER_ENTRY ) );
    if ( ! new_entry )   return NULL;
    *new_entry = *entry_to_add;
    
    /* Now figure out where it goes in the database, and put it there */
    hash_bucket = GET_HASH_BUCKET (new_entry->id);
    list_head = name_filter_db.table [ hash_bucket ];
    new_entry->next = list_head;
    name_filter_db.table [ hash_bucket ] = new_entry;
    
    if ( debug_inventory )
    {
        printf ( " Add new entry into name_filter database:\n");
        printf ( "  name= %s,"    , new_entry->name );
        printf ( "  filter= %s,"  , new_entry->filter );
        printf ( "  pn_pfx=%6d,"  , new_entry->pn_pfx );
        printf ( "  id=%6d,"      , new_entry->id );
        printf ( "  var_min=%6d," , new_entry->var_min );
        printf ( "  var_max=%6d," , new_entry->var_max );
        printf ( "\n" );
        }

    name_filter_db.ct ++;
    return (new_entry);
    }

/*-h- BOOL move_to_name_filter_table ( TEXT *name, TEXT *filter, WORD pn_pfx, WORD id, 
 *                                     WORD var_min, WORD var_max, VOID **err_queue )
 *
 *  name     - The name of the board
 *  filter   - The filter string for the board
 *  pn_pfx   - The part number prefix
 *  id       - The part number of the board
 *  var_min  - The minimum variation to match this board
 *  var_max  - The maximum variation to match this board
 *  
 *  This routine takes outside requests to add board names/filters to the
 *  name_filter_list.  This will primarily be used by the hardware prober.
 */
BOOL move_to_name_filter_table(TEXT *name, const char *filter, WORD pn_pfx, WORD id, 
                             WORD var_min, WORD var_max, VOID **err_queue)
    {
    BOOL ret_status = FALSE;
    NAME_FILTER_ENTRY entry;

    entry.namelen = strlen ( name ) + 1;
    entry.name = str2inv ( name, NULL );
    entry.filterlen = strlen ( filter ) + 1;
    entry.filter = str2inv ( filter, NULL );
    entry.pn_pfx = pn_pfx;
    entry.id = id;
    entry.var_min = var_min;
    entry.var_max = var_max;
    entry.next = NULL;

    if ( private_add_to_name_filter ( &entry, err_queue ) )  ret_status = TRUE;

    return ret_status;
    }
    
/*************************************************************/
/* The Board Database functions for adding names and filters */
/*************************************************************/
/*-h- BOOL read_in_board_names ( TEXT *name_filter_list, VOID **err_queue ) 
 * 
 * name_filter_list - the filename that is the name_filter_list
 * err_queue        - The powerup error message queue
 *
 * This function reads in the board names and filters into the
 * name_filter database.
 */
BOOL read_in_board_names ( TEXT *name_filter_list, VOID **err_queue )
    {
    NAME_FILTER_ENTRY buffer;
    TEXT   bd_name [MAX_NAME_FILTER_LEN] = "";
    TEXT   filter  [MAX_NAME_FILTER_LEN] = "";
    FILE   *binfile;

    /* Check for the existence of the file */
    if ( ! ( binfile = fopen ( name_filter_list, "rb" ) ) )
        {
        pr ( P_BTUP | P_IO, (TEXT *)"Can't find file: %s\n", 
                         name_filter_list );
        pr_queue_add (err_queue, P_BTUP, (TEXT *)"Can't find file: %s\n", 
                                 name_filter_list );
        return FALSE;
        }
    
    /* Load in the binarily compiled name_filter list file */ 
    while ( !feof ( binfile ) )
        {
        buffer.name = NULL;
        buffer.filter = NULL;
        buffer.id = 0;
        buffer.var_min = 0;
        buffer.var_max = 0;
        
        if  ( ( fread ( &buffer.namelen  , sizeof ( WORD ) , 1, binfile ) ) &&
              ( fread ( bd_name          , buffer.namelen  , 1, binfile ) ) && 
              ( fread ( &buffer.filterlen, sizeof ( WORD ) , 1, binfile ) ) && 
              ( fread ( filter           , buffer.filterlen, 1, binfile ) ) &&
              ( fread ( &buffer.pn_pfx   , sizeof ( WORD ) , 1, binfile ) ) &&
              ( fread ( &buffer.id       , sizeof ( WORD ) , 1, binfile ) ) && 
              ( fread ( &buffer.var_min  , sizeof ( WORD ) , 1, binfile ) ) && 
              ( fread ( &buffer.var_max  , sizeof ( WORD ) , 1, binfile ) ) )
            {           
            buffer.name   = str2inv ( bd_name, NULL );
            buffer.filter = str2inv ( filter , NULL );
            private_add_to_name_filter ( &buffer, err_queue );
            }
        else 
            {
            /* If an fread is bad, either it is the end of the file, or a 
             * problem in the file.  Either way, we want to get out with 
             * what we have.
             */
            break;
            }
        }

    fclose ( binfile );
    return TRUE;
    }



            
/*-h- VOID add_ptrs_if_match ( NAME_FILTER_ENTRY *entry, VOID **err_queue ) 
 *
 *  buf - a temporary buffer that holds the information for the line in the
 *           file.
 *  err_queue        - The powerup error message queue
 * 
 * This routine compares the read-in line information for name and filter
 * strings to the boards in the board database.  If a match exists, the
 * strings will be added to the hash table, and the pointers will be stored
 * in the board table.
 *
 */
static BOOL is_big_cut_match ( NAME_FILTER_ENTRY *buffer,
                                WORD cn,
                                SLOT_DATA *bdb_ptr,
                                VOID **err_queue );

//debug file info
//static const char *name_filter_dbg = "/tmp/name_filter_dbg";
//static FILE *nfd = NULL;
static VOID add_ptrs_if_match ( NAME_FILTER_ENTRY *entry, VOID **err_queue )
    {
    //fprintf(nfd, "Entry: %-20s - %-20s\n", entry->name, entry->filter);
    
    INT n = 0;
    SLOT_DATA *bdb_ptr = 0;
    CRATE_DATA *crate = NULL;

    //loop on all crate, check the backplane and the board_data of the crate
    for ( n = 0; n < CRATE_DATA_TBL_SIZE; n++ )
        {
        if ((crate = get_crate(n)))
            {
            WORD ct = crate->board_ct;
			for (int j = 0; j < ct; j++)
				{
				bdb_ptr = crate->board_data + j;

                if (!bdb_ptr || bdb_ptr->name_filter) //if name filter if already set, skip it
                    continue;

                if ( ( bdb_ptr->data.id == entry->id ) &&
                     ( bdb_ptr->data.pn_pfx == entry->pn_pfx) )
                    {
                    if ( ( bdb_ptr->data.variation <= entry->var_max ) &&
                         ( bdb_ptr->data.variation >= entry->var_min ) )
                        {
                        //fprintf(nfd, "\t%-3d %-3d \n", n, bdb_ptr->slot);
                        //check the board name against the filter name, if mismatch,
                        //the device type for this board may be wrong already that
                        //generated pwrup error, issue fatal error
                        /*if (bdb_ptr->bd_name && entry->name && strcmp(bdb_ptr->bd_name, entry->name) != 0)
                            {
                            pr (P_BTUP, " ... Warning: Board in crate %d slot %d has configuration error, name '%s' does not match"
                                " it's legal name '%s'\n",
                                crate->num, j + 1, bdb_ptr->bd_name, entry->name);
                            pr_queue_add (err_queue, P_BTUP, crate->num, j + 1, "board name does not match it's legal name, pwrup may be incorrect!\n");
                            }
                        else*/ if ( is_big_cut_match ( entry, n, bdb_ptr, err_queue ) )
                            {
                            bdb_ptr->name_filter = entry;
                            }
                        }
                    }
                }
            }
         }

    }

/*-h- BOOL is_big_cut_match ( NAME_FILTER_ENTRY *buffer, 
 *                            WORD cn, SLOT_DATA *bdb_ptr,
 *                            VOID **err_queue )
 * 
 * buf -  a temporary buffer that holds the information for the line in the file.
 * cn  -  crate num
 * bdb_ptr - The pointer to an entry in the board database.
 * err_queue     - The powerup error message queue
 * 
 * At this point, we have a match on id and variation range.  We just need to
 * figure out if the backplane is a big_cut crate, and if so, does it match with
 * the input string.  The sieves here go as follows:
 *     If it is not a backplane, we're done. (TRUE)
 *     If it is not a big cut crate, we're done. (TRUE)
 *     If both the string and the database entries are big cut, (TRUE)
 *     If neither the string nor the database entries are big cut, (TRUE)
 *     else, FALSE 
 *
 * As a side note, we determine the crate's big_cut'edness by testing to
 * see if the lambda power backplane is in slot 100.  
 */
static BOOL is_big_cut_match ( NAME_FILTER_ENTRY *buffer,
                                WORD cn,
                                SLOT_DATA *bdb_ptr,
                                VOID **/*err_queue */)
    {
    TEXT *string_is_big_cut = 0;
    BOOL crate_is_big_cut = FALSE;

    /* If it is not a backplane, return TRUE */
    if ( bdb_ptr->slot != SLOT_BP )                         
        {
        return TRUE;
        }

    /* If it is not a potential big-cut crate, return TRUE */
    if ( (buffer->id != TYPE_TH_SMHT_48_CRATE ) &&
         (buffer->id != TYPE_TH_AC_160_CRATE )  &&
         (buffer->id != TYPE_TH_SM_CRATE      ) )
        {
        return TRUE;
        }

    /* Look for a big-cut indication in the string */
    string_is_big_cut = (TEXT *) strstr ( (char *) buffer->name, BIG_CUT_STRING );

    SLOT_DATA *s100 = find_slot(cn, SLOT_P100);
    /* If there is nothing in the slot, then it is not a big_cut crate.  This 
     * can happen if it is an original HT_96_CRATE, which has no slot 100
     */
    if ( ! s100 )
        {
        crate_is_big_cut = FALSE;
        }
    /* If there is a board in the slot, then check if it is a lambda power
     * backplane (big-cut).
     */
    else
        {
        crate_is_big_cut = ( s100->data.id == TYPE_TH_LAMBDA_PWR_BP );
        }
   
    /* if the input name and the hardware identity match, return TRUE */
    if ( (   string_is_big_cut   &&    crate_is_big_cut  ) ||
         (( !string_is_big_cut ) && ( !crate_is_big_cut )) )   
        {
        return TRUE;
        }

    /* Alas, the string is not a match for the crate */
    return FALSE;
    }


/*-h- BOOL add_board_names_to_board_database ( VOID **err_queue ) 
 * 
 *       **err_queue - The powerup error queue
 * 
 *  This function adds the board names and filters from the name-filter
 *  database to the board database.
 *
 *  Note: because of the way it was designed, this function is very ineffcient
 *  in that it has to search the entire board database for a match
 */
BOOL add_board_names_to_board_database ( VOID **err_queue )
    {
    NAME_FILTER_ENTRY  *link;
    INT    n;

    //nfd = fopen(name_filter_dbg, "w");
    
    /* Go through the name_filter list and see if each entry matches a board
     * in the board database.
     */
    for ( n=0; n < NUM_ENTRY_LISTS; n++ )
        {
        for ( link = name_filter_db.table[n]; link != NULL; link = link->next )
            {
            add_ptrs_if_match ( link, err_queue );
            }
        }

    //fclose(nfd);
    
    return TRUE;
    }

/* BOOL name_filter_in_table( TEXT *name, TEXT *filter, WORD pn_pfx, WORD id, WORD var_min, WORD var_max )
 *
 * returns TRUE if the given entry is already  present in the name_filter table
 */
BOOL name_filter_in_table(TEXT *name, const char *filter, WORD pn_pfx, WORD id, WORD var_min, WORD var_max)
    {
    BOOL ret_status = FALSE;
    NAME_FILTER_ENTRY entry;

    entry.namelen = strlen ( name ) + 1;
    entry.name = str2inv ( name, NULL );
    entry.filterlen = strlen ( filter ) + 1;
    entry.filter = str2inv ( filter, NULL );
    entry.pn_pfx = pn_pfx;
    entry.id = id;
    entry.var_min = var_min;
    entry.var_max = var_max;
    entry.next = NULL;

    if ( find_clashing_entry ( &entry ) )  ret_status = TRUE;

    return ret_status;
    }
    
/*-h- VOID dump_name_filter_db ( FILE *output ) 
 * 
 *  This function prints the entire name_filter database
 */
VOID dump_name_filter_db ( FILE *output ) 
    {
    NAME_FILTER_ENTRY  *link;
    INT n;
    
    fprintf ( output, "\nNAME_FILTER DATABASE CONTENTS:");
    fprintf ( output, "\n------------------------------");
    fprintf ( output, "\nNumber of names present - %d", name_filter_db.ct );
    fprintf ( output, "\n\n");
    
    for ( n=0; n < NUM_ENTRY_LISTS; n++ )
        {
        for ( link = name_filter_db.table[n]; link != NULL; link = link->next )
            {
            fprintf ( output,  "  name=%s,"    , link->name );
            fprintf ( output,  "  filter=%s,"  , link->filter );
            fprintf ( output,  "  pn_pfx= %d," , link->pn_pfx );
            fprintf ( output,  "  id= %d,"     , link->id );
            fprintf ( output,  "  var_min= %d,", link->var_min );
            fprintf ( output,  "  var_max= %d,", link->var_max );
            fprintf ( output,  "\n" );
            }
        }
    }

/*-h- VOID extm_name_in_table ( TEXT *name ) 
 * 
 *  This function checks the entire name_filter database for the name
 *  used by extm inventory
 */
BOOL extm_name_in_table ( TEXT  *name ) 
    {
    NAME_FILTER_ENTRY  *link;
    INT n;
    
    for ( n=0; n < NUM_ENTRY_LISTS; n++ )
        {
        for ( link = name_filter_db.table[n]; link != NULL; link = link->next )
            {

            if (! strcmp (link->name,name))
                {
                return TRUE;
                }
            }
        }
    return FALSE;
    }


//
// Local Variables:
// c-file-style: "envision"
// End:
//

