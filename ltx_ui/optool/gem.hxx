//////////////////////////////////////////////////////////////////////
//             Copyright 2003, LTX Corporation, Westwood, MA
//
// Author: David Phu
// gem.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef GEM_HXX
#define GEM_HXX

/* Public prototypes */
void show_gem_pp_management_box();
void show_gem_term_srv_box();
void show_gem_control_box();
void show_gem_load_box();
bool init_gem_connection();
void manage_gem_gui();
bool is_gem_connected();
void gem_disconnected();
void cleanup_gem_connection();
void enable_gem_comm();
void disable_gem_comm();
void set_gem_control_offline();
void set_gem_control_online_local();
void set_gem_control_online_remote();
void update_gem_button_group();
void update_cgem_comm_state();
void update_cgem_ctrl_state();
void update_cgem_spool_state();
void update_cgem_terminal_message(const char* pcMessage);

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

