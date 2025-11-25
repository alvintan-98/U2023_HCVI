#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>
#include <curi_utils_thread.h>
#include <dirent.h>
#include <sstream>
#include <iostream>
#include <fstream>
#include <sys/termios.h>


#define COMMS_NO_ERROR		0
#define COMMS_INIT_FAILED	-1


// Serial Comm Object to communicate with USB adapter
namespace {
class USerialPort
{
public:
    USerialPort(curi::plugins::comms_controller &ctrl);
    ~USerialPort();
    
    bool startSerialPort();
    bool stopSerialPort();
    int writeSerial(const std::string &buffer);
    int readSerial(char *buffer, size_t bufferSize, uint32_t time_ms = 0, uint32_t time_us = 0);
    bool validSerialPort();
    void escSpecialChars(const std::string &buffer, std::string &newbuf);
    void debugSerialPort(bool flag);

private:
    // CR, LF, ESC and PLUS characters have special meaning and
    // must be escaped if present in data
    const char LF;
    const char CR;
    const char ESC;
    const char PLUS;
    const int MAX_TRIES;
    const int USE_PSELECT;
    int m_serialPort;
    std::string m_port;
    curi::plugins::comms_controller &m_ctrl;
    bool m_debugSerial;

    USerialPort();  // private, need comms_controller.
    void common_init();
    void appendTermination(std::string &buffer);
    bool findGPIBDevice();
    bool initDevicePort();
};

    USerialPort::USerialPort(curi::plugins::comms_controller &ctrl) : 
	LF(0x0A), CR(0x0D), ESC(0x1B), PLUS(0x2B), MAX_TRIES(10), USE_PSELECT(1), m_ctrl(ctrl)
{
    common_init();
}

void USerialPort::common_init()
{
    m_port = "/dev/ttyUSB1";
    m_serialPort = -1;
    m_debugSerial = false;
	
    findGPIBDevice();

    std::string value("");
    if (m_ctrl.getS("Port", value)) m_port = value;
    else if (m_ctrl.getS("PORT", value)) m_port = value;
    fprintf(stderr, "PORT: %s\n", m_port.c_str());

}

bool USerialPort::stopSerialPort()
{
    if (m_serialPort > -1)
    {
	close(m_serialPort);
    }
    m_serialPort = -1;

    return true;

}

USerialPort::~USerialPort()
{
    stopSerialPort();
}

bool  USerialPort::startSerialPort()
{
    bool result = false;
    if (m_serialPort > -1) return result;
    m_serialPort = open(m_port.c_str(), O_RDWR | O_NOCTTY | (USE_PSELECT ? 0 :  O_NDELAY));
    
    if (m_serialPort > -1)
	result = true;

    if (m_port.find("/dev/ttyUSB") != std::string::npos)
    {
	initDevicePort();
    }

    return result;

}

void USerialPort::escSpecialChars(const std::string &buffer, std::string &newbuf)
{
    newbuf.clear();

    // CR, LF, ESC and PLUS characters have special meaning and
    // must be escaped if present in data
    for (std::string::const_iterator it = buffer.begin(); it != buffer.end(); ++it)
    {
	if ((*it == CR) || (*it == LF) || (*it == PLUS))
	{
	    newbuf += ESC;
	}
	newbuf += *it;
    }
}

void USerialPort::appendTermination(std::string &buffer)
{
    // append CRLF to end of buffer as serial termination
    buffer += CR;
    buffer += LF;   
}


int USerialPort::writeSerial(const std::string &buffer)
{
    std::string newbuf(buffer);
    appendTermination(newbuf); // append termination to go over serial port.
    int l_written = 0;
    for (int tries = 0; tries < MAX_TRIES; ++tries)
    {
	l_written = ::write(m_serialPort, newbuf.c_str(), newbuf.size());
	if (l_written > 0)  { break; }
	if (errno != EINTR) { break; }
    }
    return l_written;
}

int USerialPort::readSerial(char *buffer, size_t bufferSize, uint32_t time_ms, uint32_t time_us)
{
    int retVal = 0;
    memset(buffer, '\0', bufferSize);  // clear the memory before reading into it.
    if (USE_PSELECT) {
	struct timespec tv;
	tv.tv_sec = time_ms / 1000;
	tv.tv_nsec = (time_ms % 1000) * 1000000;
	tv.tv_sec +=  time_us / 1000000;
	tv.tv_nsec += (time_us % 1000000) * 1000;
	fd_set l_watchFd, l_errFd;
	FD_ZERO(&l_watchFd);
	FD_ZERO(&l_errFd);
	FD_SET(m_serialPort, &l_watchFd);
	FD_SET(m_serialPort, &l_errFd);
	int selMask = 0;
	do {
	    selMask = pselect((1+(int)m_serialPort), &l_watchFd, NULL, &l_errFd, &tv, NULL);
	    if (selMask < 0) {
	   	fprintf(stderr, "readSerial fail pselect errno=%d\n", errno);
	    }
	} while ((selMask < 0) && (EINTR == errno));
	if (selMask < 0)
	    perror("pselect: ");
	else if ((selMask > 0) && (FD_ISSET(m_serialPort, &l_watchFd))) {
	    do {
		retVal = ::read(m_serialPort, buffer, bufferSize);
	        if (m_debugSerial) fprintf(stderr, "readSerial:retVal=%d\n", retVal);
	    } while ((retVal < 1) && (EINTR == errno));
	}
	else if ((selMask > 0) && (FD_ISSET(m_serialPort, &l_errFd))) {
	    if (m_debugSerial) fprintf(stderr, "l_errFD is set\n");
	}
	else {
	    if (m_debugSerial) fprintf(stderr, "pselect timeout selMask:%d sec:%lu nsec:%lu\n", selMask, tv.tv_sec, tv.tv_nsec);
	}
	if ((retVal >= 2) && (buffer[retVal-2] == '\r')) {
	    buffer[retVal-2] = '\0';  // remove "\r\n" from the serial communication.
	    retVal -= 2;  // delete "\r\n" from count.
	}
	else {
	    if (m_debugSerial) fprintf(stderr, "readSerial retVal=%d errno=%d\n", retVal, errno);
	}
    }
    else {
	fprintf(stderr, "readSerial NOT PSELECT\n");
	retVal = ::read(m_serialPort, buffer, bufferSize); // shouldn't get here unless code changes.
	if ((retVal >= 2) && (buffer[retVal-2] == '\r')) {
	    buffer[retVal-2] = '\0';  // remove "\r\n" from the serial communication.
	    retVal -= 2;  // delete "\r\n" from count.	
	}
    }
    
    return retVal;
}

bool USerialPort::validSerialPort()
{
    bool result = false;
    if (m_serialPort > -1)
	result = true;
    return result;

}

bool USerialPort::findGPIBDevice()
{
    bool result = false;
    std::string dirName("/dev/serial/by-id");
    DIR *dir = opendir(dirName.c_str());
    if (NULL == dir) return false;
    
    struct dirent *dent = NULL;
    errno = 0;
    struct dirent entry_;
    for (errno = readdir_r(dir, &entry_, &dent); errno == EINTR || dent != NULL; errno = readdir_r(dir, &entry_, &dent))
    {
	if (errno == EINTR) 
	{
	    errno = 0;
	    continue;
	}
        else if (errno != 0)
            break;
	if (dent->d_name != NULL)
	{
	    if ((strcmp(dent->d_name, ".") != 0) && (strcmp(dent->d_name, "..") != 0))
	    {
		std::string devName(dent->d_name);
		if (devName.find("usb-Prologix_Prologix_GPIB-USB_Controller") != std::string::npos)		    
		{
		    // fprintf(stderr, "devName: %s\n", devName.c_str());
		    // found our gpib device.  Get the descriptor
		    std::string fullName(dirName);
		    fullName.append("/");
		    fullName.append(devName);
		    const int bufSize = 256;
		    char buf[bufSize];
		    int nread = readlink(fullName.c_str(), buf, bufSize);
		    if (nread > 0) 
		    {
			buf[nread] = '\0'; // buf is not terminated so terminate it.
			std::string ttyName(buf);
			// fprintf(stderr, "ttyName: %s\n", ttyName.c_str());
			std::size_t found = ttyName.find_last_of("/\\");
			if (found != std::string::npos)
			{
			    m_port = "/dev/";
			    m_port.append(ttyName.substr(found+1));
			    // fprintf(stderr, "FOUND port: %s\n", m_port.c_str());
			    result = true;
			}
			    
		    }
		    break;  // exit for loop
		}
	    }
	}
    } 
    return result;
}

bool USerialPort::initDevicePort()
{
    // get serial port attributes
    struct termios l_term;
    tcgetattr(m_serialPort, &l_term);
    // fprintf(stderr, "c_iflag:0x%x c_oflag:0x%X c_cflag:0x%X c_lflag:0x%X\n", l_term.c_iflag, l_term.c_oflag, l_term.c_cflag, l_term.c_lflag);

#if 0
#if 0    
    // These are the settings that work.
    l_term.c_iflag = 0x1400;
    l_term.c_oflag = 0;
    l_term.c_cflag = 0xCBD;
    l_term.c_lflag = 0x8A20;
#else
    // These are the original bad settings that don't work.
    l_term.c_iflag = 0x500; 
    l_term.c_oflag = 0;
    l_term.c_cflag = 0xCBD;
    l_term.c_lflag = 0x8A3B;
#endif

    tcsetattr(m_serialPort, TCSANOW, &l_term);

    // read them back
    tcgetattr(m_serialPort, &l_term);
    fprintf(stderr, "c_iflag:0x%x c_oflag:0x%X c_cflag:0x%X c_lflag:0x%X\n", l_term.c_iflag, l_term.c_oflag, l_term.c_cflag, l_term.c_lflag);
#endif

    // Now set it to good settings
    l_term.c_iflag &= ~(ICRNL | INLCR); // turn off translating CR to LF and LF to CR.
    l_term.c_lflag &= ~(ISIG | ICANON | ECHO | ECHOE); // turn off signals, connical, echo, and erase mode.
    // fprintf(stderr, "c_iflag:0x%X c_lflag:0x%X\n", l_term.c_iflag, l_term.c_lflag);
    tcsetattr(m_serialPort, TCSANOW, &l_term);
    // read them back
    tcgetattr(m_serialPort, &l_term);
    // fprintf(stderr, "c_iflag:0x%x c_oflag:0x%X c_cflag:0x%X c_lflag:0x%X\n", l_term.c_iflag, l_term.c_oflag, l_term.c_cflag, l_term.c_lflag);

    return true;
}

void USerialPort::debugSerialPort(bool flag)
{
    m_debugSerial = flag;
}

} // namespace
// End of Serial Comm object.

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);



#define SRQ_MASK	(0x7F)
#define SRQ_VALID	(0x40)
// #define _CMDS_TO_CERR_


class comm_link : public curi::plugins::comms {
private:
    curi::plugins::comms_controller& m_ctrl;
    USerialPort m_serialPort;
    int m_boardID;
    std::map<int, int> m_devID;
    uint32_t m_pad;
    uint32_t m_sad;
    bool m_readOnClear;
    std::string m_termString;
    bool m_pollOnQuery;
    bool m_use_clr;
    bool m_showInfo;
    bool m_rsqOnRead;
    bool m_requireRsq;
    bool m_useRemoteEnable;
    int m_maxFullClearRetry;
    bool m_readdr;
    uint32_t m_rdTimeout_ms;
    uint32_t m_spTimeout_ms;
    bool m_debugPrologix;
    bool m_readFromQuery;
    bool m_forceMultipleReads;
    curi::plugins::EQUIP_CMDS_FILTER*	m_pfuncFilter;
    std::vector<std::string>  m_fifoCash;
    curi::utilities::CmutexCtrl m_fifoCashMutex;


public:
    comm_link(curi::plugins::comms_controller& ctrl);
    ~comm_link() {
	clearDeviceID(true);
	closeBoard(m_boardID, m_useRemoteEnable);
    }

    bool closeBoard(int &boardID, bool useRemoteEnable) {
	if (boardID > -1) {
	    boardID = -1;
	}
	return true;
    }


    bool getDeviceID(int &devID) {
        bool ok = false;
        ok = ((devID = initDeviceComms(false)) > -1);
        if (devID < 0) {
	    if (restartComms()) ok = ((devID = initDeviceComms(false)) > -1);
	}
        return ok;
    }

    bool clearDeviceID(bool clearAll = false) {
        if (clearAll) {
	    m_devID.clear();
        }
        else {
	    unsigned int thisThread = (unsigned int) THIS_THREAD();
	    std::map<int, int>::iterator iter = m_devID.find(thisThread);
	    if (m_devID.end() != iter) {
		m_devID.erase(iter);
	    }
        }
        return true;
    }

    unsigned char directRSP(void);
    int serial_poll(void);
    std::string& termination(const std::string& term);
    std::string& termination(void) { return m_termString; }
    void convertTermination(void);
    bool pollOnQuery(void) { return m_pollOnQuery; }
    bool pollOnQuery(bool doPoll) { m_pollOnQuery = doPoll; return m_pollOnQuery; }

    bool initBoardComms(bool forceInit = false);
    int  initDeviceComms(bool forceInit = false);

    // Overloaded curi::plugins::comms class functions.
    bool initComms(void);
    bool clearComms(bool fullClear);

    bool settingUpdated(const std::string& token);

    bool commsRead(std::string& reply);
    bool commsWrite(const std::string& command);
    bool commsQuery(const std::string& command, std::string& reply);

    bool directCommand(const std::string& command, std::string& reply);
    bool directCommand(const std::string& command, CURI_LONG& reply);
    bool directCommand(const std::string& command, unsigned char& reply);
    bool setEquipCallback(const std::string& what, void* funcPtr);
private:
    bool testBoolSetting(const std::string& setting, bool defSetting = false);
    bool restartComms(void);
    bool readPort(std::string& reply);

};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl), m_serialPort(ctrl)
{
    m_boardID = -1; 
    m_pad = 0;
    m_sad = 0;
    m_termString = "\r\n";
    m_pollOnQuery = false;
    m_use_clr = false;
    m_readOnClear = true;
    m_rsqOnRead = false;
    m_requireRsq = false;
    m_useRemoteEnable = false;
    m_maxFullClearRetry = 50;
    m_readdr = false;
    m_rdTimeout_ms = 5000;  // read timeout 5s
    m_spTimeout_ms = 5000; //  serial poll timeout
    m_debugPrologix = false;
    m_readFromQuery = false;
    m_forceMultipleReads = false;
    m_maxFullClearRetry = 0;
    m_pfuncFilter = NULL;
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

// Splitting Board and device comms init, this will allow for per thread
// device init.

bool comm_link::initBoardComms(bool forceInit)
{
    if (m_serialPort.validSerialPort() == true) {
	if (!forceInit) return true;
	else m_serialPort.stopSerialPort();
    }
    
    bool ok = m_serialPort.startSerialPort();
    if (ok) m_serialPort.debugSerialPort(m_debugPrologix);

    if (ok) {
	m_serialPort.writeSerial("++mode 1");
	m_serialPort.writeSerial("++auto 0");  // switch to listen after talk.
	m_serialPort.writeSerial("++ifc");  // send InterfaceClear to make this CIC.
    }

    return ok;
}

int comm_link::initDeviceComms(bool forceInit)
{
    unsigned int thisThread = (unsigned int) THIS_THREAD();
    std::map<int, int>::iterator thisThreadDeviceID = m_devID.find(thisThread);
    if (m_devID.end() != thisThreadDeviceID) {
        if (!forceInit) return thisThreadDeviceID->second;
        m_devID.erase(thisThreadDeviceID);
    }

    initBoardComms(false);

    int devID = 1;
    std::string value("");

    // The EOS Character is appened to reads from gpib when EOTEnable is set to 1.
    unsigned int eos = (unsigned int)m_ctrl.getValue("EOSChar", 0xA);  //0xA

    unsigned int eoi = (unsigned int)m_ctrl.getValue("sendEOI", 1);  // default is to send EIO on WRITES.
    
    m_pad    = m_ctrl.getValue("PrimaryAddress", 1);
    m_sad = m_ctrl.getValue("SecondaryAddress", 0) + 96;

    unsigned int eot_enable =  (unsigned int)m_ctrl.getValue("EOTEnable", 0);

    // Get the timout values if they exist
    m_rdTimeout_ms =  (uint32_t)m_ctrl.getValue("ReadTimeout_ms", 5000); // derfault to 5s
    m_spTimeout_ms =  (uint32_t)m_ctrl.getValue("SerialPollTimeout_ms", 5000); // default to 5s
    //fprintf(stderr, "timeout:%d %d\n",  m_rdTimeout_ms,  m_spTimeout_ms);

    std::stringstream ssaddr;
    ssaddr << "++addr " << m_pad << " " << m_sad;
    m_serialPort.writeSerial(ssaddr.str());

    // Write EOT to append nothing
    m_serialPort.writeSerial("++eos 3");

    // Write to EOS Characater.
    std::stringstream eot_char_cmd;
    eot_char_cmd << "++eot_char " << eos;
    m_serialPort.writeSerial(eot_char_cmd.str());

    // Write the eot_enable.
    std::stringstream eot_en;
    eot_en << "++eot_enable " << eot_enable;
    m_serialPort.writeSerial(eot_en.str());

    // Enable EOI assertion with last character
    std::stringstream eoi_en;
    eoi_en << "++eoi " << eoi;
    m_serialPort.writeSerial(eoi_en.str());

    // Get READDR value, default is 0;
    m_readdr = false;
    if (m_ctrl.getS("READDR", value)) {
	if (value.compare("0") != 0) m_readdr = true;		
    }
    
    m_devID[thisThread] = devID;
    return devID;
}

bool comm_link::initComms(void)
{
    if (!m_ctrl.getS("Termination", m_termString)) termination(std::string("\r\n"));
    else convertTermination();

    std::string value("");

    if (m_ctrl.getS("Full Clear Retry Count", value)) {
	if (sscanf(value.c_str(), "%d", &m_maxFullClearRetry) != 1) m_maxFullClearRetry = 50;
	if (m_maxFullClearRetry < 0) m_maxFullClearRetry = 0;
    }


    m_rsqOnRead = testBoolSetting("RSQ On Read", false);
    m_requireRsq = testBoolSetting("Require RSQ", false);
    m_readOnClear = testBoolSetting("Read On Clear", true);
    m_use_clr = testBoolSetting("USE_IBCLR", false);
    m_forceMultipleReads = testBoolSetting("Force Multiple Reads", false);
    m_debugPrologix = testBoolSetting("Debug Prologix", false);
    pollOnQuery(testBoolSetting("PollOnQuery", false));

    m_fifoCashMutex.access();
    m_fifoCash.clear();
    m_fifoCashMutex.release();

    if (initDeviceComms(false) > -1) {
	return clearComms(true); // checks devID to prevent recursion.
    }

    return false;
}


bool comm_link::restartComms(void)
{
    bool ok = true;
    if (m_ctrl.errorCode() == COMMS_INIT_FAILED) {
	m_ctrl.setError(COMMS_NO_ERROR, ""); // Clear the error first, so we can use the new error on next pass if needed.
        clearDeviceID(true);
	//		closeBoard(m_boardID, m_useRemoteEnable); // Need to decide if the board needs to be re-init
	ok = initComms();
	if (!ok) _SLEEP_MSEC_(50); // Just to slow things down a little.
    }
    return ok;
}

bool comm_link::clearComms(bool fullClear)
{
    int devID = -1;
    if (!getDeviceID(devID)) return false;

    if (m_use_clr) {
	m_serialPort.writeSerial("++clr");
	_SLEEP_MSEC_(1); // Just to slow things down a little.
    }

    if (fullClear) {
	std::string reply;

	int readRet = 1;
	int l_tryCnt = 0;
	while ((!m_maxFullClearRetry || (l_tryCnt < m_maxFullClearRetry)) && ((directRSP() & SRQ_VALID) || (readRet > 0))) {
	    if (m_readOnClear) readRet = commsRead(reply);
	    else readRet = 0;
	    if (m_use_clr) {
		m_serialPort.writeSerial("++clr");
		_SLEEP_MSEC_(1); // Just to slow things down a little.
	    }
	    l_tryCnt++;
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

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
    bool ok = true;

    if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
	int iReply = serial_poll();
	char buf[128];
	sprintf(buf, "%d", iReply);
	reply = buf;
    }
    else if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
	unsigned char cReply = directRSP();
	char buf[128];
	sprintf(buf, "%d", (unsigned int) cReply);
	reply = buf;
    }
    else if   (_STRNICMP_("IBCLR", command.c_str()) == 0) {
	int devID = -1;
	ok = getDeviceID(devID);
	if (ok) {
	    m_serialPort.writeSerial("++clr");
	    _SLEEP_MSEC_(1); // Just to slow things down a little.
	    char buf[128];
	    sprintf(buf, "%ul", 1); // jp HELP, not sure what to return.
	    reply = buf;
	}
    }
    else ok = false;

    return ok;
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
    bool ok = true;

    if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) reply = serial_poll();
    else if (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
	reply |= (int32_t)((uint32_t) directRSP());
    }
    else if   (_STRNICMP_("IBCLR", command.c_str()) == 0) {
        int devID = -1;
	ok = getDeviceID(devID);
	if (ok) {
	    reply = 1;
	    m_serialPort.writeSerial("++clr");
	    _SLEEP_MSEC_(1); // Just to slow things down a little.
	}
    }
    else ok = false;

    return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
    bool ok = true;

    if        (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) reply = directRSP();
    else if   (_STRNICMP_("IBCLR", command.c_str()) == 0) {
        int devID = -1;
	ok = getDeviceID(devID);
	if (ok) {
	    reply = '1';
	    m_serialPort.writeSerial("++clr");
	    _SLEEP_MSEC_(1); // Just to slow things down a little.
	}
    }
    else ok = false;
    return ok;
}

unsigned char comm_link::directRSP(void)
{
    //  fprintf(stderr, "In direcRSP\n");
    const uint32_t rlen = 2048;
    char rsp[rlen]; 
    char rval = '\0';
    std::string l_readBuffer_str="";
    m_serialPort.writeSerial("++spoll");
    int num_read = 0;
    uint32_t l_ms_delay = m_spTimeout_ms; // initially wait 5s.
    while (num_read < 1) {  // need to read something from serial_poll.
	num_read = m_serialPort.readSerial(rsp, rlen, l_ms_delay);
    }
    l_readBuffer_str.append(rsp);

    // Now see if there's more data to read
    bool continue_read = false;
    l_ms_delay = 1; // speed it up since data should already be there.
    uint32_t l_us_delay = 0; // speed it up since data should already be there.
    do {
	continue_read=false;
	int ret = m_serialPort.readSerial(rsp, rlen-1, l_ms_delay, l_us_delay);

	if(ret > 0) { // There may be more to read.
	    continue_read = true;
	    l_readBuffer_str.append(rsp);
	}
    } while (continue_read);
	
    // fprintf(stderr, "directRSP:%d %s\n", num_read, l_readBuffer_str.c_str());
    if (num_read > 0) {
	rval = (unsigned char)(atoi(l_readBuffer_str.c_str()) & 0xFF);
    }
    else fprintf(stderr, "directRSP num_read=%d\n", num_read);
    return rval;
}

int comm_link::serial_poll(void)
{
    // fprintf(stderr, "serial_poll request\n");
    const uint32_t rlen = 2048;
    char rsp[rlen]; 
    int retPoll = 0;
    std::string l_readBuffer_str="";
    m_serialPort.writeSerial("++spoll");
    int num_read = 0;
    uint32_t l_ms_delay = m_spTimeout_ms; // initially wait 5s.
    while (num_read < 1) {  // need to read something from serial_poll.
	num_read = m_serialPort.readSerial(rsp, rlen, l_ms_delay);
    }
    l_readBuffer_str.append(rsp);
   
    // Now see if there's more data to read
    bool continue_read = false;
    l_ms_delay = 1; // speed it up since data should already be there.
    uint32_t l_us_delay = 0; // speed it up since data should already be there.
    do {
	continue_read=false;
	int ret = m_serialPort.readSerial(rsp, rlen-1, l_ms_delay, l_us_delay);

	if(ret > 0) { // There may be more to read.
	    continue_read = true;
	    l_readBuffer_str.append(rsp);
	}
    } while (continue_read);

    if (m_debugPrologix) fprintf(stderr, "serial_poll: %d %s\n", num_read, l_readBuffer_str.c_str());
    if (num_read > 0) {
	retPoll = (unsigned char)(atoi(l_readBuffer_str.c_str()) & 0xFF);
    }
    else fprintf(stderr, "serial_poll num_read=%d\n", num_read);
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
    bool result = false;
    int devID = -1;
    if (!getDeviceID(devID)) return false;

    // See if we have a commands waiting in fifo cache
    bool fromCache = false;
    m_fifoCashMutex.access();
    if((0 < m_fifoCash.size()) && (m_readFromQuery == false))
    {
	std::vector<std::string>::iterator iter = m_fifoCash.begin();
	reply = *iter;
	m_fifoCash.erase(iter);
	fromCache = true;
	result = true;
    }
    m_fifoCashMutex.release();

    
    if (fromCache == false)
    {
	// Nothing in the cache so lets do a read
	// If force multiple reads then do it until nothing more to read
	// If the read came from a query then there may be more than 1 reply to get.
	// In the case of more than 1 reply then we cache the unsolicated one.
	if (m_forceMultipleReads == true)
	{
	    uint32_t l_spTimout_ms = m_spTimeout_ms; // cache this to put it back
	    uint32_t l_rdTimeout_ms = m_rdTimeout_ms;  // cache this to put it back
	    bool l_rsqOnRead = m_rsqOnRead;
	    int loop_cnt = 0;
	    bool l_loopDone = false;
	    bool l_result = false;
	    while (l_loopDone == false)
	    {
		if (m_debugPrologix) fprintf(stderr, "loop_cnt: %d\n", loop_cnt);
		std::string str;
		if (loop_cnt == 0)
		{
		    l_result = readPort(reply);
		    result = l_result;  // return the result of the first read.
		}
		else
		{
		    l_result = false;  // reset it each time thru the loop.

		    // need serial poll to tell us that data is available.
		    bool validSRQ = false;
		    if (m_pollOnQuery == true)
		    {
			m_spTimeout_ms = 10; // wait 10ms for sp respone.
			int spoll = serial_poll();
			if (spoll < 0) l_loopDone = true;
			else if ((spoll & SRQ_VALID) != SRQ_VALID) 
			{	
			    if (m_debugPrologix) fprintf(stderr, "commsRead ValidSRQ FALSE.\n");
			    l_loopDone = true;
			}
			else validSRQ = true;
		    }
		
		    if ((m_pollOnQuery == false) || (validSRQ == true)) 
		    {
			m_rsqOnRead = false;
			m_rdTimeout_ms = 10; // wait up to 10ms for read..
			l_result = readPort(str);
		    }

		    // Now determine if we cache the read.
		    if (l_result == true)
		    {
			// read something so need to cache something.
			m_fifoCashMutex.access();
			// Cache the unsolicited message if we know to look for them.
			// Otherwise cache the ones after the first read.
			if(NULL == m_pfuncFilter || m_pfuncFilter(str.c_str()))
			{
			    m_fifoCash.push_back(str);
			}
			else // cache the first reply and send this one.
			{
			    m_fifoCash.push_back(reply);
			    reply = str;
			}
			m_fifoCashMutex.release();			
		    }
		}
	    
		if (l_result == false)
		{
		    l_loopDone = true; // Get out of while loop if we read nothing.
		}
		loop_cnt++;
	    }
	    m_spTimeout_ms = l_spTimout_ms; // restore back.
	    m_rdTimeout_ms = l_rdTimeout_ms; // restore back
	    m_rsqOnRead = l_rsqOnRead; // restore back
	}	
	else
	{
	    result = readPort(reply);
	}
    }
    if (m_debugPrologix) fprintf(stderr, "commsRead:%s\n", reply.c_str());
    return result;
}


bool comm_link::readPort(std::string& reply)
{
    int devID = -1;
    if (!getDeviceID(devID)) return false;

    const uint32_t rdBufLen = 2048;
    char l_readBuffer[rdBufLen];

    memset(l_readBuffer, 0, rdBufLen);

    if (m_rsqOnRead) {
	unsigned char uc = directRSP();
	if (m_requireRsq && ((uc & SRQ_VALID) != SRQ_VALID)) {
	    int l_poll = serial_poll(); // Do once more to insure we dont overload the cpu.
	    if ((l_poll & SRQ_VALID) != SRQ_VALID)	return false; 
	}
    }

    if (m_readdr) { // set the address again before read
	std::stringstream ssaddr;
	ssaddr << "++addr " << m_pad << " " << m_sad;
	m_serialPort.writeSerial(ssaddr.str());
    }
	    
    bool continue_read=false;
    std::string l_readBuffer_str="";
    int ret = 0;
    uint32_t l_ms_delay = m_rdTimeout_ms; // initially wait 5s.
    uint32_t l_us_delay = 0; // initially wait 5s.
    m_serialPort.writeSerial("++read eoi");	
    do {
	continue_read=false;
	ret = 0;
	ret = m_serialPort.readSerial(l_readBuffer, rdBufLen-1, l_ms_delay, l_us_delay);
	// fprintf(stderr, "commsRead: %d %s\n", ret, l_readBuffer);

	if(ret > 0) { // There may be more to read.
	    continue_read=true;
	    l_ms_delay = 1; // speed it up since data should already be there.
	    l_us_delay = 0; // speed it up since data should already be there.
	    l_readBuffer_str.append(l_readBuffer);
	}
    } while (continue_read);
	
    // fprintf(stderr, "commsRead Final: %s\n", l_readBuffer_str.c_str());

    std::string::size_type crlf_found=l_readBuffer_str.find('\r');
    if(crlf_found!=std::string::npos) 
	l_readBuffer_str.erase(crlf_found,1);
	
    crlf_found=l_readBuffer_str.find('\n');
    if(crlf_found!=std::string::npos) 
	l_readBuffer_str.erase(crlf_found,1);

    reply=l_readBuffer_str;
	
    return (reply.size() > 0 ? true : false);
}

bool comm_link::commsWrite(const std::string& command)
{
    int devID = -1;
    if (!getDeviceID(devID)) return false;

    std::string cmdStr = command;
    cmdStr += m_termString;

    if (m_readdr) { // set the address again before read
	std::stringstream ssaddr;
	ssaddr << "++addr " << m_pad << " " << m_sad;
	m_serialPort.writeSerial(ssaddr.str());
    }

    std::string sendStr("");
    if (m_debugPrologix) fprintf(stderr, "commsWrite: %s\n", command.c_str());
    m_serialPort.escSpecialChars(cmdStr, sendStr);
    int ret = m_serialPort.writeSerial(sendStr);

    return ((ret < 0) ? false : true);
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
    bool ok = false;
    ok = commsWrite(command);

    if (ok && m_pollOnQuery) {
	int cnt = 0;
	const int MAX_CNT = 10;
	bool done = false;
	while(!done) {
	    cnt++;
	    int spoll = serial_poll();
	    if (spoll < 0) return false;
	    else if (((spoll & SRQ_VALID) != SRQ_VALID) && (cnt >= MAX_CNT)) ok = false;
	    else if ((spoll & SRQ_VALID) != SRQ_VALID) done = true;
	    else _SLEEP_MSEC_(1); // Just to slow things down a little.
	}
	// fprintf(stderr, "commsQuery cnt:%d\n", cnt);
    }
    bool l_save = m_rsqOnRead;
    m_rsqOnRead = false;
    m_readFromQuery = true;
    if (ok) ok = commsRead(reply);
    m_rsqOnRead = l_save;
    m_readFromQuery = false;

    return ok;
}

bool comm_link::setEquipCallback(const std::string& what, void* funcPtr)
{
    if(0 == strcmp("EQUIP_CMDS_FILTER", what.c_str()))
    {
	m_pfuncFilter = (curi::plugins::EQUIP_CMDS_FILTER*)funcPtr;
    }
    return true;
}
