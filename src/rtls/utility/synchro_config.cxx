/* *****************************************************************************
    Copyright (C) LTX 1998.  All rights reserved.      

    File: synchro_config.cxx

    Created:  Jeff Danda,

    Purpose: Add the Synchro configuration database to the enVision configuration

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    05-11-98  jmd  Created.
    07-28-98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
    12-08-98  vas  Added get_socket_adapter() (SPR LTXun00294)
    04-30-99  vas  Added initialization of synchro board var field (SPR LTXun04172)
    11-18-99  ll   Added get_eeprom_by_crate_slot() (SPR LTXun07824)
    12-15-99  jhj  LTXun07690: Added checks for existence of EvExecTc
                   connection.
    01-12-00  vas  Update for hardware licensing (SPR LTXun08265)
    03-22-00  aday Added CTMUX
    07-05-00  eyy  Update for ABDB board (SPR LTXun11993)
    01-19-01  vas  Added VX4 boards to inventory (SPR LTXun15891)	
    03-05-01  vas  VX4 software integration (SPR LTXun15824)
    04-05-01  din  Update DPS,CPS and PPS routines(SPR15931)
    02-25-02  jvf  SPR LTXun19945 - Added "dighr"
    03-01-02  jvf  SPR LTXun19945 - Added "awghr"
    09-26-02  bkd  added "dpro"
    05-23-03  vas  VX5 configuration software update (SPR 74258)
    08-11-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)
    03-15-05  mrl  Added "hcovi"
    03-15-05  mrl  Added "dighsb"
    02-01-06  krg  Added "fx_tmu"
    02-14-06  cheil Added "qtmu"
    09-11-07  krg Added "qtmp"       
	 ***************************************************************************** */
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <user_config.h>

#include <synchro_config.h>
#include <string.h>
#include <unistd.h>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>
//#include <include/tcif_cmds.h>
#include <include/inv_bif_funct.h>

// extern  void InitializeUTLDrivers( void );

extern boolean tpa_read_digital_bds;

struct IU_name_board_type {
   char *name;
   char *filter;
   evC_board_types_t type;
   evC_board_id_struct_t *bdid; 
};

/////////////////////////  global definitions  /////////////////////////////

//evC_delta_config_data      evC_global::deltaExportData;
evC_synchro_IU_data_array  evC_global::synchro_IU_Array;
evC_synchro_IU_data_array  evC_global::IU_Controller_Array;

//evC_synchro_board_data_array  evC_global::synchroBoardDataArray;

evC_syn_IU_import_query_data  evC_global::kIUControllersToImport[] = {
   {"dps", "control"},  // need "control" to get all SDPS controller boards
   {"cps", "control"},
   {"pps", "control"},
   {"ovi", "control"},
   {"vi16", "control"},
   {"vi16b", "control"},
   {"hcovi","control"},
   {"ctmux", "control"},
   {"ap", "control"}
};

/* ** Important that The IU name here must match the IU name from extm_configurator_rules
 * If a resource name needs to be diff than the IU name, then modify it in  ResNums[]  table 
 * in /vobs/src/4gl/object_load/EVResource.cxx
*/
evC_syn_IU_import_query_data  evC_global::kSynchroIUsToImport[] = {
   {"cps", "pin"},
   {"pps", "pin"},
   {"ecps", "pin"},

   {"sms", "source"},
   {"ap", "source"},
   {"pvi", "source"},     //
   {"vms8", "source"},
   {"vms20", "source"},
   {"aws", "source"},
   {"ms", "source"},
   {"rfp", "pin"},
   {"rfmp", "pin"},
   {"rf01", "source"},
   {"rf02", "source"},
   {"ctmu", "gpib"},
   {"ctmu_2", "gpib"},
   {"tmu", "source"},
   {"tmu_plus", "source"}, //
   {"wbs", "source"},
   {"cpmu", "source"},    //
   {"vref", "source"},    //
   {"servo", "source"},   //
   {"sampvm", "source"},  //
   {"qdcl", "source"},    //
   {"hsdvr", "source"},   //
   {"dfilter", "source"}, //
   {"dcload", "source"},  //
   {"ag", "source"},      //
   {"vmsmux", "source"},  //

   {"dps", "source"},     // need "source" to get all SDPS driver boards
   {"pts310", "pts"},
   {"pts1000", "pts"},
   {"th_hf", "backplane"},

   {"mclk_distrib", "pts"},

   {"vx4_pecvx", "digital_pin"},
   {"th_vxbuf", "digital_bif"},
   {"vx4_facb", "digital"},
   {"vx6_faxb", "digital"},
   //{"fx1_faxb", "digital"},
   {"vx4_tmbd", "digital"},
   {"vx6_tmxb", "digital"},
   {"fx1_tmbd", "digital"},
   {"fx1_cbit", "digital"},
   {"vme_tlbd3", "digital_bif"},
   {"th_ftbp", "backplane"},
   {"vx_gto", "pin"},
   {"extm_op1", "pin"},
   {"dighr", "pin"},
   {"awghr", "pin"}, 
   {"ctmu_3g", "gpib"},
   {"ctmu_3g_ms", "gpib"},
   //{"dpro4_chans", "pin"},
   {"sia", "gpib"},
   {"vx5_pecvx", "digital_pin"},
   {"vx6_cpec", "digital_pin"},
   {"fx1", "digital_pin"},
   {"fx2", "digital_pin"},
   {"fxhs", "digital_pin"},
   {"fxhv", "digital_pin"},
   {"gto_m", "pin"},
   {"vx4_gto_ml_pecvx", "digital_pin"},
   {"vx5_gto_ml_jpec", "digital_pin"},
   {"gpcb", "digital_pin"},
   {"ovi", "analog"},
   {"hcovi", "analog"},
   {"dig", "pin"},
   {"awg", "pin"},
   {"ddp", "pin"},
   {"rf16", "pin"},
   {"ppvi", "pin"},
   {"vi16", "analog"},
   {"vi16b", "analog"},
   {"dighs", "pin"},
   {"dighsb", "pin"},
   {"awghs", "pin"},
   {"awghsb", "pin"},
   {"swghsb", "pin"},
   {"hvvi", "pin"},
   {"hvdp", "pin"},
   {"vx5_epc", "digital_pin"},
   {"th_vxbuf_epc", "digital_bif"},
   {"vx5_facb_epc", "digital"},
   {"vx5_tmbd_epc", "digital"}, 
   {"vx5_ftbp", "backplane"},
   {"ex_hf_adapter","bus_if"},
   {"fcs", "pin"},
   {"fx1_tmu", "digital"},
   {"fx1_tmp", "analog"},
   {"qtmu","analog"},
   {"qtmp","analog"},   
   {"qfvi", "pin"},
   {"dctm", "analog"},
   {"dvm_chcd", "analog"},
   {"vs1k", "analog"},
   {"hsio", "pin"} 
};

 unsigned32 evC_global::kNumberOfIUsToImport = sizeof( evC_global::kSynchroIUsToImport ) /
sizeof( evC_syn_IU_import_query_data );

 unsigned32 evC_global::kNumberOfIUControllersToImport = sizeof( evC_global::kIUControllersToImport ) /
sizeof( evC_syn_IU_import_query_data );

void put_digital_boards_in_config(system_config_struct *cf);
void put_synchro_Dps_boards_in_config(system_config_struct *cf);

///////////////////////  Synchro Import Functions  /////////////////////////


//
// Import the Synchro configuration from the TCIF server.  The Synchro
// configuration data is stored in the following:
//
//  IU data       -> evC_synchro_IU_array
//
void
import_config_from_Synchro()
{
    TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Entering import_config_from_Synchro()");

    int        test_head = EV_CURTP->GetHead() + 1;
    STS        sts;
    int32     iuCount = 0;
    BOOL      ret_val;
    BOOL      non_empty = FALSE;

    if (1) //direct call in the new process model
    {
	// Using the IU query data in kSynchroIUsToImport array, import
	// the IU data from the Synchro inventory configuration.
	evC_global::synchro_IU_Array.numberOfIUs = 0;  // reset
	evC_global::IU_Controller_Array.numberOfIUs = 0;  // reset

    for( iuCount = 0; iuCount < evC_global::kNumberOfIUsToImport; iuCount++ )
	{
           non_empty = FALSE;

           if( TR_DEBUG (SYSTEM_CONFIG, BIT_1, FALSE ) ) {
              fprintf( stdout, "\n   importing IU name   - %s\n", evC_global::kSynchroIUsToImport[iuCount].name);
              fprintf( stdout, "   importing IU filter - %s\n", evC_global::kSynchroIUsToImport[iuCount].filter);
           }
           TR_DEBUG1 (SYSTEM_CONFIG, BIT_1, FALSE, "   importing IU - %s", evC_global::kSynchroIUsToImport[iuCount].name);
            ret_val = inv_get_iu_board_data(evC_global::synchro_IU_Array.IU_data[evC_global::synchro_IU_Array.numberOfIUs],
                               evC_global::kSynchroIUsToImport[iuCount].name,
                               evC_global::kSynchroIUsToImport[iuCount].filter );
            if (!ret_val)
			{
                fprintf(stderr, "Error get synchro IU data: name: %s, filter: %s\n",
                        evC_global::kSynchroIUsToImport[iuCount].name,
                        evC_global::kSynchroIUsToImport[iuCount].filter);
                continue;
			}
			else
            {
				if( evC_global::synchro_IU_Array.IU_data[evC_global::synchro_IU_Array.numberOfIUs].get_head_entry() != NULL )
                {
					non_empty = TRUE;
                }
				if( non_empty )
                {
					evC_global::synchro_IU_Array.numberOfIUs++;
                }
            }

	}  // while( )

    for( iuCount = 0; iuCount < evC_global::kNumberOfIUControllersToImport; iuCount++ )
	{
           non_empty = FALSE;
           if( TR_DEBUG (SYSTEM_CONFIG, BIT_1, FALSE ) ) {
              fprintf( stdout, "\n   importing IU Controller name   - %s\n", evC_global::kIUControllersToImport[iuCount].name);
              fprintf( stdout, "   importing IU Controller filter - %s\n", evC_global::kIUControllersToImport[iuCount].filter);
           }
	    TR_DEBUG1 (SYSTEM_CONFIG, BIT_1, FALSE, "   importing IU - %s", evC_global::kIUControllersToImport[iuCount].name);
	    ret_val = inv_get_iu_board_data(evC_global::IU_Controller_Array.IU_data[evC_global::IU_Controller_Array.numberOfIUs],
                                      evC_global::kIUControllersToImport[iuCount].name,
                                      evC_global::kIUControllersToImport[iuCount].filter );
	    if (!ret_val)
	    {
                fprintf(stderr, "Error get synchro IU controller: name: %s, filter: %s\n",
                        evC_global::kIUControllersToImport[iuCount].name,
                        evC_global::kIUControllersToImport[iuCount].filter);
                continue;
	    }
            else
            {
            if( evC_global::IU_Controller_Array.IU_data[evC_global::IU_Controller_Array.numberOfIUs].get_head_entry() != NULL )
                {
                non_empty = TRUE;
                }
            if( non_empty )
                {
                evC_global::IU_Controller_Array.numberOfIUs++;
                }
            }

	}
    }        

// 	if ( MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE )
// 	{
// 		InitializeUTLDrivers();
// 	}

   TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Exiting import_config_from_Synchro()");
}


//
// Finds the occurance of the IU in the synchro_IU_Array.
// The startPosition value will determine where in the array
// to begin the search from. A match of both the IU name and
// filter is necessary for a match.
//
int
find_IU_in_synchro_IU_Array( const char *IU_Name, const char *Filter, const int startPosition )
{
   if ( TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0)) fprintf( stdout, "\nlooking for %s board...\n", IU_Name );

    //  search the IU data for the target IU_name
    for (int iuIdx = startPosition; iuIdx < evC_global::synchro_IU_Array.numberOfIUs; iuIdx++)
    {
       if ( TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0)) 
	   {
		   fprintf( stdout, "bd name.%d = %s\n", iuIdx, 
				evC_global::synchro_IU_Array.IU_data[iuIdx].get_iu_name() );  //xx
	   }
       
       // look for the IU name and filter
       if( (!strcmp(evC_global::synchro_IU_Array.IU_data[iuIdx].get_iu_name(), IU_Name )) &&
	   (!strcmp(evC_global::synchro_IU_Array.IU_data[iuIdx].get_filter(), Filter )) ) 
	   {
		   return iuIdx;
	   }
    }
    return( -1 );  // IU not found
}


const boolean
StrCmp( const char *first, const char* second )
{
   if( first == NULL ) return FALSE;
   if( second == NULL ) return FALSE;
   if( strlen( first ) != strlen( second ) ) return FALSE;

   for( int bit = 0; bit < strlen( first ); bit++ )
   {
      if( toupper( first[bit] ) != toupper( second[bit] ) ) return FALSE;
   }
   return TRUE;
}

const IUBdInfoHeadEntry *
get_IU_head_entry( const char *iuName, const int headNumber )
{
   if ( TR_DEBUG (SYSTEM_CONFIG, BIT_30, 0)) {
      fprintf( stdout, "-- get_IU_head_entry( )...\n" );
      fprintf( stdout, "   iuName     = %s\n", EV_NS( iuName ) );
      fprintf( stdout, "   headNumber = %d\n", headNumber );
   }

   if( iuName == NULL ) return NULL;
   if( ( headNumber < 0 ) || ( headNumber >= MAX_HEAD_NUM ) ) return NULL;
   
   for (int iuIdx = 0; iuIdx < evC_global::synchro_IU_Array.numberOfIUs; iuIdx++)
   {
      if( StrCmp( iuName,
                  evC_global::synchro_IU_Array.IU_data[iuIdx].get_iu_name( ) ) )
      {
          if ( TR_DEBUG (SYSTEM_CONFIG, BIT_30, 0)) 
		  {
			  fprintf( stdout, "   headNumber = %d\n", headNumber );
			  fprintf( stdout, "    IU found = %s\n", EV_NS( evC_global::synchro_IU_Array.IU_data[iuIdx].get_iu_name( ) ) );
		  }
         return evC_global::synchro_IU_Array.IU_data[iuIdx].get_head_entry();
      }
   }
   if ( TR_DEBUG (SYSTEM_CONFIG, BIT_30, 0)) fprintf( stdout, "    IU NOT Found!\n" );
   return NULL;  // IU not found
}

/*************************************************************/
CHAN_SET* get_IU_chan_set (const char *iu_name)
{
   CHAN_SET* chan_set;

   EV_RefString myIuName = iu_name;
   myIuName.toLower();  //	want to compare lower case only

   const char *localIuName = myIuName.getSafeString();

   //
   //	Check Envision to see if it knows the channel set (must have been imported in synchro_config
   //
   IUBdInfoHeadEntry* Iu;
   Iu = (IUBdInfoHeadEntry*) get_IU_head_entry ( localIuName, 1);
   if (Iu)
   {
      chan_set = tc_stack_set_to_chan_set (Iu->get_set());
   }
   else
   {
	   //
	   //	Check Cadence if Envision failed to provide channel set information
	   //
	   LWORD status = STS_OK;
	   TC_STACK_SET stack_set = { 0, NULL };
	   inv_all_chans( (char *)localIuName, &stack_set, &status );
	   if (status == STS_OK)
	   {
		  chan_set = tc_stack_set_to_chan_set (&stack_set);
		  if ( stack_set.set_data != NULL )
		  {
			  free (stack_set.set_data);
			  stack_set.set_data = NULL;
		  }
	   }
   }

   return chan_set;
}

/*************************************************************/
void
get_HFi_Adapter_information(struct system_config_struct * cf ,const char *iuName, const char *filter)
{
  const int startPosition = 0;
  int inv_position = find_IU_in_synchro_IU_Array(iuName,filter,startPosition);
  if(inv_position != -1){
    // IU found
          TR_DEBUG1(SYSTEM_CONFIG, BIT_31, FALSE, "%s, IU found\n", iuName);
          IUBdInfoHeadEntry *IU_head = evC_global::synchro_IU_Array.IU_data[inv_position].get_head_entry();
	  if (IU_head != NULL){
	     //IU Head Record found
             IUBdInfoBoardEntry *IU_bd = IU_head->get_bds();     // get the first board in the IU
             if (IU_bd != NULL) {
	       strcpy(cf->tester_config.EX2HFi_adapter_name,IU_bd->get_name());
	       cf->tester_config.EX2HFi_adapter_rev  = IU_bd->get_eeprom_rev();
	     }
	  }
  }
  else
  {
    cf->tester_config.EX2HFi_adapter_name[0] = '\0';
    cf->tester_config.EX2HFi_adapter_rev = 0;
    if (!(tr_sp->hwp_to_hw) && (getenv("MSRF_EX2HFi") != NULL)) {
       strcpy(cf->tester_config.EX2HFi_adapter_name, "MSRF_EX_HF_ADAPTER");
       cf->tester_config.EX2HFi_adapter_rev = 1;
    }
  }
}

//
//  get_syncho_board_instance( )
//
//  Send this function the TC_STACK_SET from IUBdInfoBoardEntry::get_set()
//  and the channels per board for the IU you are looking up.  It will
//  return the instance number needed by enVision config.


int
get_syncho_board_instance(TC_STACK_SET *stack_set, int channels_per_board, int max_boards,const char *bd_name = "NOT_DEFINED")
{

    int instance = 0;
    int aa = 0;
    for (int ii = 0; ii < max_boards; ii++) {
	if((bd_name) && (strcmp(bd_name,"TH_VXBUF")== 0))
	{
          int channel = (ii * 64) + 1;
          if (ltx_isset_element (stack_set, channel))
	      return instance;

	}
	else if((bd_name) && (strcmp(bd_name,"SECPS")== 0))
	{
          int channel = (ii + 12) + 1;
          if (ltx_isset_element (stack_set, channel))
	      return instance;

	}
	else if((bd_name) && (strcmp(bd_name,"TH_PECFX2") == 0))
	{
	    int channel = (ii * channels_per_board)/2 + 1;
	    if (ltx_isset_element (stack_set, channel))
		return instance;
	}
	else
	{
	    int channel = (ii * channels_per_board) + 1;
	    
	    if (ltx_isset_element (stack_set, channel)) {
		for (aa = 1; aa < channels_per_board; aa++) {
		    if (!(ltx_isset_element (stack_set, channel + aa)))
			break;
		} 
		if (aa == channels_per_board)
		    if(((bd_name) && (strcmp(bd_name,"TH_GTO_ML_PECVX") == 0)) || ((bd_name) && (strcmp(bd_name,"TH_GTO_ML_JPEC") == 0)))
			return (instance-channels_per_board);
		    else
			return instance;
	    }
	
	}instance++;
    }
    return 0; // this is a bad default value, but it SHOULD never be returned
}

//
//  put_synchro_Dps_boards_in_config( )
//
//
//  Take the imported Synchro DPS config data and transfer it into the
//  end of the enVision system_config_struct's bd_array
//
//  When we import the DPS's from the synchro tester we will only be getting
//  IU's that are considered INSTALLED.  These IU's are then added to the end
//  of the system config structure board array.  When the DPS's are processed
//  into pin resource objects ( sys_config_util.cxx::evC_process_pins( ) ) the
//  system config board array is assumed to contain board info on all possible
//  DPS boards, whether they are installed or not.  Therefore, in this function
//  we need to add to the system config board array the DPS board info on boards
//  that were not inmported from synchro.  These boards, from enVision's perspective,
//  exist but are considered NOT_IN_CONFIG.
//
#ifdef CTMUX_UNCANCELLED
//
//  put_synchro_Ctmux_board_in_config( )
//
//
//  Take the imported Synchro ctmux config data and transfer it into the
//  end of the enVision system_config_struct's bd_array
//
//  When we import the CTMUX from the synchro tester we will only be getting
//  IU's that are considered INSTALLED.  These IU's are then added to the end
//  of the system config structure board array.  When the CTMUX are processed
//  into pin resource objects ( sys_config_util.cxx::evC_process_pins( ) ) the
//  system config board array is assumed to contain board info on all possible
//  CTMUX boards, whether they are installed or not.  Therefore, in this function
//  we need to add to the system config board array the CTMUX board info on boards
//  that were not inmported from synchro.  These boards, from enVision's perspective,
//  exist but are considered NOT_IN_CONFIG.
//
void
put_synchro_Ctmux_board_in_config(system_config_struct *cf)
{
    TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Entering put_synchro_Ctmux_board_in_config()");

    int32   bdIdx = 0;     // index into the IU boards array
    int     bd_cnt = 0;
    int     test_head = EV_CURTP->GetHead();
    int     syn_test_head = test_head + 1;

    int  instance_position = 0;  // index in synchro_IU_Array where CTMUX is located
    int  installed_counter = 0;
    int  search_position   = 0;  // index to start search of CTMUX
    int  index             = 0;
    
    evC_board_id_struct_t  ctmuxBoard;

    ctmuxBoard.reg          = STMUID;
    ctmuxBoard.head         = test_head;
    ctmuxBoard.bd_type      = EVb_TMUPLUS;
    ctmuxBoard.instance     = index;
    ctmuxBoard.chnls_per_bd = 1;  			// 2 channels per TMU PLUS board
    ctmuxBoard.var          = 0;
    ctmuxBoard.rev          = 0;
    ctmuxBoard.serial_num   = 0;
    ctmuxBoard.prefix       = 0;
    ctmuxBoard.base         = 0;
    ctmuxBoard.status       = NOT_IN_CONFIG;
    ctmuxBoard.category     = EVc_SYNCHRO_BD;
    ctmuxBoard.tpa          = 0;
    ctmuxBoard.crate_type   = SYNCHRO;

    // starting from the first position looked at find a TMU PLUS IU
    instance_position = find_IU_in_IUController_Array( "ctmux", search_position );
    if( instance_position != -1 )  // board found
	{
        if (TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0)) fprintf( stdout, "tmu plus board found\n" );
        IUBdInfoHeadEntry *IU_head = evC_global::IU_Controller_Array.IU_data[instance_position].get_head_entry();
		if ( IU_head != NULL )
		{
			bd_cnt                    = IU_head->get_bd_cnt();  // number of TMU boards
			IUBdInfoBoardEntry *IU_bd = IU_head->get_bds();
			if ( IU_bd != NULL )
			{
				int bd_instance = get_syncho_board_instance(IU_bd->get_set(), MAX_CTMUX, MAX_CTMUX );
				ctmuxBoard.status     = INSTALLED;
				ctmuxBoard.instance   = bd_instance;
				//ctmuxBoard.crate_type = IU_bd->get_crate( );
			}
		}
    }  // if( instance_position )
    else 
	{
       if (TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0))fprintf( stdout, "ctmux board NOT found\n" );
    }

    // Here we will only add the tmu plus controller board to the board array.
    // get the specific board data and add to system hardware config board data array
    if ( TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0)) 
	{
        fprintf( stdout, "category          = %d\n", ctmuxBoard.category );
        fprintf( stdout, "instance          = %d\n", ctmuxBoard.instance );
        fprintf( stdout, "head              = %d\n", ctmuxBoard.head );
        fprintf( stdout, "tpa               = %d\n", ctmuxBoard.tpa );
        fprintf( stdout, "reg               = %d\n", ctmuxBoard.reg );
        fprintf( stdout, "serial_num        = %d\n", ctmuxBoard.serial_num );
        fprintf( stdout, "rev               = %d\n", ctmuxBoard.rev );
        fprintf( stdout, "var               = %d\n", ctmuxBoard.var );
        fprintf( stdout, "prefix            = %d\n", ctmuxBoard.prefix );
        fprintf( stdout, "base              = %d\n", ctmuxBoard.base );
        fprintf( stdout, "chnls_per_bd      = %d\n", ctmuxBoard.chnls_per_bd );
        fprintf( stdout, "status            = %s\n\n", 
					( ctmuxBoard.status == INSTALLED ) ? "INSTALLED" : "NOT_IN_CONFIG" );
    }

    cf->AddBoardToArray ( &ctmuxBoard );

    TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Exiting put_synchro_Ctmux_board_in_config()");
}
#endif


//
//  Take the imported Synchro config data and transfer it into the
//  end of the enVision system_config_struct's bd_array
//
void
put_synchro_boards_in_config(system_config_struct *cf)
{
   TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Entering put_synchro_boards_in_config()");


if(!tpa_read_digital_bds)
  
   put_digital_boards_in_config(cf);


   put_synchro_Dps_boards_in_config(cf);

#ifdef CTMUX_UNCANCELLED
   put_synchro_Ctmux_board_in_config(cf);
#endif



   TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Exiting put_synchro_boards_in_config()");
}

/* ***************************************************************************** */
