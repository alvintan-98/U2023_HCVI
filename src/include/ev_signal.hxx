#include <stdio.h>
#include <errno.h>
#include <signal.h>

#include "include/ltx_std.h"
         
// SVR4 signal call provides unreliable semantics. Replace it with
// sigaction. Functionality same now on both SunOS and Solaris.

#ifdef LINUX
#ifndef SIG_PF
#define SIG_PF __sighandler_t
#endif
#endif

#if PHASE_TPA
typedef void Sigfunc(int);
Sigfunc *ev_signal(int, Sigfunc *);
#else
SIG_PF ev_signal( int, SIG_PF );
#endif
void ev_signal_handler( void *);

#include <string>
// retrieves the stack of a running process VG
int evm_get_stack( int sig, std::string &mystack ); 
