//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// inv_pseudo_crates.cxx  --  
//
//
// This file is separated from the original inv_hw_prober.c to deal with
// synchro pseudo crates
//////////////////////////////////////////////////////////////////////
#include  <stdlib.h>
#include  <string.h>
#include  <strings.h>
#include  <unistd.h>
#include  <sys/types.h>
#include  <sys/stat.h>
#include  <fcntl.h>

#include "include/status.h"
#include "include/tc_bif_structs.h"
#include "include/tc_resources.ph"
#include "include/tc_apk.ph"
#include "include/tmu_fcttab.h"
#include "include/vp_hardware.h"
#include "include/tester_board_database.hxx"
#include "include/proc_pwrup_config.hxx"

#include "include/inv_gpib.h"

#include "include/ltx_gpib.hxx"
#include "include/rfp.h"
#include "include/rfp_fcttab.h"
#include "include/global_opcodes.h"
#include "include/rfmp.h"
#include "include/rfmp_fcttab.h"
#include "include/rf3g.h"
#include "include/rf3g_fcttab.h"
#include "include/pps_fcttab.h"
#include "include/debug.hxx"

#include "include/tm_setup_cmds.ph" //for proc_send_apk
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"
#include "include/inv_pseudo_crates.hxx"
#include "include/inv_name_filter.hxx"

#include "tc/tm_support.hxx"
#include "mtplib/bswap.h" //for byte swapping functionality

#ifdef UNUSED_CADENCE
#ifdef LINUX_TARGET
#include "include/vme/VMEBridge.hxx"
#endif
#endif // UNUSED_CADENCE

//global data
BOOL driver_is_present[TM_TABLE_SIZE] = {0};

extern	bool	LtxSoftwareUnitTest;

/* constants related to part number prefixes */
#define PN_PFX_REGULAR   865
#define PN_PFX_DRIVER    0

//local data types and data

/* Note that the Drivers Crate must be loaded ahead of the other pseudo crates.
 * Also note that changing the crate numbers will require changes in other files,
 * such as the inventory configurator rules.
 */

//Note: to make a pseudo crate valid, the 'head num' must be 1
static INV_PSEUDO_CRATE pseudo_crate_table[] = {
/*    Part #                        Var                  Rev    Head Num     Crate Number          */
/*    ------                        ---                  ---    --------     ------------          */
    { TYPE_DRVR_PSEUDO_CRATE,       0,                   REV_A, 1   ,       CR_NUM_DRVR_1 },       /* driver */
    /*  { TYPE_GPIB_PSEUDO_CRATE,       TM_SYS_GPIB ,        REV_A, 1   , CR_NUM_SYS_GPIB },*/
    /* Sys gpib - disabled since no recent testers have it (only HiT), and no cadence syntax supports it */
    { TYPE_GPIB_PSEUDO_CRATE,       TM_USER_GPIB,        REV_A, 1   ,       CR_NUM_USER_GPIB },    /* user gpib */
    { TYPE_NON_EE_PSEUDO_CRATE,     PSEUDO_VAR_NON_EE,   REV_A, 1   ,       CR_NUM_NON_EE },       /* non_ee */
    { TYPE_DEVICES_PSEUDO_CRATE,    PSEUDO_VAR_DEVICES , REV_A, 1   ,       CR_NUM_DEVICES },      /* user_config devices */
    { TYPE_HSS_BUS_CRATE  ,         PSEUDO_VAR_HSS_BUS,  REV_A, 1   ,       HSS_BUS_CRATE  },   
};

static WORD NUM_PSEUDO_CRATES = ( sizeof (pseudo_crate_table) / sizeof (INV_PSEUDO_CRATE) );



#define NO_PPS_RAIL_PS 0

/* Rail PS for PPS                           Slots */
WORD NON_EE_SLOT_PPS_RAIL_PS[] = { 121, 122, 123, 124, 125, 126, 127, 128,
                                   131, 132, 133, 134, 135, 136, 137, 138,
                                   141, 142, 143, 144, 145, 146, 147, 148,
                                   151, 152, 153, 154, 155, 156, 157, 158 };  


//
//local functions
//
//driver crate
static BOOL get_driver_crate ( COUNT driver_crate, VOID **err_queue );
static VOID dump_local_drivers_table( FILE *outfile );

/* Part number prefix functions */
 COUNT get_pn_pfx( COUNT crate, COUNT slot, WORD id);
static COUNT get_pn_pfx_reg_bd ( COUNT crate, COUNT slot, WORD id );
static COUNT get_pn_pfx_head_bd ( COUNT crate, COUNT slot, WORD id);
static COUNT get_pn_pfx_pseudo_bd ( COUNT crate, COUNT slot, WORD id );
static WORD get_pseudo_crate_id ( COUNT crate );

//other non-ee device crates
static BOOL get_non_ee_crate ( COUNT non_ee_crate);
static BOOL  get_devices_crate( COUNT crate );
static BOOL  get_hss_crate ( COUNT crate_num );

//PPS RF stuff
static BOOL get_pps_rail_ps_inventory ( WORD *part, WORD *var, WORD *rev, LWORD *snum );
static VOID add_pps_rail_ps ( COUNT crate, WORD *slot_array, WORD array_sz );

static BOOL get_rf3g_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz );
static VOID add_rf3g_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz );

static BOOL get_rfp_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz );
static VOID add_rfp_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz );

static BOOL get_rfmp_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz );
static VOID add_rfmp_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz );

static VOID add_tmu_plus ( COUNT crate, WORD tmid,
                            WORD gpib_slot, WORD  dts_slot, WORD dts_rcv_slot );
static BOOL get_tmu_plus_inventory ( WORD tmid, WORD *tmu_plus, 
                                      WORD *gpib_id, WORD *dtsrx_id, 
                                      WORD *dts_model, WORD *dts_rev );
static VOID add_vect_proc ( COUNT crate, COUNT slot );
#ifdef UNUSED_CADENCE
static VOID add_tlbd3 ( COUNT crate, COUNT slot );
#endif // UNUSED_CADENCE

static VOID add_digital_crates_pseudo_backplane( );

/////////////////////////////////////////////////////////////////////////////
// This is the only entry point function for this file that process all pseudo
// crates
//
BOOL inv_synchro_pseudo_crates ( VOID **err_queue )
    {
    BOOL  ret_status = TRUE;
#if 0
    SLOT_DATA slot = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA slot;

	memset( &slot, 0, sizeof( slot ) );
#endif
    WORD  head_input = 0;
    COUNT index = 0;
    GPIB_INVENTORY_TABLE gpib_inv_table = GPIB_INVENTORY_TABLE_NULL_INIT;
    INV_PSEUDO_CRATE *ps_crate = NULL;
    BOOL op_gpib_crate_present = FALSE;
    SLOT_DATA *bp_ptr = NULL;
    
    TRACE trace("get_pseudo_crate");
    
    if ( NULL == err_queue )
        ;   /* Quiet the compiler */

    /* zero driver_is_present table */
    bzero( driver_is_present, sizeof(driver_is_present) );

    /* Initialize the driver table so tmid 0 is true.  This sets up a 
     * pseudo-driver tmid NO_TM_REQD which is always 'loaded'.  This simplifies
     * the algorithm because we can test "if ( driver_is_present [head][tmid] )"
     * and if no driver is required, the test will pass.
     */
    driver_is_present[NO_TM_REQD] = TRUE;
    op_gpib_crate_present = op_gpib_fill_in_crate_info();
    for ( index = 0; index < NUM_PSEUDO_CRATES; index++)
        {

        ps_crate = &(pseudo_crate_table[index]);
        if(PPU_AND_INV)
        {
            if(ps_crate->crate_number == CR_NUM_USER_GPIB)
                continue; //skip doing inventory for GPIB crate for partial powerup
            else if(get_crate(ps_crate->crate_number))
                free_crate(ps_crate->crate_number); //free the crate before doing re-inventory
            
        }
        head_input = ps_crate->head_number;
        if (head_input != 1) //only head 1 is valid
            continue; 
    
        /* Add backplane to board table.  All the backplanes are always
         * 'present', even if they are completely empty. 
         */
        slot.slot = 0; //backplane, make it explicit
        slot.head = head_input;
#if 0
        slot.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
        slot.data.id = ps_crate->bp_part;
        slot.data.variation = ps_crate->bp_var;
        slot.data.rev_level = ps_crate->bp_rev;
        
        if ((TRUE                   == op_gpib_crate_present) &&
            (TYPE_GPIB_PSEUDO_CRATE == slot.data.id))
            {
			SLOT_DATA* bp_data = bp_brd_slot(get_crate(CR_NUM_USER_GPIB));
			if(!bp_data)
                {
#if 0
                free(slot.data);
#else
                memset( &(slot.data), 0, sizeof( slot.data ) );
#endif
                return (FALSE);
                }
            else
                {
				bp_ptr         = bp_data;
                }

            /* Fill-in backplane info from user_config data... 
             */
            slot.data.id  = bp_ptr->config->board_spec.id;
            slot.data.variation = bp_ptr->config->board_spec.variation;
            slot.data.rev_level = bp_ptr->config->board_spec.rev_level;
            }

        slot.data.pn_pfx = get_pn_pfx( ps_crate->crate_number, slot.slot, slot.data.id );
        //set the pseudo config data
        set_board_pseudo_config(&slot);
        slot.name_filter = NULL;

        //add a new crate for this slot (actually this is the backplane)
        //check if the backplane for the crate exists already
        SLOT_DATA *bp_data = find_slot(ps_crate->crate_number, 0);
        if (!bp_data)
            add_slot(ps_crate->crate_number, &slot); //not found, add it
        else
            {
            //check the actual data
            if (bp_data->data.id)
                {
                fprintf(stderr, "Error: backplane data for crate %d already exist!\n", ps_crate->crate_number);
                }
            else
                {
#if 0
                bp_data->data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                bp_data->data = slot.data;
                }
            }
        
        switch ( slot.data.id )
            {
            case TYPE_DRVR_PSEUDO_CRATE:
                ret_status = get_driver_crate ( ps_crate->crate_number, err_queue );
				if ( LtxSoftwareUnitTest )
				{
					return ret_status;			//	that is all we needed - pretend drivers are present
				}
                break;
        
            case TYPE_GPIB_PSEUDO_CRATE:
                switch ( slot.data.variation )
                    {
                    case TM_SYS_GPIB:
                        if ( (driver_is_present[TM_SYS_GPIB]) &&
                             ( ! skip_inventory ) )
                            {
                            get_sys_gpib_crate ( &gpib_inv_table );
                            gpib_inv_table.head_set = head_input;
                            ret_status = gpib_board_manager ( ps_crate->crate_number,
                                                              &gpib_inv_table);
                            }
                        break;
                        
                    case TM_USER_GPIB:
                        if ( using_sim )
                            {
                            //	uncomment to make visible in simulator
                            //  driver_is_present[TM_USER_GPIB] = 1;
                            }
                        if ( (driver_is_present[TM_USER_GPIB]) &&
                             ( ! skip_inventory ) )
                            {
                            get_user_gpib_crate ( &gpib_inv_table );
                            gpib_inv_table.head_set = head_input;
                            ret_status = gpib_board_manager ( ps_crate->crate_number,
                                                              &gpib_inv_table);
                            }
                        break;
                        
                    default:   
                        break;
                    }
                break;
        
            case TYPE_NON_EE_PSEUDO_CRATE:
                /* TYPE_NON_EE_PSEUDO_CRATE == TYPE_DEVICES_PSEUDO_CRATE */
                switch ( slot.data.variation )
                    {
                    case PSEUDO_VAR_NON_EE:
                        ret_status = get_non_ee_crate (ps_crate->crate_number);
                        break;
                    case PSEUDO_VAR_DEVICES:
                        ret_status = get_devices_crate (ps_crate->crate_number);
                        break;
                      case PSEUDO_VAR_HSS_BUS:
                        ret_status = get_hss_crate(ps_crate->crate_number);
                        break;
                    default:
                        break;
                    }
                break;
                
            default:
                ret_status = FALSE;
                break;
                
            }
#if 0
        //free memory to prevent memory leak
        if (bp_data)
            free(slot.data);
#endif
        }    

    //process portable GPIB inventory
    if(!partial_powerup) //skip for partial powerup
        inventory_GPIB_portable ( err_queue );
    //add pseudo backplane to the digital crates
    add_digital_crates_pseudo_backplane( );
    
    if ( debug_inventory )
        {
        dump_local_drivers_table(stdout);
        }

    return ret_status;
    
    }


/********************************************************************
 *    SECTION: DRIVER CRATES
 *
 *     The Driver crates hold drivers.  There is one crate for each head.
 *  In the OS, the drivers are held in the tc res_tab.  This table must
 *  be all configured (tcif pwrup_done() function run )before we can query for
 *  drivers.  The tcif tables holding drivers are incomplete in that they don't
 *  hold the TC-based drivers, so the tc res_tab had to be used.
 *     TMID numbers for drivers are used the slot numbers because they 
 *  are guaranteed to be unique for a given driver.  They are used for
 *  the part numbers because they are too low to run into current LTX 
 *  part numbers, and because there are too many to take out part numbers
 *  for all of them.
 ********************************************************************/

/*-h- static BOOL get_driver_crate ( COUNT driver_crate, VOID **err_queue )
 *
 *  driver_crate - The inventory crate we want to add to
 *  head_input   - The head we are testing for drivers on.
 *
 *  This routine adds the drivers on a head to the inventory database.
 */
static BOOL get_driver_crate ( COUNT driver_crate, VOID **err_queue )
    {
    BOOL            ret_status = TRUE;
    const char      *drvr_name = NULL;
    TEXT            altered_name [MAX_BD_NAME_LEN];
    WORD            tmid  = 0;
    WORD            bank  = 0; //not used
    TBOOL           multiple = 0;
    DEV_ENT        *tm = NULL;
#if 0
    SLOT_DATA       driver = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA       driver;

	memset( &driver, 0, sizeof( driver ) );
#endif
    //not sure why these two are treated specially in simulator
    BOOL       rf01_loaded = FALSE;
    BOOL       rf02_loaded = FALSE;
    
    TRACE trace("get_driver_crate");

    if ( resources.restab)
        {
        tm = resources .restab + 1;

        //note: ideally the TMs in the resources table should be ordered by tmid, in fact, they may be
        //different, e.g. if we say "install_tc_tm aws xxx -d aws2000", the tmid index is 29(AWS), but the
        //actual driver TMID is 32 (aws2000)
        for (tmid = 1 ; tmid < MAX_TM ; tmid++, tm++)
            {
            //temporarily disable the requirement of "tm->loaded" to see if it works
            if  ( ( tm->here && tm->loaded )
					|| ( using_sim && 
						  ( (rf01_loaded && ( tm->tmid == TM_RF01_1 || tm->tmid == TM_RF01_2 ))
							|| (rf02_loaded && ( tm->tmid == TM_RF02_1 || tm->tmid == TM_RF02_2 )) ) )
					|| ( LtxSoftwareUnitTest && (tmid != 29) )  // aws and aws2000 can not be available in inventory rules
                )
                {
                if (using_sim)
                    {
                    if( tm->tmid == TM_RF01 ) rf01_loaded = TRUE;
                    if( tm->tmid == TM_RF02 ) rf02_loaded = TRUE;
                    }

                //create slot data for this pseudo crate
                driver.slot = tm->tmid;
                driver.name_filter = NULL;
#if 0
                driver.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                driver.data.id = tm->tmid;
                driver.data.variation = tm->multiple;
                driver.data.rev_level = 0x4141;
                driver.data.pn_pfx = get_pn_pfx (driver_crate, tm->tmid, tm->tmid);

                //set the pseudo config info
                set_board_pseudo_config(&driver);
                //we know the tmid-s are ordered
                add_slot(driver_crate, &driver);
                
                /* Prepend the driver name with DRIVER_PREFIX.  The check on
                 *  driver_is_present prevents numerous error messages caused by
                 *  trying to move the same board to the name_filter_table.
                 */
                if ( ! driver_is_present[tm->tmid] )
                    {
                    drvr_name = tmid_to_tmname ( tm->tmid );
                    strcpy ( altered_name, DRIVER_PREFIX );
                    strcat ( altered_name, drvr_name );

                    if( ! name_filter_in_table( altered_name,
                                                DRIVER_FILTER,
                                                driver.data.pn_pfx,
                                                driver.data.id,
                                                driver.data.variation,
                                                driver.data.variation))
                        {    
                        move_to_name_filter_table ( altered_name, 
                                                    DRIVER_FILTER,
                                                    driver.data.pn_pfx,
                                                    driver.data.id,
                                                    driver.data.variation,
                                                    driver.data.variation,
                                                    err_queue );
                        }
                    }

                /* Build the driver_is_present table here */
                driver_is_present[tm->tmid]     = TRUE;
                } //end for loop

            }
        }
    //here we need to make sure the slots are ordered(tmids are slot numbers), if not, we need to order it
    sort_crate_slots(driver_crate); //just to make sure
    return TRUE;
    }


/*-h- static VOID dump_local_drivers_table( FILE *outfile)
 *
 *  This routine prints a copy of the local driver table to stdout 
 */
static VOID dump_local_drivers_table( FILE *outfile )
    {
    COUNT tmid = 0;

    fprintf ( outfile, "\n\n" );
    fprintf ( outfile, "Driver's Inventory: ( 1 = Loaded, 0 = Not Loaded )\n" );
    fprintf ( outfile, "--------------------------------------------------\n" );
    fprintf ( outfile, "%10s, %20s, %10s\n", 
                       "Tmid", "TM name", "Status");

    for ( tmid = 0; tmid < TM_TABLE_SIZE; tmid++ )
        {
        fprintf ( outfile,  "%10d, %20s, %10d\n",
                  tmid, tmid_to_tmname (tmid),
                  driver_is_present[tmid]);
        }
    fprintf ( outfile, "\n\n" );
    }


/********************************************************************
 *    SECTION: NON_EE CRATE
 *
 *  The Non_Ee crate holds objects which are not eepromed, not drivers,
 *  and are not on the GPIB bus.  They do not, in general, support any
 *  direct means of identifying them.  We id them in any way we can.
 *  Each device will require a separate approach.  The important eeprom
 *  fields will be filled in with whatever information is available. 
 *  Hopefully there won't be too many of these. 
 ********************************************************************/

/*-h- static BOOL get_non_ee_crate ( COUNT non_ee_crate, WORD head_input )
 *
 *  non_ee_crate - The inventory crate we want to add to
 *  head_input   - The head we are testing for drivers on.
 *
 *  This routine adds the non_eepromed crate to inventory.
 */
static BOOL get_non_ee_crate ( COUNT non_ee_crate)
    {
    INT n = 0;
    WORD tmid = 0;

    ////////////////////////////////////////////////////////////////
    //NOTE: Please add those slots in order, otherwise you need to
    //order the slots in this crate
    //IMPORTANT!!!!!
    ////////////////////////////////////////////////////////////////
    /*********************************************************/
    /* These need to be in sync with the configurator rules. */
    /*********************************************************/

    /*   Virtual Board                        Virtual Slot(s) */
    /*   ============================         =============== */
    WORD NON_EE_SLOT_TMU_PLUS_GPIB            = 1;
    WORD NON_EE_SLOT_TMU_PLUS_DTS             = 2;
    WORD NON_EE_SLOT_TMU_PLUS_DTS_RECV        = 3;
    WORD NON_EE_SLOT_VX4_TLBD3                = 8;
    WORD NON_EE_SLOT_VP                       = 11;   
    WORD NON_EE_SLOT_PTS_1                    = 21;

    //note: make sure all these slots are ordered
    /* RF generators for rfp                    Slots RF_1, RF_2, AUX, LOCAL_OSC, CLK_1, CLK_2 */
    WORD NON_EE_SLOT_RFP_RF_GEN[RFP_TOTAL_GEN] = { 100, 101, 102, 103,   105,   106 };  
    
    /* RFMP slots are different from RFP because they are particular to the TM */
    /* RF gens for rfmp slots (in enum order)      GEN_1, GEN_2, GEN_3, GEN_4, LOCAL_OSC, CLK_1, CLK_2 */
    WORD NON_EE_SLOT_RFMP_RF_GEN[RFMP_TOTAL_GEN] = { 160,   161,   162,   163,  164,   165,   166 };  
  
    /* RF generators for rf3g                    Slots */
    WORD NON_EE_SLOT_RF3G_RF_GEN[RF3G_MAX_GPIB_GENS] = { 110, 111, 112 };  

    TRACE trace("get_non_ee_crate");


    
    if ( driver_is_present [TM_TMU] )
    {
        tmid = TM_TMU;
    }
    else if ( driver_is_present [TM_TMU_1] )
    {
        tmid = TM_TMU_1;
    }
    else if ( driver_is_present [TM_TMU_2] )
    {
        tmid = TM_TMU_2;
    }
    else
    {
        tmid = 0;
    }
            
    if ( tmid )
        {
        add_tmu_plus  ( non_ee_crate, 
                        tmid,
                        NON_EE_SLOT_TMU_PLUS_GPIB,
                        NON_EE_SLOT_TMU_PLUS_DTS, 
                        NON_EE_SLOT_TMU_PLUS_DTS_RECV );
        }

    add_vect_proc ( non_ee_crate, NON_EE_SLOT_VP                );

#ifdef UNUSED_CADENCE
    if (digitalCrateType >= EVX_VX4 && digitalCrateType <= EVX_VX6)  /* Only add if we have a TH_HF_VX4 head */
        add_tlbd3 (non_ee_crate,  NON_EE_SLOT_VX4_TLBD3    );
#endif // UNUSED_CADENCE

    tmid = 0;
    /************************************************************/
    /**************** RFP ***************************************/
    /************************************************************/
    if ( driver_is_present [TM_RFP] )  tmid = TM_RFP;

    if ( TM_RFP == tmid )
        {
        add_rfp_rf_gens ( non_ee_crate, NON_EE_SLOT_RFP_RF_GEN, RFP_TOTAL_GEN);
        }

    tmid = 0;
    /************************************************************/
    /**************** RFMP ***************************************/
    /************************************************************/
    if ( driver_is_present [TM_RFMP] )  tmid = TM_RFMP;
    if ( TM_RFMP == tmid )
        {
        add_rfmp_rf_gens ( non_ee_crate, NON_EE_SLOT_RFMP_RF_GEN, RFMP_TOTAL_GEN );
        }

    tmid = 0;
    /************************************************************/
    /**************** RF3G ***************************************/
    /************************************************************/
    if ( driver_is_present [TM_RF3G] )  tmid = TM_RF3G;
    if ( tmid == TM_RF3G ) 
        {
        pr (P_BTUP, "    Adding the RF3G generators to inventory...\n");
        add_rf3g_rf_gens ( non_ee_crate, NON_EE_SLOT_RF3G_RF_GEN, RF3G_MAX_GPIB_GENS );  
        }

    tmid = 0;
    /************************************************************/
    /**************** PPS/CPS ***********************************/
    /************************************************************/
    if ( driver_is_present [TM_PPS] )
        tmid = TM_PPS;
    if ( tmid == TM_PPS ) 
        {
        pr (P_BTUP, "    Adding the PPS rail PS to inventory...\n");
        add_pps_rail_ps ( non_ee_crate, NON_EE_SLOT_PPS_RAIL_PS,  PPS_MAX_CHAN / PPS_CHANS_PER_MODULE * 2);
        }

    //sort this crate (will not be necessary if all slots are ordered)
    sort_crate_slots(non_ee_crate);
    return TRUE;
    }

/*-h- VOID add_pps_rail_ps ( COUNT crate, WORD *slot_array, WORD array_sz ) 
 *
 *       crate       - The crate we are adding to
 *       *slot_array - The array of slot numbers to check for/add
 *       array_sz    - The number of slots
 *
 */
static VOID add_pps_rail_ps ( COUNT crate, WORD *slot_array, WORD array_sz )
    {
#if 0
    SLOT_DATA         entry   = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA         entry;

	memset ( &entry, 0, sizeof( entry ) );
#endif
    WORD              part[sizeof(NON_EE_SLOT_PPS_RAIL_PS)/sizeof(WORD)] = {0};
    WORD              var [sizeof(NON_EE_SLOT_PPS_RAIL_PS)/sizeof(WORD)] = {0};
    WORD              rev [sizeof(NON_EE_SLOT_PPS_RAIL_PS)/sizeof(WORD)] = {0};
    LWORD             snum[sizeof(NON_EE_SLOT_PPS_RAIL_PS)/sizeof(WORD)] = {0};
    WORD              i                     = 0;
    WORD	      slt_idx		    = 0;  
    
    TRACE trace("add_pps_rail_ps");

    /* Initially, set the parts to not present */
    for ( i = 0; i < sizeof(NON_EE_SLOT_PPS_RAIL_PS)/sizeof(WORD); i++ )
        part[i] = NO_PPS_RAIL_PS;

    /* Send the action packets and get results */
    if ( get_pps_rail_ps_inventory ( part, var, rev, snum) )
        {
        /* Format into an eeprom read, and submit to inventory */
            {
            for ( i = 0, slt_idx = 0; i < array_sz/2; i++ )
                {
                if ( NO_PPS_RAIL_PS != part[i] )
                    {
                    if ( part[i] == TYPE_CPS_PMPC )
                        {
                        slt_idx = i + PPS_MAX_CHAN / PPS_CHANS_PER_MODULE * 2;                    
                        }
                    else
                        {
                        slt_idx = i;
                        }

                    entry.slot = slot_array[slt_idx];
#if 0
                    entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                    entry.data.id   = part[i];
                    entry.data.variation  = var[i];
                    entry.data.rev_level  = rev[i];
                    entry.data.snum = snum[i];
                    entry.data.pn_pfx     = 865;
                    entry.name_filter   = NULL;

                    set_board_pseudo_config(&entry);
                    add_slot(crate, &entry);
                    }
                }
            }
        }
    }

/*-h- BOOL get_pps_rail_ps_inventory ( WORD *part, WORD *var, WORD *rev, LWORD *snum )
 *
 *   This function will add the pps rf generators to inventory by sending
 *   and receiving the following action packets:
 *
 * FUNCTION PKT FORMAT:
 *   OP  [ PPS_RD_PMPC_ID_EEPROMS ]
 *
 * ANSWER PKT FORMAT
 *   struct PMPC_ID_EEPROM_PER_TESTER
 *
 *  This function returns the status of the query
 */
static BOOL get_pps_rail_ps_inventory ( WORD *part, WORD *var, WORD *rev, LWORD *snum )
    {
    PMPC_ID_EEPROM_PER_TESTER  rail_ps_id_eeprom_tester;
    PMPC_ID_EEPROM_PER_HD     *rail_ps_id_eeprom_hd;
    WORD          module;
    LWORD         status = STS_OK;
    WORD          apk [ 3 ];
    WORD          pkt;
    BOOL          all_ok = TRUE;
    WORD	  idx;

    /* Set up the outgoing action packet */
    pkt = 1;
    if (need_swap(TM_PPS))
        {
        apk [ pkt++ ] = SWAPS(PPS_RD_PMPC_ID_EEPROMS);
        apk [ pkt++ ] = SWAPS(TM_EOAP);
        apk[0] = SWAPS(pkt);
        }
    else
        {
        apk [ pkt++ ] = PPS_RD_PMPC_ID_EEPROMS;
        apk [ pkt++ ] = TM_EOAP;
        apk[0] = pkt;
        }
    
    /* Send it */
    all_ok = proc_tm_apk ( TM_PPS, apk, &status );

    if ( ! all_ok || status != STS_OK )
        return (FALSE);

    /* Get the answer out of the reply */
    LWORD size = 0;
    status = tc_get_data ( TM_PPS, sizeof(rail_ps_id_eeprom_tester), &size, (WORD*)&rail_ps_id_eeprom_tester );
    if (status == STS_OK)
        {
            {
            rail_ps_id_eeprom_hd = &rail_ps_id_eeprom_tester.rail_ps_per_hd[0];
            for ( idx = 0; idx < ( PPS_MAX_CHAN / PPS_CHANS_PER_MODULE ); idx++ )
                {
		module = idx;

                /* ENDIAN_ISSUE - Need to check this code */
				//	
				//	And now we have in SPR 116559
				//
                    if ((rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].id == TYPE_CPS_PMPC)
                        ||(rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].id == TYPE_PPS_PMPC))
					{
						if (need_swap2(TM_PPS)) // only true when on a Linux tester
						{
							WORD *pData = (WORD *)(&(rail_ps_id_eeprom_hd->rail_ps_per_mod[idx]));

							// Byteswap the bytes and short swap the longs so that the struct is
							// filled correctly
							AP_ISWAPSTR( pData[4] );   // var       & chk1
							AP_ISWAPSTR( pData[10] );  // user_rev  & user_var
							AP_ISWAPSTR( pData[14] );  // soft_vers & soft_var
							AP_ISWAPSTR( pData[15] );  // rwk_ctr   & chk2
							AP_ISWAPL( *((LWORD *)&(rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].snum)) );
							AP_ISWAPL( *((LWORD *)&(rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].trnum)) );
							AP_ISWAPL( *((LWORD *)&(rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].status)) );

						}

                        part[module] =  rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].id;
                        var [module] =  rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].var;
                        rev [module] =  rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].rev;
                        memcpy(&snum[module], rail_ps_id_eeprom_hd->rail_ps_per_mod[idx].snum, sizeof(LWORD));

                    }

                }
            }
        }
    else
        return (FALSE);

    return (TRUE);
    }

#define NO_GEN_PRESENT_PART 0
/*-h- VOID add_rfp_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz ) 
 *
 *       crate       - The crate we are adding to
 *       *slot_array - The array of slot numbers to check for/add
 *       array_sz    - The number of slots
 *
 */
static VOID add_rfp_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz )
    {
#if 0
    SLOT_DATA entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    WORD  part[RFP_TOTAL_GEN] = {0};
    LWORD snum[RFP_TOTAL_GEN] = {0};
    WORD  i = 0;
    TRACE trace("add_rfp_rf_gens");

    /* Make sure our array of parts can hold the passed in array */
    /*if ( (sizeof(part)/sizeof(part[0])) != array_sz)
        {
        printf ("WARNING: PROBLEM in %s, File %s, Line %d\n",
                "add_rfp_rf_gens()", __FILE__, __LINE__);
        exit(1);
        }*/ //this check does not seem to be necessary

    /* Initially, set the parts to not present */
    for ( i = 0; i < RFP_TOTAL_GEN ; i++ )  part[i] = NO_GEN_PRESENT_PART;
    
    /* Send the action packets and get results */
    if ( get_rfp_rfgen_inventory ( part, snum, array_sz ) )
        {
        /* Format into an eeprom read, and submit to inventory */
        for ( i = 0; i < array_sz; i++ )
            {
            if ( NO_GEN_PRESENT_PART == part[i] ) continue;
            entry.slot          = slot_array[i];
#if 0
            entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
            entry.data.id   = part[i];
            entry.data.snum = snum[i];
            entry.data.pn_pfx        = 875;
            /* Trivial from here down */
            entry.data.variation  = 0;
            entry.data.rev_level  = REV_A;
            entry.name_filter   = NULL;

            set_board_pseudo_config(&entry);
            add_slot(crate, &entry);
            }
        }
    }
/*-h- VOID add_rfmp_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz ) 
 *
 *       crate       - The crate we are adding to
 *       *slot_array - The array of slot numbers to check for/add
 *       array_sz    - The number of slots
 *
 */
static VOID add_rfmp_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz )
    {
#if 0
    SLOT_DATA entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    WORD  part[RFMP_TOTAL_GEN] = {0};
    LWORD snum[RFMP_TOTAL_GEN] = {0};
    WORD  i = 0;
    TRACE trace("add_rfmp_rf_gens");

    /* Make sure our array of parts can hold the passed in array */
    /*if ( (sizeof(part)/sizeof(part[0])) != array_sz)
        {
        printf ("WARNING: PROBLEM in %s, File %s, Line %d\n",
                "add_rfmp_rf_gens()", __FILE__, __LINE__);
        exit(1);
        }*/
    
    /* Initially, set the parts to not present */
    for ( i = 0; i < RFMP_TOTAL_GEN ; i++ )  part[i] = NO_GEN_PRESENT_PART;
    
    /* Send the action packets and get results */
    if ( get_rfmp_rfgen_inventory ( part, snum, array_sz ) )
        {
        /* Format into an eeprom read, and submit to inventory */
        for ( i = 0; i < array_sz; i++ )
            {
            if ( NO_GEN_PRESENT_PART == part[i] ) continue;
            entry.slot          = slot_array[i];
#if 0
            entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
            entry.data.id   = part[i];
            entry.data.snum = snum[i];
            /* Trivial from here down */
            entry.data.variation  = 0;
            entry.data.rev_level  = REV_A;
            entry.data.pn_pfx        = 875;
            entry.name_filter   = NULL;

            set_board_pseudo_config(&entry);
            add_slot(crate, &entry);
            }
        }
    }
/*-h- VOID add_rf3g_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz ) 
 *
 *       crate       - The crate we are adding to
 *       *slot_array - The array of slot numbers to check for/add
 *       array_sz    - The number of slots
 *
 */
static VOID add_rf3g_rf_gens ( COUNT crate, WORD *slot_array, WORD array_sz )
    {
#if 0
    SLOT_DATA entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    WORD  part[RF3G_MAX_GPIB_GENS] = {0};
    LWORD snum[RF3G_MAX_GPIB_GENS] = {0};
    WORD  i = 0;
    
    TRACE trace("add_rf3g_rf_gens");
    

    /* Initially, set the parts to not present */
    for ( i = 0; i <RF3G_MAX_GPIB_GENS ; i++ )  part[i] = NO_GEN_PRESENT_PART;

    /* Send the action packets and get results */
    if ( get_rf3g_rfgen_inventory ( part, snum, array_sz) )
        {
        /* Format into an eeprom read, and submit to inventory */
        for ( i = 0; i < array_sz; i++ )
            {
            if ( NO_GEN_PRESENT_PART == part[i] ) continue;
            entry.slot          = slot_array[i];
#if 0
            entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));            
#endif
            entry.data.id   = part[i];
            entry.data.snum = snum[i];
            /* Trivial from here down */
            entry.data.variation  = 0;
            entry.data.rev_level  = REV_A;
            entry.data.pn_pfx     = 875;
            entry.name_filter   = NULL;

            set_board_pseudo_config(&entry);
            add_slot(crate, &entry);
            }
        }
       
    }
 
/* Based upon action packet, about twice as big as needed */
#define RFP_MAX_RECV_WORDS   ( (RFP_TOTAL_GEN+1) * (sizeof(WORD) + sizeof(LWORD)) )   
/*-h- BOOL get_rfp_rfgen_inventory ( WORD hd, WORD *part, LWORD *snum, WORD array_sz )
 *
 *   This function will add the rfp rf generators to inventory by sending
 *   and receiving the following action packets:
 *
 * FUNCTION PKT FORMAT:
 *   OP  [ RFP_GET_INVENTORY ]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD ] size_in_bytes
 *   [ WORD ]  number of generators
 *   for i = 0 to num generators
 *       [ WORD ]  model of generator
 *       [ LWORD ] serial number of gen
 *   end_for
 *
 *  This function returns the status of the query
 */
static BOOL get_rfp_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz )
    {
    WORD          tmid   = TM_RFP;
    WORD          opcode = RFP_GET_INVENTORY;
    WORD          response [ RFP_MAX_RECV_WORDS ];
    LWORD         max_size_response =  RFP_MAX_RECV_WORDS * sizeof (WORD);
    WORD          num_gen,  i;
    WORD          ct;

    LWORD         status = STS_OK;
    WORD          apk[ 10 ]; /* This should be more than enough */
    WORD          pkt;
    BOOL          all_ok = TRUE;

    WORD          gen_part_map[NUM_RF_GEN_MODELS];

    /* Set up the map of generator to part */
    gen_part_map [RF_GEN_SMHU  ] = 443 ;
    gen_part_map [RF_GEN_SME03 ] = 526 ;
    gen_part_map [RF_GEN_SMIQ  ] = 530 ;
    gen_part_map [RF_GEN_SME06 ] = 606 ;
    gen_part_map [RF_GEN_SMIQ06] = 601 ;
    gen_part_map [RF_GEN_ABSENT] = NO_GEN_PRESENT_PART ;

    /* Set up the outgoing action packet */
    pkt = 1;
    if (need_swap(tmid))
        {
        apk[pkt++]   = SWAPS(opcode);
        apk[pkt++]   = SWAPS(TM_EOAP);
        apk[0]       = SWAPS(pkt);
        }
    else
        {
        apk[pkt++]   = opcode;
        apk[pkt++]   = TM_EOAP;
        apk[0]       = pkt;
        }

    /* Send it */
    all_ok = proc_tm_apk ( tmid, apk, &status );
    if ( ! all_ok || status != STS_OK)                     return FALSE;

    /* Get the answer out of the reply */
    LWORD size = 0;
    status = tc_get_data( tmid, max_size_response, &size, response );
    if (status == STS_OK)
        {
        ct = 0;
        num_gen = need_swap(tmid) ? SWAPS(response[ct]) : response[ct];
        ct++;
        if ( num_gen > array_sz )   return FALSE;
        for ( i = 0; i < num_gen; i++ )
            {
            part[i]  = gen_part_map [ response[ct++] ];
            memcpy(&snum[i], &response[ct], sizeof(LWORD));
            ct += 2; // hard coded for LWORD 
            if (need_swap(tmid))
                {
                part[i] = SWAPS(part[i]);
                snum[i] = SWAPL(snum[i]);
                }
            }
        }
    else    return FALSE;
    
    return TRUE;
    }
/* Based upon action packet, about twice as big as needed */
#define RFMP_MAX_RECV_WORDS   ( (RFMP_TOTAL_GEN+1) * (sizeof(WORD) + sizeof(LWORD)) )   
/*-h- BOOL get_rfmp_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz )
 *
 *   This function will add the rfmp rf generators to inventory by sending
 *   and receiving the following action packets:
 *
 * FUNCTION PKT FORMAT:
 *   OP  [ RFMP_GET_INVENTORY ]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD ] size_in_bytes
 *   [ WORD ]  number of generators
 *   for i = 0 to num generators
 *       [ WORD ]  model of generator
 *       [ LWORD ] serial number of gen
 *   end_for
 *
 *  This function returns the status of the query
 */
static BOOL get_rfmp_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz )
    {
    WORD          tmid   = TM_RFMP;
    WORD          opcode = RFMP_GET_INVENTORY;
    WORD          response [ RFMP_MAX_RECV_WORDS ];
    LWORD         max_size_response =  RFMP_MAX_RECV_WORDS * sizeof (WORD);
    WORD          num_gen,  i;
    WORD          ct;

    LWORD         status = STS_OK;
    WORD          apk[ 10 ]; /* This should be more than enough */
    WORD          pkt;
    BOOL          all_ok = TRUE;

    WORD          gen_part_map[NUM_RF_GEN_MODELS];

    /* Set up the map of generator to part */
    gen_part_map [RF_GEN_SMHU  ] = 443 ;
    gen_part_map [RF_GEN_SME03 ] = 526 ;
    gen_part_map [RF_GEN_SMIQ  ] = 530 ;
    gen_part_map [RF_GEN_SME06 ] = 606 ;
    gen_part_map [RF_GEN_SMIQ06] = 601 ;
    gen_part_map [RF_GEN_ABSENT] = NO_GEN_PRESENT_PART ;

    /* Set up the outgoing action packet */
    pkt = 1;
    if (need_swap(tmid))
        {
        apk[pkt++]   = SWAPS(opcode);
        apk[pkt++]   = SWAPS(TM_EOAP);
        apk[0]       = SWAPS(pkt);
        }
    else
        {
        apk[pkt++]   = opcode;
        apk[pkt++]   = TM_EOAP;
        apk[0]       = pkt;
        }

    /* Send it */
    all_ok = proc_tm_apk ( tmid, apk, &status );
    if ( ! all_ok || status != STS_OK)                     return FALSE;

    /* Get the answer out of the reply */
    LWORD size = 0;
    status = tc_get_data ( tmid, max_size_response, &size, response );
    if (status == STS_OK)
        {
        ct = 0;
        num_gen = need_swap(tmid) ? SWAPS(response[ct]) : response[ct];
        ct++;
        if ( num_gen > array_sz )   return FALSE;
        for ( i = 0; i < num_gen; i++ )
            {
            part[i]  = gen_part_map [ response[ct++] ];
            memcpy(&snum[i], &response[ct], sizeof(LWORD));
            ct += 2; // hard coded for LWORD 
            if (need_swap(tmid))
                {
                part[i] = SWAPS(part[i]);
                snum[i] = SWAPL(snum[i]);
                }
            }
        }
    else    return FALSE;
    
    return TRUE;
    }

/* Based upon action packet, about twice as big as needed */
#define RF3G_MAX_RECV_WORDS   ( (RF3G_MAX_GPIB_GENS+1) * (sizeof(WORD) + sizeof(LWORD)) )   
/*-h- BOOL get_rf3g_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz )
 *
 *   This function will add the rf3g rf generators to inventory by sending
 *   and receiving the following action packets:
 *
 * FUNCTION PKT FORMAT:
 *   OP  [ RF3G_GET_INVENTORY ]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD ] size_in_bytes
 *   [ WORD ]  number of generators
 *   for i = 0 to num generators
 *       [ WORD ]  model of generator
 *       [ LWORD ] serial number of gen
 *   end_for
 *
 *  This function returns the status of the query
 */
static BOOL get_rf3g_rfgen_inventory ( WORD *part, LWORD *snum, WORD array_sz )
    {
    WORD          tmid   = TM_RF3G;
    WORD          opcode = RF3G_GET_INVENTORY;
    WORD          response [ RF3G_MAX_RECV_WORDS ];
    LWORD         max_size_response =  RF3G_MAX_RECV_WORDS * sizeof (WORD);
    WORD          num_gen,  i;
    WORD          ct;

    LWORD         status = STS_OK;
    WORD          apk[ 10 ]; /* This should be more than enough */
    WORD          pkt;
    BOOL          all_ok = TRUE;

    WORD          gen_part_map[NUM_RF3G_GEN_MODELS];

    /* Set up the map of generator to part */
    gen_part_map [RF3G_GEN_SMHU  ] = 443 ;
    gen_part_map [RF3G_GEN_SME03 ] = 526 ;
    gen_part_map [RF3G_GEN_SMIQ  ] = 530 ;
    gen_part_map [RF3G_GEN_ABSENT] = NO_GEN_PRESENT_PART ;

    /* Set up the outgoing action packet */
    pkt = 1;
    if (need_swap(tmid))
        {
        apk[pkt++]   = SWAPS(opcode);
        apk[pkt++]   = SWAPS(TM_EOAP);
        apk[0]       = SWAPS(pkt);
        }
    else
        {
        apk[pkt++]   = opcode;
        apk[pkt++]   = TM_EOAP;
        apk[0]       = pkt;
        }

    /* Send it */
    all_ok = proc_tm_apk ( tmid, apk, &status );
  
    if ( ! all_ok || status != STS_OK)                     return FALSE;
    
    /* Get the answer out of the reply */
    LWORD size = 0;
    status = tc_get_data( tmid, max_size_response, &size, response );
    if (status == STS_OK)
        {
        ct = 0;       
        num_gen = need_swap(tmid) ? SWAPS(response[ct]) : response[ct];
        ct++;
       
        if ( num_gen > array_sz )   return FALSE;
        for ( i = 0; i < num_gen; i++ )
            {
            part[i]  = gen_part_map [ response[ct++] ];
            memcpy(&snum[i], &response[ct], sizeof(LWORD));
            ct += 2; // hard coded for LWORD 
            if (need_swap(tmid))
                {
                part[i] = SWAPS(part[i]);
                snum[i] = SWAPL(snum[i]);
                }
            }
        }
    else    return FALSE;
    
    return TRUE;
    }

/*-h- static VOID add_tmu_plus ( COUNT crate,WORD tmid,
 *                                WORD gpib_slot, WORD  dts_slot, WORD dts_rcv_slot )
 *
 * crate        - The crate that the tmu_plus is assigned to
 * gpib_slot    - The slot assignment for the gpib component of the tmu_plus
 * dts_slot     - The slot assignment for the dts component of the tmu_plus
 * dts_rcv_slot - The slot assignment for the dts receiver component of the tmu_plus
 *
 * This function gets the tmu_plus and adds it to the board database.
 */
static VOID add_tmu_plus ( COUNT crate,    WORD tmid,
                            WORD gpib_slot, WORD  dts_slot, WORD dts_rcv_slot )
    {
#if 0
    SLOT_DATA entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    BOOL tmu_plus_is_present = FALSE ;
    WORD tmu_plus  = 0; 
    WORD gpib_id  = 0;
    WORD dtsrx_id  = 0; 
    WORD dts_model  = 0;
    WORD dts_rev  = 0;

    /* These allow for the retrieval of id info from the tmu_plus response.
     * Their format is id - most sig. 12 bits, and var - last 4 bits.  More info
     * on what is returned is given in the comment block for 
     * get_tmu_plus_inventory()
     */
    WORD ID_SHIFT_DN  = 4;
    WORD TMU_VAR_MASK = 0x000F;
 
    /* These need to be in sync with the configurator rules. */

    if ( get_tmu_plus_inventory (tmid, &tmu_plus, &gpib_id, 
                                 &dtsrx_id, &dts_model, &dts_rev) )
        {
        /* Apparently, even though it is listed as the TMU driver in
         * the powerup file, the driver really knows whether it is
         * a tmu or tmu_plus driver
         */
        if ( tmu_plus )    /* If there is no driver, skip the rest */
            {
            if ( gpib_id )
                {
#if 0
                entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                entry.data.id = gpib_id >> ID_SHIFT_DN ;
                entry.data.variation = (BYTE) (gpib_id &  TMU_VAR_MASK);
                entry.data.rev_level = REV_A;
                entry.data.pn_pfx  = get_pn_pfx( crate, entry.slot, entry.data.id );
                entry.slot         = gpib_slot;
                entry.name_filter  = NULL;
                set_board_pseudo_config(&entry);
                add_slot ( crate, &entry );
                }
                
            if ( dtsrx_id )
                {
#if 0
                entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                entry.data.id  = dtsrx_id >> ID_SHIFT_DN ;
                entry.data.variation = (BYTE) (dtsrx_id &  TMU_VAR_MASK);
                entry.data.rev_level = REV_A;
                entry.data.pn_pfx    = get_pn_pfx( crate, entry.slot, entry.data.id );
                entry.slot         = dts_rcv_slot;
                entry.name_filter  = NULL;
                set_board_pseudo_config(&entry);
                add_slot ( crate, &entry );
                }
    
             if ( dts_model )  /* This one is a little different */
                {
#if 0
                entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA)); 
#endif
                entry.data.id  = TYPE_NON_EE_TMU_PLUS_DTS;
                entry.data.variation = 0;
                entry.data.rev_level = dts_rev;
                entry.data.snum= (LWORD) dts_model;
                entry.data.pn_pfx       = get_pn_pfx( crate, entry.slot, entry.data.id );
                entry.slot         = dts_slot;
                entry.name_filter  = NULL;
                set_board_pseudo_config(&entry); //set pseudo config so we think it is configured
                add_slot(crate, &entry);
                }
            }
        }
    }

/*-h- BOOL get_tmu_plus_inventory ( WORD tmid, WORD *tmu_plus, 
 *                                  WORD *gpib_id, WORD *dtsrx_id, 
 *                                  WORD *dts_model, WORD *dts_rev )
 *
 * This function sends an action packet to the tmu_plus and gets the
 * response.  The function it calls in the driver is:
 *
 * WORD tmuplus_inventory(VOID)
 * 
 * FUNCTION PKT FORMAT:
 *   OP  [ WORD TMU_PLUS_INVENTORY ]
 *   AP->[ WORD NEXT_OP]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD size_in_bytes ]
 *   [ WORD tmu plus TRUE or FALSE ]
 *   [ WORD gpib board id ]
 *   [ WORD dtsrx board id ]
 *   [ WORD dts model ]
 *   [ WORD dts rev ]
 *
 * dts rev is returned high byte major rev
 * and low byte minor rev;
 * rev 3.5 would be 0x0305
 *
 *  This function returns the status of the query
 */
static BOOL get_tmu_plus_inventory ( WORD tmid, WORD *tmu_plus, 
                                      WORD *gpib_id, WORD *dtsrx_id, 
                                      WORD *dts_model, WORD *dts_rev )
    {
    LWORD         status = STS_OK;
    WORD          apk[ 10 ]; /* This should be more than enough */
    WORD          pkt  = 0;
    BOOL          all_ok = TRUE;

    WORD          opcode = TMU_PLUS_INVENTORY; 
    WORD          response [ TMU_PLUS_WORDS ];
    LWORD         max_size_response =  TMU_PLUS_WORDS * sizeof (WORD);

    pkt = 1;
    apk[pkt++]   = opcode;
    apk[pkt++]   = TM_EOAP;
    apk[0]       = pkt;

    /* tmu does not need to swap for Bi-Endian */
    all_ok = proc_tm_apk ( tmid, apk, &status );

    if ( ! all_ok || status != STS_OK)
        return FALSE;

    /* Get the answer out of the reply */
    LWORD size = 0;
    status =  tc_get_data ( tmid, max_size_response, &size, response );
    if (status == STS_OK)
        {
        *tmu_plus   = response[0];
        *gpib_id    = response[1];
        *dtsrx_id   = response[2];
        *dts_model  = response[3];
        *dts_rev    = response[4];
        }
    else
        {
        return FALSE;
        }        
    
    return TRUE;
    }

/*-h- COUNT get_pn_pfx ( COUNT crate, COUNT slot, WORD id );
 *  crate       - the crate number
 *  slot        - the slot number
 *  id          - board id (the middle part of P/N)
 *
 * This routine returns the P/N prefix for the board 
 */
COUNT get_pn_pfx ( COUNT crate, COUNT slot, WORD id )
    {
    if( crate < MAX_CRATE_NUM )     /* if regular crate */
        {
        return get_pn_pfx_reg_bd ( crate, slot, id );
        }
    else if ( Is_TH_Crate(crate) )  /* if test head crate */
        {
        return get_pn_pfx_head_bd ( crate, slot, id );
        }
    else                            /* pseudo crates */
        {
        return get_pn_pfx_pseudo_bd ( crate, slot, id );
        }
    }

/*-h- static COUNT get_pn_pfx_reg_bd ( COUNT crate, COUNT slot, WORD id )
 * crate        - crate number
 * slot         - slot number
 * id           - part number (middle part)
 *
 * It returns the part number prefix for the board in a regular crate
 */
static COUNT get_pn_pfx_reg_bd ( COUNT crate, COUNT /*slot*/, WORD id )
    {
    
    /* check for a range of valid numbers */
    if( ( crate < TC_CRATE_NUM ) || ( crate > MAX_CRATE_NUM ) )
        return 0;
    
     switch( id )
         {
        
         default:
             return  PN_PFX_REGULAR;
         }
    }

/*-h- static COUNT get_pn_pfx_head_bd ( COUNT crate, COUNT slot, WORD id)
 * crate        - crate number
 * slot         - slot number
 * id           - part number (middle part)
 *
 * It returns the part number prefix for the board in a head crate
 */  
static COUNT get_pn_pfx_head_bd ( COUNT crate, COUNT /*slot*/, WORD id)
    {
    /* check if the crate number is valid */
    if( ( crate < TH_CC_BASE ) || ( crate > (TH_CC_BASE + MAX_HEAD_NUM) ) )
        return 0;
    
    /* switch depending on the id  */
    switch (id )
        {

        default:
            return PN_PFX_REGULAR;
        }
    return 0;
    }


/*-h- static COUNT get_pn_pfx_pseudo_bd ( COUNT crate, COUNT slot, WORD id )
 * crate        - crate number
 * slot         - slot number
 * id           - part number (middle part)
 *
 * It returns the part number prefix for the board in a pseudo crate
 */    
static COUNT get_pn_pfx_pseudo_bd ( COUNT crate, COUNT slot, WORD id )
    {
    /* check if the crate number is in range */
    if( ( crate <= MAX_CRATE_NUM ) || (  Is_TH_Crate(crate) )  )
        return 0;
    
    switch ( get_pseudo_crate_id ( crate ) )
        {
        case TYPE_DRVR_PSEUDO_CRATE:
            {
            /* return 865 for crate 'backplane ', 0 otherwise */
            if( slot == SLOT_BP ) 
				{
				return PN_PFX_REGULAR;
				}
				else
				{
				return PN_PFX_DRIVER;
				}
			}
            
        case TYPE_GPIB_PSEUDO_CRATE:
            switch( id )
                {
                case TYPE_WAVE_DTS2070:
                case TYPE_WAVE_DTS2075:
                    return 874;
                    //break;
                    
                default:
                    return PN_PFX_REGULAR;
                }
        case TYPE_NON_EE_PSEUDO_CRATE:
            return PN_PFX_REGULAR;

        default:
            return PN_PFX_REGULAR;
        }

    }

/*-h- static WORD get_pseudo_crate_id ( COUNT crate )
 * crate        - the crate number
 *
 * Returns the part number (type) of the pseudo crate
 */
static WORD get_pseudo_crate_id ( COUNT crate )
    {
    int i;

    /* check for the range - if it is not a pseudo crate return 0 */
    if( ( crate < MAX_CRATE_NUM ) || ( Is_TH_Crate(crate) ) )
        return 0;
    
    for( i=0; i< NUM_PSEUDO_CRATES ; i++ )
        {
        if( crate == pseudo_crate_table[i].crate_number ) 
            return pseudo_crate_table[i].bp_part;
        }
    
    /* such a crate has not been found - return 0 */
    return 0;
    }

/*-h- LWORD vp_type_tc(LCOUNT *const vp_precs_ptr, 
 *                            LCOUNT *const vp_acc_size_ptr, 
 *                            LCOUNT *const vp_type_ptr)
 *
 * Used by the evTC inventory routine, to add the VP's
 * into the IU database. We have to keep this because
 * some RF IU's require the VP IU. Seems like a bad
 * idea to remove this from the IU data base even
 * though all PMOS OS's will ALWAYS have the VP's.
 *
 */
static LWORD vp_type_tc(LCOUNT *const vp_precs_ptr,
                        LCOUNT *const vp_acc_size_ptr,
                        LCOUNT *const vp_type_ptr)
    {
    *vp_precs_ptr    = 2;
    *vp_acc_size_ptr = 0;
    *vp_type_ptr     = 140;

    return (SUNTC_SIMULATOR);
    }

/*-h- static VOID add_vect_proc ( COUNT crate, COUNT slot )
 *
 * crate - The crate that the vect_proc is assigned to
 * slot  - The slot that the vect_proc is assigned to
 *
 * This function gets the vect_proc and adds it to the board database.
 *
 */
static VOID add_vect_proc ( COUNT crate, COUNT slot )
    {
    LCOUNT      precs  = 0;     /* precision                  */
    LCOUNT      acc_size  = 0;  /* Accumulator size           */
    LCOUNT      type  = 0;      /* The type of vp             */
    LWORD       vp_type  = 0;   /* Another way to type the vp */
#if 0
    SLOT_DATA   entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    
    TRACE trace("add_vect_proc");
    
    vp_type = vp_type_tc(&precs, &acc_size, &type);
#if 0
    entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
    
    switch (vp_type)
        {
        case WARI_2K_SPDP:
            entry.data.id = TYPE_NON_EE_VP_SKY_I;
            break;

        case WARII_8K_SPDP:
            entry.data.id = TYPE_NON_EE_VP_SKY_II;
            break;

        case CSPI_8M:
            entry.data.id = TYPE_NON_EE_VP_CSPI_8M;
            break;

        case CSPI_64M:
            entry.data.id = TYPE_NON_EE_VP_CSPI_64M;
            break;

        case WAR_SIMULATOR:
            entry.data.id = TYPE_NON_EE_VP_SIM;
            break;

        /* This is the only one we have from the PMOS 
         * project... 
         */
        case SUNTC_SIMULATOR:
            entry.data.id = TYPE_NON_EE_VP_SUNTC;
            break;

        default:
            entry.data.id = 0;
            break;
        }
       
    entry.data.variation  = (BYTE)  precs;
    entry.data.rev_level  = (WORD)  type;
    entry.data.snum = (LWORD) acc_size;

    if ( 0 != entry.data.id )
        {
        entry.slot         = slot;
        entry.data.pn_pfx = get_pn_pfx( crate, entry.slot, entry.data.id );
        entry.name_filter  = NULL;
        set_board_pseudo_config(&entry);
        add_slot(crate, &entry);
        }
    else
	{
#if 0
        free (entry.data); //free memory before leaving
#else
        memset( &(entry.data), 0, sizeof( entry.data) ); //clear memory before leaving
#endif
	}

    }

#ifdef UNUSED_CADENCE
/*-h- static VOID add_tlbd3 ( COUNT crate, COUNT slot )
 *
 * crate - The crate that the vx4_tlbd3 is assigned to
 * slot  - The slot that the vx4_tlbd3 is assigned to
 *
 * This function gets the vvx4_tlbd3 and adds it to the board database.
 */
static VOID add_tlbd3 ( COUNT crate, COUNT slot )
    {
#if 0
    SLOT_DATA   entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    int TLBD3_driver = -1;

    TRACE trace("add_tlbd3");

#if 0
    entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
    
    if(! using_sim )
       {
#ifdef LINUX_TARGET
       VMEBridge vme;

       if( !vme.Probe( 0x50000000 ) && vme.Probe( 0x40000000 ) ) {
           entry.data.id = TYPE_VX4_TLBD3;
       } else {
	   entry.data.id = 0;
       }
#else
       TLBD3_driver = open("/dev/evtlbd3", O_RDWR);
  
       if(TLBD3_driver < 0) 
          entry.data.id = 0;
       else
           {
           entry.data.id = TYPE_VX4_TLBD3;
           close(TLBD3_driver);
           }
#endif        
      }
    else
        entry.data.id = TYPE_VX4_TLBD3;

    entry.data.variation  = 0;
    entry.data.rev_level  = 0x4141;
    entry.data.snum = 0;

    if ( 0 != entry.data.id )
        {
        entry.slot         = slot;
        entry.data.pn_pfx       = get_pn_pfx( crate, entry.slot, entry.data.id );
        entry.name_filter  = NULL;
        set_board_pseudo_config(&entry);

        add_slot(crate, &entry);
        }
    else
		{
#if 0
        free (entry.data);
#else
        memset ( &(entry.data), 0, sizeof( entry.data ) );
#endif
		}

    }
#endif // UNUSED_CADENCE

/*************************************************************************************/
/* Devices crate Section
 *
 *************************************************************************************/

/*-h- static BOOL get_devices_crate ( COUNT crate )
 * crate        - crate number
 *
 * This routine performs pseudo inventory of the devices defined
 * in the user_config file.
 */
static BOOL get_devices_crate ( COUNT crate )
{
#if 0
    SLOT_DATA   entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    SLOT_DATA   *bd_ptr = 0;
    USER_CONF_DEV       *dev_tbl = user_conf_dev_tbl.tbl;
    int i = 0,j = 0;
    BOOL                flag = FALSE;

    if ( using_sim )
    {
        /* Create a special device for "simulator" 999-9999-99-99 */
        /* The IU simulator is created based on this device       */
        entry.slot              = 9999;
#if 0
        entry.data              = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
        entry.data.pn_pfx      = 999;
        entry.data.id          = 9999;
        entry.data.variation   = 99;
        entry.data.rev_level   = 99;
        entry.data.snum        = 0;
        set_board_pseudo_config(&entry);
        add_slot(crate, &entry);
    }
    
    /* use information stored in the user_conf_dev_tbl */
    for ( i=0; i< user_conf_dev_tbl.cnt; i++ )
        {
        /* add the device entry to the board database if DEV_FLAG_FORCE_IN_BD_DB is set */
        if( dev_tbl[i].flags & DEV_FLAG_FORCE_IN_BD_DB )
            {
            entry.slot          = dev_tbl[i].tag;
#if 0
            entry.data          = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
            entry.data.pn_pfx  = dev_tbl[i].pn_pfx;
            entry.data.id      = dev_tbl[i].pn_id;
            entry.data.variation  = dev_tbl[i].var;
            entry.data.rev_level  = dev_tbl[i].rev;
            entry.data.snum    = dev_tbl[i].snum;
            entry.name_filter   = NULL;
            //the config data is actually from the device table(it's actually configured!)
            set_board_pseudo_config(&entry);
            add_slot (crate, &entry);
            }
        else if( using_sim )
            {
            /* if using simulator and an apropriate entry exists in the list of mandatory devices,
               use the information from user_config file rather than default value */
            for( j=0; j<user_conf_mandatory_dev_tbl_sz; j++ )
                {
                if( dev_tbl[i].tag == user_conf_mandatory_dev_tbl[j].tag )
                    {
                    flag = FALSE;

                    if ((bd_ptr = find_slot(user_conf_mandatory_dev_tbl[j].crate, user_conf_mandatory_dev_tbl[j].slot)))
                        flag = TRUE;

                    if( flag )
                        {
                        bd_ptr->data.pn_pfx = dev_tbl[i].pn_pfx;
                        bd_ptr->data.id = dev_tbl[i].pn_id;
                        bd_ptr->data.variation = dev_tbl[i].var;
                        bd_ptr->data.rev_level = dev_tbl[i].rev;
                        bd_ptr->data.snum = ( dev_tbl[i].snum == WILDCARD ) ? 0 : dev_tbl[i].snum;
                        }
                    else 
                        {
                        /* an entry doesn't exists, add a new one */
                        entry.slot          = user_conf_mandatory_dev_tbl[j].slot;
#if 0
                        entry.data          = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                        entry.data.pn_pfx        = dev_tbl[i].pn_pfx;
                        entry.data.id   = dev_tbl[i].pn_id;
                        entry.data.variation  = dev_tbl[i].var;
                        entry.data.rev_level  = dev_tbl[i].rev;
                        entry.data.snum = ( dev_tbl[i].snum == WILDCARD ) ? 0 : dev_tbl[i].snum;
                        entry.name_filter        = NULL;

                        set_board_pseudo_config(&entry);

                        add_slot(user_conf_mandatory_dev_tbl[j].crate, &entry);
                        }
                    break;
                    }
                }
            }

        }
    //it's very likely that the slots in the device crate are not ordered, so we need to order it
    sort_crate_slots(crate);
    
    return TRUE;
}

/*-h- static BOOL get_hss_crate ( COUNT crate )
 * crate        - crate number
 *
 * This routine performs pseudo inventory of the hss defined
 * in the user_config file.
 */
static BOOL get_hss_crate ( COUNT /*crate_num*/ )
    {
    //note that the HSS bus crate inventory is already done when powerup, so we
    //don't need to do anything here

#if NEVER
#if 0
    SLOT_DATA   entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    WORD n = 0;
    SLOT_DATA *board = NULL;
    CRATE_DATA *crate = NULL;
    
    /* loop through crate_data and add all boards with data */
    if ( (crate = get_crate(crate_num)) )
        {
        for ( n = crate->board_ct,
                  board = crate->board_data ; n ; n--, board++ )
            {
	    if ( (board->data) &&  board->extm_drv_name)
                {
                entry.slot          = board->slot;
#if 0
                entry.data          = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                /* Get the rest from the eeprom info */
                entry.data.pn_pfx        = board->data->pn_pfx;
                entry.data.id   = board->data->id;
                entry.data.variation  = (BYTE)board->data->variation;
                entry.data.rev_level  = board->data->rev_level;
                entry.data.snum = board->data->snum;
                entry.name_filter = NULL;
                if (board->config)
                    {
                    entry.config  = (SLOT_CONFIG *)calloc(1, sizeof(SLOT_CONFIG));
                    memcpy(entry.config, board->config, sizeof(SLOT_CONFIG));
                    }
                else
                    {
                    set_board_pseudo_config(&entry); //set pseudo config
                    }

                add_slot (crate_num, &entry);
                }
            }
        }
#endif

    return TRUE;
    }

/*-h- VOID check_for_mandatory_devices( VOID **err_queue )
 *
 * This function checks the mandatory devices to make sure they are presented
 */
VOID check_for_mandatory_devices( VOID **err_queue )
    {
    SLOT_DATA *board = NULL;
    USER_CONF_DEV       *dev_tbl  = user_conf_dev_tbl.tbl;
    int                 i = 0,j = 0;

    for ( i=0; i < user_conf_dev_tbl.cnt; i++ )
        {
        if( dev_tbl[i].flags & DEV_FLAG_MANDATORY )
            {
            /* check whether it's got an entry in the mandatory devices table */
            for( j=0; j<user_conf_mandatory_dev_tbl_sz; j++)
                {
                if( user_conf_mandatory_dev_tbl[j].tag != dev_tbl[i].tag )
                    {
                    continue;
                    }
                else
                    {
                    /* success - now we can use crate and slot information to fetch the board
                       info from inventory BD DB */
                    board = find_slot( user_conf_mandatory_dev_tbl[j].crate, user_conf_mandatory_dev_tbl[j].slot );
                    if( !board || !board->data.pn_pfx)
                        {
                        pr_queue_add( err_queue, P_BTUP, "Device: %s has not been found (see DEVICES section in %s)\n", 
                                      user_conf_mandatory_dev_tbl[j].tag_name,pwrup_config_file() );
                        break;
                        }

                    /* compare the entry with the information from DEVICES section */
                    if( ( dev_tbl[i].pn_pfx != board->data.pn_pfx ) ||
                        ( dev_tbl[i].pn_id  != board->data.id )  ||
                        ( dev_tbl[i].var    != board->data.variation ) ||
                        ( dev_tbl[i].rev    != board->data.rev_level ) )
                        {
                        pr_queue_add( err_queue, P_BTUP, 
                                      "Device: %s different than specified in DEVICES section of user_config "
                                      "( pn_pfx: %d, id: %d, var: %d, rev: 0x%x)\n",
                                      user_conf_mandatory_dev_tbl[j].tag_name,
                                      board->data.pn_pfx,
                                      board->data.id,
                                      board->data.variation,
                                      board->data.rev_level);
                        break;
                        }
                    }
                }
            }
        }
    }

/*-h- static VOID add_digital_crates_pseudo_backplane( )
 *
 * This routine adds a pseudo backplane board to all digital crates, all digital
 * crates do not have backplane, but it's required by the inventory rule to have
 * one, so here we make a pseudo one
 */
static VOID add_digital_crates_pseudo_backplane( )
    {
    //digital crates already have backplane inited (although not configured)
    SLOT_DATA *entry = NULL;
    CRATE_DATA *crate = NULL;
    for (WORD cr = FIRST_DIG_CRATE; cr <= LAST_DIG_CRATE; cr++)
        {
        if ((crate = get_crate(cr)))
            {
			entry = bp_brd_slot(crate); //get backplane data

            if (entry)
                {
                //set id, var, rev, pn_pfx and snum
                set_board_hw_data(entry, TYPE_DIGITAL_CRATE, PSEUDO_VAR_DIG_CRATE0 + ( cr - FIRST_DIG_CRATE ),
                                  REV_A, 865, 0);
                set_board_pseudo_config(entry); //set pseudo config so it is installed
                }
            }
        }
    }

//
// Local Variables:
// c-file-style: "envision"
// End:
//

