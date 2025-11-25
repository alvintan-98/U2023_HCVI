/* *****************************************************************************

    File:      VX6_synchro_config.cxx

    Created:   Rajshri Kumar

    Purpose: Add the Synchro configuration database to the enVision configuration

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

************************************************************************************/
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <user_config.h>

#include <synchro_config.h>
#include <string.h>
#include <unistd.h>
#include <tester_struct.h>
#include <VX6_reg_diagnostic.h>
#include <rtus_stubs.h>
#include <TestProg.hxx>
#include <shmem_struct.h>
#include <include/ltx_std.h>
#include <mtplib/mtp_client.hxx>
#include <include/sock_ipc.hxx>
//#include <include/tcif_cmds.h>
#include <include/tc_cmds.h>
#include <include/inventory_sts.h>
#include <rtts_stubs.h>
#include <include/intp.h>
#include <include/invfct.h>
#include <include/inv_bif_funct.h>
#include <synchro_utils.hxx>
#include <include/id_eeproms.h>
#include <mtplib/evx_utils.hxx>
#include <mtplib/evx_msg.hxx>

//
//  Take the imported VX4 digital config data and build the
//  enVision system_config_struct's bd_array
//
//  When we import the VX4 digital from the Cadence we will only be getting
//  IU's that are considered INSTALLED.  These IU's are then used to build
//  the system config structure board array.  When the boards are processed
//  into pin resource objects ( sys_config_util.cxx::evC_process_pins( ) ) the
//  system config board array is assumed to contain board info on all boards 
//  that are installed.
//


struct vx4_board_data {
    reg_names reg;
    evC_board_types_t bd_type;
    int32 max_num_bds;
    int32 chnls_per_bd;
    evC_board_cat_t category;
    int32 crate_type;
    const char* iu_name;
    const char* iu_filter;
    const char* board_name;
};
int
get_syncho_board_instance(TC_STACK_SET *stack_set, int channels_per_board, int max_boards,const char *bd_name = "NOT_DEFINED");

/////////////////////  local support functions  /////////////////////////////
//  Searches for the given register in the reg_info array and returns
//  its base address value.  Only the registers defined in the RDBU
//  database are searched.  The param check registers are not searched.
//static const unsigned32

static const unsigned32
FindRegisterBaseAddress( const reg_names registerIn )
{
   int32  kMaxRegisters = ( sizeof( DiagInfo ) ) / ( sizeof( DiagInfo[ 0 ] ) );
   int32  index = 0;
   const char  *kRegName = ev_reg_name_to_name( registerIn );
   for( index = 0; index < kMaxRegisters; index++ )
   {
      if( !strcmp( kRegName, DiagInfo[ index ].symbol ) ) {
         return( DiagInfo[ index ].base );
      }
   }
   return 0;
}


static const int NUM_VX4_BD_TYPES = 5;

static vx4_board_data vx6_boards[NUM_VX4_BD_TYPES] = {

{ PEXBID,  EVb_CPEC,   64,    16, EVc_PIN_ELRF,    HEAD_1,  "vx6_cpec",   "digital_pin",  "TH_CPEC" },
{ VXBDID,  EVb_VXBUF,   4,   256, EVc_TH_BIF,      HEAD_1,  "th_vxbuf",  "digital_bif",  "TH_VXBUF" },
{ FACBID,  EVb_FAXB,    1,  1024, EVc_DIGITAL_BD,  HEAD_1,  "vx6_faxb",   "digital",      "TH_FAXB"  },
{ TMBBID,  EVb_TMXB,    1,  1024, EVc_DIGITAL_BD,  HEAD_1,  "vx6_tmxb",   "digital",      "TH_TMXB"  },
{ TLBBID,  EVb_TLBD3,   1,  1024, EVc_TH_BIF  ,    HEAD_1,  "vme_tlbd3",  "digital_bif",  "VX4_TLBD3" }

};


// After the actual board part number is obtained, update the board type entry in the board config structure.
// A default board type is initialized from the board ID data arrays above.
void update_board_type(evC_board_id_struct_t* vx4_digital_bd)
{
    for (int ii = 0; ii < evC_PartNumbersInfoSize; ii++)
    {
        if (vx4_digital_bd->base == evC_PartNumbersInfo[ii].number.baseNumber)
	{
	    vx4_digital_bd->bd_type = evC_PartNumbersInfo[ii].board_type;
	    break;
	}
    }
}

void
put_digital_boards_in_config(system_config_struct *cf){

    TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Entering put_digital_boards_in_config()");

    
    int test_head = EV_CURTP->GetHead();

    int instance_position = 0;  // index in synchro_IU_Array where selected VX4 board is located
    int search_position   = 0;  // index to start search of selected VX4 board
    int bd_index          = 0;
    int index		  = 0;
    evC_board_id_struct_t   vx4_digital_bd; 

    reg_names reg = FIRST_REG;
    evC_board_types_t bd_type = EVb_BD_NOT_INSTALLED;
    int32 max_num_bds = 0;
    int32 chnls_per_bd = 0;
    evC_board_cat_t category = EVc_NO_BD_TYPE;
    int32 crate_type = 0;
    const char* iu_name = "";
    const char* iu_filter = "";
    const char* board_name = "";

	int num_bd_types = NUM_VX4_BD_TYPES;

    
    for ( bd_index = 0; bd_index < num_bd_types; bd_index++)
    {
	boolean No_IU_bds     	    = FALSE;  // Shows that   no boards of the specific type were found in the IU data

	// get the digital board specific data from array
	    reg =          vx6_boards[bd_index].reg;
	    bd_type =      vx6_boards[bd_index].bd_type;
	    max_num_bds =  vx6_boards[bd_index].max_num_bds;
	    chnls_per_bd = vx6_boards[bd_index].chnls_per_bd;
	    category =     vx6_boards[bd_index].category;
	    crate_type =   vx6_boards[bd_index].crate_type;
	    iu_name =      vx6_boards[bd_index].iu_name;
	    iu_filter =    vx6_boards[bd_index].iu_filter;
	    board_name =   vx6_boards[bd_index].board_name;
	

	// initialize the board entry data
	vx4_digital_bd.reg          = reg;
	vx4_digital_bd.head         = test_head;
	vx4_digital_bd.bd_type      = bd_type;
	vx4_digital_bd.instance     = index;
	vx4_digital_bd.chnls_per_bd = chnls_per_bd;
	vx4_digital_bd.var          = 0;
	vx4_digital_bd.rev          = 0;
	vx4_digital_bd.serial_num   = 0;
	if (ev_ts->TesterHWConfig.tester_config.tester_type == EVX_FX1)
	  vx4_digital_bd.prefix       = 974;
	else
	  vx4_digital_bd.prefix       = 865;
	vx4_digital_bd.base         = 0;
	vx4_digital_bd.status       = NOT_INSTALLED;
	vx4_digital_bd.category     = category;
	vx4_digital_bd.tpa          = 0;
	vx4_digital_bd.crate_type   = crate_type;

        // start looking for the IU
        // starting from the last position looked at find a ??? IU

         instance_position = find_IU_in_synchro_IU_Array(iu_name, iu_filter, search_position);
         if (instance_position != -1){
	   // IU found

            TR_DEBUG1(SYSTEM_CONFIG, BIT_31, FALSE, "%s, IU found\n", iu_name);
            IUBdInfoHeadEntry *IU_head = evC_global::synchro_IU_Array.IU_data[instance_position].get_head_entry();
	      if (IU_head != NULL){
		  //IU Head Record found
	           int bd_cnt = IU_head->get_bd_cnt();  // number of boards
                   IUBdInfoBoardEntry *IU_bd = IU_head->get_bds();     // get the first board in the IU
		   int *bd_instance_array = new int[bd_cnt];
		   
                 if (IU_bd != NULL){
		     //First IU Board Entry found
		     for(int j=0;j<bd_cnt;j++)
		    {
		      int bd_instance = get_syncho_board_instance(IU_bd->get_set(), chnls_per_bd, max_num_bds,IU_bd->get_name());
		      bd_instance_array[j] = bd_instance;
		      IU_bd++;//FOr next board entry
		    }
		     
                    for(index = 0;index < max_num_bds; index++) 
		      {  // for every board found in the IU
			  int bd_found ;
			  for( bd_found = 0 ; bd_found < bd_cnt; bd_found++)
			         if( bd_instance_array[bd_found]==index )
				     break;
                          //the index check should go first otherwise it causes ABR error
			  if((bd_found<bd_cnt) && ( bd_instance_array[bd_found]==index ))
			  { 
			      IUBdInfoBoardEntry *IU_bd1 = IU_head->get_bds(); 
			      for(int k=0;k<bd_cnt;k++)
			      {
				  int bd_instance1 = get_syncho_board_instance(IU_bd1->get_set(), chnls_per_bd,
								   max_num_bds, IU_bd1->get_name());
				  if(bd_instance_array[bd_found] == bd_instance1)
				  {
				      vx4_digital_bd.status = INSTALLED;
				      vx4_digital_bd.instance = index;
				      vx4_digital_bd.base = IU_bd1->get_eeprom_id();
				      vx4_digital_bd.var = IU_bd1->get_eeprom_var();
				      vx4_digital_bd.rev = IU_bd1->get_eeprom_rev();
				      vx4_digital_bd.serial_num = IU_bd1->get_eeprom_snum();

				      update_board_type(&vx4_digital_bd);  // get the actual board type enum

				      break;
				  }
				  else
				      IU_bd1++;
			      }
				 
			  }
				
			  else {
			      vx4_digital_bd.status       = NOT_INSTALLED;
			      vx4_digital_bd.instance     = index;
			      vx4_digital_bd.base         = 0;
			      vx4_digital_bd.var          = 0;
			      vx4_digital_bd.rev          = 0;
			      vx4_digital_bd.serial_num   = 0;
			  }
                          if (TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0)) 
			  {
			      fprintf(stdout, "category     = %d\n", vx4_digital_bd.category);
			      fprintf(stdout, "instance     = %d\n", vx4_digital_bd.instance);
			      fprintf(stdout, "head         = %d\n", vx4_digital_bd.head);
			      fprintf(stdout, "tpa          = %d\n", vx4_digital_bd.tpa);
			      fprintf(stdout, "reg          = %d\n", vx4_digital_bd.reg);
			      fprintf(stdout, "serial_num   = %d\n", vx4_digital_bd.serial_num);
			      fprintf(stdout, "rev          = %d\n", vx4_digital_bd.rev);
			      fprintf(stdout, "var          = %d\n", vx4_digital_bd.var);
			      fprintf(stdout, "prefix       = %d\n", vx4_digital_bd.prefix);
			      fprintf(stdout, "base         = %d\n", vx4_digital_bd.base);
			      fprintf(stdout, "chnls_per_bd = %d\n", vx4_digital_bd.chnls_per_bd);
			      fprintf(stdout, "status       = %s\n\n", 
				      (vx4_digital_bd.status == INSTALLED) ? "INSTALLED" : "NOT_INSTALLED");
						  
			  }
			     
                          // Here we will only add the VX4 digital board to the board array.
                           cf->AddBoardToArray (&vx4_digital_bd);
		      }   
	     
		 } else
		   // First IU Board Entry not found (i.e. no boards at all installed)
		   No_IU_bds = TRUE;
		   delete [] bd_instance_array;
		   bd_instance_array = NULL;
	   } else
	       // IU Head Record not found, fill all possible boards of this type with null in array
	       No_IU_bds = TRUE;
       } else
	   // IU not found, fill all possible boards of this type with null in array
	   No_IU_bds = TRUE;

       if (No_IU_bds)  // no boards were found, enter NOT_INSTALLED for all expected boards of this type
	   for(index=0;index < max_num_bds;index++){
	     vx4_digital_bd.instance     = index;
	     cf->AddBoardToArray (&vx4_digital_bd);
	      }
       }
    TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Exiting put_digital_boards_in_config()");
}//end put_digital_boards_in_config


struct synchro_DPS_boards_data {
	  reg_names reg;
	  evC_board_types_t bd_type;
	  int32 max_num_bds;
	  int32 chnls_per_bd;
	  evC_board_cat_t category;
	  int32 crate_type;
	  const char* iu_name;
          const char* iu_filter;
	  const char* board_name;
};
static const int32 NUM_SYNCHRO_DPS_BD_TYPES =4;

// NOTE:  if you add a new board to this structure and "max_num_boards" is greater then 8,
// then you must also fix the define below.
#define MAX_DPS_BOARDS 8
static synchro_DPS_boards_data synchro_DPS_boards[NUM_SYNCHRO_DPS_BD_TYPES]= {
	{PSBID,		EVb_SDPS,	  6,	    2 ,	EVc_SYNCHRO_BD,		SYNCHRO,	"dps" ,	 "source",	 "SDPS"  },
	{PSBID,		EVb_SCPS,	  8,        4 ,	EVc_SYNCHRO_BD,		HEAD_1,		"cps" ,  "pin"   ,       "SCPS"  },
	{PSBID,		EVb_SECPS,	  4,        1 ,	EVc_SYNCHRO_BD,		HEAD_1,		"ecps",  "pin"   ,       "SECPS" },
	{PSBID,		EVb_SPPS,	  8,	    4 ,	EVc_SYNCHRO_BD, 	HEAD_1,		"pps" ,  "pin"   ,       "SPPS"  }
};
void
put_synchro_Dps_boards_in_config(system_config_struct *cf)
{
	TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE,"Entering put_synchro_Dps_boards_in_config()");
    
    int test_head = EV_CURTP->GetHead();

    int instance_position = 0;  // index in synchro_IU_Array where selected synchro_DPS board is located
    int search_position   = 0;  // index to start search of selected Synchro_DPS board
    int bd_index          = 0;
    int index		  = 0;
    int bd_instance       = -1;
    evC_board_id_struct_t   synchro_DPS_bd[MAX_DPS_BOARDS]; 


    for ( bd_index = 0; bd_index < NUM_SYNCHRO_DPS_BD_TYPES ; bd_index++) {
       boolean No_IU_bds    = FALSE;  // Shows that   no boards of the specific type were found in the IU data
       for(index=0;index < synchro_DPS_boards[bd_index].max_num_bds;index++) {  // for every board found in the IU
	  synchro_DPS_bd[index].reg          = synchro_DPS_boards[bd_index].reg;
	  synchro_DPS_bd[index].head         = test_head;
	  synchro_DPS_bd[index].bd_type      = synchro_DPS_boards[bd_index].bd_type;
	  synchro_DPS_bd[index].instance     = index;
	  synchro_DPS_bd[index].chnls_per_bd = synchro_DPS_boards[bd_index].chnls_per_bd;
	  synchro_DPS_bd[index].var          = 0;
	  synchro_DPS_bd[index].rev          = 0;
	  synchro_DPS_bd[index].serial_num   = 0;
	  synchro_DPS_bd[index].prefix       = 865;
	  synchro_DPS_bd[index].base         = 0;
	  synchro_DPS_bd[index].status       = NOT_INSTALLED;
	  synchro_DPS_bd[index].category     = synchro_DPS_boards[bd_index].category;
	  synchro_DPS_bd[index].tpa          = 0;
	  synchro_DPS_bd[index].crate_type   = synchro_DPS_boards [bd_index].crate_type;
       }
       // start looking for the IU
       // starting from the last position looked at find a ??? IU
       instance_position = find_IU_in_synchro_IU_Array(synchro_DPS_boards[bd_index].iu_name, synchro_DPS_boards[bd_index].iu_filter, search_position);
       if (instance_position != -1) {
          // IU found
          TR_DEBUG1(SYSTEM_CONFIG, BIT_31, FALSE, "%s, IU found\n", synchro_DPS_boards[bd_index].iu_name);
          IUBdInfoHeadEntry *IU_head = evC_global::synchro_IU_Array.IU_data[instance_position].get_head_entry();
	  if (IU_head != NULL){
	     //IU Head Record found
             int bd_cnt = IU_head->get_bd_cnt();  // number of boards
             IUBdInfoBoardEntry *IU_bd = IU_head->get_bds();     // get the first board in the IU
             if (IU_bd != NULL) {		    
                while(bd_cnt > 0) {  // for every board found in the IU
	           //  MAJOR KLUDGE HERE!!!!!!
	           //  inventory returns number of ECPS boards+1 because ECPS inventory includes the base CPS board.
	           //  we therefore will decrement the count by one to remove the CPS 
	           //  So, if we are looking for the SECPS boards and the board name != ECPS, then skip the board.
	           if (!strcmp(synchro_DPS_boards[bd_index].board_name, "SECPS")) {
	              if (!strstr(IU_bd->get_name(), "ECPS")) {
	                 bd_cnt--;
		         IU_bd++;//FOr next board entry
			 continue;
		      }
		   }
	           //First IU Board Entry found
		   bd_instance = get_syncho_board_instance(IU_bd->get_set(), synchro_DPS_boards[bd_index].chnls_per_bd,
			   	      			      synchro_DPS_boards[bd_index].max_num_bds, synchro_DPS_boards[bd_index].board_name);
	           if (bd_instance>=0) { 				 
	              synchro_DPS_bd[bd_instance].status = INSTALLED;
	              synchro_DPS_bd[bd_instance].instance = bd_instance;
	              synchro_DPS_bd[bd_instance].base = IU_bd->get_eeprom_id();
	              synchro_DPS_bd[bd_instance].var = IU_bd->get_eeprom_var();
	              synchro_DPS_bd[bd_instance].rev = IU_bd->get_eeprom_rev();
	              synchro_DPS_bd[bd_instance].serial_num = IU_bd->get_eeprom_snum();
		   }
		   bd_cnt--;
		   IU_bd++;//FOr next board entry
	        }  
	     } else {
		// First IU Board Entry not found (i.e. no boards at all installed)
	        No_IU_bds = TRUE;
	     }
	  } else {
	     // IU Head Record not found, fill all possible boards of this type with null in array
	     No_IU_bds = TRUE;
          }
       } else {
	  // IU not found, fill all possible boards of this type with null in array
	  No_IU_bds = TRUE;
       }
       for(index=0;index<synchro_DPS_boards[bd_index].max_num_bds;index++) {
	  cf->AddBoardToArray (&synchro_DPS_bd[index]);
	  if (TR_DEBUG (SYSTEM_CONFIG, BIT_31, 0)) {
	     fprintf(stdout, "category     = %d\n", synchro_DPS_bd[index].category);
	     fprintf(stdout, "instance     = %d\n", synchro_DPS_bd[index].instance);
             fprintf(stdout, "head         = %d\n", synchro_DPS_bd[index].head);
             fprintf(stdout, "tpa          = %d\n", synchro_DPS_bd[index].tpa);
             fprintf(stdout, "reg          = %d\n", synchro_DPS_bd[index].reg);
             fprintf(stdout, "serial_num   = %d\n", synchro_DPS_bd[index].serial_num);
             fprintf(stdout, "rev          = %d\n", synchro_DPS_bd[index].rev);
             fprintf(stdout, "var          = %d\n", synchro_DPS_bd[index].var);
             fprintf(stdout, "prefix       = %d\n", synchro_DPS_bd[index].prefix);
             fprintf(stdout, "base         = %d\n", synchro_DPS_bd[index].base);
     	     fprintf(stdout, "chnls_per_bd = %d\n", synchro_DPS_bd[index].chnls_per_bd);
	     fprintf(stdout, "status       = %s\n\n", 
	       					  (synchro_DPS_bd[index].status == INSTALLED) ? "INSTALLED" : "NOT_INSTALLED");
	  }
       }
    }
    TR_DEBUG0 (SYSTEM_CONFIG, BIT_0, FALSE, "Exiting put_synchro_Dps_boards_in_config()");
}

