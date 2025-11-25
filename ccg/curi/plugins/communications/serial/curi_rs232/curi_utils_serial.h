#ifndef _CMOS_SERIAL_PORT_HEADER_INCLUDED_

#if (defined(WIN32) || defined(_WINDOWS))
#define CURI_SERIAL_PORT HANDLE
#define CURI_SERIAL_EVENT HANDLE
#define CURI_SERIAL_PORT_STR   "COM1"

#define CURI_CONV_BAUD(baud)	CBR_##baud
#define CURI_CONV_DATA_SIZE(dsize)	dsize

#define CURI_PARITY_NONE        NOPARITY
#define CURI_PARITY_EVEN        EVENPARITY
#define CURI_PARITY_ODD         ODDPARITY
#define CURI_PARITY_MARK        MARKPARITY
#define CURI_PARITY_SPACE       SPACEPARITY

#define CURI_STOP_1             ONESTOPBIT
#define CURI_STOP_1P5           ONE5STOPBITS
#define CURI_STOP_2             TWOSTOPBITS

#else

#include <termio.h>

#define CURI_SERIAL_PORT int
#define CURI_SERIAL_EVENT int
#define CURI_SERIAL_PORT_STR   "/dev/ttyS0"

#define B14400  14400
#define B34800  34800
#define B128000 128000
#define B256000 258000

#define CURI_CONV_BAUD(baud)	B##baud
#define CURI_CONV_DATA_SIZE(dsize)	CS##dsize

#define CURI_PARITY_NONE        0
#define CURI_PARITY_EVEN        PARENB
#define CURI_PARITY_ODD         (PARENB | PARODD)
// Disabling mark and space parity on unix for the moment, may reenable later.
#define CURI_PARITY_MARK        0
#define CURI_PARITY_SPACE       0

#define CURI_STOP_1             0
#define CURI_STOP_1P5           0
#define CURI_STOP_2             CSTOPB

#endif

#ifndef STRINGX
#define STRINGX(s) #s
#endif

namespace curi {

	namespace utilities {
		enum CURI_SERIAL_ERRORS {
			CURI_PORT_OPEN_ERROR = -10000,
			CURI_PORT_WRITE_ERROR,
			CURI_PORT_MEMORY_ERROR,
			CURI_BAUD_ERROR = -1000,
			CURI_PARITY_ERROR, 
			CURI_STOPBIT_ERROR, 
			CURI_DATASIZE_ERROR 
		};

		enum CURI_BAUD {
			CBAUD_110 = CURI_CONV_BAUD(110),
			CBAUD_300 = CURI_CONV_BAUD(300),
			CBAUD_600 = CURI_CONV_BAUD(600),
			CBAUD_1200 = CURI_CONV_BAUD(1200),
			CBAUD_2400 = CURI_CONV_BAUD(2400),
			CBAUD_4800 = CURI_CONV_BAUD(4800),
			CBAUD_9600 = CURI_CONV_BAUD(9600),
			CBAUD_14400 = CURI_CONV_BAUD(14400),
			CBAUD_19200 = CURI_CONV_BAUD(19200),
			CBAUD_34800 = CURI_CONV_BAUD(38400),
			CBAUD_57600 = CURI_CONV_BAUD(57600),
			CBAUD_115200 = CURI_CONV_BAUD(115200),
			CBAUD_128000 = CURI_CONV_BAUD(128000),
			CBAUD_256000 = CURI_CONV_BAUD(256000)
		};

		enum CURI_PARITY {
			CPARITY_NONE = CURI_PARITY_NONE,
			CPARITY_EVEN = CURI_PARITY_EVEN,
			CPARITY_ODD = CURI_PARITY_ODD,
			CPARITY_MARK = CURI_PARITY_MARK,
			CPARITY_SPACE = CURI_PARITY_SPACE
		};

		enum CURI_STOPBIT {
			CSTOP_1 = CURI_STOP_1,
			CSTOP_1P5 = CURI_STOP_1P5,
			CSTOP_2 = CURI_STOP_2
		};

		enum CURI_DATA_SIZE {
			CDATA_SIZE_5 = CURI_CONV_DATA_SIZE(5),
			CDATA_SIZE_6 = CURI_CONV_DATA_SIZE(6),
			CDATA_SIZE_7 = CURI_CONV_DATA_SIZE(7),
			CDATA_SIZE_8 = CURI_CONV_DATA_SIZE(8)
		};

		class CSimpleCharBuffer {
		private:
			char *m_buffer;
			char *m_curPos;
			size_t m_bufSize;
			size_t m_curLen;
		public:
			CSimpleCharBuffer() {
				m_bufSize = 4096;
				m_buffer = new char [m_bufSize+1];
				m_curPos = m_buffer;
				m_curLen = 0;
				memset(m_buffer, 0, m_bufSize+1);
			}
			virtual ~CSimpleCharBuffer() {
				delete [] m_buffer;
			}

			void clear(void) {
				m_curPos = m_buffer;
				m_curLen = 0;
			}

			size_t length(void) { return m_curLen; }

			bool add(char *data, size_t dataLen) {
				if (NULL == data) return false;
				if (0 == dataLen) return false;
				bool l_resize = false;
				size_t l_bufSize = m_bufSize;
				while ((m_curLen + dataLen) > l_bufSize) {
					l_resize = true;
					l_bufSize += 4096;
				}
				if (l_resize) {
					char* l_buf = new char [l_bufSize+1];
					memset(l_buf, 0, l_bufSize+1);
					if (NULL == l_buf) return false;
					m_bufSize = l_bufSize;
					memcpy(l_buf, m_buffer, m_curLen);
					delete m_buffer;
					m_buffer = l_buf;
					m_curPos = m_buffer;
					m_curPos += m_curLen;
				}
				memcpy(m_curPos, data, dataLen);
				m_curPos += dataLen;
				m_curLen += dataLen;
				m_buffer[m_curLen] = '\0';
				return true;
			}
			char *access(void) { return m_buffer; }

			bool getStr(char *dataBuffer, size_t dataBufLen, const std::string& termStr, size_t& dataStrLen) {
				if (m_curLen == 0) return false;
				if (dataBuffer == NULL) return false;
				dataStrLen = 0;
				// Simple case, no termination string.
				if (termStr.length() == 0) {
					if (m_curLen <= dataBufLen) {
						memcpy(dataBuffer, m_buffer, m_curLen);
						dataStrLen = m_curLen;
						clear();
						return true;
					}
					else {
						memcpy(dataBuffer, m_buffer, dataBufLen);
						dataStrLen = dataBufLen;
						shorten(dataBufLen);
						return true;
					}
				}
				else {
					char *ts = strstr(m_buffer, termStr.c_str());
					if (NULL == ts) return false;
					size_t l_pos = (ts - m_buffer); // Need the offset.
					size_t l_copySize = l_pos;
					// we must remove anyway, but in this case it will be truncated.
					if (l_pos > dataBufLen) l_copySize = dataBufLen;
					memcpy(dataBuffer, m_buffer, l_copySize);
					dataStrLen = l_copySize;
					if (dataStrLen < dataBufLen) dataBuffer[dataStrLen] = '\0';
					shorten(l_pos + termStr.length());
					return true;
				}
				return false;
			}

		private:
			void shorten(size_t len) {
				if (len >= m_curLen) clear();
				else {	
					char *ptr = m_buffer;
					ptr += len;
					size_t remain = m_curLen - len;
					memcpy(m_buffer, ptr, remain);
					m_curLen -= len;
					m_curPos -= len;
					m_buffer[m_curLen] = '\0';
				}
			}


		};

		class CSerialPort : public curi::utilities::CThreadCallback {
		private:
			curi::utilities::CDataStack m_readStack;
			curi::utilities::CThread m_readThread;
			semaphoreCtrl m_writeCheck;

			CURI_SERIAL_PORT m_serialPort;
			CURI_SERIAL_EVENT m_listenStopEvent;
			bool m_stopStackRead;

			long m__errorCode;
			std::string m__errorStr;
			long& m_errorCode;
			std::string& m_errorStr;

			std::string m_port;
			CURI_BAUD m_baud;
			CURI_PARITY m_parity;
			CURI_DATA_SIZE m_dataSize;
			CURI_STOPBIT m_stopBit;
			std::string m_termination;

			bool m_readBeforeWrite;
			std::string m_writeCheckStr;

			bool m_stxEtx;
            bool m_rtsCts;
			CSimpleCharBuffer m_rdAll;



		public:

			CSerialPort(void): m_writeCheck(false), m_errorCode(m__errorCode), m_errorStr(m__errorStr) { common_init(); }
			CSerialPort(long& eCode, std::string& eStr): m_writeCheck(false), m_errorCode(eCode), m_errorStr(eStr) { common_init(); }

			virtual ~CSerialPort();

			void clearPort(bool shutdownPort = false);

			long errorCode(void) const { return m_errorCode; }
			const std::string& errorStr(void) const { return m_errorStr; }
/////////
			inline bool               rtsCts(void)             { return m_rtsCts; }
			inline bool               rtsCts(bool b)           { m_rtsCts = b; return m_rtsCts; }
            inline bool               stxEtx(void)             { return m_stxEtx; }
            inline bool               stxEtx(bool b)           { m_stxEtx = b; return m_stxEtx; }
			inline const std::string& port(void)         const { return m_port; }
			inline CURI_BAUD          baud(void)         const { return m_baud; }
			inline CURI_PARITY        parity(void)       const { return m_parity; }
			inline CURI_DATA_SIZE     dataSize(void)         const { return m_dataSize; }
			inline CURI_STOPBIT       stopBit(void)      const { return m_stopBit; }

			inline const std::string& port(const std::string& s)        { m_port = s; return m_port; }

			bool baud(CURI_BAUD t);
			bool parity(CURI_PARITY t);
			bool dataSize(CURI_DATA_SIZE t);
			bool stopBit(CURI_STOPBIT t);

			bool baud(const std::string& s);
			bool parity(const std::string& s);
			bool dataSize(const std::string& s);
			bool stopBit(const std::string& s);

			// The sequence passed must be read before a write is allowed.
			// If blockFirstWrite is false, then the very first write will not
			// check for the rdSeq.
			bool readBeforeWrite(const std::string& rdSeq, bool blockFirstWrite = true);
			inline const std::string& termination(void) { return m_termination; }
//			inline const std::string& termination(const std::string& s) { return m_readStack.termination(convTerm(s)); }
			inline const std::string& termination(const std::string& s) { return convTerm(s); }

///////////////
// 
            bool startPort(void);
			bool startPort(const std::string& whichPort) { port(whichPort); return startPort(); }
			bool startPort(const std::string& whichPort, CURI_BAUD b, CURI_PARITY p = CPARITY_NONE, CURI_DATA_SIZE ds = CDATA_SIZE_8, CURI_STOPBIT sb = CSTOP_1) {
				 port(whichPort);
				 baud(b);
				 parity(p);
				 dataSize(ds);
				 stopBit(sb);
				 return startPort();
			}
			bool startPort(const std::string& whichPort, const std::string& b, const std::string& p = "NONE", const std::string& ds = "8", const std::string& sb = "1") {
				port(whichPort);
				try { // These will throw an error if the string is invalid, the reason will be in errorStr() & errorCode();
					baud(b);
					parity(p);
					dataSize(ds);
					stopBit(sb);
				} catch (...) {
					return false;
				}
				return startPort();
		   }

			bool stopPort(void);

			size_t write(const char *buffer, size_t bufferSize);
			size_t write(const std::string& data);
			// wait_ms determines how long to wait for data to be available, 0 indicates block
			// until data is available.
			// Return contains the length of the data read.
			size_t read(char *buffer, size_t bufferSize, unsigned long wait_ms = 0);
			size_t read(std::string& data, unsigned long wait_ms = 0);

			bool haveData(void) { return ( m_readStack.size() > 0 ? true : false); }
		private:
			void common_init(void);
			const std::string& convTerm(const std::string& term);
			bool run(void); // Thread function
			bool stopped(void); // Thread function.
			void stopRequestedEvent(void);

			size_t writeSerial(const char *buffer, size_t bufferSize);

			size_t readSerial(char *buffer, size_t bufferSize);
			bool validateReadData(char *buffer, size_t bufferSize, size_t rdLen, bool& haveStx);

		};
	};
};

#define _CMOS_SERIAL_PORT_HEADER_INCLUDED_
#endif // _CMOS_SERIAL_PORT_HEADER_INCLUDED_
