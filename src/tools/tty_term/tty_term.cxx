
/**************************************************************
 * this is a simple program that opens up a RS232 port
 * on a SUN4 and allows two way communication though the port.
 *
 *	created:	Mei-Mei Su
 *	date:		May 11, 1990
 *      history: Modified for C++ 09/16/93  -Neela
 **************************************************************/
 
#include <stdio.h>
#include <string.h>
#include <unistd.h>       /* Has definition of write() & read() */
#include <stdlib.h>
#include <errno.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/time.h>
#include <ctype.h>
#include <signal.h>
#include <assert.h>
#include <termio.h>
#include <sys/stat.h>
#include <signal.h>
#include <fcntl.h>
#include <tr_typedefs.h>

#ifdef sun3
#define TCOFLUSH TCFLSH
#endif

#define TERM_DEFAULT	"/dev/ttya"
#ifndef LINUX
#define STTY_DEFAULT	"-echo"
#else
#define STTY_DEFAULT	"-echo cbreak"
#endif

#ifdef LINUX
#define SIG_PF __sighandler_t
#endif

char 	term_name[40];
char 	stty_com[80];
int	iflag;
int	oflag;
int	cflag;
int	lflag;

struct termio term;
int driver;

int forked_process = 0;
int read_only = 0;  /* open as a read only terminal */
int SendBreakOnly = 0;

/* signal handleing routines. */

void ch_kill_exit();               /* KILL signal received */
void ch_bus_exit();                /* BUS fault occurred   */
void ch_quit_exit();               /* QUIT signal received */
void kill_exit();               /* KILL signal received */
void bus_exit();                /* BUS fault occurred   */
void quit_exit();               /* QUIT signal received */

int kill_cnt = 0;
long delay_tick = 0;



void usage(char *prog)
{
	fprintf(stderr,"USAGE: %s {tpa || vmebus_trace} {-d /dev/ttyx} {-s \"arg1 arg2...\"} {-h} \n", EV_NS(prog));
#ifndef LINUX
	fprintf(stderr,"	default settings are TPA, /dev/ttya, and \"-echo\"\n");
#else
	fprintf(stderr,"	default settings are TPA, /dev/ttya, and \"-echo cbreak\"\n");
#endif
	fprintf(stderr,"	tpa		: terminal settings for a TPA connection \n");
	fprintf(stderr,"	vmebus_trace	: terminal settings for a vmebus_trace\n");
	fprintf(stderr,"	-d /dev/ttyx	: use device file /dev/ttyx, where x is some letter or number \n");
	fprintf(stderr,"	-s \"arg1 ...\"	: use the string as arguments for setting the current window (see stty)\n");
	fprintf(stderr,"	-h		: display this usage thing \n");
	fprintf(stderr,"	-B		: Send a Break signal through the serial line\n");
	fprintf(stderr,"	-D delay_tick	: use to slow the input from the sun\n");
	fprintf(stderr,"	-readonly 	: open the serial as a readonly terminal \n");
	exit(-1);
}

void lower(char *s)
{
        for(;*s != '\0';s++) {
                if (*s <= 'Z' && *s >= 'A') {
                        *s = (*s - 'A') + 'a';
                }
        }
}

int process_args(int argc,char **argv)
{
	argv++;
	argc--;
	while(argc--) {
		switch(**argv) {
			case '-'	:	
				switch (*(++(*argv))) {
					case 'd'	:
					case 'H'	:
							if (argc--) {
								sprintf(term_name,"%s\0", EV_NS(*(++argv)));
							} else return(0);	
							break;
					case 's'	:
							if (argc--) {
								sprintf(stty_com,"stty %s\0", EV_NS(*(++argv)));
							} else return(0);	
							break;
					case 'B'	:
							SendBreakOnly = 1;
							break;
					case 'h'	:
							return(0);
					case 'D'	:
							if (argc--) {
								delay_tick = atoi(*(++argv));
							} else return(0);	
							break;
					case 'r'	:
							if (!strcmp(*argv,"readonly")) {
								read_only = 1;
							}
							break;
					default		:
							return(0);
				}
				break;
			default		:
				lower(*argv);
				if (strcmp(*argv,"tpa")) {
					if (strcmp(*argv,"vmebus_trace")) {
						return(0);
					} else {
						iflag = INPCK | ISTRIP | BRKINT | ICRNL | IGNPAR |   IXON | IXOFF ;
						oflag = OPOST | ONLCR ;
						cflag = B9600 | CREAD | CS8 | HUPCL | CRTSCTS;
						lflag = 0;
					}
				} else {
					iflag = INPCK | ISTRIP | BRKINT | IGNPAR |   IXON | IXOFF ;
					oflag = 0;
					cflag = B9600 | CREAD | CS8 | HUPCL | CRTSCTS;
					lflag = 0;
				}
				break;
		}
		argv++;
	}
	return(1);
}



void set_def()
{
	sprintf(term_name,"%s\0", EV_NS(TERM_DEFAULT));
	sprintf(stty_com,"stty %s\0", EV_NS(STTY_DEFAULT));

	/* default TPA */
	iflag = INPCK | ISTRIP | BRKINT | IGNPAR |   IXON | IXOFF ;
	oflag = 0;
	cflag = B9600 | CREAD | CS8 | HUPCL | CRTSCTS;
	lflag = 0;
	
}

void clean_exit(int n)
{
        system("clear");
#ifndef LINUX
        system("stty echo");
#else
        system("stty echo -cbreak");
#endif
        exit(n);
}

void dump(unsigned short *s,int n)
{
        for(;n>0;n--) {
                fprintf(stderr," %07o ",*s++);
        }
}


void setup()
{
	system(stty_com);

	/* Open the Sun's VME device driver */

	if ((driver = open (term_name, (read_only ? (int)O_RDONLY : (int)O_RDWR))) == -1) {
		fprintf(stderr,"ERROR: cannot open driver \n");
		clean_exit (1);
	}
	if (SendBreakOnly) {
		if (ioctl (driver, TCSBRK, 0) < 0) {
			fprintf(stderr,"cannot send a break\n");
		}
		clean_exit(0);
	}

	if (!read_only)  {/* exclusive required only if write is needed */
		if (ioctl (driver, TIOCEXCL, 0) < 0) {
			fprintf(stderr,"cannot get exclusive use of tty \n");
		}
	}

	if (ioctl (driver, TCGETA, &(term)) < 0) {
		fprintf(stderr,"cannot get termio structure \n");
	}

	term.c_iflag = iflag;
	term.c_oflag = oflag;
	term.c_cflag = cflag;
	term.c_lflag = lflag;
	term.c_cc[VMIN]	= 1;	/* one character is enough to fill a read */
	term.c_cc[VTIME] = 1;	/* 100ms between characters */

	if (ioctl (driver, TCSETA, &(term)) < 0) {
		fprintf(stderr,"cannot set termio structure \n");
	}

	fprintf(stderr,"***********************************************************************\n");
	fprintf(stderr,"		version : %s\n", EV_NS("1.2"));
	fprintf(stderr," connected to %s: ", EV_NS(term_name));
	dump((unsigned short *)&term,5);
	fprintf(stderr,"\n");
	fprintf(stderr,"***********************************************************************\n");
}

		
	
char ch[10];
/*char bs[1] = 8;*/
char buf[200];
int n, i;

void
process_io()
{
	int child_pid = 1;
	if (!read_only) {
		child_pid = (int)fork();
	}

	switch(child_pid) {
		case 0:
			/* signals */
			signal(SIGINT,(SIG_PF)ch_kill_exit);
			signal(SIGBUS,(SIG_PF)bus_exit);
			signal(SIGQUIT,(SIG_PF)(SIG_PF)(SIG_PF)(SIG_PF)(SIG_PF)(SIG_PF)(SIG_PF)(SIG_PF)(SIG_PF)ch_quit_exit);
			while(!forked_process) {
				if (ch[0] = getchar()) {
                                        if (ch[0] == (char) 10) {
                                                ch[0] = (char) 13;     /* change a ^J to ^M so the boards see it as <CR> */
                                        }
					write(driver,ch,1);
					if (delay_tick && ch[0] == '\n') {
						int jj;
						for(jj=0;jj<delay_tick;jj++);
					}
				}
			}
			break;
		case -1:
			fprintf(stderr,"ERROR: cannot fork!\n");
			clean_exit(-1);
			break;
		default:
			/* signals */
			signal(SIGINT,(SIG_PF)kill_exit);
			signal(SIGBUS,(SIG_PF)bus_exit);
			signal(SIGQUIT,(SIG_PF)quit_exit);
			while(!forked_process) {
				n = read(driver,buf,100);
				if (n > 0) {
					buf[n] = '\0';
					fputs(buf,stderr);
				}
			}
			break;

        }
	
}

		
/* signal handling routines */
void
bus_exit()
{
        fprintf(stderr,"YEEK! bus error!\n");
	clean_exit(-1);
}

void
quit_exit()
{
	fprintf(stderr,"BYE %08o!\n",ch[0]);
	forked_process = 1;
	clean_exit(0);
}

void
kill_exit()
{
	if (!read_only) {
		char ch_inner[1];
		kill_cnt++;
		fprintf(stderr,"KILL %d\n",kill_cnt);
		ch_inner[0] = 3;
		write(driver,ch_inner,1);
	}
}

void
ch_kill_exit()
{
}

void
ch_quit_exit()
{
	forked_process = 1;
	clean_exit(0);
}

void
ch_bus_exit()
{
}


int main (int argc, char *argv)
{

        set_def();
        if (process_args(argc,(char **)argv)) {
                system("clear");
                setup();
                process_io();
        } else usage(((char **)argv)[0]);
	return 0;
}

