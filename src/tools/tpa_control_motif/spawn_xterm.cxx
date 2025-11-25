
/* History: 09/16/93 Modified for C++ - Neela */

#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <sysent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <tr_typedefs.h>
#include <primitives.h>
#include <spawn_xterm.hxx>
#include <tpa_control.hxx>

static char *args[25];

static char *tty_args[] = {
	"-H", "/dev/ttyb", "tpa", NULL
};

static char *readonlytext[] = { "tpa", "-readonly"};

static char *xterm_args[] = {
	"-sb",
	"-name",
	"-e"
};

static char cmd_line[255];

int
spawn_xterm(char *cmd, char *argv[])
{
	int pid; 
	int cnt = 0;
	char *xterm_cmd;
	char *full_cmd;

	if ((xterm_cmd = tr_find_file(getenv("PATH"), "xterm")) == (char *) NULL) {
		fprintf(stderr,"ERROR: cannot find xterm !\n");
		return(0);
	}

	strcpy(cmd_line,xterm_cmd);

	if ((full_cmd = tr_find_file(getenv("PATH"), cmd)) == (char *) NULL) {
		fprintf(stderr,"ERROR: cannot find %s !\n", EV_NS(cmd));
		return(0);
	}

	args[cnt++] = &cmd_line[0];
	args[cnt++] = xterm_args[0];
	args[cnt++] = xterm_args[1];
	args[cnt++] = cmd;
	args[cnt++] = xterm_args[2];
	args[cnt++] = full_cmd;

	while(*argv != NULL && cnt < ((sizeof(args)/sizeof(char *))-1) ) {
		args[cnt++] = *(argv++);
		DEBUG_PRINT(stderr,"%d : %s\n", cnt-1, args[cnt-1]);
	}
	args[cnt] = NULL;

	DEBUG_PRINT(stderr,"spawn_xterm: %s\n", cmd_line);
	switch ((pid = fork())) {
		case 0	:	/* child */
			if (execv(cmd_line,args) == -1) {
				perror("execvp");
				return(0);
			}
			break;
		case -1 :
			perror("fork");
			return(0);
		default	:	/* parent */
			{
				sleep(2);	/* pause to give the process a chance to start*/
				return(pid);
			}
	}
        return (0);     /* Added for Insure++ */
}


TPA_control_xterm::
TPA_control_xterm( const char *tty ) : 
	xterm_pid(0), 
	tty_term_port(NULL)
{
	DEBUG_PRINT(stderr,"TPA_control_xterm::TPA_control_xterm(%s)\n", 
		(tty != NULL ? tty : "NULL") );
	SetTTY((char *) tty, 0);
}

TPA_control_xterm::
~TPA_control_xterm()
{
	DEBUG_PRINT(stderr,"TPA_control_xterm::~TPA_control_xterm() port = %s pid = %d\n", 
		(tty_term_port != NULL ? tty_term_port : "NULL"), xterm_pid );
	Stop();
}


int TPA_control_xterm::
still_alive()
{
	if (xterm_pid != 0) {
		if (kill(xterm_pid, SIGWINCH)) { /* xterm have died */
			DEBUG_PRINT(stderr,"TPA_control_xterm::still_alive() pid=%d is dead\n", 
					xterm_pid);
			xterm_pid = 0;	/* clear off pid */
		}
	}
	return(xterm_pid);
}

void TPA_control_xterm::
Start(int readonly)
{
	DEBUG_PRINT(stderr,"TPA_control_xterm::Start() tty_term_port = %s\n", 
		(tty_term_port != NULL ? tty_term_port : "NONE"));
	if (tty_term_port != NULL) {
		Stop();
		tty_args[1] = tty_term_port;
		if (readonly) { /* set the readonly flag */
			tty_args[2] = readonlytext[1];
		} else tty_args[2] = readonlytext[0];
		if (!(xterm_pid = spawn_xterm("tty_term", tty_args))) {
			fprintf(stderr,"Cannot start tty_term\n");
			ErrorMessage("Cannot start tty_term.\n");
		} else {
			if (!still_alive()) {
				fprintf(stderr,"tty_term died after starting\n");
				fprintf(stderr,"       Another tty_term may already be running.\n");
				sprintf(TmpBuf, "tty_term died after starting.\n Another tty_term may already be running\n or device %s is incorrect", EV_NS(tty_term_port));
				ErrorMessage(TmpBuf);
			}
		}			
	} else {
		fprintf(stderr,"No valid tty port defined\n");
	}
}

void TPA_control_xterm::
Stop()
{
	DEBUG_PRINT(stderr,"TPA_control_xterm::Stop() pid = %d\n", xterm_pid);
	if (still_alive()) {
		kill(xterm_pid, SIGQUIT);
		kill(xterm_pid, SIGKILL);
		xterm_pid = 0;
	}
}

char *TPA_control_xterm::
SetTTY(char *tty, int verbose)
{
	DEBUG_PRINT(stderr,"TPA_control_xterm::setTTY(%s) from %s\n", 
		(tty != NULL ? tty : "NULL"),
		(tty_term_port != NULL ? tty_term_port : "NULL"));
		
	if (tty != NULL) {
		struct stat buf;
		if (stat(tty, &buf) == -1) { /* error */
			if (verbose) {
				perror(tty);
				sprintf(TmpBuf,"%s is not found\n", EV_NS(tty));
				ErrorMessage(TmpBuf);
			}
		} else {
			if (S_ISCHR(buf.st_mode)) { /* if device file */
				if (tty_term_port != NULL) {
					delete tty_term_port;
					tty_term_port = NULL;
				}
				tty_term_port = new char[strlen(tty) + 2];
				strcpy(tty_term_port, tty);
			} else if (verbose) {
				sprintf(TmpBuf,"%s is not a device file\n", EV_NS(tty));
				ErrorMessage(TmpBuf);
			}
		}
	}
	return(tty_term_port);
}

