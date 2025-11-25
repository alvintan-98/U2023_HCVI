#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>

namespace ASL_HANDLER_PORT {
#define RESET_LOC		0
#define BIN_LOC			1
#define CTRL_LOC		2
#define END_CTRL_LOC	3
#define END_BIN_LOC		4


// Reset the latch after reading a zero
#define LATCH_RESET				0x0004

// Note, this bit is the latch/no latch read
// To read the latch, clear this bit, to read without latch, set this bit.
#define READ_NOLATCH			0x0002

// Setting the following bits latches on the falling egde,
// clearing the bits latches on the rising edges.
#define LATCH_D00_D02_FALL_EDGE_SEL	0x0008
#define LATCH_D01_D03_FALL_EDGE_SEL	0x0001
// Debugging
//#define LATCH_D00_D02_FALL_EDGE_SEL	0x0000
//#define LATCH_D01_D03_FALL_EDGE_SEL	0x0000

#define D00_D02_MASK			0x05
#define D01_D03_MASK			0x0A


#define DEFAULT_NOLATCH_NORESET_RISE_EDGE	READ_NOLATCH
// #define DEFAULT_NOLATCH_NORESET_RISE_EDGE	0

	class CpinToLine {
	public:
		union lineMask {
			unsigned int allLines;
			unsigned short handlerLines[2];
			unsigned char byteLines[4];
		};

	private:
		lineMask m_lineMask;
		bool setLine(BYTE pin);
	public:
		CpinToLine() { m_lineMask.allLines = 0; }
		CpinToLine(BYTE pin) { setLine(pin); }
		CpinToLine(BYTE pin, CpinToLine& compondMask) {
			setLine(pin);
			compondMask |= m_lineMask;
		}
		unsigned int& allLines(void) { return m_lineMask.allLines; }
		unsigned short& handlerLines(unsigned idx) { if (idx) return m_lineMask.handlerLines[1]; return m_lineMask.handlerLines[0]; }
		unsigned char& byteLines(unsigned idx) { if (idx > 2) return m_lineMask.byteLines[3]; return m_lineMask.byteLines[idx]; }

		CpinToLine& operator = (uint32_t rhs) { m_lineMask.allLines = rhs; return *this; }
		uint32_t operator ~ () { return ~m_lineMask.allLines; }

		CpinToLine& operator |= (const CpinToLine& rhs) { m_lineMask.allLines |= rhs.m_lineMask.allLines; return *this; }
		CpinToLine& operator |= (const CpinToLine::lineMask& rhs) { m_lineMask.allLines |= rhs.allLines; return *this; }
		CpinToLine& operator |= (uint32_t rhs) { m_lineMask.allLines |= rhs; return *this; }

		CpinToLine& operator &= (const CpinToLine& rhs) { m_lineMask.allLines &= rhs.m_lineMask.allLines; return *this; }
		CpinToLine& operator &= (const CpinToLine::lineMask& rhs) { m_lineMask.allLines &= rhs.allLines; return *this; }
		CpinToLine& operator &= (uint32_t rhs) { m_lineMask.allLines &= rhs; return *this; }

		CpinToLine& operator ^= (const CpinToLine& rhs) { m_lineMask.allLines ^= rhs.m_lineMask.allLines; return *this; }
		CpinToLine& operator ^= (const CpinToLine::lineMask& rhs) { m_lineMask.allLines ^= rhs.allLines; return *this; }
		CpinToLine& operator ^= (uint32_t rhs) { m_lineMask.allLines ^= rhs; return *this; }
	};



	class C_TTL_PinData {
	public:
		class CPin {
		public:
			class CPinDef {
			private:
				bool m_negLogic;
				bool m_isLatched;
				unsigned int m_pinNumber;
			public:
				CPinDef() {
					m_negLogic = true;
					m_isLatched = false;
					m_pinNumber = (unsigned int) -1;
				}
				~CPinDef() {}
				bool scan(std::istream& inStream, std::ostream& errStream);
				bool valid(void) { return (m_pinNumber == ((unsigned char) -1) ? false : true); }
				unsigned int mask(void) { return (0x01 << m_pinNumber); }
				unsigned int negLogic(void) { return m_negLogic; }
				unsigned int isLatched(void) { return m_isLatched; }
				unsigned int pinNumber(void) { return m_pinNumber; }
			};

			class CBinDef {
			public:
				enum BINNING_TYPE { HEX, BCD, PARALLEL, BINARY };
			private:
				BINNING_TYPE m_type;
				std::vector<unsigned int> m_binPins;
				std::vector<CpinToLine> m_binLines;
				CpinToLine m_binMask;
				bool m_valid;

				bool convertBinType(uint32_t& bin);

			public:
				CBinDef() {
					m_type = BCD;
					m_valid = false;
					try { m_binPins.clear(); } catch (...) {}
					try { m_binLines.clear(); } catch (...) {}
				}
				~CBinDef() {}
				bool scan(std::istream& inStream, std::ostream& errStream, unsigned int numBinLines = 8);

				BINNING_TYPE mode(BINNING_TYPE bt) { m_type = bt; return m_type; }
				// Clear all lines will clear whichLines before setting line, false will or into current value.
				CpinToLine& binToLines(uint32_t whichBin, CpinToLine& whichLines, bool clearAllLines = false); // Return lines affected.
				unsigned int mask(void) { return m_binMask.allLines(); }
				bool valid(void) { return m_valid; }
			};


		private:
			CPinDef			m_sot;
			CPinDef			m_eot;
			CPinDef			m_eow;
			CPinDef			m_bin;
			CPinDef			m_retest;
			CBinDef			m_binningDef;
			unsigned int	m_j_connector;

		public:
			CPin();
			~CPin() {}
			bool scan(std::istream& inStream, std::ostream& errStream, bool scan_j_connector);
			inline CBinDef& binning(void) { return m_binningDef; }
			inline CPinDef& sot(void) { return m_sot; }
			inline CPinDef& eot(void) { return m_eot; }
			inline CPinDef& eow(void) { return m_eow; }
			inline CPinDef& bin(void) { return m_bin; }
			inline CPinDef& retest(void) { return m_retest; }
		};

	private:
		unsigned int m_pin_ver;
		unsigned int m_numSites;
		unsigned int m_wait_active_sites;

		bool         m_wafer;
		bool         m_set_lotID;
		bool         m_ping_pong;
		bool		 m_sync_sot;

		int	         T1;	// delay before sending Bin signal
		int	         T2;	// Bin signal duration
		int	         T3;	// delay before sending Eot signal
		int	         T4;	// Eot signal duration
		int	         T5;	// delay after stop BIN
		CpinToLine   m_data[5];
		uint32_t m_dataDelays[5];
		CpinToLine   m_ctrlMask;
		CpinToLine   m_readLatchMask;
		CpinToLine   m_readNoLatchMask;
		CpinToLine   m_sotMask;
		CpinToLine   m_invertedReadMask;
		bool         m_haveWriteData;
		uint32_t m_sotPerSite[16];
		uint32_t m_eowPerSite[16];
		uint32_t m_retestPerSite[16];
		cmos_PrecisionTimer m_waitForSitesTimer;
		bool m_primeTimer;
		


		std::vector<CPin> m_pinInfo;

		CPin::CPinDef m_syncPin;

        void clearAll(void);

    public:
		enum RESET_EDGE_TYPE { LBIN, LEOT, TEOT, TBIN };
		RESET_EDGE_TYPE m_resetEdge;


	public:
		C_TTL_PinData();
		C_TTL_PinData(std::istream& inStream, std::ostream& errStream);
		~C_TTL_PinData();

		// Returns the current pin mask.
		unsigned int setLatchesAndMasks(CPin::CPinDef& whichPin);

		bool scan(std::istream& inStream, std::ostream& errStream);

		inline C_TTL_PinData::CPin& pinData(uint32_t site) { return m_pinInfo[site]; }

		unsigned int numSites(void) { return m_numSites; }

		bool clearWriteData(void);
		bool setWriteData(uint32_t data, uint32_t site);

		bool haveWriteData(void)   { return m_haveWriteData; }
		CpinToLine& ctrlMask(void) { return m_ctrlMask; }
		CpinToLine& sotMask(void) { return m_sotMask; }
		CpinToLine& readLatchMask(void)   {return m_readLatchMask;}
		CpinToLine& readNoLatchMask(void) {return m_readNoLatchMask;}
		CpinToLine& invertedReadMask(void) {return m_invertedReadMask;}
		bool sync_sot(void) { return m_sync_sot; }

		bool waitForMoreSites(unsigned int haveNsites) {
			if ((m_numSites == 1) || m_sync_sot || (haveNsites >= m_numSites)) return false;
			if (!m_wait_active_sites) return false;
			if (m_ping_pong && (haveNsites >= (m_numSites >> 1))) return false;
			if ((haveNsites == 0) || m_primeTimer) { // No sites, or eot primed the timer, so reset the inter-site timer.
				m_waitForSitesTimer.reStart();
				m_primeTimer = false;
				return true;
			}
			m_waitForSitesTimer.mark();
			bool needWait = (m_wait_active_sites > ((uint32_t)((m_waitForSitesTimer.getRunTime().tv_sec * 1000) + (uint32_t)(m_waitForSitesTimer.getRunTime().tv_usec / 1000))));
			if (!needWait) m_primeTimer = true;
			return needWait;
		}

		void primeTimer(void) { m_primeTimer = true; }
		bool ping_pong(void) { return m_ping_pong; }
		CPin::CPinDef& syncPin(void) { return m_syncPin; }
		

		bool getOutData(unsigned idx, unsigned short& h1Data, unsigned short& h2Data, uint32_t& h2LoopCnt) {
			if (idx > 4) return false;
			bool ok = true;
			try {
				h1Data = m_data[idx].handlerLines(0); 
				h2Data = ((m_data[idx].handlerLines(1) & 0xFFF0) | (m_ctrlMask.handlerLines(1) & 0x0F));
				h2LoopCnt = m_dataDelays[idx];
			} catch (...) {ok = false; }
			return ok;
		}

		void setWriteOutportTime(double writeTime);
		unsigned int waitActiveSites(void) { return m_wait_active_sites; }
		bool convertToSiteData(unsigned short activePins, uint32_t& sotLines, uint32_t& retestLines, uint32_t& eowLines);


	};

	class C_ASL_TTL : public C_TTL_PinData {
	private:
		uint32_t m_baseAddr;
		bool m_isPciCard;
		unsigned short m_lastLatchRead;
		unsigned short m_carryLatchRead;
		unsigned short m_carryNoLatchRead;
		unsigned short m_lastCarryLatchValue;
		bool m_showDebugInfo;


		// Handler 1 & 2 port information
		//
		//	Offset                Bits                  Function
		//	0x2                   15..0  write          Handler 1 register, a set bit causes the handler pin to be pulled down
		//                                              Clear bit allows the pin to be used as an input
		//                        15..4  read           The state of the handler 1 input pins
		//                        3..0   read           Dual function, when handler 2 bit 1 is one, it is the rest of the handler 1
		//                                              Inputs. When handler 2 bit 1 is zero,it is the state of the handler flip flops
		//
		//	0x4                   15..4  write         Handler 2 register, works as handler 1 above
		//                        3      write         flip flop polarity 2
		//                        2      write         flip flop reset
		//                        1      write         flip flop select, when set allows flip flop state to be read in handler 1 register
		//                        0      write         flip flop polarity 1                       

		union handlerPort {
			unsigned short const volatile inPort;
			unsigned short volatile outPort;
		};
#if 0
		struct asl_ports {
			unsigned short const volatile pci_if_sig;		// 0x00
			handlerPort handler1;						// 0x02
			handlerPort handler2;						// 0x04
			unsigned short const volatile pci_ctrlReg;		// 0x06
			unsigned short const volatile pci_countLow;		// 0x08
			unsigned short const volatile pci_countHi;		// 0x0A
			unsigned short const volatile pci_countActive;	// 0x0C
			unsigned short const volatile pci_resetCounter;	// 0x0E
		} *m_aslPorts;
#else
		struct asl_ports {
			handlerPort handler1;						// 0x02
			handlerPort handler2;						// 0x04
		} *m_aslPorts;

		std::vector<unsigned short> m_emuHandler1;
		std::vector<unsigned short> m_emuHandler2;
#endif
	public:
		C_ASL_TTL();
		C_ASL_TTL(std::istream& inStream, std::ostream& errStream);
		~C_ASL_TTL();

		bool baseAddr(uint32_t addr);
		bool resetAllLines(bool isPciCard);
			

		bool writeData(bool doLeadingLatchReset, bool doTrailingLatchReset);
		bool readData(uint32_t& sotLines, uint32_t& retestLines, uint32_t& eowLines);
		// bool readDirect(unsigned short& hand1, unsigned short& hand2, unsigned short &latch);

		void inTest(bool isTesting);
		// void doMirrorLoop(void);
	private:

		void common_init(void);

		void handler1(unsigned short value);
		unsigned short readHandler1(bool readLatchedData = false);

		void handler2(unsigned short value);
		unsigned short handler2(void);

		void carryLatchReset(unsigned short value);
		void resetLatch(void) {
		    handler2((ctrlMask().handlerLines(1) | LATCH_RESET) & ~READ_NOLATCH);
			handler2(ctrlMask().handlerLines(1));
			m_lastLatchRead = 0x00;
			m_carryLatchRead = 0x00;
		}

	public:
		std::ostream& getOutputStream(void);
		bool showDebugInfo(void) { return m_showDebugInfo; }
		bool showDebugInfo(bool b) { m_showDebugInfo = b; return m_showDebugInfo; }


	};

};
