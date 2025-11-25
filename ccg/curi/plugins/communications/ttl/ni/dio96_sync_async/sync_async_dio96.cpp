#if (defined(WIN32) || defined(_WINDOWS))

#define _CRT_SECURE_NO_DEPRECATE
#define _CRT_SECURE_NO_WARNINGS
#define _USE_32BIT_TIME_T

#endif

#include <string>
#include <map>
#include <iostream>
#include <stdexcept>
#include <algorithm>

#include <NIDAQmx.h>

#if (defined(WIN32) || defined(_WINDOWS))


#pragma warning (disable : 4786)
#pragma warning( disable : 4290 ) // Visual C++ ignores the throw() spec at function decls. this disables it's warning

#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1))
#define _SLEEP_MSEC_(a) { Sleep(a); }

#else

#define _STRNICMP_(s1, s2) strncasecmp(s1, s2, strlen(s1))
#define _SLEEP_MSEC_(a) { struct timespec t, r ; t.tv_sec = 0; t.tv_nsec = (a * 1000000) ; nanosleep(&t, &r); }

#endif

bool scanInLine(std::istream& inStream, std::string& inLine);

union portData {
    unsigned int ui32;
    unsigned char u8[4];
};

class c_dioInfo {
private:
    enum { DIO_UNKNOWN, DIO_INPUT, DIO_HSHK_INPUT, DIO_OUTPUT, DIO_HSHK_OUTPUT, DIO_IN_OUT, DIO_SEQUENCE } m_dioType;
    std::string m_accessID;
    TaskHandle m_hackHandle;
    TaskHandle m_hackCtrlHandle;

    uInt32 m_clearValue;
    uInt32 m_pulseSize;
    uInt32 m_pulseWidthStartDelay;
    uInt32 m_pulseWidthCnt;

    uInt32 m_ctrlSize;
    uInt32 m_ctrlWidthCnt;
    uInt32 m_ctrlStartDelay;
    unsigned long m_ctrlMask;


    bool m_negativeLogic;
    unsigned long m_mask;
    std::string m_error;

public:
    static double m_digOutRate_uS;

public:
    c_dioInfo() : m_dioType(DIO_UNKNOWN), m_accessID("") {}
    c_dioInfo(const std::string& accessID, const std::string& dioType, const std::string& settings);

    const std::string& accessID(void) { return m_accessID; }
    unsigned int taskHandle(void) { return (unsigned int) m_hackHandle;}

    inline c_dioInfo *getPtr(void) { return this; }

    bool doSequence(std::string& inOut);
    bool doSequence(std::string& inOut1, std::string inOut2);


    void setHackHandles(TaskHandle act, TaskHandle pf, TaskHandle cat, TaskHandle eot, TaskHandle dc);
private:
    bool doInputHandshake(std::string& inOut);
    bool doOutput(std::string& inOut);
    bool doInput(std::string& inOut);
    bool doMultiPort(std::string& inOut);
    bool hackEot(TaskHandle h, TaskHandle c, uInt32 eotMask);


};

double c_dioInfo::m_digOutRate_uS = (1.816/2.0);

c_dioInfo::c_dioInfo(const std::string& accessID, const std::string& dioType, const std::string& settings) : m_accessID(accessID)
{
    if (dioType.compare("input") == 0) m_dioType = DIO_INPUT;
    else if (dioType.compare("input_handshake") == 0) m_dioType = DIO_HSHK_INPUT;
    else if (dioType.compare("output") == 0) m_dioType = DIO_OUTPUT;
    else if (dioType.compare("output_handshake") == 0) m_dioType = DIO_HSHK_OUTPUT;
    else if (dioType.compare("inout") == 0) m_dioType = DIO_IN_OUT;
    else if (dioType.compare("sequence") == 0) m_dioType = DIO_SEQUENCE;
    else throw(false);

    m_negativeLogic = true;
    m_mask = 0x0FF; // Set to one port for the moment.
    m_hackHandle = 0;
    m_error = "";

    m_clearValue = uInt32(-1);
    m_pulseSize = 4;
    m_pulseWidthStartDelay = (m_pulseSize/4);
    m_pulseWidthCnt = (m_pulseSize/2);
    m_ctrlSize = m_pulseSize;
    m_ctrlWidthCnt = m_pulseWidthCnt;
    m_ctrlStartDelay = m_pulseWidthStartDelay;
    m_ctrlMask = (unsigned long) (-1);


}

bool c_dioInfo::hackEot(TaskHandle h, TaskHandle c, uInt32 eotMask)
{
    m_hackHandle = h;
    m_hackCtrlHandle = c;
    m_mask = 0x0FF;

    m_pulseWidthCnt = (uInt32)((5000.0 / m_digOutRate_uS) + 0.5); // 5 ms
    m_pulseSize = m_pulseWidthCnt + 2; // clear bits at start and end;
    m_pulseWidthStartDelay = 1;

    m_ctrlWidthCnt = (uInt32)((1000.0 / m_digOutRate_uS) + 0.5); // 1 ms
    m_ctrlStartDelay = m_ctrlWidthCnt;
    m_ctrlSize = m_ctrlWidthCnt + 2;
    m_ctrlMask = eotMask;
    if (m_negativeLogic) m_ctrlMask ^= (uInt8)(-1);
    m_ctrlMask &= 0x0FF;

    int error = 0;
    if (!eotMask) {
        error = DAQmxCfgOutputBuffer(m_hackHandle, m_pulseSize); // 1 ms in 2uS steps.
        error = DAQmxCfgOutputBuffer(m_hackCtrlHandle, m_ctrlSize); // 1 ms in 2uS steps.
        uInt8 writeBuffer = 0xFF;
        int32 numWrite = 0;
        DAQmxWriteDigitalU8(m_hackHandle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &writeBuffer, &numWrite, NULL);
        DAQmxWriteDigitalU8(m_hackCtrlHandle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &writeBuffer, &numWrite, NULL);

    }
    if (error) return false;
    return true;
}

void c_dioInfo::setHackHandles(TaskHandle act, TaskHandle pf, TaskHandle cat, TaskHandle eot, TaskHandle dc)
{
    if      (m_accessID.compare("START TEST") == 0) m_hackHandle = act;
    else if (m_accessID.compare("PASS FAIL") == 0) { 
        m_hackHandle = pf; 
        m_mask = 0x0FFFF;

        m_pulseWidthCnt = (uInt32)((1000.0 / (m_digOutRate_uS*2.0)) + 0.5); // 1 ms
        m_pulseSize = m_pulseWidthCnt + 2; // clear bits at start and end;
        m_pulseWidthStartDelay = 1;

        int error = DAQmxCfgOutputBuffer(m_hackHandle, m_pulseSize); // 1 ms in 2uS steps.
        // Continue the hacks.
        int32 numWrite = 0;
        uInt16 writeBuffer = 0xFFFF;
        DAQmxWriteDigitalU16(m_hackHandle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &writeBuffer, &numWrite, NULL);
        if (error) return;

    }
    else if (m_accessID.compare("DOUBLE CONTACT") == 0) { m_hackHandle = dc; m_mask = 0x080; }
    else if (m_accessID.compare("CAT") == 0) hackEot(cat, eot, 0x0);
    else if (m_accessID.compare("BIN SITE 0") == 0) hackEot(cat, eot, 0x01);
    else if (m_accessID.compare("BIN SITE 1") == 0) hackEot(cat, eot, 0x02);
    else if (m_accessID.compare("BIN SITE 2") == 0) hackEot(cat, eot, 0x04);
    else if (m_accessID.compare("BIN SITE 3") == 0) hackEot(cat, eot, 0x08);
    else if (m_accessID.compare("BIN SITE 4") == 0) hackEot(cat, eot, 0x10);
    else if (m_accessID.compare("BIN SITE 5") == 0) hackEot(cat, eot, 0x20);
    else if (m_accessID.compare("BIN SITE 6") == 0) hackEot(cat, eot, 0x40);
    else if (m_accessID.compare("BIN SITE 7") == 0) hackEot(cat, eot, 0x80);
}

bool c_dioInfo::doInputHandshake(std::string& inOut)
{
    uInt8 readValue;
    int32 numRead;
    int error = DAQmxReadDigitalU8(m_hackHandle, 1, 0.001, DAQmx_Val_GroupByChannel, &readValue, 1, &numRead, NULL);

    if (error) {
        if (DAQmxErrorSamplesNotYetAvailable != error) {
            char errorBuffer[2048]={'\0'};
            DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
            m_error = std::string(errorBuffer);
        }
    } else {
        char buf[32];
        if (m_negativeLogic) readValue ^= (-1); // invert
        readValue &= (uInt8) m_mask;
        sprintf(buf, "0x%02X", readValue);
        inOut = std::string(buf);
        return true;
    }
    return false;
}

bool c_dioInfo::doInput(std::string& inOut)
{
    uInt8 readValue;
    int32 numRead;
    int error = DAQmxReadDigitalU8(m_hackHandle, 1, 0.001, DAQmx_Val_GroupByChannel, &readValue, 1, &numRead, NULL);

    if (error) {
        if (DAQmxErrorSamplesNotYetAvailable != error) {
            char errorBuffer[2048]={'\0'};
            DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
            m_error = std::string(errorBuffer);
        }
    } else {
        char buf[32];
        if (m_negativeLogic) readValue ^= (-1); // invert
        readValue &= (uInt8) m_mask;
	if (m_accessID.compare("DOUBLE CONTACT") == 0) { // Hack for the moment
		readValue >>= 7;
	}
        sprintf(buf, "0x%02X", readValue);
        inOut = std::string(buf);
        return true;
    }
    return false;
}

bool c_dioInfo::doOutput(std::string& inOut)
{
    return true;
}

bool c_dioInfo::doMultiPort(std::string& inOut)
{
    if (m_accessID.compare("PASS FAIL") == 0) {
        unsigned long pass = 0, fail = 0;
        sscanf(inOut.c_str(), "%lx %lx", &pass, &fail);
        uInt16 pf = (uInt16) pass;
        pf |= (fail << 8);
        if (m_negativeLogic) pf ^= (-1);
        pf &= m_mask;
        uInt16 *writeBuffer = new uInt16 [m_pulseSize];
        memset(writeBuffer, (uInt16)m_clearValue, (m_pulseSize*sizeof(uInt16)));
        unsigned idx = 0, loc = m_pulseWidthStartDelay;
        for (idx = 0; idx < m_pulseWidthCnt; idx++, loc++) writeBuffer[loc] = pf;
        int32 numWrite;

        int error = DAQmxWriteDigitalU16(m_hackHandle, m_pulseSize, 1, 10.0, DAQmx_Val_GroupByChannel, writeBuffer, &numWrite, NULL);

        if (error) {
            char errorBuffer[2048]={'\0'};
            DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
            m_error = std::string(errorBuffer);
            return false;
        }

    }
    else if (m_accessID.find("BIN SITE") != std::string::npos) {
        unsigned long catData = 0x0;
        sscanf(inOut.c_str(), "%lx", &catData);
        if (m_negativeLogic) catData ^= (-1);
        catData &= m_mask;

        uInt8 writeBuffer[m_pulseSize];
        memset(writeBuffer, (uInt8)catData, (m_pulseSize*sizeof(uInt8)));
        writeBuffer[0] = writeBuffer[(m_pulseSize-1)] = m_clearValue;

        uInt8 ctrlBuffer[m_ctrlSize];
        memset(ctrlBuffer, (uInt8)m_ctrlMask, (m_ctrlSize*sizeof(uInt8)));
        ctrlBuffer[0] = ctrlBuffer[(m_ctrlSize-1)] = m_clearValue;

        uInt8 *writeOffsetBuffer = writeBuffer;
        writeOffsetBuffer += (m_ctrlStartDelay + m_ctrlSize);

        int32 numWrite;
        int error = 0;
        error = DAQmxWriteDigitalU8(m_hackHandle, m_ctrlStartDelay, 1, 10.0, DAQmx_Val_GroupByChannel, writeBuffer, &numWrite, NULL);

        if (error) {
            char errorBuffer[2048]={'\0'};
            DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
            m_error = std::string(errorBuffer);
            return false;
        }

        error = DAQmxWriteDigitalU8(m_hackCtrlHandle, m_ctrlSize, 1, 10.0, DAQmx_Val_GroupByChannel, ctrlBuffer, &numWrite, NULL);

        if (error) {
            char errorBuffer[2048]={'\0'};
            DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
            m_error = std::string(errorBuffer);
            return false;
        }

        uInt32 nSamples = m_pulseSize - (m_ctrlStartDelay + m_ctrlSize + 1);
        error = DAQmxWriteDigitalU8(m_hackHandle, nSamples, 1, 10.0, DAQmx_Val_GroupByChannel, writeOffsetBuffer, &numWrite, NULL);
    }
    return true;
}


bool c_dioInfo::doSequence(std::string& inOut)
{ 
#if 1
    if (DIO_HSHK_INPUT == m_dioType) {
        return doInputHandshake(inOut);
    }
    else if (DIO_OUTPUT == m_dioType) {
        return doOutput(inOut);
    }
    else if (DIO_INPUT == m_dioType) {
        return doInput(inOut);
    }
    else if (DIO_SEQUENCE == m_dioType) {
        return doMultiPort(inOut);
    }
#else
    if (m_accessID.compare("START TEST") == 0) {
        static unsigned long l_sitesActive = 1;
        if (l_sitesActive > 8) l_sitesActive = 1;
        unsigned long actSites = 0;
        for (unsigned long idx = 0; idx < l_sitesActive; idx++) 
            actSites |= (0x01 << idx);

        l_sitesActive++;
        char buffer[32];
        sprintf(buffer, "0x%lX", actSites);
        inOut = std::string(buffer);
    }
    else if (m_accessID.compare("PASS FAIL") == 0) {
        static uInt16 toggle = 0xAA55;
        int32 written = 0;
        DAQmxWriteDigitalU16(m_hackHandle, 1, 1, 10.0, DAQmx_Val_GroupByChannel, &toggle, &written, NULL);
        toggle ^= 0x0000;
    }
#endif
    return false;
}

bool c_dioInfo::doSequence(std::string& inOut1, std::string inOut2)
{ 

    return false;
}

typedef std::map<std::string, c_dioInfo, std::less<std::string> > Str2dioInfo;
typedef std::map<std::string, bool, std::less<std::string> > Str2Bool;

//********************************************************************************************
typedef std::map<std::string, std::string, std::less<std::string> > Str2Str;

//********************************************************************************************
//********************************************************************************************
//********************************************************************************************
//********************************************************************************************



class dio96Driver {
private:
    Str2Str m_localSettings;
    c_dioInfo *m_defaultRead;
    c_dioInfo *m_defaultWrite;
    c_dioInfo *m_defaultQuery;
    Str2dioInfo m_sequenceTable;
    Str2Bool m_usesDioInfoClass;
    bool m_createdTasks;
    int m_error;
    std::string m_errorStr;
    // Hack to buy time this week, needs to be in procees

    TaskHandle m_activeSitesTaskHandle;
    TaskHandle m_passFailTaskHandle;
    TaskHandle m_binningTaskHandle;
    TaskHandle m_doubleContactTaskHandle;
    TaskHandle m_eotTaskHandle;
    std::string m_port;
public:
    dio96Driver();
    ~dio96Driver();

    bool initComms(void) { return true; }
    bool clearComms(bool fullClear);

    bool settingUpdated(const std::string& token, std::string& value);

    bool commsRead(std::string& reply);
    bool commsWrite(const std::string& command);
    bool commsQuery(const std::string& command, std::string& inOut);

    bool directCommand(const std::string& command, std::string& inOut);
    bool showAll(void);

private:
    bool wrappedSettingUpdate(const std::string& token, const std::string& value);
    int createHackTasks(void);
};


dio96Driver::dio96Driver()
{
    m_defaultRead = NULL;
    m_defaultWrite = NULL;
    m_defaultQuery = NULL;
    try { m_sequenceTable.clear(); } catch (...) {}
    m_usesDioInfoClass.clear();
    m_usesDioInfoClass["input"] = true;
    m_usesDioInfoClass["input_handshake"] = true;
    m_usesDioInfoClass["output"] = true;
    m_usesDioInfoClass["inout"] = true;
    m_usesDioInfoClass["sequence"] = true;
    m_createdTasks = false;
    m_activeSitesTaskHandle = 0;
    m_passFailTaskHandle = 0;
    m_binningTaskHandle = 0;
    m_eotTaskHandle = 0;
    m_doubleContactTaskHandle = 0;
    m_error = 0;

    m_errorStr = "";
    m_port = "Dev1";

    m_localSettings.clear();
    m_localSettings["Port"] = m_port;
    char l_sampRate[256];
    sprintf(l_sampRate, "%lf", c_dioInfo::m_digOutRate_uS);
    m_localSettings["DIGITAL_OUTPUT_SAMPLE_INTERVAL"] = std::string(l_sampRate);

}

dio96Driver::~dio96Driver()
{
    m_defaultRead = NULL;
    m_defaultWrite = NULL;
    m_defaultQuery = NULL;
    try { m_sequenceTable.clear(); } catch (...) {}

    if (m_activeSitesTaskHandle) {
        DAQmxStopTask(m_activeSitesTaskHandle);
        DAQmxClearTask(m_activeSitesTaskHandle);
        m_activeSitesTaskHandle = 0;
    }
    if (m_passFailTaskHandle) {
        DAQmxStopTask(m_passFailTaskHandle);
        DAQmxClearTask(m_passFailTaskHandle);
        m_passFailTaskHandle = 0;
    }
    if (m_binningTaskHandle) {
        DAQmxStopTask(m_binningTaskHandle);
        DAQmxClearTask(m_binningTaskHandle);
        m_binningTaskHandle = 0;
    }
    if (m_eotTaskHandle) {
        DAQmxStopTask(m_eotTaskHandle);
        DAQmxClearTask(m_eotTaskHandle);
        m_eotTaskHandle = 0;
    }
    if (m_doubleContactTaskHandle) {
        DAQmxStopTask(m_doubleContactTaskHandle);
        DAQmxClearTask(m_doubleContactTaskHandle);
        m_doubleContactTaskHandle = 0;
    }
    m_localSettings.clear();
}

bool dio96Driver::clearComms(bool fullClear)
{
    return true;
}

bool dio96Driver::showAll(void)
{
    Str2Str::iterator iter;

    for (iter = m_localSettings.begin(); iter != m_localSettings.end(); iter++) {
        std::cerr << iter->first << " := ";
        std::cerr << iter->second << std::endl;
    }

    Str2dioInfo::iterator s2di;
    for (s2di = m_sequenceTable.begin(); s2di != m_sequenceTable.end(); s2di++) {
        std::cerr << "SEQUENCE: [" << s2di->first << "] := ";
        try {
            std::cerr << "[" << s2di->second.accessID() << "] : " << s2di->second.taskHandle();
        }
        catch (...) { std::cerr <<  "No data available"; }
        std::cerr << std::endl;
    }


    return true;
}

int dio96Driver::createHackTasks(void)
{
    // We are doing a hack for the moment. Normally a comm driver should
    // not know any thing about the pin out, just how to setup and drive pins

    //***********************************************************
    //***********************************************************

    std::string l_port;
    m_error = DAQmxCreateTask("START_TEST", &m_activeSitesTaskHandle);
    if (m_error) return m_error;


    l_port = m_port + "/port1/line0:7";
    m_error = DAQmxCreateDIChan(m_activeSitesTaskHandle, l_port.c_str(), "", DAQmx_Val_ChanForAllLines);
    if (m_error) return m_error;

    m_error = DAQmxCfgHandshakingTiming(m_activeSitesTaskHandle, DAQmx_Val_ContSamps, 1);
    if (m_error) return m_error;

    //***********************************************************
    //***********************************************************


    m_error = DAQmxCreateTask("PASS_FAIL", &m_passFailTaskHandle);
    if (m_error) return m_error;

    l_port = m_port + "/port3:" + m_port + "/port4";

    m_error = DAQmxCreateDOChan(m_passFailTaskHandle, l_port.c_str(), "", DAQmx_Val_ChanForAllLines);
    if (m_error) return m_error;

    //***********************************************************
    //***********************************************************

    m_error = DAQmxCreateTask("BINNING", &m_binningTaskHandle);
    if (m_error) return m_error;

    l_port = m_port + "/port0";
    m_error = DAQmxCreateDOChan(m_binningTaskHandle, l_port.c_str(), "", DAQmx_Val_ChanForAllLines);
    if (m_error) return m_error;

    m_error = DAQmxCreateTask("EOT_LINES", &m_eotTaskHandle);
    if (m_error) return m_error;
    l_port = m_port + "/port5";
    m_error = DAQmxCreateDOChan(m_eotTaskHandle, l_port.c_str(), "", DAQmx_Val_ChanForAllLines);
    if (m_error) return m_error;


    //***********************************************************
    //***********************************************************

    m_error = DAQmxCreateTask("DBL_CONTACT", &m_doubleContactTaskHandle);
    if (m_error) return m_error;

    l_port = m_port + "/port2/line7";
    m_error = DAQmxCreateDIChan(m_doubleContactTaskHandle, l_port.c_str(), "", DAQmx_Val_ChanForAllLines);
    if (m_error) return m_error;

    return 0;
}


bool dio96Driver::settingUpdated(const std::string& token, std::string& value)
{
    bool ok = false;
    if ((ok = wrappedSettingUpdate(token, value)) == true) m_localSettings[token] = value;
    return ok;
}

bool dio96Driver::wrappedSettingUpdate(const std::string& token, const std::string& value)
{
    if (token.length() < 1) return false;

    if (token.compare("DIGITAL_OUTPUT_SAMPLE_INTERVAL") == 0) {
        double setTo = 0.0;
        sscanf(value.c_str(), "%lf", &setTo);
        if (setTo > 0.0) {
            c_dioInfo::m_digOutRate_uS = setTo * 1e6;
            return true;
        }
        return false;
    }


    size_t loc = value.find_first_of(":");
    if (loc == std::string::npos) {
        loc = value.find_first_of(" ");
    }
    if (loc == std::string::npos) return true; // We dont use it.

    std::string lookupType = value.substr(0, loc);
    std::transform(lookupType.begin(), lookupType.end(), lookupType.begin(), tolower);
    if (m_usesDioInfoClass.find(lookupType) == m_usesDioInfoClass.end()) {
        return true;
    }

    std::string pinSettings = value.substr(loc+1, std::string::npos);

    try { 
        m_sequenceTable[token] = c_dioInfo(token, lookupType, pinSettings);

    } catch (...) { return false; }

    return true;
}


bool dio96Driver::directCommand(const std::string& command, std::string& inOut)
{
    Str2dioInfo::iterator iter = m_sequenceTable.end();

    if      (command.compare("PROCESS CHANNEL SETTINGS") == 0) {
        // We are doing a hack for the moment. Normally a comm driver should
        // not know any thing about the pin out, just how to setup and drive pins
        if (!m_createdTasks) {
            if (createHackTasks() == 0) {
                // DAQmxStartTask(m_activeSitesTaskHandle);
                DAQmxStartTask(m_passFailTaskHandle);
                DAQmxStartTask(m_binningTaskHandle);
                DAQmxStartTask(m_eotTaskHandle);
                // DAQmxStartTask(m_doubleContactTaskHandle);
                m_createdTasks = true;
                Str2dioInfo::iterator iter;
                for (iter = m_sequenceTable.begin(); iter != m_sequenceTable.end(); iter++) iter->second.setHackHandles(m_activeSitesTaskHandle, m_passFailTaskHandle, m_binningTaskHandle, m_eotTaskHandle, m_doubleContactTaskHandle);

            } else {
                char errorBuffer[2048] = {'\0'};
                DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
                m_errorStr = std::string(errorBuffer); 
                if (m_activeSitesTaskHandle) {
                    DAQmxClearTask(m_activeSitesTaskHandle);
                    m_activeSitesTaskHandle = 0;
                }
                if (m_passFailTaskHandle) {
                    DAQmxClearTask(m_passFailTaskHandle);
                    m_passFailTaskHandle = 0;
                }
                if (m_binningTaskHandle) {
                    DAQmxClearTask(m_binningTaskHandle);
                    m_binningTaskHandle = 0;
                }
                if (m_eotTaskHandle) {
                    DAQmxClearTask(m_eotTaskHandle);
                    m_eotTaskHandle = 0;
                }
                if (m_doubleContactTaskHandle) {
                    DAQmxClearTask(m_doubleContactTaskHandle);
                    m_doubleContactTaskHandle = 0;
                }
            }
        }
    }
    else if (command.compare("SET DEFAULT READ") == 0) {
        if ((iter = m_sequenceTable.find(inOut)) != m_sequenceTable.end()) {
            m_defaultRead = iter->second.getPtr();
        }
    }
    else if (command.compare("SET DEFAULT WRITE") == 0) {
        if ((iter = m_sequenceTable.find(inOut)) != m_sequenceTable.end()) {
            m_defaultWrite = iter->second.getPtr();
        }
    }
    else if (command.compare("SET DEFAULT QUERY") == 0) {
        if ((iter = m_sequenceTable.find(inOut)) != m_sequenceTable.end()) {
            m_defaultQuery = iter->second.getPtr();
        }
    }
    else if (command.compare("SHOW") == 0) {
        showAll();
    }
    else return false;

    return true;
}


bool dio96Driver::commsRead(std::string& reply)
{
    if (!m_defaultRead) return false;

    try {
        return m_defaultRead->doSequence(reply);
    } catch (...) {}
    return false;
}


bool dio96Driver::commsWrite(const std::string& command)
{
    size_t loc;
    std::string wData(command);
    Str2dioInfo::iterator wCmd = m_sequenceTable.end();

    if ((loc = command.find_first_of(":")) != std::string::npos) {
        std::string seqName = command.substr(0, loc);
        wData = command.substr(loc+1, std::string::npos);
        wCmd = m_sequenceTable.find(seqName);
    }

    if (wCmd != m_sequenceTable.end()) {
        try {
            return wCmd->second.doSequence(wData);
        } catch (...) { return false; }
    }

    if (!m_defaultWrite) return false;

    try {
        return m_defaultWrite->doSequence(wData);
    } catch (...) {}
    return false;
}


bool dio96Driver::commsQuery(const std::string& command, std::string& reply)
{
    unsigned long loc;
    std::string wData(command);
    Str2dioInfo::iterator qCmd = m_sequenceTable.end();

    if ((loc = command.find_first_of(":")) != std::string::npos) {
        std::string seqName = command.substr(0, loc);
        wData = command.substr(loc+1, std::string::npos);
        qCmd = m_sequenceTable.find(seqName);
    }

    if (qCmd == m_sequenceTable.end()) {
        // This may have just been the lookup name, so check that...
        qCmd = m_sequenceTable.find(command);
        wData = "";
    }

    if (qCmd != m_sequenceTable.end()) {
        try {
            if (wData.length() > 0) return qCmd->second.doSequence(wData, reply);
            else return qCmd->second.doSequence(reply);
        } catch (...) { return false; }
    }

    if (!m_defaultQuery) return false;

    try {
        return m_defaultQuery->doSequence(wData, reply);
    } catch (...) {}
    return false;
}

bool scanInLine(std::istream& inStream, std::string& inLine) {
    char buffer[4096];
    char *p = buffer;

    buffer[0] = '\0';

    inStream.getline(buffer, 4096);
    size_t len = strlen(buffer);

    p += (len-1);

    while (((*p == ' ') || (*p == '\t') || (*p == '\n') || (*p == '\r')) && (p > buffer)) p--;
    if (p == buffer) return true; // false; must check later.....
    p++; *p = '\0'; // Trimmed.
    p = buffer;
    while (((*p == ' ') || (*p == '\t')) && (*p != '\0')) p++;

    inLine = std::string(p);

    return true;
}

int main()
{
    dio96Driver dio96;
    // std::cerr << "DIO Init : " << (dio96.initComms() ? "PASSED" : "FAILED") << std::endl;
    dio96.initComms();

    bool quitApp = false;
    std::string cinBuf;

    try {
        while (!quitApp && std::cin.good()) {
            std::cin >> cinBuf;
            if (_STRNICMP_("R:", cinBuf.c_str()) == 0) {
                std::string rdBuf;
                if (dio96.commsRead(rdBuf)) std::cout << "OK " << rdBuf << std::endl;
                else std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("W:", cinBuf.c_str()) == 0) {
                std::string cmd;
                bool ok = true;
                ok = scanInLine(std::cin, cmd);
                if (ok) ok = dio96.commsWrite(cmd);

                if (ok) std::cout << "OK" << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("Q:", cinBuf.c_str()) == 0) {
                std::string cmd;
                std::string reply;
                bool ok = true;
                ok = scanInLine(std::cin, cmd);
                if (ok) ok = dio96.commsQuery(cmd, reply);

                if (ok) std::cout << "OK " << reply << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("D:", cinBuf.c_str()) == 0) {
                std::string cmd, val;
                bool ok = true;
                ok = scanInLine(std::cin, cmd);
                if (ok) ok = scanInLine(std::cin, val);

                if (ok) ok = dio96.directCommand(cmd, val);
                if (ok) std::cout << "OK " << val << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("S:", cinBuf.c_str()) == 0) {
                bool ok = true; 
                std::string tok, val;
                ok = scanInLine(std::cin, tok);
                if (ok) ok = scanInLine(std::cin, val);

                if (ok) ok = dio96.settingUpdated(tok, val);

                if (ok) std::cout << "OK " << val << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("init", cinBuf.c_str()) == 0) {
                std::cout << "OK" << std::endl;
            }
            else if (_STRNICMP_("show", cinBuf.c_str()) == 0) {
                if (!dio96.showAll()) std::cout << "FAIL SHOW" << std::endl;
                else std::cout << "OK SHOW" << std::endl;
            }
            else if (_STRNICMP_("quit", cinBuf.c_str()) == 0) quitApp = true;
            else std::cout << "FAIL" << std::endl;
        }
    } catch (...) {}
    return 0;
}

