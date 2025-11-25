#ifndef _CURI_MX_CONTROLLER_HEADER_INCLUDED_


#if (defined(WIN32) || defined(_WINDOWS))
#pragma warning (disable : 4786)
#pragma warning( disable : 4290 ) // Visual C++ ignores the throw() spec at function decls. this disables it's warning
#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1))

#else
#define _STRNICMP_(s1, s2) strncasecmp(s1, s2, strlen(s1))
#endif

#include <sstream>


namespace curi {
	namespace plugins {
		enum ElineType {
			INPUT,
			INPUT_CTRL,
			OUTPUT,
			OUTPUT_CTRL
		};

		class CmxReader {
		public:
			virtual bool readFrom(unsigned long& readData) = 0;
		};

		class CmxWriter {
		public:
			virtual bool writeTo(unsigned long writeData, bool trigger = true) = 0;
			virtual bool triggerWrite(void) = 0;
		};

		class CmxTaskReader {
		private:
			std::string m_ID;
		public:
			CmxTaskReader() : m_ID("") {}
			CmxTaskReader(const std::string& id) : m_ID(id) {}
			~CmxTaskReader() {}

			bool addLines(const std::string& key, std::vector<std::string> dataOptions, std::vector<std::string> ctrlOptions);
			bool processLines(void);
			bool doRead(const std::string& key, unsigned long& data, bool clearOnRead);
		};
		class CmxTaskWriter{
		private:
			std::string m_ID;
		public:
			CmxTaskWriter() : m_ID("") {}
			CmxTaskWriter(const std::string& id) : m_ID(id) {}
			~CmxTaskWriter() {}

			bool addLines(const std::string& key, std::vector<std::string> dataOptions, std::vector<std::string> ctrlOptions);
			bool processLines(void);
			bool prepWrite(const std::string& key, unsigned long data);
			bool triggerWrite(void);
		};


		class CmxEventManager {
		protected:
			std::string m_accessID;
			std::vector<std::string> m_dataOptions;
			std::vector<std::string> m_ctrlOptions;
			bool m_multiSequence;
			std::vector<CmxEventManager *> m_multiReferences;
			// Need cross reference triggers for control lines, add later.

		private:
			CmxReader *m_reader;
			CmxWriter *m_writer;

			bool copyMe(CmxEventManager& lhs, const CmxEventManager& rhs);
			void commonInit(void);

		protected:
			CmxEventManager& onEvents(void) { return *this; }
			CmxEventManager* onEventsPtr(void) { return this; }

		public:
			CmxEventManager();
			virtual ~CmxEventManager();

			CmxEventManager(const CmxEventManager& rhs);
			CmxEventManager& operator=(const CmxEventManager& rhs);

			bool readFrom(std::string& readData) {

				std::vector <unsigned long> l_rd;
				bool ok = readFrom(l_rd);
				if (ok) {
					std::ostringstream l_os;
					for (size_t idx = 0; idx < l_rd.size(); idx++) {
						if (idx) l_os << " ";
						l_os << "0x" << std::hex << l_rd[idx] << std::dec;
					}
					readData = l_os.str();
				}
				return ok;
			}

			bool writeTo(const std::string& writeData) {

				std::map<unsigned long, unsigned long> l_wr;
				std::istringstream l_is(writeData);
				std::string seqWrite("");
				bool ok = true;
				while (!l_is.eof()) {
					l_is >> seqWrite;
					size_t cPos = seqWrite.find_first_of(",;:");
					unsigned long l_data = 0, l_idx = 0;
					if (cPos == std::string::npos) { if (ok) ok = (1 == sscanf(seqWrite.c_str(), "%lx", &l_data)); }
					else {
						if (ok) ok = (1 == sscanf(seqWrite.substr(0, cPos).c_str(), "%ld", &l_idx));
						if (ok) ok = (1 == sscanf(seqWrite.substr(cPos+1).c_str(), "%lx", &l_data));
					}
					if (ok) l_wr[l_idx] = l_data;
				}

				if (!ok || (l_wr.size() < 1)) return false;

				return writeTo(l_wr); 
			}

			bool readFrom(unsigned long& readData) { 
				if (m_multiSequence) {
					if (m_multiReferences.size() != 1) return false; // Dont know where to read the data from.
					return m_multiReferences[0]->readFrom(readData);
				}
				if (NULL == m_reader) return false;
				return m_reader->readFrom(readData);
			}

			bool writeTo(unsigned long writeData, bool trigger = true) {
				if (m_multiSequence) {
					if (m_multiReferences.size() != 1) return false; // Dont know where to write the data.
					return m_multiReferences[0]->writeTo(writeData, trigger);
				}
				if (NULL == m_writer) return false;
				return m_writer->writeTo(writeData, trigger);
			}

			bool readFrom(std::vector <unsigned long>& readData) { 
				bool ok = true;
				unsigned long l_rd = 0;

				if (!m_multiSequence) {
					if (readData.size() >  0) { try { readData.clear(); } catch (...) { ok = false; } }
					if (ok) ok = m_reader->readFrom(l_rd);
					if (ok) readData.push_back(l_rd);
				}
				else {
					if (readData.size() > 0 ) { try { readData.clear(); } catch (...) { ok = false; } }
					for (size_t idx = 0; idx < m_multiReferences.size(); idx++) {
						if (ok) ok = m_multiReferences[idx]->readFrom(l_rd);
						if (ok) readData.push_back(l_rd);
					}
				}
				return ok;
			}

			bool writeTo(const std::vector<unsigned long>& writeData) {
				bool ok = true;
				if (!m_multiSequence) {
					if (writeData.size() != 1) ok = false; // Dont know where to write the data.
					else ok = m_writer->writeTo(writeData[0]);
				}
				else {
					size_t idx = 0;
					for (idx = 0; idx < m_multiReferences.size(); idx++) if (ok) ok = m_multiReferences[idx]->writeTo(writeData[idx], false);
					if (ok) ok = (NULL == m_multiReferences[idx]->m_writer ? false : true);
					if (ok) ok = m_multiReferences[idx]->m_writer->triggerWrite();
				}
				return ok;
			}

			bool readFrom(std::map<unsigned long, unsigned long>& readData) { 
				bool ok = true;
				unsigned long rd = 0;

				if (!m_multiSequence) {
					ok = m_reader->readFrom(rd);
					if (ok) readData[0] = rd;
				}
				else {
					try { readData.clear(); } catch (...) {}
					for (size_t idx = 0; idx < m_multiReferences.size(); idx++) {
						if (ok) ok = m_multiReferences[idx]->readFrom(rd);
						if (ok) readData[idx] = rd;
					}
				}
				return ok;
			}

			bool writeTo(const std::map<unsigned long, unsigned long>& writeData) {
				bool ok = true;
				if (!m_multiSequence) {
					if (writeData.find(0) == writeData.end()) ok = false; // Dont know where to write the data.
					else ok = m_writer->writeTo(writeData.find(0)->second);
				}
				else {
					std::map<unsigned long, unsigned long>::const_iterator iter;
					for (iter = writeData.begin(); iter != writeData.end(); iter++) {
						try {
							if (ok) ok = m_multiReferences[iter->first]->writeTo(iter->second, false);
						} catch (...) {
							ok = false; // Can happen if the map references a write index higher than available in the m_multiReferences vector.
						}
					}
					unsigned long idx = m_multiReferences.size() -1;
					if (ok) ok = (NULL == m_multiReferences[idx]->m_writer ? false : true);
					if (ok) ok = m_multiReferences[idx]->m_writer->triggerWrite(); // This needs to change over to m_multiTriggerReferences.
				}
				return ok;
			}

			friend class CmxLineSequence;
			friend class CmxLineManager;
		};

		class CmxLineSequence : public CmxReader, public CmxWriter {
			CmxEventManager *m_manage;
			bool m_isInput;
			bool m_useCtrl;
			bool m_ctrlIsRef;
			bool m_ignoreMe;
			bool m_readClearsData;
			unsigned long m_ctrlMask;
			std::string m_ctrlRef;
			bool m_dataIsRef;
			unsigned long m_dataMask;
			std::string m_dataRef;
			CmxLineSequence *m_readData;
			CmxLineSequence *m_readCtrl;
			CmxLineSequence *m_writeData;
			CmxLineSequence *m_writeCtrl;

			CmxTaskReader *m_taskRead;
			CmxTaskWriter *m_taskWrite;
		public:
			CmxLineSequence();
			virtual ~CmxLineSequence() {}

			bool readFrom(unsigned long& readData);
			bool writeTo(unsigned long writeData, bool trigger);
			bool triggerWrite(void);

		private:
			CmxReader *getReader(void) { return this; }
			CmxWriter *getWriter(void) { return this; }

			bool preProcessLines(std::vector<std::string>& lines, bool isData);
			static bool processLinks(std::map<std::string, CmxLineSequence *, std::less<std::string> >& refTable);


			friend class CmxLineManager;
			friend class CmxController;
		};

		typedef std::map<std::string, CmxLineSequence *, std::less<std::string> > Str2pLineSequence;

		class CmxLineManager {
		private:

			long m__errorCode;
			std::string m__errorStr;

			long& m_errorCode;
			std::string& m_errorStr;

			std::string m_emptyStr;

			std::string m_defaultDevice;
			std::string m_productType;
			bool m_ignoreExtraLines;
			unsigned long m_maxLines;
			unsigned long m_maxPorts;
			bool m_supportHandshake;
			bool m_supportChangeDetect;

			std::vector<CmxTaskReader *> m_lineReaders;
			std::vector<CmxTaskWriter *> m_lineWriters;

			Str2pLineSequence m_lineSequences;

			void commonInit(const std::string& defaultDevice = "");

		public:
			CmxLineManager() 
				: m_errorCode(m__errorCode), m_errorStr(m__errorStr) {
					commonInit();
			}
			CmxLineManager(long& errorCode, std::string& errorStr)
				: m_errorCode(errorCode), m_errorStr(errorStr) {
					commonInit();
			}
			CmxLineManager(const std::string& defaultDevice)
				: m_errorCode(m__errorCode), m_errorStr(m__errorStr) {
					commonInit(defaultDevice);
			}
			CmxLineManager(const std::string& defaultDevice, long& errorCode, std::string& errorStr)
				: m_errorCode(errorCode), m_errorStr(errorStr) {
					commonInit(defaultDevice);
			}

			virtual ~CmxLineManager();

			const std::string& defaultDevice(void) { return m_defaultDevice; }
			const std::string& defaultDevice(const std::string& device) { m_defaultDevice = device; return m_defaultDevice; }
			bool shutdownDevice(bool doReset = true);
			bool initLineLevels(void);



			bool registerLines(CmxEventManager& mgr, bool isInput, bool isAsync);

			bool processLinks(void) { return curi::plugins::CmxLineSequence::processLinks(m_lineSequences); }
			bool processEvents(void);

		private:
			bool mxVerify(long code, bool ignoreWarnings = true);

			friend class CmxController;

		};

		class CmxController {
		public:
			class CSequenceEntry : public curi::plugins::CmxEventManager {
			private:
				std::string m_lineData;
				CmxController *m_mxCtrl;

				bool copyMe(CSequenceEntry& lhs, const CSequenceEntry& rhs);
				void commonInit(void);

			public:
				CSequenceEntry();
				CSequenceEntry(const std::string& accessID, const std::string& lineData, CmxController *ctrl); 

				CSequenceEntry(const CSequenceEntry& rhs);
				CSequenceEntry& operator=(const CSequenceEntry& rhs);


				~CSequenceEntry();

				const std::string& lineData(void) { return m_lineData; }
				const std::string& accessID(void) { return m_accessID; }

				bool preProcessLines(curi::plugins::CmxLineManager& lineManager);
				static bool postProcessLines(std::map<std::string, CSequenceEntry, std::less<std::string> >& allSequences);

			private:
				friend class CmxController;
			};

			typedef std::map<std::string, CSequenceEntry, std::less<std::string> > Str2SequenceEntry;
		private:
			long m__errorCode;
			std::string m__errorStr;

			long& m_errorCode;
			std::string& m_errorStr;

			std::string m_accessID;
			CmxLineManager m_lineManager;
			std::string m_emptyStr;

			Str2SequenceEntry m_lineSettings;



			void commonInit(const std::string& accessID = "");

		public:
			CmxController() 
				: m_errorCode(m__errorCode), m_errorStr(m__errorStr) {
					commonInit();
			}
			CmxController(long& errorCode, std::string& errorStr)
				: m_errorCode(errorCode), m_errorStr(errorStr) {
					commonInit();
			}
			CmxController(const std::string& accessID)
				: m_errorCode(m__errorCode), m_errorStr(m__errorStr) {
					commonInit(accessID);
			}
			CmxController(const std::string& accessID, long& errorCode, std::string& errorStr)
				: m_errorCode(errorCode), m_errorStr(errorStr) {
					commonInit(accessID);
			}

			virtual ~CmxController();

			long errorCode(void) { return m_errorCode; }
			const std::string& errorStr(void) { return m_errorStr; }

			const std::string& defaultDevice(void) { return m_lineManager.defaultDevice(); }
			const std::string& defaultDevice(const std::string& device);

			bool showAll(std::ostream& os, const std::string& indent);

			bool initLineLevels(void) { return m_lineManager.initLineLevels(); }

			bool shutdownDevice(bool doReset = true);

			bool processLines(const Str2Str& lineSettings);


			bool readFrom(const std::string& sequence, std::string& readData) {
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.readFrom(readData);
			}


			bool readFrom(const std::string& sequence, unsigned long& readData) { 
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.readFrom(readData);
			}

			bool readFrom(const std::string& sequence, std::vector <unsigned long>& readData) { 
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.readFrom(readData);
			}

			bool readFrom(const std::string& sequence, std::map<unsigned long, unsigned long>& readData) { 
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.readFrom(readData);
			}

			bool writeTo(const std::string& sequence, const std::string& writeData) {
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.writeTo(writeData);
			}

			bool writeTo(const std::string& sequence, unsigned long writeData, bool trigger = true) {
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.writeTo(writeData);
			}

			bool writeTo(const std::string& sequence, const std::vector<unsigned long>& writeData) {
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.writeTo(writeData);
			}

			bool writeTo(const std::string& sequence, const std::map<unsigned long, unsigned long>& writeData) {
				Str2SequenceEntry::iterator seqIter = m_lineSettings.find(sequence);
				if (m_lineSettings.end() == seqIter) return false;

				return seqIter->second.writeTo(writeData);
			}



		private:
			bool checkIfSameLines(const Str2Str& lineSettings);

			friend class CSequenceEntry;
		};

	};
};

#define _CURI_MX_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_MX_CONTROLLER_HEADER_INCLUDED_
