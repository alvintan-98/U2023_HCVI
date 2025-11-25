#include <errno.h>
#include <stdio.h>    // snprintf
#include <unistd.h>   // sleep,getenv
#include <string.h>
#include <iostream>
#include <cstdlib>
#ifndef NULL
#define NULL 0
#endif
#include "sync_sem.hxx"
using namespace std;

const int MAX_LINE  = 120;
const int ENV_SIZE  = 256;
const int QUIT_CODE = 999;

int do_cmd(const char* cmd);
void print_help();
void print_cmd_help();

static char tester_name_env[ENV_SIZE];


int main(int argc, char** argv)
{
	int rc = 0;
	bool did_something = false;
	bool interactive = false;
	for (int argn = 1; argn < argc; ++argn)
	{
		if (strcmp(argv[argn], "-h") == 0)
		{	print_help();
			return 0;
		}
		else if (strcmp(argv[argn], "-i") == 0)
		{	interactive = true;
		}
		else if (strcmp(argv[argn], "-t") == 0)
		{
			snprintf(tester_name_env, sizeof(tester_name_env), "LTX_TESTER=%s", argv[++argn]);
			putenv(tester_name_env);
		}
		else
		{	rc = do_cmd(argv[argn]);
			did_something = true;
		}
	}
	if (interactive)
	{	char buf[MAX_LINE];
		for (;;)
		{
			cerr << ">"; 
			cin.getline(buf, sizeof(buf)-1);
			if (do_cmd(buf) == QUIT_CODE) { return 0; }
		}
	}
	if (!did_something)
	{	rc = do_cmd("init");
		if (rc >= 0)
		{	do_cmd("info");
			do_cmd("state");
		}
	}
	return rc;
}


int do_cmd(const char* cmd)
{
	int rc = 0;

	while (isspace(*cmd)) { ++cmd; }
	if (!cmd || *cmd == '\0')
	{	return -1;
	}
	const char* arg = strchr(cmd, ' ');
	if (arg)
	{	while (isspace(*arg)) { ++arg; };
	}
	else { arg = ""; }

	if (strcmp(cmd, "info") == 0)
	{
		const char* tester_name = getenv("LTX_TESTER");
		if (!tester_name) { tester_name = ""; }
		cout << "tester=" << tester_name << "; path='" << master_sync.path() << "'\n"
			 << "sem_key=0x" << hex << master_sync.sem_key() << dec
			 << "; sem_id=" << master_sync.sem_id() << endl
    	     << "is_creator=" << master_sync.is_creator() << "; is_override=" << master_sync.is_override()
    	     << "; wait_forces_idle=" << master_sync.wait_forces_idle() << "; timeout=" << master_sync.sem_timeout() << endl;
	}
	else if (strcmp(cmd, "state") == 0)
	{
    	cout << "sem_val=" << master_sync.peek() << "; sem_pid=" << master_sync.pid() << "; waiting=" << master_sync.waiting() << endl;
	}
	// operations
	else if (strstr(cmd, "create"))
	{	rc = master_sync.create(arg);
		if (rc >= 0)
		{	if (master_sync.is_creator())
			{	cerr << "created master_sync sem: sem_key=0x" << hex << master_sync.sem_key() << dec
				     << ", sem_id=" << master_sync.sem_id() << endl;
			}
			else { cerr << "master_sync sem already exists\n"; }
		}
	}
	else if (strcmp(cmd, "destroy") == 0)
	{	key_t key = master_sync.sem_key();
		int id    = master_sync.sem_id();
		rc = master_sync.destroy();
		if (id > 0 && rc >= 0)
		{	cerr << "destroyed master_sync sem: sem_key=0x" << hex << key << dec << ", sem_id=" << id << endl;
		}
	}
	else if (strcmp(cmd, "nuke") == 0)
	{	master_sync.init();
		key_t key = master_sync.sem_key();
		int id    = master_sync.sem_id();
		rc = master_sync.nuke();
		if (rc >= 0)
		{	cerr << "nuked master_sync sem: sem_key=0x" << hex << key << dec << ", sem_id=" << id << endl;
		}
	}
	else if (strcmp(cmd, "check") == 0)
	{	rc = master_sync.check();
	}
	else if (strcmp(cmd, "busy") == 0)
	{	rc = master_sync.busy();
	}
	else if (strcmp(cmd, "idle") == 0)
	{	rc = master_sync.idle();
	}
	else if (strstr(cmd, "init"))
	{	rc = master_sync.init(arg);
	}
	else if (strcmp(cmd, "clear") == 0)
	{	rc = master_sync.clear();
	}
	else if (strcmp(cmd, "wait") == 0)
	{	if ((rc = master_sync.wait()) < 0 && errno == EAGAIN)
		{	cerr << "timeout waiting for master_sync sem\n";
			return rc;
		}
	}
	// config
	else if (strstr(cmd, "override"))
	{	master_sync.override(atof(arg));
	}
	else if (strstr(cmd, "timeout"))
	{	master_sync.sem_timeout(atof(arg));
	}
	else if (strstr(cmd, "wait_forces_idle"))
	{	master_sync.wait_forces_idle(atoi(arg));
	}
    // specific queries
	else if (strcmp(cmd, "peek") == 0)
	{	cout << master_sync.peek() << endl;
	}
	else if (strcmp(cmd, "pid") == 0)
	{	cout << master_sync.pid() << endl;
	}
	else if (strcmp(cmd, "waiting") == 0)
	{	cout << master_sync.waiting() << endl;
	}
	else if (strcmp(cmd, "path") == 0)
	{	cout << master_sync.path() << endl;
	}
	else if (strcmp(cmd, "semid") == 0)
	{	cout << master_sync.sem_id() << endl;
	}
	else if (strcmp(cmd, "semkey") == 0)
	{	cout << master_sync.sem_key() << endl;
	}
	// misc
	else if (strcmp(cmd, "help") == 0)
	{	print_cmd_help();
	}
	else if (strcmp(cmd, "pause") == 0)
	{	char buf[MAX_LINE];
		cerr << ">"; 
		cin.getline(buf, sizeof(buf)-1);
	}
	else if (strstr(cmd, "sleep"))
	{	sleep(atoi(arg));
	}
	else if (strstr(cmd, "tester"))
	{	if (arg && *arg != '\0')
		{	snprintf(tester_name_env, sizeof(tester_name_env), "LTX_TESTER=%s", arg);
			putenv(tester_name_env);
		}
		else
		{	cerr << "Null/invalid tester name\n";
		}
	}
	else if (strcmp(cmd, "test") == 0)
	{
    	cerr << "testing...\n";
		int semid = master_sync.create();
		if (semid < 0) { rc = -1; }
		if (rc == 0) { if (!master_sync.is_creator()) { rc = -1; } }
		if (rc == 0) { if (master_sync.is_busy()) { rc = -1; } }
		if (rc == 0) { master_sync.wait_forces_idle(true); }
		if (rc == 0) { rc = master_sync.busy(); }
		if (rc == 0) { rc = master_sync.wait(1.0); }
		if (rc == 0) { if (master_sync.is_busy()) { rc = -1; } }
		if (rc == 0) { master_sync.wait_forces_idle(false); }
		if (rc == 0) { rc = master_sync.busy(); }
		if (rc == 0) { if (master_sync.wait(1.0) == 0 || errno != EAGAIN) { rc = -1; } }
		if (rc == 0) { if (!master_sync.is_busy()) { rc = -1; } }
		if (rc == 0) { if (master_sync.peek() != 1) { rc = -1; } }
		if (rc == 0) { master_sync.override(true); }
		if (rc == 0) { rc = master_sync.wait(1.0); }
		if (rc == 0) { master_sync.override(false); }
		if (rc == 0) { rc = master_sync.idle(); }
		if (rc == 0) { if (master_sync.is_busy()) { rc = -1; } }
		if (rc == 0) { rc = master_sync.wait(1.0); }
		int rc2 = master_sync.destroy();
		if (rc2 != 0){ cerr << "destroy failed\n"; rc = rc2; }
		if (rc == 0) { cerr << "test passed\n"; }
	}
	else if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0)
	{	return QUIT_CODE;
	}
	else
	{	cerr << "unrecognized command: " << cmd << endl;
		return -1;
	}

	if (rc < 0)
	{	cerr << "Error performing " << cmd << "; errno = " << errno << endl;
	}
	return rc;
}


void print_help()
{
	cout <<
	"Utility for controlling and examining enVision master_sync semaphore.\n"
	"Version 1.0\n"
	"\n"
	"Usage:\n"
	"    master_sync [options] [commands ...]\n"
	"Options:\n"
	"    -h           Print this help message\n"
	"    -i           Interactive mode; enter commands\n"
	"    -t <tester>  Specify tester name; default is $LTX_TESTER\n"
	"\n"
	"If no commands are specified the commands init, info and state are performed\n"
	"and the program terminates. Exits with 0 if there are no errors or -1 otherwise.\n"
	"Command output is to stdout; diagnostic/error output to stderr.\n"
	"\n";
	print_cmd_help();
}


void print_cmd_help()
{
	cout <<
	"Commands:\n"
	"    busy    - set the busy state for this process\n"
	"    create [s] - create the master_sync sem (destroyed upon exit)\n"
	"              Optionally supply a name other than the default.\n"
	"    check   - check sem (like init but w/o actually initializing)\n"
	"    clear   - clear the semaphore (affects waiting all processes)\n"
	"    destroy - destroy the master_sync sem (only creator)\n"
	"    exit    - quit the program\n"
	"    nuke    - destroy even if not creator\n"
	"    help    - print this message\n"
	"    idle    - set the idle state for this process\n"
	"    init    - initialize when sem already exists\n"
	"    info    - print information about the sem (default command)\n"
	"              An init, check or create is needed first.\n"
	"    override <0|1> - set the overrride mode; default false\n"
	"    path    - print the sem path\n"
	"    pause   - wait for user to hit return\n"
	"    peek    - print the semval\n"
	"    pid     - print the pid of last process to operate on sem\n"
	"    quit    - exit the program\n"
	"    semid   - print the semid for the master_sync sem\n"
	"    semkey  - print the semkey for the master_sync sem\n"
	"    sleep <t> - sleep for <t> seconds\n"
	"    state   - print state information about the master_sync sem\n"
	"    test    - test the master_sync sem. Creates the sem, does various\n"
	"              operations and destroys the sem, making sure all of the\n"
	"              operations succeed.\n"
	"    timeout <t> - set sem timeout to <t> (float) seconds\n"
	"    tester <s>  - set tester name\n"
	"    wait    - wait for the semaphore to be idle\n"
	"    wait_forces_idle <0|1> - clear/set wait_forces_idle mode\n"
	"    waiting - print how many processes are waiting for the sem\n"
	"\n";
}
