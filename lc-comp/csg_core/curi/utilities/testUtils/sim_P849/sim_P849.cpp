// emulateTTL_Test.cpp : Defines the entry point for the console application.
//

#define CMOS_CURI_EXPORTS

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>

#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include <curi_utils_serial.h>
#include <argSwitches.h>


#include <iostream>
#include <fstream>

int mutexCtrl::m_uniqueCounter = 0;

#define PORT_BUFFER_SIZE	4096

#if (defined(WIN32) || defined(_WINDOWS))
#define READ_PORT "Dev1/port0"
#define WRITE_PORT "Dev1/port1"
#define PORT_BUFFER_START	0
#define PORT_BUFFER_END		(4096/2)
#define PULSE_COUNT			100
#define INFO_FILE			"pulseInfo_win.txt"
#define DO_READ				1
#define DO_WRITE			1
#else
#define READ_PORT "Dev1/port1"
#define WRITE_PORT "Dev1/port0"
#define PORT_BUFFER_START	(4096/4)
#define PORT_BUFFER_END		((4096/4)*3)
// Allow Linux to run for a while so I can see what is happening on the other end
#define PULSE_COUNT			10000
#define INFO_FILE			"pulseInfo_lnx.txt"
#define DO_READ				0
#define DO_WRITE			1
#endif


bool setMxErrorStr(int e);

class threadPortInfo : public curi::utilities::CThreadCallback {
private:
	curi::utilities::CThread m_thread;
	curi::utilities::CSerialPort m_port;

public:
	threadPortInfo() {}
	virtual ~threadPortInfo() {
		m_port.stopPort();
	}


	curi::utilities::CSerialPort& port(void) { return m_port; }

    bool start(const std::string& whichPort, const std::string& baudRate) {
        m_thread.setCallback(this);
        m_port.stxEtx(true);
        m_port.termination("");
		m_port.baud(baudRate);
        m_port.startPort(whichPort);
        return m_thread.start();
    }
	bool stop(void) { m_thread.stop(); return m_port.stopPort(); }

private:
	bool run(void) {
		std::string data("");
        std::cout << "Running listener thread" << std::endl;
		while (!stopRequested()) {
			if (m_port.read(data) > 0) std::cout << "Read: " << data << std::endl;
		}
		return true;
	}
};

class cmdArgs : public  utilities::args::argSwitches {
public:
	cmdArgs() {}
	cmdArgs(int argc, char **argv) { scanArgs(argc, argv); }
	virtual ~cmdArgs() {}

	bool scan(int argc, char **argv) { return scanArgs(argc, argv); }
    bool initArgList(void) {
		addArg("p", "port", "Specifies the serial port", true, "port");
        addArg("b", "baud", "Specifies the baud rate", true, "baud");
        addArg("pa", "parity", "Specifies the parity", true, "parity");
        addArg("s", "stop", "Specifies the stop bit", true, "stop");
		return true;
	}

	const std::string& port(const std::string& defaultPort) {
		if (!isSet("port")) return defaultPort;
		return getArg("port");
	}
    const std::string& baudRate(const std::string& defaultBaud) {
        if (!isSet("baud")) return defaultBaud;
        return getArg("baud");
    }
};



int main(int argc, char* argv[], char* envP[])
{
	threadPortInfo l_p849;

	cmdArgs l_args(argc, argv);

	l_p849.start(l_args.port(CURI_SERIAL_PORT_STR), l_args.baudRate("9600"));

	std::string inStr("");

	while (std::getline(std::cin, inStr) > 0) {
        std::cout << "Write: " << inStr << std::endl;
		l_p849.port().write(inStr);
        if (l_p849.port().errorCode() != 0) std::cout << l_p849.port().errorCode() << ": " << l_p849.port().errorStr() << std::endl;
	}

	l_p849.stop();

	return 0;
}

