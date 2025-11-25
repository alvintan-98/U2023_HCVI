#ifndef _CMOS_SERIAL_PORT_HEADER_INCLUDED_

namespace curi {

	namespace utilities {

		class CMOS_CURI_API CSerialPortEvents {
		public:
			// Return true if onData has processed the data and it can be discarded.
			// Return false if the data is to stay on the stack for later retrieval.
			virtual bool onSerialData(const std::string& data);
			virtual bool onSerialData(unsigned char* reply, int len);
		};

		class CMOS_CURI_API CSerialPort: public curi::utilities::CThreadCallback {
		private:
			curi::utilities::CThread m_listenThread;

#if (defined(WIN32) || defined(_WINDOWS))
			HANDLE m_serialPort;

			HANDLE m_threadStarted;
			HANDLE m_stopAll;
			CURI_LONG m__errorCode;
#else
			void *m_serialPort; // Will set correct type cast later.
			int32_t m__errorCode;
#endif
                        std::string m_port;
			uint32_t m_baud;
			std::string m_parity;
			uint32_t m_bits;
			float m_stopBit;
			std::string m_termination;

			std::string m__errorStr;
			CURI_LONG& m_errorCode;
			std::string& m_errorStr;

			std::vector<std::pair<int, unsigned char *>> m_readBufferVec;

			CSerialPortEvents m__events;
			CSerialPortEvents& m_events;

		public:

			CSerialPort(void): m_errorCode(m__errorCode), m_errorStr(m__errorStr), m_events(m__events) { common_init(); }
			CSerialPort(CURI_LONG& eCode, std::string& eStr): m_errorCode(eCode), m_errorStr(eStr), m_events(m__events) { common_init(); }

			CSerialPort(CSerialPortEvents& evts): m_errorCode(m__errorCode), m_errorStr(m__errorStr), m_events(evts) { common_init(); }
			CSerialPort(CSerialPortEvents& evts, CURI_LONG& eCode, std::string& eStr): m_errorCode(eCode), m_errorStr(eStr), m_events(evts) { common_init(); }
			virtual ~CSerialPort();

			bool run(void) { while (!stopRequested()) { _SLEEP_MSEC_(100); }; return true; }

			void clearPort(bool shutdownPort = false);

			size_t size(void);
			CURI_LONG errorCode(void) const { return m_errorCode; }
			const std::string& errorStr(void) const { return m_errorStr; }
/////////
			inline const std::string& port(void)         const { return m_port; }
			inline CURI_ULONG      baud(void)         const { return m_baud; }
			inline const std::string& parity(void)       const { return m_parity; }
			inline CURI_ULONG      bits(void)         const { return m_bits; }
			inline float              stopBit(void)      const { return m_stopBit; }
			inline const std::string& termination(void)  const { return m_termination; }

			inline const std::string& port(const std::string& s)        { m_port = s; return m_port; }
			inline CURI_ULONG      baud(CURI_ULONG ul)            { m_baud = ul ; return m_baud; }
			inline const std::string& parity(const std::string& s)      { m_parity = s; return m_parity; }
			inline CURI_ULONG      bits(CURI_ULONG ul)            { m_bits = ul ; return m_bits; }
			inline float              stopBit(float f)                  { m_stopBit = f ; return m_stopBit; }
			inline const std::string& termination(const std::string& s) { return convTerm(s); }

///////////////
			bool pop_front(std::string& data);

			bool pop_wait_front(std::string& reply, uint32_t time_ms = 5);
			bool pop_wait_front(unsigned char* reply, int len, uint32_t time_ms = 5);

			bool sendData(const std::string& data);

			bool start(void);

		private:
			void common_init(void);
			const std::string& convTerm(const std::string& term);

			static void threadListener( void *readerClass );
			bool startThreadListener(void);

			void doListen(void);

			bool push_back(unsigned char* reply, int len);
		};
	};
};

#define _CMOS_SERIAL_PORT_HEADER_INCLUDED_
#endif // _CMOS_SERIAL_PORT_HEADER_INCLUDED_
