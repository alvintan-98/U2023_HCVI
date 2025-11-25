#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <sys/select.h>
#include <signal.h>
#include <sys/wait.h>

#include "ddk6509_handle.h"
#ifndef WINDOWS_CURI
    #include <errno.h>
    #include <osiBus.h>
    #include <ChipObjects/tstaticDIO.h>
    #include <sys/ioctl.h>
    #include "/vobs/lc-comp/csg_build/3rd_party/national_instruments/ddk/nirlpk/nimhddk_linux26/Linux26/nirlpk/ioctl.h"
#endif
#include <algorithm>

#define NUMBER_OF_NI_6509_PORTS	12
#define LINES_PER_PORT			8

// #include <iostream>
#include <fstream>
#include <sstream>
/*
        if (m_useInterrupt) {
            for (size_t idx = 0; idx < m_cardList.size(); idx++) {
                m_cardList[idx]->enableMasterInterrupt();
            }
        }
*/

class portScanData {
public:
    union u_portData {
        uInt8         ui8  [NUMBER_OF_NI_6509_PORTS];
        uInt16        ui16 [(NUMBER_OF_NI_6509_PORTS/2)];
        uint32_t    ul   [(NUMBER_OF_NI_6509_PORTS/4)];;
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

        uint32_t devNum = 0;

        if (1 != sscanf(l_list[0].substr(strlen("dev")).c_str(), "%u", &devNum)) return false;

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

        uint32_t startPort = NUMBER_OF_NI_6509_PORTS + 1, endPort = NUMBER_OF_NI_6509_PORTS + 1;
        uint32_t startLine = 1, endLine = LINES_PER_PORT;

        int portScan = sscanf(l_list[1].substr(strlen("port")).c_str(), "%u:%u", &startPort, &endPort);

        if ((0 == portScan) || (startPort > NUMBER_OF_NI_6509_PORTS)) return false;
        if (1 == portScan) endPort = startPort;

        int lineScan = 0;
        uint32_t  lineMask = 0x00;

        if (l_list.size() > 2) {
            if (l_list[2].compare(0, strlen("line"), "line") != 0) return false; // Not a port line, therefore not NI 6509
            lineScan = sscanf(l_list[2].substr(strlen("line")).c_str(), "%u:%u", &startLine, &endLine);
            if ((0 == lineScan) || (startLine > LINES_PER_PORT)) return false;
        }

        if (0 == lineScan) lineMask = 0x0FF;
        else if (1 == lineScan) lineMask = (0x01 << startLine);
        else { // range of lines
            if (endLine > LINES_PER_PORT) return false; // already checked start line above.
            if (endLine < startLine) { // swap
                uint32_t tmp = endLine;
                endLine = startLine;
                startLine = tmp;
            }
            for (uint32_t idx = startLine; idx <= endLine; idx++) lineMask |= (0x01 << idx);
        }



        if (endPort < startPort) { // swap
            uint32_t tmp = endPort;
            endPort = startPort;
            startPort = tmp;
        }
        for (uint32_t idx = startPort; idx <= endPort; idx++) {
            m_activePins[(devNum-1)]->ui8[idx] |= lineMask;
        }

        return true;
    }
};


class __ddk6509_Card : public curi::utilities::CThreadCallback {
public:
#ifndef WINDOWS_CURI
    class tstaticDIO_array : public tstaticDIO {
    public:

        typedef enum {
            kDirectionOutput            = 0,
            kDirectionInput             = 1,
        } tDirection;

    private:
        tstaticDIO_array();
    public:
        tstaticDIO_array(tBusSpaceReference bar, nMDBG::tStatus2* statusChain = NULL) : tstaticDIO(bar, statusChain) {}
        virtual ~tstaticDIO_array() {}

        inline void IOSelectWriteDirection(uint32_t port, tDirection fieldValue, nMDBG::tStatus2* statusChain = NULL) {
	    // fprintf(stderr, "IOWriteDirection port:%d value:0x%x\n", port, fieldValue);
            switch (port) {
            case 0: IOSelect0.writeDirection((tIOSelect0::tDirection) fieldValue, statusChain); break;
            case 1: IOSelect1.writeDirection((tIOSelect1::tDirection) fieldValue, statusChain); break;
            case 2: IOSelect2.writeDirection((tIOSelect2::tDirection) fieldValue, statusChain); break;
            case 3: IOSelect3.writeDirection((tIOSelect3::tDirection) fieldValue, statusChain); break;
            case 4: IOSelect4.writeDirection((tIOSelect4::tDirection) fieldValue, statusChain); break;
            case 5: IOSelect5.writeDirection((tIOSelect5::tDirection) fieldValue, statusChain); break;
            case 6: IOSelect6.writeDirection((tIOSelect6::tDirection) fieldValue, statusChain); break;
            case 7: IOSelect7.writeDirection((tIOSelect7::tDirection) fieldValue, statusChain); break;
            case 8: IOSelect8.writeDirection((tIOSelect8::tDirection) fieldValue, statusChain); break;
            case 9: IOSelect9.writeDirection((tIOSelect9::tDirection) fieldValue, statusChain); break;
            case 10: IOSelect10.writeDirection((tIOSelect10::tDirection) fieldValue, statusChain); break;
            case 11: IOSelect11.writeDirection((tIOSelect11::tDirection) fieldValue, statusChain); break;
            }
        }

        inline void IOPortDataWriteRegister(uint32_t port, u8 value, nMDBG::tStatus2* statusChain = NULL) {
#ifdef showDebugInfo
            std::cout << " (* p:" << port << ", " << (uint32_t) value << " *)"; 
#endif
	    // fprintf(stderr, "Write: port:%d 0x%x\n", port, value);
	    switch (port) {
            case 0: IOPort0Data.writeRegister(value, statusChain); break;
            case 1: IOPort1Data.writeRegister(value, statusChain); break;
            case 2: IOPort2Data.writeRegister(value, statusChain); break;
            case 3: IOPort3Data.writeRegister(value, statusChain); break;
            case 4: IOPort4Data.writeRegister(value, statusChain); break;
            case 5: IOPort5Data.writeRegister(value, statusChain); break;
            case 6: IOPort6Data.writeRegister(value, statusChain); break;
            case 7: IOPort7Data.writeRegister(value, statusChain); break;
            case 8: IOPort8Data.writeRegister(value, statusChain); break;
            case 9: IOPort9Data.writeRegister(value, statusChain); break;
            case 10: IOPort10Data.writeRegister(value, statusChain); break;
            case 11: IOPort11Data.writeRegister(value, statusChain); break;
            }
        }

        inline uInt8 IOPortDataReadRegister(uint32_t port, nMDBG::tStatus2* statusChain = NULL) {
            u8 readVal = 0;
            switch (port) {
            case 0: readVal = IOPort0Data.readRegister(statusChain); break;
            case 1: readVal = IOPort1Data.readRegister(statusChain); break;
            case 2: readVal = IOPort2Data.readRegister(statusChain); break;
            case 3: readVal = IOPort3Data.readRegister(statusChain); break;
            case 4: readVal = IOPort4Data.readRegister(statusChain); break;
            case 5: readVal = IOPort5Data.readRegister(statusChain); break;
            case 6: readVal = IOPort6Data.readRegister(statusChain); break;
            case 7: readVal = IOPort7Data.readRegister(statusChain); break;
            case 8: readVal = IOPort8Data.readRegister(statusChain); break;
            case 9: readVal = IOPort9Data.readRegister(statusChain); break;
            case 10: readVal = IOPort10Data.readRegister(statusChain); break;
            case 11: readVal = IOPort11Data.readRegister(statusChain); break;
            }
            return(uInt8) readVal;
        }

        inline uInt8 RisingEdgeEnable(uint32_t port, u8 value, nMDBG::tStatus2* statusChain = NULL) {
            u8 readVal = 0;
	    // fprintf(stderr, "RisingEdgeEnable port:%d value:0x%x\n", port, value);
            switch (port) {
            case 0: RisingEdgeEnable0.writeRegister(value, statusChain); break;
            case 1: RisingEdgeEnable1.writeRegister(value, statusChain); break;
            case 2: RisingEdgeEnable2.writeRegister(value, statusChain); break;
            case 3: RisingEdgeEnable3.writeRegister(value, statusChain); break;
            case 4: RisingEdgeEnable4.writeRegister(value, statusChain); break;
            case 5: RisingEdgeEnable5.writeRegister(value, statusChain); break;
            case 6: RisingEdgeEnable6.writeRegister(value, statusChain); break;
            case 7: RisingEdgeEnable7.writeRegister(value, statusChain); break;
            case 8: RisingEdgeEnable8.writeRegister(value, statusChain); break;
            case 9: RisingEdgeEnable9.writeRegister(value, statusChain); break;
            case 10: RisingEdgeEnable10.writeRegister(value, statusChain); break;
            case 11: RisingEdgeEnable11.writeRegister(value, statusChain); break;
            }
            return(uInt8) readVal;
        }
        inline uInt8 FallingEdgeEnable(uint32_t port, u8 value, nMDBG::tStatus2* statusChain = NULL) {
            u8 readVal = 0;
 	    // fprintf(stderr, "FallingEdgeEnable port:%d value:0x%x\n", port, value);
            switch (port) {
            case 0: FallingEdgeEnable0.writeRegister(value, statusChain); break;
            case 1: FallingEdgeEnable1.writeRegister(value, statusChain); break;
            case 2: FallingEdgeEnable2.writeRegister(value, statusChain); break;
            case 3: FallingEdgeEnable3.writeRegister(value, statusChain); break;
            case 4: FallingEdgeEnable4.writeRegister(value, statusChain); break;
            case 5: FallingEdgeEnable5.writeRegister(value, statusChain); break;
            case 6: FallingEdgeEnable6.writeRegister(value, statusChain); break;
            case 7: FallingEdgeEnable7.writeRegister(value, statusChain); break;
            case 8: FallingEdgeEnable8.writeRegister(value, statusChain); break;
            case 9: FallingEdgeEnable9.writeRegister(value, statusChain); break;
            case 10: FallingEdgeEnable10.writeRegister(value, statusChain); break;
            case 11: FallingEdgeEnable11.writeRegister(value, statusChain); break;
            }
            return(uInt8) readVal;
        }

        inline uInt8 FilterEnable(uint32_t port, u8 value, nMDBG::tStatus2* statusChain = NULL) {
            switch (port) {
            case 0: FilterEnable0.writeRegister(value, statusChain); break;
            case 1: FilterEnable1.writeRegister(value, statusChain); break;
            case 2: FilterEnable2.writeRegister(value, statusChain); break;
            case 3: FilterEnable3.writeRegister(value, statusChain); break;
            case 4: FilterEnable4.writeRegister(value, statusChain); break;
            case 5: FilterEnable5.writeRegister(value, statusChain); break;
            case 6: FilterEnable6.writeRegister(value, statusChain); break;
            case 7: FilterEnable7.writeRegister(value, statusChain); break;
            case 8: FilterEnable8.writeRegister(value, statusChain); break;
            case 9: FilterEnable9.writeRegister(value, statusChain); break;
            case 10: FilterEnable10.writeRegister(value, statusChain); break;
            case 11: FilterEnable11.writeRegister(value, statusChain); break;
            }
            return 0;
        }
    };


#endif

    class onEventCallback {
    private:
        DAQmxEveryNSamplesEventCallbackPtr  m_everyNEventCallback;
        DAQmxDoneEventCallbackPtr           m_doneEventCallback;
        DAQmxSignalEventCallbackPtr         m_sigEventCallback;
        void *m_everyNEventCallbackData;
        void *m_doneEventCallbackData;
        void *m_sigEventCallbackData;

        uInt32 m_everyNEventOptions;
        uInt32 m_doneEventOptions;
        uInt32 m_sigEventOptions;

        int32 m_everyNeventType;
        int32 m_sigID;
        __TaskHandle* m_funcTask;

        portScanData m_riseEdgeDetect;
        portScanData m_fallEdgeDetect;

        bool m_haveRiseEdgeDetect;
        bool m_haveFallEdgeDetect;

        void commonInit(void) {
            m_everyNEventCallback = NULL;
            m_doneEventCallback = NULL;
            m_sigEventCallback = NULL;

            m_everyNEventCallbackData = NULL;
            m_doneEventCallbackData = NULL;
            m_sigEventCallbackData = NULL;

            m_everyNEventOptions = 0;
            m_doneEventOptions = 0;
            m_sigEventOptions = 0;

            m_everyNeventType = 0;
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

        int32 RegisterSignalEvent        (std::vector<__ddk6509_Card*>& cards, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
        {
            if (NULL != m_funcTask) {
                if (NULL == callbackFunction) {
                    m_sigEventCallback = NULL;
                    m_sigEventCallbackData = NULL;
                    m_sigID = 0;
                    m_sigEventOptions = 0;
                }
                else {
                    m_sigEventCallback = callbackFunction;
                    m_sigEventCallbackData = callbackData;
                    m_sigID = signalID;
                    m_sigEventOptions = options;

                    u8 intrMask = 0;
		    if (m_haveRiseEdgeDetect) intrMask |= 0x0B; // rise edge enable, ovrflow enable, edge int enable
		    if (m_haveFallEdgeDetect) intrMask |= 0x13; // fall edge enable, ovrflow enable, edge int enable
                    if (intrMask) intrMask |= 0x04; // master int enable

                    for (size_t idx = 0; idx < cards.size(); idx++) {
                        cards[idx]->setInterrupts(intrMask);
                    }

                }
            }
            return 0;
        }


        bool CfgChangeDetectionTiming   (std::vector<__ddk6509_Card*>& cards, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan, std::string& errorStr)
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

    typedef std::map<__ddk6509_TaskHandle *, onEventCallback * > task2event;

private:
    std::string m_device;
    std::string m_pciSlot;
    std::string m_cardID;
    uint32_t m_interupt;
    uint32_t m_portInUse[NUMBER_OF_NI_6509_PORTS];
    bool m_isInput[NUMBER_OF_NI_6509_PORTS];
    int m_fd;
    task2event m_eventTasks; // Fill this in next.
    u8 m_intrMask;

#ifndef WINDOWS_CURI
    iBus *m_bus;
    tstaticDIO_array *m_board;
    tAddressSpace m_bar0;
    tAddressSpace m_bar1;
#else
    unsigned int *m_bus;
    unsigned int *m_bar1;
#endif

    curi::utilities::CThread m_monitorThread;
    curi::utilities::CsemaphoreCtrl m_eventLock;
    bool m_gotHup;

    void commonInit(void) {
        for (size_t idx = 0; idx < NUMBER_OF_NI_6509_PORTS; idx++) {
            m_portInUse[idx] = 0x0;
            m_isInput[idx] = true;
        }
        m_bus = NULL;
        m_bar0 = NULL;
        m_bar1 = NULL;
        m_board = NULL;
        m_fd = 0;

        m_interupt = 0;
        m_intrMask = 0;
        m_gotHup = false;
    }
public:
    __ddk6509_Card() : m_device(""), m_pciSlot(""), m_cardID(""), m_bus(NULL), m_bar1(NULL), m_eventLock(false) { commonInit();}
    __ddk6509_Card(const std::string& dev, const std::string& pci, const std::string& cid, uint32_t interupt) : m_device(dev), m_pciSlot(pci), m_cardID(cid), m_bus(NULL), m_bar1(NULL), m_eventLock(false) { commonInit(); m_interupt = interupt;}

    virtual ~__ddk6509_Card() {
        destroyDevice();
    }

    int32 resetDevice(std::string& errorStr) {
        createDevice();
        return 0;
    }

    int32 getCardID(std::string& cardID, std::string& errorStr) { cardID = m_cardID; return 0;}

    bool accessPort(uint32_t port, uint32_t lines = ((uint32_t) -1), bool isInput = true) {
        if (m_portInUse[port] & lines) return false;
        if (m_portInUse[port] && (isInput != m_isInput[port])) return false; // port was already created with a different direction.
        m_portInUse[port] |= lines;
        m_isInput[port] = isInput;
        return true;
    }

    task2event& getTaskEvents(void) { return m_eventTasks;}

    void releasePort(uint32_t port, uint32_t lines = ((uint32_t) -1)) {
        m_portInUse[port] &= ~lines;
#ifndef WINDOWS_CURI
        if (NULL != m_board) m_board->IOSelectWriteDirection(port, tstaticDIO_array::kDirectionInput);
#endif
        m_isInput[port] = true;
    }

    bool initDirection(uint32_t port) {
#ifndef WINDOWS_CURI
        if (NULL == m_board) return false;
        m_board->IOSelectWriteDirection(port, (m_isInput[port] ? tstaticDIO_array::kDirectionInput : tstaticDIO_array::kDirectionOutput));
#endif
        return true;
    }

    bool enableMasterInterrupt(bool enable = true) {
        if (NULL == m_board) return false;

        u8 curVal = m_board->MasterIntCtrl.readRegister();
        if (enable) curVal |= 0x04;
        else curVal &= 0x3F;
        m_board->MasterIntCtrl.writeRegister(curVal);

        return true;
    }

    bool setInterrupts(u8 intrMask);
    u8 ReadEdgeDetectionRegister(u8 port, bool& bufReadValid);

    bool testOnEvent(void) {
        if ((NULL == m_board) || (m_eventTasks.size() < 1)) return false;
        task2event::iterator iter;
#if 1
        for (iter=m_eventTasks.begin(); iter != m_eventTasks.end(); iter++) iter->second->testForCallback(true, true, true, false);
#else
        u8 curVal = 0;

        do {
            curVal = m_board->ChangeStatus.readRegister();
            if (curVal) {
                m_board->ClrRegister.writeRegister(0x7C); // clear for next round
                for (iter=m_eventTasks.begin(); iter != m_eventTasks.end(); iter++) iter->second->testForCallback(curVal & 0x08, curVal & 0x10, curVal & 0x01, curVal &0x2);
            }
        } while (curVal);
#endif
        return true;

    }


    bool WriteU8(uint32_t port, const uInt8 data) {
        bool ok = true;
        if (!m_portInUse[port] || m_isInput[port]) return false;

#ifndef WINDOWS_CURI
        if (NULL == m_board) return false;
        m_board->IOPortDataWriteRegister(port, data & m_portInUse[port]);
#endif
        return ok;
    }

    bool edgeRise(uint32_t port, const uInt8 data) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

#ifndef WINDOWS_CURI
        if (NULL == m_board) return false;
        m_board->RisingEdgeEnable(port, data & m_portInUse[port]);
#endif
        return ok;
    }

    bool edgeFall(uint32_t port, const uInt8 data) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

#ifndef WINDOWS_CURI
        if (NULL == m_board) return false;
        m_board->FallingEdgeEnable(port, data & m_portInUse[port]);
#endif
        return ok;
    }

    bool ReadU8(uint32_t port, uInt8& readBack, uInt8 readMask, bool changeDetection, bool& bufReadValid) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

#ifndef WINDOWS_CURI
	if (changeDetection == false) 
	{
	    if (NULL == m_board) return false;
	    readBack = m_board->IOPortDataReadRegister(port) & readMask;
	}
	else {
	    // fprintf(stderr, "Read8 before port %d\n", port);
	    readBack =  ReadEdgeDetectionRegister(port, bufReadValid) & readMask ;
	    // fprintf(stderr, "ReadU8: port:%d 0x%x\n", port, readBack);
	}
#endif
        return ok;
    }

    bool SetMinEdge(uint32_t mask) {
        if (NULL == m_board) return false;
        bool ok = true;
        m_board->FilterInterval.writeRegister(mask);
        return ok;
    }

    bool EdgeFilter(uint32_t port, const uInt8 data) {
        bool ok = true;
        if (!m_portInUse[port] || !m_isInput[port]) return false;

#ifndef WINDOWS_CURI
        if (NULL == m_board) return false;
        m_board->FilterEnable(port, data);
#endif
        return ok;
    }



    curi::utilities::CsemaphoreCtrl& getTaskEventLock(void) { return m_eventLock;}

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

    bool run(void) {
        while (!stopRequested() && (NULL != m_board) && !m_gotHup) {
            struct timespec tv;
            tv.tv_sec = 0;
	    tv.tv_nsec = 400000; // 40ms


            int l_fd = m_fd; // 0; // testing what is causing the blocks.

            fd_set l_watchFd;
            FD_ZERO(&l_watchFd);
            FD_SET( l_fd, &l_watchFd);
           if (1 == pselect((1+l_fd), &l_watchFd, NULL, NULL, &tv, NULL)) {
                if (!m_gotHup && FD_ISSET(l_fd, &l_watchFd)) {
                    if ((m_eventLock.access(100))) {
                        testOnEvent();
                        m_eventLock.release();
                    }
                }
            }
        }
        return true;
    }


    void createDevice(void) {
        if (NULL != m_bus) destroyDevice();

#ifndef WINDOWS_CURI
        m_bus = acquireBoard((tChar *)m_pciSlot.c_str());
        if (NULL != m_bus) {
            // initMite(m_bus);
            tAddressSpace Bar0;
            u32 physicalBar1;

            if (!m_bus->get(kIsPciPxiBus,0)) {
                destroyDevice();
                return;
            }

            Bar0 = m_bus->createAddressSpace(kPCI_BAR0);
            //Get the physical address of the DAQ board
            physicalBar1 = m_bus->get(kBusAddressPhysical,kPCI_BAR1);
            //Tell the MITE to enable BAR1, where the rest of the board's registers are
            Bar0.write32(0xC0, (physicalBar1 & 0xffffff00L) | 0x80);

            m_bus->destroyAddressSpace(Bar0);

            m_bar1 = m_bus->createAddressSpace(kPCI_BAR1);
            m_board = new tstaticDIO_array(m_bar1);

            m_board->MasterIntCtrl.writeRegister(0x00);
            m_board->ClrRegister.writeRegister(0x7C);

	    // Set all IO to output so default is no lines can generate an interrupt
            for (int idx = 0; idx < NUMBER_OF_NI_6509_PORTS; idx++) {
                m_board->IOSelectWriteDirection(idx, tstaticDIO_array::kDirectionOutput);
            }
	    // Disable all rising edges from generating interrupts
            for (int idx = 0; idx < NUMBER_OF_NI_6509_PORTS; idx++) {
                m_board->RisingEdgeEnable(idx, 0); 
            }
	    // Disable all falling edges from generating interrupts
            for (int idx = 0; idx < NUMBER_OF_NI_6509_PORTS; idx++) {
                m_board->FallingEdgeEnable(idx, 0); 
            }


            m_fd = getFileDescriptor(m_bus);
        }
#endif
    }

    void destroyDevice(void);
};

class __manageCardList {
private:
    std::map<std::string, __ddk6509_Card *, std::less<std::string> > m_systemCardList;

public:
    __manageCardList() {
#ifdef WINDOWS_CURI
        m_systemCardList["dev1"] = new __ddk6509_Card("dev1", "PXI5::4::INSTR", "PCI-6509", 0);
#else
        std::fstream l_devices("/proc/bus/pci/devices", std::ifstream::in);
        std::vector<std::string> l_eachDev;

        if (l_devices.good()) {
            do {
                std::string readDev;
                std::getline(l_devices, readDev);
                l_eachDev.push_back(readDev); // buffer so we dont stay in proc file system long.
            } while (l_devices.good());
        }
        if (l_devices.is_open()) l_devices.close();

        for (size_t idx = 0; idx < l_eachDev.size(); idx++) {
            std::istringstream l_is(l_eachDev[idx]);
            uint32_t l_pci = 0, l_slot = 0, l_venID = 0, l_devID = 0, l_interupt = 0;
            #ifdef showDebugInfo
                uint32_t l_sub = 0;
            #endif
            uint32_t l_rdVal;
            std::string l_read(""), l_driver("");
            l_is >> l_read;
            int rdIdx = 0;
            while (l_is.good()) {
                if (0 == rdIdx) {
                    sscanf(l_read.c_str(), "%x", &l_rdVal);
                    l_pci = (l_rdVal >> 8) & 0x0FF;
                    l_slot = (l_rdVal >> 3) & 0x01F;
                    #ifdef showDebugInfo
                        l_sub = l_rdVal & 0x007;
                    #endif
                }
                else if (1 == rdIdx) {
                    sscanf(l_read.c_str(), "%x", &l_rdVal);
                    l_venID = (l_rdVal >> 16) & 0x0FFFF;
                    l_devID = l_rdVal & 0x0FFFF;
                }
                else if (2 == rdIdx) sscanf(l_read.c_str(), "%x", &l_interupt);
                rdIdx++;
                l_is >> l_read;
            }

            if (idx > 2) l_driver = l_read; // take the last elem

            if (0x1093 == l_venID) { // NI
                if (l_driver.compare("nirlpk") == 0) {
                    char devBuffer[256];
                    char pxiBuffer[256];
                    sprintf(devBuffer, "dev%zd", m_systemCardList.size()+1);
                    sprintf(pxiBuffer, "PXI%d::%d::INSTR", l_pci, l_slot);

                    if (0x7085 == l_devID) {
                        m_systemCardList[devBuffer] = new __ddk6509_Card(devBuffer, pxiBuffer, "PCI-6509", l_interupt);
                    }
                }
            }
#ifdef showDebugInfo
            std::cout.width(4);
            std::cout << idx << " ";
            std::cout.width(2); std::cout.fill('0'); std::cout << l_pci << ":";
            std::cout.width(2); std::cout.fill('0'); std::cout << l_slot << ".";
            std::cout.fill(' '); std::cout << l_sub << " ";
            std::cout << ": 0x" << l_venID << ", 0x" << std::hex << l_devID << ", 0x" << std::hex << l_interupt << ", " << l_driver << std::endl;
#endif
        }


#endif
    }
    virtual ~__manageCardList() {
        std::map<std::string, __ddk6509_Card *, std::less<std::string> >::iterator iter;
        for (iter = m_systemCardList.begin(); iter != m_systemCardList.end(); iter++) {
            delete iter->second;
        }
        m_systemCardList.clear();
    }



    int32 getDeviceNames(std::vector<std::string>& devVec, std::string& errorStr) {
        if (devVec.size() > 0) devVec.clear();
        std::map<std::string, __ddk6509_Card *, std::less<std::string> >::iterator iter;
        for (iter = m_systemCardList.begin(); iter != m_systemCardList.end(); iter++) devVec.push_back(iter->first);

        return 0;
    }

    int32 getDevProductType(const std::string& device, std::string& cardID, std::string& errorStr) {
        std::map<std::string, __ddk6509_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);

        if (m_systemCardList.end() != iter) return iter->second->getCardID(cardID, errorStr);
        return 0;
    }

    int32 resetDevice(const std::string& device, std::string& errorStr) {
        std::map<std::string, __ddk6509_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);

        if (m_systemCardList.end() != iter) return iter->second->resetDevice(errorStr);
        return 0;
    }

    __ddk6509_Card * getCard(const std::string& device) {
        std::map<std::string, __ddk6509_Card *, std::less<std::string> >::iterator iter = m_systemCardList.find(device);
        if (m_systemCardList.end() != iter) return iter->second;
        return NULL;

    }

    uint32_t getCardCount(void) { return m_systemCardList.size();}


} g_systemCardList; // Create at runtime, delete at exit.

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

bool __ddk6509_Card::setInterrupts(u8 intrMask)
{
    if (NULL == m_board) return false;
    if (m_intrMask != intrMask) {
        stopMonitorThread();

        intrMask |= m_board->MasterIntCtrl.readRegister();
        m_board->ClrRegister.writeRegister(0x7C);
        m_board->MasterIntCtrl.writeRegister(intrMask);
        m_intrMask = intrMask;

        startMonitorThread();
    }
    return true;
}

void __ddk6509_Card::destroyDevice(void)
{
#ifndef WINDOWS_CURI
    if (NULL == m_bus) return;

    enableMasterInterrupt(false);
    if (NULL != m_bar1) m_bus->destroyAddressSpace(m_bar1);
    releaseBoard(m_bus);

    task2event::iterator iter;
    for (iter = m_eventTasks.begin(); iter != m_eventTasks.end(); iter++) {
        delete iter->second;
    }
    m_eventTasks.clear();
    stopMonitorThread();
    commonInit();
#endif
}

uInt8 __ddk6509_Card::ReadEdgeDetectionRegister(u8 port, bool& bufReadValid) {
    u8 readVal = 0;
    bufReadValid = true;
#ifndef WINDOWS_CURI
    readVal = port;
    if (ioctl(m_fd, NIRLP_IOCTL_GET_PORT_EDGE_STATE, &readVal) != 0)
    {
	// If the fifo is empty we expect ENOMEM as the error.  Otherwise report an error.
	bufReadValid = false;
	if (errno != ENOMEM) {
	    fprintf(stderr, "ReadEdgeDetectionRegister ERROR %d\n", errno);
	}
    }
#endif
    return(uInt8) readVal;
}




// General global functions, added to class just to keep them together, however they really are for the whole card.

int32 __ddk6509_TaskHandle::getDeviceNames(std::vector<std::string>& devVec, std::string& errorStr)
{
    return g_systemCardList.getDeviceNames(devVec, errorStr);
}

int32 __ddk6509_TaskHandle::getDevProductType(const std::string& device, std::string& prodType, std::string& errorStr)
{
    return g_systemCardList.getDevProductType(device, prodType, errorStr);
}


int32 __ddk6509_TaskHandle::resetDevice(const std::string& device, std::string& errorStr)
{
    return g_systemCardList.resetDevice(device, errorStr);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


class __ddk6509_decodeTask {
private:
    std::vector<__ddk6509_Card *> m_cardList;
    std::vector<__ddk6509_Card *> m_onCard;
    std::vector<uint32_t> m_onPort;
    std::vector<uint32_t> m_portMask;


    bool m_validDecode;
    bool m_isInput;
    bool m_useInterrupt;
    bool m_changeDetection;
    bool m_bufReadValid;
public:
    __ddk6509_decodeTask() {
        m_validDecode = false;
        m_isInput = false;
        m_useInterrupt = false;
	m_changeDetection = false;
	m_bufReadValid = true;
    }

    __ddk6509_decodeTask(const std::string& lines, bool isInput) {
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

    std::vector<__ddk6509_Card *>& getCardList(void) { return m_cardList;}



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
                if (ok) readArray[idx] |= (readBack << (8*outTo));
            }
        }
        return(ok ? 0 : -1000);
    }

    int32 SetMinPulseWidth(uint32_t mask, const std::string& errorStr) {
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

    virtual ~__ddk6509_decodeTask() {
        clearDecode();
    }

private:
    void clearDecode(void) {
        for (uint32_t idx = 0; idx < m_onCard.size(); idx++) m_onCard[idx]->releasePort(m_onPort[idx], m_portMask[idx]);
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

        uint32_t startPort = NUMBER_OF_NI_6509_PORTS + 1, endPort = NUMBER_OF_NI_6509_PORTS + 1;
        uint32_t startLine = 1, endLine = LINES_PER_PORT;

        int portScan = sscanf(l_list[1].substr(strlen("port")).c_str(), "%u:%u", &startPort, &endPort);

        if ((0 == portScan) || (startPort > NUMBER_OF_NI_6509_PORTS)) return false;
        if (1 == portScan) endPort = startPort;

        if (endPort < startPort) { // swap around
            uint32_t tmp = endPort;
            endPort = startPort;
            startPort = tmp;
        }

        int lineScan = 0;
        uint32_t lineMask = 0x00;

        if (l_list.size() > 2) {
            if (l_list[2].compare(0, strlen("line"), "line") != 0) return false; // Not a port line, therefore not NI 6509
            lineScan = sscanf(l_list[2].substr(strlen("line")).c_str(), "%u:%u", &startLine, &endLine);
            if ((0 == lineScan) || (startLine > LINES_PER_PORT)) return false;
        }

        if (0 == lineScan) lineMask = 0x0FF;
        else if (1 == lineScan) lineMask = (0x01 << startLine);
        else {
            if (endLine < startLine) { // swap around
                uint32_t tmp = endLine;
                endLine = startLine;
                startLine = tmp;
            }
            for (uint32_t idx = startLine; idx <= endLine; idx++) lineMask |= (0x01 << idx);
        }


        __ddk6509_Card *lCard = g_systemCardList.getCard(l_list[0]);

        if (NULL == lCard) return false;

        // Only allowing single card for the moment, deal with later if needed.
        m_cardList.push_back(lCard);
        bool ok = true;

        for (uint32_t idx = startPort; idx <= endPort; idx++) {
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

__ddk6509_TaskHandle::~__ddk6509_TaskHandle()
{
    if (NULL != m_decode) {
        delete m_decode; m_decode = NULL;
    }
}

// Per task class functions.

int32 __ddk6509_TaskHandle::CreateDIChan(const char lines[], const char nameToAssignToLines[], int32 lineGrouping, std::string& errorStr)
{
    if (NULL != m_decode) {
        delete m_decode;
        m_decode = NULL;
    }

    m_decode = new __ddk6509_decodeTask(lines, true);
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

int32 __ddk6509_TaskHandle::CreateDOChan(const char lines[], const char nameToAssignToLines[], int32 lineGrouping, std::string& errorStr)
{ 
    if (NULL != m_decode) {
        delete m_decode;
        m_decode = NULL;
    }

    m_decode = new __ddk6509_decodeTask(lines, false);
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

int32 __ddk6509_TaskHandle::StartTask(std::string& errorStr) {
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

int32 __ddk6509_TaskHandle::StopTask(std::string& errorStr) {
    m_taskStarted = false; // Simple for now, may add later.
    return 0;
}

int32 __ddk6509_TaskHandle::WriteDigitalU8(int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt8 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr) { 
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
    std::cout << std::hex << (uint32_t) writeArray[0] << std::dec;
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

int32 __ddk6509_TaskHandle::WriteDigitalU16(int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt16 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr) { 
    int ret = 0;
    if (autoStart) ret = StartTask(errorStr);
    if (0 != ret) return ret;
#ifdef showDebugInfo
    std::cout << m_taskName << ", WriteDigitalU16: 0x";
    std::cout.width(4);
    std::cout.fill('0');
    std::cout << std::hex << (uint32_t) writeArray[0] << std::dec << std::endl;
#endif
    return 0;
}

int32 __ddk6509_TaskHandle::WriteDigitalU32(int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt32 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr) { 
    int ret = 0;
    if (autoStart) ret = StartTask(errorStr);
    if (0 != ret) return ret;
#ifdef showDebugInfo
    std::cout << m_taskName << ", WriteDigitalU32: 0x";
    std::cout.width(8);
    std::cout.fill('0');
    std::cout << std::hex << (uint32_t) writeArray[0] << std::dec << std::endl;
#endif
    return 0;
}

int32 __ddk6509_TaskHandle::ReadDigitalU8(int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt8 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr) { 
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

#if 0 // def showDebugInfo
    if ((m_taskName.compare("SYNC SOT") == 0) || (m_taskName.compare("START EN") == 0)) {
        static uInt8 s_sot = 0x01;
        static uInt8 s_startEn = 0x0F;
        bool changed = false;
        if (m_taskName.compare("SYNC SOT") == 0) {
            changed = (s_sot != readArray[0]); s_sot = readArray[0];
        }
        else {
            changed = (s_startEn != readArray[0]); s_startEn = readArray[0];
        }
        if (changed) {
            std::cout.width(16);
            std::cout.fill(' ');
            std::cout << m_taskName;
            std::cout  << ", ReadDigitalU8: ";
            std::cout.width(8);
            std::cout << ret << ", 0x" << std::hex;;
            std::cout.width(2);
            std::cout.fill('0');
            std::cout << (unsigned int) readArray[0] << std::dec << std::endl;
            std::cout.fill(' ');
        }
    }
#endif

    if (ret > -1) *sampsPerChanRead = ret;
    else return ret;

    return 0;
}

int32 __ddk6509_TaskHandle::ReadDigitalU16(int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt16 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr) { 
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

int32 __ddk6509_TaskHandle::ReadDigitalU32(int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt32 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr) { 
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


int32 __ddk6509_TaskHandle::RegisterEveryNSamplesEvent (__TaskHandle* funcTask, int32 everyNsamplesEventType, uInt32 nSamples, uInt32 options, DAQmxEveryNSamplesEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
{
    return 0;
}

int32 __ddk6509_TaskHandle::RegisterDoneEvent          (__TaskHandle* funcTask, uInt32 options, DAQmxDoneEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
{
    return 0;
}

int32 __ddk6509_TaskHandle::RegisterSignalEvent        (__TaskHandle* funcTask, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr)
{

    if (NULL == m_decode) return 0;

    std::vector<__ddk6509_Card *>& l_cardList = m_decode->getCardList();
    for (size_t idx = 0; idx < l_cardList.size(); idx++) {
        if (NULL != l_cardList[idx]) {
            __ddk6509_Card::task2event& cardEvents = l_cardList[idx]->getTaskEvents();
            if (l_cardList[idx]->getTaskEventLock().access(100)) {
                __ddk6509_Card::task2event::iterator tIter = cardEvents.find(this);
                if (cardEvents.end() == tIter) {
                    cardEvents[this] = new __ddk6509_Card::onEventCallback(funcTask);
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

int32 __ddk6509_TaskHandle::CfgChangeDetectionTiming   (__TaskHandle* funcTask, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan, std::string& errorStr)
{
    std::vector<__ddk6509_Card *>& l_cardList = m_decode->getCardList();
    for (size_t idx = 0; idx < l_cardList.size(); idx++) {
        if (NULL != l_cardList[idx]) {
            __ddk6509_Card::task2event& cardEvents = l_cardList[idx]->getTaskEvents();
            if (l_cardList[idx]->getTaskEventLock().access(100)) {
                __ddk6509_Card::task2event::iterator tIter = cardEvents.find(this);
                if (cardEvents.end() == tIter) {
                    cardEvents[this] = new __ddk6509_Card::onEventCallback(funcTask);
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


int32 __ddk6509_TaskHandle::SetDIDigFltrMinPulseWidth(const char channel[], float64 data, std::string& errorStr)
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

int32 __ddk6509_TaskHandle::SetDIDigFltrEnable(const char channel[], bool32 data, std::string& errorStr)
{
    m_decode->EnableEdgeFilter(channel, (data ? true : false));
    return 0;
}

int32 __ddk6509_TaskHandle::SetChangeDetection(bool changeDetect)
{
    if (NULL != m_decode) {
        m_decode->SetChangeDetection(changeDetect);
    }
    return 0;
}

bool __ddk6509_TaskHandle::GetChangeDetection()
{
    bool ret = false;
    if (NULL != m_decode) {
        ret = m_decode->GetChangeDetection();
    }
    return ret;
}

bool __ddk6509_TaskHandle::GetBufReadValid()
{
    bool ret = false;
    if (NULL != m_decode) {
        ret = m_decode->GetBufReadValid();
    }
    return ret;
}
