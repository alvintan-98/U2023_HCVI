//-----------------------------------------------------------------------------
//
//  Workfile:       csc_cgem_hif.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/3/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    CGEM Host interface implementation.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/4/2007
//  Author:         Armen Margaryan
//  Comment:        added di_isValueExist() function.
//
//  Date:           3/3/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "csc_cgem_hif.h"
#include "HSMSHostImp.h"
#include "secsapi.h"
#include <cassert>

#define MAX_STAT_DESC_STR 1024

namespace 
{
    const char g_szHIFVersion[]     = "1.0.1";
    const char g_szHIFName[]        = "csc_cgem_hif";
    const char g_szHIFDesc[]        = "GEM/SECS Host Interface library";

    e_diStatus g_diLastStat         = di_STAT_OK;
    char g_szdiStatDesc[MAX_STAT_DESC_STR + 1] = {0};

    const char g_szSTAT_OK[]        = "";
    const char g_szNotInit[]        = "Data Item is not initialized";
}

using namespace amcl::sock::hsms;

static void strncpy_ex(char* strDest, const char* strSource, size_t count)
{
    if(strlen(strSource) > count)
    {
        memcpy(strDest, strSource, count);
        strDest[count] = '\0';
    }
    else
    {
        strcpy(strDest, strSource);
    }
}

static void setDIErr(e_diStatus stat, const char* pszErrDesc)
{
    g_diLastStat = stat;
    strncpy_ex(g_szdiStatDesc, pszErrDesc, MAX_STAT_DESC_STR);
}


e_diStatus di_getLastStatus()
{
    return g_diLastStat;
}

const char* di_getLastStatusDesc()
{
    return g_szdiStatDesc;
}

bool di_initGet(SECS_DI di)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return false;
    }

    bool bRet = false;
    try
    {
        pDI->SetBeginforGetValue();
        
        setDIErr(di_STAT_OK, g_szSTAT_OK);
        bRet = true;
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_INIT_GET, err.ExDescription());
    }

    return bRet;
}

bool di_initSet(SECS_DI di)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return false;
    }
    
    bool bRet = false;
    try
    {
        pDI->SetBeginforSetValue();

        setDIErr(di_STAT_OK, g_szSTAT_OK);
        bRet = true;
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_INIT_SET, err.ExDescription());
    }

    return bRet;
}

bool di_create(SECS_DI& di)
{
    bool bRet = false;
    try
    {
        CDataItem* pDI = new CDataItem;
        di = pDI;

        setDIErr(di_STAT_OK, g_szSTAT_OK);
        bRet = true;
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_ALLOC, err.ExDescription());
    }
    return bRet;
}

void di_destroy(SECS_DI di)
{
    CDataItem* pDI = (CDataItem*) di;
    delete pDI;
}

SECS_COUNT di_getValue(const SECS_DI di, eSEMISecsType type, void* pValue, 
                       SECS_COUNT nReqCount)
{   
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return WRONG_COUNT;
    }

    SECS_COUNT ret = WRONG_COUNT;
    try
    {
        ret = pDI->GetNextValueEx(type, pValue, nReqCount);
        setDIErr(di_STAT_OK, g_szSTAT_OK);
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_GET_VALUE, err.ExDescription());
    }

    return ret;
}

SECS_COUNT di_setValue(SECS_DI di, eSEMISecsType type, const void* pValue, 
                       SECS_COUNT nCount)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return WRONG_COUNT;
    }

    SECS_COUNT ret = WRONG_COUNT;
    try
    {
        ret = pDI->SetNextValue(type, pValue, nCount);
        setDIErr(di_STAT_OK, g_szSTAT_OK);
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_SET_VALUE, err.ExDescription());
    }

    return ret;
}

eSEMISecsType di_getType(const SECS_DI di)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return SEMI_UNKNOWN;
    }

    eSEMISecsType ret = SEMI_UNKNOWN;

    try
    {
        ret = pDI->GetNextDataType();
        setDIErr(di_STAT_OK, g_szSTAT_OK);
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_GET_TYPE, err.ExDescription());
    }

    return ret;
}

SECS_COUNT di_getCount(const SECS_DI di)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return WRONG_COUNT;
    }

    SECS_COUNT ret = WRONG_COUNT;
    try
    {
        ret = pDI->GetNextDataCount();
        setDIErr(di_STAT_OK, g_szSTAT_OK);
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_GET_COUNT, err.ExDescription());
    }

    return ret;
}

bool di_skipValue(const SECS_DI di, SECS_COUNT nCount)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return false;
    }

    bool bRet = false;
    try
    {
        pDI->skipDataItem(nCount);
        
        setDIErr(di_STAT_OK, g_szSTAT_OK);
        bRet = true;
    }
    catch(SECSError::SECS_error& err)
    {
        setDIErr(di_STAT_FAIL_SKIP_VALUE, err.ExDescription());
    }

    return bRet;
}

bool di_isValueExist(const SECS_DI di)
{
    CDataItem* pDI = (CDataItem*) di;
    if(di == NULL)
    {
        setDIErr(di_STAT_NOT_INIT, g_szNotInit);
        return false;
    }

    setDIErr(di_STAT_OK, g_szSTAT_OK);
    
    return pDI->IsNextValueExist();
}

void hif_freeString(char* pszString)
{
    delete[] pszString;
}

void hif_freeSECS_DI(SECS_DI di)
{
    delete (CDataItem*)di;
}

const char* hif_getVersionStr()
{
    return g_szHIFVersion;
}

const char* hif_getName()
{
    return g_szHIFName;
}

const char* hif_getDesc()
{
    return g_szHIFDesc;
}

const char* hif_getStatusDesc(e_hifStatus stat)
{
    if(stat == hif_STAT_OK)
    {
        return "No error";
    }
    else if(stat == hif_STAT_ERR_IF_INST_CREATE)
    {
        return "Host Interface instance creation error";
    }
    else if(stat == hif_STAT_ERR_IF_INST_INIT)
    {
        return "Host Interface instance initialization error";
    }
    else if(stat == hif_STAT_ERR_IF_NOT_INIT)
    {
        return "Host Interface is not initialized";
    }
    else if(stat == hif_STAT_ERR_IF_ALREADY_INIT)
    {
        return "Host Interface is already initialized";
    }
    else if(stat == hif_STAT_ERR_IF_HSMS_PRM)
    {
        return "One or more HSMS parameters are wrong";
    }
    else if(stat == hif_STAT_ERR_IF_NOT_CONNECTED)
    {
        return "Connection to Equipment is not established";
    }
    else if(stat == hif_STAT_ERR_MSG_WRONG_CONTENT)
    {
        return "Message content is wrong";
    }
    else if(stat == hif_STAT_ERR_MSG_TOO_LONG)
    {
        return "Message to Equipment is too long";
    }
    else if(stat == hif_STAT_ERR_MSG_T3)
    {
        return "Reply Message from Equipment is not received within T3 timeout";
    }
    else if(stat == hif_STAT_ERR_MSG_ABORT)
    {
        return "Message to Equipment is aborted";
    }
    else if(stat == hif_STAT_ERR_MSG_SEND_RECV_FAIL)
    {
        return "Message to Equipment send or receive failed";
    }
    else if(stat == hif_STAT_ERR_CMD_NOT_EXIST)
    {
        return "Command does not exist";
    }
    else if(stat == hif_STAT_ERR_CMD_CAN_NOT_PERFORM_NOW)
    {
        return "Command can not be performed now";
    }
    else if(stat == hif_STAT_ERR_CMD_WRONG_PARAM)
    {
        return "At least one parameter of command is invalid";
    }
    else if(stat == hif_STAT_ERR_CMD_REJECT)
    {
        return "Command is rejected, Equipment is already in desired condition";
    }
    else if(stat == hif_STAT_ERR_VAR_NOT_EXIST)
    {
        return "Variable does not exist";
    }
    else if(stat == hif_STAT_ERR_VAR_OUT_OF_RANGE)
    {
        return "Variable value is out of range";
    }
    else if(stat == hif_STAT_ERR_VAR_BUSY)
    {
        return "Variable value can not be set now, Equipment is busy";
    }
    else if(stat == hif_STAT_ERR_CTRL_STATE)
    {
        return "Error while performing operation; wrong Control State";
    }
    else if(stat == hif_STAT_ERR_PROCESS_STATE)
    {
        return "Error while performing operation; wrong Process State";
    }
    else if(stat == hif_STAT_ERR_EQUIP)
    {
        return "Equipment specific error";
    }
    else
    {
        return "Unknown error"; 
    }
}

e_hifStatus hif_createInst(hifInst& inst)
{
    e_hifStatus ret = hif_STAT_ERR_IF_INST_CREATE;
    try
    {
        HSMSHostImp* pInst = new HSMSHostImp();
        inst = pInst;
        ret = hif_STAT_OK;
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_destroyInst(hifInst inst)
{
    e_hifStatus ret = hif_STAT_OK;
    delete (HSMSHostImp*)inst;

    return ret;
}

e_hifStatus hif_connectEquip(hifInst inst, const hifCB& cb, 
                             const hifEquipInfo& equipInfo)
{
    e_hifStatus ret = hif_STAT_ERR_IF_NOT_CONNECTED;
    try
    {
        HSMSHostImp* pInst = (HSMSHostImp*)inst;
        assert(pInst != NULL);

        HSMSEntityPrm prm;
        strcpy(prm.m_szEquipInetAddr, equipInfo.m_szEquipInetAddr);
        prm.m_nPortID = equipInfo.m_nPortID;
        prm.m_nDeviceID = equipInfo.m_nDeviceID;
        prm.m_nT3 = equipInfo.m_nT3;
        prm.m_nT5 = equipInfo.m_nT5;
        prm.m_nT6 = equipInfo.m_nT6;
        //not used
        prm.m_nT7 = 10;
        prm.m_nT8 = equipInfo.m_nT8;
        //not used
        prm.m_nCA = 30;
        prm.m_nMaxMsgSize = equipInfo.m_nMaxMsgSize;
        prm.m_nMaxMsgCount = equipInfo.m_nMaxMsgCount;

        eInitStatus stat = pInst->init(cb, prm);
        if(stat == INIT_OK)
        {
            ret = hif_STAT_OK;
        }
        else if(stat == INIT_FAIL_AI)
        {
            ret = hif_STAT_ERR_IF_ALREADY_INIT;
        }
        else if(stat == INIT_FAIL_HSMS_PRM)
        {
            ret = hif_STAT_ERR_IF_HSMS_PRM;
        }
        else
        {
            ret = hif_STAT_ERR_IF_INST_INIT;
        }
        
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_disconnectEquip(hifInst inst)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   
    
    pInst->done();

    return hif_STAT_OK;
}

e_hifStatus hif_estabGEMComm(hifInst inst, SECS_B& COMMACK,
                             char* pszMDLN, char* pszSOFTREV)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   
    
    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS1F13 msg;
        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            COMMACK = msg.getCOMMACK();
            if(COMMACK == 0)
            {
                strcpy(pszMDLN, msg.getMDLN().c_str());
                strcpy(pszSOFTREV, msg.getSOFTREV().c_str());
            }
            ret = hif_STAT_OK;            
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;
        }
    }
    catch(...)
    {
    }
    
    return ret;
}

e_hifStatus hif_purgeEquipSpool(hifInst inst, SECS_B& RSDA)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS6F23 msg;
        msg.setRSDC(1);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            RSDA = msg.getRSDA();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;            
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_transmitEquipSpool(hifInst inst, SECS_B& RSDA)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS6F23 msg;
        msg.setRSDC(0);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            RSDA = msg.getRSDA();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_sendPP(hifInst inst, const char* pszPPID, const char* pPPBody, 
                       SECS_COUNT nBodySize, SECS_B& ACKC7)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS7F3 msg;
        if(!msg.setPPParams(pszPPID, pPPBody, nBodySize))
        {
            return hif_STAT_ERR_CMD_WRONG_PARAM;
        }

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            ACKC7 = msg.getACKC7();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_requestPP(hifInst inst, const char* pszPPID, 
                          char*& pPPBody, SECS_COUNT& nBodySize, bool& bStat)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS7F5 msg;
        if(!msg.setPPID(pszPPID))
        {
            return hif_STAT_ERR_CMD_WRONG_PARAM;
        }

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            bStat = msg.getStat();
            if(bStat)
            {
                nBodySize = msg.getPPBODY().size();
                pPPBody = new char[nBodySize];
                memcpy(pPPBody, msg.getPPBODY().c_str(), nBodySize);
            }
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;            
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_hostCmdSend(hifInst inst, const char* pszRCMD, 
                            const SECS_DI diCmdParamsIn, SECS_B& HCACK,
                            SECS_DI& diCmdParamsOut)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   
    assert(pszRCMD != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F41 msg;
        msg.setRCMD(pszRCMD);
        const CDataItem* pdiCmdParams = (const CDataItem*)diCmdParamsIn;
        msg.setParamsIn(pdiCmdParams);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            CDataItem* pdiCmdParamsOut = new CDataItem;
            *pdiCmdParamsOut = msg.getParamsOut();

            HCACK = msg.getHCACK();
            diCmdParamsOut = pdiCmdParamsOut;

            ret = hif_STAT_OK;            
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_hostCmdSendEx(hifInst inst, SECS_U4 DATAID, 
                              const char* pszObjSpec, const char* pszRCMD, 
                              const SECS_DI diCmdParamsIn, SECS_B& HCACK,
                              SECS_DI& diCmdParamsOut)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   
    assert(pszRCMD != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F49 msg;
        msg.setDATAID(DATAID);
        if(pszObjSpec)
        {
            msg.setObjSpec(pszObjSpec);
        }
        else
        {
            msg.setObjSpec("");
        }
        
        msg.setRCMD(pszRCMD);
        const CDataItem* pdiCmdParams = (const CDataItem*)diCmdParamsIn;
        msg.setParamsIn(pdiCmdParams);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            CDataItem* pdiCmdParamsOut = new CDataItem;
            *pdiCmdParamsOut = msg.getParamsOut();

            HCACK = msg.getHCACK();
            diCmdParamsOut = pdiCmdParamsOut;

            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;    
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_defineReport(hifInst inst, SECS_U4 DATAID, 
                             const SECS_DI diParams, SECS_B& DRACK)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F33 msg;
        const CDataItem* pdiParams = (const CDataItem*)diParams;
        msg.setParams(DATAID, pdiParams);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            DRACK = msg.getDRACK();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_linkEventReport(hifInst inst, SECS_U4 DATAID, 
                                const SECS_DI diParams, SECS_B& LRACK)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F35 msg;
        const CDataItem* pdiParams = (const CDataItem*)diParams;
        msg.setParams(DATAID, pdiParams);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            LRACK = msg.getLRACK();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}   

static e_hifStatus enadisEventReport(bool bEnable,hifInst inst, 
                                     const SECS_DI diParams, 
                                     SECS_B& ERACK)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F37 msg;
        const CDataItem* pdiParams = (const CDataItem*)diParams;
        msg.setParams(bEnable, pdiParams);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            ERACK = msg.getERACK();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_enableEventReport(hifInst inst, const SECS_DI diParams, 
                                  SECS_B& ERACK)
{
    return enadisEventReport(true, inst, diParams, ERACK);
}

e_hifStatus hif_disableEventReport(hifInst inst, const SECS_DI diParams, 
                                   SECS_B& ERACK)
{
    return enadisEventReport(false, inst, diParams, ERACK);
}   

e_hifStatus hif_goOffline(hifInst inst, SECS_B& OFLACK)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS1F15 msg;
        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            OFLACK = msg.getOFLACK();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_goOnline(hifInst inst, SECS_B& ONLACK)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS1F17 msg;
        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            ONLACK = msg.getONLACK();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_setEquipTime(hifInst inst, const char* pszDateTime,
                             SECS_B& TIACK)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F31 msg;
        msg.setTIME(pszDateTime);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            TIACK = msg.getTIACK();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_getEquipTime(hifInst inst, char*& pszDateTime)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F17 msg;

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            size_t nSize = msg.getTIME().size();
            pszDateTime = new char[nSize + 1];
            memcpy(pszDateTime, msg.getTIME().c_str(), nSize);
            pszDateTime[nSize] = '\0';
            
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_setVarValueEC(hifInst inst, SECS_U4 ECID,
                              const SECS_DI diValue, SECS_B& EAC)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS2F15 msg;
        
        HostSendS2F15::ECVAL val = {ECID, (CDataItem*)diValue};
        std::list<HostSendS2F15::ECVAL> lstVal;
        lstVal.push_back(val);
        msg.setValues(lstVal);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            EAC = msg.getEAC();
            ret = hif_STAT_OK;
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_getVarValues(hifInst inst, const SECS_U4* pVID, 
                             SECS_COUNT nVIDCount, SECS_DI& diValues)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendS1F3 msg;
        
        std::list<SECS_U4> lstVID;
        for(SECS_COUNT i = 0; i < nVIDCount; ++i)
        {
            lstVID.push_back(pVID[i]);
        }
        msg.setVID(lstVID);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            CDataItem* pdiValues = new CDataItem;
            *pdiValues = msg.getVarVals();
            
            diValues = pdiValues;

            ret = hif_STAT_OK;            
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}

e_hifStatus hif_sendSxFy(hifInst inst, unsigned char S, unsigned char F, 
                         bool W, const SECS_DI diDataIn, SECS_DI& diDataOut)
{
    HSMSHostImp* pInst = (HSMSHostImp*)inst;
    assert(pInst != NULL);   

    e_hifStatus ret = hif_STAT_UNKNOWN;
    try
    {
        static HostSendSxFy msg;
        msg.setDataIn(S, F, W, (const CDataItem*)diDataIn);

        eMsgStatus stat = pInst->sendPrimaryMsg(msg);
        if(stat == MSST_OK)
        {
            if(W)
            {
                CDataItem* pdi = new CDataItem;
                *pdi = msg.getDataOut();
                diDataOut = pdi;
            }

            ret = hif_STAT_OK;            
        }
        else
        {
            ret = hif_STAT_ERR_MSG_SEND_RECV_FAIL;   
        }
    }
    catch(...)
    {
    }

    return ret;
}
