#ifndef _CMOS_CURI_TCPIP_SOCKET_H_INCLUDED_
#define _CMOS_CURI_TCPIP_SOCKET_H_INCLUDED_
#include <curi_utils_lock.h>

// leyk
#ifdef DEBUG
 #include <iostream>
#endif

//leyk
#ifdef DEBUG
    #define PRINT_EXCEPTION(description) \
    std::cout << "Exception: " << description << std::endl
#else
    #define PRINT_EXCEPTION(description)
#endif

#if (defined(WIN32) || defined(_WINDOWS))
#ifndef CURI_PLATFORM_USE_WINDOWS_H
	#include <winsock2.h>
//	#include <afxsock.h>
#endif

	#define SOC_THREAD HANDLE
	#define SOC_THREAD_ID LPDWORD
	#define TD_SOCKET SOCKET
	#define THREAD_VOID void
//	typedef HANDLE   SOC_THREAD;
//	typedef LPDWORD  SOC_THREAD_ID;
//	typedef SOCKET   TD_SOCKET;
//    typedef void     THREAD_VOID;
#else
	#define SOC_THREAD pthread_t
	#define SOC_THREAD_ID uint32_t
	#define TD_SOCKET	int
	#define THREAD_VOID void *
#endif

namespace curi {
	namespace plugins {
		class socketPort {
		private:
				class CBinaryData {
			private:
				char *m_data;
				uint32_t m_len;
			public:
				CBinaryData() { m_data = NULL; m_len = 0;}

				CBinaryData(const CBinaryData& bd) {
					if (bd.m_len > 0) {
						m_data = new char [bd.m_len];
						if (m_data) {
							memcpy(m_data, bd.m_data, bd.m_len);
							m_len = bd.m_len;
						}
					} else {
						m_len = 0; 
						m_data = NULL;
					}
				}

				CBinaryData(const char *d, uint32_t l) { 
					m_data = new char [l+1];
					if (m_data) {
						memcpy(m_data, d, l);
						m_data[l] = '\0'; // Handy to always null terminate, esp if using strings.
						m_len = l;
					}
				}
				~CBinaryData() {
					if (m_data != NULL) {
						delete [] m_data;
						m_data = NULL;
					}
					m_len = 0;
				}
				const char *data(void) { return m_data;}
				uint32_t length(void) { return m_len;}
			};

#if (defined(WIN32) || defined(_WINDOWS))
			WSADATA m_wsaData;
#endif

			curi::utilities::CmutexCtrl m_mutex;
			curi::utilities::CsemaphoreCtrl m_dataBlock;
			curi::utilities::CsemaphoreCtrl m_threadStartBlock;

			TD_SOCKET m_socket;
			TD_SOCKET m_activeSocket;

			SOC_THREAD m_listenThread;
			SOC_THREAD_ID lpdwThreadId;


			bool m_serverMode;
			bool m_localHostOnly;
			bool m_allowListen;

			bool m_pingState;
			bool m_pingRunning;
			SOC_THREAD m_pingThread;
			int32_t m_pingTime;
			std::string m_pingStr;



			unsigned int m_port;
			std::string m_ipAddr;
			std::string m_FQN;
			bool m_useFQN;
			std::string m_termination;

			int32_t m_errorCode;
			std::string m_errorStr;

			std::vector<CBinaryData> m_readBufferVec;

			void                common_init(void);
			const std::string&  convTerm(const std::string& term);
			static THREAD_VOID  threadListener(void *readerClass);
			static THREAD_VOID  pingThread(void *readerClass);
			
			bool                listenToSocket(void);
			bool                doListen(void);
			bool                push_back(const char *data, int len);

		public:

			socketPort(void): m_dataBlock(true), m_threadStartBlock(true) { common_init();}

			virtual ~socketPort();

			bool                startSocket(void);
			bool 				stopListener(void);


			void                clear(void);

			size_t              size(void)                           { m_mutex.access(); size_t st = m_readBufferVec.size(); m_mutex.release(); return st;}

			int32_t                errorCode(void)                      { return m_errorCode;}
			const std::string&  errorStr(void)                       { return m_errorStr;}

			unsigned int        port(void)                           { return m_port;}
			const std::string&  ipAddress(void)                      { return m_ipAddr;}
			const std::string&  FQN(void)                            { return m_FQN;}
			bool                use_FQN(void)                        { return m_useFQN;}
			bool                serverMode(void)                     { return m_serverMode;}
			const std::string&  termination(void)                    { return m_termination;}

			unsigned int        port(unsigned int ui)                { m_port = ui; return m_port;}
			const std::string&  ipAddress(const std::string& ipAddr) { m_ipAddr = ipAddr; return m_ipAddr;}
			const std::string&  FQN(const std::string& fqn)          { m_FQN = fqn; return m_FQN;}
			bool                use_FQN(bool b)                      { m_useFQN = b; return m_useFQN;}
			bool                serverMode(bool b)                   { m_serverMode = b; return m_serverMode;}
			const std::string&  termination(const std::string& term) { return convTerm(term);}

			bool                pop_front(std::string& data);
			bool                pop_front(char *data, uint32_t& len);
                               
			bool                pop_wait_front(std::string& reply, uint32_t time_ms = 500);
			bool                pop_wait_front(char *data, uint32_t& len, uint32_t time_ms = 500);
                               
			bool                sendData(const std::string& data);
    		bool                sendData(const char* data, int dataLen);
			bool				ListenerPing(const std::string& pingStr, int32_t ms, bool runState);

		};
	};
};


#endif // _CMOS_CURI_TCPIP_SOCKET_H_INCLUDED_

