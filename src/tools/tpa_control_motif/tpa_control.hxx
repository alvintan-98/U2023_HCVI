#ifndef __TPA_CONTROL_HXX__
#define __TPA_CONTROL_HXX__

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <Xm/SelectioB.h>
#include <Xm/MessageB.h>
#include <Xm/FileSB.h>
#include <sys/time.h>

#include <spawn_xterm.hxx>
#include <hw_driver.hxx>

/*************************************************************************/
/********  global Widgets used for the user interface             ********/
/*************************************************************************/

extern Widget 	AppShell;
extern Widget	Memory_form;
extern Widget	tpa_server_box;
extern Widget	program_bootprom_box;
extern Widget	message_box;
extern Widget	ta_box;
extern Widget	tool_action_box;
extern Widget	enable_debug_button;
extern Widget	error_info;
extern Widget	error_box;
extern Widget	file_selection;
extern Widget	fileSelectionBox;
extern Widget	bootprom_info_box;
extern Widget	tty_term_running;
extern Widget	tpa_server_running;
extern Widget	boot_prom_running;
extern Widget	tty_dev_text;
extern Widget	boot_prom_text;
extern Widget	binary_down_file_text;
extern Widget	start_tty_button;
extern Widget	connect_radio;
extern Widget	connect_0_button;
extern Widget	connect_none_button;
extern Widget	delay_none_button;
extern Widget	time_text;
extern Widget	memory_display_text;
extern Widget	offset_text;
extern Widget	data_text;
extern Widget	memory_display_radio;
extern Widget	hex_button;
extern Widget	ascii_button;
extern Widget	float_button;
extern Widget	double_button;
extern Widget	read_write_info_box;
extern Widget	read_write_address;
extern Widget	read_write_data;
extern Widget 	read_write_form;
extern Widget	read_button;
extern Widget	write_button;
extern Widget	load_run_button;
extern Widget	reset_button;
extern Widget 	program_label_string;
extern Widget	sram_button;

/*************************************************************************/
/** 			global types                                    **/
/*************************************************************************/

typedef enum {	/* types of the data displayed in the memory display */
	DISPLAY_HEX,
	DISPLAY_ASCII,
	DISPLAY_FLOAT,
	DISPLAY_DOUBLE
} memory_display_type;
	

/*************************************************************************/
/** 			global variables                                **/
/*************************************************************************/

extern int Interactive_control;		/* 1 = motif tool 0 = command line only */

extern int tpa_control_debug;		/* 1 = turn on verbose debug messages */
extern int current_tpa_num; 		/* tpa being looked at, -1 = none */
extern int old_current_tpa_num;		/* tpa used to be looked at, -1 = none */
extern int current_update_time;		/* time between hardware updates */
extern memory_display_type current_display_type;
extern int memory_display_active;	/* update memory display only if it is up */
extern int memory_display_modify;	/* 1 = someone is typing changes into the window */
extern int memory_display_no_mod;	/* 1 = program modifying display, so don't update */
extern char current_filename[500];	/* path of the binary file to down load */
extern int current_filename_default;	/* 1 = the user have not selected own binary file */
extern int ret_value;			/* used to hold the return value from the Widgets */
extern int WarningMessageManaged;	/* 1 = warnning popup is displayed */
extern int program_action;		/* used to determine whether or not the user really wants to reprogram bootprom */
extern long GotBusError;		/* stores the time when the last bus error was received */
extern long BusErrorCnt;		/* stores number of time BusError occurred */

extern char TmpBuf[];

	/* these are the valid status of the hardware */
	/* they go in order of fatalness */
extern int binary_file_valid;
extern int drivers_valid;
extern int boot_prom_valid;
extern int boot_prom_retry_cnt;
extern int tpa_server_valid;
extern int old_binary_file_valid;
extern int old_boot_prom_valid;
extern int old_tpa_server_valid;
extern int old_tty_term_valid;

extern char tpa_tty_ports[100][2];
extern const char *def_tpa_tty_ports[];
extern TPA_control_xterm TTY_Xterm;
extern enum evTPA_CPU_TYPE Current_TPA_type;
extern int32 *tpa_addr;

	/* memory display variables... these are defined in tc_memory.cxx */
extern char *memory_display_str;

extern int read_write_read_action;         /* doing a read in the read/write popup */
extern int read_write_write_action;        /* doing a write in the read/write popup */
extern int MaxTPA;	/* dynamically determined max number of TPA so one tpa_control can support multiple tester types */

/*************************************************************************/
/** 			global routines                                 **/
/*************************************************************************/

extern void tpa_control_exit(int condition);
extern int ui_main(int argc, char *argv[]);
extern int process_args(int &argc, char *argv[]);
extern void process_env();
extern void update_display();
extern void set_update(int sec, int update);
extern void update_memory_display();
extern void cleanup_ui_display();
extern void time_text_callback(Widget, XtPointer, XtPointer);
extern void ErrorMessage(char *str);
extern void WarningMessage(char *str, int delay = 0);
extern void EndWarningMessage();
extern void set_timer(int sec, XtTimerCallbackProc proc = NULL);
extern void InitSignals();
extern void get_status();
extern void update_status(Widget widget = 0, XtPointer client_data = NULL, XEvent *event = NULL);
extern int set_fullname(char *name = NULL);
extern void update_binary_file(char *name = NULL);
extern int update_tty(char *tty, int verbose = 1);

extern int OpenDriver(int tpa);
extern int load_tpa_server(unsigned long addr);
extern char *server_sccs(unsigned long addr);
extern void memory_display_page_up();
extern void memory_display_page_down();
extern void memory_display_set_offset(unsigned long offset);
extern void memory_display_set_data(void *ptr);
extern void spawn_evReset();
extern void DoCommand(int start, int argc, char *argv[]);

extern unsigned long read_from_boot_prom(unsigned long addr);
extern void write_to_boot_prom(unsigned long addr, unsigned long data);
extern unsigned long sread_from_boot_prom(int index);
extern void swrite_to_boot_prom(int index, unsigned long data);

extern void SetupReprogramBootProm();
extern void StartReprogramBootProm();
extern void EndReprogramBootProm();

/*************************************************************************/
/** 			Defines used in tpa_control                     **/
/*************************************************************************/
#define DEF_88K_FILENAME	"tpa_server.cfe" /* names of the */
#define DEF_MVM_FILENAME	"tpa_server.s3"  /* tpa_server files */
#define EV_TPA_CONTROL_UPDATE	30	/* default update time */
					/* sleeps after a reset */
#define EV_TPA_CONTROL_TIMEOUT	500	/* number of msec between display refreshes */ 

#define DEBUG_PRINT	if (tpa_control_debug) { fprintf (stderr,"%s %d: ",EV_NS(__FILE__),__LINE__); } \
			if (tpa_control_debug) fprintf


/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */
#include "target_name.h"

#endif /* __TPA_CONTROL_HXX__ */

//
// Local Variables:
// c-file-style: "envision"
// End:
//
