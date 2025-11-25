// EG_40xx.cpp : Defines the initialization routines for the DLL.
//

#ifdef KALOS_KPH_MODE


#define _ENABLE_DIRECT_GPIB_SUPPORT_
#include <kph.h>
#define SRQ_VALID   0x40



DEV_EVENT eg_check_ts(int numDuts, int *activeDuts);

int eg_parse_position(char *xyStr);
int eg_parse_onWafer(int numDuts, int *activeSites, char *onWaf);

int eg_GetCurrentWafer(void);
char *eg_GetCurrentWaferID(char *buf);
void eg_clearGPIB_buffer(void);

int egRead(char *buf, int bufLen);
int egWrite(char *cmd);
int egQuery(char *cmd, char *reply, int len);

static bool checkAfterInit = false;
static bool eg2001Mode = false;
static bool m_needFullClear = true;
static bool m_useR9 = false;
static bool m_binHardBin = true;
std::string m_buffered_ts("");


#else // (!defined(CMOS_CURI_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>
#include <iostream>

#define kph_initialize    theHandler::kph_init
#define kph_start         theHandler::kph_go
#define kph_DevReady      theHandler::kph_isReady
#define kph_SendBinInfo   theHandler::kph_binOut

#define eg_check_ts       theHandler::h_parse_ts
#define eg_parse_position theHandler::h_parse_position
#define eg_parse_onWafer  theHandler::h_parse_onWafer

// Must add these to the callbacks.
#define eg_GetCurrentWafer    theHandler::GetCurrentWaferNumber
#define eg_GetCurrentWaferID    theHandler::GetCurrentWaferID
#define full_eg_clearGPIB_buffer    theHandler::h_clearBuf
#define eg_clearGPIB_buffer   theHandler::h_clearBuf2
#define egWrite			  theHandler::localWrite
#define egRead			  theHandler::localRead
#define egQuery			  theHandler::localQuery

// The following functions are made no-ops and will be handled in configuration settings.
#define  eg_configGpib    0

#define ia_set_if_config_func(a) {}
#define ia_set_GetCurrentWafer_func(a) {}
#define ia_set_GetCurrentWaferID_func(a) {}


class theHandler : public kph_helper {
	char m_idBuffer[1024];
	std::string m_lotID;
	long m_waferNumber;
	bool m_haveWaferNumber;
	bool m_isEow;
	bool eg2001Mode;
	bool checkAfterInit;
	bool m_needFullClear;
	bool m_useR9;
	std::string m_buffered_ts;
	bool m_binHardBin;

	std::string& ph_set_lotName(char *lotID) { m_lotID = lotID; return m_lotID; }
	bool ph_EOW(void) {return m_isEow; }

	DEV_EVENT h_parse_ts(int numDuts, int *activeDuts);
	int h_parse_position(char *xyStr);
	int h_parse_onWafer(int numDuts, int *activeSites, char *onWaf);

public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev)
	{ 
	        m_buffered_ts = "";
		m_idBuffer[0] = '\0'; 
		m_isEow = false;
		m_lotID = "UnknownLot";
		eg2001Mode = false;
		checkAfterInit = false;
		m_waferNumber = 0;
		m_haveWaferNumber = false;
		m_needFullClear = true;
		m_useR9 = false;
		m_binHardBin = true;
	}

	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

	int GetCurrentWaferNumber(void);
	char *GetCurrentWaferID(char *buf);

	//    int connectDevice(void);
	//    int disconnectDevice(void);

	void h_clearBuf(void);
	void h_clearBuf2(void);

	int localWrite(char *cmd);
	int localRead(char *buf, int bufLen);
	int localQuery(char *cmd, char *reply, int len);

	// bool getFirstSiteCoOrdinates(long& x, long& y, long& z);

	bool onLotStart(std::string& lotID, long& lotNumber) {
		std::string reply("");
		ctrl().curiQuery("?W2", m_lotID);
		if (m_lotID.length() < 1) m_lotID = lotID;
		else lotID = m_lotID;
		ctrl().curiQuery("?W3", reply);
		if (1 == sscanf(reply.c_str(), "%ld", &m_waferNumber)) {
			lotNumber = m_waferNumber;
			m_haveWaferNumber = true;
		}
		else m_waferNumber = lotNumber;

		// Lets grab the device ID for the moment, will deal with the logic
		// later.
		reply = "";
		ctrl().curiQuery("?W1", reply);
		if (reply.length() > 0) ctrl().setS("Device ID", reply);

		reply = "";
		ctrl().curiQuery("?W0", reply);
		if (reply.length() > 0) ctrl().setS("Wafer Scribe", reply);

		// Lets ask for the temperature and see what happens.
		bool l_scanTemp = false;
		ctrl().getB("Scan Temperature", l_scanTemp);
		if (l_scanTemp) {
			char buffer[256];
			memset(buffer, 0, sizeof(buffer));
			reply = "";
			ctrl().curiQuery("?A0", reply);
			if (reply.length() > 0) {
				ctrl().setS("Equipment Temperature", reply.substr(2, std::string::npos));
			}

			reply = "";
			ctrl().curiQuery("?A1", reply);
			std::string tStr("");
			if (reply.length() > 0) {
				ctrl().setS("Equipment Setpoint Temperature", reply.substr(2, std::string::npos));
			}

			reply = "";
			ctrl().curiQuery("*?A", reply);
			if (reply.length() > 0) {
				ctrl().setS("Equipment Setpoint Reached", reply.substr(2, std::string::npos));
			}

		}
		l_scanTemp = false;
		ctrl().getB("Scan Z OverDrive", l_scanTemp);
		if (l_scanTemp) {
			reply = "";
			ctrl().curiQuery("?SP5", reply);
			if (reply.length() > 0) {
				ctrl().setS("Equipment Z OverDrive", reply.substr(4, std::string::npos));
			}
		}

		// Bypassing parsing functions on CURI driver and using
		// ?w[n] command instead.
		//		GetCurrentWaferID(m_idBuffer);
		//		lotNumber = GetCurrentWaferNumber();
		return true;
	}

	bool onMapStart(std::string& mapID, long& mapNumber) {
		if (m_haveWaferNumber) {
			char buffer[256];
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%ld", m_waferNumber);
			m_haveWaferNumber = false; // Only set to true in lot start.
			mapNumber = m_waferNumber;
			mapID = buffer;
		}
		else {
			std::string reply("");
			ctrl().curiQuery("?W3", reply);
			if (1 == sscanf(reply.c_str(), "%ld", &m_waferNumber)) {
				mapNumber = m_waferNumber;
				mapID = reply;
			}
			else return false;
		}
		//		mapID = GetCurrentWaferID(m_idBuffer);
		//		mapNumber = GetCurrentWaferNumber();
		m_isEow = false;
		return true;
	}
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "EG_Series", "5.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
	if (NULL == thisRobot) return false;
	delete (theHandler *) thisRobot;
	return true;
}



#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define BUF_SIZE	2048


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void full_eg_clearGPIB_buffer(void)
{
	if (!m_needFullClear) return;

	char buf[1024];
	int bufLen = 1024;
	int len = 0;

	m_buffered_ts = "";
	// Not sure if this is due to EG20xx command set or Serial, review later.
	if (!eg2001Mode) egWrite("CE");

	do { len = phRead(buf, bufLen); } while (len > 0);

	eg_clearGPIB_buffer();

	m_needFullClear = false;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void eg_clearGPIB_buffer(void)
{
#ifdef KALOS_KPH_MODE
	static int spoll;
	static char buf[BUF_SIZE];

	spoll = ph_directRSP();

	while ((spoll & SRQ_VALID) == SRQ_VALID) {
		phRead(buf, BUF_SIZE);
		spoll = ph_directRSP();
	}
#else
	ctrl().clearAllComms();
#endif
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
int egWrite(char *cmd)
{

	//    eg_clearGPIB_buffer();

	return (phWrite(cmd));
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int egQuery(char *cmd, char *reply, int len)
{

	//    eg_clearGPIB_buffer();
	//
	return (phQuery(cmd, reply, len));
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int egRead(char *buf, int bufLen)
{
#ifdef KALOS_KPH_MODE
	int len;

	// Need to make this check for timeouts better, here we are just returning

	if (ph_gpibReady() == FALSE) return -1;

	if ((ph_directRSP() & SRQ_VALID) == SRQ_VALID) {
		if ((len = phRead(buf, bufLen)) < 0) return -1;
	}
	else return -1;

	return len;
#else
	int len = phRead(buf, bufLen);
	return (len > 0 ? len : -1);
#endif
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
#ifdef KALOS_KPH_MODE

int eg_configGpib(void)
{
	// Need to have these as kpi settings 
	ph_gpibConfig(IbcTMO, T10s);	  // timeout
	ph_gpibConfig(IbcSPollTime, T10s);	  // timeout
#if 0 // Should be all setup internally now.
	ph_gpibConfig(4, 1);	  // no EOT on writes
	ph_gpibConfig(6, 0);	  // no parallel poll
	ph_gpibConfig(12, 1);	  // EOS detection disabled
	ph_gpibConfig(13, 0);	  // no EOI with EOS
	ph_gpibConfig(15, 0xA);   // EOS char = LF
	ph_gpibConfig(19, 0);	  // gpibRead byte swapping disabled      
	ph_gpibConfig(20, 0);	  // ibwrt byte swapping disabled
	ph_gpibConfig(24, 4);	  // serial poll timeout 300 us
#endif


	return K_OKAY;
}

#endif

kph_return kph_initialize(void)
{
	m_buffered_ts = "";
	ia_set_if_config_func(eg_configGpib); // Should be taken care if by kph.dll now
	ia_set_GetCurrentWafer_func(eg_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(eg_GetCurrentWaferID);
	full_eg_clearGPIB_buffer();

	return 1;
}


kph_return kph_start(void)
{
	char buf[BUF_SIZE], *p1, *p2;
	int locCode;
	// Determine what type of EG we are talking to?
	//	Known responses from ID string:
	//	"2001X" EG2001 mode = true
	//	"3001X" EG2001 mode = true
	//	"4080x"	EG2001 mode = false
	//	"4090x"	EG2001 mode = false
	//	"----x"	(EG4200) EG2001 mode = false


	if (ph_get_kpi_string("BIN_TYPE", buf)) {
		if (_STRNICMP_("SOFT", buf) == 0) m_binHardBin = false;
		else m_binHardBin = true;
	}

	if (ph_get_kpi_string("EG_SW_MODE", buf)) {
		eg2001Mode = false;
		// Compare the first 3 characters, forget about the rest
		if (_STRNICMP_(buf, "eg20") == 0) eg2001Mode = true;
		if (_STRNICMP_(buf, "eg30") == 0) eg2001Mode = true;
	}
	else { // Backward compatability with old method.
		if (buf[0] == '2')      eg2001Mode = true;
		else if (buf[0] == '3') eg2001Mode = true;
		else        			eg2001Mode = false;
	}


	//if (egWrite("CE") < 0) return false;

	// Do a read, this will allow us to check if something caused an "MF" responce or
	// if we have a TF/TS command (going from runtime 7 to 4 can cause the ?R9 responce to be lost.

	bool l_startAllowed = false;

	m_buffered_ts = "";
	int len = 0;
	do { 
		len = phRead(buf, BUF_SIZE);
		if (len) {
			if      (_STRNICMP_("MF", buf) == 0) return false; // come back around.
			else if (_STRNICMP_("PC", buf) == 0) return false; // come back around.
			else if (_STRNICMP_("BA", buf) == 0) {
				l_startAllowed = true;
				m_buffered_ts = ""; // TS must come after BA command.
			}
			else if (_STRNICMP_("T", buf) == 0) {
				l_startAllowed = true; // TF/TA/TS etc.
				m_buffered_ts = buf;
			}
		}
	} while (len > 0);


	if ((!l_startAllowed) && (!eg2001Mode && ph_get_kpi_string("Check Runtime Code in Init", buf))) {
		if ((_STRNICMP_("TRUE", buf) == 0) || (_STRNICMP_("YES", buf) == 0) || (_STRNICMP_("1", buf) == 0)) {
			m_useR9 = false;
			if (ph_get_kpi_string("Use ?R9 for runtime check", buf)) {
				if ((_STRNICMP_("TRUE", buf) == 0) || (_STRNICMP_("YES", buf) == 0) || (_STRNICMP_("1", buf) == 0)) m_useR9 = true;
			}
			int runCode = 0, subCode = 0, onWaf = 0;

			if (!m_useR9) {
				if (egQuery("?R", buf, BUF_SIZE) < 0) return false;
				if ((_STRNICMP_("MF", buf) == 0) || (_STRNICMP_("MC", buf) == 0)) return false;
				if (3 == sscanf(buf, "C%dS%dF%*dR%*dW%dP%*dE%*dA%*d", &runCode, &subCode, &onWaf)) {
					if ((runCode != 4) && (runCode != 3)) return false; // Cancle init if not in aoto-probe or probe single wafer.
				}
				else return false; // Need scan to work for this check.
			}
			else { // ?R9
				if (egQuery("?R9", buf, BUF_SIZE) < 0) return false;
				if ((_STRNICMP_("MF", buf) == 0) || (_STRNICMP_("MC", buf) == 0)) return false;
				if (1 == sscanf(buf, "C%d", &runCode)) {
					if ((runCode != 4) && (runCode != 3)) return false; // Cancle init if not in aoto-probe or probe single wafer.
				}
				else return false; // Need scan to work for this check.
			}
		}
	}



	if (phQuery("ID", buf, BUF_SIZE) < 1) return false;

	// They do not honor the ID Command at all.
	bool l_seCheck = false;
	if (_STRNICMP_("<Unknown>", buf) == 0) l_seCheck = true; // SE Probe replies with this when not ready.

	ph_set_model(buf);
	ph_set_handler_id(buf);

	/* enable response messages:
	*  TEST START
	*  PATTERN COMPLETE
	*  ENHANCED TS
	*/


	if (egWrite("SM15M0000101000010") < 0) return false;


	/* setup to include XY coordinates with TEST START */
	bool ok = true;
	if (eg2001Mode) { if (egWrite("WM1") < 0) ok = false; } 
	else { if (egWrite("WME1") < 0) ok = false; }

	if (!ok) return false;



	/* Disable Untested Die Reporting */
	if (egWrite("SM57U0") < 0) return false;

	/* Disable Cassette Begin/End Reporting */
	if (egWrite("SM67C0") < 0) return false;

	/* Disable wafer begin Reporting */
	if (egWrite("SM78W0D0") < 0) return false;



	int numDuts = 0;
	if (!eg2001Mode) {

		/* send out a request, wait for answer */
		memset(buf, 0, BUF_SIZE);
		if (egQuery("$?PCOF", buf, BUF_SIZE) < 0) { // If failed, set to single site, 
			// later code in using ?L command
			numDuts = 1; // Need to set this as it is a function parameter.
			ph_make_offset_table(numDuts); // Single site testing.
			std::cout << "ERROR READ" << std::endl;
		}
		else { // $?PCOF returned valid data, so parse.
			// Check if probecard configuration needs to be validated.
			char myStr[256];
			if (ph_get_kpi_string("EG_PROBECARD_VERIFY", myStr) == true) {
				if (_STRNICMP_("true", myStr) == 0) {
					if (ph_get_kpi_string("EG_PROBECARD_STR", myStr) != true) {
						// Error: should have been defined!!!
						// MessageBox(NULL, "EG_PROBECARD_STR not defined in kalos_production.ini file.", "EG", MB_OK);
						return 0;
					} else if (_STRNICMP_(myStr, buf) != 0) {
						// Error: Configuration mismatch
						// MessageBox(NULL, "Probecard configuration mismatch.", "EG", MB_OK);
						return 0;
					}
				}
			}

			//			if (l_seCheck && ((strlen(buf) == 0) || (_STRNICMP_("N0", buf) == 0))) return false;
			ph_init_offset_table(1);
			if (strlen(buf) < 2) return false;
			p1 = buf;
			p2 = strchr(p1, 'X');
			if (p2 != NULL) {
				*p2 = '\0';


				sscanf(p1, "N%d", &numDuts);

				p1 = p2;
				p1++;
				p2 = strchr(p1, 'X');
				if (p2 != NULL) *p2 = '\0';

				ph_init_offset_table(numDuts);

				int i, x, y;

				for (i = 0; i < numDuts; i++) {
					sscanf(p1, "%dY%d", &x, &y);

					ph_set_xy_offset(i, x, y);

					if (p2 != NULL) {
						p1 = p2;
						p1++;
						p2 = strchr(p1, 'X');
					}
					if (p2 != NULL) *p2 = '\0';
				}
			}
		}
	} else {
		// Determine number of sites
		if (egQuery("?L", buf, BUF_SIZE) < 0)
			return false;
		locCode = atoi(&buf[1]);
		if (locCode == 0) {
			// LocCode = 0 : single site
			numDuts = 1;
			ph_make_offset_table(1); // single site
		}
		else if (locCode < 9) {
			// LocCode 1 - 8 : dual site
			numDuts = 2;
			//ph_make_offset_table(2, 0, +1); // Vertical from left
			ph_make_offset_table(2, +1, 0); // Horizontal from left
		}
		else {
			// LocCode 9 - 10 : quad site
			numDuts = 4;
			//ph_make_offset_table(4, 0, +1, 0, +2, 0, +3); // Vertical from left
			ph_make_offset_table(4, +1, 0, +2, 0, +3, 0); // Horizontal from left
		}
		ph_set_origin(ORIGIN_BOTTOM_RIGHT);
		ph_set_waferFlat(FLAT_UNDEFINED);
		ph_set_waferSize(WAFER_SIZE_UNDEFINED);
	}

	int val = 0;


	if (!eg2001Mode) {
		if (egQuery("?SM11", buf, BUF_SIZE) < 0) {
			return false;
		}

		sscanf(buf, "SM11Q%d", &val);

		switch (val) {
case 3: ph_set_origin(ORIGIN_BOTTOM_LEFT);
	break;
case 2: ph_set_origin(ORIGIN_BOTTOM_RIGHT);
	break;
case 1: ph_set_origin(ORIGIN_TOP_LEFT);
	break;
case 4: ph_set_origin(ORIGIN_TOP_RIGHT);
	break;
default: ph_set_origin(ORIGIN_BOTTOM_RIGHT);
		}

		if (egQuery("?SM3", buf, BUF_SIZE) < 0) return false;


		sscanf(buf, "SM3F%d", &val);

		switch (val) {
case 0:   ph_set_waferFlat(FLAT_BOTTOM);
	break;
case 90:  ph_set_waferFlat(FLAT_LEFT);
	break;
case 180: ph_set_waferFlat(FLAT_TOP);
	break;
case 270: ph_set_waferFlat(FLAT_RIGHT);
	break;
default:  ph_set_waferFlat(FLAT_UNDEFINED);
		}

		bool l_useWPcmd = false;

		if (ph_get_kpi_string("Use ?WP", buf)) {
			if ((_STRNICMP_("TRUE", buf) == 0) || (_STRNICMP_("YES", buf) == 0) || (_STRNICMP_("1", buf) == 0)) l_useWPcmd = true;
		}

		if (l_useWPcmd) {
			ph_set_waferSize(WAFER_SIZE_UNDEFINED);
			if (egQuery("?WP", buf, BUF_SIZE) < 0) return false;

			int l_wafSize;
			int l_units;
			char l_height[256], l_width[256];
			char *ptr = strchr(buf, 'H');
			if (NULL != ptr) {
				*ptr = '\0';
				ptr++;
				if (2 == sscanf(buf, "WPD%dU%d", &l_wafSize, &l_units)) {
					char *p2 = strchr(ptr, 'W');
					if (NULL != p2) {
						*p2 = '\0'; p2++;
						strcpy(l_height, ptr);
						ptr = strchr(p2, 'F');
						if (NULL != ptr) {
							*ptr = '\0';
							strcpy(l_width, p2);
							switch (l_wafSize) {
case 4: ph_set_waferSize(WAFER_SIZE_4);
	break;
case 5: ph_set_waferSize(WAFER_SIZE_5);
	break;
case 6: ph_set_waferSize(WAFER_SIZE_6);
	break;
case 8: ph_set_waferSize(WAFER_SIZE_8);
	break;
case 9: ph_set_waferSize(WAFER_SIZE_9);
	break;
case 10: ph_set_waferSize(WAFER_SIZE_10);
	break;
case 11: ph_set_waferSize(WAFER_SIZE_11);
	break;
case 12: ph_set_waferSize(WAFER_SIZE_12);
	break;
default:
	ph_set_waferSize(WAFER_SIZE_UNDEFINED);
							}

							// Now deal with the die size
							double lh = 0.0, lw = 0.0;
							ptr = strchr(l_height, ',');
							if (NULL != ptr) *ptr = '.';
							ptr = strchr(l_width, ',');
							if (NULL != ptr) *ptr = '.';
							if (1 == sscanf(l_height, "%lf", &lh)) {
								if (1 == sscanf(l_width, "%lf", &lw)) {
									if (1 == l_units) ph_setDieSize((int)(lw *1000), (int)(lh*1000)); // metric
									else ph_setDieSize((int)(lw *25.4), (int)(lh*25.4));// microns
								}
							}
						}
					}
				}
			}
		}
		else {
			if (egQuery("?SP4", buf, BUF_SIZE) < 0) {
				ph_set_waferSize(WAFER_SIZE_UNDEFINED);
			}
			else {


				sscanf(buf, "SP4D%d", &val);

				val = (int)(val / 2.5);


				if ((val > 125) || (val < 40)) ph_set_waferSize(WAFER_SIZE_UNDEFINED);
				else if (val > 119)            ph_set_waferSize(WAFER_SIZE_12);
				else if (val > 109)            ph_set_waferSize(WAFER_SIZE_11);
				else if (val >  99)            ph_set_waferSize(WAFER_SIZE_10);
				else if (val >  89)            ph_set_waferSize(WAFER_SIZE_9);
				else if (val >  79)            ph_set_waferSize(WAFER_SIZE_8);
				else if (val >  59)            ph_set_waferSize(WAFER_SIZE_6);
				else if (val >  49)            ph_set_waferSize(WAFER_SIZE_5);
				else if (val >  44)            ph_set_waferSize(WAFER_SIZE_4_5);
				else                           ph_set_waferSize(WAFER_SIZE_4);

			}
			//		egQuery("*?SP29", buf, BUF_SIZE);

			if (egQuery("*?SP29", buf, BUF_SIZE) > 0) {
				int xSize = 0, ySize = 0;
				char *b = strrchr(buf, 'X');
				sscanf(b, "X%dY%d", &xSize, &ySize); // Returns size in microns
				if ((xSize < 3) || (ySize < 3)) {
					double xX, yY;
					sscanf(b, "X%lfY%lf", &xX, &yY); // Returns size in microns
					xX *= 25.4;
					yY *= 25.4;
					if ((xX > 2) && (yY > 2)) ph_setDieSize((int) xX, (int) yY);
				}
				else ph_setDieSize((int)(xSize*25.4), (int)(ySize*25.4));
			}
		}
	}


	// egWrite("CE");



	checkAfterInit = true;

	return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
	char buf[BUF_SIZE], *p;
	DEV_EVENT ret = DEV_NOT_READY;


	buf[0] = '\0';

	if (egRead(buf, BUF_SIZE) < 0) {
		if (checkAfterInit == true) {
			checkAfterInit = false;
			if (m_buffered_ts.length() > 0) {
				sprintf(buf, "%s", m_buffered_ts.c_str());
				m_buffered_ts = "";
			}
			else {
			    ret = eg_check_ts(numDuts, activeDuts);
			    return ret;
			}
		}
		else return DEV_NOT_READY;
	}

	if (strncmp(buf, "BA", 2) == 0) {
		checkAfterInit = false; // The prober has sent begin autoprobe,
		// therefore disable the checkAfterInit
		// as the prober will send a test start
		// of it own accord and the query status
		// is no longer needed.
		return DEV_NOT_READY;
	}


	if (strncmp(buf, "PC", 2) == 0) {
		if (strlen(buf) > 3) {
			int l_eol = 0;
			if (1 == sscanf(buf, "PCP%*dL%d", &l_eol)) {
				if (!l_eol) return DEV_END_OF_LOT;
			}
		}
		return DEV_END_OF_WAFER;

	}

	//	if ((*buf != 'T') || (strncmp("BA", buf, 2) != 0)) 
	if (*buf != 'T') {
		return DEV_NOT_READY;	/* Therefore it is an unsolicated
								* message that we are not
								* expecting, or a query was not
								* closed out correctly.
								*/
	}
	else {
		ret = DEV_READY;
		switch (*(buf+1)) {
case 'F'	:  ret = DEV_START_OF_WAFER;
case 'S'	:
case 'A'	:
case 'R'	:
	if ((p = strchr(buf, ',')) != NULL) {
		*p = '\0';
		p++;
	}
	eg_parse_position(buf+2);
	eg_parse_onWafer(numDuts, activeDuts, p);
	break;
default		: ret = DEV_NOT_READY;
	break;
		}
	}

	/* If we get as far as here, then the message read has no meaning */

	return ret;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


DEV_EVENT eg_check_ts(int numDuts, int *activeDuts)
{
	char buf[512];
	int v1 = 0, v2 = 0, v3 = 0;
	int onWaf = 0, runCode = 0, subCode = 0;
	char Zpos = '\0';

	if (ph_get_kpi_string("Use ?S", buf)) {
		if ((_STRNICMP_("FALSE", buf) == 0) || (_STRNICMP_("NO", buf) == 0) || (_STRNICMP_("0", buf) == 0)) return DEV_NOT_READY; 
	}
#if 0
	if (m_useR9) { // we got here using R9 which means we must be in probe mode, we could read the co-ords, lets just send BA
		// Normally we would use the ?S command to see if we are on wafer and probing, however SE does not respond to that
		// so we use the blind Begin Autoprobe command.
		egWrite("BA");
		return DEV_NOT_READY; 
	}
#endif

	if (egQuery("?R", buf, 512) < 0) return DEV_NOT_READY;
	if (strlen(buf) == 0) return DEV_NOT_READY;

	sscanf(buf, "C%dS%dF%*dR%*dW%dP%*dE%*dA%*d", &runCode, &subCode, &onWaf);

	if (runCode < 0) { // Prober is being, or is Paused
		// egWrite("PA");
		return DEV_NOT_READY;
	}

	if ((runCode == 1) || // 1 = Prober is performing Find Target
		(runCode == 2) || // 2 = Prober is running Align Scan
		(runCode == 6) || // 6 = Prober is running Manual Test Start
		(runCode == 7)    // 7 = Prober is in initialization
		) return DEV_NOT_READY;

	if ((subCode == 1) || // 1 = Prober is unloading a wafer
		(subCode == 2) || // 2 = Prober is loading a wafer
		(subCode == 3) || // 3 = Prober is auto aligning
		(subCode == 4) || // 4 = Prober is running Auto Align
		(subCode == 5) || // 5 = Prober is profiling
		(subCode == 6)    // 6 = System is prealigning (Only via the RP XIO command)
		) return DEV_NOT_READY;


	if (onWaf == 0) { // No wafer on the chuck, check if there are any
		// wafers anywhere in the prober.

		if (egQuery("?C", buf, 512) < 0) return DEV_NOT_READY;
		if (strlen(buf) == 0) return DEV_NOT_READY;

		sscanf(buf, "CP%dL%dS%dR%*dW%*s", &v1, &v2, &v3);

		// The three v values have the following meaning:
		// v1: Has the wafer on the chuck been probed
		// v2: Is there any wafer unprocessed in the handler
		// v3: Is there any wafer unprocessed in the cassette

		if ((v2 == 0) && (v3 == 0)) return DEV_NOT_READY;
	}

	if (egQuery("?S", buf, 512) < 0) return DEV_NOT_READY;

	checkAfterInit = false; // If we get this far, then the system is either
	// already autoprobing or ready to auto probe,
	// therefor this function check is disabled.
	// As the prober will either be dev ready or
	// the begin autoprobe command is sent, so
	// no further checks are needed,

	if (strlen(buf) == 0) return DEV_NOT_READY;

	sscanf(buf, "SZ%cW%dC%*d", &Zpos, &onWaf);

	if ((Zpos == 'U') && (onWaf == 1)) {
		eg_parse_position(NULL);
		eg_parse_onWafer(numDuts, activeDuts, NULL);
		return DEV_READY;
	}

	else egWrite("BA");

	return DEV_NOT_READY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
	static char binOut[BUF_SIZE], bin[16];
	int i;
        int *whichBins = hardBin;
	if (!m_binHardBin) whichBins = softBin;

	if (nDuts < 2) {
		sprintf(binOut, "TC%d", (activeDuts[0] == 1 ? whichBins[0] : 0)); // ph_ErrorBin()));

	}
	else {
		sprintf(binOut, "ET%d", (activeDuts[0] == 1 ? whichBins[0] : 0)); // ph_ErrorBin()));
		for (i = 1; i < nDuts; i++) {
			sprintf(bin, ",%d", (activeDuts[i] > 0 ? whichBins[i] : 0)); // ph_ErrorBin()));
			strcat(binOut, bin);
		}
	}

	if (egWrite(binOut) < 0) {
		return K_DEV_COMM_ERR;
	}

	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int eg_parse_position(char *xyStr)
{
	static char iBuf[128], *p;
	static int x, y;

	if ((xyStr == NULL) || (strlen(xyStr) < 3)) {
		// Query for the xy coords

		egQuery("?P", iBuf, 128);

		p = iBuf;

	}
	else p = xyStr;


	sscanf(p, "X%dY%d", &x, &y);

	ph_set_xy(x, y);

	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int eg_parse_onWafer(int numDuts, int *activeSites, char *onWaf)
{

	static char iBuf[128], *p, *p2;
	unsigned int ow, owMask;
	int i, j, k, l;

	if (numDuts == 1) {
		activeSites[0] = 1;
		return K_OKAY;
	}

	if ((onWaf == NULL) || (strlen(onWaf) < 1)) {

		// Query for the xy coords

		iBuf[0] = '\0';

		egQuery("?R1", iBuf, 128);


		p = iBuf;

	}
	else p = onWaf;


	k = ((int)(numDuts/32)) + 1; // Number of times to run the mask;

	if ((p2 = strchr(p, ',')) != NULL) {
		*p2 = '\0';
		p2++;
	}

	for (i = 0, j = 0; i < k; i++) {
		sscanf(p, "%d", &ow);
		for (l = 0, owMask = 0x01; l < 32; l++, j++, owMask<<=1) {
			if (ow & owMask) activeSites[j] = 1;
		}
		if (p2 == NULL) break;
		p = p2;
		if ((p2 = strchr(p, ',')) != NULL) {
			*p2 = '\0';
			p2++;
		}
	}



	return K_OKAY;
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

static int wafID = -1;

int eg_GetCurrentWafer(void)
{
	static char iBuf[128];
	int w3 = 0;

	//if (wafID == -1) {
	eg_GetCurrentWaferID(NULL); // Force the get from eg
	if (wafID >= 0) return wafID;

	// WafID must not have been found by eg_GetCurrentWaferID().
	// Try the ?W3 command. which is the sequence number of the wafer, better than nothing
	egQuery("?W3", iBuf, sizeof(iBuf));
	sscanf(iBuf, "%02d", &w3);
	return w3;
	//}

	return wafID;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
char *eg_GetCurrentWaferID(char *buf)
{
	static char iBuf[128], *p, *pe;
	static char devID[128], lotID[128];
	int nM = 0, retID;

	// Query EG for the Wafer ID string.
	pe = iBuf;
	if (eg2001Mode) egQuery("?W0", iBuf, sizeof(iBuf));
	else egQuery("?W", iBuf, sizeof(iBuf));

	// Determine if string is in format:"DeviceType-LotNumber-WaferID"
	if (strlen(iBuf) > 0) {
		p = iBuf;

		while ((p = strchr(p, '-'))) { p++; nM++; }  // Gets the number of '-' in iBuf

		if (nM == 0) { // "wafer"
			wafID = atoi(iBuf);
			//	?W1: "DeviceType"
			egQuery("?W1", devID, sizeof(devID));
			//	?W2: "LotNumber"
			egQuery("?W2", lotID, sizeof(lotID));
		}

		else if (nM == 1) { // "lot-wafer"
			// sscanf(iBuf, "%s-%d", lotID, &wafID);
			strcpy(lotID, strtok(iBuf, "-"));
			sscanf(strtok(NULL,"-"), "%d", &wafID);
			//	?W1: "DeviceType"
			egQuery("?W1", devID, sizeof(devID));
		}

		else if (nM == 2) { // "device-lot-wafer"
			// sscanf(iBuf, "%s-%s-%d", devID, lotID, &wafID);
			strcpy(devID, strtok(iBuf, "-"));
			strcpy(lotID, strtok(NULL, "-"));	
			sscanf(strtok(NULL,"-"), "%d", &wafID);
		}

		else { // "unknown...-wafer"
			p = strrchr(iBuf, '-');
			p++;
			wafID = atoi(p);
			//	?W1: "DeviceType"
			egQuery("?W1", devID, sizeof(devID));
			//	?W2: "LotNumber"
			egQuery("?W2", lotID, sizeof(lotID));
		}
		if (strlen(devID) > 0)
			ph_set_device(devID);
		if (strlen(lotID) > 0)
			ph_set_lotName(lotID);
		retID = wafID;

	} else {

		//	?W1: "DeviceType"
		//	?W2: "LotNumber"
		//	?W3: "WaferID"
		// Set DeviceType
		egQuery("?W1", iBuf, sizeof(iBuf));
		if (pe != NULL) {
			ph_set_device(pe);
		} else {
			// ph_set_device("UNKNOWN");  // jla 10/4/02
		}

		// Set the Lot Number
		egQuery("?W2", iBuf, sizeof(iBuf));
		if (pe != NULL) {
			ph_set_lotName(pe);
		} else {
			// ph_set_lotName("UNKNOWN");  // jla 10/4/02
		}

		// Set the WaferID
		egQuery("?W3", iBuf, sizeof(iBuf));
		//		wafID = atoi(pe);
		retID = atoi(pe); // W3 is only a sequence number, not a wafer num, so don't put in wafID
	}

	// Return Wafer ID
	// Note: make sure valid buffer pointer was passed in, else return local buffer.
	if (buf == NULL) 
		p = iBuf;
	else 
		p = buf;

	// Format Wafer ID as two digit ID number
	sprintf(p,"%02d", retID);

	return p;
}


