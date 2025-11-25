//-----------------------------------------------------------------------------
//
//  Workfile:       TestCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TestCfgItem class represents test application configuration
//                  data.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           05/04/2006
//  Author:         Astghik Barseghyan
//  Comment:        Changed function ParseContent.
//
//  Date:           17/04/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added Process Program parameters.
//
//  Date:           21/04/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added Limits Monitoring parameters.
//
//  Date:           25/04/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added alarm parameters.
//
//  Date:           23/06/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added collection events.
//-----------------------------------------------------------------------------

#include "TestCfgItem.h"
#include "strMisc.h"
#include <cassert>

#ifdef WIN32
    #include <direct.h>
#else
    #include <unistd.h>
#endif

using namespace cgem;

TestCfgItem::TestCfgItem(const TestCfgParam& TestParam)
throw (CGEMErr)
{
    m_ulWaitSF = strToWaitSF(TestParam.pszWaitSF);
    m_sWaitSF = TestParam.pszWaitSF;

    m_ulEstabCommDelay = strToWaitSF(TestParam.pszEstabCommDelay);
    m_sEstabCommDelay = TestParam.pszEstabCommDelay;

    m_ulT3 = strToT3(TestParam.pszT3);
    m_sT3 = TestParam.pszT3;
	
    m_ulT6 = strToT6(TestParam.pszT6);
	m_sT6 = TestParam.pszT6;

	m_ulEquipmentConvTimeout  = strToEquipConvTimeout(TestParam.pszEquipConvTimeout);
	m_sEquipmentConvTimeout  = TestParam.pszEquipConvTimeout;


	char szConfPath[1024];
	strcpy(szConfPath, m_sConfPath.c_str());
	strcat(szConfPath, "\\");
	strcat(szConfPath,  TestParam.pszEquipConfigPath);
	m_sEquipConfigPath = szConfPath;
	//m_sEquipConfigPath = TestParam.pszEquipConfigPath;
	
	
	m_ulEquipmentMaxProcessTime = strToEquipMaxProcessTime(TestParam.pszEquipMaxProcessTime);
	m_sEquipmentMaxProcessTime = TestParam.pszEquipMaxProcessTime;

	m_ulStartProcessTimer = strToStartProcessTimer(TestParam.pszStartProcessTimer);
	m_sStartProcessTimer = TestParam.pszStartProcessTimer;

	m_ulStopProcessTimer = strToStopProcessTimer(TestParam.pszStopProcessTimer);
	m_sStartProcessTimer = TestParam.pszStopProcessTimer;
	
	strcpy(szConfPath, m_sConfPath.c_str());
	strcat(szConfPath, "\\");
	strcat(szConfPath,  TestParam.pszValidDataSetForDownload);
	m_sValidDataSetForDownload = szConfPath;
	
	strcpy(szConfPath, m_sConfPath.c_str());
	strcat(szConfPath, "\\");
	strcat(szConfPath,  TestParam.pszValidPPFileForDownload);
	m_sValidPPFileForDownload = szConfPath;
	 
	//m_sInalidPPFileForDownload = TestParam.pszInvalidPPFileForDownload;
	strcpy(szConfPath, m_sConfPath.c_str());
	strcat(szConfPath, "\\");
	strcat(szConfPath,  TestParam.pszInvalidPPFileForDownload);
	m_sInalidPPFileForDownload = szConfPath;

	m_sValidPPID1 = TestParam.pszValidPPID1;
	m_sValidPPID2 = TestParam.pszValidPPID2;
	m_sValidPPID3 = TestParam.pszValidPPID3;
	m_sInvalidPPID = TestParam.pszInvalidPPID;
	
	m_ulLimitsVarID = strToLimitsVarID(TestParam.pszLimitsVarID);
	m_sLimitsVarID = TestParam.pszLimitsVarID;
	m_dLimitsMin = strToLimitsMin(TestParam.pszLimitsMin);
	m_sLimitsMin = TestParam.pszLimitsMin;
	m_dLimitsMax = strToLimitsMax(TestParam.pszLimitsMax);
	m_sLimitsMax = TestParam.pszLimitsMax;
	m_chLimitsID1 = strToLimitsID1(TestParam.pszLimitsID1);
	m_sLimitsID1 = TestParam.pszLimitsID1;
	m_dLimitsUpperDB1 = strToLimitsUpperDB1(TestParam.pszLimitsUpperDB1);
	m_sLimitsUpperDB1 = TestParam.pszLimitsUpperDB1;
	m_dLimitsLowerDB1 = strToLimitsLowerDB1(TestParam.pszLimitsLowerDB1);
	m_sLimitsLowerDB1 = TestParam.pszLimitsLowerDB1;
	m_sLimitsVarType = TestParam.pszLimitsVarType;

	m_ulALID1 = strToALID(TestParam.pszALID1);
	m_sALID1 = TestParam.pszALID1;

	m_CEProcessEvent1 = strToCEProcessEvent1(TestParam.pszCEProcessEvent1);
	m_sCEProcessEvent1 = TestParam.pszCEProcessEvent1;
	m_CEProcessEvent2 = strToCEProcessEvent2(TestParam.pszCEProcessEvent2);
	m_sCEProcessEvent2 = TestParam.pszCEProcessEvent2;
	m_CEProcessRunning = strToCEProcessRunning(TestParam.pszCEProcessRunning);
	m_sCEProcessRunning = TestParam.pszCEProcessRunning;

	m_ulMaxSpooledCount = strToMaxSpooledCount(TestParam.pszMaxSpooledCount);
	m_sMaxSpooledCount = TestParam.pszMaxSpooledCount;

	m_sDSPER = TestParam.pszDSPER;

	m_ulDSBufferSize = strToDSBufferSize(TestParam.pszDSBufferSize);
	m_sDSBufferSize = TestParam.pszDSBufferSize;

	m_ulAllExecCount = strToAllExecCount(TestParam.pszAllExecCount);
	m_sAllExecCount = TestParam.pszAllExecCount;	
   }


TestCfgItem::TestCfgItem(const xmlNodePtr& XMLNode, const TCHAR* pszConfPath)
throw (CGEMErr)
{
	m_sConfPath = pszConfPath;   
	if ( xmlStrcmp ( XMLNode->name  ,(const xmlChar*)szITEM_EQTEST_DATA ) == 0 )
		parseContent(XMLNode);

}

TestCfgItem::TestCfgItem(const char* pszConfigFile)
throw (CGEMErr)
{
    loadXML(pszConfigFile);
}

void TestCfgItem::saveAsXML(const char* pszXMLFileName) 
throw (CGEMErr)
{
    xmlDocPtr doc = xmlNewDoc((const xmlChar *)"1.0");

    //creating document root
    doc->children = xmlNewDocNode(doc, NULL, 
        (const xmlChar *)szITEM_TEST_ROOT, NULL);

    xmlNodePtr cur = xmlGetLastChild(doc->children);
    
    //creating document item
    cur = xmlNewChild(doc->children, NULL, 
        (const xmlChar *)szITEM_EQTEST_DATA, NULL);
    
    //creating itme parameters(properties)
    xmlSetProp(cur, (const xmlChar *)szPROP_EQTEST_WAITSF, 
        (const xmlChar *)m_sWaitSF.c_str());

    xmlSetProp(cur, (const xmlChar *)szPROP_EQTEST_ESTABCOMMDELAY, 
        (const xmlChar *)m_sEstabCommDelay.c_str());
   
    xmlSetProp(cur, (const xmlChar *)szPROP_EQTEST_T3, 
        (const xmlChar *)m_sT3.c_str());

    //saving as file
    xmlKeepBlanksDefault(0);
    int iRet = xmlSaveFormatFile(pszXMLFileName, doc, 1); 

    if (iRet == -1)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s write error", pszXMLFileName);
        throw CGEMErr(sErrDesc);
    }
    
    xmlFreeDoc(doc);
}

void TestCfgItem::loadXML(const char* pszConfigFile) 
throw (CGEMErr)
{
    //LIBXML_TEST_VERSION
        
    xmlDocPtr doc;
    xmlNodePtr cur;
   
    xmlLineNumbersDefault(1);
    
    doc = xmlParseFile(pszConfigFile);
    if (doc == NULL ) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: %s parse error", pszConfigFile);
        throw CGEMErr(sErrDesc);
    } 
    cur = xmlDocGetRootElement(doc);    
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is empty", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }    
    if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_TEST_ROOT)) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is wrong", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
    cur = cur->xmlChildrenNode;    
    try
    {
		do 
        {
			if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_EQTEST_DATA) == 0)
            {
				parseContent(cur);  
                break;
			}		
            cur = cur->next;
        }while (cur != NULL);

    }
    catch(CGEMErr&)
    {
        xmlFreeDoc(doc);
        throw;
    }

    xmlFreeDoc(doc);
}

void TestCfgItem::parseContent(const xmlNodePtr& XMLNode)
throw (CGEMErr)
{
    char* pszData = NULL; 

    /**
    * ATTENTION:    the code below assumes, that the configuration
    *               data, stored in the XML file uses lower 128 
    *               characters of ASCII, therefore it is compatible
    *               with UTF-8 and it is safe to to convert from 
    *               xmlChar* (unsigned char*) to char*. Conversion from
    *               char* to unsigned char* seems to be always safe.
    */
    try
    {
		std::string sName;
		unsigned long  ulExecCount;
		//get WaitSF value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_WAITSF);
        m_ulWaitSF = strToWaitSF(pszData);
        m_sWaitSF = pszData;
        xmlFree(pszData);

        //get EstabCommDelay value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_ESTABCOMMDELAY);
        m_ulEstabCommDelay = strToEstabCommDelay(pszData);
        m_sEstabCommDelay = pszData;
        xmlFree(pszData);

        //get T3 value
        pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_T3);
        m_ulT3 = strToT3(pszData);
        m_sT3 = pszData;
		xmlFree(pszData);

		//get T6 value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_T6);
		m_ulT6 = strToT6(pszData);
		m_sT6 = pszData;
		xmlFree(pszData);

		//get EquipmentConversationTimeout value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_EQCONVTIMEOUT);
		m_ulEquipmentConvTimeout = strToEquipConvTimeout(pszData);
		xmlFree(pszData);

		//get EquipConfPath value
		pszData = (char*)xmlGetProp(XMLNode, 
            (const xmlChar *)szPROP_EQTEST_EQUIPCONFPATH);

		//forming the full config file path
		char szConfPath[1024];
		strcpy(szConfPath, m_sConfPath.c_str());
		strcat(szConfPath, "\\");
		strcat(szConfPath, pszData);
		m_sEquipConfigPath = szConfPath;

		//m_sEquipConfigPath = pszData;
        xmlFree(pszData);

		//get EquipmentMaxProcessTime
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_EQMAXPROCESSTIME);
		m_ulEquipmentMaxProcessTime = strToEquipMaxProcessTime(pszData);
		m_sEquipmentMaxProcessTime= pszData;
		xmlFree(pszData);

		//get StartProcessTimer
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_STARTPROCESSTIMER);
		m_ulStartProcessTimer = strToStartProcessTimer(pszData);
		m_sStartProcessTimer = pszData;
		xmlFree(pszData);

		//get StopProcessTimer
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_STOPPROCESSTIMER);
		m_ulStopProcessTimer = strToStartProcessTimer(pszData);
		m_sStopProcessTimer = pszData;
		xmlFree(pszData);

		//get ValidDataSetForDownload
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_VALIDDS);

		strcpy(szConfPath, m_sConfPath.c_str());
		strcat(szConfPath, "\\");
		strcat(szConfPath, pszData);
		m_sValidDataSetForDownload = szConfPath;


		//get ValidPPFileForDownload
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_VALIDPP);

		strcpy(szConfPath, m_sConfPath.c_str());
		strcat(szConfPath, "\\");
		strcat(szConfPath, pszData);
		m_sValidPPFileForDownload = szConfPath;

		//m_sValidPPFileForDownload = pszData;
        xmlFree(pszData);

		//get InalidPPFileForDownload
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_INVALIDPP);

		strcpy(szConfPath, m_sConfPath.c_str());
		strcat(szConfPath, "\\");
		strcat(szConfPath, pszData);
		m_sInalidPPFileForDownload = szConfPath;

		//m_sInalidPPFileForDownload = pszData;
        xmlFree(pszData);

		//get ValidPPID1
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_VALIDPPID1);
		m_sValidPPID1 = pszData;
        xmlFree(pszData);

		//get ValidPPID2
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_VALIDPPID2);
		m_sValidPPID2 = pszData;
        xmlFree(pszData);

		//get ValidPPID3
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_VALIDPPID3);
		m_sValidPPID3 = pszData;
        xmlFree(pszData);

		//get InvalidPPID
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_INVALIDPPID);		
		m_sInvalidPPID =pszData;
        xmlFree(pszData);

		//get LimitsVarID value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSVARID);
		m_ulLimitsVarID = strToLimitsVarID(pszData);
		m_sLimitsVarID = pszData;
        xmlFree(pszData);

		//get LimitsMin value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSMIN);
		m_dLimitsMin = strToLimitsMin(pszData);
		m_sLimitsMin = pszData;
        xmlFree(pszData);

		//get LimitsMax value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSMAX);
		m_dLimitsMax = strToLimitsMax(pszData);
		m_sLimitsMax = pszData;
        xmlFree(pszData);

		//get LimitsID1 value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSID1);
		m_chLimitsID1 = strToLimitsID1(pszData);
		m_sLimitsID1 = pszData;
        xmlFree(pszData);

		//get LimitsUpperDB1 value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSUPPERDB1);
		m_dLimitsUpperDB1 = strToLimitsUpperDB1(pszData);
		m_sLimitsUpperDB1 = pszData;
        xmlFree(pszData);

		//get LimitsLowerDB1 value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSLOWERDB1);
		m_dLimitsLowerDB1 = strToLimitsLowerDB1(pszData);
		m_sLimitsLowerDB1 = pszData;
        xmlFree(pszData);

		//get LimitsVarType value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_LIMITSVARTYPE);
		m_sLimitsVarType = pszData;
        xmlFree(pszData);

		//get AlarmID value;
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_ALID1);
		m_ulALID1 = strToALID(pszData);
		m_sALID1 = pszData;
        xmlFree(pszData);

		//get CEProcessEvent1 value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_CEPROCESSEVENT1);
		m_CEProcessEvent1 = strToCEProcessEvent1(pszData);
		m_sCEProcessEvent1 = pszData;
		xmlFree(pszData);

		//get CEProcessEvent2 value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_CEPROCESSEVENT2);
		m_CEProcessEvent2 = strToCEProcessEvent2(pszData);
		m_sCEProcessEvent2 = pszData;
		xmlFree(pszData);

		//get CEProcessRunning value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_CEPROCESSRUNNING);
		m_CEProcessRunning = strToCEProcessRunning(pszData);
		m_sCEProcessRunning = pszData;
		xmlFree(pszData);

		//get MaxSpooledCount value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_MAXSPOOLEDCOUNT);
		m_ulMaxSpooledCount = strToMaxSpooledCount(pszData);
		m_sMaxSpooledCount = pszData;
		xmlFree(pszData);

		//get DSPER value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_DSPER);
		m_sDSPER = pszData;
		xmlFree(pszData);

		//get DSBufferSize value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)szPROP_EQTEST_DSBUFFERSIZE);
		m_ulDSBufferSize = strToDSBufferSize(pszData);
		m_sDSBufferSize = pszData;
		xmlFree(pszData);

		//get AllExecCount value
		pszData = (char*)xmlGetProp(XMLNode, 
			(const xmlChar *)sz_PROP_EQTEXT_ALLEXECCOUNT);
		m_ulAllExecCount = strToMaxSpooledCount(pszData);
		m_sAllExecCount = pszData;
		xmlFree(pszData);

        xmlNodePtr cur = XMLNode->xmlChildrenNode;
		ScriptExecCount prm;
		do
        {
			if (xmlStrcmp(cur->name, (const xmlChar*)szITEM_EQTEST_SCRIPT) == 0)
            {
				 pszData = (char*)xmlGetProp(cur, 
						(const xmlChar *)szPROP_EQTEST_SCRIPT_NAME);
				 
                sName = pszData;
				xmlFree(pszData);

				pszData = (char*)xmlGetProp(cur, (const xmlChar *)szPROP_EQTEST_SCRIPT_EXECCOUNT);
				ulExecCount = strToExecCount(pszData);
				xmlFree(pszData);				
                
				prm.m_sDllName = sName;
				prm.m_ulExecCount = ulExecCount;
				m_lstScriptParams.push_back(prm);
			}        
            cur = cur->next;
        
        }while (cur != NULL);
    }
    catch(CGEMErr&)
    {
        xmlFree(pszData);
        throw;
    }
}



unsigned long TestCfgItem::strToWaitSF(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);
    char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);    
    //validate WaitSF value
    if (*pszStop != '\0' || ulVal < 1|| ulVal > 240)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s, %s", 
            szPROP_EQTEST_WAITSF, pszData, 
            "Expecting a number in [1,240] range.");

        throw CGEMErr(sErrDesc);
    }     
    return ulVal;
}

unsigned long TestCfgItem::strToEstabCommDelay(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);
    char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);    
    //validate EstabCommDelay value
    if (*pszStop != '\0' || ulVal < 1|| ulVal > 120)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s, %s", 
            szPROP_EQTEST_ESTABCOMMDELAY, pszData, 
            "Expecting a number in [1,120] range.");

        throw CGEMErr(sErrDesc);
	}     
    return ulVal;
}

unsigned long TestCfgItem::strToT3(const char* pszData) 
throw (CGEMErr)
{
    assert(pszData);    
	char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);
    //validate T3 value
    if (*pszStop != '\0' || ulVal < 1 || ulVal > 120)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_EQTEST_T3, pszData, 
            "Expecting a number in [1,120] range.");

        throw CGEMErr(sErrDesc);
    }
    
	return ulVal;
}

unsigned long TestCfgItem::strToT6(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);
	//validate T3 value
	if (*pszStop != '\0' || ulVal < 1 || ulVal > 240)
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_EQTEST_T3, pszData, 
			"Expecting a number in [1,240] range.");

		throw CGEMErr(sErrDesc);
	}
	return ulVal;
}



unsigned long TestCfgItem::strToEquipConvTimeout(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);
	//validate T3 value
	if (*pszStop != '\0')
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_EQTEST_EQCONVTIMEOUT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}
	return ulVal;
}

unsigned long TestCfgItem::strToExecCount(const char* pszData)
 throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
    unsigned long ulVal = strtoul(pszData, &pszStop, 10);	
	//validate  ExecCount value
    if (*pszStop != '\0' )
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: wrong %s value: %s. %s", 
            szPROP_EQTEST_SCRIPT_EXECCOUNT, pszData, 
            "Expecting a positive number.");

        throw CGEMErr(sErrDesc);
    }	
    return ulVal;
}

unsigned long TestCfgItem::strToEquipMaxProcessTime(const char* pszData)
throw(CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);

	//validate  ExecCount value
	if (*pszStop != '\0' )
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_EQTEST_SCRIPT_EXECCOUNT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}

	return ulVal;
}
unsigned long TestCfgItem::strToStartProcessTimer(const char* pszData)
throw(CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);

	//validate  ExecCount value
	if (*pszStop != '\0' )
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_EQTEST_SCRIPT_EXECCOUNT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}

	return ulVal;
}
unsigned long TestCfgItem::strToStopProcessTimer(const char* pszData)
throw(CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);

	//validate  ExecCount value
	if (*pszStop != '\0' )
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_EQTEST_SCRIPT_EXECCOUNT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}

	return ulVal;
}

unsigned long TestCfgItem::strToLimitsVarID(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}

double TestCfgItem::strToLimitsMin(const char* pszData)
 throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	double dVal = strtod(pszData, &pszStop);
	return dVal;

}

double TestCfgItem::strToLimitsMax(const char* pszData)
 throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	double dVal = strtod(pszData, &pszStop);
	return dVal;

}

unsigned char TestCfgItem::strToLimitsID1(const char* pszData)
 throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned char chVal = (unsigned char)strtoul(pszData, &pszStop, 10);
	
	//validate LimitsID value
	if (*pszStop != '\0' || chVal < 1 || chVal > 7)
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_EQTEST_LIMITSID1, pszData, 
			"Expecting a number in [1,7] range.");

		throw CGEMErr(sErrDesc);
	}

	return chVal;

}

double TestCfgItem::strToLimitsUpperDB1(const char* pszData)
 throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	double dVal = strtod(pszData, &pszStop);
	return dVal;

}

double TestCfgItem::strToLimitsLowerDB1(const char* pszData)
 throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	double dVal = strtod(pszData, &pszStop);
	return dVal;

}

unsigned long TestCfgItem::strToALID(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	unsigned long ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}

SECS_U4 TestCfgItem::strToCEProcessEvent1(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}

SECS_U4 TestCfgItem::strToCEProcessEvent2(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}

SECS_U4 TestCfgItem::strToCEProcessRunning(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}



unsigned long TestCfgItem::strToMaxSpooledCount(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}

unsigned long TestCfgItem::strToDSBufferSize(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}

unsigned long TestCfgItem::strToAllExecCount(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	return ulVal;
}
