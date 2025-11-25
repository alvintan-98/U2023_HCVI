#ifndef PROGRAM_HXX
#define PROGRAM_HXX

#include <Xm/FileSB.h>

#include "evxa/ProgramControl.hxx"

// for managment of progress bars...
typedef enum {
    Idle,
    Requested,
    InProgress,
    Aborting
} ProgressStatus;

// to globally record load status, instead of calling program->isProgramLoaded()
// again and again... - that's a waste of time
typedef enum {
    NotStarted = 0,  //load not started yet
    IsLoading,       //program is loading
    LoadFail,        //load fail
    Loaded,          //loaded
    Saved,         //program "Save" or "Save As"
    IsUnloading,     //program is unloading
    UnLoaded         //program unloaded
} Load_Status;

extern ProgramControl* program;
extern Boolean new_program;
extern Boolean modified_program;
extern Boolean envision_program;
extern Boolean cadence_program;
extern Boolean program_loading;
extern Boolean tp_looping;
extern int loop_delay;
extern int tp_looping_next_run_pass;
extern Boolean need_to_update_front_panel;
extern int device_number;
extern int selected_loop_delay_units;
extern char lot_user[MAX_INPUT];  // holds the information about the current lot user (aka, program/session owner)
extern char fail_limit_value[MAX_INPUT]; 
extern char max_line_value[MAX_INPUT]; 

extern void abort_program_load();
extern void abort_program_save();
extern void break_option();
extern Boolean display_program_error_status(const char* cmd);
extern void display_program_state(const char* info = NULL, Boolean query_tester = YES);
extern void evx_dlog();
extern void execute_flow();
extern void execute_test_flow(); // Supports dlog/binning.
extern void halt_program();
extern void hard_reset_program();
extern void init_program_control();
extern Boolean is_program_modified();
extern void load_test_program();
extern void new_test_program();
extern void overlay_file();
extern void flow_policy_option();
extern void program_loaded();  /* LTXun03099 */
extern void program_unloaded();
extern void program_unloading();
extern void program_run_state(Boolean state);
extern void program_saved();
extern void rename_program();
extern void restart_program();
extern void save_test_program();
extern void save_test_program_as();
extern void setDatalogFail();
extern void setDatalogOn();
extern void setDatalogOff();
extern Boolean set_program_load_status(ProgressStatus new_status);
extern Boolean set_program_save_status(ProgressStatus new_status);
extern void show_dataviewer_fail_limit_box();
extern void show_dataviewer_max_line_box();
extern void show_load_test_program_box();
extern void show_normal_load_program_box();
extern void show_loop_control_box();
extern void show_new_test_program_box();
extern void show_overlay_file_box();
extern void show_progress_info_message(const char *msg);
extern void show_rename_prog_box();
extern void show_save_as_test_program_box();
extern void start_program();
extern void trace_option();
extern void unload_test_program();
extern void update_progress_bar(const char *operation, const char *text);
extern void update_other_program_data(const EVX_PROGRAM_STATE);
extern void loop_message(const char* msg);
extern void clear_off_status_areas();
extern void updateLotUserItems(Boolean);
extern void disableSaveAs();
extern void disableOverlay();
//
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif
