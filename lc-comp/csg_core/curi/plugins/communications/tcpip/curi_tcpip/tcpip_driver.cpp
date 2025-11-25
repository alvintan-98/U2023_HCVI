#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include <iostream>

#if (defined(WIN32) || defined(_WINDOWS))
	#include <fcntl.h>
	#include <sys/types.h>
	#include <signal.h>
#ifndef CURI_PLATFORM_USE_WINDOWS_H
	#include <afxmt.h>
	#include <winsock2.h>
#endif
	#include <time.h>
#ifndef CURI_PLATFORM_USE_WINDOWS_H
	#include <afxsock.h>
	#include <windows.h>
#endif
	#include <conio.h>
	#include <process.h>
	#define SIGPIPE (0)
#ifdef CURI_PLATFORM_USE_WINDOWS_H
	#ifndef socklen_t
		#define socklen_t int
	#endif
#else
	#if (_MSC_VER <= 1200)
        // It seams that Visual Studion 6 does not understand socklen_t
        #define socklen_t int
    #endif
#endif
#else

	#include <unistd.h>
	#include <sys/errno.h>
	#include <fcntl.h>
	#include <sys/types.h>
	#include <sys/socket.h>
    #include <netinet/in.h> // For struct sockaddr_in
    #include <arpa/inet.h> // For inet_<> functions.
    #include <netdb.h> // For hostent structure
	#include <signal.h>
#endif

#if (defined(WIN32) || defined(_WINDOWS))
	#define SEND_DATA_PARAM ,0
	#define TD_SOCKET	SOCKET
	#define CLOSE_SOC_DEF	closesocket
	#define READ_SOCKET(s, b, l) recv(s, b, l, 0)
	#define CURI_HOSTENT_PTR LPHOSTENT
	#define SOCKOPT_TYPE char *
#ifdef CURI_PLATFORM_USE_WINDOWS_H
	#define SOCKET_SHUTDOWN_METHOD 1
#else
	#define SOCKET_SHUTDOWN_METHOD SD_SEND
#endif
#else
	#define SEND_DATA_PARAM
	#define CLOSE_SOC_DEF close
	#define READ_SOCKET(s, b, l) recv(s, b, l, 0)
	// #define READ_SOCKET(s, b, l) read(s, b, l)
	#define TD_SOCKET	int
	#define CURI_HOSTENT_PTR struct hostent *
	#define SOCKOPT_TYPE void *
	#define SOCKET_SHUTDOWN_METHOD SHUT_WR
#endif


#define MAX_SOCKET_BLOCK_SIZE   1024


void CLOSE_SOCKET(TD_SOCKET s);
CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);



void CLOSE_SOCKET(TD_SOCKET s)
{
	if ((int32_t)s > -1) {
		CLOSE_SOC_DEF(s);
	}
	 s = (TD_SOCKET) -1;
}

namespace curi {
	namespace plugins {
		class socketPort : public curi::utilities::CThreadCallback {
		private:
#if (defined(WIN32) || defined(_WINDOWS))
			WSADATA wsaData;
#endif
			TD_SOCKET m_socket;
			TD_SOCKET m_activeSocket;
			bool m_serverMode;
			struct sockaddr_in m_serv_addr;

			int32_t m__errorCode;

			unsigned int m_port;
			std::string m_ipAddr;
			std::string m_FQN;
			bool m_useFQN;
			std::string m_termination;

			std::string m__errorStr;
			int32_t& m_errorCode;
			std::string& m_errorStr;
			bool m_localHostOnly;
			bool m_FQN_converted;

			curi::utilities::CDataStack m_readStack;
			curi::utilities::CThread m_readThread;
			bool m_stopStackRead;
			int32_t m_timeout;


		public:

			socketPort(void): m_errorCode(m__errorCode), m_errorStr(m__errorStr) { common_init();}
			socketPort(int32_t& eCode, std::string& eStr): m_errorCode(eCode), m_errorStr(eStr) { common_init();}
			virtual ~socketPort() {

				m_readThread.stop();
				if ((int32_t) m_socket > -1) {
					CLOSE_SOCKET(m_socket);
				}
#if (defined(WIN32) || defined(_WINDOWS))
				WSACleanup();
#endif
			}
			void clear(void)  {}

			const std::string& termination(void) { return m_termination;}
			bool targetLookup(void) { return m_useFQN;}	// True if use FQN, false if use ipAddr
			unsigned int port(void) { return m_port;}
			bool mode(void) { return m_serverMode;}	// True if server, false if client
			const std::string&  targetFqn(void) { return m_FQN;}
			const std::string&  ipAddr(void) { return m_ipAddr;}
			bool localHostOnly(void) { return m_localHostOnly;}

			bool termination(const std::string& v) {return(convTerm(v).compare(v) ==  0 ? true : false);}
			bool targetLookup(const std::string& v)  { m_useFQN = ((_STRNICMP_("TARGET_FQN", v.c_str()) ==  0) ? true : false); return true;}
			bool port(const std::string& v)  { return((sscanf(v.c_str(), "%d", &m_port) == 1) ? true : false);}
			bool mode(const std::string& v)  { m_serverMode = ((_STRNICMP_("SERVER", v.c_str()) ==  0) ? true : false); return true;}
			bool targetFqn(const std::string& v) { m_FQN = v; m_FQN_converted = false; return true;}
			bool ipAddr(const std::string& v) { m_ipAddr = v; m_FQN_converted = false; return true;}
			bool localHostOnly(const std::string& v)  { m_localHostOnly = ((_STRNICMP_("TRUE", v.c_str()) ==  0) ? true : false); return true;}
			int32_t timeout(int32_t t)  { m_timeout = t; return m_timeout; }
			int32_t timeout(void)  { return m_timeout; }


			int32_t errorCode(void) { return m_errorCode;}
			const std::string& errorStr(void) { return m_errorStr;}

			bool writeSocket(const std::string& data) {
				if ((int32_t) m_socket < 1) {
					m_errorCode = -1;
					m_errorStr = "No top level socket";
					return false;
				}

				if ((int32_t) m_activeSocket < 1) {
					m_errorCode = -4;
					m_errorStr = "No active socket";
					return false;
				}

				std::string l_outData = data + m_termination;
#if 1
                int l_sendCount = 0;
                int l_currentSendCount = 0;

                const char* l_curPos = l_outData.c_str();
                int l_dataRemaining = (int) l_outData.size();

                do {
                    if (l_dataRemaining > MAX_SOCKET_BLOCK_SIZE) {
                        l_dataRemaining -= MAX_SOCKET_BLOCK_SIZE;
                        l_currentSendCount = send(m_activeSocket, l_curPos, MAX_SOCKET_BLOCK_SIZE, 0 );
                        if (l_currentSendCount != MAX_SOCKET_BLOCK_SIZE) l_dataRemaining = 0; // Simple breakout
                        else {
                            l_sendCount += l_currentSendCount;
                            l_curPos += MAX_SOCKET_BLOCK_SIZE;
                        }
                    }
                    else {
                        l_currentSendCount = send(m_activeSocket, l_curPos, l_dataRemaining, 0 );
                        if (l_currentSendCount == l_dataRemaining) l_sendCount += l_currentSendCount;
                        l_dataRemaining = 0; // Terminate after any send
                    }

                } while (l_dataRemaining && (l_currentSendCount > 0));
                return (l_sendCount == (int) l_outData.size());
#else
                // It has been found that large sends (over 1k) can cause network data loss issues, splitting
                // send into multiple 1k blocks as needed.
				return((send(m_activeSocket, l_outData.c_str(), (int) l_outData.size(),0 ) == (int) l_outData.size()) ? true : false);
#endif
			}

			bool startSocket(bool startThread = true) {
				if ((int32_t) m_socket > -1) {
					CLOSE_SOCKET(m_socket);
				}

				if (!m_localHostOnly && m_useFQN && !m_FQN_converted) {
					CURI_HOSTENT_PTR l_Host = gethostbyname(m_FQN.c_str());
					if ((CURI_HOSTENT_PTR) NULL != l_Host) {
						in_addr ia;
						memcpy( &ia, l_Host->h_addr_list[0], l_Host->h_length);
						char *ip = inet_ntoa(ia);
						if (ip) m_ipAddr = ip;
					}
					m_FQN_converted = true; // do not check fail status from above, if it fails, just fallback.
				}

				try {
					m_socket = socket(AF_INET, SOCK_STREAM, 0);
				}
				catch (...) {
					m_errorCode = -1;
					m_errorStr = "SOCKET ERROR, Failed to create top level socket.";
					return false;
				}


				memset(&m_serv_addr, 0, sizeof(m_serv_addr));

				m_serv_addr.sin_family = AF_INET;

				if (m_localHostOnly) {
					m_serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
				}
				else {
					m_serv_addr.sin_addr.s_addr = (m_serverMode ? htonl(INADDR_ANY) : inet_addr(m_ipAddr.c_str()));
				}

				m_serv_addr.sin_port = htons(m_port);

				bool ok = true;

				if (m_serverMode) {
					const int l_on = 1;
					setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, (SOCKOPT_TYPE)&l_on, sizeof(l_on));
					if (bind(m_socket, (struct sockaddr *)&m_serv_addr, sizeof(m_serv_addr)) < 0) {
						m_errorCode = -2;
						m_errorStr = "Failed to bind to socket";
						ok = false;
					}
					if (ok) {
						try {
                    					if (listen(m_socket, 1) < 0) {
                        					m_errorCode = -3;
                        					m_errorStr = "Failed to set listeners on socket";
                        					ok = false;
                    					}
                				} catch (...) { ok = false; }
					}


				}


				m_stopStackRead = false;
				// Check if we are in the thread already, if so, don't bother starting it.
				if (startThread && ok) ok = m_readThread.start();

				if (!ok) {
					CLOSE_SOCKET(m_socket);
					m_socket = (TD_SOCKET) -1;
				}

				return ok;
			}

			size_t readSocket(std::string& data) {
				size_t readLen = 0;
				bool breakout = false;
				while (!breakout && !m_stopStackRead) {	// put in stop event here also.
					if (m_readStack.pop(data, m_timeout)) {
						if (m_termination.length() > 0) {
							size_t termPos = data.find(m_termination);
							if (termPos != std::string::npos) {
								// Generally this will only find special case termninations as
								// \r & \n would have already be removed by the CDataStack class.
								data = data.substr(0, termPos);
							}
						}
						readLen = data.length();
						breakout = true;
					}
					else if (m_timeout) breakout = true; // Failed read, but timeout occoured.
				}
				return readLen;
			}


                        bool haveData(bool doWait = true) {
                            if (!doWait) return (m_readStack.size() > 0);
                            std::string l_data;
                            return m_readStack.peek(l_data, m_timeout);
                        }

		private:
			void common_init(void) {
				m__errorCode = 0;
				m__errorStr = "";
				m_serverMode = false;
				m_activeSocket = (TD_SOCKET) -1;
				m_useFQN = false;
				m_port = 8080;
				m_ipAddr = "127.0.0.1";
				m_FQN = "localhost";
				m_termination = "";
				m_socket = (TD_SOCKET) -1;
				m_localHostOnly = false;
				m_stopStackRead = false;
				m_readThread.setCallback(this);
				m_FQN_converted = false;
				m_timeout = 10; // timeout in ms

#if (defined(WIN32) || defined(_WINDOWS))
				WORD l_wVersionRequested;

				l_wVersionRequested = MAKEWORD(2, 2);
				WSAStartup(l_wVersionRequested, &wsaData);
#endif

			}

			const std::string& convTerm(const std::string& term) {
				m_termination = "";
				if (term.size() > 0) {
					size_t i;
					for (i = 0; i < term.size(); i++) {
						if (term[i] == '\\') {
							i++;
							if (i < term.size()) {
								if ((term[i] == 'r') || (term[i] == 'R')) m_termination += "\r";
								else if ((term[i] == 'n') || (term[i] == 'N')) m_termination += "\n";
								else {
									m_termination += term[i-1]; m_termination += term[i];
								} // Just pass on the data
							}
							else m_termination =+ term[i-1]; // somehow got past the end of string, pass last char over.
						}
						else m_termination += term[i];
					}
				}
				// m_readStack.termination(m_termination);
				return m_termination;
			}



			// This becomes the run command.
			bool run(void) {
				while (!stopRequested()) {
					if ((int32_t) m_activeSocket < 0) { // SOCKET is defined as unsigned int, must convert to signed
						if (m_serverMode) {	// let the bind wait for a new socket,
							struct sockaddr_in l_sockAddr;
							socklen_t l_sockSize = sizeof(l_sockAddr);
							try {
                                                                fd_set l_watchFd, l_errFd;
                                                                FD_ZERO(&l_watchFd);
                                                                FD_ZERO(&l_errFd);
                                                                FD_SET(m_socket, &l_watchFd);
                                                                FD_SET(m_socket, &l_errFd);
								struct timeval tv;
								tv.tv_sec = 1;
								tv.tv_usec = 0;
								int selMask = select((1+(int)m_socket), &l_watchFd, NULL, &l_errFd, &tv);
								if ((selMask > 0) && (!FD_ISSET(m_socket, &l_errFd)))
									 m_activeSocket = (int) accept(m_socket, (struct sockaddr *)&l_sockAddr, &l_sockSize);
							}
							catch (...) {}
						}
						else {
							try {
								bool ok = false;
								if ((int32_t) m_socket < 0) ok = startSocket(false);
								else ok = true;
								if (ok) if (connect(m_socket, (struct sockaddr *)&m_serv_addr, sizeof(m_serv_addr)) == 0) m_activeSocket = m_socket;
							}
							catch (...) {}
						}
						if ((int32_t) m_activeSocket < 0) {
							m_errorCode = -2;
							m_errorStr = "Socket Error, Could not connect";
						// Need to slow this down.
							_SLEEP_MSEC_(100);
						}
					}
					else { // connected
						char buffer[4096];
						int len = 0;
                                                fd_set l_watchFd, l_errFd;
                                                FD_ZERO(&l_watchFd);
                                                FD_ZERO(&l_errFd);
                                                FD_SET(m_activeSocket, &l_watchFd);
                                                FD_SET(m_activeSocket, &l_errFd);
						struct timeval tv;
						tv.tv_sec = 0;
						tv.tv_usec = 10000; // timeouts to allow stop requested
						int selMask = select((1+(int)m_activeSocket), &l_watchFd, NULL, &l_errFd, &tv);
						if ((selMask > 0) && (!FD_ISSET(m_activeSocket, &l_errFd))) {
						    len = READ_SOCKET(m_activeSocket, buffer, sizeof(buffer));
						    if (len < 1) { // Socket closed at other end or error.
							m_errorCode = len;
							m_errorStr = "Socket closed at other end";
							CLOSE_SOCKET(m_activeSocket);
							m_activeSocket = (TD_SOCKET) -1;
							if (!m_serverMode) m_socket = m_activeSocket;
						    }
						    else m_readStack.push(buffer, len);
                                                }
					}
				}
				CLOSE_SOCKET(m_activeSocket);
				CLOSE_SOCKET(m_socket);
				return true;
			}

			void stopRequestedEvent(void) {
				m_stopStackRead = true;
                        	// Shutdown the master socket if server mode
				// Pulling the rug out, later do accept()'s with
				// non blocking logic.
				// This method will unblock the accept() during shtudown
				// which is currently blocking.
#if 1
				if (m_activeSocket) {
					shutdown(m_activeSocket, SOCKET_SHUTDOWN_METHOD);
					// m_activeSocket = (TD_SOCKET) -1;
				}
				if (m_serverMode) {
					shutdown(m_socket, SOCKET_SHUTDOWN_METHOD);
					// m_socket = (TD_SOCKET) -1;
				}
				// else  m_socket = (TD_SOCKET) -1;
#else
				CLOSE_SOCKET(m_activeSocket);
				if (m_serverMode) {
					if ((int32_t)m_socket > -1) {
						CLOSE_SOCKET(m_socket);
					}
				}
				else {
					m_socket = (TD_SOCKET) -1; // client side m_socket and m_activeSocket are the same pointer, reset both at this point
				}
#endif
                        }


		};
	};
};


class comm_link : public curi::plugins::comms {
private:

	curi::plugins::comms_controller& m_ctrl;

	int32_t m_errorCode;
	std::string m_errorStr;

	curi::plugins::socketPort m_tcpipPort;



public:
	comm_link(curi::plugins::comms_controller& ctrl);

	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, CURI_LONG& reply);
};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl), m_tcpipPort(m_errorCode, m_errorStr)
{
	m_errorCode = 0;
	m_errorStr = "";
	m_tcpipPort.clear();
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

	return true;
}


bool comm_link::initComms(void)
{
	m_errorCode = 0;
	m_errorStr = "";

	std::string tmpStr("");
	if (m_ctrl.getS("Termination", tmpStr))	m_tcpipPort.termination(tmpStr);
	if (m_ctrl.getS("TargetLookup", tmpStr)) m_tcpipPort.targetLookup(tmpStr);
	if (m_ctrl.getS("Port", tmpStr)) m_tcpipPort.port(tmpStr);
	if (m_ctrl.getS("Mode", tmpStr)) m_tcpipPort.mode(tmpStr);
	if (m_ctrl.getS("TARGET_FQN", tmpStr)) m_tcpipPort.targetFqn(tmpStr);
	if (m_ctrl.getS("IP_ADDR", tmpStr))	m_tcpipPort.ipAddr(tmpStr);
	if (m_ctrl.getS("LOCALHOST ONLY", tmpStr))	m_tcpipPort.localHostOnly(tmpStr);
	if (m_ctrl.getS("Timeout", tmpStr))	{
        int32_t l_timeout = 10;
        if (1 != sscanf(tmpStr.c_str(), "%d", &l_timeout)) m_tcpipPort.timeout(l_timeout);
    }


	return m_tcpipPort.startSocket();
}

bool comm_link::clearComms(bool fullClear)
{
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
#if 0
	std::string value;
	if (!m_ctrl.getS(token, value))	return false;

	bool ok = false;

	ok = m_tcpipPort.stopPort();

	if (_STRNICMP_("Termination", token.c_str()) == 0) ok = m_tcpipPort.termination(value);
	else if (_STRNICMP_("TargetLookup", token.c_str()) == 0) ok = m_tcpipPort.targetLookup(value);
	else if (_STRNICMP_("Port", token.c_str()) == 0) ok = m_tcpipPort.port(value);
	else if (_STRNICMP_("Mode", token.c_str()) == 0) ok = m_tcpipPort.mode(value);
	else if (_STRNICMP_("TARGET_FQN", token.c_str()) == 0) ok = m_tcpipPort.targetFqn(value);
	else if (_STRNICMP_("IP_ADDR", token.c_str()) == 0)	ok = m_tcpipPort.ipAddr(value);
	else if (_STRNICMP_("LOCALHOST ONLY", token.c_str()) == 0)	ok = m_tcpipPort.localHostOnly(value);

	if (ok)	ok = m_tcpipPort.startSocket();
	return ok;
#else
	return true;
#endif
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
	bool ok = true;

	if (_STRNICMP_("CLEAR_QUEUE", command.c_str()) == 0) {
		reply = 1;
		m_tcpipPort.clear();
	}
        else if (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
                reply = 0; // set first, now look.
                bool hd = m_tcpipPort.haveData() || m_tcpipPort.haveData(false);
                if (hd) reply = 0x41;
        }
        else if (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
                reply = 0; // set first, now look.
                if (m_tcpipPort.haveData(false)) reply = 0x41;
        }
	else ok	= false;
	return ok;
}
bool comm_link::commsRead(std::string& reply)
{
	return(m_tcpipPort.readSocket(reply) != 0);
}

bool comm_link::commsWrite(const std::string& command)
{
	return(m_tcpipPort.writeSocket(command) != 0);
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = (m_tcpipPort.writeSocket(command) != 0);
	if (ok)	ok = (m_tcpipPort.readSocket(reply) != 0);
	return(bool) ok;
}


