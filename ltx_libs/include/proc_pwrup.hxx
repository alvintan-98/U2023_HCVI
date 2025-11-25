//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup.hxx  --  
//
// This is the header file for proc_pwrup.cxx, it has the prototypes
// for those functions that are used in power up process
//////////////////////////////////////////////////////////////////////
#ifndef PROC_PWRUP_HXX
#define PROC_PWRUP_HXX

#include "include/pwrup_types.h"             
#include "include/pwrup_structs.h"             
#include "evxa/EVX_Types.hxx"
#include <sys/types.h>
#include <stdlib.h>
#include "evxa/EVXA_Structs.hxx"
#include "include/tm_utils.hxx"
#include "include/start_tm_sim.h"


#define MTM_TBL_SIZE        ( MTM_CT )
//redefine TH_Ctab_Index so it's the same as the testhead crate num
#define TH_Ctab_Index        TH_CC_HEAD_1
//LAST_FUSION_CRATE is defined to be the largest crate defined, currently it is HSS_BUS_CRATE
#define CRATE_DATA_TBL_SIZE (LAST_FUSION_CRATE + 1) 

//max digital FARM channel
#define MAX_FARM_BD_CHAN         1023

/* vx4 jumper definitions */
#define TH_PWRINT_FAULT_OVERRIDE        0x00000200    // IGNORE_DIG_FAULTS Jumper
#define TH_COOLER_FAULT_OVERRIDE	0x00000400    // TH_COOLER_FAULT_OVERRIDE Jumper
#define TH_ANA_FAULT_OVERRIDE		0x00000800    // IGNORE_ANA_FAULTS Jumper
#define TH_SA_FAULT_OVERRIDE		0x00002000    // IGNORE_SA_FAULTS Jumper
#define TH_MF_PS_FAULT_OVERRIDE		0x00040000    // IGNORE_MF_PS_FAULTS Jumper  
#define TH_COOLER_PUMP_OFF              0x00008000    // System Integration Jumper


//partial powerup
#define  USER_CONFIG_FILE        "user_config"
#define  PPU_A_CRATE             (partial_powerup && (ppu_hdwr.type == POWER_HDWR_CRATE))
#define  PPU_TESTHEAD            (partial_powerup && (ppu_hdwr.type == POWER_HDWR_TH))
#define  PPU_AND_INV             (partial_powerup &&  ppu_hdwr.inv)

extern BOOL         ph_ok;
extern BOOL         powerup_ok;
extern BOOL         proc_pwr_cmd;
extern BOOL         tm_configured[TM_TABLE_SIZE];
extern MTM_CONFIG   mtm_table[MTM_TBL_SIZE] ;
//these two do not include dpro sims now
extern COUNT        tm_sims_started_count; //how many tm sims started
extern COUNT        tm_sims_connected_count; //how many tm sims connected
extern COUNT        ld_tm_count [ TM_LAST_INDEX ]; //this has dpro sims
extern SIM_EEPROM_DATA *sim_eeprom_data;
extern WORD             sim_eeprom_number_of_slots;
//note: global 'head_count' variable is defined in util/head_utils.c
//split_memory will not be used anymore - declared in tc_muxing.ph
//IMPORT (proc_pwrup) WORD          split_memory;
//#include "include/tc_muxing.ph"

extern LWORD         hvdp_farm; //first hvdp farm number
extern LWORD         vx_baseline; //vx baseline #
extern EVX_DIGITAL_CRATE_TYPE digitalCrateType; //digital type

extern BOOL          partial_powerup;  //tell if it's a partial power up request
extern POWER_HDWR    ppu_hdwr;         //partial powerup structure

extern BOOL powerup                 (const char *config_file, VOID **err_queue);
extern BOOL powerup_th              (VOID **err_queue);
extern VOID free_crate              (COUNT cr);
extern VOID powerup_extm_message    (CRATE_DATA *crate, VOID **err_queue);
extern VOID configure_crate         (CRATE_DATA *crate, VOID **err_queue);
extern VOID inventory_crate         (CRATE_DATA *crate);
extern VOID check_inventory         (CRATE_DATA *crate, VOID **err_queue);
extern VOID inventory_fusion_crate  (CRATE_DATA *crate);
extern VOID check_fusion_inventory  (CRATE_DATA *crate, VOID **err_queue);
extern BOOL check_if_crate_match    (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue);
extern BOOL check_if_match          (CRATE_DATA *crate, SLOT_DATA *board, VOID **err_queue);
extern VOID crate_power_off         (CRATE_DATA *crate);
extern VOID crate_message           (CRATE_DATA *crate, const char *msg);
extern VOID make_resource_table     ( void );
extern BOOL tmid_present            (COUNT tmid);
extern BOOL tmid_found              (COUNT tmid);
extern VOID th_resources            ();
extern VOID install_crate_resources (CRATE_DATA *crate);
extern VOID check_tm_for_mult       (TMID_CONFIG *tm);
extern VOID make_status_file        (void );
#ifdef SUPPORT_ASYNC_POWERUP
extern VOID async_th_pwrup          (DSP_MSG *cmd);
#endif


//crate PS data management functions
extern VOID set_crate_ps_data(WORD cn, CRATE_INFO *crate_info);
extern VOID free_crate_ps_data(WORD cn);
extern VOID free_crate_ps_data();
extern inline LINES * get_crate_ps_pwrline (WORD cn);
extern inline PS_DATA * get_crate_ps_ctrl_data(WORD cn);
extern inline COUNT get_crate_ps_ctrl_ct(WORD cn);
extern inline PS_DATA * get_crate_ps_data(WORD cn);
extern inline COUNT get_crate_ps_ct(WORD cn);
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

