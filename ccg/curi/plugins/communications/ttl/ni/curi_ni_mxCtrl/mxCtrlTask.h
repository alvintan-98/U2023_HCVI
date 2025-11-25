#ifndef _CURI_DIO96_MX_CTRL_TASK_HEADER_INCLUDED_

#include <vector>
#include <list>
#include <map>
#include <ostream>
#include <NIDAQmx.h>

typedef std::map<std::string, bool, std::less<std::string> > Str2Bool;
typedef std::map<std::string, unsigned long, std::less<std::string> > Str2uLong;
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
#define LINE_MASK_SIZE (sizeof(unsigned long) * 8)
			enum dioTaskType { DIO_UNKNOWN, DIO_INPUT, DIO_OUTPUT, DIO_READ, DIO_WRITE };
			enum mxDataSizes { CMX_UINT_8 = sizeof(uInt8), CMX_UINT_16 = sizeof(uInt16), CMX_UINT_32 = sizeof(uInt32) };

			union portData {
				unsigned long ul;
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
				unsigned long m_lineMasks[LINE_MASK_SIZE];
				unsigned long m_portMask;
				std::string m_device;
				std::string m_niStr;
				mxDataSizes m_dataSize;
				unsigned long m_numLines;
				std::map<unsigned long, unsigned long > m_ports;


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
				unsigned long  getPortMask(void) { return m_portMask; }
				unsigned long getLinesMask(unsigned long lines);
				unsigned long getPortData(unsigned long data);
				mxDataSizes getDataSize(void) { return m_dataSize; }
				unsigned long numLines (void) { return m_numLines; }
				const std::map<unsigned long, unsigned long >& getPortsInUse(void) { return m_ports; }

			private:
				bool scanEntry(const std::string& entry, bool& devSet, unsigned long lineMasks[LINE_MASK_SIZE], unsigned long& numLines, std::map<unsigned long, unsigned long >& ports, std::vector<std::string>& niPorts);
				bool scanRange(const std::string& str, unsigned long& start, unsigned long& end, long& inc);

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
				unsigned long m_handshakeData;
				unsigned long m_stuckAtOne;
				unsigned long m_mask;
				std::string m_error;
				double m_delay;
				double m_pulseWidth;
				portData m_writeData;
				unsigned long m_triggered;
				unsigned long m_armed;
				unsigned long m_inPulse;
				std::vector <cmos_PrecisionTimer> m_readPulseDurations;

				// The following are shared accross all tasks to perform calibrated delays.
				static unsigned long m_calRead_1;
				static unsigned long m_calRead_50;
				static unsigned long m_calRead_100;
				static unsigned long m_calRead_1000;
				static TaskHandle m_calDelayHandle;


			private:
				void commonInit(void);

			public:
				CmxTaskNode() : m_accessID("") { commonInit(); }
				CmxTaskNode(const std::string& accessID) : m_accessID(accessID) { commonInit(); }
				virtual ~CmxTaskNode();

				bool setLineData(bool isInput, std::vector<std::string>& settings, Str2Str& globalSettings);
				const std::string& accessID(void) { return m_accessID; }

				bool shutdownTask(void);

				bool pulseLogic(void) { return m_pulseLogic; }
				bool edgeLogic(void) { return m_edgeLogic; }
				bool negativeLogic(void) { return m_negativeLogic; }
				long getPulseWidth(void) { return (long)(m_pulseWidth * 1.0e6); }
				unsigned long getDelay(void) { return (unsigned long)(m_delay * 1.0e6); }


				bool showAll(std::ostream& os, const std::string& indent);

				bool doOutput(unsigned long data, unsigned long dataSize);
				bool doInput(unsigned long& data, unsigned long mask, CmxTaskNode *ctrlLines = NULL, unsigned long ctrlMask = 0);
				void clearTriggers(unsigned long clearLines);
				TaskHandle startTask(void) { if (createLineHandle()) return m_Handle; return 0; }
				void setMxErrorStr(int e);
				const std::string& getNiLines(void) { return this->m_niPortInfo.niString(); }
				bool initLevels(void);
				bool createLineHandle(void);
				const std::map<unsigned long, unsigned long >& getPortsInUse(void) { return m_niPortInfo.getPortsInUse(); }

				bool setReadToLevel(void) {	return (m_isInput && !m_pulseLogic && !m_edgeLogic && !m_handshake); }

				unsigned long stuckAtOne(void) { return m_stuckAtOne; }

			private:
				bool scanDouble(const std::string& inStr, double& dVal);
				bool armed(unsigned long& data, unsigned long mask);
				bool triggered(unsigned long& data, unsigned long mask);



			public: // Static callback functions.

				static bool delayWithRead_uSec(unsigned long usec);
				static int32 CVICALLBACK onMonitorEvent(TaskHandle taskHandle, int32 signalID, void *callbackData);


			};

			typedef std::map<std::string, CmxTaskNode *, std::less<std::string> > Str2CmxTaskNodePtr;


			class CmxWriterNode {
				CmxTaskNode *m_lines;
				CmxWriterNode *m_multiLink;
				unsigned long m_value;
				bool m_ownMultiLink;
				unsigned long m_mask;
				unsigned long m_dataPoints;
				//				mxDataSizes m_dataPointSize;

			public:
				CmxWriterNode();
				CmxWriterNode(CmxTaskNode *lines, unsigned long mask, CmxWriterNode* mlNode = NULL);
				virtual ~CmxWriterNode();

				CmxWriterNode * getPtr(void) { return this; }
				CmxTaskNode *getLines(void) { return (m_multiLink == NULL ? m_lines : m_multiLink->m_lines); }
				CmxWriterNode *PrepMultiLink(void);
				bool setData(unsigned long  data);
				bool setSize(unsigned long points);

				bool isMultiLink(void) { return (m_multiLink == NULL ? false : true); }
				bool ownMultiLink(void) { return m_ownMultiLink; }

				bool passOwnership(CmxWriterNode *passTo) { try { passTo->m_ownMultiLink = true; m_ownMultiLink = false; } catch (...) { return false; } return true; }

				bool write(void);
				bool write(unsigned long  data);
			private:
				bool writeNodeLines(void);
				bool updateData(unsigned long data, unsigned long mask);

			};

			class CmxWriter {
			private:
				std::list<CmxWriterNode> m_nodeList;
				CmxWriterNode *m_lastNodeEntry;
			public:
				CmxWriter();
				CmxWriter(CmxTaskNode *lines, unsigned long mask);
				virtual ~CmxWriter();

				CmxWriterNode *getLastNode(void) { return m_lastNodeEntry; }
				bool updateMultiLink(unsigned long& maxWidth);

				bool insert(CmxTaskNode *lines, unsigned long mask, bool toFront);

				bool setSize(unsigned long points) { try { return m_nodeList.back().setSize(points); } catch (...) { return false;} }

				bool write(void);
				bool write(unsigned long  data);

			};

			class CmxTaskSequence {
			private:
				std::string m_accessID;
				bool m_isInput;
				bool m_isCtrl;
				bool m_useCtrl;
				bool m_sequence;
				bool m_serialize;
				bool m_asyncLatches;
				bool m_singleHex;
				unsigned long m_dataMask;
				unsigned long m_ctrlMask;
				unsigned long m_pulseRead;
				std::vector<CmxTaskSequence *>  m_sequenceList;
				CmxTaskNode *m_dataLines;
				CmxTaskNode *m_ctrlLines;
				CmxWriterNode *m_dataLoc;
				CmxWriterNode *m_ctrlLoc;
				std::map<unsigned long, CmxWriter *> m_timeWriteMap;
				std::map<unsigned long, CmxWriter *>::iterator m_writeDataPosition;


				unsigned long m_readData;
				bool m_haveReadData;



				void commonInit(void);
			public:
				CmxTaskSequence(void) { m_accessID = ""; commonInit(); }
				CmxTaskSequence(const std::string& id) : m_accessID(id) { commonInit(); }


				virtual ~CmxTaskSequence();

				bool showAll(std::ostream& os, const std::string& indent);
				bool readPoll(void);
				bool prepWrite(const std::string& input);
				bool writeNext(cmos_PrecisionTimer& timeMarker, double& pollTime);
				bool read(std::ostream& readData);

				bool isInput(void) { return m_isInput; }
				bool hasLines(void) { return (m_dataLines || m_ctrlLines); }
				bool usePulse(void) { 
					if (m_ctrlLines) return m_ctrlLines->pulseLogic();
					else if (m_dataLines) return m_dataLines->pulseLogic();
					return false; 
				}

				bool startMonitor(void);

				bool serialize(void) { return m_serialize; }


				static bool updateSequence(const std::string& accessID, std::map<std::string, CmxTaskSequence *, std::less<std::string> >& globalSequences, Str2CmxTaskNodePtr& globalTasks, const std::string& dioType, std::istream& settings, Str2Str& globalSettings);
				static bool reorderSequences(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& seq, Str2CmxTaskNodePtr& globalTasks);
				static bool prepSequenceTiming(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& seq, Str2CmxTaskNodePtr& globalTasks);
				static int32 CVICALLBACK onMonitorEvent(TaskHandle taskHandle, int32 signalID, void *callbackData);

				static bool reorderLines(const std::string& dev, Str2Str& lineSettings);

			private:
				void errorCleanup(bool createdLines, Str2CmxTaskNodePtr& taskList);
				bool updateSeqenceTask(const std::string& accessID, bool ctrl, Str2CmxTaskNodePtr& globalTasks, Str2Str& globalSettings, bool isInput, std::vector<std::string>& lineSettings, bool& createdLines);
				bool updateSequenceEntry(std::map<std::string, CmxTaskSequence *, std::less<std::string> >& globalSequences , Str2CmxTaskNodePtr& globalTasks, const std::string& dioType, std::istream& settings, Str2Str& globalSettings);
				bool prepReadTiming(void);
				bool prepWriteTiming(void);
				bool prepWriteTimingMap(std::map<unsigned long, CmxWriter *>& timeMap);
				bool updateWriteTimingDelays(std::map<unsigned long, CmxWriter *>& timeMap);
				bool addTiming(CmxTaskNode * whichTask, bool isDataLine, unsigned long mask, std::map<unsigned long, CmxWriter *>& timeMap, CmxWriterNode **dataLocation);

			};

			typedef std::map<std::string, CmxTaskSequence *, std::less<std::string> > Str2CmxTaskSequencePtr;
		};
	};
};

#define _CURI_DIO96_MX_CTRL_TASK_HEADER_INCLUDED_
#endif // _CURI_DIO96_MX_CTRL_TASK_HEADER_INCLUDED_
