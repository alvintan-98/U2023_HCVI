//-----------------------------------------------------------------------------
//
//  Workfile:       EquipCfg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           21/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file parser and
//                  GEM equipment database
//
//-----------------------------------------------------------------------------
//
//  Modification history:

//  Date:           24 May, 2005
//  Author:         Armen Margaryan
//  Comment:        Correction in deleteReport function, if there is no linked 
//                  report to event, but the report exist we also need to delete
//                  this  report from m_mapCERep map.

//  Date:           23 May, 2005
//  Author:         Armen Margaryan
//  Comment:        Corection in annonated reports, added <L2> before VID in
//                  prepareIndividualReport() function.
//
//  Date:           19 Feb, 2005
//  Author:         Armen Margaryan
//  Comment:        Collection Events, Alarms and Trace Reports now are always 
//                  using sendSECSMsg() instead of postSECSMsg() function,
//                  which means that they wait for reply if required.
//
//  Date:           21/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "EquipCfg.h"
#include "VarMaterialize.h"
#include "strMisc.h"
#include "RC2Equip.h"
#include "EquipDrvMgr.h"

//#include "Logger.h"

EquipCfg::EquipCfg()
{
    m_pECNVM = NULL;
    m_pALNVM = NULL;
    m_pCENVM = NULL;
    m_pRPTNVM = NULL;
    m_pLIMNVM = NULL;

    m_pDrvCfg = NULL;

    m_DATAID = 1;
  
    m_pThreadLimit = NULL;
    m_bTerminate = false;
}

EquipCfg::~EquipCfg()
{
    terminate();
}

void EquipCfg::terminate()
{
    cleanup();
}

void EquipCfg::init(const char* pszConfigFile) 
throw (CGEMErr)
{
    cleanup();

    m_bTerminate = false;
    LIBXML_TEST_VERSION
        
    xmlDocPtr doc;
    xmlNodePtr cur;
    
    xmlLineNumbersDefault(1);
    doc = xmlParseFile(pszConfigFile);
        
    if (doc == NULL ) 
    {
		cleanup();
        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document", pszConfigFile);

        throw CGEMErr(sErrDesc);
    }
    
     //Validate XML
    xmlValidCtxt cvp;
    
    cvp.userData = (void*) NULL;
    cvp.error    = (xmlValidityErrorFunc) NULL;
    cvp.warning  = (xmlValidityWarningFunc) NULL;
    if (!xmlValidateDocument(&cvp, doc))
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is an invalid XML file", pszConfigFile);
        throw CGEMErr(sErrDesc);
    }
 
    cur = xmlDocGetRootElement(doc);
    
    if (cur == NULL) 
    {
		cleanup();
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document, empty document", 
            pszConfigFile);

        throw CGEMErr(sErrDesc);
    }
    
    if (xmlStrcmp(cur->name, (const xmlChar *) "GEMCONF")) 
    {
		cleanup();
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document, wrong document", 
            pszConfigFile);

        throw CGEMErr(sErrDesc);
    }

    cur = cur->xmlChildrenNode;
    while (cur != NULL)
    {
        if (xmlStrcmp(cur->name, (const xmlChar *) "DEVICE") == 0)
        {
            //processing HSMS driver's parameters
            try
            {
                m_pDrvCfg = new DrvCfgItem(cur);  
            }
            catch (CGEMErr) 
            {
				cleanup();
                xmlFreeDoc(doc);
                throw;
            }
        }

        if (xmlStrcmp(cur->name, (const xmlChar *) "EC") == 0)
        {
            //processing equipment constants
            try
            {
                ECCfgItem* pItem = new ECCfgItem(cur);  
                addVarToDB(pItem);

            }
            catch (CGEMErr) 
            {
				cleanup();
                xmlFreeDoc(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *) "SV") == 0)
        {
            //processing status variables
            try
            {
                SVCfgItem* pItem = new SVCfgItem(cur);  
                addVarToDB(pItem);
            }
            catch (CGEMErr) 
            {
				cleanup();
                xmlFreeDoc(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *) "DV") == 0)
        {
            //processing data variables
            try
            {
                DVCfgItem* pItem = new DVCfgItem(cur);  
                addVarToDB(pItem);
            }
            catch (CGEMErr) 
            {
				cleanup();
                xmlFreeDoc(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *) "AL") == 0)
        {
            //processing alarms
            try
            {
                ALCfgItem* pItem = new ALCfgItem(cur);  
                addALToDB(pItem);
            }
            catch (CGEMErr) 
            {
				cleanup();
                xmlFreeDoc(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *) "CE") == 0)
        {
            //processing collection events
            try
            {
                CECfgItem* pItem = new CECfgItem(cur);  
                addCEToDB(pItem);
            }
            catch (CGEMErr) 
            {
				cleanup();
                xmlFreeDoc(doc);
                throw;
            }
        }
        else
        {
            //do nothing
        }
        if (cur)
        {
            cur = cur->next;
        }
    }   

	try
	{
		// init non-volatile storage
		initNVM();

		//init variables

		//init GemEventsEnabled variable
		updateEventsEnabledVar();

		//init GemAlarmsEnabled variable
		updateAlarmsEnabledVar();

		//init GemAlarmsSet variable
		updateAlarmsSetVar();

		//perform whole database validation, this
		//includes :
		// 1.checking presence of "built-in" objects
		// 2.checking of alarms for cross-referenced event names
		validateDataBase();
	}
	catch(CGEMErr)
	{
		xmlFreeDoc(doc);
		cleanup();
		throw;
	}

    //create limits monitoring thread
    try 
    {
        m_pThreadLimit = new Thread(monitorLimitsThread, this);
    }
    catch(SyncError::SyncError)
    {
		cleanup();
        xmlFreeDoc(doc);
        throw CGEMErr("Unable to create limits monitoring thread");   
    }

    if (doc)
    {
        xmlFreeDoc(doc);
    }
}

void EquipCfg::initECNVM() 
throw (CGEMErr)
{
    //EC NVM initialisation
    m_pECNVM = new CfgNVM();

    if (m_pECNVM)
    {
        std::string sFileName = m_pDrvMgr->getRTPath() + ECNVM_FILE;
        m_pECNVM->init(sFileName.c_str());

        uint32 uiCount = 0;
        uint32 uiActualCount = m_pECNVM->getItemsCount();

        while (uiActualCount != uiCount)
        {
            VID uiID;
            CDataItem di;

            m_pECNVM->getNextItem(uiID, di);
            
            try 
            {
                VarCfgItem* pVar = getVar(uiID);
                if(pVar->getVarType() == cgEC)
                {
                    pVar->setValue(di);
                }
                else
                {
                    std::string sErrDesc;
                    format(sErrDesc, "NVM contains variable ID=%u, " \
                        "which is not an EC var", uiID);

                    throw CGEMErr(sErrDesc);
                }

            }
            catch (CGEMErr) 
            {   
                delete m_pECNVM;
                m_pECNVM = NULL;

                throw;
            }   
            catch (SECSError::SECS_error) 
            {   
                delete m_pECNVM;
                m_pECNVM = NULL;
                
                throw CGEMErr("Unable to read from equipment constants NVM file, "\
                    "wrong data stored");
                
            } 
            ++uiCount;
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Memory allocation for m_pECNVM error");
        throw CGEMErr(sErrDesc);
    }
}

void EquipCfg::initALNVM() 
throw (CGEMErr)
{
     //AL NVM initialisation
    m_pALNVM = new CfgNVM();

    if (m_pALNVM)
    {
        std::string sFileName = m_pDrvMgr->getRTPath() + ALNVM_FILE;
        m_pALNVM->init(sFileName.c_str());

        uint32 uiCount = 0;
        uint32 uiActualCount = m_pALNVM->getItemsCount();

        while (uiActualCount != uiCount)
        {
            VID uiID;
            CDataItem di;

            m_pALNVM->getNextItem(uiID, di);
            
            try 
            {
                ALCfgItem* pAlarm = getAL(uiID);
                di.GetFirstValue(SEMI_L, NULL);

                bool bEnableStatus = false;
                di.GetNextValue(SEMI_BOOL, &bEnableStatus);
                        
                pAlarm->setEnableStatus(bEnableStatus);
            }
            catch (CGEMErr) 
            {   
                delete m_pALNVM;
                m_pALNVM = NULL;

                throw;
            } 
            catch (SECSError::SECS_error) 
            {   
                delete m_pALNVM;
                m_pALNVM = NULL;
                
                throw CGEMErr("Unable to read from alarms NVM file, "\
                    "wrong data stored");
                
            }   
            ++uiCount;
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Memory allocation for m_pALNVM error");
        throw CGEMErr(sErrDesc);
    }

}

void EquipCfg::initCENVM() 
throw (CGEMErr)
{
    //CE NVM initialisation
    m_pCENVM = new CfgNVM();

    if (m_pCENVM)
    {
        std::string sFileName = m_pDrvMgr->getRTPath() + CENVM_FILE;
        m_pCENVM->init(sFileName.c_str());

        uint32 uiCount = 0;
        uint32 uiActualCount = m_pCENVM->getItemsCount();

        while (uiActualCount != uiCount)
        {
            VID uiID;
            ListVID lstRPTID;

            CDataItem di;

            m_pCENVM->getNextItem(uiID, di);
            
            try 
            {

                //the report is kept in the following format
                //<L[2]
                //  <BOOLEAN bIsEnabled
                //  <L[n]
                //      <U4 RPTID1>
                //      <U4 RPTID2>
                //      ---------
                //      <U4 RPTIDn>
                //  >
                //>.

                SECS_COUNT nCount = di.GetFirstValue(SEMI_L, NULL);
                if (nCount == 2)
                {
                    bool bIsEnabled = false;
                    di.GetNextValue(SEMI_BOOL, &bIsEnabled);
                    
                    CECfgItem* pEvent = getCE(uiID);
                    pEvent->setEnableStatus(bIsEnabled);

                    SECS_COUNT nRPTIDCount = di.GetNextValue(SEMI_L, NULL);

                    for (SECS_COUNT i = 0; i < nRPTIDCount ; ++i)
                    {
                        RPTID uiRptID;
                        di.GetNextValue(SEMI_U4, &uiRptID);
                        lstRPTID.push_back(uiRptID);
                    }

                    PairRep val(uiID, lstRPTID);
                    std::pair<MapRep::iterator, bool> p1 = m_mapCERep.insert(val);
                }
                else
                {
                    std::string sErrDesc;
                    format(sErrDesc, "Wrong data in CE NVM found");
                    throw CGEMErr(sErrDesc);
                }
            }
            catch (CGEMErr) 
            {   
                delete m_pCENVM;
                m_pCENVM = NULL;

                throw;
            }   
            catch (SECSError::SECS_error) 
            {   
                delete m_pCENVM;
                m_pCENVM = NULL;
                
                throw CGEMErr("Unable to read from collection events NVM file, "\
                    "wrong data stored");
                
            }   
            ++uiCount;
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Memory allocation for m_pCENVM error");
        throw CGEMErr(sErrDesc);
    }
}

void EquipCfg::initRPTNVM()
throw (CGEMErr)
{
    //RPT NVM initialisation
    m_pRPTNVM = new CfgNVM();

    if (m_pRPTNVM)
    {
        std::string sFileName = m_pDrvMgr->getRTPath() + RPTNVM_FILE;
        m_pRPTNVM->init(sFileName.c_str());

        uint32 uiCount = 0;
        uint32 uiActualCount = m_pRPTNVM->getItemsCount();

        while (uiActualCount != uiCount)
        {
            VID uiID = 0;
            ListVID lstVID;

            CDataItem di;
            m_pRPTNVM->getNextItem(uiID, di);
            
            try 
            {
                //the report is kept in the following format
                //  <L[n]
                //      <U4 VID1>
                //      <U4 VID2>
                //      ---------
                //      <U4 VIDn>
                //  >.

                SECS_COUNT nVIDCount = di.GetFirstValue(SEMI_L, NULL);
                
                for (SECS_COUNT i = 0; i < nVIDCount; ++i)
                {
                    VID uiVarID = 0;
                    di.GetNextValue(SEMI_U4, &uiVarID);
                    lstVID.push_back(uiVarID);
                }

                PairRep val(uiID, lstVID);
                std::pair<MapRep::iterator, bool> p1 = m_mapRep.insert(val);

            }
            catch (CGEMErr) 
            {   
                delete m_pRPTNVM;
                m_pRPTNVM = NULL;

                throw;
            }   
            catch (SECSError::SECS_error) 
            {   
                delete m_pRPTNVM;
                m_pRPTNVM = NULL;
                
                throw CGEMErr("Unable to read from reports NVM file, "\
                    "wrong data stored");
                
            }   
            ++uiCount;
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Memory allocation for m_pCENVM error");
        throw CGEMErr(sErrDesc);
    }
}

void EquipCfg::initLIMNVM() 
throw (CGEMErr)
{
    //LIMITS NVM initialisation
    m_pLIMNVM = new CfgNVM();

    if (m_pLIMNVM)
    {
        
        std::string sFileName = m_pDrvMgr->getRTPath() + LIMNVM_FILE;
        m_pLIMNVM->init(sFileName.c_str());

        uint32 uiCount = 0;
        uint32 uiActualCount = m_pLIMNVM->getItemsCount();

        while (uiActualCount != uiCount)
        {
            VID uiID = 0;
            CDataItem di;

            m_pLIMNVM->getNextItem(uiID, di);
            
            try 
            {
                //the limits are stored in the following format
                //  <L[n]
                //    <L[2]
                //      <LIMITID 1>
                //      <L[2]
                //        <UPPERDB 1>
                //        <LOWERDB 1>
                //      >
                //    >
                //    ---------------
                //    <L[2]
                //      <LIMITID n>
                //      <L[0 or 2]
                //        <UPPERDB n>
                //        <LOWERDB n>
                //      >
                //    >
                //  >.

                ListLimit lstLIM;

                SECS_COUNT nLimitsCount = di.GetFirstValue(SEMI_L, NULL);
                for (SECS_COUNT i = 0; i < nLimitsCount; ++i)
                {
                    SECS_COUNT nCount = di.GetNextValue(SEMI_L, NULL);

                    if (nCount == 2)
                    {
                        LIMID lid = 0;
                        di.GetNextValue(SEMI_B, &lid);
                        
                        nCount = di.GetNextValue(SEMI_L, NULL);
                        if (nCount == 2)
                        {

                            LimitPrm* pLimitPrm = new LimitPrm;

                            //Reading UPPERDB and LOWERDB
                            eSEMISecsType type = di.GetNextDataType();

                            if (type == SEMI_BOOL)
                            {
                                SECS_BOOL bVal = false;

                                di.GetNextValue(type, &bVal);
                                pLimitPrm->diUpperDB.SetFirstValue(type, &bVal, 1);

                                bVal = false;
                                di.GetNextValue(type, &bVal);
                                pLimitPrm->diLowerDB.SetFirstValue(type, &bVal, 1);
                            }
                            else if (CDataItem::IsDataTypeInGroup(type, SEMI_GI))
                            {
                                SECS_I8 iVal = 0;
                                
                                di.GetNextValue(type, &iVal);
                                pLimitPrm->diUpperDB.SetFirstValue(type, &iVal, 1);
                            
                                iVal = 0;
                                di.GetNextValue(type, &iVal);
                                pLimitPrm->diLowerDB.SetFirstValue(type, &iVal, 1);

                            }
                            else if (CDataItem::IsDataTypeInGroup(type, SEMI_GF))
                            {
                                if (type == SEMI_F4)
                                {
                                    SECS_F4 fVal = 0;

                                    di.GetNextValue(type, &fVal);
                                    pLimitPrm->diUpperDB.SetFirstValue(type, &fVal, 1);

                                    fVal = 0;
                                    di.GetNextValue(type, &fVal);
                                    pLimitPrm->diLowerDB.SetFirstValue(type, &fVal, 1);
                                }
                                else
                                {
                                    SECS_F8 fVal = 0;

                                    di.GetNextValue(type, &fVal);
                                    pLimitPrm->diUpperDB.SetFirstValue(type, &fVal, 1);

                                    fVal = 0;
                                    di.GetNextValue(type, &fVal);
                                    pLimitPrm->diLowerDB.SetFirstValue(type, &fVal, 1);
                                }
                            }
                            else if (CDataItem::IsDataTypeInGroup(type, SEMI_GU))
                            {
                                SECS_U8 uVal = 0;

                                di.GetNextValue(type, &uVal);
                                pLimitPrm->diUpperDB.SetFirstValue(type, &uVal, 1);

                                uVal = 0;
                                di.GetNextValue(type, &uVal);
                                pLimitPrm->diLowerDB.SetFirstValue(type, &uVal, 1);
                            }
                            else
                            {
                                throw CGEMErr("Wrong data type for LOWERDB or UPPERDB "\
                                    "while reading from limits NVM");
                            }  

                            lstLIM.push_back(pLimitPrm);
                        }
                        else
                        {
                            throw CGEMErr("Wrong number of list items "\
                                "while reading from limits NVM");
                        }
                    }
                    else
                    {
                        throw CGEMErr("Wrong number of list items "\
                                "while reading from limits NVM");
                    }
                }
                //insert the list of limits to the limits map
                PairLimit val(uiID, lstLIM);
                std::pair<MapLimit::iterator, bool> p1 = m_mapLimit.insert(val);
            }
            catch (CGEMErr) 
            {   
                delete m_pLIMNVM;
                m_pLIMNVM = NULL;

                throw;
            }   
            catch (SECSError::SECS_error) 
            {   
                delete m_pLIMNVM;
                m_pLIMNVM = NULL;

                throw CGEMErr("Unable to read from limits NVM file, "\
                    "wrong data stored");
            }   
            ++uiCount;
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Memory allocation for m_pLIMNVM error");
        throw CGEMErr(sErrDesc);
    }
}

void EquipCfg::initNVM()
throw (CGEMErr)
{
    initECNVM();
    initALNVM();
    initCENVM();
    initRPTNVM();
    initLIMNVM();
}

uint32 EquipCfg::getVarCfgItemsCount() const
{
    return m_mapVar.size();
}

VID EquipCfg::getVarID(const std::string& sVarName) 
throw (CGEMErr)
{
    VID ret = 0;
    MapObjName::iterator iter;
    
    //try to find the variable name 
    iter = m_mapVarName.find(sVarName);
    if(iter != m_mapVarName.end())
    {
        //variable is found
        ret = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get variable ID, " \
            "no var with name = '%s' exist", sVarName.c_str());

        throw CGEMErr(sErrDesc);
    }

    return ret;
}

bool EquipCfg::isVarExist(VID uiID)
{
    return (m_mapVar.find(uiID) != m_mapVar.end());
}

const std::string& EquipCfg::getVarName(VID uiID) 
throw (CGEMErr)
{
    MapObjName::iterator iter;
    //try to find the variable id
    for (iter = m_mapVarName.begin(); iter != m_mapVarName.end(); ++iter)
    {
        if ((*iter).second == uiID)
        {
            //the variable is found, return the name
            return (*iter).first;
        }
    }

    //the variable is not found
    std::string sErrDesc;
    format(sErrDesc, "Unable to get variable name, " \
        "no var with ID = %d exist", uiID);

    throw CGEMErr(sErrDesc);
}

const VarCfgItem* EquipCfg::getVarCfgItem(VID uiID)
throw (CGEMErr)
{
    return getVar(uiID);
}

const VarCfgItem* EquipCfg::getVarCfgItem(const std::string& sVarName)
throw (CGEMErr)
{
    return getVarCfgItem(getVarID(sVarName));
}

SECS_COUNT EquipCfg::getVarValue(VID uiID, void* pValue)
throw (CGEMErr)
{
    SECS_COUNT ret = 0;

    std::string sErrDesc;

    if (pValue == NULL)
    {
        format(sErrDesc, "Unable to get variable value, " \
            "the value buffer is not allocated");

        throw CGEMErr(sErrDesc);   
    }

    const VarCfgItem* pVarCfgItem = getVarCfgItem(uiID);

    if(pVarCfgItem == NULL)
    {
        format(sErrDesc, "Unable to get variable value, " \
            "no var with id= %u exist", uiID);

        throw CGEMErr(sErrDesc);
    }
    else
    {
        //perform variable materialization if needed
        MapVarMat::iterator iter;
        iter = m_mapVarMat.find(uiID);
        if (iter != m_mapVarMat.end())
        {
            try
            {
                (*iter).second->perform(this);
            }
            catch (CGEMErr) 
            {
                format(sErrDesc, "Variable %u value " \
                    "materialization error", uiID);
                throw CGEMErr(sErrDesc);
            }
        }

        try
        {
            CDataItem di = pVarCfgItem->getValue();
            ret = di.GetValue(pVarCfgItem->getDataType(), pValue);


        }
        catch(...)
        {
            format(sErrDesc, "Unable to get %u variable value, " \
                "internal error", uiID);

            throw CGEMErr(sErrDesc);
        }
    }

    return ret;
}

SECS_COUNT EquipCfg::getVarValue(const std::string& sVarName, void* pValue)
throw (CGEMErr)
{
    return getVarValue(getVarID(sVarName), pValue);
}

const CDataItem* EquipCfg::getVarValue(VID uiID) 
throw (CGEMErr)
{
    const CDataItem* pDI = NULL;
    std::string sErrDesc;

    const VarCfgItem* pVarCfgItem = getVarCfgItem(uiID);

    if(pVarCfgItem == NULL)
    {
        format(sErrDesc, "Unable to get variable value, " \
            "no var with id= %u exist", uiID);

        throw CGEMErr(sErrDesc);
    }
    else
    {
        //perform variable materialization if needed
        MapVarMat::iterator iter;
        iter = m_mapVarMat.find(uiID);
        if (iter != m_mapVarMat.end())
        {
            try
            {
                (*iter).second->perform(this);
            }
            catch (CGEMErr) 
            {
                format(sErrDesc, "Variable %u value " \
                    "materialization error", uiID);
                throw CGEMErr(sErrDesc);
            }
        }

        pDI = &pVarCfgItem->getValue();
        
    }

    return pDI;
}
   
const CDataItem* EquipCfg::getVarValue(const std::string& sVarName) 
throw (CGEMErr)
{
    return getVarValue(getVarID(sVarName));
}

void EquipCfg::setVarValue(VID uiID, const void* pValue, 
                           SECS_COUNT nCount) 
throw (CGEMErr)
{
    SECS_COUNT nActual = 0;

    std::string sErrDesc;

    VarCfgItem* pVar = getVar(uiID);
    
    if (pVar->getVarType() == cgEC)
    {
        ECCfgItem* pECVar = (ECCfgItem*)pVar;
    
        m_mutVarSet.lock();
        nActual = pECVar->setValue(pValue, nCount);

        //add the value to Non-Volatile memory
        m_pECNVM->addItem(uiID, pECVar->getValue());

        m_mutVarSet.unlock();

        if (pECVar->getNotifyFlag())
        {

            RC2Equip* pRCEquip =  m_pDrvMgr->getRC2();
            if (pRCEquip)
            {
                pRCEquip->noteVarValueChange(uiID);
            }
        }
    }
    else 
    {
        m_mutVarSet.lock();
        nActual = pVar->setValue(pValue, nCount);
        m_mutVarSet.unlock();
    }

    if (nActual != nCount)
    {
        format(sErrDesc, "Unable to set %u variable value, " \
            "internal error", uiID);

        throw CGEMErr(sErrDesc);
    }
}

void EquipCfg::setVarValue(const std::string& sVarName, const void* pValue, 
                           SECS_COUNT nCount) 
throw (CGEMErr)
{
    setVarValue(getVarID(sVarName), pValue, nCount);
}

SECS_BYTE EquipCfg::setVarValueHost(VID uiID, CDataItem& diValue) 
throw (CGEMErr)
{
    SECS_BYTE  EAC = 1;// return code 
                       // 0 - accepted
                       // 1 - denied, at least one constant does not exist
                       // 2 - denied, busy
                       // 3 - denied, at least one constant out of range
                       // 4-63 - reserved, other equipment specific error

    VarCfgItem* pVar = getVar(uiID);
    
    if (pVar->getVarType() == cgEC)
    {
        ECCfgItem* pECVar = (ECCfgItem*)pVar;
    
        if (pECVar->getNotifyFlag())
        {
            //equipment notification

            RC2Equip* pRC2Equip =  m_pDrvMgr->getRC2();
        
            if (pRC2Equip)
            {
                EAC = pRC2Equip->getEAC(uiID, diValue);
            }
            else
            {
                EAC = 0;
            }
        }
        else
        {
            //not necessary to notify equipment, 
            //set the value directly
            EAC = 0;
        }

        //if the value is accepted to be changed
        if (EAC == 0)
        {
            m_mutVarSet.lock();
            pVar->setValue(diValue);

            //add the value to Non-Volatile memory
            m_pECNVM->addItem(uiID, pECVar->getValue());

            m_mutVarSet.unlock();

            if (pECVar->getNotifyFlag())
            {
                //user notification
                RC2Equip* pRCEquip =  m_pDrvMgr->getRC2();
                if (pRCEquip)
                {
                    pRCEquip->noteVarValueChange(uiID);
                }
            }

            //diValue.SetBeginforGetValue();
            //setVarValue(uiID, diValue.GetCurDataPosition(),
                //diValue.GetCurDataCount());
        }
    }
    
    return EAC;
}

void EquipCfg::getVIDList(ListVID& lstVID, eGemVarType varType,
                          bool bPublic) 
{
    lstVID.clear();
    MapVar::iterator iter;

    for (iter = m_mapVar.begin(); iter != m_mapVar.end(); ++iter)
    {
        VarCfgItem* pVar = (*iter).second;
        if (pVar->getVarType() == varType)
        {
            if (bPublic)
            {
                if (pVar->getAccessType() == cgPUBLIC)
                {
                   lstVID.push_back(pVar->getID());
                }
            }
            else
            {
                lstVID.push_back(pVar->getID());
            }
        }
    }
}

void EquipCfg::getAllVIDList(ListVID& lstVID)
{
    lstVID.clear();
    MapVar::iterator iter;

    for (iter = m_mapVar.begin(); iter != m_mapVar.end(); ++iter)
    {
        VarCfgItem* pVar = (*iter).second;
        if (pVar->getAccessType() == cgPUBLIC)
            lstVID.push_back(pVar->getID());
    }
}

void EquipCfg::setVarMaterialization(const std::string& sVarName,
                                     VarMaterialize* pVarMat)
throw (CGEMErr)
{
    std::string sErrDesc;

    VID uiID = getVarID(sVarName);

    if(pVarMat)
    {
        PairVarMat val(uiID, pVarMat);
        std::pair<MapVarMat::iterator, bool> p1 = m_mapVarMat.insert(val);
    
        if (!p1.second)
        {
            format(sErrDesc, "Materialization for variable with ID = %d "\
                "is already defined", uiID);   
            throw CGEMErr(sErrDesc);
        }
    }
    else
    {
        format(sErrDesc, "Unable to set variable value, " \
            "no var with id= %u exist", uiID);

        throw CGEMErr(sErrDesc);
    }

}

VID EquipCfg::getALID(const std::string& sALName) 
throw (CGEMErr)
{
    VID ret = 0;
    MapObjName::iterator iter;
    
    //try to find the alarm name 
    iter = m_mapALName.find(sALName);
    if(iter != m_mapALName.end())
    {
        //alarm is found
        ret = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get alarm ID, " \
            "no alarm with name = '%s' exist", sALName.c_str());

        throw CGEMErr(sErrDesc);
    }

    return ret;
}

const ALCfgItem* EquipCfg::getALCfgItem(VID uiID)
throw (CGEMErr)
{
    return getAL(uiID);
}

const ALCfgItem* EquipCfg::getALCfgItem(const std::string& sALName)
throw (CGEMErr)
{
    return getAL(getALID(sALName));   
}

void EquipCfg::getALIDList(ListVID& lstALID) 
{
    lstALID.clear();
    MapAL::iterator iter;

    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        ALCfgItem* pAlarm = (*iter).second;
        lstALID.push_back(pAlarm->getID());
    }
}

void EquipCfg::getALIDEnabledList(ListVID& lstALID)
{
    lstALID.clear();
    MapAL::iterator iter;

    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        ALCfgItem* pAlarm = (*iter).second;
        if (pAlarm->getEnableStatus())
        {
            lstALID.push_back(pAlarm->getID());
        }
    }
}

int EquipCfg::setAlarm(VID uiID, bool bOn)
throw (CGEMErr)
{
	int iRet = MSG_SEND_UNKNOWN;
    
    m_mutLimits.lock();

    try
    {    
        ALCfgItem* pAL = getAL(uiID);
        if (pAL->getAlarmStatus() != bOn)
        {
            pAL->setAlarmStatus(bOn);
        
            SECS_U1 nState = bOn ? 1 : 0;

            setVarValue("GemAlarmState", &nState);
            setVarValue("GemAlarmId", &uiID);
            setVarValue("GemAlarmText", pAL->getALTX(), strlen(pAL->getALTX()));

            updateAlarmsSetVar();

            if (pAL->getEnableStatus())
            {
                //we will send the ALARM report only if AL is enabled

                SECS_U1 WBitS5 = 0;
                getVarValue("GemWBitS5", &WBitS5);
            
                ASMsg msgSend;
                ASMsg msgRecv;

                msgSend.hdr.S = 5;
                msgSend.hdr.F = 1;
                msgSend.hdr.W = WBitS5 ? 1 : 0;
                msgSend.hdr.T = 0;
    
                msgSend.data.SetFirstValue(SEMI_L, NULL, 3);
        
                SECS_B ALCD = pAL->getALCD();
                msgSend.data.SetNextValue(SEMI_B, &ALCD, 1);

                VID ALID = pAL->getID();
                msgSend.data.SetNextValue(SEMI_U4, &ALID, 1);

                const char* ALTX = pAL->getALTX();
                msgSend.data.SetNextValue(SEMI_A, ALTX, strlen(ALTX));
        
                iRet = m_pDrvMgr->sendSECSMsg(msgSend, msgRecv);
            }

		    
		    if (bOn)
		    {
			    iRet = setEvent(getCEID(pAL->getCEON()));
		    }
		    else
		    {
			    iRet = setEvent(getCEID(pAL->getCEOFF()));
		    }
        }
	    else
	    {
		    iRet = MSG_SEND_OK;
	    }
    }
    catch (SECSError::SECS_error) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set alarm ID = '%u',"
            " SECS encoding error", uiID);

        m_mutLimits.unlock();
        throw CGEMErr(sErrDesc);
    }
    catch (...) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set alarm ID = '%u',"
            " unknown error", uiID);

        m_mutLimits.unlock();
        throw CGEMErr(sErrDesc);
    }

    m_mutLimits.unlock();

	return iRet;
}

int EquipCfg::setAlarm(const std::string& sALName, bool bOn)
throw (CGEMErr)
{
    return setAlarm(getALID(sALName), bOn);
}

void EquipCfg::setAlarmStatus(VID uiID, bool bEnable)
throw (CGEMErr)
{
    ALCfgItem* pAlarm = getAL(uiID);

    if (pAlarm->getEnableStatus() != bEnable)
    {
        pAlarm->setEnableStatus(bEnable);
        
        try
        {
            CDataItem di;
            di.SetFirstValue(SEMI_L, NULL, 2);
            di.SetNextValue(SEMI_BOOL, &bEnable, 1);

            //add the value to Non-Volatile memory
            m_pALNVM->addItem(uiID, di);

            updateAlarmsEnabledVar();
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to set alarm ID = %u enable " \
                "status, internal error", uiID);

            throw CGEMErr(sErrDesc);
        }
    }
}

void EquipCfg::setAlarmStatus(const std::string& sALName, bool bEnable)
throw (CGEMErr)
{
    setAlarmStatus(getALID(sALName), bEnable);
}

bool EquipCfg::isALExist(VID uiID)
{
    return (m_mapALItems.find(uiID) != m_mapALItems.end());    
}


VID EquipCfg::getCEID(const std::string& sCEName) 
throw (CGEMErr)
{
    VID ret = 0;
    MapObjName::iterator iter;
    
    //try to find the name 
    iter = m_mapCEName.find(sCEName);
    if(iter != m_mapCEName.end())
    {
        //name is found
        ret = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get CEID, " \
            "no CE with name = '%s' exist", sCEName.c_str());

        throw CGEMErr(sErrDesc);
    }

    return ret;
}

const CECfgItem* EquipCfg::getCECfgItem(VID uiID)
throw (CGEMErr)
{
    return getCE(uiID);
}

const CECfgItem* EquipCfg::getCECfgItem(const std::string& sCEName)
throw (CGEMErr)
{
    return getCE(getCEID(sCEName));   
}

void EquipCfg::getCEIDList(ListVID& lstCEID) 
{
    lstCEID.clear();
    MapCE::iterator iter;

    for (iter = m_mapCEItems.begin(); iter != m_mapCEItems.end(); ++iter)
    {
        CECfgItem* pCollEvent = (*iter).second;
        lstCEID.push_back(pCollEvent->getID());
    }
}

bool EquipCfg::isCEExist(VID uiID)
{
    return (m_mapCEItems.find(uiID) != m_mapCEItems.end());    
}

int EquipCfg::setEvent(CEID uiID, bool bSendBlocking) throw (CGEMErr)
{
    int iRet = MSG_SEND_UNKNOWN;

    //will be deleted in called thread
    IDPrm* pPrm = NULL;
    try
    {
        //will be deleted in called thread
        pPrm = new IDPrm;
        pPrm->m_uiID = uiID;
        pPrm->m_pEquipCfg = this;

        if(!bSendBlocking)
        {
            Thread* pThread = m_pDrvMgr->getThreadMgr()->BeginWaitThread(setEventThread, pPrm, NULL);
            pThread->lock();
            iRet = pThread->getThreadResultCode();

            delete pThread;
        }
        else
        {
            iRet = setEventThread(pPrm);
        }
    }
    catch (SyncError::SyncError)
    {
        delete pPrm;
        iRet = MSG_SEND_THREAD_ERR;  
    }

    return iRet;
}

int EquipCfg::setEventThread(void* pvParam, Event* pEvent)
{
    int iRet = MSG_SEND_THREAD_ERR;

    IDPrm* pIDPrm = (IDPrm*)pvParam;
    assert(pIDPrm);
    EquipCfg* pEquipCfg = pIDPrm->m_pEquipCfg;
    
    try
    {
        CECfgItem* pCE = pEquipCfg->getCE(pIDPrm->m_uiID);
        if (pCE->getEnableStatus())
        {
            //we will send the event report only if CE is enabled

            SECS_U1 WBitS6 = 0;
            SECS_BOOL ReportType = 0;   //0 : not annotated - S6F11; 
                                        //1 : annotated  - S6F13;
    
            pEquipCfg->m_pDrvMgr->getVarValue("GemWBitS6", &WBitS6);
            pEquipCfg->m_pDrvMgr->getVarValue("GemReportType", &ReportType);

            ASMsg msgSend;
            ASMsg msgRecv;

            msgSend.hdr.S = 6;
            msgSend.hdr.F = ReportType ? 13 : 11;
            msgSend.hdr.W = WBitS6 ? 1 : 0;
        
            pEquipCfg->prepareEventReport(pIDPrm->m_uiID, msgSend.data, ReportType);   
       
            iRet = pEquipCfg->m_pDrvMgr->sendSECSMsg(msgSend, msgRecv);

        }
    }
    catch(CGEMErr& err)
    {
        Logger* pLog = pEquipCfg->m_pDrvMgr->getLog();
        pLog->add(PrgError, "ECFG", err.what());
    }

    delete pIDPrm;

	return iRet;   
}

void EquipCfg::prepareEventReport(VID uiCEID, CDataItem& di, 
                                  bool bIsAnnotated)
throw (CGEMErr)
{
    di.SetFirstValue(SEMI_L, NULL, 3);

    //next data id
    ++m_DATAID;
    di.SetNextValue(SEMI_U4, &m_DATAID, 1);
    di.SetNextValue(SEMI_U4, &uiCEID, 1);

    //now we need to know how much reports are linked to the given 
    //collection event.
    
    SECS_COUNT nRptCount = 0;

    MapCERep::iterator iter;
    ListVID lstRPTID;

    //try to find the uiCEID 
    iter = m_mapCERep.find(uiCEID);
    if(iter != m_mapCERep.end())
    {
        lstRPTID = (*iter).second;
        nRptCount = lstRPTID.size();
    }

    if (nRptCount == 0)
    {
        //no reports are linked with CEID
        di.SetNextValue(SEMI_L, NULL, 0);
    }
    else
    {
        di.SetNextValue(SEMI_L, NULL, nRptCount);

        ListVID::iterator iterRPTID;
        for (iterRPTID = lstRPTID.begin(); 
             iterRPTID != lstRPTID.end(); 
             ++iterRPTID)
        {
            di.SetNextValue(SEMI_L, NULL, 2);

            SECS_U4 uiRPTID = (*iterRPTID);
            di.SetNextValue(SEMI_U4, &uiRPTID, 1);
            
            prepareIndividualReport(uiRPTID, di, bIsAnnotated);
        }
    }
}

void EquipCfg::prepareIndividualReport(VID uiRPTID, CDataItem& di, 
                                       bool bIsAnnotated)
throw (CGEMErr)
{
    //we need to know how much variables are defined
    //in the report

    std::string sErrDesc;

    SECS_COUNT nVIDCount = 0;

    MapRep::iterator iterREP;
    ListVID lstVID;
    
    //try to find the uiCEID 
    iterREP = m_mapRep.find(uiRPTID);
    if(iterREP != m_mapRep.end())
    {
        lstVID = (*iterREP).second;
        nVIDCount = lstVID.size();
    }

    if (nVIDCount == 0)
    {
        //no variables are defined in report
        di.SetNextValue(SEMI_L, NULL, 0);
    }
    else
    {
        di.SetNextValue(SEMI_L, NULL, nVIDCount);   

        ListVID::iterator iterVID;
        for (iterVID = lstVID.begin(); 
             iterVID != lstVID.end(); 
             ++iterVID)
        {
            if (bIsAnnotated)
            {
                //annotated reports also contains VID
                di.SetNextValue(SEMI_L, NULL, 2);
                di.SetNextValue(SEMI_U4, &(*iterVID), 1);
            }

            //perform variable materialization if needed
            MapVarMat::iterator iter;
            iter = m_mapVarMat.find(*iterVID);
            if (iter != m_mapVarMat.end())
            {
                try
                {
                    (*iter).second->perform(this);
                }
                catch (CGEMErr) 
                {
                    format(sErrDesc, "Variable %u value " \
                        "materialization error", *iterVID);
                    throw CGEMErr(sErrDesc);
                }
            }

            const VarCfgItem* pVar = getVarCfgItem(*iterVID);
            di.CatDataItem(&pVar->getValue());
        }
    }
}

bool EquipCfg::isVarHasLimitCapability(VID uiID)
throw (CGEMErr)
{
    bool bRet = false;
        
    const VarCfgItem* pVar = getVarCfgItem(uiID);
    
    SVCfgItem* pSVVar = (SVCfgItem*)pVar;
    
    bRet = pSVVar->isVarHasLimitCapability();

    return bRet;
}

void EquipCfg::updateLimitNvm(VID uiVID) 
throw (CGEMErr)
{
    MapLimit::iterator iter = m_mapLimit.find(uiVID);

    if (iter != m_mapLimit.end())
    {

        ListLimit lstLim = (*iter).second;
        
        try
        {
            CDataItem diRpt;
            diRpt.SetFirstValue(SEMI_L, NULL, lstLim.size());

            ListLimit::const_iterator iterList;

            for (iterList = lstLim.begin(); 
                 iterList != lstLim.end(); 
                 ++iterList)
            {
                LimitPrm* pLimitPrm = (*iterList);
                diRpt.SetNextValue(SEMI_L, NULL, 2);
                diRpt.SetNextValue(SEMI_B, &(pLimitPrm->LIMITID), 1);
                diRpt.SetNextValue(SEMI_L, NULL, 2);
                diRpt.CatDataItem(&pLimitPrm->diUpperDB);
                diRpt.CatDataItem(&pLimitPrm->diLowerDB);
            }

            if (m_pLIMNVM->isItemExist(uiVID))
            {
                m_pLIMNVM->removeItem(uiVID);
            }

            m_pLIMNVM->addItem(uiVID, diRpt);
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to define limit for variable ID = %u, " \
                "internal error", uiVID);

            throw CGEMErr(sErrDesc);
        }
    }
}

void EquipCfg::defineLimit(VID uiVID, const LimitPrm* pLimitPrm) 
throw (CGEMErr)
{
    m_mutLimits.lock();
    MapLimit::iterator iter = m_mapLimit.find(uiVID);

    if (iter != m_mapLimit.end())
    {
        //there is already defined limits exist for this variable,
        //we just need to add the LIMITID to the monitored variables
        //list.

        ListLimit lstLim = (*iter).second;
        lstLim.push_back((LimitPrm*)pLimitPrm);

        //update the key value
        m_mapLimit[uiVID] = lstLim;
    }   
    else
    {
        //there is no defined yet limits for uiVID
        ListLimit lstLim;
        lstLim.push_back((LimitPrm*)pLimitPrm);

        //insert the list of limits to the limits map
        PairLimit val(uiVID, lstLim);
        std::pair<MapLimit::iterator, bool> p1 = m_mapLimit.insert(val);
    }
    //we will store the report in NVM

    updateLimitNvm(uiVID);
   
    m_mutLimits.unlock();
}

void EquipCfg::deleteLimit(VID uiVID, SECS_B LIMITID) 
throw (CGEMErr)
{
    m_mutLimits.lock();
    MapLimit::iterator iter = m_mapLimit.find(uiVID);

    if (iter != m_mapLimit.end())
    {
        ListLimit lstLim = (*iter).second;
        
        ListLimit::iterator iterList;
        if (LIMITID == 0)
        {
            for (iterList = lstLim.begin(); 
                 iterList != lstLim.end();
                 ++iterList)
            {
                delete (*iterList);
                iterList = lstLim.erase(iterList);
            }
        }
        else
        {
            for (iterList = lstLim.begin(); 
                 iterList != lstLim.end();
                 ++iterList)
            {
                if ((*iterList)->LIMITID == LIMITID)
                {
                    delete (*iterList);
                    iterList = lstLim.erase(iterList);
                }
            }
        }

        //update the key value
        m_mapLimit[uiVID] = lstLim;
        
        updateLimitNvm(uiVID);
        
    }
    m_mutLimits.unlock();
}

void EquipCfg::deleteAllLimits(bool bUpdateNVM) 
throw (CGEMErr)
{
    m_mutLimits.lock();
    
    MapLimit::iterator iter;

    for (iter = m_mapLimit.begin(); 
         iter != m_mapLimit.end(); 
         ++iter)
    {
        ListLimit lstLim = (*iter).second;
        
        ListLimit::iterator iterList;
        for (iterList = lstLim.begin(); 
             iterList != lstLim.end();
             ++iterList)
        {

            delete (*iterList);
            iterList = lstLim.erase(iterList);
        }
    }
    if (bUpdateNVM)    
    {
        m_pLIMNVM->removeAllItems();
    }

    m_mapLimit.clear();
    
    m_mutLimits.unlock();
}

bool EquipCfg::isLimitIDExist(VID uiVID, SECS_B LIMITID)
{
    bool bRet = false;

    MapLimit::iterator iter;

    iter = m_mapLimit.find(uiVID);
    if (iter != m_mapLimit.end())
    {
        ListLimit::iterator iterList;

        ListLimit lstLim = (*iter).second;

        for (iterList = lstLim.begin(); 
             iterList != lstLim.end(); 
             ++iterList)
        {
            if ((*iterList)->LIMITID == LIMITID)
            {
                bRet = true;
                break;
            }
        }
    }
    
    return bRet;
}

void EquipCfg::prepareLimitReport(const ListVID& lstVID, CDataItem& di) 
throw (CGEMErr)
{
    try
    {
        di.SetFirstValue(SEMI_L, NULL, lstVID.size());

        ListVID::const_iterator iterVar;
        for (iterVar = lstVID.begin(); 
             iterVar != lstVID.end(); 
             ++iterVar)
        {
            di.SetNextValue(SEMI_L, NULL, 2);

            VID uiVID = (*iterVar);
            di.SetNextValue(SEMI_U4, &uiVID, 1);

            if (isVarExist(uiVID))
            {
                VarCfgItem* pVar = getVar(uiVID);
                SVCfgItem* pSVVar = (SVCfgItem*)pVar;

                if (pVar->getVarType() == cgSV &&
                    pSVVar->isVarHasLimitCapability())
                {
                    di.SetNextValue(SEMI_L, NULL, 4);

                    di.SetNextValue(SEMI_A, pVar->getUnits(), strlen(pVar->getUnits()));

                    di.CatDataItem(&pSVVar->getLimitsMin());
                    di.CatDataItem(&pSVVar->getLimitsMax());

                    //how much limits are defined for this variable
            
                    MapLimit::iterator iter = m_mapLimit.find(uiVID);

                    if (iter != m_mapLimit.end())
                    {
                        ListLimit lstLim = (*iter).second;
                
                        di.SetNextValue(SEMI_L, NULL, lstLim.size());

                        ListLimit::iterator iterList;
                        for (iterList = lstLim.begin(); 
                             iterList != lstLim.end();
                             ++iterList)
                        {   
                            di.SetNextValue(SEMI_L, NULL, 3);
                            di.SetNextValue(SEMI_B, &(*iterList)->LIMITID, 1);
                            di.CatDataItem(&(*iterList)->diUpperDB);
                            di.CatDataItem(&(*iterList)->diLowerDB);
                        }
                    }
                    else
                    {
                        di.SetNextValue(SEMI_L, NULL, 0);
                    }
                }
                else
                {
                    di.SetNextValue(SEMI_L, NULL, 0);
                }
            }
            else
            {
                di.SetNextValue(SEMI_L, NULL, 0);
            }

        }
    }
    catch (SECSError::SECS_error) 
    {
        throw CGEMErr("Unable to prepare limit report, SECS error");
    }

    
}

void EquipCfg::setEventStatus(VID uiID, bool bEnable)
throw (CGEMErr)
{
    CECfgItem* pEvent = getCE(uiID);
    
    ListVID lstRPTID;

    MapCERep::iterator iter =m_mapCERep.find(uiID);
    
    if (iter != m_mapCERep.end())
    {
        lstRPTID = (*iter).second;
    }

    if (pEvent->getEnableStatus() != bEnable)
    {
        pEvent->setEnableStatus(bEnable);
        
        try
        {
            CDataItem diCERpt;
            diCERpt.SetFirstValue(SEMI_L, NULL, 2);

            diCERpt.SetNextValue(SEMI_BOOL, &bEnable, 1);
            diCERpt.SetNextValue(SEMI_L, NULL, lstRPTID.size());
           
            VID uiRPTID = 0;

            ListVID::iterator iterRPT;
            
            for (iterRPT = lstRPTID.begin(); 
                 iterRPT != lstRPTID.end(); 
                 ++iterRPT)
            {
                uiRPTID = (*iterRPT);
                diCERpt.SetNextValue(SEMI_U4, &uiRPTID, 1);
            }

            m_pCENVM->addItem(uiID, diCERpt);

            updateEventsEnabledVar();
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to set enable status of CEID = %u, " \
                "internal error", uiID);

            throw CGEMErr(sErrDesc);
        }
    }
}

void EquipCfg::setEventStatus(const std::string& sCEName, bool bEnable)
throw (CGEMErr)
{
    setEventStatus(getCEID(sCEName), bEnable);
}

SECS_BYTE EquipCfg::defineReport(RPTID uiID, const ListVID& lstVID) 
throw (CGEMErr)
{

    SECS_BYTE DRACK = 0;    //0 = Accept
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one RPTID already defined
                            //4 = Denied. At least VID does not exist
                            //>4 = Other errors
                            //5-63 Reserved

    std::string sErrDesc;

    //the lstVID should not be empty

    if (lstVID.empty())
    {
        format(sErrDesc, "Unable to define report with ID = %d, "\
                "variables list is empty", uiID);   
        throw CGEMErr(sErrDesc);
    }

    m_mutReports.lock();
    PairRep val(uiID, lstVID);
    std::pair<MapRep::iterator, bool> p1 = m_mapRep.insert(val);
    m_mutReports.unlock();
    
    if(!p1.second)
    {
        DRACK = 3; //already defined
    }

    else
    {
        //we will store the report in NVM

        try
        {
            CDataItem diRpt;
            diRpt.SetFirstValue(SEMI_L, NULL, lstVID.size());

            ListVID::const_iterator iter;
            VID uiVarID = 0;

            for (iter = lstVID.begin(); iter != lstVID.end(); ++iter)
            {
                uiVarID = (*iter);
                diRpt.SetNextValue(SEMI_U4, &uiVarID, 1);
            }

            m_pRPTNVM->addItem(uiID, diRpt);
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to define report ID = %u, " \
                "internal error", uiID);

            throw CGEMErr(sErrDesc);
        }
        
    }

    return DRACK;
    
}

void EquipCfg::deleteReport(RPTID uiID, MapRep::iterator& iter) 
throw (CGEMErr)
{
    //try to find the name 
    iter = m_mapRep.find(uiID);
    if(iter != m_mapRep.end())
    {

        m_mutReports.lock();
        try
        {
            m_pRPTNVM->removeItem(uiID);
            m_mapRep.erase(iter++);
        }
        catch(CGEMErr)
        {
            m_mutReports.unlock();
            throw;
        }
        
        //we need to find if there is a linked to some CE report
        //with given uiID and remove it.

        MapCERep::iterator iter;
        for (iter = m_mapCERep.begin(); iter != m_mapCERep.end();)
        {
            VID uiCEID = (*iter).first;
            ListVID lstRPTID = (*iter).second;
            ListVID::iterator iterRPT;

            bool bErased = false;
            for (iterRPT = lstRPTID.begin(); 
                 iterRPT != lstRPTID.end(); 
                 ++iterRPT)
            {
                if (*iterRPT == uiID)
                {
                    iterRPT = lstRPTID.erase(iterRPT);
                    bErased = true;
                }
            }

            if (bErased)
            {
                //also update NVM

                CDataItem diCERpt;
                diCERpt.SetFirstValue(SEMI_L, NULL, 2);

                CECfgItem* pEvent = getCE(uiID);
                bool bIsEnabled = pEvent->getEnableStatus();
            
                diCERpt.SetNextValue(SEMI_BOOL, &bIsEnabled, 1);

                diCERpt.SetNextValue(SEMI_L, NULL, lstRPTID.size());
               
                VID uiRPTID = 0;

                for (iterRPT = lstRPTID.begin(); 
                     iterRPT != lstRPTID.end(); 
                     ++iterRPT)
                {
                    uiRPTID = (*iterRPT);
                    diCERpt.SetNextValue(SEMI_U4, &uiRPTID, 1);
                }

                m_pCENVM->addItem(uiCEID, diCERpt);
            }

            /*
            if (bErased)
            {
                m_mapCERep.erase(iter++);
            }
            else
            {
                iter++;
            }
            */

            m_mapCERep.erase(iter++);

        }
        m_mutReports.unlock();
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to delete report ID = %u, " \
            "report does not exist", uiID);

        throw CGEMErr(sErrDesc);
    }
}

void EquipCfg::deleteAllReports() 
throw (CGEMErr)
{
    MapRep::iterator iter;

    //WARNING: we erase an element from the map when we 
    //call deleteReport function. So we will not increase the iterator
    //here.
    for (iter = m_mapRep.begin(); iter != m_mapRep.end();)
    {
        //g_pLogger->add(Info, NULL, "before delete");
        deleteReport((*iter).first, iter);
        //g_pLogger->add(Info, NULL, "after delete");
    }
}

void EquipCfg::deleteCELinkedReport(VID uiCEID) 
throw (CGEMErr)
{
    MapCERep::iterator iter;
    
    //try to find the name 
    iter = m_mapCERep.find(uiCEID);
    if(iter != m_mapCERep.end())
    {
        m_mutReports.lock();
        try
        {
            m_mapCERep.erase(iter);
            m_pCENVM->removeItem(uiCEID);

            //when we link a report, the event should be disabled
            CECfgItem* pEvent = getCE(uiCEID);
            pEvent->setEnableStatus(false);
        }
        catch (CGEMErr) 
        {
            m_mutReports.unlock();
            throw;
        }
        m_mutReports.unlock();
        
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to delete linked reports of CEID = %u, " \
            "CE does not exist", uiCEID);

        throw CGEMErr(sErrDesc);
    }    
}

SECS_BYTE EquipCfg::linkReport(VID uiCEID, const ListVID& lstRPTID) 
throw (CGEMErr)
{

    SECS_BYTE LRACK = 0;    //0 = Accepted
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one CEID link already defined
                            //4 = Denied. At least one CEID does not exist
                            //5 = Denied. At least one RPTID does not exist
                            //>5 = Other errors
                            //6-63 Reserved

    std::string sErrDesc;

    //the lstVID should not be empty

    if (lstRPTID.empty())
    {
        format(sErrDesc, "Unable to link reports to CEID = %u, "\
                "reports list is empty", uiCEID);   
        throw CGEMErr(sErrDesc);
    }

    m_mutReports.lock();
    PairRep val(uiCEID, lstRPTID);
    std::pair<MapRep::iterator, bool> p1 = m_mapCERep.insert(val);
    m_mutReports.unlock();
    
    if(!p1.second)
    {
        LRACK = 3; //already defined
    }

    else
    {
        //we will store the linked reports in NVM

        try
        {
            CDataItem diCERpt;
            diCERpt.SetFirstValue(SEMI_L, NULL, 2);

            bool bIsEnabled = false;
            diCERpt.SetNextValue(SEMI_BOOL, &bIsEnabled, 1);

            diCERpt.SetNextValue(SEMI_L, NULL, lstRPTID.size());

            ListVID::const_iterator iter;
            VID uiRPTID = 0;

            for (iter = lstRPTID.begin(); iter != lstRPTID.end(); ++iter)
            {
                uiRPTID = (*iter);
                diCERpt.SetNextValue(SEMI_U4, &uiRPTID, 1);
            }

            m_pCENVM->addItem(uiCEID, diCERpt);

            //when we link a report, the event should be disabled
            CECfgItem* pEvent = getCE(uiCEID);
            pEvent->setEnableStatus(false);

        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to link reports to CEID = %u, " \
                "internal error", uiCEID);

            throw CGEMErr(sErrDesc);
        }
        
    }

    return LRACK;

}


bool EquipCfg::isRptExist(RPTID uiID)
{
    return (m_mapRep.find(uiID) != m_mapRep.end());
}


SECS_BYTE EquipCfg::traceInitialize(uint32 uiTRID, uint32 uiDSPER, uint32 uiTOTSMP,
                                    uint32 uiREPGSZ, const ListVID& lstVID)
throw (CGEMErr)
{
    SECS_B  TIAACK = 2;// return code 

                    //0 = Everything correct
                    //1 = Too many SVIDs
                    //2 = No more traces allowed
                    //3 = Invalid period
                    //>3 = Equipment-specified error
                    //4-63 Reserved

    
    traceTerminate(uiTRID);

        
    //this will be deleted in the called thread;
    TracePrm* pPrm = NULL;

    try
    {
        pPrm = new TracePrm;
        pPrm->m_uiTRID = uiTRID;
        pPrm->m_uiDSPER = uiDSPER;
        pPrm->m_uiTOTSMP = uiTOTSMP;
        pPrm->m_uiREPGSZ = uiREPGSZ;
        pPrm->m_lstVID = lstVID;

        pPrm->m_pEquipCfg = this;
    }
    catch(...)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to start the trace var thread");

        throw CGEMErr(sErrDesc);
    }

    try 
    {
        Thread* pThread = m_pDrvMgr->getThreadMgr()->BeginWaitThread(traceVarsThread, pPrm);
        
        if (m_mapTrace.find(uiTRID) != m_mapTrace.end())
        {
            m_mapTrace.erase(uiTRID);
        }

        //update the key value
        m_mapTrace.insert(MapTrace::value_type(uiTRID, pThread));

        TIAACK = 0;
    }
    catch(SyncError::SyncError)
    {
        if (pPrm)
        {
            delete pPrm;
        }

        std::string sErrDesc;
        format(sErrDesc, "Unable to start the trace var thread");

        throw CGEMErr(sErrDesc);
    }

    return TIAACK;
}

SECS_BYTE EquipCfg::traceTerminate(uint32 uiTRID) 
throw (CGEMErr)
{
    SECS_B  TIAACK = 0;// return code 

                    //0 = Everything correct
                    //1 = Too many SVIDs
                    //2 = No more traces allowed
                    //3 = Invalid period
                    //>3 = Equipment-specified error
                    //4-63 Reserved

    MapTrace::iterator iter;
    iter = m_mapTrace.find(uiTRID);

    if (iter != m_mapTrace.end())
    {
        //we need to signal the termination event of the trace
        //thread
        Thread* pTraceThread = (*iter).second;

        Event* pEvent = pTraceThread->getTerminationEvent();

        if (pEvent)
        {
            pEvent->signal();

            //then wait until the thread is finished
            pTraceThread->lock();
            delete pTraceThread;
        }
    }
    else
    {
        TIAACK = 4;
    }


    return TIAACK;
}

int EquipCfg::traceVarsThread(void* pvParam, Event* pEvent)
{
    TracePrm* pPrm = (TracePrm*)pvParam;
    EquipDrvMgr* pMgr = pPrm->m_pEquipCfg->m_pDrvMgr;

    try
    {
        uint32 uiSampCount = 0;
        uint32 uiTotalCount = pPrm->m_uiTOTSMP / pPrm->m_uiREPGSZ;

        while (uiTotalCount)
        {
            if (pEvent->wait(pPrm->m_uiDSPER * pPrm->m_uiREPGSZ) ||
                uiSampCount >= uiTotalCount)
            {
                break;
            }

            ASMsg msgSend;
            ASMsg msgRecv;

            msgSend.hdr.S = 6;
            msgSend.hdr.F = 1;
            
            SECS_U1 WBitS6 = 0;
            pMgr->getVarValue("GemWBitS6", &WBitS6);
            msgSend.hdr.W = WBitS6;
               

            //Create message
            msgSend.data.SetFirstValue(SEMI_L, NULL, 4);
        
            msgSend.data.SetNextValue(SEMI_U4, &pPrm->m_uiTRID, 1);

            uint32 uiLastSample = (uiSampCount+1)*pPrm->m_uiREPGSZ;
            msgSend.data.SetNextValue(SEMI_U4, &uiLastSample, 1);
            
            const char* pszDateTime = pMgr->getTIME();

            msgSend.data.SetNextValue(SEMI_A, pszDateTime, 
                strlen(pszDateTime));

            uint32 uiTotalVarsCount = pPrm->m_lstVID.size() * pPrm->m_uiREPGSZ;
            msgSend.data.SetNextValue(SEMI_L, NULL, uiTotalVarsCount);

            for (uint32 i = 0; i < pPrm->m_uiREPGSZ; i++)
            {
                ListVID::iterator iter;

                for (iter = pPrm->m_lstVID.begin(); 
                     iter != pPrm->m_lstVID.end();
                     ++iter)
                {
                    msgSend.data.CatDataItem(pPrm->m_pEquipCfg->getVarValue(*iter));
                }
            }

            //send the message
            pMgr->sendSECSMsg(msgSend, msgRecv);

            uiSampCount++;
        }
    }
    catch(CGEMErr& gErr)
    {
        pMgr->getLog()->add(PrgError, "ECFG", gErr.what());
    }
    catch(SECSError::SECS_error& sErr)
    {
        pMgr->getLog()->add(PrgError, "ECFG", sErr.ExDescription());
    }
    
    delete pPrm;

    return 0;

}

int EquipCfg::monitorLimitsThread(void* pvParam, Event* pEvent)
{
    EquipCfg* pCfg = (EquipCfg*)pvParam;
    EquipDrvMgr* pMgr = pCfg->m_pDrvMgr;

    try
    {

        SECS_U4 uiDelay=0;
        pCfg->m_pDrvMgr->getVarValue("GemLimitsDelay", &uiDelay);

        uiDelay *= 1000;

        bool bQuit = false;
    
        while(!bQuit)
        {
            pCfg->m_mutLimits.lock();

            MapLimit::iterator iter;

            for (iter = pCfg->m_mapLimit.begin(); 
                 iter != pCfg->m_mapLimit.end();
                 ++iter)
            {
                VID uiVID = (*iter).first;
                ListLimit lstLim = (*iter).second;
                ListLimit::iterator iterList;

                SVCfgItem* pVar = (SVCfgItem*)pCfg->getVarCfgItem(uiVID);

                for (iterList = lstLim.begin(); 
                     iterList != lstLim.end();
                     ++iterList)
                {
                    SECS_BOOL TRANSTYPE = 0; // 0 - GOING UP,  1 -  GOING DOWN
                    bool bLimit = false;
                
                    if ((*iterList)->diUpperDB < pVar->getValue() &&
                        (*iterList)->ls != cgAboveLimit)
                    {
                        bLimit = true;
                    
                        //Transition to upper zone occured
                        TRANSTYPE = 0;
                        (*iterList)->ls = cgAboveLimit;
                    }
                
                    if ((*iterList)->diLowerDB > pVar->getValue() &&
                        (*iterList)->ls != cgBelowLimit)
                    {
                        bLimit = true;
                    
                        //Transition to lower zone occured
                        TRANSTYPE = 1; 
                        (*iterList)->ls = cgBelowLimit;
                    }

                    if (bLimit)
                    {
                        pCfg->m_pDrvMgr->setVarValue("GemLimitsVID", &uiVID, 1);
                        pCfg->m_pDrvMgr->setVarValue("GemEventLimit", &(*iterList)->LIMITID, 1);
                        pCfg->m_pDrvMgr->setVarValue("GemTransType", &TRANSTYPE, 1);

                        //Set the event

                        pCfg->m_pDrvMgr->setEvent(pVar->getCELimit());
                    }
                }
            }

            pCfg->m_mutLimits.unlock();

            if (pEvent->wait(uiDelay))
            {
                //we will signal the event when the cleanup function is called
                //so we exit the thread
                bQuit = true;
            }
        }
    }
    catch(CGEMErr& gErr)
    {
        pMgr->getLog()->add(PrgError, "ECFG", gErr.what());
    }
    catch(SECSError::SECS_error& sErr)
    {
        pMgr->getLog()->add(PrgError, "ECFG", sErr.ExDescription());
    }
    return 0;
}


void EquipCfg::cleanup()
{
    if(!m_bTerminate)
    {

        //terminate trace reports if any
        MapTrace::iterator iter;

        for (iter = m_mapTrace.begin(); iter != m_mapTrace.end(); ++iter)
        {
            traceTerminate((*iter).first);
        }

        if (m_pThreadLimit)
        {
            Event* pEvent = m_pThreadLimit->getTerminationEvent();

            if (pEvent)
            {
                pEvent->signal();
            }
            
            //then wait until the thread is finished
            m_pThreadLimit->lock();
            delete m_pThreadLimit;

            m_pThreadLimit = NULL;

            deleteAllLimits(false);
        }

        if (m_pDrvCfg)
        {
            delete m_pDrvCfg;
            m_pDrvCfg = NULL;
        }

        if (m_mapVar.size())
        {
            MapVar::iterator iterVar;
            for (iterVar = m_mapVar.begin(); 
                 iterVar != m_mapVar.end(); 
                 ++iterVar)   
            {
                delete (*iterVar).second;
            }
            m_mapVar.clear();
        }
    
        if (m_mapALItems.size())
        {
            MapAL::iterator iterAL;
            for (iterAL = m_mapALItems.begin(); 
                 iterAL != m_mapALItems.end(); 
                 ++iterAL)   
            {
                delete (*iterAL).second;
            }
            m_mapALItems.clear();
        }

        if (m_mapCEItems.size())
        {
            MapCE::iterator iterCE;
            for (iterCE = m_mapCEItems.begin(); 
                 iterCE != m_mapCEItems.end(); 
                 ++iterCE)   
            {
                delete (*iterCE).second;
            }
            m_mapCEItems.clear();
        }

        if (m_pECNVM)
        {
            delete m_pECNVM;
            m_pECNVM = NULL;
        }
    
        if (m_pALNVM)
        {
            delete m_pALNVM;
            m_pALNVM = NULL;
        }

        if (m_pCENVM)
        {
            delete m_pCENVM;
            m_pCENVM = NULL;
        }

        if (m_pRPTNVM)
        {
            delete m_pRPTNVM;
            m_pRPTNVM = NULL;
        }

        if (m_pLIMNVM)
        {
            delete m_pLIMNVM;
            m_pLIMNVM = NULL;
        }

        m_bTerminate = true;
    }
}

void EquipCfg::addVarToDB(VarCfgItem* pVar) 
throw (CGEMErr)
{
    PairVar prVar(pVar->getID(), pVar);
    std::pair<MapVar::iterator, bool> p1 = m_mapVar.insert(prVar);
    
    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable with ID = %d already " \
            "exist in database", pVar->getID());

        throw CGEMErr(sErrDesc);
    }
    
    PairObjName prVarName (pVar->getName(), pVar->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapVarName.insert(prVarName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable '%s' already " \
            "exist in database", pVar->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void EquipCfg::addALToDB(ALCfgItem* pAL)
throw (CGEMErr)
{
    PairAL val(pAL->getID(), pAL);
    std::pair<MapAL::iterator, bool> p1 = m_mapALItems.insert(val);
    
    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm with ID = %d already " \
            "exist in database", pAL->getID());

        throw CGEMErr(sErrDesc);
    }
    
    PairObjName valName(pAL->getName(), pAL->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapALName.insert(valName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm '%s' already " \
            "exist in database", pAL->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void EquipCfg::addCEToDB(CECfgItem* pCE)
throw (CGEMErr)
{
    PairCE val(pCE->getID(), pCE);
    std::pair<MapCE::iterator, bool> p1 = m_mapCEItems.insert(val);
    
    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event with ID = %d already " \
            "exist in database", pCE->getID());

        throw CGEMErr(sErrDesc);
    }
    
    PairObjName valName(pCE->getName(), pCE->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapCEName.insert(valName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event '%s' already " \
            "exist in database", pCE->getName());

        throw CGEMErr(sErrDesc);
    }    
}

VarCfgItem* EquipCfg::getVar(VID uiID)
throw (CGEMErr)
{
    VarCfgItem* pItem = NULL;
    MapVar::iterator iter;
    iter = m_mapVar.find(uiID);
    
    if(iter != m_mapVar.end())
    {
        pItem = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable with ID = %u does not " \
            "exist in database", uiID);

        throw CGEMErr(sErrDesc);
    }

    return pItem;
}

ALCfgItem* EquipCfg::getAL(VID uiID)
throw (CGEMErr)
{
    ALCfgItem* pItem = NULL;
    MapAL::iterator iter;
    iter = m_mapALItems.find(uiID);
    
    if(iter != m_mapALItems.end())
    {
        pItem = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm with ID = %u does not " \
            "exist in database", uiID);
        throw CGEMErr(sErrDesc);
    }

    return pItem;
}

CECfgItem* EquipCfg::getCE(VID uiID)
throw (CGEMErr)
{
    CECfgItem* pItem = NULL;
    MapCE::iterator iter;
    iter = m_mapCEItems.find(uiID);
    
    if(iter != m_mapCEItems.end())
    {
        pItem = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event with ID = %u does not " \
            "exist in database", uiID);
        throw CGEMErr(sErrDesc);
    }

    return pItem;
}


void EquipCfg::updateEventsEnabledVar()
throw (CGEMErr)
{
    CDataItem diValue;
    ListVID lstCEEnabled;
    MapCE::iterator iter;

    for (iter = m_mapCEItems.begin(); iter != m_mapCEItems.end(); ++iter)
    {
        CECfgItem* pCollEvent = (*iter).second;
        if (pCollEvent->getEnableStatus())
        {
            lstCEEnabled.push_back(pCollEvent->getID());
        }
    }

    try
    {
        diValue.SetFirstValue(SEMI_L, NULL, lstCEEnabled.size());

        ListVID::iterator iterCE;
        for (iterCE = lstCEEnabled.begin(); 
             iterCE != lstCEEnabled.end(); 
             ++iterCE)
        {
            diValue.SetNextValue(SEMI_U4, &(*iterCE), 1);
        }

        VarCfgItem* pVar = getVar(getVarID("GemEventsEnabled"));

        pVar->setValue(diValue);

    }
    catch (SECSError::SECS_error) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set value of GemEventEnabled variable");
        throw CGEMErr(sErrDesc);
    }
}


void EquipCfg::updateAlarmsEnabledVar() 
throw (CGEMErr)
{
    CDataItem diValue;
    ListVID lstALEnabled;
    MapAL::iterator iter;

    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        ALCfgItem* pAlarm = (*iter).second;
        if (pAlarm->getEnableStatus())
        {
            lstALEnabled.push_back(pAlarm->getID());
        }
    }

    try
    {
        diValue.SetFirstValue(SEMI_L, NULL, lstALEnabled.size());

        ListVID::iterator iterAL;
        for (iterAL = lstALEnabled.begin(); 
             iterAL != lstALEnabled.end(); 
             ++iterAL)
        {
            diValue.SetNextValue(SEMI_U4, &(*iterAL), 1);
        }

        VarCfgItem* pVar = getVar(getVarID("GemAlarmsEnabled"));

        pVar->setValue(diValue);

    }
    catch (SECSError::SECS_error) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set value of GemAlarmsEnabled variable");
        throw CGEMErr(sErrDesc);
    }

}
void EquipCfg::updateAlarmsSetVar() 
throw (CGEMErr)
{
    CDataItem diValue;
    ListVID lstALSet;
    MapAL::iterator iter;

    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        ALCfgItem* pAlarm = (*iter).second;
        if (pAlarm->getAlarmStatus())
        {
            lstALSet.push_back(pAlarm->getID());
        }
    }

    try
    {
        diValue.SetFirstValue(SEMI_L, NULL, lstALSet.size());

        ListVID::iterator iterAL;
        for (iterAL = lstALSet.begin(); 
             iterAL != lstALSet.end(); 
             ++iterAL)
        {
            diValue.SetNextValue(SEMI_U4, &(*iterAL), 1);
        }

        VarCfgItem* pVar = getVar(getVarID("GemAlarmsSet"));

        pVar->setValue(diValue);

    }
    catch (SECSError::SECS_error) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set value of GemAlarmsSet variable");
        throw CGEMErr(sErrDesc);
    }
}


void EquipCfg::validateDataBase() 
throw (CGEMErr)
{
	//Step 1: check that all built-in objects are exist and
	//		  parameters are appropriate
	checkBuiltInObjects();

	//Step 2: check alarms for existance of referenced events
	checkAlarmsReferences();

}

void EquipCfg::checkBuiltInObjects() 
throw (CGEMErr)
{
	//check EC objects
	checkVar("GemReportType", cgEC, cgPUBLIC, SEMI_BOOL);
	checkVar("GemWBitS6", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemEstabCommTimeout", cgEC, cgPUBLIC, SEMI_U2);
	checkVar("GemInitCommState", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemInitControlState", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemOfflineSubstate", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemOnlineSubstate", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemOnlineFailed", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemPollDelay", cgEC, cgPUBLIC, SEMI_U2);
	checkVar("GemDateTimeFormat", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("BlockingCESend", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemWBitS10", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemWBitS5", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemInitAlarmStatus", cgEC, cgPRIVATE, SEMI_BOOL);
	checkVar("GemInitEventStatus", cgEC, cgPRIVATE, SEMI_BOOL);
	checkVar("LocalTimeWhenHostSetTime", cgEC, cgPRIVATE, SEMI_U4);
	checkVar("HostTimeWhenHostSetTime", cgEC, cgPRIVATE, SEMI_U4);
	checkVar("GemConfigSpool", cgEC, cgPUBLIC, SEMI_U1);
	checkVar("GemMaxSpoolTransmit", cgEC, cgPUBLIC, SEMI_U4);
	checkVar("GemOverwriteSpool", cgEC, cgPUBLIC, SEMI_BOOL);
	checkVar("GemLimitsDelay", cgEC, cgPUBLIC, SEMI_U2);
	checkVar("GemPPDir", cgEC, cgPRIVATE, SEMI_A, 1, 255);
	checkVar("LogFileName", cgEC, cgPRIVATE, SEMI_A, 1, 255);
	checkVar("LogFileSize", cgEC, cgPRIVATE, SEMI_U4);
	checkVar("LogToFile", cgEC, cgPRIVATE, SEMI_U1);
	checkVar("LogAppend", cgEC, cgPRIVATE, SEMI_U1);

	//check SV objects
	checkVar("GemMDLN", cgSV, cgPUBLIC, SEMI_A, 1, 6);
	checkVar("GemSoftRev", cgSV, cgPUBLIC, SEMI_A, 1, 6);
	checkVar("GemLinkState", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemDateTime", cgSV, cgPUBLIC, SEMI_A, 12, 16);
	checkVar("GemPreviousProcessState", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemProcessState", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemAlarmState", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemPPExecName", cgSV, cgPUBLIC, SEMI_A, 0, 80);
	checkVar("GemControlState", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemAlarmsEnabled", cgSV, cgPUBLIC, SEMI_L);
	checkVar("GemAlarmsSet", cgSV, cgPUBLIC, SEMI_L);
	checkVar("GemEventsEnabled", cgSV, cgPUBLIC, SEMI_L);
	checkVar("GemSpoolState", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemSpoolUnloadSubstate", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemSpoolLoadSubstate", cgSV, cgPUBLIC, SEMI_U1);
	checkVar("GemSpoolFullTime", cgSV, cgPUBLIC, SEMI_A, 12, 16);
	checkVar("GemSpoolStartTime", cgSV, cgPUBLIC, SEMI_A, 12, 16);
	checkVar("GemSpoolCountActual", cgSV, cgPUBLIC, SEMI_U4);
	checkVar("GemSpoolCountTotal", cgSV, cgPUBLIC, SEMI_U4);

	//check DV objects
	checkVar("GemAlarmId", cgDV, cgPUBLIC, SEMI_U4);
	checkVar("GemAlarmText", cgDV, cgPUBLIC, SEMI_A, 0, 40);
	checkVar("GemECChangedId", cgDV, cgPUBLIC, SEMI_U4);
	checkVar("GemPPChangeName", cgDV, cgPUBLIC, SEMI_A, 0, 80);
	checkVar("GemPPChangeStatus", cgDV, cgPUBLIC, SEMI_U1);
	checkVar("GemLimitsVID", cgDV, cgPUBLIC, SEMI_U4);
	checkVar("GemEventLimit", cgDV, cgPUBLIC, SEMI_B);
	checkVar("GemTransType", cgDV, cgPUBLIC, SEMI_B);

	//check CE objects
	checkCE("GemControlStateChange");
	checkCE("GemEquipOffline");
	checkCE("GemControlStateLocal");
	checkCE("GemControlStateRemote");
	checkCE("GemS10Ack");
	checkCE("GemProcessStateChange");
	checkCE("GemECChanged");
	checkCE("GemPPChangeEvent");
	checkCE("GemBadPPDownload");
	checkCE("GemOperatorCommand");
	checkCE("GemSpoolingActivated");
	checkCE("GemSpoolingDeactivated");
	checkCE("GemSpoolTransmitFailure");
}

void EquipCfg::checkVar(const char* pszObjectName, 
						eGemVarType type,
						eVarAccess access,
						eSEMISecsType dataType,
						int iCountMin,
						int iCountMax) 
throw (CGEMErr)
{
	std::string sErrDesc;
	const VarCfgItem* pVCfg = NULL;

	try
	{
		pVCfg =  getVarCfgItem(pszObjectName);
	}
	catch(CGEMErr)
	{
		format(sErrDesc, "Error, required %s '%s' does not declared in configuration file", 
			VarHelper::getVarTypeDesc(type), pszObjectName);
		throw CGEMErr(sErrDesc);	
	}

	if(pVCfg->getVarType() == type)
	{
		if(pVCfg->getBuiltType() == cgBUILTIN)
		{
			if(pVCfg->getAccessType() == access)
			{
				if(pVCfg->getDataType() == dataType)
				{
					if(pVCfg->getMinCount() == iCountMin)
					{
						if(pVCfg->getMaxCount() == iCountMax)
						{
							;//do noting, everything is OK
						}
						else
						{
							format(sErrDesc, "Incorrect '%s' %s max count, should be '%d' instead of '%d'",
								pszObjectName, VarHelper::getVarTypeDesc(type), 
								iCountMax, pVCfg->getMaxCount());
							throw CGEMErr(sErrDesc);	
						}
					}
					else
					{
						format(sErrDesc, "Incorrect '%s' %s min count, should be '%d' instead of '%d'",
							pszObjectName, VarHelper::getVarTypeDesc(type), 
							iCountMin, pVCfg->getMinCount());
						throw CGEMErr(sErrDesc);	
					}
				}
				else
				{
					format(sErrDesc, "Incorrect '%s' %s data type, should be '%s' instead of '%s'",
						pszObjectName, VarHelper::getVarTypeDesc(type), 
						VarHelper::getDataTypeDesc(dataType), 
						VarHelper::getDataTypeDesc(pVCfg->getDataType()));
					throw CGEMErr(sErrDesc);	
				}
			}
			else
			{
				format(sErrDesc, "Incorrect '%s' %s access type, should be '%s' instead of '%s'",
					pszObjectName, VarHelper::getVarTypeDesc(type),
					VarHelper::getAccessTypeDesc(access),
					VarHelper::getAccessTypeDesc(pVCfg->getAccessType()));
				throw CGEMErr(sErrDesc);	
			}
		}
		else
		{
			format(sErrDesc, "Incorrect '%s' %s built type, should be '%s'",
					pszObjectName, VarHelper::getVarTypeDesc(type),
					VarHelper::getBuiltTypeDesc(cgBUILTIN));
			throw CGEMErr(sErrDesc);	
		}
	}
	else
	{
		format(sErrDesc, "Error, '%s' variable should be '%s' variable instead of '%s'",
				pszObjectName, VarHelper::getVarTypeDesc(type), 
				VarHelper::getVarTypeDesc(pVCfg->getVarType()));

		throw CGEMErr(sErrDesc);	
	}
}

void EquipCfg::checkCE(const char* pszObjectName) 
throw (CGEMErr)
{
	std::string sErrDesc;
	const CECfgItem* pCECfg = NULL;

	try
	{
		pCECfg =  getCECfgItem(pszObjectName);
	}
	catch(CGEMErr)
	{
		format(sErrDesc, "Error, required CE '%s' does not declared in configuration file",
			pszObjectName);
		throw CGEMErr(sErrDesc);	
	}	

	if(pCECfg->getBuiltType() != cgBUILTIN)
	{
		format(sErrDesc, "Error, '%s' collection event should be '%s'",
			pszObjectName, VarHelper::getBuiltTypeDesc(cgBUILTIN));

		throw CGEMErr(sErrDesc);
	}
}

void EquipCfg::checkAlarmsReferences() 
throw (CGEMErr)
{
	std::string sErrDesc;

	MapAL::iterator iter;
    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        ALCfgItem* pAlarm = (*iter).second;
		const CECfgItem* pCECfg = NULL;
		
		const char* pszEventName = NULL;
		try
		{
			pszEventName = pAlarm->getCEON();
			pCECfg =  getCECfgItem(pszEventName);

			pszEventName = pAlarm->getCEOFF();
			pCECfg =  getCECfgItem(pszEventName);
		}
		catch(CGEMErr)
		{
			format(sErrDesc, "Error, required CE '%s' for alarm '%s' does not declared in configuration file",
				pszEventName, pAlarm->getName());
			throw CGEMErr(sErrDesc);	
		}
    }	
}
