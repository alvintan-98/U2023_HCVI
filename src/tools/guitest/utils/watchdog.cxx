#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <strings.h> 
#include <string.h>
#include <unistd.h>

char * timeout_str = NULL;
char * pid_str = NULL;

void parse_args(int argc, char*argv[])
{
    for (int ii = 0; ii < argc; ii++)
    {
        if (argv[ii])
        {
            if (strncmp(argv[ii], "-t=", strlen("-t="))==0)
            {
                timeout_str = argv[ii] +  strlen("-t=");
            }
            else if (strncmp(argv[ii], "-p=", strlen("-p="))==0)
            {
                pid_str = argv[ii] +  strlen("-p=");
            }
        }
    }
}

int main(int argc, char*argv[])
{
	union sigval dummy;
	dummy.sival_int = 0;
	
	if (argc == 3) 
	{
        parse_args(argc, argv);
	
        if (timeout_str && *timeout_str && pid_str && *pid_str)
        {
            int timeout = atoi(timeout_str);
            pid_t pid = (pid_t)atoi(pid_str);
            fprintf(stderr, "setting wdog -t %d -p %d\n",timeout, pid);
            sleep(timeout);
            sigqueue(pid, 15, dummy);
            fprintf(stderr, "triggered wdog -t %d -p %d\n",timeout, pid);
        }
	}
	else
	{
		fprintf(stderr,  "wdog didn't get enough parameters\n");
        fprintf(stderr,  "usage: wdog -t=<seconds> -p=<process Id to signal>\n");
	}

}
