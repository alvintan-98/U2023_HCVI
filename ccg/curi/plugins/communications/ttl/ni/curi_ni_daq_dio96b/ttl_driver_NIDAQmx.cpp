// This driver does not work on windows yet, the project is here just to give
// a place holder in clearcase.

#if (defined(WIN32) || defined(_WINDOWS))
#include "stdafx.h"
#else
// #define BYTE unsigned char
#endif

#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <iostream>
#include <NIDAQmx.h>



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

    inline c_dioInfo *getPtr(void) { return this; }

    bool doSequence(std::string& inOut);
    bool doSequence(std::string& inOut1, std::string inOut2);


	void setHackHandles(TaskHandle act, TaskHandle pf, TaskHandle cat, TaskHandle eot, TaskHandle dc, TaskHandle eow);
private:
	bool doInputHandshake(std::string& inOut);
	bool doOutput(std::string& inOut);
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

void c_dioInfo::setHackHandles(TaskHandle act, TaskHandle pf, TaskHandle cat, TaskHandle eot, TaskHandle dc,TaskHandle eow)
{
    if      (m_accessID.compare("START TEST") == 0) m_hackHandle = act;
    else if (m_accessID.compare("EOW CONTACT") == 0) m_hackHandle = eow;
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
    else if (m_accessID.compare("DOUBLE CONTACT") == 0) m_hackHandle = dc;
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
#if 0
    inOut = std::string("0xFF");
	return true; // Want to look at output singnals...
#else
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
#endif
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
		uInt16 pf = pass;
		pf |= (fail << 8);
		if (m_negativeLogic) pf ^= (-1);
		pf &= m_mask;
		uInt16 writeBuffer[m_pulseSize];
		memset(writeBuffer, (uInt16)m_clearValue, (m_pulseSize*sizeof(uInt16)));
		unsigned idx = 0, loc = m_pulseWidthStartDelay;
		for (idx = 0; idx < m_pulseWidthCnt; idx++, loc++) writeBuffer[loc] = pf;
		int32 numWrite;

		int error = DAQmxWriteDigitalU16(m_hackHandle, m_pulseSize, 1, 10.0, DAQmx_Val_GroupByChannel, writeBuffer, &numWrite, NULL);

		if (error) {
			char errorBuffer[2048]={'\0'};
			DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
			m_error = std::string(errorBuffer);
			// std::cout << errorBuffer << std::endl; exit(0);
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
		// std::cout << errorBuffer << std::endl; exit(0);
		return false;
	}

        error = DAQmxWriteDigitalU8(m_hackCtrlHandle, m_ctrlSize, 1, 10.0, DAQmx_Val_GroupByChannel, ctrlBuffer, &numWrite, NULL);

	if (error) {
		char errorBuffer[2048]={'\0'};
		DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
		m_error = std::string(errorBuffer);
		// std::cout << errorBuffer << std::endl; exit(0);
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
    return true;
}

bool c_dioInfo::doSequence(std::string& inOut1, std::string inOut2)
{ 

    return false;
}

typedef std::map<std::string, c_dioInfo, std::less<std::string> > Str2dioInfo;
typedef std::map<std::string, bool, std::less<std::string> > Str2Bool;

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

class comm_link : public curi::plugins::comms {
private:
        curi::plugins::comms_controller& m_ctrl;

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
        TaskHandle m_eowContactTaskHandle;
		std::string m_port;

public:
	comm_link(curi::plugins::comms_controller& ctrl);
	~comm_link();
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	int createHackTasks(void);
	bool directCommand(const std::string& command, long& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
	bool directCommand(const std::string& command, std::string& reply);
};

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);

	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = (comm_link *)commPtr;
	delete cPtr;

	return true;
}

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
        m_defaultRead = NULL;
        m_defaultWrite = NULL;
        m_defaultQuery = NULL;
        m_sequenceTable.clear();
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
		m_eowContactTaskHandle=0;
        m_error = 0;

		m_port = "Dev1";
		m_errorStr = "";

}

comm_link::~comm_link()
{
        m_defaultRead = NULL;
        m_defaultWrite = NULL;
        m_defaultQuery = NULL;
        m_sequenceTable.clear();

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
        if (m_eowContactTaskHandle) {
            DAQmxStopTask(m_eowContactTaskHandle);
            DAQmxClearTask(m_eowContactTaskHandle);
            m_eowContactTaskHandle = 0;
        }

}


bool comm_link::initComms(void)
{

#if 0
	std::string l_setting;
	if (m_ctrl.getS("DIGITAL_OUTPUT_SAMPLE_INTERVAL", l_setting)) {
		double setTo = 0.0;
		sscanf(l_setting.c_str(), "%lf", &setTo);
		if (setTo > 0.0) {
			c_dioInfo::m_digOutRate_uS = setTo * 1e6;
		}
	}
#else
	{
		const std::string token("DIGITAL_OUTPUT_SAMPLE_INTERVAL");
		std::string defaultValue("-1.0");
		std::string& l_setting = m_ctrl.getValue(token, defaultValue);
		double setTo = 0.0;
		sscanf(l_setting.c_str(), "%lf", &setTo);
		if (setTo > 0.0) {
			c_dioInfo::m_digOutRate_uS = setTo * 1e6;
		}
	}
	{
		const std::string token("Port");
		std::string defaultValue("Dev1");
		std::string& l_setting = m_ctrl.getValue(token, defaultValue);
		m_port = l_setting;
	}
#endif
    return true;
}

bool comm_link::clearComms(bool fullClear)
{
    return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	std::string l_setting;
	if (!m_ctrl.getS(token, l_setting)) return false;

	if (token.compare("DIGITAL_OUTPUT_SAMPLE_INTERVAL") == 0) {
		double setTo = 0.0;
		sscanf(l_setting.c_str(), "%lf", &setTo);
		if (setTo > 0.0) {
			c_dioInfo::m_digOutRate_uS = setTo * 1e6;
			return true;
		}
		return false;
	}


   unsigned long loc = l_setting.find_first_of(":");
   if (loc == std::string::npos) {
       loc = l_setting.find_first_of(" ");
   }
   if (loc == std::string::npos) return true; // We dont use it.

   std::string lookupType = l_setting.substr(0, loc);
   std::transform(lookupType.begin(), lookupType.end(), lookupType.begin(), tolower);
   if (m_usesDioInfoClass.find(lookupType) == m_usesDioInfoClass.end()) {
	   return true;
   }

   std::string pinSettings = l_setting.substr(loc+1, std::string::npos);

   try { 
       m_sequenceTable[token] = c_dioInfo(token, lookupType, pinSettings);

    } catch (...) { return false; }

   return true;
}

bool comm_link::directCommand(const std::string& command, long& reply)
{
    std::string myReply;
    bool b = directCommand(command, myReply);
    if (b) reply = 1;
    else reply = 0;
    return b;
}


bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
    std::string myReply;
    bool b = directCommand(command, myReply);
    if (b) reply = '1';
    else reply = '0';
    return b;
}

int comm_link::createHackTasks(void)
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
    m_error = DAQmxCreateTask("EOW_CONTACT", &m_eowContactTaskHandle);
    if (m_error) return m_error;

	l_port = m_port + "/port2/line5";
    m_error = DAQmxCreateDIChan(m_eowContactTaskHandle, l_port.c_str(), "", DAQmx_Val_ChanForAllLines);
    if (m_error) return m_error; 

	m_error = DAQmxCfgHandshakingTiming(m_eowContactTaskHandle, DAQmx_Val_ContSamps, 1);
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

bool comm_link::directCommand(const std::string& command, std::string& reply)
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
                for (iter = m_sequenceTable.begin(); iter != m_sequenceTable.end(); iter++) iter->second.setHackHandles(m_activeSitesTaskHandle, m_passFailTaskHandle, m_binningTaskHandle, m_eotTaskHandle, m_doubleContactTaskHandle,m_eowContactTaskHandle);

            } else {
                char errorBuffer[2048] = {'\0'};
                DAQmxGetExtendedErrorInfo(errorBuffer, 2048);
		m_errorStr = std::string(errorBuffer); 
		// std::cout << "ERROR: " << errorBuffer << std::endl; exit(0);
                if (m_activeSitesTaskHandle) {
                    DAQmxClearTask(m_activeSitesTaskHandle);
                    m_activeSitesTaskHandle = 0;
                }
                if (m_eowContactTaskHandle) {
                    DAQmxClearTask(m_eowContactTaskHandle);
                    m_eowContactTaskHandle = 0;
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
        if ((iter = m_sequenceTable.find(reply)) != m_sequenceTable.end()) {
            m_defaultRead = iter->second.getPtr();
        }
    }
    else if (command.compare("SET DEFAULT WRITE") == 0) {
        if ((iter = m_sequenceTable.find(reply)) != m_sequenceTable.end()) {
            m_defaultWrite = iter->second.getPtr();
        }
    }
    else if (command.compare("SET DEFAULT QUERY") == 0) {
        if ((iter = m_sequenceTable.find(reply)) != m_sequenceTable.end()) {
            m_defaultQuery = iter->second.getPtr();
        }
    }
    else return false;

    return true;
}
 
bool comm_link::commsRead(std::string& reply)
{
    if (!m_defaultRead) return false;

    try {
        return m_defaultRead->doSequence(reply);
    } catch (...) {}
    return false;
}



bool comm_link::commsWrite(const std::string& command)
{
    unsigned long loc;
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

bool comm_link::commsQuery(const std::string& command, std::string& reply)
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
