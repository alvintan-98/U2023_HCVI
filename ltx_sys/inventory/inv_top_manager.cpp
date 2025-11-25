/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1996, LTX Corporation.
 */

/* inv_top_manager.c  -  Top-level routines for dealing with the IU inventory
 *
 *           Copyright 1996, LTX Corporation
 *
 *  Revision History:
 *
 *  08-04-11  tn	118449: Remove iu_data file before opening for write 
 *                      in case user write permission has previously removed.
 *  98-08-27  ll        adding flag to process_board_table to control
 *                      creation of the output files
 *  98-06-30  cheil     Modified init_iu_database to always create two
 *                      IU databases (one for each head), regardless of
 *                      how many heads are actually present.
 *  97-05-14  gjr       Broke build_inventory() into build_inventory() and 
 *                      process_board_table().  Added asynchronous_build_inventory().
 *  97-02-28  tbuswell  Moved code to output to iu_data from
 *                      inv_configurator.c into here.
 *  97-02-20  gjr       Added "all" to the hash table.
 *  97-01-14  gjr       Removed the flag that prevented inventory from
 *                      being run unless the -di switch was activated
 *  96-11-07  tbuswell  Changed configurator() call.
 *  96-10-02    gjr     Created
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>
#include <string>
#include <list>

#include "mtplib/bswap.h" //for byte swapping functionality
#include "mtplib/mtp_client.hxx"
#include "include/debug.hxx"
#include "include/inv_top_manager.h"
#include "inv_hash.h"               /* |- These support the general tools */
#include "include/inv_bif_funct.h"
#include "inv_configurator.h"
#include "inv_conf_util_iu_data.h"
#include "include/inv_uth_def_database.h"
#include "inv_uth_def_database_private.h"
#include "include/strlib.h"
#include "include/ltx_names.h"
#include "include/inv_name_filter.hxx"
#include "include/inv_pseudo_crates.hxx"

#include "include/proc_args.hxx" //some global variables
#include "include/pr_libs.hxx" //for pr
#include "include/tm_setup_cmds.ph"
#include "include/rf3g_fcttab.h"
#include "include/global_opcodes.h"
#include "tc/tm_support.hxx"
#include <sys/types.h>

extern	BOOL	GetUTLDriverInventory( std::list< std::string > &driverInvList );

extern bool LtxSoftwareUnitTest;

static TEXT extm_inventory_rules[MAX_PNAME]  = {'\0'};
static TEXT extm_name_filter_binary[MAX_PNAME]  = {'\0'};

WORD    INV_CHAN1_SET  = 0x0001;
INV_SET INV_CHAN1      = { BITS (WORD), &INV_CHAN1_SET };
INV_SET *INV_CHAN1_PTR = &INV_CHAN1;

VOID init_iu_database ( VOID );

static VOID put_uth_def_entries_in_name_filter_db ( INT which_db, VOID **err_queue );
static BOOL get_set_index_min_max ( CHAN_SET *set, WORD start,
                                      WORD *idx_min, WORD *idx_max );
static BOOL add_user_bds_to_iudb ( ) ;
static BOOL add_board_entry_to_iu_database ( WORD cn, SLOT_DATA *board ) ;
static UTH_TAB_ENTRY *get_matching_uth_entry ( SLOT_DATA *board ) ;
static VOID set_rf3g_gen_lo_external (void);

/*-h- BOOL read_inventory_files ( VOID **err_queue ) 
 * 
 *  This function reads in the inventory files which specify
 *  data inventory needs.  This routine just reads in files, and
 *  can be performed at any time in relation to powerup.
 */
BOOL read_inventory_files ( VOID **err_queue )
    {
    TEXT bad_file_read[] = "**WARNING**: Error reading in file %s\n";

    //just one message for this
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_BTUP, "Reading inventory files ...\n");

    //free old memory is removed because it is handled in powerup_reset (for partial power up)
    if (debug_inventory)
        pr (P_BTUP, "    Reading in ltx-defined board names\n" );
    //read name_filter binary and crate name_filter_db
    read_in_board_names ( name_filter_binary, err_queue );

    char	unisonNameFilter[ 512 ];
    
    if ( ! LtxSoftwareUnitTest )
        {
        pr (P_BTUP, "    Reading Unison inventory files ...\n");
        }
    
    std::list< std::string > driverInvList;
    GetUTLDriverInventory( driverInvList );
    
    std::list< std::string >::iterator invIter;
    for ( invIter = driverInvList.begin(); invIter != driverInvList.end(); invIter++ )
        {
        strcpy( unisonNameFilter, invIter->c_str() );
        strcat( unisonNameFilter, "/NameFilterBin" );
        read_in_board_names ( unisonNameFilter, err_queue );
        }

    if (debug_inventory)
        pr (P_BTUP, "    Reading in ltx-defined testhead card names from file %s\n", ltx_uth_file );
    if ( ! make_uth_database ( ltx_uth_file, LTX_UTH_DEF_TAB ) )//create uth_static_table - ltx testhead cards
        {
        pr ( P_BTUP, bad_file_read, ltx_uth_file );
        pr_queue_add ( err_queue, P_BTUP, bad_file_read, ltx_uth_file );
        }
    else  //add the uth_static_table into name_filter_db
        { 
        put_uth_def_entries_in_name_filter_db ( LTX_UTH_DEF_TAB, err_queue );
        }

    /* If the user uth file can't be read in, fail gracefully */
    if (debug_inventory)
        pr (P_BTUP, "    Reading in user-defined testhead card names from file %s\n",
            user_uth_file );
    if ( ! make_uth_database ( user_uth_file, USER_UTH_DEF_TAB ) ) //create uth_static_table - user testhead cards
        {
        if (debug_inventory)
            pr ( P_BTUP, "    No user-defined cards specified. Using standard testhead card definitions.\n" );
        }
    else //add the uth_static_table into name_filter_db
        {
        put_uth_def_entries_in_name_filter_db ( USER_UTH_DEF_TAB, err_queue );
        }

    //done
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_BTUP, "Finished reading inventory files.\n");
    return TRUE;
    }



/*-h- BOOL read_extm_inventory_files ( VOID **err_queue ) 
 * 
 *  This function reads in the inventory files which specify
 *  data inventory needs.  This routine just reads in files, and
 *  can be performed at any time in relation to powerup.
 */
BOOL read_extm_inventory_files ( VOID **err_queue )
    {
    TEXT bad_file_read[] = "**WARNING**: Error reading in file %s\n";
    WORD extm_id;
    FILE   *binfile;
    char *libvar;

    libvar =  getenv("LTX_EXTMLIB");       

	char *customerDir = NULL; 
	if ( LtxSoftwareUnitTest )
	{
		customerDir = getenv( "CUSTOMER_DIR" );
	}

	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_BTUP, "    Reading in extm-defined board names\n" );

    for  (extm_id=EXTM_FIRST_TM; extm_id<= EXTM_LAST_TM;extm_id++)
        {               
        if  (driver_is_present[extm_id] || LtxSoftwareUnitTest || MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE || MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE) 
            {
            if ((extm_id == TM_EXTM_01) || (extm_id > TM_EXTM_05)) /*Skip non ovi steptech drivers */
                {                
				if ( ! LtxSoftwareUnitTest )
					{
					if (!libvar)
						cpy_str (extm_name_filter_binary, MAX_PNAME, LTX_EXTM,"/",EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/", EXTM_NAME_FILTER_BIN, NULL);
					else
						cpy_str (extm_name_filter_binary, MAX_PNAME, libvar,"/",EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/", EXTM_NAME_FILTER_BIN, NULL);
					}
				else
					{
					cpy_str (extm_name_filter_binary, MAX_PNAME, customerDir, "/extm/", EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/", EXTM_NAME_FILTER_BIN, NULL);
					}
                
                if ( access ( extm_name_filter_binary, R_OK ) == 0 )
					{
					if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
						pr (P_BTUP, "    ...Reading in %s\n",extm_name_filter_binary); 
                    read_in_board_names ( extm_name_filter_binary, err_queue );
                    }
                else if ( libvar && ! LtxSoftwareUnitTest )
					{
					 // Give it a second try in the home directory:
                    cpy_str (extm_name_filter_binary, MAX_PNAME, LTX_EXTM,"/",EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/", EXTM_NAME_FILTER_BIN, NULL);
					if ( access ( extm_name_filter_binary, R_OK ) == 0 )
						{
						if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
							 pr (P_BTUP, "    ...Reading in %s\n",extm_name_filter_binary); 
                         read_in_board_names ( extm_name_filter_binary, err_queue );
						}
					else if (debug_extm_inventory) 
						 pr (P_BTUP, "    ...Can't find file: %s\n", extm_name_filter_binary   );
					}
                else
					{
                    if ( debug_extm_inventory)
                        pr (P_BTUP, "    ...Can't find file: %s\n", extm_name_filter_binary   );
					}
                
                }
            }

        }


        /* Always check LTX_SYS for a default extm_name_filter_list_bin file */
        cpy_str (extm_name_filter_binary, MAX_PNAME, LTX_SYS, "/",    EXTM_NAME_FILTER_BIN  , NULL);
		if ( access ( extm_name_filter_binary, R_OK ) == 0 )
			{
            pr (P_BTUP, "    ...Reading in DEFAULT %s\n",extm_name_filter_binary);
            read_in_board_names ( extm_name_filter_binary, err_queue );
            }

     return TRUE;
    }

 /*-h- BOOL configure_extm_rules ( VOID **err_queue ) 
 * 
 *  This function reads in the inventory rules files which specify
 *  data inventory needs.  */

static VOID configure_extm_rules (VOID **/*err_queue*/)
    {
    TEXT bad_file_read[] = "**WARNING**: Error reading in file %s\n";
    WORD extm_id;
    FILE   *binfile;
    char *libvar;

    libvar =  getenv("LTX_EXTMLIB");       

	char *customerDir = NULL; 
	if ( LtxSoftwareUnitTest )
	{
		customerDir = getenv( "CUSTOMER_DIR" );
	}

    for  (extm_id=EXTM_FIRST_TM; extm_id<= EXTM_LAST_TM;extm_id++)
    {
        if  (driver_is_present[extm_id] || LtxSoftwareUnitTest || MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE || MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE) 
        if ((extm_id == TM_EXTM_01) || (extm_id > TM_EXTM_05)) /*Skip non ovi steptech drivers */
        {  

			if ( ! LtxSoftwareUnitTest )
			{
                if (!libvar)
                    cpy_str (extm_inventory_rules, MAX_PNAME, LTX_EXTM, "/", EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/",    EXTM_INV_RULES  , NULL);
                else
                    cpy_str (extm_inventory_rules, MAX_PNAME, libvar, "/", EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/",    EXTM_INV_RULES  , NULL);
			}
			else
			{
				cpy_str (extm_inventory_rules, MAX_PNAME, customerDir, "/extm/", EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/",    EXTM_INV_RULES  , NULL);
			}

			if ( ( binfile = fopen ( extm_inventory_rules, "rb" ) ) )
			{
				fclose ( binfile );
				if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
					pr (P_BTUP, "    ...Configuring %s file\n",extm_inventory_rules);
				configurator( extm_inventory_rules ); 
			}
			else if (libvar)
			{
				// Give it a second try in the home directory:
				cpy_str (extm_inventory_rules, MAX_PNAME, LTX_EXTM, "/", EXTM_LIBS[extm_id-EXTM_FIRST_TM], "/inventory/", EXTM_INV_RULES, NULL);
				if ( ( binfile = fopen ( extm_inventory_rules, "rb" ) ) )
				{
					fclose ( binfile );
					if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
						pr (P_BTUP, "    ...Configuring %s file\n",extm_inventory_rules);
					configurator( extm_inventory_rules ); 
				}
				else if (debug_extm_inventory)   
				{
					pr (P_BTUP, "    ...Can't find file: %s\n", extm_inventory_rules );
				}
			}
			else
			{
				if ( debug_extm_inventory)
					pr (P_BTUP, "    ...Can't find file: %s\n", extm_inventory_rules );
			}

		}

	}

	/* Always check LTX_SYS for a default extm_inventory.rules file */
	cpy_str (extm_inventory_rules, MAX_PNAME, LTX_SYS, "/",    EXTM_INV_RULES  , NULL);
	if ( ( binfile = fopen ( extm_inventory_rules, "rb" ) ) )
	{
		fclose ( binfile );
		pr (P_BTUP, "    ...Configuring DEFAULT %s file\n",extm_inventory_rules);
		configurator( extm_inventory_rules ); 
	}

    return;
    }




    
/*-h- BOOL process_board_table ( VOID **err_queue, WORD file_flags ) 
 *  file_flags - bit flags used to control the creation of the output files
 *
 *  This function is the top-level routine for building
 *  the inventory databases.  It is common to both the
 *  asynchronous case and the regular case.
 */
BOOL process_board_table ( VOID **err_queue, BOOL dump_db )
    {
    TEXT  output_file_name[MAX_PNAME];
    FILE  *output_file = NULL;
        
    if ( debug_inventory )
        {
        dump_name_filter_db ( stdout );
        dump_board_database ( stdout );
        }
    
    /* Assign iu databases for each head */
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_FOUT, "    Initializing IU databases\n");
    init_iu_database ();
    
    /* Now that we've got a valid board database, run the configurator
     * to build the IU database.
     */
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_FOUT, "    Assembling IU\'s from hardware ID data\n");
    configurator( inventory_rules );

    char	unisonConfigRules[ 512 ];
    
    if ( ! LtxSoftwareUnitTest )
        {
        pr (P_BTUP, "    Reading Unison configuration files ...\n");
        }
    
    std::list< std::string > driverInvList;
    GetUTLDriverInventory( driverInvList );
    
    std::list< std::string >::iterator invIter;
    for ( invIter = driverInvList.begin(); invIter != driverInvList.end(); invIter++ )
        {
        strcpy( unisonConfigRules, invIter->c_str() );
        strcat( unisonConfigRules, "/ConfiguratorRulesBin" );
        configurator( unisonConfigRules );
        }

	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_FOUT, "    Assembling IU\'s for EXTM hardware!!\n");
    configure_extm_rules(err_queue);

    /* Now add the user boards to the iu database */
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		pr (P_FOUT, "    Adding user boards to IU databases\n");

    add_user_bds_to_iudb () ;

    //now create the board references/board handle array, this needs to be done before
    //any board reference or board handle is used
    create_tester_board_bdb_refs();
    
    //now convert the IU database into the TC format where it's more convenient to be
    //used in RunTime
    //Note: in this new process model, we still have 2 copies of IU database(just as in
    //the old process model where TCIF and TC each have one), the main reason is these
    //two IU databases are slightly different although they are very similar(one uses CHAN_SET,
    //the other uses TC_STACK_SET, these two SETs are of different format. We can revisit
    //this later to see if it's possible to use just one - yux 06/26/2002
    /* Now ship all the iu's to the TC iu database cache */
    //pr (P_BTUP, "    Converting IU databases to TC runtime format\n");
    convert_iu_database_to_tc_format ( ) ;

	if ( ! LtxSoftwareUnitTest )
	{
		/* Create iu_data file, this is required for optool */
		sprintf( output_file_name, "%s/%s", tester_dir, IU_DATA_FILE );
		/* 118449: To avoid opening existing iu_data for write whereas user write permission previously removed */  
		int removeStatus = remove (output_file_name);
		output_file = ltxhome_fopen( output_file_name, "w" );
		if( output_file )
			{
			iudb_summary( output_file );
			//make it globally writable if not, the reason we need this is that
			//we can run this process either as ltx or as the user himself
			fchmod (fileno(output_file), 0666);
			fclose( output_file );
			}
		else
			{
			//can not open it for write, issue warning
            char szError[1024]; 
			fprintf(stderr, "Error: can not open file %s for write - %s\n",
					output_file_name,
					strerror_r(errno, szError, 1024));
			fprintf(stderr, " -- Please make sure this file is writable otherwise the information in\n"
					"    Optool Help menu \"About This Tester\" will not be correct!\n");
			}
	}
	else if ( false )
	{
		output_file = stdout;
		iudb_summary( output_file );
	}
    
    /* Dump all databases into the file <TESTER_DIR>/IU_ALL_OUTPUT */

	//	NOTE : as of SPR 147762 in UDIG, no longer create file .utl_iu_all_output
	//	utl_iu_data also has new format with IUs and channels no longer shown
	//
    if( 0 && dump_db ) //optional
        {
		if ( ! LtxSoftwareUnitTest )
		{
			sprintf( output_file_name, "%s/%s", tester_dir, IU_ALL_OUTPUT );
			output_file = ltxhome_fopen( output_file_name, "w" );
			if( output_file )
				{
				//this dumps IUDB summary, all board database and IU database
				configurator_dump ( output_file );
				dump_uth_db ( output_file, LTX_UTH_DEF_TAB );
				dump_uth_db ( output_file, USER_UTH_DEF_TAB );
				//make it globally writable if not, the reason we need this is that
				//we can run this process either as ltx or as the user himself
				fchmod (fileno(output_file), 0666);
				fclose( output_file );
				}
			else
				{
				//can not open it for write, issue warning
                char szError[1024]; 
				fprintf(stderr, "Error: can not open file %s for write - %s\n",
						output_file_name,
						strerror_r(errno, szError, 1024));
				fprintf(stderr, " -- Please make sure this file is writable otherwise the information in\n"
						"    this file will not be acurate!\n");
				}
        
        }
		else if ( false )
			{
			output_file = stdout;
            //this dumps IUDB summary, all board database and IU database
            configurator_dump ( output_file );
            dump_uth_db ( output_file, LTX_UTH_DEF_TAB );
            dump_uth_db ( output_file, USER_UTH_DEF_TAB );
			}
		}
    
    return TRUE;
    }



/*-h- VOID init_iu_database ( VOID )
 * 
 *  This initializes the pointers to iu_databases on the heads.
 */
VOID init_iu_database  ( VOID )
    {
    TRACE trace("init_iu_database");

    init_head_database ();
    }
    

/************************ UTH definitions functions ****************
 * The following 2 functions add the uth_def tables into the
 * name_filter database.
 *******************************************************************/


/*-h- static VOID put_uth_def_entries_in_name_filter_db ( INT which_db, VOID **err_queue ) 
 * 
 *   which_db - This specifies which database to add to the name-filter list
 *
 *  This function adds all the boards in the uth_def database to the
 *  name-filter database.  It does the following steps to carry this out:
 *      For every entry in the uth database:
 *          1) get a pointer to the entry
 *          2) Walk along the set finding local min's and max's
 *          3) For each min-max pair, add the entry to the name-filter list
 */
static VOID put_uth_def_entries_in_name_filter_db ( INT which_db, VOID **err_queue )
    {
    UTH_TAB_ENTRY *uth_entry = NULL;
    WORD idx_min;
    WORD idx_max;
    WORD var_min;
    WORD var_max;
    WORD prev_elem;
    BOOL end_of_set;
    WORD i;
    WORD index = 0;

    /* Add the filter to the hash table so it becomes legal */
    str2inv ( UTH_FILTER, NULL );
    
    /* For each entry in the database */
    for ( index = 0; ; index++ ) 
        {
        uth_entry = get_uth_entry_ptr ( which_db, index );
        if ( ! uth_entry )      break;

        prev_elem = 0;

        /* For each range of contiguous variations */
	end_of_set = FALSE;
        for ( i = 0; ( TRUE != end_of_set ); i++ )
            {
            end_of_set = get_set_index_min_max ( &(uth_entry->variation), prev_elem,
                                                  &idx_min, &idx_max );
            prev_elem = idx_max;

            /* The indices of the set are offset by one so the set can hold '0' */
            var_min = RESTORE_SET_ELEM ( idx_min );
            var_max = RESTORE_SET_ELEM ( idx_max );
            
            move_to_name_filter_table ( uth_entry->actual_board, UTH_FILTER, uth_entry->pn_pfx,
                                        uth_entry->id, var_min, var_max, err_queue );
            }
        } 
    }

/*-h- static BOOL get_set_index_min_max ( CHAN_SET *set, WORD start,
 *                                          WORD *idx_min, WORD *idx_max ) 
 * 
 *       *set     -  This is the pointer to the set specified 
 *       start    -  This is the starting index in the set where we start looking
 *                   for idx_min
 *       *idx_min -  The found minimum index
 *       *idx_max -  The found maximum index
 *
 *   This function walks along a set, starting at index 'start', looking for
 *   a set of contiguous set components.  If there is an isolated bit set, then
 *   idx_min = idx_max.  If there are no more bits left, then idx_max = set size,
 *   and TRUE is returned.  The return value decides whether there are any more
 *   bits to search in the set.
 */
static BOOL get_set_index_min_max (CHAN_SET *set, WORD start,
                                      WORD *idx_min, WORD *idx_max )
    {
    /* Get the index of the first set bit after the start point.
     * If we are here, then first_one will exist since we check for it.
     */
    *idx_min  = cs_next_one ( start, set );
    *idx_max  = cs_last_contig_one ( *idx_min, set );

    return  ( 0 == cs_next_one ( *idx_max, set ) );
    }


/*-h- static BOOL add_user_bds_to_iudb ( COUNT hd ) 
 * 
 *  head - The head we are adding data for
 *
 *  This function adds the user boards and their functional equivalent
 *  boards to the iu_database.  This function must be run after the
 *  main configurator is run, since the configurator creates the
 *  iu_databases.  If the function fails, FALSE is returned.
 */
static BOOL add_user_bds_to_iudb ( )
    {
    CRATE_DATA   *crate = NULL;
    
    if ( (crate = get_crate(TH_CC_HEAD_1)) == NULL )   return FALSE;

    /* Loop through the board database for boards in the board database
     * with the "user" filter for this head.  Delete each board element in
     * the list as we use it since we don't need it anymore */
    for ( int i = 0; i < crate->board_ct; i++)
        {
        /* If it is a user board, add it to the iu_database */
        if ( crate->board_data[i].name_filter && ! strcmp ( crate->board_data[i].name_filter->filter, UTH_FILTER ) )
             {
             if ( ! add_board_entry_to_iu_database ( crate->num, crate->board_data + i) )
                  {
                  return FALSE;
                  }
             }
        }
    return TRUE;
    }

 
/*-h- static BOOL add_board_entry_to_iu_database ( SLOT_DATA *board, COUNT hd ) 
 * 
 *       cn     - crate num
 *       board  - the slot data
 *       hd   - The head we are on
 *
 *  This function uses the uth database and the board database info
 *  in adding a board to the IU database.  It returns False if it
 *  fails, or True if all is ok.
 */
static BOOL add_board_entry_to_iu_database ( WORD cn, SLOT_DATA *board)
    {
    UTH_TAB_ENTRY *uth_entry = NULL;
    IU_DATA_BOARD iu_board;
    CHAN_SET      *chan = NULL;
    IU_DATA       iu;
    GENERIC_LIST  *bd_list = NULL;  /* This will be a list of 1 */
    FUNC_BD_LIST  *link = NULL;
    IUDB_HANDLE   which_db = 0;
    
    /* Get the IU database we want based on the head */
    which_db = get_iu_database ( ); 
    
    /* Get the matching entry in the uth databases */
    uth_entry = get_matching_uth_entry ( board );
    if ( ! uth_entry )   return FALSE;

    /* Get the channel for the board, which is equivalent to slot */
    chan = cs_create ( FALSE );
    if ( ! chan )   return FALSE;
    cs_set ( chan, board->slot );
    
    /* Now build the IU_DATA_BOARD struct */
    iu_board.board = get_board_bdb_ref(cn, board->slot);
    iu_board.channels = chan;

    /* Now build the IU_DATA struct with the exception of the name */
    iu.complete_chan = chan;   /* same as for the board */
    bd_list = list_add ( NULL, &iu_board );
    if ( bd_list )
        {
        iu.first_board = bd_list;
        
        /* Loop through the linked list of board functional names for
         * the uth entry, adding an iu for each one.
         */
        for ( link = uth_entry->func_bd_list; link != NULL; link = link->next )
            {
            iu.iu_name = link->func_board; //adjust the address
            iudb_append_iu( &iu, which_db ); //new memory is allocated for the entry
            }
        list_del( bd_list );  
        }
    cs_destroy ( chan );   /* clean up */
    return TRUE;
    }
 
/*-h- static UTH_TAB_ENTRY *get_matching_uth_entry ( WORD *handle ) 
 * 
 *   *handle - The board we are adding
 *
 *  This function finds a uth entry in the uth databasi which matches
 *  the input board name.  It returns a pointer to the entry, or NULL
 *  for no match.
 */
static UTH_TAB_ENTRY *get_matching_uth_entry ( SLOT_DATA *board )
    {
    UTH_TAB_ENTRY  *uth_entry = NULL;

    /* If we find a match in the uth_database for the board name, get
     * the list of functional boards, and walk it, adding an IU for each
     * board in this slot.  Search the LTX user boards first, then the user
     * proprietary boards. */
    uth_entry = get_uth_entry ( LTX_UTH_DEF_TAB, board->brd_name );
    if ( ! uth_entry )
        {
        uth_entry = get_uth_entry ( USER_UTH_DEF_TAB, board->brd_name );
        }

    return uth_entry;  /* This works even if it is null */
    }

//this function checks what heads are presented from the inventory info
WORD get_post_inventory_head_set( VOID **/*err_queue*/ )
    {
    LWORD sts = STS_OK;
    BOOL hd_is_present = inv_iu_present( "th", &INV_CHAN1, &sts );
    if (TRUE == hd_is_present)
        return 1;
    return 0;
    }


/*-h- VOID check_rf3g_crystal (void )
 *
 *  This function tests for the presence of the ref_10mhz crystal and
 *  RF3G_LOCAL_OSC.  If both are present
 *  it sets the RF LO generator to external reference.
 */
VOID check_rf3g_crystal ( VOID )
    {
    BOOL    unit_is_present = FALSE;
    LWORD   rf3g_status = STS_OK;
    COUNT   hd = 1;

    /*Force channel set to be 1 (tc_bifs_struct.h)*/
    WORD    inv_chan_set =  0x0001;
    /*INV_SET inv_chan = { BITS (WORD), &inv_chan_set };Apollo build complained */
    INV_SET inv_chan = { BITS (WORD), NULL };
    inv_chan.set_data = &inv_chan_set; 
    
    unit_is_present =  inv_iu_present ("rf3g_gpib_lo",&inv_chan,&rf3g_status);
       
    if (unit_is_present)
        {
        unit_is_present = FALSE; /*Reset to false */
        unit_is_present =  inv_iu_present ("ref_10mhz",&inv_chan,&rf3g_status);
         
        if (unit_is_present)
            {
            pr ( P_BTUP, "...The system ref_10mhz crystal is present...\n");
            pr ( P_BTUP,"...Setting RF Lo gen to external reference...\n");      
            set_rf3g_gen_lo_external ();
            }
        else
            {
            pr ( P_BTUP,"...The ref_10mhz crystal is not present...\n");
            pr ( P_BTUP, "...The RF Lo gen should be providing the system ref_10mhz...\n"); 
            return;
            }
                 
        return;
        }
    else
        {
        /*RF3G is not present, NO action required*/
		if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
			pr (P_BTUP, "...No post inventory driver configs neccesary...\n");
        return;
        }
    }

/*-h- static VOID set_rf3g_gen_lo_external (WORD tmid, WORD source, WORD opcode,
 *                                WORD hd, TEXT *gpibCmd)
 *
 *   This function will set the rf3g lo generator to external 10mhz_ref by sending
 *   and action packet to the rf3g driver:
 *
 * FUNCTION PKT FORMAT:
 *   
 * tmid     - the tmid number of the RF3G
 * source   - TCIF_DEV
 * adr      - gpib address
 * opcode   - The opcode for the set_rf3g_lo_external [RF3G_LO_TO_EXT_REF]
 * hd       - the head # (default 1)
 *
 */
static VOID set_rf3g_gen_lo_external (void)
    {
    WORD          tmid   = TM_RF3G;
    WORD          opcode = RF3G_LO_TO_EXT_REF ;
    WORD          hd=1;
    WORD          apk[ 10 ]; 
    WORD          pkt;
    BOOL          all_ok = TRUE;
    LWORD         status = STS_OK;
    WORD          ct;
    
     
    /* Set up the outgoing action packet */
    pkt = 1;
    apk[pkt++]   = opcode;
    apk[pkt++]   = TM_EOAP;
    apk[0]       = pkt; //3
    
    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (ct=0; ct<pkt; ct++)
            apk[ct] = SWAPS(apk[ct]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status);
     
    return;
    }
