//-----------------------------------------------------------------------------
//
//  Workfile:       EquipDB.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Credence GEM compliant equipment configuration file
//                  parser and database.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/1/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//  Date:           23/06/2006
//  Author:         Astghik Barseghyan
//  Comment:        Removing parts sections which are not used in scripts.
//
//-----------------------------------------------------------------------------

#include "EquipDB.h"

const char szITEM_ROOT[]    = "GEMCONF";
//const char szITEM_DEVICE[]  = "DEVICE";
const char szITEM_EC[]      = "EC";
const char szITEM_SV[]      = "SV";
const char szITEM_DV[]      = "DV";
//const char szITEM_AL[]      = "AL";
const char szITEM_CE[]      = "CE";
//const char szITEM_TB[]      = "TB";

using namespace cgem;

EquipDB::EquipDB(const char* pszCfgFileName) throw (CGEMErr)
    : m_sCfgFileName(pszCfgFileName)
{
    try
    {
        parseXMLFile();
        validate();
    }
    catch(CGEMErr&)
    {
        cleanup();
        throw;
    }
}

EquipDB::~EquipDB()
{
    cleanup();   
}

void EquipDB::cleanup()
{
    if (!m_mapVar.empty())
    {
        MapVar::iterator iterVar;
        for (iterVar = m_mapVar.begin(); iterVar != m_mapVar.end(); ++iterVar)   
        {
            delete (*iterVar).second;
        }
        m_mapVar.clear();
    }

  /*  if (!m_mapALItems.empty())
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
*/
    if (!m_mapCEItems.empty())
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
    
 /*   if(!m_lstTables.empty())
    {
        std::list<CfgItemTB*>::iterator iterTB;
        for(iterTB = m_lstTables.begin(); 
            iterTB != m_lstTables.end();
            ++iterTB)
        {
            delete (*iterTB);
        }
        m_lstTables.clear();
    }

    delete m_pCfgItemHSMS;
    m_pCfgItemHSMS = NULL;*/
}

void EquipDB::parseXMLFile() 
throw (CGEMErr)
{
    LIBXML_TEST_VERSION

    xmlDocPtr doc = xmlParseFile(m_sCfgFileName.c_str());
    if (doc == NULL) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document", m_sCfgFileName.c_str());
        throw CGEMErr(sErrDesc);
    }

    xmlNodePtr cur = xmlDocGetRootElement(doc); 
    if (cur == NULL) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document, empty document", 
            m_sCfgFileName.c_str());
        throw CGEMErr(sErrDesc);
    }

    if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_ROOT)) 
    {
        xmlFreeDoc(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document, wrong document", 
            m_sCfgFileName.c_str());
        throw CGEMErr(sErrDesc);
    }

    cur = cur->xmlChildrenNode;
    while (cur != NULL)
    {
      /*  if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_DEVICE) == 0)
        {
            //processing HSMS driver's parameters
            try
            {
                m_pCfgItemHSMS = new CfgItemHSMS(cur);  
            }
            catch (CGEMErr) 
            {
                cleanup();
                
                xmlFreeDoc(doc);
                throw;
            }
        }
        else */if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_EC) == 0)
        {
            //processing equipment constants - EC
            try
            {
                CfgItemEC* pItem = new CfgItemEC(cur);  
                addVarToDB(pItem);
            }
            catch (CGEMErr) 
            {
                cleanup();

                xmlFreeDoc(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_SV) == 0)
        {
            //processing status variables - SV
            try
            {
                CfgItemSV* pItem = new CfgItemSV(cur);  
                addVarToDB(pItem);
            }
            catch (CGEMErr) 
            {
                cleanup();

                xmlFreeDoc(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_DV) == 0)
        {
            //processing data variables - DV
            try
            {
                CfgItemDV* pItem = new CfgItemDV(cur);  
                addVarToDB(pItem);
            }
            catch (CGEMErr) 
            {
                cleanup();
                
                xmlFreeDoc(doc);
                throw;
            }
        }
   /*     else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_AL) == 0)
        {
            //processing alarms - AL
            try
            {
                CfgItemAL* pItem = new CfgItemAL(cur);  
                addALToDB(pItem);
            }
            catch (CGEMErr) 
            {
                cleanup();

                xmlFreeDoc(doc);
                throw;
            }
        }*/
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_CE) == 0)
        {
            //processing collection events - CE
            try
            {
                CfgItemCE* pItem = new CfgItemCE(cur);  
                addCEToDB(pItem);
            }
            catch (CGEMErr) 
            {
                cleanup();

                xmlFreeDoc(doc);
                throw;
            }
        }
       /* else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_TB) == 0)
        {
            //processing tables - TB
            try
            {
                CfgItemTB* pItem = new CfgItemTB(cur);  
                addTBToDB(pItem);
            }
            catch (CGEMErr) 
            {
                cleanup();

                xmlFreeDoc(doc);
                throw;
            }
        }*/
        else
        {
            //do nothing, cur->name can contain valid XML element,
            //which is a part of XML tree, but should be skipped.
        }
        if (cur)
        {
            cur = cur->next;
        }
    } 

    //we have finished to parse XML configuration file
    xmlFreeDoc(doc);

    /*
    *Free the global variables that may
    *have been allocated by the parser.
    */
    xmlCleanupParser();
}

void EquipDB::validate() 
throw (CGEMErr)
{
    //check alarms cross-referenced collection events
 /*   MapAL::iterator iter;
    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        CfgItemAL* pAlarm = (*iter).second;
        const CfgItemCE* pCECfg = NULL;
        const char* pszEventName = NULL;

        try
        {
            pszEventName = pAlarm->getCEON();
            pCECfg =  getCfgItemCE(pszEventName);

            pszEventName = pAlarm->getCEOFF();
            pCECfg =  getCfgItemCE(pszEventName);
        }
        catch(CGEMErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error, required CE '%s' for alarm '%s'"
                " is not declared in configuration file",
                pszEventName, pAlarm->getName());
            throw CGEMErr(sErrDesc);    
        }
    }   */
}

void EquipDB::addVarToDB(CfgItemVAR* pVar) 
throw (CGEMErr)
{
    PairVar prVar(pVar->getID(), pVar);
    std::pair<MapVar::iterator, bool> p1 = m_mapVar.insert(prVar);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable with ID = %u already"
            " exists in database", pVar->getID());

        throw CGEMErr(sErrDesc);
    }

    PairObjName prVarName (pVar->getName(), pVar->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapVarName.insert(prVarName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable '%s' already"
            " exists in database", pVar->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void EquipDB::addALToDB(CfgItemAL* pAL)
throw (CGEMErr)
{
    PairAL val(pAL->getID(), pAL);
    std::pair<MapAL::iterator, bool> p1 = m_mapALItems.insert(val);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm with ID = %u already"
            " exists in database", pAL->getID());

        throw CGEMErr(sErrDesc);
    }

    PairObjName valName(pAL->getName(), pAL->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapALName.insert(valName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm '%s' already"
            " exists in database", pAL->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void EquipDB::addCEToDB(CfgItemCE* pCE)
throw (CGEMErr)
{
    PairCE val(pCE->getID(), pCE);
    std::pair<MapCE::iterator, bool> p1 = m_mapCEItems.insert(val);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event with ID = %u already"
            " exists in database", pCE->getID());

        throw CGEMErr(sErrDesc);
    }

    PairObjName valName(pCE->getName(), pCE->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapCEName.insert(valName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event '%s' already"
            " exists in database", pCE->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void EquipDB::addTBToDB(CfgItemTB* pTB) 
throw (CGEMErr)
{
    m_lstTables.push_back(pTB);
}

CfgItemVAR* EquipDB::getVar(VID nID) const
throw (CGEMErr)
{
    MapVar::const_iterator iter = m_mapVar.find(nID);
    if(iter != m_mapVar.end())
    {
        return (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable with ID = %u does not"
            " exist in database", nID);

        throw CGEMErr(sErrDesc);
    }
}

CfgItemAL* EquipDB::getAL(VID nID) const
throw (CGEMErr)
{
    MapAL::const_iterator iter = m_mapALItems.find(nID);
    if(iter != m_mapALItems.end())
    {
        return (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm with ID = %u does not"
            " exist in database", nID);
        throw CGEMErr(sErrDesc);
    }
}

CfgItemCE* EquipDB::getCE(VID nID) const
throw (CGEMErr)
{
    MapCE::const_iterator iter = m_mapCEItems.find(nID);
    if(iter != m_mapCEItems.end())
    {
        return (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event with ID = %u does not"
            " exist in database", nID);
        throw CGEMErr(sErrDesc);
    }
}

const CfgItemVAR* EquipDB::getCfgItemVAR(VID nID) const
throw (CGEMErr)
{
    return getVar(nID);
}

const CfgItemVAR* EquipDB::getCfgItemVAR(const char* pszVarName) const
throw (CGEMErr)
{
    assert(pszVarName != NULL);
    return getCfgItemVAR(getVarID(pszVarName));
}

VID EquipDB::getVarID(const char* pszVarName) const
throw (CGEMErr)
{
    assert(pszVarName != NULL);

    //try to find the variable name 
    MapObjName::const_iterator iter = m_mapVarName.find(pszVarName);
    if(iter != m_mapVarName.end())
    {
        //variable is found
        return (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get variable ID,"
            " var with name = '%s' does not exist", pszVarName);

        throw CGEMErr(sErrDesc);
    }
}

const char* EquipDB::getVarName(VID nID) const 
throw (CGEMErr)
{
    MapObjName::const_iterator iter;
    //try to find the variable id
    for (iter = m_mapVarName.begin(); 
         iter != m_mapVarName.end(); 
         ++iter)
    {
        if ((*iter).second == nID)
        {
            //the variable is found, return the name
            return (*iter).first.c_str();
        }
    }

    //the variable is not found
    std::string sErrDesc;
    format(sErrDesc, "Unable to get variable name,"
        " var with ID = %u does not exist", nID);
    throw CGEMErr(sErrDesc);
}

bool EquipDB::isVarExist(VID nID) const
{
    return (m_mapVar.find(nID) != m_mapVar.end());
}

void EquipDB::getVIDList(std::list<VID>& lstVID, 
                          eGemVarType varType,
                          bool bPublic) const
{
    lstVID.clear();
    MapVar::const_iterator iter;

    for (iter = m_mapVar.begin(); iter != m_mapVar.end(); ++iter)
    {
        CfgItemVAR* pVar = (*iter).second;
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

void EquipDB::getAllVIDList(std::list<VID>& lstVID) const
{
    lstVID.clear();
    MapVar::const_iterator iter;

    for (iter = m_mapVar.begin(); iter != m_mapVar.end(); ++iter)
    {
        CfgItemVAR* pVar = (*iter).second;
        if (pVar->getAccessType() == cgPUBLIC)
        {
            lstVID.push_back(pVar->getID());
        }
    }
}

const CfgItemAL* EquipDB::getCfgItemAL(VID nID) const
throw (CGEMErr)
{
    return getAL(nID);
}

const CfgItemAL* EquipDB::getCfgItemAL(const char* pszALName) const
throw (CGEMErr)
{
    assert(pszALName != NULL);
    return getAL(getALID(pszALName));   
}

void EquipDB::getALIDList(std::list<VID>& lstALID) const 
{
    lstALID.clear();
    
    for (MapAL::const_iterator iter = m_mapALItems.begin(); 
         iter != m_mapALItems.end(); 
         ++iter)
    {
        CfgItemAL* pAL = (*iter).second;
        lstALID.push_back(pAL->getID());
    }
}

VID EquipDB::getALID(const char* pszALName) const
throw (CGEMErr)
{
    assert(pszALName != NULL);

    VID ret = 0;
    
    //try to find the alarm name 
    MapObjName::const_iterator iter = m_mapALName.find(pszALName);
    if(iter != m_mapALName.end())
    {
        //alarm is found
        ret = (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get alarm ID,"
            " alarm with name = '%s' does not exist", pszALName);

        throw CGEMErr(sErrDesc);
    }

    return ret;
}

const char* EquipDB::getALName(VID nID) const 
throw (CGEMErr)
{
    return getAL(nID)->getName();
}

bool EquipDB::isALExist(VID nID) const
{
    return (m_mapALItems.find(nID) != m_mapALItems.end());    
}

const CfgItemCE* EquipDB::getCfgItemCE(VID nID) const
throw (CGEMErr)
{
    return getCE(nID);
}

const CfgItemCE* EquipDB::getCfgItemCE(const char* pszCEName) const
throw (CGEMErr)
{
    assert(pszCEName != NULL);
    return getCE(getCEID(pszCEName));   
}

VID EquipDB::getCEID(const char* pszCEName) const
throw (CGEMErr)
{
    assert(pszCEName != NULL);

    //try to find the name 
    MapObjName::const_iterator iter = m_mapCEName.find(pszCEName);
    if(iter != m_mapCEName.end())
    {
        //name is found
        return (*iter).second;
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get CEID,"
            " CE with name = '%s' does not exist", pszCEName);

        throw CGEMErr(sErrDesc);
    }
}

const char* EquipDB::getCEName(VID nID) const 
throw (CGEMErr)
{
    return getCE(nID)->getName();
}

void EquipDB::getCEIDList(std::list<VID>& lstCEID) const
{
    lstCEID.clear();
    MapCE::const_iterator iter;

    for (iter = m_mapCEItems.begin(); 
         iter != m_mapCEItems.end(); 
         ++iter)
    {
        CfgItemCE* pCollEvent = (*iter).second;
        lstCEID.push_back(pCollEvent->getID());
    }
}

bool EquipDB::isCEExist(VID nID) const
{
    return (m_mapCEItems.find(nID) != m_mapCEItems.end());    
}
