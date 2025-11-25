//-----------------------------------------------------------------------------
//
//  Workfile:       CfgEquip.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file parser and
//                  GEM equipment database.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           08 Oct 2012
//  Author:         Andranik Araratyan
//  Comment:        Modified Alarem sending S5F1, S5F71 or S5F73 depending on "ConfigAlarms" ECV
//                  according ST "standadrd".
// 
//  Date:           25/1/2006
//  Author:         Armen Margaryan
//  Comment:        setVarValueHost() modified to forbid private EC 
//                  operation.
//
//  Date:           13/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "EquipAPI.h"
#include "CfgEquip.h"
#include <sys/types.h>
#include <sys/stat.h>

namespace
{
    const char szITEM_ROOT[]        = "GEMCONF";
    const char szITEM_DEVICE[]      = "DEVICE";
    const char szITEM_EC[]          = "EC";
    const char szITEM_SV[]          = "SV";
    const char szITEM_DV[]          = "DV";
    const char szITEM_AL[]          = "AL";
    const char szITEM_CE[]          = "CE";
    const char szITEM_TB[]          = "TB";

    const char szECNVM_FILE[]       = "ec.nvm";
    const char szALNVM_FILE[]       = "al.nvm";
    const char szCENVM_FILE[]       = "ce.nvm";
    const char szRPTNVM_FILE[]      = "rp.nvm";
    const char szLIMNVM_FILE[]      = "lm.nvm";
};


namespace cgem
{                                                          // Old name in TSEM122 CGEM
                                                           // -----------------------------------
    const char* varEcGemReportType   = "GemRpType";        // "GemReportType";
    const char* varEcGemConfigEvents = "GemConfigEvents";  // none. This is ST "standard" extension;
    const char* varEcGemPollDelay    = "GemHeartbeat";     // "GemPollDelay";
}

using namespace cgem;
using namespace amcl::mt;

bool makeDirIfMissing(const std::string& whichDir);




bool makeDirIfMissing(const std::string& whichDir)
{ // This assumes the parent directory is there, it does not recurse.
#if ((defined(WIN32) || defined(_WINDOWS)))
    return false; // No code for Windows yet.
#else
    struct stat sb;
    bool exists = (stat(whichDir.c_str(), &sb) ? false : true);


    if (!exists) {
       // this is a tester, so perms must be open for everyone.
       mode_t pum = umask(0);
       mkdir(whichDir.c_str(), ACCESSPERMS);
       umask(pum); // restore umask
       exists = (stat(whichDir.c_str(), &sb) ? false : true);
    }

#endif
    return false; 
}


CfgEquip::CfgEquip(const char* pszCfgFileName, const char* pszRTPath, 
   EquipAPI* pDrv)
   : m_sCfgFileName(pszCfgFileName)
   , m_sRTPath(pszRTPath)
   , m_pDrv(pDrv)
   , m_pThreadLimit(NULL)
   , m_pCfgItemHSMS(NULL)
   , m_pCfgItemNVM_EC(NULL)
   , m_pCfgItemNVM_AL(NULL)
   , m_pCfgItemNVM_CE(NULL)
   , m_pCfgItemNVM_RPT(NULL)
   , m_pCfgItemNVM_LIM(NULL)
   , m_ulDATAID(0)
   , m_bQuit(false)
{
    try
    {
        parseXMLFile(pszCfgFileName);

        // init non-volatile storage
        initNVM();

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

        initLimitsMonitoring();

        // ST "standard" exception for "DeviceID" EC. Always reset it to empty upon start
        CDataItem emptyDevIdEc;
        char bufEmptyString = '\0';
        emptyDevIdEc.SetValue(SEMI_A, &bufEmptyString, 0);
        setVarValueHOST(ST_DEVICENAME_EC_VID, emptyDevIdEc);
    }
    catch(...)
    {
        cleanup();
        throw;
    }
}

CfgEquip::~CfgEquip(void)
{
    cleanup();
}

const CfgItemVAR* CfgEquip::getCfgItemVAR(VID nID) const
{
    return getVar(nID);
}

const CfgItemVAR* CfgEquip::getCfgItemVAR(const char* pszVarName) const
{
    assert(pszVarName != NULL);
    return getCfgItemVAR(getVarID(pszVarName));
}

SECS_COUNT CfgEquip::getVarValue(VID nID, void* pValue)
{
    assert(pValue != NULL);
    MutexRecLock lock(m_mutVarLock);

    const CfgItemVAR* pCfgItemVAR = getCfgItemVAR(nID);
    
    //perform variable materialization if needed
    materializeVar(nID);

    try
    {
        //we create a copy of CDataItem because of getValue _constness_
        CDataItem di = pCfgItemVAR->getValue();
        return di.GetValue(pCfgItemVAR->getDataType(), pValue);
    }
    catch(SECSError::SECS_error& MErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to get %u variable value: %s!"
            , nID, MErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

SECS_COUNT CfgEquip::getVarValue(const char* pszVarName, void* pValue)
{
    assert(pszVarName != NULL);
    assert(pValue != NULL);

    return getVarValue(getVarID(pszVarName), pValue);
}

const CDataItem& CfgEquip::getVarValue(VID nID)
{
    const CfgItemVAR* pCfgItemVAR = getCfgItemVAR(nID);
    
    //perform variable materialization if needed
    materializeVar(nID);

    MutexRecLock lock(m_mutVarLock);
    const CDataItem& pDI = pCfgItemVAR->getValue();

    return pDI;
}

const CDataItem& CfgEquip::getVarValue(const char* pszVarName)
{
    assert(pszVarName != NULL);
    return getVarValue(getVarID(pszVarName));
}

void CfgEquip::setVarValue(VID nID, const void* pValue, 
                           SECS_COUNT nCount)
{
    const CfgItemVAR* pVar = getCfgItemVAR(nID);

    #if 0  // Just optimisation refactoring (aararaty)

        //STEP 1: Check counts to be equal
        if (pVar->getMaxCount() == pVar->getMinCount())
        {
            if (nCount != pVar->getMaxCount())
            {
                std::string sErrDesc;
                format(sErrDesc, "Unable to set variable %u value, count error!", 
                    nID);
                throw CGEMErr(sErrDesc);   
            }
        }
        else

    #endif
    {
        if (nCount < pVar->getMinCount() || 
            nCount > pVar->getMaxCount())
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to set variable %u value, count error!", 
                nID);
            throw CGEMErr(sErrDesc);
        }
    }

    //STEP 2: try to assign the value to the temp object
    CDataItem diTempValue;
    try
    {
        diTempValue.SetValue(pVar->getDataType(), pValue, nCount);
    }
    catch(SECSError::SECS_size_error const&)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to allocate memory to set variable %u value!", 
            nID);
        throw CGEMErr(sErrDesc);
    }

    //STEP 3: if a variable is EC, then we need to check if the value
    //        is >= MinValue and <= MaxValue
    if (pVar->getVarType() == cgEC)
    {
        if (pVar->getMinCount() == 1 && 
            pVar->getMaxCount() == 1)
        {
            CfgItemEC* pECVar = dynamic_cast<CfgItemEC*>(const_cast<CfgItemVAR*>(pVar));

            //then we must check if the variable in database
            //has assigned values by default(value, min value, max value)
            //the count should not be 0
            const CDataItem& diMin = pECVar->getMinValue();
            const CDataItem& diMax = pECVar->getMaxValue();

            if (!diMin.IsEmpty() && !diMax.IsEmpty() &&
                diMin.GetCount() != 0 && diMax.GetCount() != 0)
            {
                if ((diTempValue < pECVar->getMinValue()) || 
                    (diTempValue > pECVar->getMaxValue()))
                {
                    std::string sErrDesc;
                    format(sErrDesc, "Unable to set variable %u value,"
                        " value is out of range!", nID);
                    throw CGEMErr(sErrDesc);
                }
            }
        }
        else
        {
            if ((diTempValue.GetCount() < pVar->getMinCount()) ||
                (diTempValue.GetCount() > pVar->getMaxCount()))
            {
                std::string sErrDesc;
                format(sErrDesc, "Unable to set variable %u value,"
                    " value is out of range!", nID);
                throw CGEMErr(sErrDesc);
            }
        }
    }

    //STEP 4: set the value in database
    setVarValueWOCheck(nID, pValue, nCount);
    
    //only for public EC we need to keep the last changed EC ID 
    //and notify host about variable value change via GemECChanged event
    if (pVar->getVarType() == cgEC && 
        pVar->getAccessType() == cgPUBLIC)
    {
        //Set the GemECChangedId variable 
        setVarValueWOCheck("GemECChangedId", &nID, 1);

        //Notify the host via event GemECChanged
        SECS_B ACKC6 = 0;
        setEvent("GemECChanged", ACKC6);
    }
}

void CfgEquip::setVarValue(const char* pszVarName, const void* pValue, 
                           SECS_COUNT nCount)
{
    assert(pszVarName != NULL);
    setVarValue(getVarID(pszVarName), pValue, nCount);
}

SECS_BYTE CfgEquip::setVarValueHOST(VID nID, const CDataItem& diValue)
{
    SECS_BYTE  EAC = 1;// return code 
    // 0 - accepted
    // 1 - denied, at least one constant does not exist
    // 2 - denied, busy
    // 3 - denied, at least one constant out of range
    // 4-63 - reserved, other equipment specific error

    CfgItemVAR* pVar = getVar(nID);

    if (pVar->getVarType() == cgEC &&
        pVar->getAccessType() == cgPUBLIC)
    {
        CfgItemEC* pECVar = dynamic_cast<CfgItemEC*>(pVar);
        assert (pECVar != NULL);

        if (pECVar->getNotifyFlag())
        {
            
            EAC = m_pDrv->onHostSetECBefore(nID, diValue);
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
            MutexRecLock lock(m_mutVarLock);
            pVar->setValue(diValue);
            
            //Set the GemECChangedId variable 
            setVarValueWOCheck("GemECChangedId", &nID, 1);

            //Notify the host via event GemECChanged
            SECS_B ACKC6 = 0;

            setEvent("GemECChanged", ACKC6);
            //add the value to Non-Volatile memory
            m_pCfgItemNVM_EC->addItem(nID, pECVar->getValue());

            m_pDrv->onHostSetECAfter(nID, diValue);
        }
    }

    return EAC;
}

void CfgEquip::setVarValueDyn(VID nID, const CDataItem& diValue)
{
    CfgItemVAR* pVar = getVar(nID);
    if(pVar->getVarType() != cgEC)
    {
        pVar->setValue(diValue);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set variable %u dynamic value,"
            " not a SV or DV variable!", nID);
        throw CGEMErr(sErrDesc);
    }

}

void CfgEquip::setVarValueDyn(const char* pszVarName, 
                              const CDataItem& diValue)
{
    setVarValueDyn(getVarID(pszVarName), diValue);
}

VID CfgEquip::getVarID(const char* pszVarName) const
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
            " var with name = '%s' does not exist!", pszVarName);

        throw CGEMErr(sErrDesc);
    }
}

const char* CfgEquip::getVarName(VID nID) const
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
        " var with ID = %u does not exist!", nID);
    throw CGEMErr(sErrDesc);
}

bool CfgEquip::isVarExist(VID nID) const
{
    return (m_mapVar.find(nID) != m_mapVar.end());
}

void CfgEquip::getVIDList(ListVID& lstVID, 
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

void CfgEquip::getAllVIDList(ListVID& lstVID) const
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

void CfgEquip::setVarMaterialization(const char* pszVarName, 
                                     VarMaterialize* pVarMat)
{
    assert(pszVarName != NULL);
    assert(pVarMat != NULL);

    VID nID = getVarID(pszVarName);

    PairVarMat val(nID, pVarMat);
    std::pair<MapVarMat::iterator, bool> p1 = m_mapVarMat.insert(val);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Materialization for variable with ID = %u "
            "is already defined!", nID);   
        throw CGEMErr(sErrDesc);
    }
}

bool CfgEquip::isAnyAlarmSet()
{
    MutexLock lock(m_mutAlarm);

    bool bRet = false;
    for (MapAL::iterator iter = m_mapALItems.begin(); 
        iter != m_mapALItems.end(); 
        ++iter)
    {
        CfgItemAL* pAL = (*iter).second;
        if(pAL->getAlarmStatus())
        {
            bRet = true;
            break;
        }
    }    
    return bRet;
}

VID CfgEquip::getALID(const char* pszALName) const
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
            " alarm with name = '%s' does not exist!", pszALName);

        throw CGEMErr(sErrDesc);
    }

    return ret;
}

const CfgItemAL* CfgEquip::getCfgItemAL(VID nID) const
{
    return getAL(nID);
}

const CfgItemAL* CfgEquip::getCfgItemAL(const char* pszALName) const
{
    assert(pszALName != NULL);
    return getAL(getALID(pszALName));   
}

void CfgEquip::getALIDList(ListVID& lstALID) const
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

void CfgEquip::getALIDEnabledList(ListVID& lstALID) const
{
    MutexLock lock(m_mutAlarm);

    lstALID.clear();
    for (MapAL::const_iterator iter = m_mapALItems.begin(); 
         iter != m_mapALItems.end(); 
         ++iter)
    {
        CfgItemAL* pAL = (*iter).second;
        if (pAL->getEnableStatus())
        {
            lstALID.push_back(pAL->getID());
        }
    }
}

// ST "dtandard" extension suport (aararaty)
ASMsg* CfgEquip::getAlarmMessage(CfgItemAL* pAL, unsigned char w, bool bOn)
{
    SECS_U1 msgType = 0;
    getVarValue("GemConfigAlarms", &msgType);

    ASMsg* pMsgSend = NULL;

    switch(msgType)
    {
        case 1:   { // S5F71
                    pMsgSend = new ASMsg(5, 71, w, 0);
                    
//                    const char* ALTX = pAL->getALTX();
//                    pMsgSend->getData()->SetNextValue(SEMI_A, ALTX, strlen(ALTX));

                    pMsgSend->getData()->SetFirstValue(SEMI_L, NULL, 2);

                    // ALPY (Alarm Priority) is always zero.
                    SECS_U1 ALPY = 0;
                    pMsgSend->getData()->SetNextValue(SEMI_U1, &ALPY, 1);

                    // New L
                    pMsgSend->getData()->SetNextValue(SEMI_L, NULL, 4);

                    // ALID - alarm ID
                    VID ALID = pAL->getID();
                    pMsgSend->getData()->SetNextValue(SEMI_U4, &ALID, 1);

                    // ASTAT
                    SECS_BOOL ASTAT = (bOn ? 1 : 0);
                    pMsgSend->getData()->SetNextValue(SEMI_BOOL, &ASTAT, 1);

                    // ASER (Alarm Serial Number). 
                    // The value begins with 1 and is incremented by 1 for each alarm reported.
                    static SECS_U4 ASER = 1;
                    pMsgSend->getData()->SetNextValue(SEMI_U4, &ASER, 1);
                    ++ASER;

                    //Clock - the date and time of the alarm change (16 symbols)
                    char szClock[MAX_TIMESTAMP_STR + 1];
                    assert(MAX_TIMESTAMP_STR == 16);

                    SECS_COUNT nCount = getVarValue("GemDateTime", szClock);
                    szClock[nCount] = '\0';

                    char* szClockToSend = szClock;

                    // Enlarge to full [16] size if shorter
                    char szClock16[MAX_TIMESTAMP_STR + 1];
                    if(nCount != 16)
                    {
                        if(nCount == 12)
                        {
                            snprintf(szClock16, sizeof(szClock16), "20%s00", szClock);
                            szClockToSend = szClock16;
                        }
                        else
                        {
                            memset(szClock, '0', MAX_TIMESTAMP_STR);
                            szClock[MAX_TIMESTAMP_STR] = '\0';
                        }
                    }


                    pMsgSend->getData()->SetNextValue(SEMI_A, szClockToSend, (SECS_COUNT)(MAX_TIMESTAMP_STR));
                   }

                   break;

          case 2:  {  // S5F73
                      pMsgSend = new ASMsg(5, 73, w, 0);

                      pMsgSend->getData()->SetFirstValue(SEMI_L, NULL, 3);

                      // ALID - alarm ID
                      VID ALID = pAL->getID();
                      pMsgSend->getData()->SetNextValue(SEMI_U4, &ALID, 1);

                      // ASTAT
                      SECS_BOOL ASTAT = (bOn ? 1 : 0);
                      pMsgSend->getData()->SetNextValue(SEMI_BOOL, &ASTAT, 1);

                      //Clock - the date and time of the alarm change (16 symbols)
                      char szClock[MAX_TIMESTAMP_STR + 1];
                      assert(MAX_TIMESTAMP_STR == 16);

                      SECS_COUNT nCount = getVarValue("GemDateTime", szClock);
                      szClock[nCount] = '\0';

                      char* szClockToSend = szClock;

                      // Enlarge to full [16] size if shorter
                      char szClock16[MAX_TIMESTAMP_STR + 1];
                      if(nCount != 16)
                      {
                          if(nCount == 12)
                          {
                              snprintf(szClock16, sizeof(szClock16), "20%s00", szClock);
                              szClockToSend = szClock16;
                          }
                          else
                          {
                              memset(szClock, '0', MAX_TIMESTAMP_STR);
                              szClock[MAX_TIMESTAMP_STR] = '\0';
                          }
                      }

                      pMsgSend->getData()->SetNextValue(SEMI_A, szClockToSend, (SECS_COUNT)(MAX_TIMESTAMP_STR));
                     }

                 break;

        case 0:
        default: {  // S5F1
                    pMsgSend = new ASMsg(5, 1, w, 0);
                    
                    pMsgSend->getData()->SetFirstValue(SEMI_L, NULL, 3);

                    SECS_B ALCD = pAL->getALCD();
                    pMsgSend->getData()->SetNextValue(SEMI_B, &ALCD, 1);

                    VID ALID = pAL->getID();
                    pMsgSend->getData()->SetNextValue(SEMI_U4, &ALID, 1);

                    const char* ALTX = pAL->getALTX();
                    pMsgSend->getData()->SetNextValue(SEMI_A, ALTX, strlen(ALTX));
                 }
    }

    return pMsgSend;
}


eSMStat CfgEquip::setAlarm(VID nID, bool bOn)
{
    eSMStat ret = SM_ERR;
    
    MutexLock lock(m_mutAlarm);
    CfgItemAL* pAL = getAL(nID);
    if (pAL->getAlarmStatus() != bOn)
    {
        pAL->setAlarmStatus(bOn);
        
        SECS_U1 nState = bOn ? 1 : 0;

        setVarValue("GemAlarmState", &nState);
        setVarValue("GemAlarmId", &nID);
        setVarValue("GemAlarmText", pAL->getALTX(), strlen(pAL->getALTX()));

        // ST "standard" extention
        static SECS_U4 alSerial = 0;
        setVarValue("GemAlarmSerial", &alSerial);
        ++alSerial;

        updateAlarmsSetVar();

        if (pAL->getEnableStatus())
        {
            //we will send the ALARM report only if AL is enabled

            SECS_U1 WBitS5 = 0;
            getVarValue("GemWBitS5", &WBitS5);

            ASMsg* pMsgSend = NULL;
//            ASMsg msgSend(5, 1, WBitS5 ? 1 : 0, 0);
            ASMsg msgRecv;

            try
            {
                pMsgSend = getAlarmMessage(pAL, WBitS5 ? 1 : 0, bOn);
//                msgSend.getData()->SetFirstValue(SEMI_L, NULL, 3);

//                SECS_B ALCD = pAL->getALCD();
//                msgSend.getData()->SetNextValue(SEMI_B, &ALCD, 1);

//                VID ALID = pAL->getID();
//                msgSend.getData()->SetNextValue(SEMI_U4, &ALID, 1);

//                const char* ALTX = pAL->getALTX();
//                msgSend.getData()->SetNextValue(SEMI_A, ALTX, strlen(ALTX));

            }
            catch (SECSError::SECS_error& MErr) 
            {
                std::string sErrDesc;
                format(sErrDesc, "Unable to set alarm ID = %u: %s!",
                    nID, MErr.ExDescription());
                throw CGEMErr(sErrDesc);
            }


            if(m_pDrv->m_bDiag && m_pDrv->m_logVerb > cgLV_00)
            {
                std::string sMsg;
                format(sMsg, "Sending AL report: '%s' - %s", pAL->getName(),
                    bOn ? "ON" : "OFF");
                m_pDrv->onDiag("CfgEq", sMsg.c_str());
            }


            ret = m_pDrv->sendSECSMsg(*pMsgSend, msgRecv);

            /*
            if(ret != SM_OK)
            {
                std::string sMsg;
                format(sMsg, "'%s' AL report send status: %s", pAL->getName(),
                    CGStatesDesc::getSMStatDesc(ret));

                if(ret == SM_SPOOLED || ret == SM_NOT_ALLOWED)
                {
                    m_pDrv->onDiag("CfgEq", sMsg.c_str());
                }
                else
                {
                    m_pDrv->onError("CfgEq", sMsg.c_str());
                }
            }
            */

            if(ret != SM_OK && ret != SM_SPOOLED && ret == SM_NOT_ALLOWED)
            {   
                std::string sMsg;
                format(sMsg, "'%s' AL report send status: %s", pAL->getName(),
                    CGStatesDesc::getSMStatDesc(ret));
                m_pDrv->onDiag("CfgEq", sMsg.c_str());
            }

            delete pMsgSend;
        }


        SECS_BYTE ACKC6 = 0;
        if (bOn)
        {
            setEvent(getCEID(pAL->getCEON()), ACKC6);
        }
        else
        {
            setEvent(getCEID(pAL->getCEOFF()), ACKC6);
        }
        ret = SM_OK;
    }
    else
    {
        ret = SM_OK;
    }

    return ret;
}

eSMStat CfgEquip::setAlarm(const char* pszALName, bool bOn)
{
    assert(pszALName != NULL);
    return setAlarm(getALID(pszALName), bOn);
}

void CfgEquip::noteAlarm(ALID nID, bool bOn)
{
    MutexLock lock(m_pDrv->m_mutSchedNotifyParam);

    //will be deleted by receiver
    AlarmParam* pPrm = new AlarmParam;
    pPrm->m_nID = nID;
    pPrm->m_bOn = bOn;

    m_pDrv->m_lstSchedNotifyParam.push_back(pPrm);

    m_pDrv->m_bSchedNotifyParam = true;
    m_pDrv->m_evtSchedNotifyParam.signal();
}

void CfgEquip::noteAlarm(const char* pszALName, bool bOn)
{
    noteAlarm(getALID(pszALName), bOn);
}

void CfgEquip::setAlarmStatus(VID nID, bool bEnable)
{
    CfgItemAL* pAL = getAL(nID);

    if (pAL->getEnableStatus() != bEnable)
    {
        pAL->setEnableStatus(bEnable);

        try
        {
            CDataItem di;
            di.SetFirstValue(SEMI_L, NULL, 1);
            di.SetNextValue(SEMI_BOOL, &bEnable, 1);

            //add the value to Non-Volatile memory
            m_pCfgItemNVM_AL->addItem(nID, di);

            updateAlarmsEnabledVar();
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to set alarm ID = %u enable"
                " status, internal error!", nID);

            throw CGEMErr(sErrDesc);
        }
    }
}

void CfgEquip::setAlarmStatus(const char* pszALName, bool bEnable)
{
    assert(pszALName != NULL);
    setAlarmStatus(getALID(pszALName), bEnable);
}

bool CfgEquip::isALExist(VID nID) const
{
    return (m_mapALItems.find(nID) != m_mapALItems.end());    
}

const CfgItemCE* CfgEquip::getCfgItemCE(VID nID) const
{
    return getCE(nID);
}

const CfgItemCE* CfgEquip::getCfgItemCE(const char* pszCEName) const
{
    assert(pszCEName != NULL);
    return getCE(getCEID(pszCEName));   
}

VID CfgEquip::getCEID(const char* pszCEName) const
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
            " CE with name = '%s' does not exist!", pszCEName);

        throw CGEMErr(sErrDesc);
    }
}


void CfgEquip::getCEIDList(ListVID& lstCEID) const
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

bool CfgEquip::isCEExist(VID nID) const
{
    return (m_mapCEItems.find(nID) != m_mapCEItems.end());    
}

eSMStat CfgEquip::setEvent(CEID nID, SECS_BYTE& ACKC6)
{
    eSMStat ret = SM_OK;

    CfgItemCE* pCE = getCE(nID);
    if (pCE->getEnableStatus())
    {
        //we will send the event report only if CE is enabled
        SECS_U1 WBitS6 = 0;
        SECS_BOOL ReportType = 0;   //0 : not annotated - S6F11, (or S6F6 - ST "standard" extension)
                                    //1 : annotated  - S6F13; (or S6F3 - ST "standard" extension)

        // ST "standard" extension
        SECS_U1 CfgEvents = 0;      // 0 : use (S6F9 / S6F3)
                                    // 1 : use (S6F11 / S6F13)

        getVarValue("GemWBitS6", &WBitS6);
        getVarValue(varEcGemReportType, &ReportType);
        getVarValue(varEcGemConfigEvents, &CfgEvents);


        if(m_pDrv->m_bDiag && m_pDrv->m_logVerb > cgLV_00)
        {
            std::string sMsg;
            format(sMsg, "Sending CE report: '%s'", pCE->getName());
            m_pDrv->onDiag("CfgEq", sMsg.c_str());
        }

        // Prepare array to choose from
        unsigned char repF;
        if(CfgEvents == 0)
        {
            repF = (ReportType ? 3 : 9);
        }
        else
        {
            repF = (ReportType ? 13 : 11);
        }

        try
        {
            ASMsg msgSend(6, repF, WBitS6 ? 1 : 0, 0);
            ASMsg msgRecv;

            prepareEventReport(nID, *msgSend.getData(), ReportType, (CfgEvents == 0));   
            
            ret = m_pDrv->sendSECSMsg(msgSend, msgRecv);

            /*
            if(ret != SM_OK)
            {
                std::string sMsg;
                format(sMsg, "CE report '%s' send status: %s", 
                    pCE->getName(), CGStatesDesc::getSMStatDesc(ret));
                if(ret == SM_SPOOLED || ret == SM_NOT_ALLOWED)
                {
                    m_pDrv->onDiag("CfgEq", sMsg.c_str());
                }
                else
                {
                    m_pDrv->onError("CfgEq", sMsg.c_str());
                }
            }
            */

            if(ret != SM_OK && ret != SM_SPOOLED && ret != SM_NOT_ALLOWED)
            {
                std::string sMsg;
                format(sMsg, "CE report '%s' send status: %s", 
                    pCE->getName(), CGStatesDesc::getSMStatDesc(ret));
                m_pDrv->onDiag("CfgEq", sMsg.c_str());
            }

            if(ret == SM_OK && WBitS6)
            {
                CDataItem* pDI = msgRecv.getData();
                pDI->GetFirstValueEx(SEMI_B, &ACKC6, 1);
            }
        }
        catch (SECSError::SECS_error& MErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in setEvent(): %s!", MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());
        }
    }
    return ret;
}

eSMStat CfgEquip::sendEventReportMsg(bool bPost, const CollEventParam* pPrm,
                                     SECS_BYTE& ACKC6)
{
    eSMStat ret = SM_ERR;
    try
    {
        CfgItemCE* pCE = getCE(pPrm->m_nID);

        if(m_pDrv->m_bDiag && m_pDrv->m_logVerb > cgLV_00)
        {
            std::string sMsg;
            format(sMsg, "Sending CE report: '%s'", pCE->getName());
            m_pDrv->onDiag("CfgEq", sMsg.c_str());
        }

        if(bPost)
        {
            ret = m_pDrv->postSECSMsg(pPrm->m_msgReport);
        }
        else
        {
            ASMsg msgRecv;
            ret = m_pDrv->sendSECSMsg(pPrm->m_msgReport, msgRecv);

            if(ret == SM_OK && pPrm->m_msgReport.getHeader().W)
            {
                CDataItem* pDI = msgRecv.getData();
                pDI->GetFirstValueEx(SEMI_B, &ACKC6, 1);
            }
        }

        if(ret != SM_OK && ret != SM_SPOOLED && ret != SM_NOT_ALLOWED)
        {
            std::string sMsg;
            format(sMsg, "CE report '%s' send status: %s", 
                pCE->getName(), CGStatesDesc::getSMStatDesc(ret));
            m_pDrv->onDiag("CfgEq", sMsg.c_str());
        }
    }
    catch (SECSError::SECS_error& MErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in setEvent(): %s!", MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }
    return ret;
}

eSMStat CfgEquip::setEvent(const char* pszCEName, SECS_BYTE& ACKC6)
{
    assert(pszCEName != NULL);
    return setEvent(getCEID(pszCEName), ACKC6);
}

eSMStat CfgEquip::postEvent(CEID nID)
{
    eSMStat ret = SM_OK;

    CfgItemCE* pCE = getCE(nID);
    if (pCE->getEnableStatus())
    {
        //we will send the event report only if CE is enabled
        SECS_U1 WBitS6 = 0;
        SECS_BOOL ReportType = 0;   //0 : not annotated - S6F11, (or S6F6 - ST "standard" extension)
                                    //1 : annotated  - S6F13; (or S6F3 - ST "standard" extension)
        // ST "standard" extension
        SECS_U1 CfgEvents = 0;      // 0 : use (S6F9 / S6F3)
                                    // 1 : use (S6F11 / S6F13)

        getVarValue("GemWBitS6", &WBitS6);
        getVarValue(varEcGemReportType, &ReportType);
        getVarValue(varEcGemConfigEvents, &CfgEvents);

        if(m_pDrv->m_bDiag && m_pDrv->m_logVerb > cgLV_00)
        {
            std::string sMsg;
            format(sMsg, "Sending CE report: '%s'", pCE->getName());
            m_pDrv->onDiag("CfgEq", sMsg.c_str());
        }

        // Prepare array to choose from
        unsigned char repF;
        if(CfgEvents == 0)
        {
            repF = (ReportType ? 3 : 9);
        }
        else
        {
            repF = (ReportType ? 13 : 11);
        }

        try
        {
            ASMsg msgSend(6, repF, WBitS6 ? 1 : 0, 0);
            prepareEventReport(nID, *msgSend.getData(), ReportType, (CfgEvents == 0));

            ret = m_pDrv->postSECSMsg(msgSend);

            /*
            if(ret != SM_OK)
            {
                std::string sMsg;
                format(sMsg, "CE report '%s' send status: %s", 
                    pCE->getName(), CGStatesDesc::getSMStatDesc(ret));
                if(ret == SM_SPOOLED || ret == SM_NOT_ALLOWED)
                {
                    m_pDrv->onDiag("CfgEq", sMsg.c_str());
                }
                else
                {
                    m_pDrv->onError("CfgEq", sMsg.c_str());
                }
            }
            */

            if(ret != SM_OK && ret != SM_SPOOLED && ret != SM_NOT_ALLOWED)
            {
                std::string sMsg;
                format(sMsg, "CE report '%s' send status: %s", 
                    pCE->getName(), CGStatesDesc::getSMStatDesc(ret));
                m_pDrv->onDiag("CfgEq", sMsg.c_str());
            }
        }
        catch (SECSError::SECS_error& MErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in setEvent(): %s!", MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());
        }
    }
    return ret;
}

eSMStat CfgEquip::postEvent(const char* pszCEName)
{
    assert(pszCEName != NULL);
    return postEvent(getCEID(pszCEName)); 
}

void CfgEquip::noteEvent(CEID nID)
{
    MutexLock lock(m_pDrv->m_mutSchedNotifyParam);
    
    CfgItemCE* pCE = getCE(nID);
    if (pCE && pCE->getEnableStatus())
    {
        //will be deleted by receiver
        CollEventParam* pPrm = new CollEventParam;
        pPrm->m_nID = nID;

        //we will send the event report only if CE is enabled
        SECS_U1 WBitS6 = 0;
        SECS_BOOL ReportType = 0;   //0 : not annotated - S6F11, (or S6F6 - ST "standard" extension)
                                    //1 : annotated  - S6F13; (or S6F3 - ST "standard" extension)
        // ST "standard" extension
        SECS_U1 CfgEvents = 0;      // 0 : use (S6F9 / S6F3)
                                    // 1 : use (S6F11 / S6F13)

        getVarValue("GemWBitS6", &WBitS6);
        getVarValue(varEcGemReportType, &ReportType);
        getVarValue(varEcGemConfigEvents, &CfgEvents);

        // Prepare array to choose from
        unsigned char repF;
        if(CfgEvents == 0)
        {
            repF = (ReportType ? 3 : 9);
        }
        else
        {
            repF = (ReportType ? 13 : 11);
        }

        ASMsg msgSend(6, repF, WBitS6 ? 1 : 0, 0);
        pPrm->m_msgReport = msgSend;

        prepareEventReport(nID, *pPrm->m_msgReport.getData(), ReportType, (CfgEvents == 0));   

        m_pDrv->m_lstSchedNotifyParam.push_back(pPrm);

        m_pDrv->m_bSchedNotifyParam = true;
        m_pDrv->m_evtSchedNotifyParam.signal();
    }
}

void CfgEquip::noteEvent(const char* pszCEName)
{
    noteEvent(getCEID(pszCEName));
}

void CfgEquip::setEventStatus(VID nID, bool bEnable)
{
    CfgItemCE* pEvent = getCE(nID);

    ListVID lstRPTID;
    MapCERep::iterator iter = m_mapCERep.find(nID);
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

            VID nRPTID = 0;

            ListVID::iterator iterRPT;

            for (iterRPT = lstRPTID.begin(); 
                iterRPT != lstRPTID.end(); 
                ++iterRPT)
            {
                nRPTID = (*iterRPT);
                diCERpt.SetNextValue(SEMI_U4, &nRPTID, 1);
            }

            m_pCfgItemNVM_CE->addItem(nID, diCERpt);

            updateEventsEnabledVar();
        }
        catch(SECSError::SECS_error& MErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to set enable status of CEID = %u: %s!",
                nID, MErr.ExDescription());
            throw CGEMErr(sErrDesc);
        }
    }
}

void CfgEquip::setEventStatus(const char* pszCEName, bool bEnable)
{
    assert(pszCEName != NULL);
    setEventStatus(getCEID(pszCEName), bEnable);
}

bool CfgEquip::isXMLValid(const char* pszCfgFileName)
{
    xmlParserCtxtPtr ctxt; 
    xmlDocPtr doc;

    ctxt = xmlNewParserCtxt();
    if (ctxt == NULL) 
    {
        return false;
    }
    
    doc = xmlCtxtReadFile(ctxt, pszCfgFileName, NULL, XML_PARSE_DTDVALID);
    if (doc == NULL) 
    {
        xmlFreeDoc(doc);
        xmlFreeParserCtxt(ctxt);

        return false;
    }
    if (ctxt->valid == 0)
    {
        xmlFreeDoc(doc);
        xmlFreeParserCtxt(ctxt);

        return false;
    }

    xmlFreeDoc(doc);
    xmlFreeParserCtxt(ctxt);
    return true;
}

void cleanupXMLParser(const xmlDocPtr doc)
{
    xmlFreeDoc(doc);
    
    /*
    *Free the global variables that may
    *have been allocated by the parser.
    */
    xmlCleanupParser();
}

void CfgEquip::parseXMLFile(const char* pszCfgFileName)
{
    LIBXML_TEST_VERSION

    xmlDocPtr doc = xmlParseFile(pszCfgFileName);
    if (doc == NULL) 
    {
        cleanupXMLParser(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document!", pszCfgFileName);
        throw CGEMErr(sErrDesc);
    }

    //Validate XML
    if (!isXMLValid(pszCfgFileName))
    {
        cleanup();
        cleanupXMLParser(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error: %s is an invalid XML file!", pszCfgFileName);
        throw CGEMErr(sErrDesc);
    }

    xmlNodePtr cur = xmlDocGetRootElement(doc); 
    if (cur == NULL) 
    {
        cleanup();
        cleanupXMLParser(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document, empty document!", 
            pszCfgFileName);
        throw CGEMErr(sErrDesc);
    }

    if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_ROOT)) 
    {
        cleanup();
        cleanupXMLParser(doc);

        std::string sErrDesc;
        format(sErrDesc, "Error parsing %s document, wrong document!", 
            pszCfgFileName);
        throw CGEMErr(sErrDesc);
    }

    cur = cur->xmlChildrenNode;
    while (cur != NULL)
    {
        if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_DEVICE) == 0)
        {
            //processing HSMS driver's parameters
            try
            {
                m_pCfgItemHSMS = new CfgItemHSMS(cur);  
            }
            catch (CGEMErr const&) 
            {
                cleanup();
                
                cleanupXMLParser(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_EC) == 0)
        {
            //processing equipment constants - EC
            try
            {
                CfgItemEC* pItem = new CfgItemEC(cur);  
                addVarToDB(pItem);
            }
            catch (CGEMErr const&) 
            {
                cleanup();

                cleanupXMLParser(doc);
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
            catch (CGEMErr const&) 
            {
                cleanup();

                cleanupXMLParser(doc);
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
            catch (CGEMErr const&) 
            {
                cleanup();
                
                cleanupXMLParser(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_AL) == 0)
        {
            //processing alarms - AL
            try
            {
                CfgItemAL* pItem = new CfgItemAL(cur);  
                addALToDB(pItem);
            }
            catch (CGEMErr const&) 
            {
                cleanup();

                cleanupXMLParser(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_CE) == 0)
        {
            //processing collection events - CE
            try
            {
                CfgItemCE* pItem = new CfgItemCE(cur);  
                addCEToDB(pItem);
            }
            catch (CGEMErr const&) 
            {
                cleanup();

                cleanupXMLParser(doc);
                throw;
            }
        }
        else if (xmlStrcmp(cur->name, (const xmlChar *)szITEM_TB) == 0)
        {
            //processing tables - TB
            try
            {
                CfgItemTB* pItem = new CfgItemTB(cur);  
                addTBToDB(pItem);
            }
            catch (CGEMErr const&) 
            {
                cleanup();

                cleanupXMLParser(doc);
                throw;
            }
        }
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
    cleanupXMLParser(doc);
}

void CfgEquip::cleanup()
{
    //terminate trace reports if any
    for (MapTrace::iterator iterTR = m_mapTrace.begin(); 
        iterTR != m_mapTrace.end(); 
        ++iterTR)
    {
        traceTerminate((*iterTR).first);
    }

    {
        MutexLock lock(m_mutExit);
        m_bQuit = true;
        m_evtExit.broadcast();
    }

    delete m_pThreadLimit;
    m_pThreadLimit = NULL;
            
    if (!m_mapVar.empty())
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

    if (!m_mapALItems.empty())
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

    if(!m_lstTables.empty())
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
    m_pCfgItemHSMS = NULL;

    delete m_pCfgItemNVM_EC;
    m_pCfgItemNVM_EC = NULL;

    delete m_pCfgItemNVM_AL;
    m_pCfgItemNVM_AL = NULL;

    delete m_pCfgItemNVM_CE;
    m_pCfgItemNVM_CE = NULL;

    delete m_pCfgItemNVM_RPT;
    m_pCfgItemNVM_RPT = NULL;

    delete m_pCfgItemNVM_LIM;
    m_pCfgItemNVM_LIM = NULL;
}

void CfgEquip::addVarToDB(CfgItemVAR* pVar)
{
    PairVar prVar(pVar->getID(), pVar);
    std::pair<MapVar::iterator, bool> p1 = m_mapVar.insert(prVar);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable with ID = %u already"
            " exists in database!", pVar->getID());

        throw CGEMErr(sErrDesc);
    }

    PairObjName prVarName (pVar->getName(), pVar->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapVarName.insert(prVarName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: variable '%s' already"
            " exists in database!", pVar->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void CfgEquip::addALToDB(CfgItemAL* pAL)
{
    PairAL val(pAL->getID(), pAL);
    std::pair<MapAL::iterator, bool> p1 = m_mapALItems.insert(val);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm with ID = %u already"
            " exists in database!", pAL->getID());

        throw CGEMErr(sErrDesc);
    }

    PairObjName valName(pAL->getName(), pAL->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapALName.insert(valName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: alarm '%s' already"
            " exists in database!", pAL->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void CfgEquip::addCEToDB(CfgItemCE* pCE)
{
    PairCE val(pCE->getID(), pCE);
    std::pair<MapCE::iterator, bool> p1 = m_mapCEItems.insert(val);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event with ID = %u already"
            " exists in database!", pCE->getID());

        throw CGEMErr(sErrDesc);
    }

    PairObjName valName(pCE->getName(), pCE->getID());
    std::pair<MapObjName::iterator, bool> p2 = m_mapCEName.insert(valName);

    if(!p2.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error: collection event '%s' already"
            " exists in database!", pCE->getName());

        throw CGEMErr(sErrDesc);
    }    
}

void CfgEquip::addTBToDB(CfgItemTB* pTB)
{
    m_lstTables.push_back(pTB);
}

void CfgEquip::initNVM()
{
    initECNVM();
    initALNVM();
    initCENVM();
    initRPTNVM();
    initLIMNVM();
}

void CfgEquip::initECNVM()
{
    std::string sFileDir = m_sRTPath + "equipDC";
    std::string sFileName = sFileDir + "/" + szECNVM_FILE;

    makeDirIfMissing(sFileDir);


    m_pCfgItemNVM_EC = new CfgItemNVM(sFileName.c_str());

    std::list<unsigned int> lstID;
    m_pCfgItemNVM_EC->getItemsID(lstID);

    std::list<unsigned int>::iterator iterID;
    for(iterID = lstID.begin(); iterID != lstID.end(); ++iterID)
    {
        VID& nID = (*iterID);

        CDataItem di;
        m_pCfgItemNVM_EC->getItem(nID, di);

        try 
        {
            CfgItemVAR* pVar = getVar(nID);
            if(pVar->getVarType() == cgEC)
            {
                pVar->setValue(di);
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "NVM contains variable ID=%u,"
                    " which is not an EC var!", nID);

                throw CGEMErr(sErrDesc);
            }

        }
        catch (CGEMErr const&) 
        {   
            delete m_pCfgItemNVM_EC;
            m_pCfgItemNVM_EC = NULL;

            throw;
        }   
        catch (SECSError::SECS_error& MErr) 
        {   
            delete m_pCfgItemNVM_EC;
            m_pCfgItemNVM_EC = NULL;

            std::string sErrDesc;
            format(sErrDesc, "Error reading from EC NVM file: %s!",
                MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());
        } 
    }
}

void CfgEquip::initALNVM()
{
    //AL NVM initialization
    std::string sFileDir= m_sRTPath + "equipDC";
    std::string sFileName = sFileDir + "/" + szALNVM_FILE;

    makeDirIfMissing(sFileDir);

    m_pCfgItemNVM_AL = new CfgItemNVM(sFileName.c_str());

    std::list<unsigned int> lstID;
    m_pCfgItemNVM_AL->getItemsID(lstID);

    std::list<unsigned int>::iterator iterID;
    for(iterID = lstID.begin(); iterID != lstID.end(); ++iterID)
    {
        VID& nID = (*iterID);

        CDataItem di;
        m_pCfgItemNVM_AL->getItem(nID, di);

        try 
        {
            CfgItemAL* pAL = getAL(nID);
            di.GetFirstValue(SEMI_L, NULL);

            bool bEnableStatus = false;
            di.GetNextValue(SEMI_BOOL, &bEnableStatus);

            pAL->setEnableStatus(bEnableStatus);
        }
        catch (CGEMErr const&) 
        {   
            delete m_pCfgItemNVM_AL;
            m_pCfgItemNVM_AL = NULL;

            throw;
        } 
        catch (SECSError::SECS_error& MErr) 
        {   
            delete m_pCfgItemNVM_AL;
            m_pCfgItemNVM_AL = NULL;

            std::string sErrDesc;
            format(sErrDesc, "Error reading from AL NVM file: %s!",
                MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());

        }   
    }
}

void CfgEquip::initCENVM()
{
    //CE NVM initialization
    std::string sFileDir = m_sRTPath + "equipDC";
    std::string sFileName = sFileDir + "/" + szCENVM_FILE;

    makeDirIfMissing(sFileDir);

    m_pCfgItemNVM_CE = new CfgItemNVM(sFileName.c_str());
   
    std::list<unsigned int> lstID;
    m_pCfgItemNVM_CE->getItemsID(lstID);
   
    std::list<unsigned int>::iterator iterID;
    for(iterID = lstID.begin(); iterID != lstID.end(); ++iterID)
    {
        VID& nID = (*iterID);

        ListVID lstRPTID;

        CDataItem di;
        m_pCfgItemNVM_CE->getItem(nID, di);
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

                CfgItemCE* pCE = getCE(nID);
                pCE->setEnableStatus(bIsEnabled);

                SECS_COUNT nRPTIDCount = di.GetNextValue(SEMI_L, NULL);

                RPTID uiRptID;
                for (SECS_COUNT i = 0; i < nRPTIDCount ; ++i)
                {
                    di.GetNextValue(SEMI_U4, &uiRptID);
                    lstRPTID.push_back(uiRptID);
                }

                PairRep val(nID, lstRPTID);
                //amargary: 07 July, 2006
                //unused variable
                //std::pair<MapRep::iterator, bool> p1 = m_mapCERep.insert(val);
                m_mapCERep.insert(val);
            }
            else
            {
                delete m_pCfgItemNVM_CE;
                m_pCfgItemNVM_CE = NULL;

                std::string sErrDesc;
                format(sErrDesc, "Wrong data in CE NVM found!");
                throw CGEMErr(sErrDesc);
            }
        }
        catch (CGEMErr const&) 
        {   
            delete m_pCfgItemNVM_CE;
            m_pCfgItemNVM_CE = NULL;

            throw;
        }   
        catch (SECSError::SECS_error& MErr) 
        {   
            delete m_pCfgItemNVM_CE;
            m_pCfgItemNVM_CE = NULL;

            std::string sErrDesc;
            format(sErrDesc, "Error reading from CE NVM file: %s!",
                MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());
        }   
    }
}

void CfgEquip::initRPTNVM()
{
    //RPT NVM initialization
    std::string sFileDir = m_sRTPath + "equipDC";
    std::string sFileName = sFileDir + "/" + szRPTNVM_FILE;

    makeDirIfMissing(sFileDir);

    m_pCfgItemNVM_RPT = new CfgItemNVM(sFileName.c_str());

    std::list<unsigned int> lstID;
    m_pCfgItemNVM_RPT->getItemsID(lstID);
    
    std::list<unsigned int>::iterator iterID;
    for(iterID = lstID.begin(); iterID != lstID.end(); ++iterID)
    {
        ListVID lstVID;

        VID& nRepID = (*iterID);

        CDataItem di;
        m_pCfgItemNVM_RPT->getItem(nRepID, di);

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

            VID nVarID;
            for (SECS_COUNT i = 0; i < nVIDCount; ++i)
            {
                di.GetNextValue(SEMI_U4, &nVarID);
                lstVID.push_back(nVarID);
            }

            PairRep val(nRepID, lstVID);
            //amargary: 07 July, 2006
            //unused variable
            //std::pair<MapRep::iterator, bool> p1 = m_mapRep.insert(val);
            m_mapRep.insert(val);
        }
        catch (CGEMErr const&) 
        {   
            delete m_pCfgItemNVM_RPT;
            m_pCfgItemNVM_RPT = NULL;

            throw;
        }   
        catch (SECSError::SECS_error& MErr) 
        {   
            delete m_pCfgItemNVM_RPT;
            m_pCfgItemNVM_RPT = NULL;

            std::string sErrDesc;
            format(sErrDesc, "Error reading from REP NVM file: %s!",
                MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());

        }   
    }
}

void CfgEquip::initLIMNVM()
{
    //LIMITS NVM initialization
    std::string sFileDir = m_sRTPath + "equipDC";
    std::string sFileName = sFileDir + "/" + szLIMNVM_FILE;

    makeDirIfMissing(sFileDir);

    m_pCfgItemNVM_LIM = new CfgItemNVM(sFileName.c_str());

    std::list<unsigned int> lstID;
    m_pCfgItemNVM_LIM->getItemsID(lstID);

    std::list<unsigned int>::iterator iterID;
    for(iterID = lstID.begin(); iterID != lstID.end(); ++iterID)
    {
        VID& nID = (*iterID);

        CDataItem di;
        m_pCfgItemNVM_LIM->getItem(nID, di);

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
                            pLimitPrm->m_diUpperDB.SetFirstValue(type, &bVal, 1);

                            bVal = false;
                            di.GetNextValue(type, &bVal);
                            pLimitPrm->m_diLowerDB.SetFirstValue(type, &bVal, 1);
                        }
                        else if (CDataItem::IsDataTypeInGroup(type, SEMI_GI))
                        {
                            SECS_I8 iVal = 0;

                            di.GetNextValue(type, &iVal);
                            pLimitPrm->m_diUpperDB.SetFirstValue(type, &iVal, 1);

                            iVal = 0;
                            di.GetNextValue(type, &iVal);
                            pLimitPrm->m_diLowerDB.SetFirstValue(type, &iVal, 1);

                        }
                        else if (CDataItem::IsDataTypeInGroup(type, SEMI_GF))
                        {
                            if (type == SEMI_F4)
                            {
                                SECS_F4 fVal = 0;

                                di.GetNextValue(type, &fVal);
                                pLimitPrm->m_diUpperDB.SetFirstValue(type, &fVal, 1);

                                fVal = 0;
                                di.GetNextValue(type, &fVal);
                                pLimitPrm->m_diLowerDB.SetFirstValue(type, &fVal, 1);
                            }
                            else
                            {
                                SECS_F8 fVal = 0;

                                di.GetNextValue(type, &fVal);
                                pLimitPrm->m_diUpperDB.SetFirstValue(type, &fVal, 1);

                                fVal = 0;
                                di.GetNextValue(type, &fVal);
                                pLimitPrm->m_diLowerDB.SetFirstValue(type, &fVal, 1);
                            }
                        }
                        else if (CDataItem::IsDataTypeInGroup(type, SEMI_GU))
                        {
                            SECS_U8 uVal = 0;

                            di.GetNextValue(type, &uVal);
                            pLimitPrm->m_diUpperDB.SetFirstValue(type, &uVal, 1);

                            uVal = 0;
                            di.GetNextValue(type, &uVal);
                            pLimitPrm->m_diLowerDB.SetFirstValue(type, &uVal, 1);
                        }
                        else
                        {
                            delete pLimitPrm;

                            throw CGEMErr("Wrong data type for LOWERDB or"
                                " UPPERDB while reading from limits NVM!");
                        }  

                        lstLIM.push_back(pLimitPrm);
                    }
                    else
                    {
                        throw CGEMErr("Wrong number of list items"
                            " while reading from limits NVM!");
                    }
                }
                else
                {
                    throw CGEMErr("Wrong number of list items"
                        " while reading from limits NVM!");
                }
            }

            //insert the list of limits to the limits map
            PairLimit val(nID, lstLIM);
            //amargary: 07 July, 2006
            //unused variable
            //std::pair<MapLimit::iterator, bool> p1 = m_mapLimit.insert(val);
            m_mapLimit.insert(val);
        }
        catch (CGEMErr const&) 
        {   
            delete m_pCfgItemNVM_LIM;
            m_pCfgItemNVM_LIM = NULL;

            throw;
        }   
        catch (SECSError::SECS_error& MErr) 
        {   
            delete m_pCfgItemNVM_LIM;
            m_pCfgItemNVM_LIM = NULL;

            std::string sErrDesc;
            format(sErrDesc, "Error reading from LIM NVM file: %s!",
                MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());
        }   
    }
}

void CfgEquip::updateEventsEnabledVar()
{
    ListVID lstCEEnabled;
    MapCE::iterator iter;

    for (iter = m_mapCEItems.begin(); iter != m_mapCEItems.end(); ++iter)
    {
        CfgItemCE* pCollEvent = (*iter).second;
        if (pCollEvent->getEnableStatus())
        {
            lstCEEnabled.push_back(pCollEvent->getID());
        }
    }

    CDataItem diValue;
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

        CfgItemVAR* pVar = getVar(getVarID("GemEventsEnabled"));

        pVar->setValue(diValue);

    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set GemEventEnabled variable value: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}


void CfgEquip::updateAlarmsEnabledVar()
{
    ListVID lstALEnabled;
    MapAL::iterator iter;

    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        CfgItemAL* pAlarm = (*iter).second;
        if (pAlarm->getEnableStatus())
        {
            lstALEnabled.push_back(pAlarm->getID());
        }
    }

    CDataItem diValue;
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

        CfgItemVAR* pVar = getVar(getVarID("GemAlarmsEnabled"));
        pVar->setValue(diValue);

    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set GemAlarmsEnabled variable value: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }

}
void CfgEquip::updateAlarmsSetVar()
{
    ListVID lstALSet;
    MapAL::iterator iter;

    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        CfgItemAL* pAlarm = (*iter).second;
        if (pAlarm->getAlarmStatus())
        {
            lstALSet.push_back(pAlarm->getID());
        }
    }

    CDataItem diValue;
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

        CfgItemVAR* pVar = getVar(getVarID("GemAlarmsSet"));

        pVar->setValue(diValue);

    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set GemAlarmsSet variable value: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }
}

CfgItemVAR* CfgEquip::getVar(VID nID) const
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
            " exist in database!", nID);

        throw CGEMErr(sErrDesc);
    }
}

CfgItemAL* CfgEquip::getAL(VID nID) const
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
            " exist in database!", nID);
        throw CGEMErr(sErrDesc);
    }
}

CfgItemCE* CfgEquip::getCE(VID nID) const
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
            " exist in database!", nID);
        throw CGEMErr(sErrDesc);
    }
}

void CfgEquip::validateDataBase()
{
    //Step 1: check that all built-in objects exists and
    //        parameters are appropriate
    checkBuiltInObjects();

    //Step 2: check alarms for existence of referenced events
    checkAlarmsReferences();

}

void CfgEquip::checkBuiltInObjects()
{
    //check EC objects
    checkVar(varEcGemConfigEvents, cgEC, cgPUBLIC, SEMI_U1);
    checkVar(varEcGemReportType, cgEC, cgPUBLIC, SEMI_BOOL);
    checkVar("GemWBitS6", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemEstabCommTimeout", cgEC, cgPUBLIC, SEMI_U2);
    checkVar("GemInitCommState", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemInitControlState", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemOfflineSubstate", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemOnlineSubstate", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemOnlineFailed", cgEC, cgPUBLIC, SEMI_U1);
    checkVar(varEcGemPollDelay, cgEC, cgPUBLIC, SEMI_U2);
    checkVar("GemTimeFormat", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemWBitS10", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemWBitS5", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("LocalTimeWhenHostSetTime", cgEC, cgPRIVATE, SEMI_U4);
    checkVar("HostTimeWhenHostSetTime", cgEC, cgPRIVATE, SEMI_U4);
    checkVar("GemConfigSpool", cgEC, cgPUBLIC, SEMI_U1);
    checkVar("GemMaxSpoolTransmit", cgEC, cgPUBLIC, SEMI_U4);
    checkVar("GemOverwriteSpool", cgEC, cgPUBLIC, SEMI_BOOL);
    checkVar("GemLimitsDelay", cgEC, cgPUBLIC, SEMI_U2);
    checkVar("GemPPDir", cgEC, cgPRIVATE, SEMI_A, 1, 255);
    checkVar("GemDSDir", cgEC, cgPRIVATE, SEMI_A, 1, 255);
//    checkVar("AramsEngTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsEqpName", cgEC, cgPUBLIC, SEMI_A, 1, 80);
//    checkVar("AramsInterruptionCtr", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsNSTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsPrdTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("GemReticleIDVerification", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("GemReticleParticleInspection", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("AramsSbyTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsSDTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsUDTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsEngInterrupt", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("AramsEngRecovery", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("AramsPowerupState", cgEC, cgPUBLIC, SEMI_A);
//    checkVar("AramsPrdRecovery", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("AramsSbyRecovery", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("AramsSubstateSelect", cgEC, cgPUBLIC, SEMI_BOOL);
//    checkVar("DSBufferSize", cgEC, cgPRIVATE, SEMI_U4);
//    checkVar("TsemOperatorID", cgEC, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("BlockingCESend", cgEC, cgPRIVATE, SEMI_U1);
//    checkVar("AramsUserMaintDelayDT", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsSuppMaintDelayDT", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsRepairTime", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsOutOfSpecInputDT", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsFacilitiesRelDT", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsDTEventCtr", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsEqRelInterruptionCtr", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsFailureCtr", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsEqRelFailureCtr", cgEC, cgPUBLIC, SEMI_U4);
//    checkVar("AramsARAMSStateNVM", cgEC, cgPRIVATE, SEMI_A, 0, 4);
//    checkVar("AramsPowerdownTimeNVM", cgEC, cgPRIVATE, SEMI_A, 12, 16);
//    checkVar("AramsLastPowerdownNVM", cgEC, cgPRIVATE, SEMI_A, 12, 16);
//    checkVar("AramsCycleCtrNVM", cgEC, cgPRIVATE, SEMI_U4);
//    checkVar("AramsPrevARAMSStateNVM", cgEC, cgPRIVATE, SEMI_A, 0, 4);
//    checkVar("AramsARAMSAccumResetNVM", cgEC, cgPRIVATE, SEMI_A, 12, 16);
//    checkVar("AramsARAMSTimestampNVM", cgEC, cgPRIVATE, SEMI_A, 12, 16);
//    checkVar("AramsPowerdownState", cgEC, cgPUBLIC, SEMI_A);

    //check SV objects
    checkVar("GemMDLN", cgSV, cgPUBLIC, SEMI_A, 1, 6);
    checkVar("GemSoftRev", cgSV, cgPUBLIC, SEMI_A, 1, 6);
    checkVar("GemDateTime", cgSV, cgPUBLIC, SEMI_A, 16, 16);
    checkVar("GemTime", cgSV, cgPUBLIC, SEMI_A, 12, 16);
    checkVar("GemPreviousProcessState", cgSV, cgPUBLIC, SEMI_U1);
    checkVar("GemProcessState", cgSV, cgPUBLIC, SEMI_U1);
    checkVar("GemAlarmState", cgSV, cgPUBLIC, SEMI_U1);
    checkVar("GemAlarmSerial", cgSV, cgPUBLIC, SEMI_U4);  // ST "standard"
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
    checkVar("GemProcessStateDesc", cgSV, cgPRIVATE, SEMI_A, 1, 1024);
//    checkVar("AramsARAMSAccumReset", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("AramsARAMSInfo", cgSV, cgPUBLIC, SEMI_A, 0, 256);
//    checkVar("AramsARAMSState", cgSV, cgPUBLIC, SEMI_A, 0, 4);
//    checkVar("AramsARAMSText", cgSV, cgPUBLIC, SEMI_A, 3, 80);
//    checkVar("AramsARAMSTimestamp", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("AramsCycleCtr", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("AramsDowntimeAlarm", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("AramsDowntimeAlarmText", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("AramsDowntimeData", cgSV, cgPUBLIC, SEMI_A, 0, 256);
//    checkVar("AramsEqpModel", cgSV, cgPUBLIC, SEMI_A, 1, 80);
//    checkVar("AramsEqpSerialNum", cgSV, cgPUBLIC, SEMI_A, 1, 80);
//    checkVar("AramsLastPowerdown", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("AramsPowerdownTime", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("GemPPFormat", cgSV, cgPUBLIC, SEMI_U1);
//    checkVar("AramsPrdState", cgSV, cgPUBLIC, SEMI_A, 4, 4);
//    checkVar("AramsPrevARAMSState", cgSV, cgPUBLIC, SEMI_A, 0, 4);
//    checkVar("GemRcpExecName", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("AramsSymptomID", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("AramsSymptomText", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemActiveSites", cgSV, cgPUBLIC, SEMI_L);
//    checkVar("TsemConfigInfo", cgSV, cgPUBLIC, SEMI_A, 0, 255);
//    checkVar("TsemDatalogConfig", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemDatalogPlanName", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemDockingStatus", cgSV, cgPUBLIC, SEMI_BOOL);
//    checkVar("TsemEnabledSites", cgSV, cgPUBLIC, SEMI_L);
//    checkVar("TsemEquipMake", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemEquipSerialID", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemNumberOfHeads", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemNumberOfPins", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemPPExecVersion", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemProcessProgramID", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemTestBoardCalStatus", cgSV, cgPUBLIC, SEMI_BOOL);
//    checkVar("TsemTestBoardID", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemTestBoardPosition", cgSV, cgPUBLIC, SEMI_U4, 0, 2);
//    checkVar("TsemTestBoardSiteID", cgSV, cgPUBLIC, SEMI_L, 3, 3);
//    checkVar("TsemTestBoardType", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemTestHeadID", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemTestHeadStatus", cgSV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemVirtualConfig", cgSV, cgPUBLIC, SEMI_L);
//    checkVar("TsemCalDate", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("TsemCalFixtureID", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemCalInterval", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("TsemCalStatus", cgSV, cgPUBLIC, SEMI_BOOL);
//    checkVar("TsemDiagDate", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("TsemDiagFixtureID", cgSV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemDiagInterval", cgSV, cgPUBLIC, SEMI_A, 12, 16);
//    checkVar("TsemDiagStatus", cgSV, cgPUBLIC, SEMI_BOOL);

    checkVar("GemCurrentLotId", cgSV, cgPUBLIC, SEMI_A, 0, 16);             // ST new
    checkVar("GemCurrentLoadedJobName", cgSV, cgPUBLIC, SEMI_A, 0, 80);     // ST new
    checkVar("GemCurrentLoadedJobVersion", cgSV, cgPUBLIC, SEMI_A, 0, 80);  // ST new
    checkVar("GemCardType", cgSV, cgPUBLIC, SEMI_A, 0, 80);      // ST new
    checkVar("GemCardID", cgSV, cgPUBLIC, SEMI_A, 0, 80);                   // ST new
    checkVar("GemCurrentWorkingSTDF", cgSV, cgPUBLIC, SEMI_A, 0, 255);      // ST new
    checkVar("GemCurrentSTDF", cgSV, cgPUBLIC, SEMI_A, 0, 255);             // ST new


    //check DV objects
    checkVar("GemAlarmId", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("GemAlarmText", cgDV, cgPUBLIC, SEMI_A, 0, 40);
    checkVar("GemECChangedId", cgDV, cgPUBLIC, SEMI_U4);
    checkVar("GemPPChangeName", cgDV, cgPUBLIC, SEMI_A, 0, 80);
    checkVar("GemPPChangeStatus", cgDV, cgPUBLIC, SEMI_U1);
//    checkVar("GemPPError", cgDV, cgPUBLIC, SEMI_A, 0, 256);
//    checkVar("GemLimitVariable", cgDV, cgPUBLIC, SEMI_U4);
    checkVar("GemEventLimit", cgDV, cgPUBLIC, SEMI_B);
    checkVar("GemTransitionType", cgDV, cgPUBLIC, SEMI_B);
//    checkVar("GemOperatorCommand", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("GemDataSetName", cgDV, cgPUBLIC, SEMI_A, 0, 512);
//    checkVar("GemRcpChangeName", cgDV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("GemRcpChangeStatus", cgDV, cgPUBLIC, SEMI_U1);
//    checkVar("GemTRATID", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("GemTRJOBIDENT", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("GemTRJOBNM", cgDV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("GemTRLNK", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemAddress", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemChannel", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemClassID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemClassName", cgDV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemCycle", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemFunctionalResult", cgDV, cgPUBLIC, SEMI_B, 0, 1);

    // Do not check these values, since they may be of different types
    // (SPR 161068) TODO: See what this ends up in and then develop something nicer.
    //checkVar("TsemHardBinID", cgDV, cgPUBLIC, SEMI_U4);
    //checkVar("TsemSoftBinID", cgDV, cgPUBLIC, SEMI_U4);

//    checkVar("TsemHardBinName", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemHighLimit", cgDV, cgPUBLIC, SEMI_L);
    checkVar("TsemPass", cgDV, cgPUBLIC, SEMI_BOOL);
//    checkVar("TsemPatternName", cgDV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemPinID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemRange", cgDV, cgPUBLIC, SEMI_F4);
//    checkVar("TsemRealResult", cgDV, cgPUBLIC, SEMI_F4);
//    checkVar("TsemSignal", cgDV, cgPUBLIC, SEMI_L);
    checkVar("TsemSiteID", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemSoftBinName", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemSoftwareBuildID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemSoftwareName", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemSoftwareType", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemSoftwareVersion", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemStartTestPortID", cgDV, cgPUBLIC, SEMI_A, 0, 80);
//    checkVar("TsemTestID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTestInstance", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTestName", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTestSetup", cgDV, cgPUBLIC, SEMI_L);
    checkVar("TsemTestStatus", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemTestTime", cgDV, cgPUBLIC, SEMI_F4);
//    checkVar("TsemTestType", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTextResult", cgDV, cgPUBLIC, SEMI_L);
    checkVar("TsemUnitID", cgDV, cgPUBLIC, SEMI_U4);
//    checkVar("TsemUnits", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPClassID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPHardBinID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPHardBinClassID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPHardBinName", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPSoftBinID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPSoftBinClassID", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTPSoftBinName", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemDeviceResult", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemFunctionalTestResult", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemParametricTestResult", cgDV, cgPUBLIC, SEMI_L);
//    checkVar("TsemTextTestResult", cgDV, cgPUBLIC, SEMI_L);
    checkVar("UUTStartTime", cgDV, cgPUBLIC, SEMI_A, 12, 16);  // ST new
    checkVar("UUTStopTime",  cgDV, cgPUBLIC, SEMI_A, 12, 16);  // ST new


    //check CE objects
//    checkCE("GemControlStateChange");
    checkCE("GemEquipOffline");
    checkCE("GemControlStateLocal");
    checkCE("GemControlStateRemote");
    checkCE("GemS10Ack");
    checkCE("GemProcessStateChange");
    checkCE("GemECChanged");
    checkCE("GemPPChangeEvent");
    checkCE("GemBadPPDownload");
    checkCE("GemOperatorCommandIssued");
    checkCE("GemSpoolingActivated");
    checkCE("GemSpoolingDeactivated");
    checkCE("GemSpoolTransmitFailure");
    checkCE("ARAMSStateChange");
    checkCE("ARAMSTrans01");
    checkCE("ARAMSTrans02");
    checkCE("ARAMSTrans03");
    checkCE("ARAMSTrans04");
    checkCE("ARAMSTrans05");
    checkCE("ARAMSTrans06");
    checkCE("ARAMSTrans07");
    checkCE("ARAMSTrans08");
    checkCE("ARAMSTrans09");
    checkCE("ARAMSTrans10");
    checkCE("ARAMSTrans11");
    checkCE("ARAMSTrans12");
    checkCE("ARAMSTrans13");
    checkCE("ARAMSTrans14");
    checkCE("ARAMSTrans15");
    checkCE("TsemEnableSite");
    checkCE("TsemDisableSite");
    checkCE("GemPPSelect");

/* Do not check user-defined CEs
    checkCE("LOT-END");
    checkCE("SetupComplete");
    checkCE("LOT-START");
    checkCE("WAFER-START");
    checkCE("WAFER-END");
    checkCE("StartOfDie");
    checkCE("EndOfDie");
    checkCE("DUTResult");
    checkCE("PowerUpErrorAlarmSet");
    checkCE("PowerUpErrorAlarmCleared");
    checkCE("RuntimeErrorAlarmSet");
    checkCE("RuntimeErrorAlarmCleared");
    checkCE("HardwareFailureAlarmSet");
    checkCE("HardwareFailureAlarmCleared");
    checkCE("StartExec-Begin");
    checkCE("StartExec-Complete");
    checkCE("StartExec-Failed");
    checkCE("PPSelect-Begin");
    checkCE("PPSelect-Complete");
    checkCE("PPSelect-Failed");
    checkCE("SingleStart-Begin");
    checkCE("SingleStart-Complete");
    checkCE("SingleStart-Failed");
    checkCE("Start-Begin");
    checkCE("Start-Complete");
    checkCE("Start-Failed");
    checkCE("StartLot-Begin");
    checkCE("StartLot-Complete");
    checkCE("StartLot-Failed");
    checkCE("EndLot-Begin");
    checkCE("EndLot-Complete");
    checkCE("EndLot-Failed");
    checkCE("AbortLoad-Begin");
    checkCE("AbortLoad-Complete");
    checkCE("AbortLoad-Failed");
    checkCE("Unload-Begin");
    checkCE("Unload-Complete");
    checkCE("Unload-Failed");
    checkCE("Pause-Begin");
    checkCE("Pause-Complete");
    checkCE("Pause-Failed");
    checkCE("Resume-Begin");
    checkCE("Resume-Complete");
    checkCE("Resume-Failed");
    checkCE("Reset-Begin");
    checkCE("Reset-Complete");
    checkCE("Reset-Failed");
    checkCE("RestartTester-Begin");
    checkCE("RestartTester-Failed");
    checkCE("Shutdown-Begin");
    checkCE("Shutdown-Failed");
    checkCE("Local-Begin");
    checkCE("Local-Complete");
    checkCE("Local-Failed");
    checkCE("TestRunComplete");
    checkCE("AlarmPaused");
    checkCE("PauseAlarmClearedToPause");
    checkCE("AlarmFromProcess");
    checkCE("PauseAlarmClearedToProcess");
    checkCE("OperatorReset-Begin");
    checkCE("InitAlarmCleared");
    checkCE("AlarmFromIdle");
    checkCE("AlarmClearedToIdle");
    checkCE("STDF-Created");
    checkCE("STDF-Closed");
*/
}

void CfgEquip::checkVar(const char* pszObjectName, 
                        eGemVarType type,
                        eVarAccess access,
                        eSEMISecsType dataType,
                        int iCountMin,
                        int iCountMax)
{
    const CfgItemVAR* pVCfg = NULL;

    try
    {
        pVCfg =  getCfgItemVAR(pszObjectName);
    }
    catch(CGEMErr const&)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error, required %s '%s'"
            " is not declared in configuration file!", 
            CfgItemVAR::getVarTypeDesc(type), pszObjectName);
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
                        if(pVCfg->getMaxCount() != iCountMax)
                        {
                            std::string sErrDesc;
                            format(sErrDesc, "Incorrect '%s' %s max count,"
                                " should be '%d' instead of '%d'!",
                                pszObjectName, CfgItemVAR::getVarTypeDesc(type), 
                                iCountMax, pVCfg->getMaxCount());
                            throw CGEMErr(sErrDesc);    
                        }
                    }
                    else
                    {
                        std::string sErrDesc;
                        format(sErrDesc, "Incorrect '%s' %s min count,"
                            " should be '%d' instead of '%d'!",
                            pszObjectName, CfgItemVAR::getVarTypeDesc(type), 
                            iCountMin, pVCfg->getMinCount());
                        throw CGEMErr(sErrDesc);    
                    }
                }
                else
                {
                    std::string sErrDesc;
                    format(sErrDesc, "Incorrect '%s' %s data type,"
                        " should be '%s' instead of '%s'!",
                        pszObjectName, CfgItemVAR::getVarTypeDesc(type), 
                        CfgItemVAR::getDataTypeDesc(dataType), 
                        CfgItemVAR::getDataTypeDesc(pVCfg->getDataType()));
                    throw CGEMErr(sErrDesc);    
                }
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "Incorrect '%s' %s access type,"
                    " should be '%s' instead of '%s'!",
                    pszObjectName, CfgItemVAR::getVarTypeDesc(type),
                    CfgItemVAR::getAccessTypeDesc(access),
                    CfgItemVAR::getAccessTypeDesc(pVCfg->getAccessType()));
                throw CGEMErr(sErrDesc);    
            }
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Incorrect '%s' %s built type,"
                " should be '%s'!",
                pszObjectName, CfgItemVAR::getVarTypeDesc(type),
                CfgItemVAR::getBuiltTypeDesc(cgBUILTIN));
            throw CGEMErr(sErrDesc);    
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error, '%s' variable"
            " should be '%s' variable instead of '%s'!",
            pszObjectName, CfgItemVAR::getVarTypeDesc(type), 
            CfgItemVAR::getVarTypeDesc(pVCfg->getVarType()));

        throw CGEMErr(sErrDesc);    
    }
}

void CfgEquip::checkCE(const char* pszObjectName)
{
    const CfgItemCE* pCECfg = NULL;

    try
    {
        pCECfg =  getCfgItemCE(pszObjectName);
    }
    catch(CGEMErr const&)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error, required CE '%s'"
            " is not declared in configuration file!",
            pszObjectName);
        throw CGEMErr(sErrDesc);    
    }   

    if(pCECfg->getBuiltType() != cgBUILTIN)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error, '%s' collection event should be '%s'!",
            pszObjectName, CfgItemVAR::getBuiltTypeDesc(cgBUILTIN));

        throw CGEMErr(sErrDesc);
    }
}

void CfgEquip::checkAlarmsReferences()
{
    MapAL::iterator iter;
    for (iter = m_mapALItems.begin(); iter != m_mapALItems.end(); ++iter)
    {
        CfgItemAL* pAlarm = (*iter).second;
        const char* pszEventName = NULL;

        try
        {
            pszEventName = pAlarm->getCEON();
            getCfgItemCE(pszEventName);

            pszEventName = pAlarm->getCEOFF();
            getCfgItemCE(pszEventName);
        }
        catch(CGEMErr const&)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error, required CE '%s' for alarm '%s'"
                " is not declared in configuration file!",
                pszEventName, pAlarm->getName());
            throw CGEMErr(sErrDesc);    
        }
    }   
}

void CfgEquip::setVarValueWOCheck(VID nID, const void* pValue, 
                                  SECS_COUNT nCount)
{
    MutexRecLock lock(m_mutVarLock);
    SECS_COUNT nActual = 0;

    CfgItemVAR* pVar = getVar(nID);
    if (pVar->getVarType() == cgEC)
    {
        CfgItemEC* pECVar = dynamic_cast<CfgItemEC*>(pVar);
        assert (pECVar != NULL);

        nActual = pECVar->setValue(pValue, nCount);

        //add the value to Non-Volatile memory
        m_pCfgItemNVM_EC->addItem(nID, pECVar->getValue());
    }
    else 
    {
        nActual = pVar->setValue(pValue, nCount);
    }

    if (nActual != nCount)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to set %u variable value,"
            " internal error!", nID);

        throw CGEMErr(sErrDesc);
    }
}

void CfgEquip::setVarValueWOCheck(const char* pszVarName, 
                                  const void* pValue, 
                                  SECS_COUNT nCount)
{
    assert(pszVarName != NULL);
    setVarValueWOCheck(getVarID(pszVarName), pValue, nCount);
}

void CfgEquip::prepareEventReport(VID nCEID, CDataItem& di, 
                                  bool bIsAnnotated, bool bUseF3F9)
{
    if(!bIsAnnotated  &&  bUseF3F9)
    {
        // For S6F9 - insert an extra <B [1] 00> for PFCD which is always 0
        // (ST "standard")
        di.SetFirstValue(SEMI_L, NULL, 4);
        SECS_BYTE B = 0;
        di.SetNextValue(SEMI_B, &B, 1);
    }
    else
    {
        di.SetFirstValue(SEMI_L, NULL, 3);
    }

    //next data id
    ++m_ulDATAID;

    // ST "standard" support for "DataID" SV variable
    setVarValue(ST_DATAID_SV_VID, &m_ulDATAID, 1);

    // ST "standard" support for "PreviousCEID" SV variable
    setVarValue(ST_PREVIOUSCEID_SV_VID, &nCEID, 1);

    di.SetNextValue(SEMI_U4, &m_ulDATAID, 1);
    di.SetNextValue(SEMI_U4, &nCEID, 1);

    //now we need to know how much reports are linked to the given 
    //collection event.

    SECS_COUNT nRptCount = 0;

    ListVID lstRPTID;

    //try to find the nCEID 
    MapCERep::iterator iter = m_mapCERep.find(nCEID);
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

        SECS_U4 uiRPTID;
        
        ListVID::iterator iterRPTID;
        for (iterRPTID = lstRPTID.begin(); 
            iterRPTID != lstRPTID.end(); 
            ++iterRPTID)
        {
            di.SetNextValue(SEMI_L, NULL, 2);

            uiRPTID = (*iterRPTID);
            di.SetNextValue(SEMI_U4, &uiRPTID, 1);

            prepareIndividualReport(uiRPTID, di, 
                bIsAnnotated);
        }
    }
}

void CfgEquip::prepareIndividualReport(VID nRPTID, CDataItem& di, 
                                       bool bIsAnnotated)
{
    //we need to know how much variables are defined
    //in the report
    SECS_COUNT nVIDCount = 0;
    ListVID lstVID;

    //try to find the nRPTID 
    MapRep::iterator iterREP = m_mapRep.find(nRPTID);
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

            // ST "standard" support for exceptional behavior of Equipment Constant VID 5 "DeviceName"
            if(*iterVID == ST_DEVICENAME_EC_VID)
            {
                char szBuffer[256];
                SECS_COUNT nPos = getVarValue(ST_DEVICENAME_EC_VID, szBuffer);
                //szBuffer[nPos] = '\0';
                if(nPos == 0)
                {
                    // Insert current tester name instead of empty value
                    const std::string& strTesterName = m_pDrv->getTesterName();
                    di.SetNextValue(SEMI_A, strTesterName.c_str(), strTesterName.size());

                    continue;
                }
            }
            else if(*iterVID == ST_TIME_SV_VID   ||   *iterVID == ST_CLOCK_SV_VID)
            {
                // Force values of "GemTime" and "GemDateTime" be refreshed
                char szDateTime[MAX_TIMESTAMP_STR + 1];
                SECS_COUNT nCount = getVarValue(*iterVID, szDateTime);
                szDateTime[nCount] = '\0';

                di.SetNextValue(SEMI_A, szDateTime, nCount);

                continue;
            }


            materializeVar(*iterVID);

            const CfgItemVAR* pVar = getCfgItemVAR(*iterVID);
            di.CatDataItem(&pVar->getValue());
        }
    }
}

void CfgEquip::requestTerminal(const char* szText)
{
    unsigned char WBitS10 = 0;
    getVarValue("GemWBitS10", &WBitS10);

    try
    {
        // S10F1
        ASMsg msgSend(10, 1, WBitS10, 0);

        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);

        SECS_BYTE TID = 0;  // Always zero (ST "standard") 
        msgSend.getData()->SetNextValue(SEMI_B, &TID, 1);

        msgSend.getData()->SetNextValue(SEMI_A, szText, (SECS_COUNT)strlen(szText));
    }
    catch(SyncErr& SErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error requesting host terminal: %s!", SErr.what());
        throw CGEMErr(sErrDesc);
    }
}

SECS_BYTE CfgEquip::traceInitialize(unsigned int uiTRID, 
                                    unsigned int uiDSPER, 
                                    unsigned int uiTOTSMP, 
                                    unsigned int uiREPGSZ, 
                                    const ListVID& lstVID)
{
    SECS_B  TIAACK = 2; // return code 
                        //0 = Everything correct
                        //1 = Too many SVIDs
                        //2 = No more traces allowed
                        //3 = Invalid period
                        //>3 = Equipment-specified error
                        //4-63 Reserved

    traceTerminate(uiTRID);

    //this will be deleted in the called thread;
    TracePrm* pPrm = new TracePrm(uiTRID, uiDSPER, uiTOTSMP, 
        uiREPGSZ, lstVID, this);
    try 
    {
        Thread* pThread = new Thread(thTraceVars, pPrm);

        TraceThreadPrm* pTraceThreadPrm = new TraceThreadPrm;
        pTraceThreadPrm->m_pTracePrm = pPrm;
        pTraceThreadPrm->m_pTraceThread = pThread;

        if (m_mapTrace.find(uiTRID) != m_mapTrace.end())
        {
            m_mapTrace.erase(uiTRID);
        }

        //update the key value
        m_mapTrace.insert(MapTrace::value_type(uiTRID, pTraceThreadPrm));

        TIAACK = 0;
    }
    catch(SyncErr& SErr)
    {
        delete pPrm;
        
        std::string sErrDesc;
        format(sErrDesc, "Error creating thTraceVars thread: %s!",
            SErr.what());
        throw CGEMErr(sErrDesc);   
    }
    return TIAACK;
}

SECS_BYTE CfgEquip::traceTerminate(unsigned int uiTRID)
{
    MapTrace::iterator iter = m_mapTrace.find(uiTRID);
    if (iter != m_mapTrace.end())
    {
        TraceThreadPrm* pTraceThreadPrm = (*iter).second;
        Thread* pTraceThread = pTraceThreadPrm->m_pTraceThread;
        TracePrm* pTracePrm = pTraceThreadPrm->m_pTracePrm;

        //we need to signal the termination event of the trace
        //thread
        {
            MutexLock lock(pTracePrm->m_mutProt);
            pTracePrm->m_bExit = true;
            pTracePrm->m_evtProt.signal();
        }
        delete pTraceThread;
        delete pTracePrm;
        delete pTraceThreadPrm;
        return 0; //Everything correct
    }
    else
    {
        return 4; //specific error
    }
}


void* CfgEquip::thTraceVars(void* pvParam)
{
    TracePrm* pPrm = static_cast<TracePrm*>(pvParam);
    assert (pPrm != NULL);

    pPrm->m_pCfg->traceVars(pPrm);
        
    return NULL;
}

void CfgEquip::traceVars(TracePrm* pPrm)
{
    try
    {
        unsigned int uiSampCount = 0;
        unsigned int uiTotalCount = pPrm->m_uiTOTSMP / pPrm->m_uiREPGSZ;

        while (uiTotalCount)
        {
            if(traceVarsWaitTerm(pPrm) || uiSampCount >= uiTotalCount)
            {
                break;
            }

            unsigned char WBitS6 = 0;
            getVarValue("GemWBitS6", &WBitS6);

            // S6F1
            ASMsg msgSend(6, 1, WBitS6, 0);

            //Create message
            msgSend.getData()->SetFirstValue(SEMI_L, NULL, 4);
            msgSend.getData()->SetNextValue(SEMI_U4, &pPrm->m_uiTRID, 1);

            unsigned int uiLastSample = (uiSampCount+1)*pPrm->m_uiREPGSZ;
            msgSend.getData()->SetNextValue(SEMI_U4, &uiLastSample, 1);

            char szTime[MAX_TIMESTAMP_STR + 1];
            SECS_COUNT nCount = getVarValue("GemTime", szTime);
            szTime[nCount] = '\0';

            msgSend.getData()->SetNextValue(SEMI_A, szTime, 
                (SECS_COUNT)strlen(szTime));

            unsigned int uiTotalVarsCount = 
                pPrm->m_lstVID.size() * pPrm->m_uiREPGSZ;

            msgSend.getData()->SetNextValue(SEMI_L, NULL, 
                uiTotalVarsCount);

            ListVID::iterator iter;
            for (unsigned int i = 0; i < pPrm->m_uiREPGSZ; ++i)
            {
                for (iter = pPrm->m_lstVID.begin(); 
                    iter != pPrm->m_lstVID.end();
                    ++iter)
                {
                    msgSend.getData()->CatDataItem(&getVarValue(*iter));
                }
            }

            ASMsg msgRecv;

            //send the message
            m_pDrv->sendSECSMsg(msgSend, msgRecv);

            uiSampCount++;
        }
    }
    catch(CGEMErr& GErr)
    {
        m_pDrv->onError("trVar", GErr.what());
    }
    catch(SyncErr& SErr)
    {
        m_pDrv->onError("trVar", SErr.what());
    }
    catch(SECSError::SECS_error& MErr)
    {
        m_pDrv->onError("trVar", MErr.ExDescription());
    }
}

bool CfgEquip::traceVarsWaitTerm(TracePrm* pPrm)
{
    bool bRet = false;
       
    MutexLock lock(pPrm->m_mutProt);
    if (pPrm->m_evtProt.wait(pPrm->m_mutProt, 
        pPrm->m_uiDSPER * pPrm->m_uiREPGSZ))
    {
        bRet = true;
    }
    else
    {
        if (pPrm->m_bExit)
        {
            bRet = true;
        }
    }
    return bRet;
}

void CfgEquip::materializeVar(VID nID)
{
    //perform variable materialization if needed
    MapVarMat::iterator iter = m_mapVarMat.find(nID);
    if (iter != m_mapVarMat.end())
    {
        (*iter).second->perform(this);
    }
}

void CfgEquip::initLimitsMonitoring()
{
    try
    {
        m_pThreadLimit = new Thread(thMonitorLimits, this);
    }
    catch(SyncErr& SErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thMonitorLimits thread: %s!",
            SErr.what());
        throw CGEMErr(sErrDesc);   
    }
}

void* CfgEquip::thMonitorLimits(void* pvParam)
{
    CfgEquip* pCfg = static_cast<CfgEquip*>(pvParam);
    assert(pCfg != NULL);
    
    try
    {
        MutexLock lock(pCfg->m_mutExit);
        while(!pCfg->m_bQuit)
        {

            for (MapLimit::iterator iter = pCfg->m_mapLimit.begin(); 
                 iter != pCfg->m_mapLimit.end();
                 ++iter)
            {
                VID nVID = (*iter).first;
                ListLimit lstLim = (*iter).second;
                
                CfgItemSV* pVar = dynamic_cast<CfgItemSV*>(
                    const_cast<CfgItemVAR*>(pCfg->getCfgItemVAR(nVID)));
                
                // assert (pVar != NULL);
                if(pVar == NULL)
                {
                    pCfg->m_pDrv->onError("thLIM", "Can not monitor limit on non-SV variable");
                    continue;
                }

                for (ListLimit::iterator iterList = lstLim.begin(); 
                     iterList != lstLim.end();
                     ++iterList)
                {
                    // SECS_BOOL TRANSTYPE = 0; // 0 - GOING UP,  1 -  GOING DOWN
                    // in ST "standard" format is B[1]
                    SECS_B TRANSTYPE = 0; // 0 - GOING UP,  1 -  GOING DOWN   
                    bool bLimit = false;

                    if ((*iterList)->m_diUpperDB < pVar->getValue() &&
                        (*iterList)->m_ls != cgAboveLimit)
                    {
                        bLimit = true;

                        //Transition to upper zone occurred
                        TRANSTYPE = 0;
                        (*iterList)->m_ls = cgAboveLimit;
                    }

                    if ((*iterList)->m_diLowerDB > pVar->getValue() &&
                        (*iterList)->m_ls != cgBelowLimit)
                    {
                        bLimit = true;

                        //Transition to lower zone occurred
                        TRANSTYPE = 1; 
                        (*iterList)->m_ls = cgBelowLimit;
                    }

                    if (bLimit)
                    {
                        pCfg->setVarValue("GemLimitVariable", &nVID, 1);
                        pCfg->setVarValue("GemEventLimit", &(*iterList)->m_LIMITID, 1);
                        pCfg->setVarValue("GemTransitionType", &TRANSTYPE, 1);

                        //Set the event
                        SECS_B ACKC6;
                        pCfg->setEvent(pVar->getCELimit(), ACKC6);
                    }
                }
            }

            SECS_U2 nDelay = 0;
            pCfg->getVarValue("GemLimitsDelay", &nDelay);
            //Delay in milliseconds
            nDelay *= 1000;
            
            if(pCfg->m_evtExit.wait(pCfg->m_mutExit, nDelay))
            {
                //we need to finish the loop and exit the thread
                if(pCfg->m_bQuit)
                {
                    break;
                }
            }
        }
    }
    catch(CGEMErr& GErr)
    {
        pCfg->m_pDrv->onError("thLIM", GErr.what());
    }
    catch(SyncErr& SErr)
    {
        pCfg->m_pDrv->onError("thLIM", SErr.what());
    }
    catch(SECSError::SECS_error& MErr)
    {
        pCfg->m_pDrv->onError("thLIM", MErr.ExDescription());
    }
    return NULL;
}

void CfgEquip::deleteAllReports()
{
    //WARNING: we erase an element from the map when we 
    //call deleteReport function. So we will not increase the iterator
    //here.
    for (MapRep::iterator iter = m_mapRep.begin(); iter != m_mapRep.end();)
    {
        deleteReport((*iter).first, iter);
    }
}

void CfgEquip::deleteReport(RPTID nID, MapRep::iterator& iterRep)
{
    //try to find the name 
    iterRep = m_mapRep.find(nID);
    if(iterRep != m_mapRep.end())
    {

        MutexLock lock(m_mutReports);
        m_pCfgItemNVM_RPT->removeItem(nID);
        m_mapRep.erase(iterRep++);
        
        //we need to find if there is a linked to some CE report
        //with given nID and remove it.
        
        for (MapCERep::iterator iter = m_mapCERep.begin(); 
            iter != m_mapCERep.end();)
        {
            VID nCEID = (*iter).first;
            ListVID lstRPTID = (*iter).second;
            ListVID::iterator iterRPT;

            bool bErased = false;
            for (iterRPT = lstRPTID.begin(); 
                iterRPT != lstRPTID.end(); 
                ++iterRPT)
            {
                if (*iterRPT == nID)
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

                CfgItemCE* pEvent = getCE(nCEID);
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

                m_pCfgItemNVM_CE->removeItem(nCEID);
            }
            m_mapCERep.erase(iter++);
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to delete report ID = %u,"
            " report does not exist!", nID);

        throw CGEMErr(sErrDesc);
    }
}

SECS_BYTE CfgEquip::defineReport(RPTID nID, const ListVID& lstVID)
{
    SECS_BYTE DRACK = 0;    //0 = Accept
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one RPTID already defined
                            //4 = Denied. At least VID does not exist
                            //>4 = Other errors
                            //5-63 Reserved

    //the lstVID should not be empty
    if (lstVID.empty())
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to define report with ID = %u,"
            " variables list is empty!", nID);   
        throw CGEMErr(sErrDesc);
    }

    MutexLock lock(m_mutReports);
    PairRep val(nID, lstVID);
    std::pair<MapRep::iterator, bool> p1 = m_mapRep.insert(val);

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

            VID uiVarID = 0;
            for (ListVID::const_iterator iter = lstVID.begin(); 
                 iter != lstVID.end(); 
                 ++iter)
            {
                uiVarID = (*iter);
                diRpt.SetNextValue(SEMI_U4, &uiVarID, 1);
            }

            m_pCfgItemNVM_RPT->addItem(nID, diRpt);
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to define report ID = %u,"
                " internal error!", nID);

            throw CGEMErr(sErrDesc);
        }

    }

    return DRACK;
}

void CfgEquip::deleteCELinkedReport(VID nCEID)
{
    //try to find the name 
    MapCERep::iterator iter = m_mapCERep.find(nCEID);
    if(iter != m_mapCERep.end())
    {
        MutexLock lock(m_mutReports);
        m_mapCERep.erase(iter);
        m_pCfgItemNVM_CE->removeItem(nCEID);

        //when we link a report, the event should be disabled
        CfgItemCE* pEvent = getCE(nCEID);
        pEvent->setEnableStatus(false);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to delete linked reports of CEID = %u,"
            " CE does not exist!", nCEID);

        throw CGEMErr(sErrDesc);
    }    
}

SECS_BYTE CfgEquip::linkReport(VID nCEID, const ListVID& lstRPTID)
{

    SECS_BYTE LRACK = 0;    //0 = Accepted
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one CEID link already defined
                            //4 = Denied. At least one CEID does not exist
                            //5 = Denied. At least one RPTID does not exist
                            //>5 = Other errors
                            //6-63 Reserved

    //the lstVID should not be empty
    if (lstRPTID.empty())
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to link reports to CEID = %u,"
            " reports list is empty!", nCEID);   
        throw CGEMErr(sErrDesc);
    }
    
    MutexLock lock(m_mutReports);
    PairRep val(nCEID, lstRPTID);
    std::pair<MapRep::iterator, bool> p1 = m_mapCERep.insert(val);
        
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

            VID uiRPTID = 0;
            for (ListVID::const_iterator iter = lstRPTID.begin(); 
                 iter != lstRPTID.end(); 
                 ++iter)
            {
                uiRPTID = (*iter);
                diCERpt.SetNextValue(SEMI_U4, &uiRPTID, 1);
            }

            m_pCfgItemNVM_CE->addItem(nCEID, diCERpt);

            //when we link a report, the event should be disabled
            CfgItemCE* pEvent = getCE(nCEID);
            pEvent->setEnableStatus(false);
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to link reports to CEID = %u,"
                " internal error!", nCEID);

            throw CGEMErr(sErrDesc);
        }
    }
    return LRACK;
}

bool CfgEquip::isRptExist(RPTID nID)
{
    return (m_mapRep.find(nID) != m_mapRep.end());
}
bool CfgEquip::isVarHasLimitCapability(VID nID)
{
    CfgItemSV* pSVVar = 
        dynamic_cast<CfgItemSV*>(const_cast<CfgItemVAR*>(getCfgItemVAR(nID)));

    return pSVVar ? pSVVar->isVarHasLimitCapability() : false;
}

void CfgEquip::updateLimitNvm(VID nVID)
{
    MapLimit::iterator iter = m_mapLimit.find(nVID);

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
                diRpt.SetNextValue(SEMI_B, &(pLimitPrm->m_LIMITID), 1);
                diRpt.SetNextValue(SEMI_L, NULL, 2);
                diRpt.CatDataItem(&pLimitPrm->m_diUpperDB);
                diRpt.CatDataItem(&pLimitPrm->m_diLowerDB);
            }

            if (m_pCfgItemNVM_LIM->isItemExist(nVID))
            {
                m_pCfgItemNVM_LIM->removeItem(nVID);
            }

            m_pCfgItemNVM_LIM->addItem(nVID, diRpt);
        }
        catch(...)
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to define limit for variable ID = %u,"
                " internal error!", nVID);

            throw CGEMErr(sErrDesc);
        }
    }
}

void CfgEquip::defineLimit(VID nVID, const LimitPrm* pLimitPrm)
{
    MutexLock lock(m_mutLimits);
    MapLimit::iterator iter = m_mapLimit.find(nVID);
    if (iter != m_mapLimit.end())
    {
        //there are already defined limits exist for this variable,
        //we just need to add the LIMITID to the monitored variables
        //list.
        ListLimit lstLim = (*iter).second;
        lstLim.push_back((LimitPrm*)pLimitPrm);

        //update the key value
        m_mapLimit[nVID] = lstLim;
    }   
    else
    {
        //there is no defined yet limits for nVID
        ListLimit lstLim;
        lstLim.push_back((LimitPrm*)pLimitPrm);

        //insert the list of limits to the limits map
        PairLimit val(nVID, lstLim);
        //amargary: 07 July, 2006
        //unused variable
        //std::pair<MapLimit::iterator, bool> p1 = m_mapLimit.insert(val);
        m_mapLimit.insert(val);
    }
    //we will store the report in NVM

    updateLimitNvm(nVID);
}

void CfgEquip::deleteLimit(VID nVID, SECS_B LIMITID)
{
    MutexLock lock(m_mutLimits);
    MapLimit::iterator iter = m_mapLimit.find(nVID);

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
                if ((*iterList)->m_LIMITID == LIMITID)
                {
                    delete (*iterList);
                    iterList = lstLim.erase(iterList);
                }
            }
        }
        //update the key value
        m_mapLimit[nVID] = lstLim;

        updateLimitNvm(nVID);
    }
}

void CfgEquip::deleteAllLimits(bool bUpdateNVM)
{
    MutexLock lock(m_mutLimits);
    for (MapLimit::iterator iter = m_mapLimit.begin(); 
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
        m_pCfgItemNVM_LIM->removeAllItems();
    }
    m_mapLimit.clear();
}

bool CfgEquip::isLimitIDExist(VID nVID, SECS_B LIMITID)
{
    bool bRet = false;
    MapLimit::iterator iter = m_mapLimit.find(nVID);
    if (iter != m_mapLimit.end())
    {
        ListLimit::iterator iterList;

        ListLimit lstLim = (*iter).second;

        for (iterList = lstLim.begin(); 
             iterList != lstLim.end(); 
             ++iterList)
        {
            if ((*iterList)->m_LIMITID == LIMITID)
            {
                bRet = true;
                break;
            }
        }
    }
    return bRet;
}

void CfgEquip::prepareLimitReport(const ListVID& lstVID, CDataItem& di)
{
    try
    {
        di.SetFirstValue(SEMI_L, NULL, lstVID.size());
        for (ListVID::const_iterator iterVar = lstVID.begin(); 
            iterVar != lstVID.end(); 
            ++iterVar)
        {
            di.SetNextValue(SEMI_L, NULL, 2);

            VID nVID = (*iterVar);
            di.SetNextValue(SEMI_U4, &nVID, 1);

            if (isVarExist(nVID))
            {
                CfgItemVAR* pVar = getVar(nVID);

                CfgItemSV* pSVVar = dynamic_cast<CfgItemSV*>(pVar);
                //assert (pSVVar != NULL);    
                if(pSVVar == NULL)
                {
                    throw CGEMErr("Error preparing limit report: non-SV variable");
                    return;
                }

                if (pVar->getVarType() == cgSV &&
                    pSVVar->isVarHasLimitCapability())
                {
                    di.SetNextValue(SEMI_L, NULL, 4);

                    di.SetNextValue(SEMI_A, pVar->getUnits(), 
                        (SECS_COUNT)strlen(pVar->getUnits()));

                    di.CatDataItem(&pSVVar->getLimitsMin());
                    di.CatDataItem(&pSVVar->getLimitsMax());

                    //how much limits are defined for this variable

                    MapLimit::iterator iter = m_mapLimit.find(nVID);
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
                            di.SetNextValue(SEMI_B, &(*iterList)->m_LIMITID, 1);
                            di.CatDataItem(&(*iterList)->m_diUpperDB);
                            di.CatDataItem(&(*iterList)->m_diLowerDB);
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
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error preparing limit report: %s!", 
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }
}
