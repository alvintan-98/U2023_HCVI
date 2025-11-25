/* libguile/scmconfig.h.  Generated automatically by configure.  */
/* libguile/scmconfig.h.in.  Generated automatically from configure.in by autoheader.  */

/* Define if on AIX 3.
   System headers sometimes define this.
   We just want to avoid a redefinition error message.  */
#ifndef _ALL_SOURCE
/* #undef _ALL_SOURCE */
#endif

/* Define if using alloca.c.  */
/* #undef C_ALLOCA */

/* Define to empty if the keyword does not work.  */
/* #undef const */

/* Define to one of _getb67, GETB67, getb67 for Cray-2 and Cray-YMP systems.
   This function is required for alloca.c support on those systems.  */
/* #undef CRAY_STACKSEG_END */

/* Define to the type of elements in the array set by `getgroups'.
   Usually this is either `int' or `gid_t'.  */
#define GETGROUPS_T gid_t

/* Define to `int' if <sys/types.h> doesn't define.  */
/* #undef gid_t */

/* Define if you have alloca, as a function or macro.  */
#define HAVE_ALLOCA 1

/* Define if you have <alloca.h> and it should be used (not on Ultrix).  */
#define HAVE_ALLOCA_H 1

/* Define if your struct stat has st_blksize.  */
#define HAVE_ST_BLKSIZE 1

/* Define if your struct stat has st_blocks.  */
#define HAVE_ST_BLOCKS 1

/* Define if your struct stat has st_rdev.  */
#define HAVE_ST_RDEV 1

/* Define if you have <sys/wait.h> that is POSIX.1 compatible.  */
#define HAVE_SYS_WAIT_H 1

/* Define if your struct tm has tm_zone.  */
/* #undef HAVE_TM_ZONE */

/* Define if you don't have tm_zone but do have the external array
   tzname.  */
#define HAVE_TZNAME 1

/* Define as __inline if that's what the C compiler calls it.  */
/* #undef inline */

/* Define if on MINIX.  */
/* #undef _MINIX */

/* Define to `int' if <sys/types.h> doesn't define.  */
/* #undef mode_t */

/* Define if the system does not provide POSIX.1 features except
   with this defined.  */
/* #undef _POSIX_1_SOURCE */

/* Define if you need to in order for stat and other things to work.  */
/* #undef _POSIX_SOURCE */

/* Define as the return type of signal handlers (int or void).  */
#define RETSIGTYPE void

/* If using the C implementation of alloca, define if you know the
   direction of stack growth for your system; otherwise it will be
   automatically deduced at run-time.
 STACK_DIRECTION > 0 => grows toward higher addresses
 STACK_DIRECTION < 0 => grows toward lower addresses
 STACK_DIRECTION = 0 => direction of growth unknown
 */
/* #undef STACK_DIRECTION */

/* Define if you have the ANSI C header files.  */
#define STDC_HEADERS 1

/* Define if you can safely include both <sys/time.h> and <time.h>.  */
#define TIME_WITH_SYS_TIME 1

/* Define if your <sys/time.h> declares struct tm.  */
/* #undef TM_IN_SYS_TIME */

/* Define to `int' if <sys/types.h> doesn't define.  */
/* #undef uid_t */

/* Define these two if you want support for debugging of Scheme
   programs.  */
#define DEBUG_EXTENSIONS 1
#define READER_EXTENSIONS 1

/* Define this if your system has a way to set a stdio stream's file
   descriptor.  */
#define FD_SETTER _file

/* Set this to the name of a field in FILE which contains the number
   of buffered characters waiting to be read.  */
#define FILE_CNT_FIELD _cnt

/* Define this if your stdio has _gptr and _egptr fields which can
   be compared to give the number of buffered characters waiting to
   be read.  */
/* #undef FILE_CNT_GPTR */

/* Define this if your stdio has _IO_read_ptr and _IO_read_end fields
   which can be compared to give the number of buffered characters
   waiting to be read.  */
/* #undef FILE_CNT_READPTR */

/* Define this if your system defines struct linger, for use with the
   getsockopt and setsockopt system calls.  */
#define HAVE_STRUCT_LINGER 1

/* Define this if floats are the same size as longs.  */
#define SCM_SINGLES 1

/* Define this if a callee's stack frame has a higher address than the
   caller's stack frame.  On most machines, this is not the case.  */
/* #undef SCM_STACK_GROWS_UP */

/* Define this if <utime.h> doesn't define struct utimbuf unless
   _POSIX_SOURCE is #defined.  See GUILE_STRUCT_UTIMBUF in aclocal.m4.  */
/* #undef UTIMBUF_NEEDS_POSIX */

/* Define this if we should #include <libc.h> when we've already
   #included <unistd.h>.  On some systems, they conflict, and libc.h
   should be omitted.  See GUILE_HEADER_LIBC_WITH_UNISTD in
   aclocal.m4.  */
/* #undef LIBC_H_WITH_UNISTD_H */

/* Define this to include various undocumented functions used to debug
   the Guile library itself.  */
/* #undef GUILE_DEBUG */

/* Define to implement scm_internal_select */
/* #undef GUILE_ISELECT */

/* Define if using cooperative multithreading.  */
/* #undef USE_COOP_THREADS */

/* Define if using any sort of threads.  */
/* #undef USE_THREADS */

/* Define if you want support for dynamic linking. */
#define DYNAMIC_LINKING 1

/* Define if symbol tables on this system use leading underscores. */
/* #undef USCORE */

/* Define if dlsym automatically supplies a leading underscore. */
/* #undef DLSYM_ADDS_USCORE */

/* Define if the operating system can restart system calls.  */
#define HAVE_RESTARTS 1

/* Define if the system supports Unix-domain (file-domain) sockets.  */
#define HAVE_UNIX_DOMAIN_SOCKETS 1

/* This is included as part of a workaround for a autoheader bug. */
#define HAVE_REGCOMP 1

/* Define if the operating system supplies bzero without declaring it. */
#define MISSING_BZERO_DECL 1

/* Define if the operating system supplies strptime without declaring it. */
/* #undef MISSING_STRPTIME_DECL */

/* Define if the operating system supplies sleep without declaring it. */
/* #undef MISSING_SLEEP_DECL */

/* Define if the operating system supplies usleep without declaring it. */
/* #undef MISSING_USLEEP_DECL */

/* Define if the system headers declare usleep to return void.  */
/* #undef USLEEP_RETURNS_VOID */

/* Define if you have the bzero function.  */
#define HAVE_BZERO 1

/* Define if you have the connect function.  */
/* #undef HAVE_CONNECT */

/* Define if you have the ctermid function.  */
#define HAVE_CTERMID 1

/* Define if you have the dlopen function.  */
#define HAVE_DLOPEN 1

/* Define if you have the endhostent function.  */
#define HAVE_ENDHOSTENT 1

/* Define if you have the endnetent function.  */
#define HAVE_ENDNETENT 1

/* Define if you have the endprotoent function.  */
#define HAVE_ENDPROTOENT 1

/* Define if you have the endservent function.  */
#define HAVE_ENDSERVENT 1

/* Define if you have the ftime function.  */
#define HAVE_FTIME 1

/* Define if you have the getcwd function.  */
#define HAVE_GETCWD 1

/* Define if you have the geteuid function.  */
#define HAVE_GETEUID 1

/* Define if you have the getgroups function.  */
#define HAVE_GETGROUPS 1

/* Define if you have the gethostbyname function.  */
#define HAVE_GETHOSTBYNAME 1

/* Define if you have the gethostent function.  */
#define HAVE_GETHOSTENT 1

/* Define if you have the getnetbyaddr function.  */
#define HAVE_GETNETBYADDR 1

/* Define if you have the getnetbyname function.  */
#define HAVE_GETNETBYNAME 1

/* Define if you have the getnetent function.  */
#define HAVE_GETNETENT 1

/* Define if you have the getprotoent function.  */
#define HAVE_GETPROTOENT 1

/* Define if you have the getservent function.  */
#define HAVE_GETSERVENT 1

/* Define if you have the gettimeofday function.  */
#define HAVE_GETTIMEOFDAY 1

/* Define if you have the inet_aton function.  */
/* #undef HAVE_INET_ATON */

/* Define if you have the inet_lnaof function.  */
#define HAVE_INET_LNAOF 1

/* Define if you have the inet_makeaddr function.  */
#define HAVE_INET_MAKEADDR 1

/* Define if you have the inet_netof function.  */
#define HAVE_INET_NETOF 1

/* Define if you have the lstat function.  */
#define HAVE_LSTAT 1

/* Define if you have the mkdir function.  */
#define HAVE_MKDIR 1

/* Define if you have the mknod function.  */
#define HAVE_MKNOD 1

/* Define if you have the nice function.  */
#define HAVE_NICE 1

/* Define if you have the pause function.  */
#define HAVE_PAUSE 1

/* Define if you have the putenv function.  */
#define HAVE_PUTENV 1

/* Define if you have the readlink function.  */
#define HAVE_READLINK 1

/* Define if you have the rename function.  */
#define HAVE_RENAME 1

/* Define if you have the rl_cleanup_after_signal function.  */
/* #undef HAVE_RL_CLEANUP_AFTER_SIGNAL */

/* Define if you have the rl_clear_signals function.  */
/* #undef HAVE_RL_CLEAR_SIGNALS */

/* Define if you have the rmdir function.  */
#define HAVE_RMDIR 1

/* Define if you have the select function.  */
#define HAVE_SELECT 1

/* Define if you have the setegid function.  */
#define HAVE_SETEGID 1

/* Define if you have the seteuid function.  */
#define HAVE_SETEUID 1

/* Define if you have the sethostent function.  */
#define HAVE_SETHOSTENT 1

/* Define if you have the setlocale function.  */
#define HAVE_SETLOCALE 1

/* Define if you have the setnetent function.  */
#define HAVE_SETNETENT 1

/* Define if you have the setpgid function.  */
#define HAVE_SETPGID 1

/* Define if you have the setpwent function.  */
#define HAVE_SETPWENT 1

/* Define if you have the setsid function.  */
#define HAVE_SETSID 1

/* Define if you have the shl_load function.  */
/* #undef HAVE_SHL_LOAD */

/* Define if you have the sigaction function.  */
#define HAVE_SIGACTION 1

/* Define if you have the socketpair function.  */
#define HAVE_SOCKETPAIR 1

/* Define if you have the strdup function.  */
#define HAVE_STRDUP 1

/* Define if you have the strerror function.  */
#define HAVE_STRERROR 1

/* Define if you have the strftime function.  */
#define HAVE_STRFTIME 1

/* Define if you have the strptime function.  */
#define HAVE_STRPTIME 1

/* Define if you have the symlink function.  */
#define HAVE_SYMLINK 1

/* Define if you have the sync function.  */
#define HAVE_SYNC 1

/* Define if you have the system function.  */
#define HAVE_SYSTEM 1

/* Define if you have the tcgetpgrp function.  */
#define HAVE_TCGETPGRP 1

/* Define if you have the tcsetpgrp function.  */
#define HAVE_TCSETPGRP 1

/* Define if you have the times function.  */
#define HAVE_TIMES 1

/* Define if you have the tzset function.  */
#define HAVE_TZSET 1

/* Define if you have the uname function.  */
#define HAVE_UNAME 1

/* Define if you have the usleep function.  */
#define HAVE_USLEEP 1

/* Define if you have the waitpid function.  */
#define HAVE_WAITPID 1

/* Define if you have the <dirent.h> header file.  */
#define HAVE_DIRENT_H 1

/* Define if you have the <libc.h> header file.  */
/* #undef HAVE_LIBC_H */

/* Define if you have the <limits.h> header file.  */
#define HAVE_LIMITS_H 1

/* Define if you have the <malloc.h> header file.  */
#define HAVE_MALLOC_H 1

/* Define if you have the <memory.h> header file.  */
#define HAVE_MEMORY_H 1

/* Define if you have the <ndir.h> header file.  */
/* #undef HAVE_NDIR_H */

/* Define if you have the <regex.h> header file.  */
#define HAVE_REGEX_H 1

/* Define if you have the <rx/rxposix.h> header file.  */
/* #undef HAVE_RX_RXPOSIX_H */

/* Define if you have the <rxposix.h> header file.  */
/* #undef HAVE_RXPOSIX_H */

/* Define if you have the <string.h> header file.  */
#define HAVE_STRING_H 1

/* Define if you have the <sys/dir.h> header file.  */
/* #undef HAVE_SYS_DIR_H */

/* Define if you have the <sys/ioctl.h> header file.  */
#define HAVE_SYS_IOCTL_H 1

/* Define if you have the <sys/ndir.h> header file.  */
/* #undef HAVE_SYS_NDIR_H */

/* Define if you have the <sys/select.h> header file.  */
#define HAVE_SYS_SELECT_H 1

/* Define if you have the <sys/time.h> header file.  */
#define HAVE_SYS_TIME_H 1

/* Define if you have the <sys/timeb.h> header file.  */
#define HAVE_SYS_TIMEB_H 1

/* Define if you have the <sys/times.h> header file.  */
#define HAVE_SYS_TIMES_H 1

/* Define if you have the <sys/types.h> header file.  */
#define HAVE_SYS_TYPES_H 1

/* Define if you have the <sys/utime.h> header file.  */
#define HAVE_SYS_UTIME_H 1

/* Define if you have the <time.h> header file.  */
#define HAVE_TIME_H 1

/* Define if you have the <unistd.h> header file.  */
#define HAVE_UNISTD_H 1

/* Define if you have the <utime.h> header file.  */
#define HAVE_UTIME_H 1

/* Define if you have the dl library (-ldl).  */
#define HAVE_LIBDL 1

/* Define if you have the dld library (-ldld).  */
/* #undef HAVE_LIBDLD */

/* Define if you have the m library (-lm).  */
#define HAVE_LIBM 1

/* Define if you have the nsl library (-lnsl).  */
/* #undef HAVE_LIBNSL */

/* Define if you have the readline library (-lreadline).  */
/* #undef HAVE_LIBREADLINE */

/* Define if you have the rx library (-lrx).  */
/* #undef HAVE_LIBRX */

/* Define if you have the socket library (-lsocket).  */
#define HAVE_LIBSOCKET 1

/* Define if you have the termcap library (-ltermcap).  */
#define HAVE_LIBTERMCAP 1
