#ifndef TPA_CONTROL_INCLUDE_HXX
#define TPA_CONTROL_INCLUDE_HXX

/* History: Modified for C++ 09/16/93 - Neela */

#include <c_varieties.h>
#include <stdio.h>
#include <sys/types.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <sys/stat.h>
#include <shmem_struct.h>
#include <tr_typedefs.h>
#include <packet.h>
#include <tpa.h>
#include <tpa_memory.h>
#include <vme_mail.h>
#include <sun_dvma.h>
#include <mvm_ioctl.h>
#include <fmb_ioctl.h>
#include <hw_driver.hxx>
#include <unistd.h>

/* display stuff */
#include <dlg/dlg.hxx>
#include <dlg/dlg_mtf.hxx>
#include <dlg/dlg_libroutines.hxx>
#include <dlg/mtfLbr.hxx>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/cursorfont.h>

#include "tpa_control.hxx"	/* created by open dialog */


#define MAX_TPA_SUPPORT		4
#define DEF_88K_FILENAME	"tpa_server.cfe"
#define DEF_MVM_FILENAME	"tpa_server.s3"
#define DDB_FILENAME		"tpa_control.ddb"
#define EV_TPA_CONTROL_HW_CHECK	30
#define EV_TPA_CONTROL_DELAY	20	/* how long tpa_control */
					/* sleeps after a reset */

#define PRINT_CNT 		5	/* defines how many wait messages are displayed */

/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */
#include "target_name.h"
#ifndef TARGET_NAME
#define TARGET_NAME "Unknown"
#endif

enum VALID_ENUM {
	FILE_VALID = 0,
	HARDWARE_VALID,
	BOOT_PROM_VALID,
	SERVER_VALID,
	VALID_MAX
};

enum TPA_CONTROL_ERROR {
	CANNOT_OPEN_FILE = 1,
	INVALID_TYPE,
	CANNOT_FIND_FILE,
	CANNOT_OPEN_HARDWARE,
	CANNOT_LOAD_FILE,
};


#define VALID_TPA_NUM(tpa_num)	((tpa_num) >= 0 && (tpa_num) < MAX_TPA)

#define DEBUG_PRINT		if (tpa_control_debug_value) { fprintf (stderr,"%s %d: ", EV_NS(__FILE__),__LINE__); } \
				if (tpa_control_debug_value) fprintf

#define SET_DLG_STR(obj, index, str) { \
				status = 0; \
				dlg_set_asciz((obj), (index), (str), &status); \
				if (status) { \
					fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status); \
				}}

#define SET_DLG_LONG(obj, index, number) { \
				status = 0; \
				dlg_set_long((obj), (index), (number), &status); \
				if (status) { \
					fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status); \
				}}

#define SET_DLG_NULL(obj, index) { \
				status = 0; \
				dlg_set_null((obj), (index), &status); \
				if (status) { \
					fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status); \
				}}



/* extern */

extern dlg_status		status;

extern int32			*tpa_addr;

extern int32			current_tpa_num;
extern char			current_filename[];
extern struct tpa_struct 	tr_tpa[MAX_TPA];

extern int			tpa_control_debug_value;

extern long			delay_time;
extern char			program_name[];
extern int			file_valid[];

extern int			tpa_control_load_error;

extern int			tpa_control_error;
extern char			*tpa_control_error_message[];
extern int			current_filename_default;

extern void clean_exit(int SignalNum = 0);
extern void user_interface(int argc, char **argv);

extern void connect_to_hardware();
extern void enable_reset_button(int flag);
extern void enable_run_button(int flag);
extern void fill_hardware_status();
extern void fill_binary_file_info();


extern int valid_load_file(char *name, char *str = NULL);
extern int bin_file_exists(char *name);
extern void show_caution();
extern void set_check_hw_status();
extern int server_magic(unsigned long tpa_addr);
extern char *server_sccs(unsigned long tpa_addr);
extern void server_update_fifo(unsigned long tpa_addr);

extern void set_current_filename(char *name);

extern int OpenDriver(int tpa);

extern int spawn_xterm (char *cmd, char *argv[]);
extern int xterm_still_alive (int);

extern char *get_current_filename(char *name);

extern void toggle_tty_term();
extern void set_tty_term_port(char *name);
extern int load_tpa_server(unsigned long tpa_addr);

#endif
