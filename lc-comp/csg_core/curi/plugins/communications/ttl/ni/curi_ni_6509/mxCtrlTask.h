#ifndef _CURI_DIO96_MX_CTRL_TASK_HEADER_INCLUDED_

#include <vector>
#include <list>
#include <map>
#include <ostream>
#ifdef USE_NI_DDK
#include <compatNI.h>
#else
#include <NIDAQmx.h>
#endif

typedef std::map<std::string, bool, std::less<std::string> > Str2Bool;
typedef std::map<std::string, uint32_t, std::less<std::string> > Str2uLong;
typedef std::map<std::string, std::string, std::less<std::string> > Str2Str;



#if (defined(WIN32) || defined(_WINDOWS))


#pragma warning (disable : 4786)
#pragma warning( disable : 4290 ) // Visual C++ ignores the throw() spec at function decls. this disables it's warning

#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1))
// #define _SLEEP_MSEC_(a) { Sleep(a); }

#else

#define _STRNICMP_(s1, s2) strncasecmp(s1, s2, strlen(s1))
// #define _SLEEP_MSEC_(a) { struct timespec t, r ; t.tv_sec = 0; t.tv_nsec = (a * 1000000) ; nanosleep(&t, &r); }

#endif




namespace curi {
	namespace plugins {
		namespace helperApps {
#define LINE_MASK_SIZE (sizeof(uint32_t) * 8)
			enum dioTaskType { DIO_UNKNOWN, DIO_INPUT, DIO_OUTPUT, DIO_READ, DIO_WRITE };
			enum mxDataSizes { CMX_UINT_8 = sizeof(uInt8), CMX_UINT_16 = sizeof(uInt16), CMX_UINT_32 = sizeof(uInt32) };

			union portData {
				uint32_t ul;
				uInt32 ui32;
				uInt16 ui16;
				uInt8  ui8;
			};

//			union portDataPtr {
//				uInt8  *ui8;
//				uInt16 *ui16;
//				uInt32 *ui32;
//			};

			class CPortInfo {
			private:
				uint32_t m_lineMasks[LINE_MASK_SIZE];
				uint32_t m_portMask;
				std::string m_device;
				std::string m_niStr;
				mxDataSizes m_dataSize;
				uint32_t m_numLines;
				std::map<uint32_t, uint32_t > m_ports;


				void commonInit(void);
			public:
				CPortInfo() : m_device("Dev1") { commonInit(); }
				CPortInfo(const std::string& portData) : m_device("Dev1") { scanStr(portData); }
				virtual ~CPortInfo();

				const std::string& setDevice(const std::string& device) { m_device = device; return m_device; }
				bool scanStr(const std::string& inStr);
				const std::string& device(const std::string& dev) { m_device = dev; return m_device; }
				const std::string& device(void) { return m_device; }
				const std::string& niString(void) { return m_niStr; }
				const std::string& niString(const std::string& str) { m_niStr = str; return m_niStr; }
				const std::string& niMaskString(uint32_t mask, std::string& inStr);
				uint32_t  getPortMask(void) { return m_portMask; }
				uint32_t getLinesMask(uint32_t lines);
				uint32_t getPortData(uint32_t data);
				mxDataSizes getDataSize(void) { return m_dataSize; }
				uint32_t numLines (void) { return m_numLines; }
				const std::map<uint32_t, uint32_t >& getPortsInUse(void) { return m_ports; }

			private:
				bool scanEntry(const std::string& entry, bool& devSet, uint32_t lineMasks[LINE_MASK_SIZE], uint32_t& numLines, std::map<uint32_t, uint32_t >& ports, std::vector<std::string>& niPorts);
				bool scanRange(const std::string& str, uint32_t& start, uint32_t& end, int32_t& inc);

			};

			typedef std::map<std::string, CPortInfo, std::less<std::string> > Str2port;

			class CmxTaskNode {
			private:
				std::string m_accessID;
				CPortInfo m_niPortInfo;
				bool m_linesSet;
				bool  m_isInput;
				TaskHandle m_Handle;
				bool m_negativeLogic;
				bool m_pulseLogic;
				bool m_edgeLogic;
				bool m_handshake;
				bool m_changeDetection;
				bool m_edgeFilter;
				uint32_t m_handshakeData;
				uint32_t m_stuckAtOne;
				uint32_t m_mask;
				std::string m_error;
				double m_delay;
				double m_pulseWidth;
				portData m_writeData;
				uint32_t m_triggered;
				uint32_t m_armed;
				uint32_t m_inPulse;
				std::vector <cmos_PrecisionTimer> m_readPulseDurations;
				double m_minPulseWidthFilter;
				bool m_dio_extend_edge;

				// The following are shared accross all tasks to perform calibrated delays.
				static uint32_t m_calRead_1;
				static uint32_t m_calRead_50;
				static uint32_t m_calRead_100;
				static uint32_t m_calRead_1000;
				static TaskHandle m_calDelayHandle;


			private:
				void commonInit(void);

			public:
				CmxTaskNode() : m_accessID("") { commonInit(); }
				CmxTaskNode(const std::string& accessID) : m_accessID(accessID) { commonInit(); }
				virtual ~CmxTaskNode();

				bool setLineData(bool isInput, std::vector<std::string>& settings, Str2Str& globalSettings, bool haveEdgeDetection);
				const std::string& accessID(void) { return m_accessID; }

				bool shutdownTask(void);

				bool pulseLogic(void) { return m_pulseLogic; }
				bool edgeLogic(void) { return m_edgeLogic; }
				bool handshakeLogic(void) { return m_handshake; }
				bool negativeLogic(void) { return m_negativeLogic; }
				int32_t getPulseWidth(void) { return (int32_t)(m_pulseWidth * 1.0e6); }
				uint32_t getDelay(void) { return (uint32_t)(m_delay * 1.0e6); }
				uint32_t getMask(void) { return m_mask; }


				bool showAll(std::ostream& os, const std::string& indent);

				bool doOutput(uint32_t data, uint32_t dataSize);
				bool doInput(uint32_t& data, uint32_t mask, bool changeDetectTrigger, CmxTaskNode *ctrlLines = NULL, uint32_t ctrlMask = 0);
				void clearTriggers(uint32_t clearLines);
				TaskHandle startTask(void) { if (createLineHandle()) return m_Handle; return 0; }
				void setMxErrorStr(int e);
				const std::string& getNiLines(void) { return this->m_niPortInfo.niString(); }
				bool initLevels(void);
				bool createLineHandle(void);
				const std::map<uint32_t, uint32_t >& getPortsInUse(void) { return m_niPortInfo.getPortsInUse(); }

				bool setReadToLevel(void) {	return (m_isInput && !m_pulseLogic && !m_edgeLogic && !m_handshake); }

				uint32_t stuckAtOne(void) { return m_stuckAtOne; }

				bool disableChangeDetection(void);
				bool enableChangeDetection(DAQmxSignalEventCallbackPtr funcPtr, void *callbackData, uint32_t changeMask);
				inline double setMinPulseWidthFilter(double mpw) { m_minPulseWidthFilter = mpw; return m_minPulseWidthFilter; }

			private:
				bool scanDouble(const std::string& inStr, double& dVal);
				bool triggered(uint32_t& data);
				bool armed(uint32_t& data, uint32_t mask, bool cDetect);
				bool triggered(uint32_t& data, uint32_t maski, bool cDetect);



			public: // Static callback functions.

				static bool delayWithRead_uSec(uint32_t usec);
				static int32 CVICALLBACK onMonitorEvent(TaskHandle taskHandle, int32 signalID, void *callbackData);


			};

			typedef std::map<std::string, CmxTaskNode *, std::less<std::string> > Str2CmxTaskNodePtr;


			class CmxWriterNode {
				CmxTaskNode *m_lines;
				CmxWriterNode *m_multiLink;
				uint32_t m_value;
				bool m_ownMultiLink;
				uint32_t m_mask;
				uint32_t m_dataPoints;
				//				mxDataSizes m_dataPointSize;

			public:
				CmxWriterNode();
				CmxWriterNode(CmxTaskNode *lines, uint32_t mask, CmxWriterNode* mlNode = NULL);
				virtual ~CmxWriterNode();

				CmxWriterNode * getPtr(void) { return this; }
				CmxTaskNode *getLines(void) { return (m_multiLink == NULL ? m_lines : m_multiLink->m_lines); }
				CmxWriterNode *PrepMultiLink(void);
				bool setData(uint32_t  data);
				bool setSize(uint32_t points);

				bool isMultiLink(void) { return (m_multiLink == NULL ? false : true); }
				bool ownMultiLink(void) { return m_ownMultiLink; }

				bool passOwnership(CmxWriterNode *passTo) { try { passTo->m_ownMultiLink = true; m_ownMultiLink = false; } catch (...) { return false; } return true; }

				bool write(void);
				bool write(uint32_t data);
			private:
				bool writeNodeLines(void);
				bool updateData(uint32_t data, uint32_t mask);

			};

			class CmxWriter {
			private:
				std::list<CmxWriterNode> m_nodeList;
				CmxWriterNode *m_lastNodeEntry;
			public:
				CmxWriter();
				CmxWriter(CmxTaskNode *lines, uint32_t mask);
				virtual ~CmxWriter();

				CmxWriterNode *getLastNode(void) { return m_lastNodeEntry; }
				bool updateMultiLink(uint32_t& maxWidth);

				bool insert(CmxTaskNode *lines, uint32_t mask, bool toFront);

				bool setSize(uint32_t points) { try { return m_nodeList.back().setSize(points); } catch (...) { return false;} }

				bool write(void);
				bool write(uint32_t  data);

			};

			class CmxTaskSequence {
			private:
				std::string m_accessID;
				bool m_isInput;
				bool m_isCtrl;
				bool m_useCtrl;
				bool m_usingChangeDetect;
				bool m_sequence;
				bool m_serialize;
				bool m_asyncLatches;
				bool m_singleHex;
				uint32_t m_dataMask;
				uint32_t m_ctrlMask;
				uint32_t m_pulseRead;
				std::vector<CmxTaskSequence *>  m_sequenceList;
				CmxTaskNode *m_dataLines;
				CmxTaskNode *m_ctrlLines;
				CmxWriterNode *m_dataLoc;
				CmxWriterNode *m_ctrlLoc;
				std::map<uint32_t, CmxWriter *> m_timeWriteMap;
				std::vector<std::pair<uint32_t, CmxWriter * > > m_timeWriteMarks;
				size_t m_writeDataPosition;


				uint32_t m_readData;
				bool m_haveReadData;



				void commonInit(void);
			public:
				CmxTaskSequence(void) { m_accessID = ""; commonInit(); }
				CmxTaskSequence(const std::string& id) : m_accessID(id) { commonInit(); }


				virtual ~CmxTaskSequence();

				bool showAll(std::ostream& os, const std::string& indent);
				bool readPoll(bool changeDetectTrigger = false);
				bool prepWrite(const std::string& input);
				bool writeNext(cmos_PrecisionTimer& timeMarker, double& pollTime);
				bool read(std::ostream& readData, bool clear = false);

				bool isInput(void) { return m_isInput; }
				bool hasLines(void) { return (m_dataLines || m_ctrlLines); }
				bool usePulse(void) { 
					if (m_ctrlLines) return m_ctrlLines->pulseLogic();
					else if (m_dataLines) return m_dataLines->pulseLogic();
					return false; 
				}
				bool isCtrl(void) { return m_isCtrl; }
				bool isSequence(void) { return m_sequence; }
				bool needChangeDetect(void) {
					if (!m_isCtrl) {
						if (NULL != m_ctrlLines) {
							if (!m_ctrlLines->handshakeLogic()) return true;
							else return false;
						}
						if (NULL != m_dataLines) {
							if (m_dataLines->handshakeLogic()) return false;
							if (m_dataLines->pulseLogic() || m_dataLines->edgeLogic()) return true;
						}
					}
					return false;
				}

				bool usingChangeDetect(bool b);

				bool startMonitor(void);

				bool serialize(void) { return m_serialize; }


				static bool updateSequence(const std::string& accessID, std::map<std::string, CmxTaskSequence *, std::less<std::string> >& globalSequences, Str2CmxTaskNodePtr& globalTasks, const std::string& dioType, std::istream& settings, Str2Str& globalSettings, bool isChangeDetectCard);
				static bool reorderSequences(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& seq, Str2CmxTaskNodePtr& globalTasks);
				static bool prepSequenceTiming(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& seq, Str2CmxTaskNodePtr& globalTasks, double mpw);

				static bool reorderLines(const std::string& dev, Str2Str& lineSettings);

			private:
				void errorCleanup(bool createdLines, Str2CmxTaskNodePtr& taskList);
				bool updateSeqenceTask(const std::string& accessID, bool ctrl, Str2CmxTaskNodePtr& globalTasks, Str2Str& globalSettings, bool isInput, std::vector<std::string>& lineSettings, bool& createdLines, bool isChangeDetectCard);
				bool updateSequenceEntry(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& globalSequences , Str2CmxTaskNodePtr& globalTasks, const std::string& dioType, std::istream& settings, Str2Str& globalSettings, bool isChangeDetectCard);
				bool prepReadTiming(double mpw);
				bool prepWriteTiming(void);
				bool prepWriteTimingMap(std::map<uint32_t, CmxWriter *>& timeMap);
				bool updateWriteTimingDelays(std::map<uint32_t, CmxWriter *>& timeMap);
				bool addTiming(CmxTaskNode * whichTask, bool isDataLine, uint32_t mask, std::map<uint32_t, CmxWriter *>& timeMap, CmxWriterNode **dataLocation);

				static int32 CVICALLBACK onChangeDetection(TaskHandle taskHandle, int32 signalID, void *callbackData);
			};

			typedef std::map<std::string, CmxTaskSequence *, std::less<std::string> > Str2CmxTaskSequencePtr;
		};
	};
};

#define _CURI_DIO96_MX_CTRL_TASK_HEADER_INCLUDED_
#endif // _CURI_DIO96_MX_CTRL_TASK_HEADER_INCLUDED_
