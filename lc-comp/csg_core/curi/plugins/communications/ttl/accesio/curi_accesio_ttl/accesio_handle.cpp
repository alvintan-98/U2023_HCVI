#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <sys/select.h>
#include <signal.h>
#include <sys/wait.h>
#include <libusb.h>
#define __aiousb_cplusplus
#include "accesio_handle.h"
#include <algorithm>
#include <mutex>
#include "aiousb.h"
#include <aiousb.h>

#define NUMBER_OF_NI_6509_PORTS	12
#define LINES_PER_PORT			8

#include <sys/time.h>

#include <iostream>
#include <fstream>
#include <sstream>
typedef enum { 
    SUCCESS = 0,
    USB_ERROR = -1,
    NO_DEVICE_FOUND = -2
} EXIT_CODE;

#undef BITS_PER_BYTE
#define BITS_PER_BYTE 8
#define MAX_DIO_BYTES 12
#define MASK_BYTES  (( MAX_DIO_BYTES + BITS_PER_BYTE - 1 ) / BITS_PER_BYTE)
#define MAX_NAME_SIZE 20


// for keeping track of latched values and retrieving them
#define READ_LATCHED_VALUES 0x14
#define PREP_FOR_LATCH 0x3c

class portScanData {
public:
    union u_portData {
        uInt8         ui8  [NUMBER_OF_NI_6509_PORTS];
        uInt16        ui16 [(NUMBER_OF_NI_6509_PORTS/2)];
        unsigned long ul   [(NUMBER_OF_NI_6509_PORTS/4)];;
        uInt32        ui32 [(NUMBER_OF_NI_6509_PORTS/4)];;;
    };

    typedef std::vector<u_portData *> PortData;

    PortData m_activePins;
    bool m_validDecode;
public:
    portScanData() {
        m_validDecode = false;
    }
    portScanData(const std::string& scanData) {
        m_validDecode = false;
        scan(scanData);
    }

    bool scan(const std::string& scan) {
        m_validDecode = false;
        if (scan.length() < 1) return false;
        std::string scanData(scan);
        std::vector<std::string> l_list;

        size_t cLoc = std::string::npos, sPos = 0;

        do {
            cLoc = scanData.find_first_of(",;", sPos);
            if (std::string::npos != cLoc) {
                scanData.at(cLoc) = ' ';
                sPos = cLoc; sPos++;
            }
        } while (std::string::npos != cLoc);


        std::transform(scanData.begin(), scanData.end(), scanData.begin(), tolower);

        std::istringstream l_is(scanData);

        m_validDecode = true;

        std::string readEach;

        while (!l_is.eof()) {
            l_is >> readEach;
            if (readEach.length() > 0) m_validDecode = scanEntry(readEach);
        }

        return m_validDecode;
    }

    const PortData& getPortData(void) { return m_activePins;}


private:
    bool scanEntry(const std::string& line) {
        if (line.length() < 1) return false;

        std::vector<std::string> l_list;

        size_t cLoc = std::string::npos, sPos = 0;

        do {
            cLoc = line.find_first_of("/", sPos);
            if (std::string::npos == cLoc) l_list.push_back(line.substr(sPos));
            else {
                l_list.push_back(line.substr(sPos, (cLoc - sPos)));
                sPos = cLoc; sPos++;
            }
        } while (std::string::npos != cLoc);

        if (l_list.size() < 2) return false;

        unsigned long devNum = 0;

        if (1 != sscanf(l_list[0].substr(strlen("dev")).c_str(), "%lu", &devNum)) return false;

        if (devNum > m_activePins.size()) {
            m_activePins.resize(devNum, NULL);
            for (size_t idx = 0; idx < m_activePins.size(); idx++) {
                if (NULL == m_activePins[idx]) {
                    m_activePins[idx] =  new u_portData;
                    memset(m_activePins[idx], 0, sizeof(u_portData));
                }
            }
        }

        if (l_list[1].compare(0, strlen("port"), "port") != 0) return false; // Not a port line, therefore not NI 6509

        unsigned long startPort = NUMBER_OF_NI_6509_PORTS + 1, endPort = NUMBER_OF_NI_6509_PORTS + 1;
        unsigned long startLine = 1, endLine = LINES_PER_PORT;

        int portScan = sscanf(l_list[1].substr(strlen("port")).c_str(), "%lu:%lu", &startPort, &endPort);

        if ((0 == portScan) || (startPort > NUMBER_OF_NI_6509_PORTS)) return false;
        if (1 == portScan) endPort = startPort;

        int lineScan = 0;
        unsigned long  lineMask = 0x00;

        if (l_list.size() > 2) {
            if (l_list[2].compare(0, strlen("line"), "line") != 0) return false; // Not a port line, therefore not NI 6509
            lineScan = sscanf(l_list[2].substr(strlen("line")).c_str(), "%lu:%lu", &startLine, &endLine);
            if ((0 == lineScan) || (startLine > LINES_PER_PORT)) return false;
        }

        if (0 == lineScan) lineMask = 0x0FF;
        else if (1 == lineScan) lineMask = (0x01 << startLine);
        else { // range of lines
            if (endLine > LINES_PER_PORT) return false; // already checked start line above.
            if (endLine < startLine) { // swap
                unsigned long tmp = endLine;
                endLine = startLine;
                startLine = tmp;
            }
            for (unsigned long idx = startLine; idx <= endLine; idx++) lineMask |= (0x01 << idx);
        }



        if (endPort < startPort) { // swap
            unsigned long tmp = endPort;
            endPort = startPort;
            startPort = tmp;
        }
        for (unsigned long idx = startPort; idx <= endPort; idx++) {
            m_activePins[(devNum-1)]->ui8[idx] |= lineMask;
        }

        return true;
    }
};

class __accesio_Card : public curi::utilities::CThreadCallback {
public:
    class onEventCallback {
    private:
        DAQmxSignalEventCallbackPtr m_sigEventCallback;
        void *m_sigEventCallbackData;
        __TaskHandle* m_funcTask;
        uInt32 m_sigEventOptions;
        int32 m_sigID;
        portScanData m_riseEdgeDetect;
        portScanData m_fallEdgeDetect;

        bool m_haveRiseEdgeDetect;
        bool m_haveFallEdgeDetect;

        void commonInit(void) {
            m_sigEventCallback = NULL;
            m_sigEventCallbackData = NULL;
            m_sigEventOptions = 0;
            m_sigID = 0;
            m_funcTask = NULL;
            m_haveRiseEdgeDetect = false;
            m_haveFallEdgeDetect = false;
        }

    public:
        onEventCallback() {
            commonInit();
        }

        onEventCallback(__TaskHandle* tHandle) {
            commonInit();
            m_funcTask = tHandle;
        }

        int32 RegisterSignalEvent        (std::vector<__accesio_Card*>& cards, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
        {
            if (!m_funcTask) return 0;
            
            if (NULL == callbackFunction)
            {
                m_sigEventCallback = NULL;
                m_sigEventCallbackData = NULL;
                m_sigID = 0;
                m_sigEventOptions = 0;
            }
            else
            {
                m_sigEventCallback = callbackFunction;
                m_sigEventCallbackData = callbackData;
                m_sigID = signalID;
                m_sigEventOptions = options;
                for (size_t idx = 0; idx < cards.size(); idx++)
                {
                    cards[idx]->setInterrupts(0);
                }
            }
            return 0;
        }


        bool CfgChangeDetectionTiming   (std::vector<__accesio_Card*>& cards, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan, std::string& errorStr)
        {
            m_haveRiseEdgeDetect = false;
            m_haveFallEdgeDetect = false;
            m_riseEdgeDetect.scan(risingEdgeChan);
            m_fallEdgeDetect.scan(fallingEdgeChan);

            {
                const portScanData::PortData& l_portData = m_riseEdgeDetect.getPortData();
                for (size_t nCard = 0; nCard < l_portData.size(); nCard++) {
                    if (nCard < cards.size()) {
                        for (unsigned int portNum = 0; portNum < NUMBER_OF_NI_6509_PORTS; portNum++) {
                            if (l_portData[nCard]->ui8[portNum]) {
                                m_haveRiseEdgeDetect = true;
                                cards[nCard]->edgeRise(portNum, l_portData[nCard]->ui8[portNum]);
                            }
                        }
                    }
                }
            }

            {
                const portScanData::PortData& l_portData = m_fallEdgeDetect.getPortData();
                for (size_t nCard = 0; nCard < l_portData.size(); nCard++) {
                    if (nCard < cards.size()) {
                        for (unsigned int portNum = 0; portNum < NUMBER_OF_NI_6509_PORTS; portNum++) {
                            if (l_portData[nCard]->ui8[portNum]) {
                                m_haveFallEdgeDetect = true;
                                cards[nCard]->edgeFall(portNum, l_portData[nCard]->ui8[portNum]);
                            }
                        }
                    }
                }
            }
            return(m_haveRiseEdgeDetect || m_haveFallEdgeDetect);
        }

        bool testForCallback(bool risingEdgeTriggered, bool fallingEdgeTriggered, bool edgeTriggered, bool overflow) {
             int32 r = 0;
             if ((NULL == m_funcTask) || (NULL == m_sigEventCallback)) return false;
             r = m_sigEventCallback(m_funcTask, m_sigID, m_sigEventCallbackData);
             return(0 == r ? true : false);
        }
    };

    typedef std::map<__accesio_TaskHandle *, onEventCallback * > task2event;

private:
    int m_devID;
    unsigned long m_portInUse[NUMBER_OF_NI_6509_PORTS];
    bool m_isInput[NUMBER_OF_NI_6509_PORTS];
    task2event m_eventTasks; // Fill this in next.
    std::vector<std::vector<unsigned char> > m_prevReads;
    unsigned char m_intrMask;

    curi::utilities::CThread m_monitorThread;
    curi::utilities::CsemaphoreCtrl m_eventLock;
    bool m_gotHup;
    unsigned char m_outMaskBuf[2];
    
    unsigned char m_prev[12];
    bool m_hasPrev[12];
    
    std::mutex m_readAccessMutex;
    std::mutex m_deviceMutex;
    
    bool m_edgeFilter[12];
    
    bool m_initComplete;

    void commonInit(void) {
        for (size_t idx = 0; idx < NUMBER_OF_NI_6509_PORTS; idx++) {
            m_portInUse[idx] = 0x0;
            m_isInput[idx] = true;
            m_edgeFilter[idx] = false;
            m_prev[idx] = 0;
            m_hasPrev[idx] = false;
        }
        m_gotHup = false;
        createDevice();
    }
public:
    __accesio_Card() : m_devID(-1), m_prevReads(12), m_outMaskBuf{0, 0}, m_initComplete(false) { commonInit();}
    __accesio_Card(int devID) : m_devID(devID), m_prevReads(12), m_eventLock(false), m_outMaskBuf{0, 0}, m_initComplete(false) { commonInit(); }

    virtual ~__accesio_Card() {
        destroyDevice();
    }

    int32 resetDevice(std::string& errorStr) {
        createDevice();
        return 0;
    }

    int32 getCardID(std::string& cardID, std::string& errorStr) { cardID = "PCI-6509"; return 0;}

    bool accessPort(unsigned long port, unsigned long lines = ((unsigned long) -1), bool isInput = true) {
        if (m_portInUse[port] & lines) return false;
        if (m_portInUse[port] && (isInput != m_isInput[port])) return false; // port was already created with a different direction.
        m_portInUse[port] |= lines;
        m_isInput[port] = isInput;
        return true;
    }

    task2event& getTaskEvents(void) { return m_eventTasks;}

    void releasePort(unsigned long port, unsigned long lines = ((unsigned long) -1)) {
        m_portInUse[port] &= ~lines;
        m_isInput[port] = true;
    }

    bool initDirection(unsigned long port) {
#ifndef WINDOWS_CURI
        if (m_devID < 0) return false;
        unsigned char triStateBuf[12];
        std::fill(triStateBuf, triStateBuf + 12, 0xff);
        unsigned long configResult = AIOUSB::AIOUSB_SUCCESS;
        size_t offset = 0;
        size_t adjustedPort = port;
        if (port > 7)
        {
            offset = 1;
            adjustedPort -= 8;
        }
        unsigned char tempOutBuf = m_outMaskBuf[offset];
        if (!m_isInput[port]) // not input so output
            m_outMaskBuf[offset] = tempOutBuf | (1 << adjustedPort);
        else
            m_outMaskBuf[offset] = tempOutBuf & ~(1 << adjustedPort);
        if (m_outMaskBuf[offset] == tempOutBuf)
            return true;
        {
	    std::lock_guard<std::mutex> lock(m_deviceMutex);
	    do {
                configResult = AIOUSB::DIO_Configure(m_devID, AIOUSB::AIOUSB_FALSE, &m_outMaskBuf, &triStateBuf);
        	if (debugAccesio && configResult != AIOUSB::AIOUSB_SUCCESS)
                    fprintf(stderr, "initDirection : %s\n", AIOUSB::AIOUSB_GetResultCodeAsString(configResult));
            } while (configResult != AIOUSB::AIOUSB_SUCCESS);
	}
        

#endif
        return true;
    }

    bool enableMasterInterrupt(bool enable = true) {
        if (m_devID < 0) return false;

        return true;
    }

    bool setInterrupts(unsigned char intrMask);

    bool testOnEvent(void) {
        if ((m_devID < 0) || (m_eventTasks.size() < 1)) return false;
        task2event::iterator iter;
        for (iter=m_eventTasks.begin(); iter != m_eventTasks.end(); iter++) iter->second->testForCallback(true, true, true, false);
        return true;
    }

    bool WriteU8(unsigned long port, const unsigned char data) {
        bool ok = true;
        if (!m_portInUse[port] || m_isInput[port]) return false;

#ifndef WINDOWS_CURI
        if (m_devID < 0) return false;
	std::lock_guard<std::mutex> lock(m_deviceMutex);
	unsigned long res = AIOUSB::AIOUSB_SUCCESS;
	do {
	    res = AIOUSB::DIO_Write8(m_devID, port, data & m_portInUse[port]);
	    if (debugAccesio && res != AIOUSB::AIOUSB_SUCCESS)
		fprintf(stderr, "WriteU8 : DIO_Write8 : %s\n", AIOUSB::AIOUSB_GetResultCodeAsString(res));	
	}
        while (res != AIOUSB::AIOUSB_SUCCESS);
#endif
        return ok;
    }

    bool edgeRise(unsigned long port, const unsigned char data) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;
        return ok;
    }

    bool edgeFall(unsigned long port, const unsigned char data) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

        return ok;
    }

    bool ReadU8(unsigned long port, uInt8& readBack, uInt8 readMask, bool changeDetection, bool& bufReadValid) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

#ifndef WINDOWS_CURI
        if (!changeDetection)
        {
            AIOUSB::DIO_Read8(m_devID, port, &readBack);
	    if ((debugAccesio) && (port == debugPort)) {
		fprintf(stderr, "ReadU8: %x from port %lu\n", readBack, port);
	    }
            return true;
        }
        std::lock_guard<std::mutex> lock(m_readAccessMutex);
        if (!m_hasPrev[port] || (m_prevReads[port].size() < 1))
    	    bufReadValid = false;
    	else
        {
            readBack = m_prevReads[port].front();
            bufReadValid = true;
            if (m_prevReads[port].size() <= 1)
                m_hasPrev[port] = false;
            else
                m_prevReads[port].erase(m_prevReads[port].begin());
        }
        readBack &= readMask;
	if (debugAccesio && (port == debugPort) && bufReadValid) {
            fprintf(stderr, "ReadU8: %02x was read for port %lu\n", readBack, port);
	}

#endif
        return ok;
    }

    bool SetMinEdge(unsigned long mask) {
        if (m_devID < 0) return false;
        bool ok = true;
        return ok;
    }

    bool EdgeFilter(unsigned long port, const uInt8 data) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

        if (m_devID < 0) return false;

        m_edgeFilter[port] = true;
        return ok;
    }

    void configComplete() { m_initComplete = true; }

    curi::utilities::CsemaphoreCtrl& getTaskEventLock(void) { return m_eventLock;}
    
    static bool debugAccesio;
    static unsigned int  debugPort;

private:

    bool stopMonitorThread(void) {
        return m_monitorThread.stop();
    }

    bool startMonitorThread(void) {
        bool ok = m_monitorThread.stop();

        if (ok) ok = m_monitorThread.setCallback(this);
        if (ok) ok = m_monitorThread.start();
        return ok;
    }

    void stopRequestedEvent(void) { m_gotHup = true;}
    bool stopped(void) { m_gotHup = false; return true;}

    bool run(void)
    {
        while (!stopRequested() && !(m_devID < 0) && !m_gotHup)
        {
            // usleep(4999);
            //5200 seems to work
            //usleep(200000);
            //usleep(5000);// works with 600Hz tick rate
            //usleep(5000);// works with 10kHz tick rate
            //usleep(4950);// works with 5kHz
            //usleep(4500);// works with 2.5kHz
            //usleep(4250);// works with 1.25kHz
            //usleep(20000);
            usleep(1000);
	    unsigned long bufferLength = 49; // 36 + 12(current) + 1 (num ticks since last read
            unsigned char buffer[bufferLength];
	    const unsigned int prevBufferLength = 49;
	    static unsigned char prevBuffer[prevBufferLength];
            unsigned long res;
            {
		std::lock_guard<std::mutex> lock(m_deviceMutex);
		do {
	            res = AIOUSB::GenericVendorRead(m_devID, READ_LATCHED_VALUES, 0, 0, &buffer, &bufferLength);
                    if (res != AIOUSB::AIOUSB_SUCCESS)
                    {
                        if (debugAccesio)
                            fprintf(stderr, "__accesio_Card::run : %s\n", AIOUSB::AIOUSB_GetResultCodeAsString(res));
                    }
#if 0
                    else if (buffer[48] < 1)
                    {
                        if (debugAccesio)
                            fprintf(stderr, "no new ticks\n");
                        continue;            
                    }
		    else
		    {
			if (debugAccesio)
			    fprintf(stderr, "num ticks : %d\n", buffer[48]);
		    }
#endif
		} while (res != AIOUSB::AIOUSB_SUCCESS);
	    }           
            for (unsigned int ndx = 0; ndx < 12; ++ndx)
            {
                if (!m_isInput[ndx] || !m_portInUse[ndx]) continue;
                if (m_prevReads[ndx].size() > 50) continue; 
                if (debugAccesio)
                {
		    bool buffDiff (false);
                    for (unsigned int someNum = 0; someNum < 36; ++someNum)
                    {
                        if (someNum == debugPort || someNum == debugPort + 12 || someNum == debugPort + 24)
			    if (buffer[someNum] != prevBuffer[someNum]) {
				fprintf(stderr, "buffer[%d] is: %02x  prevBuffer[%d] is: %02x\n", someNum, buffer[someNum], someNum, prevBuffer[someNum]);
				prevBuffer[someNum] = buffer[someNum];
				buffDiff = true;
			    }
                    }
		    if (buffDiff == true)
			fprintf(stderr, "\n");

		}   
                {
                    std::lock_guard<std::mutex> lock(m_readAccessMutex);
                    if (m_prevReads[ndx].empty()) // guranteed to be first time run runs
                    {
                        if (debugAccesio && (ndx == debugPort)) {
                            fprintf(stderr, "first write case: port %x, wrote %x\n", ndx, buffer[ndx]);
			}
                       	m_hasPrev[ndx] = true;
                        m_prev[ndx] = buffer[ndx];
                        m_prevReads[ndx].push_back(buffer[ndx]);
                        continue;
                    }
                }
                unsigned char current, wentLow, wentHigh, curBitMask = 0, whoChanged = 0;
                current = buffer[ndx];
                wentLow = buffer[ndx + 12];
                wentHigh = buffer[ndx + 24];
                unsigned char whoChangedSet = 0;
                for ( ; curBitMask < 8; ++curBitMask)
                {
                    unsigned char mask = 0x01 << curBitMask;
                    unsigned char currentMasked = current & mask;
                    unsigned char wentLowMasked = wentLow & mask;
                    unsigned char wentHighMasked = wentHigh & mask;
                    
                    unsigned char prevReadBit = current & mask;
                    prevReadBit = m_prev[ndx] & mask;
                    
                    // 111 or 000 do nothing since it will be handled below
                    
                    if (currentMasked == mask && wentLowMasked == 0 && wentHighMasked == mask)
                    {
                        if (prevReadBit) // do nothing, want a zero here
                        {   
                            if (whoChangedSet)
                                whoChanged = whoChanged & ~mask;
                            else
                               whoChanged = m_prev[ndx] & ~mask;
                            whoChangedSet |= mask;
                        }
                    }
                    else if (currentMasked == 0 && wentLowMasked == 0 && wentHighMasked == mask)
                    {
                        if (prevReadBit == 0) // add a 1 here
                        {
                            if (whoChangedSet)
                                whoChanged |= mask;
                            else
                                whoChanged = mask | (m_prev[ndx] & ~mask);
                            whoChangedSet |= mask;
                        }
                    }
                }

                {
                    if (!whoChangedSet && (current == m_prev[ndx]) && (wentLow == m_prev[ndx]) && (wentHigh == m_prev[ndx]))
                    {
                        continue;
                    }
		    if (current == 0 && wentLow == 0xff && wentHigh == 0)
		    {
			if (debugAccesio)
			    fprintf(stderr, "reset state\n");
		    	continue;
		    }
                    std::lock_guard<std::mutex> lock(m_readAccessMutex);
                    
                    if (whoChangedSet)
                    {
                        m_prevReads[ndx].push_back((whoChanged & whoChangedSet) | (buffer[ndx] & ~whoChangedSet));
                        if (debugAccesio && (ndx == debugPort)) {
                            fprintf(stderr, "special wrote %x to cache, port %d\n", m_prevReads[ndx].back(), ndx);
			}
		    }
                    m_prevReads[ndx].push_back(buffer[ndx]);
                    if ((m_prevReads[ndx].size() > 1) && !m_hasPrev[ndx])
                    {
                        m_prevReads[ndx].erase(m_prevReads[ndx].begin());
                        m_hasPrev[ndx] = true;
                    }    
                    m_prev[ndx] = current;
                    if (debugAccesio && (ndx == debugPort)) {
                        fprintf(stderr, "wrote current value, %x to cache, port %d\n", m_prevReads[ndx].back(), ndx);
			}
		}
            }
            if (m_eventLock.access(100)) {
                testOnEvent();
                m_eventLock.release();
            }
        }
        return true;
    }


    void createDevice(void) {

#ifndef WINDOWS_CURI
        if (m_devID < 0) return;
#endif
    }

    void destroyDevice(void);
};

class __manageCardList {
private:
    std::map<std::string, __accesio_Card *, std::less<std::string> > m_systemCardList;
    int m_devID;
    std::string m_devName;


    typedef struct {
        unsigned char outputMask[ MASK_BYTES ];
        unsigned char readBuffer[ MAX_DIO_BYTES ];		// image of data read from board
        unsigned char writeBuffer[ MAX_DIO_BYTES ];		// image of data written to board
        char name[ MAX_NAME_SIZE + 2 ];
        unsigned long productID;
        unsigned long nameSize;
        unsigned long numDIOBytes;
        unsigned long numCounters;
        uint64_t serialNumber;
        int index;
    }  DeviceInfo;

    DeviceInfo device;

public:
    __manageCardList() : m_devID(-1) {
#ifdef WINDOWS_CURI
        m_systemCardList["dev1"] = new __accesio_Card("dev1");
#else
	initCard();
#endif
    }
    void initCard()
    {
	AIOUSB::AIOUSB_Exit();
    	if (findUSBDevice())
            if (initUSBDevice())
            {
                unsigned char tempBuf = 0;
                unsigned long bufSize = 0;
                unsigned long configResult = 0;		
		
                do {
		    // The divisor is calculated by divisor = 65535 - (12000000 / tickRateHz)
		    configResult = AIOUSB::GenericVendorWrite(m_devID, PREP_FOR_LATCH, 60735, 0x8001, &tempBuf, &bufSize); // .4ms tick rate. 5 ticks for a 2ms pulse
                    if (configResult != AIOUSB::AIOUSB_SUCCESS)
                        fprintf(stderr, "__manageCardList1: %s\n", AIOUSB::AIOUSB_GetResultCodeAsString(configResult));
                } while (configResult != AIOUSB::AIOUSB_SUCCESS);
                tempBuf = 1;
                bufSize = 1;

                do {
                    configResult = AIOUSB::GenericVendorWrite(m_devID, PREP_FOR_LATCH, 0, 0x0061, &tempBuf, &bufSize);

                    if (configResult != AIOUSB::AIOUSB_SUCCESS)
                        fprintf(stderr, "__manageCardList2: %s\n", AIOUSB::AIOUSB_GetResultCodeAsString(configResult));
                } while (configResult != AIOUSB::AIOUSB_SUCCESS);

                do {
                    configResult = AIOUSB::AIOUSB_SetCommTimeout(m_devID, 1);

                    if (__accesio_Card::debugAccesio && configResult != AIOUSB::AIOUSB_SUCCESS)
                        fprintf(stderr, "__manageCardList: %s\n", AIOUSB::AIOUSB_GetResultCodeAsString(configResult));
                } while (configResult != AIOUSB::AIOUSB_SUCCESS);
	    }
    }
    virtual ~__manageCardList() {
        std::map<std::string, __accesio_Card *, std::less<std::string> >::iterator iter;
        for (iter = m_systemCardList.begin(); iter != m_systemCardList.end(); iter++) {
            delete iter->second;
        }
        m_systemCardList.clear();
    }

    bool findUSBDevice()
    {
        unsigned long result = AIOUSB::AIOUSB_Init();
        if( result != AIOUSB::AIOUSB_SUCCESS ) {
            if (__accesio_Card::debugAccesio)
                fprintf(stderr, "findUSBDevice : Can't initialize AIOUSB USB device\n");
            return false;
        }
        
        unsigned long deviceMask = AIOUSB::GetDevices();
        if( deviceMask == 0 ) {
            if (__accesio_Card::debugAccesio)
                fprintf(stderr, "findUSBDevice : No ACCES devices found on USB bus\n" );
            return false;
        }
        
        int devicesFound = 0;
        int index = 0;
        while (deviceMask != 0) {
            if( ( deviceMask & 1 ) != 0 ) {
                // found a device, but is it the correct type?
                device.nameSize = MAX_NAME_SIZE;
                result = AIOUSB::QueryDeviceInfo( index,
                                          &device.productID,
                                          &device.nameSize,
                                          device.name,
                                          &device.numDIOBytes,
                                          &device.numCounters
                                          );
                if( result == AIOUSB::AIOUSB_SUCCESS ) {
                    if( device.productID == AIOUSB::USB_DIO_96 ) { // found a USB-DIO-96
                        device.index = index;
                        devicesFound++;
                        m_devName = "Dev1";
                        std::transform(m_devName.begin(), m_devName.end(), m_devName.begin(), tolower);
                        m_devID = index; // assuming there is only one card for the moment
                        m_systemCardList[m_devName] = new __accesio_Card(m_devID);
                        break;
                    }
                }
            }
            ++index;
            deviceMask >>= 1;
        }
        return devicesFound > 0;
    }

    bool initUSBDevice()
    {
        unsigned long result = AIOUSB::AIOUSB_ERROR_NOT_INIT;
        device.nameSize = MAX_NAME_SIZE;
        result = AIOUSB::QueryDeviceInfo( m_devID,
                                  &device.productID,
                                  &device.nameSize,
                                  device.name,
                                  &device.numDIOBytes,
                                  &device.numCounters
                                  );
        return result == AIOUSB::AIOUSB_SUCCESS;
    }

    int32 getDeviceNames(std::vector<std::string>& devVec, std::string& errorStr) {
        if (devVec.size() > 0) devVec.clear();
        std::map<std::string, __accesio_Card *, std::less<std::string> >::iterator iter;
        for (iter = m_systemCardList.begin(); iter != m_systemCardList.end(); iter++) devVec.push_back(iter->first);

        return 0;
    }

    int32 getDevProductType(const std::string& device, std::string& cardID, std::string& errorStr) {
        std::map<std::string, __accesio_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);

        if (m_systemCardList.end() != iter) return iter->second->getCardID(cardID, errorStr);
        return 0;
    }

    int32 resetDevice(const std::string& device, std::string& errorStr) {
        std::map<std::string, __accesio_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);

        if (m_systemCardList.end() != iter) return iter->second->resetDevice(errorStr);
        return 0;
    }

    __accesio_Card * getCard(const std::string& device, bool create = false) {
        std::map<std::string, __accesio_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);
        if (m_systemCardList.end() != iter) return iter->second;
        else if (create)
	{
	    initCard();
	    std::map<std::string, __accesio_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);
            if (m_systemCardList.end() != iter) return iter->second;    
	}
	return NULL;
    }

    unsigned long getCardCount(void) { return m_systemCardList.size();}

} g_accesioSystemCardList; // Create at runtime, delete at exit.

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool __accesio_Card::setInterrupts(unsigned char intrMask)
{
    if (m_devID < 0) return false;
    startMonitorThread();
    return true;
}

void __accesio_Card::destroyDevice(void)
{
#ifndef WINDOWS_CURI

    task2event::iterator iter;
    for (iter = m_eventTasks.begin(); iter != m_eventTasks.end(); iter++) {
        delete iter->second;
    }
    m_eventTasks.clear();
    stopMonitorThread();
    commonInit();
    AIOUSB::AIOUSB_Exit();
#endif
}

// General global functions, added to class just to keep them together, however they really are for the whole card.

int32 __accesio_TaskHandle::getDeviceNames(std::vector<std::string>& devVec, std::string& errorStr)
{
    return g_accesioSystemCardList.getDeviceNames(devVec, errorStr);
}

int32 __accesio_TaskHandle::getDevProductType(const std::string& device, std::string& prodType, std::string& errorStr)
{
    return g_accesioSystemCardList.getDevProductType(device, prodType, errorStr);
}


int32 __accesio_TaskHandle::resetDevice(const std::string& device, std::string& errorStr)
{
    return g_accesioSystemCardList.resetDevice(device, errorStr);
    /*__accesio_Card *card = g_accesioSystemCardList.getCard(device);
    if (card)
    {
	card->~__accesio_Card();
    }	
    else
        g_accesioSystemCardList.initCard();
    return 0;
    */
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


class __accesio_decodeTask {
private:
    std::vector<__accesio_Card *> m_cardList;
    std::vector<__accesio_Card *> m_onCard;
    std::vector<unsigned long> m_onPort;
    std::vector<unsigned long> m_portMask;


    bool m_validDecode;
    bool m_isInput;
    bool m_useInterrupt;
    bool m_changeDetection;
    bool m_bufReadValid; // this is important! It says whether or not the cache of read values is empty
public:
    __accesio_decodeTask() {
        m_validDecode = false;
        m_isInput = false;
        m_useInterrupt = false;
	m_changeDetection = false;
	m_bufReadValid = true;
    }

    __accesio_decodeTask(const std::string& lines, bool isInput) {
        m_validDecode = false;
        m_isInput = isInput;
        m_useInterrupt = false;
	m_changeDetection = false;
	m_bufReadValid = true;
        std::vector<std::string> l_list;

        size_t cLoc = std::string::npos, sPos = 0;

        do {
            cLoc = lines.find_first_of(",", sPos);
            if (std::string::npos == cLoc) l_list.push_back(lines.substr(sPos));
            else {
                l_list.push_back(lines.substr(sPos, (cLoc - sPos)));
                sPos = cLoc; sPos++;
            }
        } while (std::string::npos != cLoc);

        // OK, each element is per dev now.

        m_validDecode = true;
        for (unsigned int idx = 0; idx < l_list.size(); idx++) {
            if (m_validDecode) {
                std::transform(l_list[idx].begin(), l_list[idx].end(), l_list[idx].begin(), tolower);
                m_validDecode = scanEachLine(l_list[idx]);
            }
        }
    }

    int32 StartTask(bool & taskStarted) {
        if (taskStarted) {
            return 0;
        }
        bool ok = true;
        for (size_t idx = 0; (ok && (idx < m_onCard.size())); idx++) {
            ok = m_onCard[idx]->initDirection(m_onPort[idx]);
        }

        taskStarted = ok;
        return(ok ? 0 : -500);
    }


    bool validDecode(void) { return m_validDecode;}

    std::vector<__accesio_Card *>& getCardList(void) { return m_cardList;}



    int32 WriteU8(int32 numSampsPerChan, const uInt8 writeArray[]) {
        if (!m_validDecode) return -1000;
        bool ok = true;
        for (int32 idx = 0; (ok && (idx < numSampsPerChan)); idx++) {
            for (size_t outTo = 0; (ok && (outTo < m_onCard.size())); outTo++) {
#ifdef showDebugInfo
                std::cout << "    ==> Data: " << (unsigned int)(writeArray[idx] & (uInt8) (0x0FF & m_portMask[outTo]))  << ", Port: " << m_onPort[outTo] << " | ";
#endif
                ok = m_onCard[outTo]->WriteU8(m_onPort[outTo], (writeArray[idx] & (uInt8) (0x0FF & m_portMask[outTo])));
            }
        }
        return(ok ? 0 : -1000);
    }

    // Return number of samples read, else neg error.

    template <typename T>
    int32 ReadBy8(int32 numSampsPerChan, T readArray[]) {
        if (!m_validDecode) return -1000;
        bool ok = true;
        int32 idx = 0;
        size_t nAccess = sizeof(T);
        uInt8 readBack = 0;
        if (m_onCard.size() < nAccess) nAccess = m_onCard.size();
        for (idx = 0; (ok && (idx < numSampsPerChan)); idx++) {
            readArray[idx] = 0;
            for (size_t outTo = 0; (ok && (outTo < nAccess)); outTo++) {
                ok = m_onCard[outTo]->ReadU8(m_onPort[outTo], readBack,  (0x0FF & m_portMask[outTo]), m_changeDetection, m_bufReadValid);
                if (ok)
                    readArray[idx] |= (readBack << (8*outTo));
            }
        }
        return(ok ? 0 : -1000);
    }

    int32 SetMinPulseWidth(unsigned long mask, const std::string& errorStr) {
        bool ok = true;

        for (size_t outTo = 0; (ok && (outTo < m_onCard.size())); outTo++) {
            ok = m_onCard[outTo]->SetMinEdge(mask);
        }


        return(ok ? 0 : -1001);
    }

    int32 EnableEdgeFilter(const char channel[], bool enable) {
        // ignoring the channel list at the moment, just setting filters
        bool ok = true;
        for (size_t outTo = 0; (ok && (outTo < m_onCard.size())); outTo++) {
            ok = m_onCard[outTo]->EdgeFilter(m_onPort[outTo], (enable ? (0x0FF & m_portMask[outTo]) : 0));
        }
        return(ok ? 0 : -1001);
    }

    void SetChangeDetection(bool chdetect) {
	m_changeDetection = chdetect;
    }

    bool GetChangeDetection() {
	return m_changeDetection;
    }

    bool GetBufReadValid() {
	return m_bufReadValid;
    }

    virtual ~__accesio_decodeTask() {
        clearDecode();
    }

private:
    void clearDecode(void) {
        for (unsigned long idx = 0; idx < m_onCard.size(); idx++) m_onCard[idx]->releasePort(m_onPort[idx], m_portMask[idx]);
        try {
            m_onCard.clear();
        }
        catch (...) {
        } // catch clearing empty vector
        try {
            m_onPort.clear();
        }
        catch (...) {
        } // catch clearing empty vector
        try {
            m_portMask.clear();
        }
        catch (...) {
        } // catch clearing empty vector
    }

    bool scanEachLine(const std::string& line) {
        if (line.length() < 1) return false;

        std::vector<std::string> l_list;

        size_t cLoc = std::string::npos, sPos = 0;

        do {
            cLoc = line.find_first_of("/", sPos);
            if (std::string::npos == cLoc) l_list.push_back(line.substr(sPos));
            else {
                l_list.push_back(line.substr(sPos, (cLoc - sPos)));
                sPos = cLoc; sPos++;
            }
        } while (std::string::npos != cLoc);

        if (l_list.size() < 2) return false;

        if (l_list[1].compare(0, strlen("port"), "port") != 0) return false; // Not a port line, therefore not NI 6509

        unsigned long startPort = NUMBER_OF_NI_6509_PORTS + 1, endPort = NUMBER_OF_NI_6509_PORTS + 1;
        unsigned long startLine = 1, endLine = LINES_PER_PORT;

        int portScan = sscanf(l_list[1].substr(strlen("port")).c_str(), "%lu:%lu", &startPort, &endPort);

        if ((0 == portScan) || (startPort > NUMBER_OF_NI_6509_PORTS)) return false;
        if (1 == portScan) endPort = startPort;

        if (endPort < startPort) { // swap around
            unsigned long tmp = endPort;
            endPort = startPort;
            startPort = tmp;
        }

        int lineScan = 0;
        unsigned long  lineMask = 0x00;

        if (l_list.size() > 2) {
            if (l_list[2].compare(0, strlen("line"), "line") != 0) return false; // Not a port line, therefore not NI 6509
            lineScan = sscanf(l_list[2].substr(strlen("line")).c_str(), "%lu:%lu", &startLine, &endLine);
            if ((0 == lineScan) || (startLine > LINES_PER_PORT)) return false;
        }

        if (0 == lineScan) lineMask = 0x0FF;
        else if (1 == lineScan) lineMask = (0x01 << startLine);
        else {
            if (endLine < startLine) { // swap around
                unsigned long tmp = endLine;
                endLine = startLine;
                startLine = tmp;
            }
            for (unsigned long idx = startLine; idx <= endLine; idx++) lineMask |= (0x01 << idx);
        }


        __accesio_Card *lCard = g_accesioSystemCardList.getCard(l_list[0], true);

        if (NULL == lCard) return false;

        // Only allowing single card for the moment, deal with later if needed.
        m_cardList.push_back(lCard);
        bool ok = true;

        for (unsigned long idx = startPort; idx <= endPort; idx++) {
            if (ok) ok = lCard->accessPort(idx, lineMask, m_isInput);
            if (ok) {
                m_onCard.push_back(lCard);
                m_onPort.push_back(idx);
                m_portMask.push_back(lineMask);
            }
        }

        return ok;
    }
};


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

__accesio_TaskHandle::~__accesio_TaskHandle()
{
    if (NULL != m_decode) {
        delete m_decode; m_decode = NULL;
    }
}

// Per task class functions.

int32 __accesio_TaskHandle::CreateDIChan(const char lines[], const char nameToAssignToLines[], int32 lineGrouping, std::string& errorStr)
{
    if (NULL != m_decode) {
        delete m_decode;
        m_decode = NULL;
    }

    m_decode = new __accesio_decodeTask(lines, true);
    if (NULL == m_decode) {
        errorStr = "Memory: Unable to create DI Channel";
        return -10;
    }

    if (!m_decode->validDecode()) {
        delete m_decode;
        m_decode = NULL;
        errorStr = "Invalid line list: Unable to create DI Channel";
        return -20;
    }

    return 0;
}

int32 __accesio_TaskHandle::CreateDOChan(const char lines[], const char nameToAssignToLines[], int32 lineGrouping, std::string& errorStr)
{ 
    if (NULL != m_decode) {
        delete m_decode;
        m_decode = NULL;
    }

    m_decode = new __accesio_decodeTask(lines, false);
    if (NULL == m_decode) {
        errorStr = "Memory: Unable to create DO Channel";
        return -10;
    }

    if (!m_decode->validDecode()) {
        delete m_decode;
        m_decode = NULL;
        errorStr = "Invalid line list: Unable to create DO Channel";
        return -20;
    }

    return 0;
}

int32 __accesio_TaskHandle::StartTask(std::string& errorStr) {
    int32 ret = 0;
    if (NULL != m_decode) {
        ret = m_decode->StartTask(m_taskStarted);
    }
    else {
        ret = -500;
        errorStr = "Invalid Task";
    }

    return ret;
}

int32 __accesio_TaskHandle::StopTask(std::string& errorStr) {
    m_taskStarted = false; // Simple for now, may add later.
    return 0;
}

int32 __accesio_TaskHandle::WriteDigitalU8(int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt8 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr) { 
    int ret = 0;
    if (autoStart) ret = StartTask(errorStr);
    if (0 != ret) return ret;
#ifdef showDebugInfo
//    static int cnt = 0;
//    std::cout.width(8);
//    std::cout << cnt << ": ";
//    cnt++;
    std::cout << " " << m_taskName << ", WriteDigitalU8: 0x";
    std::cout.width(2);
    std::cout.fill('0');
    std::cout << std::hex << (unsigned long) writeArray[0] << std::dec;
#endif

#ifndef WINDOWS_CURI
    // U8 Data can only write one byte max, so just use [0] entries in the card/port matix.

    if (NULL != m_decode) {
        ret = m_decode->WriteU8(numSampsPerChan, writeArray);
    }
    else {
        ret = -100;
        errorStr = "No Card found for write";
    }

#ifdef showDebugInfo
    std::cout << ", " << ret << ", " << errorStr;
#endif

#endif

#ifdef showDebugInfo
    std::cout << std::endl;
#endif

    if (0 == ret) *sampsPerChanWritten = numSampsPerChan;
    return ret;
}

int32 __accesio_TaskHandle::WriteDigitalU16(int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt16 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr) { 
    int ret = 0;
    if (autoStart) ret = StartTask(errorStr);
    if (0 != ret) return ret;
#ifdef showDebugInfo
    std::cout << m_taskName << ", WriteDigitalU16: 0x";
    std::cout.width(4);
    std::cout.fill('0');
    std::cout << std::hex << (unsigned long) writeArray[0] << std::dec << std::endl;
#endif
    return 0;
}

int32 __accesio_TaskHandle::WriteDigitalU32(int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt32 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr) { 
    int ret = 0;
    if (autoStart) ret = StartTask(errorStr);
    if (0 != ret) return ret;
#ifdef showDebugInfo
    std::cout << m_taskName << ", WriteDigitalU32: 0x";
    std::cout.width(8);
    std::cout.fill('0');
    std::cout << std::hex << (unsigned long) writeArray[0] << std::dec << std::endl;
#endif
    return 0;
}

int32 __accesio_TaskHandle::ReadDigitalU8(int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt8 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr) { 
    int32 ret = StartTask(errorStr);
    if (ret != 0) return ret;

#ifndef WINDOWS_CURI
    // U8 Data can only write one byte max, so just use [0] entries in the card/port matix.

    if (NULL != m_decode) {
        ret = m_decode->ReadBy8(numSampsPerChan, readArray);
    }
    else {
        ret = -100;
        errorStr = "No Card found for read";
    }
#else
    readArray[0] =0xFF;
    static bool trigSot = false;
    if (m_taskName.compare("SYNC SOT") == 0) {
        if (trigSot) readArray[0] = 0x0FF;
        else readArray[0] = 0x0FE;
        trigSot = !trigSot;
    }
    ret = 1;
#endif

    if (ret > -1) *sampsPerChanRead = ret;
    else return ret;

    return 0;
}

int32 __accesio_TaskHandle::ReadDigitalU16(int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt16 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr) { 
    int32 ret = StartTask(errorStr);
    if (ret != 0) return ret;

#ifndef WINDOWS_CURI
    // U8 Data can only write one byte max, so just use [0] entries in the card/port matix.

    if (NULL != m_decode) {
        ret = m_decode->ReadBy8(numSampsPerChan, readArray);
    }
    else {
        ret = -100;
        errorStr = "No Card found for read";
    }

#endif

    if (ret > -1) *sampsPerChanRead = ret;
    else return ret;

    return 0;
}

int32 __accesio_TaskHandle::ReadDigitalU32(int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt32 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr) { 
    int32 ret = StartTask(errorStr);
    if (ret != 0) return ret;

#ifndef WINDOWS_CURI
    // U8 Data can only write one byte max, so just use [0] entries in the card/port matix.

    if (NULL != m_decode) {
        ret = m_decode->ReadBy8(numSampsPerChan, readArray);
    }
    else {
        ret = -100;
        errorStr = "No Card found for read";
    }

#endif

    if (ret > -1) *sampsPerChanRead = ret;
    else return ret;

    return 0;
}


int32 __accesio_TaskHandle::RegisterEveryNSamplesEvent (__TaskHandle* funcTask, int32 everyNsamplesEventType, uInt32 nSamples, uInt32 options, DAQmxEveryNSamplesEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
{
    return 0;
}

int32 __accesio_TaskHandle::RegisterDoneEvent          (__TaskHandle* funcTask, uInt32 options, DAQmxDoneEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
{
    return 0;
}

int32 __accesio_TaskHandle::RegisterSignalEvent        (__TaskHandle* funcTask, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
{

    if (NULL == m_decode) return 0;

    std::vector<__accesio_Card *>& l_cardList = m_decode->getCardList();
    for (size_t idx = 0; idx < l_cardList.size(); idx++) {
        if (NULL != l_cardList[idx]) {
            __accesio_Card::task2event& cardEvents = l_cardList[idx]->getTaskEvents();
            if (l_cardList[idx]->getTaskEventLock().access(100)) {
                __accesio_Card::task2event::iterator tIter = cardEvents.find(this);
                if (cardEvents.end() == tIter) {
                    cardEvents[this] = new __accesio_Card::onEventCallback(funcTask);
                    tIter = cardEvents.find(this);
                }
                if (cardEvents.end() != tIter) {
                    tIter->second->RegisterSignalEvent(m_decode->getCardList(), signalID, options, callbackFunction, callbackData, errorStr);
                }
                l_cardList[idx]->getTaskEventLock().release();
            }
        }

    }
    return 0;
}

int32 __accesio_TaskHandle::CfgChangeDetectionTiming   (__TaskHandle* funcTask, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan, std::string& errorStr)
{
    std::vector<__accesio_Card *>& l_cardList = m_decode->getCardList();
    for (size_t idx = 0; idx < l_cardList.size(); idx++) {
        if (NULL != l_cardList[idx]) {
            __accesio_Card::task2event& cardEvents = l_cardList[idx]->getTaskEvents();
            if (l_cardList[idx]->getTaskEventLock().access(100)) {
                __accesio_Card::task2event::iterator tIter = cardEvents.find(this);
                if (cardEvents.end() == tIter) {
                    cardEvents[this] = new __accesio_Card::onEventCallback(funcTask);
                    tIter = cardEvents.find(this);
                }
                if (cardEvents.end() != tIter) {
                    tIter->second->CfgChangeDetectionTiming(m_decode->getCardList(), risingEdgeChan, fallingEdgeChan, sampleMode, sampsPerChan, errorStr);
                }
                l_cardList[idx]->getTaskEventLock().release();
            }
        }

    }
    return 0;
}


int32 __accesio_TaskHandle::SetDIDigFltrMinPulseWidth(const char channel[], float64 data, std::string& errorStr)
{
    // The filter register is 20 bits of 200ns resolution.
    unsigned int fltCnt = 2;
    if (data > 0.0) {
        fltCnt = (unsigned int) (data/200.0e-9);
        fltCnt &= 0x000FFFFF;
        if (!fltCnt) fltCnt = 2; /* Something at least */
    }

    m_decode->SetMinPulseWidth(fltCnt, errorStr);


    return 0;
}

int32 __accesio_TaskHandle::SetDIDigFltrEnable(const char channel[], bool32 data, std::string& errorStr)
{
    m_decode->EnableEdgeFilter(channel, (data ? true : false));
    return 0;
}

int32 __accesio_TaskHandle::SetChangeDetection(bool changeDetect)
{
    if (NULL != m_decode) {
        m_decode->SetChangeDetection(changeDetect);
    }
    return 0;
}

bool __accesio_TaskHandle::GetChangeDetection()
{
    bool ret = false;
    if (NULL != m_decode) {
        ret = m_decode->GetChangeDetection();
    }
    return ret;
}

bool __accesio_TaskHandle::GetBufReadValid()
{
    bool ret = false;
    if (NULL != m_decode) {
        ret = m_decode->GetBufReadValid();
    }
    return ret;
}
