// gem_cellConn.cpp: 
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <process.h>
#include "gem_cell_IF.h"
#include <sys/timeb.h>
#include <time.h>


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////

typedef struct {
	gem_cellConn *gc;
	unsigned int dataID;
	unsigned int eventID;
	bool isAnnotated;
	CDataItem *di;
} eventProcessParams;

//////////////////////////////////////////////////////////////////////
int gem_cellConn::m_internalID = 0;
//////////////////////////////////////////////////////////////////////

using namespace fah;

cnx_signalBack _defaultSignalBack_;

//////////////////////////////////////////////////////////////////////

gem_cellConn::gem_cellConn(gem_cell_IF& thisCell, cnx_signalBack *sb, const uInt2uIntVec& reportLists, const HostCfgItem* hCfg, const HDrv::RepStat &rep) 
	: cgem_cell(thisCell), HDrv(hCfg, rep), 	m_terminalText(MAX_TERMINAL_TEXT+16, '\0')
{
	m_commState = false;
	m_first = true;
	m_terminalTextID = 0;
	m_ErrorText = "";

	char mutID[1024];
	sprintf(mutID, "__CGEM_CNX_CELL_CONN_PROCESS_EVENT_MUTEX__%d__", m_internalID);
    m_processEvent.create(mutID);
	m_activeReportLists.clear();

	m_ReportLists = reportLists;

	if (sb == NULL) m_cnx_signal = &_defaultSignalBack_;
	else m_cnx_signal = sb;

	m_internalID++;

}

//////////////////////////////////////////////////////////////////////

gem_cellConn::~gem_cellConn(void)
{
	return;
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::sms_status(const eSMStat& testStatus)
{
	bool ret = (testStatus == SM_OK);

	// Do other logging here when needed.

	return ret;
}

//////////////////////////////////////////////////////////////////////

void gem_cellConn::onCommState(bool bIsConnected)
{
	m_commState = bIsConnected;
	if (m_commState && m_first) {
		// purge spool and setup reports
		try {
			m_first = false;
			bool sendOK = (_beginthread(doThreadPurgeAndRptSetup, 0, (void*) this) != -1L);
		}
		catch(...) { // Just re-throwing for the moment, will add real handler later
			throw;
		}
	}
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::onSECSMsg(ASMsg& msgRecv, ASMsg& msgSend) throw (FAHErr)
{
	bool bRet = true;

	try {
		unsigned char S = msgRecv.getHeader().S;
		unsigned char F = msgRecv.getHeader().F;
		bool reply = (msgRecv.getHeader().W != 0);

		if (S == 1) {  // Heartbeat, return now
			if (F == 1) {
				// Must set COMACK
				if (reply) msgSend.getData()->SetFirstValue(SEMI_L, NULL, 0);
			}
			else if (F == 13) { // Connect Request Acknowledge
				// Must set COMACK
				if (reply) {
					SECS_BYTE COMMACK = 0;
					msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
					msgSend.getData()->SetNextValue(SEMI_B, &COMMACK, 1);
					msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
					
				}
#ifdef CGEM_1_2_x
                if (!m_bIsConnected) {
					m_bIsConnected = true;
					onCommState(m_bIsConnected);
				}
#endif
			}
		}
		else if ((S == 2) && (F == 17)) { // Send back the time string.
			if (reply) {
				struct timeb curTime;
				ftime(&curTime);
				struct tm* localTime = localtime(&curTime.time);
				char chDate[17];
				sprintf(chDate, "%04d%02d%02d%02d%02d%02d%02d", 
					localTime->tm_year + 1900,
					localTime->tm_mon + 1,
					localTime->tm_mday,
					localTime->tm_hour,
					localTime->tm_min,
					localTime->tm_sec,
					curTime.millitm / 10);

		        msgSend.getData()->SetFirstValue(SEMI_A, &chDate, 16);
			}
		}
		else if ((S == 5) && (F == 1)) { // Alarms, add support later.
			SECS_BYTE ACKC5 = 0;
			if (reply) msgSend.getData()->SetFirstValue(SEMI_B, &ACKC5, 1);
		}
		else if ((S == 6) && (F == 1)) {
			SECS_BYTE ACKC6 = 0;
			if (reply) msgSend.getData()->SetFirstValue(SEMI_B, &ACKC6, 1);
		}
		else if ((S == 6) && ((F == 11) || (F==13))) {
			SECS_U4 dataID;
			SECS_U4 eventID;

			msgRecv.getData()->GetFirstValue(SEMI_L, NULL);
			msgRecv.getData()->GetNextValue(SEMI_U4, &dataID);
			msgRecv.getData()->GetNextValue(SEMI_U4, &eventID);

			eventProcessParams *_evtParams = new eventProcessParams;
			if (_evtParams == NULL)	throw FAHErr("Memory allocation error in onSECSMsg, S6 F11/13");

			_evtParams->gc = this;
			_evtParams->dataID = dataID;
			_evtParams->eventID = eventID;
			_evtParams->isAnnotated = (F == 13 ? true : false);
			_evtParams->di = new CDataItem(*msgRecv.getData());
			_evtParams->di->DeleteFirstDataItems(3);
			
			SECS_BYTE ACKC6 = (_beginthread(doThreadProcessEvent, 0, (void*) _evtParams) != -1L ? 0 : 1);

			if (reply) msgSend.getData()->SetFirstValue(SEMI_B, &ACKC6, 1);
		}
		else if (S == 9) { // Error Stream
			switch (F) {
			case 1  : m_ErrorText = "Unrecognized device type";   break;
			case 3  : m_ErrorText = "Unrecognized stream type";   break;
			case 5  : m_ErrorText = "Unrecognized function type"; break;
			case 7  : m_ErrorText = "Illegal data";               break;
			case 9  : m_ErrorText = "Transaction timer timeout";  break;
			case 11 : m_ErrorText = "Data too long";              break;
			case 13 : m_ErrorText = "Conversation timeout";       break;
			default : m_ErrorText = "Unknown S9 error";
			}
		}
		else if ((S == 10) && (F == 1)) { // Terminal text
			
			msgRecv.getData()->GetFirstValue(SEMI_L, NULL);
			
			msgRecv.getData()->GetNextValue(SEMI_B, &m_terminalTextID);

			if (msgRecv.getData()->GetNextCount() <= MAX_TERMINAL_TEXT) {

				char tBuf[MAX_TERMINAL_TEXT];
				msgRecv.getData()->GetNextValue(SEMI_A, tBuf);
				m_terminalText = tBuf;
				// Must set COMACK
				SECS_BYTE ACKC10 = 0;
				if (reply) msgSend.getData()->SetFirstValue(SEMI_B, &ACKC10, 1);
			}
			else throw FAHErr("Wrong S10F1 received");
		}
		else bRet = false;
	} catch (SECSError::SECS_error& SErr) {
		FAHErr err(SErr.ExDescription());
		throw (err);
		// Should we be setting bRet to false here?
	}

	return bRet;
}


//////////////////////////////////////////////////////////////////////

void gem_cellConn::doThreadPurgeAndRptSetup(PVOID pvParam)
{
	if (pvParam == NULL) _endthread();

	gem_cellConn *gc = (gem_cellConn *)(pvParam);

	try {
		ASMsg msgSend(6, 23, 1, 0), msgReply;

		SECS_U1 purge = 0x01;
		msgSend.getData()->SetFirstValue(SEMI_U1, &purge, 1);


		// I need to check the S9 streams for errors later.
		// These streams are used to give extra info on fails.
		TRACE0("Purging spool\n");
		bool sendOK = gc->sms_status(gc->sendSECSMsg(msgSend, msgReply));

		// Setup event reports now.
		sendOK = gc->doUpdateReportEvents();

		if (sendOK) { // Get the process states now.
			unsigned int pState, cState, ppExec;
			gc->cgem_cell.svVid("GemControlState", cState);
			gc->cgem_cell.svVid("GemProcessState", pState);
			gc->cgem_cell.svVid("GemPPExecName", ppExec);
//			gc->cgem_cell.dvVid("ProgName", ppExec);

			msgSend.setHeader(ASMsg::HDR(1, 3, 1, 0));
			msgSend.getData()->SetFirstValue(SEMI_L, NULL, 3);
			msgSend.getData()->SetNextValue(SEMI_U4, &cState, 1);
			msgSend.getData()->SetNextValue(SEMI_U4, &pState, 1);
			msgSend.getData()->SetNextValue(SEMI_U4, &ppExec, 1);

			sendOK = gc->sms_status(gc->sendSECSMsg(msgSend, msgReply));

			if (sendOK && (3 == msgReply.getData()->GetFirstValue(SEMI_L, NULL) )) { // look into the response now.
				unsigned char vid;
				msgReply.getData()->GetNextValue(SEMI_U1, &vid); // cState is the first:
				gc->cgem_cell.ctrlState(vid);
				msgReply.getData()->GetNextValue(SEMI_U1, &vid); // pState is the second:
				gc->cgem_cell.procState(vid);
				// Now the exec name:
				int len = msgReply.getData()->GetNextCount();
				if (len ) {
					char *szPPExec = new char [len+2];
					memset(szPPExec, 0, len+2);
					if (szPPExec != NULL) {
						msgReply.getData()->GetNextValue(SEMI_A, szPPExec);
						gc->cgem_cell.curPP(szPPExec);
						delete szPPExec;
					}
				}

				gc->m_cnx_signal->OnUpdateInfo();
			}
		}
	}
	catch(...) { // Just ignoring for the moment
	}

	_endthread();
}

//////////////////////////////////////////////////////////////////////

void gem_cellConn::doThreadProcessEvent(PVOID pvParam)
{
	if (pvParam == NULL) _endthread();

	eventProcessParams *ep = (eventProcessParams *)(pvParam);

	ep->gc->m_processEvent.access();

	TRACE2("Processing event (%d) %s\n", ep->eventID, ep->gc->cgem_cell.ceStr(ep->eventID).c_str());

	ep->gc->doProcessEvent(ep->eventID, ep->di, ep->isAnnotated);
	
	ep->gc->m_processEvent.release();
	delete ep->di;
	delete ep;
	_endthread();
}

//////////////////////////////////////////////////////////////////////
// Using the class directly makes some of the lookups easier.

bool gem_cellConn::doProcessEvent(unsigned int ceID, CDataItem *di, bool isAnnotated)
{
	bool bRet = false;

	if      (ceID == cgem_cell.ceVid("GemProcessStateChange")) bRet = updateProcessStateInfo();
	else if (ceID == cgem_cell.ceVid("GemControlStateChange")) bRet = updateStateInfo(); // updateControlStateInfo();
	else if ((ceID == cgem_cell.ceVid("GemControlStateLocal")) || (ceID == cgem_cell.ceVid("GemControlStateRemote"))) {
		//cgem_cell.ctrlState(ceID);
		//bRet = m_cnx_signal->OnUpdateInfo();
		// Going to get the variable, numbers are changing too much
		bRet = updateStateInfo();
	}
	// Need better way to check reports than this hardcoding, this will be implemented later.
	else if (ceID == cgem_cell.ceVid("GemECChanged")) bRet = updateGemEquipmentMonitorVariables();

	if (m_activeReportLists.find(ceID) != m_activeReportLists.end()) bRet = doUpdateReport(ceID, di, isAnnotated);

	return bRet;
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::doUpdateReport(unsigned int ceID, CDataItem *di, bool isAnnotated)
{
	bool bRet = true;
	try {
		int nReports = di->GetFirstValue(SEMI_L, NULL);

		if (nReports < 1) return false;
		// Time to go through the report and create a dispatch.
		StrPairVector repData;

		int i = 0, len = 0;
		unsigned int reportID;
		uInt2uIntVec::iterator repIter;
		uIntVec::iterator iIter;
		for (i = 0; i < nReports; i++) {
			repData.clear();
			if (di->GetNextValue(SEMI_L, NULL) == 2) { // have a valid report pair
				// Get the report ID so we can lookup the ID's being sent
				di->GetNextValue(SEMI_U4, &reportID);
				if (!isAnnotated) { // will put in annotated code later
					if ((repIter = m_ReportLists.find(ceID)) != m_ReportLists.end()) { // found the link
						int s = repIter->second.size();
						if (repIter->second.size() == di->GetNextValue(SEMI_L, NULL)) { // sizes match
							for (iIter = repIter->second.begin(); iIter != repIter->second.end(); iIter++) {
								try {
									const std::string& dvDataType = cgem_cell.dvDataType(*iIter);
								
									if (dvDataType.compare(std::string("A")) == 0) {
								        len = di->GetNextCount();
								        if (len ) {
									        char *szPPExec = new char [len+2];
									        memset(szPPExec, 0, len+2);
   									        if (szPPExec != NULL) {
										        di->GetNextValue(SEMI_A, szPPExec);
										        repData.push_back(StrPair(cgem_cell.dvStr(*iIter), std::string(szPPExec)));
										        delete szPPExec;
											}
										}
									}
									else if (dvDataType.compare(std::string("I2")) == 0) {
										SECS_I2 binVal = 0;
										di->GetNextValue(SEMI_I2, &binVal);
										char binValBuf[128];
										sprintf(binValBuf, "%d", binVal);
								        repData.push_back(StrPair(cgem_cell.dvStr(*iIter), std::string(binValBuf)));
										

									}

								} catch (...) {}

							}
						}
					}
				}
			if (repData.size() > 0) m_cnx_signal->EventReportUpdate(cgem_cell.ceStr(ceID), repData);
			} else bRet = false;
		}

	} catch (...) { bRet = false; }
	return bRet; 
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::doUpdateReportEvents(void)
{
	bool sendOK = true;

	ASMsg msgSend, msgReply;

	bool enable = false;
	SECS_U4 dataID = 0;
	// Report IDs will be added to a map later for easier lookups.
	SECS_U4 reportID = 1;

	// Disable all report updates
	if (sendOK) {
		TRACE0("Disable Event Reports for all CE\n");
		enable = false;
		msgSend.setHeader(ASMsg::HDR(2, 37, 1, 0));
		msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
		msgSend.getData()->SetNextValue(SEMI_BOOL, &enable, 1);
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
		sendOK = sms_status(sendSECSMsg(msgSend, msgReply));
	}

	// Clear all reports
	if (sendOK) {
		TRACE0("Erase all previous Report definitions and links\n");
		m_activeReportLists.clear();

		msgSend.setHeader(ASMsg::HDR(2, 33, 1, 0));
		msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
		msgSend.getData()->SetNextValue(SEMI_U4, &dataID, 1);
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
		sendOK = sms_status(sendSECSMsg(msgSend, msgReply));
	}

	int nReports = m_ReportLists.size();
	// Set all reports
	if (sendOK && (nReports > 0)) {
		TRACE0("Define New Reports of interest\n");

		msgSend.setHeader(ASMsg::HDR(2, 33, 1, 0));
		msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);

		msgSend.getData()->SetNextValue(SEMI_U4, &dataID, 1);

		// Adding reports, binning and handler type etc
		msgSend.getData()->SetNextValue(SEMI_L, NULL, nReports);

		// Add report lists, and add to linking list
		unsigned int i;
		unsigned int vSize = 0, vVal = 0;
		uInt2uIntVec::iterator repIter;
		for (repIter = m_ReportLists.begin(), reportID = 1; repIter !=  m_ReportLists.end(); i++, repIter++, reportID++) {
			m_activeReportLists[repIter->first] = reportID; // link report ID to CEID
			msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
			msgSend.getData()->SetNextValue(SEMI_U4, &reportID, 1);
			uIntVec& v = repIter->second;
			vSize = v.size();
			msgSend.getData()->SetNextValue(SEMI_L, NULL, vSize);
			for (i = 0; i < vSize; i++) {
				vVal = v[i];
				msgSend.getData()->SetNextValue(SEMI_U4, &vVal, 1);
			}
		}

		int iiSiz = m_ReportLists.size();
		int iSiz = m_activeReportLists.size();
	
		sendOK = sms_status(sendSECSMsg(msgSend, msgReply));
	}

	if (sendOK && (m_activeReportLists.size() > 0)) { // Link reports to CE ID's
		TRACE0("Link Reports of interest to CE ID's\n");
		msgSend.setHeader(ASMsg::HDR(2, 35, 1, 0));
		msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);

		msgSend.getData()->SetNextValue(SEMI_U4, &dataID, 1);

		msgSend.getData()->SetNextValue(SEMI_L, NULL, m_activeReportLists.size());

		uInt2uInt::iterator iter;
		unsigned int ui = 0;
		for (iter = m_activeReportLists.begin(); iter !=  m_activeReportLists.end(); iter++) {
			msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
			ui = iter->first; // CE ID
			msgSend.getData()->SetNextValue(SEMI_U4, &ui, 1);
			msgSend.getData()->SetNextValue(SEMI_L, NULL, 1);
			ui = iter->second; // Report ID
			msgSend.getData()->SetNextValue(SEMI_U4, &ui, 1);
		}
		sendOK = sms_status(sendSECSMsg(msgSend, msgReply));
	}

	if (sendOK) { // Enable events again
		TRACE0("Enable Event Reports for all CE\n");
		enable = true;
		msgSend.setHeader(ASMsg::HDR(2, 37, 1, 0));
		msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
		msgSend.getData()->SetNextValue(SEMI_BOOL, &enable, 1);
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
		sendOK = sms_status(sendSECSMsg(msgSend, msgReply));
	}
	return sendOK;
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::updateStateInfo(void)
{
	bool sendOK = false;
	try {
		ASMsg msgSend(1, 3, 1, 0), msgReply;

		unsigned int pState, cState, ppExec;
		cgem_cell.svVid("GemControlState", cState);
		cgem_cell.svVid("GemProcessState", pState);
		cgem_cell.svVid("GemPPExecName", ppExec);

		msgSend.getData()->SetFirstValue(SEMI_L, NULL, 3);
		msgSend.getData()->SetNextValue(SEMI_U4, &cState, 1);
		msgSend.getData()->SetNextValue(SEMI_U4, &pState, 1);
		msgSend.getData()->SetNextValue(SEMI_U4, &ppExec, 1);

		sendOK = sms_status(sendSECSMsg(msgSend, msgReply));

		if (sendOK && (3 == msgReply.getData()->GetFirstValue(SEMI_L, NULL) )) { // look into the response now.
			unsigned char vid;
			msgReply.getData()->GetNextValue(SEMI_U1, &vid); // cState is the first:
			cgem_cell.ctrlState(vid);
			msgReply.getData()->GetNextValue(SEMI_U1, &vid); // pState is the second:
			cgem_cell.procState(vid);
			// Now the exec name:
			int len = msgReply.getData()->GetNextCount();
			if (len ) {
				char *szPPExec = new char [len+2];
				memset(szPPExec, 0, len+2);
				if (szPPExec != NULL) {
					msgReply.getData()->GetNextValue(SEMI_A, szPPExec);
					cgem_cell.curPP(szPPExec);
					delete szPPExec;
				}
			}
		sendOK = m_cnx_signal->OnUpdateInfo();
		}
	}
	catch(...) { // Just ignoring for the moment
		sendOK = false;
	}

	return sendOK;
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::updateProcessStateInfo(void)
{	
	unsigned int pState = 0;
	if (!cgem_cell.svVid("GemProcessState", pState)) return false;

	ASMsg msgSend(1, 3, 1, 0), msgReply;
	
	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
	msgSend.getData()->SetNextValue(SEMI_U4, &pState, 1);

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	if (1 != msgReply.getData()->GetFirstValue(SEMI_L, NULL)) return false;
	unsigned char vid;
	msgReply.getData()->GetNextValue(SEMI_U1, &vid); // pState is the second:
	cgem_cell.procState(vid);
	return m_cnx_signal->OnUpdateInfo();
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::updateControlStateInfo(void)
{	
	unsigned int cState = 0;
	if (!cgem_cell.svVid("GemControlState", cState)) return false;

	ASMsg msgSend(1, 3, 1, 0), msgReply;
	
	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
	msgSend.getData()->SetNextValue(SEMI_U4, &cState, 1);

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	if (1 != msgReply.getData()->GetFirstValue(SEMI_L, NULL)) return false;
	unsigned char vid;
	msgReply.getData()->GetNextValue(SEMI_U1, &vid); // pState is the second:
	cgem_cell.ctrlState(vid);
	return m_cnx_signal->OnUpdateInfo();
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::updatePPExecNameInfo(void)
{	
	unsigned int ppExec = 0;
	if (!cgem_cell.svVid("GemPPExecName", ppExec)) return false;

	ASMsg msgSend(1, 3, 1, 0), msgReply;
	
	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
	msgSend.getData()->SetNextValue(SEMI_U4, &ppExec, 1);

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	if (1 != msgReply.getData()->GetFirstValue(SEMI_L, NULL)) return false;

	int len = msgReply.getData()->GetNextCount();
	if (len ) {
		char *szPPExec = new char [len+2];
		memset(szPPExec, 0, len+2);
		if (szPPExec != NULL) {
			msgReply.getData()->GetNextValue(SEMI_A, szPPExec);
			cgem_cell.curPP(szPPExec);
			delete szPPExec;
		}
	}
	return m_cnx_signal->OnUpdateInfo();
}


bool gem_cellConn::updateGemEquipmentMonitorVariables(void)
{
	const Int2EcParam& varIDs = cgem_cell.getRequestVarIDs();

	if (varIDs.size() < 1) return false;

	ASMsg msgSend(2, 13, 1, 0), msgReply;
	
	msgSend.getData()->SetFirstValue(SEMI_L, NULL, varIDs.size());

	Int2EcParam::const_iterator ecIter;
	unsigned int vid = 0;
	for (ecIter = varIDs.begin(); ecIter != varIDs.end(); ecIter++) {
		vid = ecIter->second->ID();
		msgSend.getData()->SetNextValue(SEMI_U4, &vid, 1);
	}

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	if (varIDs.size() != msgReply.getData()->GetFirstValue(SEMI_L, NULL) ) return false;

	int len = 0;
	for (ecIter = varIDs.begin(); ecIter != varIDs.end(); ecIter++) {
		vid = ecIter->second->ID();
		len = msgReply.getData()->GetNextCount();
		if (len ) {
			char *pszValue = new char [len+2];
			memset(pszValue, 0, len+2);
			if (pszValue != NULL) {
				msgReply.getData()->GetNextValue(SEMI_A, pszValue);
				TRACE2("EC Variable [%s] changed to [%s]\n", ecIter->second->name().c_str(), pszValue);
				cgem_cell.setRequestVarID(vid, std::string(pszValue));
				delete pszValue;
			}
		}
	}
	return m_cnx_signal->NotifyEquipConstantInfo();
}


//////////////////////////////////////////////////////////////////////

bool gem_cellConn::remoteCommand(const std::string &cmd, const StrVector& cmdOptions)
{
	if (cmd.length() < 1) return false; // Dont even try

	ASMsg msgSend(2, 41, 1, 0), msgReply;

	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, cmd.c_str(), cmd.length());

	int nOptions = (cmdOptions.size()/2);
	msgSend.getData()->SetNextValue(SEMI_L, NULL, nOptions);

	int i;
	for (i = 0; i < nOptions; i+=2) {
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
		msgSend.getData()->SetNextValue(SEMI_A, cmdOptions[i].c_str(), cmdOptions[i].length());
		msgSend.getData()->SetNextValue(SEMI_A, cmdOptions[i+1].c_str(), cmdOptions[i+1].length());
	}

	bool ok = sms_status(sendSECSMsg(msgSend, msgReply));
//	if (ok) <get device scheme>

	return ok;
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::selectHandler(const std::string& handlerName, unsigned long numSites, bool equipSetsLot, const std::vector<unsigned long>& activeSites)
{
	if (handlerName.length() < 1) return false; // Dont even try

	ASMsg msgSend(2, 41, 1, 0), msgReply;
	int val = 0;

	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, "SETUP-HANDLER", strlen("SETUP-HANDLER"));

	int nOptions  = 3;
	if (activeSites.size() > 0) nOptions++;
	msgSend.getData()->SetNextValue(SEMI_L, NULL, nOptions);
//	msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);


	if (activeSites.size() > 0) {
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
		msgSend.getData()->SetNextValue(SEMI_A, "ACTIVESITELIST", strlen("ACTIVESITELIST"));
#if 0
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
#else
		msgSend.getData()->SetNextValue(SEMI_L, NULL, activeSites.size());

		for (size_t idx = 0; idx < activeSites.size(); idx++) {
			val = (int) activeSites[idx];

			msgSend.getData()->SetNextValue(SEMI_I4, &val, 1);
		}
#endif
	}

	msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, "ROBOTNAME", strlen("ROBOTNAME"));
	msgSend.getData()->SetNextValue(SEMI_A, handlerName.c_str(), handlerName.length());

	msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, "SITENUM", strlen("SITENUM"));
	val = (int)numSites;
	msgSend.getData()->SetNextValue(SEMI_I4, &val, 1);

	msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, "CATEGORY", strlen("CATEGORY"));
	val = (equipSetsLot ? 1 : 0);
	msgSend.getData()->SetNextValue(SEMI_I4, &val, 1);


	return sms_status(sendSECSMsg(msgSend, msgReply));
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::DownloadPP(const std::string & PPID, const std::string & pBody)
{
	if ((PPID.length() < 1) || (pBody.length() < 1)) return false; // Dont even try

	ASMsg msgSend(7, 3, 1, 0), msgReply;

	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, PPID.c_str(), PPID.length());
	msgSend.getData()->SetNextValue(SEMI_A, pBody.c_str(), pBody.length());

	return m_cnx_signal->OnNotifyProductUpdate(sms_status(sendSECSMsg(msgSend, msgReply)));
}

//////////////////////////////////////////////////////////////////////
bool gem_cellConn::requestProductList(StrVector& productList)
{

	productList.clear();

	ASMsg msgSend(7, 19, 1, 0), msgReply;

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	int ppCount = msgReply.getData()->GetFirstValue(SEMI_L, NULL);

	int i = 0, len = 0;

	for (i = 0; i < ppCount; i++) {
		len = msgReply.getData()->GetNextCount();
		if (len ) {
			char *pszValue = new char [len+2];
			memset(pszValue, 0, len+2);
			if (pszValue != NULL) {
				msgReply.getData()->GetNextValue(SEMI_A, pszValue);
				productList.push_back(std::string(pszValue));
				delete pszValue;
			}
		}
	}


	return (productList.size() > 0 ? true : false);
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::cmdPPSelect(const std::string & product)
{
	if (product.length() < 1) return false; // Dont even try

	StrVector ppOptions;
	ppOptions.clear();

	ppOptions.push_back("PPID");
	ppOptions.push_back(product);

	return remoteCommand("PP-SELECT", ppOptions);
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::setLotInfo(const std::string & lID, const std::string & wID)
{
#ifndef CGEM_1_2_x // Changed the message between releases!

	StrVector ppOptions;
	ppOptions.clear();

	ppOptions.push_back("LOTID");
	ppOptions.push_back(lID);

	if (wID.length() > 0) {
		ppOptions.push_back("WAFERID");
		ppOptions.push_back(wID);
		ppOptions.push_back("WAFCNT");
		ppOptions.push_back("1");
		ppOptions.push_back("MISWAF");
		ppOptions.push_back("");
	}

	return remoteCommand("NEW-LOT", ppOptions);

#else


	ASMsg msgSend(2, 41, 1, 0), msgReply;

	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_A, "NEW-LOT", strlen("NEW-LOT"));

	if ((lID.length() < 1) && (wID.length() < 1)) {
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
	}
	else {  // This can only be sent if the handler type is 2 or 4
		if (wID.length() < 1) msgSend.getData()->SetNextValue(SEMI_L, NULL, 1);
		else msgSend.getData()->SetNextValue(SEMI_L, NULL, 4);
	
		msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
		msgSend.getData()->SetNextValue(SEMI_A, "LOTID", strlen("LOTID"));
		msgSend.getData()->SetNextValue(SEMI_A, lID.c_str(), lID.length());


		if (wID.length() > 0) {
			msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
			msgSend.getData()->SetNextValue(SEMI_A, "WAFERID", strlen("WAFERID"));
			msgSend.getData()->SetNextValue(SEMI_A, wID.c_str(), wID.length());

			msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
			msgSend.getData()->SetNextValue(SEMI_A, "WAFCNT", strlen("WAFCNT"));
			unsigned long val = 1;
			msgSend.getData()->SetNextValue(SEMI_U4, &val, 1);

			msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
			msgSend.getData()->SetNextValue(SEMI_A, "MISWAF", strlen("MISWAF"));
			msgSend.getData()->SetNextValue(SEMI_A, "", strlen(""));
		}
	}


	return sms_status(sendSECSMsg(msgSend, msgReply));

#endif
}

//////////////////////////////////////////////////////////////////////

bool gem_cellConn::setEquipmentConstant(const std::string & eF, const std::string & eV)
{
	unsigned int Vid = 0;

	if (!cgem_cell.ecVid(eF, Vid)) return false;

	ASMsg msgSend(2, 15, 1, 0), msgReply;

	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
	msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_U4, &Vid, 1);
	msgSend.getData()->SetNextValue(SEMI_A, eV.c_str(), eV.length());

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	return true;
}

//////////////////////////////////////////////////////////////////////
#if 0 // will add this later
bool gem_cellConn::setEquipmentConstants(Str2Str& ecToSet)
{
	unsigned int Vid = 0;

	if (!cgem_cell.ecVid(eF, Vid)) return false;

	ASMsg msgSend(2, 15, 1, 0), msgReply;

	msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
	msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
	msgSend.getData()->SetNextValue(SEMI_U4, &Vid, 1);
	msgSend.getData()->SetNextValue(SEMI_A, eV.c_str(), eV.length());

	if (!sms_status(sendSECSMsg(msgSend, msgReply))) return false;

	return m_cnx_signal->NotifyEquipConstantInfo();
}
#endif
