#ifndef ResCfgItem_h_included
#define ResCfgItem_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ResCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/11/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//#include"DefFAH.h"
#include "fahapi2.h"
#include "libxml/parser.h"
#include "HostAPI.h"

namespace cgem
{

const char szITEM_RES_ROOT[]                       = "TESTRESCONF";
const char szITEM_SCRIPT[]							= "Script";
const char szPROP_SCRIPT_NAME[]				        = "Name";
const char szPROP_SCRIPT_EXECCOUNT[]			    = "ExecCount";
const char szPROP_SCRIPT_PASSCOUNT[]				= "PassCount";
const char szPROP_SCRIPT_FAILCOUNT[]				= "FailCount";

struct ResCfgParam
{
	// result configuration parameters
	std::string m_sName;
	int  m_iExecCount;
	int m_iPassCount;
	int m_iFailCount;	
	
};

/**
* Reads and keeps information about equipment test configuration item.
*/

class ResCfgItem  
{
public:
    
    /**
    * Constructor.
    */
	ResCfgItem(){;};
	
    /**
    * Constructor. Loads configuration file, parses its content and 
    * stores configuration data internally.
    *
    * @param    pszConfigFile pointer to zero terminated string, which 
    *           represents configuration file full name.
    *
    * @throws   CGEMErr exception if configuration file content is 
    *           invalid.
    */	
	 void saveAsXML(const char* pszXMLFileName) throw (CGEMErr);
    
	/**
	* Saves the host configuration data in XML file.
	*
	* @param      pszXMLFileName pointer to zero terminated string, which 
	*             represents the XML file's full name.
	*			  XMLNode reference to current node.
	*
	* @throws   CGEMErr exception if configuration file content is 
	*           invalid.
	*/
	
	/**
    * Destructor.
    */
    virtual ~ResCfgItem(){;}
	/**
	* Gets Script name value.
	*
	* @return  Script Name value.
	*/
	const char*  getScriptName() const 
	{
		return m_sScriptName.c_str();
	}

	/**
	* Gets ExecCount value.
	*
	* @return  ExecCount value.
	*/
	unsigned long getExecCount() const 
	{
		return m_ulExecCount;
	}

	/**
	* Gets PassCount value ().
	*
	* @return  PassCount value.
	*/
	unsigned long getPassCount() const 
	{
		return m_ulPassCount;
	}

	/**
	* Gets FailCount value.
	*
	* @return  FailCount value.
	*/	
	unsigned long getFailCount() const
	{
		return m_ulFailCount;
	}
	
	/**
	* Sets Script name value.
	*
	*/
	void  setScriptName(const char* pszScriptName)
	{
		m_sScriptName = pszScriptName;
	}

	/**
	* Sets ExecCount value.
	*
	*/
	void setExecCount(unsigned long ulExecCount)
	{
		m_ulExecCount = ulExecCount;
	}

	/**
	* Sets PassCount value ().
	*
	*/
	void setPassCount(unsigned long ulPassCount)
	{
		 m_ulPassCount = ulPassCount;
	}

	/**
	* Sets FailCount value.
	*
	*/	
	void setFailCount(unsigned long ulFailCount) 
	{
		m_ulFailCount = ulFailCount;
	}
	void insertParam(ResCfgParam& param)
	{
		std::list<ResCfgParam>::iterator iter;
		bool bFound = false;
		for(iter = m_lstResCfgParams.begin(); iter != m_lstResCfgParams.end(); iter++)
		{
			if((*iter).m_sName == param.m_sName)
			{
				(*iter).m_iExecCount += param.m_iExecCount;
				(*iter).m_iPassCount += param.m_iPassCount;
				(*iter).m_iFailCount += param.m_iFailCount;
				bFound = true;
				break;
			}			
		}
		if(!bFound)
		{
			m_lstResCfgParams.push_back(param);

		}
		
	}
	
	const std::list<ResCfgParam>& getResCfgParams()
	{
		return m_lstResCfgParams;
	}
	private:
	
	static unsigned long strToExecCount(const char* pszData) throw (CGEMErr);
    static unsigned long strToPassCount(const char* pszData) throw (CGEMErr);
    static unsigned long strToFailCount(const char* pszData) throw (CGEMErr);
 
	std::string	m_sScriptName;
		
	unsigned long m_ulExecCount;
	std::string m_sExecCount;

	unsigned long m_ulPassCount;
	std::string m_sPassCount;

	unsigned long m_ulFailCount;
	std::string m_sFailCount;	

	std::list<ResCfgParam> m_lstResCfgParams;
};
};

#endif // #ifndef ResCfgItem_h_included
