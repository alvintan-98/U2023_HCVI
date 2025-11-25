#include <stdio.h>
#include <tpa_control.hxx>
#include <tester_struct.h>
//#include <cmrpc.hxx>
#include <sysent.h>
#include <tpa_struct.h>
#include <tpa_stage3.h>

/*************************************************************************/
/**                     global variables                                **/
/*************************************************************************/
 
int	Interactive_control = 0;	/* 1 = motif tool 0 = command line only */
int	NoDefaultTTY = 1;		/* 1 = Do not bring up tty_term by default, 0 = bring up a tty_term */

int 	tpa_control_debug = 0;		/* 1 = turn on verbose debug messages */
int	tpa_control_tcid = 0;		/* given by the cm only for reporting purposes */
int	current_tpa_num = 0;		/* tpa being looked at, -1 = none */
int	old_current_tpa_num = -1;	/* tpa used to be looked at, -1 = none */
int	current_update_time = 0;	/* time between display updates */
memory_display_type current_display_type = DISPLAY_HEX;	/* memory display type */
int	memory_display_active = 0;	/* update memory display only if it is up */
int	memory_display_modify = 0;	/* 1 = someone is typing changes into the window */
int	memory_display_no_mod = 0;	/* 1 = program is modifying display, so don't update */
char	current_filename[500];		/* path of the binary file to down load */
int	current_filename_default = 1;	/* using default file name */
char	program_name[54];		/* stores "tpa_control" */
int 	ret_value;			/* used to hold the return value from the Widgets */
int	WarningMessageManaged = 0;	/* 1 = warning popup is up */
int	program_action = 0;		/* used to determine whether or not the user really wants to reprogram bootprom */
long 	GotBusError = 0;		/* stores the time when the last bus error was received */
long 	BusErrorCnt = 0;		/* stores number of time BusError occurred */

char	TmpBuf[512];			/* temporary storage buffer for characters */

	/* these are the valid status of the hardware */
	/* they go in order of fatalness */
int	binary_file_valid = 0;
int	drivers_valid = 0;
int	boot_prom_valid = 1;
int 	boot_prom_retry_cnt = 0;	/* keep a count of the number of bootprom failures */
int	tpa_server_valid = 0;
int	old_binary_file_valid = 0;
int	old_boot_prom_valid = 0;
int	old_tpa_server_valid = 0;
int	old_tty_term_valid = 0;

char   tpa_tty_ports[100][2]; /* devices for the serial connection to TPA */
const char   *def_tpa_tty_ports[] = { /* default devices for the serial connections */
		"/dev/cua/7", "/dev/ttyb" };

TPA_control_xterm TTY_Xterm(def_tpa_tty_ports[0]);	/* one tpa_control, one tty_term */


enum evTPA_CPU_TYPE Current_TPA_type = MVM166_TPA;	/* default to Motorola board */

int32	*tpa_addr;	/* points to the starting address of TPA's Dual port RAM */

int read_write_read_action = 0;		/* doing a read in the read/write popup */
int read_write_write_action = 0;	/* doing a write in the read/write popup */

char TesterName[50];
int MaxTPA = 2;

/*************************************************************************/
/*			globals to go around enVision                   **/
/*************************************************************************/
shmem_struct                    Local_tr_sp;
shmem_struct                    *tr_sp = &Local_tr_sp;
struct tpa_struct               tr_tpa[PHYSICAL_MAX_TPA];	// tpa_control should be able to support as many as possible
 
/*************************************************************************/
/*			MAIN 						**/
/*************************************************************************/

extern void InitValues();
 
int
main(int argc, char *argv[])
{
	AppShell = NULL;
	InitSignals();
	process_env();
	InitValues();
	Interactive_control = 1;
	if (process_args(argc, argv)) {
		if (Interactive_control) {
			if(!NoDefaultTTY) {
				TTY_Xterm.Start();
			}
			ui_main(argc, argv);
		}
	}
	tpa_control_exit(0);
	return 0;
}


void
tpa_control_exit(int condition)
{
	close_hardware_drivers(current_tpa_num);
	exit(condition);
}

void
light_sleep(int sec)
{
	sleep(sec);
}

void
InitValues()
{
	strcpy(tpa_tty_ports[0], def_tpa_tty_ports[0]);
	update_tty((char *) def_tpa_tty_ports[0], 0);

	char *ptr = getenv("TESTER");	/* get the tester type being run */
	strncpy(TesterName, (ptr != NULL ? ptr : "MM"), sizeof(TesterName)-1);
	if (!strcmp("MM",TesterName)) {
		MaxTPA = 1;
	} else if (!strcmp("D100", TesterName)) {
		MaxTPA = 2;
	} else if (!strcmp("D50", TesterName)) {
		MaxTPA = 1;
	} 
}

int
process_args(int &argc, char *argv[])
{
	int passed_argc = 1;
	for(int cnt = 1; cnt < argc; cnt++) {
	    switch(argv[cnt][0]) {
		case '+'	: 
				if (argv[cnt][1] == 'C' || argv[cnt][1] == 'c' ) { /* +C tcid */
					if (argv[cnt][2] != '\0') { /* +Ctcid */
						tpa_control_tcid = (int) strtoul(&(argv[cnt][2]), 0, NULL);
					} else { /* +C tcid */
						if (++cnt < argc) {
							tpa_control_tcid = (int) strtoul(argv[cnt], 0, NULL);
						}
					}
				} else argv[passed_argc++] = argv[cnt];
				break;
		case 'c'	: /* could be "command" - do command line operation only */
			if (!strcmp(argv[cnt], "command")) {
				Interactive_control = 0;
				DoCommand(cnt+1, argc, argv);
				return(0);
			} else argv[passed_argc++] = argv[cnt];
			break;
		case 'n'	: /* set NoDefaultTTY mode */
			if (!strcmp(argv[cnt], "notty")) {
				cnt++;
				if (cnt < argc) {
					NoDefaultTTY = atoi(argv[cnt]);
				}
			} else argv[passed_argc++] = argv[cnt];
			break;
		case 'v'	:/* could be "verbose" */
			if (!strcmp(argv[cnt], "verbose")) {
				tpa_control_debug = 1;	/* set the debug bit */
			} else argv[passed_argc++] = argv[cnt];
			break;
		default	: 
			if (argv[cnt][0] >= '0' && argv[cnt][0] <= '9') { /* a number */
				/* take that as a tpa number */
				int num = atoi(argv[cnt]);
				current_tpa_num = (num >= 0 && num < MaxTPA ? num : 0);
			} else {
				/* rest of the arguments are saved for the user interface */
				argv[passed_argc++] = argv[cnt];
			}
			break;
	    }
	}
	argc = passed_argc;	/* reduced argument count */
        return(1);
}

