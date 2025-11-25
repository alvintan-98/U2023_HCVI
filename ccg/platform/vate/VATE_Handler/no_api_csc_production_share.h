/* File: csc_production_share.h

Created: December 2, 2008

Version: CURI 1.8 Compatibility Header

Description:

*/
#ifndef CSC_PRODUCTION_SHARE


// Use this flag to test code against non-compatibilty mode.
// Below is a second flag to disable canned laser trim function compatibility modes.

#ifndef DISABLE_CSC_PRODUCTION_SHARE_COMPATIBILITY


typedef enum {
	INTERFACE_CLEAR = 1,	/* send a clear signal to the interface */
	//	CONFIG_BOARD = 2,		/* do whatever it takes to get the board in the computer working */
	//	CONFIG_DEVICE = 3,		/* some boards support more than one device sometimes referred to as a port, that needs to be configured */
	//	READHARD = 4,			/* READ several times in a row based on the POLL_RATE until it abandons looking for data after POLL_END as maximum duration*/
	//	READSOFT = 5,			/* READ with no timeout which can be used to check the state of the interface */
	//	SERIAL_POLL = 6,		/* on IEEE488, read the data bits on a parallel bus */
	//	SET_TIMEOUT = 7,		/* on IEEE488, there is a separate timeout. This transaction changes the default */
	//	TRANS_STATUS = 8,		/* if there are transaction bits, show what they are */
	//	WAIT_SRQ = 9,			/* not really meaningful, there is always some action like READ or SERIAL_POLL on SRQ */
	//	SERIAL_POLL_WAIT_SRQ = 10, /* on IEEE488 only, read the data bus and if zero, wait for the SRQ wire */
	WRITE = 11,				/* place character data on the interface */
	WRITEREAD = 12,			/* do a WRITE followed by a READ - some refer to this as a query */
	//	WRITEPOLLHARD = 13,		/* on IEEE488, WRITE to the bus and then wait for */
	//	WRITEWAITSRQ = 14,		/* on IEEE488, write to the bus and wait for the SRQ wire */
	READ = 15,				/* this reads waits for the POLL_RATE before abandoning looking for data */
	//	READ_WAIT_SRQ = 16,		/* on IEEE488, wait for the SRQ wire before doing a READ */
	SERIAL_POLL_SOFT = 17,	/* on IEEE488, check if the SRQ wire is set before doing a SERIAL_POLL */
	SERIAL_POLL_HARD = 18,	/* on IEEE488, do a SERIAL_POLL regardless of the SRQ wire state */
	//	WRITEFORCE = 19,		/* most writes will not write if the interface is showing busy - this writes anyway */
	UNDEFINED_TRANSACTION = 0 // Let enum take care of this...
} SITE_TRANSACTION;

typedef enum {
	SITE_SILENT = 0,	/* say nothing except the production environment version number */
	SITE_BRIEF = 1,		/* show no dots indicating the tester is waiting on the robot, but all the other messages */
	SITE_EFFICIENT = 2,	/* suppress zero values and missing values */
	SITE_NORMAL = 3,	/* what would print when not silent and give a reasonable but small number of messages */
	SITE_INTERMEDIATE = 4,	/* timing statistics and status message often showing equipment states */
	SITE_VERBOSE = 5,	/* everything that can possibly be provided on the equipment state */
	SITE_PROTOCOL_TRACE = 6,	/* just display protocol commands presented on cables like ETHERNET or IEEE488 or RS232 */
	SITE_TRACE = 7,		/* many procedures have entry and leaving messages */
	SITE_DEBUG = 8,		/* The user proc sets this level of debug and it shows everything */
	SITE_VERBOSE_DEBUG = 9	/* command line set printing hook_data/transfer_site_data at Device_End */
} SITE_VERBOSITY;

typedef enum {
	SITE_FALSE = 0,
	SITE_TRUE = 1,
	SITE_NOT_SET = 2
} SITE_BOOLEAN;

typedef enum {
/* used in PresentMessage as a type */
	UNDEFINED_MESSAGE = 0,
	CATASTROPHIC_MESSAGE = 1,	/* these are unrecoverable and send the tester to stop after alerting with pop-up */
	ERROR_MESSAGE = 2,		/* there is something wrong but tester will try and continue after alerting with pop-up */
	WARNING_MESSAGE = 3,		/* informative message but something the tester has a prescribed continuation path pop-up on VATE, not on KALOS */
	STATUS_MESSAGE = 4,		/* informative user message normally reporting some test or equipment state */
	LAST_MESSAGE = 5
} SITE_MESSAGES;

#ifdef _PRODUCTION_SHARE_CPP_
#define COMPAT_PROD_SHARE_API extern __declspec(dllexport)
#define COMPAT_PROD_SHARE_CLASS __declspec(dllexport)
#define COMPAT_PROD_SHARE_DATA __declspec(dllexport)
#else
#define COMPAT_PROD_SHARE_API extern __declspec(dllimport) 
#define COMPAT_PROD_SHARE_CLASS __declspec(dllimport) 
#define COMPAT_PROD_SHARE_DATA __declspec(dllimport) extern
#endif

#ifndef CSC_PROD_SHARE_COMPAT_MAX_STR
#define CSC_PROD_SHARE_COMPAT_MAX_STR 2096
#endif
typedef unsigned short SITE_SITE;
typedef struct site_xy {
	int             x_value;
	int             y_value;
}               SITE_XY;



COMPAT_PROD_SHARE_DATA char InterfaceReadBuf[CSC_PROD_SHARE_COMPAT_MAX_STR];
COMPAT_PROD_SHARE_DATA unsigned char SrqByte;


COMPAT_PROD_SHARE_API int            analog_trim(char *trim_name, int cut_number, SITE_SITE which_site, 
												 float energy, int q_rate, float bite_size, float trim_length,
												 float trim_angle, SITE_BOOLEAN retrim,	unsigned long pulse_count,
												 unsigned long pulse_look_duration,
												 SITE_BOOLEAN (*measure_function) (char *measure_parameters),
												 char *measure_arguments
												 );

COMPAT_PROD_SHARE_API int            check_cut_complete(SITE_BOOLEAN fast_check);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   get_scribe(char *p_fabwf_id);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   get_temperature(SITE_SITE which_site, char *p_test_cod, char *p_tst_temp);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   laser_align(void);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   laser_die_prep(void);
COMPAT_PROD_SHARE_API int            laser_cut(char *trim_name, int which_cut, SITE_SITE which_site, float energy, int q_rate, float bite_size, SITE_BOOLEAN recut);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   laser_focus(void);
COMPAT_PROD_SHARE_API int            laser_power(void);
COMPAT_PROD_SHARE_API int            link_trim(char *trim_name, SITE_SITE which_site, float energy, int q_rate, float bite_size, SITE_BOOLEAN retrim);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   pause_equip(void);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   set_temperature(char *p_test_cod);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   set_xy(SITE_XY xy_coord);
COMPAT_PROD_SHARE_API int            stop_analog_trim(SITE_BOOLEAN fast_check);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   PresentMessage(SITE_MESSAGES message_type, char *scratch_buff, unsigned int *p_physical_status, SITE_VERBOSITY screen_verbosity);
COMPAT_PROD_SHARE_API SITE_BOOLEAN   interface_transaction(SITE_TRANSACTION which_trans, char *strptr, SITE_VERBOSITY screen_verbosity);



#endif // DISABLE_CSC_PRODUCTION_SHARE_COMPATIBILITY

#define CSC_PRODUCTION_SHARE
#endif // CSC_PRODUCTION_SHARE
