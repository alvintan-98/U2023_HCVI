#ifndef CfgEquip_h_included
#define CfgEquip_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CfgEquip.h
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
//  Date:           13/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"
#include "CfgItemHSMS.h"
#include "CfgItemEC.h"
#include "CfgItemSV.h"
#include "CfgItemDV.h"
#include "CfgItemAL.h"
#include "CfgItemCE.h"
#include "CfgItemTB.h"
#include "CfgItemNVM.h"

namespace cgem
{

class VarMaterialize;
class EquipAPI;

struct LimitPrm
{
    LimitPrm()
    {
        m_LIMITID = 0; 
        m_ls = cgNoZone;
    }

    SECS_B          m_LIMITID;
    CDataItem       m_diUpperDB;
    CDataItem       m_diLowerDB;
    eCGLimitState   m_ls;
};

struct TraceThreadPrm
{
    TracePrm*           m_pTracePrm;
    amcl::mt::Thread*   m_pTraceThread;
};

typedef std::list<VID>                                      ListVID;
typedef std::list<LimitPrm*>                                ListLimit;

typedef std::map<VID, CfgItemVAR*, std::less<VID> >         MapVar;
typedef std::pair<VID, CfgItemVAR*>                         PairVar;

typedef std::map<VID, VarMaterialize*, std::less<int> >     MapVarMat;
typedef std::pair<VID, VarMaterialize*>                     PairVarMat;

typedef std::map<VID, CfgItemAL*, std::less<VID> >          MapAL;
typedef std::pair<VID, CfgItemAL*>                          PairAL;

typedef std::map<VID, CfgItemCE*, std::less<VID> >          MapCE;
typedef std::pair<VID, CfgItemCE*>                          PairCE;

typedef std::map<std::string, VID, std::less<std::string> > MapObjName;
typedef std::pair<std::string, VID>                         PairObjName;

typedef std::map<RPTID, ListVID, std::less<RPTID> >         MapRep;
typedef std::pair<RPTID, ListVID>                           PairRep;

typedef std::map<VID, ListVID, std::less<VID> >             MapCERep;
typedef std::pair<VID, ListVID>                             PairCERep;

typedef std::map<VID, ListLimit, std::less<VID> >           MapLimit;
typedef std::pair<VID, ListLimit>                           PairLimit;

typedef std::map<VID, TraceThreadPrm*, std::less<VID> >     MapTrace;
typedef std::pair<VID, TraceThreadPrm*>                     PairTrace;

class CGEMAPI2_API CfgEquip
{
public:
    
    /**
    * Constructor.
    *
    * @param    pszCfgFileName pointer to zero terminated string,
    *           which represents the name of XML configuration file,
    *           that stores the equipment's GEM configuration data.
    *
    * @param    pszRTPath pointer to zero terminated string,
    *           which represents the runtime directory, in which all 
    *           temporary and persistent data of equipment will be stored.
    *
    * @param    pDrv pointer to driver object.
    *
    * @throws   CGEMErr exception.
    */
    CfgEquip(const char* pszCfgFileName, const char* pszRTPath, 
        EquipAPI* pDrv) throw (CGEMErr);

    /**
    * Destructor.
    */
    virtual ~CfgEquip(void);

    
    inline const CfgItemHSMS* getCfgItemHSMS() const
    {
        return m_pCfgItemHSMS;
    }

    inline const char* getRTPath() const
    {
        return m_sRTPath.c_str();
    }

    /**
    * Gets CfgItemVAR configuration item, which represents a GEM variable.
    *
    * @param    nID variable ID.
    *
    * @return   pointer to CfgItemVAR object, which represents GEM variable.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemVAR* getCfgItemVAR(VID nID) const throw (CGEMErr);

    /**
    * Gets CfgItemVAR configuration item, which represents a GEM variable.
    *
    * @param    pszVarName pointer to string, which contains the name 
    *           of variable.
    *
    * @return   pointer to CfgItemVAR object, represents GEM variable.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemVAR* getCfgItemVAR(const char* pszVarName) const 
        throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    nID variable ID.
    *
    * @param    pValue pointer to memory buffer, that contains the 
    *           variable value.
    *
    * @return   Actual number of elements in pValue buffer.
    *
    * @throws   CGEMErr exception.
    */
    SECS_COUNT getVarValue(VID nID, void* pValue) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    pszVarName pointer to string, contains the name of variable.
    *
    * @param    pValue pointer to memory buffer, that contains the 
    *           variable value.
    *
    * @return   Actual number of elements in pValue buffer.
    *
    * @throws   CGEMErr exception.
    */
    SECS_COUNT getVarValue(const char* pszVarName, 
        void* pValue) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    nID variable ID.
    *
    * @return   Reference to CDataItem, which represents the value 
    *           of variable.
    *
    * @throws   CGEMErr exception.
    */
    const CDataItem& getVarValue(VID nID) throw (CGEMErr);

    /**
    * Gets GEM variable value.
    *
    * @param    pszVarName pointer to string, contains the name of variable.
    *
    * @return   Reference to CDataItem, which represents the value 
    *           of variable.
    *
    * @throws   CGEMErr exception.
    */
    const CDataItem& getVarValue(const char* pszVarName) throw (CGEMErr);

    /**
    * Sets GEM variable value.
    *
    * @param    nID variable ID.
    *
    * @param    pValue pointer to memory buffer, that contains the 
    *           variable value.
    *
    * @param    nCount number of elements in memory buffer, that 
    *           contains the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValue(VID nID, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);

    /**
    * Sets GEM variable value.
    *
    * @param    pszVarName pointer to string, which contains the 
    *           name of variable.
    *
    * @param    pValue pointer to memory buffer, that contains the 
    *           variable value.
    *
    * @param    nCount number of elements in memory buffer, that 
    *           contains the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValue(const char* pszVarName, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);

    /**
    * Host sets GEM variable value.
    *
    * @param    nID variable ID.
    *
    * @param    diValue reference to CDataItem object, which contains
    *           the variable value.
    *
    * @return   EAC code.
    *
    * @throws   CGEMErr exception.
    */
    SECS_BYTE setVarValueHOST(VID nID, const CDataItem& diValue) throw (CGEMErr);

    /**
    * Sets GEM variable value. Used only for DV and SV variables, since
    * does not perform any kind of value validation.
    *
    * @param    nID variable ID.
    *
    * @param    diValue reference to CDataItem object, which contains
    *           the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValueDyn(VID nID, const CDataItem& diValue) throw (CGEMErr);

    /**
    * Sets GEM variable value. Used only for DV and SV variables, since
    * does not perform any kind of value validation.
    *
    * @param    pszVarName pointer to string, which contains the 
    *           name of variable.
    *
    * @param    diValue reference to CDataItem object, which contains
    *           the variable value.
    *
    * @throws   CGEMErr exception.
    */
    void setVarValueDyn(const char* pszVarName, 
        const CDataItem& diValue) throw (CGEMErr);

    /**
    * Gets GEM variable ID.
    *
    * @param    pszVarName pointer to string, contains the name of variable.
    *
    * @return   variable ID.
    *
    * @throws   CGEMErr exception if no variable exists with given name.
    */
    VID getVarID(const char* pszVarName) const throw (CGEMErr);

    /**
    * Gets GEM variable name.
    *
    * @param    nID variable ID.
    *
    * @return   pointer to string, contains the name of variable.
    *
    * @throws   CGEMErr exception if no variable exists with given ID.
    */
    const char* getVarName(VID nID) const throw (CGEMErr);

    /**
    * Checks if GEM variable with given ID exists.
    *
    * @param    nID variable ID.
    *
    * @return   true if variable with given ID exists, false otherwise.
    */
    bool isVarExist(VID nID) const;

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    *
    * @param    varType eGemVarType value, represents the type of
    *           variables, which id should be included in the list
    *
    * @param    bPublic true if only public variables id's will be used,
    *           false - all variable ids
    */
    void getVIDList(ListVID& lstVID, eGemVarType varType,
        bool bPublic = true) const;

    /**
    * Gets the list of variables id.
    *
    * @param    lstVID reference to list of VID.
    */
    void getAllVIDList(ListVID& lstVID) const;

    /**
    * Sets variable value materialization object.
    *
    * @param    pszVarName pointer to string, contains the name of variable.
    *
    * @param    pVarMat pointer to VarMaterialize object
    */
    void setVarMaterialization(const char* pszVarName, 
        VarMaterialize* pVarMat) throw (CGEMErr);
    
    /**
    * Checks if any of alarms is set.
    *
    * @return   true if any of alarms is set, false otherwise.
    */
    bool isAnyAlarmSet() throw (CGEMErr);

    /**
    * Gets AL configuration item.
    *
    * @param    uiID alarm ID.
    *
    * @return   pointer to CfgItemAL object.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemAL* getCfgItemAL(VID uiID) const throw (CGEMErr);

    /**
    * Gets AL configuration item.
    *
    * @param    pszALName pointer to string, contains the name of alarm.
    *
    * @return   pointer to CfgItemAL object.
    */
    const CfgItemAL* getCfgItemAL(const char* pszALName) const throw (CGEMErr);

    /**
    * Gets AL variable ID.
    *
    * @param    pszALName pointer to string, contains the name of alarm.
    *
    * @return   alarm ID.
    *
    * @throws   CGEMErr exception if no alarm exists with given name.
    */
    VID getALID(const char* pszALName) const throw (CGEMErr);

    /**
    * Gets the list of alarm id.
    *
    * @param    lstALID reference to list of alarm ID.
    */
    void getALIDList(ListVID& lstALID) const;

    /**
    * Gets the list of enabled alarm id.
    *
    * @param    lstALID reference to list of enabled alarm ID.
    */
    void getALIDEnabledList(ListVID& lstALID) const;

    /**
    * Sets or clears the alarm.
    *
    * @param    uiID alarm ID
    *
    * @param    bOn true if alarm should be set, false otherwise
    *
    * @return   eSMStat message send status.
    *
    * @throws   CGEMErr exception.
    */
    eSMStat setAlarm(VID uiID, bool bOn) throw (CGEMErr);

    /**
    * Sets or clears the alarm.
    *
    * @param    pszALName pointer to string, contains the name of alarm.
    *
    * @param    bOn true if alarm should be set, false otherwise
    *
    * @return   eSMStat message send status.
    *
    * @throws   CGEMErr exception.
    */
    eSMStat setAlarm(const char* pszALName, bool bOn) throw (CGEMErr);

    void noteAlarm(const char* pszALName, bool bOn) throw (CGEMErr);

    void noteAlarm(ALID nID, bool bOn) throw (CGEMErr);

    /**
    * Sets or clears the alarm enable status.
    *
    * @param    uiID alarm ID
    *
    * @param    bEnable true if alarm should be enabled, false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setAlarmStatus(VID uiID, bool bEnable) throw (CGEMErr);

    /**
    * Sets or clears the alarm enable status.
    *
    * @param    pszALName pointer to string, contains the name of alarm.
    *
    * @param    bEnable true if alarm should be enabled, false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setAlarmStatus(const char* pszALName, bool bEnable) 
        throw (CGEMErr);

    /**
    * Checks if alarm with given ID exists.
    *
    * @param    uiID alarm ID.
    *
    * @return   true is alarm with given ID exists, false otherwise.
    */
    bool isALExist(VID uiID) const;

    /**
    * Gets CE configuration item.
    *
    * @param    nID collection event ID.
    *
    * @return   pointer to CfgItemCE object.
    *
    * @throws   CGEMErr exception.
    */
    const CfgItemCE* getCfgItemCE(VID nID) const throw (CGEMErr);

    /**
    * Gets CE configuration item
    *
    * @param    pszCEName pointer to string, contains the name of 
    *           collection event.
    *
    * @return   pointer to CfgItemCE object.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exists with given name.
    */
    const CfgItemCE* getCfgItemCE(const char* pszCEName) const throw (CGEMErr);

    /**
    * Gets CE variable ID.
    *
    * @param    pszCEName pointer to string, contains the name of 
    *           collection event.
    *
    * @return   collection event ID.
    *
    * @throws   CGEMErr exception if no collection event 
    *           exists with given name.
    */
    VID getCEID(const char* pszCEName) const throw (CGEMErr);

    /**
    * Gets the list of collection events id.
    *
    * @param    lstCEID reference to list of collection events ID.
    */
    void getCEIDList(ListVID& lstCEID) const;

    /**
    * Checks if collection event with given ID exists.
    *
    * @param    nID collection event ID.
    *
    * @return   true is variable with given ID exists, false otherwise.
    */
    bool isCEExist(VID nID) const;

    /**
    * Sets the collection event, sends event report to the host if enabled.
    *
    * @param    nID collection event ID.
    *
    * @param    ACKC6 reference to SECS_B, which contains the S6F11/13
    *           acknowledge code after successful event report send.
    *
    * @return   send message status code, see eSMStat.
    *
    * @throws   CGEMErr exception.
    */
    eSMStat setEvent(CEID nID, SECS_B& ACKC6) throw (CGEMErr);

    /**
    * Sets the collection event, sends event report to the host if enabled.
    *
    * @param    pszCEName pointer to string, contains the name 
    *           of collection event.
    *
    * @param    ACKC6 reference to SECS_B, which contains the S6F11/13
    *           acknowledge code after successful event report send.
    *
    * @return   send message status code, see eSMStat.
    *    
    * @throws   CGEMErr exception.
    */
    eSMStat setEvent(const char* pszCEName, SECS_B& ACKC6) throw (CGEMErr);

    eSMStat sendEventReportMsg(bool bPost, const CollEventParam* pPrm,
        SECS_BYTE& ACKC6) throw (CGEMErr);

    eSMStat postEvent(const char* pszCEName) throw (CGEMErr);

    eSMStat postEvent(CEID nID) throw (CGEMErr);

    void noteEvent(const char* pszCEName) throw (CGEMErr);

    void noteEvent(CEID nID) throw (CGEMErr);

    /**
    * Sets or clears the collection event enable status.
    *
    * @param    nID collection event ID
    *
    * @param    bEnable true if collection event should be enabled, 
    *           false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setEventStatus(VID nID, bool bEnable) throw (CGEMErr);

    /**
    * Sets or clears the collection event enable status.
    *
    * @param    pszCEName pointer to string, contains the name of 
    *           collection event.
    *
    * @param    bEnable true if collection event should be enabled, 
    *           false otherwise
    *
    * @throws   CGEMErr exception.
    */
    void setEventStatus(const char* pszCEName, bool bEnable) throw (CGEMErr);

    /**
    * Prepares Collection Event report.
    *
    * @param    nCEID Collection Event ID
    *
    * @param    di reference to CDataItem, which will contain the 
    *           report data
    *
    * @param    bIsAnnotated whether report should be annotated 
    *           or not (S6F13/11) 
    *
    * @throws   CGEMErr exception.
    */
    void prepareEventReport(VID nCEID, CDataItem& di, 
        bool bIsAnnotated) throw (CGEMErr);

    /**
    * Prepares a single report.
    *
    * @param    nRPTID Collection Event report ID
    *
    * @param    di reference to CDataItem, which will contain the 
    *           report data
    *
    * @param    bIsAnnotated whether report should be annotated 
    *           or not (S6F13/11) 
    *
    * @throws   CGEMErr exception.
    */
    void prepareIndividualReport(VID nRPTID, CDataItem& di, 
        bool bIsAnnotated) throw (CGEMErr);

    SECS_BYTE traceInitialize(unsigned int uiTRID, unsigned int uiDSPER, 
        unsigned int uiTOTSMP, unsigned int uiREPGSZ, 
        const ListVID& lstVID) throw (CGEMErr);

    SECS_BYTE traceTerminate(unsigned int uiTRID) throw (CGEMErr);

    void deleteAllReports() throw (CGEMErr);

    void deleteReport(RPTID uiID, MapRep::iterator& iter) 
        throw (CGEMErr);

    void deleteCELinkedReport(VID nCEID) throw (CGEMErr);

    SECS_BYTE defineReport(RPTID uiID, 
        const ListVID& lstVID) throw (CGEMErr);

    SECS_BYTE linkReport(VID nCEID, 
        const ListVID& lstRPTID) throw (CGEMErr);

    /**
    * Checks if report with given ID exists.
    *
    * @param    uiID report ID.
    *
    * @return   true is variable with given ID exists, false otherwise.
    */
    bool isRptExist(RPTID uiID);

    bool isVarHasLimitCapability(VID nVID) throw (CGEMErr);

    void defineLimit(VID nVID, const LimitPrm* pLimitPrm) throw (CGEMErr);

    void deleteLimit(VID nVID, SECS_B LIMITID = 0) throw (CGEMErr);

    void deleteAllLimits(bool bUpdateNVM = true) throw (CGEMErr);

    void prepareLimitReport(const ListVID& lstVID, 
        CDataItem& di) throw (CGEMErr);

    bool isLimitIDExist(VID nVID, SECS_B LIMITID);

    void checkVar(const char* pszObjectName, 
        eGemVarType type,
        eVarAccess access,
        eSEMISecsType dataType,
        int iCountMin = 1,
        int iCountMax = 1) throw (CGEMErr);

    inline const std::list<CfgItemTB*>& getTables() const
    {
        return m_lstTables;
    }

private:

    void parseXMLFile(const char* pszCfgFileName) throw (CGEMErr);
    bool isXMLValid(const char* pszCfgFileName);
    void cleanup();

    void addVarToDB(CfgItemVAR* pVar) throw (CGEMErr);
    void addALToDB(CfgItemAL* pAL) throw (CGEMErr);
    void addCEToDB(CfgItemCE* pCE) throw (CGEMErr);
    void addTBToDB(CfgItemTB* pTB) throw (CGEMErr);

    void initNVM() throw (CGEMErr);
    void initECNVM() throw (CGEMErr);
    void initALNVM() throw (CGEMErr);
    void initCENVM() throw (CGEMErr);
    void initRPTNVM() throw (CGEMErr);
    void initLIMNVM() throw (CGEMErr);

    void updateEventsEnabledVar() throw (CGEMErr);
    void updateAlarmsEnabledVar() throw (CGEMErr);
    void updateAlarmsSetVar() throw (CGEMErr);
    void updateLimitNvm(VID nVID) throw (CGEMErr);

    CfgItemVAR* getVar(VID nID) const throw (CGEMErr);
    CfgItemAL*  getAL(VID nID) const throw (CGEMErr);
    CfgItemCE*  getCE(VID nID) const throw (CGEMErr);

    void validateDataBase() throw (CGEMErr);
    void checkBuiltInObjects() throw (CGEMErr);
    
    void checkCE(const char* pszObjectName) throw (CGEMErr);
    void checkAlarmsReferences() throw (CGEMErr);

    void setVarValueWOCheck(VID nID, const void* pValue, 
        SECS_COUNT nCount = 1) throw (CGEMErr);

    void setVarValueWOCheck(const char* pszVarName, 
        const void* pValue, SECS_COUNT nCount = 1) throw (CGEMErr);

    void materializeVar(VID nID) throw (CGEMErr);

    void initLimitsMonitoring() throw (CGEMErr);
    static void* thMonitorLimits(void* pvParam);
    static void* thTraceVars(void* pvParam);

    void traceVars(TracePrm* pPrm) throw (CGEMErr);

    bool traceVarsWaitTerm(TracePrm* pPrm) throw (amcl::mt::SyncErr);

    std::string     m_sCfgFileName;
    std::string     m_sRTPath;

    EquipAPI*       m_pDrv;
    
    amcl::mt::Thread*   m_pThreadLimit;
    CfgItemHSMS*    m_pCfgItemHSMS;
    CfgItemNVM*     m_pCfgItemNVM_EC;
    CfgItemNVM*     m_pCfgItemNVM_AL;
    CfgItemNVM*     m_pCfgItemNVM_CE;
    CfgItemNVM*     m_pCfgItemNVM_RPT;
    CfgItemNVM*     m_pCfgItemNVM_LIM;
    unsigned long   m_ulDATAID;
    bool            m_bQuit;
    
    MapVar          m_mapVar;
    MapObjName      m_mapVarName;

    MapVarMat       m_mapVarMat;

    MapAL           m_mapALItems;
    MapObjName      m_mapALName;

    MapCE           m_mapCEItems;
    MapObjName      m_mapCEName;

    MapRep          m_mapRep;
    MapCERep        m_mapCERep;

    MapLimit        m_mapLimit;

    MapTrace        m_mapTrace;

    std::list<CfgItemTB*> m_lstTables;
    
    amcl::mt::MutexRec  m_mutVarLock;
    amcl::mt::Mutex     m_mutCELock;
    amcl::mt::Mutex     m_mutLimits;
    amcl::mt::Mutex     m_mutReports;
    mutable amcl::mt::Mutex m_mutAlarm;

    amcl::mt::Event     m_evtExit;
    amcl::mt::Mutex     m_mutExit;
};

};//namespace cgem

#endif // #ifndef CfgEquip_h_included
