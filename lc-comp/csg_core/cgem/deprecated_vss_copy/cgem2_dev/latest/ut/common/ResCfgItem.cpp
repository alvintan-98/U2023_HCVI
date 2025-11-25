//-----------------------------------------------------------------------------
//
//  Workfile:       ResCfgItem.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/11/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ResCfgItem class implementation.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/11/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "ResCfgItem.h"
#include "strMisc.h"
#include <cassert>


#ifdef WIN32
    #include <direct.h>
#else
    #include <unistd.h>
#endif

using namespace cgem;


void ResCfgItem::saveAsXML(const char* pszXMLFileName) 
throw (CGEMErr)
{
	xmlDocPtr doc; 
	
	doc = xmlNewDoc((const xmlChar *)"1.0");
	//creating document root
	doc->children = xmlNewDocNode(doc, NULL, 
		(const xmlChar *)szITEM_RES_ROOT, NULL);
	
	//creating document item
	std::list<ResCfgParam>::iterator iter;
	ResCfgParam param;
	char buffer[20];
	
	for(iter = m_lstResCfgParams.begin(); iter != m_lstResCfgParams.end(); iter++)
	{
		param = (*iter);
		xmlNodePtr cur = xmlGetLastChild(doc->children);
		cur = xmlNewChild(doc->children, NULL, 
			(const xmlChar *)szITEM_SCRIPT, NULL);
		//creating item parameters(properties)
		xmlSetProp(cur, (const xmlChar *)szPROP_SCRIPT_NAME, 
			(const xmlChar *)param.m_sName.c_str());
		
		_itoa(param.m_iExecCount, buffer, 10);
		xmlSetProp(cur, (const xmlChar *)szPROP_SCRIPT_EXECCOUNT, 
			(const xmlChar *)buffer);
	
		_itoa(param.m_iPassCount, buffer, 10);
		xmlSetProp(cur, (const xmlChar *)szPROP_SCRIPT_PASSCOUNT, 
			(const xmlChar *)buffer);
		
		_itoa(param.m_iFailCount, buffer, 10);
		xmlSetProp(cur, (const xmlChar *)szPROP_SCRIPT_FAILCOUNT, 
			(const xmlChar *)buffer);

	}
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



unsigned long ResCfgItem::strToExecCount(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	if (*pszStop != '\0' )
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_SCRIPT_EXECCOUNT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}	
	return ulVal;
}

unsigned long ResCfgItem::strToPassCount(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	if (*pszStop != '\0' )
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_SCRIPT_PASSCOUNT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}	
	return ulVal;
}


unsigned long ResCfgItem::strToFailCount(const char* pszData) 
throw (CGEMErr)
{
	assert(pszData);
	char* pszStop = NULL; 
	SECS_U4 ulVal = strtoul(pszData, &pszStop, 10);
	if (*pszStop != '\0' )
	{
		std::string sErrDesc;
		format(sErrDesc, "Error: wrong %s value: %s. %s", 
			szPROP_SCRIPT_FAILCOUNT, pszData, 
			"Expecting a positive number.");

		throw CGEMErr(sErrDesc);
	}	
	return ulVal;
}

