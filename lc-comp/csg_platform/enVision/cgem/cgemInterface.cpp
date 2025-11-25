#include "cgem.h"
#include "cgemInitializer.h"
#include "cgemCmdProcessor.h"
#include "cgemInterface.h"
#include "mtplib/evx_flow_entry_point.h"
#include "include/cmds.h"
#include <dlfcn.h>
#include <sys/types.h>
#include <sys/stat.h>


#define PROCESS_ALL_RESULTS_FROM_STDF true

CcgemInterface* CcgemInterface::m_pThis (NULL);

//////////////////////////////////////////////////
// Hack debugOut for the moment.
//
std::ostream& debugOut(const std::string& text, bool endl = false);

std::ostream& debugOut(const std::string& text, bool eos) {
	std::cout << text;
	if (eos) std::cout << std::endl;
	return std::cout;
}

void CcgemInterface::commonInit()
{
        m_tester = NULL;
        cgemASSERT(m_pThis == NULL);  // should be singleton
        m_pThis = this;
	m_testerRestart = false;
        
        // m_tsem122_thread.setCallback(this);

        m_str2flow["EVOF_ON_START"] = EVOF_ON_START;
        m_str2flow["EVOF_ON_RESTART"] = EVOF_ON_RESTART;
        m_str2flow["EVOF_ON_LOAD"] = EVOF_ON_LOAD;
        m_str2flow["EVOF_ON_UNLOAD"] = EVOF_ON_UNLOAD;       
        m_str2flow["EVOF_ON_RESET"] = EVOF_ON_RESET;        
        m_str2flow["EVOF_ON_RUNTIME_ERROR"] = EVOF_ON_RUNTIME_ERROR;
        m_str2flow["EVOF_ON_HALT"] = EVOF_ON_HALT;         
        m_str2flow["EVOF_ON_FAULT"] = EVOF_ON_FAULT;        
        m_str2flow["EVOF_ON_POWERDOWN"] = EVOF_ON_POWERDOWN;    
        m_str2flow["EVOF_ON_BEGIN_LOT"] = EVOF_ON_BEGIN_LOT;   
        m_str2flow["EVOF_ON_END_LOT"] = EVOF_ON_END_LOT;      
        m_str2flow["EVOF_ON_DEBUG"] = EVOF_ON_DEBUG;     
        m_str2flow["EVOF_ON_GPIB_SRQ"] = EVOF_ON_GPIB_SRQ;    
        m_str2flow["EVOF_ON_INIT_FLOW"] = EVOF_ON_INIT_FLOW;   
        m_str2flow["EVOF_ON_AFTER_BIN"] = EVOF_ON_AFTER_BIN;  
        m_str2flow["EVOF_START_OF_WAFER"] = EVOF_START_OF_WAFER; 
        m_str2flow["EVOF_END_OF_WAFER"] = EVOF_END_OF_WAFER;    
        m_str2flow["EVOF_BIN_OVERFLOW"] = EVOF_BIN_OVERFLOW ;   
        m_str2flow["EVOF_SUSPEND"] = EVOF_SUSPEND;         
        m_str2flow["EVOF_RESUME"] = EVOF_RESUME;        
        m_str2flow["EVOF_USR_CAL"] = EVOF_USR_CAL;       
        m_str2flow["EVOF_USR_DEF_0"] = EVOF_USR_DEF_0;      
        m_str2flow["EVOF_USR_DEF_1"] = EVOF_USR_DEF_1;     
        m_str2flow["EVOF_USR_DEF_2"] = EVOF_USR_DEF_2;    
        m_str2flow["EVOF_USR_DEF_3"] = EVOF_USR_DEF_3;   
        m_str2flow["EVOF_USR_DEF_4"] = EVOF_USR_DEF_4;  
        m_str2flow["EVOF_USR_DEF_5"] = EVOF_USR_DEF_5; 
        m_str2flow["EVOF_USR_DEF_6"] = EVOF_USR_DEF_6;
        m_str2flow["EVOF_USR_DEF_7"] = EVOF_USR_DEF_7;
        m_str2flow["EVOF_USR_DEF_8"] = EVOF_USR_DEF_8;
        m_str2flow["EVOF_USR_DEF_9"] = EVOF_USR_DEF_9;
}

void CcgemInterface::dlogChange(const EVX_DLOG_STATE state)
{
   // std::cout << "CcgemInterface::dlogChange" << std::endl;
}

void CcgemInterface::expressionChange(const char *expr_obj_name)
{
    // std::cout << "CcgemInterface::expressionChange" << std::endl;
}

void CcgemInterface::expressionChange(const char *expr_obj_name, const char *expr_name,
                              const char *expr_value, int site)
{
    // std::cout << "CcgemInterface::expressionChange" << std::endl;
}

void CcgemInterface::objectChange(const XClientMessageEvent xmsg)
{
    // std::cout << "CcgemInterface::objectChange" << std::endl;
}

void CcgemInterface::selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList)
{
    CacheSelectedSites(overallMaxSite, moduleSelectedSitesList);
}

void CcgemInterface::programChange(const EVX_PROGRAM_STATE state, const char *text_msg)
{
//    std::cout << "CcgemInterface::programChange (state = " << state 
//              << ", Message = \"" << text_msg << "\")" << std::endl;

        cgemASSERT(cgemCommandProcessor::GetInstancePtr());

    switch(state)
    {
        case EVX_PROGRAM_LOADING:     //cgemCommandProcessor::GetInstancePtr()->PP_SELECT_before(text_msg);
	                                  cgemCommandProcessor::GetInstancePtr()->validateLoading("");
                                      break;

        case EVX_PROGRAM_LOADED:     
                                      updateBinIDs();
                                      m_tsem122.start(this);
                                      cgemCommandProcessor::GetInstancePtr()->EvtPP_SELECT_Done(text_msg);
				      CacheSelectedSites(); // After the program loaded get the selected sites
                                      break;

        case EVX_PROGRAM_START:       m_tsemData.startEvent(false, false, true);
				      // tell tsem we initialized EVX_PRGORAM_START
				      m_tsemData.inTest(true);
                                      //if(cgemCommandProcessor::PENDING_DIE_TEST == cgemCommandProcessor::GetInstancePtr()->getPendingExec())
                                      //{
                                      //    cgemCommandProcessor::GetInstancePtr()->EvtDieTest_Start(); //text_msg);
                                      //}
                                      // The 'if' above has been moved into cgemCommandProcessor::EvtDieTest_Start();
                                      cgemCommandProcessor::GetInstancePtr()->EvtDieTest_Start();
                                      break;

        case EVX_PROGRAM_RUNNING:     // ???
                                      break;

        case EVX_PROGRAM_UNLOADING:   cgemCommandProcessor::GetInstancePtr()->EvtStopping();
                                      break;

        case EVX_PROGRAM_UNLOADED:    CGSNWaitObject::GetInstance().ExitNotificationEarly();
                                      m_tsem122.stop();
	                              cgemCommandProcessor::GetInstancePtr()->EvtSTOP_Done();
                                      break;

        case EVX_PROGRAM_RESET:       // cgemCommandProcessor::EvtRESET() currently does nothing.
                                      // Please check if this is correcct in OnLine-Local mode! (aararaty)
                                      cgemCommandProcessor::GetInstancePtr()->EvtRESET();
                                      cgemCommandProcessor::GetInstancePtr()->CheckAlarmClearCondition(2);
                                      break;

        case EVX_PROGRAM_RESET_DONE:  cgemCommandProcessor::GetInstancePtr()->EvtRESET_Done();
                                      cgemCommandProcessor::GetInstancePtr()->CheckAlarmClearCondition(3);
                                      break;


//        case EVX_PROGRAM_READY:       cgemCommandProcessor::GetInstancePtr()->OnStart_Ready(text_msg, true);
//                                      break;
          default:
              break;
    }
    
    // tell the other threads we got the notification.
    CGSNWaitObject::GetInstance().sendNotificationComplete(EVX_PROGRAM_CHANGE, state);
    
}


void CcgemInterface::modVarChange(const int id, char *value)
{
//    std::cout << "CcgemInterface::modVarChange" << std::endl;
}


void CcgemInterface::programRunDone(const int array_size,
                            int site[],
                            int serial[],
                            int swbin[],
                            int hwbin[],
                            int pass[],
                            LWORD dsp_status
                            )
{
    // Let tsem know we are done testing.
    m_tsemData.inTest(false);

#if 0 // Moved this to the stdf tsem stream for processing
    if(cgemCommandProcessor::PENDING_DIE_TEST == cgemCommandProcessor::GetInstancePtr()->getPendingExec())
    {
        cgemCommandProcessor::GetInstancePtr()->OnDieTest_Done();
    }
    else if(cgemCommandProcessor::GetInstancePtr()->IsSingleStartInProgress())
    {
        cgemCommandProcessor::GetInstancePtr()->OnSINGLE_START_Done("", true);
    }
#endif
    cgemCommandProcessor::GetInstancePtr()->CheckAlarmClearCondition(1);

/*
    int nSitesSelected = 0;
    for(int i = 1;   i < array_size;   i++)
    {
        if(site[i])
        {
            ++nSitesSelected;
        }
    }

    m_tsemData.setSelectedSitesNumber(nSitesSelected);
*/
    m_tsemData.endEvent(false, false, true);
//    m_tsemData.InitDutResultsGemVariables();


    if (!PROCESS_ALL_RESULTS_FROM_STDF) {
        for(int i = 1;   i < array_size;   i++)
        {
            if (site[i]) {
                m_tsemData.setBinning(i, serial[i], hwbin[i], swbin[i], (0 != pass[i]));
            }
        }
    }
}


void CcgemInterface::restartTester(void)
{
    // std::cout << "CcgemInterface::restartTester" << std::endl;
    m_testerRestart = true;
    cgemCommandProcessor::GetInstancePtr()->EvtRestartTesterStart(false);
}

void CcgemInterface::evtcDisconnected(void)
{
    // std::cout << "CcgemInterface::evtcDisconnected" << std::endl;
}

void CcgemInterface::evtcConnected(void)
{
    // std::cout << "CcgemInterface::evtcConnected" << std::endl;
}

void CcgemInterface::streamChange(void)
{
    // std::cout << "CcgemInterface::streamChange" << std::endl;
}

void CcgemInterface::tcBooting(void)
{
    // std::cout << "CcgemInterface::tcBooting" << std::endl;

}

void CcgemInterface::testerReady(void)
{
    // std::cout << "CcgemInterface::testerReady" << std::endl;
    cgemCommandProcessor::GetInstancePtr()->initTesterState();
}

void CcgemInterface::gemRunning(void)
{
    // std::cout << "CcgemInterface::gemRunning" << std::endl;
}

void CcgemInterface::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                         const signed int time_occurred, const char *description)
{
    cgemCommandProcessor::GetInstancePtr()->AlarmStateChange(alarm_state, alarm_type);
}

void CcgemInterface::testerStateChange(const EVX_TESTER_STATE tester_state)
{
    // std::cout << "CcgemInterface::testerStateChange" << std::endl;

    switch(tester_state)
    {
        case EVX_TESTER_PAUSED:           cgemCommandProcessor::GetInstancePtr()->EvtPause(true);
                                          break; 

        case EVX_TESTER_RESUMED:          cgemCommandProcessor::GetInstancePtr()->EvtPause(false);
                                          break;

        case EVX_TESTER_POLLING_STARTED:  cgemCommandProcessor::GetInstancePtr()->EvtRobotStateChange(cgemCommandProcessor::RS_STARTED);
                                          break;

        case EVX_TESTER_POLLING_STOPPED:  cgemCommandProcessor::GetInstancePtr()->EvtRobotStateChange(cgemCommandProcessor::RS_STOPPED);
                                        break; 

        default: ;
    }
}

void CcgemInterface::waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
{
    // std::cout << "CcgemInterface::waferChange" << std::endl;
    if (EVX_WAFER_START == wafer_state)
    {
        m_tsemData.startEvent(false, true, false);
        if (cgemCommandProcessor::GetInstancePtr())
        {
            cgemCommandProcessor::GetInstancePtr()->EvtWaferStart();
        }
    }
    else if(EVX_WAFER_END == wafer_state)
    {
        m_tsemData.endEvent(false, true, false);
        if (cgemCommandProcessor::GetInstancePtr())
        {
            cgemCommandProcessor::GetInstancePtr()->EvtWaferEnd();
        }
    }
}


void CcgemInterface::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
    // std::cout << "CcgemInterface::lotChange ( state = " << lot_state
    //          << ", Lot ID = \"" << lot_id << "\")" << std::endl;

        cgemASSERT(cgemCommandProcessor::GetInstancePtr());
    if (NULL == cgemCommandProcessor::GetInstancePtr()) return;

    if (EVX_LOT_START == lot_state)    m_tsemData.startEvent(true, false, false);
    else if (EVX_LOT_END == lot_state) m_tsemData.endEvent(true, false, false);

    cgemCommandProcessor::GetInstancePtr()->EvtLotChange((EVX_LOT_START == lot_state ? true : false), (lot_id ? lot_id : ""));
// letting cmdProcessor make the gem decisions, this is the interface layer
#if 0
    switch(lot_state)
    {
        case EVX_LOT_START: 
                             m_tsemData.startEvent(true, false, false);
                             if(cgemCommandProcessor::PENDING_LOT_TEST == cgemCommandProcessor::GetInstancePtr()->getPendingExec())
                                      {
                                          cgemCommandProcessor::GetInstancePtr()->OnLotStart(lot_id);
                                      }
                                      break;

        case EVX_LOT_END:             
                             m_tsemData.endEvent(true, false, false);
                             if(cgemCommandProcessor::PENDING_LOT_TEST == cgemCommandProcessor::GetInstancePtr()->getPendingExec())
                                      {
                                          cgemCommandProcessor::GetInstancePtr()->OnLotTest_Ready(true);
                                      }
                                      break;

        default:          ;cgemASSERT(false);
    }
#endif
}

void CcgemInterface::datalogChange(const EVX_DATALOG_STATE state, const char *datalogType, const char *identifier, const char *interim)
{
    if ((EVX_DATALOG_OPEN == state) && (strcmp(datalogType, "STDF") == 0))
	cgemCommandProcessor::GetInstancePtr()->EvtStdfCreated(identifier, interim);
    else if ((EVX_DATALOG_CLOSE == state) && (strcmp(datalogType, "STDF") == 0))
	cgemCommandProcessor::GetInstancePtr()->EvtStdfClosed(identifier, interim);
}

void CcgemInterface::EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg)
{
    // std::cout << "CcgemInterface::EvxioMessage" << std::endl;
}


//////////////////////// Server Interface, allows other evxa clients access
//
//

bool CcgemInterface::processEvxaCommand(SOCK_IPC *socketId)
{
//#ifdef HAVE_CGEM_ENVISION

    CevxaSocketComms l_comms(socketId);
    int status = EVX_GEM_GOOD;

    if (!l_comms.processHeader()) return false;

	bool ok = true;

	switch (l_comms.header().cmd) {
	case CMD_CGEM_GET_STATUS:
		{
			l_comms.readHandshake(true);
                        if (!activeTester()) status = EVX_GEM_BADTESTER;
                        // The Following conditions do not do much here,
                        // if we got here, then there is not an IPC error,
                        // need to check on API errors.
                        // How to test for these conditions?
                        // else if () {status = EVX_GEM_IPCERROR; }
                        // else if () {status = EVX_GEM_APIERROR; }
                        // else if () {status = EVX_GEM_NOCONNECT; }
			l_comms.writeInt(status, true);
		}
		break;
	   case CMD_CGEM_GET_RECIPE_LIST:
                   {
		       l_comms.readHandshake(true);
		       std::list<std::string> l_recipeList;
                       cgemCommandProcessor::GetInstancePtr()->getPPList(l_recipeList);
		       size_t nEquip = l_recipeList.size();
		       ok = l_comms.writeInt((int)nEquip);
		       if (ok) {
			   if (nEquip) {
                              std::list<std::string>::iterator iter;
			      for (iter = l_recipeList.begin(); iter != l_recipeList.end(); iter++) {
			   	l_comms.writeStr(*iter);
			      }
                           }
		       }
		       l_comms.writeInt(status, true);
		   }

		   break;
	   case CMD_CGEM_UPLOAD_RECIPE:
		   {
			   std::string recipe("");
			   if (ok)	ok = l_comms.readStr(recipe, true);
			   l_comms.writeInt((ok ? STS_OK : STS_ERROR), true);
			   if (ok)	try {
                                 ok = cgemCommandProcessor::GetInstancePtr()->uploadPPToHost(recipe);
			   }
			   catch (...) {
				   ok = false;
			   }
		       l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_DOWNLOAD_RECIPE:
		   {
			   std::string recipe("");
			   if (ok)	ok = l_comms.readStr(recipe, true);
			   l_comms.writeInt((ok ? STS_OK : STS_ERROR), true);
			   if (ok)	try {
                                 ok = cgemCommandProcessor::GetInstancePtr()->downloadPPFromHost(recipe);
			   }
			   catch (...) {
				   ok = false;
			   }
		       l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_CREATE_RECIPE:
	   case CMD_CGEM_CLOSE_RECIPE:
		   {
			std::string ppId("");
			std::string ppBody("");
			if (ok)	ok = l_comms.readStr(ppId);
			if (ok)	ok = l_comms.readStr(ppBody, true);
			if (ok)	
                try 
                {
                    if (l_comms.header().cmd == CMD_CGEM_CREATE_RECIPE)
                    {
                       ok = cgemCommandProcessor::GetInstancePtr()->addPP(ppId, ppBody);
                    }
                    else
                    {
                        ok = cgemCommandProcessor::GetInstancePtr()->editPP(ppId, ppBody);
                    }
			    }
			    catch (...) 
                { 
                    ok = false; 
                }
            if (!ok) 
                status = EVX_GEM_APIERROR;
            l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_DELETE_RECIPE:
		   {
			   std::string recipe("");
			   if (ok)	ok = l_comms.readStr(recipe, true);
			   if (ok)	try {
                               if (recipe.length()) ok = cgemCommandProcessor::GetInstancePtr()->removePP(recipe);
                               else ok = false;
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_LOAD_RECIPE:
		   {
			   debugOut("CMD_CGEM_LOAD_RECIPE", true);
			   std::string recipe("");
			   if (ok)	ok = l_comms.readStr(recipe, true);
			   if (ok)	try {
                               if (recipe.length()) ok = cgemCommandProcessor::GetInstancePtr()->selectPP(recipe);
                               else ok = false;
			   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_SELECT_RECIPE:
		   {
			   debugOut("CMD_CGEM_SELECT_RECIPE", true);
			   std::string ppId("");
			   std::string ppBody("");
			   if (ok)	ok = l_comms.readStr(ppId);
			   if (ok)	ok = l_comms.readStr(ppBody, true);
			   if (ok)	try {
					   debugOut("    Call Select Recipe Function: ", true);
					   debugOut("        PPID  : ") << ppId << std::endl;
					   debugOut("        PPBODY: ") << ppBody << std::endl;
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_OPEN_RECIPE:
		   {
			   std::string recipe("");
			   if (ok)	ok = l_comms.readStr(recipe, true);
                           
                           std::string l_ppBody("");
			   if (ok) {
                             try { cgemCommandProcessor::GetInstancePtr()->getPPBody(recipe, l_ppBody); }
			     catch (...) { ok = false; }
                           }
                           
			   l_comms.writeStr(l_ppBody);
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_GET_LINK_STATE:
		   {
			   l_comms.readHandshake(true);
			   int linkState = EVX_linkNoConnect;
			   if (ok)	try {
                               linkState = cgemCommandProcessor::GetInstancePtr()->getLinkState();
				   }
			   catch (...) {
				   ok = false;
			   }
			   l_comms.writeInt(linkState, true);
		   }
		   break;
	   case CMD_CGEM_GET_DEFAULT_LINK_STATE:
		   {
			   l_comms.readHandshake(true);
			   int linkState = EVX_linkNoConnect;
			   if (ok)	try {
                               linkState = cgemCommandProcessor::GetInstancePtr()->getInitLinkState();
				   }
			   catch (...) {
				   ok = false;
			   }
			   l_comms.writeInt(linkState, true);
		   }
		   break;
	   case CMD_CGEM_GET_CONTROL_STATE:
		   {
                           l_comms.readHandshake(true);
                           int controlState = EVX_controlNoConnect;
                           if (ok) {
                             try {
                               controlState = cgemCommandProcessor::GetInstancePtr()->getControlState();
                             }
                             catch (...) { ok = false; }
                           }
                           l_comms.writeInt(controlState, true);

		   }
		   break;
	   case CMD_CGEM_GET_DEFAULT_CONTROL_STATE:
		   {
			   l_comms.readHandshake(true);
			   int controlState = EVX_controlNoConnect;
			   if (ok)	try {
                               controlState = cgemCommandProcessor::GetInstancePtr()->getInitControlState();
				   }
			   catch (...) {
				   ok = false;
			   }
			   l_comms.writeInt(controlState, true);
		   }
		   break;
	   case CMD_CGEM_GET_SPOOL_STATE:
		   {
			   l_comms.readHandshake(true);
			   int spoolState = EVX_spoolNoConnect;
			   if (ok)	try {
                               spoolState = cgemCommandProcessor::GetInstancePtr()->getSpoolState();
				   }
			   catch (...) {
				   ok = false;
			   }
			   l_comms.writeInt(spoolState, true);
		   }
		   break;
	   case CMD_CGEM_SET_LINK_STATE:
		   {
			   bool linkState = false;

			   ok = l_comms.readBool(linkState, true);
			   if (ok)	try {
                               ok = cgemCommandProcessor::GetInstancePtr()->setLinkState((linkState ? EVX_communicating : EVX_notCommunicating));
                               
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_SET_DEFAULT_LINK_STATE:
		   {
			   int linkState = EVX_linkNoConnect;

			   ok = l_comms.readInt(linkState, true);
			   if (ok)	try {
                               ok = cgemCommandProcessor::GetInstancePtr()->setInitLinkState((linkState ? EVX_communicating : EVX_notCommunicating));
			   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_SET_CONTROL_STATE:
		   {
			   int controlState = EVX_controlNoConnect;

			   ok = l_comms.readInt(controlState, true);
			   l_comms.writeInt((ok ? STS_OK : STS_ERROR), true);
			   if (ok)	try {
#if 0
                               if (EVX_online == controlState) controlState = EVX_attemptOnline;
                               else if (EVX_offline == controlState) controlState = EVX_equipOffline;
#endif
                               ok = cgemCommandProcessor::GetInstancePtr()->setControlState(controlState);
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
#if 0
	   case CMD_CGEM_SET_CONTROL_SUB_STATE:
		   {
			   long controlSubState = EVX_controlDisabled;

			   ok = l_comms.readLong(controlSubState, true);
			   if (ok)	try {
                               if (EVX_Sub_onlineLocal == controlSubState) controlSubState = EVX_onlineLocal; // Just switch over to Control states.
                               else if (EVX_Sub_onlineRemote == controlSubState) controlSubState = EVX_onlineRemote; // Just switch over to Control states.
                               // ok = cgemCommandProcessor::GetInstancePtr()->setControlSubState(controlSubState);
                               ok = cgemCommandProcessor::GetInstancePtr()->setControlState(controlSubState);
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeLong(status, true);
		   }
		   break;
#endif
	   case CMD_CGEM_SET_DEFAULT_CONTROL_STATE:
		   {
			   int controlState = EVX_controlNoConnect;

			   ok = l_comms.readInt(controlState, true);
			   if (ok)	try {
                               ok = cgemCommandProcessor::GetInstancePtr()->setInitControlState(controlState);
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_MSG_TO_HOST:
		   {
			   std::string msg("");
			   if (ok)	ok = l_comms.readStr(msg, true);
			   if (ok)	try {
                               ok = cgemCommandProcessor::GetInstancePtr()->sendTextToHost(msg);
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   case CMD_CGEM_ACK_MSG_RECEIVED:
		   {
			   l_comms.readHandshake(true);
			   if (ok)	try {
                               ok = cgemCommandProcessor::GetInstancePtr()->sendTermTextMsgAck();
				   }
			   catch (...) {
				   ok = false;
			   }
                        if (!ok) status = EVX_GEM_APIERROR;
		        l_comms.writeInt(status, true);
		   }
		   break;
	   default:
		   l_comms.readHandshake(false);
	}
//#endif
	return true;
}


bool CcgemInterface::getFlow(const char* pszFLOW, evo_flow_entry_point& l_evoFlow)
{
    std::map<std::string, evo_flow_entry_point>::iterator flowIter = m_str2flow.find(pszFLOW);
    if(m_str2flow.end() == flowIter) return false;

    l_evoFlow = flowIter->second;
    return true;
}

bool CcgemInterface::startServerServices(const std::string& testerName)
{
#ifdef HAVE_CGEM_ENVISION
    serverName(testerName);
    pwrupService(eCGem);
    startServer();
#endif
    return true;
}


bool CcgemInterface::connectToTester(const std::string& testerName, int headNumber, bool start) {
   shutdownTester(); // Be on the safe side.
#if 0
//#ifdef HAVE_CGEM_ENVISION
   serverName(testerName);
   pwrupService(eCGem);
   startServer();
//#endif
#endif
   bool ok = false;
   { // Scoping for sem lock.

       CSemLock l(m_testerAccess, 5000);
       ok = l.locked();
       if (ok) ok = (NULL != (m_tester = new evxaTester::CevxaTester(testerName, headNumber)));
       if (ok) ok = m_tester->onChange(evxaTester::ConChangeAPI::getPtr());
       if (ok) {
	   writeToCgemLog("connectToTester calling connect start=%d\n", start);
	   ok = m_tester->connect(start, "-ngem"); // gem already running, we are it.
       }
//#ifdef HAVE_CGEM_ENVISION
//#endif
    }
    if (ok)  {
        cgemCommandProcessor::GetInstancePtr()->initTesterState();
	writeToCgemLog("connectToTester notifyGemRunning\n");
	m_tester->progCtrl()->clearStatus();
        m_tester->progCtrl()->notifyGemRunning();
    }

    if (ok) {
	writeToCgemLog("connectToTester isProgramLoaded\n");
	if (m_tester->progCtrl()->isProgramLoaded()) {
	    writeToCgemLog("connectToTester isProgramLoaded TRUE\n");
	    updateBinIDs();
	    m_tsem122.start(this);
	}
	else {
	    writeToCgemLog("connectToTester isProgramLoaded FALSE\n");
	}
    }
    else {
	writeToCgemLog("connectToTester NOT OK\n");
    }

    // Find out the type for of "Set 1" variables of (see .h file)
    
    int val = 0;
    m_tsemData.initSet1Type((cgemCommandProcessor::GetInstancePtr()->getVariable("GemSet1VarTypes", val)   &&   val == 1));
    

    return ok;
}

bool CcgemInterface::isTesterRestart()
{
    return m_testerRestart;
}

bool CcgemInterface::isServerReady(const std::string &testerName)
{
    bool result = false;
    std::string cgem_port("/opt/ltx/testers/");
    cgem_port.append(testerName);
    cgem_port.append("/ports/eCGem");
    if (access(cgem_port.c_str(), F_OK) == 0)
	result = true;

    return result;
}

void CcgemInterface::shutdownTsem122()
{
    CGSNWaitObject::GetInstance().ExitNotificationEarly();
    m_tsem122.stop();
}

bool  CcgemInterface::registerCommandNotification(const int arr_size, const EVX_NOTIFY_COMMANDS evx_cmd[]) 
{
    bool result = false;
    if (m_tester)
    	result = m_tester->registerCommandNotification(arr_size, evx_cmd);
    return result;
}
	

bool CcgemInterface::updateBinIDs(void)
{
    bool ok = true;

    int cnt = 0;
    int nBins = 0;

    std::map<int, std::string> l_hwBins;
    std::map<int, std::string> l_swBins;

    // Get total number of sites supported
    m_tester->progCtrl()->clearStatus();
    m_tsemData.setTotalSitesNumber(m_tester->progCtrl()->getNumberOfLoadedSites());

    do {
        if (cnt) _SLEEP_MSEC_(100);
        cnt++;
        if (!nBins) {
            ok = true;
	    writeToCgemLog("updateBinIDs calling GetMaxBinObjects\n");
	    m_tester->progCtrl()->clearStatus();
            nBins = m_tester->progCtrl()->GetMaxBinObjects();
            if (EVXA::OK != m_tester->progCtrl()->getStatus()) {
                ok = false;
                nBins = 0;
		writeToCgemLog("updateBinIDs calling GetMaxBinObjects failed: %s\n",m_tester->progCtrl()->getStatusBuffer());
                m_tester->progCtrl()->clearStatus();
            }
            if (ok && (nBins > 0)) {
		writeToCgemLog("updateBinIDs calling GetBinInfo\n");
                ProgramControlBinInfoStruct *l_binInfo = NULL;
		m_tester->progCtrl()->clearStatus();
                m_tester->progCtrl()->GetBinInfo(l_binInfo);
                if ((EVXA::OK != m_tester->progCtrl()->getStatus()) || (NULL == l_binInfo)) {
                    ok = false;
		    writeToCgemLog("updateBinIDs calling GetBinInfo failed: %s\n", m_tester->progCtrl()->getStatusBuffer());
                    m_tester->progCtrl()->clearStatus();
                }
                else  {
                    std::string l_bName;
                    for (int i = 0; i < nBins; i++) {
                        try {
                            l_bName = (l_binInfo->d_bin_name[i] == NULL ? "" : std::string(l_binInfo->d_bin_name[i]));
                            l_hwBins[l_binInfo->d_hwbin[i]] = l_bName;
                            l_swBins[l_binInfo->d_swbin[i]] = l_bName;
                        } catch (...) {}
                    }
                }
            }
        } 
    } while (!ok && (cnt < 5));

    return (m_tsemData.setBinNames(l_hwBins, l_swBins) && ok);
}

//-----------------
void CcgemInterface::CStdfListener::commonInit(void)
{
    m_running = false;
    m_interface = NULL;
    m_fifo = "";
#ifdef STDF_USE_FD_IN
    m_tsemStream = -1;    
#endif
    m_dlogIdx = 8;    
}

bool CcgemInterface::CStdfListener::start(CcgemInterface *cb)
{
    if (!m_running || (NULL == m_interface)) m_interface = cb;
    else if (m_interface != cb) { // running, different interface, need to stop.
        stop();
        m_interface = cb;
    }

    return start(); // let start(void) do the rest of the checks
}

bool CcgemInterface::CStdfListener::start(void)
{
    if (m_running) return true; // only starting if not running

    m_fifo = "/opt/ltx/testers/";
    m_fifo += m_interface->m_tester->testerName();
    m_fifo += "/ports/tsem122";

    struct stat l_stat;
    bool l_haveFifo = (stat(m_fifo.c_str(), &l_stat) ? false : true);

    if (l_haveFifo && !S_ISFIFO(l_stat.st_mode)) {
        unlink(m_fifo.c_str());
        l_haveFifo = false;
    }

    if (!l_haveFifo) {
        if (0 != mkfifo(m_fifo.c_str(), ACCESSPERMS)) return false;
    }

    if (NULL == m_interface) return false;
    if (NULL == m_interface->m_tester) return false;
    TestheadConnection *l_testHead;
    l_testHead = new TestheadConnection(m_interface->m_tester->testerName().c_str(), m_interface->m_tester->head());
    if (NULL == l_testHead) return false;
    ProgramControl *l_prog = new ProgramControl(*l_testHead);
    if (NULL == l_prog) {
        delete l_testHead;
        return false;
    }

    EVXAStatus status = EVXA::OK;

    // The LTXC_Datalog:STDFV4 is the name for unison which is different than what it is in R15 enVision.
    status = l_prog->setDatalogString(m_dlogIdx, 1, "LTXC_Datalog:STDFV4");
    if (EVXA::OK == status) status = l_prog->setDatalogFileDestination(m_dlogIdx, m_fifo.c_str());
    if (EVXA::OK == status) status = l_prog->setDatalogFileFreq(m_dlogIdx, "DlogFreq:Lot");
    if (EVXA::OK == status) status = l_prog->setDatalogString(m_dlogIdx, 0, "Dlog:FilterOn");
    if (EVXA::OK == status) status = l_prog->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE");

    delete l_prog;
    delete l_testHead;

    bool ok = false;

    if (EVXA::OK == status) ok = startListener(this);

    return ok;
}

bool CcgemInterface::CStdfListener::stop(void)
{
    thread().stop();
    m_running = false;

#ifdef STDF_USE_FD_IN
    if (m_tsemStream > -1) {
        ::close(m_tsemStream);
        m_tsemStream = -1;
    }
#else
    if (m_tsemStream.is_open())  m_tsemStream.close();
#endif

    struct stat l_stat;
    bool l_haveFifo = (stat(m_fifo.c_str(), &l_stat) ? false : true);

    if (l_haveFifo && !S_ISFIFO(l_stat.st_mode)) {
        unlink(m_fifo.c_str());
        l_haveFifo = false;
    }

    return true;
}


bool CcgemInterface::CStdfListener::run(signed int userID, void *pUserData)
{
    m_running = true;

    // Setup so PIR will wait for EVX_PROGRAM_START event
    std::vector<EVX_PROGRAM_STATE> states1 = { EVX_PROGRAM_START, MAX_EVX_PROGRAM_STATE};
    CGSNWaitObject::GetInstance().setupProgramNotification(states1);


    CstdfOptions stdfOpts(false); // Dump ascii
    rec_header readHeader(stdfOpts);

#ifdef STDF_USE_FD_IN

    struct timespec tv;
    fd_set l_watchFd;

    while (!stopRequested()) {
        if (m_tsemStream < 0) {
            m_tsemStream = open(m_fifo.c_str(), O_RDONLY | O_NONBLOCK);
            if (m_tsemStream < 0) {
                m_running = false;
                return false;
            }
            readHeader.flush(m_tsemStream);
        }

       tv.tv_sec = 1;
       tv.tv_nsec = 0;
        FD_ZERO(&l_watchFd);
        FD_SET(m_tsemStream, &l_watchFd);
        int selMask = pselect(1+m_tsemStream, &l_watchFd, NULL, NULL, &tv, NULL);
        if (selMask > 0) {
            if (FD_ISSET(m_tsemStream, &l_watchFd)) {
                if (!processStdfRecord(readHeader)) { // end of file reached, reset for next run
                    readHeader.flush(m_tsemStream); // in case fail because there was still bad data in pipe
                    ::close(m_tsemStream);
                    m_tsemStream = -1;
                }
            }
        }
    }


    if (m_tsemStream > -1) ::close(m_tsemStream);


#else
// Using streams



    std::fstream m_dumpStream;

    char l_buf[16];

    while (!stopRequested()) {
        if (!m_tsemStream.is_open()) {
            // we open the write stream so the tester closing the
            // stream does not close this end, may change later.
//             m_tsemStream.open(m_fifo.c_str(), std::ios::in | std::ios::binary);
            m_tsemStream.open(m_fifo.c_str(), std::ios::in | std::ios::out | std::ios::binary);
            m_tsemStream.rdbuf()->pubsetbuf(l_buf, 1);
            m_dumpStream.open("dump.std", std::ios::out | std::ios::binary);
        }
        if (m_tsemStream.is_open()) {
            processStdfRecord(readHeader);
        }
        else _SLEEP_MSEC_(100);
    }

    if (m_tsemStream.is_open())  m_tsemStream.close();
    

#endif
    m_running = false;
    return true;
}


bool CcgemInterface::CStdfListener::processStdfRecord(rec_header& rh)
{
    
    rh.read(m_tsemStream);

    if(!m_interface) 
    {
        rh.skipRecord(m_tsemStream);
        return true;
    }

    if (REC_PIR == rh.record()) {
	 // wait for EVX_PROGRAM_START to occur first
	 // so selected sites are set before activateSite is called.

	 CGSNWaitObject::GetInstance().waitForNotification();
         pir4_data data(rh, m_tsemStream);
         if (m_interface)  m_interface->tsemData().activateSite(data.site_num());
    }
    else if (REC_MIR == rh.record()) {
        mir4_data data(rh, m_tsemStream);
        cgemCommandProcessor::GetInstancePtr()->setVariable("GemCurrentLoadedJobName", data.job_nam());
        cgemCommandProcessor::GetInstancePtr()->setVariable("GemCurrentLoadedJobVersion", data.job_rev());
    }
    else if (REC_SDR == rh.record()) {
        sdr4_data data(rh, m_tsemStream);
        cgemCommandProcessor::GetInstancePtr()->setVariable("GemCardType", data.card_typ());
        cgemCommandProcessor::GetInstancePtr()->setVariable("GemCardID", data.card_id());
        // m_interface->tsemData().notifySdr(data);
    }
//    else if (REC_FTR == rh.record()) {
//        ftr4_data data(rh, m_tsemStream);
//        if (data.test_flg()) { // something happened other than simple pass
//            if ((data.test_flg() & 0xC0) == 0x80) m_interface->tsemData().lastFail((unsigned int) data.site_num(), data.test_num(), data.test_txt());
//        }
//    }
    else if (REC_PTR == rh.record()) {
        ptr4_data data(rh, m_tsemStream);
        if (data.test_flg()) { // something happened other than simple pass
            if ((data.test_flg() & 0xC0) == 0x80) m_interface->tsemData().lastFail((unsigned int) data.site_num(), data.test_num(), data.test_txt());
        }
    }
//    else if (REC_MPR == rh.record()) {
//        mpr4_data data(rh, m_tsemStream);
//        if (data.test_flg()) { // something happened other than simple pass
//            if ((data.test_flg() & 0xC0) == 0x80) m_interface->tsemData().lastFail((unsigned int) data.site_num(), data.test_num(), data.test_txt());
//        }
//    }
    else if (REC_PRR == rh.record()) {
        prr4_data data(rh, m_tsemStream);
        m_interface->tsemData().setPrr(data);
        // std::cerr << data;
    }
    else if (REC_WIR == rh.record()) {
        wir4_data data(rh, m_tsemStream);
        m_interface->tsemData().inWafer(true);
    }
    else if (REC_WRR == rh.record()) {
        wrr4_data data(rh, m_tsemStream);
        m_interface->tsemData().inWafer(false);
    }
    else if ((0 == rh.type()) && (0 == rh.sub())) return false; // end of file, other end closed.
    else {
        rh.skipRecord(m_tsemStream);
        // std::cerr << rh;
    }

    return true;
}




////////////////////////////////////////////////////////////////////////////////

bool CcgemInterface::TSEMdataCollector::setBinNames(const std::map<int, std::string>& hwBins, const std::map<int, std::string>& swBins)
{
    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);

    if (m_hBinNames.size()) m_hBinNames.clear();
    if (m_sBinNames.size()) m_sBinNames.clear();

    std::map<int, std::string>::const_iterator iter;

    for (iter = hwBins.begin(); iter != hwBins.end(); iter++) {
        m_hBinNames[iter->first] = iter->second;
    }

    for (iter = swBins.begin(); iter != swBins.end(); iter++) {
        m_sBinNames[iter->first] = iter->second;
    }

    return true;
}

bool CcgemInterface::TSEMdataCollector::lastFail(unsigned int site, unsigned int testNum, const std::string& testTxt)
{ // may need to buffer later, will review if testTxt really is the test name.

    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
    if (m_activeSite.end() == m_activeSite.find(site)) return false;

    if (m_bUseI4forSet1)
    {
        m_lastFailNumI4[site] = (int)testNum;
    }
    else
    {
    m_lastFailNum[site] = testNum;
    }
    m_lastFailName[site] = testTxt;
    return true;
}

bool CcgemInterface::TSEMdataCollector::activateSite(unsigned int site)
{
    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
    if (m_activeSite.find(site) != m_activeSite.end()) return false; // already have site
    m_dutCnt++;

    m_activeSite[site] = site;
    if (m_bUseI4forSet1)
    {
        m_lastFailNumI4[site] = -1;
    }
    else
    {
    m_lastFailNum[site] = 0;
    }
    m_lastFailName[site] = "";

    if (testUutStart()) 
    {
        cgemCommandProcessor::GetInstancePtr()->uutStart();
        resetDutTestResultValues();
    }

    return true;
}

bool CcgemInterface::TSEMdataCollector::setPrr(prr4_data& data)
{
    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);

    unsigned int site = (unsigned int)data.site_num();
    if (m_activeSite.end() == m_activeSite.find(site)) return false;

    testUutStop();

    if (PROCESS_ALL_RESULTS_FROM_STDF) {
        unsigned int serialNumber = 0;
        sscanf(data.part_id().c_str(), "%u", &serialNumber);  //SPR 161389
        m_serial[site] = serialNumber;
        if (m_bUseI4forSet1)
        {
            m_hardBinI4[site] = (int)data.hard_bin();
            m_softBinI4[site] = (int)data.soft_bin();
        }
        else
        {
        m_hardBin[site] = data.hard_bin();
        m_softBin[site] = data.soft_bin();
        }
        std::map<int, std::string>::iterator iter;
        if (m_hBinNames.end() == (iter = m_hBinNames.find(data.hard_bin()))) 
            m_hardBinName[site] = "";
        else 
            m_hardBinName[site] = iter->second;
        
        if (m_sBinNames.end() == (iter = m_sBinNames.find(data.soft_bin()))) 
            m_softBinName[site] = "";
        else 
            m_softBinName[site] = iter->second;
        
        m_pass[site] = ((data.part_flg() & 0x18) == 0);
    }

    m_dutTTime[site] = ((float)data.test_t()/1000.0); // convert to seconds
//    float fTT = m_dutTTime[site];
//    unsigned int uTTms = data.test_t();
    m_dutTTime_ms[site] = data.test_t();
    if(m_bUseI4forSet1)
    {
        m_numTestsI4[site] = (int)(data.num_test());
    }
    else
    {
    m_numTests[site] = data.num_test();
    }
    m_status[site] = 0;
    char status = data.part_flg();
    if (status & 0x10) m_status[site] = 3;  // both or test over
    else {
        if ((status & 0x08) == 0) m_status[site] = 1; // test pass
        else m_status[site] = 2; // test fail
    }
    m_retest[site] = 0;
    if (status & 0x03) m_retest[site] = 1;  // retest and data replaces previous tests

    if (m_wafer) {
        m_xCoOrds[site] = (int) data.x_coord();
        m_yCoOrds[site] = (int) data.y_coord();
    }

    ++m_cntSitesRecordsProcessed;
   
    if (m_nSitesSelected > 0    &&    m_cntSitesRecordsProcessed == m_nSitesSelected) //      m_dutTTime.size() == m_activeSite.size())
    {
	// if we are done testing make sure EVX_PROGRAM_START completes before a PIR record
	if (m_inTest == false) {
	    std::vector<EVX_PROGRAM_STATE> states1 = { EVX_PROGRAM_START, MAX_EVX_PROGRAM_STATE};
	    CGSNWaitObject::GetInstance().setupProgramNotification(states1);
	}

        InitDutResultsGemVariables();
    }

    return true;
}


void CcgemInterface::TSEMdataCollector::InitDutResultsGemVariables()
{
//    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);

    if (m_nSitesSelected > 0    &&    m_cntSitesRecordsProcessed == m_nSitesSelected)
    {
        // fprintf(stderr, "CcgemInterface::TSEMdataCollector::InitDutResultsGemVariables Begin\n");
        if(m_bUseI4forSet1)
        {
            cgemCommandProcessor::GetInstancePtr()->updateDataList("LastFailTestNumber", m_lastFailNumI4);
        }
        else
        {
        cgemCommandProcessor::GetInstancePtr()->updateDataList("LastFailTestNumber", m_lastFailNum);
        }
        cgemCommandProcessor::GetInstancePtr()->updateDataList("LastFailTestName", m_lastFailName);
    //        cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemTestTime", m_dutTTime);
    //        cgemCommandProcessor::GetInstancePtr()->updateDataList("TestTime_ms", m_dutTTime_ms);
        int activeSiteID  = 1;
        for(activeSiteID = 1;   activeSiteID < m_nTotalSites  &&  m_hardBinName[activeSiteID].empty();   ++activeSiteID);

        if(activeSiteID >= m_nTotalSites)
            activeSiteID = 1;

        cgemCommandProcessor::GetInstancePtr()->setDV("TsemTestTime", m_dutTTime[activeSiteID]);
        cgemCommandProcessor::GetInstancePtr()->setDV("TestTime_ms", m_dutTTime_ms[activeSiteID]);
        cgemCommandProcessor::GetInstancePtr()->updateDataList("Retest", m_retest);
        if(m_bUseI4forSet1)
        {
            cgemCommandProcessor::GetInstancePtr()->updateDataList("NumberOfTests", m_numTestsI4);
        }
        else
        {
        cgemCommandProcessor::GetInstancePtr()->updateDataList("NumberOfTests", m_numTests);
        }
        cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemTestStatus", m_status);
        if (m_wafer) {
            cgemCommandProcessor::GetInstancePtr()->updateDataList("XCoOrds", m_xCoOrds);
            cgemCommandProcessor::GetInstancePtr()->updateDataList("YCoOrds", m_yCoOrds);
        }
        if (PROCESS_ALL_RESULTS_FROM_STDF) {
            cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSiteID", m_activeSite);
            cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemUnitID", m_serial);
            if(m_bUseI4forSet1)
            {
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemHardBinID", m_hardBinI4);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSoftBinID", m_softBinI4);
            }
            else
            {
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemHardBinID", m_hardBin);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSoftBinID", m_softBin);
            }
            cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSoftBinName", m_softBinName);
            cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemHardBinName", m_hardBinName);
            cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemPass", m_pass);
        }
        testEot();

        m_cntSitesRecordsProcessed = 0;
        m_nSitesSelected = -1;
    }
}


bool CcgemInterface::TSEMdataCollector::setBinning(int site, int serialNumber, int hardBin, int softBin, bool pass)
{
    if (!PROCESS_ALL_RESULTS_FROM_STDF) {
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
        if (m_activeSite.end() == m_activeSite.find(site)) return false;

        m_serial[site] = serialNumber;
        if (m_bUseI4forSet1)
        {
            m_hardBinI4[site] = hardBin;
            m_softBinI4[site] = softBin;
        }
        else
        {
        m_hardBin[site] = hardBin;
        m_softBin[site] = softBin;
        }
        m_pass[site] = pass;

        if(m_bUseI4forSet1)
        {
            if (m_hardBinI4.size() == m_activeSite.size())
            {
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSerialNum", m_serial);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemHardBinID", m_hardBinI4);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSoftBinID", m_softBinI4);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemPass", m_pass);
                testEot();
            }
        }
        else
        {
            if (m_hardBin.size() == m_activeSite.size()) 
            {
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSerialNum", m_serial);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemHardBinID", m_hardBin);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemSoftBinID", m_softBin);
                cgemCommandProcessor::GetInstancePtr()->updateDataList("TsemPass", m_pass);
                testEot();
            }
        }
    }
    return true;
}


bool CcgemInterface::TSEMdataCollector::testEot(void)
{ // lock is already held.
    if (m_activeSite.size() < 1) return false;
    bool isEot = false;
    
    if ((m_activeSite.size() == m_dutTTime.size()) 
        && ((m_bUseI4forSet1  &&  (m_hardBinI4.size() == m_activeSite.size()))   ||   (!m_bUseI4forSet1  &&  (m_hardBin.size() == m_activeSite.size()))))
    {

        //    if(cgemCommandProcessor::PENDING_DIE_TEST == cgemCommandProcessor::GetInstancePtr()->getPendingExec()) {
        //        cgemCommandProcessor::GetInstancePtr()->OnDieTest_Done();
        //    }
        //    else if(cgemCommandProcessor::GetInstancePtr()->IsSingleStartInProgress()) {
        //        cgemCommandProcessor::GetInstancePtr()->OnSINGLE_START_Done("", true);
        //    }
        //    cgemCommandProcessor::GetInstancePtr()->uutComplete();
        // Note! All the code above has been moved into single function in cgemCommandProcessor
        cgemCommandProcessor::GetInstancePtr()->EvtEndOfTest();

            clear();
            isEot = true;
            m_startTriggered = false;
            m_stopTriggered = false;
        }
     return isEot;
}

bool CcgemInterface::TSEMdataCollector::setTime(std::list<std::string>& storeIt)
{
    char buffer[64];
    memset(buffer, 0, sizeof(buffer));

    struct timeval ltime;
    struct tm tmBuffer;
    struct tm* now = cgemCommandProcessor::GetInstancePtr()->GetGemTime(tmBuffer);
    gettimeofday(&ltime, NULL);
    //now = localtime(&(ltime.tv_sec));
    if(now == NULL)
    {
        // Can happen if necessary Gem variables not found.
        // Not really expected to ever happen.
        return false;
    }

    unsigned char timeFormat = '\0';
    cgemCommandProcessor::GetInstancePtr()->getVariable("GemTimeFormat", timeFormat);

    if (timeFormat != '\0') 
    {
        strftime(buffer, sizeof(buffer), "%Y%m%d%H%M%S", now); 
        unsigned int centiSec = (unsigned int)((ltime.tv_usec/10000)+0.5);
        char cSecs[64];
        memset(cSecs, 0, sizeof(cSecs));
        snprintf(cSecs, sizeof(cSecs), "%02u", centiSec);
        cSecs[2] = '\0'; // Just to be sure.
        storeIt.push_back((std::string(buffer)+std::string(cSecs)));
    }
    else
    {
        // strftime(buffer, sizeof(buffer), "%y%m%d%H%M%S", now);  // yeilds warning that I dont want to disable
        // storeIt.push_back(std::string(buffer));
        strftime(buffer, sizeof(buffer), "%Y%m%d%H%M%S", now); 
        storeIt.push_back(std::string(buffer + 2));  //(std::string(buffer).substr(2));
    }

    return true;
}

bool CcgemInterface::TSEMdataCollector::testUutStart(void)
{
    if (m_startTriggered) return false;
    if (m_startTimes.size()) {
        std::string uutStartTime = m_startTimes.front();
        m_startTimes.pop_front();
        m_startTriggered = true;
        cgemCommandProcessor::GetInstancePtr()->setVariable("UUTStartTime", uutStartTime);
    }
    return m_startTriggered;
}

bool CcgemInterface::TSEMdataCollector::testUutStop(void)
{
    if (m_stopTriggered) return false;
    if (m_stopTimes.size()) {
        std::string uutStopTime = m_stopTimes.front();
        m_stopTimes.pop_front();
        m_stopTriggered = true;
        cgemCommandProcessor::GetInstancePtr()->setVariable("UUTStopTime", uutStopTime);
    }
    return m_stopTriggered;
}

#include <climits>

void CcgemInterface::TSEMdataCollector::resetDutTestResultValues()
{
    m_cntSitesRecordsProcessed = 0;
    m_nSitesSelected = m_nSelectedSitesCache;

    for (int siteID = 1;   siteID < m_nTotalSites;   ++siteID )
    {
        m_activeSite[siteID] = siteID;
        if (m_bUseI4forSet1)
        {
            m_lastFailNumI4[siteID] = -1;
            m_numTestsI4[siteID] = -1;
            m_hardBinI4[siteID] = -1;
            m_softBinI4[siteID] = -1;
        }
        else
        {
            m_lastFailNum[siteID] = (unsigned int)(-1);
            m_numTests[siteID] = 0;
            m_hardBin[siteID] = (unsigned int)(-1);
            m_softBin[siteID] = (unsigned int)(-1);
        }
        m_lastFailName[siteID] = "";
        m_retest[siteID] = 0;
        m_status[siteID] = 2;
        m_xCoOrds[siteID] = INT_MIN; // -2147483648;
        m_yCoOrds[siteID] = INT_MIN; // -2147483648;
        m_serial[siteID] = 0;
        m_softBinName[siteID] = "";
        m_hardBinName[siteID] = "";
        m_pass[siteID] = false;
        m_dutTTime[siteID] = 0;
        m_dutTTime_ms[siteID] = 0;
    }
}


bool CcgemInterface::TSEMdataCollector::startEvent(bool lot, bool map, bool device)
{
    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
    if (lot || map) {
        if (m_startTimes.size() > 0) m_startTimes.clear();
        if (m_stopTimes.size() > 0) m_stopTimes.clear();
        m_startTriggered = false;
        m_stopTriggered = false;
        clear();
    }

    // I don'y know the reason why do it only for lot
    // Besides, for better dynamics changed the behavior to check "GemTimeFormat"ech time 
    // variables are initialized
    #if 0
    if (lot) { // Read the CE for GemTimeFormat
        unsigned char res = '\0';
        if (cgemCommandProcessor::GetInstancePtr()->getVariable("GemTimeFormat", res)) {
            m_longTimeFormat = (0 == res ? false : true);
        }
    }
    #endif

    if (device) setTime(m_startTimes);

    return true;
}

bool CcgemInterface::TSEMdataCollector::endEvent(bool lot, bool map, bool device)
{
    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
    if (lot || map) {
        if (m_startTimes.size() > 0) m_startTimes.clear();
        if (m_stopTimes.size() > 0) m_stopTimes.clear();
        m_startTriggered = false;
        m_stopTriggered = false;
        clear();
    }

    if (device) setTime(m_stopTimes);
    return true;
}

bool CcgemInterface::TSEMdataCollector::clearAll(void)
{
    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
    if (m_hBinNames.size() > 0) m_hBinNames.clear();
    if (m_sBinNames.size() > 0) m_sBinNames.clear();
    if (m_startTimes.size() > 0) m_startTimes.clear();
    if (m_stopTimes.size() > 0) m_stopTimes.clear();
    return clear();
}

bool CcgemInterface::TSEMdataCollector::clear(void)
{
    m_dutCnt = 0;
    try { m_activeSite.clear(); } catch (...) {}
    try { m_dutTTime.clear(); } catch (...) {}
    try { m_dutTTime_ms.clear(); } catch (...) {}
    try { m_serial.clear(); } catch (...) {}
    try { m_numTests.clear(); } catch (...) {}
    try { m_numTestsI4.clear(); } catch (...) {}
    try { m_status.clear(); } catch (...) {}
    try { m_hardBin.clear(); } catch (...) {}
    try { m_hardBinI4.clear(); } catch (...) {}
    try { m_softBin.clear(); } catch (...) {}
    try { m_softBinI4.clear(); } catch (...) {}
    try { m_pass.clear(); } catch (...) {}
    try { m_retest.clear(); } catch (...) {}
    try { m_hardBinName.clear(); } catch (...) {}
    try { m_softBinName.clear(); } catch (...) {}
    try { m_xCoOrds.clear(); } catch (...) {}
    try { m_yCoOrds.clear(); } catch (...) {}
    try { m_lastFailNum.clear(); } catch (...) {}
    try { m_lastFailName.clear(); } catch (...) {}
    try { m_lastFailNumI4.clear(); } catch (...) {}

    return true;
}

namespace {
    void cleanupCgemParamFile() 
    {
        std::string paramFileName(cgemCommandProcessor::GetInstancePtr()->getParamFileName());
        if (remove(paramFileName.c_str()) != 0) {
            std::string errStr("Failed to delete ");
            errStr += paramFileName;
            debugOut(errStr.c_str(), true);
	    writeToCgemLog(errStr.c_str());
        }
        else {
            std::string msgStr("Successfully deleted ");
            msgStr += paramFileName;
            msgStr += "\n";
            debugOut(msgStr.c_str(), true);
	    writeToCgemLog(msgStr.c_str());
        }
        cgemCommandProcessor::GetInstancePtr()->clearParamFileName();
    }
}
void CcgemInterface::RecipeStatus(const EVX_RECIPE_PARSE_STATUS recipe_status)
{
    debugOut("recipeStatus", true);
    switch (recipe_status) 
    {
        case EVX_RECIPE_PARSE_BEGIN:    debugOut("recipeStatus Begin", true);
                                        cgemCommandProcessor::GetInstancePtr()->EvtPP_UPDATE_Begin(true);
                                        break;

        case EVX_RECIPE_PARSE_COMPLETE: debugOut("recipeStatus Complete", true);
                                        cgemCommandProcessor::GetInstancePtr()->EvtPP_UPDATE_Done(cgemCommandProcessor::statePassed);
                                        cleanupCgemParamFile();
                                        break;

        case EVX_RECIPE_PARSE_FAIL:     debugOut("recipeStatus FAIL", true);
                                        cgemCommandProcessor::GetInstancePtr()->EvtPP_UPDATE_Done(cgemCommandProcessor::stateFailed);
                                        cleanupCgemParamFile();
                                    	break;

        case EVX_RECIPE_PARSE_ABORT:    debugOut("recipeStatus ABORTED", true);
                                        cgemCommandProcessor::GetInstancePtr()->EvtPP_UPDATE_Done(cgemCommandProcessor::stateAborted);
                                        cleanupCgemParamFile();
                                        break;

        default:                        debugOut("recipeStatus Unkown", true);
                                        cleanupCgemParamFile();
                                        break;
    }
}

void CcgemInterface::CacheSelectedSites(const int overallMaxSite, const std::vector<int> moduleSelectedSitesList)
{
    int cntTotalSites = 0;
    int arrSize = moduleSelectedSitesList.size();
    int wdlen = sizeof(int) * 8;
    
    for (int ii=0; ii<arrSize; ii++) {
	int siteword =  moduleSelectedSitesList[ii];
	for (int jj=0; jj<wdlen; jj++) {
	    if ((siteword & (1 << jj)) != 0)
		cntTotalSites ++;
	}
    }

    m_tsemData.setNumSelectedSitesCache(cntTotalSites);
}

void CcgemInterface::CacheSelectedSites()
{
    int nSites = m_tester->progCtrl()->getNumberOfSelectedSites();
    int* pSites = m_tester->progCtrl()->getSelectedSites();

    int cntTotalSites = 0;

    for (int i=1;   i < nSites;   ++i)
    {
        if(pSites[i] > 0)
        {
            ++cntTotalSites;
        }
    }
    m_tsemData.setNumSelectedSitesCache(cntTotalSites);
}

CGSNWaitObject::CGSNWaitObject()
    : m_taskComplete(true)
    , m_currentState(MAX_EVX_STATE)
    , m_currentMinorState(MAX_EVX_PROGRAM_STATE)
{
}

CGSNWaitObject & CGSNWaitObject::GetInstance()
{
    static CGSNWaitObject * instance = new CGSNWaitObject();
    return *instance;
}

void CGSNWaitObject::ExitNotificationEarly()
{
    if(m_taskComplete == true) return;
    m_taskComplete = true;
    m_wakeUp.notify_all();
}

void CGSNWaitObject::setupProgramNotification(std::vector<EVX_PROGRAM_STATE> const & wait_program_states)
{
    if (m_taskComplete == false)
	throw std::runtime_error("Already waiting for another state");

    if (wait_program_states.empty()) return;

    m_currentProgramStateArray = wait_program_states;
    m_currentState = EVX_PROGRAM_CHANGE;
    m_taskComplete = false;
}

void CGSNWaitObject::waitForNotification()
{
    // lock the block and wait for the signal from the other thread.
    std::unique_lock<std::mutex> lck(m_condMutex);
    
    // We need a while loop just in case the wait has a spurrious
    // return (which may occur according to the manual).
    while (m_taskComplete == false) 
    {
	// Wait for something to happen.
	m_wakeUp.wait(lck);
    }
}

void CGSNWaitObject::sendNotificationComplete(int wait_state, int wait_minor_state)
{
    if ((MAX_EVX_STATE == m_currentState) && (MAX_EVX_PROGRAM_STATE == m_currentMinorState))
	return;

    int arrsize = m_currentProgramStateArray.size();
    bool foundNotification = false;
    if ((EVX_PROGRAM_CHANGE == wait_state) && (arrsize > 0)) 
    {
	for (int ii=0; ii<arrsize; ii++) 
	{
	    if (m_currentProgramStateArray[ii] == static_cast<EVX_PROGRAM_STATE>(wait_minor_state))
	    {
		foundNotification = true;
		break;
	    }
	}
    }
    else if ((wait_state == m_currentState) && (wait_minor_state == m_currentMinorState))
    {
	foundNotification = true;
    }

    if (foundNotification == true)
    {
	// fprintf(stdout, "Handle sendNotificationComplete: current %ld %ld %d passed_in: %ld %ld\n", 
	// m_currentState, m_currentMinorState, arrsize, wait_state, wait_minor_state);
	// lock the block and wait to reach pthread_cond_wait from main thread.
	std::unique_lock<std::mutex> lck(m_condMutex);

	// reset currentState since we are handling it.
	m_currentState = MAX_EVX_STATE;
	m_currentMinorState = MAX_EVX_PROGRAM_STATE;
	m_currentProgramStateArray.clear();
	m_taskComplete = true;
	m_wakeUp.notify_all();
    }
}
