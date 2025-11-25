// gemHost.cpp: implementation of the CGemHost class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
//#include <process.h>
#include "gem_cell_IF.h"
#include <algorithm>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

simpleMutex			m_logger("__CGEM_CELL_IF_LOGGER_MUTEX__");



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

void gem_cell_IF::common_init(void)
{

	m_hCfg = NULL;
	m_Equipment = NULL;

	m_ReportStatus.m_bSMLReport  = true;
	m_ReportStatus.m_bSECSReport = true;
	m_ReportStatus.m_bDiagReport = true;

}

gem_cell_IF::gem_cell_IF(void)
{
	common_init();
}

///////////////////////////////////////////////////////////////////////////////////////

gem_cell_IF::~gem_cell_IF()
{
	breakConnection();
}


///////////////////////////////////////////////////////////////////////////////////////

bool gem_cell_IF::makeConnection(cnx_signalBack *sb)
{

	if (m_Equipment != NULL) {
		if (!breakConnection()) return false;
	}


// #ifndef CGEM_1_2_x
#if 1
	char xmlTemplate[] = "<HostData \
		EqDeviceID = \"%d\" \
		EqNetAddress = \"%s\" \
		EqNetPort = \"%d\" \
		MsgBufferSize = \"%d\" \
		MsgBuffersCount = \"%d\" \
		T3 = \"%d\" \
		T5 = \"%d\" \
		T6 = \"%d\" \
		CA = \"%d\">\
		</HostData>";

#else

	char xmlTemplate[] = "<HostData \
		EqDeviceID = \"%d\" \
		EqNetAddress = \"%s\" \
		EqNetPort = \"%d\" \
		MsgBufferSize = \"%d\" \
		MsgBuffersCount = \"%d\" \
		T3 = \"%d\" \
		T5 = \"%d\" \
		T6 = \"%d\" \
		CA = \"%d\">\
        ProcessStateVID         = \"1005\" \
        ProcessStateChangeCEID  = \"13\" \
        ProcessStates           = \"0:PowerOff, \
                                   1:WORKSTATION_READY, \
                                   2:INIT, \
                                   3:IDLE, \
                                   4:IDLE_WITH_ALARMS, \
                                   5:SETTING_UP, \
                                   6:READY, \
                                   7:WORKING, \
                                   8:PAUSING, \
                                   9:PAUSED, \
                                   10:CHECKING, \
                                   11:ALARM_PAUSED, \
                                   12:ABORTING, \
                                   13:STOPPING, \
                                   14:END_OF_TEST\" \
        ControlStateVID         = \"1008\" \
        ControlStateLocalCEID   = \"3\" \
        ControlStateRemoteCEID  = \"4\" \
        ECChangedCEID           = \"100\" \
        PPExecNameVID           = \"1007\" \
        PPChangeCEID            = \"200\" \
        UploadedPPFolder        = \"hostPPdir\" \
        PurgeSpool              = \"0\" \
		</HostData>";

#endif
	
	int xmlBufSize = 2*strlen(xmlTemplate);

	char *xmlBuffer = new char [xmlBufSize];
	if (!xmlBuffer) return false;

	sprintf(xmlBuffer, xmlTemplate,
		deviceID(),
		hostIP().c_str(),
		netPort(),
		msgBufferSize(),
		msgBuffersCount(),
		T3(),
		T5(),
		T6(),
		CA()
		);


	// do xml stuff
	LIBXML_TEST_VERSION
	
	xmlDocPtr doc;
	xmlNodePtr cur;
	
	
	xmlLineNumbersDefault(1);
	doc = xmlParseMemory(xmlBuffer, xmlBufSize);

	
	if (doc == NULL ) 
	{
		delete [] xmlBuffer;
		return false;
	}

	if ((cur = xmlDocGetRootElement(doc)) == NULL) {
		xmlFreeDoc(doc);
		delete [] xmlBuffer;
		return false;
	}

	if (xmlStrcmp(cur->name, (const xmlChar *) "HostData")) {
		xmlFreeDoc(doc);
		delete [] xmlBuffer;
		return false;
	}

	if (m_hCfg != NULL) {
		if (!breakConnection()) {
			xmlFreeDoc(doc);
			delete [] xmlBuffer;
			return false;
		}
	}

	if ((m_hCfg = new fah::HostCfgItem(cur)) == NULL) {
		xmlFreeDoc(doc);
		delete [] xmlBuffer;
		return false;
	}

	xmlFreeDoc(doc);
	delete [] xmlBuffer;


	// Build the report lists that we want from the equipment.
	uInt2uIntVec rl;
	rl.clear();
	unsigned int dvVal, ceVal;
	uIntVec biVec, rVec;
	biVec.clear();
	rVec.clear();

	if (dvVid("NextSerialNumber", dvVal)) biVec.push_back(dvVal);
	if (dvVid("Yield", dvVal))            biVec.push_back(dvVal);
	if (dvVid("BinNumberInt", dvVal)) {
		biVec.push_back(dvVal);
	    if (dvVid("SiteNumber", dvVal))        biVec.push_back(dvVal);
	    if (dvVid("XCoord", dvVal))        biVec.push_back(dvVal);
	    if (dvVid("YCoord", dvVal))        biVec.push_back(dvVal);
	} else if (dvVid("BinNumber", dvVal))        biVec.push_back(dvVal);

	std::sort(biVec.begin(), biVec.end()); // Must sort as cgem will send in sorted vid order

	if ((biVec.size() > 0) && (ceVid("BinInfoAvailable", ceVal))) rl[ceVal] = biVec;

	if (dvVid("RobotName", dvVal))        rVec.push_back(dvVal);
	if (dvVid("DeviceScheme", dvVal))     rVec.push_back(dvVal);

	std::sort(rVec.begin(), rVec.end()); // Must sort as cgem will send in sorted vid order

	if ((rVec.size() > 0) && (ceVid("RobotDeviceSet", ceVal)))   rl[ceVal] = rVec;



	// Now Start the cgem connection.
	if ((m_Equipment = new gem_cellConn(*this, sb, rl, m_hCfg, m_ReportStatus)) == NULL) return false;

	return true;
}
///////////////////////////////////////////////////////////////////////////////////////

bool gem_cell_IF::breakConnection(void)
{
	if (m_Equipment != NULL) {
		delete m_Equipment;
		m_Equipment = NULL;
	}

	if (m_hCfg != NULL) {
		delete m_hCfg;
		m_hCfg = NULL;
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////////////


bool gem_cell_IF::AddToLog(const std::string & logStr)
{

	TRACE1("Log: %s\n", logStr.c_str());

#ifdef _DEBUG

	m_logger.access();
	static bool first = true;

	FILE *fp = fopen("C:\\cgem_cnx.log", "a+");
	if (!fp) {
	    m_logger.release();
		return false;
	}

	if (first) {
		fprintf(fp, "----------------- Starting new run -----------------\n");
		first = false;
	}
	fprintf(fp, "%s\n", logStr.c_str());
	fclose(fp);
	m_logger.release();

#endif
	
	return true;
}




///////////////////////////////////////////////////////////////////////////////////////

