#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>
#if (defined(WIN32) || defined(_WINDOWS))

 #if (WINVER == 0x0400)

 #include <Decl-32.h>

 #else
 #include <ni488.h>
 #endif

 #define DEFAULT_BOARD_NAME	"GPIB0"

#else

 #ifndef _USE_RELEASE_DRIVERS_
 #include <ugpib.h>
 #define DEFAULT_BOARD_NAME	"/dev/gpib0"
 #else
 #include <ni488.h>
 #define DEFAULT_BOARD_NAME	"GPIB0"
 #endif
 typedef unsigned char BYTE;

#endif

#define COMMS_NO_ERROR		0
#define COMMS_INIT_FAILED	-1

// enVision is putting a man in the middle library on these functions,
// need to bypass that.
// Currently only set for Unix, do not use on windows.

// #if (defined(_USE_RELEASE_DRIVERS_) && (TESTER_TYPE==enVision))
#if 0

#include <dlfcn.h>
#include <sys/stat.h>

void *getDirectLink(const std::string& funcName);

int direct_iberr(void);
int direct_ibsta(void);
int direct_ibcnt(void);
long direct_ibcntl(void);

int direct_ibfind(char *udname);
int direct_ibconfig(int ud, int option, int v);
int direct_ibonl(int ud, int v);
int direct_ibtmo(int ud, int v);
int direct_ibask(int ud, int option, int * v);
int direct_ibsic(int ud);
int direct_ibwait(int ud, int mask);
int direct_ibdev(int boardID, int pad, int sad, int tmo, int eot, int eos);
int direct_ibrd(int ud, void * buf, long cnt);
int direct_ibln(int ud, int pad, int sad, short *listen);
int direct_ibwrt(int ud, void * buf, long cnt);
int direct_ibrsp(int ud, char * spr);
int direct_ibclr(int ud);
int direct_iblines(int ud, short *clines);
int direct_ibnotify(int boardOrDevice, int eventMask, GpibNotifyCallback_t callbackFunction, void *callbackData);
int direct_ibsre(int ud, int v);

void direct_FindLstn(int boardID, Addr4882_t * addrlist, Addr4882_t * results, int limit);

#define ni_iberr	direct_iberr()
#define ni_ibsta	direct_ibsta()
#define ni_ibcnt	direct_ibcnt()
#define ni_ibcntl	direct_ibcntl()

#define ni_ibfind	direct_ibfind
#define ni_ibconfig	direct_ibconfig
#define ni_ibonl	direct_ibonl
#define ni_ibtmo	direct_ibtmo
#define ni_ibask	direct_ibask
#define ni_ibsic	direct_ibsic
#define ni_ibwait	direct_ibwait
#define ni_ibdev	direct_ibdev
#define ni_ibrd		direct_ibrd
#define ni_ibln		direct_ibln
#define ni_ibwrt	direct_ibwrt
#define ni_ibrsp	direct_ibrsp
#define ni_ibclr	direct_ibclr
#define ni_ibnotify	direct_ibnotify
#define ni_iblines	direct_iblines
#define ni_ibsre	direct_ibsre

#define ni_FindLstn	direct_FindLstn

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

void *getDirectLink(const std::string& funcName)
{
 static void* l_lib = NULL;

 if (!l_lib) l_lib = dlopen("libgpibapi.so.2", RTLD_LOCAL | RTLD_LAZY);
 if (!l_lib) return NULL;

 // Now find the symbol
 void *l_funcPtr = dlsym(l_lib, funcName.c_str());
//  std::cout << "setting Link for: " << funcName << std::endl;

 return l_funcPtr; // Will be null if not found, so no checks.
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibnotify(int boardOrDevice, int eventMask, GpibNotifyCallback_t callbackFunction, void *callbackData)
{
 static int (*l_ibnotify)(int, int, GpibNotifyCallback_t, void *) = NULL;

 if (!l_ibnotify) l_ibnotify =  (int (*)(int, int, GpibNotifyCallback_t, void *)) getDirectLink("ibnotify"); 
 if (!l_ibnotify) return ERR;

 return l_ibnotify(boardOrDevice, eventMask, callbackFunction, callbackData);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_iberr(void)
{
 static int *l_iberr = NULL;
 if (!l_iberr) l_iberr = (int *) getDirectLink("iberr");
 if (!l_iberr) return EDVR;

 return *l_iberr;
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_iblines(int ud, short *clines)
{
 static int (*l_iblines)(int, short *) = NULL;

 if (!l_iblines) l_iblines =  (int (*)(int, short *)) getDirectLink("iblines"); 
 if (!l_iblines) return ERR;

// std::cerr << ibsta2str() << " | " << iberr2str() << std::endl;
// short l_lines = 0;
// direct_iblines(0, &l_lines);
// std::cerr << iblines2str(l_lines) << std::endl;

 return l_iblines(ud, clines);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibsta(void)
{
 static int *l_ibsta = NULL;
 if (!l_ibsta) l_ibsta = (int *) getDirectLink("ibsta");
 if (!l_ibsta) return ERR;

 return *l_ibsta;
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibcnt(void)
{
 static int *l_ibcnt = NULL;
 if (!l_ibcnt) l_ibcnt = (int *) getDirectLink("ibcnt");
 if (!l_ibcnt) return 0;

 return *l_ibcnt;
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

long direct_ibcntl(void)
{
 static long *l_ibcntl = NULL;
 if (!l_ibcntl) l_ibcntl = (long *) getDirectLink("ibcntl");
 if (!l_ibcntl) return EDVR;

 return *l_ibcntl;
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////


int direct_ibfind(char *udname)
{
 static int (*l_ibfind)(char *) = NULL;

#if defined(UNICODE)
 if (!l_ibfind) l_ibfind =  (int (*)(char *)) getDirectLink("ibfindW"); 
#else
 if (!l_ibfind) l_ibfind =  (int (*)(char *)) getDirectLink("ibfindA"); 
#endif
 if (!l_ibfind) return ERR;

 int retVal = l_ibfind(udname);
 if (retVal & ERR) return retVal;

// direct_ibnotify(0, 0, NULL, NULL);

 return retVal;

}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibconfig(int ud, int option, int v)
{
 static int (*l_ibconfig)(int, int, int) = NULL;

 if (!l_ibconfig) l_ibconfig =  (int (*)(int, int, int)) getDirectLink("ibconfig"); 
 if (!l_ibconfig) return ERR;

 return l_ibconfig(ud, option, v);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibonl(int ud, int v)
{
 static int (*l_ibonl)(int, int) = NULL;

 if (!l_ibonl) l_ibonl =  (int (*)(int, int)) getDirectLink("ibonl"); 
 if (!l_ibonl) return ERR;

 return l_ibonl(ud, v);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibtmo(int ud, int v)
{
 static int (*l_ibtmo)(int, int) = NULL;

 if (!l_ibtmo) l_ibtmo =  (int (*)(int, int)) getDirectLink("ibtmo"); 
 if (!l_ibtmo) return ERR;

 return l_ibtmo(ud, v);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibask(int ud, int option, int * v)
{
 static int (*l_ibask)(int, int, int *) = NULL;

 if (!l_ibask) l_ibask =  (int (*)(int, int, int *)) getDirectLink("ibask"); 
 if (!l_ibask) return ERR;

 return l_ibask(ud, option, v);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibsic(int ud)
{
 static int (*l_ibsic)(int) = NULL;

 if (!l_ibsic) l_ibsic =  (int (*)(int)) getDirectLink("ibsic"); 
 if (!l_ibsic) return ERR;

 return l_ibsic(ud);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibwait(int ud, int mask)
{
 static int (*l_ibwait)(int, int) = NULL;

 if (!l_ibwait) l_ibwait =  (int (*)(int, int)) getDirectLink("ibwait"); 
 if (!l_ibwait) return ERR;

 return l_ibwait(ud, mask);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibdev(int boardID, int pad, int sad, int tmo, int eot, int eos)
{
 static int (*l_ibdev)( int, int, int, int ,int, int) = NULL;

 if (!l_ibdev) l_ibdev =  (int (*)( int, int, int, int ,int, int)) getDirectLink("ibdev"); 
 if (!l_ibdev) return -1;

 int devId = l_ibdev(boardID, pad, sad, tmo, eot, eos);
//  if (devId > -1) direct_ibnotify(devId, 0, NULL, NULL);
 return devId;
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibrd(int ud, void * buf, long cnt)
{
 static int (*l_ibrd)(int, void *, long) = NULL;

 if (!l_ibrd) l_ibrd =  (int (*)(int, void *, long)) getDirectLink("ibrd"); 
 if (!l_ibrd) return ERR;

 return l_ibrd(ud, buf, cnt);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibln(int ud, int pad, int sad, short *listen)
{
 static int (*l_ibln)(int, int, int, short *) = NULL;

 if (!l_ibln) l_ibln =  (int (*)(int, int, int, short *)) getDirectLink("ibln"); 
 if (!l_ibln) return ERR;

 return l_ibln(ud, pad, sad, listen);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibwrt(int ud, void * buf, long cnt)
{
 static int (*l_ibwrt)(int, void *, long) = NULL;

 if (!l_ibwrt) l_ibwrt =  (int (*)(int, void *, long)) getDirectLink("ibwrt"); 
 if (!l_ibwrt) return ERR;

 return l_ibwrt(ud, buf, cnt);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibrsp(int ud, char * spr)
{
 static int (*l_ibrsp)(int, char *) = NULL;

 if (!l_ibrsp) l_ibrsp =  (int (*)(int, char *)) getDirectLink("ibrsp"); 
 if (!l_ibrsp) return ERR;

 return l_ibrsp(ud, spr);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibclr(int ud)
{
 static int (*l_ibclr)(int) = NULL;

 if (!l_ibclr) l_ibclr =  (int (*)(int)) getDirectLink("ibclr"); 
 if (!l_ibclr) return ERR;

 return l_ibclr(ud);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

int direct_ibsre(int ud, int v)
{
 static int (*l_ibsre)(int, int) = NULL;

 if (!l_ibsre) l_ibsre =  (int (*)(int, int)) getDirectLink("ibsre"); 
 if (!l_ibsre) return ERR;

 return l_ibsre(ud, v);
}

//////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////

void direct_FindLstn(int boardID, Addr4882_t * addrlist, Addr4882_t * results, int limit)
{
 static void (*l_FindLstn)(int, Addr4882_t*, Addr4882_t *, int) = NULL;

 if (!l_FindLstn) l_FindLstn =  (void (*)(int, Addr4882_t*, Addr4882_t *, int )) getDirectLink("FindLstn"); 
 if (!l_FindLstn) return;

 l_FindLstn(boardID, addrlist, results, limit);
}

#else

#define ni_iberr	iberr
#define ni_ibsta	ibsta
#define ni_ibcnt	ibcnt
#define ni_ibcntl	ibcntl

#define ni_ibfind	ibfind
#define ni_ibconfig	ibconfig
#define ni_ibonl	ibonl
#define ni_ibtmo	ibtmo
#define ni_ibask	ibask
#define ni_ibsic	ibsic
#define ni_ibwait	ibwait
#define ni_ibdev	ibdev
#define ni_ibrd		ibrd
#define ni_ibln		ibln
#define ni_ibwrt	ibwrt
#define ni_ibrsp	ibrsp
#define ni_ibclr	ibclr
#define ni_ibnotify	ibnotify
#define ni_iblines	iblines
#define ni_ibsre	ibsre

#define ni_FindLstn	FindLstn

#endif


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);



#define SRQ_MASK	(0x7F)
#define SRQ_VALID	(0x40)
// #define _CMDS_TO_CERR_


class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	int m_boardID;
	int m_boardIndex;
	std::string m_boardString;
	int m_devID;
	unsigned long m_pad;
	bool m_autoPolling;
	bool m_readOnClear;
	std::string m_termString;
	char m_readBuffer[2048];
	bool m_pollOnQuery;
	bool m_use_ibclr;
	bool m_showInfo;
	std::string m_ibstaStr;
	std::string m_iberrStr;
	std::string m_linesStr;
	std::string m_boardReturnStr;
	bool m_rsqOnRead;
	bool m_requireRsq;
	bool m_useRemoteEnable;


public:
	comm_link(curi::plugins::comms_controller& ctrl);
	~comm_link() {
		if (m_devID > -1) {
			if (m_useRemoteEnable) ni_ibsre(m_devID, 0);
			ni_ibonl(m_devID, 0);
		}
	}

	const std::string& what_board_return(const std::string& boardString, int boardID);
	const std::string& ibsta2str(void);
	const std::string& iberr2str(void);
	const std::string&  iblines2str(short lines);

	unsigned char directRSP(void);
	int serial_poll(void);
	std::string& termination(const std::string& term);
	std::string& termination(void) { return m_termString; }
	void convertTermination(void);
	bool pollOnQuery(void) { return m_pollOnQuery; }
	bool pollOnQuery(bool doPoll) { m_pollOnQuery = doPoll; return m_pollOnQuery; }


	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, long& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
private:
	bool testBoolSetting(const std::string& setting, bool defSetting = false);
	bool restartComms(void);

};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
	m_boardID = -1; 
	m_boardIndex = 0;
	m_boardString = DEFAULT_BOARD_NAME;
	m_devID = -1;
	m_pad = 0;
	m_autoPolling = false;
	m_termString = "\r\n";
	m_pollOnQuery = false;
	m_use_ibclr = false;
	m_readOnClear = true;
	m_ibstaStr = "";
	m_iberrStr = "";
	m_linesStr = "";
#ifdef _CMDS_TO_CERR_
	m_showInfo = true;
#else
    m_showInfo = false;
#endif
	m_rsqOnRead = false;
	m_requireRsq = false;
	m_useRemoteEnable = false;
}


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);

	return cLink;
}


CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = (comm_link *)(commPtr);
	delete cPtr;

    commPtr = NULL;

	return true;
}
//////////////////////////////////////////////
// 
// 

const char *what_board_return(int id);
void show_status(void);


const std::string&  comm_link::ibsta2str(void)
{
	if (!ni_ibsta) {
		m_ibstaStr = "";
		return m_ibstaStr;
	}

	m_ibstaStr = "ibsta : [";
	if (ni_ibsta & ERR)   m_ibstaStr += " ERR"; 
	if (ni_ibsta & TIMO)  m_ibstaStr += " TIMO"; 
	if (ni_ibsta & END)   m_ibstaStr += " END"; 
	if (ni_ibsta & SRQI)  m_ibstaStr += " SRQI"; 
	if (ni_ibsta & RQS)   m_ibstaStr += " RQS";
	if (ni_ibsta & CMPL)  m_ibstaStr += " CMPL"; 
	if (ni_ibsta & LOK)   m_ibstaStr += " LOK"; 
	if (ni_ibsta & REM)   m_ibstaStr += " REM"; 
	if (ni_ibsta & CIC)   m_ibstaStr += " CIC"; 
	if (ni_ibsta & ATN)   m_ibstaStr += " ATN"; 
	if (ni_ibsta & TACS)  m_ibstaStr += " TACS"; 
	if (ni_ibsta & LACS)  m_ibstaStr += " LACS"; 
	if (ni_ibsta & DTAS)  m_ibstaStr += " DTAS"; 
	if (ni_ibsta & DCAS)  m_ibstaStr += " DCAS"; 
	m_ibstaStr += "]";

	return m_ibstaStr;
}

const std::string&  comm_link::iblines2str(short lines)
{
	if (!lines) {
		m_linesStr = "";
		return m_linesStr;
	}

	m_linesStr = "iblines : [";
	if (lines & ValidEOI)  m_linesStr += " ValidEOI"; 
	if (lines & ValidATN)  m_linesStr += " ValidATN"; 
	if (lines & ValidSRQ)  m_linesStr += " ValidSRQ"; 
	if (lines & ValidREN)  m_linesStr += " ValidREN"; 
	
	if (lines & ValidIFC)  m_linesStr += " ValidIFC";
	if (lines & ValidNRFD) m_linesStr += " ValidNRFD"; 
	if (lines & ValidNDAC) m_linesStr += " ValidNDAC"; 
	if (lines & ValidDAV)  m_linesStr += " ValidDAV";

	if (lines & BusEOI)    m_linesStr += " BusEOI"; 
	if (lines & BusATN)    m_linesStr += " BusATN"; 
	if (lines & BusSRQ)    m_linesStr += " BusSRQ"; 
	if (lines & BusREN)    m_linesStr += " BusREN"; 
	if (lines & BusIFC)    m_linesStr += " BusIFC"; 
	if (lines & BusNRFD)   m_linesStr += " BusNRFD"; 
	if (lines & BusNDAC)   m_linesStr += " BusNDAC"; 
	if (lines & BusDAV)    m_linesStr += " BusDAV"; 
	m_linesStr += "]";

	return m_linesStr;
}



const std::string&  comm_link::iberr2str(void)
{
//	if (!(ibsta & ERR) || !iberr) {
	if (!ni_iberr) {
		m_iberrStr = "";
		return m_iberrStr;
	}

	m_iberrStr = "iberr : [";
	if (ni_iberr & (1<<EDVR))   m_iberrStr += " EDVR"; 
	if (ni_iberr & (1<<ECIC))   m_iberrStr += " ECIC"; 
	if (ni_iberr & (1<<ENOL))   m_iberrStr += " ENOL"; 
	if (ni_iberr & (1<<EADR))   m_iberrStr += " EADR"; 
	if (ni_iberr & (1<<EARG))   m_iberrStr += " EARG"; 
	if (ni_iberr & (1<<ESAC))   m_iberrStr += " ESAC"; 
	if (ni_iberr & (1<<EABO))   m_iberrStr += " EABO"; 
	if (ni_iberr & (1<<ENEB))   m_iberrStr += " ENEB"; 
	if (ni_iberr & (1<<EDMA))   m_iberrStr += " EDMA"; 
	if (ni_iberr & (1<<EOIP))   m_iberrStr += " EOIP"; 

	if (ni_iberr & (1<<ECAP))   m_iberrStr += " ECAP";
	if (ni_iberr & (1<<EFSO))   m_iberrStr += " EFSO";
	if (ni_iberr & (1<<EBUS))   m_iberrStr += " EBUS";
	if (ni_iberr & (1<<ESTB))   m_iberrStr += " ESTB";
	if (ni_iberr & (1<<ESRQ))   m_iberrStr += " ESRQ";
	if (ni_iberr & (1<<ETAB))   m_iberrStr += " ETAB";
	if (ni_iberr & (1<<ELCK))   m_iberrStr += " ELCK";
#ifdef _USE_RELEASE_DRIVERS_
	if (ni_iberr & (1<<EARM))   m_iberrStr += " EARM";
	if (ni_iberr & (1<<EHDL))   m_iberrStr += " EHDL";
	if (ni_iberr & (1<<EWIP))   m_iberrStr += " EWIP";
	if (ni_iberr & (1<<ERST))   m_iberrStr += " ERST";
	if (ni_iberr & (1<<EPWR))   m_iberrStr += " EPWR";

	if (ni_iberr & (1<<WCFG))   m_iberrStr += " WCFG";
#endif
	m_iberrStr += "]";

	if (ni_iberr & (1<<EDVR)) {
		char buf[256];
		sprintf(buf, " (ibcntl: 0x%X)", (unsigned int) ni_ibcntl);
		m_iberrStr += buf;
	}
 
	 return m_iberrStr;
}

const std::string& comm_link::what_board_return(const std::string& boardString, int boardID)
{
	char buf[2048];
	sprintf(buf, "%s (%d)", boardString.c_str(), boardID);
	m_boardReturnStr = buf;
	switch (boardID) {
	case EARG: sprintf(buf, "\tEARG : Option or Value not Valid (%d)", boardID); m_boardReturnStr += buf; break;
	case ECAP: sprintf(buf, "\tECAP : Driver not able to make requested change (%d)", boardID); m_boardReturnStr += buf; break;
	case EDVR: sprintf(buf, "\tEDVR : Invalid ud or driver not installed (%d)", boardID); m_boardReturnStr += buf; break;
	}

	return m_boardReturnStr;
}



// 
// 
//////////////////////////////////////////////

bool comm_link::testBoolSetting(const std::string& setting, bool defSetting)
{
    std::string l_setting = (defSetting ? "true" : "false");
    m_ctrl.getValue(setting, l_setting);

    if      (_STRNICMP_("true", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("yes", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("on", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("1", l_setting.c_str()) == 0) defSetting = true;

    else if (_STRNICMP_("false", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("no", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("off", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("0", l_setting.c_str()) == 0) defSetting = false;

    return defSetting;
}

bool comm_link::initComms(void)
{
	if (!m_ctrl.getS("Termination", m_termString)) termination(std::string("\r\n"));
	else convertTermination();

	// Do the rest of the settings based on what is in the xml file.

	std::string value;
	int iVal = 0;

	if (!m_ctrl.getS("GPIB BOARD", value)) {
		m_ctrl.setS("GPIB BOARD", DEFAULT_BOARD_NAME);
		m_boardString = DEFAULT_BOARD_NAME;
	}

	if ((m_boardID = ni_ibfind((char *)m_boardString.c_str())) < 0) {
		return false;
	}

	size_t pos = m_boardString.find_last_not_of("0123456789");
	if (std::string::npos != pos) {
		if (1 != sscanf(m_boardString.substr(pos).c_str(), "%*c%d", &m_boardIndex)) return false;
	}
	else return false;

	SendIFC(m_boardIndex);


	unsigned int l_tmo = T1s;
	if (m_ctrl.getS("IbcTMO", value)) {
		if (sscanf(value.c_str(), "%u", &l_tmo) == 1) ni_ibtmo(m_boardIndex, l_tmo);
	    // if (m_showInfo) std::cerr << ibsta2str() << " | " << iberr2str() << std::endl;
		// need to add error code info here.
	}

	if (m_ctrl.getS("IbcAUTOPOLL", value)) {
		if (value.compare("0") == 0) iVal = 0;
		else iVal = 1;
		ni_ibconfig(m_boardID, IbcAUTOPOLL, iVal);
	}
	// IbcAUTOPOLL may not be set in some systems, so always ask the condition
	iVal = 1; // Default to auto poll
	ni_ibask(m_boardID, IbcAUTOPOLL, &iVal);
	m_autoPolling = (iVal ? true : false);

	if (m_ctrl.getS("IbcDMA", value)) {
		if (value.compare("0") == 0) iVal = 0;
		else iVal = 1;
		ni_ibconfig(m_boardID, IbcDMA, iVal);
	}

	if (m_ctrl.getS("IbcHSCableLength", value)) {
		if (sscanf(value.c_str(), "%u", &iVal) == 1) ni_ibconfig(m_boardID, IbcHSCableLength, iVal);
	}

	if (m_ctrl.getS("IbcIRQ", value)) {
		if (sscanf(value.c_str(), "%u", &iVal) == 1) ni_ibconfig(m_boardID, IbcIRQ, iVal);
	}

	if (m_ctrl.getS("IbcSendLLO", value)) {
		if (value.compare("0") == 0) iVal = 0;
		else iVal = 1;
		ni_ibconfig(m_boardID, IbcSendLLO, iVal);
	}

	if (m_ctrl.getS("IbcTIMING", value)) {
		if (sscanf(value.c_str(), "%u", &iVal) == 1) ni_ibconfig(m_boardID, IbcTIMING, iVal);
	}

	unsigned int l_eos = (unsigned int)m_ctrl.getValue("IbcEOSchar", 0x0A);
	if (m_ctrl.getValue("IbcEOSrd", 1) == 1) l_eos |= 0x0400;
	if (m_ctrl.getValue("IbcEOSwrt", 1) == 1) l_eos |= 0x0800;
	if (m_ctrl.getValue("IbcEOScmp", 1) == 1) l_eos |= 0x1000;

	m_pad = m_ctrl.getValue("PrimaryAddress", 1);
	int sadAddr = m_ctrl.getValue("SecondaryAddress", 0);
	Addr4882_t addr[2];
	addr[0] = MakeAddr(m_pad, sadAddr);
	addr[1] = NOADDR;
	short foundAddr[2];

	memset(foundAddr, 0, sizeof(foundAddr));

	ni_ibsic(m_boardIndex);
	ni_FindLstn(m_boardIndex, addr, foundAddr, 2);
	if (addr[0] == foundAddr[0]) {

		if (
			(m_devID = ni_ibdev(m_boardIndex /* Index, not m_boardID */, 
						 m_pad, 
						 sadAddr, 
						 l_tmo,
						 m_ctrl.getValue("IbcEOT", 1),
						 l_eos
						 ))
						 < 0) {
			return false;
		}
	}
	else { // Init fails if it cannot find the specified Device
		std::string erStr("Could not find a listener at address ");
		char buf[256];
		sprintf(buf, "%ld", m_pad);
		erStr += buf;
		m_ctrl.setError(COMMS_INIT_FAILED, erStr);
		m_ctrl.setS("Status", std::string("ERROR: ") + erStr);

		return false;
	}


	if (m_ctrl.getS("IbcREADDR", value)) {
		if (value.compare("0") == 0) iVal = 0;
		else iVal = 1;
		ni_ibconfig(m_devID, IbcREADDR, iVal);
	}

	if (m_ctrl.getS("IbcSPollTime", value)) {
		if (sscanf(value.c_str(), "%u", &iVal) == 1) ni_ibconfig(m_devID, IbcSPollTime, iVal);
	}

	if (m_ctrl.getS("IbcUnAddr", value)) {
		if (value.compare("0") == 0) iVal = 0;
		else iVal = 1;
		ni_ibconfig(m_devID, IbcUnAddr, iVal);
	}


	m_rsqOnRead = testBoolSetting("RSQ On Read", false);
	m_requireRsq = testBoolSetting("Require RSQ", false);
	m_readOnClear = testBoolSetting("Read On Clear", true);
	m_use_ibclr = testBoolSetting("USE_IBCLR", false);

	m_useRemoteEnable = testBoolSetting("Use Remote Enable", false);

     pollOnQuery(testBoolSetting("PollOnQuery", false));

	 if (m_useRemoteEnable) ni_ibsre(m_devID, 1);

	 if (m_use_ibclr) {
		ni_ibclr(m_devID);
		// if (m_showInfo) std::cerr << ibsta2str() << " | " << iberr2str() << std::endl;
	}

	return true;
}


bool comm_link::restartComms(void)
{
	bool ok = true;
	if (m_ctrl.errorCode() == COMMS_INIT_FAILED) {
		m_ctrl.setError(COMMS_NO_ERROR, ""); // Clear the error first, so we can use the new error on next pass if needed.
		ok = initComms();
		if (!ok) _SLEEP_MSEC_(50); // Just to slow things down a little.
	}
	return ok;
}

bool comm_link::clearComms(bool fullClear)
{
	if (m_devID < 0) {
		// Try to re-establish communications
		if (!restartComms()) return false;
	}

	if (m_use_ibclr) ni_ibclr(m_devID);


	if (fullClear) {
		std::string reply;

		int readRet = 1;
		while ((directRSP() & SRQ_VALID) || (readRet > 0)) {
			if (m_readOnClear) readRet = commsRead(reply);
			else readRet = 0;
			if (m_use_ibclr) ni_ibclr(m_devID);
		};
	}

	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	if (_STRNICMP_("termination", token.c_str()) == 0) return m_ctrl.getS("Termination", m_termString);
	else if (_STRNICMP_("Poll On Query", token.c_str()) == 0) {
		std::string value;
		if (!m_ctrl.getS("Poll On Query", value)) return false;
		if (_STRNICMP_("true", value.c_str()) == 0) pollOnQuery(true);
		else pollOnQuery(false);
	}

	return true;
}

bool comm_link::directCommand(const std::string& command, long& reply)
{
	bool ok = true;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) reply = serial_poll();
	else ok = false;

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) reply = directRSP();
	else ok = false;
	return ok;
}

unsigned char comm_link::directRSP(void)
{
	if (m_devID < 0) {
		// Try to re-establish communications
		if (!restartComms()) return '\0';
	}

	char ret = '\0';

	int status = ni_ibrsp(m_devID, &ret);

	if (status < 0) ret = '\0';

	// Did we somehow get one behind? Can happen with autoPolling, so sync up. 
	if (((ret & SRQ_VALID) != SRQ_VALID) && ((status & RQS) == RQS)) {
		if (ni_ibrsp(m_devID, &ret) < 0) ret = '\0';
	}

	return (unsigned char) ret;
}



int comm_link::serial_poll(void)
{
	if (m_devID < 0) {
		// Try to re-establish communications
		if (!restartComms()) return 0;
	}

	char rsp = '\0';


	int retPoll = 0;

	// If not using auto serial poll, we must use the board id, this is better if there are
	// multiple boards on the bus.

	unsigned int waitFor = SRQI;
	int waitOn = m_boardID;

	if (m_autoPolling) { 
		waitFor = RQS; waitOn = m_devID;
	}

	ni_ibwait(waitOn, TIMO | waitFor);

	if ((ni_ibsta & waitFor) && ((ni_ibsta & ( TIMO | ERR)) == 0)) {
		if ((retPoll = ni_ibrsp(m_devID, &rsp)) > -1) retPoll = ((unsigned int)rsp) & 0xff;
	}

	return retPoll;
}

std::string& comm_link::termination(const std::string& term)
{
	m_termString = term;

	convertTermination();

	return m_termString;
}

void comm_link::convertTermination(void)
{
	std::string newTerm = "";
	if (m_termString.size() > 0) {
		size_t i;
		for (i = 0; i < m_termString.size(); i++) {
			if (m_termString[i] == '\\') {
				i++;
				if (i < m_termString.size()) {
					if ((m_termString[i] == 'r') || (m_termString[i] == 'R')) newTerm += "\r"; 
					else if ((m_termString[i] == 'n') || (m_termString[i] == 'N')) newTerm += "\n";
					else { newTerm += m_termString[i-1]; newTerm += m_termString[i]; } // Just pass on the data
				} else newTerm =+ m_termString[i-1]; // somehow got past the end of string, pass last char over.
			}
			else newTerm += m_termString[i];
		}
		m_termString = newTerm;
	}
	m_ctrl.setS("Termination", m_termString);
}


bool comm_link::commsRead(std::string& reply)
{
	if (m_devID < 0) {
		// Try to re-establish communications
		if (!restartComms()) return false;
	}

	m_readBuffer[0] = '\0'; // Just terminate for the moment.

	if (m_rsqOnRead) {
		unsigned char uc = directRSP();
		if (m_requireRsq && ((uc & SRQ_VALID) != SRQ_VALID)) {
			int l_poll = serial_poll(); // Do once more to insure we dont overload the cpu.
			if ((l_poll & SRQ_VALID) != SRQ_VALID)	return false; 
		}
	}

	// Later add a while not eoi
	int ret = ni_ibrd(m_devID, m_readBuffer, 2048);

	if (ret & ERR) return false;

	char *p = strchr(m_readBuffer, '\r');
	if (p) *p = '\0';
	p = strchr(m_readBuffer, '\n');
	if (p) *p = '\0';

	reply = m_readBuffer;

#ifdef _CMDS_TO_CERR_
	std::cerr << "Read: " << reply << std::endl;
#endif
	return (reply.size() > 0 ? true : false);
}

bool comm_link::commsWrite(const std::string& command)
{
	if (m_devID < 0) {
		// Try to re-establish communications
		if (!restartComms()) return false;
	}

	std::string sendStr = command;
    sendStr += m_termString;
	int ret = ni_ibwrt(m_devID, (char *) sendStr.c_str(), (long) sendStr.size());

	return ((ret & ERR) ? false : true);
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
#ifdef _CMDS_TO_CERR_
	std::cerr << "Query: ";
#endif

	bool ok = false;
	ok = commsWrite(command);

	if (ok && m_pollOnQuery) {
		int spoll = serial_poll();
		if ((spoll < 0) || ((spoll & SRQ_VALID) != SRQ_VALID)) ok = false;
	}
	bool l_save = m_rsqOnRead;
	m_rsqOnRead = false;
	if (ok) ok = commsRead(reply);
	m_rsqOnRead = l_save;

	return ok;
}
