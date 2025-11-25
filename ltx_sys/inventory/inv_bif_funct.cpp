/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_bif_funct.c - API routines for the inventory project
 *
 *  Revision History:                                                   
 *
 *  99-08-26    yux     Purify: free junk in iu_get_handles to prevent MLK
 *                      also fix the error in function make_empty_inv_list
 *  97-08-12    gjr     Added tcif_inv_get_all_crates
 *  97-02-20    gjr     Added TC status argument to routines
 *  97-01-28    gjr     Separated tcif_inv_select_boards into a wrapper
 *                      routine and the inv_select_boards private function.
 *                      Modified arguments to tcif_restricted_get_boards to use
 *                      inv_select_boards.  Also made all the weird
 *                      syntax work for this bif.
 *  96-10-21    gjr     Created
 */

#include  <stdlib.h>
#include <ctype.h>
#include  <sys/param.h>
#include  <string.h>

#include "include/inventory_sts.h"
#include "include/inv_top_manager.h"
#include "include/proc_args.hxx"
#include "include/pr_libs.hxx"
#include "include/ltx_names.h"
#include "inv_hash.h"               /* |- These support the general tools */
#include "inv_iu_database.h"
#include "include/inv_bif_funct.h"
#include "include/bd_utils.hxx" //for get_serial_num_text()
#include "include/strlib.h"

#include "include/status_text.h"


//#include "include/tcif.h"           /* These two give the pr () function */
//#include "include/tcif_lib_global.h"

#ifndef isdigit
#define isdigit(c)  ('0' <= (c) && (c) <= '9')
#endif


const WORD CHAN1 = 0x0001;


/*
 ***********************************************************************
 * static FUNCTION PROTOTYPES
 ************************************************************************/
static WORD *iu_get_handles ( IU_DATA *iu, CHAN_SET *iu_chans, WORD *ct ); //a better version of the above func
static BDB_REF *iu_get_refs ( IU_DATA *iu, CHAN_SET *iu_chans, WORD *ct ); //return board references instead of handle
static INV_LIST *handles_to_inv_list ( BDHANDLE *handles, WORD ct ); //a better version of the above func
static WORD *inv_get_all_handles ( WORD *ct ); //a better version of the above func
static VOID free_entire_list ( GENERIC_LIST *node );
static VOID inv_all_iu_board_chans(const char *iu_name, WORD handle,
                                      INV_SET *tc_chans);
static VOID make_empty_inv_set  ( INV_SET *set_ptr );
static VOID make_empty_inv_list ( INV_LIST *list_ptr );

//IMPORT(unknown origin) TEXT *tester_dir;  

/************************************************************************
 * IU DATABASE-ORIENTED FUNCTIONS 
 ************************************************************************/

/*-h- VOID inv_all_chans ( TEXT *iu_name,
 *                              INV_SET *tc_chans, LWORD *status )
 * 
 *   iu_name    - The string which is the inventory unit name
 *   tc_chans   - The set of channels present on an IU (to output)
 *   status     - The TC status argument
 *
 * This routine returns all the complete channels present for a given
 * Inventory Unit .  To do so, it has to go through the following
 * steps:
 *    1) Turn the iu_name into a hash table string address 
 *    2) Convert the head number into a database number
 *    3) Calloc space for the iu_chans set, and transform it from the
 *       IU database CHAN_SET format to the INV_SET format
 *
 * NOTE: This routine callocs tc_chans, which must be 
 *       freed outside this routine.
 */
VOID inv_all_chans(const char *iu_name,
                     INV_SET *tc_chans, LWORD *status)
    {
    TEXT *      hashed_iu_name;  /* The hash table address of the IU name */
    IUDB_HANDLE  iu_database;     /* The IU database corresponding to the head */
    IU_DATA      *iu_returned;    /* The pointer to the IU in the database */

    *status = STS_OK;

    /* If the string is not in the hash table, then the configurator
     * never saw it!  There must be a typo in the test program - fault
     */
    if ( ! is_string_in_hash_table ( iu_name ) )
        {
        *status = INVENTORY_BAD_IU_NAME;
        }

    if ( STS_OK != *status )
        {        
        /* Override the fault on bad name, to accomadate EXTM IU's
         * it simply means the IU is not present.
         * Fault on all other statuses.
         */
        if ( *status == INVENTORY_BAD_IU_NAME   ) 
            *status = STS_OK;  
        make_empty_inv_set( tc_chans );
        return ;
        }

    //need to hash string so we can compare address
    hashed_iu_name = str2inv( iu_name, NULL );

    iu_database = get_iu_database ( );

    iu_returned =  iudb_get_iu ( hashed_iu_name, iu_database );

    /* If the iu is not in the list, return an IU with no channels. */
    if ( ! iu_returned )
        {
        make_empty_inv_set( tc_chans );
        }
    else
        {
        chan_set_to_tc_stack_set ( iu_returned->complete_chan, tc_chans );
        }

    return ;
    }


/*-h- VOID scm_inv_chans ( TEXT *iu_name,BOOL connect, 
 *                         INV_SET *scm_chans, WORD scm_part,WORD scm_var, 
 *                         WORD sa_part,WORD sa_var, LWORD *status )    
 * 
 *  *iu_name   - The string which is the inventory unit name
 *  connect    - The boolean for connect thur SA or not
 *  scm_chans  - The set of channels on an IU, that the scm/sa support(to output)
 *  scm_part   - The scm part id
 *  scm_var    - The scm variation 
 *  sa_part    - The socket adapter part id
 *  sa_var     - The socket adapter variation 
 *  *status    - The status returned from the TCIF
 *
 * This routine returns all the channelssupported by the SA/SCM combo present for a given
 * Inventory Unit .  
 * NOTE: This routine callocs scm_chans, which must be 
 *       freed outside this routine.
 */
VOID scm_inv_chans ( BOOL connect, TEXT *iu_name, 
                          INV_SET *scm_chans, WORD scm_part,WORD scm_var, 
                          WORD sa_part,WORD sa_var, LWORD *status )    
    {
    FILE *scm_ascfile = NULL;
    TEXT read_line[80] = "";
    WORD file_part,file_var;
    WORD dut_part;
    TEXT *scm_part_ptr = NULL;
    TEXT *dut_base_ptr = NULL;
    TEXT *scm_var_ptr = NULL;
    TEXT *scm_pfx_ptr = NULL;
    TEXT *scm_iu_ptr = NULL;
    TEXT *scm_chan_ptr = NULL;
    const char *tester_name;
    WORD  part_to_find,var_to_find;
    INV_SET core_chans = {0,NULL};
    INV_SET exact_chans = {0,NULL};
    INV_SET combo_chans = {0,NULL};
    INV_SET conn_chans = {0,NULL};
    WORD tc_words = 0;
    BOOL core_is_done = FALSE; 
    BOOL exact_is_done= FALSE; 
    BOOL scm_done = FALSE;
    BOOL sa_done =TRUE;
    COUNT chan_ctr;
    TEXT scm_filename[MAX_FNAME];
    TEXT sys_filename[MAX_FNAME];
    BOOL is_scm;
    COUNT white;
    LWORD local_sts = STS_OK;
    char* l;

    *status = STS_OK;

    if (connect)  sa_done =FALSE;
          
    tester_name = leafname (tester_dir); 
    
    cpy_str (scm_filename, MAX_FNAME, LTX_TESTERS,"/",tester_name, "/pwrup/scm_inventory",  NULL);
    cpy_str (sys_filename, MAX_FNAME, LTX_SYS,"/scm_inventory",  NULL);
    
    if (!(scm_ascfile = fopen ( scm_filename, "rb" )) )
         if (!(scm_ascfile = fopen ( sys_filename, "rb" )))    
             local_sts = INVENTORY_SCM_FILE_NOT_PRESENT;
        
    if (local_sts == STS_OK)
        {
        /* Scan in the date from the file */
        while (fgets(read_line, 80, scm_ascfile) != NULL)
            {
            //process line by line
            white=0;            
            while ( iswhite(read_line[white]) )     
               white++; 

            if (read_line[white]== '#' || !*read_line)
                continue; /*skip comments */

            if(strstr(read_line,"SCM_BEGIN"))
                {
                fgets (read_line, 80, scm_ascfile); /* complete this line */
                if (scm_done)
                    continue;   
                part_to_find = scm_part;
                var_to_find = scm_var;
                is_scm = TRUE;
                }
            else if (strstr(read_line,"SA_BEGIN"))
                {               
                fgets (read_line, 80, scm_ascfile); /* complete this line */
                if (sa_done)
                    continue;                
                part_to_find = sa_part;
                var_to_find = sa_var;
                is_scm = FALSE;
                }
            else
                continue;

            white=0;            
            while ( iswhite(read_line[white]) )     
                white++; 

            if (read_line[white]== '#' || !*read_line)
                continue; /*skip comments */


            scm_pfx_ptr= NULL;
            scm_part_ptr= NULL;
            scm_var_ptr=  NULL;

            scm_pfx_ptr= strtok_r (read_line, "-", &l);
            scm_part_ptr= strtok_r (NULL, "-", &l);
            scm_var_ptr= strtok_r (NULL, " ", &l);    
            

            if ( (!scm_var_ptr || ! scm_part_ptr) )
                continue;
            file_part=0;
            for ( ; isdigit(*scm_part_ptr); scm_part_ptr++)
                {
                file_part = (10 * file_part) + (*scm_part_ptr - '0');
                }                   
            file_var=0;
            for ( ; isdigit(*scm_var_ptr); scm_var_ptr++)
                {
                file_var = (10 * file_var) + (*scm_var_ptr - '0');
                }                   

            if (is_scm)  /* we need to get dut base # */
                {    
                fgets (read_line, 80, scm_ascfile);   /*complete this line */
                dut_part=0;
                dut_base_ptr=NULL;
                dut_base_ptr= strtok_r (read_line, " ", &l);  /* We have an scm, get dut base #*/
                for ( ; isdigit(*dut_base_ptr); dut_base_ptr++)
                    {
                    dut_part = (10 * dut_part) + (*dut_base_ptr - '0');
                    }      
                }

            if ( (file_part == part_to_find) && ((file_var == var_to_find) || (file_var == 0)) )
                {
                if ( (file_var!=var_to_find) && (!is_scm))
                    continue; /* We need exact match on SA */
                
                if (connect && (dut_part != sa_part) && (is_scm)) /* sa installed not correct one */
                    { 
                    sa_done =TRUE;
                    scm_done =TRUE;  
                    local_sts = INVENTORY_SCM_NOT_PRESENT;
                    break;
                    }


                while (fgets(read_line, 80, scm_ascfile) != NULL)
                    { 
                    white=0;            
                    while ( iswhite(read_line[white]) )     
                        white++; 

                    if (read_line[white] == '#' || !*read_line)
                        continue; /*skip comments */

                    if ( (strstr(read_line, "SCM_END")) || ( strstr(read_line, "SA_END") ) )/* No channels for this IU */
                        {
                        fgets (read_line, 80, scm_ascfile); /* complete this line */
                        break;
                        }

                    scm_iu_ptr= strtok_r (read_line, " ", &l);
                    scm_chan_ptr= strtok_r (NULL," ", &l);
         
                    if ( ! strcmp (scm_iu_ptr,iu_name) ) /* Get connected channels from file */
                        {
                        if (is_scm)
                            {
                            if (file_var == 0)  /*Get core channels */
                                {
                                if (! ltx_strtoset (scm_chan_ptr, &core_chans ) )
                                    local_sts = INVENTORY_SCM_FILE_BAD;
                                core_is_done = TRUE;
                                if (scm_var  ==  0 || exact_is_done)
                                    scm_done = TRUE;
                                break;
                                } 
                            else  /* We have an exact match */
                                {
                                if (! ltx_strtoset (scm_chan_ptr, &exact_chans ))
                                    local_sts = INVENTORY_SCM_FILE_BAD;
                                exact_is_done = TRUE;
                                if (core_is_done)
                                    scm_done = TRUE;
                                break;
                                }
                            } 
                        else /*SA check */
                            {
                            if ( ! ltx_strtoset (scm_chan_ptr, &conn_chans ) )
                                local_sts = INVENTORY_SCM_FILE_BAD;
                            sa_done=true;
                            break; /* We are done */
                            }

                        }
                    } /* End IU inner fgets while loop */
                if (scm_done && sa_done)
                    break; /*We are done with all */
                else
                    continue;
                }
            } /* End IU outer fgets while loop */
        fclose (scm_ascfile);
        }


    if (local_sts != STS_OK)
        {
        make_empty_inv_set( scm_chans );
        if (conn_chans.set_data)   free (conn_chans.set_data) ;
        if (combo_chans.set_data)  free (combo_chans.set_data) ;
        if (core_chans.set_data)   free (core_chans.set_data) ;
        if (exact_chans.set_data)  free (exact_chans.set_data) ;
            
        if ( debug_inventory ) 
            pr (P_BTUP, "scm_inv_chans failed: status code %s\n",dsp_status_text (local_sts));

        return ;
        }

    if (core_chans.set_data)  /*we have a core chans*/
        {
        if (exact_chans.set_data)   /*we have a core + var specific chans*/
            {
            combo_chans.set_size =  core_chans.set_size <= exact_chans.set_size ? exact_chans.set_size : core_chans.set_size ;

            tc_words = SET_NUM_WORDS(combo_chans.set_size);
            combo_chans.set_data = (WORD *) calloc ( ( sizeof(WORD) / sizeof(BYTE) ),  
                                                     tc_words );
            if (!combo_chans.set_data )
                {
                local_sts = INVENTORY_ALLOCATION_ERROR;
                }

            for ( chan_ctr = 1; chan_ctr <= combo_chans.set_size; chan_ctr++ )
                {
                if ( ltx_isset_element ( &core_chans, chan_ctr )  ||
                     ltx_isset_element ( &exact_chans, chan_ctr ) )
                    {
                    if (!ltx_set_element ( chan_ctr,  &combo_chans ) )
                        local_sts = INVENTORY_ALLOCATION_ERROR;
                    }
                }
            } 
        else   /* Just use core chans */
            {
            combo_chans.set_size =  core_chans.set_size ;
            tc_words = SET_NUM_WORDS(core_chans.set_size);
            combo_chans.set_data = (WORD *) calloc ( ( sizeof(WORD) / sizeof(BYTE) ),  
                                                     tc_words );
            if (!combo_chans.set_data )
                {
                local_sts = INVENTORY_ALLOCATION_ERROR;
                }

            for ( chan_ctr = 1; chan_ctr <= core_chans.set_size; chan_ctr++ )
                {
                if ( ltx_isset_element ( &core_chans, chan_ctr ) )
                    {
                    if (!ltx_set_element ( chan_ctr,  &combo_chans ) )
                        {
                        local_sts = INVENTORY_ALLOCATION_ERROR;
                        }
                    }
                }
            }

        if (connect && conn_chans.set_data)  /* Combine combo and connect */
            {
            scm_chans->set_size =  conn_chans.set_size <= combo_chans.set_size ? combo_chans.set_size : conn_chans.set_size ;

            tc_words = SET_NUM_WORDS(scm_chans->set_size);
            scm_chans->set_data = (WORD *) calloc ( ( sizeof(WORD) / sizeof(BYTE) ),  
                                                        tc_words );
            if (!scm_chans->set_data )
                {
                local_sts = INVENTORY_ALLOCATION_ERROR;
                }

            for ( chan_ctr = 1; chan_ctr <= scm_chans->set_size; chan_ctr++ )
                {
                if ( ltx_isset_element ( &conn_chans, chan_ctr ) || ltx_isset_element ( &combo_chans, chan_ctr ) )
                    {
                    if (!ltx_set_element ( chan_ctr,  scm_chans ) )
                        {
                        local_sts = INVENTORY_ALLOCATION_ERROR;
                        }
                    }
                }
            }
        else  /*Make scm_chans from combo*/
            {
            if (combo_chans.set_data)  /* Combine combo and connect */
                {
                scm_chans->set_size =  combo_chans.set_size ;
                tc_words = SET_NUM_WORDS(combo_chans.set_size);
                scm_chans->set_data = (WORD *) calloc ( ( sizeof(WORD) / sizeof(BYTE) ),  
                                                        tc_words );
                if (!scm_chans->set_data )
                    {
                    local_sts = INVENTORY_ALLOCATION_ERROR;
                    }
    
                for ( chan_ctr = 1; chan_ctr <= combo_chans.set_size; chan_ctr++ )
                    {
                    if ( ltx_isset_element ( &combo_chans, chan_ctr ) )
                        {
                        if (!ltx_set_element ( chan_ctr,  scm_chans ) )
                            {
                            local_sts = INVENTORY_ALLOCATION_ERROR;
                            }
                        }
                    }
                }
            }
        }

   
    if (conn_chans.set_data)   free (conn_chans.set_data) ;
    if (combo_chans.set_data)  free (combo_chans.set_data) ;
    if (core_chans.set_data)   free (core_chans.set_data) ;
    if (exact_chans.set_data)  free (exact_chans.set_data) ;

    return ;
    }


 
/*-h- VOID inv_get_iu_board_handles (TEXT *iu_name, INV_SET *tc_chans, TEXT *filter,
 *                             INV_LIST *bd_list, LWORD *status) 
 *                        
 *
 *   iu_name        - The Inventory Unit name string
 *   tc_chans       - The set of channels input to the function ( tc format )
 *   filter         - The filter string for paring down output handles
 *   bd_list        - The list of board handles output by the function
 *   status         - The status variable for the TC
 * 
 * This function takes in an inventory unit name and channel set, and head,
 * and returns a list of board handles.  If the empty channel set is
 * specified, then all the channels are implied.
 *
 * NOTE: This routine callocs a WORD array (bd_list->list_data) which must be freed 
 *       outside this routine.
 *
 * Note: cadence only support WORD list, this function only works for board "handle"
 */
VOID inv_get_iu_board_handles (TEXT *iu_name, INV_SET *tc_chans, TEXT *filter,
                    INV_LIST *bd_list, LWORD *status)
    {
    CHAN_SET     *iu_chans = NULL;    /* The IU database format of the tc_chans info */
    TEXT *       hashed_iu_name;      /* The IU name address in the hash table       */
    IUDB_HANDLE  iu_database;         /* The iu database for the head                */
    WORD         *bd_handles = NULL;  /* The iu database format for the handle list  */
    WORD         hdl_ct = 0;          /* how many board handles are there            */
    IU_DATA      *iu_returned = NULL; /* The pointer to the IU in the IU database    */
    INV_LIST     *pre_bd_list = NULL; /* The pointer to the list of handles
                                       * before it is pared down by the filter       */
    *status = STS_OK;

    if ( ( ! tc_chans )           ||
         ( ! iu_name  )           ||
         ( ! filter   ) )
        {
        *status = INVENTORY_ALLOCATION_ERROR;
        }


    /* If it isn't the ALL_FILTERS filter, the "" filter, or is not
     * in the hash table, fault.
     */
    if ( ( strcmp ( filter, ALL_FILTERS )       ) && 
         ( ! is_string_in_hash_table ( filter ) ) && 
         ( strcmp ("", filter ) ) 
       )
        {
        *status = INVENTORY_BAD_FILTER_NAME;
        }

    /* If the strings are not in the hash table, then the configurator
     * never saw it!  There must be a typo in the test program - fault
     */
    if ( ! is_string_in_hash_table ( iu_name ) )
        {
        *status = INVENTORY_BAD_IU_NAME;
        }
    else
        {
        hashed_iu_name = str2inv( iu_name, NULL );        
        if ( 0 == strcmp ( hashed_iu_name, ALL_BOARDS ) )
            {
            if ( ( strcmp ( filter, ALL_FILTERS )       )  || 
                 ( ! ( 1 == tc_chans->set_size )        )  ||
                 ( ! tc_chans->set_data                 )  ||  /* When '[]' is specified */
                 ( ! ( CHAN1 == *(tc_chans->set_data) ) ) ) 
                { 
                *status = INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS;
                }
            }
        }

    if ( STS_OK != *status )
        {        
        /* Override the fault on bad name, to accomadate EXTM IU's
         * it simply means the IU is not present.
         * Fault on all other statuses.
         */
        if ( *status == INVENTORY_BAD_IU_NAME   ) 
            *status = STS_OK;  
        make_empty_inv_list ( bd_list );

        return;
        }

    /* If they want all the boards in the tester, then don't even mess
     * with the iu_database.  If there are any args besides "all", fault */
    if ( 0 == strcmp ( hashed_iu_name, ALL_BOARDS ) )
        {
        bd_handles = inv_get_all_handles (&hdl_ct);               /* get bd handles */
        pre_bd_list = handles_to_inv_list ( bd_handles, hdl_ct );  /* convert list fmt */
        bd_list->list_size = pre_bd_list->list_size;
        bd_list->list_data = pre_bd_list->list_data;
        free(bd_handles); //free mem
        return;
        }        

    iu_database = get_iu_database ();

    iu_returned = iudb_get_iu ( hashed_iu_name, iu_database );

    if (!iu_returned) /*If the IU doesn't exist*/
        {
        make_empty_inv_list ( bd_list );
        return;
        }
    
    /* This 'if' implements the ('[]' = all the channels) argument. */
    if ( 0 == tc_chans->set_size )
        {
        iu_chans = cs_create( TRUE );
        }
    else
        {
        iu_chans = tc_stack_set_to_chan_set ( tc_chans );
        }

    if ( !iu_chans )  /* If no memory was allocated for chans, 
                       * it has no boards.
                       */
        {
        make_empty_inv_list ( bd_list );
        return;
        } 

    bd_handles = iu_get_handles ( iu_returned, iu_chans, &hdl_ct );  /* get bd handles */

    pre_bd_list = handles_to_inv_list ( bd_handles, hdl_ct );       /* convert list fmt */

    inv_select_boards ( pre_bd_list, filter, bd_list, status );  /* pare down by filter */

    /* Clean up the memory used */
    cs_destroy ( iu_chans );
    free(bd_handles); //free mem
    free( pre_bd_list->list_data );
    free( pre_bd_list );

    return;
    }

/*-h- BDB_REFS* inv_get_iu_board_refs (TEXT *iu_name, INV_SET *tc_chans, TEXT *filter,
 *                             WORD *count, BOOL *newmem, LWORD *status) 
 *                        
 *
 *   iu_name        - The Inventory Unit name string
 *   tc_chans       - The set of channels input to the function ( tc format )
 *   filter         - The filter string for paring down output handles
 *   count          - the number of board references
 *   newmem         - tell if new memory is allocated
 *   status         - The status variable for the TC
 * 
 * This function takes in an inventory unit name and channel set, and head,
 * and returns an array of board references.
 *
 * NOTE: This routine may allocate new memory of a WORD array, please check "newmem" after return
 *       to tell if need to free memory
 *
 * Note: cadence only support WORD list, this function 
 */
BDB_REF* inv_get_iu_board_refs(const char *iu_name, INV_SET *tc_chans, const char *filter,
                    WORD *ct, BOOL *newmem, LWORD *status)
    {
    CHAN_SET     *iu_chans = NULL;    /* The IU database format of the tc_chans info */
    TEXT *       hashed_iu_name;      /* The IU name address in the hash table       */
    IUDB_HANDLE  iu_database;         /* The iu database for the head                */
    BDB_REF      *board_refs = NULL;
    IU_DATA      *iu_returned = NULL; /* The pointer to the IU in the IU database    */
                                      /* before it is pared down by the filter       */
    *status = STS_OK;
    *ct = 0; //just be sure

    if ( ( ! tc_chans )           ||
         ( ! iu_name  )           ||
         ( ! filter   ) )
        {
        *status = INVENTORY_ALLOCATION_ERROR;
        }


    /* If it isn't the ALL_FILTERS filter, the "" filter, or is not
     * in the hash table, fault.
     */
    if ( ( strcmp ( filter, ALL_FILTERS )       ) && 
         ( ! is_string_in_hash_table ( filter ) ) && 
         ( strcmp ("", filter ) ) 
       )
        {
        *status = INVENTORY_BAD_FILTER_NAME;
        }

    /* If the strings are not in the hash table, then the configurator
     * never saw it!  There must be a typo in the test program - fault
     */
    if ( ! is_string_in_hash_table ( iu_name ) )
        {
        *status = INVENTORY_BAD_IU_NAME;
        }
    else
        {
        hashed_iu_name = str2inv( iu_name, NULL );        
        if ( 0 == strcmp ( hashed_iu_name, ALL_BOARDS ) )
            {
            if ( ( strcmp ( filter, ALL_FILTERS )       )  || 
                 ( ! ( 1 == tc_chans->set_size )        )  ||
                 ( ! tc_chans->set_data                 )  ||  /* When '[]' is specified */
                 ( ! ( CHAN1 == *(tc_chans->set_data) ) ) ) 
                { 
                *status = INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS;
                }
            }
        }

    if ( STS_OK != *status )
        {
        return NULL;
        }

    /* If they want all the boards in the tester, then don't even mess
     * with the iu_database.  If there are any args besides "all", fault */
    if ( 0 == strcmp ( hashed_iu_name, ALL_BOARDS ) )
        {
        board_refs = get_board_bdb_refs(ct); //get everything
        if (newmem)
            *newmem = FALSE;
        return board_refs;
        }        

    iu_database = get_iu_database ();

    iu_returned = iudb_get_iu ( hashed_iu_name, iu_database );

    //if iu_returned is NULL, no need to do anything
    if (!iu_returned)
        return NULL;
    
    /* This 'if' implements the ('[]' = all the channels) argument. */
    if ( 0 == tc_chans->set_size )
        {
        iu_chans = cs_create( TRUE );
        }
    else
        {
        iu_chans = tc_stack_set_to_chan_set ( tc_chans );
        }

    if ( ! iu_chans ) //no mem allocated for iu_chans
        {
        return NULL;
        } 

    board_refs = iu_get_refs (iu_returned, iu_chans, ct);
    BDB_REF *sel_board_refs = inv_select_boards ( board_refs, filter, ct, status );  /* pare down by filter */

    /* Clean up the memory used */
    cs_destroy ( iu_chans );

    free(board_refs); //free mem
    
    if (newmem)
        *newmem = TRUE;

    return sel_board_refs; //return filtered out boards
    }

/*-h- BOOL inv_get_iu_board_data ( IUBdInfo &object_out, TEXT *iu_name, TEXT *filter = "control" )
 *  object_out      - the object to be filled with the information (for envision use)
 *  iu_name         - the name of the IU we want
 *  filter          - the filter used to select boards ("control" is default)
 *
 * This routines fills the object_out with the information regarding given IU and its boards selected
 * by the filter.
 * Beware that the memory is allocated inside this function but classes destructors takes care of that
 * In case non empty object has been passed to this function - it's contents is lost and filled with new data
 * The contents of non-empty object is not changed if any error occured
 * The function returns TRUE on success, FALSE on any error
 *
 * Note: this function is copied from inv_fusion.c and modified to be a direct call from envision to
 * cadence - yux 08/15/2002
 */
BOOL inv_get_iu_board_data ( IUBdInfo &object_out, TEXT *iu_name, TEXT *filter )
    {
    STS                         sts;
    
    /* initialize object's data */
    if( !( object_out.set_iu_data ( iu_name, filter, sts )  &&  sts.ok() ) )
        {
        return FALSE;
        }

    return TRUE;

    }

/*-h- BOOL inv_iu_present ( TEXT *iu_name, INV_SET *tc_chans, 
                                 LWORD *status)
 *
 *   iu_name       - The Inventory Unit name string
 *   tc_chans      - The set of channels input to the function
 *   status        - The status variable for the TC
 *
 * This function tells whether a given Inventory Unit is present.  TRUE
 * is returned if it is.  FALSE is returned if it isn't present on all
 * the channels specified.  Note that if the empty set is input [], the
 * IU will always be found.
 *
 * The following steps occur in the routine:
 *     1. Get the iu from the iu database
 *     2. Turn the INV_SET format into the CHAN_SET format in iu_chans
 *     3. AND the channels to check for with the channels that are in 
 *            the tester.  This finds the channels in common.
 *     4. XOR the result from the above with the channels desired.  If
 *            the result is NOT zero, then they are different sets.  This
 *            means that all the channels asked for were not there.
 */
BOOL inv_iu_present (const char *iu_name, INV_SET *tc_chans, 
                     LWORD *status)
    {
    TEXT *      hashed_iu_name;        /* The IU name address in the hash table       */
    IUDB_HANDLE  iu_database;           /* The iu database for the head                */
    IU_DATA      *iu_returned = NULL;   /* The pointer to the IU in the IU database    */
    CHAN_SET     *iu_chans = NULL;      /* The IU database format of the tc_chans info */
    CHAN_SET     *result = NULL;        /* Local chan_set to allow 2-step mask compare */
    CHAN_SET     *result2 = NULL;       /* Local chan_set to allow 2-step mask compare */
    BOOL         not_match;             /* True if there is not a match between masks  */

    *status = STS_OK;


    /* If the string is not in the hash table, then the configurator
     * never saw it!  There must be a typo in the test program - fault
     *
     * Not necessarily - if the IU name is not found, then the IU does not exist,
     * it should just return NO and not set status, even if the user has a typo -
     * so what, why it has to fault? - yux 07/26/2002 - new process model
     */
    if ( ! is_string_in_hash_table ( iu_name ) )
        {
        //*status = INVENTORY_BAD_IU_NAME;
        return FALSE;
        }

    /*if ( STS_OK != *status )
        {
        return FALSE;
        }*/

    hashed_iu_name = str2inv( iu_name, NULL );

    iu_database = get_iu_database ();

    iu_returned = iudb_get_iu ( hashed_iu_name, iu_database );

    if ( (! iu_returned) || (! iu_returned->complete_chan) )
        {
        return FALSE;
        }

    if (ltx_set_is_empty (*tc_chans) )   /*Added for SPR 104650  */
        {
        //pr (P_LTX_ALL, " Hey we got an empty set, don't even bother\n");
        return FALSE;
        }

    iu_chans = tc_stack_set_to_chan_set ( tc_chans ); 

    /* First find the channels in common with the complete channel set */
    result = cs_create( FALSE );
    cs_op( iu_chans, AND, iu_returned->complete_chan, result );

    /* Then xor the input set with the intersection of the complete and
     * input sets.  If the answer is nonzero, then the result of the AND
     * operation did not contain all the channels of the input set.
     */
    result2 = cs_create( FALSE );
    not_match = cs_op( iu_chans, XOR, result, result2 );

    cs_destroy ( result );
    cs_destroy ( result2 );
    cs_destroy ( iu_chans );
    
    return ( ! not_match ) ;
    }
    

/*-h- VOID inv_restricted_board_chans ( TEXT *iu_name, WORD handle,
                      INV_SET *chan_set_out, LWORD *status)
 *
 *   iu_name        - The Inventory Unit name string
 *   bd_list        - The list of board handles output by the function
 *   chan_set_out   - The channel set to output
 *   status        - The status variable for the TC
 *
 * This bif has two separate functionalities, depending upon the handle 
 * specified.  If the handle has a value of COMPLETE_IU_CHANS, then
 * the function will get the complete channels of the IU on the specified
 * head.  Otherwise, it will get the channels of the IU (complete or 
 * incomplete) on the head specified which the board specified contributes to.
 * The test and split of functionality occurs in this routine.
 *
 * NOTE: This routine callocs a WORD array (chan_set_out->set_data) which must 
 *       be freed outside this routine.
 */
VOID inv_restricted_board_chans(const char *iu_name, WORD handle,
                 INV_SET *chan_set_out, LWORD *status )
    {
    INV_SET chan_buf;

    /* initialize chan_buf */
    memset(&chan_buf, 0, sizeof (INV_SET));

    *status = STS_OK;
    if (  ( COMPLETE_IU_CHANS != handle ) &&
          ( ! is_a_legal_bd_handle ( handle ) ) )
        {
        *status = INVENTORY_BAD_BOARD_HANDLE;
        }

    /* If the string is not in the hash table, then the configurator
     * never saw it!  There must be a typo in the test program - fault
     */
    if ( ! is_string_in_hash_table ( iu_name ) )
        {
        *status = INVENTORY_BAD_IU_NAME;
        }

    if ( STS_OK != *status )
        {   
        /* Override the fault on bad name, to accomadate EXTM IU's
         * it simply means the IU is not present.
         * Fault on all other statuses.
         */
        if ( *status == INVENTORY_BAD_IU_NAME   ) 
            *status = STS_OK;  
        make_empty_inv_set ( chan_set_out );
        return;
        }

    /* If we are talking about the complete IU */
    if ( COMPLETE_IU_CHANS == handle ) 
        {
        inv_all_chans ( iu_name, &chan_buf, status );
        }
    /* If we are talking about a board contribution to an IU */
    else 
        {
        inv_all_iu_board_chans ( iu_name, handle, &chan_buf);
        }

    chan_set_out->set_size = chan_buf.set_size;
    chan_set_out->set_data = chan_buf.set_data;

    }


/************************************************************************
 * BOARD DATABASE-ORIENTED FUNCTIONS 
 ************************************************************************/


/*-h- VOID inv_select_boards ( INV_LIST *handles_in,
 *                                  TEXT     *filter, 
 *                                  INV_LIST *handles_out,
 *                                  LWORD *status )
 * 
 *     handles_in   - The list of handles input
 *     filter       - The filter string to use to select the boards
 *     handles_out  - The (smaller) list of boards output
 *     status       - The TC status argument
 *
 * Select a list of boards given the handles and the filter
 *
 * NOTE: MEMORY IS ALLOCATED TO THE HANDLES_OUT->LIST_DATA FIELD,
 *       WHICH MUST BE FREED BY THE CALLER. 
 */
VOID inv_select_boards ( INV_LIST *handles_in, 
                              const char *filter,
                              INV_LIST *handles_out,
                              LWORD    *status  )
    {
    GENERIC_LIST *local_handles = NULL; /* local list of handles                    */
    GENERIC_LIST *next = NULL;     /* One list item used to reformat to INV_LIST    */
    INV_BD_INFO  filter_out;       /* The filter coming back from the board db      */
    int          n;                //changed from WORD to int, otherwise n >=0 is always true!
    INT          is_filter_match;  /* If the filter string input matches the board
                                    * handle filter */
    *status = STS_OK;
    
    /* If any of the fields don't exist, return an allocation error */
    if ( (! filter) || (! handles_in) || (! handles_out) )
        {
        *status = INVENTORY_ALLOCATION_ERROR ;
        return;
        }

    make_empty_inv_list ( handles_out );

    /* The next couple of checks are for bif faulting */
    /* Check the filter  */
    if ( ( strcmp ( "", filter )                ) &&
         ( strcmp( ALL_FILTERS, filter )        ) &&
         ( ! is_string_in_hash_table ( filter ) )    /* Do this last so the 
                                                      * hash doesn't see "" */
       )
        {
        *status = INVENTORY_BAD_FILTER_NAME;  
        }

    /* Check for valid board handles */
    for ( n = 0; n < handles_in->list_size; n++) 
        {
        if ( ! is_a_legal_bd_handle ( handles_in->list_data[n] ) )
            {
            *status = INVENTORY_BAD_BOARD_HANDLE ;
            break;
            }
        }

    if ( *status != STS_OK ) 
        {
        return;
        }

    /* If an empty list is passed in, let handles_out stay empty
     * and get out of here.  An empty list is a valid input 
     */
    if ( ! ( handles_in->list_data && handles_in->list_size ) )
        {
        return;
        }

    /* Check to see if the board database board filter matches the input
     * filter.  If there is no filter specified, match all the boards.
     * Build a list of those boards that match and keep a count of them.
     */
    for ( n = 0; n < handles_in->list_size; n++) 
        {
        inv_get_board_info ( handles_in->list_data[n], &filter_out,
                                      ID_BD_FILTER );

        is_filter_match = ( (strcmp( filter_out.filter, filter ) == 0)  ||
                            (strcmp( ALL_FILTERS, filter ) == 0 ) );

        if ( is_filter_match )
            {
            //note: list_add add the item at the beginning, i.e. reversed order
            local_handles = list_add ( local_handles, &(handles_in->list_data[n]) );    
            handles_out->list_size++;
            }
        }         

    if (handles_out->list_size > 0) //only do it if anything after filter
        {
        /* Now copy the list into an INV_LIST array and return it */
        handles_out->list_data = (WORD *) calloc ( handles_out->list_size, 
                                                   sizeof (WORD) );
    
        if ( ! handles_out->list_data )
            {
            free_entire_list ( local_handles );
            STS sts = STS_DIE;
            sts.error ( INVENTORY_STS, (TEXT *)" out of memory, calloc failed\n" );
            return;
            }

        //since the local_handles are in reverse order, here we need to reverse it again to
        //get the right order
        for ( n = handles_out->list_size - 1, next = local_handles; n >= 0; n--) 
            {
            handles_out->list_data[n] = *( (WORD *) list_data ( next ) );
            next = list_next ( next );
            }
        free_entire_list ( local_handles ); 
        }
        
    return;
    }

/*-h- BDB_REF* inv_select_boards ( BDB_REF *refs_in,
 *                                  TEXT     *filter, 
 *                                  WORD     *ct,
 *                                  LWORD *status )
 *
 *     refs_in      - the array of board references
 *     filter       - The filter string to use to select the boards
 *     ct           - the number in and then as return
 *     status       - The TC status argument
 *
 * Select a list of boards given the references and the filter,
 * return the filtered array
 *
 */
BDB_REF* inv_select_boards ( BDB_REF *refs_in,
                              const char *filter,
                              WORD     *ct,
                              LWORD    *status  )
    {
    //make sure *ct is not zero, or if inputs don't exist, return an allocation error */
    if (*ct == 0 || !refs_in)
        return NULL;
    
    WORD         n;
    WORD count   = 0; 
    SLOT_DATA    *board = NULL;
    TEXT         *bd_filter = NULL;
    BDB_REF      *refs_out = (BDB_REF *)calloc(*ct, sizeof(BDB_REF)); //maximum possible
    BOOL          is_filter_match = NO;  /* If the filter string input matches the board
                                    * handle filter */
    *status = STS_OK;

    /* The next couple of checks are for bif faulting */
    /* Check the filter  */
    if ( ( strcmp ( "", filter )                ) &&
         ( strcmp( ALL_FILTERS, filter )        ) &&
         ( ! is_string_in_hash_table ( filter ) )    /* Do this last so the 
                                                      * hash doesn't see "" */
       )
        {
        *status = INVENTORY_BAD_FILTER_NAME;  
        }

    if ( *status != STS_OK ) 
        {
        return NULL;
        }


    /* Check to see if the board database board filter matches the input
     * filter.  If there is no filter specified, match all the boards.
     * Build a list of those boards that match and keep a count of them.
     */
    for ( n = 0; n < *ct; n++) 
        {
        board = get_board_from_bdb_ref(refs_in[n]);
        if (!board || !board->name_filter)
            continue;

        is_filter_match = ( (strcmp( board->name_filter->filter, filter ) == 0)  ||
                            (strcmp( ALL_FILTERS, filter ) == 0 ) );

        if ( is_filter_match )
            refs_out[count++] = refs_in[n];
        }         

    //reclaim memory
    if (count < *ct)
        {
        //note: the realloc manual says if "count" is zero and refs_out is not null, the memory
        //it points to will be freed; however, the return value is not specified so we have to
        //explicitly do it - yux 07/01/2002
        if (count > 0)
            refs_out = (BDB_REF *)realloc(refs_out, count * sizeof(BDB_REF));
        else
            {
            free(refs_out );
            refs_out = NULL;
            }
        }

    *ct = count; //update new count
    
    return refs_out;
    }

/************************************************************************
 * static FUNCTIONS (UTILITIES & STUFF)
 ************************************************************************/

 

/*-h- WORD *iu_get_handles ( IU_DATA *iu, CHAN_SET *iu_chans, WORD *ct )
 *
 *  iu             - The iu we are gathering handles for 
 *  iu_chans       - The set of channels from the Cadence program
 *  ct             - the address of the number of handles to return
 *
 *  This function is the same as above but returns an array instead of list
 */
static WORD *iu_get_handles ( IU_DATA *iu, CHAN_SET *iu_chans, WORD *ct )
    {
    GENERIC_LIST   *next; 
    IU_DATA_BOARD  *bd_info;    /* The moving pointer to each board in the IU      */
    CHAN_SET       *junk;       /* I don't care about this value                   */
    BOOL is_a_board_we_want;
    WORD           *handles = NULL;
    WORD           alloc_num = 0; //num of memory allocated in WORD
    WORD           num = 0; //actual num of handles

    if ( ! ( iu && iu_chans ) )
        {
        return NULL;
        }

    junk = cs_create( FALSE );

    next =  iu->first_board ;

    /* While we are not at the end of the board list, if the board has 
     * channels AND if the board has channels in common with those requested,
     * add the board to the list of handles. 
     */
    while ( next )
        {
        bd_info =  (IU_DATA_BOARD *) list_data ( next );
        next =  list_next ( next );

        if ( bd_info && bd_info->channels )
            {
            is_a_board_we_want = cs_op(bd_info->channels, AND ,
                                       iu_chans, junk);

			if ( debug_inventory )
				{
				printf("Evaluated handle is  %lx : ", bd_info->board);
				printf("Result of AND: ");
				cs_display(stdout, junk );
				printf("\n");
				}
            
            if( is_a_board_we_want )
                {
                if ( debug_inventory )
                    {
                    printf("Accepted handle is  %lx\n", bd_info->board);
                    }
                //the caller of this function should take care of free the "data" memory or not
                if (alloc_num <= num)
                    {
                    alloc_num += 5; //in the increase of 5
                    handles = (WORD *)realloc(handles, alloc_num * sizeof(WORD));
                    }
                handles[num++] = bdb_ref_to_board_handle(bd_info->board);
                }
            }
        }
    
    //free junk since we don't need it
    cs_destroy(junk);

    //reclaim memory if too much is allocated
    if (alloc_num > num)
        handles = (WORD *)realloc(handles, num * sizeof(WORD));

    //note: here our board handles are in the correct order
    if (ct)
        *ct = num; //return num
    
    return handles;
    }


/*-h- BDB_REF *iu_get_refs ( IU_DATA *iu, CHAN_SET *iu_chans, WORD *ct )
 *
 *  iu             - The iu we are gathering handles for 
 *  iu_chans       - The set of channels from the Cadence program
 *  ct             - the address of the number of handles to return
 *
 *  This function is the same as above but returns an array of board references
 */
static BDB_REF *iu_get_refs ( IU_DATA *iu, CHAN_SET *iu_chans, WORD *ct )
    {
    GENERIC_LIST   *next; 
    IU_DATA_BOARD  *bd_info;    /* The moving pointer to each board in the IU      */
    CHAN_SET       *junk;       /* I don't care about this value                   */
    BOOL is_a_board_we_want;
    BDB_REF        *bdb_refs = NULL;
    WORD           alloc_num = 0; //num of memory allocated in WORD
    WORD           num = 0; //actual num of handles

    if ( ! ( iu && iu_chans ) )
        {
        return NULL;
        }

    junk = cs_create( FALSE );

    next =  iu->first_board ;

    /* While we are not at the end of the board list, if the board has 
     * channels AND if the board has channels in common with those requested,
     * add the board to the list of handles. 
     */
    while ( next )
        {
        bd_info =  (IU_DATA_BOARD *) list_data ( next );
        next =  list_next ( next );

        if ( bd_info && bd_info->channels )
            {
            is_a_board_we_want = cs_op(bd_info->channels, AND ,
                                       iu_chans, junk);

        if ( debug_inventory )
            {
            printf("\n\nEvaluated handle is  %lx", bd_info->board);
            printf("\nResult of AND: ");
            cs_display(stdout, junk );
            }
            
            if( is_a_board_we_want )
                {
                if ( debug_inventory )
                    {
                    printf("\nAccepted handle is  %lx", bd_info->board);
                    }
                //the caller of this function should take care of free the "data" memory or not
                if (alloc_num <= num)
                    {
                    alloc_num += 5; //in the increase of 5
                    bdb_refs = (BDB_REF *)realloc(bdb_refs, alloc_num * sizeof(BDB_REF));
                    }
                bdb_refs[num++] = bd_info->board;
                }
            }
        }
    
    //free junk since we don't need it
    cs_destroy(junk);

    //reclaim memory if too much is allocated
    if (alloc_num > num)
        bdb_refs = (BDB_REF *)realloc(bdb_refs, num * sizeof(BDB_REF));

    if (ct)
        *ct = num; //return num
    
    return bdb_refs;
    }


/*-h- INV_LIST *handles_to_inv_list ( BDHANDLE *bd_handles, OWRD ct ) 
 *
 * bd_handles - the WORD array of board handles
 * ct         - how many handles are there
 *
 * This function function is the same as above but simpler
 *
 * NOTE: This routine callocs local_list, which must be freed outside
 *       this routine.
 */
static INV_LIST *handles_to_inv_list ( BDHANDLE *bd_handles, WORD ct )
    {
    INV_LIST     *local_list;  /* The tc format for a list (which is an array)    */
    WORD         id = 0;

    local_list = (INV_LIST *) calloc ( 1, sizeof(INV_LIST) );
    if ( ! local_list ) 
        {
        STS sts = STS_DIE;
        sts.error ( INVENTORY_STS, (TEXT *)" out of memory, calloc failed\n" );
        }

    local_list->list_data = (WORD *) calloc ( ct+1, sizeof(WORD) );
    if ( ! local_list->list_data ) 
        {
        STS sts = STS_DIE;
        sts.error ( INVENTORY_STS, (TEXT *)" out of memory, calloc failed\n" );
        }

    local_list->list_size = ct;

    for ( id = 0; id < ct; id++ )
	{
        local_list->list_data[ id ] = bd_handles[id];
	}

    return local_list;
    } 

/*-h- VOID free_entire_list ( GENERIC_LIST *node );
 *
 *  node - The beginning node for the list specified
 * 
 *  This function frees a list of pointers.  It does not, however, free
 *  the data associated with the pointers.
 */
static VOID free_entire_list ( GENERIC_LIST *node )
    {
    while (node)
        {
        node = list_del ( node );
        } 
    }



/*-h- WORD *inv_get_all_handles ( WORD *ct )
 *
 * This function is the same as the above one but it returns the WORD handle array and the num
 */
static WORD *inv_get_all_handles ( WORD *ct )
    {
    WORD *all_handles = NULL;
    WORD counter;
    WORD bd_hdl_ct = get_board_handle_count();

    all_handles = (WORD *)calloc(bd_hdl_ct, sizeof(WORD));
    
    /* Since the board database is in order from 0 to max handle, just
     * adding each counter value to the list gets all of them. */
    for ( counter = 0; counter < bd_hdl_ct; counter++ )
        all_handles[counter] = counter;

    if (ct)
        *ct = bd_hdl_ct; //return count
    
    return all_handles;
    }

        

/*-h- VOID inv_all_iu_board_chans ( TEXT *iu_name, WORD handle,
 *                                           INV_SET *tc_chans)
 *
 *   iu_name        - The Inventory Unit name string
 *   handle         - The board handle
 *   tc_chans       - Address of the set of IU channels to output
 *
 * This function returns the channels of an IU (complete or incomplete)
 * on the head specified that the specified board handle contributes to.
 *
 * NOTE: This routine returns a calloc'ed WORD which must 
 *       be freed outside this routine.
 */
VOID inv_all_iu_board_chans(const char *iu_name, WORD handle,
                              INV_SET *tc_chans)
    {
    TEXT *       hashed_iu_name;   /* The hash table address of the IU name */
    IUDB_HANDLE   iu_database;      /* The IU database corresponding to the head */
    IU_DATA       *iu_ptr = NULL;   /* The pointer to the IU in the database */
    IU_DATA_BOARD *iu_board = NULL; /* Board data for each board that makes up the IU */
    GENERIC_LIST  *bd_list = NULL;  /* The list of boards in an IU */
    STS            sts = STS_DIE;

    hashed_iu_name = str2inv( iu_name, NULL );

    iu_database = get_iu_database ();

    iu_ptr =  iudb_get_iu ( hashed_iu_name, iu_database );

    /* If the iu info is available, walk the list of boards until the one
     * that matches the handle is found.  If it is not found in the list, 
     * a NULL pointer is returned */
    if ( iu_ptr )
        {
        bd_list =  iu_ptr->first_board;

        while ( bd_list ) 
            {
            iu_board = (IU_DATA_BOARD *) list_data ( bd_list );
            if ( iu_board && (iu_board->board == board_handle_to_bdb_ref(handle)) )
                {
                chan_set_to_tc_stack_set ( iu_board->channels, tc_chans );
                return;
                }
            
            bd_list =  list_next ( bd_list );
            }  
        }

    make_empty_inv_set ( tc_chans );
    return;
    }


/*-h- static VOID make_empty_inv_set ( INV_SET *set_ptr );
 * 
 * set_ptr - address of the set
 *
 * This routine callocs a WORD and sets the elements of the passed in set
 * to 0 = length and data = 0.  This memory must be allocated and set to
 * zero because subsequent routines free the memory
 */
static VOID make_empty_inv_set ( INV_SET *set_ptr )
    {
    WORD    *data_ptr;

    data_ptr = ( WORD * )  calloc ( 1, sizeof (WORD)    );
    if ( ! data_ptr  )
        {        
        STS sts = STS_DIE;
        sts.error ( INVENTORY_STS, (TEXT *)" out of memory, calloc failed\n" );
        }
    
    /* These values are from sampling the TC stack for an empty set */
    set_ptr->set_size = 1;
    set_ptr->set_data = data_ptr;
    *set_ptr->set_data = 0;

    return;    
    }   


/*-h- static VOID make_empty_inv_list ( INV_LIST *list_ptr );
 * 
 * list_ptr - address of the list
 *
 * This routine frees the memory in list_ptr->list_data
 */
static VOID make_empty_inv_list ( INV_LIST *list_ptr )
    {
    list_ptr->list_size = 0;
    if ( list_ptr->list_data)
        {
        free( list_ptr->list_data);
        list_ptr->list_data = NULL;
        }

    return;    
    }   


/*-h- BOOL inv_get_board_info ( BDHANDLE board, INV_BD_INFO *info, 
 *                              BD_INFO_ID which )
 *
 *      board - the board handle input  
 *      info  - address in which to put function output
 *      which - constant which tells the function what information 
 *              is being requested.
 *
 *  This function serves back the specific board information requested
 *  by the caller for a specific board handle.  The function returns TRUE
 *  if the data requested is found in the board database, and FALSE if not.
 *  Note that format conversions from the eeprom format (id_eeproms.h) to the
 *  inventory return formats (invfct.h) are done here.
 */
BOOL inv_get_board_info ( BDHANDLE board, INV_BD_INFO *info, BD_INFO_ID which )
    {
    SLOT_DATA  *board_record = NULL;
    
    if (! info ) return FALSE;

    board_record = get_board_from_handle(board);
    
    if (! board_record ) return FALSE;

    WORD cn = board_handle_to_crate_num(board);
    
    /* Note: base address is taken care of in the TC, not here */
    switch ( which )
        {
        case ID_STATUS:
            info->status = get_board_status(cn, board_record);
            break;
            
        case ID_MC_MASK:
            info->mc_mask = (board_record->info->addr.tm_en > NO_EN) ?
                (0x01 << board_record->info->addr.tm_en) : 0; 
            break;
            
        case ID_PN_PFX:
            info->pn_pfx = board_record->data.pn_pfx;
            break;
            
        case ID_BASE_ADDR:
            info->base_addr = 0;
            break;
            
        case ID_BD_NAME:
            /* Make sure that info->bd_name contains a valid string.
             * Either it is the name of the board, or if the board
             * has no name_filter, then it is an empty string.
             */
            info->bd_name[0] = '\0';
                         
            if ( board_record->name_filter )
                {
                strncpy ( (char *) info->bd_name,  
                          (char *) board_record->name_filter->name, 
                          MAX_BD_NAME_LEN ) ; 
                }
            else
                {
                strncpy ( (char *) info->bd_name, INV_UNKNOWN_BOARD, MAX_BD_NAME_LEN ) ; 
                }                
            info->bd_name[MAX_BD_NAME_LEN - 1] = '\0'; 
            break;

        case ID_BD_FILTER:
            /* Make sure that info->filter contains a valid string.
             * Either it is the name of the board, or if the board
             * has no name_filter, then it is an empty string.
             */
            info->filter[0] = '\0';
                         
            if ( board_record->name_filter )
                {
                strncpy ( (char *) info->filter,  
                          (char *) board_record->name_filter->filter, 
                          MAX_BD_NAME_LEN ) ; 
                }
            else
                {
                strncpy ( (char *) info->filter, INV_UNKNOWN_BOARD, MAX_BD_NAME_LEN ) ; 
                }                
            info->filter [MAX_BD_NAME_LEN - 1] = '\0'; 
            break;

        case ID_CRATE:      
            info->crate = cn;
            break;

        case ID_SLOT:       
            info->slot = board_record->slot;
            break;

        case ID_REV:        
            memcpy ( (VOID *)info->rev, 
                     (VOID *) &(board_record->data.rev_level), 
                     CHARS_IN_REV );
            info->rev[CHARS_IN_REV] = (TEXT) '\0';
            break;

        case ID_PART:       
            info->part = board_record->data.id;
            break;

        case ID_SERIAL:     
            sprintf ( (char *) info->serial, get_serial_num_text(board_record->data.snum));

            break;

        case ID_VAR:        
            info->var = (WORD) board_record->data.variation;
            break;

        case ID_MFG:        
            info->mfg.year = 2000; /*YEAR_SINCE + 
                                     ( board_record->ee_array.mf_date >> YEAR_SHIFT );   */ //not supported
            info->mfg.month = 1; /*(BYTE)
                              ( (board_record->ee_array.mf_date & MONTH_MASK)
                              >> MONTH_SHIFT ); */ //not supported 
            info->mfg.day = 1; /*(BYTE)(board_record->ee_array.mf_date & DAY_MASK);*/ //not supported
            break;

        default:
            return FALSE;
       }

    return TRUE;
    }

