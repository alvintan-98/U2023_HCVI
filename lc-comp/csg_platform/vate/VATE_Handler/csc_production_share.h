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
COMPAT_PROD_SHARE_API SITE_BOOLEAN   get_stdf(void);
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


#ifdef _PRODUCTION_SHARE_CPP_
int analog_trim(char *trim_name, int cut_number, SITE_SITE which_site, 
				float energy, int q_rate, float bite_size, float trim_length,
				float trim_angle, SITE_BOOLEAN retrim,	unsigned long pulse_count,
				unsigned long pulse_look_duration,
				SITE_BOOLEAN (*measure_function) (char *measure_parameters),
				char *measure_arguments
				)
{
	if (NULL == trim_name) return 0;

	std::string l_id("");
	if (NULL != trim_name) l_id = trim_name;
	isg::platform_interface::production::CTrimParameters lTrimParams(l_id, (isg::platform_interface::production::CTrimParameters::COMPAT_PASS_FUNCTION_FOR_LASER) measure_function,
                                                                     (long) which_site,
                                                                     (double)energy,
                                                                     (long) q_rate,
                                                                     (double) bite_size,
																	 (SITE_TRUE == retrim ? true : false));

    lTrimParams.cut_id((long) cut_number);
    lTrimParams.trimLength((double) trim_length);
    lTrimParams.trimAngle((double) trim_angle);
    lTrimParams.pulseCount(pulse_count);
    lTrimParams.pulseDuration(pulse_look_duration);
    lTrimParams.callbackArgs(measure_arguments);


	bool ok = getProduction().laser().analog_trim(lTrimParams);

	return (ok ? 1 : 0);
}

int check_cut_complete(SITE_BOOLEAN fast_check)
{
	bool ok = getProduction().laser().checkComplete("", (fast_check ? true : false));
	return (ok ? 1 : 0);
}

SITE_BOOLEAN   get_scribe(char *p_fabwf_id)
{
	const std::string& lID = getProduction().robot().get("Lot ID");
	memcpy(p_fabwf_id, lID.c_str(), lID.length());

	return SITE_TRUE;
}

SITE_BOOLEAN   get_stdf(void)
{
	unsigned int ps = 0;
	PresentMessage(CATASTROPHIC_MESSAGE, "get_stdf() function not suppoted in this release", &ps, SITE_NORMAL);

	return SITE_FALSE;
}

SITE_BOOLEAN   get_temperature(SITE_SITE which_site, char *p_test_cod, char *p_tst_temp)
{
	const std::string& tc = getProduction().stdf().mir().test_cod();
	const std::string& tt = getProduction().stdf().mir().tst_temp();
	memcpy(p_test_cod, tc.c_str(), tc.length());
	memcpy(p_tst_temp, tt.c_str(), tt.length());
	return SITE_TRUE;
}

SITE_BOOLEAN laser_align(void)
{
	bool ok = getProduction().laser().align();
	return (ok ? SITE_TRUE : SITE_FALSE);
}

SITE_BOOLEAN   laser_die_prep(void)
{
	bool ok = getProduction().laser().diePrep();
	return (ok ? SITE_TRUE : SITE_FALSE);
}

int laser_cut(char *trim_name, int which_cut, SITE_SITE which_site, float energy, int q_rate, float bite_size, SITE_BOOLEAN recut)
{
	if (NULL == trim_name) return false;
	std::string l_id("");
	if (NULL != trim_name) l_id = trim_name;

	isg::platform_interface::production::CTrimParameters lTrimParams(l_id,
                                                                     (long) which_site,
                                                                     (double)energy,
                                                                     (long) q_rate,
                                                                     (double) bite_size,
																	 (SITE_TRUE == recut ? true : false));

	bool ok = getProduction().laser().cut(lTrimParams);
	return (ok ? 1 : 0);
}

SITE_BOOLEAN laser_focus(void)
{
	bool ok = getProduction().laser().focus();
	return (ok ? SITE_TRUE : SITE_FALSE);
}

int laser_power(void)
{
	bool ok = getProduction().laser().power();
	return (ok ? 1 : 0);
}

int link_trim(char *trim_name, SITE_SITE which_site, float energy, int q_rate, float bite_size, SITE_BOOLEAN retrim)
{
	if (NULL == trim_name) return false;

	std::string l_id("");
	if (NULL != trim_name) l_id = trim_name;

	isg::platform_interface::production::CTrimParameters lTrimParams(l_id,
                                                                     (long) which_site,
                                                                     (double)energy,
                                                                     (long) q_rate,
                                                                     (double) bite_size,
																	 (SITE_TRUE == retrim ? true : false));

	bool ok = getProduction().laser().link_trim(lTrimParams);
	return (ok ? 1 : 0);
}

SITE_BOOLEAN   pause_equip(void)
{
	getProduction().robot().invokeCommand("suspend", false);
	return (!getProduction().error() ? SITE_TRUE : SITE_FALSE);
}

SITE_BOOLEAN   set_temperature(char *p_test_cod)
{

	getProduction().stdf().mir().test_cod(p_test_cod);

	return SITE_TRUE;
}

SITE_BOOLEAN   set_xy(SITE_XY xy_coord)
{
	bool ok = getProduction().robot().indexTo((long) xy_coord.x_value, (long) xy_coord.y_value);
	return (ok ? SITE_TRUE : SITE_FALSE);
}

int stop_analog_trim(SITE_BOOLEAN fast_check)
{
	bool ok = getProduction().laser().stop("", (fast_check ? true : false));
	return (ok ? 1 : 0);
}


SITE_BOOLEAN interface_transaction(SITE_TRANSACTION which_trans, char *strptr, SITE_VERBOSITY screen_verbosity)
{
	memset(InterfaceReadBuf, 0, sizeof(InterfaceReadBuf));
	SrqByte = 0x00;

	std::string l_cmd = getProduction().robot().get("Current Equipment");
	l_cmd += ":";
	l_cmd += getProduction().robot().get("Communications Interface");
	std::string l_param("");

	bool l_doCmd = false;

	switch (which_trans) {
		case INTERFACE_CLEAR:
			l_cmd += ":Purge";
			l_doCmd = true;
			break;
		case SERIAL_POLL_HARD:
			l_cmd += ":Direct";
			l_param = "DIRECT_RSP";
			l_doCmd = true;
			break;
		case SERIAL_POLL_SOFT:
			l_cmd += ":Direct";
			l_param = "SERIAL_POLL";
			l_doCmd = true;
			break;
		case READ:
			l_cmd += ":Read";
			l_doCmd = true;
			break;
		case WRITE:
		case WRITEREAD:
			l_param = strptr;
			{ // In case the user added termination, remove now.
				size_t loc = l_param.find_first_of("\r\n");
				if (loc != std::string::npos) l_param[loc] = '\0';
			}
			if (WRITE == which_trans) l_cmd += ":Write";
			else                      l_cmd += ":Query";
			l_doCmd = true;
			break;
		default:
			return SITE_FALSE;
	}

	if (l_doCmd) {
		if (l_param.length() > 0) getProduction().robot().invokeCommand(l_cmd, l_param);
		else getProduction().robot().invokeCommand(l_cmd);
		// Put the result into the common char buffer.
		const std::string& reply =  getProduction().robot().get(l_cmd);
		if (reply.length() > 0) {
			if (reply.length() < CSC_PROD_SHARE_COMPAT_MAX_STR) memcpy(InterfaceReadBuf, reply.c_str(), reply.length());
			else { // Should not get here, however lets make it sane.
				memcpy(InterfaceReadBuf, reply.c_str(), (CSC_PROD_SHARE_COMPAT_MAX_STR-1));
				InterfaceReadBuf[(CSC_PROD_SHARE_COMPAT_MAX_STR-1)] = '\0';
			}
			if ((SERIAL_POLL_SOFT == which_trans) || (SERIAL_POLL_HARD == which_trans)) SrqByte = (unsigned char) InterfaceReadBuf[0];
		}
	}

	return SITE_TRUE;
}


SITE_BOOLEAN PresentMessage(SITE_MESSAGES message_type, char *message_buff, unsigned int *p_physical_status, SITE_VERBOSITY screen_verbosity)
{
	if (NULL == message_buff) return SITE_FALSE;

	char l_headerChar = '\0';
	std::string l_message(message_buff);
	std::string l_infoMessage("");
	bool l_showDialog = true;
	bool l_stopProduction = false;

	if (STATUS_MESSAGE == message_type) {
		l_message += " [S]";
		l_showDialog = false;
	}
	else {
		switch (message_type) {
			case CATASTROPHIC_MESSAGE:
				l_infoMessage = "ALERT!!!!! Tester Stop requested";
				l_headerChar = '#';
				l_stopProduction = true;
				break;
			case ERROR_MESSAGE:
				l_infoMessage = "Error!!!! Attempting to continue";
				l_headerChar = '*';
				break;
			case WARNING_MESSAGE:
				if (screen_verbosity >= SITE_BRIEF) {
					l_infoMessage = "Warning!! Attempting to continue";
					l_headerChar = '+';
				}
				break;
		};
	}
	bool ok = getProduction().process_user_message(l_headerChar, l_infoMessage, l_message, l_showDialog, std::cerr,  l_stopProduction); /* this produces the salmon error message box on the VATE GUI */
	return (ok ? SITE_TRUE : SITE_FALSE);
}

#endif // _PRODUCTION_SHARE_CPP_

#endif // DISABLE_CSC_PRODUCTION_SHARE_COMPATIBILITY

#define CSC_PRODUCTION_SHARE
#endif // CSC_PRODUCTION_SHARE
