/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2008 ALL RIGHTS RESERVED

Module : errnotxt.cxx
Purpose: For obtaining text strings corresponding to ERRNO values.

Tabs   : set at 4 places.
 
History:
	2001.05.16 - Michael Holman
		-Original
	2005.01.10 - Michael Holman
		-Convert to new C++ standard headers.
	2008.02.05 - Michael Holman
		-Update
*****************************************************************************************/

#include "errnotxt.hxx"
#include <cstring>
using namespace std;


struct errno_lookup_entry
{
	int 		code;
	const char* name;
	const char* text;
};


// Table must be in numerical order and have no discontinuities (holes in the
// numerical sequence) or the lookup functions below will fail or crash.
// The code field is actually redundant since the list is sorted.
static errno_lookup_entry errno_lookup_tbl[] =
{
#if defined(linux)
#	define EERRNOOUTRNG ECANCELED+1
	{ 0,				"EZERO",			"Not an error" },						// 0
	{ EPERM,			"EPERM",			"Operation not permitted" },			// 1
	{ ENOENT,			"ENOENT",			"No such file or directory" },			// 2
	{ ESRCH,			"ESRCH",			"No such process" },					// 3
	{ EINTR,			"EINTR",			"Interrupted system call" },			// 4
	{ EIO,				"EIO",				"I/O error" },							// 5
	{ ENXIO,			"ENXIO",			"No such device or address" },			// 6
	{ E2BIG,			"E2BIG",			"Arg list too long" },					// 7
	{ ENOEXEC,			"ENOEXEC",			"Exec format error" },					// 8
	{ EBADF,			"EBADF",			"Bad file number" },					// 9
	{ ECHILD,			"ECHILD",			"No child processes" },					// 10
	{ EAGAIN,			"EAGAIN",			"Try again (EWOULDBLOCK)" },			// 11
	{ ENOMEM,			"ENOMEM",			"Out of memory" },						// 12
	{ EACCES,			"EACCES",			"Permission denied" },					// 13
	{ EFAULT,			"EFAULT",			"Bad address" },						// 14
	{ ENOTBLK,			"ENOTBLK",			"Block device required" },				// 15
	{ EBUSY,			"EBUSY",			"Device or resource busy" },			// 16
	{ EEXIST,			"EEXIST",			"File exists" },						// 17
	{ EXDEV,			"EXDEV",			"Cross-device link" },					// 18
	{ ENODEV,			"ENODEV",			"No such device" },						// 19
	{ ENOTDIR,			"ENOTDIR",			"Not a directory" },					// 20
	{ EISDIR,			"EISDIR",			"Is a directory" },						// 21
	{ EINVAL,			"EINVAL",			"Invalid argument" },					// 22
	{ ENFILE,			"ENFILE",			"File table overflow" },				// 23
	{ EMFILE,			"EMFILE",			"Too many open files" },				// 24
	{ ENOTTY,			"ENOTTY",			"Not a typewriter" },					// 25
	{ ETXTBSY,			"ETXTBSY",			"Text file busy" },						// 26
	{ EFBIG,			"EFBIG",			"File too large" },						// 27
	{ ENOSPC,			"ENOSPC",			"No space left on device" },			// 28
	{ ESPIPE,			"ESPIPE",			"Illegal seek" },						// 29
	{ EROFS,			"EROFS",			"Read-only file system" },				// 30
	{ EMLINK,			"EMLINK",			"Too many links" },						// 31
	{ EPIPE,			"EPIPE",			"Broken pipe" },						// 32
	{ EDOM,				"EDOM",				"Math argument out of domain of func" },// 33
	{ ERANGE,			"ERANGE",			"Math result not representable" },		// 34
	{ EDEADLK,			"EDEADLK",			"Resource deadlock would occur" },		// 35
	{ ENAMETOOLONG,		"ENAMETOOLONG",		"File name too long" },					// 36
	{ ENOLCK,			"ENOLCK",			"No record locks available" },			// 37
	{ ENOSYS,			"ENOSYS",			"Function not implemented" },			// 38
	{ ENOTEMPTY,		"ENOTEMPTY",		"Directory not empty" },				// 39
	{ ELOOP,			"ELOOP",			"Too many symbolic links encountered" },// 40
	{ 41,				"ERR41",			"Unknown error 41" },					// 41
	{ ENOMSG,			"ENOMSG",			"No message of desired type" },			// 42
	{ EIDRM,			"EIDRM",			"Identifier removed" },					// 43
	{ ECHRNG,			"ECHRNG",			"Channel number out of range" },		// 44
	{ EL2NSYNC,			"EL2NSYNC",			"Level 2 not synchronized" },			// 45
	{ EL3HLT,			"EL3HLT",			"Level 3 halted" },						// 46
	{ EL3RST,			"EL3RST",			"Level 3 reset" },						// 47
	{ ELNRNG,			"ELNRNG",			"Link number out of range" },			// 48
	{ EUNATCH,			"EUNATCH",			"Protocol driver not attached" },		// 49
	{ ENOCSI,			"ENOCSI",			"No CSI structure available" },			// 50
	{ EL2HLT,			"EL2HLT",			"Level 2 halted" },						// 51
	{ EBADE,			"EBADE",			"Invalid exchange" },					// 52
	{ EBADR,			"EBADR",			"Invalid request descriptor" },			// 53
	{ EXFULL,			"EXFULL",			"Exchange full" },						// 54
	{ ENOANO,			"ENOANO",			"No anode" },							// 55
	{ EBADRQC,			"EBADRQC",			"Invalid request code" },				// 56
	{ EBADSLT,			"EBADSLT",			"Invalid slot" },						// 57
	{ 58,				"ERR58",			"Unknown error 58" },					// 58
	{ EBFONT,			"EBFONT",			"Bad font file format" },				// 59
	{ ENOSTR,			"ENOSTR",			"Device not a stream" },				// 60
	{ ENODATA,			"ENODATA",			"No data available" },					// 61
	{ ETIME,			"ETIME",			"Timer expired" },						// 62
	{ ENOSR,			"ENOSR",			"Out of streams resources" },			// 63
	{ ENONET,			"ENONET",			"Machine is not on the network" },		// 64
	{ ENOPKG,			"ENOPKG",			"Package not installed" },				// 65
	{ EREMOTE,			"EREMOTE",			"Object is remote" },					// 66
	{ ENOLINK,			"ENOLINK",			"Link has been severed" },				// 67
	{ EADV,				"EADV",				"Advertise error" },					// 68
	{ ESRMNT,			"ESRMNT",			"Srmount error" },						// 69
	{ ECOMM,			"ECOMM",			"Communication error on send" },		// 70
	{ EPROTO,			"EPROTO",			"Protocol error" },						// 71
	{ EMULTIHOP,		"EMULTIHOP",		"Multihop attempted" },					// 72
	{ EDOTDOT,			"EDOTDOT",			"RFS specific error" },					// 73
	{ EBADMSG,			"EBADMSG",			"Not a data message" },					// 74
	{ EOVERFLOW,		"EOVERFLOW",		"Value too large for defined data type" },	// 75
	{ ENOTUNIQ,			"ENOTUNIQ",			"Name not unique on network" },			// 76
	{ EBADFD,			"EBADFD",			"File descriptor in bad state" },		// 77
	{ EREMCHG,			"EREMCHG",			"Remote address changed" },				// 78
	{ ELIBACC,			"ELIBACC",			"Can not access a needed shared library" },	// 79
	{ ELIBBAD,			"ELIBBAD",			"Accessing a corrupted shared library" },	// 80
	{ ELIBSCN,			"ELIBSCN",			".lib section in a.out corrupted" },		// 81
	{ ELIBMAX,			"ELIBMAX",			"Attempting to link in too many shared libraries" },// 82
	{ ELIBEXEC,			"ELIBEXEC",			"Cannot exec a shared library directly" },	// 83
	{ EILSEQ,			"EILSEQ",			"Illegal byte sequence" },				// 84
	{ ERESTART,			"ERESTART",			"Interrupted system call should be restarted" },// 85
	{ ESTRPIPE,			"ESTRPIPE",			"Streams pipe error" },					// 86
	{ EUSERS,			"EUSERS",			"Too many users" },						// 87
	{ ENOTSOCK,			"ENOTSOCK",			"Socket operation on non-socket" },		// 88
	{ EDESTADDRREQ,		"EDESTADDRREQ",		"Destination address required" },		// 89
	{ EMSGSIZE,			"EMSGSIZE",			"Message too long" },					// 90
	{ EPROTOTYPE,		"EPROTOTYPE",		"Protocol wrong type for socket" },		// 91
	{ ENOPROTOOPT,		"ENOPROTOOPT",		"Protocol not available" },				// 92
	{ EPROTONOSUPPORT,	"EPROTONOSUPPORT",	"Protocol not supported" },				// 93
	{ ESOCKTNOSUPPORT,	"ESOCKTNOSUPPORT",	"Socket type not supported" },			// 94
	{ EOPNOTSUPP,		"EOPNOTSUPP",		"Operation not supported on transport endpoint" },	// 95
	{ EPFNOSUPPORT,		"EPFNOSUPPORT",		"Protocol family not supported" },		// 96
	{ EAFNOSUPPORT,		"EAFNOSUPPORT",		"Address family not supported by protocol" },	// 97
	{ EADDRINUSE,		"EADDRINUSE",		"Address already in use" },				// 98
	{ EADDRNOTAVAIL,	"EADDRNOTAVAIL",	"Cannot assign requested address" },	// 99
	{ ENETDOWN,			"ENETDOWN",			"Network is down" },					// 100
	{ ENETUNREACH,		"ENETUNREACH",		"Network is unreachable" },				// 101
	{ ENETRESET,		"ENETRESET",		"Network dropped connection because of reset" },// 102
	{ ECONNABORTED,		"ECONNABORTED",		"Software caused connection abort" },	// 103
	{ ECONNRESET,		"ECONNRESET",		"Connection reset by peer" },			// 104
	{ ENOBUFS,			"ENOBUFS",			"No buffer space available" },			// 105
	{ EISCONN,			"EISCONN",			"Transport endpoint is already connected" },// 106
	{ ENOTCONN,			"ENOTCONN",			"Transport endpoint is not connected" },	// 107
	{ ESHUTDOWN,		"ESHUTDOWN",		"Cannot send after transport endpoint shutdown" },	// 108
	{ ETOOMANYREFS,		"ETOOMANYREFS",		"Too many references: cannot splice" },	// 109
	{ ETIMEDOUT,		"ETIMEDOUT",		"Connection timed out" },				// 110
	{ ECONNREFUSED,		"ECONNREFUSED",		"Connection refused" },					// 111
	{ EHOSTDOWN,		"EHOSTDOWN",		"Host is down" },						// 112
	{ EHOSTUNREACH,		"EHOSTUNREACH",		"No route to host" },					// 113
	{ EALREADY,			"EALREADY",			"Operation already in progress" },		// 114
	{ EINPROGRESS,		"EINPROGRESS",		"Operation now in progress" },			// 115
	{ ESTALE,			"ESTALE",			"Stale NFS file handle" },				// 116
	{ EUCLEAN,			"EUCLEAN",			"Structure needs cleaning" },			// 117
	{ ENOTNAM,			"ENOTNAM",			"Not a XENIX named type file" },		// 118
	{ ENAVAIL,			"ENAVAIL",			"No XENIX semaphores available" },		// 119
	{ EISNAM,			"EISNAM",			"Is a named type file" },				// 120
	{ EREMOTEIO,		"EREMOTEIO",		"Remote I/O error" },					// 121
	{ EDQUOT,			"EDQUOT",			"Quota exceeded" },						// 122
	{ ENOMEDIUM,		"ENOMEDIUM",		"No medium found" },					// 123
	{ EMEDIUMTYPE,		"EMEDIUMTYPE",		"Wrong medium type" },					// 124
	{ ECANCELED,		"ECANCELED",		"Operation canceled" },					// 125
	{ EERRNOOUTRNG,		"EERRNOOUTRNG",		"errno out of range" }					// end of list
#else
#	define EERRNOOUTRNG 1
	{ 0,				"EZERO",			"Not an error" },						// 0
	{ EERRNOOUTRNG,		"EERRNOOUTRNG",		"errno out of range" }					// end of list
#endif
};



/*****************************************************************************
* *** errno_name ***
*
*  DESCRIPTION:
*	Returns a string representation of the errno.
*	Multi-thread safe.
*****************************************************************************/
const char* errno_name(int code)
{
	if (code < EERRNOOUTRNG && code >= 0) { return errno_lookup_tbl[code].name; }
	return errno_lookup_tbl[EERRNOOUTRNG].name;
}



#ifdef MODULE_TEST
#include <iostream>
using namespace std;

int main(int, char**)
{
	for (int i = 0; i < EERRNOOUTRNG; ++i)
	{
		const char* name = errno_name(i);
		int number = errno_number(name);
		if (i != number)
		{	cout << "Table error: lookup failed for errno " << i << ": " << name << ": \"" << errno_text(i) << "\"\n";
			return -1;
		}
		cout << "errno = " << i << ": " << name << ": \"" << errno_text(i) << "\"\n";
	}
	return 0;
}
#endif // MODULE_TEST


