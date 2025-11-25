
/* History: 09/16/93 Modified for C++ - Neela */

#include <c_varieties.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sysent.h>
#include <ctype.h>
#include <cmrpc.hxx>
#include <tpa_control_include.hxx>
#include <tester_struct.h>

/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */
#include <target_name.h>
#ifndef TARGET_NAME
#define TARGET_NAME "Unknown"
#endif


/**************************************************************************/
/***************** GLOBALS for user interface *****************************/
/**************************************************************************/

dlg_status status;
static dlg_id id_num;
static dlg_obj dlg_return;


/**************************************************************************/
/******************* globals required by tpa_control **********************/
/**************************************************************************/
shmem_struct 			Local_tr_sp;
shmem_struct 			*tr_sp = &Local_tr_sp;
struct tpa_struct 		tr_tpa[MAX_TPA];


int32			*tpa_addr;

int			tpa_control_debug_value = FALSE;

int32 			current_tpa_num = 0;
char			current_filename[500];
int			current_filename_default = 1;	/* using default file name */
char			program_name[54];

long			delay_time	= 5;
int			file_valid[VALID_MAX];
int			auto_boot_flag = FALSE;
int			tpa_control_load_error = FALSE;
int			tpa_control_error = FALSE;
char 			*tpa_control_error_message[] = {
				"Cannot open the file specified",
				"The file specified is not in COFF format",
				"Cannot find the file specified",
				"Cannot attach to the hardware",
				"Cannot load binary file to TPA",
				"TTY_TERM have died !!",
};



/**************************************************************************/
/******************** STATIC VARIABLES REQUIRED **************************/
/**************************************************************************/
static dlg_obj tpa_connect_toggle[MAX_TPA_SUPPORT] = {
	tpa_connect_0,
	tpa_connect_1,
	tpa_connect_2,
	tpa_connect_3,
};

static char *tty_args0[] = {
	"-H",		/* -H /dev/ttyd is the default device */
	"/dev/ttyd", 
	"tpa", 
	NULL
};

static char *tty_args1[] = {
	"-H",		/* -H /dev/ttyy00 is the default device */
	"/dev/ttyy00", 
	"tpa", 
	NULL
};

static char **tty_args[] = { tty_args0, tty_args1 };

void DoCommand(int start, int argc, char **argv);

/**************************************************************************/
/***************** stuff to make sure xterm  get cleaned up ***************/
/**************************************************************************/
class TPA_control_xterm {
	char *tty_term_port;
	int xterm_pid;
	int Tpa;
        
    public:
	TPA_control_xterm( int tpa_num );
	~TPA_control_xterm();

	int still_alive() {
		return ((xterm_pid != 0? xterm_still_alive(xterm_pid): 0));
	}

	void Start();
        void SetTpaNumber( int );
	void Stop();
        char * SetTTY(char *name);
		
};

TPA_control_xterm::
TPA_control_xterm( int tpa_num = 0 ) 
{
    Tpa = tpa_num;
    xterm_pid = 0;
    if (tty_term_port != NULL) {
	free(tty_term_port);
    }
    tty_term_port = NULL;
}

void TPA_control_xterm::
SetTpaNumber( int tpa_num )
{
    Tpa = tpa_num;
}

char * TPA_control_xterm::
SetTTY(char *name)
{
	if (tty_term_port != NULL) {
		free(tty_term_port);
		tty_term_port = NULL;
	}
	if (name != NULL) {
		tty_term_port = (char *) malloc(strlen(name) + 3);
		strcpy(tty_term_port, name);
	} else {
		tty_term_port = (char *) malloc(strlen(tty_args[Tpa][1]) + 3 );
		strcpy(tty_term_port, tty_args[Tpa][1]);
	}
	return(tty_term_port);
}

void TPA_control_xterm::
Start()
{
	fprintf(stderr,"STARTING TTY_TERM...\n");
	if (tty_term_port != NULL) {
		tty_args[Tpa][1] = tty_term_port;
	}
	if (!(xterm_pid = spawn_xterm("tty_term",tty_args[Tpa]))) { 
	    fprintf(stderr, "ERROR:  Cannot start tty_term.\n");
	    fprintf(stderr, "Another tty_term maybe running\n");
	    exit(-1);
	}
	DEBUG_PRINT(stderr,"xterm_pid = %d\n",xterm_pid);
}

void
TPA_control_xterm::
Stop()
{
	if (xterm_pid) {
		fprintf(stderr,"ENDING TTY_TERM...\n");
		kill(xterm_pid,SIGQUIT);
		kill(xterm_pid,SIGKILL);
	}
	xterm_pid = 0;
}


TPA_control_xterm::
~TPA_control_xterm() 
{
	Stop();
}



static int BusFaultCount = 0;
static int SegvFaultCount = 0;

void
BusError(int SignalNum) 
{
	DEBUG_PRINT(stderr,"TPA_control Ignoring signal %d - ",SignalNum);
	if (SignalNum == SIGSEGV) {
		SegvFaultCount++;
		DEBUG_PRINT(stderr," SIGSEGV number %d \n", SegvFaultCount);
	} else if (SignalNum == SIGBUS) {
		BusFaultCount++;
		DEBUG_PRINT(stderr," SIGBUS number %d \n", BusFaultCount);
	}
	if (BusFaultCount > 1000 || SegvFaultCount > 1000) {
		fprintf(stderr,"Tpa_control kill by a %s\n", 
			EV_NS((SignalNum == SIGBUS ? "SIGBUS" : "SIGSEGV")));
		exit(-1);
	}
	for(long cnt = 0; cnt < 0xFFFF; cnt++);
}

TPA_control_xterm Xterm(0);	/* start an xterm for tpa 0 */

int
main(int argc, char *argv[])
{
    
    for ( int i = 0; i < argc; i++ )
        if ( ! strcmp(argv[i] , "tpa" ) ) // if no tpa # comm flag then default to 0
            {
                if ( *argv[ i + 1 ] == '0' )
                    {
                        current_tpa_num = 0;
                        Xterm.SetTpaNumber(0);
                    }
                else 
                    if ( *argv[ i + 1 ] == '1' )
                        {
                            current_tpa_num = 1;
                            Xterm.SetTpaNumber(1);
                        }
                
            }

    int parsed_argc;
    signal(SIGINT, (SIG_PF) clean_exit);
    signal(SIGHUP, (SIG_PF) clean_exit);
    signal(SIGBUS, (SIG_PF) BusError);
    signal(SIGSEGV, (SIG_PF) BusError);
    
    int arg_cnt = 1;
    
    for(arg_cnt = 1; arg_cnt < argc && argv[arg_cnt][0] == '+'; arg_cnt++) {
        switch(argv[arg_cnt][1]) {
        case 'c':
        case 'C':  
            {
                char *num;
                
                if (argv[arg_cnt][2] != '\0') {
                    num = &argv[arg_cnt][2];
                } else {
                    num = argv[++arg_cnt];
                }
                tr_sp->tcid = (int) strtol (num, (char **) NULL, 0); /* automatically do the conversion of 0x for hex and decimal for others */
                if (tr_sp->tcid == 0) {
                    fprintf (stderr, "Usage error on +C option: Expected Context number, got ->%s<-\n", EV_NS(num));
                    exit (1);
                }
            }
        }
        
    }
    
    sprintf(current_filename,"%s\0", EV_NS(DEF_88K_FILENAME));
    auto_boot_flag = FALSE;
    
    parsed_argc = 1;
    
    for(; arg_cnt < argc; arg_cnt++) {
        if (!strcmp(argv[arg_cnt],"command")) {
            DoCommand(++arg_cnt, argc, argv);
            exit(0);
        } else if (!strcmp(argv[arg_cnt],"auto")) {
            auto_boot_flag = TRUE;
            if ((arg_cnt + 1) < argc) {
                if (argv[arg_cnt + 1][0] != '-')  { /* not an X argument */
                    arg_cnt++;
                    sprintf(current_filename, "%s\0", EV_NS(argv[arg_cnt]));
		    current_filename_default = 0;
                } 
            }
        } else if (!strcmp(argv[arg_cnt], "verbose")) {
            tpa_control_debug_value = TRUE;
        } else 
            argv[parsed_argc++] = argv[arg_cnt];
    }
    
    if (current_tpa_num > MAX_TPA || current_tpa_num < 0) {
        fprintf(stderr,"ERROR: %s : (%d) Only input valid TPA numbers from 0 through %d.", EV_NS(*argv),current_tpa_num,MAX_TPA-1);
        exit(-1);
    }
    
    CLIENT *cl;
    char tshost[20];
    gethostname(tshost,20);
	cl = clnt_create(tshost,EV_CMPROG,EV_CMVERS,"tcp");
	if  (cl == NULL) {
		clnt_pcreateerror(tshost);
		exit(-1);
	}

	EV_PROGRAM_REPORT report;	/* we have to report to cm that tpa_control is alive */
	report.prog = EV_TPA_CONTROLLER;
	report.tcid = tr_sp->tcid;
	report.pid = getpid();
	gethostname(report.tcname, sizeof(report.tcname));
	if (ev_report_1(&report, cl) == NULL) {
		clnt_perror(cl, (report.tcname));
		exit(-1);
	}

	
	user_interface(parsed_argc, argv);

	clean_exit();
	

}

void
clean_exit(int SignalNum) 
{
	fprintf(stderr,"TPA_control got a %d\n",SignalNum);

	if (id_num) {
		dlg_terminate(id_num, &status);
		if (status) {
			fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status);
		}
	}

	close_hardware_drivers(current_tpa_num);

	CLIENT *cl;
	char tshost[20];
	gethostname(tshost,20);
	cl = clnt_create(tshost,EV_CMPROG,EV_CMVERS,"tcp");
	if  (cl == NULL) {
		clnt_pcreateerror(tshost);
		exit(-1);
	} else ev_program_exit_1(&(tr_sp->tcid),cl);

	exit(0);
}


static void
init_toggle()
{
	int num = 0;
	for(num = MAX_TPA ; num < MAX_TPA_SUPPORT; num++) {
		dlg_set_bool  ( tpa_connect_toggle[num], dlg_obj_disable, dlg_true, &status);
	};
};

void
user_interface(int argc, char **argv)
{
	char *filename;
	dlg_timeval tout;
	
	
	if ((filename = ev_get_file_list(DDB_FILENAME, getenv("PATH"), FALSE)) == NULL) {
		fprintf(stderr,"%s %d : Cannot find %s !\n", EV_NS(__FILE__),__LINE__,EV_NS(DDB_FILENAME));
		clean_exit();
	}

	mtf_init(&status);
	if (status) {
		fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status);
	}


	id_num = dlg_load_tpa_control_file ( filename, (dlg_string_len) (strlen(filename)),
			dlg_tpa_control_key, &status);
	if (status) {
		fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status);
	}


	dlg_parse_x_command_asciz (&argc, argv, &status);
	if (status) {
		fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status);
	}

	strcpy(program_name, *argv);

	init_toggle();
	connect_to_hardware();
        set_tty_term_port((getenv("TTY_TERM_PORT")));
	set_current_filename(current_filename);
	set_delay_time(2);	/* set default delay to 30 second */
	if (auto_boot_flag) {
		fprintf(stderr,"Auto Load\n");
		do_load_and_run();
		if (file_valid[SERVER_VALID] != TRUE || tpa_control_load_error) {
			do_reset_board();	// make sure the board is really not responding 
			sleep(3);
			do_load_and_run();
			if (file_valid[SERVER_VALID] != TRUE || tpa_control_load_error) {
				fprintf(stderr,"ERROR: %s : cannot download file %s to the TPA!!\n", EV_NS(program_name), EV_NS(current_filename));
				fprintf(stderr,"            Is TPA in boot prom state?\n",current_filename);
				clean_exit();
			}
		}
	}
		
	tout.tv_sec = delay_time;
	tout.tv_usec = 0;
	dlg_return = (dlg_obj) 0;
	while(!dlg_return) {
		dlg_return = dlg_cond_event_wait(NULL, &tout, &status);
		if (status) {
			fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status);
		}
		fill_hardware_status();
		if (dlg_return == delay_return) {
			DEBUG_PRINT(stderr,"Setting delay time to %d\n",delay_time);
			tout.tv_sec = delay_time;
			tout.tv_usec = 0;
			dlg_return = (dlg_obj) 0;
		} 

	}

	dlg_terminate(id_num, &status);
	if (status) {
		fprintf(stderr,"%s %d : Status = %d\n", EV_NS(__FILE__),__LINE__,status);
	}
	id_num = 0;

}

int
OpenDriver(int tpa)
{
	DEBUG_PRINT (stderr,"OpenDriver %d\n", tpa );
	int ret = -1;
	if ( open_hardware_drivers (tpa, (int32 **)&(tr_tpa[tpa].base_ptr))) {
		tpa_addr = (int *) tr_tpa[tpa].base_ptr;
		BusFaultCount = 0; /* reset BusFaultCount because a new device is openned */
		tr_tpa[tpa].hw_dpr = (struct tpa_dpr_struct *) &tr_tpa[tpa].base_ptr[TPA_DPR_STRUCT_START];

		tr_tpa[tpa].tpa_dpr = tr_tpa[tpa].hw_dpr;    /* start out with selecting the hardware */

		tr_tpa[tpa].boot_io_area = (ev_boot_io_struct *) & tr_tpa[tpa].base_ptr[EV_BOOT_IO_START];                         
		tr_tpa[tpa].SunDVMA = GetSunDVMA_Pointer(tpa);

		/* do a test read of the TPA memory */
		unsigned32  testword = *((unsigned32 *) tr_tpa[tpa].base_ptr);
		if (BusFaultCount) { /* got a bus error */
			return(-1);	/* didn't work */
		}

		DEBUG_PRINT(stderr,"Connected to a ");
		switch (evTPA_Type(tpa)) {
			case FORCE88K_TPA	:
                                if (current_filename_default) {
					get_current_filename(DEF_88K_FILENAME);
                                }
                                DEBUG_PRINT(stderr,"Force 88K\n");
				ret = 0;
                                break;
                        case MVM166_TPA         :
                                if (current_filename_default) {
					get_current_filename(DEF_MVM_FILENAME);
                                }
                                DEBUG_PRINT(stderr,"Motorola MVME166\n");
				ret = 0;
				break;
			default			:
				DEBUG_PRINT(stderr,"NONE\n");
				ret = -1;
				break;
		}
	} 
	DEBUG_PRINT( stderr,"OpenDriver return %d\n", ret);
	return(ret);
}

void
light_sleep (int sec)
{
	sleep (sec);
}



void 
DoCommand(int start, int argc, char **argv)
{
	int tpa = current_tpa_num;
	if (argc > start) {
		switch ( argv[start][0] ) {
		    case 'q' : /* ask the tpa to quit */
			/* command quit { tpa } */
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			}
			if (OpenDriver(tpa) != -1) {
				ev_tpa_exit(tpa);
			} else fprintf(stderr,"Cannot open tpa %d\n", 0);
			break;
		    case 'd' : /* delete test context */
			/* command delete tcid# { tpa } */
                        {
			int tcid = 0;
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tcid = atoi(argv[start+1]);
			} else {
				fprintf(stderr,"tpa_control command delete tcid# { tpa }\n");
				return;
			}
			start++;
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			}
			if (OpenDriver(tpa) != -1) {
				ev_tpa_delete_cxt(tpa, tcid);
			} else fprintf(stderr,"Cannot open tpa %d\n", 0);
                        }
			break;
		    case 'g' :	/* run the loaded program in the TPA */
			/* command go { tpa } */
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			}
			if (OpenDriver(tpa) != -1) {
				boot_prom_go_program(tpa);
			} else fprintf(stderr,"Cannot open tpa %d\n", 0);
			break;
		    case 'l' : /* load the server file */
			/* command load { file } { tpa } */
			if (argc > start + 1 && isdigit(argv[start+1][0])) {
				tpa = atoi(argv[start+1]);
			} else if (argc > start + 1 && !isdigit(argv[start+1][0])) {
				start++;
				
				if (argc > start + 1 && isdigit(argv[start+1][0])) {
					tpa = atoi(argv[start+1]);
				}
			}
			if (OpenDriver(tpa) != -1) {
				get_current_filename(current_filename);
				if (OpenDriver(tpa) != -1) {
					load_tpa_server((unsigned long) tpa_addr);
				} else fprintf(stderr,"Cannot open tpa %d\n", 0);
			}
			break;
		    default :
			fprintf(stderr,"unknown command %s \n", EV_NS(argv[start]));
			break;
		}
	} else fprintf(stderr,"tpa_control command ...\n");
}

void
toggle_tty_term()
{
        if (Xterm.still_alive()) {
                Xterm.Stop();
		SET_DLG_STR(tty_term_status_title, dlg_title_label_string, "Not Running");
		SET_DLG_STR(tty_term_button, dlg_title_label_string, "Start");
        } else {
                Xterm.Start();
                Xterm.Display();
		if (Xterm.still_alive()) {
			SET_DLG_STR(tty_term_status_title, dlg_title_label_string, "Running");
			SET_DLG_STR(tty_term_button, dlg_title_label_string, "Stop");
		}
        }
}


void
set_tty_term_port(char *name)
{
	char *ptr = Xterm.SetTTY(name);
	DEBUG_PRINT(stderr,"set_tty_term_port to %s\n", ptr);
	SET_DLG_STR(tty_term_text, dlg_text_value, ptr);
}
