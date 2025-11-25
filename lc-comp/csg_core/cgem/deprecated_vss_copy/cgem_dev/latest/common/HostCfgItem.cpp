//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfgItem class represents host application configuration
//					data
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#include "HostCfgItem.h"

HostCfgItem::HostCfgItem(xmlNodePtr& XMLNode)
throw (CfgItemError)
{
    char* pszData = NULL; 
	char* pszStop = NULL; 

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"EqDeviceID");
    m_uiId = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"EqNetAddress");
    m_sNetAddress = pszData;

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"EqNetPort");
    m_sNetPort = pszData;
    m_uiNetPort = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"MsgBufferSize");
    m_uiBufSize = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"MsgBuffersCount");
    m_uiBufVectorSize = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"T3");
    m_uiT3 = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"T5");
    m_uiT5 = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"T6");
    m_uiT6 = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"CA");
    m_uiCA = strtoul(pszData, &pszStop, 10);
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ProcessStateVID");
    m_uiProcessState = strtoul(pszData, &pszStop, 10);
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ProcessStateChangeCEID");
    m_uiProcessStateChange = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ControlStateVID");
    m_uiControlState = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ControlStateLocalCEID");
    m_uiControlStateLocal = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ControlStateRemoteCEID");
    m_uiControlStateRemote = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ECChangedCEID");
    m_uiECChange = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"PPExecNameVID");
    m_uiPPExecName = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"PPChangeCEID");
    m_uiPPChange = strtoul(pszData, &pszStop, 10);

    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"UploadedPPFolder");
    m_sUploadPPDir = pszData;
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"ProcessStates");
    std::string sProcessStates = pszData;
    
    pszData = (char*)xmlGetProp(XMLNode, (const xmlChar *)"PurgeSpool");
    m_bPurgeSpool = (strtoul(pszData, &pszStop, 10) != 0);

    fillProcessStatesMap(sProcessStates);

}

HostCfgItem::~HostCfgItem()
{

}

void HostCfgItem::fillProcessStatesMap(std::string& sProcessStates)
throw (CfgItemError)
{
    char* pszProcessStates = new char[sProcessStates.size() + 1];

    strcpy(pszProcessStates, sProcessStates.c_str());

    //tokenize the pszProcessStates
    char seps[]   = " ,;\t\n\r";
    char *tokenPS;
    tokenPS = strtok(pszProcessStates, seps);

    std::list<std::string> lstProcessStates;
    
    while (tokenPS != NULL)
    {
        //Reading ID and Process State
        lstProcessStates.push_back(tokenPS);
        //Get next ID and Process State
        tokenPS = strtok(NULL, seps);
    }
   
    delete[] pszProcessStates;

    std::list<std::string>::iterator iter;

    char sep[]   = ":";

    char szProcessState[MAX_PROCESS_STATE_STR + 1];

    for(iter = lstProcessStates.begin(); 
        iter != lstProcessStates.end(); 
        ++iter)
    {
        strncpy(szProcessState, (*iter).c_str(), MAX_PROCESS_STATE_STR);
        tokenPS = strtok(szProcessState, sep);

        int iID = atoi(tokenPS);
        tokenPS = strtok(NULL, sep);

        std::string sName = tokenPS;

        m_mapProcessStates[iID] = sName;
    }
}

void HostCfgItem::getProcessStateName(uint32 uiID, std::string& sName)
{
    std::map<int, std::string>::iterator iter;
    iter = m_mapProcessStates.find(uiID);

    if(iter != m_mapProcessStates.end())
    {
        sName = (*iter).second;
    }
}

