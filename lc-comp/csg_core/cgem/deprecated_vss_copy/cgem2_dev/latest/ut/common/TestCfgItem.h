#ifndef TestCfgItem_h_included
#define TestCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TestCfgItem.h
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
//  Modification history (dd/mm/yyyy):
//
//  Date:           05/04/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added struct ScriptParams , added function getScriptParamsList().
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include"DefFAH.h"
#include "fahapi2.h"
#include "libxml/parser.h"
#include "HostAPI.h"

namespace cgem
{
	const char szITEM_TEST_ROOT[]                       = "TESTCONF";
	const char szITEM_EQTEST_DATA[]                     = "EquipTestData";
	const char szPROP_EQTEST_WAITSF[]                   = "WaitSF";
	const char szPROP_EQTEST_ESTABCOMMDELAY[]           = "EstabCommDelay";
	const char szPROP_EQTEST_T3[]                       = "T3";
	const char szPROP_EQTEST_T6[]						= "T6";
	const char szPROP_EQTEST_EQUIPCONFPATH[]			= "EquipConfPath";
	const char szPROP_EQTEST_EQMAXPROCESSTIME[]			= "EquipmentMaxProcessTime";
	const char szPROP_EQTEST_STARTPROCESSTIMER[]		= "StartProcessTimer";
	const char szPROP_EQTEST_STOPPROCESSTIMER[]			= "StopProcessTimer";
	const char szPROP_EQTEST_VALIDDS[]					= "ValidDataSetForDownload";
	const char szPROP_EQTEST_VALIDPP[]					= "ValidPPFileForDownload";
	const char szPROP_EQTEST_INVALIDPP[]				= "InvalidPPFileForDownload";
	const char szPROP_EQTEST_VALIDPPID1[]				= "ValidPPID1";
	const char szPROP_EQTEST_VALIDPPID2[]				= "ValidPPID2";
	const char szPROP_EQTEST_VALIDPPID3[]				= "ValidPPID3";
	const char szPROP_EQTEST_INVALIDPPID[]				= "InvalidPPID";
	const char szPROP_EQTEST_LIMITSVARID[]				= "LimitsVarID";
	const char szPROP_EQTEST_LIMITSMIN[]				= "LimitsMin";
	const char szPROP_EQTEST_LIMITSMAX[]				= "LimitsMax";
	const char szPROP_EQTEST_LIMITSID1[]				= "LimitsID1";
	const char szPROP_EQTEST_LIMITSUPPERDB1[]			= "LimitsUpperDB1";
	const char szPROP_EQTEST_LIMITSLOWERDB1[]			= "LimitsLowerDB1";
	const char szPROP_EQTEST_LIMITSVARTYPE[]			= "LimitsVarType";
	const char szPROP_EQTEST_ALID1[]					= "ALID1";
	const char szPROP_EQTEST_EQCONVTIMEOUT[]			= "ConversationTimeout";
	const char szPROP_EQTEST_CEPROCESSEVENT1[]          = "CEProcessEvent1";
	const char szPROP_EQTEST_CEPROCESSEVENT2[]          = "CEProcessEvent2";
	const char szPROP_EQTEST_CEPROCESSRUNNING[]         = "CEProcessRunning";
	const char szPROP_EQTEST_MAXSPOOLEDCOUNT[]			= "MaxSpooledCount"; 
	const char szPROP_EQTEST_DSPER[]					= "DSPER";
	const char szPROP_EQTEST_DSBUFFERSIZE[]				= "DSBufferSize";
	const char szPROP_CREATE_RESCFG[]					= "CreateResCfg";
	const char sz_PROP_EQTEXT_ALLEXECCOUNT[]			= "AllExecCount";


	const char szITEM_EQTEST_SCRIPT[]						= "Script";
	const char szPROP_EQTEST_SCRIPT_NAME[]					= "Name";
	const char szPROP_EQTEST_SCRIPT_EXECCOUNT[]				= "ExecCount";

struct TestCfgParam
{
    // host configuration parameters
	const char* pszWaitSF;
    const char* pszEstabCommDelay;
    const char* pszT3;
	const char* pszT6;
	const char* pszEquipConvTimeout;
    const char* pszEquipConfigPath;
	const char* pszEquipMaxProcessTime;
	const char* pszStartProcessTimer;
	const char* pszStopProcessTimer;
	const char* pszValidDataSetForDownload;
	const char* pszValidPPFileForDownload;
	const char* pszInvalidPPFileForDownload;
	const char* pszValidPPID1;
	const char* pszValidPPID2;
	const char* pszValidPPID3;
	const char* pszInvalidPPID;    
	const char* pszLimitsVarID;
	const char* pszLimitsMin;
	const char* pszLimitsMax;
	const char* pszLimitsID1;
	const char* pszLimitsUpperDB1;
	const char* pszLimitsLowerDB1;
	const char* pszLimitsVarType;
	const char* pszALID1;
	const char* pszCEProcessEvent1;
	const char* pszCEProcessEvent2;
	const char* pszCEProcessRunning;
	const char* pszMaxSpooledCount;
	const char* pszDSPER;
	const char* pszDSBufferSize;
	const char* pszResCfg;
	const char* pszAllExecCount;
	TestCfgParam()
    {
        pszWaitSF = NULL;
        pszEstabCommDelay = NULL;
        pszT3 = NULL;
		pszT6 = NULL;
		pszEquipConvTimeout = NULL;
		pszEquipConfigPath = NULL;
		pszEquipMaxProcessTime = NULL;
		pszStartProcessTimer = NULL;
		pszStopProcessTimer = NULL;
		pszValidDataSetForDownload = NULL;
		pszValidPPFileForDownload = NULL;
		pszInvalidPPFileForDownload = NULL;
		pszValidPPID1 = NULL;
		pszValidPPID2 = NULL;
		pszValidPPID3 = NULL;
		pszInvalidPPID = NULL;
		pszLimitsVarID = NULL;
		pszLimitsMin = NULL;
		pszLimitsMax = NULL;
		pszLimitsID1 = NULL;
		pszLimitsUpperDB1 = NULL;
		pszLimitsLowerDB1 = NULL;
		pszLimitsVarType = NULL;
		pszALID1 = NULL;
		pszCEProcessEvent1 = NULL;
		pszCEProcessEvent2 = NULL;
		pszCEProcessRunning = NULL;
		pszMaxSpooledCount = NULL;
		pszDSPER = NULL;
		pszDSBufferSize = NULL;
		pszResCfg = NULL; 
		pszAllExecCount = NULL;
	}
};
struct ScriptExecCount
{
	std::string m_sDllName;
	unsigned long m_ulExecCount;
};




/**
* Reads and keeps information about equipment test configuration item.
*/


class TestCfgItem  
{
public:
    
    /**
    * Constructor.
    */
    TestCfgItem(const TestCfgParam& TestParam);

    /**
    * Constructor.
    *
    * @param    XMLNode reference to xmlNodePtr object, which represents the 
    *           current node in configuration file.
    *
    * @throws   CGEMErr exception if configuration data is invalid.
    */
    TestCfgItem(const xmlNodePtr& XMLNode, const TCHAR* pszConfPath) throw (CGEMErr);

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
    TestCfgItem(const char* pszConfigFile) throw (CGEMErr);

    /**
    * Saves the host configuration data in XML file.
    *
    * @param    pszXMLFileName pointer to zero terminated string, which 
    *           represents the XML file's full name.
    *
    * @throws   CGEMErr exception if configuration file content is 
    *           invalid.
    */
    void saveAsXML(const char* pszXMLFileName) throw (CGEMErr);
    
    /**
    * Destructor.
    */
    virtual ~TestCfgItem(){;}
    
    /**
    * Gets Wait for Stream and Function timeout value (in seconds).
    *
    * @return   Wait for Stream and Function timeout value.
    */
    unsigned long getWaitSF() const 
    {
        return m_ulWaitSF;
    }

    /**
    * Gets Establish Communications delay timeout value (in seconds).
    *
    * @return   Establish Communications delay timeout value.
    */
    unsigned long getEstabCommDelay() const 
    {
        return m_ulEstabCommDelay;
    }
   
    /**
    * Gets Equipment T3 timeout value (in seconds).
    *
    * @return   Equipment T3 timeout value.
    */
    unsigned long getT3Value() const 
    {
        return m_ulT3;
    }

	/**
	* Gets Equipment T6 timeout value (in seconds).
	*
	* @return   Equipment T3 timeout value.
	*/
	unsigned long getT6Value() const 
	{
		return m_ulT6;
	}


	/**
	* Gets EquipmentConversationTimeout value (in seconds).
	*
	* @return   EquipmentConversationTimeout value.
	*/
	unsigned long getEqConvTimeoutValue() const 
	{
		return m_ulEquipmentConvTimeout;
	}

	
	/**
	* Gets Equipment configuration path.
	*
	* @return  m_sEquipConfigPath value.
	*/	
	const char* getEquipConfigPath() const
	{
		
		return m_sEquipConfigPath.c_str();
	}

	/**
	* Gets EquipmentMaxProcessTime value.
	*
	* @return   EquipmentMaxProcessTime value.
	*/
	unsigned long getEQMaxProcessTime() const 
	{
		return m_ulEquipmentMaxProcessTime;
	}
	/**
	* Gets StartProcessTimer value.
	*
	* @return   StartProcessTimer value.
	*/
	unsigned long getStartProcessTimer() const 
	{
		return m_ulStartProcessTimer;
	}
	/**
	* Gets StopProcesTimer value.
	*
	* @return   StopProcesTimer value.
	*/
	unsigned long getStopProcessTimer() const 
	{
		return m_ulStopProcessTimer;
	}
	/**
	* Gets ValidPPFileForDownload.
	*
	* @return  m_sValidDataSetForDownload value.
	*/	
	const char* getValidDataSetForDownload() const
	{

		return m_sValidDataSetForDownload.c_str();
	}
	/**
	* Gets ValidPPFileForDownload.
	*
	* @return  m_sValidPPFileForDownload value.
	*/	
	const char* getValidPPFileForDownload() const
	{
		
		return m_sValidPPFileForDownload.c_str();
	}
	/**
	* Gets InvalidPPFileForDownload value.
	*
	* @return  m_sValidPPFileForDownload value.
	*/	
	const char* getInvalidPPFileForDownload() const
	{
		return m_sInalidPPFileForDownload.c_str();
	}
	
	/**
	* Gets ValidPPID1 value.
	*
	* @return  m_sValidPPID1 value.
	*/	
	const char* getValidPPID1() const
	{
		return m_sValidPPID1.c_str();
	}
	/**
	* Gets ValidPPID2 value.
	*
	* @return  m_sValidPPID2 value.
	*/	
	const char* getValidPPID2() const
	{
		return m_sValidPPID2.c_str();
	}

	/**
	* Gets ValidPPID3 value.
	*
	* @return  m_sValidPPID3 value.
	*/	
	const char* getValidPPID3() const
	{
		return m_sValidPPID3.c_str();
	}

	/**
	* Gets Invalid value.
	*
	* @return  m_sInvalidPPID value.
	*/	
	const char* getInvalid() const
	{
		return m_sInvalidPPID.c_str();
	}

	/**
	* Gets LimitsVarID value.
	*
	* @return  ulLimitsVarID value.
	*/
	unsigned long getLimitsVarIDValue() const 
	{
		return m_ulLimitsVarID;
	}
	/**
	* Gets LimitsMin value.
	*
	* @return  m_dLimitsMin value.
	*/
	double getLimitsMinValue() const 
	{
		return m_dLimitsMin;
	}

	/**
	* Gets  LimitsMax value.
	*
	* @return  m_dLimitsMax value.
	*/
	double getLimitsMaxValue() const 
	{
		return m_dLimitsMax;
	}

	/**
	* Gets  LimitsID1 value.
	*
	* @return  m_chLimitsID1 value.
	*/
	unsigned char getLimitsID1Value() const 
	{
		return m_chLimitsID1;
	}
	/**
	* Gets  LimitsUpperDB1 value.
	*
	* @return  m_dLimitsUpperDB1 value.
	*/
	double getLimitsUpperDB1Value() const 
	{
		return m_dLimitsUpperDB1;
	}
	/**
	* Gets  LimitsLowerDB1 value.
	*
	* @return  m_dLimitsLowerrDB1 value.
	*/
	double getLimitsLowerDB1Value() const 
	{
		return m_dLimitsLowerDB1;
	}
	/**
	* Gets LimitsVarType value.
	*
	* @return  m_sLimitsVarType value.
	*/	
	const char* getLimitsVarType() const
	{
		return m_sLimitsVarType.c_str();
	}
	/**
	* Gets ALID value.
	*
	* @return  ALID value.
	*/
	unsigned long getALID1() const 
	{
		return m_ulALID1;
	}

	/**
	* Gets CEProcessEvent1 value.
	*
	* @return  CEProcessEvent1 value.
	*/
	SECS_U4 getCEProcessEvent1() const 
	{
		return m_CEProcessEvent1;
	}

	/**
	* Gets CEProcessEvent2 value.
	*
	* @return  CEProcessEvent2 value.
	*/
	SECS_U4 getCEProcessEvent2() const 
	{
		return m_CEProcessEvent2;
	}

	/**
	* Gets CEProcessRunning value.
	*
	* @return  CEProcessRunning value.
	*/
	SECS_U4 getCEProcessRunning() const 
	{
		return m_CEProcessRunning;
	}

	/**
	* Gets MaxSpooledCount value ().
	*
	* @return  MaxSpooledCount.
	*/
	unsigned long getMaxSpooledCount() const 
	{
		return m_ulMaxSpooledCount;
	}

	/**
	* Gets DSPER value.
	*
	* @return  m_sDSPER value.
	*/	
	const char* getDSPER() const
	{
		return m_sDSPER.c_str();
	}
	/**
	* Gets DSBufferSize value.
	*
	* @return  m_sDSBufferSize value.
	*/	
	unsigned long  getDSBufferSize() const
	{
		return m_ulDSBufferSize;
	}

	/**
	* Gets AllExecCount value.
	*
	* @return  m_sAllExecCount value.
	*/	
	unsigned long  getAllExecCount() const
	{
		return m_ulAllExecCount;
	}
	/**
	* Gets scripts parameters.
	*
	* @return  reference to m_lstScriptParams .
	*/	

	const std::list<ScriptExecCount>& getScriptParamsList() const
	{
		return m_lstScriptParams;
	}
    
	std::string m_sConfPath;
private:
    
    void loadXML(const char* pszConfigFile) throw (CGEMErr);
    void parseContent(const xmlNodePtr& XMLNode) throw (CGEMErr);

    static unsigned long strToWaitSF(const char* pszData) throw (CGEMErr);
    static unsigned long strToEstabCommDelay(const char* pszData) throw (CGEMErr);
    static unsigned long strToT3(const char* pszData) throw (CGEMErr);
	static unsigned long strToT6(const char* pszData); 
	static unsigned long strToEquipConvTimeout(const char* pszData); 
	static unsigned long strToExecCount ( const char* pszData ) throw (CGEMErr);
	static unsigned long strToEquipMaxProcessTime(const char* pszData);
	static unsigned long strToStartProcessTimer(const char* pszData);
	static unsigned long strToStopProcessTimer(const char* pszData);
	static unsigned long strToLimitsVarID(const char* pszData) throw (CGEMErr);
	static double strToLimitsMin(const char* pszData) throw (CGEMErr);
	static double strToLimitsMax(const char* pszData) throw (CGEMErr);
	static unsigned char strToLimitsID1(const char* pszData) throw (CGEMErr);
	static double strToLimitsUpperDB1(const char* pszData) throw (CGEMErr);
	static double strToLimitsLowerDB1(const char* pszData) throw (CGEMErr);
	static unsigned long strToALID(const char* pszData) throw (CGEMErr);
	static SECS_U4 strToCEProcessEvent1(const char* pszData) throw (CGEMErr);
	static SECS_U4 strToCEProcessEvent2(const char* pszData) throw (CGEMErr);
	static SECS_U4 strToCEProcessRunning(const char* pszData) throw (CGEMErr);
	static unsigned long strToMaxSpooledCount(const char* pszData) throw(CGEMErr);
	unsigned long strToDSBufferSize(const char* pszData) throw(CGEMErr);
	static unsigned long strToAllExecCount(const char* pszData) throw(CGEMErr);

    unsigned long m_ulWaitSF;
    std::string m_sWaitSF;

    unsigned long m_ulEstabCommDelay;
    std::string m_sEstabCommDelay;

    unsigned long m_ulT3;
    std::string m_sT3;

	unsigned long m_ulT6;
	std::string m_sT6;

	unsigned long m_ulEquipmentConvTimeout;
	std::string m_sEquipmentConvTimeout;
	
	std::string	m_sEquipConfigPath;

	unsigned long m_ulEquipmentMaxProcessTime;
	std::string m_sEquipmentMaxProcessTime;
	
	unsigned long m_ulStartProcessTimer;
	std::string m_sStartProcessTimer;
	
	unsigned long m_ulStopProcessTimer;
	std::string m_sStopProcessTimer;
	
	//data set parameters
	std::string m_sValidDataSetForDownload;

	// process program parameters
	std::string m_sValidPPFileForDownload;
	std::string m_sInalidPPFileForDownload;
	std::string m_sValidPPID1;
	std::string m_sValidPPID2;
	std::string m_sValidPPID3;
	std::string m_sInvalidPPID;

	// limits monitoring parameters
	unsigned long m_ulLimitsVarID;
	std::string m_sLimitsVarID;
	double m_dLimitsMin;
	std::string m_sLimitsMin;
	double m_dLimitsMax;
	std::string m_sLimitsMax;
	unsigned char m_chLimitsID1;
	std::string m_sLimitsID1;
	double m_dLimitsUpperDB1;
	std::string m_sLimitsUpperDB1;
	double m_dLimitsLowerDB1;
	std::string m_sLimitsLowerDB1;
	std::string m_sLimitsVarType;

	unsigned long m_ulALID1;
	std::string m_sALID1;

	SECS_U4  m_CEProcessEvent1;
	std::string  m_sCEProcessEvent1;
	SECS_U4  m_CEProcessEvent2;
	std::string  m_sCEProcessEvent2;
    SECS_U4 m_CEProcessRunning;
	std::string m_sCEProcessRunning;

	unsigned long m_ulMaxSpooledCount;
	std::string m_sMaxSpooledCount;

	std::string m_sDSPER;

	unsigned long m_ulDSBufferSize;
	std::string m_sDSBufferSize;

	unsigned long m_ulAllExecCount;
	std::string m_sAllExecCount;

	
	
	std::list<ScriptExecCount> m_lstScriptParams;
};
};

#endif // #ifndef TestCfgItem_h_included
