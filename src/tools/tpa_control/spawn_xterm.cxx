
/* History: 09/16/93 Modified for C++ - Neela */

#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <tr_typedefs.h>
#include <primitives.h>

#define MAX_NUM_ARGS 20

/*extern char * tr_find_file (const char *,const char *);*/
extern "C" int fork();

static char *args[25];

static char *xterm_args[] = {
	"-sb",
	"-iconic",
	"-name",
	"-e"
};

static char cmd_line[255];

int
xterm_still_alive(int pid)
{
        if (!kill (pid, SIGWINCH)) {
                return(pid); /* it is still alive */
        } else return(0);
}

int
spawn_xterm(char *cmd, char *argv[])
{
	int pid; 
	int cnt = 0;
	char *xterm_cmd;
	char *full_cmd;
	int fd[2];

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
	args[cnt++] = xterm_args[2];
	args[cnt++] = cmd;
	args[cnt++] = xterm_args[3];
	args[cnt++] = full_cmd;

	while(*argv != NULL && cnt < MAX_NUM_ARGS) {
		args[cnt++] = *(argv++);
	}
	args[cnt] = NULL;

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
				sleep(1);
				if (xterm_still_alive (pid)) {
					return(pid); /* it is still alive */
				} else return(0);
			}
			break;
	}
}


